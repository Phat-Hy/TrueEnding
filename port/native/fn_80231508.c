/* Port of fn_80231508 (0x80231508, game_res_model.c) - 9 of its pieces, EMITTED by tools/port_emit_pieces.py from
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
// PORT-ROW: 0x80231508  tls_native_fn_80231508  pc  none   # piece 0 (returns cpu->lr)
// PORT-ROW: 0x8023158C  tls_native_fn_8023158C  pc  none  0x805F8E70	0x8023159C   # piece 1
// PORT-ROW: 0x8023159C  tls_native_fn_8023159C  pc  none  0x805F89F0	0x802315AC   # piece 2
// PORT-ROW: 0x802315AC  tls_native_fn_802315AC  pc  none   # piece 3 (returns cpu->lr)
// PORT-ROW: 0x802315F8  tls_native_fn_802315F8  pc  none   # piece 4 (returns cpu->lr)
// PORT-ROW: 0x80231684  tls_native_fn_80231684  pc  none  0x805F89F0	0x80231694   # piece 5
// PORT-ROW: 0x80231694  tls_native_fn_80231694  pc  none  0x805F89F0	0x802316A4   # piece 6
// PORT-ROW: 0x802316A4  tls_native_fn_802316A4  pc  none   # piece 7 (returns cpu->lr)
// PORT-ROW: 0x80231710  tls_native_fn_80231710  pc  none  ret:340   # piece 8 (returns the caller's lr from r1+340 - 4 columns?)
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

u32 tls_native_fn_80231508(CPUState* cpu) {
    goto label_80231508;   /* the region is a graph: enter at the row's pc */
label_80231508:;
    { u32 ea = cpu->gpr[1] + (u32)(s32)-336; mem_write32(cpu, ea, cpu->gpr[1]); cpu->gpr[1] = ea; }   /* stwu r1, -336(r1) */
label_8023150C:;
    cpu->gpr[0] = cpu->lr;   /* mflr r0 */
label_80231510:;
    ppc_fp_available_inline(cpu, 0x80231510);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[7] = (f64)tls_ldf32(cpu, cpu->gpr[2] + (u32)(s32)-21712);   /* lfs f7,-21712(r2) */
    cpu->ps1[7] = cpu->fpr[7];   /* lfs writes the paired-single half too */
label_80231514:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)340, cpu->gpr[0]);   /* stw r0,340(r1) */
label_80231518:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)332, cpu->gpr[31]);   /* stw r31,332(r1) */
label_8023151C:;
    cpu->gpr[31] = cpu->gpr[3];   /* or r31, r3, r3 */
label_80231520:;
    ppc_fp_available_inline(cpu, 0x80231520);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[3] + (u32)(s32)204);   /* lfs f0,204(r3) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_80231524:;
    ppc_fp_available_inline(cpu, 0x80231524);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fcmp(cpu, 0u, cpu->fpr[7], cpu->fpr[0], false);   /* fcmpu cr0, f7, f0 */
label_80231528:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_80231740;   /* 12, 2, 0x80231740 */
label_8023152C:;
    ppc_fp_available_inline(cpu, 0x8023152C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[3] + (u32)(s32)208);   /* lfs f0,208(r3) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_80231530:;
    ppc_fp_available_inline(cpu, 0x80231530);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fcmp(cpu, 0u, cpu->fpr[7], cpu->fpr[0], false);   /* fcmpu cr0, f7, f0 */
label_80231534:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_80231550;   /* 4, 2, 0x80231550 */
label_80231538:;
    ppc_fp_available_inline(cpu, 0x80231538);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[3] + (u32)(s32)212);   /* lfs f0,212(r3) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_8023153C:;
    ppc_fp_available_inline(cpu, 0x8023153C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fcmp(cpu, 0u, cpu->fpr[7], cpu->fpr[0], false);   /* fcmpu cr0, f7, f0 */
label_80231540:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_80231550;   /* 4, 2, 0x80231550 */
label_80231544:;
    ppc_fp_available_inline(cpu, 0x80231544);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[3] + (u32)(s32)216);   /* lfs f0,216(r3) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_80231548:;
    ppc_fp_available_inline(cpu, 0x80231548);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fcmp(cpu, 0u, cpu->fpr[7], cpu->fpr[0], false);   /* fcmpu cr0, f7, f0 */
