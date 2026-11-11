/* REVIVED FROM port/decompiled/HOLD.txt (5c.46 AP-DE). The hold's reason was "NON-RAM-STORE: writes
 * 0xE00001A0 through a data-dependent pointer" - the table it fills is staged in Gekko's LOCKED L1
 * scratchpad, which the store journal used to classify as MMIO. The scratchpad is a host buffer the
 * runner owns (g_locked_cache), so the journal now covers it as a third region and the function's
 * stores are rolled back and compared like RAM. The body below was already a register-level
 * transliteration; every instruction was re-read against the plan before the row was enabled, with the
 * `bc` polarities (BO=12 -> branch if the bit is SET, BO=4 -> if it is CLEAR) and the staged-double
 * layout (0x43300000 at the LOW offset, the xor'd word at +4) checked one by one. It is a LEAF with
 * one loop and no calls, so it is a WHOLE-FUNCTION body and its loop yields are the oracle's guard.
 *//* Port of fn_800B543C (0x800B543C, 236 B, game_sprite.c) - the interpolated-coordinate fill: it
 * writes up to 32 ints into a table, each r4 + (int)(step * (i - r5)) for i in [lo, min(r7,32)),
 * where step = (f32)(r6-r4) / (f32)(r7-r5). 62 instructions, one loop, no calls.
 *
 * WHAT IT DOES, read off the assembly (src/game_sprite.c:1537):
 *
 *   if (r7 == r5) return;                  subf. r11, r5, r7 ; beq -> the whole body is skipped
 *   f1 = (f32)(s32)(r6 - r4)               the 0x4330 / xoris 0x8000 / lfd / fsubs idiom
 *   f0 = (f32)(s32)(r7 - r5)               same idiom on the other difference
 *   f2 = f1 / f0                           fdivs -> one rounding to single
 *   lo = r5 + r9; if ((s32)lo < 0) lo = 0; add r9,r5,r9 ; srawi 31 ; andc  (clamp low, not high)
 *   hi = (s32)r7 < 0x20 ? r7 : 0x20        cmpwi r7, 0x20 ; mr r9, r7
 *   for (i = lo; (s32)i < (s32)hi; i++) {  mtctr hi-lo + a cmpw/bge guard
 *       if ((u32)i > 0x1F) continue;       cmplwi r11, 0x1f ; bgt  (dead in practice: i < hi <= 32)
 *       v = (s32)trunc(f2 * (f32)(s32)(i - r5));      fsubs / fmuls / fctiwz / stfd + lwz
 *       *(u32*)(*(u32*)(self+0x28) + i*8 + (r8 == 0 ? 4 : 0)) = r4 + v;   stw / stwx
 *   }
 *
 * THE INT->FLOAT IDIOM IS EXACT, NOT A PRECISION TRAP. `lis r10,0x4330 / xoris r0,x,0x8000` builds
 * the double 2^52 + (x ^ 2^31) and the `fsubs` subtracts the eight-byte guest constant at
 * lbl_80732E28 (.rodata, a double), giving exactly the SIGNED value of x - the double subtraction is
 * exact (the operands have at most 53 significant bits and the difference is the integer itself), so
 * `fsubs` is just one rounding of it to single: `(f32)(s32)x`. The port runs the same three steps and
 * READS THE CONSTANT FROM GUEST MEMORY rather than assuming it is 2^52 + 2^31, so the identity holds
 * whatever the program put there. No FP environment, no bit games.
 *
 * The one instruction that is NOT a C cast is `fctiwz`, which saturates: NaN -> 0x80000000,
 * >= 2^31 -> 0x7FFFFFFF, < -2^31 -> 0x80000000, otherwise the truncated integer (cpu.c: ppc_fctiw).
 * C's `(s32)float` is undefined out of range, so tls_fctiwz() reproduces the hardware result.
 *
 * NOT MODELLED: the FPSCR exception/flag side effects of fsubs/fdivs/fctiwz (rule 7: no FP
 * environment), and the FPSCR update itself is invisible to the gate, which compares the stores and
 * (void return) nothing else. A NaN `step` (only when r7 == r5, which returns early, or when the
 * numerator is 0/0 - i.e. r6 == r4 with r7 != r5) reaches fctiwz as 0x80000000, exactly as above.
 *
 * ARGS: r3 self, r4 value base, r5 index base, r6 value end, r7 index end, r8 half selector,
 * r9 index bias - every one of them is read before it is written. RET: void - r3 is never written.
 */
