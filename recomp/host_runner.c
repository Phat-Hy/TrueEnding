#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <stdbool.h>

#include "cpu/cpu.h"
#include "frontend/container/dol.h"
#include "replacements.h"
#include "gx_pipeline.h"

#define DOLRECOMP_ENABLE_REPLACEMENTS 1
#include "generated.h"

/* 5c.46 AP-CI: the differential oracle's entry point, for recomp/tls_native_decls.h.
 *
 * The native replacements (port/native/, manifest-driven) need to re-run the ORIGINAL PowerPC
 * function to compare results. `dolrecomp_call_original` is a static inline in generated.h, which
 * replacements.c does not include - so this one-line wrapper in the translation unit that does is
 * the only way to reach it, and it bypasses the replacement gate by construction (re-entering
 * `dolrecomp_call` would dispatch the replacement again and recurse). */
int tls_oracle_call_original(CPUState* ctx, u32 address) {
    return dolrecomp_call_original(ctx, address);
}

/* ============================================================================================
 * 5c.46 AP-CJ - THE MIGRATION ACCEPTANCE PROTOCOL'S PHASE-NEUTRAL BLOCK CHARGING.
 *
 * WHY THIS EXISTS. The runner truncates every frame at a BLOCK BUDGET: `tls_run_blocks(cpu,
 * 300000)` dispatches until 300 000 blocks have run and then renders whatever the guest had
 * reached. A migrated function consumes 0 blocks where the original consumed 1 (or more), so
 * enabling a manifest row makes the guest get further through its own work in every frame - and the
 * picture is a function of where the budget cut the frame. That is what the pilot measured: frame
 * 2100 bit-identical, frame 2800 (the gate's content reference) moved, with a repeatable binary.
 * So "the gate still passes" is not an acceptance test for a migration, and never could have been.
 *
 * WHAT IT DOES. The generated case helper (recomp/tls_native_decls.h, from tools/port_native.py)
 * already re-runs the ORIGINAL function in a scratch CPUState for the differential oracle. That
 * run measures two things, and with TLS_NATIVE_CHARGE=1 both are charged back to the guest:
 *
 *   blocks     guard - the FURTHER dispatches the original consumed. Not 1 + guard: the dispatch
 *                      that ran the native body has already been counted by the block loop, so
 *                      only the original's resumes are missing. The budget then cuts at the same
 *                      guest point as the original. The charge is data-dependent, not 1 per call,
 *                      because the recompiled chunks SUSPEND a loop at every back edge once the
 *                      decrementer is exhausted - so a 31-element linear search whose caller
 *                      dispatches it after the budget tripped costs one dispatch per iteration.
 *   downcount  s.downcount - (the original's own decrementer usage), added back to ctx->downcount.
 *                      This is not decoration: the decrementer decides HOW MANY DISPATCHES a
 *                      frame's loops cost (see the suspend rule above), so a function that runs
 *                      natively without decrementing changes the frame's shape even when the
 *                      blocks match. Measured on fn_800A05AC: ~40 cycles per call x ~106 calls per
 *                      frame is small, but a function with a real loop pays thousands per call
 *                      against a 50 000-cycle slice reset.
 *
 * WHAT IT COSTS. Charging runs the original, so a charged run measures behaviour, not speed: it is a
 * gate-run instrument. Performance is measured with charging OFF (that is the real number, and its
 * picture is expected to move until enough of the frame is native that the budget stops binding).
 * Only sound for side-effect-free functions, like the oracle itself (`CPUState s = *ctx` shares the
 * guest RAM, so a store would happen twice).
 * ============================================================================================ */
s32 g_native_charged_blocks = 0;      /* pending charge for the block loop. SIGNED: a dispatch that
                                       * starts a slice must be able to give one block BACK (AP-CL) */
u32 g_native_charged_chained_calls = 0; /* dispatches the original would have chained past */
static s64 s_native_charge_total = 0; /* evidence for the run summary (signed) */
static u32 s_native_charge_calls = 0;
static u32 s_native_charge_credit = 0;/* calls charged -1 because the dispatch started a slice */
static u32 s_native_tail_credit = 0;  /* same-chunk tail calls, charged -1 (AP-CP) */
static u32 s_native_ret_pieces = 0;   /* same-chunk RETURNING pieces seen, charged 0 (5c.46 AP-DE) */
static u32 s_native_ret_credit = 0;   /* ... of which the decrementer was NOT exhausted, so the
                                       * original CHAINED and the row is charged -1 (5c.46 AP-DW) */
static u32 s_native_ret_declined = 0; /* 5c.46 AP-EN: RETURN-shape credits NOT taken because the run
                                       * ended at a call/indirect exit instead of the return - the
                                       * original did not chain there, so a credit would have given
                                       * back a block the original spent */
static u32 s_native_yield_calls = 0;  /* loop regions that STOPPED at a loop head (5c.46 AP-DI) */
static u32 s_native_charge_hist[8];   /* blocks charged per call, index = min(blocks, 8) - 1 */

/* 5c.46 AP-CX: THE PER-PC CHARGE LEDGER (TLS_NATIVE_LEDGER=1). [NativeCharge] prints one aggregate,
 * and AP-CU §6 spent a session unable to say which row a block belonged to. This keeps the answer
 * per pc: how often the probe ran, how often it returned early (an aborted/absent oracle run, never
 * charged), how often it charged, and with how many blocks. It is not a second accounting: the call
 * and block counters it sums ARE s_native_charge_calls / s_native_charge_total, so `[NativeLedger]`'s
 * totals must equal `[NativeCharge]`'s line to the digit - and they did, at 221 pcs / 31 161 483
 * calls / 41 693 504 blocks, which is what closed the question. Off (one cached byte per probe) unless
 * the variable is set; ~250 slots covers the manifest.
 * 5c.46 AP-DE: raised 1 024 -> 2 048 BEFORE the batch rather than after, because the manifest is 910
 * rows after this session's append: a full list stops recording silently, which is the failure mode
 * AP-CT §6 / AP-DC §3 named twice.
 * 5c.46 AP-DM: 2 048 -> 4 096 before a 582-row batch (the manifest is 1 250 rows, so the batch lands
 * at 1 832 - 89 % of the old table, and a full list would have silently dropped the last ~200 rows). */
#define TLS_LEDGER_PCS 4096
typedef struct { u32 pc; u32 probe; u32 zero; u32 charged; s64 blocks; } TlsLedgerEntry;
static TlsLedgerEntry s_ledger[TLS_LEDGER_PCS];
static u32 s_ledger_n;
static int s_ledger_on = -1;
static void tls_ledger_add(u32 pc, int zero, int charged, s64 blocks) {
    if (s_ledger_on < 0) s_ledger_on = getenv("TLS_NATIVE_LEDGER") ? 1 : 0;
    if (!s_ledger_on) return;
    u32 i;
    for (i = 0; i < s_ledger_n; i++) if (s_ledger[i].pc == pc) break;
    if (i == s_ledger_n) {
        if (s_ledger_n >= TLS_LEDGER_PCS) return;
        s_ledger_n++;
        s_ledger[i].pc = pc;
    }
    s_ledger[i].probe++;
    if (zero) s_ledger[i].zero++;
    if (charged) { s_ledger[i].charged++; s_ledger[i].blocks += blocks; }
}
void tls_native_ledger_summary(void) {
    if (s_ledger_on <= 0) return;
    u32 probed = 0;
    s64 blocks = 0;
    for (u32 i = 0; i < s_ledger_n; i++) { probed += s_ledger[i].probe; blocks += s_ledger[i].blocks; }
    printf("[NativeLedger] %u pc(s) probed, %u probe(s), %lld block(s) in the ledger\n",
           s_ledger_n, probed, (long long)blocks);
    for (u32 i = 0; i < s_ledger_n; i++)
        printf("[NativeLedger]   0x%08X probe=%u early=%u charged=%u blocks=%lld\n",
               s_ledger[i].pc, s_ledger[i].probe, s_ledger[i].zero, s_ledger[i].charged,
               (long long)s_ledger[i].blocks);
    fflush(stdout);
}

/* 5c.46 AP-DR: THE SAME-CHUNK RETURN'S BUDGET TEST - the one datum AP-CP's tail credit and AP-DE's
 * refused piece credit disagree about. It was the CANDIDATE explanation for the held row 0x800A1340
 * and it is NOT: the row returns into its own chunk with a non-exhausted decrementer 530 times out of
 * 31 238 calls, i.e. 530 blocks against a +16 496-block delta. The row's story is the sentinel STORE
 * (see tls_repair_oracle_lr_store below). The class is real and it is bigger than the row, so it is
 * counted here for the batch that will charge it.
 *
 * A row that ends at the guest's `blr` hands its target pc to the chassis, which dispatches it as its
 * own block. The CHUNK only does that when the decrementer is exhausted at the `blr`:
 *
 *     return_dispatch_<base>:
 *         if (ctx->downcount <= -(s64)DOLRECOMP_C_LOOP_CYCLE_BUDGET) return;   <- chassis dispatches it
 *         switch (ctx->pc) { case <a label of THIS chunk>: goto label_...; }    <- CHAINS: no dispatch
 *         default: return;                                                      <- another chunk: dispatches
 *
 * So a RETURN whose target is inside the row's own chunk costs the native case ONE block the original
 * did not spend - the exact mirror of AP-CP's same-chunk TAIL credit - but ONLY while the decrementer
 * is not exhausted. AP-DE tried the credit WITHOUT that test and moved the content frame, which is
 * consistent: half of these returns happen with an exhausted decrementer, where the original really
 * did dispatch the target and a credit would give back a block the original spent. MEASURED on the
 * accepted 1 718-row set at 2 100 frames: 75 rows, 52 516 chained against 1 177 365 exhausted - so
 * charging it correctly moves the accepted total, and the gate's references were recorded with the
 * over-charge. That is a batch of its own with its own argued re-record.
 *
 * Inert unless armed (TLS_NATIVE_RETCHAIN=1): this counts and names, it changes no charge. */
#define TLS_RETCH_PCS 256
static struct { u32 pc; u32 chain; u32 plain; } s_retch[TLS_RETCH_PCS];
static u32 s_retch_n;
static int s_retch_on = -1;
static int s_framechg_on = -1;     /* AP-DR: per-frame block/charge dump */
static u32 s_leak_reports;        /* AP-DR: cap on the sentinel-dispatch report */
static u32 s_lr_slot_pc, s_lr_slot_ea, s_lr_slot_val;   /* AP-DR: the last ret:<off> slot the probe replaced */
static u32 s_lr_slot_pending;     /* AP-DR: 1 while the probe has replaced it and not restored it */
static void tls_retch_add(u32 pc, int chained) {
    u32 i;
    for (i = 0; i < s_retch_n; i++) if (s_retch[i].pc == pc) break;
    if (i == s_retch_n) {
        if (s_retch_n >= TLS_RETCH_PCS) return;
        s_retch_n++;
        s_retch[i].pc = pc;
    }
    if (chained) s_retch[i].chain++; else s_retch[i].plain++;
}
void tls_native_retch_summary(void) {
    if (s_retch_on <= 0) return;
    u32 total_c = 0, total_p = 0;
    for (u32 i = 0; i < s_retch_n; i++) { total_c += s_retch[i].chain; total_p += s_retch[i].plain; }
    printf("[NativeRetCh] %u row(s) returned into their OWN chunk: %u with the decrementer NOT "
           "exhausted (the original CHAINED - each costs this row one block the original never spent) "
           "and %u with it exhausted (the original dispatched the target too - no credit)\n",
           s_retch_n, total_c, total_p);
    for (u32 i = 0; i < s_retch_n; i++)
        printf("[NativeRetCh]   0x%08X same-chunk return(s): chained=%u exhausted=%u\n",
               s_retch[i].pc, s_retch[i].chain, s_retch[i].plain);
    fflush(stdout);
}

void tls_native_charge(int blocks) {
    s_native_charge_calls++;
    if (blocks == 0) return;
    g_native_charged_blocks += blocks;
    s_native_charge_total += blocks;
    if (blocks > 0)
        s_native_charge_hist[blocks < 8 ? blocks - 1 : 7]++;
    else
        s_native_charge_credit++;
}

/* 5c.46 AP-CJ item 2: WHY THE DIFFERENTIAL ORACLE WAS ADVISORY ONLY, AND THE FIX.
 *
 * The recompiled chunks do not return to the chassis at every `blr`: `return_dispatch_<chunk>`
 * continues executing at the return target INSIDE the same chunk while the cycle budget is not
 * exhausted (`ctx->downcount > -DOLRECOMP_C_LOOP_CYCLE_BUDGET`), so one chassis "block" can run a
 * callee, return, and carry on through its caller. That is correct for the chassis and poison for an
 * oracle: `tls_oracle_call_original(&s, 0x800A05AC)` starts its block at the function entry, and if
 * the copied downcount happened to be fresh the run did not stop at the function's `blr` - it
 * chained into the caller and kept going. Measured (TLS_NATIVE_DIAG, 3 520 frames, three
 * mismatches): every one of them had dc_entry=10000 (a fresh drain/step slice), the first oracle
 * block ended at pc=0x800DC500 instead of 0x800A0A24, and the "oracle" value was the r3 of whatever
 * guest code the wander stopped in. Re-running the same original with an exhausted downcount gave
 * the NATIVE value every time (guard=2/37/2, pc=0x800A0A24).
 *
 * So an oracle run starts from a downcount far below the threshold: every block then returns at its
 * own end, the block sequence is the function's own, and the result no longer depends on WHEN the
 * dispatch happened. This is also what makes the oracle's block count the right thing to charge:
 * in the exhausted regime - which is where dispatch at a function entry occurs, because the chassis
 * only reaches one through a call site whose own budget check tripped - the original suspends at
 * every loop back edge, exactly as the clamp reproduces.
 *
 * It does not make the two regimes identical, and the summary says so: when a slice STARTS at a
 * migrated function's entry (downcount fresh), the original would have chained its return into the
 * caller inside one block, and a native case cannot chain - it returns to lr and the chassis
 * dispatches the continuation as its own blocks. Those dispatches are counted in
 * g_native_charged_chained_calls; measured 3 in 3 520 frames, each over-charging at most the
 * function's own loop body. */
s64 tls_oracle_chain_threshold(void) { return -(s64)DOLRECOMP_C_LOOP_CYCLE_BUDGET; }
s64 tls_oracle_downcount(void) { return -(s64)DOLRECOMP_C_LOOP_CYCLE_BUDGET - (1LL << 32); }

/* ============================================================================================
 * 5c.46 AP-CK - THE STORE-SOUND ORACLE: JOURNAL, ROLL BACK, COMPARE.
 *
 * THE WALL AP-CJ LEFT. The check and the charge both work by RUNNING THE ORIGINAL, in a scratch
 * CPUState that shares the guest RAM. That is sound only for a function that never writes memory:
 * a store executes twice, and `r3` can agree while the guest's memory has moved twice. The pilot
 * (0x800A05AC) read memory only, which is exactly why it could be the pilot and why it proved the
 * *protocol* and not the *class* - the 449-function queue is mostly stores.
 *
 * WHAT THIS DOES, per native call (only when TLS_NATIVE_CHECK / TLS_NATIVE_CHARGE is set):
 *
 *   1. RUN THE ORIGINAL FIRST, before the native body, so it sees the same entry memory. The
 *      journal (cpu.h: TLS_JOURNAL_MEM1/MEM2/OTHER) is armed, so every store the original makes
 *      is recorded with its pre-write bytes; MMIO stores are counted separately because nothing
 *      can undo those and a function that makes one must be REFUSED, not accepted.
 *   2. CAPTURE THE ORIGINAL'S FINAL BYTES at every journaled range, then ROLL THEM BACK in reverse
 *      order, so the guest RAM is exactly as it was at the call's entry when the native body runs.
 *   3. RUN THE NATIVE BODY, journaling its stores the same way.
 *   4. COMPARE FINAL MEMORY byte for byte over the union of both sides' stores: entry value for a
 *      byte neither wrote, the last write's value for a byte either did. That is the assertion the
 *      oracle never made - a migration is now accepted on its STORES, not only on r3.
 *
 * WHY FINAL MEMORY AND NOT THE WRITE SEQUENCE. Two bodies that write the same bytes in a different
 * order are equivalent; two that write different bytes are not. The journal exists to make the
 * comparison possible and the rollback exact, not to impose an order.
 *
 * WHAT IT CANNOT SEE, and therefore what the manifest's rule says. (a) A store outside MEM1/MEM2
 * and outside the locked L1 scratchpad (the GX FIFO, a hardware register) is reported as
 * NON-RAM-STORE and the run is not acceptable, because it cannot be undone. The locked scratchpad at
 * 0xE0000000 is NOT in that group since AP-DE: it is a host buffer the runner owns, so it is
 * journaled, rolled back and compared like RAM (see TLS_JOURNAL_LOCKED below). (b) A host write that
 * bypasses mem_write*() entirely - a few
 * replacements write into cpu->ram directly - is invisible to the journal; leaves only, and the
 * rule is written down. (c) A call that stores more than TLS_JOURNAL_CAP times cannot be rolled
 * back, so the run stops rather than measuring corrupt memory.
 *
 * ORDER MATTERS AND IT CHANGED. AP-CJ's helper ran the native body first and the oracle second,
 * which is harmless for a pure function and wrong for a store: the oracle would have read the
 * native body's writes. The generated case is now probe (before) / body / verify (after).
 * ============================================================================================ */
#define TLS_JOURNAL_CAP 32768

/* 5c.46 AP-CL: an address OUTSIDE every recompiled chunk (chunks span 0x800081C0..0x807301C0).
 * The oracle runs the original with s.lr = this, so its lr ends the run at a target the chunk
 * cannot chain into (return_dispatch_<chunk> has no case for it) - see tls_native_probe. */
#define TLS_ORACLE_LR 0x8FFFFFFCu

/* 5c.46 AP-CP: the base of the recompiled chunk that contains `pc`. The chunk table maps
 * 0x800081C0 + i*0x4000, so this is exact for every pc in it (and 0 for the 0x80004000 boot chunk).
 * The oracle uses it to stop where the ORIGINAL dispatch would end: a return to a caller in another
 * chunk, or a tail call to another chunk, both leave the chunk; a loop back edge does not. */
static u32 tls_chunk_base(u32 pc) {
    if (pc < 0x800081C0u) return 0u;
    return 0x800081C0u + ((pc - 0x800081C0u) / 0x4000u) * 0x4000u;
}

/* Defined by the runner further down (and by tls_debug.c's own extern); the trace line needs it
 * before that definition because this block is above the platform section. */
extern int g_runner_current_frame;

typedef struct {
    u32 off;        /* byte offset inside the region */
    u32 ea;         /* guest effective address (evidence) */
    u16 size;       /* 1, 2, 4 or 8 */
    u8  region;     /* TLS_JOURNAL_MEM1 | TLS_JOURNAL_MEM2 */
    u8  before[8];  /* bytes as they were before this store */
    u8  after[8];   /* bytes as they were when the run ended */
} TlsJournalEntry;

static TlsJournalEntry s_j_orig[TLS_JOURNAL_CAP];
static TlsJournalEntry s_j_native[TLS_JOURNAL_CAP];
static TlsJournalEntry* s_j_active;
static CPUState* s_j_cpu;
static u32 s_j_n;                    /* entries in the active array */
static u32 s_j_native_n;             /* entries the native body made (last call) */
static u32 s_j_orig_n;               /* entries the original made (last call) */
static u32 s_j_other;                /* non-RAM stores the original made (last call) */
static u32 s_j_other_ea;
static int s_j_phase;                /* 0 = original (roll back), 1 = native (compare only) */
static int s_j_armed;
static int s_j_overflow;

typedef struct {
    int active;                      /* probe ran; verify may look at it */
    u32 pc;
    u32 g3, g4, g5, g6;              /* the call's arguments, captured for the evidence lines */
    u32 blocks;                      /* guard: the original's further dispatches */
    s64 dcyc;                        /* decrementer cycles the original consumed */
    u32 oracle_r3;
    u64 oracle_fpr1;                 /* for fpr-returning rows */
    /* 5c.46 AP-DM: THE REGISTER HALF OF A `pc` ROW. A piece row was checked on its pc, its lr and its
     * stores - and NOTHING else. A body that computes a different r6 (or CR, or XER) and hands over at
     * the right pc with the right bytes leaves a state the next block reads, and the first symptom is
     * the PICTURE (measured: atn_Model_drawMeshNode's three region rows moved frame 2800's hash with
     * `0 differing byte(s)` and `0 wrong pc`). So the oracle's final register file is captured here
     * and compared, register by register. */
    u32 oracle_gpr[32];
    u64 oracle_fpr[32];
    u64 oracle_ps1[32];
    u32 oracle_cr, oracle_xer, oracle_ctr, oracle_fpscr;
    /* 5c.46 AP-DM: the guest-visible state the register check did NOT look at. A draw function that
     * moves the picture while gpr/fpr/ps1/cr/xer/ctr/fpscr all agree has to be changing something else
     * the guest can read - and these are what is left: the paired-single QUANTISATION registers (GQR,
     * which psq_l/psq_st read), the machine state, the segment registers, HID2's paired-single enable,
     * and the lwarx/stwcx reservation. */
    u32 oracle_msr, oracle_hid2, oracle_reserve_addr;
    u32 oracle_gqr[8];
    u32 oracle_sr[16];
    u8  oracle_reserve_valid;
    u32 pc_after_first;
    u32 pc_end;
    u32 stop_lr;                     /* ctx->lr when the run stopped - the lr its successor returns
                                      * through (5c.46 AP-DH: the multi-exit row's continuation) */
    u32 entry_lr;                    /* ctx->lr when the dispatch landed (for the `pc` rows) */
    u32 oracle_start_xer;            /* 5c.46 AP-DV: s.xer right after the oracle's scratch copy */
    u32 entry_xer;                   /* 5c.46 AP-DV: ctx->xer at entry - an `addze` consumes CA and
                                      * writes it back unchanged, so a CA defect is invisible in the
                                      * boundary comparison (TLS_NATIVE_REGDIF's dump only) */
    u32 stop_pc;                     /* the boundary the oracle was told to stop at (0 = none) */
    int at_yield;                    /* the run stopped at a LOOP HEAD (5c.46 AP-DI) */
    int self_dc;                     /* the BODY pays the chunk's own decrementer costs (AP-DI) */
    u32 exception;
    s64 dc_entry;
    int chained;
    u32 sp_entry;      /* guest r1 at the call's entry                                  */
    u32 sp_lo;         /* lowest r1 the original's blocks were seen at = its frame base */
} TlsProbeState;

/* Single-threaded guest: the chassis dispatches the guest CPU from one thread, and a migrated
 * leaf cannot re-enter a probe (the oracle bypasses the replacement gate). */
static TlsProbeState s_probe;
static int s_native_mode = -1;       /* bit0 = TLS_NATIVE_CHECK, bit1 = TLS_NATIVE_CHARGE */
static int s_native_trace_left;
static u32 s_native_trace_pc;        /* TLS_NATIVE_TRACE_PC: only trace this row's calls */
static int s_native_aborts;
static int s_native_reports;
static int s_native_mem_reports;
static u32 s_native_mem_calls;       /* calls whose stores were compared */
/* 5c.46 AP-ES: THE BYTE COUNTERS ARE 64-BIT BECAUSE A GATE COMPARES MORE THAN 4 GiB. A u32
 * "byte(s) compared" wraps at 4 294 967 296: the b89/b90-state gate compared ~4.298 GB and printed
 * "3 005 060 byte(s) compared, 0 differing" - a figure that reads EXACTLY like an inert store arm
 * (the trap AP-ED names for the FIFO: "a run whose stream(s) compared is 0 has proved the arm
 * INERT"). The arm was not inert; the counter had wrapped. Print 64-bit so the evidence line can
 * never be misread that way. */
static u64 s_native_mem_stores;      /* stores journaled on both sides */
static u64 s_native_mem_bytes;       /* bytes compared */
static u64 s_native_mem_bad;         /* differing bytes (all of them, not the printed cap) */
static u64 s_native_mem_stack;       /* bytes skipped because they are the callee's own frame */
static u32 s_native_nonram;          /* calls the original wrote MMIO on */
static u32 s_native_nonram_reports;  /* how many of those the log has named (cap 16, AP-DG) */
static u32 s_native_lr_bad;          /* whole-function rows whose ctx->lr was clobbered (AP-CR) */
/* 5c.46 AP-ED - THE GX FIFO STORE-HAZARD FORM's counters. `stores` counts the write-gather-pipe
 * stores the deferred feed captured instead of letting them refuse the row; `calls` counts the
 * probe+body pairs whose two streams were compared, and `bytes` the total compared. A run whose
 * `calls` is 0 has proved the arm is inert, which is as much a measurement as one that fired. */
static u32 s_native_fifo_stores;
static u32 s_native_fifo_calls;
static u64 s_native_fifo_bytes;
static u64 s_native_fifo_bad;
static u32 s_native_fifo_lenskew;
static u32 s_native_fifo_reports;
static u32 s_native_overcharge_pc[12];   /* 5c.46 AP-DH: rows whose oracle ran > 64 blocks once */
static u32 s_native_overcharge_n;
static u32 s_native_overcharge_reports;

/* 5c.46 AP-DE: THE LOCKED L1 SCRATCHPAD IS A THIRD JOURNALABLE REGION, and it is not MMIO.
 *
 * Gekko's locked L1 data cache (0xE0000000..0xE000FFFF) is where this game's display-list builders
 * stage their vertices, exactly as the hardware's DMA expects, so a whole class of game functions
 * writes there. `resolve_addr()` does not map it, so the store lands on the external hook and the
 * journal used to see TLS_JOURNAL_OTHER: `NON-RAM-STORE`, the row refused (that is what held
 * 0x800B543C since AP-CL and what refused the revived 0x800B4390 on its first full-length check).
 * But the runner MODELS the scratchpad as a plain 64 KiB host buffer (`g_locked_cache`, cpu.h), and
 * the external hook's whole effect on that range is a byte store into it - so the same
 * journal/rollback/compare the RAM regions get is exactly sound here.
 *
 * The fix is entirely on this side: cpu.c already journals every external-hook store with its guest
 * EA, so a store whose EA lands in the window is reclassified here, its offset recomputed from EA,
 * and its base is the buffer. Nothing in tools/DolRecomp changes. */
#define TLS_JOURNAL_LOCKED 3u          /* journal region: offset inside g_locked_cache */
#define TLS_LOCKED_BASE    0xE0000000u
#define TLS_LOCKED_SIZE    0x00010000u

static u8* tls_journal_base(CPUState* cpu, u8 region) {
    if (region == TLS_JOURNAL_LOCKED) return g_locked_cache;
    return (region == TLS_JOURNAL_MEM1) ? cpu->ram : cpu->mem2;
}

/* The journal callback (cpu.c: tls_journal_store). Runs on the guest's store path, so it only
 * appends: the pre-write bytes are still in memory at this point, which is what makes the undo
 * log exact even when one address is written several times. */
static void tls_journal_write(u32 off, u32 size, u32 ea, u32 region, void* user) {
    (void)user;
    if (!s_j_armed) return;
    if (region == TLS_JOURNAL_OTHER) {
        /* 5c.46 AP-ED: THE GX FIFO IS A DEFERRED STREAM, NOT A LOST SIDE EFFECT.
         *
         * A write-gather-pipe store used to land here as MMIO and count itself a refusal, because
         * the parser consumed the bytes and nothing could undo that. With the deferred feed armed
         * (gx_pipeline.c) `gx_pipeline_feed_byte/feed_bytes` CAPTURE the bytes instead of parsing
         * them, so the store has no effect on the parser and is undone by simply dropping the
         * capture - the reference stream or the body's stream is published afterwards, once. It is
         * therefore not a NON-RAM-STORE and must not fail the row.
         *
         * Only while a capture is live: an MMIO store outside a probe is still unundoable. */
        if (gx_fifo_defer_active() >= 0 &&
            (((ea & ~0x3Fu) == 0xCC008000u) || ((ea & ~0x3Fu) == 0xCD008000u))) {
            s_native_fifo_stores++;
            return;
        }
        if (ea >= TLS_LOCKED_BASE && ea + size <= TLS_LOCKED_BASE + TLS_LOCKED_SIZE) {
            /* The locked scratchpad: journalable, unlike the GX FIFO next to it in the map. */
            region = TLS_JOURNAL_LOCKED;
            off = ea - TLS_LOCKED_BASE;
        } else {
            /* MMIO / external hook. Nothing can undo it, and a re-run of a function that does it
             * duplicates the side effect - count it and let the run report itself unacceptable. */
            if (s_j_phase == 0) {
                if (s_j_other == 0) s_j_other_ea = ea;
                s_j_other++;
            }
            return;
        }
    }
    if (s_j_n >= TLS_JOURNAL_CAP) { s_j_overflow = 1; return; }
    TlsJournalEntry* e = &s_j_active[s_j_n++];
    e->off = off;
    e->ea = ea;
    e->size = (u16)size;
    e->region = (u8)region;
    memcpy(e->before, tls_journal_base(s_j_cpu, e->region) + off, size);
    memset(e->after, 0, sizeof e->after);
}

/* Read the bytes a store range held when its run ended (called before the rollback). */
static void tls_journal_capture_after(CPUState* cpu, TlsJournalEntry* e) {
    memcpy(e->after, tls_journal_base(cpu, e->region) + e->off, e->size);
}

static void tls_journal_restore(CPUState* cpu, const TlsJournalEntry* e) {
    memcpy(tls_journal_base(cpu, e->region) + e->off, e->before, e->size);
}

/* First (earliest) entry covering this byte: for a byte written more than once, its `before` is
 * the value the region held at entry, which is the value a side that did not write it retains. */
static const TlsJournalEntry* tls_journal_first(const TlsJournalEntry* arr, u32 n,
                                                u8 region, u32 off) {
    for (u32 i = 0; i < n; i++) {
        const TlsJournalEntry* e = &arr[i];
        if (e->region == region && off >= e->off && off < (u32)e->off + e->size) return e;
    }
    return NULL;
}

/* Compare one byte of guest memory between the two runs. Returns 1 on a difference (and prints
 * it, rate-limited), 0 otherwise. `ea` is only used for the evidence line. */
static int tls_native_compare_byte(u32 pc, u8 region, u32 off, u32 ea) {
    const TlsJournalEntry* o = tls_journal_first(s_j_orig, s_j_orig_n, region, off);
    const TlsJournalEntry* n = tls_journal_first(s_j_native, s_j_native_n, region, off);
    if (o == NULL && n == NULL) return 0;
    /* The callee's OWN stack frame is dead memory: the original builds a frame in [sp_lo, sp_entry)
     * (r1 sampled between the oracle's blocks), the native body keeps its locals on the HOST stack,
     * and no caller can observe those bytes after the return. Comparing them would report every
     * framed function as a mismatch, so they are excluded - and counted, so the summary says how
     * much of the comparison was skipped. Everything outside that range, including globals BELOW
     * the stack, is still compared. */
    if (s_probe.sp_entry != 0u) {
        /* LOWER WINDOW: the callee's own frame. */
        u32 lo = (s_probe.sp_entry > 8192u) ? s_probe.sp_entry - 8192u : 0u;
        if (s_probe.sp_lo < lo) lo = s_probe.sp_lo;
        if (ea < s_probe.sp_entry && ea >= lo) {
            s_native_mem_stack++;
            return 0;
        }
        /* UPPER WINDOW: THE CALLER'S LINKAGE AREA, [sp_entry, sp_entry + 8).
         *
         * 5c.46 AP-CQ, found while splitting the first `bl` caller. The standard MWCC prologue is
         * `stwu r1, -N(r1); mflr r0; stw r0, N+4(r1)`, and that store lands at entry_sp + 4 - i.e.
         * INSIDE THE CALLER'S frame, above sp_entry, in the 8-byte linkage area the ABI reserves for
         * the callee's saved LR/CR. The oracle writes its SENTINEL there (s.lr = TLS_ORACLE_LR is
         * what makes a returning function stop), while the native piece writes the REAL caller lr,
         * so the two runs differ in exactly those 4 bytes on every call - a MISMATCH-MEM that says
         * nothing about the migration. No leaf could hit it (a leaf has no lr to save, which is why
         * the 55 accepted rows never wrote above sp_entry); every `bl` CALLER does.
         *
         * It is dead memory both ways: the caller provided those bytes for its callee, the callee is
         * what writes them, and nothing reads them after the return (the caller restored its own lr
         * from its own frame). The rollback still restores them, so the native value - the correct
         * one - is what the guest keeps. */
        if (ea >= s_probe.sp_entry && ea < s_probe.sp_entry + 8u) {
            s_native_mem_stack++;
            return 0;
        }
    }
    const u8 entry = (o != NULL) ? o->before[off - o->off] : n->before[off - n->off];
    const u8 of = (o != NULL) ? o->after[off - o->off] : entry;
    const u8 nf = (n != NULL) ? n->after[off - n->off] : entry;
    s_native_mem_bytes++;
    if (of == nf) return 0;
    s_native_mem_bad++;   /* every differing byte, not just the ones the print cap allows */
    if (s_native_mem_reports < 8) {
        s_native_mem_reports++;
        printf("[NativeCheck] %08X MISMATCH-MEM at %08X (region %u off %08X): entry %02X "
               "oracle %02X native %02X (oracle stored this byte: %s, native: %s)\n",
               pc, ea, (unsigned)region, off, entry, of, nf,
               o != NULL ? "yes" : "no", n != NULL ? "yes" : "no");
        /* 5c.46 AP-DI: THE CALL'S OWN SHAPE, because a store mismatch has two very different causes
         * and they print the same byte line: the two sides took DIFFERENT PATHS (o/n store counts
         * differ, and the row's exit pc agrees only because a loop head is the same address every
         * iteration) or the same path wrote different bytes (o/n counts equal). Guard and the
         * oracle's own cycle usage separate the two immediately: guard > 0 means the original's run
         * spanned several dispatches. */
        printf("[NativeCheck] %08X   shape: oracle %u store(s), native %u store(s); pc_end=%08X "
               "guard=%u dcyc=%lld at_yield=%d dc_now=%lld\n",
               pc, s_j_orig_n, s_j_native_n, s_probe.pc_end, s_probe.blocks,
               (long long)s_probe.dcyc, s_probe.at_yield, (long long)s_j_cpu->downcount);
        fflush(stdout);
    }
    return 1;
}

/* Walk every byte either run stored to. Returns the number of differing bytes. */
static int tls_native_compare_memory(u32 pc) {
    int bad = 0;
    for (u32 i = 0; i < s_j_orig_n; i++) {
        const TlsJournalEntry* e = &s_j_orig[i];
        for (u32 b = 0; b < e->size; b++)
            bad += tls_native_compare_byte(pc, e->region, e->off + b, e->ea + b);
    }
    for (u32 i = 0; i < s_j_native_n; i++) {
        const TlsJournalEntry* e = &s_j_native[i];
        for (u32 b = 0; b < e->size; b++)
            bad += tls_native_compare_byte(pc, e->region, e->off + b, e->ea + b);
    }
    return bad;
}

/* 5c.46 AP-DI: DOES THE ORACLE STOP AT `pc`? A LOOP REGION hands the loop head over, and a region can
 * hold SEVERAL loops (the first queue piece with one has three, nested), so the stop is a SET. The
 * oracle stops at whichever head its own control flow reaches first, which is the same one the body's
 * own control flow reaches - that is the whole check. */
static int tls_is_stop_pc(u32 pc, const u32* stops, int nstops) {
    for (int i = 0; i < nstops; i++)
        if (stops[i] == pc) return 1;
    return 0;
}

