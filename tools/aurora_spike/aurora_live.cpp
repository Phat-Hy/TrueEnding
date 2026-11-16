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

#include <filesystem>
#include <atomic>

/* AP-CB STAGE 2 (docs/STAGE2_PLAN.md): the D3D12 and D3D11 headers are here for the SHARED-TEXTURE
 * present path only - the DLL creates the ID3D12Resource that the runner's D3D11 device opens, so
 * both sides need the same DXGI/D3D vocabulary. windows.h comes first because initguid is not used
 * and the GUIDs below are `selectany` (guiddef.h), i.e. defined weakly in every TU that includes
 * d3d12.h - no duplicate-symbol risk against libd3d12.a. */
#include <windows.h>
#include <d3d12.h>
#include <dxgi1_4.h>

/* The EFB the picture comes from (`present_source()`, efb.hpp:16) and the device/queue the copy is
 * submitted on. Both are ordinary aurora internals; aurora_replay.cpp does not include them because
 * the harness never needed to look at the EFB texture itself. */
#include <gfx/efb.hpp>
/* gfx::queue_texture_copy() - the only legal way to write into a texture from the host side while
 * aurora's render worker owns the command list. See the measured notes in shared_begin_copy(). */
#include <gfx/recording.hpp>
#include <gx/fifo.hpp>
#include <webgpu/gpu.hpp>

#define main tls_aurora_replay_main_unused
#include "aurora_replay.cpp"
#undef main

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

/* ================================================================================================
 * AP-CB STAGE 2: THE PICTURE STAYS ON THE GPU (docs/STAGE2_PLAN.md).
 *
 * WHAT IT REPLACES. The present round-trips through the CPU: a probe EFB copy lands the picture in
 * guest MEM2, `AuroraReadbackCapturesGet` maps it back, the DLL de-tiles 640x448, and the runner
 * bilinearly resamples 921 600 pixels into a mapped staging texture. `TLS_PRESENT_SPLIT=1` measured
 * readback 5.2-31.5 ms + blit 11.7 ms per present (dossier 5j).
 *
 * WHAT IT DOES INSTEAD. One `ID3D12Resource` on its own D3D12 device, exported as an NT handle that
 * (a) dawn imports as a `SharedTextureMemory` via the pure-C `wgpuDeviceImportSharedTextureMemory`
 * and (b) the runner opens with `ID3D11Device1::OpenSharedResource1`. Per fed frame the DLL copies
 * the EFB's top 640x448 into that texture on dawn's own queue and closes a shared fence; the runner
 * waits on that fence and draws one full-screen quad. No Map, no readback, no CPU resample.
 *
 * WHY THE D3D12 DEVICE IS OURS AND NOT dawn's. `dawn::native::d3d12::GetD3D12Device` exists in the
 * prebuilt headers, but the prebuilt dawn package exports ONLY the WebGPU C ABI - its C++ entry
 * points are MSVC-mangled and unlinkable from this MinGW build (that is what fork patch 0001,
 * `AURORA_NO_DAWN_NATIVE_API`, already established). So the resource is created on a D3D12 device
 * this file makes itself, from the DEFAULT adapter - the same adapter `D3D11CreateDevice(NULL)`
 * picks in the runner - and dawn is handed a HANDLE, which is a C ABI.
 *
 * THE PROTOCOL (dawn's shared-texture contract, one writer, one reader):
 *   BeginAccess(initialized=1, fences=[sharedFence], signaledValues=[last end value])
 *     -> dawn's queue waits until our previous frame's write has completed
 *   copy EFB -> shared texture, submit on dawn's queue
 *   EndAccess(&state) -> state.signaledValues[0] is what dawn will have signaled when it is safe
 *     -> the value the runner must wait for
 *
 * EVERY FAILURE FALLS BACK TO THE CPU BLIT (docs/STAGE2_PLAN.md item 3): the shared path reports
 * "not this frame", the runner presents the readback picture, and the gate stays green. Nothing here
 * runs unless TLS_AURORA_SHARED=1.
 * ============================================================================== */

constexpr uint32_t kSharedW = 640;
/* THE SHARED TEXTURE IS THE EFB'S OWN SIZE (640x480), not the 640x448 the frame shows. Two reasons,
 * both measured: the render-pass path below draws the EFB 1:1, which is only an exact copy when the
 * two sizes agree; and the visible region is the guest's own copy region (srcY 0..447), so the
 * consumer simple scales its V coordinate by kSharedVisibleH/kSharedH and keeps reading rows 0..447.
 * The readback path this replaces reads exactly that region, so both paths hand the runner the same
 * 640x448 picture. */
constexpr uint32_t kSharedH = 480;
constexpr uint32_t kSharedVisibleH = 448;

/* THE THREE IIDs, SPELLED OUT. d3d12.h declares them with DEFINE_GUID, which without INITGUID is a
 * bare declaration (`EXTERN_C const GUID name;`) and the MinGW d3d12 import library does not ship the
 * definitions - measured: three undefined references at link. Including <initguid.h> instead would
 * make this TU define every d3d12/dxgi GUID strongly (and __declspec(selectany) is an MSVC spelling
 * GCC does not honour), so only the three that are actually used are defined here. */
const GUID kIidD3D12Device = {0x189819f1, 0x1db6, 0x4b57,
                              {0xbe, 0x54, 0x18, 0x21, 0x33, 0x9b, 0x85, 0xf7}};
const GUID kIidD3D12Resource = {0x696442be, 0xa72e, 0x4059,
                                {0xbc, 0x79, 0x5b, 0x5c, 0x98, 0x04, 0x0f, 0xad}};
const GUID kIidD3D12Fence = {0x0a753dcf, 0xc4d8, 0x4b91,
                             {0xad, 0xf6, 0xbe, 0x5a, 0x60, 0xd9, 0x5a, 0x76}};

ID3D12Device* g_d3d12 = nullptr;
/* THE PIPELINED PUBLISH (dossier §5z 7d, Land A). With TLS_AURORA_SHARED_PIPE=1 there are TWO shared
 * textures and they alternate per published frame, so the present can show the frame ONE OLDER than
 * the one just fed. That is what takes the frame's two dawn waits off the critical path: the submit
 * handshake (11.8 ms) is not asked about this frame at all, and the completion wait (10.4 ms) is for a
 * submission that had a whole guest frame to finish.
 *
 * OFF BY DEFAULT, and slot 1 is only CREATED when asked, so the shipped single-texture path
 * allocates, records and synchronises exactly what it always did. */
constexpr int kSharedSlots = 2;
int g_sharedSlots = 1;      /* 2 with the pipe (decided in shared_init), else 1 */
int g_sharedWriteSlot = 0;  /* the slot this frame's copy task writes */
ID3D12Resource* g_sharedRes[kSharedSlots] = {nullptr, nullptr};
ID3D12Fence* g_sharedD3D12Fence = nullptr;
HANDLE g_sharedTexHandle[kSharedSlots] = {nullptr, nullptr};
HANDLE g_sharedFenceHandle = nullptr;
wgpu::SharedTextureMemory g_sharedStm[kSharedSlots]{};
wgpu::SharedFence g_sharedFence{};
wgpu::Texture g_sharedTex[kSharedSlots]{};
/* The fence value the runner must wait for: the value dawn signaled at the END of the last frame it
 * copied, i.e. "the picture in the shared texture is frame N". 0 = nothing written yet. */
uint64_t g_sharedSignal = 0;
/* AP-CB Stage 2 completion signal. Dawn's own queue is asked when it has finished the submission that
 * carries this frame (see shared_end_copy) and the callback sets this event; the runner blocks on it
 * before it samples. An auto-reset event with strictly one outstanding frame, which is the shape of
 * this present path. */
HANDLE g_sharedEvent = nullptr;
uint64_t g_sharedCompletions = 0;
uint64_t g_sharedCopies = 0;
uint64_t g_sharedFails = 0;
uint64_t g_sharedUnsignaled = 0;
bool g_sharedThisFrame = false;
int g_sharedState = -1;   /* -1 untried, 0 unusable, 1 armed */
const char* g_sharedWhy = "not attempted";
/* The encoder-task path (aurora's published extension API - see shared_encoder_task). Declared here
 * because the registration happens inside shared_init, which is defined ABOVE the callbacks. */
