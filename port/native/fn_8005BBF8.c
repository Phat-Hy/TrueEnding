/* Port of talk_parseQuotes (0x8005BBF8, recomp/native/8005BBF8_talk_parseQuotes.c) - 1 of its pieces, EMITTED by tools/port_emit_pieces.py from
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
// PORT-ROW: 0x8005BBF8  tls_native_fn_8005BBF8  pc  none  yield:0x8005BC00   # piece 0 (returns cpu->lr)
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

u32 tls_native_fn_8005BBF8(CPUState* cpu) {
    goto label_8005BBF8;   /* the region is a graph: enter at the row's pc */
label_8005BBF8:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    cpu->gpr[6] = 0u;   /* li r6,0 */
label_8005BBFC:;
    goto label_8005BCD0;   /* b 0x8005BCD0 */
label_8005BC00:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[6]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r6, 0 */
label_8005BC04:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_8005BC60;   /* 12, 2, 0x8005BC60 */
label_8005BC08:;
    cpu->downcount -= 5u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[3] + (u32)(s32)4);   /* lwz r0,4(r3) */
label_8005BC0C:;
    cpu->gpr[4] = cpu->gpr[0] + cpu->gpr[5];   /* add r4, r0, r5 */
label_8005BC10:;
    cpu->gpr[5] = mem_read8(cpu, cpu->gpr[5] + cpu->gpr[0]);   /* lbzx r5, r5, r0 */
