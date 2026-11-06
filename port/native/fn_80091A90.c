/* Port of fn_80091A90 (0x80091A90, game_compass.c) - 6 of its pieces, EMITTED by tools/port_emit_pieces.py from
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
// PORT-ROW: 0x80091A90  tls_native_fn_80091A90  pc  none  yield:0x80091684   # piece 0 (returns cpu->lr)
// PORT-ROW: 0x80091B24  tls_native_fn_80091B24  pc  none  ret:84   # piece 1 (returns the caller's lr from r1+84 - 4 columns?)
// PORT-ROW: 0x80091B70  tls_native_fn_80091B70  pc  none  0x805F89F0	0x80091B80   # piece 2
// PORT-ROW: 0x80091B80  tls_native_fn_80091B80  pc  none   # piece 3 (returns cpu->lr)
// PORT-ROW: 0x80091BD4  tls_native_fn_80091BD4  pc  none  ret:84   # piece 4 (returns the caller's lr from r1+84 - 4 columns?)
// PORT-ROW: 0x80091BE4  tls_native_fn_80091BE4  pc  none  ret:84   # piece 5 (returns the caller's lr from r1+84 - 4 columns?)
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

u32 tls_native_fn_80091A90(CPUState* cpu) {
    goto label_80091A90;   /* the region is a graph: enter at the row's pc */
label_80091684:;
    cpu->downcount -= 18u;   /* the chunk pays this on entry */
    { u32 ea = cpu->gpr[1] + (u32)(s32)-240; mem_write32(cpu, ea, cpu->gpr[1]); cpu->gpr[1] = ea; }   /* stwu r1, -240(r1) */
label_80091688:;
    cpu->gpr[0] = cpu->lr;   /* mflr r0 */
label_8009168C:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)244, cpu->gpr[0]);   /* stw r0,244(r1) */
label_80091690:;
    { u32 ea = cpu->gpr[1] + (u32)(s32)208; for (u32 k = 24u; k < 32u; k++) mem_write32(cpu, ea + 4u * (k - 24u), cpu->gpr[k]); }   /* stmw r24, 208(r1) */
label_80091694:;
    cpu->gpr[26] = cpu->gpr[3];   /* or r26, r3, r3 */
label_80091698:;
    cpu->gpr[24] = cpu->gpr[4];   /* or r24, r4, r4 */
label_8009169C:;
    cpu->gpr[27] = cpu->gpr[5];   /* or r27, r5, r5 */
label_800916A0:;
    cpu->lr = 0x800916A4u;   /* continuation of the call at 800916A0 */
    return 0x8008D784u;
label_80091A90:;
    cpu->downcount -= 12u;   /* the chunk pays this on entry */
    { u32 ea = cpu->gpr[1] + (u32)(s32)-80; mem_write32(cpu, ea, cpu->gpr[1]); cpu->gpr[1] = ea; }   /* stwu r1, -80(r1) */
label_80091A94:;
    cpu->gpr[0] = cpu->lr;   /* mflr r0 */
label_80091A98:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)84, cpu->gpr[0]);   /* stw r0,84(r1) */
label_80091A9C:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)76, cpu->gpr[31]);   /* stw r31,76(r1) */
label_80091AA0:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)72, cpu->gpr[30]);   /* stw r30,72(r1) */
label_80091AA4:;
    cpu->gpr[30] = cpu->gpr[4];   /* or r30, r4, r4 */
label_80091AA8:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)68, cpu->gpr[29]);   /* stw r29,68(r1) */
label_80091AAC:;
    cpu->gpr[29] = cpu->gpr[3];   /* or r29, r3, r3 */
label_80091AB0:;
    cpu->gpr[5] = mem_read32(cpu, cpu->gpr[3] + (u32)(s32)524);   /* lwz r5,524(r3) */
label_80091AB4:;
    cpu->gpr[0] = tls_rotl32(cpu->gpr[5], 27) & 0xC0000000u;   /* rlwinm r0, r5, 27, 0, 1 */