label_8023154C:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_802316A8;   /* 12, 2, 0x802316A8 */
label_80231550:;
    ppc_fp_available_inline(cpu, 0x80231550);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[7] = (f64)tls_ldf32(cpu, cpu->gpr[2] + (u32)(s32)-21712);   /* lfs f7,-21712(r2) */
    cpu->ps1[7] = cpu->fpr[7];   /* lfs writes the paired-single half too */
label_80231554:;
    ppc_fp_available_inline(cpu, 0x80231554);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[3] + (u32)(s32)208);   /* lfs f0,208(r3) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_80231558:;
    ppc_fp_available_inline(cpu, 0x80231558);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fcmp(cpu, 0u, cpu->fpr[7], cpu->fpr[0], false);   /* fcmpu cr0, f7, f0 */
label_8023155C:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_8023156C;   /* 4, 2, 0x8023156C */
label_80231560:;
    ppc_fp_available_inline(cpu, 0x80231560);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[3] + (u32)(s32)212);   /* lfs f0,212(r3) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_80231564:;
    ppc_fp_available_inline(cpu, 0x80231564);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fcmp(cpu, 0u, cpu->fpr[7], cpu->fpr[0], false);   /* fcmpu cr0, f7, f0 */
label_80231568:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_80231634;   /* 12, 2, 0x80231634 */
label_8023156C:;
    ppc_fp_available_inline(cpu, 0x8023156C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[7] = (f64)tls_ldf32(cpu, cpu->gpr[2] + (u32)(s32)-21712);   /* lfs f7,-21712(r2) */
    cpu->ps1[7] = cpu->fpr[7];   /* lfs writes the paired-single half too */
label_80231570:;
    ppc_fp_available_inline(cpu, 0x80231570);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[3] + (u32)(s32)208);   /* lfs f0,208(r3) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_80231574:;
    ppc_fp_available_inline(cpu, 0x80231574);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fcmp(cpu, 0u, cpu->fpr[7], cpu->fpr[0], false);   /* fcmpu cr0, f7, f0 */
label_80231578:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_802315E8;   /* 12, 2, 0x802315E8 */
label_8023157C:;
    ppc_fp_available_inline(cpu, 0x8023157C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[1] = (f64)tls_ldf32(cpu, cpu->gpr[3] + (u32)(s32)212);   /* lfs f1,212(r3) */
    cpu->ps1[1] = cpu->fpr[1];   /* lfs writes the paired-single half too */
label_80231580:;
    cpu->gpr[3] = cpu->gpr[1] + 128u;   /* addi r3,r1,128 */
label_80231584:;
    cpu->gpr[4] = 121u;   /* li r4,121 */
label_80231588:;
    cpu->lr = 0x8023158Cu;   /* continuation of the call at 80231588 */
    return 0x805F8E70u;
label_802315E8:;
    ppc_fp_available_inline(cpu, 0x802315E8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[1] = (f64)tls_ldf32(cpu, cpu->gpr[3] + (u32)(s32)212);   /* lfs f1,212(r3) */
    cpu->ps1[1] = cpu->fpr[1];   /* lfs writes the paired-single half too */
label_802315EC:;
    cpu->gpr[3] = cpu->gpr[1] + 80u;   /* addi r3,r1,80 */
label_802315F0:;
    cpu->gpr[4] = 121u;   /* li r4,121 */
label_802315F4:;
    cpu->lr = 0x802315F8u;   /* continuation of the call at 802315F4 */
    return 0x805F8E70u;
label_80231634:;
    ppc_fp_available_inline(cpu, 0x80231634);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[2] + (u32)(s32)-21708);   /* lfs f0,-21708(r2) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_80231638:;
    ppc_fp_available_inline(cpu, 0x80231638);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)316, (f32)cpu->fpr[7]);   /* stfs f7,316(r1) */
label_8023163C:;
    ppc_fp_available_inline(cpu, 0x8023163C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)308, (f32)cpu->fpr[7]);   /* stfs f7,308(r1) */
label_80231640:;
    ppc_fp_available_inline(cpu, 0x80231640);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)304, (f32)cpu->fpr[7]);   /* stfs f7,304(r1) */
label_80231644:;
    ppc_fp_available_inline(cpu, 0x80231644);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)300, (f32)cpu->fpr[7]);   /* stfs f7,300(r1) */
label_80231648:;
    ppc_fp_available_inline(cpu, 0x80231648);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)296, (f32)cpu->fpr[7]);   /* stfs f7,296(r1) */
