/* Port of fn_80081514 (0x80081514, game_world.c) - 3 of its pieces, EMITTED by tools/port_emit_pieces.py from
 * `port_split_bl.py --plan --asm` (5c.46 AP-DB). Every instruction is rendered through the
 * translator's fixed table, which for the arithmetic/paired-single families calls THE SAME CORE
 * HELPER THE RECOMPILED CHUNK CALLS (ppc_psq_load_inline / ppc_fadds / ppc_fcmp / ppc_fma /
 * ppc_fres / ppc_fctiw ...), so a body cannot disagree with the reference about a semantics.
 * 0 pieces are REFUSED rather than approximated. A piece that contains a branch is emitted as a
 * REGION (5c.46 AP-DH): the whole instruction set every path reaches, rendered as C control flow,
 * with each exit the body's own hand-over - so one row covers a piece that can end at any one of
 * several calls, or at a call on one path and its own return on another.
 *
 * A piece is dispatched with r1 already at the frame (a continuation) or is the entry (its
 * stwu/mflr/stmw frame lies below entry_sp and is reproduced anyway, AP-CX 4 / AP-CY 4), and the
 * rows are verified on the pc they continue at, the lr the callee returns through, and the stores
 * byte for byte (AP-CQ/AP-CS). Piece bodies read their registers directly, so `args` is `none`.
 */
// PORT-ROW: 0x80081514  tls_native_fn_80081514  pc  none  yield:0x80081594   # piece 0 (returns cpu->lr)
// PORT-ROW: 0x800815C0  tls_native_fn_800815C0  pc  none  ret:148,yield:0x80081594   # piece 1 (returns the caller's lr from r1+148 - 4 columns?)
// PORT-ROW: 0x80081614  tls_native_fn_80081614  pc  none  ret:148,yield:0x80081594   # piece 2 (returns the caller's lr from r1+148 - 4 columns?)
#include <string.h>
#include <math.h>
#include "cpu/cpu.h"
/* tls_native_guest_call (recomp/tls_native_decls.h, generated from the manifest). */
#include "tls_native_decls.h"

static f32 tls_f32_of(u32 bits) { f32 v; memcpy(&v, &bits, sizeof(v)); return v; }
static u32 tls_f32_bits(f32 v) { u32 b; memcpy(&b, &v, sizeof(b)); return b; }
static f32 tls_ldf32(CPUState* cpu, u32 ea) { return tls_f32_of(mem_read32(cpu, ea)); }
static void tls_stf32(CPUState* cpu, u32 ea, f32 v) { mem_write32(cpu, ea, tls_f32_bits(v)); }
static f64 tls_ldf64(CPUState* cpu, u32 ea) { u64 b = mem_read64(cpu, ea); f64 v; memcpy(&v, &b, sizeof(v)); return v; }
static void tls_stf64(CPUState* cpu, u32 ea, f64 v) { u64 b; memcpy(&b, &v, sizeof(b)); mem_write64(cpu, ea, b); }
static u64 tls_f64_bits(f64 v) { u64 b; memcpy(&b, &v, sizeof(b)); return b; }
static f64 tls_f64_from_bits(u64 b) { f64 v; memcpy(&v, &b, sizeof(v)); return v; }
static u32 tls_rotl32(u32 x, u32 n) { n &= 31u; return n ? ((x << n) | (x >> (32u - n))) : x; }
static f64 tls_ps_from_bits(u32 bits) { u64 x = bits; u64 exp = (x >> 23) & 0xFFu; u64 frac = x & 0x007FFFFFu; u64 result; if (exp > 0 && exp < 255) {  u64 y = !(exp >> 7); u64 z = (y << 61) | (y << 60) | (y << 59);  result = ((x & 0xC0000000u) << 32) | z | ((x & 0x3FFFFFFFu) << 29); } else if (exp == 0 && frac != 0) {  exp = 1023 - 126;  do { frac <<= 1; exp -= 1; } while ((frac & 0x00800000u) == 0);  result = ((x & 0x80000000u) << 32) | (exp << 52) | ((frac & 0x007FFFFFu) << 29); } else {  u64 y = exp >> 7; u64 z = (y << 61) | (y << 60) | (y << 59);  result = ((x & 0xC0000000u) << 32) | z | ((x & 0x3FFFFFFFu) << 29); } f64 value; memcpy(&value, &result, sizeof(value)); return value; }
static u32 tls_ps_to_bits(f64 value) { u64 bits; memcpy(&bits, &value, sizeof(bits)); u32 exp = (u32)((bits >> 52) & 0x7FFu); if (exp > 896 || (bits & 0x7FFFFFFFFFFFFFFFull) == 0)  return (u32)(((bits >> 32) & 0xC0000000u) | ((bits >> 29) & 0x3FFFFFFFu)); if (exp >= 874) {  u32 result = (u32)(0x80000000u | ((bits & 0x000FFFFFFFFFFFFFull) >> 21));  result >>= 905 - exp; result |= (u32)((bits >> 32) & 0x80000000u); return result; } return (u32)(((bits >> 32) & 0xC0000000u) | ((bits >> 29) & 0x3FFFFFFFu)); }