label_80091AB8:;
    { u32 value = cpu->gpr[0]; bool ca;
      if (31u == 0u) ca = false;
      else ca = (value & 0x80000000u) && ((value << (32u - 31u)) != 0);
      cpu->gpr[0] = (u32)((s32)value >> 31u);
      cpu->xer = (cpu->xer & ~0x20000000u) | (ca ? 0x20000000u : 0u); }
    { u32 cr_bits = 0; s32 cr_value = (s32)(cpu->gpr[0]);
      if (cr_value < 0)  cr_bits |= 0x8u;
      if (cr_value > 0)  cr_bits |= 0x4u;
      if (cr_value == 0) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }
label_80091ABC:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_80091AE8;   /* 12, 2, 0x80091AE8 */
label_80091AC0:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[0] = tls_rotl32(cpu->gpr[5], 26) & 0xC0000000u;   /* rlwinm r0, r5, 26, 0, 1 */
label_80091AC4:;
    { u32 value = cpu->gpr[0]; bool ca;
      if (31u == 0u) ca = false;
      else ca = (value & 0x80000000u) && ((value << (32u - 31u)) != 0);
      cpu->gpr[0] = (u32)((s32)value >> 31u);
      cpu->xer = (cpu->xer & ~0x20000000u) | (ca ? 0x20000000u : 0u); }
    { u32 cr_bits = 0; s32 cr_value = (s32)(cpu->gpr[0]);
      if (cr_value < 0)  cr_bits |= 0x8u;
      if (cr_value > 0)  cr_bits |= 0x4u;
      if (cr_value == 0) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }
label_80091AC8:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_80091AE8;   /* 12, 2, 0x80091AE8 */
label_80091ACC:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    cpu->gpr[5] = mem_read32(cpu, cpu->gpr[13] + (u32)(s32)-26380);   /* lwz r5,-26380(r13) */
label_80091AD0:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[5] + (u32)(s32)760);   /* lwz r0,760(r5) */
label_80091AD4:;
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(3u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 3 */
label_80091AD8:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_80091AE8;   /* 4, 2, 0x80091AE8 */
label_80091ADC:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    cpu->gpr[5] = mem_read32(cpu, cpu->gpr[3] + (u32)(s32)472);   /* lwz r5,472(r3) */
label_80091AE0:;
    cpu->lr = 0x80091AE4u;   /* the chunk's bl: the callee is BEHIND the site */
    if (cpu->downcount <= tls_oracle_chain_threshold())
        return 0x80091684u;   /* the chunk suspends AT the call (the callee is BEHIND the site) */
    goto label_80091684;   /* INLINED: the callee cannot return, so its code is in this region */
label_80091AE8:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    cpu->gpr[4] = mem_read32(cpu, cpu->gpr[3] + (u32)(s32)80);   /* lwz r4,80(r3) */
label_80091AEC:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[3] + (u32)(s32)92);   /* lwz r0,92(r3) */
label_80091AF0:;
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(cpu->gpr[4]); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpw r0, r4 */
label_80091AF4:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_80091B14;   /* 12, 2, 0x80091B14 */
label_80091AF8:;
    cpu->downcount -= 8u;   /* the chunk pays this on entry */
    cpu->gpr[0] = (u32)((s32)cpu->gpr[4] * 24);   /* mulli r0, r4, 24 */
label_80091AFC:;
    cpu->gpr[3] = cpu->gpr[29];   /* or r3, r29, r29 */
label_80091B00:;
    cpu->gpr[4] = cpu->gpr[30];   /* or r4, r30, r30 */
label_80091B04:;
    cpu->gpr[5] = cpu->gpr[29] + cpu->gpr[0];   /* add r5, r29, r0 */
label_80091B08:;
    cpu->gpr[5] = mem_read32(cpu, cpu->gpr[5] + (u32)(s32)376);   /* lwz r5,376(r5) */
label_80091B0C:;
    cpu->lr = 0x80091B10u;   /* the chunk's bl: the callee is BEHIND the site */
    if (cpu->downcount <= tls_oracle_chain_threshold())
        return 0x80091684u;   /* the chunk suspends AT the call (the callee is BEHIND the site) */
    goto label_80091684;   /* INLINED: the callee cannot return, so its code is in this region */