/* Lay the probe down before the native body: run the ORIGINAL at entry state, undo its stores,
 * charge its blocks/cycles, and arm the journal for the native body.
 *
 * Returns 1 when the probe is active (verify must then be called), 0 when the protocol is off or
 * the original could not be run.
 *
 * 5c.46 AP-DI added three things to the original (pc, stop_pc, stop_at_entry_lr, lr_slot) shape:
 *   stops/nstops  a SET of boundary pcs instead of one (a loop region's heads);
 *   tail_credit   0 for every row that does not name a same-chunk TAIL - a yield head is a dispatch
 *                 the original really spent, so the AP-CP -1 must not fire on it;
 *   self_dc       1 for a row whose BODY pays the chunk's own decrementer costs (a yielding region),
 *                 so the oracle's cycles must NOT be subtracted a second time.
 *
 * 5c.46 AP-EA: `one_dispatch` is now its own parameter, NOT `self_dc`. The two coincide for a
 * yielding region, which is why the first session could tie them together - but a DYNAMIC EXIT row
 * (a piece whose own exit is an indirect `bctrl`/`bctr`) needs "stop after this one dispatch"
 * WITHOUT paying its own decrementer: the body is straight-line code whose block costs the oracle's
 * `dcyc` already covers, and the stop is one dispatch because the chunk's own text for an indirect
 * transfer is an unconditional `ctx->pc = target; return;`. Without the split the oracle would keep
 * re-entering at the target it cannot predict and compare the body's correct pc against wherever
 * that wander ended. */
static int tls_probe_impl(CPUState* ctx, u32 pc, const u32* stops, int nstops,
                          int stop_at_entry_lr, int lr_slot, int tail_credit, int self_dc,
                          int one_dispatch) {
    if (s_native_mode < 0) {
        s_native_mode = (getenv("TLS_NATIVE_CHECK") ? 1 : 0) | (getenv("TLS_NATIVE_CHARGE") ? 2 : 0);
        const char* tr = getenv("TLS_NATIVE_TRACE");
        s_native_trace_left = tr ? atoi(tr) : 0;
        {   /* 5c.46 AP-DI: trace ONE row of a 14-million-call run. A batch-wide trace is unreadable
             * and a 2 000-line one never reaches a row that runs late; naming the pc is what makes
             * the store-count comparison usable as evidence. */
            const char* tp = getenv("TLS_NATIVE_TRACE_PC");
            s_native_trace_pc = tp ? (u32)strtoul(tp, NULL, 16) : 0u;
        }
        /* Registering the journal is what makes the check sound for stores, so it is armed for
         * the charge too: an oracle run without the rollback would corrupt the very run it
         * measures. It stays NULL (one not-taken branch per store) when the protocol is off. */
        if (s_native_mode || s_native_trace_left > 0)
            ppc_set_mem_write_journal(tls_journal_write, NULL);
    }
    s_probe.active = 0;
    if (!s_native_mode && s_native_trace_left <= 0) { tls_ledger_add(pc, 1, 0, 0); return 0; }

    s_probe.pc = pc;
    s_probe.g3 = ctx->gpr[3];
    s_probe.g4 = ctx->gpr[4];
    s_probe.g5 = ctx->gpr[5];
    s_probe.g6 = ctx->gpr[6];
    s_probe.entry_lr = ctx->lr;
    s_probe.entry_xer = (u32)ctx->xer;
    s_probe.stop_pc = (nstops > 0) ? stops[0] : 0u;
    s_probe.at_yield = 0;
    s_probe.self_dc = self_dc;

    CPUState s = *ctx;
    s_probe.oracle_start_xer = (u32)s.xer;   /* 5c.46 AP-DV: proves the oracle's CA input */
    u32 guard = 0;
    /* 5c.46 AP-CL: run the original in the REAL cycle regime, and stop at its `blr` with a SENTINEL
     * return address instead of clamping the decrementer.
     *
     * AP-CJ clamped the downcount because `return_dispatch_<chunk>` continues at the return target
     * inside the chunk while the decrementer is not exhausted - so a run started at a function entry
     * chained into the caller and reported that code's r3. The clamp fixed the fidelity bug but made
     * the oracle's BLOCK COUNT the worst case (one suspension per back edge), which is only the real
     * count when the dispatch happened with an exhausted decrementer. For a batch that is not a
     * rounding detail: 110 234 slice-fresh dispatches over 3 520 frames accumulated enough over-charge
     * to move the gate's reference frames while the handover stayed 1680.
     *
     * The sentinel is both faithful and exact: `s.lr` names an address outside every chunk, so the
     * function's `blr` sets pc = sentinel and `return_dispatch_` - whose switch has no case for it -
     * returns to us. The run therefore executes exactly what the original dispatch would have, in the
     * same cycle budget, and `guard` is exactly the number of further dispatches it would have used.
     * The frame save of `mflr` stores the sentinel instead of the caller's real lr, which is dead
     * memory by definition (the store comparison excludes [sp_lo, sp_entry) and the rollback restores
     * it anyway); a function that USES lr for anything but its own return is a call, which this
     * vehicle refuses. */
    s_probe.sp_entry = ctx->gpr[1];
    s_probe.sp_lo = ctx->gpr[1];
    s.lr = TLS_ORACLE_LR;
    s.downcount = ctx->downcount;
    const s64 dc_start = s.downcount;
    s_probe.dc_entry = dc_start;

    /* 5c.46 AP-DE: THE RETURNING PIECE'S SENTINEL GOES IN ITS OWN FRAME SLOT.
     *
     * A split's last piece ends in `blr` and returns the CALLER's lr, which its epilogue restored from
     * `[r1 + lr_slot]` - so the target is data-dependent and neither `stop_pc` nor the dispatch-lr stop
     * can name it. Worse, "stop after one chassis block" does NOT work: the recompiled chunk continues
     * at an in-chunk return target INSIDE one `tls_oracle_call_original` call, so the caller's
     * continuation runs in the same call, its stores are journaled as the piece's, and `pc_end`
     * becomes wherever that chain finally left the chunk (measured: 0x804783B8, oracle 0x80473FF0 vs
     * the body's 0x804781E8, 303 523 wrong pc over 16 rows).
     *
     * So the slot itself is replaced with the sentinel for the duration of the oracle run: the
     * epilogue's `mtlr` then loads an address outside every chunk, `blr` leaves the chunk in the
     * ORIGINAL's own instruction stream, and the run stops exactly at the piece's return. The real
     * value is put back after the rollback - before the native body runs - so the store comparison sees
     * the entry bytes, and `pc_end` is set to the SAVED value, which is the datum the body must return.
     * The write happens while the journal is disarmed, so it is not a guest store and is not compared.
     * `lr_slot` comes from the manifest's `ret:<off>`, which the emitter reads off the plan's own
     * `lwz rX, off(r1)` / `mtlr rX` pair. */
    u32 returning_lr = 0;
    if (lr_slot >= 0) {
        const u32 ea = ctx->gpr[1] + (u32)lr_slot;
        returning_lr = mem_read32(ctx, ea);
        mem_write32(ctx, ea, TLS_ORACLE_LR);
        /* 5c.46 AP-DR: remember the slot, so a sentinel that reaches the chassis can be traced to
         * the probe that wrote it (or to the frame word it was copied into). */
        s_lr_slot_pc = pc; s_lr_slot_ea = ea; s_lr_slot_val = returning_lr; s_lr_slot_pending = 1;
    }

    s_j_cpu = ctx;
    s_j_active = s_j_orig;
    s_j_n = 0;
    s_j_other = 0;
    s_j_overflow = 0;
    s_j_phase = 0;
    s_j_armed = 1;
    /* 5c.46 AP-ED: capture the ORIGINAL's GX FIFO stream instead of letting it into the parser. The
     * parser's global state cannot be rolled back, so the oracle's bytes must never be parsed; they
     * are the reference the native body's own stream is compared against (slot 0). */
    gx_fifo_defer_begin(0);

    if (!tls_oracle_call_original(&s, pc)) {
        s_j_armed = 0;
        gx_fifo_defer_end(0);   /* nothing ran; disarm or the next guest store would be captured */
        tls_ledger_add(pc, 1, 0, 0);
        if (s_native_aborts < 4) {
            s_native_aborts++;
            printf("[NativeCheck] %08X ORACLE-MISSING (no original function at this address) - "
                   "not charged, not compared\n", pc);
            fflush(stdout);
        }
        return 0;
    }
    s_probe.pc_after_first = s.pc;
    /* Stop where the original dispatch ends: at the sentinel (a return whose lr we replaced), at the
     * row's explicit boundary pc (a tail call / a piece's callee), as soon as the run leaves the
     * function's own chunk, or - for a `pc` ROW - as soon as it comes back to the DISPATCH's lr.
     *
     * That last condition is 5c.46 AP-CS. A piece is dispatched by the chassis, so ctx->lr is the
     * address the caller expects to continue at; a piece whose epilogue restores lr FROM THE FRAME
     * (every last piece, and every piece that can take a return path) therefore returns to exactly
     * that pc. Without the condition the oracle only noticed a chunk exit, so when the CALLER lives
     * in the same 16 KB chunk the run CHAINED INTO THE CALLER: fn_80490E38's merge path was charged
     * 3 blocks per call that the original never spent (387 047 calls in one gate run) and the frame
     * moved. With it, the run stops at the function's own return, guard = 0, and the charge is
     * exact. Whole-function rows do not need it (their prologue saved our SENTINEL, so their
     * epilogue restores the sentinel, not entry_lr), which is why it is only armed for `pc` rows. */
    const u32 entry_lr = ctx->lr;
    /* 5c.46 AP-DV: THE ENTRY XER, because a row can disagree about XER[CA] while agreeing about
     * XER at its own boundary (an `addze` consumes CA and then writes it back to the same value), so
     * the boundary comparison cannot tell "CA was wrong" from "CA was right". Recorded for the
     * TLS_NATIVE_REGDIF dump only. */
    const u32 entry_xer = (u32)ctx->xer;
    (void)entry_xer;
    const u32 entry_chunk = tls_chunk_base(pc);
    /* 5c.46 AP-DL: A YIELDING REGION IS EXACTLY ONE DISPATCH, so it needs no re-dispatch at all.
     *
     * The loop below exists for a row whose oracle run has to be pushed past a boundary the row did
     * not name: it re-enters the chunk at whatever pc the previous call stopped at, which is how the
     * probe discovered an over-charge (AP-DH's 1 057-block row) and how it reached the loop head past
     * an unnamed continuation (AP-DK: guard=1). But for a row whose BODY is the yielding form, the
     * contract is not "eventually stop somewhere the row named" - it is "stop WHERE THE ORIGINAL'S
     * DISPATCH STOPPED", because the body reproduces every hand-over test the chunk has (a back edge,
     * a backward call's pre-call test, a call's `return_dispatch` continuation). One chunk call from
     * the row's pc IS one dispatch: the chunk chains through `return_dispatch_` and the counted-loop
     * helper inside that call by itself. So the first pc it returns IS the truth to compare against,
     * and re-dispatching could only ever hide a body that stopped in the wrong place.
     *
     * `guard` is therefore 0 for these rows by construction, which is what the accepted 45 yield rows
     * already measured (804 232 calls over three in-block-call rows, every one charged 0 blocks) - so
     * this changes no accepted row's behaviour and makes the continuation a checkable boundary. */
    const int one_dispatch_row = one_dispatch;
    /* 5c.46 AP-EM: THE STOP AT `entry_lr` MUST BE OUR *OWN* RETURN, NOT A NESTED ONE.
     *
     * AP-CS's rule ("a `pc` row stops as soon as the run comes back to the DISPATCH's lr") is right
     * for a row whose caller's continuation is outside the function - but a row that the function
     * calls RECURSIVELY is entered with `lr` pointing at a label INSIDE its own region, and then every
     * nested activation also returns to that same pc. The rule fired on the first nested return,
     * stopped the oracle with the outer frames still live, and the body (which runs to its own exit
     * and pops them) then disagreed on r1 and nothing else.
     *
     * Measured (row 0x800D4280, `bloom_renderExtractPass`, entry_lr = 0x800D4530 which is also its
     * own internal `goto` target): 176 calls in a 3 520-frame run, 122 with `first=gpr1`, native
     * 0x80899238 against oracle 0x80898F98 / 0x808990D8 / 0x80898E78 (0x60 .. 0xDC0 apart, varying
     * with the depth of the activation that happened to return), while pc_end = lr = 0x800D4530 and
     * every store agreed - the oracle had simply stopped k frames too deep.
     *
     * The frame pointer distinguishes them exactly: our own epilogue has already restored r1 to the
     * entry value, while a nested return leaves r1 below it (every activation pushes its own frame).
     * `>=` rather than `==` so a function that restores MORE than it pushed still qualifies. */
    while (!one_dispatch_row &&
           s.pc != TLS_ORACLE_LR && !tls_is_stop_pc(s.pc, stops, nstops) &&
           !(stop_at_entry_lr && s.pc == entry_lr && s.gpr[1] >= s_probe.sp_entry) &&
           tls_chunk_base(s.pc) == entry_chunk &&
           ++guard < 200000u && !s.exception) {
        if (!tls_oracle_call_original(&s, s.pc)) break;
        /* Sample the stack pointer between blocks: the lowest value reached is the frame base, and
         * the bytes in [sp_lo, sp_entry) are the callee's own frame - dead after the return, so the
         * store comparison skips them (see tls_native_compare_byte). */
        if (s.gpr[1] < s_probe.sp_lo) s_probe.sp_lo = s.gpr[1];
    }
    s_j_armed = 0;
    /* 5c.46 AP-ED: the oracle's GX FIFO stream is complete. Close the capture and keep it as slot 0 -
     * it must NOT be published: the native body's stream is what the guest's parser will receive. */
    {
        const u32 fifo_orig = gx_fifo_defer_end(0);
        if (gx_fifo_defer_overflow(0)) {
            printf("[NativeCheck] %08X FIFO-DEFER-OVERFLOW: the original's GX stream is longer than "
                   "%u B - the stream cannot be compared, so this row is not acceptable\n",
                   pc, (unsigned)GX_FIFO_DEFER_MAX);
            fflush(stdout);
            exit(3);
        }
        (void)fifo_orig;
    }
    /* 5c.46 AP-DI: DID IT STOP AT A LOOP HEAD, or at an exit? A yield is the one stop that leaves lr
     * alone (a back edge never writes it), so the lr check must not fire on it - and the row's own
     * body pays the cycles, so the oracle's must not be charged twice. */
    s_probe.at_yield = tls_is_stop_pc(s.pc, stops, nstops);
    /* 5c.46 AP-DH: A ROW THAT CHARGED A LOT IS A ROW TO EXPLAIN, not to accept. A region row that
     * absorbs a loop is supposed to charge the original's suspensions - but the FIRST region batch
     * produced row 0x800C0AF0 at ~1 019 blocks per call over 1 080 436 calls (1.1 G blocks, the whole
     * run's budget) while the body itself made one pass, and the gate then never reached the title.
     * One capped line per over-charged ROW names the row and what the oracle actually ran. */
    if (guard > 64u && s_native_overcharge_reports < 12) {
        u32 i, seen = 0;
        for (i = 0; i < s_native_overcharge_n; i++)
            if (s_native_overcharge_pc[i] == pc) { seen = 1; break; }
        if (!seen && s_native_overcharge_n < 12) {
            s_native_overcharge_pc[s_native_overcharge_n++] = pc;
            s_native_overcharge_reports++;
            printf("[NativeDiag] %08X OVER-CHARGE guard=%u pc_end=%08X stop_lr=%08X entry_lr=%08X "
                   "lr_slot=%d dc_entry=%lld dc_used=%lld\n",
                   pc, guard, s.pc, (u32)s.lr, ctx->lr, lr_slot, (long long)dc_start,
                   (long long)(dc_start - s.downcount));
            fflush(stdout);
        }
    }

    /* Capture the original's final bytes at every range it stored to, then undo exactly those
     * stores (reverse order, so multiple writes to one address unwind correctly). */
    for (u32 i = 0; i < s_j_n; i++) tls_journal_capture_after(ctx, &s_j_orig[i]);
    for (u32 i = s_j_n; i-- > 0;) tls_journal_restore(ctx, &s_j_orig[i]);
    s_j_orig_n = s_j_n;
    /* Put the caller's real lr back into the frame slot the sentinel replaced (5c.46 AP-DE), so the
     * native body reads the same bytes the original would have. */
    if (lr_slot >= 0) { mem_write32(ctx, ctx->gpr[1] + (u32)lr_slot, returning_lr); s_lr_slot_pending = 0; }

    if (s_j_overflow) {
        /* The undo is incomplete: continuing would measure memory the oracle double-wrote. */
        printf("[NativeCheck] %08X JOURNAL-OVERFLOW: the original made more than %u stores in "
               "one call - the rollback is incomplete, stopping rather than measuring corrupt "
               "memory\n", pc, (unsigned)TLS_JOURNAL_CAP);
        fflush(stdout);
        exit(3);
    }
    if (s_j_other != 0) {
        s_native_nonram++;
        /* 5c.46 AP-DG: this print has its OWN cap (16 distinct rows) instead of sharing the 4-line
         * abort cap. A gate run with a GX-FIFO-writing piece in it reported exactly one pc because the
         * shared cap was spent, and the class is what the next batch has to remove; a run that names
         * one row out of three costs another 5-minute gate to find the second. */
        if (s_native_nonram_reports < 16) {
            s_native_nonram_reports++;
            printf("[NativeCheck] %08X NON-RAM-STORE at %08X: the original wrote through an "
                   "external hook (%u store(s)) - it cannot be undone, so this migration is NOT "
                   "acceptable\n", pc, s_j_other_ea, s_j_other);
            fflush(stdout);
        }
    }

    s_probe.exception = s.exception;
    s_probe.blocks = guard;
    s_probe.dcyc = dc_start - s.downcount;
    s_probe.oracle_r3 = (u32)s.gpr[3];
    memcpy(&s_probe.oracle_fpr1, &s.fpr[1], sizeof(u64));
    /* 5c.46 AP-DM: the whole register file as the ORIGINAL's dispatch left it. */
    for (u32 i = 0; i < 32u; i++) s_probe.oracle_gpr[i] = (u32)s.gpr[i];
    for (u32 i = 0; i < 32u; i++) memcpy(&s_probe.oracle_fpr[i], &s.fpr[i], sizeof(u64));
    for (u32 i = 0; i < 32u; i++) memcpy(&s_probe.oracle_ps1[i], &s.ps1[i], sizeof(u64));
    s_probe.oracle_cr = (u32)s.cr;
    s_probe.oracle_xer = (u32)s.xer;
    s_probe.oracle_ctr = (u32)s.ctr;
    s_probe.oracle_fpscr = (u32)s.fpscr;
    s_probe.oracle_msr = (u32)s.msr;
    s_probe.oracle_hid2 = (u32)s.hid2;
    s_probe.oracle_reserve_addr = (u32)s.reserve_addr;
    s_probe.oracle_reserve_valid = s.reserve_valid ? 1u : 0u;
    for (u32 i = 0; i < 8u; i++) s_probe.oracle_gqr[i] = (u32)s.gqr[i];
    for (u32 i = 0; i < 16u; i++) s_probe.oracle_sr[i] = (u32)s.sr[i];
    /* 5c.46 AP-DH: THE RUN STOPPED SOMEWHERE, AND THAT PLACE NAMES THE EXIT. A region row may end at
     * a CALL (the run left the chunk at the callee) or at a RETURN (the frame-slot sentinel stopped
     * it), and which one is data-dependent - the whole point of a multi-exit body. So:
     *     sentinel reached  -> the saved frame value, which is what the body returns (AP-DF)
     *     anywhere else     -> the pc it stopped at, which is the callee / tail / boundary pc
     * For the 16 returning pieces of AP-DF the two rules agree to the byte (their only exit is the
     * blr), so this is a generalisation and not a change. */
    s_probe.pc_end = (lr_slot >= 0 && s.pc == TLS_ORACLE_LR) ? returning_lr : s.pc;
    /* The lr the ORIGINAL's block left behind is what its successor returns through: the cross-chunk
     * call instruction is `ctx->lr = <cont>; ctx->pc = <callee>; return;`. Captured here so a row
     * with SEVERAL call exits - which no single manifest column can name - still has its
     * continuation checked, and so a body that sets the wrong one is caught (AP-DH). */
    s_probe.stop_lr = (u32)s.lr;

    if (s.exception || guard >= 200000u) {
        /* 5c.46 AP-ED: the body will not run, so the ORIGINAL's captured GX stream is the only one
         * the guest can get. Publish it rather than dropping the commands the original emitted - the
         * row is already refused by the ORACLE-ABORT line, so this only keeps the frame faithful. */
        gx_fifo_defer_publish(0);
        tls_ledger_add(pc, 1, 0, 0);
        if (s_native_aborts < 4) {
            s_native_aborts++;
            printf("[NativeCheck] %08X ORACLE-ABORT exception=%08X pc=%08X guard=%u - not "
                   "charged, not counted as a mismatch\n", pc, s.exception, s.pc, guard);
            fflush(stdout);
        }
        return 0;
    }

    if (s_native_mode & 2) {
        /* Charging, exactly: `guard` is the number of further dispatches the original's dispatch
         * would have used (the first one is already counted by the block loop), and the cycles are
         * the original's own decrementer usage, which decide how many dispatches a frame's loops
         * cost because a back edge suspends only while the decrementer is exhausted.
         *
         * NO ONE-BLOCK CORRECTION IS NEEDED - the sentinel oracle already accounts for chaining.
         * A migrated function is reached when its caller's chunk RETURNS to the chassis at a
         * cross-chunk `bl` (an intra-chunk `bl` is compiled as a direct goto and never dispatches
         * the callee at all), so the callee's `blr` targets a pc in ANOTHER chunk:
         * `return_dispatch_<callee_chunk>` has no case for it and returns to the chassis even with a
         * fresh decrementer. The original therefore never chains past the callee's return, and
         * `guard` - the suspensions inside the function - is the exact difference. (AP-CL measured
         * the alternative: a -1 credit over-credits every cross-chunk call.) */
        s_probe.chained = s.downcount > tls_oracle_chain_threshold();
        /* 5c.46 AP-CP: a tail call whose target is in the SAME chunk never left the chunk in the
         * original - `b <target>` was an in-chunk goto, so the callee ran inside the same block and
         * the chassis never dispatched it. The native case returns the target pc and the chassis
         * dispatches it as its own block, so give exactly one block back. A target in ANOTHER chunk
         * is the opposite case: the chunk returned to the chassis in both paths, no adjustment. */
        {
            const int same_chunk_tail = tail_credit && (nstops > 0) &&
                                        (tls_chunk_base(stops[0]) == entry_chunk);
            /* 5c.46 AP-DE: the same rule for a RETURNING piece, whose target is the frame-restored
             * caller lr and is therefore only known after the run. A target in ANOTHER chunk is the
             * ordinary case: the chunk returned to the chassis in both worlds, so no adjustment. */
            /* 5c.46 AP-EN: AND THE RUN MUST ACTUALLY HAVE ENDED AT THE RETURN.
             *
             * `lr_slot >= 0` says the row CAN return through its frame, not that this call DID: a
             * region row with a call or an indirect exit takes that exit on a path that never reads
             * the slot, and the original did NOT chain there - `ctx->lr = <cont>; ctx->pc = <callee>;
             * return;` ends its block at the site in both worlds, so nothing is owed back. Before
             * this test the credit was armed by the row's SHAPE and fired on those exits too,
             * whenever the decrementer happened to be fresh; `s.pc` is the discriminator, because the
             * sentinel is what a real return lands on (`s_probe.pc_end` already uses exactly this
             * expression), and the declined cases are counted so the size of the class is visible in
             * the [NativeCharge] line instead of having to be argued from the ledger residual. */
            const int returned = (lr_slot >= 0) && (s.pc == TLS_ORACLE_LR);
            const int same_chunk_return = returned &&
                                          (tls_chunk_base(returning_lr) == entry_chunk);
            if ((lr_slot >= 0) && !returned && (tls_chunk_base(returning_lr) == entry_chunk) &&
                s_probe.chained)
                s_native_ret_declined++;   /* AP-EN: a RETURN-shape credit on a NON-return exit */
            /* 5c.46 AP-DW: AND THE BUDGET TEST AP-DE'S ATTEMPT LACKED. `return_dispatch_<base>`
             * chains at a same-chunk target only while the decrementer is NOT exhausted:
             *
             *     if (ctx->downcount <= -(s64)DOLRECOMP_C_LOOP_CYCLE_BUDGET) return;  <- chassis
             *     switch (ctx->pc) { case <a label of THIS chunk>: goto label_...; }  <- CHAINS
             *
             * With a chained return the original spent ONE block where the native world spends two
             * (the piece's dispatch, then the chassis dispatching the continuation it handed back),
             * so exactly one block is owed back. With an exhausted decrementer - or a target in
             * another chunk - the original dispatched the target too, so a credit there gives back a
             * block the original spent: that is why AP-DE's unconditional credit moved the content
             * frame and was reverted, and `s_probe.chained` is the same test `return_dispatch_`
             * makes, evaluated on the ORACLE's own downcount as its `blr` left it.
             *
             * MEASURED on the accepted 1 719-row set at 3 520 frames (chg_base3520.log, one gate's
             * worth of content): 76 rows, 119 897 chained against 4 844 741 exhausted. The credit is
             * therefore 119 897 blocks, i.e. 43 369 338 -> 43 249 441, and it is NOT a rounding
             * detail: `g_native_charged_blocks` is added to the chassis block counter that cuts each
             * field's budget, so the over-charge made the port advance ~0.3 % less guest work per
             * field than the original did. Charging it correctly moves the picture references, which
             * is why this is its own batch with its own argued re-record (AP-DW). */
            const int ret_chained = same_chunk_return && s_probe.chained;
            const int charged_blocks = (int)guard - (same_chunk_tail ? 1 : 0)
                                                    - (ret_chained ? 1 : 0);
            if (same_chunk_tail) s_native_tail_credit++;
            /* 5c.46 AP-DE: a returning piece is otherwise charged like EVERY other piece row - zero,
             * because its block is one the original's dispatch already counted. */
            if (same_chunk_return) s_native_ret_pieces++;
            if (ret_chained) s_native_ret_credit++;
            /* 5c.46 AP-DR: and WHETHER the original would have chained there. `s.downcount` is the
             * decrementer as the original's `blr` left it, so `s_probe.chained` is exactly the test
             * `return_dispatch_<base>` makes before its switch. Counted, never charged - see the note
             * above tls_retch_add for why it is a batch of its own and not this row's story. */
            if (s_retch_on < 0) s_retch_on = getenv("TLS_NATIVE_RETCHAIN") ? 1 : 0;
            if (s_retch_on && lr_slot >= 0 && same_chunk_return)
                tls_retch_add(pc, s_probe.chained);
            if (s_probe.at_yield) s_native_yield_calls++;
            tls_native_charge(charged_blocks);
            tls_ledger_add(pc, 0, 1, (s64)charged_blocks);
        }
        /* 5c.46 AP-DI: a YIELDING row's body pays the chunk's own per-block decrementer costs as it
         * runs, so subtracting the oracle's cycles as well would charge the same cycles twice and
         * drain the guest's decrementer faster than the original ever did (that double-count is
         * exactly the feedback loop AP-DH measured: dc_entry fell, every call suspended earlier). */
        if (!self_dc) ctx->downcount -= (dc_start - s.downcount);
        if (s_probe.chained) g_native_charged_chained_calls++;
    }

    /* Phase B: journal the native body's own stores so verify can compare them. */
    s_j_active = s_j_native;
    s_j_n = 0;
    s_j_phase = 1;
    s_j_armed = 1;
    /* 5c.46 AP-ED: and capture the NATIVE body's GX FIFO stream as slot 1. It is compared against the
     * oracle's slot 0 and then published by tls_native_verify - exactly one stream reaches the parser
     * per dispatch, which is the whole point of the form. */
    gx_fifo_defer_begin(1);
    s_probe.active = 1;
    if (!(s_native_mode & 2)) tls_ledger_add(pc, 0, 0, 0);
    return 1;
}

/* 5c.46 AP-CP: a migration whose oracle run stops at an explicit pc - a tail call now, and a call
 * continuation when the `bl` split lands - instead of at the chunk boundary. ONLY this probe earns
 * the AP-CP same-chunk credit: its `b <target>` was a goto in the original, so the dispatch the
 * native case spends at the target is one the original never spent. */
int tls_native_probe_tail(CPUState* ctx, u32 pc, u32 stop_pc) {
    return tls_probe_impl(ctx, pc, &stop_pc, stop_pc ? 1 : 0, 1, -1, 1, 0, 0);
}

/* 5c.46 AP-CS: the probe a `pc` ROW uses. Same as the tail probe (an explicit boundary pc when the
 * row has one) PLUS the "the run came back to the dispatch's lr" stop, which is what makes a piece
 * verifiable and exactly charged when its caller lives in the same chunk - see the loop's comment.
 * A piece boundary is a CALLEE (guaranteed in another chunk by port_native.load) or nothing, so it
 * takes no same-chunk credit; AP-DI made that explicit rather than incidental. */
int tls_native_probe_piece(CPUState* ctx, u32 pc, u32 stop_pc) {
    return tls_probe_impl(ctx, pc, &stop_pc, stop_pc ? 1 : 0, 1, -1, 0, 0, 0);
}

/* 5c.46 AP-EA: THE DYNAMIC EXIT'S PROBE. A piece whose own exit is an INDIRECT transfer computes its
 * target at run time, so neither the manifest nor the oracle can name the pc to stop at - but neither
 * needs to: the chunk's own text for `bctrl`/`bctr` is `ctx->pc = target; return;`, i.e. the
 * original's block ends at the instruction whatever the target is, so ONE call of the original is
 * exactly the dispatch the row replaces, and `pc_end` IS the target. `verify_piece` already compares
 * the body's pc against `pc_end`, so the dynamic value needs no special case there.
 *
 * Why no credit: unlike a same-chunk RETURN (AP-DW), the bctrl ends the original's block even when the
 * target is inside the same 16 KiB chunk, because the chunk does not goto a computed target. The
 * chassis dispatches the target in both worlds, so `guard` is 0 and the row charges nothing - only the
 * oracle's own cycles, which `self_dc = 0` leaves to the standard accounting.
 *
 * `lr_slot` >= 0 when the same region can also RETURN through its frame (a `ret:<off>,dyn` row): the
 * sentinel goes in that slot as for any returning piece, and the target of THOSE paths is the restored
 * caller lr, which is exactly what the body returns. */
int tls_native_probe_dyn(CPUState* ctx, u32 pc, int lr_slot) {
    return tls_probe_impl(ctx, pc, NULL, 0, 0, lr_slot, 0, 0, 1);
}

/* 5c.46 AP-DI: THE LOOP REGION'S PROBE. A region that contains a back edge hands the LOOP HEAD to the
 * chassis behind the chunk's own `downcount <= -BUDGET` test, so:
 *   - the oracle is stopped at EVERY head the row names (a region can hold several loops, and the
 *     first one its control flow reaches is the one the body must return);
 *   - `guard` is then 0 by construction: the suspension it stopped at is one the chassis was going to
 *     dispatch anyway, so the row charges NOTHING (the piece protocol's zero, now with a reason);
 *   - NO same-chunk credit, unlike a tail: a tail was a goto in the original, this is a real dispatch;
 *   - NO cycle charge: the body pays the chunk's own per-block decrementer costs, which is the only
 *     way its keep-or-hand-over test can fire at the same iteration the original did.
 * The body's stores, r-registers and the pc it returns are checked exactly as for any region row. */
int tls_native_probe_loops(CPUState* ctx, u32 pc, const u32* heads, int nheads, int lr_slot) {
    return tls_probe_impl(ctx, pc, heads, nheads, 1, lr_slot, 0, 1, 1);
}

/* The plain entry: the oracle stops at the sentinel (a return) or at the chunk boundary. */
/* 5c.46 AP-DE: THE RETURNING PIECE. A split function's LAST piece ends in `blr` and returns the
 * CALLER's lr, which the epilogue restored from the frame - so its target is data-dependent and
 * neither stop above can name it. The piece IS one block, so the oracle runs that block and stops;
 * the charge gives one block back when the target stayed in the piece's own chunk (there the
 * original's chained shape covered the caller's continuation too, and the chassis now dispatches
 * it). The `--plan --asm` shape the emitter requires - `lwz rX, off(r1)` feeding `mtlr rX` - is what
 * makes the body's returned pc and pc_end the same datum. */
int tls_native_probe_piece_return(CPUState* ctx, u32 pc, u32 lr_slot) {
    return tls_probe_impl(ctx, pc, NULL, 0, 0, (int)lr_slot, 0, 0, 0);
}

int tls_native_probe(CPUState* ctx, u32 pc) {
    return tls_probe_impl(ctx, pc, NULL, 0, 0, -1, 0, 0, 0);
}

/* 5c.46 AP-CQ: a piece's own checks live in tls_native_verify_piece, which then calls
 * tls_native_verify for the stores. This flag keeps the whole-function lr invariant below from
 * firing on a `pc` row, where the lr is the callee's return address by construction. */
static int s_verify_is_piece;

/* 5c.46 AP-ET: A LEAF ROW'S CR IS NOT COMPARED ANYWHERE ELSE. The register comparison lives in
 * tls_native_verify_piece, which the chassis only calls for `pc` rows; a leaf row (u32/void/s32/f32
 * result) goes through tls_native_verify, which compares the STORES and the RESULT REGISTER and
 * nothing else. So the lazy-CR0 class could be fixed on 36 leaf rows and not one instrument would
 * read it - the same shape as AP-EP's FP guard, except here a counter CAN be built: the oracle has
 * already written the guest's CR (every chunk compare writes it), so the value is there to compare.
 *
 * TLS_NATIVE_LEAFREGS=1 (with TLS_NATIVE_CHECK=1, which arms the probe) compares CR at every leaf
 * row's exit and counts it per row. CR ONLY, deliberately: the full register file on the leaf path
 * is a much larger question (the accepted state already disagrees with itself on ps1/fpr for some
 * rows), and this instrument exists to answer the CR one. Off by default, one getenv lookup. */
#define TLS_LEAF_PCS 4096
static struct { u32 pc; u32 n; u32 bad; } s_leaf_pc[TLS_LEAF_PCS];
static u32 s_leaf_pc_n;
static u32 s_leaf_cr_calls, s_leaf_cr_bad;
static int s_leafregs_on = -1;

/* Compare the native body's result and stores against the original's, and print the evidence.
 * `ret_kind`: 0 = integer result in r3, 1 = f32 result in fpr1, 2 = void (memory is the only
 * observable, which is exactly what the store comparison is for). */