u32 tls_native_fn_80081514(CPUState* cpu) {
    goto label_80081514;   /* the region is a graph: enter at the row's pc */
label_80081514:;
    cpu->downcount -= 32u;   /* the chunk pays this on entry */
    { u32 ea = cpu->gpr[1] + (u32)(s32)-144; mem_write32(cpu, ea, cpu->gpr[1]); cpu->gpr[1] = ea; }   /* stwu r1, -144(r1) */
label_80081518:;
    cpu->gpr[0] = cpu->lr;   /* mflr r0 */
label_8008151C:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)148, cpu->gpr[0]);   /* stw r0,148(r1) */
label_80081520:;
    ppc_fp_available_inline(cpu, 0x80081520);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)128, cpu->fpr[31]);   /* stfd f31,128(r1) */
label_80081524:;
    ppc_fp_available_inline(cpu, 0x80081524);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 31u, cpu->gpr[1] + (u32)(s32)136, false, 0u, false, 0x80081524u);   /* psq_st f31, 136(r1), 0, 0 */
label_80081528:;
    ppc_fp_available_inline(cpu, 0x80081528);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[31] = (f64)tls_ldf32(cpu, cpu->gpr[2] + (u32)(s32)-31240);   /* lfs f31,-31240(r2) */
    cpu->ps1[31] = cpu->fpr[31];   /* lfs writes the paired-single half too */
label_8008152C:;
    ppc_fp_available_inline(cpu, 0x8008152C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)112, cpu->fpr[30]);   /* stfd f30,112(r1) */
label_80081530:;
    ppc_fp_available_inline(cpu, 0x80081530);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 30u, cpu->gpr[1] + (u32)(s32)120, false, 0u, false, 0x80081530u);   /* psq_st f30, 120(r1), 0, 0 */
label_80081534:;
    ppc_fp_available_inline(cpu, 0x80081534);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[30] = (f64)tls_ldf32(cpu, cpu->gpr[2] + (u32)(s32)-31244);   /* lfs f30,-31244(r2) */
    cpu->ps1[30] = cpu->fpr[30];   /* lfs writes the paired-single half too */
label_80081538:;
    ppc_fp_available_inline(cpu, 0x80081538);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)96, cpu->fpr[29]);   /* stfd f29,96(r1) */
label_8008153C:;
    ppc_fp_available_inline(cpu, 0x8008153C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 29u, cpu->gpr[1] + (u32)(s32)104, false, 0u, false, 0x8008153Cu);   /* psq_st f29, 104(r1), 0, 0 */
label_80081540:;
    ppc_fp_available_inline(cpu, 0x80081540);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[29] = (f64)tls_ldf32(cpu, cpu->gpr[2] + (u32)(s32)-31248);   /* lfs f29,-31248(r2) */
    cpu->ps1[29] = cpu->fpr[29];   /* lfs writes the paired-single half too */
label_80081544:;
    ppc_fp_available_inline(cpu, 0x80081544);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)80, cpu->fpr[28]);   /* stfd f28,80(r1) */
label_80081548:;
    ppc_fp_available_inline(cpu, 0x80081548);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 28u, cpu->gpr[1] + (u32)(s32)88, false, 0u, false, 0x80081548u);   /* psq_st f28, 88(r1), 0, 0 */
label_8008154C:;
    ppc_fp_available_inline(cpu, 0x8008154C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[28] = (f64)tls_ldf32(cpu, cpu->gpr[2] + (u32)(s32)-31252);   /* lfs f28,-31252(r2) */
    cpu->ps1[28] = cpu->fpr[28];   /* lfs writes the paired-single half too */
label_80081550:;
    ppc_fp_available_inline(cpu, 0x80081550);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)64, cpu->fpr[27]);   /* stfd f27,64(r1) */
label_80081554:;
    ppc_fp_available_inline(cpu, 0x80081554);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 27u, cpu->gpr[1] + (u32)(s32)72, false, 0u, false, 0x80081554u);   /* psq_st f27, 72(r1), 0, 0 */
label_80081558:;
    ppc_fp_available_inline(cpu, 0x80081558);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[27] = (f64)tls_ldf32(cpu, cpu->gpr[2] + (u32)(s32)-31256);   /* lfs f27,-31256(r2) */
    cpu->ps1[27] = cpu->fpr[27];   /* lfs writes the paired-single half too */
label_8008155C:;
    ppc_fp_available_inline(cpu, 0x8008155C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)48, cpu->fpr[26]);   /* stfd f26,48(r1) */
