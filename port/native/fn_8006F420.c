/* Port of script_executeCommand (0x8006F420, game_script.c) - 3 of its pieces, EMITTED by tools/port_emit_pieces.py from
 * `port_split_bl.py --plan --asm` (5c.46 AP-DB). Every instruction is rendered through the
 * translator's fixed table, which for the arithmetic/paired-single families calls THE SAME CORE
 * HELPER THE RECOMPILED CHUNK CALLS (ppc_psq_load_inline / ppc_fadds / ppc_fcmp / ppc_fma /
 * ppc_fres / ppc_fctiw ...), so a body cannot disagree with the reference about a semantics.
 * 1 pieces are REFUSED rather than approximated. A piece that contains a branch is emitted as a
 * REGION (5c.46 AP-DH): the whole instruction set every path reaches, rendered as C control flow,
 * with each exit the body's own hand-over - so one row covers a piece that can end at any one of
 * several calls, or at a call on one path and its own return on another.
 *
 * A piece is dispatched with r1 already at the frame (a continuation) or is the entry (its
 * stwu/mflr/stmw frame lies below entry_sp and is reproduced anyway, AP-CX 4 / AP-CY 4), and the
 * rows are verified on the pc they continue at, the lr the callee returns through, and the stores
 * byte for byte (AP-CQ/AP-CS). Piece bodies read their registers directly, so `args` is `none`.
 */
// PORT-ROW: 0x8006F420  tls_native_fn_8006F420  pc  none   # returns cpu->lr (4 columns)
// PORT-ROW: 0x8006F50C  tls_native_fn_8006F50C  pc  none  0x800697D8  0x8006F518
// PORT-ROW: 0x8006F518  tls_native_fn_8006F518  pc  none  ret:292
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

u32 tls_native_fn_8006F420(CPUState* cpu) {
label_8006F420:;
    { u32 ea = cpu->gpr[1] + (u32)(s32)-288; mem_write32(cpu, ea, cpu->gpr[1]); cpu->gpr[1] = ea; }   /* stwu r1, -288(r1) */
label_8006F424:;
    cpu->gpr[0] = cpu->lr;   /* mflr r0 */
label_8006F428:;
    { s32 val_a = (s32)(cpu->gpr[5]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r5, 0 */
label_8006F42C:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)292, cpu->gpr[0]);   /* stw r0,292(r1) */
label_8006F430:;
    { u32 ea = cpu->gpr[1] + (u32)(s32)268; for (u32 k = 27u; k < 32u; k++) mem_write32(cpu, ea + 4u * (k - 27u), cpu->gpr[k]); }   /* stmw r27, 268(r1) */
label_8006F434:;
    cpu->gpr[27] = cpu->gpr[3];   /* or r27, r3, r3 */
label_8006F438:;
    cpu->gpr[28] = cpu->gpr[4];   /* or r28, r4, r4 */
label_8006F43C:;
    cpu->gpr[29] = cpu->gpr[5];   /* or r29, r5, r5 */
label_8006F440:;
    cpu->gpr[30] = cpu->gpr[6];   /* or r30, r6, r6 */
label_8006F444:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_8006F450;   /* 12, 2, 0x8006F450 */
label_8006F448:;
    { s32 val_a = (s32)(cpu->gpr[4]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r4, 0 */
label_8006F44C:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_8006F458;   /* 4, 2, 0x8006F458 */
label_8006F450:;
    cpu->gpr[3] = 0u;   /* li r3,0 */
label_8006F454:;
    goto label_8006F534;   /* b 0x8006F534 */
label_8006F458:;
    cpu->gpr[3] = cpu->gpr[29];   /* or r3, r29, r29 */
label_8006F45C:;
    cpu->gpr[31] = 0u;   /* li r31,0 */
label_8006F460:;
    cpu->lr = 0x8006F464u;   /* continuation of the call at 8006F460 */
    return 0x80686A48u;
label_8006F534:;
    { u32 ea = cpu->gpr[1] + (u32)(s32)268; for (u32 k = 27u; k < 32u; k++) cpu->gpr[k] = mem_read32(cpu, ea + 4u * (k - 27u)); }   /* lmw r27, 268(r1) */
label_8006F538:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)292);   /* lwz r0,292(r1) */
label_8006F53C:;
    cpu->lr = cpu->gpr[0];   /* mtlr r0 */
label_8006F540:;
    cpu->gpr[1] = cpu->gpr[1] + 288u;   /* addi r1,r1,288 */
label_8006F544:;
    return cpu->lr;   /* blr */
}

u32 tls_native_fn_8006F50C(CPUState* cpu) {
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[13] + (u32)(s32)-26632);   /* lwz r3,-26632(r13) */
    cpu->gpr[4] = cpu->gpr[1] + 8u;   /* addi r4,r1,8 */
    cpu->lr = 0x8006F518u;
    return 0x800697D8u;
}

u32 tls_native_fn_8006F518(CPUState* cpu) {
label_8006F518:;
    goto label_8006F528;   /* b 0x8006F528 */
label_8006F528:;
    cpu->gpr[0] = 0u;   /* li r0,0 */
label_8006F52C:;
    mem_write8(cpu, cpu->gpr[28] + cpu->gpr[31], (u8)cpu->gpr[0]);   /* stbx r0, r28, r31 */
label_8006F530:;
    cpu->gpr[3] = cpu->gpr[31] + 1u;   /* addi r3,r31,1 */
label_8006F534:;
    { u32 ea = cpu->gpr[1] + (u32)(s32)268; for (u32 k = 27u; k < 32u; k++) cpu->gpr[k] = mem_read32(cpu, ea + 4u * (k - 27u)); }   /* lmw r27, 268(r1) */
label_8006F538:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)292);   /* lwz r0,292(r1) */
label_8006F53C:;
    cpu->lr = cpu->gpr[0];   /* mtlr r0 */
label_8006F540:;
    cpu->gpr[1] = cpu->gpr[1] + 288u;   /* addi r1,r1,288 */
label_8006F544:;
    return cpu->lr;   /* blr */
}
