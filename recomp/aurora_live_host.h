/* Aurora LIVE host side (handover 5c.47 AP-AX, phase P1).
 *
 * The runner is C and must not gain a C++ link dependency, so aurora crosses the boundary as a C
 * ABI DLL built out of the spike tree (`tls_aurora_live.dll`, see tools/aurora_spike/aurora_live.cpp
 * and spike_target.cmake) which this module LoadLibrary()s on demand.
 *
 * WHAT IT DOES. With `TLS_AURORA=1` the module taps the SAME byte stream the GX capture taps
 * (`gx_pipeline_feed_byte`, after the parser has decided whether the byte belongs to a display
 * list) and, for one guest frame, hands that frame's bytes to the DLL, reads the EFB back as RGBA8
 * and writes `build/recomp/aurora_live_<frame>.ppm`. That is P1's exit criterion made visible: a
 * frame rendered by aurora *inside the runner*, which can be compared with the harness's picture
 * for the same capture.
 *
 * `TLS_AURORA_SHOTS=<f>[,<f>...]` (5c.46 AP-BI) asks for a readback at SEVERAL fed frames in one
 * launch. It exists because the alignment question AP-BD leaves open - "which guest frame is this
 * aurora picture?" - cannot be answered from one picture per launch: the layer's own neighbouring
 * frames differ by 33-48 mean |d|, so a one-picture comparison measures the frame offset rather
 * than the renderer. Absent = one readback at the first display boundary at/after TLS_AURORA_TO,
 * which is the behaviour every measurement before AP-BI used.
 *
 * The display-list rule is the capture's: a `0x40` CALL_DL is 9 bytes that aurora ignores
 * ("Ignoring nested GX_CMD_CALL_DL") because its own GXCallDisplayList inlines the list, so the
 * call is dropped and the inlined body (which the parser feeds back through this same function)
 * is what gets recorded. `idle` is the parser state *before* the byte, exactly as the capture
 * takes it.
 *
 * Inert unless TLS_AURORA is set: every entry point is one global test.
 */
#ifndef TLS_AURORA_LIVE_HOST_H
#define TLS_AURORA_LIVE_HOST_H

#include <stdint.h>

/* Nonzero once TLS_AURORA selected the live path and the DLL loaded. */
extern int tls_aurora_live_on;

/* Called from gx_pipeline_feed_byte with the parser state before the byte is consumed. */
/* Registers the runner's guest planes so the DLL can map them at the guest's own
 * addresses (aurora dereferences guest pointers directly). Call once, next to the
 * GX pointer resolver. */
void tls_aurora_set_guest_ram(const void* mem1, uint32_t mem1_size, const void* mem2,
                              uint32_t mem2_size);

void tls_aurora_tap_byte(uint8_t byte, int idle);

/* The same tap, one command at a time (merge of track-b b453ce56, phase 2). The fast FIFO parser
 * consumes whole commands, so the tap is fed in bulk: `idle_first` says the run begins at a command
 * boundary, which is what makes the 0x40 display-list-header drop correct. Calling this for a
 * command is equivalent to calling tls_aurora_tap_byte() for each of its bytes, with idle=1 for the
 * first and 0 for the rest. It exists because arming the tap used to force the byte-wise slow path
 * (~10 ms of a field frame). */
void tls_aurora_tap_bytes(const uint8_t* data, uint32_t size, int idle_first);