label_80081560:;
    ppc_fp_available_inline(cpu, 0x80081560);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 26u, cpu->gpr[1] + (u32)(s32)56, false, 0u, false, 0x80081560u);   /* psq_st f26, 56(r1), 0, 0 */
label_80081564:;
    ppc_fp_available_inline(cpu, 0x80081564);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[26] = cpu->fpr[2];   /* fmr f26, f2 */
label_80081568:;
    ppc_fp_available_inline(cpu, 0x80081568);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)32, cpu->fpr[25]);   /* stfd f25,32(r1) */
label_8008156C:;
    ppc_fp_available_inline(cpu, 0x8008156C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 25u, cpu->gpr[1] + (u32)(s32)40, false, 0u, false, 0x8008156Cu);   /* psq_st f25, 40(r1), 0, 0 */
label_80081570:;
    ppc_fp_available_inline(cpu, 0x80081570);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[25] = cpu->fpr[1];   /* fmr f25, f1 */
label_80081574:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)28, cpu->gpr[31]);   /* stw r31,28(r1) */
label_80081578:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)24, cpu->gpr[30]);   /* stw r30,24(r1) */
label_8008157C:;
    cpu->gpr[30] = 0u;   /* li r30,0 */
label_80081580:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)20, cpu->gpr[29]);   /* stw r29,20(r1) */
label_80081584:;
    cpu->gpr[29] = 0u;   /* li r29,0 */
label_80081588:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)16, cpu->gpr[28]);   /* stw r28,16(r1) */
label_8008158C:;
    cpu->gpr[28] = cpu->gpr[3];   /* or r28, r3, r3 */
label_80081590:;
    goto label_80081644;   /* b 0x80081644 */
label_80081594:;
    cpu->downcount -= 5u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[28] + (u32)(s32)12);   /* lwz r0,12(r28) */
label_80081598:;
    cpu->gpr[31] = cpu->gpr[0] + cpu->gpr[30];   /* add r31, r0, r30 */
label_8008159C:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[31] + (u32)(s32)8);   /* lwz r0,8(r31) */
label_800815A0:;
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 0 */
label_800815A4:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_800815E0;   /* 4, 2, 0x800815E0 */
label_800815A8:;
    cpu->downcount -= 6u;   /* the chunk pays this on entry */
    cpu->gpr[3] = 20u;   /* li r3,20 */
label_800815AC:;
    cpu->gpr[4] = 6u;   /* li r4,6 */
label_800815B0:;
    cpu->gpr[5] = cpu->gpr[13] + 4294934720u;   /* addi r5,r13,-32576 */
label_800815B4:;
    cpu->gpr[6] = cpu->gpr[13] + 4294934716u;   /* addi r6,r13,-32580 */
label_800815B8:;
    cpu->gpr[7] = 0u;   /* li r7,0 */
label_800815BC:;
    cpu->lr = 0x800815C0u;   /* continuation of the call at 800815BC */
    return 0x80084320u;
label_800815E0:;
    cpu->downcount -= 7u;   /* the chunk pays this on entry */
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[31] + (u32)(s32)8);   /* lwz r3,8(r31) */
label_800815E4:;
    ppc_fp_available_inline(cpu, 0x800815E4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[3] + (u32)(s32)12, (f32)cpu->fpr[25]);   /* stfs f25,12(r3) */
label_800815E8:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[28] + (u32)(s32)12);   /* lwz r0,12(r28) */
label_800815EC:;
    cpu->gpr[31] = cpu->gpr[0] + cpu->gpr[30];   /* add r31, r0, r30 */
label_800815F0:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[31] + (u32)(s32)8);   /* lwz r0,8(r31) */
label_800815F4:;
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 0 */
label_800815F8:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_80081634;   /* 4, 2, 0x80081634 */
label_800815FC:;
    cpu->downcount -= 6u;   /* the chunk pays this on entry */
    cpu->gpr[3] = 20u;   /* li r3,20 */
label_80081600:;
    cpu->gpr[4] = 6u;   /* li r4,6 */
label_80081604:;
    cpu->gpr[5] = cpu->gpr[13] + 4294934720u;   /* addi r5,r13,-32576 */
label_80081608:;
    cpu->gpr[6] = cpu->gpr[13] + 4294934716u;   /* addi r6,r13,-32580 */
label_8008160C:;
    cpu->gpr[7] = 0u;   /* li r7,0 */
label_80081610:;
    cpu->lr = 0x80081614u;   /* continuation of the call at 80081610 */
    return 0x80084320u;
label_80081634:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[31] + (u32)(s32)8);   /* lwz r3,8(r31) */
label_80081638:;
    cpu->gpr[29] = cpu->gpr[29] + 1u;   /* addi r29,r29,1 */