label_80091B14:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    cpu->gpr[4] = cpu->gpr[30];   /* or r4, r30, r30 */
label_80091B18:;
    cpu->gpr[5] = 48u;   /* li r5,48 */
label_80091B1C:;
    cpu->gpr[3] = cpu->gpr[3] + 96u;   /* addi r3,r3,96 */
label_80091B20:;
    cpu->lr = 0x80091B24u;   /* continuation of the call at 80091B20 */
    return 0x8067E23Cu;
}

u32 tls_native_fn_80091B24(CPUState* cpu) {
    goto label_80091B24;   /* the region is a graph: enter at the row's pc */
label_80091B24:;
    cpu->gpr[0] = cpu->gpr[3] ? (u32)__builtin_clz(cpu->gpr[3]) : 32u;   /* cntlzw r0, r3 */
label_80091B28:;
    cpu->gpr[0] = tls_rotl32(cpu->gpr[0], 27) & 0x07FFFFFFu;   /* rlwinm. r0, r0, 27, 5, 31 */
    { u32 cr_bits = 0; s32 cr_value = (s32)(cpu->gpr[0]);
      if (cr_value < 0)  cr_bits |= 0x8u;
      if (cr_value > 0)  cr_bits |= 0x4u;
      if (cr_value == 0) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }
label_80091B2C:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_80091BE4;   /* 4, 2, 0x80091BE4 */
label_80091B30:;
    ppc_psq_load_inline(cpu, 1u, cpu->gpr[29] + (u32)(s32)96, false, 0u, false, 0x80091B30u);   /* psq_l f1, 96(r29), 0, 0 */
label_80091B34:;
    cpu->gpr[31] = cpu->gpr[1] + 8u;   /* addi r31,r1,8 */
label_80091B38:;
    ppc_psq_load_inline(cpu, 2u, cpu->gpr[29] + (u32)(s32)104, false, 0u, false, 0x80091B38u);   /* psq_l f2, 104(r29), 0, 0 */
label_80091B3C:;
    cpu->gpr[3] = cpu->gpr[31];   /* or r3, r31, r31 */
label_80091B40:;
    ppc_psq_load_inline(cpu, 3u, cpu->gpr[29] + (u32)(s32)112, false, 0u, false, 0x80091B40u);   /* psq_l f3, 112(r29), 0, 0 */
label_80091B44:;
    cpu->gpr[4] = cpu->gpr[31];   /* or r4, r31, r31 */
label_80091B48:;
    ppc_psq_load_inline(cpu, 4u, cpu->gpr[29] + (u32)(s32)120, false, 0u, false, 0x80091B48u);   /* psq_l f4, 120(r29), 0, 0 */
label_80091B4C:;
    ppc_psq_load_inline(cpu, 5u, cpu->gpr[29] + (u32)(s32)128, false, 0u, false, 0x80091B4Cu);   /* psq_l f5, 128(r29), 0, 0 */
label_80091B50:;
    ppc_psq_load_inline(cpu, 6u, cpu->gpr[29] + (u32)(s32)136, false, 0u, false, 0x80091B50u);   /* psq_l f6, 136(r29), 0, 0 */
label_80091B54:;
    ppc_psq_store_inline(cpu, 6u, cpu->gpr[31] + (u32)(s32)40, false, 0u, false, 0x80091B54u);   /* psq_st f6, 40(r31), 0, 0 */
label_80091B58:;
    ppc_psq_store_inline(cpu, 1u, cpu->gpr[31] + (u32)(s32)0, false, 0u, false, 0x80091B58u);   /* psq_st f1, 0(r31), 0, 0 */
label_80091B5C:;
    ppc_psq_store_inline(cpu, 2u, cpu->gpr[31] + (u32)(s32)8, false, 0u, false, 0x80091B5Cu);   /* psq_st f2, 8(r31), 0, 0 */
label_80091B60:;
    ppc_psq_store_inline(cpu, 3u, cpu->gpr[31] + (u32)(s32)16, false, 0u, false, 0x80091B60u);   /* psq_st f3, 16(r31), 0, 0 */
label_80091B64:;
    ppc_psq_store_inline(cpu, 4u, cpu->gpr[31] + (u32)(s32)24, false, 0u, false, 0x80091B64u);   /* psq_st f4, 24(r31), 0, 0 */
label_80091B68:;
    ppc_psq_store_inline(cpu, 5u, cpu->gpr[31] + (u32)(s32)32, false, 0u, false, 0x80091B68u);   /* psq_st f5, 32(r31), 0, 0 */
label_80091B6C:;
    cpu->lr = 0x80091B70u;   /* continuation of the call at 80091B6C */
    return 0x805F8CA0u;
label_80091BE4:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)84);   /* lwz r0,84(r1) */
label_80091BE8:;
    cpu->gpr[31] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)76);   /* lwz r31,76(r1) */