/* Frame boundary. `guest_frame` is the runner's current guest frame counter; `at_present` is
 * three-valued: 1 = present with an XFB/scanout copy, 2 = present without one, 0 = a mid-frame
 * GXDrawDone flush.
 *
 * WHY THE FLAG EXISTS. gx_pipeline_end_frame() runs on both the flush and the present path, so
 * without it the tap closed an aurora "frame" at every mid-frame flush - measured on the gate's
 * script at counters 2794..2800: 2794 fed 0 draws / 3 copies, 2795 fed 220 draws, 2796 0, 2797 219,
 * 2798 0, 2799 207, 2800 0 draws / 3 copies. Bytes accumulate across a flush and the frame is fed
 * ONCE, at the present (5c.46 AP-AZ C).
 *
 * WHY THE THIRD VALUE (5c.46 AP-BJ). 1 and 2 are both PRESENTS and both end a guest frame, and the
 * default feed model closes on both - one aurora frame per guest frame, which is what the harness
 * does with a recorded capture and what measures 7.66 mean |d| against the layer. Closing only on 1
 * (AP-BC's display-boundary model, still available as TLS_AURORA_LEGACY_FEED=1) merges the pair into
 * one aurora frame and measures 63-66. 0 remains a flush, which never ends an aurora frame. */
void tls_aurora_frame_end(uint32_t guest_frame, int at_present);

/* Joins aurora's own threads and frees the DLL. MUST be called before the process exits:
 * aurora keeps a pipeline-cache writer std::thread in a static, and a DLL whose CRT shuts down
 * with a joinable static thread calls std::terminate -> SIGILL at exit (measured). */
void tls_aurora_shutdown_host(void);

/* ============================================================================================
 * P4 PUBLISH (handover 5c.46 AP-BQ): aurora renders the frame the runner is about to present.
 *
 * WHY THIS IS A SEPARATE ENTRY POINT FROM tls_aurora_frame_end(). The feed has to happen BEFORE the
 * present, not after it: gx_pipeline_end_frame() - and therefore tls_aurora_frame_end() - runs at
 * the END of d3d11_present(), after the EFB snapshot, the screenshot and IDXGISwapChain_Present, so
 * a picture fed there can only be drawn on the NEXT present, one guest frame late. On this scene a
 * one-frame lag is not subtle: the guest alternates a geometry half and a composite half (5c.46
 * AP-BJ), so a delayed picture puts the previous half on screen. d3d11_present() therefore calls
 * tls_aurora_publish_frame() at its TOP, where the frame's tapped bytes are already complete (the
 * XFB copy that ends the frame has been issued), and blits the result in before the screenshot.
 *
 * Publishing ignores TLS_AURORA_FROM/_TO/_SHOTS: every present is rendered and published, which is
 * what "aurora is the renderer" means. TLS_LAYER=1 wins over TLS_AURORA and disables it (the escape
 * hatch). Inert unless TLS_AURORA and TLS_AURORA_PUBLISH are both set.
 *
 * Returns nonzero when a picture is available for THIS frame; tls_aurora_published() then hands back
 * the RGBA8 buffer (640x448) the present path blits, valid until the next publish call. */
int tls_aurora_publish_frame(void);
const uint8_t* tls_aurora_published(uint32_t* w, uint32_t* h);

/* Hand the host a picture it did not read back itself (dossier §5w). The shared present keeps no CPU
 * copy, so the quad's presenter reads the shared texture back AFTER the fence - at present time, not
 * from inside an EFB copy, which was measured to corrupt the guest's own state - and calls this so
 * `tls_aurora_published()` means the same thing on both present paths. Copies the RGBA8 rows. */
int tls_aurora_set_published(const uint8_t* rgba, uint32_t w, uint32_t h);

/* Cumulative publish counters (5c.46 AP-BR): publishes attempted and publishes that fell back to
 * the layer's picture. Read from the memory sampler, so a long run can be correlated with frames. */
void tls_aurora_publish_stats(unsigned long* frames, unsigned long* fails);

/* The DLL's cumulative readback counters (5c.46 AP-BR): calls, failures, pumped empty frames,
 * captures armed, captures rejected, and the FIFO buffer's high-water mark in bytes. Zeroes when no
 * DLL is loaded. The FIFO capacity is the one that proves a growth bug: feeding a whole frame
 * through `fifo::write_data_grow()` doubled it on every call (AP-BR §3). */
