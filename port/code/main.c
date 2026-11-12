/* =============================================================================================
 * 5c.46 AP-GI (BATCH 33): THE GAME'S `main` - 0x80479A18, `size:0x488` = 1 160 B,
 * **290 instructions**, `src/game_event_cutscene_actor.c:463`. Item 0c's last debt.
 *
 * AP-GH measured it, and the number every brief had quoted since AP-GB was FALSE: `main` is 74
 * instructions and 296 bytes SMALLER than `fn_800910D4` (1 456 B / 364), which has already landed.
 * What it costs is MECHANISM, and `tools/port_body_price.py` priced it: 34 `bl` sites to 29 distinct
 * targets (8 already native, 0 in the link's gap, 21 NEITHER), **5 `bctrl` sites**, an
 * **18-register `stmw` frame**, and 15 `.sda21` data addresses (14 unplaced).
 *
 * ADDRESS PROVENANCE (AP-GF's trap (SSSS) is why this is written down):
 *   config/symbols.txt:9971   main = .text:0x80479A18 ; size:0x488
 *   the chunk                 chunk_0285_text1_804781C0.c : 290 instruction(s) in
 *                             [0x80479A18, 0x80479EA0)
 *   the body's EXTENT         0x80479A18 + 1 160 - 4 = 0x80479E9C is the back-edge `b 0x80479A84`
 *                             (`0x4BFFFFE8`), and the function has NO epilogue because it never
 *                             returns.
 *
 * WHAT IT IS. `main` is the game's frame loop, and it is almost entirely a CALL SEQUENCE: two
 * lazily-built globals, the per-frame update chain (animation, fog, items, tasks, archive, home
 * menu), six timebase reads whose 64-bit deltas land in one struct, then a walk of
 * `g_TaskManager`'s 0x14-byte entry array calling each entry's vtable slot. Structure:
 *
 *   prologue           `stwu`, `mflr`, `stw LR`, `stmw r14`                          4 insns
 *   the nine constants                                                               21 insns
 *   two lazy-init arms (each: `lbz`, `extsb.`, two vtable stores, `stb`, a dispatch)   19 insns
 *   the update chain   20 calls, 3 conditionals, 3 indirect dispatches                ~200 insns
 *   the task loop      `for (i = 0; i < *(u32*)g_TaskManager; i++)`                   27 insns
 *   the tail           `if (*(u32*)(r1+0x4c) == 2) *(u32*)(r1+0x4c) = 0;` and the back-edge
 *
 * THE THREE THINGS A RE-DERIVATION GETS WRONG.
 *   (a) THE BODY NEVER RETURNS AND NEVER RESTORES WHAT IT SAVED. There is no `lmw` and no `blr`;
 *       both back-edges (0x80479E90 and 0x80479E9C) jump to 0x80479A84. The 18 words `stmw` writes
 *       are therefore pure OUTPUT, and the frame is the case's instrument and not a scratch area.
 *   (b) THE `stmw` SAVES THE ENTRY REGISTERS, NOT THE BODY'S. All 18 of r14..r31 are still
 *       `__start`'s when 0x80479A24 runs; the first write to any of them is 0x80479A40. Their entry
 *       values are NOT derivable from this body (r14/r15 are `__start`'s two boot arguments -
 *       `or r3, r14, r14` / `or r4, r15, r15` immediately before its `bl main`). **Both models
 *       DECLARE them 0** (AP-GE's precedent for `__init_user`'s saved `r31`), and the case POISONS
 *       the 18 slots, so "the save happened, at these offsets, over this extent" is still a
 *       compared field: a model that saved 17 registers, or started at +0x5c, leaves poison behind
 *       and differs.
 *   (c) `*(u32*)(r1+0x4c)` IS THE FUNCTION'S OWN WORD AND THE BODY IS THE ONLY WRITER OF THE VALUE
 *       IT TESTS. `stw r0, 76(r1)` at 0x80479A4C stores 0 before the loop; nothing in the body
 *       writes 2 there, so the `cmpwi r0, 2` at 0x80479E8C is ALWAYS false and the two-instruction
 *       clear path (0x80479E94..98) is NOT REACHABLE from this body. It is transcribed, cited and
 *       NOT DRIVEN, for the reason trap (MMM) gives: the only way to reach it would be to let
 *       something outside the body write the caller's frame.
 *
 * THE FOUR ARMS THAT ARE DEAD BY CONSTRUCTION, stated rather than papered over:
 *   - `cmpwi r22, 0` (0x80479AC4) and `cmpwi r14, 0` (0x80479B80): r22/r14 are the ADDRESSES of
 *     `fn_80479998` and `perf_recordElapsedTime`, materialised by `lis`/`addi` a few instructions
 *     earlier. A function's address is never 0, so the two `li r0, 0` arms are dead. The decompiler
 *     emitted them because the C source tested a function pointer for null.
 *   - `cmpwi r24, 0` (0x80479E0C): r24 is `li r24, 0` at 0x80479A78 and is never written again, so
 *     the `mem_getAllocSize(0)` call at 0x80479E20 is DEAD. Transcribed anyway (it is a retail
 *     `bl`) and its callee is still a REFERENCE, but no case can execute it.
 *   - the second `bc 12, 2` at 0x80479E4C repeats 0x80479E48's test on the same CR0 with no
 *     intervening CR-writing instruction: the compiler emitted `if (x && x)`.
 *
 * **THE ONE BLOCK THE CASE SET CANNOT DRIVE, AND THE MEASUREMENT THAT SAYS SO.** If a task entry's
 * first word is zero (`lwzx r0, r31, r0` at 0x80479DB0, `cmpwi`, `bc 4, 2` at 0x80479DB8 SKIPS when
 * non-zero), the body runs the 20-instruction block at 0x80479DBC..0x80479E5C - the
 * `strlen(lbl_80775BC8)` / allocate / `strcpy` / `sky_renderStub` initialisation - and then falls
 * into `lwz r4, 0(r15)` at 0x80479E60 with `r4 = *(entry) = 0`, i.e. it executes `lwz r12, 4(0)`:
 * a READ AT FIXED ADDRESS 4. That is what the retail does; on a console it is a wild read, so a
 * real boot's array never holds a zero. **The port would fault at address 4 and the oracle's
 * memory model would return 0**, so the two models cannot agree on that cell and it is NOT DRIVEN
 * (trap (MMM)). Its seven callees - `strlen`, `field_initGridPoints`, `mem_free`,
 * `mem_getAllocSize`, `strcpy`, `sky_renderStub`, `msl_releaseRefCount` - are REFERENCED (so the
 * link's gap grows by them) but EXECUTED by no case. The mutation harness records that as a hole it
 * cannot measure, not as a pass.
 *
 * THE FIVE `bctrl` SITES, and what each one's r12 is:
 *   0x80479AC0  r12 = *(lbl_807C8A98)   - the lazy global's own first word (0x8047A424 when the
 *                                         body built it, a case pointer when the case planted it)
 *   0x80479B38  r12 = *(*(r1+0x38))     - the vtable of the object `fn_80479EA0` returned through
 *                                         its second argument, which is the CALLER'S FRAME - so the
 *                                         callee writes a guest address; the recorder models
 *                                         exactly that, and the frame word is part of the payload
 *   0x80479B7C  r12 = *(lbl_807C8A98)   - again, with the frame temp at r1+0x28
 *   0x80479BF4  r12 = *(*(r1+0x24))     - `fn_8047A158`'s object, same shape
 *   0x80479E70  r12 = *(*(r15)+4)       - the task entry's object's vtable slot 1, `r4 = *(r15)`
 * **r5 AT 0x80479E70 IS NOT SPECIFIED BY THE RETAIL.** The site passes whatever r5 holds and the
 * last retail write to r5 is `lwz r5, 0(r15)` at 0x80479D58 (the struct's first clock word); the
 * callees in between are free to clobber it under the EABI. Both models pass their own `r5` local
 * (tls_guest_call.h's stated contract), so this site's r3/r4/r12 are the case's and its r5 is the
 * model's - declared, and the only register in the body whose value is an artefact of the model.
 *
 * THE FRAME IS MODELLED (AP-FY part 7, third user). `fn_80479EA0`/`fn_8047A158` receive `r1+0x38`
 * and `r1+0x24` as WRITE pointers and the body reads `*(r1+0x38)`/`*(r1+0x24)` back, so a host
 * local truncated to 32 bits is not a guest address. `MAIN_R1_IN` is `TLS_GUEST_CODE_FRAME +
 * 0x4000` = 0x81803000: above every case block (they top out at 0x81723600), above the ROOT's
 * frame (0x817FF000), AP-GG's (0x81802000) and kind 51's (0x81801000) - trap (CCCC). The frame
 * occupies [0x81802F60, 0x81803004]: the `stwu`'s saved SP at -0xa0, the 18 saved GPRs at
 * -0x48..-0x0c, the LR slot at +4.
 *
 * THE LOOP BOUND IS THE HARNESS'S, AND IT IS THE ONLY STATEMENT HERE WITH NO RETAIL WORD. `main`
 * is `for (;;)`; a case that entered it would never return. Both models run `MAIN_ITERS` (2)
 * iterations and stop AT THE BACK-EDGE, and the report prints how many ran (`it=`). Two is not
 * arbitrary: the lazy-init arms test their flag on EVERY iteration, so two iterations drive BOTH
 * "flag clear -> build" and "flag set -> skip" inside every case, for free.
 *
 * THE CLOCK IS THE CASE'S. `OSGetTime` is the platform's model and its virtual clock is now
 * settable with a base AND a step (`tls_platform_set_virtual_clock`), so the six reads per
 * iteration return `base + k*step` on BOTH sides and the three 64-bit deltas are driven arithmetic.
 * Without the step, `subfc`/`subfe` would subtract a value from itself on every case, the deltas
 * would be 0 by construction and the operand ORDER would be unobservable.
 *
 * THE SYMBOL IS NOT NAMED `main`, AND THAT IS A REFUSAL, NOT AN OVERSIGHT. The host CRT owns the
 * identifier `main` and `tools/port_native_link.py`'s generated boot harness DEFINES it (two
 * definitions of `main` do not link, measured in AP-GA's world where the tree already defined
 * `exit`). **No compiled unit in the tree references the guest `main`**: its only caller is the
 * `bl main` at 0x800041B0 inside `__start`, which is an `asm` scaffold with no C body anywhere -
 * so nothing is lost by naming the port's body `guest_main`. What IS lost is `--call main`;
 * `--call guest_main` reaches it, with `MAIN_LR` naming where the retail's return address is.
 * ============================================================================================= */
