/* Port of fn_80616440 (0x80616440, recomp/native/80616440_fn_80616440.c) - 1 of its pieces, EMITTED by tools/port_emit_pieces.py from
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
// PORT-ROW: 0x80616440  tls_native_fn_80616440  pc  none  dyn   # piece 0 (indirect exit: the body returns the target it computes)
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

u32 tls_native_fn_80616440(CPUState* cpu) {
    goto label_80616440;   /* the region is a graph: enter at the row's pc */
label_80616440:;
    { u32 ea = cpu->gpr[1] + (u32)(s32)-32; mem_write32(cpu, ea, cpu->gpr[1]); cpu->gpr[1] = ea; }   /* stwu r1, -32(r1) */
label_80616444:;
    cpu->gpr[0] = cpu->lr;   /* mflr r0 */
label_80616448:;
    cpu->gpr[11] = cpu->gpr[13] + 4294939072u;   /* addi r11,r13,-28224 */
label_8061644C:;
    cpu->gpr[10] = cpu->gpr[13] + 4294939080u;   /* addi r10,r13,-28216 */
label_80616450:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)36, cpu->gpr[0]);   /* stw r0,36(r1) */
label_80616454:;
    cpu->gpr[9] = cpu->gpr[13] + 4294939088u;   /* addi r9,r13,-28208 */
label_80616458:;
    cpu->gpr[12] = mem_read32(cpu, cpu->gpr[3] + (u32)(s32)0);   /* lwz r12,0(r3) */
label_8061645C:;
    cpu->gpr[8] = cpu->gpr[13] + 4294939096u;   /* addi r8,r13,-28200 */
label_80616460:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)28, cpu->gpr[31]);   /* stw r31,28(r1) */
label_80616464:;
    cpu->gpr[7] = cpu->gpr[13] + 4294939104u;   /* addi r7,r13,-28192 */
label_80616468:;
    cpu->gpr[6] = cpu->gpr[13] + 4294939112u;   /* addi r6,r13,-28184 */
label_8061646C:;
    cpu->gpr[31] = cpu->gpr[5];   /* or r31, r5, r5 */
label_80616470:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)24, cpu->gpr[30]);   /* stw r30,24(r1) */
label_80616474:;
    cpu->gpr[30] = cpu->gpr[3];   /* or r30, r3, r3 */
label_80616478:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)20, cpu->gpr[29]);   /* stw r29,20(r1) */
label_8061647C:;
    cpu->gpr[29] = 0xCC010000u;   /* lis r29,-13311 */
label_80616480:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)16, cpu->gpr[28]);   /* stw r28,16(r1) */
label_80616484:;
    cpu->gpr[28] = 97u;   /* li r28,97 */
label_80616488:;
    cpu->gpr[0] = mem_read8(cpu, cpu->gpr[11] + cpu->gpr[5]);   /* lbzx r0, r11, r5 */
label_8061648C:;
    cpu->gpr[11] = mem_read32(cpu, cpu->gpr[3] + (u32)(s32)4);   /* lwz r11,4(r3) */
label_80616490:;
    { u32 rot = tls_rotl32(cpu->gpr[0], 24u);
      cpu->gpr[12] = (cpu->gpr[12] & 0x00FFFFFFu) | (rot & 0xFF000000u); }   /* rlwimi r12, r0, 24, 0, 7 */
label_80616494:;
    cpu->gpr[0] = mem_read8(cpu, cpu->gpr[10] + cpu->gpr[5]);   /* lbzx r0, r10, r5 */
label_80616498:;
    cpu->gpr[10] = mem_read8(cpu, cpu->gpr[9] + cpu->gpr[5]);   /* lbzx r10, r9, r5 */
label_8061649C:;
    { u32 rot = tls_rotl32(cpu->gpr[0], 24u);
      cpu->gpr[11] = (cpu->gpr[11] & 0x00FFFFFFu) | (rot & 0xFF000000u); }   /* rlwimi r11, r0, 24, 0, 7 */
label_806164A0:;
    cpu->gpr[0] = mem_read8(cpu, cpu->gpr[7] + cpu->gpr[5]);   /* lbzx r0, r7, r5 */
label_806164A4:;
    cpu->gpr[8] = mem_read8(cpu, cpu->gpr[8] + cpu->gpr[5]);   /* lbzx r8, r8, r5 */
label_806164A8:;
    cpu->gpr[5] = mem_read8(cpu, cpu->gpr[6] + cpu->gpr[5]);   /* lbzx r5, r6, r5 */
