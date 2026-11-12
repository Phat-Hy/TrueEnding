#ifndef TLS_PLATFORM_H
#define TLS_PLATFORM_H

/* =============================================================================================
 * 5c.46 AP-EZ: THE PLATFORM LAYER - THE MODEL, WRITTEN DOWN BEFORE THE CODE.
 *
 * Why this file exists. The Phase 1 link of the whole decompiled tree is short exactly 224 CODE
 * symbols (AP-EY measured `census 578 = placed 350 + CODE 225 + unresolved 3`, and one of those
 * 225 - `__OSErrorTable` - is actually DATA declared by a bad prototype; see docs/AP-EZ). Of the
 * 224, 36 are the port's PLATFORM SURFACE: 23 `OS*`, 8 `PPC*` and 5 `__*`. They are the symbols
 * the 8 units in `port/exclude.txt` used to implement, and the exclusion list is a CLAIM ("nothing
 * in the file is game code") - this layer is what makes that claim true by supplying the interface
 * those units supplied.  Nothing here is runner code: the runner provides the same interfaces
 * through `recomp/replacements.c`, and this layer deliberately reproduces THE RUNNER'S MODEL where
 * the runner has one, because the runner is the accepted reference.
 *
 * THE MODEL, in five parts. Each part says what it does AND what it deliberately does not do,
 * because a platform layer that quietly omits something is the same instrument defect this project
 * keeps finding in its transforms: an identity satisfied while the shape was invisible.
 *
 * 1. NO PPC EXCEPTION MODEL (the decision the exclusion list already argued). There is no
 *    decrementer exception, no external-interrupt dispatch, and no `rfi`. Consequences, named:
 *      - `OSSetAlarm` registers, orders and cancels an alarm in the guest's own `AlarmQueue`, and
 *        the alarm NEVER FIRES. Any subsystem that blocks on an alarm never wakes. This is the one
 *        deliberately missing behaviour in the layer, and the transcription is otherwise the
 *        decompiled body (`src/OSAlarm.c`), which is C except `DecrementerExceptionHandler`.
 *      - `OSLoadContext` cannot exist: it is `rfi`. It is a named fatal, not a stub that returns.
 *      - `OSSaveContext` is a RECORD, not a swap: the port has no guest register file to save.
 * 2. INTERRUPTS ARE A REAL MSR[EE], READ AND WRITTEN. The decompiled bodies (`src/OSInterrupt.c`)
 *    read MSR[EE] with `mfmsr`, clear/set it with `mtmsr`, and return the previous value with
 *    `extrwi r3, r3, 1, 16` - so the model is a single modelled MSR whose bit 15 (0x8000) is the
 *    enable, and all three functions return the PREVIOUS level exactly as the asm did. Nothing is
 *    ever delivered, so the flag is unobservable in a run - but nesting is now modelled correctly,
 *    which the runner's pass-through is not (it returns 1 unconditionally). Measured: the two
 *    agree on every return value a balanced guest can observe.
 * 3. TIME IS A CLOCK, AND THE CLOCK IS A BOOT PARAMETER. `OSGetTime` is `mftbu/mftb` on the guest;
 *    here it is a 64-bit tick count from a monotonic host clock scaled by the guest's timer clock.
 *    Default 60 000 000 Hz, which is EXACTLY the runner's model (`cpu->timebase += 1000000` per
 *    1/60 s in `recomp/host_runner.c`, i.e. OS_BUS_CLOCK 240 MHz / 4). A `virtual` source is
 *    available for the deterministic case (the boot harness advances it per frame with the same
 *    1 000 000), because a real clock trades determinism for the ability to make a
 *    `while (OSGetTime() - start < ticks)` loop terminate - the trade is stated, not hidden.
 * 4. THE GUEST'S OS STATE STAYS AT THE GUEST'S ADDRESSES. `OSSetCurrentContext`,
 *    `OSGetCurrentContext` and `OSClearContext` in the SDK read and write absolute words at
 *    0x800000C0 / 0x800000D4 / 0x800000D8, and the system-time bias lives at 0x800030D8
 *    (`src/OSContext.c`, `src/OSTime.c`). Those addresses are required to be MEM1, which is the
 *    same §8 fixed-address model the 350-symbol data layer already requires - so the layer does
 *    not introduce a new memory-model assumption, it CONSUMES the one that exists. Consequence:
 *    the platform layer must not be RUN before MEM1 is mapped. `port/platform/platform_test.c`
 *    maps it, and that is the proof.
 * 5. THE SPR SHIMS MODEL STATE, AND START AT ZERO. `PPCMfmsr/PPCMtmsr`, `PPCMfhid0`,
 *    `PPCMfhid2/PPCMthid2`, `PPCMfl2cr/PPCMtl2cr` are 2-3 lines over modelled registers that begin
 *    at 0 and are written only by the guest. Nothing is invented: a cache-enable routine that reads
 *    HID0 = 0 concludes the cache is off and enables it, which is the correct conclusion for a port
 *    whose memory is coherent and whose caches are the host's. `PPCMtdec`/`PPCMffpscr`/`PPCMtfpscr`
 *    are the same kind of shim and exist because the TRANSCRIBED bodies (`SetTimer`,
 *    `OSSetErrorHandler`) call them - they were never in the census, and the layer defines them.
 *
 * WHAT THIS LAYER DOES NOT DO, stated so it is not discovered later:
 *   - it does not compile any excluded unit, and it does not edit `src/`;
 *   - it does not implement `_stack_addr`/`_stack_end`/`_SDA_BASE_`/`_SDA2_BASE_`: those are CW
 *     linker-script symbols, i.e. BOOT PARAMETERS, and they are exposed as settable values here
 *     with `tls_platform_set_guest_stack()` / `tls_platform_set_guest_sda()`. Zero means "unset",
 *     and every consumer degrades to a null/zero result rather than a plausible wrong one;
 *   - it does not implement `WinMain`, map MEM1, load the image, or take a frame. That is Phase 1
 *     item (d), and it is the only thing between this layer and a running binary.
 * ============================================================================================= */