/* `strlen` and `strcpy` ARE HOST NAMES: the CRT supplies both in the two harnesses and in the
 * native link, and the guest's own byte-loop `strlen` at 0x8069533C is not landed. <string.h> CANNOT
 * BE INCLUDED HERE - the tree's `include/types.h` (reached through tls_platform.h) declares
 * `memset`/`memcpy` with u32 counts and the CRT's prototypes are size_t, which is a CONFLICTING
 * DECLARATION (measured). The two names are therefore declared with the CRT's own signature. */
extern unsigned long long strlen(const char *s);
extern char *strcpy(char *d, const char *s);
#include "tls_platform.h"        /* AP-FY part 7: TLS_GUEST_CODE_FRAME - the modelled r1          */
#include "tls_guest_api.h"
#include "tls_guest_call.h"
#include "tls_be.h"

/* =============================================================================================
 * THE 25 CALLEE DECLARATIONS AND THE 19 DATA EXTERNS LIVE HERE, NOT IN `tls_guest_api.h`, AND THE
 * REASON IS MEASURED. `port_native_link.py` generates `void <name>(void) { halt; }` for every name
 * in the link's gap and compiles that file with `tls_guest_api.h` FORCE-INCLUDED - so a prototype
 * with parameters in the header is a `conflicting types` ERROR on the stub. The first link after
 * `main` landed read 38 such diagnostics. The header is the layer's API (the bodies the port
 * IMPLEMENTS); these twenty-five are bodies it REFERS TO, so they are declared where they are used.
 *
 * THE ARITY AND THE TYPES ARE THE RETAIL'S, read off the call sites: `fn_8004D258` takes SIX
 * argument registers (r3..r8: `fn_8004D258(self, 1, 0, *(r7+0x10), -1, *(r7+0x14))` at
 * 0x80479CD0..D8) and `fn_805A6D14` returns in f1 (its answer is `stfs`'d at 0x80479C2C). Every
 * other callee takes one pointer or two words. `mem_getAllocSize` is NOT here: `port/code/dungeon.c`
 * already defines it, and `tls_guest_api.h` already declares it.
 * ============================================================================================= */
void taskManager_initSystem(void);
void fn_80479EA0(void *ctx, void *out, u32 flag);
void fn_8047A158(void *ctx, void *out, u32 flag);
void fn_805A6BD8(void *p);
f32  fn_805A6D14(void);
void fn_800A5554(void *p);
void atn_Model_updateAnimation(void *p);
void atn_Fog_apply(void *p);
void fn_8004D124(void *p);
void fn_800D2D7C(void *p);
void atn_Task_pause(void *p);
void fn_8044073C(void *p);
void fn_8004D258(void *a, u32 b, u32 c, u32 d, u32 e, u32 f);
void fn_80069E50(void *a, u32 b);
void fn_800BFAC4(void *p);
void fn_80047DCC(void *p);
void fn_800CE6E0(void *p);
void fn_800CECF0(void *p);
void archive_mountCheckStatus(void *p);
void fn_80071D60(void *a, u32 b);
void homeMenu_returnToWiiMenu(void *p);
void *field_initGridPoints(u32 n);
void *mem_free(u32 n);
void msl_releaseRefCount(void *p);
void sky_renderStub(void *p);