void tls_native_verify(CPUState* ctx, u32 pc, u32 value, int ret_kind) {
    /* 5c.46 AP-ED: CLOSE THE GX FIFO CAPTURE FIRST, whatever else this call decides to do.
     *
     * A row whose probe was refused (ORACLE-MISSING / ORACLE-ABORT) still runs its body - the
     * generated case does not test the probe's return - and a capture left armed would swallow
     * every later guest write to the pipe, i.e. the run would go black exactly as AP-DG's 24 697
     * NON-RAM-STORE gate did. So the close-and-publish is unconditional and happens before the
     * `s_probe.active` test; the COMPARISON only runs when a probe was actually laid down. */
    {
        const int have_probe = s_probe.active;
        const u32 n_native = gx_fifo_defer_end(1);
        if (gx_fifo_defer_overflow(1)) {
            printf("[NativeCheck] %08X FIFO-DEFER-OVERFLOW (native body): the body's GX stream is "
                   "longer than %u B - stopping rather than comparing a truncated stream\n",
                   pc, (unsigned)GX_FIFO_DEFER_MAX);
            fflush(stdout);
            exit(3);
        }
        /* 5c.46 AP-ED: THE GX FIFO STREAM IS THE SECOND OBSERVABLE. The body ran with the deferred
         * feed armed, so its write-gather-pipe bytes are in slot 1 and the original's are in slot 0,
         * and NOTHING has reached the parser yet. Compare the two streams, then publish the body's,
         * so the guest's command stream is the one this row emitted and exactly one stream is
         * parsed. A row with no FIFO stores takes the same path with two empty streams and costs one
         * pair of integer compares. */
        if (have_probe && (gx_fifo_defer_len(0) != 0 || n_native != 0)) {
            const u32 bad = gx_fifo_defer_compare();
            s_native_fifo_calls++;
            s_native_fifo_bytes += gx_fifo_defer_len(0) + n_native;
            if (bad != 0) {
                s_native_fifo_bad++;
                if (gx_fifo_defer_len(0) != n_native) s_native_fifo_lenskew++;
                if (s_native_fifo_reports < 16) {
                    s_native_fifo_reports++;
                    printf("[NativeCheck] %08X MISMATCH-FIFO %u byte(s) differ over the two stream(s) "
                           "(oracle %u B, native %u B)\n", pc, bad, gx_fifo_defer_len(0), n_native);
                    fflush(stdout);
                }
            }
        }
        /* Published whatever the comparison said: the row's own bytes are the row's effect, and a
         * mismatch is already reported above - publishing the ORACLE's stream instead would make the
         * picture come out right while hiding the defect this check exists to name. */
        gx_fifo_defer_publish(1);
    }

    if (!s_probe.active) return;
    s_j_armed = 0;
    s_probe.active = 0;

    if (s_j_overflow) {
        printf("[NativeCheck] %08X JOURNAL-OVERFLOW (native body): more than %u stores - stopping "
               "rather than comparing an incomplete journal\n", pc, (unsigned)TLS_JOURNAL_CAP);
        fflush(stdout);
        exit(3);
    }
    s_j_native_n = s_j_n;
    for (u32 i = 0; i < s_j_n; i++) tls_journal_capture_after(ctx, &s_j_native[i]);


    /* THE ASSERTION THE ORACLE NEVER MADE: the two bodies must leave guest memory equal. */
    if (s_j_orig_n != 0 || s_j_native_n != 0) {
        s_native_mem_calls++;
        s_native_mem_stores += s_j_orig_n + s_j_native_n;
        if (tls_native_compare_memory(pc) == 0) {
            /* equal - the interesting half of the evidence is the summary line at exit */
        }
    }

    /* 5c.46 AP-ET: THE LEAF ROW'S CR. Every compare in the oracle's run wrote s_probe.oracle_cr, and
     * no instrument on this path has ever looked at it (see s_leaf_pc's comment). CR only, and only
     * when TLS_NATIVE_LEAFREGS is armed. */
    if (s_leafregs_on < 0) s_leafregs_on = getenv("TLS_NATIVE_LEAFREGS") ? 1 : 0;
    if (s_leafregs_on) {
        u32 i;
        s_leaf_cr_calls++;
        for (i = 0; i < s_leaf_pc_n; i++)
            if (s_leaf_pc[i].pc == pc) { s_leaf_pc[i].n++; break; }
        if (i == s_leaf_pc_n && s_leaf_pc_n < TLS_LEAF_PCS) {
            s_leaf_pc[s_leaf_pc_n].pc = pc;
            s_leaf_pc[s_leaf_pc_n].n = 1;
            s_leaf_pc[s_leaf_pc_n].bad = 0;
            s_leaf_pc_n++;
        }
        if ((u32)ctx->cr != s_probe.oracle_cr) {
            s_leaf_cr_bad++;
            if (i < s_leaf_pc_n && s_leaf_pc[i].bad++ == 0 && s_native_reports < 8) {
                s_native_reports++;
                printf("[NativeLeafCR] %08X  ** cr disagreed: native=%08X oracle=%08X **\n", pc,
                       (u32)ctx->cr, s_probe.oracle_cr);
                fflush(stdout);
            }
        }
    }

    if (s_native_mode & 1) {
        int equal = 1;
        u32 shown_mine = value;          /* what the mismatch line reports: the COMPARED values */
        u32 shown_theirs = (u32)s_probe.oracle_r3;
        if (ret_kind == 1) {
            /* The row's result is an f32 in fpr1. The oracle holds the extended f64 form, so the
             * comparison is on the f32 value (and NaNs compare equal, as a bit-compare would not). */
            f64 oracle_fpr;
            f32 a = (f32)ctx->fpr[1];
            memcpy(&oracle_fpr, &s_probe.oracle_fpr1, sizeof(oracle_fpr));
            f32 b = (f32)oracle_fpr;
            memcpy(&shown_mine, &a, sizeof(shown_mine));
            memcpy(&shown_theirs, &b, sizeof(shown_theirs));
            equal = (shown_mine == shown_theirs) || (isnan(a) && isnan(b));
        } else if (ret_kind == 3) {
            /* 5c.46 AP-CN: an f64 result (e.g. runtime_clampDouble, a double argument in f1 and an
             * s32 in r3). Compare the full 64 bits; an f32 compare would hide a 1-ulp difference and
             * is what a `f32` row would have done. */
            u64 mine, theirs;
            f64 oracle_value;
            memcpy(&mine, &ctx->fpr[1], sizeof(mine));
            memcpy(&oracle_value, &s_probe.oracle_fpr1, sizeof(oracle_value));
            theirs = s_probe.oracle_fpr1;
            equal = (mine == theirs) || (isnan(ctx->fpr[1]) && isnan(oracle_value));
            shown_mine = (u32)(mine >> 32);
            shown_theirs = (u32)(theirs >> 32);
        } else if (ret_kind == 0) {
            equal = (u32)s_probe.oracle_r3 == value;
        }
        if (!equal && s_native_reports < 8) {
            s_native_reports++;
            printf("[NativeCheck] %08X MISMATCH %s native=%08X oracle=%08X g3=%08X g4=%08X g5=%08X "
                   "g6=%08X lr=%08X\n", pc, ret_kind == 1 ? "fpr1" : (ret_kind == 3 ? "fpr1-hi64" : "r3"), shown_mine, shown_theirs,
                   s_probe.g3, s_probe.g4, s_probe.g5, s_probe.g6, ctx->lr);
            /* TLS_NATIVE_DIAG=1: WHY the two disagreed. Every oracle run is clamped now, so the
             * fields below are the ones that can still differ: how far the original ran, where
             * its blocks stopped, and whether this dispatch started a fresh slice. */
            if (getenv("TLS_NATIVE_DIAG")) {
                printf("[NativeDiag] %08X guard=%u pc_entry=%08X pc_after_first=%08X pc_end=%08X "
                       "dc_entry=%lld dc_end=%lld chained=%d exc=%08X\n",
                       pc, s_probe.blocks, pc, s_probe.pc_after_first, s_probe.pc_end,
                       (long long)s_probe.dc_entry, (long long)(s_probe.dc_entry - s_probe.dcyc),
                       s_probe.chained, s_probe.exception);
            }
            fflush(stdout);
        }
        /* 5c.46 AP-CR: THE WHOLE-FUNCTION lr INVARIANT. A non-`pc` row's case ends with
         * `ctx->pc = ctx->lr`, so ctx->lr must still be the address the ORIGINAL's `blr` returned
         * to. Until now nothing compared it: a body that clobbered lr (an in-block call left the
         * helper's sentinel there, a callee's clobber leaked) would send the guest somewhere else
         * and only the picture could notice. The oracle's run ends at the sentinel exactly when the
         * original returned, so that is when the invariant is meaningful. */
        if (!s_verify_is_piece && s_probe.pc_end == TLS_ORACLE_LR &&
            ctx->lr != s_probe.entry_lr) {
            s_native_lr_bad++;
            if (s_native_reports < 8) {
                s_native_reports++;
                printf("[NativeCheck] %08X MISMATCH-LR native=%08X entry=%08X (the original returned "
                       "to its caller's lr and the case continues at ctx->lr)\n", pc, ctx->lr,
                       s_probe.entry_lr);
                fflush(stdout);
            }
        }
    }

    if (s_native_trace_left > 0 && (s_native_trace_pc == 0u || s_native_trace_pc == pc)) {
        s_native_trace_left--;
        printf("[NativeTrace] %08X frame=%d lr=%08X g3=%08X g4=%08X g5=%08X g6=%08X blocks=%u "
               "dcyc=%lld oracle_r3=%08X native_r3=%08X stores o=%u n=%u pc_end=%08X dc=%lld "
               "dce=%lld\n",
               pc, g_runner_current_frame, ctx->lr, s_probe.g3, s_probe.g4, s_probe.g5,
               s_probe.g6, 1u + s_probe.blocks, (long long)s_probe.dcyc, s_probe.oracle_r3,
               value, s_j_orig_n, s_j_native_n, s_probe.pc_end,
               (long long)ctx->downcount, (long long)s_probe.dc_entry);
        fflush(stdout);
    }
}

/* The store half of the acceptance evidence: one line per run, printed when the check ran or was
 * asked for. `0 mismatch(es)` over N stored bytes is what "accepted on its stores" means. */
void tls_native_mem_summary(void) {
    if (!s_native_mem_calls && !getenv("TLS_NATIVE_CHECK")) return;
    printf("[NativeMem] %u call(s) stored, %llu store(s) journaled (original + native), %llu byte(s) "
           "compared, %llu differing byte(s), %llu byte(s) in the callee's own stack frame (skipped), "
           "%u call(s) whose original wrote non-RAM memory\n",
           s_native_mem_calls, (unsigned long long)s_native_mem_stores,
           (unsigned long long)s_native_mem_bytes, (unsigned long long)s_native_mem_bad,
           (unsigned long long)s_native_mem_stack, s_native_nonram);
    /* 5c.46 AP-ED: the GX FIFO half of the same evidence. `stores` is the count the write-gather-pipe
     * defer captured instead of refusing (it used to be a NON-RAM-STORE, i.e. a held row), `calls` is
     * how many probe+body pairs actually had GX traffic, and `differing` is the acceptance number. A
     * run whose `stream(s) compared` is 0 is the inert-arm measurement, not a pass. */
    printf("[NativeFifo] %u write-gather-pipe store(s) deferred, %u stream(s) compared over %llu "
           "byte(s), %llu differing, %u length skew(s), %u capture(s) taken / %llu byte(s) total; "
           "%u pipe store(s) reached the external hook while a capture was armed\n",
           s_native_fifo_stores, s_native_fifo_calls, (unsigned long long)s_native_fifo_bytes,
           (unsigned long long)s_native_fifo_bad,
           s_native_fifo_lenskew, gx_fifo_defer_streams(), (unsigned long long)gx_fifo_defer_total_bytes(),
           gx_fifo_defer_store_calls_total());
    fflush(stdout);
}

/* ============================================================================================
 * 5c.46 AP-CQ - THE CONTINUATION SPLIT'S CHECK: A PIECE'S RESULT IS THE PC IT CONTINUES AT.
 *
 * A `pc` row (manifest return kind `pc`) does not compute a value in r3 - it decides WHERE the
 * guest goes next, so the thing to compare is that pc, and until now it was not compared at all
 * (the generated case called tls_native_verify(..., ret_kind 2), i.e. "memory only"). The oracle
 * already ends at exactly the boundary the piece claims: the loop in tls_probe_impl stops when the
 * run reaches the sentinel (a RETURN whose lr we replaced) or leaves the function's chunk (a CALL
 * or TAIL CALL to another chunk), and that pc is s_probe.pc_end. So:
 *
 *   expected = (pc_end == TLS_ORACLE_LR) ? entry_lr : pc_end
 *
 * the sentinel mapping exists because a body that RETURNS reports cpu->lr, while the oracle's own
 * `blr` went to the sentinel instead. For a piece that ends at a call (`stop` = the callee pc), the
 * oracle's pc_end IS the callee pc, so the body's returned target is checked directly.
 *
 * THE CONTINUATION ITSELF IS CHECKED TOO. A piece that ends at a `bl` must leave `ctx->lr` = the pc
 * the callee returns to (the manifest's 6th column), because the chassis dispatches the callee and
 * the callee's `blr` uses that lr verbatim. `expected_lr != 0` only when the piece's boundary was a
 * call (`pc_end != sentinel`), so a piece that took its RETURN path is not asked about lr.
 *
 * What this closes: before it, a split piece could hand the chassis the wrong next pc (a wrong tail
 * target, a wrong continuation, or a wrong lr) and the run would still say "0 differing bytes",
 * because neither was part of the comparison. The gate would have caught a resulting picture change
 * eventually; this names the row immediately.
 * ============================================================================================ */
static u32 s_native_pc_bad;
static u32 s_native_pc_checked;
static u32 s_native_dc_bad;   /* 5c.46 AP-DI: yielding rows whose decrementer drain disagrees */
static u32 s_native_reg_bad;  /* 5c.46 AP-DM: pc rows whose REGISTER FILE disagrees at the hand-over */
static int s_native_regs_on = -1;   /* TLS_NATIVE_REGS: the register comparison is a discovery tool */
static int s_dump_on = -1;    /* 5c.46 AP-DP: TLS_NATIVE_STORES_DUMP - print both store journals */
static u32 s_dump_shown;

/* WHICH PIECE ROWS ACTUALLY RAN, and how often. The acceptance question for a split is not only
 * "did the check pass" but "was the continuation ever dispatched" - a piece that never runs proves
 * nothing, and the first candidate (fn_800C08B0) turned out to call on a path its own content does
 * not take. 16 slots is enough for a batch's worth of pieces and costs nothing until a row runs. */
/* 5c.46 AP-CT: the cap was 16, which was enough for two splits and useless at 95 rows - the list
 * silently hid every piece row past the sixteenth. 64 covers a batch; the TOTAL on the first line
 * is always right regardless, so the list is evidence, not accounting.
 * 5c.46 AP-CX: 64 was already full at 173 rows, so a 52-row batch's rows could not be quoted from
 * the list at all (the evidence the definition of done asks for). The manifest is 225 rows now;
 * 256 covers it with headroom and costs one pointer-sized pair per row dispatched.
 * 5c.46 AP-DE: 1 024 -> 2 048, with the ledger, BEFORE the batch: the manifest is 910 rows here and
 * the next sessions are meant to keep appending.
 * 5c.46 AP-DM: 2 048 -> 4 096 with the ledger (1 250 + 582 = 1 832 rows in this batch). */
#define TLS_PIECE_PCS 4096
static struct { u32 pc; u32 n; u32 regbad; u32 regfirst; } s_piece_pc[TLS_PIECE_PCS];   /* AP-DM: regbad = calls whose register file disagreed; AP-DS: regfirst = the FIRST disagreeing register on that row, id+1 */
static u32 s_piece_pc_n;

void tls_native_verify_piece(CPUState* ctx, u32 pc, u32 next_pc, u32 expected_lr) {
    {
        u32 i;
        for (i = 0; i < s_piece_pc_n; i++) {
            if (s_piece_pc[i].pc == pc) { s_piece_pc[i].n++; break; }   /* regbad added below */
        }
        if (i == s_piece_pc_n && s_piece_pc_n < TLS_PIECE_PCS) {
            s_piece_pc[s_piece_pc_n].pc = pc;
            s_piece_pc[s_piece_pc_n].n = 1;
            s_piece_pc[s_piece_pc_n].regbad = 0;
            s_piece_pc[s_piece_pc_n].regfirst = 0;
            s_piece_pc_n++;
        }
    }
    if (s_probe.active) {
        const u32 expected = (s_probe.pc_end == TLS_ORACLE_LR) ? s_probe.entry_lr : s_probe.pc_end;
        s_native_pc_checked++;
        /* 5c.46 AP-DI: THE DECREMENTER IS AN OBSERVABLE TOO, and on a yielding row it is the ONLY
         * one that can disagree while the pc agrees: the body and the original both hand over at the
         * SAME loop head, so a drain that differs by a few cycles silently changes how many
         * iterations ran before the hand-over - the exit pc is identical and the stores are not.
         * (That is exactly the failure this check was added for: row 0x800BEDE4 agreed on the pc over
         * 6 136 calls and left 8 bytes of a copy loop unwritten.) The expected value is the one the
         * ORIGINAL's block left: entry - its own cycle usage. */
        if (s_probe.self_dc) {
            const s64 want = s_probe.dc_entry - s_probe.dcyc;
            if (ctx->downcount != want) {
                s_native_dc_bad++;
                if (s_native_reports < 8) {
                    s_native_reports++;
                    printf("[NativeCheck] %08X MISMATCH-DC native=%lld oracle=%lld delta=%lld "
                           "(pc_end=%08X guard=%u frame=%d: the row pays the chunk's own decrementer "
                           "costs)\n",
                           pc, (long long)ctx->downcount, (long long)want,
                           (long long)(ctx->downcount - want), s_probe.pc_end, s_probe.blocks,
                           g_runner_current_frame);
                    fflush(stdout);
                }
            }
        }
        if (next_pc != expected) {
            s_native_pc_bad++;
            if (s_native_reports < 8) {
                s_native_reports++;
                printf("[NativeCheck] %08X MISMATCH-PC native=%08X oracle=%08X (pc_end=%08X "
                       "entry_lr=%08X guard=%u)\n", pc, next_pc, expected, s_probe.pc_end,
                       s_probe.entry_lr, s_probe.blocks);
                fflush(stdout);
            }
        }
        /* 5c.46 AP-DM: THE REGISTER HALF OF A `pc` ROW. Everything above compares the pc, the lr and
         * (via tls_native_verify) the stores. A body that computes a different r6, CR or XER and hands
         * over at the RIGHT pc with the RIGHT bytes leaves a state the next block reads, and nothing
         * in this vehicle could see it - the first symptom was the PICTURE: atn_Model_drawMeshNode's
         * three region rows moved frame 2800's hash with `0 differing byte(s)` and `0 wrong pc`, and
         * the guest's own call census then moved by 744 766 calls. Both runs execute the same
         * instruction sequence and stop at the same boundary, so the register file must be equal
         * register for register; `r1` is included because a hand-over is a frame position too.
         *
         * OFF BY DEFAULT, and it has to be: the accepted 1 250-row state ALREADY disagrees with itself
         * under this comparison - 290 270 of 5 498 130 piece calls in a 900-frame run, on rows that
         * have passed every gate for sessions (XER/CA on one, fpr2 on another, ps17 on a third; adding
         * ps1 pushes it to 743 526). So it is a DISCOVERY instrument until those are triaged, not an
         * acceptance criterion: `TLS_NATIVE_REGS=1` arms it, and the count appears in the [NativePiece]
         * line only when armed.
         */
        if (s_native_regs_on < 0) s_native_regs_on = getenv("TLS_NATIVE_REGS") ? 1 : 0;
        if (s_native_regs_on) {
            int reg_bad = -1;
            /* THE SENTINEL IS THE ONE LEGITIMATE DIFFERENCE, and r0 is where it leaks: the oracle runs
             * with `s.lr = TLS_ORACLE_LR`, so the standard prologue's `mflr r0` puts 0x8FFFFFFC in the
             * oracle's r0 where the body puts the caller's real return address. Translating that
             * value is exact only while no `bl` has overwritten lr first, and on row 0x800846E4 the
             * body's r0 ends up holding the row's OWN continuation (measured: 1 336 281 false
             * positives, every one r0). So r0 is excluded - it is the guest's lr scratch register,
             * and the lr itself is checked separately against the ORIGINAL's own stop_lr, which is
             * the stronger comparison. r1..r31, CR, XER, CTR and FPSCR are compared. */
            for (u32 i = 1; i < 32u; i++) {
                if ((u32)ctx->gpr[i] != s_probe.oracle_gpr[i]) { reg_bad = (int)i; break; }
            }
            if (reg_bad < 0) {
                for (u32 i = 1; i < 32u; i++) {
                    u64 mine, theirs;
                    memcpy(&mine, &ctx->fpr[i], sizeof(mine));
                    if (mine != s_probe.oracle_fpr[i]) { reg_bad = 100 + (int)i; break; }
                    memcpy(&mine, &ctx->ps1[i], sizeof(mine));
                    if (mine != s_probe.oracle_ps1[i]) { reg_bad = 200 + (int)i; break; }
                    (void)theirs;
                }
            }
            if (reg_bad < 0) {
                for (u32 i = 0; i < 8u; i++)
                    if ((u32)ctx->gqr[i] != s_probe.oracle_gqr[i]) { reg_bad = 300 + (int)i; break; }
            }
            if (reg_bad < 0 && (u32)ctx->msr != s_probe.oracle_msr) reg_bad = 400;
            if (reg_bad < 0 && (u32)ctx->hid2 != s_probe.oracle_hid2) reg_bad = 401;
            if (reg_bad < 0 && (ctx->reserve_valid ? 1u : 0u) != s_probe.oracle_reserve_valid)
                reg_bad = 402;
            if (reg_bad < 0) {
                for (u32 i = 0; i < 16u; i++)
                    if ((u32)ctx->sr[i] != s_probe.oracle_sr[i]) { reg_bad = 500 + (int)i; break; }
            }
            if (reg_bad < 0 && (u32)ctx->cr != s_probe.oracle_cr) reg_bad = 32;
            if (reg_bad < 0 && (u32)ctx->xer != s_probe.oracle_xer) reg_bad = 33;
            if (reg_bad < 0 && (u32)ctx->ctr != s_probe.oracle_ctr) reg_bad = 34;
            if (reg_bad < 0 && (u32)ctx->fpscr != s_probe.oracle_fpscr) reg_bad = 35;
            if (reg_bad >= 0) {
                s_native_reg_bad++;
                for (u32 q = 0; q < s_piece_pc_n; q++)
                    if (s_piece_pc[q].pc == pc) {
                        s_piece_pc[q].regbad++;
                        if (s_piece_pc[q].regfirst == 0u) s_piece_pc[q].regfirst = (u32)reg_bad + 1u;
                        break;
                    }
                if (s_native_reports < 8 &&
                    (s_native_trace_pc == 0u || pc == s_native_trace_pc)) {
                    s_native_reports++;
                    if (reg_bad >= 500 || (reg_bad >= 300 && reg_bad < 400)) {
                        /* 5c.46 AP-EE: THIS TEST USED TO BE `reg_bad >= 500 || reg_bad >= 300`,
                         * which is just `>= 300` - so the msr/hid2/reserve codes (400/401/402)
                         * fell into the gqr branch and printed as `gqr100` with an OUT-OF-BOUNDS
                         * `gqr[100]` value. The memcpy row's real mismatch (msr, 6 of 502 139
                         * calls) therefore read as a bogus gqr comparison against garbage. The
                         * range test is what the ids mean: 300..307 = gqr, 500..515 = sr. */
                        const char* nm = reg_bad >= 500 ? "sr" : "gqr";
                        const int ix = reg_bad >= 500 ? reg_bad - 500 : reg_bad - 300;
                        u32 mine, theirs;
                        if (reg_bad >= 500) { mine = (u32)ctx->sr[ix]; theirs = s_probe.oracle_sr[ix]; }
                        else { mine = (u32)ctx->gqr[ix]; theirs = s_probe.oracle_gqr[ix]; }
                        printf("[NativeCheck] %08X MISMATCH-REG %s%d native=%08X oracle=%08X "
                               "(pc_end=%08X lr=%08X pc_ok=%d)\n", pc, nm, ix, mine, theirs,
                               s_probe.pc_end, ctx->lr, next_pc == expected);
                    } else if (reg_bad == 400 || reg_bad == 401 || reg_bad == 402) {
                        u32 mine = reg_bad == 400 ? (u32)ctx->msr
                                 : reg_bad == 401 ? (u32)ctx->hid2
                                 : (ctx->reserve_valid ? 1u : 0u);
                        u32 theirs = reg_bad == 400 ? s_probe.oracle_msr
                                  : reg_bad == 401 ? s_probe.oracle_hid2
                                  : s_probe.oracle_reserve_valid;
                        printf("[NativeCheck] %08X MISMATCH-REG %s native=%08X oracle=%08X "
                               "(pc_end=%08X lr=%08X pc_ok=%d)\n", pc,
                               reg_bad == 400 ? "msr" : reg_bad == 401 ? "hid2" : "reserve",
                               mine, theirs, s_probe.pc_end, ctx->lr, next_pc == expected);
                    } else if (reg_bad >= 200) {
                        const int q = reg_bad - 200;
                        u64 mine;
                        memcpy(&mine, &ctx->ps1[q], sizeof(mine));
                        printf("[NativeCheck] %08X MISMATCH-REG ps1%d native=%016llX oracle=%016llX "
                               "(pc_end=%08X lr=%08X pc_ok=%d)\n", pc, q,
                               (unsigned long long)mine,
                               (unsigned long long)s_probe.oracle_ps1[q], s_probe.pc_end, ctx->lr,
                               next_pc == expected);
                    } else if (reg_bad >= 100) {
                        const int f = reg_bad - 100;
                        u64 mine;
                        memcpy(&mine, &ctx->fpr[f], sizeof(mine));
                        printf("[NativeCheck] %08X MISMATCH-REG fpr%d native=%016llX "
                               "oracle=%016llX (pc_end=%08X lr=%08X pc_ok=%d)\n", pc, f,
                               (unsigned long long)mine,
                               (unsigned long long)s_probe.oracle_fpr[f], s_probe.pc_end, ctx->lr,
                               next_pc == expected);
                    } else {
                        u32 mine, theirs;
                        switch (reg_bad) {
                        case 32: mine = (u32)ctx->cr;    theirs = s_probe.oracle_cr;    break;
                        case 33: mine = (u32)ctx->xer;   theirs = s_probe.oracle_xer;   break;
                        case 34: mine = (u32)ctx->ctr;   theirs = s_probe.oracle_ctr;   break;
                        case 35: mine = (u32)ctx->fpscr; theirs = s_probe.oracle_fpscr; break;
                        default: mine = (u32)ctx->gpr[reg_bad];
                                 theirs = s_probe.oracle_gpr[reg_bad]; break;
                        }
                        printf("[NativeCheck] %08X MISMATCH-REG %s native=%08X oracle=%08X "
                               "(pc_end=%08X lr=%08X pc_ok=%d)\n",
                               pc, reg_bad < 32 ? "gpr" : (reg_bad == 32 ? "cr" : reg_bad == 33 ? "xer"
                                                  : reg_bad == 34 ? "ctr" : "fpscr"),
                               mine, theirs, s_probe.pc_end, ctx->lr, next_pc == expected);
                        if (reg_bad < 32)
                            printf("[NativeCheck] %08X   r%d native=%08X oracle=%08X\n",
                                   pc, reg_bad, (u32)ctx->gpr[reg_bad], s_probe.oracle_gpr[reg_bad]);
                    }
                    /* 5c.46 AP-DV: THE REPORTS ABOVE NAME ONLY THE *FIRST* DISAGREEING REGISTER,
                     * and AP-DU section 2 showed what that costs: 0x800763FC reported `cr` and hid a
                     * folded `add r3,r3,r0` behind it, so the row had to be fixed twice. This lists
                     * EVERY differing register (gpr, fpr/ps1, cr/xer/ctr/fpscr) for the traced row,
                     * which is what makes a single run decisive for a row that hides a second defect.
                     * Off unless TLS_NATIVE_REGDIF is set, so no gate and no existing instrument
                     * changes behaviour. */
                    if (getenv("TLS_NATIVE_REGDIF")) {
                        u32 shown = 0;
                        /* r0 is EXCLUDED from the comparison (it is the guest's lr scratch), so a
                         * defect parked in r0 is invisible to every report above - and an `addze`
                         * consumes r0. Print it anyway when this instrument is on. */
                        printf("[NativeCheck] %08X   DIFF r0 native=%08X oracle=%08X (excluded from "
                               "the comparison)  entry_xer=%08X r31 native=%08X oracle=%08X "
                               "r30 native=%08X oracle=%08X guard=%u dc=%lld\n", pc, (u32)ctx->gpr[0],
                               s_probe.oracle_gpr[0], s_probe.oracle_start_xer, (u32)ctx->gpr[31],
                               s_probe.oracle_gpr[31], (u32)ctx->gpr[30], s_probe.oracle_gpr[30],
                               (unsigned)s_probe.blocks, (long long)s_probe.dcyc);
                        for (u32 i = 1; i < 32u && shown < 8u; i++)
                            if ((u32)ctx->gpr[i] != s_probe.oracle_gpr[i]) {
                                printf("[NativeCheck] %08X   DIFF r%u native=%08X oracle=%08X\n",
                                       pc, i, (u32)ctx->gpr[i], s_probe.oracle_gpr[i]);
                                shown++;
                            }
                        for (u32 i = 1; i < 32u && shown < 16u; i++) {
                            u64 mine;
                            memcpy(&mine, &ctx->fpr[i], sizeof(mine));
                            if (mine != s_probe.oracle_fpr[i]) {
                                printf("[NativeCheck] %08X   DIFF fpr%u native=%016llX oracle=%016llX\n",
                                       pc, i, (unsigned long long)mine,
                                       (unsigned long long)s_probe.oracle_fpr[i]);
                                shown++;
                            }
                            memcpy(&mine, &ctx->ps1[i], sizeof(mine));
                            if (mine != s_probe.oracle_ps1[i]) {
                                printf("[NativeCheck] %08X   DIFF ps1%u native=%016llX oracle=%016llX\n",
                                       pc, i, (unsigned long long)mine,
                                       (unsigned long long)s_probe.oracle_ps1[i]);
                                shown++;
                            }
                        }
                        if ((u32)ctx->cr != s_probe.oracle_cr)
                            printf("[NativeCheck] %08X   DIFF cr native=%08X oracle=%08X\n",
                                   pc, (u32)ctx->cr, s_probe.oracle_cr);
                        if ((u32)ctx->xer != s_probe.oracle_xer)
                            printf("[NativeCheck] %08X   DIFF xer native=%08X oracle=%08X\n",
                                   pc, (u32)ctx->xer, s_probe.oracle_xer);
                        if ((u32)ctx->ctr != s_probe.oracle_ctr)
                            printf("[NativeCheck] %08X   DIFF ctr native=%08X oracle=%08X\n",
                                   pc, (u32)ctx->ctr, s_probe.oracle_ctr);
                        if ((u32)ctx->fpscr != s_probe.oracle_fpscr)
                            printf("[NativeCheck] %08X   DIFF fpscr native=%08X oracle=%08X\n",
                                   pc, (u32)ctx->fpscr, s_probe.oracle_fpscr);
                    }
                    fflush(stdout);
                }
            }
        }
        if (next_pc != expected) {
            /* already reported above */
        } else if (expected_lr != 0u && s_probe.pc_end != TLS_ORACLE_LR && ctx->lr != expected_lr) {
            s_native_lr_bad++;
            if (s_native_reports < 8) {
                s_native_reports++;
                printf("[NativeCheck] %08X MISMATCH-LR native=%08X manifest=%08X (the callee "
                       "returns through this lr; pc_end=%08X)\n", pc, ctx->lr, expected_lr,
                       s_probe.pc_end);
                fflush(stdout);
            }
        } else if (s_probe.pc_end != TLS_ORACLE_LR && s_probe.stop_lr != TLS_ORACLE_LR &&
                   !s_probe.at_yield && ctx->lr != s_probe.stop_lr) {
            /* 5c.46 AP-DH: THE MULTI-EXIT CONTINUATION. A region row can end at any ONE of several
             * call exits, so no single manifest column can name the lr the callee must return
             * through - the row would need a SET. It does not: the ORIGINAL's block left its own lr
             * behind at the exit it took (`ctx->lr = <cont>; ctx->pc = <callee>; return;`), and the
             * datum is already in the probe. This compares the body's lr against the original's,
             * which is strictly stronger than the manifest column (it also catches a row whose
             * column agrees with a body that is wrong about WHICH exit it took).
             *
             * `stop_lr` is the SENTINEL when the block left through a TAIL transfer (`ctx->pc =
             * <target>; return;` never writes lr), and then there is nothing to compare - measured
             * on the accepted 1 179 rows: row 0x800846E4's tail path left the sentinel behind on
             * 8 853 526 calls, and comparing it would have been a false positive on every one. */
            s_native_lr_bad++;
            if (s_native_reports < 8) {
                s_native_reports++;
                printf("[NativeCheck] %08X MISMATCH-LR-ORACLE native=%08X oracle=%08X (pc_end=%08X, "
                       "the lr the original's exit left for its callee)\n", pc, ctx->lr,
                       s_probe.stop_lr, s_probe.pc_end);
                fflush(stdout);
            }
        }
    }
    /* The stores and the result register are the ordinary half of the check; a `pc` row has no
     * result register, which is why the kind is 2 (memory only). */
    s_verify_is_piece = 1;
    tls_native_verify(ctx, pc, 0u, 2);
    s_verify_is_piece = 0;

    /* 5c.46 AP-DP: THE STORE-LIST DUMP (TLS_NATIVE_STORES_DUMP=1).
     *
     * The store comparison reports a COUNT ("oracle 37 store(s), native 18 store(s)") and eight
     * capped byte lines - enough to see that the two sides wrote different addresses, not enough to
     * name the instruction that each side took. The journals are still intact here (verify has just
     * compared them), so this prints every entry of both, with its guest EA and size, plus the exit
     * datum the row handed over. That is what separates "the body took the other branch" from "the
     * body ran the same instructions and one store went elsewhere", the two causes that print the
     * same byte line. Capped per run (TLS_NATIVE_STORES_DUMP=<N>, default 8 rows) and filtered by
     * TLS_NATIVE_TRACE_PC when that is set. */
    if (s_dump_on < 0) {
        const char* e = getenv("TLS_NATIVE_STORES_DUMP");
        s_dump_on = e ? atoi(e) : 0;
    }
    if (s_dump_on > 0 && s_dump_shown < (u32)s_dump_on &&
        (s_native_trace_pc == 0u || pc == s_native_trace_pc)) {
        /* DEFAULT (TLS_NATIVE_STORES_DUMP=1): dump only the calls whose two journals DISAGREE -
         * a row that runs 40 000 times must not spend the log on the 39 997 that agree.
         * TLS_NATIVE_STORES_DUMP=<N>, N >= 2: dump every call, capped at N. */
        const u32 exp = (s_probe.pc_end == TLS_ORACLE_LR) ? s_probe.entry_lr : s_probe.pc_end;
        int differ = (s_j_orig_n != s_j_native_n) || (next_pc != exp);
        /* The LR half of the same question (5c.46 AP-DH): a region row that took the RIGHT exit but
         * left the WRONG lr has identical stores and an identical pc, so the journals cannot see it
         * - that is the second held row (0x800A1340). Dump those calls too. */
        if (!differ && s_probe.pc_end != TLS_ORACLE_LR && s_probe.stop_lr != TLS_ORACLE_LR &&
            !s_probe.at_yield && ctx->lr != s_probe.stop_lr)
            differ = 1;
        for (u32 i = 0; !differ && i < s_j_orig_n && i < s_j_native_n; i++)
            if (s_j_orig[i].ea != s_j_native[i].ea || s_j_orig[i].size != s_j_native[i].size)
                differ = 1;
        if (s_dump_on < 2 && !differ) { /* agreeing call - nothing to explain */ }
        else {
        s_dump_shown++;
        printf("[NativeDump] %08X frame=%d r1=%08X sp_entry=%08X next_pc=%08X expected=%08X "
               "lr=%08X stop_lr=%08X entry_lr=%08X pc_end=%08X at_yield=%d dcyc=%lld dc=%lld "
               "dce=%lld blocks=%u stores o=%u n=%u\n",
               pc, g_runner_current_frame, ctx->gpr[1], s_probe.sp_entry, next_pc,
               s_probe.pc_end == TLS_ORACLE_LR ? s_probe.entry_lr : s_probe.pc_end, ctx->lr,
               s_probe.stop_lr, s_probe.entry_lr, s_probe.pc_end, s_probe.at_yield,
               (long long)s_probe.dcyc, (long long)ctx->downcount, (long long)s_probe.dc_entry,
               s_probe.blocks, s_j_orig_n, s_j_native_n);
        for (u32 i = 0; i < s_j_orig_n; i++)
            printf("[NativeDump]   o %08X %u\n", s_j_orig[i].ea, (unsigned)s_j_orig[i].size);
        for (u32 i = 0; i < s_j_native_n; i++)
            printf("[NativeDump]   n %08X %u\n", s_j_native[i].ea, (unsigned)s_j_native[i].size);
        fflush(stdout);
        }
    }
}