label_8008163C:;
    cpu->gpr[30] = cpu->gpr[30] + 24u;   /* addi r30,r30,24 */
label_80081640:;
    ppc_fp_available_inline(cpu, 0x80081640);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[3] + (u32)(s32)16, (f32)cpu->fpr[26]);   /* stfs f26,16(r3) */
label_80081644:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read8(cpu, cpu->gpr[28] + (u32)(s32)74);   /* lbz r0,74(r28) */
label_80081648:;
    { s32 val_a = (s32)(cpu->gpr[29]); s32 val_b = (s32)(cpu->gpr[0]); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpw r29, r0 */
label_8008164C:;
    if ((cpu->cr & 0x80000000u) != 0u) {
        if (cpu->downcount <= tls_oracle_chain_threshold())
            return 0x80081594u;   /* loop yield: hand the head back */
        goto label_80081594;
    }   /* 12, 0, 0x80081594 */
label_80081650:;
    cpu->downcount -= 23u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)148);   /* lwz r0,148(r1) */
label_80081654:;
    ppc_fp_available_inline(cpu, 0x80081654);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 31u, cpu->gpr[1] + (u32)(s32)136, false, 0u, false, 0x80081654u);   /* psq_l f31, 136(r1), 0, 0 */
label_80081658:;
    ppc_fp_available_inline(cpu, 0x80081658);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[31] = tls_ldf64(cpu, cpu->gpr[1] + (u32)(s32)128);   /* lfd f31,128(r1) */
label_8008165C:;
    ppc_fp_available_inline(cpu, 0x8008165C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 30u, cpu->gpr[1] + (u32)(s32)120, false, 0u, false, 0x8008165Cu);   /* psq_l f30, 120(r1), 0, 0 */
label_80081660:;
    ppc_fp_available_inline(cpu, 0x80081660);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[30] = tls_ldf64(cpu, cpu->gpr[1] + (u32)(s32)112);   /* lfd f30,112(r1) */
label_80081664:;
    ppc_fp_available_inline(cpu, 0x80081664);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 29u, cpu->gpr[1] + (u32)(s32)104, false, 0u, false, 0x80081664u);   /* psq_l f29, 104(r1), 0, 0 */
label_80081668:;
    ppc_fp_available_inline(cpu, 0x80081668);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[29] = tls_ldf64(cpu, cpu->gpr[1] + (u32)(s32)96);   /* lfd f29,96(r1) */
label_8008166C:;
    ppc_fp_available_inline(cpu, 0x8008166C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 28u, cpu->gpr[1] + (u32)(s32)88, false, 0u, false, 0x8008166Cu);   /* psq_l f28, 88(r1), 0, 0 */
label_80081670:;
    ppc_fp_available_inline(cpu, 0x80081670);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[28] = tls_ldf64(cpu, cpu->gpr[1] + (u32)(s32)80);   /* lfd f28,80(r1) */
label_80081674:;
    ppc_fp_available_inline(cpu, 0x80081674);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 27u, cpu->gpr[1] + (u32)(s32)72, false, 0u, false, 0x80081674u);   /* psq_l f27, 72(r1), 0, 0 */
label_80081678:;
    ppc_fp_available_inline(cpu, 0x80081678);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[27] = tls_ldf64(cpu, cpu->gpr[1] + (u32)(s32)64);   /* lfd f27,64(r1) */
label_8008167C:;
    ppc_fp_available_inline(cpu, 0x8008167C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 26u, cpu->gpr[1] + (u32)(s32)56, false, 0u, false, 0x8008167Cu);   /* psq_l f26, 56(r1), 0, 0 */
label_80081680:;
    ppc_fp_available_inline(cpu, 0x80081680);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[26] = tls_ldf64(cpu, cpu->gpr[1] + (u32)(s32)48);   /* lfd f26,48(r1) */
label_80081684:;
    ppc_fp_available_inline(cpu, 0x80081684);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 25u, cpu->gpr[1] + (u32)(s32)40, false, 0u, false, 0x80081684u);   /* psq_l f25, 40(r1), 0, 0 */
label_80081688:;
    ppc_fp_available_inline(cpu, 0x80081688);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[25] = tls_ldf64(cpu, cpu->gpr[1] + (u32)(s32)32);   /* lfd f25,32(r1) */
label_8008168C:;
    cpu->gpr[31] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)28);   /* lwz r31,28(r1) */
label_80081690:;
    cpu->gpr[30] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)24);   /* lwz r30,24(r1) */
label_80081694:;
    cpu->gpr[29] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)20);   /* lwz r29,20(r1) */
label_80081698:;
    cpu->gpr[28] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)16);   /* lwz r28,16(r1) */
label_8008169C:;
    cpu->lr = cpu->gpr[0];   /* mtlr r0 */