void tls_aurora_live_probe_stats(unsigned long long* calls, unsigned long long* fails,
                                 unsigned long long* pumps, unsigned long long* captures,
                                 unsigned long long* rejected, unsigned long long* fifo_cap);

/* ============================================================================================
 * AP-CB STAGE 2 (docs/STAGE2_PLAN.md): the picture as an NT-shared D3D12 texture, not a CPU buffer.
 *
 * With `TLS_AURORA_SHARED=1` the DLL owns a 640x448 RGBA8 ID3D12Resource, copies the EFB into it on
 * dawn's queue and closes a shared fence. The runner opens both handles with D3D11
 * (`OpenSharedResource1` / `OpenSharedFence`), waits for the fence value and draws one full-screen
 * quad - deleting the GPU->CPU readback and the CPU bilinear resample that `TLS_PRESENT_SPLIT`
 * measured at 17-43 ms per present.
 *
 * Returns nonzero when THIS frame must be presented from the shared texture; zero means present
 * `tls_aurora_published()`'s buffer if it is non-NULL, and otherwise leave the layer's own picture
 * standing (a frame is never presented black). `tls_aurora_published()` returns NULL on a shared
 * frame by design: there is no CPU picture then.
 *
 * The handles are stable for the process lifetime; only `fence_value` changes per frame. */
int tls_aurora_shared_presented(uint64_t* texture_handle, uint32_t* w, uint32_t* h,
                                uint64_t* fence_handle, uint64_t* fence_value);

/* Block until the GPU picture handed over by tls_aurora_shared_presented() for THIS frame is
 * complete. Returns 0 on timeout; the caller draws anyway (a stale picture, never a black one) and
 * counts the timeout. Inert when no shared picture is in play. */
int tls_aurora_shared_wait(int timeout_ms);

/* ============================================================================================
 * DIRTY-PAGE GUEST-PLANE RESYNC (merge of track-b dfac830f + e12e319a, phase 2). See
 * aurora_live_host.c for the whole argument.
 *
 * The DLL's own 128 MB-per-frame copy is disarmed from the host, and the pages the guest actually
 * wrote are copied into aurora's mirror instead: the bitmap is fed by tls_store_note() in
 * tools/DolRecomp (patch 0002, already in the nested checkout), which every store already calls.
 * Modes, decided once at load:
 *
 *   (default)                 host copies the marked pages        <- the merged behaviour
 *   TLS_AURORA_BLIND=1        the DLL copies both whole planes     (the A/B control)
 *   TLS_AURORA_NO_RESYNC=1    nobody copies                        (the old 10.44 ms diagnostic)
 *   TLS_AURORA_DIRTY_NOSYNC=1 marks pages but copies none           (prices the marker alone)
 *
 * tls_aurora_dirty_report() is the verification instrument, and MUST be called before the CPU is
 * freed: it flushes the tail, then compares a shadow - updated ONLY from the pages the bitmap
 * named - against the runner's planes and prints every page that differs, with its address. A
 * writer that bypasses the store path (the DMA replacements, mmio_external_write, DVD/ISFS reads,
 * the layer's EFB-copy destinations) shows up there instead of as a stale texture in the cave. */
void tls_aurora_dirty_report(void);

/* THE WORKLOAD OF THE FRAMES THE RUNNER JUST MEASURED (2026-11-16, third session, dossier §5z 11).
 * Mean draws and copies per publish since the previous call, so the runner can put it on the SAME
 * 30-frame telemetry line as the CPU/Gfx/Total it belongs to. Returns 0 when no publish happened
 * since the last call (a run without aurora prints no suffix rather than a misleading zero). */
int tls_aurora_workload_take(unsigned long* draws_mean, unsigned long* copies_mean,
                             unsigned long* publishes);

/* The mirror is current: call immediately before a frame is fed to the DLL. */
void tls_aurora_dirty_frame_begin(void);

#endif