/* Evidence for the run summary: how many piece rows were checked and how many got the pc or the lr
 * wrong. Printed only when a piece row ran (a leaf-only manifest adds nothing to the log). */
/* 5c.46 AP-DS: WHICH REGISTER, per row and in one run. The comparison is ordered (gpr 1..31, then
 * fpr/ps1 by index, then gqr, msr/hid2/reserve, sr, cr, xer, ctr, fpscr), so the row's FIRST
 * disagreement names its CLASS - and the class is what the triage is after: ps1/fpr is the known
 * float write path, gpr/cr/xer is a table defect (that is how AP-DN found the wrapping-rlwinm
 * mask). Before this, the only register evidence was an 8-line report cap shared by the whole
 * run, so triaging 169 rows meant 169 runs with TLS_NATIVE_TRACE_PC; now one run prints the table.
 * The counter is untouched by this: `regbad` still counts every disagreeing call. */
static void tls_reg_class(u32 id, char* out, u32 n) {
    if (id < 32u) snprintf(out, n, "gpr%u", id);
    else if (id == 32u) snprintf(out, n, "cr");
    else if (id == 33u) snprintf(out, n, "xer");
    else if (id == 34u) snprintf(out, n, "ctr");
    else if (id == 35u) snprintf(out, n, "fpscr");
    else if (id < 100u) snprintf(out, n, "reg%u", id);
    else if (id < 200u) snprintf(out, n, "fpr%u", id - 100u);
    else if (id < 300u) snprintf(out, n, "ps1_%u", id - 200u);
    else if (id < 400u) snprintf(out, n, "gqr%u", id - 300u);
    else if (id == 400u) snprintf(out, n, "msr");
    else if (id == 401u) snprintf(out, n, "hid2");
    else if (id == 402u) snprintf(out, n, "reserve");
    else snprintf(out, n, "sr%u", id >= 500u ? id - 500u : id);
}

void tls_native_piece_summary(void) {
    /* 5c.46 AP-ET: the LEAF CR check's evidence, printed before the piece summary's early return so
     * a leaf-only measurement still says it was armed. */
    if (s_leafregs_on > 0) {
        u32 rows_bad = 0;
        for (u32 i = 0; i < s_leaf_pc_n; i++)
            if (s_leaf_pc[i].bad) rows_bad++;
        printf("[NativeLeafCR] CR compared on every leaf-return call: YES (TLS_NATIVE_LEAFREGS=1) - "
               "%u call(s) over %u row(s), %u disagreement(s) on %u row(s)\n",
               s_leaf_cr_calls, s_leaf_pc_n, s_leaf_cr_bad, rows_bad);
        for (u32 i = 0; i < s_leaf_pc_n; i++)
            if (s_leaf_pc[i].bad)
                printf("[NativeLeafCR]   0x%08X  %u call(s)  ** cr disagreed on %u **\n",
                       s_leaf_pc[i].pc, s_leaf_pc[i].n, s_leaf_pc[i].bad);
        fflush(stdout);
    }
    if (!s_native_pc_checked) return;
    printf("[NativePiece] %u piece row call(s) checked on the pc they continue at; %u wrong pc, "
           "%u wrong lr, %u wrong decrementer drain, %u wrong register file\n",
           s_native_pc_checked, s_native_pc_bad, s_native_lr_bad, s_native_dc_bad,
           s_native_reg_bad);
    /* 5c.46 AP-DV: AN ARMED-AND-CLEAN RUN MUST SAY IT WAS ARMED. Until the register file read 0 it
     * could not be a criterion, and while it read 0 nothing in the log distinguished "the comparison
     * ran and found nothing" from "the comparison never ran" - the exact shape of AP-DS section 2's
     * trap (TLS_NATIVE_REGS alone prints no [NativePiece] line at all). This line is the positive
     * evidence: it appears only when the comparison is on, whatever it found. */
    printf("[NativePiece] register file compared on every call: %s\n",
           s_native_regs_on ? "YES (TLS_NATIVE_REGS=1) - 0 disagreements is a measurement, not an "
                              "unarmed run" : "NO (TLS_NATIVE_REGS is not set - this column is a "
                              "placeholder, not a measurement)");
    for (u32 i = 0; i < s_piece_pc_n; i++) {
        if (!s_piece_pc[i].regbad) {
            printf("[NativePiece]   0x%08X  %u call(s)\n", s_piece_pc[i].pc, s_piece_pc[i].n);
        } else {
            char cls[24];
            tls_reg_class(s_piece_pc[i].regfirst ? s_piece_pc[i].regfirst - 1u : 0u, cls,
                          (u32)sizeof(cls));
            printf("[NativePiece]   0x%08X  %u call(s)  ** register file disagreed on %u call(s), "
                   "first=%s **\n", s_piece_pc[i].pc, s_piece_pc[i].n, s_piece_pc[i].regbad, cls);
        }
    }
    fflush(stdout);
}

/* ============================================================================================
 * 5c.46 AP-DB - THE INDIRECT CLASS, MEASURED (the brief's item 3, "measure before building it").
 *
 * A `bctrl` compiles to a block that writes a STATIC continuation into ctx->lr and a DATA-DEPENDENT
 * target into ctx->pc, then returns to the chassis:
 *
 *     ctx->lr = 0x8000D36Cu;   <- static, and unique per site
 *     ctx->pc = target;        <- the part no manifest column can name today
 *     return;
 *
 * So the pair (ctx->lr, ctx->pc) observed as the chunk returns IS (site, target), exactly - wherever
 * in the block the transfer happened, so a block entered by fall-through is counted like one entered
 * at its head. tools/indirect_scan.py writes the continuation table (build/indirect_heads.txt); this
 * loads it under TLS_NATIVE_INDIRECT=<path> and counts every (site, target) pair. Off by default: one
 * cached flag on the dispatch path, nothing else.
 *
 * What the numbers answer: how many DISTINCT targets a site takes on the gate's own content, and (in
 * tools/indirect_report.py) whether those targets already have a row. A site with one target is a
 * static call in disguise; a site with hundreds is a dispatch table the manifest cannot key.
 * ============================================================================================ */
#define TLS_IND_SLOTS 4096
typedef struct { u32 lr, target, n; } tls_ind_pair;
static tls_ind_pair s_ind_pairs[TLS_IND_SLOTS];
static u32 s_ind_used, s_ind_calls, s_ind_missed, s_ind_changed_unlisted;
static u32* s_ind_heads;
static u32 s_ind_nheads;
static int s_ind_on = -1;

static int tls_ind_cmp(const void* a, const void* b) {
    u32 x = *(const u32*)a, y = *(const u32*)b;
    return x < y ? -1 : (x > y ? 1 : 0);
}

static void tls_ind_load(void) {
    const char* path = getenv("TLS_NATIVE_INDIRECT");
    s_ind_on = 0;
    if (!path || !*path) return;
    FILE* f = fopen(path, "r");
    if (!f) {
        printf("[NativeIndirect] cannot open %s - not measuring\n", path);
        return;
    }
    u32 cap = 1024, n = 0;
    u32* v = (u32*)malloc(cap * sizeof(u32));
    char line[128];
    while (fgets(line, sizeof(line), f)) {
        char* end = NULL;
        unsigned long pc = strtoul(line, &end, 16);
        if (end == line || pc == 0) continue;
        if (n == cap) { cap *= 2; v = (u32*)realloc(v, cap * sizeof(u32)); }
        v[n++] = (u32)pc;
    }
    fclose(f);
    qsort(v, n, sizeof(u32), tls_ind_cmp);
    s_ind_heads = v;
    s_ind_nheads = n;
    s_ind_on = 1;
    printf("[NativeIndirect] table: %u indirect site(s) keyed by their static continuation\n", n);
}

/* Is this lr one of the bctrl/blrl continuations the static scan found? */
static int tls_ind_lookup(u32 lr) {
    u32 lo = 0, hi = s_ind_nheads;
    while (lo < hi) {
        u32 mid = (lo + hi) >> 1;
        if (s_ind_heads[mid] == lr) return 1;
        if (s_ind_heads[mid] < lr) lo = mid + 1; else hi = mid;
    }
    return 0;
}

static void tls_indirect_note(u32 lr, u32 target) {
    u32 h = (lr * 2654435761u) ^ (target * 2246822519u);
    u32 i = h & (TLS_IND_SLOTS - 1u);
    s_ind_calls++;
    for (u32 probe = 0; probe < TLS_IND_SLOTS; probe++) {
        tls_ind_pair* e = &s_ind_pairs[(i + probe) & (TLS_IND_SLOTS - 1u)];
        if (e->n == 0) {
            e->lr = lr; e->target = target; e->n = 1;
            s_ind_used++;
            return;
        }
        if (e->lr == lr && e->target == target) { e->n++; return; }
    }
    s_ind_missed++;   /* table full: reported, never silently dropped */
}

void tls_native_indirect_summary(void) {
    if (s_ind_on != 1) return;
    printf("[NativeIndirect] %u indirect call(s) over %u (site,target) pair(s); %u site(s) in the "
           "table; %u pair(s) lost to a full table; %u lr change(s) were not an indirect site\n",
           s_ind_calls, s_ind_used, s_ind_nheads, s_ind_missed, s_ind_changed_unlisted);
    for (u32 i = 0; i < TLS_IND_SLOTS; i++) {
        if (s_ind_pairs[i].n)
            printf("[NativeIndirect]   site %08X -> %08X  %u call(s)\n",
                   s_ind_pairs[i].lr, s_ind_pairs[i].target, s_ind_pairs[i].n);
    }
    fflush(stdout);
}

/* ============================================================================================
 * 5c.46 AP-CR - THE IN-BLOCK GUEST CALL: a migrated body calling a callee the ORIGINAL ran inside
 * the same block.
 *
 * THE FACT THE VEHICLE WAS MISSING. A `bl` has exactly two compiled shapes, and only one of them
 * is a dispatch:
 *
 *   cross-chunk  ctx->lr = <cont>; ctx->pc = <callee>; return;   the chassis dispatches the callee
 *                                                                (the continuation split, AP-CQ)
 *   same-chunk   ctx->lr = <cont>; goto label_<callee>;          the callee ran INSIDE THE SAME
 *                                                                BLOCK - the chassis never saw it
 *
 * A native body runs IN PLACE OF that one block, so for the second shape it must do what the goto
 * did: run the callee now, in this block, and carry on in C afterwards. That is this helper. It
 * runs the GENERATED CHUNK at the callee pc - the same code and the same labels the goto jumped
 * to - and the callee's `blr` comes back to us because ctx->lr is the sentinel the oracle already
 * uses to end a run (TLS_ORACLE_LR, an address no chunk can continue at).
 *
 * WHY IT IS EXACT, in three lines.
 *   BLOCKS. The row's probe runs the WHOLE original function (it cannot stop mid-block) and stops
 *   where the original's dispatch ended, so its `guard` is exactly what that one block cost - the
 *   yields inside the callee included, because the oracle re-dispatches them exactly as this helper
 *   does. The inline dispatches are not chassis blocks, so nothing is charged twice and nothing is
 *   missing; the row's [NativeCharge] contribution is the same with and without the call.
 *   STORES. The journal is armed across the whole native body (probe .. verify), so the callee's
 *   stores are captured, compared byte for byte against the original's and skipped where they land
 *   in the callee's own dead frame - the same rule the body's own stores follow.
 *   PC. Nothing is handed to the chassis, so there is no pc to agree on: the body continues in C.
 *
 * WHAT IT REFUSES, all of it one physical fact - the original's block ENDED there, so no body can
 * resume: the callee leaves the chunk (a cross-chunk call/tail inside it), an exception, or a
 * runaway (200 000 dispatches). tools/port_split_bl.py --plan follows every in-chunk callee and
 * refuses such a row before it is written; a run that reaches one prints INLINE-LEFT-CHUNK and
 * stops with exit 4, because resuming would continue a block the guest did not continue.
 *
 * CYCLE NEUTRAL. The helper restores ctx->downcount, so the piece's charge (the oracle's dcyc) is
 * the only decrementer accounting - the same model a leaf body follows, where native C consumes
 * nothing. The inline dispatches therefore YIELD MORE OFTEN than the original would once the charge
 * has already consumed the slice; that changes how many times this loop iterates and nothing about
 * the guest's state or the block charge.
 * ============================================================================================ */
#define TLS_INLINE_PCS 32
static struct { u32 pc; u32 n; u32 disp; } s_inline_pc[TLS_INLINE_PCS];
static u32 s_inline_pc_n;
static u32 s_inline_calls;
static u32 s_inline_lr_leak;   /* 5c.46 AP-DP: in-block callees that suspended with lr still sentinel */
static u32 s_inline_left;      /* 5c.46 AP-EB: in-block callees whose ONE dispatch left its chunk (a hand-over) */
static s64 s_inline_dispatches;

static s64 tls_native_guest_call_impl(CPUState* ctx, u32 callee_pc);

void tls_native_guest_call(CPUState* ctx, u32 callee_pc) {
    tls_native_guest_call_impl(ctx, callee_pc);
}

/* 5c.46 AP-DR: THE SENTINEL THAT THE CALLEE *STORED*, and why AP-CQ's exclusion window is not dead
 * memory after all.
 *
 * An in-block call runs the callee with `ctx->lr = TLS_ORACLE_LR`, because that sentinel is what makes
 * the chunk stop where the original's dispatch stopped (a `blr` to an address no chunk can continue
 * at). The callee's standard MWCC prologue is
 *
 *     stwu r1, -N(r1); mflr r0; stw r0, N+4(r1)
 *
 * so the sentinel is WRITTEN INTO GUEST MEMORY at [caller_sp + 4] - the 8-byte linkage area the ABI
 * reserves for exactly this. AP-CQ excluded [sp_entry, sp_entry + 8) from the store comparison for
 * that reason, on the claim that "nothing reads them after the return".
 *
 * THAT CLAIM IS FALSE WHEN THE CALLEE SUSPENDS. A callee that hands a loop head back to the chassis
 * keeps its frame, and the dispatch that RESUMES it at that head later runs its epilogue
 * (`lwz r0, N+4(r1); mtlr r0; blr`), which loads the saved lr back out of the frame. In the original
 * that slot holds the CALL SITE'S CONTINUATION, because the chunk's `bl` wrote it before the call;
 * here it holds the sentinel. The guest then returns to 0x8FFFFFFC and the chassis dispatches it.
 *
 * MEASURED (block trace of frame 1948, row 0x800A1340 installed): the chassis dispatches 8FFFFFFC
 * five times inside that frame and never in the accepted state, the dispatch that leaves it in lr is
 * 0x800A0A24 (a suspension head INSIDE fn_800A09D0 whose frame slot still holds the sentinel), and
 * every dispatch after it walks a different path (0x800A0D64, 0x80097B14, 0x800A0A68 against the
 * accepted state's 0x800A13D8 -> 0x800DC500) - which is the accounting difference that moves the
 * gate's popup frame. Two more rows leak it once each in the accepted state (0x802371BC at frame
 * 1688), i.e. this is a live defect in the accepted set, and the row is only the first to lean on it.
 *
 * THE FIX: after the callee runs, no word in the range the callee could have stored lr into may still
 * hold the sentinel. The window is [current sp, caller_sp + 8): the callee's own live frame and the
 * caller's linkage area, both of which hold the sentinel only because THIS helper put it in lr. The
 * value it should hold is the one the original stored - the call site's continuation, which the body
 * already put in `ctx->lr` before calling (`saved_lr`). Nothing else in the guest can legitimately
 * equal the sentinel, so the scan cannot corrupt a real value. */
#define TLS_LR_REPAIR_WINDOW 0x4000u
static u32 s_inline_lr_store;   /* AP-DR: words repaired from the sentinel to the site's continuation */
static void tls_repair_oracle_lr_store(CPUState* ctx, u32 caller_sp, u32 saved_lr) {
    u32 lo = ctx->gpr[1] & ~3u;
    u32 hi = caller_sp + 8u;
    if (saved_lr == TLS_ORACLE_LR) return;          /* nothing to repair with */
    if (lo > caller_sp) lo = caller_sp & ~3u;       /* the callee returned: just the linkage area */
    if (hi - lo > TLS_LR_REPAIR_WINDOW) hi = lo + TLS_LR_REPAIR_WINDOW;
    for (u32 a = lo; a < hi; a += 4u) {
        if (mem_read32(ctx, a) != TLS_ORACLE_LR) continue;
        mem_write32(ctx, a, saved_lr);
        s_inline_lr_store++;
    }
}

/* 5c.46 AP-DI: THE IN-BLOCK CALL'S CYCLES, FOR A BODY THAT PAYS ITS OWN DECREMENTER COSTS.
 *
 * `tls_native_guest_call` is CYCLE NEUTRAL on purpose: it restores ctx->downcount, because every
 * accepted piece row's charge is the oracle's own `dcyc` and the callee's cycles are inside it. A
 * YIELDING region is the opposite - it pays the chunk's per-block costs inline and the probe charges
 * no cycles at all, so a cycle-neutral call would simply LOSE the callee's cycles and the hand-over
 * test would fire a little later than the original's. This variant reports them, so the body can pay
 * them too (`cpu->downcount -= tls_native_guest_call_cycles(cpu, <callee>);`) and the drain stays
 * byte-exact. Same code, same refusals, one extra subtraction. */
s64 tls_native_guest_call_cycles(CPUState* ctx, u32 callee_pc) {
    return tls_native_guest_call_impl(ctx, callee_pc);
}

static s64 tls_native_guest_call_impl(CPUState* ctx, u32 callee_pc) {
    const u32 saved_lr = ctx->lr;
    const s64 saved_dc = ctx->downcount;
    const u32 entry_chunk = tls_chunk_base(callee_pc);
    const u32 entry_pc = callee_pc;
    u32 pc = callee_pc;
    u32 disp = 0;

    ctx->lr = TLS_ORACLE_LR;
    for (;;) {
        if (!tls_oracle_call_original(ctx, pc)) {
            ctx->lr = saved_lr;
            ctx->downcount = saved_dc;
            printf("[NativeCheck] INLINE-NO-CHUNK: the in-block callee 0x%08X (site 0x%08X) has no "
                   "recompiled code - the original would have hit the same wall\n", pc, entry_pc);
            fflush(stdout);
            exit(4);
        }
        disp++;
        if (ctx->pc == TLS_ORACLE_LR) break;              /* the callee returned to the sentinel */
        if (ctx->exception) {
            ctx->lr = saved_lr;
            ctx->downcount = saved_dc;
            printf("[NativeCheck] INLINE-EXCEPTION at 0x%08X (callee 0x%08X): the original's block "
                   "ended here\n", ctx->pc, entry_pc);
            fflush(stdout);
            exit(4);
        }
        if (tls_chunk_base(ctx->pc) != entry_chunk) {
            /* The callee called or tail-jumped out of its chunk: the ORIGINAL's block ended here
             * too, so the caller cannot resume in C. tools/port_split_bl.py refuses these rows. */
            const u32 left = ctx->pc;
            ctx->lr = saved_lr;
            ctx->downcount = saved_dc;
            printf("[NativeCheck] INLINE-LEFT-CHUNK: the in-block callee 0x%08X (site 0x%08X) left "
                   "its chunk at 0x%08X for 0x%08X - the original's block ended there, so this row "
                   "needs pieces, not an in-block call\n", entry_pc, pc, pc, left);
            fflush(stdout);
            exit(4);
        }
        if (disp >= 200000u) {
            ctx->lr = saved_lr;
            ctx->downcount = saved_dc;
            printf("[NativeCheck] INLINE-RUNAWAY: the in-block callee 0x%08X (site 0x%08X) ran %u "
                   "dispatches without returning\n", entry_pc, pc, disp);
            fflush(stdout);
            exit(4);
        }
        pc = ctx->pc;
    }
    const s64 cycles = saved_dc - ctx->downcount;    /* what the callee's own chunks burned */
    ctx->lr = saved_lr;
    ctx->downcount = saved_dc;
    tls_repair_oracle_lr_store(ctx, ctx->gpr[1], saved_lr);   /* AP-DR: the sentinel the callee stored */

    /* 5c.46 AP-DI: the ONE accounting in a yielding body that is not a mirror of the chunk's own text is
     * this payment, so it gets its own line when a row is being traced. `s_probe.pc` is the ROW the body
     * is running for; `entry_pc` is the callee. */
    if (s_native_trace_left > 0 && (s_native_trace_pc == 0u || s_native_trace_pc == s_probe.pc)) {
        printf("[NativeTrace] %08X in-block call 0x%08X: %u dispatch(es), %lld cycle(s) paid\n",
               s_probe.pc, entry_pc, disp, (long long)cycles);
        fflush(stdout);
    }

    s_inline_calls++;
    s_inline_dispatches += disp;
    {
        u32 i;
        for (i = 0; i < s_inline_pc_n; i++) {
            if (s_inline_pc[i].pc == entry_pc) {
                s_inline_pc[i].n++;
                s_inline_pc[i].disp += disp;
                break;
            }
        }
        if (i == s_inline_pc_n && s_inline_pc_n < TLS_INLINE_PCS) {
            s_inline_pc[s_inline_pc_n].pc = entry_pc;
            s_inline_pc[s_inline_pc_n].n = 1;
            s_inline_pc[s_inline_pc_n].disp = disp;
            s_inline_pc_n++;
        }
    }
    return cycles;
}

/* 5c.46 AP-DJ: THE IN-CHUNK `bl` IS A SUSPENSION POINT TOO - the loop law one level down.
 *
 * `tls_native_guest_call_impl` above runs the callee UNCONDITIONALLY and re-dispatches it past every
 * suspension until it returns. That is right for a non-yielding piece, whose charge is the oracle's
 * own `dcyc` and therefore already covers whatever the callee did. It is WRONG for a yielding region,
 * because the chunk's own in-chunk call is emitted as
 *
 *     ctx->lr = <cont>;
 *     if (ctx->downcount <= -(s64)DOLRECOMP_C_LOOP_CYCLE_BUDGET) { ctx->pc = <callee>; return; }
 *     goto label_<callee>;
 *
 * i.e. the ORIGINAL's enclosing dispatch ENDS at the callee - either at the call itself (the budget
 * test) or, when the callee runs, wherever the CALLEE's own back edges suspend it, because the
 * chunk's `return` unwinds the caller's frame with it. A body that runs the callee to completion
 * instead keeps executing after a point where the original had already handed the chassis a pc.
 * MEASURED (row 0x802371BC, held for two sessions on a 59-cycle drain): the anomalous dispatch is
 * exactly the one whose in-block call took 2 dispatches instead of 1 - the oracle ended at the
 * callee's suspension head, the body ran on and paid one more 59-cycle block, and the pc, the lr and
 * all 972 M compared bytes agreed, because the head it stopped at later happened to be the same pc.
 *
 * So the yielding form gets this variant: ONE dispatch of the callee, its cycles reported (the caller
 * pays them, the drain stays exact) and its suspension propagated as the pc the body must return.
 * Returns 0 when the callee returned (the body continues), else the pc the body hands over. */
u32 tls_native_guest_call_yield(CPUState* ctx, u32 callee_pc, s64* cycles) {
    const u32 saved_lr = ctx->lr;
    const s64 saved_dc = ctx->downcount;
    const u32 call_sp = ctx->gpr[1];   /* AP-DR: the caller's sp, so the callee's linkage area is known */
    const u32 entry_chunk = tls_chunk_base(callee_pc);
    u32 end_pc;

    *cycles = 0;
    ctx->lr = TLS_ORACLE_LR;
    if (!tls_oracle_call_original(ctx, callee_pc)) {
        ctx->lr = saved_lr;
        ctx->downcount = saved_dc;
        printf("[NativeCheck] INLINE-NO-CHUNK: the in-block callee 0x%08X (site 0x%08X) has no "
               "recompiled code - the original would have hit the same wall\n", callee_pc, callee_pc);
        fflush(stdout);
        exit(4);
    }
    if (ctx->exception) {
        ctx->lr = saved_lr;
        ctx->downcount = saved_dc;
        printf("[NativeCheck] INLINE-EXCEPTION at 0x%08X (callee 0x%08X): the original's block "
               "ended here\n", ctx->pc, callee_pc);
        fflush(stdout);
        exit(4);
    }
    if (ctx->pc != TLS_ORACLE_LR && tls_chunk_base(ctx->pc) != entry_chunk) {
        /* 5c.46 AP-EB: THE CALLEE THAT LEAVES ITS CHUNK IS A HAND-OVER, NOT AN ABORT.
         *
         * When the callee's own execution reaches a cross-chunk `bl`/tail, its chunk does
         * `ctx->lr = <cont>; ctx->pc = <target>; return;` - so the ORIGINAL's enclosing dispatch
         * ENDED there too, exactly as it does at a back edge. The body's contract is the same one
         * this helper already implements for a suspension: return the pc and let the chassis
         * dispatch it. `exit(4)` was right only while such a row could not be emitted (the planner
         * REFUSED the piece - the `blocked` class); with the `selfdc` row form it is emittable, and
         * aborting would turn a correct hand-over into a stopped run.
         *
         * Nothing is restored here, and that is deliberate: `end_pc` is the pc the ORIGINAL's
         * dispatch ended at, the lr the callee wrote (its own continuation) is the lr that dispatch
         * left behind, and the cycles the callee burned are paid by the caller just below - the same
         * three data the suspension path reports. The row must be a `selfdc` one (its body pays the
         * chunk's own cycle costs and stops after ONE dispatch), which is what the planner's
         * `SELFDC` marker and `port_native.py`'s `selfdc` atom are for. */
        s_inline_left++;
        end_pc = ctx->pc;
    } else {
        end_pc = ctx->pc;
    }
    *cycles = saved_dc - ctx->downcount;      /* what the callee's own chunk burned */
    ctx->downcount = saved_dc;                /* the caller pays it, once */
    /* 5c.46 AP-DR: the MEMORY half of the sentinel rule (see tls_repair_oracle_lr_store). Done before
     * the lr decision below, because the repair value is the site's continuation either way. */
    tls_repair_oracle_lr_store(ctx, call_sp, saved_lr);
    /* 5c.46 AP-DL: THE lr THE DISPATCH LEFT BEHIND, NOT THE ONE WE ARRIVED WITH.
     *
     * When the callee RETURNS, its `blr` read ctx->lr (our sentinel) and wrote only ctx->pc, so the
     * lr the ORIGINAL's dispatch leaves is the continuation the site's `bl` wrote - `saved_lr`, which
     * is what the body wants. But when the callee SUSPENDS at one of its own back edges, the value in
     * ctx->lr is whatever the CALLEE last wrote there (its own nested `bl`'s continuation), and the
     * original's dispatch leaves exactly that. Restoring `saved_lr` in that case handed the chassis a
     * state the original never had - invisible while the row's own atoms happened to suppress the lr
     * check at a loop head (`at_yield`), and wrong for a nested or self-recursive callee, whose
     * suspension really does carry a different lr. So: restore only on the return path.
     *
     * 5c.46 AP-DP: AND ON A SUSPENSION THAT NEVER WROTE lr. The sentinel this helper puts in
     * ctx->lr is a probe fabrication - it exists so the callee's `blr` lands outside every chunk -
     * and it must never reach the guest. A callee that suspends at a transfer which does NOT write
     * lr (a tail `b`, or a loop head) leaves the INHERITED value, and in the original that value is
     * the continuation its caller's `bl` wrote (`saved_lr`), not a sentinel the original never had.
     * Measured on the second held row: 0x800A1340 (fn_800A130C's region) calls 0x800A1934 in-block,
     * the callee stops at 0x800A195C without writing lr, and the body handed the guest
     * 0x8FFFFFFC where the original's exit left 0x800A189C - MISMATCH-LR-ORACLE, with the pc, every
     * store and the drain all correct. `ctx->lr == TLS_ORACLE_LR` after the dispatch is exactly
     * "the callee never wrote lr", so that is the condition. */
    if (end_pc == TLS_ORACLE_LR || ctx->lr == TLS_ORACLE_LR) {
        if (end_pc != TLS_ORACLE_LR) s_inline_lr_leak++;
        ctx->lr = saved_lr;
    }

    if (s_native_trace_left > 0 && (s_native_trace_pc == 0u || s_native_trace_pc == s_probe.pc)) {
        printf("[NativeTrace] %08X in-block call 0x%08X: 1 dispatch(es), %lld cycle(s) paid, "
               "ends at %08X%s\n", s_probe.pc, callee_pc, (long long)*cycles, end_pc,
               (end_pc == TLS_ORACLE_LR) ? " (the callee returned)" : " (SUSPENDED - handed over)");
        fflush(stdout);
    }

    s_inline_calls++;
    s_inline_dispatches++;
    {
        u32 i;
        for (i = 0; i < s_inline_pc_n; i++)
            if (s_inline_pc[i].pc == callee_pc) { s_inline_pc[i].n++; s_inline_pc[i].disp++; break; }
        if (i == s_inline_pc_n && s_inline_pc_n < TLS_INLINE_PCS) {
            s_inline_pc[s_inline_pc_n].pc = callee_pc;
            s_inline_pc[s_inline_pc_n].n = 1;
            s_inline_pc[s_inline_pc_n].disp = 1;
            s_inline_pc_n++;
        }
    }
    return (end_pc == TLS_ORACLE_LR) ? 0u : end_pc;
}

/* The evidence line for the in-block calls: WHICH callee pcs actually ran inside a body, and how
 * many chunk dispatches each absorbed. A row whose in-block call never executes in the measured
 * frames proves nothing (the [NativePiece] lesson: 0x800C08F0 ran 12 822 times in the gate and 0
 * times in the first 900 frames). Printed only when one ran. */
void tls_native_inline_summary(void) {
    if (!s_inline_calls) return;
    printf("[NativeInline] %u in-block guest call(s), %lld chunk dispatch(es) absorbed into the "
           "caller's own block (not charged: the oracle's guard already counted them)\n",
           s_inline_calls, (long long)s_inline_dispatches);
    if (s_inline_lr_leak)
        printf("[NativeInline] %u of them SUSPENDED without writing lr (the sentinel was replaced "
               "by the site's continuation - 5c.46 AP-DP)\n", s_inline_lr_leak);
    if (s_inline_left)
        printf("[NativeInline] %u of them LEFT their chunk in that ONE dispatch - the original's "
               "block ended there, so the body handed the target over (5c.46 AP-EB)\n", s_inline_left);
    if (s_inline_lr_store)
        printf("[NativeInline] %u stack word(s) repaired from the probe's sentinel to the site's "
               "continuation (5c.46 AP-DR: the callee STORES lr, and a resumed callee reads it back)\n",
               s_inline_lr_store);
    for (u32 i = 0; i < s_inline_pc_n; i++)
        printf("[NativeInline]   0x%08X  %u call(s), %u dispatch(es)\n", s_inline_pc[i].pc,
               s_inline_pc[i].n, s_inline_pc[i].disp);
    fflush(stdout);
}

/* 5c.46 AP-DL: EVIDENCE THAT THE CONTINUATION HAND-OVER IS NOT DEAD CODE.
 *
 * The form's whole claim is that a yielding region's body must END its dispatch where a callee's
 * ordinary `blr` meets an exhausted decrementer, because the chunk's `return_dispatch_<chunk>` block
 * tests first and only then resumes at `label_<continuation>`. A gate that never reaches that test
 * would prove nothing (the AP-CR lesson: a hand-over behind a branch the gate's data does not take is
 * not measured), and the test cannot be observed from the probe side - the pc a dispatch stops at is
 * a loop head, a callee and a continuation alike.
 *
 * So the emitted body asks this helper instead of comparing the decrementer inline, and the summary
 * counts the two halves: how many times a continuation hand-over actually fired, and at which pcs.
 * `cont` is the row's own continuation (evidence only; the decision is the chunk's own test).
 */
#define TLS_CONT_PCS 32
static struct { u32 pc; u32 n; } s_cont_pc[TLS_CONT_PCS];
static u32 s_cont_pc_n;
static u32 s_cont_fired;

int tls_native_call_continuation(CPUState* ctx, u32 cont) {
    if (ctx->downcount > tls_oracle_chain_threshold()) return 0;
    s_cont_fired++;
    {
        u32 i;
        for (i = 0; i < s_cont_pc_n; i++)
            if (s_cont_pc[i].pc == cont) { s_cont_pc[i].n++; break; }
        if (i == s_cont_pc_n && s_cont_pc_n < TLS_CONT_PCS) {
            s_cont_pc[s_cont_pc_n].pc = cont;
            s_cont_pc[s_cont_pc_n].n = 1;
            s_cont_pc_n++;
        }
    }
    return 1;
}

void tls_native_cont_summary(void) {
    if (!s_cont_fired) return;
    printf("[NativeCont] %u hand-over(s) at an in-chunk call's CONTINUATION (the chunk's "
           "return_dispatch test found the decrementer exhausted)\n", s_cont_fired);
    for (u32 i = 0; i < s_cont_pc_n; i++)
        printf("[NativeCont]   0x%08X  %u hand-over(s)\n", s_cont_pc[i].pc, s_cont_pc[i].n);
    fflush(stdout);
}


/* 5c.46 AP-CK: A TEST OF THE JOURNAL ITSELF, because an IDEMPOTENT function cannot prove that the
 * undo works - a 48-byte copy ends up with the same bytes whether the oracle's stores were rolled
 * back or not. This does what a copy cannot: writes the SAME word twice with different values,
 * writes a second word, then rolls back. It checks (a) every store was journaled with its pre-write
 * bytes, (b) the restore walks the log in reverse order so the repeated address unwinds to its
 * ORIGINAL value rather than to the first overwrite, and (c) guest memory is exactly as it was.
 *
 * Off unless TLS_NATIVE_SELFTEST=1, and it restores the 8 bytes it touches (that is what it is
 * testing). A FAIL is fatal: without a working journal the store comparison is vacuous, so no run
 * after it may be read as an acceptance. */
static u32 tls_selftest_be32(const u8* b) {
    return ((u32)b[0] << 24) | ((u32)b[1] << 16) | ((u32)b[2] << 8) | (u32)b[3];
}

static void tls_native_journal_selftest(CPUState* ctx) {
    if (!getenv("TLS_NATIVE_SELFTEST")) return;
    const u32 ea = 0x80000400u;            /* low MEM1; saved by the journal, restored by it */
    const u32 v0 = mem_read32(ctx, ea);
    const u32 v1 = mem_read32(ctx, ea + 4u);
    const u32 w0 = 0xA5A5A5A5u;
    const u32 w2 = 0x5A5A5A5Au;

    if (g_mem_write_journal == NULL) ppc_set_mem_write_journal(tls_journal_write, NULL);
    s_j_cpu = ctx;
    s_j_active = s_j_orig;
    s_j_n = 0;
    s_j_other = 0;
    s_j_overflow = 0;
    s_j_phase = 0;
    s_j_armed = 1;
    mem_write32(ctx, ea, w0);              /* store 0: word A = w0          */
    mem_write32(ctx, ea + 4u, ~v1);        /* store 1: word B = ~v1         */
    mem_write32(ctx, ea, w2);              /* store 2: word A again = w2    */
    s_j_armed = 0;
    for (u32 i = 0; i < s_j_n; i++) tls_journal_capture_after(ctx, &s_j_orig[i]);

    const int n = (int)s_j_n;
    const u32 b0 = n > 0 ? tls_selftest_be32(s_j_orig[0].before) : 0;
    const u32 b1 = n > 1 ? tls_selftest_be32(s_j_orig[1].before) : 0;
    const u32 b2 = n > 2 ? tls_selftest_be32(s_j_orig[2].before) : 0;
    const u32 a2 = n > 2 ? tls_selftest_be32(s_j_orig[2].after) : 0;

    for (u32 i = s_j_n; i-- > 0;) tls_journal_restore(ctx, &s_j_orig[i]);
    const u32 r0 = mem_read32(ctx, ea);
    const u32 r1 = mem_read32(ctx, ea + 4u);

    const int ok = n == 3 &&
                   b0 == v0 &&            /* first store saw the entry value      */
                   b1 == v1 &&
                   b2 == w0 &&            /* duplicate store saw the FIRST write  */
                   a2 == w2 &&            /* and its final value was the second   */
                   r0 == v0 && r1 == v1;  /* reverse-order undo restored memory   */
    printf("[NativeSelftest] %s: %d store(s) journaled; pre-write bytes %08X/%08X/%08X "
           "(entry, entry, after-first-write); last final %08X; restored %08X/%08X vs %08X/%08X\n",
           ok ? "PASS" : "FAIL", n, b0, b1, b2, a2, r0, r1, v0, v1);
    fflush(stdout);
    if (!ok) {
        printf("[NativeSelftest] the write journal cannot undo a repeated store: the acceptance "
               "protocol's store comparison is NOT sound on this build - refusing to continue\n");
        fflush(stdout);
        exit(4);
    }
}