aurora::gfx::EncoderTaskId g_sharedTask = aurora::gfx::InvalidEncoderTask;
uint64_t g_sharedTaskRuns = 0;
uint64_t g_sharedTaskRefused = 0;
/* THE HANDSHAKE. The encoder task runs on the render worker, so "the picture for this frame exists" is
 * a cross-thread fact and cannot be assumed the moment the task is pushed. Three counters make it
 * explicit: QUEUED (host, one per frame whose task was accepted), SUBMITTED (worker, incremented in
 * afterSubmit, i.e. the frame's command buffer is in the queue) and COMPLETED (worker, incremented by
 * the queue-work-done callback, i.e. the GPU has finished it). The consumer may sample when
 * COMPLETED >= QUEUED, which is exactly "this frame's copy has been executed". */
std::atomic<uint64_t> g_sharedQueued{0};
std::atomic<uint64_t> g_sharedSubsequent{0};
std::atomic<uint64_t> g_sharedDone{0};
/* THE FUTURE IS THE WAIT. dawn's completion CALLBACK is only dispatched when something processes the
 * instance's event queue, so waiting on a Win32 event that the callback sets arrives one frame late
 * (measured: 'did not finish frame 1 (completed 0)' on every frame). wgpuInstanceWaitAny blocks on
 * the same completion synchronously, which is what a present actually needs. */
WGPUFuture g_sharedFuture{};
std::atomic<bool> g_sharedFutureValid{false};
/* THE PIPE'S OWN HANDSHAKE (Land A, §5z 7d). g_pipeQueued counts the frames whose copy task was
 * ACCEPTED, and a frame's slot is its index & 1 - so the writes alternate strictly even when
 * push_encoder_task refuses a frame (a refused frame consumes no slot). Each accepted frame arms
 * g_pipeFuture[slot] in shared_after_submit, tagged with its own index in g_pipeFutureSeq[slot], so
 * "the picture of frame N is complete" is a question about a SPECIFIC future rather than about
 * whatever the render worker did last. */
bool g_sharedPipe = false;
uint64_t g_pipeQueued = 0;
WGPUFuture g_pipeFuture[kSharedSlots]{};
std::atomic<bool> g_pipeFutureValid[kSharedSlots]{{false}, {false}};
std::atomic<uint64_t> g_pipeFutureSeq[kSharedSlots]{{~0ull}, {~0ull}};
/* What the last tls_aurora_live_shared_pipe() call exposed, so the wait asks about THAT frame. */
int g_pipeExposedSlot = -1;
uint64_t g_pipeExposedSeq = ~0ull;

}  // namespace

