/* Aurora LIVE: the replay harness's engine, exported as a C ABI so the runner can render through
 * aurora in-process (handover 5c.47 AP-AX, phase P1).
 *
 * WHY THIS FILE IS SO SMALL. The spike's adapter - the five register classes AP-AN measured (EFB
 * copy setup, array bases, the +342 view bias, texture objects, address canonicalisation) - is
 * `rewrite_frame` plus its helpers in `aurora_replay.cpp`, and they are file-static. Rather than
 * fork that code (which would make "the runner's aurora frame equals the harness's" a claim about
 * two implementations), this translation unit INCLUDES the harness and exports entry points over
 * the same statics. The DLL therefore *is* the harness's engine; only the frame source differs.
 *
 * The ABI is deliberately synchronous and dumb, because the runner is C and single-threaded:
 *
 *   int  tls_aurora_live_init(uint32_t fb_w, uint32_t fb_h);
 *   void tls_aurora_live_frame(const void* fifo, uint32_t len, int want_readback, int* draws, int* copies);
 *   int  tls_aurora_live_readback(uint8_t* rgba, uint32_t cap, uint32_t* w, uint32_t* h);
 *   void tls_aurora_live_shutdown(void);
 *
 * `tls_aurora_live_frame` replays ONE frame of the guest's raw FIFO (display lists already
 * inlined by the caller - the runner's parser does that, exactly as the capture does).
 * `want_readback` requests the EFB capture of that frame; it may be set on ANY fed frame, so one
 * launch can put the two implementations on several consecutive guest frames (5c.46 AP-BI).
 * `tls_aurora_live_readback` pumps empty frames until aurora delivers the capture (its readback is
 * delivered on a later frame) and copies RGBA8 out.
 *
 * Built as `tls_aurora_live.dll` by tools/aurora_spike/spike_target.cmake.
 */

#include <chrono>
#include <cstdlib>
#include <filesystem>
#include <immintrin.h>
#include <thread>

#include <webgpu/webgpu_cpp.h>

#define main tls_aurora_replay_main_unused
#include "aurora_replay.cpp"
#undef main

/* Declared in aurora's frame.hpp; re-declared here so the probe does not depend on which headers
 * aurora_replay.cpp happens to pull in. The pump probe's mode 1 uses it to drain the render
 * worker's queue AFTER the fed frame, instead of submitting empty frames to reach the same point.
 * (aurora's wait_for_gpu_progress() is file-local to frame.cpp - internal linkage - so it is
 * deliberately not used here: the link fails, which is how that was learned.) */
namespace aurora::gfx {
void gpu_synchronize();
}  // namespace aurora::gfx

/* The instance whose event loop actually delivers a mapped readback: frame.cpp's process_events()
 * is `g_instance.ProcessEvents()`, and a frame boundary is currently the ONLY thing that runs it
 * (from the render worker's end_frame task). Declared here rather than included from aurora's
 * lib/webgpu/gpu.hpp so the probe does not depend on aurora's private include tree. */
namespace aurora::webgpu {
extern wgpu::Instance g_instance;
extern wgpu::Device g_device;
extern wgpu::Adapter g_adapter;
}  // namespace aurora::webgpu