#ifdef _WIN32
#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include <mmsystem.h>
#include "gfx_backend.h"
#include "aurora_live_host.h"
#include "audio_player.h"
#include "tls_sym.h"
#include "gx_fifo_capture.h"
#include "tls_debug.h"

bool g_interactive_mode = false;
bool g_auto_start_game = false; // Default: clean natural boot into Title Screen
int g_runner_current_frame = 0;
static HWND s_hwnd = NULL;
static bool s_window_closed = false;
static GfxConfig s_gfx_config = {0};

static LRESULT CALLBACK window_proc(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam) {
    switch (msg) {
        case WM_SIZE:
            if (wParam != SIZE_MINIMIZED) {
                gfx_backend_resize(LOWORD(lParam), HIWORD(lParam));
            }
            return 0;
        case WM_SYSKEYDOWN:
            // Alt + Enter toggles fullscreen
            if (wParam == VK_RETURN && (lParam & (1 << 29))) {
                gfx_backend_toggle_fullscreen();
                return 0;
            }
            break;
        case WM_CLOSE:
            s_window_closed = true;
            DestroyWindow(hwnd);
            return 0;
        case WM_DESTROY:
            s_window_closed = true;
            PostQuitMessage(0);
            return 0;
    }
    return DefWindowProcA(hwnd, msg, wParam, lParam);
}

static bool init_display_window(int width, int height, GfxBackendType backend_type, bool vsync, int target_fps,
                                bool start_minimized) {
    WNDCLASSA wc = {0};
    wc.lpfnWndProc = window_proc;
    wc.hInstance = GetModuleHandle(NULL);
    wc.lpszClassName = "TLS_Runner_Class";
    wc.hCursor = LoadCursor(NULL, IDC_ARROW);
    wc.hbrBackground = (HBRUSH)GetStockObject(BLACK_BRUSH);
    RegisterClassA(&wc);

    RECT r = {0, 0, width, height};
    AdjustWindowRect(&r, WS_OVERLAPPEDWINDOW, FALSE);

    /* A minimised start is not a cosmetic option: activating a window mid-run steals
     * focus from whatever the user is doing (that cost this project a whole session
     * of Dolphin debugging). Create it hidden in that case and only ever show it
     * minimised without activation, so it never takes the foreground. WM_SIZE ignores
     * SIZE_MINIMIZED, so the swap chain keeps the size it was created with and the
     * back-buffer capture before Present is unaffected. */
    s_hwnd = CreateWindowA(
        "TLS_Runner_Class",
        "Project The Maybe(Not) Last Story - Native PC Port [Hardware Accelerated]",
        WS_OVERLAPPEDWINDOW | (start_minimized ? 0 : WS_VISIBLE),
        CW_USEDEFAULT, CW_USEDEFAULT,
        r.right - r.left, r.bottom - r.top,
        NULL, NULL, GetModuleHandle(NULL), NULL
    );

    if (!s_hwnd) return false;

    s_gfx_config.backend_type = backend_type;
    s_gfx_config.window_width = width;
    s_gfx_config.window_height = height;
    s_gfx_config.render_scale = 2; // 1080p scale
    s_gfx_config.target_fps = target_fps;
    s_gfx_config.vsync = vsync;
    s_gfx_config.fullscreen = false;
    s_gfx_config.aspect_ratio = GFX_ASPECT_16_9;

    if (!gfx_backend_init(s_hwnd, &s_gfx_config)) {
        printf("[Runner] Warning: Failed to initialize graphics backend, window output disabled.\n");
        return false;
    }

    if (start_minimized) {
        /* SW_SHOWMINNOACTIVE: minimised, and explicitly NOT activated. */
        ShowWindow(s_hwnd, SW_SHOWMINNOACTIVE);
    } else {
        ShowWindow(s_hwnd, SW_SHOWNORMAL);
        UpdateWindow(s_hwnd);
        SetForegroundWindow(s_hwnd);
        SetFocus(s_hwnd);
    }

    char title[256];
    snprintf(title, sizeof(title),
             "Project The Maybe(Not) Last Story (TrueEnding) - Native PC Port [%s, %s]",
             gfx_backend_get_name(), vsync ? "VSync ON" : "VSync OFF");
    SetWindowTextA(s_hwnd, title);

    timeBeginPeriod(1);
    printf("[Runner] Display window initialized (%dx%d) using %s%s\n",
           width, height, gfx_backend_get_name(),
           start_minimized ? " [minimized, no focus steal]" : "");
    return true;
}

static bool update_display_window(const u8* yuyv_fb) {
    if (!s_hwnd || s_window_closed) return false;

    MSG msg;
    while (PeekMessageA(&msg, NULL, 0, 0, PM_REMOVE)) {
        if (msg.message == WM_QUIT) {
            s_window_closed = true;
            return false;
        }
        TranslateMessage(&msg);
        DispatchMessageA(&msg);
    }

    if (s_window_closed) return false;

    // Real-time FPS calculation in title bar
    static LARGE_INTEGER s_last_fps_qpc = {0};
    static LARGE_INTEGER s_qpc_freq = {0};
    static int s_fps_frame_count = 0;
    if (s_qpc_freq.QuadPart == 0) {
        QueryPerformanceFrequency(&s_qpc_freq);
        QueryPerformanceCounter(&s_last_fps_qpc);
    }
    s_fps_frame_count++;
    LARGE_INTEGER now_qpc;
    QueryPerformanceCounter(&now_qpc);
    double elapsed_fps_sec = (double)(now_qpc.QuadPart - s_last_fps_qpc.QuadPart) / (double)s_qpc_freq.QuadPart;
    if (elapsed_fps_sec >= 0.5) {
        double current_fps = (double)s_fps_frame_count / elapsed_fps_sec;
        char title[256];
        snprintf(title, sizeof(title),
                 "The Last Story (TrueEnding PC Port) - [%s | %.1f FPS | %s]",
                 gfx_backend_get_name(), current_fps, s_gfx_config.vsync ? "VSync ON" : "VSync OFF");
        SetWindowTextA(s_hwnd, title);
        s_last_fps_qpc = now_qpc;
        s_fps_frame_count = 0;
    }

    static uint8_t s_black_fb[640 * 480 * 2];
    static bool s_black_fb_inited = false;
    if (!s_black_fb_inited) {
        for (int i = 0; i < 640 * 480 * 2; i += 4) {
            s_black_fb[i + 0] = 16;
            s_black_fb[i + 1] = 128;
            s_black_fb[i + 2] = 16;
            s_black_fb[i + 3] = 128;
        }
        s_black_fb_inited = true;
    }
    const uint8_t* present_fb = yuyv_fb ? yuyv_fb : s_black_fb;
    gfx_backend_present(present_fb, 640, 480);
    return true;
}
#endif


/* End of the DOL's .bss. The OS places the main thread stack immediately above
 * it, so this is the one fact the host needs to compute the same memory map the
 * application's linker script defines (see init_wii_low_memory). */
static u32 s_guest_static_end = 0;

static bool load_dol_into_cpu(CPUState* cpu, const char* path) {
    DOLFile dol;
    if (!dol_load(&dol, path)) {
        fprintf(stderr, "error: failed to load DOL file: %s\n", path);
        return false;
    }

    printf("[Runner] Loaded DOL header from: %s\n", path);
    printf("         Entry Point: 0x%08X\n", dol.header.entry_point);

    // Load text sections
    for (int i = 0; i < DOL_NUM_TEXT; i++) {
        if (dol.header.text_sizes[i] == 0) continue;
        u32 addr = dol.header.text_addresses[i];
        u32 size = dol.header.text_sizes[i];
        const u8* data = dol_get_text_section(&dol, i);
        void* dest = resolve_guest_pointer(cpu, addr);
        if (dest) {
            memcpy(dest, data, size);
            printf("         Text[%d]: 0x%08X - 0x%08X (%u bytes)\n", i, addr, addr + size, size);
        } else {
            fprintf(stderr, "warn: unable to map text section %d at 0x%08X\n", i, addr);
        }
    }

    // Zero BSS prior to loading data so initialized sdata/sdata2 sections are preserved
    if (dol.header.bss_size > 0) {
        void* dest = resolve_guest_pointer(cpu, dol.header.bss_address);
        if (dest) {
            memset(dest, 0, dol.header.bss_size);
            printf("         BSS:     0x%08X - 0x%08X (%u bytes zeroed)\n",
                   dol.header.bss_address, dol.header.bss_address + dol.header.bss_size, dol.header.bss_size);
        }
        s_guest_static_end = dol.header.bss_address + dol.header.bss_size;
    }

    // Load data sections
    for (int i = 0; i < DOL_NUM_DATA; i++) {
        if (dol.header.data_sizes[i] == 0) continue;
        u32 addr = dol.header.data_addresses[i];
        u32 size = dol.header.data_sizes[i];
        const u8* data = dol_get_data_section(&dol, i);
        void* dest = resolve_guest_pointer(cpu, addr);
        if (dest) {
            memcpy(dest, data, size);
            printf("         Data[%d]: 0x%08X - 0x%08X (%u bytes)\n", i, addr, addr + size, size);
        } else {
            fprintf(stderr, "warn: unable to map data section %d at 0x%08X\n", i, addr);
        }
    }

    printf("[DOL CHECK] 0x807785E4 after load = 0x%08X (expected 0x80084F30)\n", mem_read32(cpu, 0x807785E4));
    cpu->pc = dol.header.entry_point;
    dol_free(&dol);
    return true;
}

static void init_wii_low_memory(CPUState* cpu) {
    /* The MEM1 arena low is not a free choice: the guest's OSInit takes it from
     * BI2 (0x8000310C) when that field is non-zero and skips its own computation,
     * and the very first thing the engine does with it is carve a 1 MB heap at
     * OSGetMEM1ArenaLo(). The application's linker script defines the map this
     * value has to respect (asm/ldscript.lcf):
     *
     *     _stack_end   = end of .bss
     *     _stack_addr  = _stack_end + 0x10000        (main thread stack, 64 KB)
     *     _db_stack_addr = _stack_addr + 0x2000      (debugger stack, 8 KB)
     *     __ArenaLo    = (_db_stack_addr + 31) & ~31
     *
     * Both halves were verified in the run: BSS ends at 0x808893B0 and the boot
     * thread reports stackBase=0x808993B0 / stackEnd=0x808893B0.
     *
     * The previous hardcoded 0x8088A000 was 0xC50 bytes above .bss - i.e. inside
     * the main thread's own stack, not above it. Consequences observed, not
     * inferred: the engine's 1 MB heap (arena+8) grew upward through unwritten
     * stack, and at frame 830 an allocation returned 0x80898D60, a live stack
     * address. The caller (fn_800838B8, the game's allocate-through-vtable
     * helper) stored it and then returned through its own clobbered save slot:
     * `lwz r0,0x34(r1); mtlr r0; blr` with r0 = 0xAA, dispatching pc 0xA8. The
     * boot thread then executed string data ("...el/textures/...") as code and
     * never re-entered the frame loop. TLS_WATCH_ADDR on 0x8087E768 showed
     * OSSetMEM1ArenaLo(0x8088A000) at frame 0 from lr=0x805EB7EC, i.e. through
     * the BI2 field written below, which is why this is the fix. */
    const u32 app_stack_size = 0x10000u;  /* _stack_addr - _stack_end */
    const u32 db_stack_size  = 0x2000u;   /* _db_stack_addr - _stack_addr */
    u32 static_end = s_guest_static_end ? s_guest_static_end : 0x808893B0u;
    u32 arena_lo = (static_end + app_stack_size + db_stack_size + 31u) & ~31u;
    /* TLS_ARENALO=<hex> overrides for A/B experiments only. */
    {
        const char* e = getenv("TLS_ARENALO");
        if (e) {
            arena_lo = (u32)strtoul(e, NULL, 0);
            printf("[Runner] MEM1 arena low overridden to 0x%08X (TLS_ARENALO)\n", arena_lo);
        }
    }

    // Standard Wii low memory configuration (OS hardware/arena pointers)
    mem_write32(cpu, 0x80000028, 0x04000000); // MEM1 size: 64 MB
    mem_write32(cpu, 0x8000002C, 0x00000002); // Console type: Wii
    mem_write32(cpu, 0x80000030, arena_lo);   // OSBootInfo ArenaLo
    mem_write32(cpu, 0x80000034, 0x83FE0000); // ArenaHi

    mem_write32(cpu, 0x800000E4, 0);          // __OSCurrentThread = NULL
    mem_write32(cpu, 0x800000E8, 0);          // __OSCurrentContext = NULL

    mem_write32(cpu, 0x800000F0, 0x04000000); // MEM2 size: 64 MB
    mem_write32(cpu, 0x800000F4, 0);          // Wii mode (no GameCube BI2)
    mem_write32(cpu, 0x800000F8, 243000000);  // Bus clock: 243 MHz (0x0E7BE200)
    mem_write32(cpu, 0x800000FC, 60750000);   // Time base frequency: 60.75 MHz (0x039EF880)

    // MEM2 Arena boundaries (OSBootInfo & OSBI2)
    mem_write32(cpu, 0x800030E4, 0x90002000); // MEM2 ArenaLo
    mem_write32(cpu, 0x800030E8, 0x93FE0000); // MEM2 ArenaHi

    // OS BI2 table
    mem_write32(cpu, 0x8000310C, arena_lo);   // BI2 MEM1 ArenaLo (OSInit consumes this)
    mem_write32(cpu, 0x80003110, 0x83FE0000); // BI2 MEM1 ArenaHi
    mem_write32(cpu, 0x80003124, 0x90002000); // BI2 MEM2 ArenaLo
    mem_write32(cpu, 0x80003128, 0x93FE0000); // BI2 MEM2 ArenaHi
    mem_write32(cpu, 0x80003130, 0x93FE0000); // BI2 IPC Buffer Lo
    mem_write32(cpu, 0x80003134, 0x94000000); // BI2 IPC Buffer Hi
    mem_write32(cpu, 0x80003138, 0x04000000); // BI2 Simulated Memory Size (64 MB)

    // Pre-initialize AX audio readiness flag in .sbss (0x8087FFA0)
    mem_write32(cpu, 0x8087FFA0, 1);

    // Pre-initialize NAND and FS library readiness flags
    mem_write32(cpu, 0x80880120, 2); // s_libState = 2 (NAND_LIB_INITIALIZED)
    mem_write32(cpu, 0x8087E8C0, 1); // __fsFd = 1 (ISFS initialized)

    /* 5c.46 AP-CK: prove the write journal can undo a REPEATED store before anything is accepted
     * with it (TLS_NATIVE_SELFTEST=1; inert and silent otherwise). */
    tls_native_journal_selftest(cpu);
}

static inline bool tls_is_system_idle(CPUState* ctx) {
    /* "Idle" may only skip execution when the guest has no pending work. Testing
     * only PC + RunQueueBits is not enough: when the guest sits in the OS idle loop
     * (`while (!*(0x8087F840)) {}` at 0x805F50B0) with no thread in a run queue,
     * that test reports idle forever - so the runner never executes a block, the
     * guest never observes the reschedule word the host raises each vblank, and the
     * whole engine appears to hang at a healthy 60 FPS. Including the pending-work
     * word lets the guest exit its own idle loop and reschedule.
     * TLS_IDLE_IGNORE_PENDING=1 restores the old predicate for A/B. */
    static int s_use_pending = -1;
    if (s_use_pending < 0) s_use_pending = getenv("TLS_IDLE_IGNORE_PENDING") ? 0 : 1;
    if (!tls_is_idle_address(ctx->pc)) return false;
    if (mem_read32(ctx, 0x8087FC60) != 0) return false;
    if (s_use_pending && mem_read32(ctx, 0x8087F840) != 0) return false;
    return true;
}

/* Task-vtable watchpoint. The Chapter 1 handoff dies because the task scheduler
 * executes `lwz r12,12(r12); bctrl` (0x800D28B4) on task objects whose vtable
 * word is 0, so it reads guest address 0x0C and calls 0x01FFFFFC. These two
 * objects are the ones TaskManager still holds when that happens; report every
 * change to their vtable word together with the block that performed it, so the
 * writer - not its victim - is named. */
static void host_watch_task_vtables(CPUState* ctx, u32 block_pc) {
    static const u32 s_addrs[2] = {0x80ADC930u, 0x80B7C950u};
    static u32 s_prev[2] = {0xDEADBEEFu, 0xDEADBEEFu};
    static u32 s_reports = 0;
    for (int i = 0; i < 2; i++) {
        u32 vt = mem_read32(ctx, s_addrs[i]);
        if (s_prev[i] != 0xDEADBEEFu && vt != s_prev[i] && s_reports < 8) {
            s_reports++;
            printf("[Runner] Task vtable watch: 0x%08X 0x%08X -> 0x%08X by block 0x%08X "
                   "(frame %d, lr=0x%08X sp=0x%08X)\n",
                   s_addrs[i], s_prev[i], vt, block_pc, g_runner_current_frame,
                   ctx->lr, ctx->gpr[1]);
            fflush(stdout);
        }
        s_prev[i] = vt;
    }
}

/* Sampled dispatch addresses from the most recent interpreter slice. Used to name
 * the code responsible when a frame burns its entire block budget without
 * producing any geometry - the failure mode where the window keeps reporting a
 * healthy 60 FPS while nothing renders. Sampling one block in 1024 keeps the
 * hot path at a single predictable branch. */
static u32 s_slice_samples[64];
static u32 s_slice_sample_count;

static void host_report_runaway_slice(int frame, int frame_blocks, const char* why) {
    static u32 s_reports = 0;
    if (s_reports >= 3) return;
    s_reports++;
    printf("[Runner] Frame %d burned %d blocks without rendering (%s); sampled dispatches:\n",
           frame, frame_blocks, why);
    for (u32 i = 0; i < s_slice_sample_count; i++) {
        printf("           0x%08X\n", s_slice_samples[i]);
    }
    fflush(stdout);
}

/* __OSCurrentThread watchpoint. tls_wait_probe showed the guest sleeping inside
 * OSSleepThread on 0x807C6F60 with the queue argument correct but the wake never
 * arriving; the same probe read __OSCurrentThread (0x800000E4) as 0x80000001 and
 * later 0x90000004 - neither is a thread object. OSSleepThread loads that global
 * and writes the thread state through it, so once it is junk the sleep/reschedule
 * pair cannot work and the caller spins. Sample it every block while
 * TLS_WATCH_CURRENT_THREAD=1 and name the block that changed it. */
static u32 s_first_thread = 0; /* thread running at the first dispatch: the boot/main thread */
static void host_watch_os_current_thread(CPUState* ctx, u32 block_pc) {
    static int s_enabled = -1;
    static u32 s_prev = 0;
    static int s_reports = 0;
    static int s_bad_reports = 0;
    static int s_have_prev = 0;
    /* Remember the thread running at the first dispatch: that is the boot/main
     * thread, and reporting its state at shutdown distinguishes "still blocked on
     * a queue" from "returned, so it no longer exists". */
    if (!s_first_thread) s_first_thread = mem_read32(ctx, 0x800000E4);
    if (s_enabled < 0) {
        s_enabled = getenv("TLS_WATCH_CURRENT_THREAD") ? 1 : 0;
    }
    if (!s_enabled) return;
    u32 cur = mem_read32(ctx, 0x800000E4);
    if (!s_have_prev) { s_prev = cur; s_have_prev = 1; return; }
    if (cur == s_prev) return;
    u32 prev = s_prev;
    s_prev = cur;
    /* Anything that is not a 4-byte aligned address in the MEM1/MEM2 heaps is not
     * an OSThread. Those transitions are the ones that matter; ordinary thread
     * switches between two real thread objects are summarised by count only. */
    bool invalid = (cur != 0) && ((cur & 3u) != 0u || cur < 0x80000000u);
    if (invalid) {
        if (s_bad_reports++ >= 40) return;
    } else if (s_reports >= 6) {
        return;
    } else {
        s_reports++;
    }
    printf("[Runner] __OSCurrentThread 0x%08X -> 0x%08X%s by block pc=0x%08X lr=0x%08X sp=0x%08X (frame %d)\n",
           prev, cur, invalid ? " [INVALID]" : "", block_pc, ctx->lr, ctx->gpr[1], g_runner_current_frame);
    printf("         0x800000C0:");
    for (u32 a = 0x800000C0; a < 0x80000100; a += 4) printf(" %08X", mem_read32(ctx, a));
    printf("\n");
    u32 sp = ctx->gpr[1];
    for (int depth = 0; depth < 8; depth++) {
        if (sp < 0x80000000u || sp >= 0x80800000u || (sp & 3u)) break;
        u32 back = mem_read32(ctx, sp);
        u32 saved_lr = mem_read32(ctx, sp + 4);
        printf("         frame %d sp=0x%08X lr=0x%08X back=0x%08X\n", depth, sp, saved_lr, back);
        if (back <= sp) break;
        sp = back;
    }
    fflush(stdout);
}

/* Generic sampled memory watch. TLS_WATCH_ADDR=0xAAAAAAAA,0xBBBBBBBB (up to 4)
 * reports every change of those words together with the block that made it.
 * Sampling once per dispatched block catches stores of any width (byte, word,
 * memcpy), which a mem_write32 hook would miss. It follows a stalled manager's
 * pending-operation pointer and thread-queue heads without hardcoding addresses. */
static void host_watch_addrs(CPUState* ctx, u32 block_pc) {
    static int s_init = -1;
    static u32 s_addr[4];
    static u32 s_prev[4];
    static int s_n = 0;
    static int s_reports = 0;
    static int s_from = -1, s_to = -1;
    if (s_init < 0) {
        s_init = 1;
        const char* env = getenv("TLS_WATCH_ADDR");
        if (env) {
            const char* p = env;
            while (*p && s_n < 4) {
                /* Base 16, not base 0: the documented form is a bare hex address
                 * (`TLS_WATCH_ADDR=92AEAEC0`), and strtoul(...,0) stops at the first hex
                 * letter - so the address silently became 92 (or 80536), the watch never
                 * matched and the run reported zero changes, which reads exactly like
                 * "nothing writes here" (handover 5c.46 AP-V5). */
                s_addr[s_n] = (u32)strtoul(p, (char**)&p, 16);
                s_prev[s_n] = 0xDEADBEEFu;
                s_n++;
                while (*p == ',' || *p == ' ') p++;
            }
        }
        /* TLS_WATCH_FROM=<frame> / TLS_WATCH_TO=<frame> bound the watch in GUEST frames.
         * Needed whenever the address is rewritten every frame: the 300-report cap then
         * spends itself on the first noisy frames and the window of interest never
         * reaches the log (handover 5c.46 AP-R - the hero bake's source is rewritten
         * every frame, so an ungated watch answered nothing). */
        { const char* f = getenv("TLS_WATCH_FROM"); s_from = f ? atoi(f) : -1; }
        { const char* t = getenv("TLS_WATCH_TO");   s_to   = t ? atoi(t) : -1; }
    }
    if (s_n == 0) return;
    if (s_from >= 0 && g_runner_current_frame < s_from) return;
    if (s_to >= 0 && g_runner_current_frame > s_to) return;
    for (int i = 0; i < s_n; i++) {
        u32 v = mem_read32(ctx, s_addr[i]);
        if (s_prev[i] == 0xDEADBEEFu) { s_prev[i] = v; continue; }
        if (v == s_prev[i]) continue;
        u32 old = s_prev[i];
        s_prev[i] = v;
        if (s_reports++ >= 300) continue;
        {
            /* Symbolised with config/symbols.txt (Track A's map, recomp/tls_sym.c), so a hit is
             * readable in the log: "by block pc=fn_802189EC+0x3C" instead of bare hex. */
            char sym[80];
            tls_sym_format(block_pc, sym, sizeof(sym));
            printf("[Runner] WATCH 0x%08X: 0x%08X -> 0x%08X by block pc=0x%08X (%s) lr=0x%08X "
                   "(frame %d) r3=0x%08X r4=0x%08X r5=0x%08X r6=0x%08X\n",
                   s_addr[i], old, v, block_pc, sym, ctx->lr, g_runner_current_frame,
                   ctx->gpr[3], ctx->gpr[4], ctx->gpr[5], ctx->gpr[6]);
        }
        fflush(stdout);
    }
}

/* PC histogram for a slice that burned its entire block budget while producing no
 * geometry. The per-frame PC sample names only where the guest happened to stop, so
 * it cannot tell "parked in an allocator" from "grinding through a loop"; counting
 * every 32nd dispatched block does. TLS_PC_HIST=1. */
#define TLS_PC_HIST_MAX 512
static u32 s_pch_pc[TLS_PC_HIST_MAX];
static u32 s_pch_cnt[TLS_PC_HIST_MAX];
static u32 s_pch_n;
static u32 s_pch_samples;

static int host_pc_hist_enabled(void) {
    static int s_on = -1;
    if (s_on < 0) s_on = getenv("TLS_PC_HIST") ? 1 : 0;
    return s_on;
}

static inline void host_pc_hist_sample(u32 pc) {
    if (!s_pch_n && s_pch_n >= TLS_PC_HIST_MAX) return;
    s_pch_samples++;
    for (u32 i = 0; i < s_pch_n; i++) {
        if (s_pch_pc[i] == pc) { s_pch_cnt[i]++; return; }
    }
    if (s_pch_n < TLS_PC_HIST_MAX) {
        s_pch_pc[s_pch_n] = pc;
        s_pch_cnt[s_pch_n] = 1;
        s_pch_n++;
    }
}

static void host_pc_hist_reset(void) {
    s_pch_n = 0;
    s_pch_samples = 0;
}

static void host_pc_hist_report(int frame, u32 frame_blocks) {
    printf("[Runner] Frame %d used %u blocks with no output; top dispatched PCs "
           "(%u samples):\n", frame, frame_blocks, s_pch_samples);
    for (int rank = 0; rank < 8; rank++) {
        u32 best = 0;
        for (u32 i = 1; i < s_pch_n; i++) if (s_pch_cnt[i] > s_pch_cnt[best]) best = i;
        if (!s_pch_n || !s_pch_cnt[best]) break;
        printf("          0x%08X  %6u samples (%5.1f%%)\n", s_pch_pc[best], s_pch_cnt[best],
               100.0 * (double)s_pch_cnt[best] / (double)(s_pch_samples ? s_pch_samples : 1));
        s_pch_cnt[best] = 0;
    }
    fflush(stdout);
}

/* ---------------------------------------------------------------------------------------------
 * 5c.46 AP-CF: NATIVE-PORT COVERAGE (TLS_COVERAGE=1) - THE DECOMPILE ORDER, MEASURED.
 *
 * The goal changed from "reproduce the retail binary" to "build the game natively from decompiled
 * C". Those two goals rank functions in opposite directions: a byte-match target cares about how
 * many bytes a function accounts for, a native port cares about how many times the game EXECUTES
 * it - and about whether it runs at all, because a function the game never calls cannot break the
 * port and is not worth decompiling first. So this samples the dispatch PC, resolves it to its
 * function through config/symbols.txt, and writes logs_ap/coverage.tsv every 500 frames and at
 * exit: rank, start, samples, share, size, name. Track A's queue is then ordered by measured
 * runtime weight instead of by address or subsystem.
 *
 * It samples every 8th block, so a function must run ~8 blocks between sample points to appear.
 * The file's claim is therefore "not sampled", never "not executed"; a reachability analysis is
 * what settles the unexecuted set. Cost when enabled: one bisect per sampled block, ~1-2 ms per
 * field frame - a coverage run is a measurement run, not a perf run.
 * ------------------------------------------------------------------------------------------- */
#define COV_SLOTS 16384
static uint32_t s_cov_fn[COV_SLOTS];
static uint32_t s_cov_cnt[COV_SLOTS];
static uint32_t s_cov_n;
static uint64_t s_cov_hits;
static int      s_cov_on = -1;
static int      s_cov_reg;

typedef struct { uint32_t fn, cnt, size; } CovRow;
static int cov_cmp(const void* a, const void* b) {
    const CovRow* x = (const CovRow*)a;
    const CovRow* y = (const CovRow*)b;
    if (x->cnt != y->cnt) return x->cnt < y->cnt ? 1 : -1;
    return x->fn > y->fn ? 1 : -1;
}

static void coverage_dump(void) {
    if (s_cov_on != 1 || s_cov_n == 0) return;
    static CovRow rows[COV_SLOTS];
    uint32_t n = 0, bytes = 0;
    for (uint32_t i = 0; i < COV_SLOTS; i++) {
        if (!s_cov_fn[i]) continue;
        uint32_t sz = 0;
        tls_sym_fn_start(s_cov_fn[i], &sz);
        rows[n].fn = s_cov_fn[i];
        rows[n].cnt = s_cov_cnt[i];
        rows[n].size = sz;
        bytes += sz;
        n++;
    }
    qsort(rows, n, sizeof(rows[0]), cov_cmp);
    FILE* f = fopen("logs_ap/coverage.tsv", "wb");
    if (f == NULL) return;
    fprintf(f, "# samples=%llu distinct_functions=%u executed_bytes=%u\n",
            (unsigned long long)s_cov_hits, n, bytes);
    fprintf(f, "rank\tstart\tsamples\tshare_pct\tsize\tname\n");
    for (uint32_t i = 0; i < n; i++) {
        char nm[80];
        tls_sym_format(rows[i].fn, nm, sizeof(nm));
        fprintf(f, "%u\t0x%08X\t%u\t%.3f\t%u\t%s\n", i + 1, rows[i].fn, rows[i].cnt,
                s_cov_hits ? 100.0 * (double)rows[i].cnt / (double)s_cov_hits : 0.0,
                rows[i].size, nm);
    }
    fclose(f);
    printf("[Coverage] %llu samples, %u distinct functions, %u B of executed code -> logs_ap/coverage.tsv\n",
           (unsigned long long)s_cov_hits, n, bytes);
    for (uint32_t i = 0; i < n && i < 15; i++) {
        char nm[80];
        tls_sym_format(rows[i].fn, nm, sizeof(nm));
        printf("           %2u. %-44s %8u  %5.2f%%\n", i + 1, nm, rows[i].cnt,
               s_cov_hits ? 100.0 * (double)rows[i].cnt / (double)s_cov_hits : 0.0);
    }
    fflush(stdout);
}

static int coverage_enabled(void) {
    if (s_cov_on < 0) {
        s_cov_on = getenv("TLS_COVERAGE") ? 1 : 0;
        if (s_cov_on && !s_cov_reg) { s_cov_reg = 1; atexit(coverage_dump); }
    }
    return s_cov_on;
}

static inline void coverage_sample(uint32_t pc) {
    static uint32_t cpc, cfn;
    if (pc != cpc) { cfn = tls_sym_fn_start(pc, NULL); cpc = pc; }
    const uint32_t fn = cfn;
    if (!fn) return;
    s_cov_hits++;
    for (uint32_t i = 0; i < 16u; i++) {
        const uint32_t slot = (fn * 2654435761u + i) & (COV_SLOTS - 1u);
        if (s_cov_fn[slot] == fn) { s_cov_cnt[slot]++; return; }
        if (!s_cov_fn[slot]) {
            if (s_cov_n >= COV_SLOTS) return;
            s_cov_fn[slot] = fn;
            s_cov_cnt[slot] = 1;
            s_cov_n++;
            return;
        }
    }
}

/* 5c.46 AP-BR §13 experiment 3 (performance session): the dispatch cost experiment lives in
 * recomp/replacements.c (`tls_repl_gate`), because a cache of pc -> recompiled function was
 * measured to be UNSOUND: several replacement handlers return 0 *conditionally* and are then
 * needed on a later dispatch of the same address, so "this address had no handler once" is not
 * the same as "this address has no handler". The exact-address gate there is sound by
 * construction because it is built from the switch's own labels. This wrapper only exists so
 * the loop body reads the same in every variant. */

/* 5c.46 AP-CD §10: LR histogram at the two GX copy entries. Track A mapped the guest's 30 GXCopyTex
 * call sites; the LR recorded here is exactly one of them (or the wrapper's return address), which is
 * what decides WHICH path issues the cave's ~255 copies per frame. See the call site in
 * tls_run_blocks() and the print in the frame report. */
static int s_gxlr_on = -1;
#define GXLR_SLOTS 64
static u32 s_gxlr_site[GXLR_SLOTS];
static u32 s_gxlr_which[GXLR_SLOTS];
static u32 s_gxlr_cnt[GXLR_SLOTS];
static u32 s_gxlr_n;
static void host_gxcopy_note(CPUState* ctx, u32 pc) {
    int which;
    if (pc == 0x80615560u) which = 0;        /* GXCopyTex */
    else if (pc == 0x80071D80u) which = 1;   /* gx_copyEfbRectToTexObj (the wrapper) */
    else return;
    const u32 lr = ctx->lr;
    for (u32 i = 0; i < s_gxlr_n; i++) {
        if (s_gxlr_site[i] == lr && s_gxlr_which[i] == (u32)which) { s_gxlr_cnt[i]++; return; }
    }
    if (s_gxlr_n < GXLR_SLOTS) {
        s_gxlr_site[s_gxlr_n] = lr;
        s_gxlr_which[s_gxlr_n] = (u32)which;
        s_gxlr_cnt[s_gxlr_n] = 1;
        s_gxlr_n++;
    }
}