label_8023164C:;
    ppc_fp_available_inline(cpu, 0x8023164C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)288, (f32)cpu->fpr[7]);   /* stfs f7,288(r1) */
label_80231650:;
    ppc_fp_available_inline(cpu, 0x80231650);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)284, (f32)cpu->fpr[7]);   /* stfs f7,284(r1) */
label_80231654:;
    ppc_fp_available_inline(cpu, 0x80231654);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)280, (f32)cpu->fpr[7]);   /* stfs f7,280(r1) */
label_80231658:;
    ppc_fp_available_inline(cpu, 0x80231658);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)276, (f32)cpu->fpr[7]);   /* stfs f7,276(r1) */
label_8023165C:;
    ppc_fp_available_inline(cpu, 0x8023165C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)312, (f32)cpu->fpr[0]);   /* stfs f0,312(r1) */
label_80231660:;
    ppc_fp_available_inline(cpu, 0x80231660);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)292, (f32)cpu->fpr[0]);   /* stfs f0,292(r1) */
label_80231664:;
    ppc_fp_available_inline(cpu, 0x80231664);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)272, (f32)cpu->fpr[0]);   /* stfs f0,272(r1) */
label_80231668:;
    ppc_fp_available_inline(cpu, 0x80231668);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[2] + (u32)(s32)-21712);   /* lfs f0,-21712(r2) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_8023166C:;
    ppc_fp_available_inline(cpu, 0x8023166C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[1] = (f64)tls_ldf32(cpu, cpu->gpr[31] + (u32)(s32)216);   /* lfs f1,216(r31) */
    cpu->ps1[1] = cpu->fpr[1];   /* lfs writes the paired-single half too */
label_80231670:;
    ppc_fp_available_inline(cpu, 0x80231670);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fcmp(cpu, 0u, cpu->fpr[0], cpu->fpr[1], false);   /* fcmpu cr0, f0, f1 */
label_80231674:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_80231694;   /* 12, 2, 0x80231694 */
label_80231678:;
    cpu->gpr[3] = cpu->gpr[1] + 32u;   /* addi r3,r1,32 */
label_8023167C:;
    cpu->gpr[4] = 122u;   /* li r4,122 */
label_80231680:;
    cpu->lr = 0x80231684u;   /* continuation of the call at 80231680 */
    return 0x805F8E70u;
label_80231694:;
    cpu->gpr[4] = cpu->gpr[1] + 272u;   /* addi r4,r1,272 */
label_80231698:;
    cpu->gpr[3] = cpu->gpr[31] + 56u;   /* addi r3,r31,56 */
label_8023169C:;
    cpu->gpr[5] = cpu->gpr[4];   /* or r5, r4, r4 */
label_802316A0:;
    cpu->lr = 0x802316A4u;   /* continuation of the call at 802316A0 */
    return 0x805F89F0u;
label_802316A8:;
    ppc_fp_available_inline(cpu, 0x802316A8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 1u, cpu->gpr[3] + (u32)(s32)56, false, 0u, false, 0x802316A8u);   /* psq_l f1, 56(r3), 0, 0 */
label_802316AC:;
    cpu->gpr[4] = cpu->gpr[1] + 272u;   /* addi r4,r1,272 */
label_802316B0:;
    ppc_fp_available_inline(cpu, 0x802316B0);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 2u, cpu->gpr[3] + (u32)(s32)64, false, 0u, false, 0x802316B0u);   /* psq_l f2, 64(r3), 0, 0 */
label_802316B4:;
    ppc_fp_available_inline(cpu, 0x802316B4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 3u, cpu->gpr[3] + (u32)(s32)72, false, 0u, false, 0x802316B4u);   /* psq_l f3, 72(r3), 0, 0 */
label_802316B8:;
    ppc_fp_available_inline(cpu, 0x802316B8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 4u, cpu->gpr[3] + (u32)(s32)80, false, 0u, false, 0x802316B8u);   /* psq_l f4, 80(r3), 0, 0 */
label_802316BC:;
    ppc_fp_available_inline(cpu, 0x802316BC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 5u, cpu->gpr[3] + (u32)(s32)88, false, 0u, false, 0x802316BCu);   /* psq_l f5, 88(r3), 0, 0 */
label_802316C0:;
    ppc_fp_available_inline(cpu, 0x802316C0);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 6u, cpu->gpr[3] + (u32)(s32)96, false, 0u, false, 0x802316C0u);   /* psq_l f6, 96(r3), 0, 0 */