label_800816A0:;
    cpu->gpr[1] = cpu->gpr[1] + 144u;   /* addi r1,r1,144 */
label_800816A4:;
    return cpu->lr;   /* blr */
}

u32 tls_native_fn_800815C0(CPUState* cpu) {
    goto label_800815C0;   /* the region is a graph: enter at the row's pc */
label_80081594:;
    cpu->downcount -= 5u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[28] + (u32)(s32)12);   /* lwz r0,12(r28) */
label_80081598:;
    cpu->gpr[31] = cpu->gpr[0] + cpu->gpr[30];   /* add r31, r0, r30 */
label_8008159C:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[31] + (u32)(s32)8);   /* lwz r0,8(r31) */
label_800815A0:;
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 0 */
label_800815A4:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_800815E0;   /* 4, 2, 0x800815E0 */
label_800815A8:;
    cpu->downcount -= 6u;   /* the chunk pays this on entry */
    cpu->gpr[3] = 20u;   /* li r3,20 */
label_800815AC:;
    cpu->gpr[4] = 6u;   /* li r4,6 */
label_800815B0:;
    cpu->gpr[5] = cpu->gpr[13] + 4294934720u;   /* addi r5,r13,-32576 */
label_800815B4:;
    cpu->gpr[6] = cpu->gpr[13] + 4294934716u;   /* addi r6,r13,-32580 */
label_800815B8:;
    cpu->gpr[7] = 0u;   /* li r7,0 */
label_800815BC:;
    cpu->lr = 0x800815C0u;   /* continuation of the call at 800815BC */
    return 0x80084320u;
label_800815C0:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[3]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r3, 0 */
label_800815C4:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_800815DC;   /* 12, 2, 0x800815DC */
label_800815C8:;
    cpu->downcount -= 5u;   /* the chunk pays this on entry */
    ppc_fp_available_inline(cpu, 0x800815C8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[3] + (u32)(s32)0, (f32)cpu->fpr[27]);   /* stfs f27,0(r3) */
label_800815CC:;
    ppc_fp_available_inline(cpu, 0x800815CC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[3] + (u32)(s32)4, (f32)cpu->fpr[28]);   /* stfs f28,4(r3) */
label_800815D0:;
    ppc_fp_available_inline(cpu, 0x800815D0);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[3] + (u32)(s32)8, (f32)cpu->fpr[29]);   /* stfs f29,8(r3) */
label_800815D4:;
    ppc_fp_available_inline(cpu, 0x800815D4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[3] + (u32)(s32)12, (f32)cpu->fpr[30]);   /* stfs f30,12(r3) */
label_800815D8:;
    ppc_fp_available_inline(cpu, 0x800815D8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[3] + (u32)(s32)16, (f32)cpu->fpr[31]);   /* stfs f31,16(r3) */
label_800815DC:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    mem_write32(cpu, cpu->gpr[31] + (u32)(s32)8, cpu->gpr[3]);   /* stw r3,8(r31) */
label_800815E0:;
    cpu->downcount -= 7u;   /* the chunk pays this on entry */
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[31] + (u32)(s32)8);   /* lwz r3,8(r31) */
label_800815E4:;
    ppc_fp_available_inline(cpu, 0x800815E4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[3] + (u32)(s32)12, (f32)cpu->fpr[25]);   /* stfs f25,12(r3) */
label_800815E8:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[28] + (u32)(s32)12);   /* lwz r0,12(r28) */
label_800815EC:;
    cpu->gpr[31] = cpu->gpr[0] + cpu->gpr[30];   /* add r31, r0, r30 */
label_800815F0:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[31] + (u32)(s32)8);   /* lwz r0,8(r31) */
label_800815F4:;
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 0 */
label_800815F8:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_80081634;   /* 4, 2, 0x80081634 */
label_800815FC:;
    cpu->downcount -= 6u;   /* the chunk pays this on entry */
    cpu->gpr[3] = 20u;   /* li r3,20 */
label_80081600:;
    cpu->gpr[4] = 6u;   /* li r4,6 */
label_80081604:;
    cpu->gpr[5] = cpu->gpr[13] + 4294934720u;   /* addi r5,r13,-32576 */
label_80081608:;
    cpu->gpr[6] = cpu->gpr[13] + 4294934716u;   /* addi r6,r13,-32580 */
label_8008160C:;
    cpu->gpr[7] = 0u;   /* li r7,0 */
label_80081610:;
    cpu->lr = 0x80081614u;   /* continuation of the call at 80081610 */
    return 0x80084320u;
label_80081634:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[31] + (u32)(s32)8);   /* lwz r3,8(r31) */
label_80081638:;
    cpu->gpr[29] = cpu->gpr[29] + 1u;   /* addi r29,r29,1 */
label_8008163C:;
    cpu->gpr[30] = cpu->gpr[30] + 24u;   /* addi r30,r30,24 */