/* THE FOUR FUNCTION ADDRESSES `main` MATERIALISES AND NEVER CALLS. They are MACROS and not symbols
 * because in the two harnesses a symbol's address is a HOST address and the two programs would
 * therefore disagree on the word the body stores into its frame and into `lbl_807C8A98`; one shared
 * number is what makes those words comparable. `0x8047A424` is also the `bctrl` target the
 * lazy-init arm installs, so the recorded log depends on it being the same value on both sides. */
#define TLS_MAIN_FN_8047A410  0x8047A410u
#define TLS_MAIN_FN_8047A424  0x8047A424u
#define TLS_MAIN_FN_80479998  0x80479998u
#define TLS_MAIN_FN_PERF      0x804799CCu

/* THE BODY'S OWN STACK FRAME. `stwu r1, -0xa0(r1)` is the first instruction. */
#define MAIN_R1_IN   (TLS_GUEST_CODE_FRAME + 0x4000u)

/* `bl main` is at 0x800041B0 and `__start`'s next instruction is `b exit` at 0x800041B4, so the
 * word the prologue saves is the disc's own return address - DERIVED, not declared 0. */
#define MAIN_LR      0x800041B4u

/* see "THE LOOP BOUND IS THE HARNESS'S". */
#define MAIN_ITERS   2u

/* THE COLLAPSE RULE, APPLIED TWICE MORE THAN A lis/addi PAIR.
 * `lis r19, lbl_807C8A98@ha` at 0x80479A50 makes r19 = 0x807D0000 and SEVEN later accesses use it
 * with a `-30056` displacement; `lis r25, lbl_80775BC8@ha` at 0x80479A7C makes r25 = 0x80770000
 * and two `addi ..., r25, 23496` fold the low half back in. A symbol whose address the port owns
 * collapses to `&lbl_X` (the layer's rule for a `lis`/`addi` pair), so the LOW HALF IS FOLDED INTO
 * THE BASE and the two displaced forms become plain uses of r19/r25. Each site cites its own
 * retail address, so the citation audit still sees every instruction. */