label_8005BC14:;
    { s32 val_a = (s32)(cpu->gpr[5]); s32 val_b = (s32)(34u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r5, 34 */
label_8005BC18:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_8005BC40;   /* 4, 2, 0x8005BC40 */
label_8005BC1C:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read8(cpu, cpu->gpr[4] + (u32)(s32)1);   /* lbz r0,1(r4) */
label_8005BC20:;
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(34u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 34 */
label_8005BC24:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_8005BC38;   /* 4, 2, 0x8005BC38 */
label_8005BC28:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    cpu->gpr[4] = mem_read32(cpu, cpu->gpr[3] + (u32)(s32)12);   /* lwz r4,12(r3) */
label_8005BC2C:;
    cpu->gpr[0] = cpu->gpr[4] + 1u;   /* addi r0,r4,1 */
label_8005BC30:;
    mem_write32(cpu, cpu->gpr[3] + (u32)(s32)12, cpu->gpr[0]);   /* stw r0,12(r3) */
label_8005BC34:;
    goto label_8005BCC4;   /* b 0x8005BCC4 */
label_8005BC38:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    cpu->gpr[6] = 0u;   /* li r6,0 */
label_8005BC3C:;
    goto label_8005BCC4;   /* b 0x8005BCC4 */
label_8005BC40:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    cpu->gpr[0] = cpu->gpr[5] + 128u;   /* addi r0,r5,128 */
label_8005BC44:;
    cpu->gpr[0] = cpu->gpr[0] & 0x000000FFu;   /* rlwinm r0,r0,0,24,31 */
label_8005BC48:;
    { u32 val_a = (u32)(cpu->gpr[0]); u32 val_b = (u32)(31u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplwi r0, 0x001F */
label_8005BC4C:;
    if ((cpu->cr & 0x40000000u) != 0u) goto label_8005BCC4;   /* 12, 1, 0x8005BCC4 */
label_8005BC50:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    cpu->gpr[4] = mem_read32(cpu, cpu->gpr[3] + (u32)(s32)12);   /* lwz r4,12(r3) */
label_8005BC54:;
    cpu->gpr[0] = cpu->gpr[4] + 1u;   /* addi r0,r4,1 */
label_8005BC58:;
    mem_write32(cpu, cpu->gpr[3] + (u32)(s32)12, cpu->gpr[0]);   /* stw r0,12(r3) */
label_8005BC5C:;
    goto label_8005BCC4;   /* b 0x8005BCC4 */
label_8005BC60:;
    cpu->downcount -= 5u;   /* the chunk pays this on entry */
    cpu->gpr[4] = mem_read32(cpu, cpu->gpr[3] + (u32)(s32)4);   /* lwz r4,4(r3) */
label_8005BC64:;
    cpu->gpr[4] = mem_read8(cpu, cpu->gpr[4] + cpu->gpr[5]);   /* lbzx r4, r4, r5 */
label_8005BC68:;
    cpu->gpr[0] = (u32)(s32)(s8)cpu->gpr[4];   /* extsb r0, r4 */
label_8005BC6C:;
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(34u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 34 */
label_8005BC70:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_8005BC7C;   /* 4, 2, 0x8005BC7C */
label_8005BC74:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    cpu->gpr[6] = 1u;   /* li r6,1 */
label_8005BC78:;
    goto label_8005BCC4;   /* b 0x8005BCC4 */
label_8005BC7C:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(13u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 13 */
label_8005BC80:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_8005BCA8;   /* 4, 2, 0x8005BCA8 */
label_8005BC84:;
    cpu->downcount -= 9u;   /* the chunk pays this on entry */
    cpu->gpr[5] = mem_read32(cpu, cpu->gpr[3] + (u32)(s32)12);   /* lwz r5,12(r3) */
label_8005BC88:;
    cpu->gpr[4] = mem_read32(cpu, cpu->gpr[3] + (u32)(s32)8);   /* lwz r4,8(r3) */
label_8005BC8C:;
    cpu->gpr[0] = cpu->gpr[5] + 2u;   /* addi r0,r5,2 */
label_8005BC90:;
    mem_write32(cpu, cpu->gpr[3] + (u32)(s32)12, cpu->gpr[0]);   /* stw r0,12(r3) */
label_8005BC94:;
    cpu->gpr[0] = cpu->gpr[4] ^ cpu->gpr[0];   /* xor r0, r4, r0 */
label_8005BC98:;
    cpu->gpr[0] = cpu->gpr[0] ? (u32)__builtin_clz(cpu->gpr[0]) : 32u;   /* cntlzw r0, r0 */
label_8005BC9C:;
    { u32 sh = cpu->gpr[0] & 63u; cpu->gpr[0] = (sh > 31u) ? 0u : (cpu->gpr[4] << sh); }   /* slw r0, r4, r0 */
label_8005BCA0:;
    cpu->gpr[3] = tls_rotl32(cpu->gpr[0], 1) & 0x00000001u;   /* rlwinm r3, r0, 1, 31, 31 */
label_8005BCA4:;
    return cpu->lr;   /* blr */
label_8005BCA8:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    cpu->gpr[0] = cpu->gpr[4] + 128u;   /* addi r0,r4,128 */
label_8005BCAC:;
    cpu->gpr[0] = cpu->gpr[0] & 0x000000FFu;   /* rlwinm r0,r0,0,24,31 */
label_8005BCB0:;
    { u32 val_a = (u32)(cpu->gpr[0]); u32 val_b = (u32)(31u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplwi r0, 0x001F */
label_8005BCB4:;
    if ((cpu->cr & 0x40000000u) != 0u) goto label_8005BCC4;   /* 12, 1, 0x8005BCC4 */
label_8005BCB8:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[4] = mem_read32(cpu, cpu->gpr[3] + (u32)(s32)12);   /* lwz r4,12(r3) */
label_8005BCBC:;
    cpu->gpr[0] = cpu->gpr[4] + 1u;   /* addi r0,r4,1 */
label_8005BCC0:;
    mem_write32(cpu, cpu->gpr[3] + (u32)(s32)12, cpu->gpr[0]);   /* stw r0,12(r3) */
label_8005BCC4:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[4] = mem_read32(cpu, cpu->gpr[3] + (u32)(s32)12);   /* lwz r4,12(r3) */
label_8005BCC8:;
    cpu->gpr[0] = cpu->gpr[4] + 1u;   /* addi r0,r4,1 */
label_8005BCCC:;
    mem_write32(cpu, cpu->gpr[3] + (u32)(s32)12, cpu->gpr[0]);   /* stw r0,12(r3) */
label_8005BCD0:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    cpu->gpr[5] = mem_read32(cpu, cpu->gpr[3] + (u32)(s32)12);   /* lwz r5,12(r3) */
label_8005BCD4:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[3] + (u32)(s32)8);   /* lwz r0,8(r3) */
label_8005BCD8:;
    { u32 val_a = (u32)(cpu->gpr[5]); u32 val_b = (u32)(cpu->gpr[0]); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplw r5, r0 */
label_8005BCDC:;
    if ((cpu->cr & 0x80000000u) != 0u) {
        if (cpu->downcount <= tls_oracle_chain_threshold())
            return 0x8005BC00u;   /* loop yield: hand the head back */
        goto label_8005BC00;
    }   /* 12, 0, 0x8005BC00 */
label_8005BCE0:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    cpu->gpr[3] = 0u;   /* li r3,0 */
label_8005BCE4:;
    return cpu->lr;   /* blr */
}