label_80091BEC:;
    cpu->gpr[30] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)72);   /* lwz r30,72(r1) */
label_80091BF0:;
    cpu->gpr[29] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)68);   /* lwz r29,68(r1) */
label_80091BF4:;
    cpu->lr = cpu->gpr[0];   /* mtlr r0 */
label_80091BF8:;
    cpu->gpr[1] = cpu->gpr[1] + 80u;   /* addi r1,r1,80 */
label_80091BFC:;
    return cpu->lr;   /* blr */
}

u32 tls_native_fn_80091B70(CPUState* cpu) {
    cpu->gpr[3] = cpu->gpr[30];   /* or r3, r30, r30 */
    cpu->gpr[4] = cpu->gpr[31];   /* or r4, r31, r31 */
    cpu->gpr[5] = cpu->gpr[31];   /* or r5, r31, r31 */
    cpu->lr = 0x80091B80u;
    return 0x805F89F0u;
}

u32 tls_native_fn_80091B80(CPUState* cpu) {
    goto label_80091B80;   /* the region is a graph: enter at the row's pc */
label_80091B80:;
    ppc_psq_load_inline(cpu, 1u, cpu->gpr[30] + (u32)(s32)0, false, 0u, false, 0x80091B80u);   /* psq_l f1, 0(r30), 0, 0 */
label_80091B84:;
    ppc_psq_load_inline(cpu, 2u, cpu->gpr[30] + (u32)(s32)8, false, 0u, false, 0x80091B84u);   /* psq_l f2, 8(r30), 0, 0 */
label_80091B88:;
    ppc_psq_load_inline(cpu, 3u, cpu->gpr[30] + (u32)(s32)16, false, 0u, false, 0x80091B88u);   /* psq_l f3, 16(r30), 0, 0 */
label_80091B8C:;
    ppc_psq_load_inline(cpu, 4u, cpu->gpr[30] + (u32)(s32)24, false, 0u, false, 0x80091B8Cu);   /* psq_l f4, 24(r30), 0, 0 */
label_80091B90:;
    ppc_psq_load_inline(cpu, 5u, cpu->gpr[30] + (u32)(s32)32, false, 0u, false, 0x80091B90u);   /* psq_l f5, 32(r30), 0, 0 */
label_80091B94:;
    ppc_psq_load_inline(cpu, 6u, cpu->gpr[30] + (u32)(s32)40, false, 0u, false, 0x80091B94u);   /* psq_l f6, 40(r30), 0, 0 */
label_80091B98:;
    ppc_psq_store_inline(cpu, 6u, cpu->gpr[29] + (u32)(s32)136, false, 0u, false, 0x80091B98u);   /* psq_st f6, 136(r29), 0, 0 */
label_80091B9C:;
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[29] + (u32)(s32)364);   /* lwz r3,364(r29) */
label_80091BA0:;
    ppc_psq_store_inline(cpu, 1u, cpu->gpr[29] + (u32)(s32)96, false, 0u, false, 0x80091BA0u);   /* psq_st f1, 96(r29), 0, 0 */