label_806164AC:;
    cpu->gpr[9] = mem_read32(cpu, cpu->gpr[3] + (u32)(s32)8);   /* lwz r9,8(r3) */
label_806164B0:;
    { u32 rot = tls_rotl32(cpu->gpr[10], 24u);
      cpu->gpr[9] = (cpu->gpr[9] & 0x00FFFFFFu) | (rot & 0xFF000000u); }   /* rlwimi r9, r10, 24, 0, 7 */
label_806164B4:;
    mem_write8(cpu, cpu->gpr[29] + (u32)(s32)-32768, (u8)cpu->gpr[28]);   /* stb r28,-32768(r29) */
label_806164B8:;
    cpu->gpr[7] = mem_read32(cpu, cpu->gpr[4] + (u32)(s32)0);   /* lwz r7,0(r4) */
label_806164BC:;
    { u32 rot = tls_rotl32(cpu->gpr[8], 24u);
      cpu->gpr[7] = (cpu->gpr[7] & 0x00FFFFFFu) | (rot & 0xFF000000u); }   /* rlwimi r7, r8, 24, 0, 7 */
label_806164C0:;
    mem_write32(cpu, cpu->gpr[29] + (u32)(s32)-32768, cpu->gpr[12]);   /* stw r12,-32768(r29) */
label_806164C4:;
    cpu->gpr[6] = mem_read32(cpu, cpu->gpr[4] + (u32)(s32)4);   /* lwz r6,4(r4) */
label_806164C8:;
    { u32 rot = tls_rotl32(cpu->gpr[0], 24u);
      cpu->gpr[6] = (cpu->gpr[6] & 0x00FFFFFFu) | (rot & 0xFF000000u); }   /* rlwimi r6, r0, 24, 0, 7 */
label_806164CC:;
    mem_write8(cpu, cpu->gpr[29] + (u32)(s32)-32768, (u8)cpu->gpr[28]);   /* stb r28,-32768(r29) */
label_806164D0:;
    cpu->gpr[0] = mem_read8(cpu, cpu->gpr[3] + (u32)(s32)31);   /* lbz r0,31(r3) */
label_806164D4:;
    mem_write32(cpu, cpu->gpr[29] + (u32)(s32)-32768, cpu->gpr[11]);   /* stw r11,-32768(r29) */
label_806164D8:;
    cpu->gpr[0] = cpu->gpr[0] & 0x00000002u;   /* rlwinm. r0,r0,0,30,30 */
    { u32 cr_bits = 0; s32 cr_value = (s32)(cpu->gpr[0]);
      if (cr_value < 0)  cr_bits |= 0x8u;
      if (cr_value > 0)  cr_bits |= 0x4u;
      if (cr_value == 0) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }
label_806164DC:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[3] + (u32)(s32)12);   /* lwz r0,12(r3) */
label_806164E0:;
    mem_write8(cpu, cpu->gpr[29] + (u32)(s32)-32768, (u8)cpu->gpr[28]);   /* stb r28,-32768(r29) */
label_806164E4:;
    { u32 rot = tls_rotl32(cpu->gpr[5], 24u);
      cpu->gpr[0] = (cpu->gpr[0] & 0x00FFFFFFu) | (rot & 0xFF000000u); }   /* rlwimi r0, r5, 24, 0, 7 */
label_806164E8:;
    mem_write32(cpu, cpu->gpr[29] + (u32)(s32)-32768, cpu->gpr[9]);   /* stw r9,-32768(r29) */
label_806164EC:;
    mem_write8(cpu, cpu->gpr[29] + (u32)(s32)-32768, (u8)cpu->gpr[28]);   /* stb r28,-32768(r29) */
label_806164F0:;
    mem_write32(cpu, cpu->gpr[29] + (u32)(s32)-32768, cpu->gpr[7]);   /* stw r7,-32768(r29) */
label_806164F4:;
    mem_write8(cpu, cpu->gpr[29] + (u32)(s32)-32768, (u8)cpu->gpr[28]);   /* stb r28,-32768(r29) */
label_806164F8:;
    mem_write32(cpu, cpu->gpr[29] + (u32)(s32)-32768, cpu->gpr[6]);   /* stw r6,-32768(r29) */
label_806164FC:;
    mem_write8(cpu, cpu->gpr[29] + (u32)(s32)-32768, (u8)cpu->gpr[28]);   /* stb r28,-32768(r29) */
label_80616500:;
    mem_write32(cpu, cpu->gpr[3] + (u32)(s32)0, cpu->gpr[12]);   /* stw r12,0(r3) */