// PORT-ROW: 0x800B543C  tls_native_fn_800B543C  void  u32,u32,u32,u32,u32,u32,u32
#include "cpu/cpu.h"
#include "tls_native_cr.h"
#include <math.h>
#include <string.h>

/* cpu.c: ppc_fctiw with toward_zero - the FPU's saturating convert-to-integer-word. */
static u32 tls_fctiwz(f32 value) {
    const f64 v = (f64)value; /* fctiwz reads the double register, which holds an f32-rounded value */
    const f64 rounded = trunc(v);
    if (isnan(v))
        return 0x80000000u;
    if (rounded >= 2147483648.0)
        return 0x7FFFFFFFu;
    if (rounded < -2147483648.0)
        return 0x80000000u;
    return (u32)(s32)rounded;
}

/* The `lis r10,0x4330 / xoris r0,x,0x8000 / stw / lfd / fsubs` idiom, executed as the asm executes
 * it: build the double 0x43300000_(x ^ 0x80000000) = 2^52 + (x ^ 2^31), subtract the guest double
 * at lbl_80732E28 (.rodata, read here exactly as `lfd` reads it), and round the result to single
 * (`fsubs` rounds the exact difference once, not each operand). With the program's own constant the
 * difference is exact in double - the operands have at most 53 significant bits and the result is the
 * signed integer x - so this is exactly (f32)(s32)x without assuming the constant's value. */
static f32 tls_s32_idiom(CPUState* cpu, u32 x) {
    const u64 vbits = (0x43300000ull << 32) | (u64)(x ^ 0x80000000u);
    const u64 cbits = ((u64)mem_read32(cpu, 0x80732E28u) << 32) | (u64)mem_read32(cpu, 0x80732E2Cu);
    f64 v, c;
    memcpy(&v, &vbits, sizeof(v));
    memcpy(&c, &cbits, sizeof(c));
    return (f32)(v - c); /* fsubs */
}

void tls_native_fn_800B543C(CPUState* cpu, u32 self, u32 value_base, u32 index_base, u32 value_end,
                            u32 index_end, u32 half, u32 bias) {
    tls_cr0_s32(cpu, (s32)(index_end - index_base), 0);   /* subf. r11, r5, r7 */
    if (index_end == index_base)
        return;

    /* f1 = (f32)(s32)(r6-r4), f0 = (f32)(s32)(r7-r5), fdivs. */
    ppc_fp_available_inline(cpu, 0x800B5464);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    const f32 numer = tls_s32_idiom(cpu, value_end - value_base);
    ppc_fp_available_inline(cpu, 0x800B548C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    const f32 denom = tls_s32_idiom(cpu, index_end - index_base);
    ppc_fp_available_inline(cpu, 0x800B5494);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    const f32 step = numer / denom;

    u32 lo = index_base + bias;         /* add r9, r5, r9 */
    if ((s32)lo < 0)                    /* srawi r0, r9, 31 ; andc r11, r9, r0 */
        lo = 0u;
    const u32 hi = (tls_cr0_s32(cpu, (s32)index_end, 0x20),   /* cmpwi r7, 0x20 */
                      (s32)index_end < 0x20) ? index_end : 0x20u;

    for (u32 i = lo; ; i++) {
        tls_cr0_s32(cpu, (s32)i, (s32)hi);    /* cmpw r11, r9 */
        if (!((s32)i < (s32)hi))
            break;
        tls_cr0_u32(cpu, i, 0x1Fu);          /* cmplwi r11, 0x1f */
        if (i > 0x1Fu)
            continue;
    ppc_fp_available_inline(cpu, 0x800B54AC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
        const f32 offset = step * tls_s32_idiom(cpu, i - index_base); /* fsubs ; fmuls */
    ppc_fp_available_inline(cpu, 0x800B54E8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
        const u32 value = value_base + tls_fctiwz(offset);            /* fctiwz ; add r9, r4, r0 */
        const u32 table = mem_read32(cpu, self + 0x28u);              /* lwz r6/r0, 0x28(r3) */
        tls_cr0_s32(cpu, (s32)half, 0);                               /* cmpi r8, 0 ; beq */
        if (half == 0u)
            mem_write32(cpu, table + i * 8u + 4u, value);
        else
            mem_write32(cpu, table + i * 8u, value);
    }
}