label_802316C4:;
    ppc_fp_available_inline(cpu, 0x802316C4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 6u, cpu->gpr[4] + (u32)(s32)40, false, 0u, false, 0x802316C4u);   /* psq_st f6, 40(r4), 0, 0 */
label_802316C8:;
    ppc_fp_available_inline(cpu, 0x802316C8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 1u, cpu->gpr[4] + (u32)(s32)0, false, 0u, false, 0x802316C8u);   /* psq_st f1, 0(r4), 0, 0 */
label_802316CC:;
    ppc_fp_available_inline(cpu, 0x802316CC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 2u, cpu->gpr[4] + (u32)(s32)8, false, 0u, false, 0x802316CCu);   /* psq_st f2, 8(r4), 0, 0 */
label_802316D0:;
    ppc_fp_available_inline(cpu, 0x802316D0);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 3u, cpu->gpr[4] + (u32)(s32)16, false, 0u, false, 0x802316D0u);   /* psq_st f3, 16(r4), 0, 0 */
label_802316D4:;
    ppc_fp_available_inline(cpu, 0x802316D4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 4u, cpu->gpr[4] + (u32)(s32)24, false, 0u, false, 0x802316D4u);   /* psq_st f4, 24(r4), 0, 0 */
label_802316D8:;
    ppc_fp_available_inline(cpu, 0x802316D8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 5u, cpu->gpr[4] + (u32)(s32)32, false, 0u, false, 0x802316D8u);   /* psq_st f5, 32(r4), 0, 0 */
label_802316DC:;
    ppc_fp_available_inline(cpu, 0x802316DC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[2] + (u32)(s32)-21712);   /* lfs f0,-21712(r2) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_802316E0:;
    cpu->gpr[4] = cpu->gpr[1] + 20u;   /* addi r4,r1,20 */
label_802316E4:;
    ppc_fp_available_inline(cpu, 0x802316E4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)8, (f32)cpu->fpr[0]);   /* stfs f0,8(r1) */
label_802316E8:;
    cpu->gpr[6] = cpu->gpr[1] + 8u;   /* addi r6,r1,8 */
label_802316EC:;
    ppc_fp_available_inline(cpu, 0x802316EC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[2] = (f64)tls_ldf32(cpu, cpu->gpr[31] + (u32)(s32)204);   /* lfs f2,204(r31) */
    cpu->ps1[2] = cpu->fpr[2];   /* lfs writes the paired-single half too */
label_802316F0:;
    cpu->gpr[5] = cpu->gpr[4];   /* or r5, r4, r4 */
label_802316F4:;
    ppc_fp_available_inline(cpu, 0x802316F4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)12, (f32)cpu->fpr[0]);   /* stfs f0,12(r1) */
label_802316F8:;
    cpu->gpr[3] = cpu->gpr[1] + 272u;   /* addi r3,r1,272 */
label_802316FC:;
    ppc_fp_available_inline(cpu, 0x802316FC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 1u, cpu->gpr[6] + (u32)(s32)0, false, 0u, false, 0x802316FCu);   /* psq_l f1, 0(r6), 0, 0 */
label_80231700:;
    ppc_fp_available_inline(cpu, 0x80231700);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)16, (f32)cpu->fpr[2]);   /* stfs f2,16(r1) */
label_80231704:;
    ppc_fp_available_inline(cpu, 0x80231704);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 1u, cpu->gpr[4] + (u32)(s32)0, false, 0u, false, 0x80231704u);   /* psq_st f1, 0(r4), 0, 0 */
label_80231708:;
    ppc_fp_available_inline(cpu, 0x80231708);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)28, (f32)cpu->fpr[2]);   /* stfs f2,28(r1) */
label_8023170C:;
    cpu->lr = 0x80231710u;   /* continuation of the call at 8023170C */
    return 0x805F93C0u;
label_80231740:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)340);   /* lwz r0,340(r1) */
label_80231744:;
    cpu->gpr[31] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)332);   /* lwz r31,332(r1) */
label_80231748:;
    cpu->lr = cpu->gpr[0];   /* mtlr r0 */
label_8023174C:;
    cpu->gpr[1] = cpu->gpr[1] + 336u;   /* addi r1,r1,336 */
label_80231750:;
    return cpu->lr;   /* blr */
}