static inline int tls_run_blocks(CPUState* ctx, u32 max_blocks) {
    u32 blocks = 0;
    s_slice_sample_count = 0;
    static int s_pch_enabled_cached = -1;
    if (s_pch_enabled_cached < 0) s_pch_enabled_cached = host_pc_hist_enabled();
    /* 5c.46 AP-DM ROUND 9: THE DISPATCH TRACE FOR ONE FRAME.
     *
     * The FIFO hash names the frame whose guest OUTPUT diverges; the WGPIPE write trace named the
     * two different GX functions whose writes meet at that point (one called from inside the GX
     * library, the other from atn_Reticle_updateDraw). Neither says WHICH BRANCH sent the two
     * states down different paths. Every one of those questions is a question about the sequence
     * of dispatched pcs, so this records them: armed by `TLS_BLOCK_TRACE=<frame>,<path>`, one
     * `pc lr` line per dispatch of that frame, and two runs differ at the FIRST line whose guest
     * took a different branch. Inert when unarmed (one cached int). */
    static int s_bt_frame = -2;
    static char s_bt_path[512];
    static FILE* s_bt_fp;
    if (s_bt_frame == -2) {
        s_bt_frame = -1;
        const char* e = getenv("TLS_BLOCK_TRACE");
        char p[500];
        int f = -1;
        if (e && sscanf(e, "%d,%499s", &f, p) == 2 && f >= 0) {
            snprintf(s_bt_path, sizeof(s_bt_path), "%s", p);
            s_bt_frame = f;
        }
    }
    while (max_blocks == 0u || blocks < max_blocks) {
        if (tls_is_system_idle(ctx)) {
            break;
        }
        u32 pc_before = ctx->pc;
        const u32 pc_lr_before = ctx->lr;   /* AP-DR: the lr this dispatch arrives with */
        /* 5c.46 AP-DR: THE PROBE'S SENTINEL MUST NEVER REACH THE GUEST - and it reached ctx->pc.
         *
         * The lr half of this rule is AP-DP's (`tls_native_guest_call_yield` restores `saved_lr`
         * when the callee suspended without writing lr). This is the OTHER half: a block trace of
         * frame 1948 shows the chassis DISPATCHING pc=0x8FFFFFFC in the state that has row
         * 0x800A1340 installed and never in the accepted state, and every dispatch after it walks a
         * different path (0x800A0D64, 0x80097B14, 0x800A0A68 ... where the accepted state runs
         * 0x800A13D8 -> 0x800DC500). Naming the row whose probe left it there is the whole point. */
        if (pc_before == TLS_ORACLE_LR && s_leak_reports < 16) {
            s_leak_reports++;
            printf("[NativeLeak] frame=%d the chassis is dispatching the ORACLE SENTINEL 8FFFFFFC: "
                   "lr=%08X last row probe pc=%08X probe_active=%d inline calls=%u sp=%08X "
                   "last lr_slot pc=%08X ea=%08X val=%08X pending=%u\n",
                   g_runner_current_frame, ctx->lr, s_probe.pc, s_probe.active, s_inline_calls,
                   ctx->gpr[1], s_lr_slot_pc, s_lr_slot_ea, s_lr_slot_val, s_lr_slot_pending);
            /* Which stack word actually HOLDS the sentinel: the probe restores the slot it wrote,
             * so a hit here is either that slot (the restore missed) or a DIFFERENT one that the
             * probe's temporary value reached by being copied into a callee's frame. */
            for (u32 off = 0; off < 0x600u; off += 4) {
                const u32 a = ctx->gpr[1] + off;
                if (mem_read32(ctx, a) == TLS_ORACLE_LR)
                    printf("[NativeLeak]   [sp+0x%03X] (=%08X) holds the sentinel\n", off, a);
            }
            fflush(stdout);
        }
        /* 5c.46 AP-DM ROUND 9: THE INPUTS AT ONE GUEST PC, IN BOTH STATES.
         *
         * The dispatch trace says the two states dispatch the SAME block (0x8007557C) and then go
         * different ways, so the block's INPUT differs - and no per-row check names it, because the
         * block is chunk code, not a row. This dumps the whole register file (r0 included, which
         * the row check excludes) and the decrementer the first time a chosen (frame, pc) is
         * dispatched: `TLS_STATE_AT=<frame>,<pc-hex>,<path>`. A/B diff of one file each names the
         * register that decided the branch. */
        {
            static int s_st_frame = -2;
            static u32 s_st_pc[8];
            static char s_st_path[512];
            static FILE* s_st_fp;
            static int s_st_hits[8];
            static int s_st_npc;
            if (s_st_frame == -2) {
                s_st_frame = -1;
                const char* e = getenv("TLS_STATE_AT");
                char spec[500], p[400];
                unsigned f = 0;
                if (e && sscanf(e, "%u,%399[^,],%399s", &f, spec, p) == 3) {
                    snprintf(s_st_path, sizeof(s_st_path), "%s", p);
                    s_st_frame = (int)f;
                    /* `pc1|pc2|...`: up to eight pcs, dumped independently. */
                    char* tok = spec;
                    while (tok && *tok && s_st_npc < 8) {
                        char* bar = strchr(tok, '|');
                        if (bar) *bar = '\0';
                        unsigned v = 0;
                        if (sscanf(tok, "%x", &v) == 1) s_st_pc[s_st_npc++] = v;
                        tok = bar ? bar + 1 : NULL;
                    }
                }
            }
            int st_slot = -1;
            if (s_st_frame >= 0 && g_runner_current_frame == s_st_frame) {
                for (int i = 0; i < s_st_npc; i++)
                    if (pc_before == s_st_pc[i] && s_st_hits[i] < 8) { st_slot = i; break; }
            }
            if (st_slot >= 0) {
                if (!s_st_fp) {
                    s_st_fp = fopen(s_st_path, "w");
                    if (s_st_fp) { printf("[StateAt] frame %d -> %s\n", s_st_frame, s_st_path); fflush(stdout); }
                }
                if (s_st_fp) {
                    fprintf(s_st_fp, "hit %d:%d frame %d pc=%08X lr=%08X downcount=%lld tb=%llu\n",
                            st_slot, s_st_hits[st_slot], g_runner_current_frame, pc_before, ctx->lr,
                            (long long)ctx->downcount, (unsigned long long)ctx->timebase);
                    for (int i = 0; i < 32; i++) fprintf(s_st_fp, "r%-2d=%08X%c", i, ctx->gpr[i], (i % 8 == 7) ? '\n' : ' ');
                    fprintf(s_st_fp, "cr=%08X xer=%08X ctr=%08X fpscr=%08X\n", ctx->cr, ctx->xer, ctx->ctr, ctx->fpscr);
                    for (int i = 0; i < 32; i++) {
                        unsigned long long b; memcpy(&b, &ctx->fpr[i], 8);
                        fprintf(s_st_fp, "f%-2d=%016llX%c", i, b, (i % 4 == 3) ? '\n' : ' ');
                    }
                    /* The 8 words at r3: for a function entry that takes a struct pointer this
                     * is the struct's first two fields, which is how the reticle's flags word
                     * (r3+4) is compared between the two states without a second instrument. */
                    if (ctx->gpr[3] >= 0x80000000u && ctx->gpr[3] < 0x94000000u) {
                        fprintf(s_st_fp, "arg3:");
                        for (int i = 0; i < 8; i++)
                            fprintf(s_st_fp, " [%02X]=%08X", i * 4, mem_read32(ctx, ctx->gpr[3] + (u32)(4 * i)));
                        fprintf(s_st_fp, "\n");
                    }
                    fflush(s_st_fp);
                    s_st_hits[st_slot]++;
                }
            }
        }
        if (s_bt_frame >= 0) {
            if (g_runner_current_frame == s_bt_frame) {
                if (!s_bt_fp) {
                    s_bt_fp = fopen(s_bt_path, "w");
                    if (s_bt_fp) { printf("[BlkTrace] frame %d -> %s\n", s_bt_frame, s_bt_path); fflush(stdout); }
                }
                if (s_bt_fp) fprintf(s_bt_fp, "%08X lr=%08X\n", pc_before, ctx->lr);
            } else if (s_bt_fp) {
                fclose(s_bt_fp);
                s_bt_fp = NULL;
            }
        }
        /* 5c.46 AP-CD §10 (Track A -> Track B handoff): WHICH CALLER ISSUES THE EFB COPIES.
         * The cave issues ~255 GXCopyTex calls per frame and the EFB-copy emulation is 13-14.5 ms
         * of the frame. Track A mapped all 30 guest GXCopyTex sites; the LR at the wrapper entries
         * names which of them fire. TLS_GXCOPY_LR=1 records the LR at each watched entry and prints
         * the histogram every 30 frames. One cached branch per block when off. */
        if (s_gxlr_on < 0) s_gxlr_on = getenv("TLS_GXCOPY_LR") ? 1 : 0;
        if (s_gxlr_on) host_gxcopy_note(ctx, pc_before);
        /* 5c.46 AP-DB: the indirect-class measurement. A `bctrl` returns to the chassis with its
         * STATIC continuation in lr and its DATA-DEPENDENT target in pc, so a change of lr into the
         * scanned table names (site, target) exactly. Two statements when the switch is off. */
        if (s_ind_on < 0) tls_ind_load();
        if (s_ind_on == 1) {
            const u32 lr_before = ctx->lr;
            if (!dolrecomp_call(ctx, ctx->pc)) return 0;
            if (ctx->lr != lr_before) {
                if (tls_ind_lookup(ctx->lr)) tls_indirect_note(ctx->lr, ctx->pc);
                else s_ind_changed_unlisted++;
            }
        } else if (!dolrecomp_call(ctx, ctx->pc)) return 0;
        /* 5c.46 AP-DR: WHICH DISPATCH LEFT THE SENTINEL IN lr. The chassis dispatching 8FFFFFFC as
         * a pc means the PREVIOUS dispatch ended with ctx->lr = the sentinel and a `blr` used it. The
         * row whose oracle invented it is the one that must be fixed, so the transition is named
         * here (lr before -> lr after) rather than inferred. */
        if (ctx->lr == TLS_ORACLE_LR && pc_lr_before != TLS_ORACLE_LR && s_leak_reports < 24) {
            s_leak_reports++;
            printf("[NativeLeak] frame=%d the dispatch of %08X LEFT the ORACLE SENTINEL in lr "
                   "(it was %08X); pc now %08X, sp=%08X\n",
                   g_runner_current_frame, pc_before, pc_lr_before, ctx->pc, ctx->gpr[1]);
            fflush(stdout);
        }
        if (ctx->exception) return 0;
        blocks++;
        /* 5c.46 AP-CJ: charge the dispatches a MIGRATED function would have consumed, so the
         * frame's block budget cuts at the same guest point (see the block comment above
         * tls_native_charge()). Inert and free when no row is charged: one load of a counter that
         * is zero, one perfectly predicted branch. It is deliberately INSIDE the loop rather than
         * added to the return value, so every caller - the 300 000-block head slice, the drain, the
         * DVD/IPC callback steps and the alarm steps - sees the same accounting. */
        if (g_native_charged_blocks > 0) {
            blocks += (u32)g_native_charged_blocks;
            g_native_charged_blocks = 0;
        } else if (g_native_charged_blocks < 0) {
            /* AP-CL: one block back for a dispatch that started a slice (its continuation is
             * dispatched separately, where the original ran it inside its own block). */
            const u32 give_back = (u32)(-g_native_charged_blocks);
            blocks = blocks > give_back ? blocks - give_back : 0u;
            g_native_charged_blocks = 0;
        }
        /* 5c.46 AP-BR §13 experiment 2 (performance session). Both hooks are inert unless
         * an env-gated watch is armed, but they are still two calls - and the first reads
         * __OSCurrentThread through mem_read32 - on EVERY block, i.e. ~321 000 times per
         * field frame. Building with -DTLS_PERF_NOWATCH compiles them out so the run
         * measures dispatch alone; the default build is unchanged. */
#ifndef TLS_PERF_NOWATCH
        host_watch_os_current_thread(ctx, pc_before);
        host_watch_addrs(ctx, pc_before);
#endif

        if ((blocks & 1023u) == 0u && s_slice_sample_count < 64) {
            s_slice_samples[s_slice_sample_count++] = ctx->pc;
        }
        if ((blocks & 31u) == 0u && s_pch_enabled_cached) {
            host_pc_hist_sample(ctx->pc);
        }
        /* 5c.46 AP-CF: native-port coverage (see coverage_dump). Cached so the getenv lives in one
         * place, and sampled every 8th block so the bisect does not dominate a coverage run. */
        static int s_cov_cached = -1;
        if (s_cov_cached < 0) s_cov_cached = coverage_enabled();
        if (s_cov_cached && (blocks & 7u) == 0u) coverage_sample(pc_before);
        if ((blocks & 7u) == 0u) {
            host_watch_task_vtables(ctx, pc_before);
        }

        // A dispatch that leaves PC where it was cannot make progress. Inside
        // the DOL image that is legitimate (the guest's own spin loops, e.g. the
        // boot handshake at 0x800065EC and the OS idle loop, do exactly this and
        // are expected to run until the block budget ends the slice). Outside the
        // DOL image there is no block to return to at all, so the interpreter
        // would re-enter the same dead dispatch forever at ~zero cost: that is
        // the wedge that reported a healthy 60 FPS over a black screen
        // (PC pinning at the 0xFFFFFFFC host-callback sentinel). End the slice
        // and say so instead of hiding it.
        if (ctx->pc == pc_before && !(ctx->pc >= 0x80003000u && ctx->pc < 0x80730000u)) {
            static u32 s_reported_pcs[8];
            static u32 s_reported_count = 0;
            u32 i = 0;
            while (i < s_reported_count && s_reported_pcs[i] != pc_before) i++;
            if (i == s_reported_count && s_reported_count < 8) {
                s_reported_pcs[s_reported_count++] = pc_before;
                printf("[Runner] Dead dispatch: PC 0x%08X is outside guest code and did not advance "
                       "(lr=0x%08X sp=0x%08X cur_thread=0x%08X run_bits=0x%08X) - ending slice\n",
                       pc_before, ctx->lr, ctx->gpr[1],
                       mem_read32(ctx, 0x800000E4), mem_read32(ctx, 0x8087FC60));
                fflush(stdout);
            }
            return (int)blocks;
        }

        if (*(uint32_t*)(ctx->ram + 0x007785E4) != 0x304F0880) {
            printf("[CORRUPT DETECTED IN BLOCK] PC=0x%08X LR=0x%08X block=%u val=0x%08X\n",
                   ctx->pc, ctx->lr, blocks, mem_read32(ctx, 0x807785E4));
            printf("[CORRUPT] Memory around 0x807785C0 - 0x80778600:\n");
            for (u32 a = 0x807785C0; a < 0x80778600; a += 16) {
                printf("  0x%08X: %08X %08X %08X %08X\n",
                       a, mem_read32(ctx, a), mem_read32(ctx, a+4),
                       mem_read32(ctx, a+8), mem_read32(ctx, a+12));
            }
            fflush(stdout);
            static const u32 s_vtable_orig[16] = {
                0x00000000, 0x00000000, 0x807320D0, 0x807785B8,
                0x807320E8, 0x00000000, 0x80778608, 0x00000000,
                0x80084E78, 0x80084F30, 0x80084F58, 0x80084F6C,
                0x80084F7C, 0x80084FA8, 0x807785D0, 0x00000000
            };
            for (int i = 0; i < 16; i++) {
                mem_write32(ctx, 0x807785C0 + i * 4, s_vtable_orig[i]);
            }
        }
    }
    return (int)blocks;
}

static void host_wakeup_thread_queue(CPUState* cpu, u32 queue_addr) {
    u32 head = mem_read32(cpu, queue_addr);
    if (!head || head < 0x80000000 || head >= 0x82000000) {
        if (head != 0) {
            mem_write32(cpu, queue_addr, 0);
            mem_write32(cpu, queue_addr + 4, 0);
        }
        return;
    }

    // Safely unlink all waiting threads from this queue and move to RunQueue directly in guest memory
    u32 cur = head;
    while (cur >= 0x80000000 && cur < 0x82000000) {
        {
            static int s_wp = -1;
            if (s_wp < 0) s_wp = getenv("TLS_WAKE_PROBE") ? 1 : 0;
            if (s_wp) {
                printf("[WAKE] q=0x%08X thr=0x%08X state=%u susp=%d prio=%u bits_before=0x%08X\n",
                       queue_addr, cur, (unsigned)mem_read16(cpu, cur + 0x2C8),
                       (int)mem_read32(cpu, cur + 0x2CC), mem_read32(cpu, cur + 0x2D0),
                       mem_read32(cpu, 0x8087FC60));
                fflush(stdout);
            }
        }
        u32 next = mem_read32(cpu, cur + 0x2E0); // cur->link.next
        if (!next) {
            mem_write32(cpu, queue_addr + 4, 0); // queue->tail = NULL
        } else {
            mem_write32(cpu, next + 0x2E4, 0);   // next->link.prev = NULL
        }
        mem_write32(cpu, queue_addr, next);       // queue->head = next

        mem_write16(cpu, cur + 0x2C8, 1);        // thread->state = OS_THREAD_STATE_READY (1)
        s32 suspend = (s32)mem_read32(cpu, cur + 0x2CC);
        if (suspend <= 0) {
            // SetRun(thread)
            u32 prio = mem_read32(cpu, cur + 0x2D0);
            if (prio < 32) {
                u32 rq = 0x807CB970 + prio * 8;  // RunQueue[prio]
                mem_write32(cpu, cur + 0x2DC, rq); // thread->queue = rq
                u32 tail = mem_read32(cpu, rq + 4);
                if (!tail) {
                    mem_write32(cpu, rq, cur);    // rq->head = cur
                } else {
                    mem_write32(cpu, tail + 0x2E0, cur); // tail->link.next = cur
                }
                mem_write32(cpu, cur + 0x2E4, tail); // cur->link.prev = tail
                mem_write32(cpu, cur + 0x2E0, 0);    // cur->link.next = NULL
                mem_write32(cpu, rq + 4, cur);       // rq->tail = cur

                u32 bits = mem_read32(cpu, 0x8087FC60); // RunQueueBits
                bits |= (1u << (31 - prio));
                mem_write32(cpu, 0x8087FC60, bits);
                mem_write32(cpu, 0x8087FC5C, 1);        // RunQueueHint = TRUE

                /* OSWakeupThread also raises the "reschedule needed" word at
                 * 0x8087F840 (its own code ORs into it at 0x805F5E0C). The OS idle
                 * loop at 0x805F50B0 is literally `while (*(0x8087F840) == 0) {}`,
                 * so a wake delivered by hand _without_ this word leaves the guest
                 * spinning in the idle loop forever - which is the state the run dies
                 * in. Set it exactly like the guest would. TLS_WAKE_NO_RESCHED=1
                 * restores the incomplete behaviour for A/B. */
                static int s_resched = -1;
                if (s_resched < 0) s_resched = getenv("TLS_WAKE_NO_RESCHED") ? 0 : 1;
                if (s_resched) {
                    u32 need = mem_read32(cpu, 0x8087F840);
                    mem_write32(cpu, 0x8087F840, need | 1u);
                }
            }
        }
        cur = next;
    }
}

/* A host callback runs guest code inside the interrupted thread's register set
 * with TLS_HOST_CALLBACK_SENTINEL in LR. If that guest code lets the scheduler
 * run (OSSleepThread / __OSReschedule), the guest saves the *current* context
 * into the interrupted thread's OSThread, so the sentinel can end up as that
 * thread's saved return address; when the thread is resumed it "returns" to
 * 0xFFFFFFFC. No run has been observed doing this (TLS_HOSTCALLBACK_PROBE would
 * say so), and the stray-sentinel report that used to fire once per run turned
 * out to be a *symptom* of stack corruption, not of this path (see §5c.9 of the
 * handover). The leak is silent and unrecoverable when it does happen, so repair
 * it against the host's own saved interrupted state instead of leaving it to the
 * generic invalid-address safeguard. Inert in practice. */
static void host_repair_sentinel_in_thread(CPUState* cpu, u32 thread, const CPUState* interrupted) {
    if (!thread || thread < 0x80000000u || thread >= 0x94000000u) return;
    u32 lr = mem_read32(cpu, thread + 0x84);        /* OSContext.lr   */
    if (lr != TLS_HOST_CALLBACK_SENTINEL && lr != 0xFFFFFFFFu && lr != 0xFFFFFFFDu) return;
    mem_write32(cpu, thread + 0x84, interrupted->lr);   /* OSContext.lr   */
    mem_write32(cpu, thread + 0x198, interrupted->pc);  /* OSContext.srr0 */
    static int s_reports = 0;
    if (s_reports++ < 4) {
        printf("[Runner] Repaired host sentinel leaked into thread 0x%08X context "
               "(lr 0x%08X -> 0x%08X) - the callback ran scheduler code\n",
               thread, lr, interrupted->lr);
        fflush(stdout);
    }
}

/* Run one guest function as a host-invoked "interrupt" and restore the CPU
 * registers afterwards. Memory effects persist, which is what a scheduler call
 * needs: OSWakeupThread moves a thread from a wait queue to a run queue by
 * writing guest memory. The hand-rolled queue surgery this replaces raced the
 * guest mid-__OSReschedule (observed at frame 829: __OSCurrentThread was 0 while
 * the thread was still on the queue) and left the boot thread unwakeable. */
static bool host_call_guest(CPUState* cpu, u32 fn, u32 arg) {
    if (!fn) return false;
    CPUState saved = *cpu;
    u32 thread_before = mem_read32(cpu, 0x800000E4);
    cpu->gpr[3] = arg;
    cpu->gpr[4] = cpu->gpr[1];   /* OSContext*: handlers take (interrupt type, context) */
    cpu->lr = TLS_HOST_CALLBACK_SENTINEL;
    cpu->pc = fn;
    cpu->downcount = 10000;
    g_host_callback_depth++;
    tls_run_blocks(cpu, 4000);
    g_host_callback_depth--;
    u32 ended_at = cpu->pc;
    /* Naming the callback and whether it rescheduled turns "the sentinel leaked
     * somewhere" into a producer. TLS_HOSTCALLBACK_PROBE=1. */
    static int s_probe = -1;
    if (s_probe < 0) s_probe = getenv("TLS_HOSTCALLBACK_PROBE") ? 1 : 0;
    if (s_probe) {
        printf("[Runner] host callback 0x%08X frame=%d ended_at=0x%08X thread 0x%08X -> 0x%08X\n",
               fn, g_runner_current_frame, ended_at, thread_before, mem_read32(cpu, 0x800000E4));
        fflush(stdout);
    }
    host_repair_sentinel_in_thread(cpu, thread_before, &saved);
    saved.timebase = cpu->timebase;
    *cpu = saved;
    cpu->exception = 0;
    cpu->program_exception = 0;
    return ended_at == TLS_HOST_CALLBACK_SENTINEL || ended_at == 0;
}

static void host_insert_alarm(CPUState* cpu, u32 alarm, u32 handler) {
    u64 period = ((u64)mem_read32(cpu, alarm + 0x18) << 32) | mem_read32(cpu, alarm + 0x1C);
    u64 fire = 0;
    if (period > 0) {
        u64 cur_time = tls_guest_system_time(cpu);
        u64 start = ((u64)mem_read32(cpu, alarm + 0x20) << 32) | mem_read32(cpu, alarm + 0x24);
        fire = start;
        if (start < cur_time) {
            fire += ((cur_time - start) / period) * period + period;
        }
    }
    mem_write32(cpu, alarm + 0x00, handler);
    mem_write32(cpu, alarm + 0x08, (u32)(fire >> 32));
    mem_write32(cpu, alarm + 0x0C, (u32)(fire & 0xFFFFFFFF));

    u32 next = mem_read32(cpu, 0x8087FBE0); // AlarmQueue.head
    while (next != 0) {
        u64 next_fire = ((u64)mem_read32(cpu, next + 0x08) << 32) | mem_read32(cpu, next + 0x0C);
        if (next_fire > fire) {
            u32 prev = mem_read32(cpu, next + 0x10);
            mem_write32(cpu, alarm + 0x10, prev); // alarm->prev = next->prev
            mem_write32(cpu, next + 0x10, alarm); // next->prev = alarm
            mem_write32(cpu, alarm + 0x14, next); // alarm->next = next
            if (prev != 0) {
                mem_write32(cpu, prev + 0x14, alarm); // prev->next = alarm
            } else {
                mem_write32(cpu, 0x8087FBE0, alarm); // AlarmQueue.head = alarm
            }
            return;
        }
        next = mem_read32(cpu, next + 0x14);
    }
    // Append to tail
    u32 tail = mem_read32(cpu, 0x8087FBE4); // AlarmQueue.tail
    mem_write32(cpu, alarm + 0x14, 0); // alarm->next = NULL
    mem_write32(cpu, 0x8087FBE4, alarm); // AlarmQueue.tail = alarm
    mem_write32(cpu, alarm + 0x10, tail); // alarm->prev = tail
    if (tail != 0) {
        mem_write32(cpu, tail + 0x14, alarm); // tail->next = alarm
    } else {
        mem_write32(cpu, 0x8087FBE0, alarm); // AlarmQueue.head = alarm
        mem_write32(cpu, 0x8087FBE4, alarm); // AlarmQueue.tail = alarm
    }
}

// The runner does not model the decrementer interrupt, so OSAlarm expiry is
// emulated here: every frame, alarms whose fire time has passed are serviced.
// Periodic alarms (period > 0) are re-enqueued for their next interval.
static void host_service_alarms(CPUState* cpu) {
    if (!tls_is_idle_address(cpu->pc)) {
        return;
    }
    for (int i = 0; i < 16; i++) {
        u32 head = mem_read32(cpu, 0x8087FBE0);
        if (head == 0) {
            return;
        }
        u64 fire = ((u64)mem_read32(cpu, head + 0x08) << 32) | mem_read32(cpu, head + 0x0C);
        if (fire > tls_guest_system_time(cpu)) {
            return;
        }
        u32 next = mem_read32(cpu, head + 0x14); // alarm->next
        mem_write32(cpu, 0x8087FBE0, next);
        if (next != 0) {
            mem_write32(cpu, next + 0x10, 0); // next->prev = NULL
        } else {
            mem_write32(cpu, 0x8087FBE4, 0);
        }
        u32 handler = mem_read32(cpu, head + 0x00);
        if (handler == 0) {
            continue; // cancelled alarm
        }
        mem_write32(cpu, head + 0x00, 0); // alarm->handler = NULL
        mem_write32(cpu, head + 0x14, 0); // alarm->next = NULL

        u64 period = ((u64)mem_read32(cpu, head + 0x18) << 32) | mem_read32(cpu, head + 0x1C);
        if (period > 0) {
            host_insert_alarm(cpu, head, handler);
        }

        CPUState saved_state = *cpu;
        u32 initial_cur_thread = mem_read32(cpu, 0x800000E4);

        cpu->gpr[3] = head;        // OSAlarm* alarm
        cpu->gpr[4] = cpu->gpr[1]; // OSContext*
        cpu->lr = TLS_HOST_CALLBACK_SENTINEL; // host sentinel; see replacements.h
        cpu->pc = handler;
        cpu->downcount = 10000;
        g_host_callback_depth++;
        tls_run_blocks(cpu, 1000);
        g_host_callback_depth--;

        // A handler that runs scheduler code with the sentinel still in LR can
        // push that sentinel into a thread context, which later surfaces as a
        // jump to 0xFFFFFFFC in the middle of frame execution. Report it and
        // repair it (see host_repair_sentinel_in_thread) rather than letting it
        // hide in the frame loop.
        u32 final_cur_thread = mem_read32(cpu, 0x800000E4);
        if (final_cur_thread != initial_cur_thread) {
            static u32 s_alarm_switch_reports = 0;
            if (s_alarm_switch_reports < 4) {
                s_alarm_switch_reports++;
                printf("[Runner] Alarm handler 0x%08X ran scheduler code "
                       "(cur_thread 0x%08X -> 0x%08X, pc=0x%08X)\n",
                       handler, initial_cur_thread, final_cur_thread, cpu->pc);
                fflush(stdout);
            }
        }
        host_repair_sentinel_in_thread(cpu, initial_cur_thread, &saved_state);

        // In RVL-SDK, OSAlarm callbacks are interrupt handlers that run on the interrupt stack.
        // Once the alarm callback finishes, the CPU state must ALWAYS be restored to the interrupted state.
        saved_state.timebase = cpu->timebase; // preserve timebase advancement
        *cpu = saved_state;
        cpu->exception = 0;
        cpu->program_exception = 0;
    }
}

static void host_simulate_vblank(CPUState* cpu, int frame_num) {
    (void)frame_num;
    /* 0x807C6F60 is not free real estate. The guest treats it as an OSThreadQueue
     * (OSSleepThread(0x807C6F60) from the drain loop at 0x80071CFC) *and* keeps its
     * own two halfword counters at 0x807C6FB8 / 0x807C6FBA, which is what that loop
     * tests. The previous unconditional "read index := write index" silently
     * rewrote the guest's own counter once per frame, and the force-wakeup moved
     * waiters to the run queue behind __OSReschedule's back. Both are guesses about
     * what this word means; TLS_NO_FRAMEQUEUE_HACK=1 removes them so the effect can
     * be measured instead of assumed. */
    static int s_hack = -1;
    if (s_hack < 0) {
        s_hack = getenv("TLS_NO_FRAMEQUEUE_HACK") ? 0 : 1;
        printf("[Runner] VBlank frame-queue hack: %s\n", s_hack ? "enabled (legacy)" : "DISABLED (TLS_NO_FRAMEQUEUE_HACK)");
        fflush(stdout);
    }
    if (s_hack) {
        // 1. Advance graphics frame queue read index to match write index
        u16 write_idx = mem_read16(cpu, 0x807C6FB8);
        mem_write16(cpu, 0x807C6FBA, write_idx);
    }

    /* VBlank-side trace. The boot thread's last action before the engine goes
     * quiet is OSSleepThread(0x807C6F60) from the GX-fifo drain loop, and the only
     * thing that ever wakes it is the host. Print what the host sees at each
     * vblank - fifo counters, queue head, run bits, current thread - so the frame
     * where the wakeup stops being delivered becomes visible. TLS_VBLANK_PROBE=<n>. */
    {
        static int s_vb_from = -2;
        if (s_vb_from == -2) {
            const char* e = getenv("TLS_VBLANK_PROBE");
            s_vb_from = e ? atoi(e) : -1;
        }
        if (s_vb_from >= 0 && g_runner_current_frame >= s_vb_from) {
            u32 head = mem_read32(cpu, 0x807C6F60);
            printf("[VBLANK] frame=%d W=%u R=%u qhead=0x%08X runbits=0x%08X cur=0x%08X headstate=%u pc=0x%08X lr=0x%08X\n",
                   g_runner_current_frame,
                   (unsigned)mem_read16(cpu, 0x807C6FB8),
                   (unsigned)mem_read16(cpu, 0x807C6FBA),
                   head, mem_read32(cpu, 0x8087FC60), mem_read32(cpu, 0x800000E4),
                   (head >= 0x80000000u && head < 0x94000000u) ? (unsigned)mem_read16(cpu, head + 0x2C8) : 0,
                   cpu->pc, cpu->lr);
            fflush(stdout);
        }
    }

    // 2. Signal VBlank retrace flags at r13 (pre-retrace at -26599, post-retrace at -26598)
    mem_write8(cpu, 0x808852A0 - 26599, 1);
    mem_write8(cpu, 0x808852A0 - 26598, 1);


    // 3. Advance simulated timebase (~1/60 sec at 60MHz bus clock = 1,000,000 ticks)
    cpu->timebase += 1000000;

    /* Deliver a real retrace interrupt. The engine parks in the OS idle loop
     * waiting for one; poking memory cannot wake a spinning idle context, and that
     * is exactly the state the run dies in (PC 0x805F50B0, RunQueueBits 0). The OS
     * registered its handler for interrupt 24 at boot (0x80602ED0, seen via
     * __OSSetInterruptHandler), so call it at the vblank boundary and let the guest
     * wake whatever it is supposed to wake. TLS_VIRETRACE=<hex handler> enables it
     * so the effect stays measurable rather than assumed. */
    {
        static int s_virq_init = -1;
        static u32 s_virq = 0;
        if (s_virq_init < 0) {
            s_virq_init = 1;
            const char* e = getenv("TLS_VIRETRACE");
            if (e) {
                s_virq = (u32)strtoul(e, NULL, 0);
                printf("[Runner] VI retrace handler: 0x%08X\n", s_virq);
                fflush(stdout);
            }
        }
        if (s_virq) {
            host_call_guest(cpu, s_virq, 24u);
        }
    }

    // 4. Wake whoever waits on the graphics frame queue. Two ways:
    /* Raise the OS "reschedule needed" word, which is what a VI retrace interrupt
     * leaves behind. 0x8087F840 is written by the guest's own OSWakeupThread
     * (0x805F5E0C) and the OS idle loop at 0x805F50B0 is `while (!*(0x8087F840)) {}`,
     * so the host must raise it once per retrace or the idle context never gets a
     * chance to reschedule - which is exactly how the engine ends up parked at
     * 0x805F50B0 with RunQueueBits 0. Unlike calling the VI handler directly (which
     * corrupts the guest because the interrupt-entry context is missing), this is
     * only the flag the handler would set; the guest schedules itself.
     * TLS_RETRACE_FLAG=0 disables it for A/B. */
    {
        static int s_flag_init = -1;
        static int s_flag = 1;
        if (s_flag_init < 0) {
            s_flag_init = 1;
            const char* e = getenv("TLS_RETRACE_FLAG");
            if (e) s_flag = atoi(e) != 0;
            printf("[Runner] Retrace reschedule flag: %s\n", s_flag ? "raised each vblank" : "off");
            fflush(stdout);
        }
        if (s_flag) {
            u32 need = mem_read32(cpu, 0x8087F840);
            mem_write32(cpu, 0x8087F840, need | 1u);
        }
    }

    //    legacy - hand-edit the guest thread queue (races __OSReschedule),
    //    guest  - call the guest's own OSWakeupThread so its accounting is used.
    if (s_hack) {
        static int s_wake_mode = -1;
        if (s_wake_mode < 0) {
            const char* e = getenv("TLS_FRAMEQUEUE_WAKE");
            s_wake_mode = (e && e[0] == 'g') ? 1 : 0;
            printf("[Runner] Frame-queue wake mode: %s\n", s_wake_mode ? "guest OSWakeupThread" : "legacy host surgery");
            fflush(stdout);
        }
        if (s_wake_mode == 1) {
            u32 head = mem_read32(cpu, 0x807C6F60);
            if (head >= 0x80000000u && head < 0x94000000u) {
                host_call_guest(cpu, 0x805F5D60u, 0x807C6F60u);
            }
        } else {
            host_wakeup_thread_queue(cpu, 0x807C6F60);
        }
    }
}

/* TLS_MEM_DUMP=0xADDR,LEN[,FRAME] dumps raw guest bytes (hex + ASCII): at the end of the
 * run, or - with FRAME - once, as soon as that guest frame has been executed.
 *
 * The frame form exists because this game REUSES its texture arena: measured, 0x91EEEDE0
 * held the ASCII text "r_ch"/"a#ra" at frame 1734 and different bytes at 1793, so an
 * end-of-run dump of such an address says nothing about what a texture held when it was
 * sampled (handover 5c.45 D). Frame the dump or it is not evidence. */
static void host_dump_mem_spec(CPUState* cpu) {
    const char* spec = getenv("TLS_MEM_DUMP");
    if (!spec) return;
    unsigned addr = 0, len = 0;
    if (sscanf(spec, "%x,%u", &addr, &len) != 2 || len == 0 || len > 4096) return;
    const u8* base = (const u8*)resolve_guest_pointer(cpu, addr);
    if (!base) { printf("[MemDump] 0x%08X: unmapped\n", addr); fflush(stdout); return; }
    printf("[MemDump] 0x%08X len=%u frame=%d\n", addr, len, g_runner_current_frame);
    for (unsigned off = 0; off < len; off += 32) {
        unsigned n = (len - off < 32) ? (len - off) : 32;
        char hex[3 * 32 + 1];
        char asc[33];
        unsigned h = 0;
        for (unsigned i = 0; i < n; i++) {
            h += (unsigned)sprintf(hex + h, "%02X", base[off + i]);
            unsigned char c = base[off + i];
            asc[i] = (c >= 32 && c < 127) ? (char)c : '.';
        }
        asc[n] = 0;
        printf("  +%04X %-64s %s\n", off, hex, asc);
    }
    fflush(stdout);
}

/* Optional third field of TLS_MEM_DUMP: the guest frame to dump at, or -1. */
static int host_mem_dump_frame(void) {
    const char* spec = getenv("TLS_MEM_DUMP");
    if (!spec) return -1;
    const char* comma = strchr(spec, ',');
    if (!comma) return -1;
    comma = strchr(comma + 1, ',');
    return comma ? atoi(comma + 1) : -1;
}

/* TLS_MEM_DUMP_BIN=0xADDR,LEN[,F1:F2:F3][;0xADDR2,LEN2[,F...]] - the same frame gating as
 * TLS_MEM_DUMP, but the bytes go to build/recomp/memdump_f<frame>_<addr>.bin instead of hex to
 * stdout, the window may be up to 64 KB, and up to four ranges can be taken in ONE run.
 * Comparing an arena region against decoded art is a byte-level job (a 64x64 CMPR sheet is
 * 2 KB of packed blocks); the hex form both truncates at 4 KB and turns the comparison into
 * hand-transcription. Multiple ranges matter because the page's textures are scattered
 * (0x921FEAE0 crest mask, 0x922731E0 illustration, 0x90D19B80 plate) and one run per address
 * was the expensive way to learn that. Default off. */
