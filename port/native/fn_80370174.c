/* Port of world_getGlobalFlag (0x80370174, game_system_kpad_read.c) - 4 of its pieces, EMITTED by tools/port_emit_pieces.py from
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
// PORT-ROW: 0x80370174  tls_native_fn_80370174  pc  none   # region, 4 columns
// PORT-ROW: 0x803701B0  tls_native_fn_803701B0  pc  none  0x800697D8  0x803701BC
// PORT-ROW: 0x803701BC  tls_native_fn_803701BC  pc  none   # -> 0x803701C0 (chunk exit)
// PORT-ROW: 0x803701C0  tls_native_fn_803701C0  pc  none  ret:276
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

u32 tls_native_fn_80370174(CPUState* cpu) {
label_80370174:;
    { u32 ea = cpu->gpr[1] + (u32)(s32)-272; mem_write32(cpu, ea, cpu->gpr[1]); cpu->gpr[1] = ea; }   /* stwu r1, -272(r1) */
label_80370178:;
    cpu->gpr[0] = cpu->lr;   /* mflr r0 */
label_8037017C:;
    { u32 val_a = (u32)(cpu->gpr[4]); u32 val_b = (u32)(4095u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplwi r4, 0x0FFF */
label_80370180:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)276, cpu->gpr[0]);   /* stw r0,276(r1) */
label_80370184:;
    if ((cpu->cr & 0x40000000u) == 0u) return 0x803701C4u;   /* 4, 1, 0x803701C4 */
label_80370188:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[13] + (u32)(s32)-26632);   /* lwz r0,-26632(r13) */
label_8037018C:;
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 0 */
label_80370190:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_803701BC;   /* 12, 2, 0x803701BC */
label_80370194:;
    cpu->gpr[6] = 0x80750000u;   /* lis r6,-32651 */
label_80370198:;
    cpu->gpr[5] = cpu->gpr[4];   /* or r5, r4, r4 */
label_8037019C:;
    cpu->gpr[6] = cpu->gpr[6] + 4294958108u;   /* addi r6,r6,-9188 */
label_803701A0:;
    cpu->gpr[3] = cpu->gpr[1] + 8u;   /* addi r3,r1,8 */
label_803701A4:;
    cpu->gpr[4] = cpu->gpr[6] + 204u;   /* addi r4,r6,204 */
label_803701A8:;
    { u32 a = (cpu->cr >> (31u - 6u)) & 1u;
      u32 b = (cpu->cr >> (31u - 6u)) & 1u;
      u32 mask = 0x02000000u;
      u32 value = (a ^ b) & 1u;
      cpu->cr = (cpu->cr & ~mask) | (value ? mask : 0u); }   /* crxor 6, 6, 6 */
label_803701AC:;
    cpu->lr = 0x803701B0u;   /* continuation of the call at 803701AC */
    return 0x80680AB4u;
label_803701BC:;
    cpu->gpr[3] = 0u;   /* li r3,0 */
}

u32 tls_native_fn_803701B0(CPUState* cpu) {
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[13] + (u32)(s32)-26632);   /* lwz r3,-26632(r13) */
    cpu->gpr[4] = cpu->gpr[1] + 8u;   /* addi r4,r1,8 */
    cpu->lr = 0x803701BCu;
    return 0x800697D8u;
}

u32 tls_native_fn_803701BC(CPUState* cpu) {
    cpu->gpr[3] = 0u;   /* li r3,0 */
    return 0x803701C0u;   /* runs off the 16 KiB chunk boundary */
}

u32 tls_native_fn_803701C0(CPUState* cpu) {
label_803701C0:;
    goto label_803701D0;   /* b 0x803701D0 */
label_803701D0:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)276);   /* lwz r0,276(r1) */
label_803701D4:;
    cpu->lr = cpu->gpr[0];   /* mtlr r0 */
label_803701D8:;
    cpu->gpr[1] = cpu->gpr[1] + 272u;   /* addi r1,r1,272 */
label_803701DC:;
    return cpu->lr;   /* blr */
}