u32 tls_native_fn_8023158C(CPUState* cpu) {
    ppc_fp_available_inline(cpu, 0x8023158C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[1] = (f64)tls_ldf32(cpu, cpu->gpr[31] + (u32)(s32)208);   /* lfs f1,208(r31) */
    cpu->ps1[1] = cpu->fpr[1];   /* lfs writes the paired-single half too */
    cpu->gpr[3] = cpu->gpr[1] + 176u;   /* addi r3,r1,176 */
    cpu->gpr[4] = 120u;   /* li r4,120 */
    cpu->lr = 0x8023159Cu;
    return 0x805F8E70u;
}

u32 tls_native_fn_8023159C(CPUState* cpu) {
    cpu->gpr[3] = cpu->gpr[1] + 128u;   /* addi r3,r1,128 */
    cpu->gpr[4] = cpu->gpr[1] + 176u;   /* addi r4,r1,176 */
    cpu->gpr[5] = cpu->gpr[1] + 224u;   /* addi r5,r1,224 */
    cpu->lr = 0x802315ACu;
    return 0x805F89F0u;
}

u32 tls_native_fn_802315AC(CPUState* cpu) {
    goto label_802315AC;   /* the region is a graph: enter at the row's pc */
label_802315AC:;
    cpu->gpr[4] = cpu->gpr[1] + 224u;   /* addi r4,r1,224 */
label_802315B0:;
    cpu->gpr[3] = cpu->gpr[1] + 272u;   /* addi r3,r1,272 */
label_802315B4:;
    ppc_fp_available_inline(cpu, 0x802315B4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 1u, cpu->gpr[4] + (u32)(s32)0, false, 0u, false, 0x802315B4u);   /* psq_l f1, 0(r4), 0, 0 */
label_802315B8:;
    ppc_fp_available_inline(cpu, 0x802315B8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 2u, cpu->gpr[4] + (u32)(s32)8, false, 0u, false, 0x802315B8u);   /* psq_l f2, 8(r4), 0, 0 */
label_802315BC:;
    ppc_fp_available_inline(cpu, 0x802315BC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 3u, cpu->gpr[4] + (u32)(s32)16, false, 0u, false, 0x802315BCu);   /* psq_l f3, 16(r4), 0, 0 */
label_802315C0:;
    ppc_fp_available_inline(cpu, 0x802315C0);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 4u, cpu->gpr[4] + (u32)(s32)24, false, 0u, false, 0x802315C0u);   /* psq_l f4, 24(r4), 0, 0 */
label_802315C4:;
    ppc_fp_available_inline(cpu, 0x802315C4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 5u, cpu->gpr[4] + (u32)(s32)32, false, 0u, false, 0x802315C4u);   /* psq_l f5, 32(r4), 0, 0 */
label_802315C8:;
    ppc_fp_available_inline(cpu, 0x802315C8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 6u, cpu->gpr[4] + (u32)(s32)40, false, 0u, false, 0x802315C8u);   /* psq_l f6, 40(r4), 0, 0 */
label_802315CC:;
    ppc_fp_available_inline(cpu, 0x802315CC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 1u, cpu->gpr[3] + (u32)(s32)0, false, 0u, false, 0x802315CCu);   /* psq_st f1, 0(r3), 0, 0 */
label_802315D0:;
    ppc_fp_available_inline(cpu, 0x802315D0);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 2u, cpu->gpr[3] + (u32)(s32)8, false, 0u, false, 0x802315D0u);   /* psq_st f2, 8(r3), 0, 0 */
label_802315D4:;
    ppc_fp_available_inline(cpu, 0x802315D4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 3u, cpu->gpr[3] + (u32)(s32)16, false, 0u, false, 0x802315D4u);   /* psq_st f3, 16(r3), 0, 0 */
label_802315D8:;
    ppc_fp_available_inline(cpu, 0x802315D8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 4u, cpu->gpr[3] + (u32)(s32)24, false, 0u, false, 0x802315D8u);   /* psq_st f4, 24(r3), 0, 0 */
label_802315DC:;
    ppc_fp_available_inline(cpu, 0x802315DC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 5u, cpu->gpr[3] + (u32)(s32)32, false, 0u, false, 0x802315DCu);   /* psq_st f5, 32(r3), 0, 0 */
