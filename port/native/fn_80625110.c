/* Port of fn_80625110 (0x80625110, recomp/native/80625110_fn_80625110.c) - 1 of its pieces, EMITTED by tools/port_emit_pieces.py from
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
// PORT-ROW: 0x80625110  tls_native_fn_80625110  pc  none  yield:0x80625178,yield:0x80625278,yield:0x806252C8,yield:0x80625404,yield:0x80625468   # piece 0 (returns cpu->lr)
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

u32 tls_native_fn_80625110(CPUState* cpu) {
    goto label_80625110;   /* the region is a graph: enter at the row's pc */
label_80625110:;
    { u32 ea = cpu->gpr[1] + (u32)(s32)-16; mem_write32(cpu, ea, cpu->gpr[1]); cpu->gpr[1] = ea; }   /* stwu r1, -16(r1) */
label_80625114:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)12, cpu->gpr[31]);   /* stw r31,12(r1) */
label_80625118:;
    cpu->gpr[0] = mem_read8(cpu, cpu->gpr[3] + (u32)(s32)19);   /* lbz r0,19(r3) */
label_8062511C:;
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 0 */
label_80625120:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_8062525C;   /* 12, 2, 0x8062525C */
label_80625124:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { u32 val_a = (u32)(cpu->gpr[0]); u32 val_b = (u32)(8u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplwi r0, 0x0008 */
label_80625128:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_8062515C;   /* 4, 2, 0x8062515C */
label_8062512C:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    cpu->gpr[6] = mem_read8(cpu, cpu->gpr[4] + (u32)(s32)0);   /* lbz r6,0(r4) */
label_80625130:;
    cpu->gpr[0] = cpu->gpr[6] & 0x000000F0u;   /* rlwinm r0,r6,0,24,27 */
label_80625134:;
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(16u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 16 */
label_80625138:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_80625144;   /* 12, 2, 0x80625144 */
label_8062513C:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    cpu->gpr[3] = 4294967295u;   /* li r3,-1 */
label_80625140:;
    goto label_806254C4;   /* b 0x806254C4 */
label_80625144:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    cpu->gpr[0] = cpu->gpr[6] & 0x0000000Fu;   /* rlwinm r0,r6,0,28,31 */
label_80625148:;
    mem_write8(cpu, cpu->gpr[3] + (u32)(s32)20, (u8)cpu->gpr[0]);   /* stb r0,20(r3) */
label_8062514C:;
    { u32 val_a = (u32)(cpu->gpr[0]); u32 val_b = (u32)(1u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplwi r0, 0x0001 */
label_80625150:;
    if ((cpu->cr & 0x40000000u) == 0u) goto label_8062515C;   /* 4, 1, 0x8062515C */
label_80625154:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    cpu->gpr[3] = 4294967295u;   /* li r3,-1 */
label_80625158:;
    goto label_806254C4;   /* b 0x806254C4 */
label_8062515C:;
    cpu->downcount -= 6u;   /* the chunk pays this on entry */
    cpu->gpr[11] = mem_read32(cpu, cpu->gpr[3] + (u32)(s32)8);   /* lwz r11,8(r3) */
label_80625160:;
    cpu->gpr[10] = cpu->gpr[5];   /* or r10, r5, r5 */
label_80625164:;
    cpu->gpr[9] = cpu->gpr[4];   /* or r9, r4, r4 */
label_80625168:;
    cpu->gpr[12] = 0u;   /* li r12,0 */
label_8062516C:;
    cpu->gpr[6] = 0u;   /* li r6,0 */
label_80625170:;
    goto label_80625210;   /* b 0x80625210 */
label_80625178:;
    cpu->downcount -= 6u;   /* the chunk pays this on entry */
    cpu->gpr[7] = mem_read8(cpu, cpu->gpr[3] + (u32)(s32)19);   /* lbz r7,19(r3) */
label_8062517C:;
    cpu->gpr[0] = cpu->gpr[7] + 4294967295u;   /* addi r0,r7,-1 */
label_80625180:;
    mem_write8(cpu, cpu->gpr[3] + (u32)(s32)19, (u8)cpu->gpr[0]);   /* stb r0,19(r3) */
label_80625184:;
    cpu->gpr[0] = cpu->gpr[0] & 0x000000FFu;   /* rlwinm r0,r0,0,24,31 */
label_80625188:;
    { u32 val_a = (u32)(cpu->gpr[0]); u32 val_b = (u32)(3u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplwi r0, 0x0003 */
label_8062518C:;
    if ((cpu->cr & 0x40000000u) != 0u) goto label_806251B0;   /* 12, 1, 0x806251B0 */
label_80625190:;
    cpu->downcount -= 8u;   /* the chunk pays this on entry */
    { u64 res = (u64)(u32)3u + (u64)(~cpu->gpr[0]) + 1u;
      cpu->gpr[0] = (u32)res;
      cpu->xer = (cpu->xer & ~0x20000000u) | (((u32)(res >> 32) & 1u) << 29); }   /* subfic r0, r0, 3 */
label_80625194:;
    cpu->gpr[7] = mem_read8(cpu, cpu->gpr[9] + (u32)(s32)0);   /* lbz r7,0(r9) */
label_80625198:;
    cpu->gpr[0] = tls_rotl32(cpu->gpr[0], 3) & 0xFFFFFFF8u;   /* rlwinm r0, r0, 3, 0, 28 */
label_8062519C:;
    cpu->gpr[8] = mem_read32(cpu, cpu->gpr[3] + (u32)(s32)4);   /* lwz r8,4(r3) */
label_806251A0:;
    { u32 sh = cpu->gpr[0] & 63u; cpu->gpr[0] = (sh > 31u) ? 0u : (cpu->gpr[7] << sh); }   /* slw r0, r7, r0 */
label_806251A4:;
    cpu->gpr[0] = cpu->gpr[8] | cpu->gpr[0];   /* or r0, r8, r0 */
label_806251A8:;
    mem_write32(cpu, cpu->gpr[3] + (u32)(s32)4, cpu->gpr[0]);   /* stw r0,4(r3) */
label_806251AC:;
    goto label_806251D4;   /* b 0x806251D4 */
label_806251B0:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { u32 val_a = (u32)(cpu->gpr[0]); u32 val_b = (u32)(6u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplwi r0, 0x0006 */
label_806251B4:;
    if ((cpu->cr & 0x40000000u) != 0u) goto label_806251D4;   /* 12, 1, 0x806251D4 */
label_806251B8:;
    cpu->downcount -= 7u;   /* the chunk pays this on entry */
    { u64 res = (u64)(u32)6u + (u64)(~cpu->gpr[0]) + 1u;
      cpu->gpr[0] = (u32)res;
      cpu->xer = (cpu->xer & ~0x20000000u) | (((u32)(res >> 32) & 1u) << 29); }   /* subfic r0, r0, 6 */
label_806251BC:;
    cpu->gpr[7] = mem_read8(cpu, cpu->gpr[9] + (u32)(s32)0);   /* lbz r7,0(r9) */
label_806251C0:;
    cpu->gpr[0] = tls_rotl32(cpu->gpr[0], 3) & 0xFFFFFFF8u;   /* rlwinm r0, r0, 3, 0, 28 */
label_806251C4:;
    cpu->gpr[8] = mem_read32(cpu, cpu->gpr[3] + (u32)(s32)4);   /* lwz r8,4(r3) */
label_806251C8:;
    { u32 sh = cpu->gpr[0] & 63u; cpu->gpr[0] = (sh > 31u) ? 0u : (cpu->gpr[7] << sh); }   /* slw r0, r7, r0 */
label_806251CC:;
    cpu->gpr[0] = cpu->gpr[8] | cpu->gpr[0];   /* or r0, r8, r0 */
label_806251D0:;
    mem_write32(cpu, cpu->gpr[3] + (u32)(s32)4, cpu->gpr[0]);   /* stw r0,4(r3) */
label_806251D4:;
    cpu->downcount -= 5u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read8(cpu, cpu->gpr[3] + (u32)(s32)19);   /* lbz r0,19(r3) */
label_806251D8:;
    cpu->gpr[9] = cpu->gpr[9] + 1u;   /* addi r9,r9,1 */
label_806251DC:;
    cpu->gpr[12] = cpu->gpr[12] + 1u;   /* addi r12,r12,1 */
label_806251E0:;
    { u32 val_a = (u32)(cpu->gpr[0]); u32 val_b = (u32)(4u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplwi r0, 0x0004 */
label_806251E4:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_806251F8;   /* 4, 2, 0x806251F8 */
label_806251E8:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[3] + (u32)(s32)4);   /* lwz r0,4(r3) */
label_806251EC:;
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 0 */
label_806251F0:;
    if ((cpu->cr & 0x40000000u) == 0u) goto label_806251F8;   /* 4, 1, 0x806251F8 */
label_806251F4:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    mem_write8(cpu, cpu->gpr[3] + (u32)(s32)19, (u8)cpu->gpr[6]);   /* stb r6,19(r3) */
label_806251F8:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { u64 tls_res = (u64)cpu->gpr[10] + (u64)(u32)(s32)-1u;
      cpu->gpr[10] = (u32)tls_res;
      cpu->xer = (cpu->xer & ~0x20000000u) | (((u32)(tls_res >> 32) & 1u) << 29); }   /* addic. r10, r10, -1 */
    { u32 cr_bits = 0; s32 cr_value = (s32)(cpu->gpr[10]);
      if (cr_value < 0)  cr_bits |= 0x8u;
      if (cr_value > 0)  cr_bits |= 0x4u;
      if (cr_value == 0) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }
label_806251FC:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_80625210;   /* 4, 2, 0x80625210 */
label_80625200:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read8(cpu, cpu->gpr[3] + (u32)(s32)19);   /* lbz r0,19(r3) */
label_80625204:;
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 0 */
label_80625208:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_80625210;   /* 12, 2, 0x80625210 */
label_8062520C:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    goto label_80625234;   /* b 0x80625234 */
label_80625210:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read8(cpu, cpu->gpr[3] + (u32)(s32)19);   /* lbz r0,19(r3) */
label_80625214:;
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 0 */
label_80625218:;
    if ((cpu->cr & 0x20000000u) == 0u) {
        if (cpu->downcount <= tls_oracle_chain_threshold())
            return 0x80625178u;   /* loop yield: hand the head back */
        goto label_80625178;
    }   /* 4, 2, 0x80625178 */
label_8062521C:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[11]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r11, 0 */
label_80625220:;
    if ((cpu->cr & 0x40000000u) == 0u) goto label_80625234;   /* 4, 1, 0x80625234 */
label_80625224:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[3] + (u32)(s32)4);   /* lwz r0,4(r3) */
label_80625228:;
    { s32 val_a = (s32)(cpu->gpr[11]); s32 val_b = (s32)(cpu->gpr[0]); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpw r11, r0 */
label_8062522C:;
    if ((cpu->cr & 0x80000000u) == 0u) goto label_80625234;   /* 4, 0, 0x80625234 */
label_80625230:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    mem_write32(cpu, cpu->gpr[3] + (u32)(s32)4, cpu->gpr[11]);   /* stw r11,4(r3) */
label_80625234:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[5] = cpu->gpr[5] - cpu->gpr[12];   /* subf. r5, r12, r5 */
    { u32 cr_bits = 0; s32 cr_value = (s32)(cpu->gpr[5]);
      if (cr_value < 0)  cr_bits |= 0x8u;
      if (cr_value > 0)  cr_bits |= 0x4u;
      if (cr_value == 0) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }
label_80625238:;
    cpu->gpr[4] = cpu->gpr[4] + cpu->gpr[12];   /* add r4, r4, r12 */
label_8062523C:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_8062525C;   /* 4, 2, 0x8062525C */
label_80625240:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read8(cpu, cpu->gpr[3] + (u32)(s32)19);   /* lbz r0,19(r3) */
label_80625244:;
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 0 */
label_80625248:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_80625254;   /* 4, 2, 0x80625254 */
label_8062524C:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[3] + (u32)(s32)4);   /* lwz r3,4(r3) */
label_80625250:;
    goto label_806254C4;   /* b 0x806254C4 */
label_80625254:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    cpu->gpr[3] = 4294967295u;   /* li r3,-1 */
label_80625258:;
    goto label_806254C4;   /* b 0x806254C4 */
label_8062525C:;
    cpu->downcount -= 5u;   /* the chunk pays this on entry */
    cpu->gpr[0] = 0u;   /* li r0,0 */
label_80625260:;
    cpu->gpr[6] = 1u;   /* li r6,1 */
label_80625264:;
    cpu->gpr[11] = 3u;   /* li r11,3 */
label_80625268:;
    cpu->gpr[8] = 8u;   /* li r8,8 */
label_8062526C:;
    goto label_80625498;   /* b 0x80625498 */
label_80625278:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[5]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r5, 0 */
label_8062527C:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_80625288;   /* 4, 2, 0x80625288 */
label_80625280:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[3] + (u32)(s32)4);   /* lwz r3,4(r3) */
label_80625284:;
    goto label_806254C4;   /* b 0x806254C4 */
label_80625288:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[7] = mem_read8(cpu, cpu->gpr[3] + (u32)(s32)17);   /* lbz r7,17(r3) */
label_8062528C:;
    cpu->gpr[7] = cpu->gpr[7] & 0x00000080u;   /* rlwinm. r7,r7,0,24,24 */
    { u32 cr_bits = 0; s32 cr_value = (s32)(cpu->gpr[7]);
      if (cr_value < 0)  cr_bits |= 0x8u;
      if (cr_value > 0)  cr_bits |= 0x4u;
      if (cr_value == 0) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }
label_80625290:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_806253AC;   /* 4, 2, 0x806253AC */
label_80625294:;
    cpu->downcount -= 11u;   /* the chunk pays this on entry */
    cpu->gpr[7] = mem_read32(cpu, cpu->gpr[3] + (u32)(s32)0);   /* lwz r7,0(r3) */
label_80625298:;
    cpu->gpr[5] = cpu->gpr[5] + 4294967295u;   /* addi r5,r5,-1 */
label_8062529C:;
    cpu->gpr[9] = mem_read8(cpu, cpu->gpr[4] + (u32)(s32)0);   /* lbz r9,0(r4) */
label_806252A0:;
    cpu->gpr[4] = cpu->gpr[4] + 1u;   /* addi r4,r4,1 */
label_806252A4:;
    mem_write8(cpu, cpu->gpr[7] + (u32)(s32)0, (u8)cpu->gpr[9]);   /* stb r9,0(r7) */
label_806252A8:;
    cpu->gpr[9] = cpu->gpr[7] + 1u;   /* addi r9,r7,1 */
label_806252AC:;
    cpu->gpr[7] = mem_read32(cpu, cpu->gpr[3] + (u32)(s32)4);   /* lwz r7,4(r3) */
label_806252B0:;
    mem_write32(cpu, cpu->gpr[3] + (u32)(s32)0, cpu->gpr[9]);   /* stw r9,0(r3) */
label_806252B4:;
    cpu->gpr[7] = cpu->gpr[7] + 4294967295u;   /* addi r7,r7,-1 */
label_806252B8:;
    mem_write32(cpu, cpu->gpr[3] + (u32)(s32)4, cpu->gpr[7]);   /* stw r7,4(r3) */
label_806252BC:;
    goto label_80625444;   /* b 0x80625444 */
label_806252C8:;
    cpu->downcount -= 6u;   /* the chunk pays this on entry */
    cpu->gpr[7] = mem_read8(cpu, cpu->gpr[3] + (u32)(s32)20);   /* lbz r7,20(r3) */
label_806252CC:;
    cpu->gpr[9] = mem_read8(cpu, cpu->gpr[3] + (u32)(s32)16);   /* lbz r9,16(r3) */
label_806252D0:;
    { s32 val_a = (s32)(cpu->gpr[7]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r7, 0 */
label_806252D4:;
    cpu->gpr[7] = cpu->gpr[9] + 4294967295u;   /* addi r7,r9,-1 */
label_806252D8:;
    mem_write8(cpu, cpu->gpr[3] + (u32)(s32)16, (u8)cpu->gpr[7]);   /* stb r7,16(r3) */
label_806252DC:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_806252F8;   /* 4, 2, 0x806252F8 */
label_806252E0:;
    cpu->downcount -= 6u;   /* the chunk pays this on entry */
    cpu->gpr[7] = mem_read8(cpu, cpu->gpr[4] + (u32)(s32)0);   /* lbz r7,0(r4) */
label_806252E4:;
    cpu->gpr[4] = cpu->gpr[4] + 1u;   /* addi r4,r4,1 */
label_806252E8:;
    mem_write8(cpu, cpu->gpr[3] + (u32)(s32)16, (u8)cpu->gpr[0]);   /* stb r0,16(r3) */
label_806252EC:;
    cpu->gpr[7] = cpu->gpr[7] + 48u;   /* addi r7,r7,48 */
label_806252F0:;
    mem_write32(cpu, cpu->gpr[3] + (u32)(s32)12, cpu->gpr[7]);   /* stw r7,12(r3) */
label_806252F4:;
    goto label_8062539C;   /* b 0x8062539C */
label_806252F8:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[7] = cpu->gpr[7] & 0x000000FFu;   /* rlwinm r7,r7,0,24,31 */
label_806252FC:;
    { s32 val_a = (s32)(cpu->gpr[7]); s32 val_b = (s32)(2u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r7, 2 */
label_80625300:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_80625318;   /* 12, 2, 0x80625318 */
label_80625304:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[7]); s32 val_b = (s32)(1u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r7, 1 */
label_80625308:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_8062536C;   /* 12, 2, 0x8062536C */
label_8062530C:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[7]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r7, 0 */
label_80625310:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_80625388;   /* 12, 2, 0x80625388 */
label_80625314:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    goto label_8062539C;   /* b 0x8062539C */
label_80625318:;
    cpu->downcount -= 6u;   /* the chunk pays this on entry */
    cpu->gpr[7] = mem_read8(cpu, cpu->gpr[4] + (u32)(s32)0);   /* lbz r7,0(r4) */
label_8062531C:;
    cpu->gpr[4] = cpu->gpr[4] + 1u;   /* addi r4,r4,1 */
label_80625320:;
    mem_write32(cpu, cpu->gpr[3] + (u32)(s32)12, cpu->gpr[7]);   /* stw r7,12(r3) */
label_80625324:;
    { u32 value = cpu->gpr[7];
      cpu->gpr[9] = (u32)((s32)value >> 4u);
      cpu->xer = (cpu->xer & ~0x20000000u) | (((value & 0x80000000u) && ((value << (32u - 4u)) != 0)) ? 0x20000000u : 0u); }   /* srawi r9, r7, 4 */
label_80625328:;
    { s32 val_a = (s32)(cpu->gpr[9]); s32 val_b = (s32)(1u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r9, 1 */
label_8062532C:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_80625340;   /* 4, 2, 0x80625340 */
label_80625330:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    cpu->gpr[7] = tls_rotl32(cpu->gpr[7], 16) & 0x000F0000u;   /* rlwinm r7, r7, 16, 12, 15 */
label_80625334:;
    cpu->gpr[7] = cpu->gpr[7] + 4368u;   /* addi r7,r7,4368 */
label_80625338:;
    mem_write32(cpu, cpu->gpr[3] + (u32)(s32)12, cpu->gpr[7]);   /* stw r7,12(r3) */
label_8062533C:;
    goto label_8062539C;   /* b 0x8062539C */
label_80625340:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[9]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r9, 0 */
label_80625344:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_8062535C;   /* 4, 2, 0x8062535C */
label_80625348:;
    cpu->downcount -= 5u;   /* the chunk pays this on entry */
    cpu->gpr[7] = tls_rotl32(cpu->gpr[7], 8) & 0x00000F00u;   /* rlwinm r7, r7, 8, 20, 23 */
label_8062534C:;
    mem_write8(cpu, cpu->gpr[3] + (u32)(s32)16, (u8)cpu->gpr[6]);   /* stb r6,16(r3) */
label_80625350:;
    cpu->gpr[7] = cpu->gpr[7] + 272u;   /* addi r7,r7,272 */
label_80625354:;
    mem_write32(cpu, cpu->gpr[3] + (u32)(s32)12, cpu->gpr[7]);   /* stw r7,12(r3) */
label_80625358:;
    goto label_8062539C;   /* b 0x8062539C */
label_8062535C:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    cpu->gpr[7] = cpu->gpr[7] + 16u;   /* addi r7,r7,16 */
label_80625360:;
    mem_write32(cpu, cpu->gpr[3] + (u32)(s32)12, cpu->gpr[7]);   /* stw r7,12(r3) */
label_80625364:;
    mem_write8(cpu, cpu->gpr[3] + (u32)(s32)16, (u8)cpu->gpr[0]);   /* stb r0,16(r3) */
label_80625368:;
    goto label_8062539C;   /* b 0x8062539C */
label_8062536C:;
    cpu->downcount -= 7u;   /* the chunk pays this on entry */
    cpu->gpr[7] = mem_read8(cpu, cpu->gpr[4] + (u32)(s32)0);   /* lbz r7,0(r4) */
label_80625370:;
    cpu->gpr[4] = cpu->gpr[4] + 1u;   /* addi r4,r4,1 */
label_80625374:;
    cpu->gpr[9] = mem_read32(cpu, cpu->gpr[3] + (u32)(s32)12);   /* lwz r9,12(r3) */
label_80625378:;
    cpu->gpr[7] = tls_rotl32(cpu->gpr[7], 8) & 0xFFFFFF00u;   /* rlwinm r7, r7, 8, 0, 23 */
label_8062537C:;
    cpu->gpr[7] = cpu->gpr[9] + cpu->gpr[7];   /* add r7, r9, r7 */
label_80625380:;
    mem_write32(cpu, cpu->gpr[3] + (u32)(s32)12, cpu->gpr[7]);   /* stw r7,12(r3) */
label_80625384:;
    goto label_8062539C;   /* b 0x8062539C */
label_80625388:;
    cpu->downcount -= 5u;   /* the chunk pays this on entry */
    cpu->gpr[7] = mem_read8(cpu, cpu->gpr[4] + (u32)(s32)0);   /* lbz r7,0(r4) */
label_8062538C:;
    cpu->gpr[4] = cpu->gpr[4] + 1u;   /* addi r4,r4,1 */
label_80625390:;
    cpu->gpr[9] = mem_read32(cpu, cpu->gpr[3] + (u32)(s32)12);   /* lwz r9,12(r3) */
label_80625394:;
    cpu->gpr[7] = cpu->gpr[9] + cpu->gpr[7];   /* add r7, r9, r7 */
label_80625398:;
    mem_write32(cpu, cpu->gpr[3] + (u32)(s32)12, cpu->gpr[7]);   /* stw r7,12(r3) */
label_8062539C:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { u64 tls_res = (u64)cpu->gpr[5] + (u64)(u32)(s32)-1u;
      cpu->gpr[5] = (u32)tls_res;
      cpu->xer = (cpu->xer & ~0x20000000u) | (((u32)(tls_res >> 32) & 1u) << 29); }   /* addic. r5, r5, -1 */
    { u32 cr_bits = 0; s32 cr_value = (s32)(cpu->gpr[5]);
      if (cr_value < 0)  cr_bits |= 0x8u;
      if (cr_value > 0)  cr_bits |= 0x4u;
      if (cr_value == 0) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }
label_806253A0:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_806253AC;   /* 4, 2, 0x806253AC */
label_806253A4:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[3] + (u32)(s32)4);   /* lwz r3,4(r3) */
label_806253A8:;
    goto label_806254C4;   /* b 0x806254C4 */
label_806253AC:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[7] = mem_read8(cpu, cpu->gpr[3] + (u32)(s32)16);   /* lbz r7,16(r3) */
label_806253B0:;
    { s32 val_a = (s32)(cpu->gpr[7]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r7, 0 */
label_806253B4:;
    if ((cpu->cr & 0x20000000u) == 0u) {
        if (cpu->downcount <= tls_oracle_chain_threshold())
            return 0x806252C8u;   /* loop yield: hand the head back */
        goto label_806252C8;
    }   /* 4, 2, 0x806252C8 */
label_806253B8:;
    cpu->downcount -= 12u;   /* the chunk pays this on entry */
    cpu->gpr[10] = mem_read32(cpu, cpu->gpr[3] + (u32)(s32)12);   /* lwz r10,12(r3) */
label_806253BC:;
    cpu->gpr[5] = cpu->gpr[5] + 4294967295u;   /* addi r5,r5,-1 */
label_806253C0:;
    cpu->gpr[12] = mem_read32(cpu, cpu->gpr[3] + (u32)(s32)4);   /* lwz r12,4(r3) */
label_806253C4:;
    { u32 value = cpu->gpr[10];
      cpu->gpr[9] = (u32)((s32)value >> 4u);
      cpu->xer = (cpu->xer & ~0x20000000u) | (((value & 0x80000000u) && ((value << (32u - 4u)) != 0)) ? 0x20000000u : 0u); }   /* srawi r9, r10, 4 */
label_806253C8:;
    cpu->gpr[7] = mem_read8(cpu, cpu->gpr[4] + (u32)(s32)0);   /* lbz r7,0(r4) */
label_806253CC:;
    { s32 val_a = (s32)(cpu->gpr[9]); s32 val_b = (s32)(cpu->gpr[12]); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpw r9, r12 */
label_806253D0:;
    { u32 rot = tls_rotl32(cpu->gpr[10], 8u);
      cpu->gpr[7] = (cpu->gpr[7] & 0xFFFFF0FFu) | (rot & 0x00000F00u); }   /* rlwimi r7, r10, 8, 20, 23 */
label_806253D4:;
    mem_write32(cpu, cpu->gpr[3] + (u32)(s32)12, cpu->gpr[9]);   /* stw r9,12(r3) */
label_806253D8:;
    cpu->gpr[31] = cpu->gpr[7] + 1u;   /* addi r31,r7,1 */
label_806253DC:;
    cpu->gpr[4] = cpu->gpr[4] + 1u;   /* addi r4,r4,1 */
label_806253E0:;
    mem_write8(cpu, cpu->gpr[3] + (u32)(s32)16, (u8)cpu->gpr[11]);   /* stb r11,16(r3) */
label_806253E4:;
    if ((cpu->cr & 0x40000000u) == 0u) { cpu->downcount -= 3u; goto label_80625438; }   /* 4, 1, 0x80625438 */
label_806253E8:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[7] = mem_read32(cpu, cpu->gpr[3] + (u32)(s32)8);   /* lwz r7,8(r3) */
label_806253EC:;
    { s32 val_a = (s32)(cpu->gpr[7]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r7, 0 */
label_806253F0:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_806253FC;   /* 4, 2, 0x806253FC */
label_806253F4:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    cpu->gpr[3] = 4294967292u;   /* li r3,-4 */
label_806253F8:;
    goto label_806254C4;   /* b 0x806254C4 */
label_806253FC:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    mem_write32(cpu, cpu->gpr[3] + (u32)(s32)12, cpu->gpr[12]);   /* stw r12,12(r3) */
label_80625400:;
    cpu->downcount -= 3u; goto label_80625438;   /* b 0x80625438 */
label_80625404:;
    cpu->downcount -= 13u;   /* the chunk pays this on entry */
    cpu->gpr[9] = mem_read32(cpu, cpu->gpr[3] + (u32)(s32)0);   /* lwz r9,0(r3) */
label_80625408:;
    cpu->gpr[7] = cpu->gpr[9] - cpu->gpr[31];   /* subf r7, r31, r9 */
label_8062540C:;
    cpu->gpr[7] = mem_read8(cpu, cpu->gpr[7] + (u32)(s32)0);   /* lbz r7,0(r7) */
label_80625410:;
    mem_write8(cpu, cpu->gpr[9] + (u32)(s32)0, (u8)cpu->gpr[7]);   /* stb r7,0(r9) */
label_80625414:;
    cpu->gpr[10] = mem_read32(cpu, cpu->gpr[3] + (u32)(s32)0);   /* lwz r10,0(r3) */
label_80625418:;
    cpu->gpr[9] = mem_read32(cpu, cpu->gpr[3] + (u32)(s32)4);   /* lwz r9,4(r3) */
label_8062541C:;
    cpu->gpr[7] = mem_read32(cpu, cpu->gpr[3] + (u32)(s32)12);   /* lwz r7,12(r3) */
label_80625420:;
    cpu->gpr[10] = cpu->gpr[10] + 1u;   /* addi r10,r10,1 */
label_80625424:;
    cpu->gpr[9] = cpu->gpr[9] + 4294967295u;   /* addi r9,r9,-1 */
label_80625428:;
    mem_write32(cpu, cpu->gpr[3] + (u32)(s32)0, cpu->gpr[10]);   /* stw r10,0(r3) */
label_8062542C:;
    cpu->gpr[7] = cpu->gpr[7] + 4294967295u;   /* addi r7,r7,-1 */
label_80625430:;
    mem_write32(cpu, cpu->gpr[3] + (u32)(s32)4, cpu->gpr[9]);   /* stw r9,4(r3) */
label_80625434:;
    mem_write32(cpu, cpu->gpr[3] + (u32)(s32)12, cpu->gpr[7]);   /* stw r7,12(r3) */
label_80625438:;
    cpu->gpr[7] = mem_read32(cpu, cpu->gpr[3] + (u32)(s32)12);   /* lwz r7,12(r3) */
label_8062543C:;
    { s32 val_a = (s32)(cpu->gpr[7]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r7, 0 */
label_80625440:;
    if ((cpu->cr & 0x40000000u) != 0u) {
        if (cpu->downcount <= tls_oracle_chain_threshold())
            return 0x80625404u;   /* loop yield: hand the head back */
        goto label_80625404;
    }   /* 12, 1, 0x80625404 */
label_80625444:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[7] = mem_read32(cpu, cpu->gpr[3] + (u32)(s32)4);   /* lwz r7,4(r3) */
label_80625448:;
    { s32 val_a = (s32)(cpu->gpr[7]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r7, 0 */
label_8062544C:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_806254A4;   /* 12, 2, 0x806254A4 */
label_80625450:;
    cpu->downcount -= 6u;   /* the chunk pays this on entry */
    cpu->gpr[9] = mem_read8(cpu, cpu->gpr[3] + (u32)(s32)17);   /* lbz r9,17(r3) */
label_80625454:;
    cpu->gpr[7] = mem_read8(cpu, cpu->gpr[3] + (u32)(s32)18);   /* lbz r7,18(r3) */
label_80625458:;
    cpu->gpr[9] = tls_rotl32(cpu->gpr[9], 1) & 0x000000FEu;   /* rlwinm r9, r9, 1, 24, 30 */
label_8062545C:;
    mem_write8(cpu, cpu->gpr[3] + (u32)(s32)17, (u8)cpu->gpr[9]);   /* stb r9,17(r3) */
label_80625460:;
    cpu->gpr[7] = cpu->gpr[7] + 4294967295u;   /* addi r7,r7,-1 */
label_80625464:;
    mem_write8(cpu, cpu->gpr[3] + (u32)(s32)18, (u8)cpu->gpr[7]);   /* stb r7,18(r3) */
label_80625468:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[7] = mem_read8(cpu, cpu->gpr[3] + (u32)(s32)18);   /* lbz r7,18(r3) */
label_8062546C:;
    { s32 val_a = (s32)(cpu->gpr[7]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r7, 0 */
label_80625470:;
    if ((cpu->cr & 0x20000000u) == 0u) {
        if (cpu->downcount <= tls_oracle_chain_threshold())
            return 0x80625278u;   /* loop yield: hand the head back */
        goto label_80625278;
    }   /* 4, 2, 0x80625278 */
label_80625474:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[5]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r5, 0 */
label_80625478:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_80625484;   /* 4, 2, 0x80625484 */
label_8062547C:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[3] + (u32)(s32)4);   /* lwz r3,4(r3) */
label_80625480:;
    goto label_806254C4;   /* b 0x806254C4 */
label_80625484:;
    cpu->downcount -= 5u;   /* the chunk pays this on entry */
    cpu->gpr[7] = mem_read8(cpu, cpu->gpr[4] + (u32)(s32)0);   /* lbz r7,0(r4) */
label_80625488:;
    cpu->gpr[5] = cpu->gpr[5] + 4294967295u;   /* addi r5,r5,-1 */
label_8062548C:;
    mem_write8(cpu, cpu->gpr[3] + (u32)(s32)17, (u8)cpu->gpr[7]);   /* stb r7,17(r3) */
label_80625490:;
    cpu->gpr[4] = cpu->gpr[4] + 1u;   /* addi r4,r4,1 */
label_80625494:;
    mem_write8(cpu, cpu->gpr[3] + (u32)(s32)18, (u8)cpu->gpr[8]);   /* stb r8,18(r3) */
label_80625498:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[7] = mem_read32(cpu, cpu->gpr[3] + (u32)(s32)4);   /* lwz r7,4(r3) */
label_8062549C:;
    { s32 val_a = (s32)(cpu->gpr[7]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r7, 0 */
label_806254A0:;
    if ((cpu->cr & 0x40000000u) != 0u) {
        if (cpu->downcount <= tls_oracle_chain_threshold())
            return 0x80625468u;   /* loop yield: hand the head back */
        goto label_80625468;
    }   /* 12, 1, 0x80625468 */
label_806254A4:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[3] + (u32)(s32)8);   /* lwz r0,8(r3) */
label_806254A8:;
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 0 */
label_806254AC:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_806254C0;   /* 4, 2, 0x806254C0 */
label_806254B0:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { u32 val_a = (u32)(cpu->gpr[5]); u32 val_b = (u32)(32u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplwi r5, 0x0020 */
label_806254B4:;
    if ((cpu->cr & 0x40000000u) == 0u) goto label_806254C0;   /* 4, 1, 0x806254C0 */
label_806254B8:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    cpu->gpr[3] = 4294967293u;   /* li r3,-3 */
label_806254BC:;
    goto label_806254C4;   /* b 0x806254C4 */
label_806254C0:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    cpu->gpr[3] = 0u;   /* li r3,0 */
label_806254C4:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[31] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)12);   /* lwz r31,12(r1) */
label_806254C8:;
    cpu->gpr[1] = cpu->gpr[1] + 16u;   /* addi r1,r1,16 */
label_806254CC:;
    return cpu->lr;   /* blr */
}