label_80081640:;
    ppc_fp_available_inline(cpu, 0x80081640);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[3] + (u32)(s32)16, (f32)cpu->fpr[26]);   /* stfs f26,16(r3) */
label_80081644:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read8(cpu, cpu->gpr[28] + (u32)(s32)74);   /* lbz r0,74(r28) */
label_80081648:;
    { s32 val_a = (s32)(cpu->gpr[29]); s32 val_b = (s32)(cpu->gpr[0]); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpw r29, r0 */
label_8008164C:;
    if ((cpu->cr & 0x80000000u) != 0u) {
        if (cpu->downcount <= tls_oracle_chain_threshold())
            return 0x80081594u;   /* loop yield: hand the head back */
        goto label_80081594;
    }   /* 12, 0, 0x80081594 */
label_80081650:;
    cpu->downcount -= 23u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)148);   /* lwz r0,148(r1) */
label_80081654:;
    ppc_fp_available_inline(cpu, 0x80081654);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 31u, cpu->gpr[1] + (u32)(s32)136, false, 0u, false, 0x80081654u);   /* psq_l f31, 136(r1), 0, 0 */
label_80081658:;
    ppc_fp_available_inline(cpu, 0x80081658);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[31] = tls_ldf64(cpu, cpu->gpr[1] + (u32)(s32)128);   /* lfd f31,128(r1) */
label_8008165C:;
    ppc_fp_available_inline(cpu, 0x8008165C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 30u, cpu->gpr[1] + (u32)(s32)120, false, 0u, false, 0x8008165Cu);   /* psq_l f30, 120(r1), 0, 0 */
label_80081660:;
    ppc_fp_available_inline(cpu, 0x80081660);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[30] = tls_ldf64(cpu, cpu->gpr[1] + (u32)(s32)112);   /* lfd f30,112(r1) */
label_80081664:;
    ppc_fp_available_inline(cpu, 0x80081664);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 29u, cpu->gpr[1] + (u32)(s32)104, false, 0u, false, 0x80081664u);   /* psq_l f29, 104(r1), 0, 0 */
label_80081668:;
    ppc_fp_available_inline(cpu, 0x80081668);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[29] = tls_ldf64(cpu, cpu->gpr[1] + (u32)(s32)96);   /* lfd f29,96(r1) */
label_8008166C:;
    ppc_fp_available_inline(cpu, 0x8008166C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 28u, cpu->gpr[1] + (u32)(s32)88, false, 0u, false, 0x8008166Cu);   /* psq_l f28, 88(r1), 0, 0 */
label_80081670:;
    ppc_fp_available_inline(cpu, 0x80081670);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[28] = tls_ldf64(cpu, cpu->gpr[1] + (u32)(s32)80);   /* lfd f28,80(r1) */
label_80081674:;
    ppc_fp_available_inline(cpu, 0x80081674);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 27u, cpu->gpr[1] + (u32)(s32)72, false, 0u, false, 0x80081674u);   /* psq_l f27, 72(r1), 0, 0 */
label_80081678:;
    ppc_fp_available_inline(cpu, 0x80081678);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[27] = tls_ldf64(cpu, cpu->gpr[1] + (u32)(s32)64);   /* lfd f27,64(r1) */
label_8008167C:;
    ppc_fp_available_inline(cpu, 0x8008167C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 26u, cpu->gpr[1] + (u32)(s32)56, false, 0u, false, 0x8008167Cu);   /* psq_l f26, 56(r1), 0, 0 */
label_80081680:;
    ppc_fp_available_inline(cpu, 0x80081680);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[26] = tls_ldf64(cpu, cpu->gpr[1] + (u32)(s32)48);   /* lfd f26,48(r1) */
label_80081684:;
    ppc_fp_available_inline(cpu, 0x80081684);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 25u, cpu->gpr[1] + (u32)(s32)40, false, 0u, false, 0x80081684u);   /* psq_l f25, 40(r1), 0, 0 */
label_80081688:;
    ppc_fp_available_inline(cpu, 0x80081688);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[25] = tls_ldf64(cpu, cpu->gpr[1] + (u32)(s32)32);   /* lfd f25,32(r1) */
label_8008168C:;
    cpu->gpr[31] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)28);   /* lwz r31,28(r1) */
label_80081690:;
    cpu->gpr[30] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)24);   /* lwz r30,24(r1) */
label_80081694:;
    cpu->gpr[29] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)20);   /* lwz r29,20(r1) */
label_80081698:;
    cpu->gpr[28] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)16);   /* lwz r28,16(r1) */
label_8008169C:;
    cpu->lr = cpu->gpr[0];   /* mtlr r0 */
label_800816A0:;
    cpu->gpr[1] = cpu->gpr[1] + 144u;   /* addi r1,r1,144 */