void guest_main(void) {
    u32 r1 = MAIN_R1_IN - 0xA0u;
    u32 r0, r3, r4, r5, r6, r7, r8, r12;
    /* THE 18 CALLEE-SAVED REGISTERS, DECLARED 0 (header note (b)). */
    u32 r14 = 0u, r15 = 0u, r16 = 0u, r17 = 0u, r18 = 0u;
    u32 r19, r20, r21, r22, r23, r24, r25, r26, r27, r28, r29, r30, r31;
    u32 iter = 0u;
    u32 ca, t0;                               /* the subfc/subfe carry chain and its first operand */
    f32 f1;
    u64 now;

    tls_be32_st((void*)(uintptr_t)r1, MAIN_R1_IN);        /* stwu r1, -160(r1)  @0x80479A18 */
    r0 = MAIN_LR;                                         /* mflr r0            @0x80479A1C */
    tls_be32_st((void*)(uintptr_t)(r1 + 0xA4u), r0);      /* stw  r0, 164(r1)   @0x80479A20 */
    /* THE SAVE IS 18 WORDS OF THE ENTRY REGISTERS - all 0 (header note (b)); the case poisons the
     * 18 slots so that the SAVE ITSELF is the compared field. */
    tls_be32_st((void*)(uintptr_t)(r1 + 0x58u), r14);     /* stmw r14, 88(r1)   @0x80479A24 */
    tls_be32_st((void*)(uintptr_t)(r1 + 0x5Cu), r15);
    tls_be32_st((void*)(uintptr_t)(r1 + 0x60u), r16);
    tls_be32_st((void*)(uintptr_t)(r1 + 0x64u), r17);
    tls_be32_st((void*)(uintptr_t)(r1 + 0x68u), r18);
    tls_be32_st((void*)(uintptr_t)(r1 + 0x6Cu), r19);
    tls_be32_st((void*)(uintptr_t)(r1 + 0x70u), r20);
    tls_be32_st((void*)(uintptr_t)(r1 + 0x74u), r21);
    tls_be32_st((void*)(uintptr_t)(r1 + 0x78u), r22);
    tls_be32_st((void*)(uintptr_t)(r1 + 0x7Cu), r23);
    tls_be32_st((void*)(uintptr_t)(r1 + 0x80u), r24);
    tls_be32_st((void*)(uintptr_t)(r1 + 0x84u), r25);
    tls_be32_st((void*)(uintptr_t)(r1 + 0x88u), r26);
    tls_be32_st((void*)(uintptr_t)(r1 + 0x8Cu), r27);
    tls_be32_st((void*)(uintptr_t)(r1 + 0x90u), r28);
    tls_be32_st((void*)(uintptr_t)(r1 + 0x94u), r29);
    tls_be32_st((void*)(uintptr_t)(r1 + 0x98u), r30);
    tls_be32_st((void*)(uintptr_t)(r1 + 0x9Cu), r31);
    taskManager_initSystem();                             /* bl taskManager_initSystem @0x80479A28 */

    /* ---- the nine constants ------------------------------------------------------------------ */
    r20 = TLS_MAIN_FN_8047A410;                           /* lis/addi r20 fn_8047A410 @0x80479A2C @0x80479A68 */
    r21 = TLS_MAIN_FN_8047A424;                           /* lis/addi r21 fn_8047A424 @0x80479A30 @0x80479A6C */
    r23 = (u32)(uintptr_t)&lbl_80775B60;                  /* lis/addi r23 lbl_80775B60 @0x80479A34 @0x80479A54 */
    r29 = (u32)(uintptr_t)&lbl_80775B98;                  /* lis/addi r29 lbl_80775B98 @0x80479A38 @0x80479A5C */
    r30 = (u32)(uintptr_t)&lbl_80775B30;                  /* lis/addi r30 lbl_80775B30 @0x80479A3C @0x80479A60 */
    r22 = TLS_MAIN_FN_80479998;                           /* lis/addi r22 fn_80479998 @0x80479A40 @0x80479A70 */
    r14 = TLS_MAIN_FN_PERF;                               /* lis/addi r14 perf_recordElapsedTime @0x80479A44 @0x80479A74 */
    r0 = 0u;                                              /* li   r0, 0         @0x80479A48 */
    tls_be32_st((void*)(uintptr_t)(r1 + 0x4Cu), r0);      /* stw  r0, 76(r1)    @0x80479A4C */
    r19 = (u32)(uintptr_t)&lbl_807C8A98;                  /* lis r19, lbl_807C8A98@ha @0x80479A50 */
    r27 = r1 + 0x08u;                                     /* addi r27, r1, 8    @0x80479A58 */
    r17 = r1 + 0x18u;                                     /* addi r17, r1, 24   @0x80479A64 */
    r24 = 0u;                                             /* li   r24, 0        @0x80479A78 */
    r25 = (u32)(uintptr_t)&lbl_80775BC8;                  /* lis r25, lbl_80775BC8@ha @0x80479A7C */
    r28 = 1u;                                             /* li   r28, 1        @0x80479A80 */

l_80479A84:
    /* ---- LAZY INIT #1: a two-word vtable at lbl_807C8A98, built once ------------------------- */
    r0 = (u32)*(const u8*)(uintptr_t)&lbl_8087F538;       /* lbz  r0, -24968(r13) @0x80479A84 */
    tls_be32_st((void*)(uintptr_t)(r1 + 0x38u), r24);     /* stw  r24, 56(r1)    @0x80479A88 */
    r0 = (u32)(s32)(s8)(u8)r0;                            /* extsb. r0, r0       @0x80479A8C */
    if (r0 != 0u) goto l_80479AA4;                        /* bc 4,2 (bne)        @0x80479A90 */
    r3 = r19;                                             /* addi r3, r19, -30056 @0x80479A94 */
    tls_be32_st((void*)(uintptr_t)r19, r21);              /* stw  r21, -30056(r19) @0x80479A98 */
    tls_be32_st((void*)(uintptr_t)(r3 + 0x04u), r20);     /* stw  r20, 4(r3)     @0x80479A9C */
    *(u8*)(uintptr_t)&lbl_8087F538 = (u8)r28;             /* stb  r28, -24968(r13) @0x80479AA0 */
l_80479AA4:
    r12 = tls_be32_ld((const void*)(uintptr_t)r19);       /* lwz  r12, -30056(r19) @0x80479AA4 */
    if (r12 == 0u) goto l_80479AC4;                       /* cmpwi r12,0 ; bc 12,2 @0x80479AA8 @0x80479AAC */
    r3 = r1 + 0x3Cu;                                      /* addi r3, r1, 60     @0x80479AB0 */
    r5 = 1u;                                              /* li   r5, 1          @0x80479AB4 */
    r4 = r3;                                              /* or   r4, r3, r3     @0x80479AB8 */
    (void)tls_guest_call5(r12, r3, r4, r5, 0u, 0u);       /* mtctr r12 ; bctrl   @0x80479ABC @0x80479AC0 */
l_80479AC4:
    r0 = 0u;                                              /* li   r0, 0          @0x80479AC4 (cmpwi) */
    if (r22 != 0u) {                                      /* cmpwi r22, 0 ; bc 12,2 @0x80479AC4 @0x80479AC8 */
        tls_be32_st((void*)(uintptr_t)(r1 + 0x3Cu), r22); /* stw  r22, 60(r1)    @0x80479ACC */
        r0 = 1u;                                          /* li   r0, 1          @0x80479AD0 */
    }
    /* `b 0x80479ADC` @0x80479AD4; the `else` arm is `li r0, 0` @0x80479AD8. */
    if (r0 == 0u) goto l_80479AF0;                        /* cmpwi r0,0 ; bc 12,2 @0x80479ADC @0x80479AE0 */
    r3 = r19;                                             /* addi r3, r19, -30056 @0x80479AE4 */
    tls_be32_st((void*)(uintptr_t)(r1 + 0x38u), r3);      /* stw  r3, 56(r1)     @0x80479AE8 */
    goto l_80479AF4;                                      /* b 0x80479AF4        @0x80479AEC */
l_80479AF0:
    tls_be32_st((void*)(uintptr_t)(r1 + 0x38u), r24);     /* stw  r24, 56(r1)    @0x80479AF0 */
l_80479AF4:
    r3 = tls_be32_ld(&lbl_8087EFB4);                      /* lwz  r3, -26380(r13) @0x80479AF4 */
    r4 = r1 + 0x38u;                                      /* addi r4, r1, 56     @0x80479AF8 */
    r5 = 0u;                                              /* li   r5, 0          @0x80479AFC */
    fn_80479EA0((void*)(uintptr_t)r3, (void*)(uintptr_t)r4, r5);   /* bl fn_80479EA0 @0x80479B00 */
    r0 = r1 + 0x38u;                                      /* addic. r0, r1, 56   @0x80479B04 */
    if (r0 == 0u) goto l_80479B40;                        /* bc 12,2             @0x80479B08 */
    r3 = tls_be32_ld((const void*)(uintptr_t)(r1 + 0x38u));   /* lwz r3, 56(r1)  @0x80479B0C */
    if (r3 == 0u) goto l_80479B40;                        /* cmpwi r3,0 ; bc 12,2 @0x80479B10 @0x80479B14 */
    r12 = tls_be32_ld((const void*)(uintptr_t)r3);        /* lwz  r12, 0(r3)     @0x80479B18 */
    if (r12 == 0u) goto l_80479B3C;                       /* cmpwi r12,0 ; bc 12,2 @0x80479B1C @0x80479B20 */
    r3 = r0;                                              /* or   r3, r0, r0     @0x80479B24 */
    r5 = 1u;                                              /* li   r5, 1          @0x80479B28 */
    r3 = r3 + 0x04u;                                      /* addi r3, r3, 4      @0x80479B2C */
    r4 = r3;                                              /* or   r4, r3, r3     @0x80479B30 */
    (void)tls_guest_call5(r12, r3, r4, r5, 0u, 0u);       /* mtctr r12 ; bctrl   @0x80479B34 @0x80479B38 */
l_80479B3C:
    tls_be32_st((void*)(uintptr_t)(r1 + 0x38u), r24);     /* stw  r24, 56(r1)    @0x80479B3C */

l_80479B40:
    /* ---- LAZY INIT #2: the same two words, a second flag read and a second dispatch ----------- */
    r0 = (u32)*(const u8*)(uintptr_t)&lbl_8087F538;       /* lbz  r0, -24968(r13) @0x80479B40 */
    tls_be32_st((void*)(uintptr_t)(r1 + 0x24u), r24);     /* stw  r24, 36(r1)    @0x80479B44 */
    r0 = (u32)(s32)(s8)(u8)r0;                            /* extsb. r0, r0       @0x80479B48 */
    if (r0 != 0u) goto l_80479B60;                        /* bc 4,2 (bne)        @0x80479B4C */
    r3 = r19;                                             /* addi r3, r19, -30056 @0x80479B50 */
    tls_be32_st((void*)(uintptr_t)r19, r21);              /* stw  r21, -30056(r19) @0x80479B54 */
    tls_be32_st((void*)(uintptr_t)(r3 + 0x04u), r20);     /* stw  r20, 4(r3)     @0x80479B58 */
    *(u8*)(uintptr_t)&lbl_8087F538 = (u8)r28;             /* stb  r28, -24968(r13) @0x80479B5C */
l_80479B60:
    r12 = tls_be32_ld((const void*)(uintptr_t)r19);       /* lwz  r12, -30056(r19) @0x80479B60 */
    if (r12 == 0u) goto l_80479B80;                       /* cmpwi r12,0 ; bc 12,2 @0x80479B64 @0x80479B68 */
    r3 = r1 + 0x28u;                                      /* addi r3, r1, 40     @0x80479B6C */
    r5 = 1u;                                              /* li   r5, 1          @0x80479B70 */
    r4 = r3;                                              /* or   r4, r3, r3     @0x80479B74 */
    (void)tls_guest_call5(r12, r3, r4, r5, 0u, 0u);       /* mtctr r12 ; bctrl   @0x80479B78 @0x80479B7C */
l_80479B80:
    r0 = 0u;                                              /* li   r0, 0          @0x80479B94 */
    if (r14 != 0u) {                                      /* cmpwi r14,0 @0x80479B80 ; bc 12,2 @0x80479B84 */
        tls_be32_st((void*)(uintptr_t)(r1 + 0x28u), r14); /* stw  r14, 40(r1)    @0x80479B88 */
        r0 = 1u;                                          /* li   r0, 1          @0x80479B8C */
        /* `b 0x80479BB0` @0x80479B90 - the if-arm skips the else, which IS the `l_80479BAC` label */
    }
    if (r0 == 0u) goto l_80479BAC;                        /* cmpwi r0,0 ; bc 12,2 @0x80479B98 @0x80479B9C */
    r3 = r19;                                             /* addi r3, r19, -30056 @0x80479BA0 */
    tls_be32_st((void*)(uintptr_t)(r1 + 0x24u), r3);      /* stw  r3, 36(r1)     @0x80479BA4 */
    goto l_80479BB0;                                      /* b 0x80479BB0        @0x80479BA8 */
l_80479BAC:
    tls_be32_st((void*)(uintptr_t)(r1 + 0x24u), r24);     /* stw  r24, 36(r1)    @0x80479BAC */
l_80479BB0:
    r3 = tls_be32_ld(&lbl_8087EFB4);                      /* lwz  r3, -26380(r13) @0x80479BB0 */
    r4 = r1 + 0x24u;                                      /* addi r4, r1, 36     @0x80479BB4 */
    r5 = 0u;                                              /* li   r5, 0          @0x80479BB8 */
    fn_8047A158((void*)(uintptr_t)r3, (void*)(uintptr_t)r4, r5);   /* bl fn_8047A158 @0x80479BBC */
    r0 = r1 + 0x24u;                                      /* addic. r0, r1, 36   @0x80479BC0 */
    if (r0 == 0u) goto l_80479BFC;                        /* bc 12,2             @0x80479BC4 */
    r3 = tls_be32_ld((const void*)(uintptr_t)(r1 + 0x24u));   /* lwz r3, 36(r1)  @0x80479BC8 */
    if (r3 == 0u) goto l_80479BFC;                        /* cmpwi r3,0 ; bc 12,2 @0x80479BCC @0x80479BD0 */
    r12 = tls_be32_ld((const void*)(uintptr_t)r3);        /* lwz  r12, 0(r3)     @0x80479BD4 */
    if (r12 == 0u) goto l_80479BF8;                       /* cmpwi r12,0 ; bc 12,2 @0x80479BD8 @0x80479BDC */
    r3 = r0;                                              /* or   r3, r0, r0     @0x80479BE0 */
    r5 = 1u;                                              /* li   r5, 1          @0x80479BE4 */
    r3 = r3 + 0x04u;                                      /* addi r3, r3, 4      @0x80479BE8 */
    r4 = r3;                                              /* or   r4, r3, r3     @0x80479BEC */
    (void)tls_guest_call5(r12, r3, r4, r5, 0u, 0u);       /* mtctr r12 ; bctrl   @0x80479BF0 @0x80479BF4 */
l_80479BF8:
    tls_be32_st((void*)(uintptr_t)(r1 + 0x24u), r24);     /* stw  r24, 36(r1)    @0x80479BF8 */

    /* ---- the update chain: six clock reads, six 64-bit deltas, 20 calls ----------------------- */
l_80479BFC:
    r3 = tls_be32_ld(&lbl_8087F534);                      /* lwz  r3, -24972(r13) @0x80479BFC */
    fn_805A6BD8((void*)(uintptr_t)r3);                    /* bl   fn_805A6BD8    @0x80479C00 */
    r15 = tls_be32_ld(&lbl_8087F534);                     /* lwz  r15, -24972(r13) @0x80479C04 */
    now = OSGetTime();                                    /* bl   OSGetTime      @0x80479C08 */
    r4 = (u32)(now & 0xFFFFFFFFu);
    r3 = (u32)(now >> 32);
    tls_be32_st((void*)(uintptr_t)(r15 + 0x04u), r4);     /* stw  r4, 4(r15)     @0x80479C0C */
    tls_be32_st((void*)(uintptr_t)r15, r3);               /* stw  r3, 0(r15)     @0x80479C10 */
    r0 = tls_be32_ld(&lbl_8087F540);                      /* lwz  r0, -24960(r13) @0x80479C14 */
    if (r0 == 0u) goto l_80479C30;                        /* cmpwi r0,0 ; bc 12,2 @0x80479C18 @0x80479C1C */
    r3 = tls_be32_ld(&lbl_8087F534);                      /* lwz  r3, -24972(r13) @0x80479C20 */
    f1 = fn_805A6D14();                                   /* bl   fn_805A6D14    @0x80479C24 */
    r3 = tls_be32_ld(&lbl_8087F540);                      /* lwz  r3, -24960(r13) @0x80479C28 */
    tls_bef32_st((void*)(uintptr_t)(r3 + 0x1EB4u), f1);   /* stfs f1, 7860(r3)   @0x80479C2C */
l_80479C30:
    r3 = tls_be32_ld(&lbl_8087EF70);                      /* lwz  r3, -26448(r13) @0x80479C30 */
    fn_800A5554((void*)(uintptr_t)r3);                    /* bl   fn_800A5554    @0x80479C34 */
    r3 = tls_be32_ld(&lbl_8087EFB4);                      /* lwz  r3, -26380(r13) @0x80479C38 */
    atn_Model_updateAnimation((void*)(uintptr_t)r3);      /* bl atn_Model_updateAnimation @0x80479C3C */
    r15 = tls_be32_ld(&lbl_8087F534);                     /* lwz  r15, -24972(r13) @0x80479C40 */
    now = OSGetTime();                                    /* bl   OSGetTime      @0x80479C44 */
    r4 = (u32)(now & 0xFFFFFFFFu);
    r3 = (u32)(now >> 32);
    tls_be32_st((void*)(uintptr_t)(r15 + 0x1Cu), r4);     /* stw  r4, 28(r15)    @0x80479C48 */
    tls_be32_st((void*)(uintptr_t)(r15 + 0x18u), r3);     /* stw  r3, 24(r15)    @0x80479C4C */
    r3 = tls_be32_ld(&lbl_8087F4E8);                      /* lwz  r3, -25048(r13) @0x80479C50 */
    r0 = tls_be32_ld((const void*)(uintptr_t)(r3 + 0x84u));    /* lwz r0, 132(r3) @0x80479C54 */
    if (r0 == 1u) goto l_80479C70;                        /* cmpwi r0,1 ; bc 12,2 @0x80479C58 @0x80479C5C */
    r3 = tls_be32_ld(&lbl_8087F530);                      /* lwz  r3, -24976(r13) @0x80479C60 */
    atn_Fog_apply((void*)(uintptr_t)r3);                  /* bl   atn_Fog_apply  @0x80479C64 */
    r3 = tls_be32_ld(&lbl_8087EE98);                      /* lwz  r3, -26664(r13) @0x80479C68 */
    fn_8004D124((void*)(uintptr_t)r3);                    /* bl   fn_8004D124    @0x80479C6C */
l_80479C70:
    r15 = tls_be32_ld(&lbl_8087F534);                     /* lwz  r15, -24972(r13) @0x80479C70 */
    now = OSGetTime();                                    /* bl   OSGetTime      @0x80479C74 */
    r4 = (u32)(now & 0xFFFFFFFFu);
    r3 = (u32)(now >> 32);
    tls_be32_st((void*)(uintptr_t)(r15 + 0x24u), r4);     /* stw  r4, 36(r15)    @0x80479C78 */
    tls_be32_st((void*)(uintptr_t)(r15 + 0x20u), r3);     /* stw  r3, 32(r15)    @0x80479C7C */
    r0 = tls_be32_ld((const void*)(uintptr_t)(r15 + 0x1Cu));   /* lwz r0, 28(r15) @0x80479C80 */
    r5 = tls_be32_ld((const void*)(uintptr_t)(r15 + 0x18u));   /* lwz r5, 24(r15) @0x80479C84 */
    /* `subfc r0, r0, r4` THEN `subfe r0, r5, r3`: a 64-bit (hi,lo) subtraction. Subfc's CA is the
     * NOT-BORROW flag and subfe consumes its complement, so the pair is written with explicit
     * 32-bit borrow arithmetic - a C `-` does not produce the flag. */
    t0 = r0;
    r0 = r4 - t0;                                         /* subfc r0, r0, r4    @0x80479C88 */
    ca = (r4 >= t0) ? 1u : 0u;
    tls_be32_st((void*)(uintptr_t)(r15 + 0x2Cu), r0);     /* stw  r0, 44(r15)    @0x80479C8C */
    r0 = r3 - r5 - (ca ^ 1u);                             /* subfe r0, r5, r3    @0x80479C90 */
    tls_be32_st((void*)(uintptr_t)(r15 + 0x28u), r0);     /* stw  r0, 40(r15)    @0x80479C94 */
    r3 = tls_be32_ld(&lbl_8087F530);                      /* lwz  r3, -24976(r13) @0x80479C98 */
    fn_800D2D7C((void*)(uintptr_t)r3);                    /* bl   fn_800D2D7C    @0x80479C9C */
    r3 = tls_be32_ld(&lbl_8087F530);                      /* lwz  r3, -24976(r13) @0x80479CA0 */
    atn_Task_pause((void*)(uintptr_t)r3);                 /* bl   atn_Task_pause @0x80479CA4 */
    r3 = tls_be32_ld(&lbl_8087F4E8);                      /* lwz  r3, -25048(r13) @0x80479CA8 */
    fn_8044073C((void*)(uintptr_t)r3);                    /* bl   fn_8044073C    @0x80479CAC */
    r7 = tls_be32_ld(&lbl_8087F0A8);                      /* lwz  r7, -26136(r13) @0x80479CB0 */
    r0 = tls_be32_ld((const void*)(uintptr_t)(r7 + 0x08u));    /* lwz r0, 8(r7)  @0x80479CB4 */
    if (r0 == 0u) goto l_80479CDC;                        /* cmpwi r0,0 ; bc 12,2 @0x80479CB8 @0x80479CBC */
    r3 = tls_be32_ld(&lbl_8087EE98);                      /* lwz  r3, -26664(r13) @0x80479CC0 */
    r4 = 1u;                                              /* li   r4, 1          @0x80479CC4 */
    r6 = tls_be32_ld((const void*)(uintptr_t)(r7 + 0x10u));    /* lwz r6, 16(r7) @0x80479CC8 */
    r5 = 0u;                                              /* li   r5, 0          @0x80479CCC */
    r8 = tls_be32_ld((const void*)(uintptr_t)(r7 + 0x14u));    /* lwz r8, 20(r7) @0x80479CD0 */
    r7 = 0xFFFFFFFFu;                                     /* li   r7, -1         @0x80479CD4 */
    fn_8004D258((void*)(uintptr_t)r3, r4, r5, r6, r7, r8); /* bl  fn_8004D258    @0x80479CD8 */
l_80479CDC:
    r4 = tls_be32_ld(&lbl_8087F0A8);                      /* lwz  r4, -26136(r13) @0x80479CDC */
    r3 = tls_be32_ld(&lbl_8087EEB8);                      /* lwz  r3, -26632(r13) @0x80479CE0 */
    r4 = tls_be32_ld((const void*)(uintptr_t)(r4 + 0x4Cu));    /* lwz r4, 76(r4) @0x80479CE4 */
    fn_80069E50((void*)(uintptr_t)r3, r4);                /* bl   fn_80069E50    @0x80479CE8 */
    r3 = tls_be32_ld(&lbl_8087EFB4);                      /* lwz  r3, -26380(r13) @0x80479CEC */
    fn_800BFAC4((void*)(uintptr_t)r3);                    /* bl   fn_800BFAC4    @0x80479CF0 */
    r15 = tls_be32_ld(&lbl_8087F534);                     /* lwz  r15, -24972(r13) @0x80479CF4 */
    now = OSGetTime();                                    /* bl   OSGetTime      @0x80479CF8 */
    r4 = (u32)(now & 0xFFFFFFFFu);
    r3 = (u32)(now >> 32);
    tls_be32_st((void*)(uintptr_t)(r15 + 0x4Cu), r4);     /* stw  r4, 76(r15)    @0x80479CFC */
    tls_be32_st((void*)(uintptr_t)(r15 + 0x48u), r3);     /* stw  r3, 72(r15)    @0x80479D00 */
    r3 = tls_be32_ld(&lbl_8087EE90);                      /* lwz  r3, -26672(r13) @0x80479D04 */
    fn_80047DCC((void*)(uintptr_t)r3);                    /* bl   fn_80047DCC    @0x80479D08 */
    r3 = tls_be32_ld(&lbl_8087EFE8);                      /* lwz  r3, -26328(r13) @0x80479D0C */
    fn_800CE6E0((void*)(uintptr_t)r3);                    /* bl   fn_800CE6E0    @0x80479D10 */
    r3 = tls_be32_ld(&lbl_8087EFE8);                      /* lwz  r3, -26328(r13) @0x80479D14 */
    fn_800CECF0((void*)(uintptr_t)r3);                    /* bl   fn_800CECF0    @0x80479D18 */
    r15 = tls_be32_ld(&lbl_8087F534);                     /* lwz  r15, -24972(r13) @0x80479D1C */
    now = OSGetTime();                                    /* bl   OSGetTime      @0x80479D20 */
    r4 = (u32)(now & 0xFFFFFFFFu);
    r3 = (u32)(now >> 32);
    tls_be32_st((void*)(uintptr_t)(r15 + 0x54u), r4);     /* stw  r4, 84(r15)    @0x80479D24 */
    tls_be32_st((void*)(uintptr_t)(r15 + 0x50u), r3);     /* stw  r3, 80(r15)    @0x80479D28 */
    t0 = tls_be32_ld((const void*)(uintptr_t)(r15 + 0x4Cu));   /* lwz r0, 76(r15) @0x80479D2C */
    r5 = tls_be32_ld((const void*)(uintptr_t)(r15 + 0x48u));   /* lwz r5, 72(r15) @0x80479D30 */
    r0 = r4 - t0;                                         /* subfc r0, r0, r4    @0x80479D34 */
    ca = (r4 >= t0) ? 1u : 0u;
    tls_be32_st((void*)(uintptr_t)(r15 + 0x5Cu), r0);     /* stw  r0, 92(r15)    @0x80479D38 */
    r0 = r3 - r5 - (ca ^ 1u);                             /* subfe r0, r5, r3    @0x80479D3C */
    tls_be32_st((void*)(uintptr_t)(r15 + 0x58u), r0);     /* stw  r0, 88(r15)    @0x80479D40 */
    r15 = tls_be32_ld(&lbl_8087F534);                     /* lwz  r15, -24972(r13) @0x80479D44 */
    now = OSGetTime();                                    /* bl   OSGetTime      @0x80479D48 */
    r4 = (u32)(now & 0xFFFFFFFFu);
    r3 = (u32)(now >> 32);
    tls_be32_st((void*)(uintptr_t)(r15 + 0x0Cu), r4);     /* stw  r4, 12(r15)    @0x80479D4C */
    tls_be32_st((void*)(uintptr_t)(r15 + 0x08u), r3);     /* stw  r3, 8(r15)     @0x80479D50 */
    t0 = tls_be32_ld((const void*)(uintptr_t)(r15 + 0x04u));   /* lwz r0, 4(r15)  @0x80479D54 */
    r5 = tls_be32_ld((const void*)(uintptr_t)r15);        /* lwz  r5, 0(r15)     @0x80479D58 */
    r0 = r4 - t0;                                         /* subfc r0, r0, r4    @0x80479D5C */
    ca = (r4 >= t0) ? 1u : 0u;
    tls_be32_st((void*)(uintptr_t)(r15 + 0x14u), r0);     /* stw  r0, 20(r15)    @0x80479D60 */
    r0 = r3 - r5 - (ca ^ 1u);                             /* subfe r0, r5, r3    @0x80479D64 */
    tls_be32_st((void*)(uintptr_t)(r15 + 0x10u), r0);     /* stw  r0, 16(r15)    @0x80479D68 */
    r3 = tls_be32_ld(&lbl_8087F534);                      /* lwz  r3, -24972(r13) @0x80479D6C */
    archive_mountCheckStatus((void*)(uintptr_t)r3);       /* bl archive_mountCheckStatus @0x80479D70 */
    r4 = tls_be32_ld(&lbl_8087F0A8);                      /* lwz  r4, -26136(r13) @0x80479D74 */
    r3 = tls_be32_ld(&lbl_8087EEE0);                      /* lwz  r3, -26592(r13) @0x80479D78 */
    r4 = tls_be32_ld((const void*)(uintptr_t)(r4 + 0x30u));    /* lwz r4, 48(r4) @0x80479D7C */
    r0 = r4 - 30u;                                        /* addi r0, r4, -30    @0x80479D80 */
    r0 = __cntlzw(r0);                                    /* cntlzw r0, r0       @0x80479D84 */
    r4 = r0 >> 5;                                         /* rlwinm r4,r0,27,5,31 @0x80479D88 */
    fn_80071D60((void*)(uintptr_t)r3, r4);                /* bl   fn_80071D60    @0x80479D8C */
    r3 = tls_be32_ld(&lbl_8087F9A0);                      /* lwz  r3, -23840(r13) @0x80479D90 */
    homeMenu_returnToWiiMenu((void*)(uintptr_t)r3);       /* bl homeMenu_returnToWiiMenu @0x80479D94 */

    /* ---- THE TASK LOOP: `for (i = 0; i < *(u32*)g_TaskManager; i++)`, entries of 0x14 --------- */
    r18 = tls_be32_ld(&lbl_8087EE94);                     /* lwz  r18, -26668(r13) @0x80479D98 */
    r16 = 0u;                                             /* li   r16, 0         @0x80479D9C */
    r31 = 0u;                                             /* li   r31, 0         @0x80479DA0 */
    goto l_80479E7C;                                      /* b    0x80479E7C     @0x80479DA4 */
l_80479DA8:
    r0 = tls_be32_ld((const void*)(uintptr_t)(r18 + 0x08u));   /* lwz r0, 8(r18)  @0x80479DA8 */
    r15 = r0 + r31;                                       /* add  r15, r0, r31   @0x80479DAC */
    r0 = tls_be32_ld((const void*)(uintptr_t)(r31 + r0)); /* lwzx r0, r31, r0    @0x80479DB0 */
    if (r0 != 0u) goto l_80479E60;                        /* cmpwi r0,0 ; bc 4,2 @0x80479DB4 @0x80479DB8 */
    /* THE BLOCK THE CASE SET CANNOT DRIVE (header note). Transcribed, cited, NOT REACHED. */
    tls_be32_st((void*)(uintptr_t)(r1 + 0x18u), r23);     /* stw  r23, 24(r1)    @0x80479DBC */
    r3 = r25;                                             /* addi r3, r25, 23496 @0x80479DC0 */
    *(u8*)(uintptr_t)(r1 + 0x08u) = (u8)r24;              /* stb  r24, 8(r1)     @0x80479DC4 */
    r3 = (u32)strlen((const char*)(uintptr_t)r3);         /* bl   strlen         @0x80479DC8 */
    r3 = r3 + 1u;                                         /* addi r3, r3, 1      @0x80479DCC */
    r0 = r3 << 1;                                         /* rlwinm r0,r3,1,0,30 @0x80479DD0 */
    r3 = r0 - r3;                                         /* subf r3, r3, r0     @0x80479DD4 */
    r3 = (u32)(uintptr_t)field_initGridPoints(r3);        /* bl field_initGridPoints @0x80479DD8 */
    tls_be32_st((void*)(uintptr_t)(r1 + 0x1Cu), r3);      /* stw  r3, 28(r1)     @0x80479DDC */
    r26 = r3;                                             /* or   r26, r3, r3    @0x80479DE0 */
    tls_be32_st((void*)(uintptr_t)(r1 + 0x10u), r3);      /* stw  r3, 16(r1)     @0x80479DE4 */
    r3 = 16u;                                             /* li   r3, 16         @0x80479DE8 */
    tls_be32_st((void*)(uintptr_t)(r1 + 0x14u), r27);     /* stw  r27, 20(r1)    @0x80479DEC */
    r3 = (u32)(uintptr_t)mem_free(r3);                    /* bl   mem_free       @0x80479DF0 */
    if (r3 == 0u) goto l_80479E0C;                        /* cmpwi r3,0 ; bc 12,2 @0x80479DF4 @0x80479DF8 */
    tls_be32_st((void*)(uintptr_t)(r3 + 0x04u), r28);     /* stw  r28, 4(r3)     @0x80479DFC */
    tls_be32_st((void*)(uintptr_t)(r3 + 0x08u), r28);     /* stw  r28, 8(r3)     @0x80479E00 */
    tls_be32_st((void*)(uintptr_t)r3, r29);               /* stw  r29, 0(r3)     @0x80479E04 */
    tls_be32_st((void*)(uintptr_t)(r3 + 0x0Cu), r26);     /* stw  r26, 12(r3)    @0x80479E08 */
l_80479E0C:
    /* `cmpwi r24, 0` @0x80479E0C - and r24 is 0 for ever, so the call below is DEAD. */
    tls_be32_st((void*)(uintptr_t)(r1 + 0x20u), r3);      /* stw  r3, 32(r1)     @0x80479E10 */
    tls_be32_st((void*)(uintptr_t)(r1 + 0x10u), r24);     /* stw  r24, 16(r1)    @0x80479E14 */
    if (r24 == 0u) goto l_80479E24;                       /* bc 12,2             @0x80479E18 */
    r3 = 0u;                                              /* li   r3, 0          @0x80479E1C */
    mem_getAllocSize((void*)(uintptr_t)r3);               /* bl mem_getAllocSize @0x80479E20 */
l_80479E24:
    r3 = tls_be32_ld((const void*)(uintptr_t)(r1 + 0x1Cu));    /* lwz r3, 28(r1) @0x80479E24 */
    r4 = r25;                                             /* addi r4, r25, 23496 @0x80479E28 */
    (void)strcpy((char*)(uintptr_t)r3, (const char*)(uintptr_t)r4);   /* bl strcpy @0x80479E2C */
    tls_be32_st((void*)(uintptr_t)(r1 + 0x18u), r30);     /* stw  r30, 24(r1)    @0x80479E30 */
    r3 = r1 + 0x18u;                                      /* addi r3, r1, 24     @0x80479E34 */
    sky_renderStub((void*)(uintptr_t)r3);                 /* bl   sky_renderStub @0x80479E38 */
    if (r17 == 0u) goto l_80479E60;                       /* cmpwi r17,0 ; bc 12,2 @0x80479E3C @0x80479E40 */
    r3 = r17 + 0x04u;                                     /* addic. r3, r17, 4   @0x80479E44 */
    if (r3 == 0u) goto l_80479E60;                        /* bc 12,2             @0x80479E48 */
    if (r3 == 0u) goto l_80479E60;                        /* bc 12,2 (same CR0)  @0x80479E4C */
    r3 = tls_be32_ld((const void*)(uintptr_t)(r3 + 0x04u));    /* lwz r3, 4(r3)  @0x80479E50 */
    if (r3 == 0u) goto l_80479E60;                        /* cmpwi r3,0 ; bc 12,2 @0x80479E54 @0x80479E58 */
    msl_releaseRefCount((void*)(uintptr_t)r3);            /* bl msl_releaseRefCount @0x80479E5C */
l_80479E60:
    r4 = tls_be32_ld((const void*)(uintptr_t)r15);        /* lwz  r4, 0(r15)     @0x80479E60 */
    r3 = r15 + 0x04u;                                     /* addi r3, r15, 4     @0x80479E64 */
    r12 = tls_be32_ld((const void*)(uintptr_t)(r4 + 0x04u));   /* lwz r12, 4(r4) @0x80479E68 */
    (void)tls_guest_call5(r12, r3, r4, r5, 0u, 0u);       /* mtctr r12 ; bctrl   @0x80479E6C @0x80479E70 */
    r16 = r16 + 1u;                                       /* addi r16, r16, 1    @0x80479E74 */
    r31 = r31 + 20u;                                      /* addi r31, r31, 20   @0x80479E78 */
l_80479E7C:
    r0 = tls_be32_ld((const void*)(uintptr_t)r18);        /* lwz  r0, 0(r18)     @0x80479E7C */
    if (r16 < r0) goto l_80479DA8;                        /* cmplw r16,r0 ; bc 12,0 @0x80479E80 @0x80479E84 */
    r0 = tls_be32_ld((const void*)(uintptr_t)(r1 + 0x4Cu));    /* lwz r0, 76(r1) @0x80479E88 */
    if (r0 == 2u) {                                       /* cmpwi r0,2 ; bc 4,2 @0x80479E8C @0x80479E90 */
        r0 = 0u;                                          /* li   r0, 0          @0x80479E94 */
        tls_be32_st((void*)(uintptr_t)(r1 + 0x4Cu), r0);  /* stw  r0, 76(r1)     @0x80479E98 */
    }
    /* THE BACK-EDGE @0x80479E9C, AND THE HARNESS'S ONE STATEMENT WITH NO RETAIL WORD: `main` is
     * `for (;;)`, so the model runs MAIN_ITERS iterations and stops HERE. */
    if (++iter >= MAIN_ITERS) return;
    goto l_80479A84;
}