label_80616504:;
    mem_write32(cpu, cpu->gpr[3] + (u32)(s32)4, cpu->gpr[11]);   /* stw r11,4(r3) */
label_80616508:;
    mem_write32(cpu, cpu->gpr[3] + (u32)(s32)8, cpu->gpr[9]);   /* stw r9,8(r3) */
label_8061650C:;
    mem_write32(cpu, cpu->gpr[4] + (u32)(s32)0, cpu->gpr[7]);   /* stw r7,0(r4) */
label_80616510:;
    mem_write32(cpu, cpu->gpr[4] + (u32)(s32)4, cpu->gpr[6]);   /* stw r6,4(r4) */
label_80616514:;
    mem_write32(cpu, cpu->gpr[3] + (u32)(s32)12, cpu->gpr[0]);   /* stw r0,12(r3) */
label_80616518:;
    mem_write32(cpu, cpu->gpr[29] + (u32)(s32)-32768, cpu->gpr[0]);   /* stw r0,-32768(r29) */
label_8061651C:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_80616554;   /* 4, 2, 0x80616554 */
label_80616520:;
    cpu->gpr[4] = mem_read32(cpu, cpu->gpr[2] + (u32)(s32)376);   /* lwz r4,376(r2) */
label_80616524:;
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[3] + (u32)(s32)24);   /* lwz r3,24(r3) */
label_80616528:;
    cpu->gpr[12] = mem_read32(cpu, cpu->gpr[4] + (u32)(s32)1308);   /* lwz r12,1308(r4) */
label_8061652C:;
    cpu->ctr = cpu->gpr[12];   /* mtctr r12 */
label_80616530:;
    cpu->lr = 0x80616534u;   /* the chunk's bctrl link */
    return cpu->ctr & ~3u;   /* bctrl: the target is DATA-DEPENDENT - the chassis dispatches it */
label_80616554:;
    cpu->gpr[6] = mem_read32(cpu, cpu->gpr[2] + (u32)(s32)376);   /* lwz r6,376(r2) */
label_80616558:;
    cpu->gpr[3] = tls_rotl32(cpu->gpr[31], 2) & 0xFFFFFFFCu;   /* rlwinm r3, r31, 2, 0, 29 */
label_8061655C:;
    cpu->gpr[5] = mem_read32(cpu, cpu->gpr[30] + (u32)(s32)8);   /* lwz r5,8(r30) */
label_80616560:;
    cpu->gpr[0] = 0u;   /* li r0,0 */
label_80616564:;
    cpu->gpr[4] = cpu->gpr[6] + cpu->gpr[3];   /* add r4, r6, r3 */
label_80616568:;
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[30] + (u32)(s32)0);   /* lwz r3,0(r30) */
label_8061656C:;
    mem_write32(cpu, cpu->gpr[4] + (u32)(s32)1380, cpu->gpr[5]);   /* stw r5,1380(r4) */
label_80616570:;
    mem_write32(cpu, cpu->gpr[4] + (u32)(s32)1412, cpu->gpr[3]);   /* stw r3,1412(r4) */
label_80616574:;
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[6] + (u32)(s32)1532);   /* lwz r3,1532(r6) */
label_80616578:;
    cpu->gpr[3] = cpu->gpr[3] | 0x00000001u;   /* ori r3, r3, 0x0001 */
label_8061657C:;
    mem_write32(cpu, cpu->gpr[6] + (u32)(s32)1532, cpu->gpr[3]);   /* stw r3,1532(r6) */
label_80616580:;
    mem_write16(cpu, cpu->gpr[6] + (u32)(s32)2, (u16)cpu->gpr[0]);   /* sth r0,2(r6) */
label_80616584:;
    cpu->gpr[31] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)28);   /* lwz r31,28(r1) */
label_80616588:;
    cpu->gpr[30] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)24);   /* lwz r30,24(r1) */
label_8061658C:;
    cpu->gpr[29] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)20);   /* lwz r29,20(r1) */
label_80616590:;
    cpu->gpr[28] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)16);   /* lwz r28,16(r1) */
label_80616594:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)36);   /* lwz r0,36(r1) */
label_80616598:;
    cpu->lr = cpu->gpr[0];   /* mtlr r0 */
label_8061659C:;
    cpu->gpr[1] = cpu->gpr[1] + 32u;   /* addi r1,r1,32 */
label_806165A0:;
    return cpu->lr;   /* blr */
}