label_800816A4:;
    return cpu->lr;   /* blr */
}

u32 tls_native_fn_80081614(CPUState* cpu) {
    goto label_80081614;   /* the region is a graph: enter at the row's pc */
label_80081594:;
    cpu->downcount -= 5u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[28] + (u32)(s32)12);   /* lwz r0,12(r28) */
label_80081598:;
    cpu->gpr[31] = cpu->gpr[0] + cpu->gpr[30];   /* add r31, r0, r30 */
label_8008159C:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[31] + (u32)(s32)8);   /* lwz r0,8(r31) */
label_800815A0:;
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 0 */
label_800815A4:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_800815E0;   /* 4, 2, 0x800815E0 */
label_800815A8:;
    cpu->downcount -= 6u;   /* the chunk pays this on entry */
    cpu->gpr[3] = 20u;   /* li r3,20 */
label_800815AC:;
    cpu->gpr[4] = 6u;   /* li r4,6 */
label_800815B0:;
    cpu->gpr[5] = cpu->gpr[13] + 4294934720u;   /* addi r5,r13,-32576 */
label_800815B4:;
    cpu->gpr[6] = cpu->gpr[13] + 4294934716u;   /* addi r6,r13,-32580 */
label_800815B8:;
    cpu->gpr[7] = 0u;   /* li r7,0 */
label_800815BC:;
    cpu->lr = 0x800815C0u;   /* continuation of the call at 800815BC */
    return 0x80084320u;
label_800815E0:;
    cpu->downcount -= 7u;   /* the chunk pays this on entry */
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[31] + (u32)(s32)8);   /* lwz r3,8(r31) */
label_800815E4:;
    ppc_fp_available_inline(cpu, 0x800815E4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[3] + (u32)(s32)12, (f32)cpu->fpr[25]);   /* stfs f25,12(r3) */
label_800815E8:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[28] + (u32)(s32)12);   /* lwz r0,12(r28) */
label_800815EC:;
    cpu->gpr[31] = cpu->gpr[0] + cpu->gpr[30];   /* add r31, r0, r30 */
label_800815F0:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[31] + (u32)(s32)8);   /* lwz r0,8(r31) */
label_800815F4:;
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 0 */
label_800815F8:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_80081634;   /* 4, 2, 0x80081634 */
label_800815FC:;
    cpu->downcount -= 6u;   /* the chunk pays this on entry */
    cpu->gpr[3] = 20u;   /* li r3,20 */
label_80081600:;
    cpu->gpr[4] = 6u;   /* li r4,6 */
label_80081604:;
    cpu->gpr[5] = cpu->gpr[13] + 4294934720u;   /* addi r5,r13,-32576 */
label_80081608:;
    cpu->gpr[6] = cpu->gpr[13] + 4294934716u;   /* addi r6,r13,-32580 */
label_8008160C:;
    cpu->gpr[7] = 0u;   /* li r7,0 */
label_80081610:;
    cpu->lr = 0x80081614u;   /* continuation of the call at 80081610 */
    return 0x80084320u;
label_80081614:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[3]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r3, 0 */
label_80081618:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_80081630;   /* 12, 2, 0x80081630 */
label_8008161C:;
    cpu->downcount -= 5u;   /* the chunk pays this on entry */
    ppc_fp_available_inline(cpu, 0x8008161C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[3] + (u32)(s32)0, (f32)cpu->fpr[27]);   /* stfs f27,0(r3) */
label_80081620:;
    ppc_fp_available_inline(cpu, 0x80081620);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[3] + (u32)(s32)4, (f32)cpu->fpr[28]);   /* stfs f28,4(r3) */
label_80081624:;
    ppc_fp_available_inline(cpu, 0x80081624);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[3] + (u32)(s32)8, (f32)cpu->fpr[29]);   /* stfs f29,8(r3) */
label_80081628:;
    ppc_fp_available_inline(cpu, 0x80081628);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[3] + (u32)(s32)12, (f32)cpu->fpr[30]);   /* stfs f30,12(r3) */
label_8008162C:;
    ppc_fp_available_inline(cpu, 0x8008162C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[3] + (u32)(s32)16, (f32)cpu->fpr[31]);   /* stfs f31,16(r3) */
label_80081630:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    mem_write32(cpu, cpu->gpr[31] + (u32)(s32)8, cpu->gpr[3]);   /* stw r3,8(r31) */
label_80081634:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[31] + (u32)(s32)8);   /* lwz r3,8(r31) */
label_80081638:;
    cpu->gpr[29] = cpu->gpr[29] + 1u;   /* addi r29,r29,1 */
label_8008163C:;
    cpu->gpr[30] = cpu->gpr[30] + 24u;   /* addi r30,r30,24 */
