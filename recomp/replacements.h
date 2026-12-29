#ifndef RECOMP_REPLACEMENTS_H
#define RECOMP_REPLACEMENTS_H

#include "cpu/cpu.h"

#ifdef __cplusplus
extern "C" {
#endif

// Dispatches a function call if a native replacement exists.
// Returns 1 if handled, 0 if original recompiled code should run.
int dolrecomp_dispatch_replacement(CPUState* ctx, u32 address);

// Fallback handler for privileged or cache instructions (dcbf, icbi, etc.)
void handle_instruction_fallback(CPUState* cpu, u32 raw, u32 cia);

// Hardware MMIO handlers for Hollywood / Broadway registers
u64 mmio_external_read(CPUState* cpu, u32 ea, u8 size);
void mmio_external_write(CPUState* cpu, u32 ea, u64 value, u8 size);

// Resolves a guest PowerPC address to a host pointer.
void* resolve_guest_pointer(CPUState* ctx, u32 addr);
const void* host_resolve_gx_guest_addr(uint32_t addr);
void host_set_active_cpu(CPUState* cpu);

// Stages one queued DVD completion callback for execution (used by the runner
// frame loop, mirroring the retail DVD thread). Returns 1 when one was staged.
int tls_dvd_service_callback(CPUState* ctx);

// Stages one queued IOS/IPC completion callback for execution.
int tls_ipc_service_callback(CPUState* ctx);

// Best-effort guest message-queue wakeup helper for runner-side blocking paths.
int tls_service_message_queues(CPUState* ctx);

// Host-side state that a guest checkpoint must carry (2026-12-29, session 61):
// the synthetic host asset id table (path/size/id order) and the deferred DVD,
// IOS/IPC and message-queue completion rings.  Without the asset table a resumed
// run silently loses every file opened before the checkpoint (measured: phase 15's
// Event-414 material preload fails with "[TLS DVD] read FAIL id=2").  A plain
// byte blob; tls_host_state_size() sizes it and the save/load copy it verbatim.
size_t tls_host_state_size(void);
int tls_host_state_save(void* buf, size_t size);
int tls_host_state_load(const void* buf, size_t size);

// Poll host input and update guest controller state for WPAD/KPAD stubs.
int tls_service_controller_input(CPUState* ctx);
void tls_input_new_frame(void);

// Current guest system time (OSGetTime + the OS system-time bias at 0x800030D8),
// used by the runner to know when an OSAlarm is due.
u64 tls_guest_system_time(CPUState* ctx);

/* THE TIME-BASE BREAKDOWN (2026-11-22, dossier 5z 27cf).
 *
 * WHY. `CPUState.timebase` advances from three places per frame:
 *   +1 000 000  once, in host_simulate_vblank()            (fixed)
 *   +62 500     per DRAIN STEP actually taken              (VARIABLE: the loop breaks early when
 *                                                            the guest is idle and no callback ran)
 *   +200 / +100 per OSGetTime / __OSGetSystemTime / OSGetTick call  (VARIABLE: guest control flow)
 * so the per-frame total is a fingerprint of the guest's own work. That is the point: two runs of
 * the SAME command that diverge must differ in one of these terms first, and `tb` alone says only
 * THAT the increment moved. These counters say WHICH term did.
 *
 * Inert when unread: two static unsigned ints and an increment at three replacement sites. They are
 * reset at the start of every guest frame and read at its end by the runner's opt-in [TB] row
 * (TLS_TB_TRACE=1). */
void tls_tb_frame_reset(void);
void tls_tb_frame_read(unsigned* gettime_calls, unsigned* gettick_calls);

/* THE DETERMINISM FINGERPRINT (2026-11-22, dossier 5z 27cg).
 *
 * A 64-bit FNV-1a hash of the guest's ARCHITECTURAL state - the 32 GPRs, the 32 FPRs, the 32
 * paired-single halves, pc/lr/ctr/cr/xer/fpscr/msr/srr0/srr1/dar/dsisr/ear/hid2, sr[16] and
 * gqr[8] - and nothing else.
 *
 * Two deliberate exclusions make it usable as a determinism oracle:
 *   - `timebase` is NOT hashed. It is a pure function of the guest's OSGetTime traffic (5z 27cf)
 *     and it moves two frames AFTER the block-budget cut, so including it would bury the earlier,
 *     causal difference under a downstream symptom.
 *   - host state is not hashed at all (the function walks an explicit field list), so heap and
 *     callback pointers, `downcount` and the 4 KiB locked-cache arrays cannot make two runs of one
 *     command look different when their guest state is identical.
 *
 * Why it is needed at all: `pc`/`lr` at a frame boundary are 2 registers of ~100, so a run pair can
 * differ in real state for many frames while the frame-end PC happens to coincide. */
u64 tls_state_hash(const CPUState* cpu);

/* A REGION HASH FOR GUEST MEMORY (2026-11-22, dossier 5z 27ch).
 *
 * `tls_state_hash` says THAT two runs parted; this says WHERE the guest's data parted. The runner
 * prints one digest per 64 KB chunk of MEM1/MEM2 per frame (TLS_MEM_TRACE=<from>:<to>), so the first
 * frame and chunk that differ are located to 64 KB - which is exactly the largest range
 * TLS_MEM_DUMP_BIN can dump, so one ordinary dump then covers it precisely.
 *
 * 8 bytes at a time on purpose: a per-byte FNV over MEM1 (24 MB) would cost ~17 ms/frame and halve
 * the frame rate; this is ~4 ms, affordable for an instrument run. */
u64 tls_hash_region(const void* p, u32 n);

// Stall diagnostics: ring buffer of the most recent non-idle dispatched functions.
void tls_record_recent_call(CPUState* ctx, u32 address);
void tls_dump_recent_calls(void);
int tls_is_idle_address(u32 address);

// Dump every OSThreadQueue the guest has slept on that still holds waiters.
void tls_dump_sleep_queues(CPUState* ctx);
void tls_dump_watched_object(CPUState* ctx);
void tls_dump_wake_queues(CPUState* ctx);
void tls_dump_taps(void);
void tls_dump_sleep_tail(void);

// Return address the host plants in LR before entering a guest callback
// (OSAlarm handler, DVD/IPC completion routine) so the callback's `blr` lands
// back in the host. It is a host-side sentinel, not guest code, and dispatching
// it means "this guest call frame returned to the host".
#define TLS_HOST_CALLBACK_SENTINEL 0xFFFFFFFCu

// Non-zero while the runner is executing a guest callback. Reaching the sentinel
// with this set means the callback finished and control must return to the host
// immediately; reaching it with this clear means the sentinel leaked into normal
// frame execution and the guest context has to be recovered.
extern int g_host_callback_depth;

extern u32 g_count_c1c8;
extern u32 g_count_bbf0;

#ifdef __cplusplus
}
#endif

#endif // RECOMP_REPLACEMENTS_H