#define HOST_MEM_DUMP_BIN_MAX_RANGES 4
#define HOST_MEM_DUMP_BIN_MAX_FRAMES 8
typedef struct {
    unsigned addr, len;
    int wanted[HOST_MEM_DUMP_BIN_MAX_FRAMES], n;
    int done[HOST_MEM_DUMP_BIN_MAX_FRAMES];
} HostMemDumpBinRange;
static void host_dump_mem_bin(CPUState* cpu, int frame) {
    static int s_init = 0;
    static HostMemDumpBinRange r[HOST_MEM_DUMP_BIN_MAX_RANGES];
    static int s_ranges = 0;
    if (!s_init) {
        s_init = 1;
        const char* spec = getenv("TLS_MEM_DUMP_BIN");
        if (!spec) return;
        char buf[512];
        snprintf(buf, sizeof(buf), "%s", spec);
        /* Split on ';' by hand: strtok's global state would be destroyed by the nested
         * frame-list tokenising below (which silently dropped ranges 2..4 on the first
         * attempt - the log showed only range 1 armed). */
        char* seg = buf;
        while (seg && *seg && s_ranges < HOST_MEM_DUMP_BIN_MAX_RANGES) {
            char* semi = strchr(seg, ';');
            if (semi) *semi = 0;
            unsigned addr = 0, len = 0;
            char frames[128] = {0};
            if (sscanf(seg, "%x,%x,%127s", &addr, &len, frames) >= 2 && len && len <= 65536) {
                HostMemDumpBinRange* e = &r[s_ranges++];
                e->addr = addr;
                e->len = len;
                char* tok = strtok(frames, ":");
                while (tok && e->n < HOST_MEM_DUMP_BIN_MAX_FRAMES) {
                    e->wanted[e->n++] = atoi(tok);
                    tok = strtok(NULL, ":");
                }
                printf("[MemDumpBin] armed 0x%08X len=%u frames=", e->addr, e->len);
                for (int i = 0; i < e->n; i++) printf("%s%d", i ? ":" : "", e->wanted[i]);
                printf("\n");
            } else {
                printf("[MemDumpBin] bad range '%s'\n", seg);
            }
            seg = semi ? semi + 1 : NULL;
        }
        fflush(stdout);
    }
    for (int k = 0; k < s_ranges; k++) {
        HostMemDumpBinRange* e = &r[k];
        for (int i = 0; i < e->n; i++) {
            if (e->done[i] || frame < e->wanted[i]) continue;
            e->done[i] = 1;
            const u8* base = (const u8*)resolve_guest_pointer(cpu, e->addr);
            if (!base) { printf("[MemDumpBin] 0x%08X: unmapped\n", e->addr); fflush(stdout); continue; }
            char path[160];
            snprintf(path, sizeof(path), "build/recomp/memdump_f%d_%08X_%X.bin", frame, e->addr, e->len);
            FILE* f = fopen(path, "wb");
            if (!f) { printf("[MemDumpBin] cannot write %s\n", path); fflush(stdout); continue; }
            fwrite(base, 1, e->len, f);
            fclose(f);
            printf("[MemDumpBin] wrote %s (%u bytes, frame %d)\n", path, e->len, frame);
            fflush(stdout);
        }
    }
}

/* ================================================================================================
 * LONG-RUN INSTRUMENTATION (handover 5c.46 AP-BR).
 *
 * The 3 520-frame aurora PUBLISH run dies mid-run (last probe copy #1 689) with NOTHING in the log:
 * the last line is the probe-copy arm message, so the death happens inside that same aurora frame
 * (end_frame, or the readback pump that follows it). A silent death cannot be attributed by reading
 * code, and both candidate causes - a growing allocation and a device/thread falling over - predict
 * the same log. So this block answers the two questions a reader cannot:
 *
 *   1. SetUnhandledExceptionFilter prints the FATAL exception's code, faulting address, owning
 *      module and the guest/publish/readback counters at the moment of death. `0xC000001D`
 *      (STATUS_ILLEGAL_INSTRUCTION) is what this project already knows as "a static std::thread was
 *      destroyed while running" (see the exit-hang note in main()), so the module matters: inside
 *      the DLL means aurora's own teardown/thread machinery, inside the runner means the host.
 *      It prints and then lets the process die - it never suppresses or "fixes" the crash.
 *
 *   2. `TLS_MEMWATCH=1` starts a sampler thread that prints committed private bytes and the working
 *      set every 2 s together with the frame and publish counters. A leak anywhere - the readback's
 *      Dawn buffers, the copy-texture ring, aurora's pipeline caches - shows up here as a straight
 *      line, and the slope names the per-frame cost. Off by default so gate logs stay clean.
 *
 * Both are inert unless they fire: no allocation, no timing change, and one branch per frame for the
 * frame counter.
 * ============================================================================================== */
#ifdef _WIN32
static volatile long g_instr_frame = 0;

/* PROCESS_MEMORY_COUNTERS_EX without <psapi.h> (and therefore without a psapi link dependency):
 * layout-compatible, filled by K32GetProcessMemoryInfo in kernel32, resolved at runtime. */
typedef struct {
    DWORD cb;
    DWORD PageFaultCount;
    SIZE_T PeakWorkingSetSize;
    SIZE_T WorkingSetSize;
    SIZE_T QuotaPeakPagedPoolUsage;
    SIZE_T QuotaPagedPoolUsage;
    SIZE_T QuotaPeakNonPagedPoolUsage;
    SIZE_T QuotaNonPagedPoolUsage;
    SIZE_T PagefileUsage;
    SIZE_T PeakPagefileUsage;
    SIZE_T PrivateUsage;
} TlsMemCountersEx;

typedef BOOL(WINAPI* TlsGetProcessMemoryInfoFn)(HANDLE, TlsMemCountersEx*, DWORD);

static TlsGetProcessMemoryInfoFn tls_get_mem_info(void) {
    static TlsGetProcessMemoryInfoFn fn;
    static int tried;
    if (!tried) {
        tried = 1;
        HMODULE k32 = GetModuleHandleA("kernel32.dll");
        if (k32) fn = (TlsGetProcessMemoryInfoFn)(void*)GetProcAddress(k32, "K32GetProcessMemoryInfo");
    }
    return fn;
}

static void tls_print_mem_line(const char* tag) {
    TlsMemCountersEx mc;
    memset(&mc, 0, sizeof(mc));
    mc.cb = sizeof(mc);
    TlsGetProcessMemoryInfoFn fn = tls_get_mem_info();
    unsigned long frames = 0, fails = 0;
    unsigned long long calls = 0, rbfail = 0, pumps = 0, caps = 0, rej = 0, fifo = 0;
    tls_aurora_publish_stats(&frames, &fails);
    tls_aurora_live_probe_stats(&calls, &rbfail, &pumps, &caps, &rej, &fifo);
    if (fn && fn(GetCurrentProcess(), &mc, sizeof(mc))) {
        printf("[Mem %s] frame=%ld publish=%lu pubfail=%lu | rb: calls=%llu fail=%llu pumps=%llu caps=%llu rej=%llu fifo=%.2fMB"
               " | private=%.1f MB ws=%.1f MB pagefile=%.1f MB\n",
               tag, g_instr_frame, frames, fails, calls, rbfail, pumps, caps, rej,
               (double)fifo / (1024.0 * 1024.0),
               (double)mc.PrivateUsage / (1024.0 * 1024.0), (double)mc.WorkingSetSize / (1024.0 * 1024.0),
               (double)mc.PagefileUsage / (1024.0 * 1024.0));
    } else {
        printf("[Mem %s] frame=%ld publish=%lu pubfail=%lu | rb: calls=%llu fail=%llu pumps=%llu caps=%llu rej=%llu fifo=%.2fMB"
               " | (memory query unavailable)\n",
               tag, g_instr_frame, frames, fails, calls, rbfail, pumps, caps, rej,
               (double)fifo / (1024.0 * 1024.0));
    }
    fflush(stdout);
}

static DWORD WINAPI tls_memwatch_thread(LPVOID unused) {
    (void)unused;
    for (;;) {
        Sleep(2000);
        tls_print_mem_line("watch");
    }
}

static LONG WINAPI tls_crash_filter(EXCEPTION_POINTERS* ep) {
    const DWORD code = ep->ExceptionRecord->ExceptionCode;
    const void* addr = ep->ExceptionRecord->ExceptionAddress;
    char module[MAX_PATH] = { 0 };
    unsigned long long offset = 0;
    HMODULE mod = NULL;
    if (GetModuleHandleExA(GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS | GET_MODULE_HANDLE_EX_FLAG_UNCHANGED_REFCOUNT,
                           (LPCSTR)addr, &mod) && mod) {
        GetModuleFileNameA(mod, module, sizeof(module));
        offset = (unsigned long long)((const char*)addr - (const char*)mod);
    }
    printf("\n[Crash] FATAL exception 0x%08lX at %p (%s+0x%llX), thread %lu\n", (unsigned long)code, addr,
           module[0] ? module : "?", offset, (unsigned long)GetCurrentThreadId());
    if (code == EXCEPTION_ACCESS_VIOLATION && ep->ExceptionRecord->NumberParameters >= 2) {
        const ULONG_PTR what = ep->ExceptionRecord->ExceptionInformation[0];
        printf("[Crash]   access violation: %s of %p\n", what == 0 ? "read" : (what == 1 ? "write" : "execute"),
               (void*)ep->ExceptionRecord->ExceptionInformation[1]);
    }
    tls_print_mem_line("crash");
    printf("[Crash] last guest frame %ld, publishes and readback counters above\n", g_instr_frame);
    fflush(NULL);
    return EXCEPTION_CONTINUE_SEARCH; /* never swallow: the process dies exactly as it would have */
}
#endif