extern "C" {

#if defined(_WIN32)
#define TLS_LIVE_EXPORT __declspec(dllexport)
#else
#define TLS_LIVE_EXPORT __attribute__((visibility("default")))
#endif

/* AP-CB Stage 2, forward-declared here because `frame_impl` (the feed) is defined above the shared
 * present's implementation and both must agree on language linkage - a `static` declaration outside
 * this block and a definition inside it would be two different functions. */
static bool shared_init();
static void shared_encoder_task(const aurora::gfx::EncoderTaskContext&, const wgpu::CommandEncoder&,
                              const void*, size_t, void*);
static void shared_after_submit(const aurora::gfx::EncoderTaskCompletionContext&, const void*, size_t,
                              void*);
static bool shared_begin_copy();
static bool shared_end_copy();

static int init_impl(uint32_t fb_w, uint32_t fb_h) {
  if (g_liveInit) return 1;
  g_statsOn = std::getenv("TLS_AURORA_STATS") != nullptr;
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
/* ================================================================================================
 * FEED SPLIT (2026-11-16): WHERE THE DLL'S PER-FRAME CPU GOES.
 *
 * The host's `[PresentSplit]` prices one number for "publish feed" (9-12 ms in the field) which is
 * `dirty_sync()` + everything inside `frame_impl()`. That is not small enough to act on: the frame
 * could be paying a full plane copy, a whole-stream re-translation, or aurora's own command encoding,
 * and the three have completely different fixes. This splits it, in the DLL, on the same
 * `TLS_PRESENT_SPLIT` switch the rest of the present instrumentation uses, and prints every 100 fed
 * frames. Inert without the variable.
 * ============================================================================================== */
struct FeedSplitTimes {
  double resync, rewrite, feed, push, end, endcopy;
  unsigned n;
};
static FeedSplitTimes g_feedSplit{};
/* The in-run interleaved A/B's per-arm totals (see the [AbToggle] block in frame_impl). */
static int g_abArm = 0;
static double g_abRewrite[2] = {0.0, 0.0}, g_abPush[2] = {0.0, 0.0};
static unsigned g_abRewriteN[2] = {0, 0}, g_abPushN[2] = {0, 0};
static unsigned long long g_abDraws[2] = {0, 0};
static unsigned g_abDrawsN[2] = {0, 0};
static int g_feedSplitOn = -1;
static double feed_qpc_ms(LARGE_INTEGER a, LARGE_INTEGER b) {
  static double f = 0.0;
  if (f <= 0.0) { LARGE_INTEGER q; QueryPerformanceFrequency(&q); f = (double)q.QuadPart; }
  return f > 0.0 ? (double)(b.QuadPart - a.QuadPart) * 1000.0 / f : 0.0;
}

static void frame_impl(const void* fifo, uint32_t len, int want_readback, int* draws_out,
                       int* rewritten_out) {
  if (!g_liveInit) return;
  if (g_feedSplitOn < 0) g_feedSplitOn = std::getenv("TLS_PRESENT_SPLIT") != nullptr ? 1 : 0;
  /* THE IN-RUN INTERLEAVED A/B (2026-11-16, third session, dossier §5z 16).
   *
   * This machine's contention moves a fixed workload by +-30 %, and it has now blocked every
   * two-run speed pair for a whole session (host_quiet.ps1 FAIL on every sample). An arm comparison
   * taken INSIDE one run does not need a quiet host: alternate the two settings every N fed frames,
   * accumulate each arm's phase times over the same alternating frames, and the drift lands equally
   * on both arms because the two arms sample the same scene phases in the same order.
   *
   * `TLS_AURORA_AB_TOGGLE=<N>` selects it; the arm toggles `g_arrayBaseCache` (the array-base
   * declaration cache), and BOTH arms are picture-identical on their own (§5z 13: gate PASS with the
   * flag on and off), so the alternation cannot change the picture - which is what makes it safe to
   * run at all. It forces the [FeedSplit] timers on, because those are the terms being compared.
   * The claim it supports is an IN-RUN COMPARISON, not a gate-verified absolute: state it that way. */
  {
    static int s_abN = -1;
    if (s_abN < 0) {
      const char* e = std::getenv("TLS_AURORA_AB_TOGGLE");
      s_abN = (e && *e) ? std::atoi(e) : 0;
      if (s_abN > 0) {
        g_feedSplitOn = 1;
        std::printf("[AbToggle] armed: alternating the array-base cache every %d fed frames, both arms "
                    "timed in the same run\n", s_abN);
        std::fflush(stdout);
      }
    }
    if (s_abN > 0) {
      /* `g_arrayBaseCache` / `g_dupDraws` are defined at global scope by the included
       * aurora_replay.cpp; a block-scope `extern` here would declare them inside this anonymous
       * namespace instead (measured: undefined reference at link). */
      g_abArm = static_cast<int>((g_feedSplit.n / static_cast<unsigned>(s_abN)) & 1u);
      /* WHICH KNOB THE A/B TURNS. `TLS_AURORA_AB_DUP=<n>` alternates the DEGENERATE-DRAW PROBE
       * (0 extra draws vs n), which is picture-identical and measures the per-DRAW cost; without it,
       * the arm turns the array-base cache (§5z 16). */
      static int s_dupN = -1;
      if (s_dupN < 0) {
        const char* d = std::getenv("TLS_AURORA_AB_DUP");
        s_dupN = (d && *d) ? std::atoi(d) : 0;
      }
      if (s_dupN > 0) {
        g_dupDraws = (g_abArm == 1) ? s_dupN : 0;
      } else {
        g_arrayBaseCache = g_abArm;   /* 0 = cache off (arm A), 1 = cache on (arm B) */
      }
    }
  }
  LARGE_INTEGER fs_a{{0}}, fs_b{{0}};
  /* The planes are a snapshot taken at tls_aurora_live_map(); make them live before this frame is
   * decoded, or every texture the guest wrote since is invisible (see THE SNAPSHOT PROBLEM). */
  if (g_feedSplitOn) QueryPerformanceCounter(&fs_a);
  resync_guest_planes();
  if (g_feedSplitOn) {
    QueryPerformanceCounter(&fs_b);
    g_feedSplit.resync += feed_qpc_ms(fs_a, fs_b);
    QueryPerformanceCounter(&fs_a);
  }
  if (draws_out) *draws_out = 0;
  if (rewritten_out) *rewritten_out = 0;
  /* AP-CB Stage 2: when the shared present is armed, the readback is not merely unneeded - it is the
   * 17-43 ms the stage exists to delete. The probe copy is skipped entirely for such a frame; if the
   * shared path then fails for this frame the runner presents the layer's own picture (never black),
   * and the next frame tries again. `shared_init()` is cached, so this is one int test per frame. */
  const bool shared = shared_init();
  g_sharedThisFrame = false;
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

    /* THE PER-FRAME TAP BOUNDARY (2026-11-16, dossier §5z 27p). The host hands us the bytes the
     * guest wrote during ONE frame, but the GX FIFO is a continuous stream: a draw's vertex payload
     * is allowed to cross the frame end. rewrite_frame() used to report that as an adapter failure,
     * this function skipped feed_fifo for the frame, and the NEXT frame then began with the tail of
     * that draw, read as opcodes ("unknown opcode 0x42 at offset 0"; on the ledge rock's left branch
     * the same tail reached aurora's parser as primitive 0xC0 and aborted the process).
     *
     * A split is not an error: the bytes from `consumed` to the end are the unfinished command.
     * Carry them, rewrite and feed the complete prefix, and prepend them to the next frame's input.
     * Each byte is then rewritten exactly once, and g_liveState advances only over the prefix. */
    static std::vector<uint8_t> s_carry;
    std::vector<uint8_t> joined;
    const uint8_t* stream = static_cast<const uint8_t*>(fifo);
    uint32_t stream_len = len;
    if (!s_carry.empty()) {
      joined.reserve(s_carry.size() + len);
      joined.insert(joined.end(), s_carry.begin(), s_carry.end());
      joined.insert(joined.end(), static_cast<const uint8_t*>(fifo),
                    static_cast<const uint8_t*>(fifo) + len);
      stream = joined.data();
      stream_len = static_cast<uint32_t>(joined.size());
      s_carry.clear();
    }
    if (!rewrite_frame(stream, stream_len, 0, stream_len, g_liveState,
                       g_liveRewritten, copies, consumed, err)) {
      const bool split = consumed > 0 && consumed < stream_len &&
                         (err.find("crosses the frame end") != std::string::npos ||
                          err.find("truncated") != std::string::npos);
      if (!split) {
        std::printf("[AuroraLive] adapter failed: %s\n", err.c_str());
        std::fflush(stdout);
      } else {
        s_carry.assign(stream + consumed, stream + stream_len);
        if (!g_liveRewritten.empty()) {
          feed_fifo(g_liveRewritten.data(), static_cast<uint32_t>(g_liveRewritten.size()));
          if (draws_out) *draws_out = static_cast<int>(g_draws - drawsBefore);
          if (rewritten_out) *rewritten_out = static_cast<int>(copies);
        }
        static int s_split_logs = 0;
        if (++s_split_logs <= 5) {
          std::printf("[AuroraLive] tap-boundary split: carried %u of %u bytes (%s)\n",
                      static_cast<unsigned>(s_carry.size()), stream_len, err.c_str());
          std::fflush(stdout);
        }
      }
    } else {
      if (g_feedSplitOn) {
        QueryPerformanceCounter(&fs_b);
        g_feedSplit.rewrite += feed_qpc_ms(fs_a, fs_b);
        g_abRewrite[g_abArm] += feed_qpc_ms(fs_a, fs_b);
        g_abRewriteN[g_abArm]++;
        QueryPerformanceCounter(&fs_a);
      }
      feed_fifo(g_liveRewritten.data(), static_cast<uint32_t>(g_liveRewritten.size()));
      if (g_feedSplitOn) {
        QueryPerformanceCounter(&fs_b);
        g_feedSplit.feed += feed_qpc_ms(fs_a, fs_b);
        QueryPerformanceCounter(&fs_a);
      }
      if (draws_out) *draws_out = static_cast<int>(g_draws - drawsBefore);
      /* The A/B's normaliser: how many draws each arm actually fed (§5z 18). */
      g_abDraws[g_abArm] += g_frameDraws;
      g_abDrawsN[g_abArm]++;
      if (rewritten_out) *rewritten_out = static_cast<int>(copies);
      if (consumed != stream_len) std::printf("[AuroraLive] adapter consumed %u of %u bytes\n", consumed, stream_len);
    }
  }
  if (want_readback && !shared) {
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
  if (g_feedSplitOn) QueryPerformanceCounter(&fs_a);
  const bool shared_copy = (want_readback && shared) ? shared_begin_copy() : false;
  if (g_feedSplitOn) {
    QueryPerformanceCounter(&fs_b);
    g_feedSplit.push += feed_qpc_ms(fs_a, fs_b);
        g_abPush[g_abArm] += feed_qpc_ms(fs_a, fs_b);
        g_abPushN[g_abArm]++;
    QueryPerformanceCounter(&fs_a);
  }
  aurora_end_frame();
  if (g_feedSplitOn) {
    QueryPerformanceCounter(&fs_b);
    g_feedSplit.end += feed_qpc_ms(fs_a, fs_b);
    QueryPerformanceCounter(&fs_a);
  }
  /* AP-CB Stage 2: EndAccess after the submit that carries the copy (see the block that defines
   * shared_begin_copy/shared_end_copy). */
  if (shared_copy) shared_end_copy();
  if (g_feedSplitOn) {
    QueryPerformanceCounter(&fs_b);
    g_feedSplit.endcopy += feed_qpc_ms(fs_a, fs_b);
    g_feedSplit.n++;
    if ((g_feedSplit.n % 100) == 0) {
      const double n = (double)g_feedSplit.n;
      std::printf("[FeedSplit] %.2f ms/frame: resync %.2f, rewrite %.2f, feed %.2f, push %.2f, "
                  "end_frame %.2f, end_copy %.2f (mean of %u fed frames)\n",
                  (g_feedSplit.resync + g_feedSplit.rewrite + g_feedSplit.feed + g_feedSplit.push +
                   g_feedSplit.end + g_feedSplit.endcopy) / n,
                  g_feedSplit.resync / n, g_feedSplit.rewrite / n, g_feedSplit.feed / n,
                  g_feedSplit.push / n, g_feedSplit.end / n, g_feedSplit.endcopy / n, g_feedSplit.n);
      if (g_abRewriteN[0] + g_abRewriteN[1] > 0) {
        std::printf("[AbToggle] arm A: rewrite %.2f ms, push %.2f ms, %.0f draw(s)/frame (n=%u) | "
                    "arm B: rewrite %.2f ms, push %.2f ms, %.0f draw(s)/frame (n=%u)\n",
                    g_abRewriteN[0] ? g_abRewrite[0] / g_abRewriteN[0] : 0.0,
                    g_abPushN[0] ? g_abPush[0] / g_abPushN[0] : 0.0,
                    g_abDrawsN[0] ? (double)g_abDraws[0] / g_abDrawsN[0] : 0.0, g_abRewriteN[0],
                    g_abRewriteN[1] ? g_abRewrite[1] / g_abRewriteN[1] : 0.0,
                    g_abPushN[1] ? g_abPush[1] / g_abPushN[1] : 0.0,
                    g_abDrawsN[1] ? (double)g_abDraws[1] / g_abDrawsN[1] : 0.0, g_abRewriteN[1]);
        std::fflush(stdout);
        g_abRewrite[0] = g_abRewrite[1] = g_abPush[0] = g_abPush[1] = 0.0;
        g_abRewriteN[0] = g_abRewriteN[1] = g_abPushN[0] = g_abPushN[1] = 0;
        g_abDraws[0] = g_abDraws[1] = 0;
        g_abDrawsN[0] = g_abDrawsN[1] = 0;
      }
      std::fflush(stdout);
      g_feedSplit = FeedSplitTimes{};
    }
  }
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
    std::printf("[AuroraLive] stats: readback calls=%llu fail=%llu pumps=%llu (%.2f/call) captures=%llu rejected=%llu exceptions=%llu fifoCap=%u (%.2f MB) maxFeed=%u\n",
                (unsigned long long)g_readbackCalls, (unsigned long long)g_readbackFail,
                (unsigned long long)g_readbackPumps,
                static_cast<double>(g_readbackPumps) / static_cast<double>(g_readbackCalls),
                (unsigned long long)g_probeArmed, (unsigned long long)g_captureRejected,
                (unsigned long long)g_frameExceptions,
                g_fifoCapMax, static_cast<double>(g_fifoCapMax) / (1024.0 * 1024.0), g_feedMax);
    std::fflush(stdout);
  }
  uint32_t pumped = 0;
  for (int i = 0; i < 24; ++i) {
    if (g_liveRequested) {
      AuroraReadbackDest dest{g_probeKey, g_probePayload.data(),
                              static_cast<uint32_t>(g_probePayload.size()), GX_FALSE};
      if (AuroraReadbackGet(g_liveStream, &dest, 1) == GX_TRUE && dest.found == GX_TRUE) {
        /* De-tile with the harness's layout: per 64-byte 4x4 tile, 32 bytes of (A,R) pairs then
         * 32 bytes of (G,B) pairs, tiles row-major (write_probe_ppm in aurora_replay.cpp). */
        if (cap < need) return 0;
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
        if (w) *w = kProbeCopyW;
        if (h) *h = kProbeCopyH;
        /* Consumed: the next request must issue its own capture (5c.46 AP-BI). */
        g_liveRequested = GX_FALSE;
        g_readbackPumps += pumped;
        return static_cast<int>(need);
      }
    }
    if (!aurora_begin_frame()) break;
    aurora_end_frame();
    ++pumped;
  }
  g_readbackPumps += pumped;
  g_liveRequested = GX_FALSE;
  ++g_readbackFail;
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

/* ================================================================================================
 * The shared-texture present (AP-CB Stage 2). See the state block above for what it replaces.
 * ============================================================================== */
static void shared_log(const char* what, long code) {
  std::printf("[AuroraShared] %s (0x%08lX) - the CPU blit presents this run\n", what,
              (unsigned long)code);
  std::fflush(stdout);
}

static void shared_give_up(const char* why) {
  g_sharedState = 0;
  g_sharedWhy = why;
  std::printf("[AuroraShared] shared present UNAVAILABLE: %s - the CPU blit presents\n", why);
  std::fflush(stdout);
}

static bool shared_init() {
  if (g_sharedState >= 0) return g_sharedState == 1;
  g_sharedState = 0;
  /* DEFAULT ON (AP-CB): the shared present is verified within +/-1 LSB against the CPU blit and it is
   * materially faster, so it is the shipped path. `TLS_AURORA_SHARED=0` is the only way to disable it,
   * and it is also what the gate sets to measure the CPU blit side of a comparison. */
  {
    const char* sharedEnv = std::getenv("TLS_AURORA_SHARED");
    if (sharedEnv != nullptr && sharedEnv[0] == '0') {
      g_sharedWhy = "TLS_AURORA_SHARED=0";
      return false;
    }
  }
  /* LAND A (§5z 7d): the pipelined publish. Read BEFORE anything is created, because the pipe needs
   * two shared textures and the shipped path must keep creating exactly one. */
  {
    /* DEFAULT ON (2026-11-16, the owner's decision, dossier §5z 19). Both halves of this handoff read
     * this variable - the host decides whether to CALL the pipe, the DLL decides how many shared
     * textures to arm - so flipping only one of them arms one slot and the pipe export then returns 0
     * (measured: the gate fell back to the layer's frame and produced the no-aurora hashes). They flip
     * together. `TLS_AURORA_SHARED_PIPE=0` restores the single-texture path on both sides. */
    const char* pipeEnv = std::getenv("TLS_AURORA_SHARED_PIPE");
    g_sharedPipe = !(pipeEnv != nullptr && pipeEnv[0] == '0');
    g_sharedSlots = g_sharedPipe ? kSharedSlots : 1;
  }
  if (!g_liveInit || !aurora::webgpu::g_device) {
    g_sharedWhy = "no wgpu device";
    return false;
  }
  /* THE D3D12 DEVICE. `nullptr` = the default adapter, which is the adapter D3D11CreateDevice(NULL)
   * picks in the runner (that is the one fact the whole handoff turns on: both sides must be on the
   * same adapter or OpenSharedResource1 fails outright). The LUID is printed so a mismatch is a
   * number in the log rather than a mystery. */
  HRESULT hr = D3D12CreateDevice(nullptr, D3D_FEATURE_LEVEL_11_0, kIidD3D12Device,
                                 (void**)&g_d3d12);
  if (FAILED(hr) || !g_d3d12) {
    shared_log("D3D12CreateDevice failed", hr);
    shared_give_up("no D3D12 device");
    return false;
  }
  {
    LUID luid{};
    g_d3d12->GetAdapterLuid(&luid); /* returns void in the D3D12 ABI */
    std::printf("[AuroraShared] D3D12 device on adapter LUID %08lX:%08lX\n",
                (unsigned long)luid.HighPart, (unsigned long)luid.LowPart);
    std::fflush(stdout);
  }

  D3D12_HEAP_PROPERTIES heap{};
  heap.Type = D3D12_HEAP_TYPE_DEFAULT;
  heap.CPUPageProperty = D3D12_CPU_PAGE_PROPERTY_UNKNOWN;
  heap.MemoryPoolPreference = D3D12_MEMORY_POOL_UNKNOWN;
  heap.CreationNodeMask = 1;
  heap.VisibleNodeMask = 1;

  D3D12_RESOURCE_DESC rd{};
  rd.Dimension = D3D12_RESOURCE_DIMENSION_TEXTURE2D;
  rd.Alignment = 0;
  rd.Width = kSharedW;
  rd.Height = kSharedH;
  rd.DepthOrArraySize = 1;
  rd.MipLevels = 1;
  rd.Format = DXGI_FORMAT_R8G8B8A8_UNORM;
  rd.SampleDesc.Count = 1;
  rd.SampleDesc.Quality = 0;
  rd.Layout = D3D12_TEXTURE_LAYOUT_UNKNOWN;
  /* ALLOW_SIMULTANEOUS_ACCESS IS MANDATORY, not a choice: dawn rejects the import outright without it
   * - measured, 'Resource did not have D3D12_RESOURCE_FLAG_ALLOW_SIMULTANEOUS_ACCESS flag'.
   * TLS_AURORA_SHARED_MINFLAGS=1 drops the other two, because D3D12 restricts what a UAV-capable
   * simultaneous-access resource may do and this stage only ever copies into it.
   * D3D12's equivalent of D3D11's MISC_SHARED_NTHANDLE is the D3D12_HEAP_FLAG_SHARED heap flag below. */
  rd.Flags = D3D12_RESOURCE_FLAG_ALLOW_SIMULTANEOUS_ACCESS;
  if (std::getenv("TLS_AURORA_SHARED_MINFLAGS") == nullptr) {
    rd.Flags |= D3D12_RESOURCE_FLAG_ALLOW_RENDER_TARGET | D3D12_RESOURCE_FLAG_ALLOW_UNORDERED_ACCESS;
  }

  /* ONE TEXTURE, OR TWO WITH THE PIPE (Land A). Everything about a slot - the resource, its NT
   * handle, the dawn import and the wgpu texture - is created per slot here and never afterwards, so
   * the runner can cache the D3D11 objects it opens from these handles for the process lifetime. */
  for (int s = 0; s < g_sharedSlots; ++s) {
    hr = g_d3d12->CreateCommittedResource(&heap, D3D12_HEAP_FLAG_SHARED, &rd,
                                          D3D12_RESOURCE_STATE_COMMON, nullptr, kIidD3D12Resource,
                                          (void**)&g_sharedRes[s]);
    if (FAILED(hr) || !g_sharedRes[s]) {
      shared_log("CreateCommittedResource failed", hr);
      shared_give_up("no shared resource");
      return false;
    }
    hr = g_d3d12->CreateSharedHandle((ID3D12DeviceChild*)g_sharedRes[s], nullptr, GENERIC_ALL, nullptr,
                                     &g_sharedTexHandle[s]);
    if (FAILED(hr) || !g_sharedTexHandle[s]) {
      shared_log("CreateSharedHandle(texture) failed", hr);
      shared_give_up("no texture NT handle");
      return false;
    }
  }

  /* THE FENCE. Created with D3D12_FENCE_FLAG_SHARED so both APIs can open the same NT handle: dawn
   * signals it at EndAccess, the runner waits on it before sampling. */
  hr = g_d3d12->CreateFence(0, D3D12_FENCE_FLAG_SHARED, kIidD3D12Fence, (void**)&g_sharedD3D12Fence);
  if (FAILED(hr) || !g_sharedD3D12Fence) {
    shared_log("CreateFence failed", hr);
    shared_give_up("no shared fence");
    return false;
  }
  hr = g_d3d12->CreateSharedHandle(g_sharedD3D12Fence, nullptr, GENERIC_ALL, nullptr,
                                   &g_sharedFenceHandle);
  if (FAILED(hr) || !g_sharedFenceHandle) {
    shared_log("CreateSharedHandle(fence) failed", hr);
    shared_give_up("no fence NT handle");
    return false;
  }

  /* DAWN IMPORTS BOTH BY HANDLE - a C ABI, which is exactly why the resource is created outside
   * dawn (see the header comment). */
  for (int s = 0; s < g_sharedSlots; ++s) {
    wgpu::SharedTextureMemoryDXGISharedHandleDescriptor texChain{};
    texChain.handle = (void*)g_sharedTexHandle[s];
    texChain.useKeyedMutex = false;
    wgpu::SharedTextureMemoryDescriptor stmDesc{};
    stmDesc.nextInChain = &texChain;
    const WGPUSharedTextureMemoryDescriptor& cDesc = stmDesc;
    WGPUSharedTextureMemory raw = wgpuDeviceImportSharedTextureMemory(
        aurora::webgpu::g_device.Get(), &cDesc);
    if (!raw) {
      shared_give_up("wgpuDeviceImportSharedTextureMemory returned null");
      return false;
    }
    g_sharedStm[s] = wgpu::SharedTextureMemory(raw); /* addrefs */
    wgpuSharedTextureMemoryRelease(raw);             /* drop the import reference */
  }
  {
    wgpu::SharedFenceDXGISharedHandleDescriptor fenceChain{};
    fenceChain.handle = (void*)g_sharedFenceHandle;
    wgpu::SharedFenceDescriptor fenceDesc{};
    fenceDesc.nextInChain = &fenceChain;
    const WGPUSharedFenceDescriptor& cDesc = fenceDesc;
    WGPUSharedFence raw = wgpuDeviceImportSharedFence(aurora::webgpu::g_device.Get(), &cDesc);
    if (!raw) {
      shared_give_up("wgpuDeviceImportSharedFence returned null");
      return false;
    }
    g_sharedFence = wgpu::SharedFence(raw);
    wgpuSharedFenceRelease(raw);
  }

  /* The wgpu texture dawn hands out for the memory. The usage is what the frame copy needs; dawn
   * validates it against the resource it just opened.
   *
   * TWO DIAGNOSTIC VARIANTS, because the fault is inside dawn's own D3D12 shared-texture code and the
   * only things this file controls are the descriptor and the resource flags - so they are the two
   * suspects worth eliminating before blaming the copy itself:
   *   TLS_AURORA_SHARED_NODESC=1  pass nullptr, i.e. let dawn derive the descriptor from the memory's
   *                               own SharedTextureMemoryProperties instead of dictating a usage set
   *   TLS_AURORA_SHARED_MINFLAGS=1 create the resource with ONLY ALLOW_SIMULTANEOUS_ACCESS (no
   *                               RENDER_TARGET, no UNORDERED_ACCESS) - D3D12 has restrictions on
   *                               UAV-capable simultaneous-access resources */
  for (int s = 0; s < g_sharedSlots; ++s) {
    wgpu::TextureDescriptor td{};
    td.usage = wgpu::TextureUsage::CopySrc | wgpu::TextureUsage::CopyDst |
               wgpu::TextureUsage::TextureBinding;
    td.dimension = wgpu::TextureDimension::e2D;
    td.size = {kSharedW, kSharedH, 1};
    td.format = wgpu::TextureFormat::RGBA8Unorm;
    td.mipLevelCount = 1;
    td.sampleCount = 1;
    const bool useOwnDesc = std::getenv("TLS_AURORA_SHARED_NODESC") == nullptr;
    g_sharedTex[s] = g_sharedStm[s].CreateTexture(useOwnDesc ? &td : nullptr);
    if (g_sharedTex[s]) {
      wgpu::SharedTextureMemoryProperties props{};
      if (g_sharedStm[s].GetProperties(&props) == wgpu::Status::Success) {
        std::printf("[AuroraShared] shared memory properties (slot %d): %ux%u format %d usage 0x%08X\n",
                    s, props.size.width, props.size.height, (int)props.format, (unsigned)props.usage);
        std::fflush(stdout);
      }
    }
    if (!g_sharedTex[s]) {
      shared_give_up("SharedTextureMemory::CreateTexture returned null");
      return false;
    }
  }

  /* Register the encoder task ONCE. aurora's own description of this callback is the contract this
   * stage needed all along (see the block above shared_encoder_task). */
  {
    aurora::gfx::EncoderTaskDescriptor desc{};
    desc.label = "TLS shared present";
    desc.callback = &shared_encoder_task;
    desc.afterSubmit = &shared_after_submit;
    g_sharedTask = aurora::gfx::register_encoder_task_type(desc);
    if (g_sharedTask == aurora::gfx::InvalidEncoderTask) {
      shared_give_up("register_encoder_task_type failed");
      return false;
    }
    std::printf("[AuroraShared] encoder task registered (id %llu)\n",
                (unsigned long long)g_sharedTask);
    std::fflush(stdout);
  }

  g_sharedEvent = CreateEventA(nullptr, FALSE, FALSE, nullptr);
  if (!g_sharedEvent) {
    shared_give_up("no completion event");
    return false;
  }
  std::printf("[AuroraShared] event armed (%d slot(s)%s)\n", g_sharedSlots,
              g_sharedPipe ? ", PIPELINED" : "");
  std::fflush(stdout);

  g_sharedState = 1;
  g_sharedWhy = "armed";
  std::printf("[AuroraShared] ARMED: %d shared texture(s) %ux%u RGBA8 (slot 0 handle %p) + shared "
              "fence (handle %p); the present is now GPU-to-GPU%s\n",
              g_sharedSlots, (unsigned)kSharedW, (unsigned)kSharedH, (void*)g_sharedTexHandle[0],
              (void*)g_sharedFenceHandle,
              g_sharedPipe ? " [PIPELINED: the present shows the previous published frame]" : "");
  if (g_sharedSlots > 1) {
    std::printf("[AuroraShared] pipe: slot 1 handle %p\n", (void*)g_sharedTexHandle[1]);
  }
  std::fflush(stdout);
  return true;
}

/* ================================================================================================
 * WRITING THE PICTURE INTO THE SHARED TEXTURE - two calls, because it does not fit in one.
 *
 * WHAT WAS MEASURED, in this order; each line cost one build+run, and the full table is in
 * docs/STAGE2_PLAN.md §Outcome (logs_ap/st2_*.log):
 *   1. `ID3D12Device::OpenSharedHandle` + `SharedTextureMemory` + `CreateTexture`: 400 frames, exit 0.
 *      The import itself is sound, and the runner's `OpenSharedResource1` on the same handle succeeds
 *      (640x480, DXGI format 28) - so the two devices share an adapter.
 *   2. `BeginAccess`/`EndAccess` around an EMPTY frame: 400 frames, exit 0.
 *   3. `CopyTextureToTexture` queued through aurora's own recorder, never drained: 400 frames, exit 0.
 *   4. **The same copy, drained: access violation inside `webgpu_dawn.dll`.** The write is what faults.
 *   5. `EndAccess` after a real write (four variants): access violation, same site.
 *   6. The write through a `wgpu::CommandEncoder` this file creates: device lost,
 *      `D3D12 closing pending command list failed with E_FAIL` - aurora's render worker owns the
 *      backend's single pending command list, so only `gfx::queue_texture_copy()` is legal.
 *
 * SO THIS FILE IS AS FAR AS THE STAGE GETS on this dawn build: the resource, the handles, the import,
 * the copy and the completion signal all work, and dawn faults in its own shared-texture write/release
 * path. Dawn is a prebuilt MSVC DLL with no source in this checkout, which is why the remaining routes
 * are "a recorded render pass" and "build dawn from source" rather than a patch here.
 *
 * The two calls exist for a mechanical reason: `queue_texture_copy` records into the CURRENT frame, so
 * it must run between `aurora_begin_frame()` and `aurora_end_frame()`, while the completion signal is
 * only meaningful AFTER the submit. Diagnostics, all inert unless set:
 *   TLS_AURORA_SHARED_IMPORT_ONLY=1  stop after the import + CreateTexture
 *   TLS_AURORA_SHARED_NO_COPY=1      skip the write, keep the signal
 * ============================================================================== */
static bool g_sharedPending = false;

static bool shared_same_size() {
  /* WHICH TEXTURE THE PICTURE IS. `efb::State::present_source()` (efb.hpp:16) is
   * `layout.sampleCount > 1 ? resolvedColor : color`, and the live config forces `msaa = 1`, so it is
   * `color` - which efb.cpp:157 sets to `webgpu::g_frameBuffer` itself. Using the global directly is
   * therefore the same texture without copying a State; the size check keeps the assumption honest
   * if the resolution policy ever changes. */
  const auto& source = aurora::webgpu::g_frameBuffer;
  if (source.texture && source.size.width == kSharedW && source.size.height == kSharedH) return true;
  if (g_sharedFails++ < 4) {
    std::printf("[AuroraShared] EFB %ux%u is not %ux%u - falling back\n", source.size.width,
                source.size.height, kSharedW, kSharedH);
    std::fflush(stdout);
  }
  return false;
}

/* ================================================================================================
 * THE ENCODER TASK - aurora's PUBLISHED extension point, and the way this should have been written
 * from the start.
 *
 * `aurora/gfx.hpp` documents `register_encoder_task_type` + `push_encoder_task`:
 *
 *   "Invoked on the render worker thread with the frame's command encoder, positioned between two
 *    render passes. The callback may begin/end compute passes and record copies on the encoder ..."
 *   "... after the frame command buffer containing the encoder task has been submitted."
 *
 * That is exactly this stage's shape: a copy recorded on the frame's own encoder (so no second
 * encoder, no device-lost) and a hook that runs after the submit (so BeginAccess/EndAccess and the
 * completion signal land in the right order). Everything below uses it; the earlier host-side
 * attempts are kept only behind `TLS_AURORA_SHARED_QTCOPY=1` because their failures are measurements.
 * ============================================================================== */
static void on_queue_work_done(WGPUQueueWorkDoneStatus status, WGPUStringView message, void* u1, void* u2);

/* The slot and frame index an encoder task carries. Two words, well inside InlineDrawPayloadSize. */
struct SharedTaskPayload {
  uint32_t slot;
  uint32_t seq;
};
static uint32_t payload_slot(const void* payload, size_t size) {
  if (!payload || size < sizeof(SharedTaskPayload)) return 0;
  const uint32_t slot = static_cast<const SharedTaskPayload*>(payload)->slot;
  return slot < static_cast<uint32_t>(kSharedSlots) ? slot : 0u;
}

/* Runs on the render worker thread, with the frame's encoder, between render passes. */
static void shared_encoder_task(const aurora::gfx::EncoderTaskContext& ctx,
                                const wgpu::CommandEncoder& cmd, const void* payload,
                                size_t payloadSize, void* /*userdata*/) {
  const int slot = static_cast<int>(payload_slot(payload, payloadSize));
  if (!g_sharedTex[slot]) return;
  const auto& source = aurora::webgpu::g_frameBuffer;
  if (!source.texture) return;
  wgpu::TexelCopyTextureInfo src{};
  src.texture = source.texture;
  src.origin = {0, 0, 0};
  src.aspect = wgpu::TextureAspect::All;
  wgpu::TexelCopyTextureInfo dst{};
  dst.texture = g_sharedTex[slot];
  dst.origin = {0, 0, 0};
  dst.aspect = wgpu::TextureAspect::All;
  const wgpu::Extent3D extent{kSharedW, kSharedH, 1};
  cmd.CopyTextureToTexture(&src, &dst, &extent);
  g_sharedTaskRuns++;
}

/* Runs on the render worker AFTER the frame command buffer has been submitted. */
static void shared_after_submit(const aurora::gfx::EncoderTaskCompletionContext& ctx,
                                const void* payload, size_t payloadSize,
                                void* /*userdata*/) {
  /* Ask dawn when the queue has finished, as a FUTURE we can block on rather than a callback that is
   * only dispatched on the next event-queue tick (see the g_sharedFuture note above). */
  WGPUQueueWorkDoneCallbackInfo info{};
  info.mode = WGPUCallbackMode_WaitAnyOnly;
  info.callback = &on_queue_work_done;
  const WGPUFuture future = wgpuQueueOnSubmittedWorkDone(ctx.queue.Get(), info);
  g_sharedFuture = future;
  g_sharedFutureValid.store(true);
  /* THE PIPE'S PER-SLOT FUTURE (Land A). The frame's own index goes with it, so a wait can prove it
   * is asking about the frame it exposed and not about whichever slot the worker touched last. Order
   * matters: the future is stored before its tag, so a reader that matches the tag sees a future. */
  if (g_sharedPipe) {
    const int slot = static_cast<int>(payload_slot(payload, payloadSize));
    const uint32_t seq = (payload && payloadSize >= sizeof(SharedTaskPayload))
                             ? static_cast<const SharedTaskPayload*>(payload)->seq : 0u;
    if (g_sharedTex[slot]) {
      g_pipeFuture[slot] = future;
      g_pipeFutureValid[slot].store(true);
      g_pipeFutureSeq[slot].store(seq);
    }
  }
  g_sharedCopies++;
  /* SUBMITTED, not completed: the command buffer is in the queue, and tls_aurora_live_shared_wait
   * blocks on this future until the GPU has executed it. */
  ++g_sharedSubsequent;
}

/* Called between aurora_begin_frame() and aurora_end_frame(), while the EFB pass is open. */
static bool shared_begin_copy() {
  if (!shared_init() || !g_sharedTex[0]) return false;
  if (!shared_same_size()) return false;
  if (std::getenv("TLS_AURORA_SHARED_IMPORT_ONLY") != nullptr) return false;
  static const bool noWrite = std::getenv("TLS_AURORA_SHARED_NO_COPY") != nullptr;
  static const bool oldCopyPath = std::getenv("TLS_AURORA_SHARED_QTCOPY") != nullptr;

  if (oldCopyPath) {
    /* The FIRST write attempted: a copy queued through the recorder's texture-copy op list. Kept only
     * so its failure (access violation inside webgpu_dawn.dll) stays re-measurable. */
    if (!noWrite) {
      const auto& source = aurora::webgpu::g_frameBuffer;
      wgpu::TexelCopyTextureInfo src{};
      src.texture = source.texture;
      src.origin = {0, 0, 0};
      src.aspect = wgpu::TextureAspect::All;
      wgpu::TexelCopyTextureInfo dst{};
      dst.texture = g_sharedTex[0];
      dst.origin = {0, 0, 0};
      dst.aspect = wgpu::TextureAspect::All;
      const wgpu::Extent3D extent{kSharedW, kSharedH, 1};
      aurora::gfx::queue_texture_copy(src, dst, extent);
    }
    g_sharedPending = true;
    return true;
  }

  /* THE PUBLISHED PATH. push_encoder_task seals the EFB pass, records the task, and resumes on a pass
   * that loads the existing contents - so it is safe to call mid-frame. It refuses outside an active
   * pass, which is counted rather than asserted: a frame with no draws has no pass to seal. */
  if (noWrite) return false;
  if (g_sharedTask == aurora::gfx::InvalidEncoderTask) return false;
  /* TLS_AURORA_SHARED_DRAIN=1 (2026-11-15, dossier §5v): process THIS frame's commands BEFORE sealing
   * its pass.
   *
   * WHY THIS EXISTS. `feed_fifo()` only APPENDS the frame's bytes to aurora's FIFO
   * (gx/fifo.hpp: `write_data_grow` "grows internal buffer then appends data"); the GX parser that
   * records the draws runs on a worker thread and is synchronised at `publish()`/`drain()`/
   * `end_frame()`. `shared_begin_copy()` runs BETWEEN the feed and `aurora_end_frame()`, so at the
   * moment it seals the EFB pass that pass may contain none of the frame's draws: the copy can be
   * recording the EFB as it stood at the END OF THE PREVIOUS FRAME. That is invisible at the gate's
   * static frames (a one-frame-stale picture in a static scene hashes the same) and it would explain
   * a shared present that goes black whenever the picture it is copying is not already there.
   * publish()+drain() is the documented way to make the frame's commands available and processed;
   * this switch does exactly that and nothing else, so "does the copy see this frame?" becomes a
   * measurement instead of an argument. */
  {
    static int s_drain = -1;
    if (s_drain < 0) s_drain = std::getenv("TLS_AURORA_SHARED_DRAIN") != nullptr ? 1 : 0;
    if (s_drain) {
      aurora::gx::fifo::publish();
      aurora::gx::fifo::drain();
    }
  }
  /* WHICH SLOT THIS FRAME WRITES (Land A). Without the pipe it is always slot 0 - the shipped path,
   * unchanged. With it the slot is the frame's index & 1, so consecutive frames alternate and the
   * present can show the one before this one. A refused push consumes no index, which keeps the
   * alternation strict. */
  g_sharedWriteSlot = g_sharedPipe ? static_cast<int>(g_pipeQueued & 1u) : 0;
  const SharedTaskPayload payload{static_cast<uint32_t>(g_sharedWriteSlot),
                                  static_cast<uint32_t>(g_pipeQueued)};
  if (!aurora::gfx::push_encoder_task(g_sharedTask, &payload, sizeof(payload))) {
    if (g_sharedTaskRefused++ < 4) {
      std::printf("[AuroraShared] push_encoder_task refused (no open pass?) - %llu so far\n",
                  (unsigned long long)g_sharedTaskRefused);
      std::fflush(stdout);
    }
    return false;
  }
  ++g_sharedQueued;
  ++g_pipeQueued;
  return true;
}

/* AP-CB Stage 2's completion signal.
 *
 * NO `EndAccess`. That is the call that faults inside webgpu_dawn.dll once a frame has actually been
 * written into a shared texture, and it is unavoidable with dawn's fence-based model: the import
 * REQUIRES `D3D12_RESOURCE_FLAG_ALLOW_SIMULTANEOUS_ACCESS` (measured - without the flag dawn rejects
 * the import outright: "Resource did not have D3D12_RESOURCE_FLAG_ALLOW_SIMULTANEOUS_ACCESS flag"),
 * and with it the release path faults.
 *
 * What replaces it is a stronger, simpler guarantee: dawn is asked directly when the queue has
 * finished the submission that carries this frame, and the answer arrives on a callback that sets a
 * Win32 event. That is the whole queue draining, not a fence value, so it needs no shared-fence
 * object at all - and every synchronisation object stays on this side of the ABI. */
static void on_queue_work_done(WGPUQueueWorkDoneStatus status, WGPUStringView message,
                               void* /*userdata1*/, void* /*userdata2*/) {
  if (status != WGPUQueueWorkDoneStatus_Success && g_sharedUnsignaled++ < 4) {
    std::printf("[AuroraShared] queue-work-done callback reported status %d\n", (int)status);
    std::fflush(stdout);
  }
  g_sharedCompletions++;
  ++g_sharedDone;
  if (g_sharedEvent) SetEvent(g_sharedEvent);
}

/* Called after aurora_end_frame(): ask dawn to tell us when this frame's submission has completed. */
static bool shared_end_copy() {
  if (!g_sharedPending) return false;
  g_sharedPending = false;
  WGPUQueueWorkDoneCallbackInfo info{};
  info.mode = WGPUCallbackMode_AllowSpontaneous;
  info.callback = &on_queue_work_done;
  wgpuQueueOnSubmittedWorkDone(aurora::webgpu::g_queue.Get(), info);
  g_sharedCopies++;
  g_sharedThisFrame = true;
  return true;
}

/* Report the shared picture for the frame the DLL has just fed. All five outputs are additive to the
 * ABI in aurora_live_host.c; the DLL keeps `tls_aurora_live_readback` untouched.
 *
 * THE HANDSHAKE IS HERE, and it is the whole reason the first encoder-task run reported "no shared
 * picture" on every frame: the task runs on the render worker, so at the instant the host asks, the
 * frame's command buffer may not be in the queue yet. Waiting (briefly) for SUBMITTED >= QUEUED makes
 * the answer mean "this frame's copy exists", not "a copy was requested". A frame that still is not
 * submitted after the budget returns 0 and the layer presents - never a stale or empty picture. */
TLS_LIVE_EXPORT int tls_aurora_live_shared(uint64_t* texture_handle, uint32_t* w, uint32_t* h,
                                           uint64_t* fence_handle, uint64_t* fence_value) {
  if (g_sharedState != 1) return 0;
  const uint64_t queued = g_sharedQueued.load();
  if (queued == 0) return 0;                 /* nothing pushed yet (no draw pass has been sealed) */
  const ULONGLONG deadline = GetTickCount64() + 50;
  while (g_sharedSubsequent.load() < queued) {
    if (GetTickCount64() > deadline) {
      if (g_sharedUnsignaled++ < 4) {
        std::printf("[AuroraShared] frame not submitted within 50 ms (queued %llu, submitted %llu)\n",
                    (unsigned long long)queued, (unsigned long long)g_sharedSubsequent.load());
        std::fflush(stdout);
      }
      return 0;
    }
    Sleep(0);
  }
  /* TLS_AURORA_SHARED_STATS=1 (2026-11-15, dossier §5v): the four counters that separate the three
   * ways a shared present can go black, which look identical from the host because every one of them
   * is silent and the quad path still "presented N frames":
   *   taskRuns   the encoder task's callback EXECUTED (the copy is really recorded)
   *   submitted  the frame that carries it was SUBMITTED (afterSubmit ran)
   *   done       dawn reported the queue finished that submission
   *   refused    push_encoder_task declined (no open pass, or an offscreen pass was open)
   * queued is what was asked for, so taskRuns == 0 with queued > 0 means "accepted and never
   * executed"; taskRuns == queued with a black picture means "executed and wrote nothing".
   * Printed every 500 answered frames; inert unless the variable is set. The read of taskRuns races
   * the render worker, which is fine for a counter whose job is to say "roughly never" or "everyone". */
  {
    static int s_stats = -1;
    static uint64_t s_calls = 0;
    if (s_stats < 0) s_stats = std::getenv("TLS_AURORA_SHARED_STATS") != nullptr ? 1 : 0;
    if (s_stats && (++s_calls % 500) == 0) {
      std::printf("[AuroraSharedStats] calls=%llu queued=%llu submitted=%llu taskRuns=%llu refused=%llu "
                  "copies=%llu done=%llu unsignaled=%llu\n",
                  (unsigned long long)s_calls, (unsigned long long)queued,
                  (unsigned long long)g_sharedSubsequent.load(),
                  (unsigned long long)g_sharedTaskRuns, (unsigned long long)g_sharedTaskRefused,
                  (unsigned long long)g_sharedCopies, (unsigned long long)g_sharedDone.load(),
                  (unsigned long long)g_sharedUnsignaled);
      std::fflush(stdout);
    }
  }
  if (texture_handle) *texture_handle = (uint64_t)(uintptr_t)g_sharedTexHandle[0];
  /* The VISIBLE region, not the texture's height: the guest's own copy covers rows 0..447 (see the
   * kSharedH comment), and the consumer scales its V coordinate by this over the texture's real
   * height - which it reads from D3D11's GetDesc, so the two never have to be kept in step by hand. */
  if (w) *w = kSharedW;
  if (h) *h = kSharedVisibleH;
  /* No shared fence: the picture is safe to sample once tls_aurora_live_shared_wait() returns, because
   * that wait is driven by dawn's own queue-completion callback. */
  if (fence_handle) *fence_handle = 0;
  if (fence_value) *fence_value = 0;
  return 1;
}

/* ================================================================================================
 * LAND A (§5z 7d): THE PIPELINED PUBLISH. Two shared textures, and the present samples the frame ONE
 * OLDER than the one just fed. Returns 1 with that frame's textUre handle when it can be presented.
 *
 * WHY THIS IS THE ONLY >10 ms LEVER LEFT. Measured on this frame (§5z): the DLL's publish is
 * `feed 11.59` + `submit wait 11.78` (the render worker must have SUBMITTED this frame's command
 * buffer) and the guest's EFB copies then pay a `completion wait 10.44` (dawn's queue must have
 * FINISHED it). Both waits are about the frame our thread is in the middle of, and nothing overlaps
 * them because the guest runs between presents. Showing the previous frame removes both: this frame's
 * submission is never waited for, and the frame being sampled was submitted a whole guest frame ago.
 *
 * THE COST, STATED UP FRONT: the picture on screen - and the picture the guest's EFB copies read -
 * is one published frame older. That is a PICTURE change, which is why it is behind an env flag and
 * why the gate (not this comment) decides: `TLS_AURORA_SHARED_PIPE=1`.
 *
 * The frame index arithmetic is the whole protocol: a frame's slot is its index & 1, the newest
 * accepted frame is g_pipeQueued - 1, and the present asks for g_pipeQueued - 2. `*complete` is a
 * non-blocking poll of that frame's future; the host blocks on it afterwards through
 * tls_aurora_live_shared_wait(), which is why a false answer here is only a hint.
 * ============================================================================== */
TLS_LIVE_EXPORT int tls_aurora_live_shared_pipe(uint64_t* texture_handle, uint32_t* w, uint32_t* h,
                                                int* complete) {
  if (g_sharedState != 1 || !g_sharedPipe) return 0;
  if (g_pipeQueued < 2) return 0;             /* one frame of warm-up: nothing older to show yet */
  const uint64_t want = g_pipeQueued - 2;     /* the frame one older than the newest accepted */
  const int slot = static_cast<int>(want & 1u);
  if (g_pipeFutureSeq[slot].load() != want) {
    /* That frame has not been submitted yet (a slow render worker). Returning 0 makes the caller
     * present the LAYER's frame - a frame late, never a stale or black one, the same rule the
     * single-texture path uses when it times out. Counted, because "every frame" here would be a
     * pipeline that is not keeping up, not a hiccup. */
    if (g_sharedUnsignaled++ < 4) {
      std::printf("[AuroraShared] pipe: frame %llu (slot %d) not submitted yet (newest %llu)\n",
                  (unsigned long long)want, slot, (unsigned long long)(g_pipeQueued - 1));
      std::fflush(stdout);
    }
    return 0;
  }
  g_pipeExposedSlot = slot;
  g_pipeExposedSeq = want;
  if (texture_handle) *texture_handle = (uint64_t)(uintptr_t)g_sharedTexHandle[slot];
  if (w) *w = kSharedW;
  if (h) *h = kSharedVisibleH;
  if (complete) {
    *complete = 0;
    if (g_pipeFutureValid[slot].load()) {
      WGPUFutureWaitInfo waitInfo{};
      waitInfo.future = g_pipeFuture[slot];
      waitInfo.completed = WGPU_FALSE;
      /* A zero-timeout poll: this asks, it does not wait. */
      const WGPUWaitStatus st = wgpuInstanceWaitAny(aurora::webgpu::g_instance.Get(), 1, &waitInfo, 0);
      *complete = (st == WGPUWaitStatus_Success && waitInfo.completed) ? 1 : 0;
    }
  }
  return 1;
}

/* Block until dawn's queue has EXECUTED the copy of this frame's picture. Returns 1 when it has, 0 on
 * timeout (the caller must still draw - never a black frame - and count it).
 *
 * `wgpuInstanceWaitAny` on the queue-work-done future is the synchronous form of the same question the
 * callback answers asynchronously, and it is the one that arrives IN TIME: the callback is only
 * dispatched when the instance's event queue is processed, which happens on the next frame, so a
 * callback-driven wait reported "did not finish frame N (completed N-1)" every single frame.
 *
 * WITH THE PIPE (Land A) the future is the one armed for the EXPOSED frame - a submission that had a
 * whole guest frame to finish - so this normally returns on the first call without blocking, and the
 * 10.4 ms of §5z's `efbcopy` completion wait leaves the critical path. */
TLS_LIVE_EXPORT int tls_aurora_live_shared_wait(uint32_t timeout_ms) {
  if (!g_liveInit) return 0;
  WGPUFuture future{};
  bool have = false;
  if (g_sharedPipe) {
    const int slot = g_pipeExposedSlot;
    if (slot >= 0 && g_pipeFutureSeq[slot].load() == g_pipeExposedSeq) {
      future = g_pipeFuture[slot];
      have = true;
    }
  } else if (g_sharedFutureValid.load()) {
    future = g_sharedFuture;
    have = true;
  }
  if (!have) return 0;
  WGPUFutureWaitInfo waitInfo{};
  waitInfo.future = future;
  waitInfo.completed = WGPU_FALSE;
  const uint64_t timeoutNs = static_cast<uint64_t>(timeout_ms ? timeout_ms : 2000) * 1000000ull;
  const WGPUWaitStatus status =
      wgpuInstanceWaitAny(aurora::webgpu::g_instance.Get(), 1, &waitInfo, timeoutNs);
  if (status == WGPUWaitStatus_Success && waitInfo.completed) return 1;
  if (g_sharedUnsignaled++ < 4) {
    std::printf("[AuroraShared] WaitAny(status %d, completed %d) did not report the frame's copy "
                "complete within %u ms\n",
                (int)status, (int)waitInfo.completed, timeout_ms);
    std::fflush(stdout);
  }
  return 0;
}

TLS_LIVE_EXPORT void tls_aurora_live_shared_stats(uint64_t* copies, uint64_t* fails,
                                                  uint64_t* unsignaled, int* state,
                                                  const char** why) {
  if (copies) *copies = g_sharedCopies;
  if (fails) *fails = g_sharedFails;
  if (unsignaled) *unsignaled = g_sharedUnsignaled;
  if (state) *state = g_sharedState;
  if (why) *why = g_sharedWhy;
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