label_802315E0:;
    ppc_fp_available_inline(cpu, 0x802315E0);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 6u, cpu->gpr[3] + (u32)(s32)40, false, 0u, false, 0x802315E0u);   /* psq_st f6, 40(r3), 0, 0 */
label_802315E4:;
    goto label_80231668;   /* b 0x80231668 */
label_80231668:;
    ppc_fp_available_inline(cpu, 0x80231668);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[2] + (u32)(s32)-21712);   /* lfs f0,-21712(r2) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_8023166C:;
    ppc_fp_available_inline(cpu, 0x8023166C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[1] = (f64)tls_ldf32(cpu, cpu->gpr[31] + (u32)(s32)216);   /* lfs f1,216(r31) */
    cpu->ps1[1] = cpu->fpr[1];   /* lfs writes the paired-single half too */
label_80231670:;
    ppc_fp_available_inline(cpu, 0x80231670);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fcmp(cpu, 0u, cpu->fpr[0], cpu->fpr[1], false);   /* fcmpu cr0, f0, f1 */
label_80231674:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_80231694;   /* 12, 2, 0x80231694 */
label_80231678:;
    cpu->gpr[3] = cpu->gpr[1] + 32u;   /* addi r3,r1,32 */
label_8023167C:;
    cpu->gpr[4] = 122u;   /* li r4,122 */
label_80231680:;
    cpu->lr = 0x80231684u;   /* continuation of the call at 80231680 */
    return 0x805F8E70u;
label_80231694:;
    cpu->gpr[4] = cpu->gpr[1] + 272u;   /* addi r4,r1,272 */
label_80231698:;
    cpu->gpr[3] = cpu->gpr[31] + 56u;   /* addi r3,r31,56 */
label_8023169C:;
    cpu->gpr[5] = cpu->gpr[4];   /* or r5, r4, r4 */
label_802316A0:;
    cpu->lr = 0x802316A4u;   /* continuation of the call at 802316A0 */
    return 0x805F89F0u;
}

u32 tls_native_fn_802315F8(CPUState* cpu) {
    goto label_802315F8;   /* the region is a graph: enter at the row's pc */
label_802315F8:;
    cpu->gpr[4] = cpu->gpr[1] + 80u;   /* addi r4,r1,80 */
label_802315FC:;
    cpu->gpr[3] = cpu->gpr[1] + 272u;   /* addi r3,r1,272 */
label_80231600:;
    ppc_fp_available_inline(cpu, 0x80231600);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 1u, cpu->gpr[4] + (u32)(s32)0, false, 0u, false, 0x80231600u);   /* psq_l f1, 0(r4), 0, 0 */
label_80231604:;
    ppc_fp_available_inline(cpu, 0x80231604);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 2u, cpu->gpr[4] + (u32)(s32)8, false, 0u, false, 0x80231604u);   /* psq_l f2, 8(r4), 0, 0 */
label_80231608:;
    ppc_fp_available_inline(cpu, 0x80231608);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 3u, cpu->gpr[4] + (u32)(s32)16, false, 0u, false, 0x80231608u);   /* psq_l f3, 16(r4), 0, 0 */
label_8023160C:;
    ppc_fp_available_inline(cpu, 0x8023160C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 4u, cpu->gpr[4] + (u32)(s32)24, false, 0u, false, 0x8023160Cu);   /* psq_l f4, 24(r4), 0, 0 */
label_80231610:;
    ppc_fp_available_inline(cpu, 0x80231610);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 5u, cpu->gpr[4] + (u32)(s32)32, false, 0u, false, 0x80231610u);   /* psq_l f5, 32(r4), 0, 0 */
label_80231614:;
    ppc_fp_available_inline(cpu, 0x80231614);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 6u, cpu->gpr[4] + (u32)(s32)40, false, 0u, false, 0x80231614u);   /* psq_l f6, 40(r4), 0, 0 */
label_80231618:;
    ppc_fp_available_inline(cpu, 0x80231618);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 1u, cpu->gpr[3] + (u32)(s32)0, false, 0u, false, 0x80231618u);   /* psq_st f1, 0(r3), 0, 0 */
label_8023161C:;
    ppc_fp_available_inline(cpu, 0x8023161C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 2u, cpu->gpr[3] + (u32)(s32)8, false, 0u, false, 0x8023161Cu);   /* psq_st f2, 8(r3), 0, 0 */
label_80231620:;
    ppc_fp_available_inline(cpu, 0x80231620);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 3u, cpu->gpr[3] + (u32)(s32)16, false, 0u, false, 0x80231620u);   /* psq_st f3, 16(r3), 0, 0 */