label_80091BA4:;
    cpu->gpr[4] = mem_read32(cpu, cpu->gpr[29] + (u32)(s32)88);   /* lwz r4,88(r29) */
label_80091BA8:;
    ppc_psq_store_inline(cpu, 2u, cpu->gpr[29] + (u32)(s32)104, false, 0u, false, 0x80091BA8u);   /* psq_st f2, 104(r29), 0, 0 */
label_80091BAC:;
    ppc_psq_store_inline(cpu, 3u, cpu->gpr[29] + (u32)(s32)112, false, 0u, false, 0x80091BACu);   /* psq_st f3, 112(r29), 0, 0 */
label_80091BB0:;
    ppc_psq_store_inline(cpu, 4u, cpu->gpr[29] + (u32)(s32)120, false, 0u, false, 0x80091BB0u);   /* psq_st f4, 120(r29), 0, 0 */
label_80091BB4:;
    ppc_psq_store_inline(cpu, 5u, cpu->gpr[29] + (u32)(s32)128, false, 0u, false, 0x80091BB4u);   /* psq_st f5, 128(r29), 0, 0 */
label_80091BB8:;
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[3] + (u32)(s32)56);   /* lwz r3,56(r3) */
label_80091BBC:;
    cpu->gpr[6] = mem_read32(cpu, cpu->gpr[3] + (u32)(s32)16);   /* lwz r6,16(r3) */
label_80091BC0:;
    { s32 val_a = (s32)(cpu->gpr[6]); s32 val_b = (s32)(1u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r6, 1 */
label_80091BC4:;
    if ((cpu->cr & 0x40000000u) == 0u) goto label_80091BD8;   /* 4, 1, 0x80091BD8 */
label_80091BC8:;
    cpu->gpr[3] = cpu->gpr[31];   /* or r3, r31, r31 */
label_80091BCC:;
    cpu->gpr[5] = cpu->gpr[4];   /* or r5, r4, r4 */
label_80091BD0:;
    cpu->lr = 0x80091BD4u;   /* continuation of the call at 80091BD0 */
    return 0x805F8AC0u;
label_80091BD8:;
    cpu->gpr[3] = cpu->gpr[31];   /* or r3, r31, r31 */
label_80091BDC:;
    cpu->gpr[5] = cpu->gpr[4];   /* or r5, r4, r4 */
label_80091BE0:;
    cpu->lr = 0x80091BE4u;   /* continuation of the call at 80091BE0 */
    return 0x805F89F0u;
}

u32 tls_native_fn_80091BD4(CPUState* cpu) {
    goto label_80091BD4;   /* the region is a graph: enter at the row's pc */
label_80091BD4:;
    goto label_80091BE4;   /* b 0x80091BE4 */
label_80091BE4:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)84);   /* lwz r0,84(r1) */
label_80091BE8:;
    cpu->gpr[31] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)76);   /* lwz r31,76(r1) */
label_80091BEC:;
    cpu->gpr[30] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)72);   /* lwz r30,72(r1) */
label_80091BF0:;
    cpu->gpr[29] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)68);   /* lwz r29,68(r1) */
label_80091BF4:;
    cpu->lr = cpu->gpr[0];   /* mtlr r0 */
label_80091BF8:;
    cpu->gpr[1] = cpu->gpr[1] + 80u;   /* addi r1,r1,80 */
label_80091BFC:;
    return cpu->lr;   /* blr */
}

u32 tls_native_fn_80091BE4(CPUState* cpu) {
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)84);   /* lwz r0,84(r1) */
    cpu->gpr[31] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)76);   /* lwz r31,76(r1) */
    cpu->gpr[30] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)72);   /* lwz r30,72(r1) */
    cpu->gpr[29] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)68);   /* lwz r29,68(r1) */
    cpu->lr = cpu->gpr[0];   /* mtlr r0 */
    cpu->gpr[1] = cpu->gpr[1] + 80u;   /* addi r1,r1,80 */
    return cpu->lr;   /* blr */
}