#include "tls_platform_host.h"        /* FIRST: the one host-header file, before the SDK set */
#include "tls_port_types.h"
#include "revolution/os.h"

#ifdef __cplusplus
extern "C" {
#endif

/* ---- 4. the guest absolute addresses the decompiled OS keeps its state at ------------------- */
#define TLS_GUEST_MEM1_BASE                 0x80000000u
#define TLS_GUEST_MEM2_BASE                 0x90000000u
#define TLS_GUEST_MEM1_SIZE                 (64u * 1024u * 1024u)
#define TLS_GUEST_MEM2_SIZE                 (64u * 1024u * 1024u)
#define TLS_GUEST_OS_CURRENT_CONTEXT_MIRROR 0x800000C0u  /* OSClearContext/OSSetCurrentContext */
#define TLS_GUEST_OS_CURRENT_CONTEXT        0x800000D4u  /* OSGetCurrentContext              */
#define TLS_GUEST_OS_FPU_CONTEXT            0x800000D8u  /* the FPU-switched-out context     */
#define TLS_GUEST_OS_ACTIVE_THREAD_QUEUE    0x800000DCu  /* __OSActiveThreadQueue            */
#define TLS_GUEST_OS_START_TIME             0x800030D8u  /* __OSStartTime (system-time bias)  */
#define TLS_GUEST_BOOTINFO_BUS_CLOCK        0x800000F8u  /* OS_BUS_CLOCK                     */

#define TLS_PLATFORM_DEFAULT_TIMEBASE_HZ    60000000u    /* = the runner's 1e6 ticks / 1/60 s */

/* =============================================================================================
 * 6. THE LOCKED L1 SCRATCHPAD (AP-FJ) - the one memory-mapped region outside MEM1/MEM2, and the
 *    one instruction whose model is NOT a no-op.
 *
 * `fn_805ED2C0` (`src/OSCache.c`) is the game's LCEnable: it sets MSR[ME], walks 64 KiB of
 * MEM1 with `dcbt`/`dcbst` (hints, no-op on a coherent host), sets HID2 = LCE | DCHEE | three
 * more bits (`oris r4,r4,0x100F`), writes DBAT3, and then runs **512 `dcbz_l`** over
 * 0xE0000000..0xE0004000. The RUNNER models that last part exactly: `tools/DolRecomp`'s emitter
 * turns `dcbz_l` into `ppc_dcbz_l()` (`cpu.c:1027`), which maintains 512 tag/valid entries, sets
 * HID2[DCHERR] on a HIT, can TAKE A MACHINE CHECK, and zeroes the 32-byte block through
 * `mem_write32` - and `recomp/replacements.c`/`cpu.h` map 0xE0000000 to a dedicated 64 KiB
 * `g_locked_cache` buffer. This block is that model, with one deliberate difference (below).
 *
 * THE REGION IS MAPPED AT ITS GUEST ADDRESS (64 KiB at 0xE0000000), by `tls_boot_map_regions`,
 * because the runner treats it as real memory and a transliterated `dcbz_l` must write somewhere
 * a later guest load would see. It is NOT part of MEM1: the address falls outside both planes, so
 * the data layer's fixed-address rule (all 376 placements inside MEM1) is untouched.
 *
 * THE DELIBERATE DIFFERENCE: THE MACHINE CHECK IS A NAMED FATAL. Part 1 of this model has no PPC
 * exception delivery, so where `ppc_dcbz_l` calls `ppc_take_exception(PPC_EXC_MACHINE_CHECK)`,
 * this layer calls `tls_platform_halt()` with the reason - the same decision `OSLoadContext`'s
 * `rfi` and an ENABLED FP exception already take. **The retail path cannot reach it**: `fn_805ED2C0`
 * is called with interrupts disabled (`fn_805ED390` is `OSDisableInterrupts(); fn_805ED2C0();
 * OSRestoreInterrupts()`), and the check requires MSR[EE] - measured in the code layer's test.
 * ============================================================================================= */
#define TLS_GUEST_LOCKED_BASE      0xE0000000u   /* the locked L1 data cache scratchpad          */
#define TLS_GUEST_LOCKED_SIZE      0x10000u      /* 64 KiB - the runner's `g_locked_cache`       */
#define TLS_LOCKED_CACHE_BLOCKS    512u          /* 512 x 32 B = 16 KiB is what LCEnable zeroes */
#define TLS_HID2_LCE              0x10000000u    /* HID2[0]  locked cache enable                 */
#define TLS_HID2_DCHERR           0x00800000u    /* HID2[7]  a dcbz_l HIT happened               */
#define TLS_HID2_DCHEE            0x00080000u    /* HID2[12] ... and it may raise the error      */
#define TLS_MSR_PR                0x00004000u    /* MSR[17]  problem state                       */

/* ---------------------------------------------------------------------------------------------
 * 7. THE CODE LAYER'S MODELLED GUEST FRAME (AP-FY). Until `atn_Model_updateMatrices` every landed
 * body kept its stack temps as C LOCALS, because nothing ever dereferenced them (AP-FU stated the
 * refusal: "this layer has no guest stack"). The ROOT breaks that: it passes `r1+0xa0`, `r1+0x70`,
 * `r1+0x40` and `r1+0x10` to `atn_Matrix_concat` as the OUTPUT MATRIX and `r1+0x8` to
 * `fn_8009A0F8`/`fn_8009A2C0`/`fn_800910D4` as the ADDRESS OF A POINTER WORD - four callees that
 * dereference them as GUEST addresses. A host local's address truncated to 32 bits is not a guest
 * address, so those temps and that slot must LIVE IN MAPPED GUEST MEMORY.
 *
 * The region: 16 KiB at 0x817FF000 - inside MEM1 (0x80000000 + 64 MiB), ABOVE `__ArenaHi`
 * (0x81700000) so the game's allocator never hands it out, above every case block the code layer
 * uses (they top out at 0x81721000), and page-aligned. It is the port's `r1` for a body that needs
 * one and nothing else uses it; the ORACLE keeps its frame at 0x81000000 for the same reason, and
 * the two never have to agree on the address because every temp is transient.
 * ------------------------------------------------------------------------------------------- */
#define TLS_GUEST_CODE_FRAME       0x817FF000u   /* the code layer's modelled r1                  */
#define TLS_GUEST_CODE_FRAME_SIZE  0x4000u        /* 16 KiB                                       */
#define TLS_MSR_ME                0x00001000u    /* MSR[19]  machine-check enable                */
#define TLS_MSR_EE                0x00008000u    /* MSR[15]  external interrupt enable           */

void tls_platform_lc_reset(void);                 /* tags/valid clear; the region is NOT zeroed   */
void tls_platform_lc_dcbz_l(u32 ea, u32 cia);     /* one `dcbz_l` - cpu.c's ppc_dcbz_l, transcribed */
/* 5c.46 AP-GL: `LCDisable`'s `dcbi`. ONE call per `dcbi` instruction, and it does exactly what the
 * instruction does to THIS layer's model: it INVALIDATES the locked-cache block that `ea` addresses
 * (`s_lc_valid` -> 0 and its tag -> 0). The counter is published because the body's only observable
 * besides the HID2 write is HOW MANY blocks it walked: `LCDisable` issues 512 of them over the whole
 * 16 KiB, and a case that read the tag array without the counter could not tell 512 from 511. */
void tls_platform_lc_dcbi(u32 ea);
u32  tls_platform_lc_dcbi_calls(void);
/* AP-GL: the case's SEEDING primitive - mark the first locks slots valid, each with a tag of its own
 * index so that a body which invalidated the WRONG slots leaves a valid one behind and the count says so. */
void tls_platform_lc_seed_valid(u32 blocks);
u32  tls_platform_lc_valid_count(void);
int  tls_platform_lc_valid(int slot);
u32  tls_platform_lc_tag(int slot);

/* 5c.46 AP-FV (BATCH 20) / AP-GC (BATCH 27): THE LOCKED-CACHE DMA. `fn_805ED400` and
 * `fn_805ED430` (`src/OSCache.c:222`/`:235`) are nine instructions each that program the two SPRs
 * and return. **AP-GC MODELLED THE TRANSFER**, and modelling it forced the two fields' ROLES to be
 * arbitrated instead of assumed - which is why the direction labels AP-FV wrote are inverted here.
 *
 * WHAT EACH WORD HOLDS, and the three readings that settle it (docs §36.1):
 *
 *     DMA_U = (blocks >> 2 & 0x1F) | (MAIN MEMORY & 0x1FFFFFFF)   <- the 27-bit mask is a PHYSICAL
 *     DMA_L = (blocks << 2 & 0x0C) | LOCKED CACHE | nibble        <- address, and L carries the LC
 *
 *   1. THE ARGUMENT ORDER AT THE CALL SITE. `fn_8009A0F8`/`fn_8009A2C0` call
 *      `fn_805ED460(base[i], cursor - table[i], n*stride)` where `base[i]` IS `0xE0001800`-based
 *      (`lis r3,0xE000 ; addi r3,r3,0x1800`) and the cursor is the RAM record pointer
 *      (retail 0x8009A184..0x8009A190). `fn_805ED400` masks its SECOND argument (`clrlwi src,src,3`)
 *      into U and puts its FIRST into L - so U is the RAM pointer and L is the locked cache.
 *   2. THE MASK'S WIDTH. `clrlwi ...,3` keeps 29 bits and then `& 0x1FFFFFFF` keeps 27: that is the
 *      size of the console's PHYSICAL space (`0x80000000 + phys` = KSEG0), and it is what makes a
 *      KSEG0 `0x81700000` and a KSEG1 `0xA1700000` the SAME field. A locked-cache offset would need
 *      16 bits, not 27.
 *   3. THE PIPELINE'S DATAFLOW. The two bodies read their records out of `0xE0001800` AFTER the
 *      DMA (`AP-FW` §30.1). A DMA whose *source* were the locked cache would fill the buffers with
 *      whatever they already held - the pipeline exists to bring records IN.
 *
 * So `fn_805ED400` is RAM -> LOCKED CACHE (nibble 0x12 = bit 4 set = LOAD) and `fn_805ED430` is
 * LOCKED CACHE -> RAM (nibble 0x02). **Nothing observed the difference for seven batches** because
 * the model moved no bytes: both sides of the comparison agreed on the labels (trap (UUU)).
 *
 * THE TRANSFER LIVES HERE, IN THE SETTER, AND THE TRIGGER IS FORCED RATHER THAN CHOSEN: `DMA_U`
 * alone carries only 5 of the count's 7 bits and `DMA_L`'s bits 2..3 carry the other two, so the
 * engine cannot start until L has been written - and both bodies set bit 1 of their L word. The
 * copy is SYNCHRONOUS: `tls_platform_lc_dma` moves the bytes before the write returns.
 *
 * THE TWO CONSEQUENCES, both stated rather than papered over:
 *   - the queue DRAINS. `HID2[DMAQL]` (bits 24..27) is what `fn_805ED5A0` spins on, and a
 *     synchronous engine leaves it empty, so this layer clears the field on every transfer. The
 *     spin is therefore unreachable-after-a-DMA here; `fn_805ED5A0`'s case still drives a
 *     hand-seeded queue, which is the only way it can be driven at all.
 *   - the LC TAGS ARE NOT TOUCHED. `s_lc_tag`/`s_lc_valid` describe which main-memory blocks are
 *     LOCKED there (`dcbz_l`'s territory). A DMA overwrites the locked cache's bytes - that is what
 *     the focus pipeline wants - and does not lock or evict anything.
 *
 * The RUNNER does something different in kind and the difference is named: it replaces
 * 0x805ED400/0x805ED430 at FUNCTION level (`recomp/replacements.c:7381`, `:7399`) with
 * `memcpy(dst, src, (blocks == 0 ? 128 : blocks) * 32)`, which reads the count out of the REGISTER
 * and therefore transfers `blocks*32` for a count above 128 instead of the 7-bit truncation. The
 * two agree on every count the retail itself can pass (0..127, and 0 for a full 128-block run). */
#define TLS_HID2_DMAQL        0x0F000000u   /* HID2[24..27] the DMA queue length the spin reads    */
#define TLS_DMA_L_START       0x00000002u   /* DMAL[1]  the transfer starts on THIS write          */
#define TLS_DMA_L_LOAD        0x00000010u   /* DMAL[4]  1 = main memory -> locked cache            */
#define TLS_DMA_U_COUNT       0x0000001Fu   /* DMAU[0..4] the count's bits 2..6                    */
#define TLS_DMA_L_COUNT       0x0000000Cu   /* DMAL[2..3] the count's bits 0..1                    */
#define TLS_DMA_U_ADDR        0x1FFFFFE0u   /* DMAU[5..28] the PHYSICAL main-memory address        */
#define TLS_DMA_L_CTRL        0x0000001Fu   /* DMAL[0..4] are fields, not address                  */
#define TLS_DMA_BLOCK_BYTES   32u           /* `fn_805ED460`'s `(nBytes + 31) >> 5`                */
#define TLS_DMA_MAX_BLOCKS    128u          /* a count of 0 IS 128 - `fn_805ED460` passes 0 for a
                                             * full run and steps the addresses by 0x1000          */

/* One decoded transfer - what the engine will do, read back out of the two published words. */
struct tls_platform_dma {
    u32 blocks;        /* 1..128                                                              */
    u32 bytes;         /* blocks * 32                                                          */
    u32 lc;            /* the locked-cache address (0xE0000000-based)                          */
    u32 mem;           /* the main-memory address, reconstructed as KSEG0                      */
    int load;          /* 1 = main memory -> locked cache, 0 = locked cache -> main memory      */
    int started;       /* DMAL[1] - whether this write starts a transfer                       */
};

u32  tls_platform_dma_u(void);
void tls_platform_set_dma_u(u32 v);
u32  tls_platform_dma_l(void);            /* AP-GC: writing L is what RUNS the engine             */
void tls_platform_set_dma_l(u32 v);
void tls_platform_dma_decode(struct tls_platform_dma* out);   /* from the two published words */
/* THE ENGINE, and the only place in this layer where DMA bytes move. `blocks == 0` is 128. It
 * halts - naming the reason - rather than writing outside the 64 KiB scratchpad or into main memory
 * the host has not committed: a guest DMA to nothing is a wild host write, not a differing word. */
void tls_platform_lc_dma(u32 lc, u32 mem, u32 blocks, int load);
unsigned tls_platform_dma_transfers(void);   /* the observable the code layer's kinds publish   */

/* AP-FJ: the rest of `fn_805ED2C0`, each piece named rather than inlined, because each one is a
 * PLACE THE RUNNER AND THIS LAYER DIFFER IN KIND:
 *   - `dcbt`/`dcbst` are hints. The runner's model of `dcbt` is nothing and of `dcbst` is the
 *     instruction fallback (`pc += 4`), so on both sides they are no-ops; here they are EMPTY CALLS
 *     for the same reason `PPCSync`/`PPCIsync` are (a real call is a compiler barrier, and the loop
 *     must not be deleted as dead code - it is 1 024 iterations of the guest's own time).
 *   - `mtdbat3l`/`mtdbat3u` ARE MODELLED AS REGISTERS, although the runner's fallback skips them:
 *     "the reference does not model it" is a fact about the reference, not a licence to discard the
 *     guest's write. Nothing reads the pair yet, and that is the named gap - there is no `mfdbat3`
 *     and no BAT translation in this layer. */
void tls_platform_cache_touch(u32 ea);            /* dcbt  */
void tls_platform_cache_block_store(u32 ea);      /* dcbst */
void tls_platform_set_dbat3l(u32 v);
void tls_platform_set_dbat3u(u32 v);
u32  tls_platform_dbat3l(void);
u32  tls_platform_dbat3u(void);

/* ---- 5. the modelled SPR set (all zero at reset; only the guest writes them) ---------------- */
u32  tls_platform_msr(void);
void tls_platform_set_msr(u32 v);
u32  tls_platform_hid0(void);
void tls_platform_set_hid0(u32 v);          /* 5c.46 AP-FI: the writer for the HID0 model */
u32  tls_platform_hid2(void);
void tls_platform_set_hid2(u32 v);
u32  tls_platform_l2cr(void);
void tls_platform_set_l2cr(u32 v);
u32  tls_platform_fpscr(void);
void tls_platform_set_fpscr(u32 v);
u32  tls_platform_decrementer(void);
void tls_platform_set_decrementer(u32 v);

/* ---- 2. the interrupt model ---------------------------------------------------------------- */
BOOL tls_platform_interrupts_enabled(void);
int  tls_platform_interrupt_depth(void);   /* diagnostic: how deep the guest nested disables */

/* ---- 3. the time model -------------------------------------------------------------------- */
enum tls_platform_time_source {
    TLS_TIME_REAL = 0,      /* a monotonic host clock scaled by `hz` (the default) */
    TLS_TIME_VIRTUAL = 1    /* advanced only by tls_platform_advance() - deterministic       */
};
void   tls_platform_set_time(enum tls_platform_time_source src, u32 hz);
u32    tls_platform_timebase_hz(void);
void   tls_platform_advance(u64 ticks);    /* virtual source: the boot harness's frame schedule */
void   tls_platform_set_virtual_time(u64 ticks);
/* AP-GI: the case's clock RATE - how far one read of the virtual clock moves it. 0 = still, which
 * is the behaviour every body landed before `main` has seen, so this is opt-in and bit-invisible. */
void   tls_platform_set_virtual_time_step(u32 step);
OSTime tls_platform_raw_time(void);        /* OSGetTime without OSGetTime's symbol name       */

/* ---- the 8 PPC SPR accessors: DECLARED HERE FOR THE SAME REASON `__fabs` IS DECLARED IN
 * tls_port_types.h. The decompiled units declare them one at a time (src/OSCache.c, src/GXInit.c),
 * but a call site with no visible prototype gets C's implicit `int` declaration, and the first draft
 * of this layer's own smoke test read `PPCMfl2cr()` as `0xffffffff80000000` instead of
 * `0x80000000` because of exactly that. The declarations are the contract; the definitions are in
 * tls_platform_ppc.c. ---------------------------------------------------------------------- */
u32  PPCMfmsr(void);
void PPCMtmsr(u32 v);
u32  PPCMfhid0(void);
/* 5c.46 AP-FI: THE THREE HID0 INTRINSICS THE CACHE-ENABLE TRIO NEEDS, and the reason they are
 * here rather than in `port/code/cache.c`. `src/OSCache.c` declares six `PPC*` accessors at its top
 * and NOT `PPCMthid0`, `PPCSync` or `PPCIsync` - the three bodies spell those as the raw `mfspr
 * HID0` / `sync` / `isync` instructions because MWCC supplied them as builtins. The census over
 * `src/` finds **zero** uses of the three names, so they are the layer's OWN dependency (AP-EZ
 * lesson (ppp)): supplying them moves no link number and would have been invisible without printing
 * them. `PPCMthid0` is the WRITER for the `s_hid0` the model already reads; `PPCSync`/`PPCIsync`
 * are barriers, and on a coherent host a barrier is a COMPILER barrier - they are empty functions
 * rather than macros so the compiler cannot reorder across them. */
void PPCMthid0(u32 v);
void PPCSync(void);
void PPCIsync(void);
u32  PPCMfhid2(void);
void PPCMthid2(u32 v);
u32  PPCMfl2cr(void);
void PPCMtl2cr(u32 v);

/* ---- boot parameters the CW linker script supplied (zero = unset, never invented) ---------- */
void tls_platform_set_guest_stack(u32 addr /*base/top*/, u32 end /*limit*/);
u32  tls_platform_guest_stack_addr(void);
u32  tls_platform_guest_stack_end(void);
void tls_platform_set_guest_sda(u32 sda_base, u32 sda2_base);
u32  tls_platform_guest_r1(void);           /* the modelled guest stack pointer (OSGetStackPointer) */
u32  tls_platform_guest_r2(void);           /* _SDA2_BASE_                                     */
u32  tls_platform_guest_r13(void);          /* _SDA_BASE_                                      */

/* ---- the one deliberate absence, and the halt path ----------------------------------------- */
/* OSPanic is transcribed from src/OSError.c, whose last statement is PPCHalt(). The accepted
 * runner instead PRINTS AND RETURNS (recomp/replacements.c, case 0x805EE160) because the guest
 * reaches CRT abort() 20 times in the accepted 3 520-frame gate and the run must survive; measured,
 * those 20 are `abort()` at LR=0x8022B834, a different symbol, and the accepted gate prints ZERO
 * `[TLS OSPanic]` lines - so the runner's choice is unobservable there and this layer keeps the
 * SDK behaviour by default. `TLS_PLATFORM_PANIC=return` reproduces the runner for a parity run. */
void tls_platform_halt(const char* why) __attribute__((noreturn));
int  tls_platform_panic_returns(void);      /* 1 when TLS_PLATFORM_PANIC=return */
/* The boot harness owns what "halt" means (item (d)); the default prints and exits. */
void tls_platform_set_halt(void (*fn)(const char* why));

/* ---- the alarm queue, exposed for the smoke test and for the boot harness -------------------- */
/* Nothing in this layer walks the queue on a timer: there is no decrementer exception. The
 * accessors exist so a test can prove the ORDERING the decompiled InsertAlarm produces, and so a
 * boot harness can decide what to do about a subsystem that is waiting on an alarm that cannot
 * fire. */
OSAlarm* tls_platform_alarm_head(void);
OSAlarm* tls_platform_alarm_tail(void);
int      tls_platform_alarm_count(void);

/* ---- the SPR accessors the transcribed bodies need (never in the census; see the header) ---- */
void PPCMtdec(u32 val);
u32  PPCMffpscr(void);
void PPCMtfpscr(u32 v);

/* ---- guest DATA the layer reads but does not define (placed by tools/port_defsym.py) --------- */
/* `__OSFpscrEnableBits` is one of the 8 symbols placed from the image's own symbol map
 * (0x8087E770); `__OSErrorTable` is 17 pointers at 0x807CB2B0, i.e. DATA, and defining it here would
 * be the §8 fixed-address model's error rather than its use. */
extern u32 __OSFpscrEnableBits;
extern OSErrorHandler __OSErrorTable[OS_ERROR_MAX];

/* ---- the SDK mutex API (no revolution header declares it; the asm bodies are in src/OSMemory.c) */
void OSInitMutex(OSMutex* mutex);
void OSLockMutex(OSMutex* mutex);
void OSUnlockMutex(OSMutex* mutex);
s32  __OSGetEffectivePriority(OSThread* thread);   /* src/OSThread.c, compiled */

/* ---- the PPCHalt the transcribed OSPanic ends with (defined in tls_platform_ppc.c) ---------- */
void PPCHalt(void);

/* ---- the named guard for part 4, so an unmapped MEM1 is a message and not a fault ----------- */
void tls_platform_require_mem1(const char* who);

/* ---- two byte helpers, because a TU that includes revolution/os.h cannot include <string.h>
 * (include/types.h declares memcpy/memset with a u32 count and MinGW's header uses size_t). ----- */
void tls_platform_zero(void* p, unsigned n);
void tls_platform_copy(void* dst, const void* src, unsigned n);

/* ---- A GUEST POINTER IS 4 BYTES (AP-EY's pass-3 lesson, measured inside this layer) ----------
 * The decompiled OS keeps its current-context pointer at 0x800000D4 and its FPU-context pointer at
 * 0x800000D8, and the natural way to write that is `*(OSContext**)0x800000D8` - which on x86-64
 * reads and writes EIGHT bytes and takes 0x800000DC (the active-thread-queue head) with it. The
 * first smoke-test run of this layer failed two vectors on exactly that, which is AP-EY's
 * `*(T **)p` class (296 sites, 193 reads / 103 writes) reappearing in new code. Every guest word
 * below is 4 bytes, and these two helpers are the only way this layer touches one. */
static inline u32 tls_guest_ld32(u32 addr) { return *(volatile u32*)(uintptr_t)addr; }
static inline void tls_guest_st32(u32 addr, u32 v) { *(volatile u32*)(uintptr_t)addr = v; }
static inline void* tls_guest_ptr(u32 addr) { return (void*)(uintptr_t)addr; }

/* ---- guest DATA the DVD layer writes (name carries the address: 0x807D1030) ----------------- */
extern u32 WaitingQueue_807D1030[];

#ifdef __cplusplus
}
#endif

#endif /* TLS_PLATFORM_H */