label_80231624:;
    ppc_fp_available_inline(cpu, 0x80231624);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 4u, cpu->gpr[3] + (u32)(s32)24, false, 0u, false, 0x80231624u);   /* psq_st f4, 24(r3), 0, 0 */
label_80231628:;
    ppc_fp_available_inline(cpu, 0x80231628);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 5u, cpu->gpr[3] + (u32)(s32)32, false, 0u, false, 0x80231628u);   /* psq_st f5, 32(r3), 0, 0 */
label_8023162C:;
    ppc_fp_available_inline(cpu, 0x8023162C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 6u, cpu->gpr[3] + (u32)(s32)40, false, 0u, false, 0x8023162Cu);   /* psq_st f6, 40(r3), 0, 0 */
label_80231630:;
    goto label_80231668;   /* b 0x80231668 */
label_80231668:;
    ppc_fp_available_inline(cpu, 0x80231668);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[2] + (u32)(s32)-21712);   /* lfs f0,-21712(r2) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_8023166C:;
    ppc_fp_available_inline(cpu, 0x8023166C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[1] = (f64)tls_ldf32(cpu, cpu->gpr[31] + (u32)(s32)216);   /* lfs f1,216(r31) */
    cpu->ps1[1] = cpu->fpr[1];   /* lfs writes the paired-single half too */
label_80231670:;
    ppc_fp_available_inline(cpu, 0x80231670);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fcmp(cpu, 0u, cpu->fpr[0], cpu->fpr[1], false);   /* fcmpu cr0, f0, f1 */
label_80231674:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_80231694;   /* 12, 2, 0x80231694 */
label_80231678:;
    cpu->gpr[3] = cpu->gpr[1] + 32u;   /* addi r3,r1,32 */
label_8023167C:;
    cpu->gpr[4] = 122u;   /* li r4,122 */
label_80231680:;
    cpu->lr = 0x80231684u;   /* continuation of the call at 80231680 */
    return 0x805F8E70u;
label_80231694:;
    cpu->gpr[4] = cpu->gpr[1] + 272u;   /* addi r4,r1,272 */
label_80231698:;
    cpu->gpr[3] = cpu->gpr[31] + 56u;   /* addi r3,r31,56 */
label_8023169C:;
    cpu->gpr[5] = cpu->gpr[4];   /* or r5, r4, r4 */
label_802316A0:;
    cpu->lr = 0x802316A4u;   /* continuation of the call at 802316A0 */
    return 0x805F89F0u;
}

u32 tls_native_fn_80231684(CPUState* cpu) {
    cpu->gpr[4] = cpu->gpr[1] + 272u;   /* addi r4,r1,272 */
    cpu->gpr[3] = cpu->gpr[1] + 32u;   /* addi r3,r1,32 */
    cpu->gpr[5] = cpu->gpr[4];   /* or r5, r4, r4 */
    cpu->lr = 0x80231694u;
    return 0x805F89F0u;
}

u32 tls_native_fn_80231694(CPUState* cpu) {
    cpu->gpr[4] = cpu->gpr[1] + 272u;   /* addi r4,r1,272 */
    cpu->gpr[3] = cpu->gpr[31] + 56u;   /* addi r3,r31,56 */
    cpu->gpr[5] = cpu->gpr[4];   /* or r5, r4, r4 */
    cpu->lr = 0x802316A4u;
    return 0x805F89F0u;
}

u32 tls_native_fn_802316A4(CPUState* cpu) {
    goto label_802316A4;   /* the region is a graph: enter at the row's pc */
label_802316A4:;
    goto label_802316DC;   /* b 0x802316DC */
label_802316DC:;
    ppc_fp_available_inline(cpu, 0x802316DC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[2] + (u32)(s32)-21712);   /* lfs f0,-21712(r2) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_802316E0:;
    cpu->gpr[4] = cpu->gpr[1] + 20u;   /* addi r4,r1,20 */
label_802316E4:;
    ppc_fp_available_inline(cpu, 0x802316E4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)8, (f32)cpu->fpr[0]);   /* stfs f0,8(r1) */
label_802316E8:;
    cpu->gpr[6] = cpu->gpr[1] + 8u;   /* addi r6,r1,8 */