label_80081640:;
    ppc_fp_available_inline(cpu, 0x80081640);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[3] + (u32)(s32)16, (f32)cpu->fpr[26]);   /* stfs f26,16(r3) */
label_80081644:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read8(cpu, cpu->gpr[28] + (u32)(s32)74);   /* lbz r0,74(r28) */
label_80081648:;
    { s32 val_a = (s32)(cpu->gpr[29]); s32 val_b = (s32)(cpu->gpr[0]); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpw r29, r0 */
label_8008164C:;
    if ((cpu->cr & 0x80000000u) != 0u) {
        if (cpu->downcount <= tls_oracle_chain_threshold())
            return 0x80081594u;   /* loop yield: hand the head back */
        goto label_80081594;
    }   /* 12, 0, 0x80081594 */
label_80081650:;
    cpu->downcount -= 23u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)148);   /* lwz r0,148(r1) */
label_80081654:;
    ppc_fp_available_inline(cpu, 0x80081654);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 31u, cpu->gpr[1] + (u32)(s32)136, false, 0u, false, 0x80081654u);   /* psq_l f31, 136(r1), 0, 0 */
label_80081658:;
    ppc_fp_available_inline(cpu, 0x80081658);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[31] = tls_ldf64(cpu, cpu->gpr[1] + (u32)(s32)128);   /* lfd f31,128(r1) */
label_8008165C:;
    ppc_fp_available_inline(cpu, 0x8008165C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 30u, cpu->gpr[1] + (u32)(s32)120, false, 0u, false, 0x8008165Cu);   /* psq_l f30, 120(r1), 0, 0 */
label_80081660:;
    ppc_fp_available_inline(cpu, 0x80081660);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[30] = tls_ldf64(cpu, cpu->gpr[1] + (u32)(s32)112);   /* lfd f30,112(r1) */
label_80081664:;
    ppc_fp_available_inline(cpu, 0x80081664);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 29u, cpu->gpr[1] + (u32)(s32)104, false, 0u, false, 0x80081664u);   /* psq_l f29, 104(r1), 0, 0 */
label_80081668:;
    ppc_fp_available_inline(cpu, 0x80081668);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[29] = tls_ldf64(cpu, cpu->gpr[1] + (u32)(s32)96);   /* lfd f29,96(r1) */
label_8008166C:;
    ppc_fp_available_inline(cpu, 0x8008166C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 28u, cpu->gpr[1] + (u32)(s32)88, false, 0u, false, 0x8008166Cu);   /* psq_l f28, 88(r1), 0, 0 */
label_80081670:;
    ppc_fp_available_inline(cpu, 0x80081670);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[28] = tls_ldf64(cpu, cpu->gpr[1] + (u32)(s32)80);   /* lfd f28,80(r1) */
label_80081674:;
    ppc_fp_available_inline(cpu, 0x80081674);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 27u, cpu->gpr[1] + (u32)(s32)72, false, 0u, false, 0x80081674u);   /* psq_l f27, 72(r1), 0, 0 */
label_80081678:;
    ppc_fp_available_inline(cpu, 0x80081678);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[27] = tls_ldf64(cpu, cpu->gpr[1] + (u32)(s32)64);   /* lfd f27,64(r1) */
label_8008167C:;
    ppc_fp_available_inline(cpu, 0x8008167C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 26u, cpu->gpr[1] + (u32)(s32)56, false, 0u, false, 0x8008167Cu);   /* psq_l f26, 56(r1), 0, 0 */
label_80081680:;
    ppc_fp_available_inline(cpu, 0x80081680);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[26] = tls_ldf64(cpu, cpu->gpr[1] + (u32)(s32)48);   /* lfd f26,48(r1) */
label_80081684:;
    ppc_fp_available_inline(cpu, 0x80081684);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 25u, cpu->gpr[1] + (u32)(s32)40, false, 0u, false, 0x80081684u);   /* psq_l f25, 40(r1), 0, 0 */
label_80081688:;
    ppc_fp_available_inline(cpu, 0x80081688);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[25] = tls_ldf64(cpu, cpu->gpr[1] + (u32)(s32)32);   /* lfd f25,32(r1) */
label_8008168C:;
    cpu->gpr[31] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)28);   /* lwz r31,28(r1) */
label_80081690:;
    cpu->gpr[30] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)24);   /* lwz r30,24(r1) */
label_80081694:;
    cpu->gpr[29] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)20);   /* lwz r29,20(r1) */
label_80081698:;
    cpu->gpr[28] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)16);   /* lwz r28,16(r1) */
label_8008169C:;
    cpu->lr = cpu->gpr[0];   /* mtlr r0 */
label_800816A0:;
    cpu->gpr[1] = cpu->gpr[1] + 144u;   /* addi r1,r1,144 */
label_800816A4:;
    return cpu->lr;   /* blr */
}