namespace {

AuroraReadbackStream g_liveStream{};
uint32_t g_liveW = 0, g_liveH = 0;
bool g_liveRequested = false;
bool g_liveInit = false;
StreamState g_liveState{};
std::vector<uint8_t> g_liveRewritten;

/* The copy probe: one real EFB copy (640x448 RGBA8, clear off) appended to the last fed frame, read
 * back with key = its destination address. PROBE_COPY_DST is inside the mapped MEM2 copy.
 *
 * A DISTINCT SLOT PER SHOT (5c.46 AP-BI). The readback is looked up by key in the latest delivered
 * packet, so one key re-used across shots returned the same payload repeatedly (measured: three
 * byte-identical readbacks, SHA BBE1D16E7B76ADE1). One 640x448 RGBA8 payload is 0x118000 bytes, so
 * shot n goes to PROBE_COPY_DST + slot*0x200000 - far enough apart that a copy can never overlap the
 * next slot's.
 *
 * A BOUNDED RING, NOT A COUNTER (5c.46 AP-BQ). The counter was fine while a run took at most 32
 * shots, and it is fatal once the probe runs once per PRESENTED frame: each new destination key is a
 * new 640x448 copy texture in aurora (2 MB of address space per slot), so a 2 812-frame promotion
 * walk allocated ~2 300 of them and the process died with 0xC000001D (STATUS_ILLEGAL_INSTRUCTION,
 * i.e. a terminate after the device went away) at published frame ~2 100 - measured on the first
 * P4 promotion run, `logs_ap/bq_publish.log`. Eight slots bound the ring at 16 MB, and the ring is
 * still deep enough that consecutive frames never share a key: the aliasing AP-BI measured needs the
 * SAME key twice within the readback's delivery latency, which was one frame in every live run so
 * far. The keys themselves stay inside the mapped MEM2 window (0x90001000 + 8*0x200000 = 0x91001000,
 * well below the 0x94000000 end), so a probe copy can never land on guest data. */
constexpr uint32_t kProbeCopyDst = 0x90001000u;
constexpr uint32_t kProbeCopyW = 640, kProbeCopyH = 448;
constexpr uint32_t kProbeCopyStride = 0x200000u;
constexpr uint32_t kProbeSlots = 8u;
constexpr size_t PayloadBytes = static_cast<size_t>(kProbeCopyW) * kProbeCopyH * 4u;
std::vector<uint8_t> g_probeCopyCmd;
std::vector<uint8_t> g_probePayload;
uint32_t g_probeKey = 2;
uint32_t g_probeSeq = 0;

/* LONG-RUN COUNTERS (5c.46 AP-BR). The 3 520-frame promotion dies mid-run with no message, so the
 * two questions that decide where to look are "is the readback's failure path being taken" (it pumps
 * up to 24 empty aurora frames per publish) and "how many captures were issued". Counted here,
 * printed behind TLS_AURORA_STATS every 500 readbacks - a per-frame line would itself be 3 500 lines
 * and could change what is being measured. */
uint64_t g_readbackCalls = 0;
uint64_t g_readbackFail = 0;
uint64_t g_readbackPumps = 0;
uint64_t g_probeArmed = 0;
uint64_t g_captureRejected = 0;
bool g_statsOn = false;
uint32_t g_fifoCapMax = 0;
uint32_t g_feedMax = 0;
bool g_frameFailed = false;
uint64_t g_frameExceptions = 0;

/* READBACK DELIVERY PROBE (5c.46 AP-CA). The readback's measured 2.7-3.2 pumped aurora frames
 * per present are the difference between "the capture was issued" and "the capture was DELIVERED",
 * and the plan's first question was where those boundaries go. These counters answer it directly:
 * every `aurora_end_frame()` we issue bumps g_boundaries; a capture records the boundary it was
 * issued at; a successful get records the boundary it was found at. TLS_AURORA_PUMPLOG=1 prints one
 * line per call (never in a gate run); TLS_AURORA_PUMP_MODE=0 pumps empty frames (the shipped
 * behaviour and the default), =1 waits 200 us at a time without a frame, =2/3 drive
 * `wgpu::Instance::ProcessEvents()` directly (the only part of a pump that can deliver the packet;
 * =2 sleeps between polls, =3 spins). Mode 3 removes every empty frame and about 1.5 ms of readback
 * wait per present, but it is NOT the default: see the note on g_pumpMode for the 3520-frame runs
 * that made that decision. */
uint64_t g_boundaries = 0;
uint64_t g_probeIssueBoundary = 0;
bool g_pumpLog = false;
/* THE DEFAULT IS THE SHIPPED PUMP PATH (0), AND THE POLL MODE IS AN EXPERIMENT BEHIND THE SWITCH.
 * That is itself a measurement from the session that added mode 3: with the poll mode as the
 * default, a fresh 3520-frame gate run aborted at the cave transition (guest ~2790) with aurora's
 * staging-buffer overflow - `need 100663418 bytes, capacity 100663296` - on attempt 1, twice; a
 * second gate run then diverged the guest sequence entirely (handover 900 instead of 1680, popup
 * luma 65.49). Pump mode ran the same 3520 frames to completion and reproduced BOTH gate references
 * byte for byte (logs_ap/perf/shots_diag_mode0_*). So the poll mode's ~1.5 ms readback win is real
 * but it is not free: the empty frames the pumps submit are part of the present's pacing, and
 * removing them interacts with the 96 MiB staging limit at the load frames. Do not make this the
 * default until that limit is understood (§5c.46 AP-CA). */
int g_pumpMode = 0;
uint64_t g_pumpTicks = 0;
uint64_t g_pumpEmptyFrames = 0;
double g_detileMs = 0.0;
uint64_t g_detileN = 0;
int g_detileLegacy = -1;

static double now_ms() {
  static LARGE_INTEGER freq;
  LARGE_INTEGER now;
  if (!freq.QuadPart) QueryPerformanceFrequency(&freq);
  QueryPerformanceCounter(&now);
  return 1000.0 * static_cast<double>(now.QuadPart) / static_cast<double>(freq.QuadPart);
}

/* One frame boundary: aurora's own end_frame, plus the probe's count of them. */
static void boundary_end() {
  aurora_end_frame();
  ++g_boundaries;
}

/* ================================================================================================
 * FEEDING A WHOLE FRAME MUST NOT DOUBLE THE FIFO BUFFER (5c.46 AP-BR).
 *
 * `aurora::gx::fifo::write_data_grow()` is the SLOW PATH of the inline `write_data()`: it was meant
 * to run only when the data does not fit, and upstream therefore doubles the capacity
 * unconditionally (`newCapacity = min(max(2*capacity, needed), UINT32_MAX)`). A whole-frame feed is
 * the opposite shape - ONE call per frame, with `sBufferSize` reset to 0 by drain() in between - so
 * the doubling happened on EVERY fed frame (and again for the probe copy command): the FIFO asked
 * for 1.6 MB -> 3.2 -> 6.4 -> ... -> 2 GiB -> a 4 GiB realloc within a dozen frames of publishing
 * starting, and when that request failed aurora asserted
 *     [aurora FATAL aurora::gx::fifo] fifo::write_data: failed to allocate 4294967295 bytes
 * and the process died with 0xC000001D (measured: gate attempts 2 and 3, frame ~450, probe copy #6).
 *
 * The fix is the fork patch `0008-fifo-grow-only-when-needed.patch`: write_data_grow grows only when
 * the write does not fit. `g_fifoCapMax` records the high-water mark from `buffer_capacity()`, so
 * the growth is now a measured number in the stats line instead of an inference.
 * ============================================================================== */
static void feed_fifo(const void* data, uint32_t length) {
  aurora::gx::fifo::write_data_grow(data, length);
  const uint32_t capacity = aurora::gx::fifo::buffer_capacity();
  if (capacity > g_fifoCapMax) g_fifoCapMax = capacity;
  if (length > g_feedMax) g_feedMax = length;
}

/* THROW-SITE PROBE - KEPT BUT NOT INSTALLED (5c.46 AP-BR §8). A terminate that follows
 * __cxa_call_unexpected means an exception escaped a `noexcept` function, and by then the frames that
 * threw are unwound. This handler printed the throwing stack at the C++ throw code (0xE06D7363) and it
 * works - `logs_ap/hunt4_1.err` shows CxxThrowException under D3D11CoreCreateLayeredDevice called from
 * the runner's own gfx_d3d11.c, i.e. d3d11.dll's internal exception-based control flow, not the fatal
 * throw. Widening the window to 40 stacks cost a run its reference: hunt5_1 produced popup F1004F50
 * (luma 86.91) instead of A81F3E35 (89.89), because serializing 40 symbolized stacks perturbs the
 * frame timing the picture is anchored to. It is therefore registered ONLY under TLS_AURORA_THROWLOG=1:
 * a diagnostic that has to be switched on knowingly, never part of a gate run. */
static volatile long g_throwsSeen = 0;
static LONG WINAPI tls_throw_veh(EXCEPTION_POINTERS* info) {
  if (info->ExceptionRecord->ExceptionCode == 0xE06D7363) {
    if (InterlockedIncrement(&g_throwsSeen) <= 40) print_stack("C++ throw");
  }
  return EXCEPTION_CONTINUE_SEARCH;
}

}  // namespace