label_802316EC:;
    ppc_fp_available_inline(cpu, 0x802316EC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[2] = (f64)tls_ldf32(cpu, cpu->gpr[31] + (u32)(s32)204);   /* lfs f2,204(r31) */
    cpu->ps1[2] = cpu->fpr[2];   /* lfs writes the paired-single half too */
label_802316F0:;
    cpu->gpr[5] = cpu->gpr[4];   /* or r5, r4, r4 */
label_802316F4:;
    ppc_fp_available_inline(cpu, 0x802316F4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)12, (f32)cpu->fpr[0]);   /* stfs f0,12(r1) */
label_802316F8:;
    cpu->gpr[3] = cpu->gpr[1] + 272u;   /* addi r3,r1,272 */
label_802316FC:;
    ppc_fp_available_inline(cpu, 0x802316FC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 1u, cpu->gpr[6] + (u32)(s32)0, false, 0u, false, 0x802316FCu);   /* psq_l f1, 0(r6), 0, 0 */
label_80231700:;
    ppc_fp_available_inline(cpu, 0x80231700);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)16, (f32)cpu->fpr[2]);   /* stfs f2,16(r1) */
label_80231704:;
    ppc_fp_available_inline(cpu, 0x80231704);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 1u, cpu->gpr[4] + (u32)(s32)0, false, 0u, false, 0x80231704u);   /* psq_st f1, 0(r4), 0, 0 */
label_80231708:;
    ppc_fp_available_inline(cpu, 0x80231708);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)28, (f32)cpu->fpr[2]);   /* stfs f2,28(r1) */
label_8023170C:;
    cpu->lr = 0x80231710u;   /* continuation of the call at 8023170C */
    return 0x805F93C0u;
}

u32 tls_native_fn_80231710(CPUState* cpu) {
    ppc_fp_available_inline(cpu, 0x80231710);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[7] = (f64)tls_ldf32(cpu, cpu->gpr[31] + (u32)(s32)128);   /* lfs f7,128(r31) */
    cpu->ps1[7] = cpu->fpr[7];   /* lfs writes the paired-single half too */
    ppc_fp_available_inline(cpu, 0x80231714);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[1] + (u32)(s32)20);   /* lfs f0,20(r1) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
    ppc_fp_available_inline(cpu, 0x80231718);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[8] = (f64)tls_ldf32(cpu, cpu->gpr[31] + (u32)(s32)132);   /* lfs f8,132(r31) */
    cpu->ps1[8] = cpu->fpr[8];   /* lfs writes the paired-single half too */
    ppc_fp_available_inline(cpu, 0x8023171C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fadds(cpu, 0u, 7u, 0u);   /* fadds f0, f7, f0 */
    ppc_fp_available_inline(cpu, 0x80231720);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[7] = (f64)tls_ldf32(cpu, cpu->gpr[31] + (u32)(s32)136);   /* lfs f7,136(r31) */
    cpu->ps1[7] = cpu->fpr[7];   /* lfs writes the paired-single half too */
    ppc_fp_available_inline(cpu, 0x80231724);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[31] + (u32)(s32)128, (f32)cpu->fpr[0]);   /* stfs f0,128(r31) */
    ppc_fp_available_inline(cpu, 0x80231728);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[1] + (u32)(s32)24);   /* lfs f0,24(r1) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
    ppc_fp_available_inline(cpu, 0x8023172C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fadds(cpu, 0u, 8u, 0u);   /* fadds f0, f8, f0 */
    ppc_fp_available_inline(cpu, 0x80231730);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[31] + (u32)(s32)132, (f32)cpu->fpr[0]);   /* stfs f0,132(r31) */
    ppc_fp_available_inline(cpu, 0x80231734);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[1] + (u32)(s32)28);   /* lfs f0,28(r1) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
    ppc_fp_available_inline(cpu, 0x80231738);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fadds(cpu, 0u, 7u, 0u);   /* fadds f0, f7, f0 */
    ppc_fp_available_inline(cpu, 0x8023173C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[31] + (u32)(s32)136, (f32)cpu->fpr[0]);   /* stfs f0,136(r31) */
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)340);   /* lwz r0,340(r1) */
    cpu->gpr[31] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)332);   /* lwz r31,332(r1) */
    cpu->lr = cpu->gpr[0];   /* mtlr r0 */
    cpu->gpr[1] = cpu->gpr[1] + 336u;   /* addi r1,r1,336 */
    return cpu->lr;   /* blr */
}