int main(int argc, char** argv) {
#ifdef _WIN32
    timeBeginPeriod(1);
    SetUnhandledExceptionFilter(tls_crash_filter);
    if (getenv("TLS_MEMWATCH")) {
        HANDLE th = CreateThread(NULL, 0, tls_memwatch_thread, NULL, 0, NULL);
        if (th) CloseHandle(th);
    }
#endif
    const char* dol_path = "orig/main.dol";
    u32 max_blocks = 300000;
    int max_frames = 10;
    bool frames_specified = false;
    bool enable_window = true;
    bool start_minimized = false;
    int win_width = 1280;
    int win_height = 720;
    int target_fps = 60; // Default 60 FPS (0 = uncapped)
    GfxBackendType backend_type = GFX_BACKEND_AUTO;
    bool vsync = true;
    bool enable_audio = true;
    const char* bgm_path = "orig/DATA/files/sound/stream/BGM_SYST001_TITLE.brstm";
    float audio_volume = 1.0f;

    for (int i = 1; i < argc; i++) {
        if (strcmp(argv[i], "--help") == 0 || strcmp(argv[i], "-h") == 0) {
            printf("Project The Maybe(Not) Last Story (TrueEnding) Native PC Runner\n");
            printf("Usage: %s [options]\n\n", argv[0]);
            printf("Options:\n");
            printf("  --dol <path>      Path to input DOL file (default: orig/main.dol)\n");
            printf("  --blocks <N>      Max blocks per slice (default: 300000)\n");
            printf("  --frames <N>      Simulated frames to run (0=unlimited, default: 0 in windowed, 10 in headless)\n");
            printf("  --window, -w      Enable interactive display window (default)\n");
            printf("  --minimized       Start the display window minimised, without taking focus\n");
            printf("  --headless        Run in headless console mode without display window\n");
            printf("  --width <pixels>  Display window width (default: 1280)\n");
            printf("  --height <pixels> Display window height (default: 720)\n");
            printf("  --fps <N>         Target frame rate cap (30, 60, 120, 0=uncapped, default: 60)\n");
            printf("  --gfx <backend>   Graphics backend: auto, d3d12, d3d11, gdi (default: auto)\n");
            printf("  --vsync <0|1>     Enable (1) or disable (0) vertical sync (default: 1)\n");
            printf("  --novsync         Disable vertical sync\n");
            printf("  --no-audio        Disable native audio playback\n");
            printf("  --bgm <path>      BRSTM music track to stream (default: title theme)\n");
            printf("  --vol <0.0-1.0>   Master audio volume (default: 1.0)\n");
            printf("  --help, -h        Show this help message\n\n");
            printf("Interactive Controls:\n");
            printf("  Alt + Enter       Toggle Fullscreen / Windowed\n");
            printf("  F12               Save Backbuffer Screenshot (build/recomp/d3d11_screenshot.ppm)\n");
            printf("  Space / Enter / Z / Left Click: A Button\n");
            printf("  Escape / Backspace / X / Right Click: B Button\n");
            printf("  WASD / Arrow Keys: Analog Stick / D-Pad\n");
            printf("  1 / Tab: + Button | 2: - Button | Shift: ZL | Ctrl: ZR\n");
            printf("  Escape / Close: Exit runner\n");
            return 0;
        } else if (strcmp(argv[i], "--dol") == 0 && i + 1 < argc) {
            dol_path = argv[++i];
        } else if (strcmp(argv[i], "--blocks") == 0 && i + 1 < argc) {
            max_blocks = (u32)atoi(argv[++i]);
        } else if ((strcmp(argv[i], "--frames") == 0 || strcmp(argv[i], "-f") == 0) && i + 1 < argc) {
            max_frames = atoi(argv[++i]);
            frames_specified = true;
        } else if (strcmp(argv[i], "--headless") == 0) {
            enable_window = false;
        } else if (strcmp(argv[i], "--window") == 0 || strcmp(argv[i], "-w") == 0) {
            enable_window = true;
        } else if (strcmp(argv[i], "--minimized") == 0) {
            start_minimized = true;
            enable_window = true;
        } else if (strcmp(argv[i], "--width") == 0 && i + 1 < argc) {
            win_width = atoi(argv[++i]);
        } else if (strcmp(argv[i], "--height") == 0 && i + 1 < argc) {
            win_height = atoi(argv[++i]);
        } else if (strcmp(argv[i], "--fps") == 0 && i + 1 < argc) {
            target_fps = atoi(argv[++i]);
        } else if (strcmp(argv[i], "--gfx") == 0 && i + 1 < argc) {
            i++;
            if (strcmp(argv[i], "d3d12") == 0) backend_type = GFX_BACKEND_D3D12;
            else if (strcmp(argv[i], "d3d11") == 0) backend_type = GFX_BACKEND_D3D11;
            else if (strcmp(argv[i], "gdi") == 0) backend_type = GFX_BACKEND_GDI;
        } else if (strcmp(argv[i], "--vsync") == 0 && i + 1 < argc) {
            vsync = atoi(argv[++i]) != 0;
        } else if (strcmp(argv[i], "--novsync") == 0) {
            vsync = false;
        } else if (strcmp(argv[i], "--no-audio") == 0) {
            enable_audio = false;
        } else if (strcmp(argv[i], "--bgm") == 0 && i + 1 < argc) {
            bgm_path = argv[++i];
        } else if (strcmp(argv[i], "--vol") == 0 && i + 1 < argc) {
            audio_volume = (float)atof(argv[++i]);
        } else if (strcmp(argv[i], "--stage") == 0 && i + 1 < argc) {
            extern char g_tls_stage_override[32];
            strncpy(g_tls_stage_override, argv[++i], 31);
            printf("[Runner] Stage override active: %s\n", g_tls_stage_override);
        } else if (strcmp(argv[i], "--title") == 0 || strcmp(argv[i], "-t") == 0) {
            g_auto_start_game = false;
            printf("[Runner] Title screen enabled.\n");
        } else if (strcmp(argv[i], "--game") == 0 || strcmp(argv[i], "--cave") == 0 || strcmp(argv[i], "-g") == 0) {
            g_auto_start_game = true;
            printf("[Runner] Direct campaign launch enabled (Chapter 1 Gurgan Cave).\n");
        } else {
            /* LOUD, because silence here has already cost a session its evidence: a harness that
             * passed `-ExtraArgs '--blocks 1000000'` handed the runner ONE argv element, so the
             * runner never matched `--blocks`, kept its 300 000 default, and the run was recorded as
             * "a 1M-block run that stalls at 300 000". The flag itself always worked (verified:
             * `--blocks 999999` prints `limit: 999999 blocks/slice`); what failed was that nothing
             * said the argument had been ignored. An unknown option is now named, and a known option
             * whose value is missing is named too - both are still non-fatal, so no existing
             * command line changes behaviour. */
            printf("[Runner] warning: unrecognised argument \"%s\" ignored "
                   "(one argv element per option: --blocks 1000000, not \"--blocks 1000000\")\n",
                   argv[i]);
            fflush(stdout);
        }
    }

    g_interactive_mode = enable_window && !frames_specified;

    if (g_interactive_mode) {
        max_frames = 0; // Continuous interactive execution
    }

    if (enable_window) {
        if (!frames_specified) {
            FILE* log_fp = freopen("interactive_debug.log", "a", stdout);
            if (log_fp) {
                setvbuf(stdout, NULL, _IOLBF, 8192);
                printf("\n--- New Interactive Session Started ---\n");
                printf("[Runner] Persistent interactive logging initialized: interactive_debug.log\n");
                fflush(stdout);
            }
        }
    }

#ifdef _WIN32
    CreateDirectoryA("SaveData", NULL);
    CreateDirectoryA("savedata", NULL);
#endif

    /* Do NOT fabricate a zero-filled save file here. `ios_open_savedata()` in
     * replacements.c creates the file only when the guest asks to create one and
     * answers "no such file" otherwise, precisely because the save-data check tells
     * "no save data yet" from "the data is corrupt" by what the NAND layer returns.
     * Pre-creating a zeroed save file (which this used to do, at the wrong size
     * 1 348 992 - a number the fabricated NANDGetStatus stub had invented) meant
     * every first boot took the corrupt path: the title screen shows
     *   "The save data cannot be used because the data is corrupted. Recreate save data?"
     * over the MENU and never offers NEW GAME - measured at present 1448 on the
     * 600/900/1200-A input plan, where the reference shows the MENU plate
     * (handover 5c.23). TLS_SAVE_PRECREATE=1 restores the old behaviour for A/B.
     *
     * The size is not a guess any more: the title's own save check (fn_800A472C ->
     * NANDGetLength -> ISFS get-file-stats) compares the file length against
     * fn_803B854C's answer, which is the constant 0x00159580 = 1 414 528 bytes when
     * no save image is loaded (handover 5c.24). */
    {
        static int s_precreate = -1;
        if (s_precreate < 0) s_precreate = getenv("TLS_SAVE_PRECREATE") ? 1 : 0;
        FILE* sf = fopen("savedata/savedata.dat", "rb");
        long sf_size = 0;
        if (sf) {
            fseek(sf, 0, SEEK_END);
            sf_size = ftell(sf);
            fclose(sf);
        }
        if (s_precreate && sf_size != 0x159580) {
            sf = fopen("savedata/savedata.dat", "wb");
            if (sf) {
                static const uint8_t zero_block[4096] = {0};
                for (uint32_t i = 0; i < 0x159580 / 4096; i++) {
                    fwrite(zero_block, 1, 4096, sf);
                }
                if (0x159580 % 4096 > 0) {
                    fwrite(zero_block, 1, 0x159580 % 4096, sf);
                }
                fclose(sf);
                printf("[Runner] Initialized empty savedata/savedata.dat (%u bytes)\n", 0x159580);
            }
        } else if (!s_precreate) {
            printf("[Runner] save data: %s (%ld bytes), not fabricating one\n",
                   sf_size ? "present" : "absent", sf_size);
        }
    }

    printf("=================================================================\n");
    printf("  Project The Maybe(Not) Last Story (TrueEnding) Native PC Runner\n");
    printf("  Recompiled Architecture: PowerPC 750CL (Gekko) -> x86_64\n");
    printf("  Controls: Enter/Space/Z/LeftClick: A | Esc/Backspace/X: B\n");
    printf("            WASD/Arrow Keys: Movement | 1/Tab: + | 2: - | V: Button 2\n");
    printf("            F12: Screenshot\n");
    printf("=================================================================\n\n");

    CPUState cpu;
    if (!cpu_init(&cpu)) {
        fprintf(stderr, "Fatal: failed to initialize CPUState\n");
        return 1;
    }

    if (!cpu_alloc_mem2(&cpu, WII_MEM2_SIZE)) {
        fprintf(stderr, "Fatal: failed to allocate 64MB MEM2\n");
        cpu_free(&cpu);
        return 1;
    }

    printf("[Runner] Initialized CPUState (MEM1: %u MB, MEM2: %u MB)\n",
           cpu.ram_size / (1024 * 1024), cpu.mem2_size / (1024 * 1024));

    if (!load_dol_into_cpu(&cpu, dol_path)) {
        fprintf(stderr, "Fatal: failed to load DOL binary\n");
        cpu_free(&cpu);
        return 1;
    }

    init_wii_low_memory(&cpu);

    // Initialize initial PowerPC state
    cpu.instruction_fallback = handle_instruction_fallback;
    cpu.external_read = mmio_external_read;
    cpu.external_write = mmio_external_write;
    cpu.gpr[1] = 0x80700000; // Initial stack pointer
    cpu.msr = 0x00002000;    // FP enabled

    // Initialize GX hardware graphics pipeline decoder
    host_set_active_cpu(&cpu);
    gx_pipeline_init();
    gx_pipeline_set_pointer_resolver(host_resolve_gx_guest_addr);
    /* 5c.47 AP-AX: aurora dereferences guest addresses directly, so the same planes the resolver
     * translates are registered for one absolute mapping (TLS_AURORA only). */
    tls_aurora_set_guest_ram(cpu.ram, (uint32_t)cpu.ram_size, cpu.mem2, (uint32_t)cpu.mem2_size);
    tls_debug_init();

#ifdef _WIN32
    if (enable_window) {
        init_display_window(win_width, win_height, backend_type, vsync, target_fps, start_minimized);
    }
#endif

    if (enable_audio) {
        if (audio_player_init(48000, 2)) {
            audio_player_set_volume(audio_volume);
            if (bgm_path && strlen(bgm_path) > 0) {
                audio_player_play_brstm(bgm_path, true);
            }
        }
    }

    printf("[Runner] Starting execution from entry point 0x%08X (limit: %u blocks/slice, frames: %d, target FPS: %d%s)...\n",
           cpu.pc, max_blocks, max_frames, target_fps, target_fps <= 0 ? " [uncapped]" : "");

    int result = 0;
    int frame = 0;
    for (; max_frames == 0 || frame < max_frames; frame++) {
#ifdef _WIN32
        g_instr_frame = frame;
#endif
        gx_pipeline_begin_frame();
#ifdef _WIN32
        LARGE_INTEGER qpc_freq, t_start, t_end;
        /* Unconditional since the 5c.46 AP-BR §13 performance session: the headless path
         * used to skip the clock, so a `--headless` A/B could report block counts but no
         * milliseconds at all (and frame 0's line printed uninitialised garbage). The two
         * calls are nanoseconds and the windowed path took them before, so nothing that
         * was measured changes - headless simply becomes measurable too. */
        QueryPerformanceFrequency(&qpc_freq);
        QueryPerformanceCounter(&t_start);
#endif
        /* 5c.46 AP-CD §4 follow-up: WHERE THE CPU WINDOW GOES. TLS_FRAME_SPLIT=1 accumulates three
         * terms and prints them with every 30th frame: the main block slice, the whole four-step
         * callback/alarm loop, and the host_service_alarms() calls inside it. The last one is the
         * suspect AP-CD §4 names: it runs up to 16 guest alarm handlers per frame, each with its
         * own tls_run_blocks(cpu, 1000) that never adds to frame_blocks - so a frame can report
         * 16 143 blocks and 109 ms of CPU, which is exactly what the anomaly looks like. Inert
         * unless the env var is set (~3 QPC pairs per frame is noise at 100 ms/frame). */
        static int s_fs_on = -1;
        static double s_fs_blocks = 0.0, s_fs_steps = 0.0, s_fs_alarms = 0.0;
        static double s_fs_drain = 0.0, s_fs_input = 0.0, s_fs_cpu = 0.0;
        if (s_fs_on < 0) s_fs_on = getenv("TLS_FRAME_SPLIT") ? 1 : 0;
        LARGE_INTEGER s_fs_a, s_fs_b, s_fs_c, s_fs_d;
        /* TLS_FORCE_FIELD_STATE=<state>[:<fromframe>]: write <state> into the Chapter-1 field
         * task's state word (+0x5538) every frame from <fromframe>. DIAGNOSTIC ONLY - it
         * fabricates guest state, so it must never be on for a measurement run. It exists to
         * answer one question cheaply (5c.46 AP-AG): is this task object's state machine the
         * thing holding the game back? The state word is measured to be written exactly once
         * (zeroed at the Game hand-over) and never again, and state 0's handler contains no
         * store to it, so if forcing a later state animates the game the missing piece is the
         * 0 -> N trigger; if it changes nothing, the object is not the live field task and the
         * whole attribution (dossier 5c.26) needs revisiting. */
        {
            static int s_ffs_state = -2, s_ffs_from = 0;
            extern u32 g_field_task_obj;
            if (s_ffs_state == -2) {
                s_ffs_state = 0;
                const char* e = getenv("TLS_FORCE_FIELD_STATE");
                if (e) {
                    int st = -1, from = 0;
                    if (sscanf(e, "%d:%d", &st, &from) >= 1 && st > 0) {
                        s_ffs_state = st;
                        s_ffs_from = from;
                        printf("[ForceFieldState] will write state %d to the field task from frame %d\n",
                               st, from);
                        fflush(stdout);
                    }
                }
            }
            if (s_ffs_state > 0 && g_field_task_obj && frame == s_ffs_from) {
                u32 a = g_field_task_obj + 0x5538;
                mem_write32(&cpu, a, (u32)s_ffs_state);
                printf("[ForceFieldState] frame %d: task 0x%08X state -> %d (single nudge)\n",
                       frame, g_field_task_obj, s_ffs_state);
                fflush(stdout);
            }
        }

        // 1. Advance VBlank and timebase at start of frame, then service expired alarms
        g_runner_current_frame = frame;
        /* 5c.46 AP-DM ROUND 9: PER-FRAME GUEST-MEMORY FINGERPRINT, `TLS_MEM_HASH=<from>,<to>`.
         *
         * The FIFO hash found the first frame whose guest OUTPUT differs (2 022) but a state
         * difference can exist for frames before it without changing any command. This hashes
         * MEM1 once per frame, so two runs of two states differ at the FIRST frame whose guest
         * memory differs at all - the frame whose block trace then names the branch. It is the
         * complement of the journal, which only compares the bytes a native row wrote. */
        {
            static int mh_from = -2, mh_to = -2;
            if (mh_from == -2) {
                mh_from = mh_to = -1;
                const char* e = getenv("TLS_MEM_HASH");
                if (e) sscanf(e, "%d,%d", &mh_from, &mh_to);
            }
            if (mh_from >= 0 && frame >= mh_from && frame <= mh_to && cpu.ram) {
                unsigned long long h = 1469598103934665603ull;
                const u8* p = (const u8*)cpu.ram;
                size_t n = (size_t)cpu.ram_size, i = 0;
                for (; i + 8 <= n; i += 8) {
                    u64 w;
                    memcpy(&w, p + i, 8);
                    h ^= w;
                    h *= 1099511628211ull;
                    h ^= h >> 29;
                }
                for (; i < n; i++) { h ^= p[i]; h *= 1099511628211ull; }
                printf("[MemHash] frame %d mem1=%016llX\n", frame, h);
                fflush(stdout);
            }
            /* 5c.46 AP-DM ROUND 9, second half: `TLS_REG_HASH=<from>,<to>` hashes the register
             * file at the same point, because the two states' MEMORY is bit-identical at every
             * frame boundary through 2 022 while a register that only the flags computation reads
             * (`r26`) differs inside the frame. A register file that differs at a frame boundary
             * is the datum that dates the divergence; the same frame's block trace then names the
             * pc that computed it. r0 is INCLUDED here on purpose (the row check excludes it). */
            {
                static int rh_from = -2, rh_to = -2;
                if (rh_from == -2) {
                    rh_from = rh_to = -1;
                    const char* e = getenv("TLS_REG_HASH");
                    if (e) sscanf(e, "%d,%d", &rh_from, &rh_to);
                }
                if (rh_from >= 0 && frame >= rh_from && frame <= rh_to) {
                    unsigned long long h = 1469598103934665603ull;
                    for (int i = 0; i < 32; i++) { h ^= cpu.gpr[i]; h *= 1099511628211ull; h ^= h >> 29; }
                    h ^= cpu.cr;      h *= 1099511628211ull; h ^= h >> 29;
                    h ^= cpu.xer;     h *= 1099511628211ull; h ^= h >> 29;
                    h ^= cpu.ctr;     h *= 1099511628211ull; h ^= h >> 29;
                    h ^= cpu.lr;      h *= 1099511628211ull; h ^= h >> 29;
                    h ^= cpu.fpscr;   h *= 1099511628211ull; h ^= h >> 29;
                    h ^= cpu.pc;      h *= 1099511628211ull; h ^= h >> 29;
                    h ^= (unsigned long long)cpu.downcount; h *= 1099511628211ull; h ^= h >> 29;
                    for (int i = 0; i < 32; i++) {
                        unsigned long long b;
                        memcpy(&b, &cpu.fpr[i], 8);
                        h ^= b; h *= 1099511628211ull; h ^= h >> 29;
                        memcpy(&b, &cpu.ps1[i], 8);
                        h ^= b; h *= 1099511628211ull; h ^= h >> 29;
                    }
                    printf("[RegHash] frame %d regs=%016llX\n", frame, h);
                    fflush(stdout);
                }
            }
        }
        /* TLS_GX_CAPTURE: open the frame's FIFO window NOW, i.e. before any guest step can
         * write to the write-gather pipe. Closed from gx_pipeline_end_frame() (present). */
        tls_gxcap_frame_begin((uint32_t)frame);
        host_simulate_vblank(&cpu, frame);
        host_service_alarms(&cpu);
        LARGE_INTEGER t1, t2, t4;
        QueryPerformanceCounter(&t1);

        /* Frame-gated dump: once, at the requested frame, while the guest state that
         * wrote those bytes is still current. */
        {
            static int s_dump_at = -2, s_done = 0;
            if (s_dump_at == -2) s_dump_at = host_mem_dump_frame();
            if (!s_done && s_dump_at >= 0 && frame >= s_dump_at) {
                s_done = 1;
                host_dump_mem_spec(&cpu);
            }
        }
        /* TLS_MEM_DUMP_BIN: the binary/wider-window form of the same dump, armed per frame. */
        host_dump_mem_bin(&cpu, frame);

        /* TLS_GX_CAPTURE RAM plane. The replay dereferences the guest's own addresses (texture
         * objects, vertex arrays, display lists), so it needs MEM1 and MEM2 at their guest
         * addresses. Taken at the START OF THE FRAME AFTER the last recorded one - that is the
         * RAM as it stood when the recorded frame's draws ran, including every array element
         * the guest filled during that frame (a dump at its start would miss them). */
        if (tls_gxcap_ram_wanted((uint32_t)frame)) {
            tls_gxcap_ram(0x80000000u, cpu.ram, cpu.ram_size);
            if (cpu.mem2 && cpu.mem2_size) tls_gxcap_ram(0x90000000u, cpu.mem2, cpu.mem2_size);
            tls_gxcap_ram_done((uint32_t)frame);
        }

        /* TLS_STORE_WATCH=lo,hi: record instruction-granularity stores into that range and
         * print them at end of frame (handover 5c.45 H). */
        {
            extern int tls_store_watch_on;
            static int s_armed = -1;
            if (s_armed < 0) {
                s_armed = 0;
                const char* spec = getenv("TLS_STORE_WATCH");
                if (spec) {
                    unsigned lo = 0, hi = 0;
                    if (sscanf(spec, "%x,%x", &lo, &hi) == 2 && hi > lo) {
                        tls_store_watch_init(lo, hi);
                        s_armed = 1;
                        printf("[StoreWatch] armed 0x%08X..0x%08X\n", lo, hi);
                        fflush(stdout);
                    }
                }
            }
            (void)s_armed;
        }

        /* TLS_STORE_WATCH_FRAME=<n>: clear the store-watch ring here, so it captures the
         * writers at the frame that matters instead of the earliest ones in the run. */
        {
            static int sf = -2;
            extern int tls_store_ring_n;
            if (sf == -2) {
                const char* e = getenv("TLS_STORE_WATCH_FRAME");
                sf = e ? atoi(e) : -1;
            }
            if (sf >= 0 && frame == sf) tls_store_ring_n = 0;
        }

        /* TLS_READ_WATCH=lo,hi: the read-side twin of the store watch, armed once here and
         * printed at end of frame. Its purpose is 5c.47 P2's last open leg: the host-side
         * audit is done (the five staging addresses appear only in comments), but a GUEST
         * routine that reads an EFB-copy destination as raw memory is a migration blocker
         * under aurora, whose copies live as GPU-side shadow textures and never touch
         * guest RAM. TLS_READ_WATCH=90000000,90700000 covers the whole staging arena. */
        {
            extern int tls_read_watch_on;
            static int s_armed_read = -1;
            if (s_armed_read < 0) {
                s_armed_read = 0;
                const char* spec = getenv("TLS_READ_WATCH");
                if (spec) {
                    unsigned lo = 0, hi = 0;
                    if (sscanf(spec, "%x,%x", &lo, &hi) == 2 && hi > lo) {
                        tls_read_watch_init(lo, hi);
                        s_armed_read = 1;
                        printf("[ReadWatch] armed 0x%08X..0x%08X\n", lo, hi);
                        fflush(stdout);
                    }
                }
            }
            (void)s_armed_read;
        }

        /* TLS_READ_WATCH_FRAME=<n>: clear the read-watch ring at that guest frame, so it
         * captures the readers of the window that matters instead of the boot-time ones.
         * (The store watch needed the same lever for the same reason - 5c.45 L/M.) */
        {
            static int rf = -2;
            extern u32 tls_read_ring_n;
            if (rf == -2) {
                const char* e = getenv("TLS_READ_WATCH_FRAME");
                rf = e ? atoi(e) : -1;
            }
            if (rf >= 0 && frame == rf) tls_read_ring_n = 0;
        }

        // 2. Poll host input and update controller structures
        QueryPerformanceCounter(&s_fs_a);
        tls_input_new_frame();
        tls_service_controller_input(&cpu);
        QueryPerformanceCounter(&s_fs_b);
        if (s_fs_on) s_fs_input += (double)(s_fs_b.QuadPart - s_fs_a.QuadPart) * 1000.0 / (double)qpc_freq.QuadPart;

        // 3. Run CPU blocks for the active thread(s)
        int frame_blocks = 0;
        int ran = 0;
        if (!tls_is_system_idle(&cpu)) {
            cpu.downcount = 50000;
            QueryPerformanceCounter(&s_fs_a);
            ran = tls_run_blocks(&cpu, max_blocks);
            QueryPerformanceCounter(&s_fs_b);
            if (s_fs_on) s_fs_blocks += (double)(s_fs_b.QuadPart - s_fs_a.QuadPart) * 1000.0 / (double)qpc_freq.QuadPart;
            frame_blocks += ran;
            result = ran;
            if (cpu.exception != 0) {
                char sym[80];
                tls_sym_format(cpu.pc, sym, sizeof(sym));
                printf("\n[Runner] CPU Exception 0x%08X at PC 0x%08X (%s)\n", cpu.exception, cpu.pc, sym);
                break;
            }
        }
        // 4. If thread is still doing work, run it until idle
        int drain_iters = 0;
        QueryPerformanceCounter(&s_fs_a);
        while (!tls_is_system_idle(&cpu) && drain_iters < 1) {
            cpu.downcount = 10000;
            ran = tls_run_blocks(&cpu, 5000);
            frame_blocks += ran;
            if (cpu.exception != 0) break;
            drain_iters++;
        }
        QueryPerformanceCounter(&s_fs_b);
        if (s_fs_on) s_fs_drain += (double)(s_fs_b.QuadPart - s_fs_a.QuadPart) * 1000.0 / (double)qpc_freq.QuadPart;

        // 5. Drain any deferred DVD/IPC completion callbacks and sub-frame alarms
        QueryPerformanceCounter(&s_fs_c);
        for (int step = 0; step < 4; step++) {
            bool cb_work = false;
            while (tls_dvd_service_callback(&cpu) || tls_ipc_service_callback(&cpu)) {
                cpu.downcount = 10000;
                ran = tls_run_blocks(&cpu, 4000);
                frame_blocks += ran;
                cb_work = true;
                if (cpu.exception != 0) break;
            }
            if (cpu.exception != 0) break;

            cpu.timebase += 62500;
            QueryPerformanceCounter(&s_fs_a);
            host_service_alarms(&cpu);
            QueryPerformanceCounter(&s_fs_b);
            if (s_fs_on) s_fs_alarms += (double)(s_fs_b.QuadPart - s_fs_a.QuadPart) * 1000.0 / (double)qpc_freq.QuadPart;
            bool pc_busy = !tls_is_system_idle(&cpu);
            if (pc_busy || cb_work) {
                cpu.downcount = 10000;
                ran = tls_run_blocks(&cpu, 4000);
                frame_blocks += ran;
            } else {
                break; // Idle and no callbacks pending - frame execution complete!
            }
        }
        QueryPerformanceCounter(&s_fs_d);
        if (s_fs_on) s_fs_steps += (double)(s_fs_d.QuadPart - s_fs_c.QuadPart) * 1000.0 / (double)qpc_freq.QuadPart;
        QueryPerformanceCounter(&t2);
        if (s_fs_on) s_fs_cpu += (double)(t2.QuadPart - t1.QuadPart) * 1000.0 / (double)qpc_freq.QuadPart;

        if (host_pc_hist_enabled() && frame_blocks >= 300000) {
            static int s_hist_reports = 0;
            static int s_hist_from = -1;
            if (s_hist_from < 0) {
                const char* f = getenv("TLS_PC_HIST_FROM");
                s_hist_from = f ? atoi(f) : 0;
            }
            if (frame >= s_hist_from && s_hist_reports < 3) {
                s_hist_reports++;
                host_pc_hist_report(frame, (u32)frame_blocks);
            }
        }
        host_pc_hist_reset();

        if (enable_audio) {
            audio_player_update();
        }

        uint32_t dbg_vtx = 0;
        gx_pipeline_get_vertices(&dbg_vtx);
        uint32_t dbg_batches = 0;
        gx_pipeline_get_draw_batches(&dbg_batches);

        // A frame that consumes its whole block budget is normal during boot
        // (decompression, DVD streaming): the blocks do real work and cost
        // 5-40 ms. What is never normal is burning the whole budget in ~1 ms -
        // hundreds of millions of blocks per second can only mean the dispatcher
        // is cycling through addresses that execute no guest logic. That is the
        // wedge that reported a healthy 60 FPS over a black screen, so name the
        // addresses responsible instead of presenting it as a frame rate.
        if (enable_window && qpc_freq.QuadPart > 0 && frame_blocks >= 150000) {
            double cpu_ms = (double)(t2.QuadPart - t1.QuadPart) * 1000.0 / (double)qpc_freq.QuadPart;
            if (cpu_ms > 0.0001 && (double)frame_blocks / cpu_ms > 120000.0) {
                host_report_runaway_slice(frame, frame_blocks, "blocks far too cheap to be guest code");
            }
        }

        tls_debug_frame(&cpu, frame, dbg_vtx, dbg_batches);

#ifdef _WIN32
        if (enable_window) {
            extern uint32_t g_last_vi_framebuffer;
            u32 active_fb = g_last_vi_framebuffer;
            if (!active_fb || !resolve_guest_pointer(&cpu, active_fb)) {
                active_fb = 0x900997E0; // Safe default VI framebuffer
            }
            const u8* fb_bytes = (const u8*)resolve_guest_pointer(&cpu, active_fb);
            if (!update_display_window(fb_bytes)) {
                printf("[Runner] Window closed by user at frame %d.\n", frame);
                break;
            }
        }
        QueryPerformanceCounter(&t4);

        if (enable_window && target_fps > 0) {
            // High-precision frame pacing locked to target_fps
            QueryPerformanceCounter(&t_end);
            double elapsed_ms = (double)(t_end.QuadPart - t_start.QuadPart) * 1000.0 / (double)qpc_freq.QuadPart;
            double frame_budget_ms = 1000.0 / (double)target_fps;
            if (elapsed_ms < frame_budget_ms) {
                DWORD sleep_ms = (DWORD)(frame_budget_ms - elapsed_ms);
                if (sleep_ms > 1) Sleep(sleep_ms - 1);
                do {
                    QueryPerformanceCounter(&t_end);
                    elapsed_ms = (double)(t_end.QuadPart - t_start.QuadPart) * 1000.0 / (double)qpc_freq.QuadPart;
                } while (elapsed_ms < frame_budget_ms);
            }
        } else {
            QueryPerformanceCounter(&t_end);
        }

        /* 5c.46 AP-DR: PER-FRAME BLOCK AND CHARGE TOTAL, `TLS_NATIVE_FRAMECHG=1`.
         *
         * The gate's `(N blks)` line prints every 30th frame, which is too coarse to FIND the frame
         * where a candidate row's accounting first differs from the accepted state's. This prints
         * every frame: the frame's own block count and the run's cumulative native charge. Two runs
         * of two states differ at the FIRST frame whose pair is not identical, and that frame's block
         * trace then names the dispatch that cost the extra block. Inert when off. */
        if (s_framechg_on < 0) s_framechg_on = getenv("TLS_NATIVE_FRAMECHG") ? 1 : 0;
        if (s_framechg_on)
            printf("[NativeFrameChg] %d %d %lld\n", frame, frame_blocks,
                   (long long)s_native_charge_total);

        if (frame % 30 == 0 && qpc_freq.QuadPart > 0) {
            double ms_vb  = (double)(t1.QuadPart - t_start.QuadPart) * 1000.0 / (double)qpc_freq.QuadPart;
            double ms_cpu = (double)(t2.QuadPart - t1.QuadPart) * 1000.0 / (double)qpc_freq.QuadPart;
            double ms_gfx = (double)(t4.QuadPart - t2.QuadPart) * 1000.0 / (double)qpc_freq.QuadPart;
            double ms_tot = (double)(t_end.QuadPart - t_start.QuadPart) * 1000.0 / (double)qpc_freq.QuadPart;
            printf("[Runner] Frame %d (%d blks) | VBlank: %.2fms, CPU: %.2fms, Gfx/Present: %.2fms | Total: %.2fms (%.1f FPS)\n",
                   frame, frame_blocks, ms_vb, ms_cpu, ms_gfx, ms_tot, ms_tot > 0.0 ? 1000.0 / ms_tot : 0.0);
            fflush(stdout);
            /* 5c.46 AP-CD §10: who is issuing the EFB copies (see host_gxcopy_note). */
            if (s_gxlr_on) {
                printf("[GxCopyLR] frame %d: %u site(s) this window\n", frame, s_gxlr_n);
                for (u32 gi = 0; gi < s_gxlr_n; gi++) {
                    printf("            %s lr=0x%08X  %u\n",
                           s_gxlr_which[gi] ? "wrapper" : "GXCopyTex", s_gxlr_site[gi], s_gxlr_cnt[gi]);
                    s_gxlr_cnt[gi] = 0;
                }
                fflush(stdout);
            }
            /* 5c.46 AP-CD §4 follow-up: per-frame averages over this 30-frame window. "other" is the
             * rest of the CPU window - input, the drain loop, the getters and tls_debug_frame. */
            if (s_fs_on) {
                const double avg_cpu = s_fs_cpu / 30.0;
                extern double g_efb_ms;
                extern unsigned long g_efb_n;
                extern unsigned long long g_efb_px;
                /* 5c.46 AP-CE: the copy's two halves, and how many copies took which source path.
                 * ACQ is GetBuffer/CreateTexture2D/CopyResource/Map (a whole 1280x720 readback when
                 * the copy reads the live backbuffer); CONV is the destination swizzle. */
                extern double g_efb_acq_ms, g_efb_conv_ms;
                extern double g_efb_copyres_ms, g_efb_map_ms;
                extern unsigned long g_efb_snap, g_efb_bb, g_efb_subrect;
                /* 5c.46 AP-CE: EVERY term here is per frame. g_efb_n is a 30-frame window count, so
                 * it is divided like the milliseconds - §10 of the handover records that printing it
                 * raw made "255 calls" read as 255 copies per frame when it is 8.5, and made the
                 * per-call cost 30x too small. */
                const double efb_nf = (double)g_efb_n / 30.0;
                printf("[FrameSplit] frame %d: CPU %.2f ms/frame = blocks %.2f + drain %.2f + steps %.2f "
                       "(alarms %.2f) + input %.2f + other %.2f | EFB copies %.2f ms in %.1f calls, "
                       "%.2f Mpx (%.2f ns/px, %.1f us/call) | acq %.2f conv %.2f ms, snap %.1f bb %.1f "
                       "sub %.1f (copy %.2f map %.2f)\n",
                       frame, avg_cpu, s_fs_blocks / 30.0, s_fs_drain / 30.0, s_fs_steps / 30.0,
                       s_fs_alarms / 30.0, s_fs_input / 30.0,
                       avg_cpu - (s_fs_blocks + s_fs_drain + s_fs_steps + s_fs_input) / 30.0,
                       g_efb_ms / 30.0, efb_nf,
                       (double)g_efb_px / 30.0 / 1e6,
                       (g_efb_px ? (g_efb_ms / 30.0) * 1e6 / ((double)g_efb_px / 30.0) : 0.0),
                       (efb_nf ? (g_efb_ms / 30.0) * 1000.0 / efb_nf : 0.0),
                       g_efb_acq_ms / 30.0, g_efb_conv_ms / 30.0,
                       (double)g_efb_snap / 30.0, (double)g_efb_bb / 30.0, (double)g_efb_subrect / 30.0,
                       g_efb_copyres_ms / 30.0, g_efb_map_ms / 30.0);
                fflush(stdout);
                s_fs_blocks = s_fs_steps = s_fs_alarms = s_fs_drain = s_fs_input = s_fs_cpu = 0.0;
                g_efb_ms = 0.0;
                g_efb_n = 0;
                g_efb_px = 0;
                g_efb_acq_ms = 0.0;
                g_efb_conv_ms = 0.0;
                g_efb_copyres_ms = 0.0;
                g_efb_map_ms = 0.0;
                g_efb_snap = 0;
                g_efb_bb = 0;
                g_efb_subrect = 0;
            }
        }

        /* 5c.46 AP-CF: a coverage run's evidence lands on disk before the exit path can skip it
         * (the runner terminates before the DLL teardown), so it is re-dumped periodically. */
        if (s_cov_on == 1 && frame > 0 && frame % 500 == 0) coverage_dump();

        if (!enable_window && (frame % 60 == 0 || frame < 5)) {
            printf("[Runner] Headless Frame %d / %d (%d blks)\n", frame, max_frames, frame_blocks);
            fflush(stdout);
        }
#endif
    }
    printf("\n[Runner] Completed %d of %d requested frames (CPU Exception: 0x%08X)\n",
           frame, max_frames, cpu.exception);

    /* 5c.46 AP-CJ: the charging protocol's own evidence, so a gate log proves whether charging was
     * active and how exact it was. Printed when charging ran OR when it was asked for (a charged run
     * with zero native calls would otherwise look identical to an uncharged one). The histogram is
     * the shape of the charge: a search that finds its key early charges few blocks, one that walks
     * a long list charges many, and a slice-fresh dispatch (where the original would have chained
     * its return into the caller inside ONE block) is counted separately because a native case
     * cannot chain. */
    if (s_native_charge_calls || getenv("TLS_NATIVE_CHARGE")) {
        printf("[NativeCharge] %lld block(s) over %u native call(s) (%.3f blocks/call); "
               "histogram b1=%u b2=%u b3=%u b4=%u b5=%u b6=%u b7=%u b8+=%u; "
               "%u call(s) ended with a non-exhausted decrementer (%u charged -1 block); "
               "%u same-chunk tail call(s) charged -1 block (AP-CP); "
               "%u same-chunk RETURN piece(s), of which %u ended with the decrementer NOT exhausted - "
               "the original CHAINED there, so each is charged -1 block and the rest 0 (AP-DE/AP-DW); "
               "%u RETURN-shape credit(s) DECLINED because the run ended at a call/indirect exit, not "
               "the return (AP-EN); "
               "%u loop yield(s), charged 0 (AP-DI)\n",
               (long long)s_native_charge_total, s_native_charge_calls,
               s_native_charge_calls ? (double)s_native_charge_total / (double)s_native_charge_calls : 0.0,
               s_native_charge_hist[0], s_native_charge_hist[1], s_native_charge_hist[2],
               s_native_charge_hist[3], s_native_charge_hist[4], s_native_charge_hist[5],
               s_native_charge_hist[6], s_native_charge_hist[7],
               g_native_charged_chained_calls, s_native_charge_credit, s_native_tail_credit,
               s_native_ret_pieces, s_native_ret_credit, s_native_ret_declined, s_native_yield_calls);
        fflush(stdout);
    }
    tls_native_ledger_summary();
    /* 5c.46 AP-CK: the store half of the acceptance evidence. */
    tls_native_mem_summary();
    /* 5c.46 AP-CQ: the continuation split's half - the pc each piece row continues at, and the lr
     * the callee returns through. Silent unless a `pc` row was dispatched. */
    tls_native_piece_summary();
    /* 5c.46 AP-DR: the same-chunk RETURN's budget split (inert unless TLS_NATIVE_RETCHAIN=1). */
    tls_native_retch_summary();
    /* 5c.46 AP-CR: the in-block half - which callees ran INSIDE a migrated body's own block and how
     * many dispatches each absorbed. Silent unless a body made one, because a mechanism that never
     * ran in the measured frames proves nothing. */
    tls_native_inline_summary();
    /* 5c.46 AP-DL: and the half of it AP-DJ could not see - an in-chunk call's RETURN, which ends a
     * dispatch at the CONTINUATION whenever the decrementer is exhausted at the callee's `blr`.
     * Silent unless one actually fired: an inert test is not evidence. */
    tls_native_cont_summary();
    /* 5c.46 AP-DB: the indirect class, measured (TLS_NATIVE_INDIRECT=<table>). */
    tls_native_indirect_summary();

    if (enable_audio) {
        audio_player_shutdown();
    }

    printf("\n[Runner] Execution paused after run_blocks (result = %d)\n", result);
    void* p_tex = resolve_guest_pointer(&cpu, 0x90742780);
    if (p_tex) {
        const u8* b = (const u8*)p_tex;
        printf("\n[Texture 0x90742780 Header (first 64 bytes)]:\n  ");
        for (int i = 0; i < 64; i++) {
            printf("%02X ", b[i]);
            if ((i + 1) % 16 == 0) printf("\n  ");
        }
        printf("\n[Texture 0x907427C0 Data (first 64 bytes)]:\n  ");
        for (int i = 0; i < 64; i++) {
            printf("%02X ", b[64 + i]);
            if ((i + 1) % 16 == 0) printf("\n  ");
        }
        printf("\n");
    } else {
        printf("\n[Texture 0x90742780]: resolve_guest_pointer returned NULL!\n");
    }
    tls_dump_recent_calls();
    if (s_first_thread) {
        u32 bt = s_first_thread;
        printf("\n[Runner] Boot thread 0x%08X at shutdown: state=%u susp=%d prio=%u queue=0x%08X (current=0x%08X, runbits=0x%08X)\n",
               bt, (unsigned)mem_read16(&cpu, bt + 0x2C8), (int)mem_read32(&cpu, bt + 0x2CC),
               mem_read32(&cpu, bt + 0x2D0), mem_read32(&cpu, bt + 0x2DC),
               mem_read32(&cpu, 0x800000E4), mem_read32(&cpu, 0x8087FC60));
        /* stackBase (+0x304) / stackEnd (+0x308) name the memory the OS handed this
         * thread. The heap must never allocate inside that window; the frame-830
         * failure is an allocation that lands there, so print the window. */
        printf("         stackBase=0x%08X stackEnd=0x%08X (SP=0x%08X, in-window=%s)\n",
               mem_read32(&cpu, bt + 0x304), mem_read32(&cpu, bt + 0x308), cpu.gpr[1],
               (cpu.gpr[1] >= mem_read32(&cpu, bt + 0x308) &&
                cpu.gpr[1] <= mem_read32(&cpu, bt + 0x304)) ? "yes" : "no");
    }
    tls_dump_sleep_queues(&cpu);
    tls_dump_watched_object(&cpu);
    tls_dump_wake_queues(&cpu);
    tls_dump_taps();
    tls_dump_sleep_tail();
    printf("         Final PC: 0x805F50B0? Actual PC: 0x%08X, LR: 0x%08X, SP: 0x%08X\n", cpu.pc, cpu.lr, cpu.gpr[1]);
    printf("         Exception: 0x%08X, ProgramExc: 0x%08X\n", cpu.exception, cpu.program_exception);
    printf("         SRR0 (Faulting CIA): 0x%08X, SRR1: 0x%08X\n", cpu.srr0, cpu.srr1);
    printf("         Downcount: %lld\n", (long long)cpu.downcount);

    u32 cur_sp = cpu.gpr[1];
    printf("\n[Runner] PowerPC Call Stack Backtrace (Active SP):\n");
    for (int depth = 0; depth < 10 && cur_sp != 0; depth++) {
        u32 caller_sp = mem_read32(&cpu, cur_sp);
        u32 caller_lr = mem_read32(&cpu, cur_sp + 4);
        printf("         Frame %d: SP=0x%08X, LR=0x%08X\n", depth, cur_sp, caller_lr);
        if (caller_sp <= cur_sp || caller_sp >= 0x81000000) break;
        cur_sp = caller_sp;
    }

    printf("\n[Runner] Stack Code Pointers between 0x80897C00 and 0x80898800:\n");
    for (u32 a = 0x80897C00; a < 0x80898800; a += 4) {
        u32 val = mem_read32(&cpu, a);
        if (val >= 0x80003000 && val < 0x80700000 && (val & 3) == 0) {
            printf("         0x%08X: 0x%08X\n", a, val);
        }
    }

    printf("\n[Runner] Active PowerPC Threads:\n");
    u32 thread_addr = mem_read32(&cpu, 0x800000DC); // __OSActiveThreadQueue.head
    int t_idx = 0;
    while (thread_addr != 0 && t_idx < 16) {
        u16 state = mem_read16(&cpu, thread_addr + 0x2C8);
        u32 prio = mem_read32(&cpu, thread_addr + 0x2D0);
        u32 pc = mem_read32(&cpu, thread_addr + 0x198); // context.srr0
        u32 t_lr = mem_read32(&cpu, thread_addr + 0x84); // context.lr
        u32 sp = mem_read32(&cpu, thread_addr + 0x004); // context.gpr[1]
        u32 wait_queue = mem_read32(&cpu, thread_addr + 0x2DC);
        printf("         Thread %d: Addr=0x%08X State=%u Prio=%u Queue=0x%08X PC=0x%08X LR=0x%08X SP=0x%08X\n",
               t_idx++, thread_addr, state, prio, wait_queue, pc, t_lr, sp);
        u32 tsp = sp;
        for (int d = 0; d < 8 && tsp != 0; d++) {
            u32 nxt = mem_read32(&cpu, tsp);
            u32 frame_lr = mem_read32(&cpu, tsp + 4);
            printf("           T%d Frame %d: SP=0x%08X LR=0x%08X\n", t_idx - 1, d, tsp, frame_lr);
            if (nxt <= tsp || nxt >= 0x81000000) break;
            tsp = nxt;
        }
        thread_addr = mem_read32(&cpu, thread_addr + 0x2FC); // linkActive.next
    }

    u32 cur_thread = mem_read32(&cpu, 0x800000E4);
    u32 run_bits = mem_read32(&cpu, 0x8087FC60);
    printf("         CurrentThread: 0x%08X, RunQueueBits: 0x%08X\n", cur_thread, run_bits);

    printf("\n[Runner] Active Alarms (AlarmQueue at 0x8087FBE0):\n");
    u32 alarm_addr = mem_read32(&cpu, 0x8087FBE0); // AlarmQueue.head
    u32 alarm_tail = mem_read32(&cpu, 0x8087FBE4); // AlarmQueue.tail
    printf("         Queue Head: 0x%08X, Tail: 0x%08X\n", alarm_addr, alarm_tail);
    int a_idx = 0;
    while (alarm_addr != 0 && a_idx < 16) {
        u32 handler = mem_read32(&cpu, alarm_addr + 0x00);
        u32 tag = mem_read32(&cpu, alarm_addr + 0x04);
        u32 fire_hi = mem_read32(&cpu, alarm_addr + 0x08);
        u32 fire_lo = mem_read32(&cpu, alarm_addr + 0x0C);
        u32 prev = mem_read32(&cpu, alarm_addr + 0x10);
        u32 next = mem_read32(&cpu, alarm_addr + 0x14);
        u32 period_hi = mem_read32(&cpu, alarm_addr + 0x18);
        u32 period_lo = mem_read32(&cpu, alarm_addr + 0x1C);
        u32 start_hi = mem_read32(&cpu, alarm_addr + 0x20);
        u32 start_lo = mem_read32(&cpu, alarm_addr + 0x24);
        printf("         Alarm %d: Addr=0x%08X Handler=0x%08X Tag=%u Fire=0x%08X%08X Period=0x%08X%08X Next=0x%08X\n",
               a_idx++, alarm_addr, handler, tag, fire_hi, fire_lo, period_hi, period_lo, next);
        alarm_addr = next;
    }

    printf("\n[Runner] Graphics Frame Queue (0x807C6F60 - 0x807C6FC0):\n");
    for (u32 a = 0x807C6F60; a <= 0x807C6FC0; a += 16) {
        printf("         0x%08X: %08X %08X %08X %08X\n",
               a, mem_read32(&cpu, a), mem_read32(&cpu, a + 4),
               mem_read32(&cpu, a + 8), mem_read32(&cpu, a + 12));
    }

    u8 r13_26599 = mem_read8(&cpu, 0x808852A0 - 26599);
    u8 r13_26598 = mem_read8(&cpu, 0x808852A0 - 26598);
    printf("         Flags at r13: -26599 = %u, -26598 = %u\n", r13_26599, r13_26598);

    printf("\n[Runner] GameLoadTask Object 0x80ADC930 Dump:\n");
    for (int i = 0; i < 64; i += 4) {
        printf("   +0x%02X: 0x%08X\n", i, mem_read32(&cpu, 0x80ADC930 + i));
    }

    printf("\n[Runner] Scene Task Object 0x80B7C950 Dump:\n");
    for (int i = 0; i < 64; i += 4) {
        printf("   +0x%02X: 0x%08X\n", i, mem_read32(&cpu, 0x80B7C950 + i));
    }

    // Framebuffer capture
    u32 fb0_addr = mem_read32(&cpu, 0x807C6F70);
    u32 fb1_addr = mem_read32(&cpu, 0x807C6F80);
    if (fb0_addr) {
        u8* fb = (u8*)resolve_guest_pointer(&cpu, fb0_addr);
        if (fb) {
            FILE* f = fopen("build/recomp/framebuffer_0.ppm", "wb");
            if (f) {
                fprintf(f, "P6\n640 480\n255\n");
                /* The guest fills this buffer through GXCopyDisp, and the EFB copy path
                 * (handover 5c.11) writes it as a 4x4-tiled RGBA8 texture - not the
                 * YUV422 the runner used to assume. TLS_FB_RGBA8=1 decodes the tiled
                 * layout so the copy can actually be looked at. */
                if (getenv("TLS_FB_RGB565")) {
                    for (int y = 0; y < 480; y++) {
                        for (int x = 0; x < 640; x++) {
                            const u8* p = fb + ((size_t)y * 640 + x) * 2;
                            u16 v = (u16)(p[0] | (p[1] << 8));
                            fputc(((v >> 11) & 0x1F) * 255 / 31, f);
                            fputc(((v >> 5) & 0x3F) * 255 / 63, f);
                            fputc((v & 0x1F) * 255 / 31, f);
                        }
                    }
                    fclose(f);
                    printf("[Runner] Dumped Framebuffer 0 (0x%08X) as RGB565 to build/recomp/framebuffer_0.ppm\n", fb0_addr);
                    goto fb0_done;
                }
                if (getenv("TLS_FB_RGBA8")) {
                    for (int y = 0; y < 480; y++) {
                        for (int x = 0; x < 640; x++) {
                            int tile = (y / 4) * 160 + (x / 4);
                            int within = (y % 4) * 4 + (x % 4);
                            const u8* t = fb + (size_t)tile * 64;
                            fputc(t[within * 2 + 1], f);      /* R */
                            fputc(t[32 + within * 2 + 0], f); /* G */
                            fputc(t[32 + within * 2 + 1], f); /* B */
                        }
                    }
                    fclose(f);
                    printf("[Runner] Dumped Framebuffer 0 (0x%08X) as tiled RGBA8 to "
                           "build/recomp/framebuffer_0.ppm\n", fb0_addr);
                    goto fb0_done;
                }
                for (int y = 0; y < 480; y++) {
                    for (int x = 0; x < 640; x += 2) {
                        int off = (y * 640 + x) * 2;
                        u8 y0 = fb[off + 0], u = fb[off + 1], y1 = fb[off + 2], v = fb[off + 3];
                        int c0 = (int)y0 - 16, c1 = (int)y1 - 16, d = (int)u - 128, e = (int)v - 128;
                        int r0 = (298 * c0 + 409 * e + 128) >> 8;
                        int g0 = (298 * c0 - 100 * d - 208 * e + 128) >> 8;
                        int b0 = (298 * c0 + 516 * d + 128) >> 8;
                        int r1 = (298 * c1 + 409 * e + 128) >> 8;
                        int g1 = (298 * c1 - 100 * d - 208 * e + 128) >> 8;
                        int b1 = (298 * c1 + 516 * d + 128) >> 8;
                        fputc(r0 < 0 ? 0 : (r0 > 255 ? 255 : r0), f);
                        fputc(g0 < 0 ? 0 : (g0 > 255 ? 255 : g0), f);
                        fputc(b0 < 0 ? 0 : (b0 > 255 ? 255 : b0), f);
                        fputc(r1 < 0 ? 0 : (r1 > 255 ? 255 : r1), f);
                        fputc(g1 < 0 ? 0 : (g1 > 255 ? 255 : g1), f);
                        fputc(b1 < 0 ? 0 : (b1 > 255 ? 255 : b1), f);
                    }
                }
                fclose(f);
                printf("[Runner] Dumped Framebuffer 0 (0x%08X) to build/recomp/framebuffer_0.ppm\n", fb0_addr);
            }
        }
    fb0_done:;
    }
    if (fb1_addr) {
        u8* fb = (u8*)resolve_guest_pointer(&cpu, fb1_addr);
        if (fb) {
            FILE* f = fopen("build/recomp/framebuffer_1.ppm", "wb");
            if (f) {
                fprintf(f, "P6\n640 480\n255\n");
                for (int y = 0; y < 480; y++) {
                    for (int x = 0; x < 640; x += 2) {
                        int off = (y * 640 + x) * 2;
                        u8 y0 = fb[off + 0], u = fb[off + 1], y1 = fb[off + 2], v = fb[off + 3];
                        int c0 = (int)y0 - 16, c1 = (int)y1 - 16, d = (int)u - 128, e = (int)v - 128;
                        int r0 = (298 * c0 + 409 * e + 128) >> 8;
                        int g0 = (298 * c0 - 100 * d - 208 * e + 128) >> 8;
                        int b0 = (298 * c0 + 516 * d + 128) >> 8;
                        int r1 = (298 * c1 + 409 * e + 128) >> 8;
                        int g1 = (298 * c1 - 100 * d - 208 * e + 128) >> 8;
                        int b1 = (298 * c1 + 516 * d + 128) >> 8;
                        fputc(r0 < 0 ? 0 : (r0 > 255 ? 255 : r0), f);
                        fputc(g0 < 0 ? 0 : (g0 > 255 ? 255 : g0), f);
                        fputc(b0 < 0 ? 0 : (b0 > 255 ? 255 : b0), f);
                        fputc(r1 < 0 ? 0 : (r1 > 255 ? 255 : r1), f);
                        fputc(g1 < 0 ? 0 : (g1 > 255 ? 255 : g1), f);
                        fputc(b1 < 0 ? 0 : (b1 > 255 ? 255 : b1), f);
                    }
                }
                fclose(f);
                printf("[Runner] Dumped Framebuffer 1 (0x%08X) to build/recomp/framebuffer_1.ppm\n", fb1_addr);
            }
        }
    }

    /* Dump an arbitrary guest texture, decoded with the 4x4-tiled RGBA8 layout the
     * GX sampler uses, so a wrong-coloured batch can be traced to the bytes it
     * samples instead of guessed at from the draw call.
     * TLS_TEX_PPM="0xADDR,W,H" (repeatable up to 4 specs, ';' separated). */
    {
        const char* spec = getenv("TLS_TEX_PPM");
        if (spec) {
            const char* p = spec;
            for (int n = 0; n < 4 && p && *p; n++) {
                unsigned addr = 0, w = 0, h = 0;
                if (sscanf(p, "%x,%u,%u", &addr, &w, &h) != 3) break;
                const char* semi = strchr(p, ';');
                p = semi ? semi + 1 : NULL;
                const u8* base = (const u8*)resolve_guest_pointer(&cpu, addr);
                if (!base || !w || !h || w > 2048 || h > 2048) {
                    printf("[TexPpm] 0x%08X %ux%u: unmapped or bad size\n", addr, w, h);
                    continue;
                }
                char path[96];
                snprintf(path, sizeof(path), "build/recomp/tex_%08X_%ux%u.ppm", addr, w, h);
                FILE* tf = fopen(path, "wb");
                if (!tf) continue;
                fprintf(tf, "P6\n%u %u\n255\n", w, h);
                u32 tiles_x = (w + 3) / 4;
                for (u32 y = 0; y < h; y++) {
                    for (u32 x = 0; x < w; x++) {
                        u32 tile = (y / 4) * tiles_x + (x / 4);
                        u32 within = (y % 4) * 4 + (x % 4);
                        const u8* t = base + (size_t)tile * 64;
                        fputc(t[within * 2 + 1], tf);
                        fputc(t[32 + within * 2 + 0], tf);
                        fputc(t[32 + within * 2 + 1], tf);
                    }
                }
                fclose(tf);
                printf("[TexPpm] 0x%08X %ux%u -> %s\n", addr, w, h, path);
            }
        }
    }

    /* Report the instruction-granularity store watch at END OF RUN. This used to sit inside
     * the frame-gated dump block in the loop, so it printed only when a TLS_MEM_DUMP frame was
     * set - and every "the watch recorded nothing" reading before 5c.45 K was taken from a
     * report that never ran. */
    {
        extern int tls_store_ring_n;
        extern unsigned long tls_store_note_calls;
        extern int tls_store_watch_on;
        extern u32 tls_store_ring_cia[64], tls_store_ring_ea[64], tls_store_ring_val[64];
        extern u32 tls_store_ring_frame[64];
        printf("[StoreWatch] hook calls=%lu armed=%d in-range=%d\n",
               tls_store_note_calls, tls_store_watch_on, tls_store_ring_n);
        for (int i = 0; i < tls_store_ring_n && i < 64; i++) {
            char sym[80];
            tls_sym_format(tls_store_ring_cia[i], sym, sizeof(sym));
            printf("  [StoreWatch] frame=%u cia=0x%08X (%s) ea=0x%08X value=0x%08X\n",
                   tls_store_ring_frame[i], tls_store_ring_cia[i], sym,
                   tls_store_ring_ea[i], tls_store_ring_val[i]);
        }
        fflush(stdout);
    }

    /* Report the instruction-granularity READ watch at END OF RUN: 64 distinct reader
     * instructions, deduplicated by PC, with the first address each one touched and the
     * frame it happened on. Zero lines here is a RESULT, not a missing measurement - it
     * means no lifted or interpreted guest code read the watched range at all, which for
     * the staging arena is exactly the answer 5c.47 P2 needs (aurora's shadow-copy model is
     * then safe for every reader the host does not already know about). */
    {
        extern int tls_read_watch_on;
        extern unsigned long tls_read_note_calls;
        extern u32 tls_read_ring_pc[64], tls_read_ring_ea[64], tls_read_ring_frame[64];
        extern u32 tls_read_ring_n;
        printf("[ReadWatch] hook calls=%lu armed=%d distinct readers=%u\n",
               tls_read_note_calls, tls_read_watch_on, tls_read_ring_n);
        for (u32 i = 0; i < tls_read_ring_n && i < 64; i++) {
            char sym[80];
            tls_sym_format(tls_read_ring_pc[i], sym, sizeof(sym));
            printf("  [ReadWatch] frame=%u reader_pc=0x%08X (%s) first_ea=0x%08X\n",
                   tls_read_ring_frame[i], tls_read_ring_pc[i], sym, tls_read_ring_ea[i]);
        }
        fflush(stdout);
    }

    host_dump_mem_spec(&cpu);

    tls_gxcap_shutdown();
    /* Capture the arm state BEFORE shutdown (tls_aurora_shutdown_host clears it): the exit rule
     * below is only needed on a run that actually loaded the DLL. */
    {
        extern int tls_aurora_live_on;
        int aurora_armed = tls_aurora_live_on;

        tls_debug_dump_full(&cpu, frame, "Runner Execution Completed");

        /* The dirty-page resync's verification instrument (5c.46 AP-BW): before the CPU state is
         * released, flush the tail and compare the shadow (fed only by the marked pages) against
         * the runner's planes. It prints the missed writers by address, or "clean". Harmless when
         * the aurora path never armed. */
        tls_aurora_dirty_report();

#ifdef _WIN32
        if (enable_window) {
            gfx_backend_shutdown();
        }
        timeEndPeriod(1);
#endif

        cpu_free(&cpu);

        /* THE AURORA EXIT HANG, closed host-side (5c.46 AP-AY §10) - and located by measurement,
         * not guessed. The first attempt put ExitProcess() AFTER tls_aurora_shutdown_host() and it
         * changed nothing: the log shows the end-of-run reports ([StoreWatch], [ReadWatch]), then
         * "Buffer mapping Aborted" / "Device lost: Device was destroyed", and then the process
         * stayed alive. So the hang is INSIDE aurora_shutdown() - Dawn tearing the device down with
         * work still in flight - and never returns; everything after it is unreachable.
         *
         * There is nothing left to wait for at this point: the buffers are flushed, both dumps are
         * written, the backend is shut down and the CPU state is released. So the aurora path ends
         * the process here, before the DLL's own teardown, which is the same thing the two-session
         * Stop-Process workaround did - except deterministic and without losing the log. The DLL is
         * released with the process, so the file lock that blocked the next rebuild goes with it.
         *
         * Default path unaffected: no DLL, so a normal `return 0` and the exit code
         * tools/invariant.ps1 reads. */
        if (aurora_armed) {
            /* ExitProcess is NOT enough, measured: it runs DllMain(PROCESS_DETACH) for every loaded
             * module, so aurora's static pipeline-cache writer std::thread is destroyed during detach
             * and the process dies with 0xC000001D (STATUS_ILLEGAL_INSTRUCTION) instead of exiting 0
             * - the same SIGILL AP-AY recorded, only deferred to the exit path. TerminateProcess skips
             * DLL detach and atexit entirely, which is exactly what "the run is over, tear nothing
             * down" means; stdio is flushed above so no log line is lost. */
            printf("[Runner] aurora armed: terminating before the DLL teardown (the exit hang)\n");
            fflush(NULL);
            TerminateProcess(GetCurrentProcess(), 0);
        }
        printf("[Runner] no aurora device; normal exit\n");
        fflush(stdout);
        tls_aurora_shutdown_host();
    }
    return 0;
}