extern "C" {

#if defined(_WIN32)
#define TLS_LIVE_EXPORT __declspec(dllexport)
#else
#define TLS_LIVE_EXPORT __attribute__((visibility("default")))
#endif

static int init_impl(uint32_t fb_w, uint32_t fb_h) {
  if (g_liveInit) return 1;
  g_statsOn = std::getenv("TLS_AURORA_STATS") != nullptr;
  g_pumpLog = std::getenv("TLS_AURORA_PUMPLOG") != nullptr;
  {
    const char* pm = std::getenv("TLS_AURORA_PUMP_MODE");
    g_pumpMode = pm ? std::atoi(pm) : 0;
  }
  /* THE SHIPPED PATH NEEDS THE SPIKE'S CRASH DIAGNOSTICS (5c.46 AP-BR). aurora_replay.cpp installs a
   * std::terminate handler and a vectored exception handler in its main(); inside the runner there is
   * no main, so a terminate in this DLL was SILENT - the gate saw only
   *   [Crash] FATAL exception 0xC000001D at libtls_aurora_live.dll+0x3D2EE0
   * which resolves to __gnu_cxx::__trap_terminate_handler() and says nothing about who threw.
   * Installing them here turns that into a symbolized stack on stderr. */
  std::set_terminate(terminate_handler);
  if (std::getenv("TLS_AURORA_THROWLOG") != nullptr) AddVectoredExceptionHandler(1, tls_throw_veh);
  AddVectoredExceptionHandler(2, veh_handler);
  AuroraConfig config{};
  config.appName = "TLS aurora live";
  config.logCallback = &log_callback;
  config.logLevel = LOG_WARNING;
  config.desiredBackend = BACKEND_AUTO;
  config.msaa = 1;
  config.vsync = false;
  config.surface.type = AURORA_SURFACE_HEADLESS;
  config.surface.width = fb_w;
  config.surface.height = fb_h;
  config.surface.scale = 1.f;
  config.gxProcessingMode = GX_PROCESSING_DRAIN;
  /* The runner's guest MEM1/MEM2 are already mapped at the guest's own addresses (that is what
   * host_resolve_gx_guest_addr walks), so aurora must NOT allocate its own - the same
   * configuration the harness uses and the reason AP-AX verified `mem1Size = 0` first. */
  config.mem1Size = 0;
  config.mem2Size = 0;
  /* THE CACHE PATHS MUST BE EXPLICIT. With cachePath null, aurora calls SDL_GetPrefPath() at a
   * point where SDL is not initialised yet; inside a loaded DLL that returns NULL, the path stays
   * null, and the first Dawn pipeline-cache lookup dies in std::string_view(nullptr) -> strlen(0)
   * (measured: gdb backtrace through gpu_cache.cpp:39 from WGPUDawnLoadCacheDataCallbackInfo).
   * The harness never hits it because SDL's pref path resolves in an exe. */
  config.userPath = "build/recomp/aurora_live/user";
  config.cachePath = "build/recomp/aurora_live/cache";
  std::error_code ec;
  std::filesystem::create_directories(config.userPath, ec);
  std::filesystem::create_directories(config.cachePath, ec);
  std::printf("[AuroraLive] aurora_initialize ...\n"); std::fflush(stdout);
  char arg0[] = "tls_aurora_live";
  char* argvFake[] = {arg0, nullptr};
  const AuroraInfo info = aurora_initialize(1, argvFake, &config);
  std::printf("[AuroraLive] init backend=%d window %ux%u fb %ux%u\n", static_cast<int>(info.backend),
              info.windowSize.width, info.windowSize.height, info.windowSize.fb_width,
              info.windowSize.fb_height);
  std::fflush(stdout);
  std::printf("[AuroraLive] -> viewport policy\n"); std::fflush(stdout);
  AuroraSetViewportPolicy(AURORA_VIEWPORT_NATIVE);
  /* Both of these are required for a ONE-frame replay to render at all (AP-AM item 6d): draws
   * whose pipeline is still compiling are skipped by default, and GXInit is what gives the GX
   * state its defaults instead of zero TEV stages and a zero scissor. */
  std::printf("[AuroraLive] -> draws blocking\n"); std::fflush(stdout);
  AuroraSetDrawsBlocking(GX_TRUE);
  AuroraSetDrawsBlocking(GX_TRUE); /* twice, as the harness does */
  std::printf("[AuroraLive] -> GXInit\n"); std::fflush(stdout);
  GXInit(nullptr, 0);
  std::printf("[AuroraLive] -> readback stream\n"); std::fflush(stdout);
  g_liveStream = AuroraReadbackCreateStream();
  /* 5c.46 AP-CB STAGE 0: can this adapter hand a texture over at all? The shared-texture rework's
   * whole Stage 2 depends on Dawn being able to import/export a D3D12 or D3D11 shared texture, and
   * that is a device FEATURE, not a compile-time given. Two questions, and they are NOT the same:
   *  - the ADAPTER's supported set (what the driver can do), via g_adapter;
   *  - the DEVICE's enabled set (what aurora asked for), via g_device - always answering "no" for
   *    the shared-texture features until aurora's requiredFeatures list requests them (gpu.cpp).
   * Printed once, unconditionally: this is the one fact that decides whether the plan is possible
   * on this machine, so it belongs in every log rather than behind a switch. */
  {
    wgpu::SupportedFeatures deviceFeatures{};
    aurora::webgpu::g_device.GetFeatures(&deviceFeatures);
    wgpu::SupportedFeatures adapterFeatures{};
    aurora::webgpu::g_adapter.GetFeatures(&adapterFeatures);
    wgpu::AdapterInfo info{};
    aurora::webgpu::g_adapter.GetInfo(&info);
    const auto has = [](const wgpu::SupportedFeatures& f, wgpu::FeatureName name) {
      for (size_t i = 0; i < f.featureCount; ++i) {
        if (f.features[i] == name) return true;
      }
      return false;
    };
    std::printf("[AuroraLive] shared-texture probe: backend=%d "
                "D3D11Texture2D(adapter=%d device=%d) DXGISharedHandle(adapter=%d device=%d) "
                "adapterFeatures=%zu deviceFeatures=%zu\n",
                static_cast<int>(info.backendType),
                has(adapterFeatures, wgpu::FeatureName::SharedTextureMemoryD3D11Texture2D) ? 1 : 0,
                has(deviceFeatures, wgpu::FeatureName::SharedTextureMemoryD3D11Texture2D) ? 1 : 0,
                has(adapterFeatures, wgpu::FeatureName::SharedTextureMemoryDXGISharedHandle) ? 1 : 0,
                has(deviceFeatures, wgpu::FeatureName::SharedTextureMemoryDXGISharedHandle) ? 1 : 0,
                static_cast<size_t>(adapterFeatures.featureCount),
                static_cast<size_t>(deviceFeatures.featureCount));
    std::fflush(stdout);
  }
  g_liveW = 0;
  g_liveH = 0;
  g_liveRequested = false;
  g_liveInit = true;
  return 1;
}

/* The init body can throw too (filesystem, AuroraInfo, GXInit) - see the C ABI note below the frame
 * entry point: an exception crossing into the C host is a terminate, and a failed init must simply
 * leave `tls_aurora_live_on` at 0 so the runner keeps its hand-rolled layer. */
TLS_LIVE_EXPORT int tls_aurora_live_init(uint32_t fb_w, uint32_t fb_h) {
  try {
    return init_impl(fb_w, fb_h);
  } catch (const std::exception& e) {
    std::printf("[AuroraLive] EXCEPTION in init: %s - the layer stays the renderer\n", e.what());
    std::fflush(stdout);
  } catch (...) {
    std::printf("[AuroraLive] EXCEPTION in init: unknown type - the layer stays the renderer\n");
    std::fflush(stdout);
  }
  return 0;
}

/* Map the runner's guest memory at the GUEST'S OWN ADDRESSES.
 *
 * This is the one prerequisite the live path cannot skip: aurora and the adapter dereference guest
 * virtual addresses as host pointers, and the runner's CPU keeps MEM1/MEM2 in ordinary host buffers
 * that `resolve_guest_pointer` translates - so the first frame fed live dies at 0x80000000
 * (measured: 0xC0000005). Mapping a copy at the absolute addresses is the harness's own model
 * (`map_guest_region`), reused verbatim, aliases included. One copy of ~90 MB per map, so the live
 * path maps once per run, not per frame. */
/* THE SNAPSHOT PROBLEM, and why the live path re-syncs (5c.46 AP-BH).
 *
 * `map_guest_region()` creates a page-file section and `memcpy`s the guest plane into it, so the
 * addresses aurora dereferences hold a COPY taken when the live path armed. That is correct for a
 * recorded capture - the capture IS a snapshot - and wrong for a live feed: every texture the guest
 * writes after arming is invisible to aurora. Measured with TLS_AURORA_TEX_BYTES=10 on the field
 * window: the first ten texobjs all printed `nz=0/64` at addresses such as 0x91884100, 0x9194F5A0,
 * 0x91FA00E0 - the memory aurora sampled was zeros. That is the whole "content gap" AP-AN/AP-BF
 * chased through culling, depth, the raster channel, texture-cache identity and colour-update enables.
 * The boot and title frames looked right because their textures are written before the window.
 *
 * So the live path re-copies the runner's planes over the mapped region before each fed frame: 2 x
 * 64 MB per fed frame, and only the frames in the requested window pay it (7 in a measurement run).
 * TLS_AURORA_NO_RESYNC=1 restores the old snapshot behaviour for an A/B. */
static const uint8_t* g_src1 = nullptr;
static uint32_t g_src1_size = 0;
static const uint8_t* g_src2 = nullptr;
static uint32_t g_src2_size = 0;
static int g_resync = -1;

static void resync_guest_planes(void) {
  if (g_resync < 0) g_resync = (std::getenv("TLS_AURORA_NO_RESYNC") != nullptr) ? 0 : 1;
  if (!g_resync) return;
  if (g_src1 && g_src1_size) {
    std::memcpy(reinterpret_cast<void*>(static_cast<uintptr_t>(0x80000000u)), g_src1, g_src1_size);
  }
  if (g_src2 && g_src2_size) {
    std::memcpy(reinterpret_cast<void*>(static_cast<uintptr_t>(0x90000000u)), g_src2, g_src2_size);
  }
}

TLS_LIVE_EXPORT int tls_aurora_live_map(const void* mem1, uint32_t mem1_size, const void* mem2,
                                        uint32_t mem2_size) {
  g_src1 = static_cast<const uint8_t*>(mem1);
  g_src1_size = mem1_size;
  g_src2 = static_cast<const uint8_t*>(mem2);
  g_src2_size = mem2_size;
  std::string err;
  if (mem1 && mem1_size) {
    const MemPlane p1{0x80000000u, static_cast<const uint8_t*>(mem1), mem1_size};
    if (!map_guest_region(0x80000000u, 0xC0000000u, mem1_size, p1, err)) {
      std::printf("[AuroraLive] MEM1 map failed: %s\n", err.c_str());
      std::fflush(stdout);
      return 0;
    }
  }
  if (mem2 && mem2_size) {
    const MemPlane p2{0x90000000u, static_cast<const uint8_t*>(mem2), mem2_size};
    if (!map_guest_region(0x90000000u, 0xD0000000u, mem2_size, p2, err)) {
      std::printf("[AuroraLive] MEM2 map failed: %s\n", err.c_str());
      std::fflush(stdout);
      return 0;
    }
  }
  std::printf("[AuroraLive] guest memory mapped (MEM1 %u B, MEM2 %u B)\n", mem1_size, mem2_size);
  std::fflush(stdout);
  return 1;
}

/* Replay one frame. `fifo`/`len` is the guest's raw GX byte stream for that frame (display lists
 * already inlined); `want_readback` asks for the EFB probe copy to be taken after this frame's
 * draws (5c.46 AP-BI: it is a per-frame request, not "the last frame", so the host can ask for a
 * readback at SEVERAL consecutive guest frames in one launch - the alignment matrix). */
static void frame_impl(const void* fifo, uint32_t len, int want_readback, int* draws_out,
                       int* rewritten_out) {
  if (!g_liveInit) return;
  /* The planes are a snapshot taken at tls_aurora_live_map(); make them live before this frame is
   * decoded, or every texture the guest wrote since is invisible (see THE SNAPSHOT PROBLEM). */
  resync_guest_planes();
  if (draws_out) *draws_out = 0;
  if (rewritten_out) *rewritten_out = 0;
  if (!aurora_begin_frame()) {
    std::printf("[AuroraLive] aurora_begin_frame failed\n");
    std::fflush(stdout);
    return;
  }
  if (fifo && len) {
    std::string err;
    uint32_t copies = 0, consumed = 0;
    g_liveRewritten.clear();
    const uint64_t drawsBefore = g_draws;
    /* 5c.46 AP-CD §6: per-frame draw-shape snapshots (see drawdist_note_draw in aurora_replay.cpp). */
    const uint64_t vtxBefore = g_vertices, mergeBefore = g_mergeable,
                   strictBefore = g_mergeableStrict, degenBefore = g_degenerate;
    uint64_t histBefore[8], primBefore[32];
    for (int k = 0; k < 8; ++k) histBefore[k] = g_vcntHist[k];
    for (int k = 0; k < 32; ++k) primBefore[k] = g_primCounts[k];
    if (!rewrite_frame(static_cast<const uint8_t*>(fifo), len, 0, len, g_liveState,
                       g_liveRewritten, copies, consumed, err)) {
      std::printf("[AuroraLive] adapter failed: %s\n", err.c_str());
      std::fflush(stdout);
    } else {
      feed_fifo(g_liveRewritten.data(), static_cast<uint32_t>(g_liveRewritten.size()));
      if (draws_out) *draws_out = static_cast<int>(g_draws - drawsBefore);
      if (rewritten_out) *rewritten_out = static_cast<int>(copies);
      if (consumed != len) std::printf("[AuroraLive] adapter consumed %u of %u bytes\n", consumed, len);
      /* The draw-shape line. Inert unless TLS_AURORA_DRAWDIST is set: one line per fed frame that
       * actually drew, which is what the field window needs (the host's counter only prints every
       * 500 publishes and therefore never samples the field - handover 5c.46 AP-CD §5 trap (a)). */
      {
        static int s_dd = -1;
        if (s_dd < 0) s_dd = std::getenv("TLS_AURORA_DRAWDIST") ? 1 : 0;
        const uint64_t dd = g_draws - drawsBefore;
        if (s_dd && dd) {
          static uint64_t s_fed = 0;
          ++s_fed;
          const double mPct = 100.0 * (double)(g_mergeable - mergeBefore) / (double)dd;
          const double sPct = 100.0 * (double)(g_mergeableStrict - strictBefore) / (double)dd;
          const double dPct = 100.0 * (double)(g_degenerate - degenBefore) / (double)dd;
          std::printf("[AuroraDraw] fed %llu: draws %llu vtx %llu | mergeable %llu (%.1f%%) "
                      "strict %llu (%.1f%%) degenerate %llu (%.1f%%) | prim quads %llu tris %llu "
                      "strip %llu fan %llu lines %llu other %llu | vcnt <=2:%llu <=4:%llu <=8:%llu "
                      "<=16:%llu <=64:%llu <=256:%llu <=1024:%llu >1024:%llu\n",
                      (unsigned long long)s_fed, (unsigned long long)dd,
                      (unsigned long long)(g_vertices - vtxBefore),
                      (unsigned long long)(g_mergeable - mergeBefore), mPct,
                      (unsigned long long)(g_mergeableStrict - strictBefore), sPct,
                      (unsigned long long)(g_degenerate - degenBefore), dPct,
                      (unsigned long long)(g_primCounts[16] - primBefore[16]),  /* 0x80 QUADS */
                      (unsigned long long)(g_primCounts[18] - primBefore[18]),  /* 0x90 TRIANGLES */
                      (unsigned long long)(g_primCounts[19] - primBefore[19]),  /* 0x98 STRIP */
                      (unsigned long long)(g_primCounts[20] - primBefore[20]),  /* 0xA0 FAN */
                      (unsigned long long)((g_primCounts[21] - primBefore[21]) + (g_primCounts[22] - primBefore[22])),
                      (unsigned long long)(g_primCounts[23] - primBefore[23]),  /* 0xB8 POINTS */
                      (unsigned long long)(g_vcntHist[0] - histBefore[0]),
                      (unsigned long long)(g_vcntHist[1] - histBefore[1]),
                      (unsigned long long)(g_vcntHist[2] - histBefore[2]),
                      (unsigned long long)(g_vcntHist[3] - histBefore[3]),
                      (unsigned long long)(g_vcntHist[4] - histBefore[4]),
                      (unsigned long long)(g_vcntHist[5] - histBefore[5]),
                      (unsigned long long)(g_vcntHist[6] - histBefore[6]),
                      (unsigned long long)(g_vcntHist[7] - histBefore[7]));
          std::fflush(stdout);
        }
      }
    }
  }
  if (want_readback) {
    /* Append the probe copy AFTER the frame's own draws, then ask for its payload. Re-armed on
     * every request (5c.46 AP-BI): the previous session's `last && !g_liveRequested` guard made the
     * probe fire once per process, which is why the field comparison could only ever have ONE
     * aurora picture per launch and the "which frame is this?" question was unanswerable.
     *
     * ONE KEY AND ONE DESTINATION PER SHOT, measured. `AuroraReadbackGet` looks the key up in the
     * LATEST delivered packet, not in the packet of the capture that was just issued, so re-using
     * one key made consecutive shots return the SAME payload: on the field window the first three
     * readbacks came back byte-identical (SHA BBE1D16E7B76ADE1 x3) and only the fourth differed -
     * an instrument artefact, not a renderer fact, and it would have been read as "aurora's frames
     * are static". Each request therefore takes the next slot in a bounded RING (kProbeSlots,
     * kProbeCopyStride apart, inside the mapped MEM2 copy), so the payload looked up can only be
     * that shot's own while the memory the ring costs stays fixed - see the kProbeSlots comment. */
    if (g_probeCopyCmd.empty()) g_probePayload.assign(PayloadBytes, 0);
    const uint32_t seq = g_probeSeq++;
    const uint32_t dst = kProbeCopyDst + (seq % kProbeSlots) * kProbeCopyStride;
    {
      CopyRegs regs{};
      regs.srcX0 = 0;
      regs.srcY0 = 0;
      regs.srcX1 = kProbeCopyW - 1;
      regs.srcY1 = kProbeCopyH - 1;
      regs.dstAddr = dst;
      regs.pitch = (kProbeCopyW * 4u) / 8u;
      regs.haveSrc = true;
      const uint32_t exec = 12u << 3; /* tpf 12 = format 6 (RGBA8), clear bit off */
      g_probeCopyCmd.clear();
      emit_copy_state(g_probeCopyCmd, regs, exec);
      g_probeCopyCmd.push_back(0x61);
      append_u32(g_probeCopyCmd, (uint32_t(0x52) << 24) | (exec & 0xFFFFFFu));
    }
    feed_fifo(g_probeCopyCmd.data(), static_cast<uint32_t>(g_probeCopyCmd.size()));
    const uint32_t key = dst;
    const AuroraReadbackCopySrc src{key, reinterpret_cast<const void*>(static_cast<uintptr_t>(dst))};
    g_probeKey = key;
    g_liveW = kProbeCopyW;
    g_liveH = kProbeCopyH;
    g_liveRequested = AuroraReadbackCaptureCopies(g_liveStream, &src, 1) == GX_TRUE;
    g_probeIssueBoundary = g_boundaries;
    ++g_probeArmed;
    if (!g_liveRequested) ++g_captureRejected;
    std::printf("[AuroraLive] probe copy #%u armed: %ux%u RGBA8 -> dst/key 0x%08X, capture %s\n",
                seq, kProbeCopyW, kProbeCopyH, key, g_liveRequested ? "accepted" : "REJECTED");
    std::fflush(stdout);
  }
  if (0) {
    /* The second argument is the KEY the result is looked up by, not a frame delay:
     * AuroraReadbackGet matches AuroraReadbackDest.key against it. The two must agree or ound
     * is never set - which is what "capture accepted, readback 0 bytes" was. Key 1, as the
     * harness uses on its main path. */
    g_liveRequested = AuroraReadbackCaptureColor(g_liveStream, 1, &g_liveW, &g_liveH) == GX_TRUE;
    std::printf("[AuroraLive] colour capture requested: %s (%ux%u)\n", g_liveRequested ? "yes" : "NO",
                g_liveW, g_liveH);
  }
  boundary_end();
  std::fflush(stdout);
}

/* ================================================================================================
 * THE C ABI MUST NOT LET AN EXCEPTION THROUGH (5c.46 AP-BR §8).
 *
 * The runner is C. A C++ exception that unwinds out of one of these exported functions crosses a
 * frame with no unwind tables and no handler, so the runtime calls std::terminate - which is exactly
 * the `0xC000001D at __gnu_cxx::__trap_terminate_handler` this session observed once in eight runs
 * (`logs_ap/hunt_4.err` carries the stack: `std::terminate` under a DLL frame whose return address
 * is `_chkstk`, i.e. a large-stack-frame function that threw). The cause inside aurora is still
 * unproven - a length_error/bad_alloc from guest-driven data is the leading candidate - but the
 * CONTRACT does not depend on knowing it: a frame that throws is a frame aurora cannot draw, and
 * this project already has a correct answer for that (present the layer's frame, AP-BQ §1).
 *
 * So the exported entry points catch, count, print what() once, and tell the host to fall back for
 * that frame. `g_frameFailed` is what makes the fallback honest: tls_aurora_live_readback returns 0
 * for a frame that threw, so the present path uses the layer's picture instead of a half-fed aurora
 * frame. The counters are in the same stats line as the readback's.
 * ============================================================================== */
TLS_LIVE_EXPORT void tls_aurora_live_frame(const void* fifo, uint32_t len, int want_readback,
                                           int* draws_out, int* rewritten_out) {
  if (!g_liveInit) return;
  g_frameFailed = false;
  try {
    frame_impl(fifo, len, want_readback, draws_out, rewritten_out);
  } catch (const std::exception& e) {
    g_frameFailed = true;
    ++g_frameExceptions;
    std::printf("[AuroraLive] EXCEPTION in frame (publish %llu): %s - presenting the layer's frame\n",
                (unsigned long long)g_probeArmed, e.what());
    std::fflush(stdout);
  } catch (...) {
    g_frameFailed = true;
    ++g_frameExceptions;
    std::printf("[AuroraLive] EXCEPTION in frame (publish %llu): unknown type - presenting the layer's frame\n",
                (unsigned long long)g_probeArmed);
    std::fflush(stdout);
  }
}

/* Pump empty frames until the capture lands, then copy RGBA8 into `rgba`. Returns the number of
 * bytes written, or 0 if it never arrived. */
static int readback_impl(uint8_t* rgba, uint32_t cap, uint32_t* w, uint32_t* h) {
  if (!g_liveInit) return 0;
  const size_t need = static_cast<size_t>(kProbeCopyW) * kProbeCopyH * 4u;
  if (g_probePayload.size() < need) g_probePayload.assign(need, 0);
  ++g_readbackCalls;
  if (g_statsOn && (g_readbackCalls % 500) == 0) {
    std::printf("[AuroraLive] stats: readback calls=%llu fail=%llu pumps=%llu (%.2f/call) captures=%llu rejected=%llu exceptions=%llu fifoCap=%u (%.2f MB) maxFeed=%u emptyFrames=%llu ticks=%llu mode=%d detile=%.3f ms/call (legacy=%d)\n",
                (unsigned long long)g_readbackCalls, (unsigned long long)g_readbackFail,
                (unsigned long long)g_readbackPumps,
                static_cast<double>(g_readbackPumps) / static_cast<double>(g_readbackCalls),
                (unsigned long long)g_probeArmed, (unsigned long long)g_captureRejected,
                (unsigned long long)g_frameExceptions,
                g_fifoCapMax, static_cast<double>(g_fifoCapMax) / (1024.0 * 1024.0), g_feedMax,
                (unsigned long long)g_pumpEmptyFrames, (unsigned long long)g_pumpTicks, g_pumpMode,
                g_detileN ? g_detileMs / static_cast<double>(g_detileN) : 0.0,
                g_detileLegacy < 0 ? 0 : g_detileLegacy);
    std::fflush(stdout);
  }
  const double tCall = now_ms();
  uint32_t pumped = 0, ticks = 0;
  double pumpSumMs = 0.0, pumpMaxMs = 0.0;
  bool syncOnce = false;
  /* The poll modes iterate until the time bound, not a fixed count: one ProcessEvents + pause is
   * ~20 us, so a 48-iteration cap would end the wait after ~1 ms and report a failure on a frame
   * that simply had not finished rendering (measured: 438 of 696 calls failed that way, at 0.95 ms
   * each, on the first hot-poll run). Pumps keep the shipped bound. */
  const int maxIter = (g_pumpMode >= 2) ? 200000 : 48;
  for (int i = 0; i < maxIter; ++i) {
    if (g_liveRequested) {
      AuroraReadbackDest dest{g_probeKey, g_probePayload.data(),
                              static_cast<uint32_t>(g_probePayload.size()), GX_FALSE};
      if (AuroraReadbackGet(g_liveStream, &dest, 1) == GX_TRUE && dest.found == GX_TRUE) {
        /* De-tile with the harness's layout: per 64-byte 4x4 tile, 32 bytes of (A,R) pairs then
         * 32 bytes of (G,B) pairs, tiles row-major (write_probe_ppm in aurora_replay.cpp).
         *
         * TILE-MAJOR, ONE 32-BIT STORE PER PIXEL (5c.46 AP-CA). The original loop walked the OUTPUT
         * and divided for every one of its 286 720 pixels (tile = (y/4)*tilesX + x/4, idx =
         * ((y%4)*4 + (x%4))*2), then wrote four separate bytes. Walking the tile instead makes the
         * tile index and the row offsets loop constants, and packing the pixel into one uint32_t
         * (little-endian: byte 0 = R, 1 = G, 2 = B, 3 = 255 - the same bytes in the same order)
         * replaces four stores with one. Output bytes are IDENTICAL by construction.
         * TLS_DETILE_LEGACY=1 keeps the original loop as the A/B control, exactly as
         * TLS_BLIT_LEGACY does for the present's resample. Both are timed into g_detileMs, so the
         * cost of this loop stops being an estimate (AP-BZ flagged it as one). */
        if (cap < need) return 0;
        const double tdt0 = now_ms();
        if (g_detileLegacy < 0) g_detileLegacy = std::getenv("TLS_DETILE_LEGACY") ? 1 : 0;
        if (g_detileLegacy) {
          const uint32_t tilesX = kProbeCopyW / 4;
          const uint8_t* bytes = g_probePayload.data();
          for (uint32_t y = 0; y < kProbeCopyH; ++y) {
            for (uint32_t x = 0; x < kProbeCopyW; ++x) {
              const size_t tile = static_cast<size_t>(y / 4) * tilesX + (x / 4);
              const uint8_t* t = bytes + tile * 64;
              const uint32_t idx = ((y % 4) * 4 + (x % 4)) * 2;
              uint8_t* o = rgba + (static_cast<size_t>(y) * kProbeCopyW + x) * 4u;
              o[0] = t[idx + 1];
              o[1] = t[32 + idx + 0];
              o[2] = t[32 + idx + 1];
              o[3] = 255;
            }
          }
        } else {
          const uint32_t tilesX = kProbeCopyW / 4;                  /* 160 */
          const uint32_t tileRows = kProbeCopyH / 4;                /* 112 */
          const uint8_t* bytes = g_probePayload.data();
          const size_t rowBytes = static_cast<size_t>(kProbeCopyW) * 4u;
          for (uint32_t ty = 0; ty < tileRows; ++ty) {
            const uint8_t* tileRow = bytes + static_cast<size_t>(ty) * tilesX * 64u;
            uint8_t* outRow = rgba + static_cast<size_t>(ty) * 4u * rowBytes;
            for (uint32_t tx = 0; tx < tilesX; ++tx) {
              const uint8_t* t = tileRow + static_cast<size_t>(tx) * 64u;
              uint8_t* o = outRow + static_cast<size_t>(tx) * 16u;
              for (uint32_t r = 0; r < 4; ++r) {
                uint8_t* orow = o + static_cast<size_t>(r) * rowBytes;
                for (uint32_t c = 0; c < 4; ++c) {
                  const uint32_t idx = (r * 4u + c) * 2u;
                  const uint32_t px = static_cast<uint32_t>(t[idx + 1]) |
                                      (static_cast<uint32_t>(t[32u + idx]) << 8) |
                                      (static_cast<uint32_t>(t[32u + idx + 1]) << 16) | 0xFF000000u;
                  std::memcpy(orow + c * 4u, &px, 4);
                }
              }
            }
          }
        }
        g_detileMs += now_ms() - tdt0;
        ++g_detileN;
        if (w) *w = kProbeCopyW;
        if (h) *h = kProbeCopyH;
        /* Consumed: the next request must issue its own capture (5c.46 AP-BI). */
        g_liveRequested = GX_FALSE;
        g_readbackPumps += pumped;
        if (g_pumpLog) {
          std::printf("[AuroraPump] call=%llu issueB=%llu foundB=%llu delta=%llu pumps=%u ticks=%u "
                      "totalMs=%.3f pumpSumMs=%.3f pumpMaxMs=%.3f mode=%d\n",
                      (unsigned long long)g_readbackCalls, (unsigned long long)g_probeIssueBoundary,
                      (unsigned long long)g_boundaries,
                      (unsigned long long)(g_boundaries - g_probeIssueBoundary), pumped, ticks,
                      now_ms() - tCall, pumpSumMs, pumpMaxMs, g_pumpMode);
          std::fflush(stdout);
        }
        return static_cast<int>(need);
      }
    }
    if ((g_pumpMode == 2 || g_pumpMode == 3) && (now_ms() - tCall) < 40.0) {
      /* Drive Dawn's event loop directly instead of submitting an empty aurora frame. This is the
       * same call a pump's end_frame makes (process_events), just without the frame: it removes
       * every empty frame - and its staging-buffer unmap/map - from the path.
       *
       * MODE 2 sleeps 100 us between polls; MODE 3 spins (`_mm_pause`). The sleep is what the
       * first measurement caught: Windows' timer granularity made each 100 us sleep ~2.3 ms, so
       * two polls cost 4.6 ms - MORE than the pumps (3.2 ms). The GPU wait itself is ~1.8 ms, so
       * the poll loop has to be hot to measure it. Both are bounded to 40 ms so a run that cannot
       * deliver still falls back to the pumps. */
      if (!syncOnce) {
        aurora::gfx::gpu_synchronize();
        syncOnce = true;
      }
      aurora::webgpu::g_instance.ProcessEvents();
      if (g_pumpMode == 2) {
        std::this_thread::sleep_for(std::chrono::microseconds(100));
      } else {
        _mm_pause();
      }
      ++ticks;
      ++g_pumpTicks;
      continue;
    }
    if (g_pumpMode == 1 && ticks < 32) {
      /* Do not submit an empty aurora frame while waiting. Drain the render worker once (that
       * hands the fed frame's submission to the GPU) and then just poll: MapAsync was issued with
       * CallbackMode::AllowSpontaneous, so Dawn delivers the mapped payload from its own event
       * thread without needing an aurora frame boundary. If it does not arrive this way, the loop
       * falls through to the shipped pump path, so the picture can never be lost to the probe. */
      if (!syncOnce) {
        aurora::gfx::gpu_synchronize();
        syncOnce = true;
      }
      std::this_thread::sleep_for(std::chrono::microseconds(200));
      ++ticks;
      ++g_pumpTicks;
      continue;
    }
    const double tb = now_ms();
    if (!aurora_begin_frame()) break;
    boundary_end();
    const double pumpMs = now_ms() - tb;
    pumpSumMs += pumpMs;
    if (pumpMs > pumpMaxMs) pumpMaxMs = pumpMs;
    ++pumped;
    ++g_pumpEmptyFrames;
  }
  g_readbackPumps += pumped;
  g_liveRequested = GX_FALSE;
  ++g_readbackFail;
  if (g_pumpLog) {
    std::printf("[AuroraPump] call=%llu FAILED issueB=%llu nowB=%llu pumps=%u ticks=%u totalMs=%.3f "
                "mode=%d\n",
                (unsigned long long)g_readbackCalls, (unsigned long long)g_probeIssueBoundary,
                (unsigned long long)g_boundaries, pumped, ticks, now_ms() - tCall, g_pumpMode);
    std::fflush(stdout);
  }
  return 0;
}

TLS_LIVE_EXPORT int tls_aurora_live_readback(uint8_t* rgba, uint32_t cap, uint32_t* w, uint32_t* h) {
  /* A frame that threw must not present a half-fed aurora picture (see the C ABI note above). */
  if (g_frameFailed) {
    if (w) *w = 0;
    if (h) *h = 0;
    return 0;
  }
  try {
    return readback_impl(rgba, cap, w, h);
  } catch (const std::exception& e) {
    ++g_frameExceptions;
    g_frameFailed = true;
    std::printf("[AuroraLive] EXCEPTION in readback: %s - presenting the layer's frame\n", e.what());
    std::fflush(stdout);
  } catch (...) {
    ++g_frameExceptions;
    g_frameFailed = true;
    std::printf("[AuroraLive] EXCEPTION in readback: unknown type - presenting the layer's frame\n");
    std::fflush(stdout);
  }
  g_liveRequested = GX_FALSE;
  ++g_readbackFail;
  return 0;
}

TLS_LIVE_EXPORT void tls_aurora_live_shutdown(void) {  if (!g_liveInit) return;
  aurora_shutdown();
  g_liveInit = false;
}

/* Counters for the runner's memory sampler (5c.46 AP-BR): the leak hunt needs the pump count and
 * the failure count at the moment of death, not a log line per frame. */
TLS_LIVE_EXPORT void tls_aurora_live_stats(uint64_t* calls, uint64_t* fails, uint64_t* pumps,
                                           uint64_t* captures, uint64_t* rejected, uint32_t* fifoCap) {
  if (calls) *calls = g_readbackCalls;
  if (fails) *fails = g_readbackFail;
  if (pumps) *pumps = g_readbackPumps;
  if (captures) *captures = g_probeArmed;
  if (rejected) *rejected = g_captureRejected;
  if (fifoCap) *fifoCap = g_fifoCapMax;
}

}  // extern "C"
