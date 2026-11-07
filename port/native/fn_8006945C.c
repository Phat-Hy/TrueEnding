/* Port of fn_8006945C (0x8006945C, game_boss.c) - 1 of its pieces, EMITTED by tools/port_emit_pieces.py from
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
// PORT-ROW: 0x8006945C  tls_native_fn_8006945C  pc  none  yield:0x80069288,yield:0x8006949C,yield:0x800694A8,yield:0x800694B8   # piece 0 (returns cpu->lr)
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

u32 tls_native_fn_8006945C(CPUState* cpu) {
    goto label_8006945C;   /* the region is a graph: enter at the row's pc */
label_8006945C:;
    cpu->downcount -= 26u;   /* the chunk pays this on entry */
    { u32 ea = cpu->gpr[1] + (u32)(s32)-128; mem_write32(cpu, ea, cpu->gpr[1]); cpu->gpr[1] = ea; }   /* stwu r1, -128(r1) */
label_80069460:;
    cpu->gpr[0] = cpu->lr;   /* mflr r0 */
label_80069464:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)132, cpu->gpr[0]);   /* stw r0,132(r1) */
label_80069468:;
    { u32 value = cpu->gpr[4];
      cpu->gpr[0] = (u32)((s32)value >> 2u);
      cpu->xer = (cpu->xer & ~0x20000000u) |
             (((value & 0x80000000u) && ((value << (32u - 2)) != 0)) ? 0x20000000u : 0u); }   /* srawi r0, r4, 2 */
label_8006946C:;
    { u32 ea = cpu->gpr[1] + (u32)(s32)84; for (u32 k = 21u; k < 32u; k++) mem_write32(cpu, ea + 4u * (k - 21u), cpu->gpr[k]); }   /* stmw r21, 84(r1) */
label_80069470:;
    { u32 a = cpu->gpr[0];
      u64 wide = (u64)a + ((cpu->xer >> 29) & 1u);
      u32 res = (u32)wide;
      cpu->gpr[25] = res;
      cpu->xer = (cpu->xer & ~0x20000000u) | (((u32)(wide >> 32) & 1u) << 29); }   /* addze r25, r0 */
label_80069474:;
    { u32 value = cpu->gpr[5];
      cpu->gpr[0] = (u32)((s32)value >> 2u);
      cpu->xer = (cpu->xer & ~0x20000000u) |
             (((value & 0x80000000u) && ((value << (32u - 2)) != 0)) ? 0x20000000u : 0u); }   /* srawi r0, r5, 2 */
label_80069478:;
    cpu->gpr[30] = cpu->gpr[3];   /* or r30, r3, r3 */
label_8006947C:;
    cpu->gpr[31] = cpu->gpr[6];   /* or r31, r6, r6 */
label_80069480:;
    cpu->gpr[23] = tls_rotl32(cpu->gpr[4], 2) & 0xFFFFFFFCu;   /* rlwinm r23, r4, 2, 0, 29 */
label_80069484:;
    { u32 a = cpu->gpr[0];
      u64 wide = (u64)a + ((cpu->xer >> 29) & 1u);
      u32 res = (u32)wide;
      cpu->gpr[24] = res;
      cpu->xer = (cpu->xer & ~0x20000000u) | (((u32)(wide >> 32) & 1u) << 29); }   /* addze r24, r0 */
label_80069488:;
    cpu->gpr[22] = 0u;   /* li r22,0 */
label_8006948C:;
    cpu->gpr[27] = 0u;   /* li r27,0 */
label_80069490:;
    cpu->gpr[28] = 0u;   /* li r28,0 */
label_80069494:;
    cpu->gpr[29] = 2u;   /* li r29,2 */
label_80069498:;
    goto label_80069680;   /* b 0x80069680 */
label_8006949C:;
    cpu->downcount -= 7u;   /* the chunk pays this on entry */
    cpu->gpr[26] = (u32)((s32)cpu->gpr[23] * (s32)cpu->gpr[27]);   /* mullw r26, r23, r27 */
label_800694A0:;
    cpu->gpr[21] = 0u;   /* li r21,0 */
label_800694A4:;
    goto label_80069670;   /* b 0x80069670 */
label_800694A8:;
    cpu->downcount -= 5u;   /* the chunk pays this on entry */
    cpu->gpr[7] = cpu->gpr[26];   /* or r7, r26, r26 */
label_800694AC:;
    cpu->gpr[8] = cpu->gpr[1] + 8u;   /* addi r8,r1,8 */
label_800694B0:;
    cpu->gpr[9] = 0u;   /* li r9,0 */
label_800694B4:;
    cpu->ctr = cpu->gpr[29];   /* mtctr r29 */
label_800694B8:;
    cpu->downcount -= 104u;   /* the chunk pays this on entry */
    mem_write8(cpu, cpu->gpr[8] + (u32)(s32)0, (u8)cpu->gpr[28]);   /* stb r28,0(r8) */
label_800694BC:;
    cpu->gpr[6] = cpu->gpr[30] + cpu->gpr[7];   /* add r6, r30, r7 */
label_800694C0:;
    cpu->gpr[10] = cpu->gpr[7] + 4u;   /* addi r10,r7,4 */
label_800694C4:;
    cpu->gpr[5] = mem_read8(cpu, cpu->gpr[6] + (u32)(s32)3);   /* lbz r5,3(r6) */
label_800694C8:;
    mem_write8(cpu, cpu->gpr[8] + (u32)(s32)1, (u8)cpu->gpr[28]);   /* stb r28,1(r8) */
label_800694CC:;
    cpu->gpr[7] = cpu->gpr[7] + cpu->gpr[23];   /* add r7, r7, r23 */
label_800694D0:;
    cpu->gpr[4] = mem_read8(cpu, cpu->gpr[6] + (u32)(s32)0);   /* lbz r4,0(r6) */
label_800694D4:;
    mem_write8(cpu, cpu->gpr[8] + (u32)(s32)2, (u8)cpu->gpr[28]);   /* stb r28,2(r8) */
label_800694D8:;
    cpu->gpr[3] = mem_read8(cpu, cpu->gpr[6] + (u32)(s32)1);   /* lbz r3,1(r6) */
label_800694DC:;
    mem_write8(cpu, cpu->gpr[8] + (u32)(s32)3, (u8)cpu->gpr[5]);   /* stb r5,3(r8) */
label_800694E0:;
    cpu->gpr[0] = mem_read8(cpu, cpu->gpr[6] + (u32)(s32)2);   /* lbz r0,2(r6) */
label_800694E4:;
    cpu->gpr[6] = cpu->gpr[30] + cpu->gpr[10];   /* add r6, r30, r10 */
label_800694E8:;
    mem_write8(cpu, cpu->gpr[8] + (u32)(s32)0, (u8)cpu->gpr[4]);   /* stb r4,0(r8) */
label_800694EC:;
    cpu->gpr[4] = mem_read8(cpu, cpu->gpr[30] + cpu->gpr[10]);   /* lbzx r4, r30, r10 */
label_800694F0:;
    cpu->gpr[10] = cpu->gpr[10] + 4u;   /* addi r10,r10,4 */
label_800694F4:;
    mem_write8(cpu, cpu->gpr[8] + (u32)(s32)1, (u8)cpu->gpr[3]);   /* stb r3,1(r8) */
label_800694F8:;
    cpu->gpr[3] = mem_read8(cpu, cpu->gpr[6] + (u32)(s32)1);   /* lbz r3,1(r6) */
label_800694FC:;
    mem_write8(cpu, cpu->gpr[8] + (u32)(s32)2, (u8)cpu->gpr[0]);   /* stb r0,2(r8) */
label_80069500:;
    cpu->gpr[0] = mem_read8(cpu, cpu->gpr[6] + (u32)(s32)2);   /* lbz r0,2(r6) */
label_80069504:;
    mem_write8(cpu, cpu->gpr[8] + (u32)(s32)3, (u8)cpu->gpr[5]);   /* stb r5,3(r8) */
label_80069508:;
    cpu->gpr[5] = mem_read8(cpu, cpu->gpr[6] + (u32)(s32)3);   /* lbz r5,3(r6) */
label_8006950C:;
    cpu->gpr[6] = cpu->gpr[30] + cpu->gpr[10];   /* add r6, r30, r10 */
label_80069510:;
    mem_write8(cpu, cpu->gpr[8] + (u32)(s32)4, (u8)cpu->gpr[28]);   /* stb r28,4(r8) */
label_80069514:;
    mem_write8(cpu, cpu->gpr[8] + (u32)(s32)5, (u8)cpu->gpr[28]);   /* stb r28,5(r8) */
label_80069518:;
    mem_write8(cpu, cpu->gpr[8] + (u32)(s32)6, (u8)cpu->gpr[28]);   /* stb r28,6(r8) */
label_8006951C:;
    mem_write8(cpu, cpu->gpr[8] + (u32)(s32)7, (u8)cpu->gpr[5]);   /* stb r5,7(r8) */
label_80069520:;
    mem_write8(cpu, cpu->gpr[8] + (u32)(s32)4, (u8)cpu->gpr[4]);   /* stb r4,4(r8) */
label_80069524:;
    cpu->gpr[4] = mem_read8(cpu, cpu->gpr[30] + cpu->gpr[10]);   /* lbzx r4, r30, r10 */
label_80069528:;
    cpu->gpr[10] = cpu->gpr[10] + 4u;   /* addi r10,r10,4 */
label_8006952C:;
    mem_write8(cpu, cpu->gpr[8] + (u32)(s32)5, (u8)cpu->gpr[3]);   /* stb r3,5(r8) */
label_80069530:;
    cpu->gpr[3] = mem_read8(cpu, cpu->gpr[6] + (u32)(s32)1);   /* lbz r3,1(r6) */
label_80069534:;
    mem_write8(cpu, cpu->gpr[8] + (u32)(s32)6, (u8)cpu->gpr[0]);   /* stb r0,6(r8) */
label_80069538:;
    cpu->gpr[0] = mem_read8(cpu, cpu->gpr[6] + (u32)(s32)2);   /* lbz r0,2(r6) */
label_8006953C:;
    mem_write8(cpu, cpu->gpr[8] + (u32)(s32)7, (u8)cpu->gpr[5]);   /* stb r5,7(r8) */
label_80069540:;
    cpu->gpr[5] = mem_read8(cpu, cpu->gpr[6] + (u32)(s32)3);   /* lbz r5,3(r6) */
label_80069544:;
    cpu->gpr[6] = cpu->gpr[30] + cpu->gpr[10];   /* add r6, r30, r10 */
label_80069548:;
    mem_write8(cpu, cpu->gpr[8] + (u32)(s32)9, (u8)cpu->gpr[28]);   /* stb r28,9(r8) */
label_8006954C:;
    mem_write8(cpu, cpu->gpr[8] + (u32)(s32)10, (u8)cpu->gpr[28]);   /* stb r28,10(r8) */
label_80069550:;
    mem_write8(cpu, cpu->gpr[8] + (u32)(s32)11, (u8)cpu->gpr[5]);   /* stb r5,11(r8) */
label_80069554:;
    mem_write8(cpu, cpu->gpr[8] + (u32)(s32)8, (u8)cpu->gpr[4]);   /* stb r4,8(r8) */
label_80069558:;
    cpu->gpr[4] = mem_read8(cpu, cpu->gpr[30] + cpu->gpr[10]);   /* lbzx r4, r30, r10 */
label_8006955C:;
    mem_write8(cpu, cpu->gpr[8] + (u32)(s32)9, (u8)cpu->gpr[3]);   /* stb r3,9(r8) */
label_80069560:;
    cpu->gpr[3] = mem_read8(cpu, cpu->gpr[6] + (u32)(s32)1);   /* lbz r3,1(r6) */
label_80069564:;
    mem_write8(cpu, cpu->gpr[8] + (u32)(s32)10, (u8)cpu->gpr[0]);   /* stb r0,10(r8) */
label_80069568:;
    cpu->gpr[0] = mem_read8(cpu, cpu->gpr[6] + (u32)(s32)2);   /* lbz r0,2(r6) */
label_8006956C:;
    mem_write8(cpu, cpu->gpr[8] + (u32)(s32)11, (u8)cpu->gpr[5]);   /* stb r5,11(r8) */
label_80069570:;
    cpu->gpr[5] = mem_read8(cpu, cpu->gpr[6] + (u32)(s32)3);   /* lbz r5,3(r6) */
label_80069574:;
    mem_write8(cpu, cpu->gpr[8] + (u32)(s32)12, (u8)cpu->gpr[4]);   /* stb r4,12(r8) */
label_80069578:;
    mem_write8(cpu, cpu->gpr[8] + (u32)(s32)13, (u8)cpu->gpr[3]);   /* stb r3,13(r8) */
label_8006957C:;
    mem_write8(cpu, cpu->gpr[8] + (u32)(s32)14, (u8)cpu->gpr[0]);   /* stb r0,14(r8) */
label_80069580:;
    mem_write8(cpu, cpu->gpr[8] + (u32)(s32)15, (u8)cpu->gpr[5]);   /* stb r5,15(r8) */
label_80069584:;
    mem_write8(cpu, cpu->gpr[8] + (u32)(s32)16, (u8)cpu->gpr[28]);   /* stb r28,16(r8) */
label_80069588:;
    cpu->gpr[6] = cpu->gpr[30] + cpu->gpr[7];   /* add r6, r30, r7 */
label_8006958C:;
    cpu->gpr[10] = cpu->gpr[7] + 4u;   /* addi r10,r7,4 */
label_80069590:;
    cpu->gpr[5] = mem_read8(cpu, cpu->gpr[6] + (u32)(s32)3);   /* lbz r5,3(r6) */
label_80069594:;
    mem_write8(cpu, cpu->gpr[8] + (u32)(s32)17, (u8)cpu->gpr[28]);   /* stb r28,17(r8) */
label_80069598:;
    cpu->gpr[7] = cpu->gpr[7] + cpu->gpr[23];   /* add r7, r7, r23 */
label_8006959C:;
    cpu->gpr[4] = mem_read8(cpu, cpu->gpr[6] + (u32)(s32)0);   /* lbz r4,0(r6) */
label_800695A0:;
    cpu->gpr[9] = cpu->gpr[9] + 1u;   /* addi r9,r9,1 */
label_800695A4:;
    mem_write8(cpu, cpu->gpr[8] + (u32)(s32)18, (u8)cpu->gpr[28]);   /* stb r28,18(r8) */
label_800695A8:;
    cpu->gpr[3] = mem_read8(cpu, cpu->gpr[6] + (u32)(s32)1);   /* lbz r3,1(r6) */
label_800695AC:;
    mem_write8(cpu, cpu->gpr[8] + (u32)(s32)19, (u8)cpu->gpr[5]);   /* stb r5,19(r8) */
label_800695B0:;
    cpu->gpr[0] = mem_read8(cpu, cpu->gpr[6] + (u32)(s32)2);   /* lbz r0,2(r6) */
label_800695B4:;
    cpu->gpr[6] = cpu->gpr[30] + cpu->gpr[10];   /* add r6, r30, r10 */
label_800695B8:;
    mem_write8(cpu, cpu->gpr[8] + (u32)(s32)16, (u8)cpu->gpr[4]);   /* stb r4,16(r8) */
label_800695BC:;
    cpu->gpr[4] = mem_read8(cpu, cpu->gpr[30] + cpu->gpr[10]);   /* lbzx r4, r30, r10 */
label_800695C0:;
    cpu->gpr[10] = cpu->gpr[10] + 4u;   /* addi r10,r10,4 */
label_800695C4:;
    mem_write8(cpu, cpu->gpr[8] + (u32)(s32)17, (u8)cpu->gpr[3]);   /* stb r3,17(r8) */
label_800695C8:;
    cpu->gpr[3] = mem_read8(cpu, cpu->gpr[6] + (u32)(s32)1);   /* lbz r3,1(r6) */
label_800695CC:;
    mem_write8(cpu, cpu->gpr[8] + (u32)(s32)18, (u8)cpu->gpr[0]);   /* stb r0,18(r8) */
label_800695D0:;
    cpu->gpr[0] = mem_read8(cpu, cpu->gpr[6] + (u32)(s32)2);   /* lbz r0,2(r6) */
label_800695D4:;
    mem_write8(cpu, cpu->gpr[8] + (u32)(s32)19, (u8)cpu->gpr[5]);   /* stb r5,19(r8) */
label_800695D8:;
    cpu->gpr[5] = mem_read8(cpu, cpu->gpr[6] + (u32)(s32)3);   /* lbz r5,3(r6) */
label_800695DC:;
    cpu->gpr[6] = cpu->gpr[30] + cpu->gpr[10];   /* add r6, r30, r10 */
label_800695E0:;
    mem_write8(cpu, cpu->gpr[8] + (u32)(s32)21, (u8)cpu->gpr[28]);   /* stb r28,21(r8) */
label_800695E4:;
    mem_write8(cpu, cpu->gpr[8] + (u32)(s32)22, (u8)cpu->gpr[28]);   /* stb r28,22(r8) */
label_800695E8:;
    mem_write8(cpu, cpu->gpr[8] + (u32)(s32)23, (u8)cpu->gpr[5]);   /* stb r5,23(r8) */
label_800695EC:;
    mem_write8(cpu, cpu->gpr[8] + (u32)(s32)20, (u8)cpu->gpr[4]);   /* stb r4,20(r8) */
label_800695F0:;
    cpu->gpr[4] = mem_read8(cpu, cpu->gpr[30] + cpu->gpr[10]);   /* lbzx r4, r30, r10 */
label_800695F4:;
    cpu->gpr[10] = cpu->gpr[10] + 4u;   /* addi r10,r10,4 */
label_800695F8:;
    mem_write8(cpu, cpu->gpr[8] + (u32)(s32)21, (u8)cpu->gpr[3]);   /* stb r3,21(r8) */
label_800695FC:;
    cpu->gpr[3] = mem_read8(cpu, cpu->gpr[6] + (u32)(s32)1);   /* lbz r3,1(r6) */
label_80069600:;
    mem_write8(cpu, cpu->gpr[8] + (u32)(s32)22, (u8)cpu->gpr[0]);   /* stb r0,22(r8) */
label_80069604:;
    cpu->gpr[0] = mem_read8(cpu, cpu->gpr[6] + (u32)(s32)2);   /* lbz r0,2(r6) */
label_80069608:;
    mem_write8(cpu, cpu->gpr[8] + (u32)(s32)23, (u8)cpu->gpr[5]);   /* stb r5,23(r8) */
label_8006960C:;
    cpu->gpr[5] = mem_read8(cpu, cpu->gpr[6] + (u32)(s32)3);   /* lbz r5,3(r6) */
label_80069610:;
    cpu->gpr[6] = cpu->gpr[30] + cpu->gpr[10];   /* add r6, r30, r10 */
label_80069614:;
    mem_write8(cpu, cpu->gpr[8] + (u32)(s32)25, (u8)cpu->gpr[28]);   /* stb r28,25(r8) */
label_80069618:;
    mem_write8(cpu, cpu->gpr[8] + (u32)(s32)26, (u8)cpu->gpr[28]);   /* stb r28,26(r8) */
label_8006961C:;
    mem_write8(cpu, cpu->gpr[8] + (u32)(s32)27, (u8)cpu->gpr[5]);   /* stb r5,27(r8) */
label_80069620:;
    mem_write8(cpu, cpu->gpr[8] + (u32)(s32)24, (u8)cpu->gpr[4]);   /* stb r4,24(r8) */
label_80069624:;
    cpu->gpr[4] = mem_read8(cpu, cpu->gpr[30] + cpu->gpr[10]);   /* lbzx r4, r30, r10 */
label_80069628:;
    mem_write8(cpu, cpu->gpr[8] + (u32)(s32)25, (u8)cpu->gpr[3]);   /* stb r3,25(r8) */
label_8006962C:;
    cpu->gpr[3] = mem_read8(cpu, cpu->gpr[6] + (u32)(s32)1);   /* lbz r3,1(r6) */
label_80069630:;
    mem_write8(cpu, cpu->gpr[8] + (u32)(s32)26, (u8)cpu->gpr[0]);   /* stb r0,26(r8) */
label_80069634:;
    cpu->gpr[0] = mem_read8(cpu, cpu->gpr[6] + (u32)(s32)2);   /* lbz r0,2(r6) */
label_80069638:;
    mem_write8(cpu, cpu->gpr[8] + (u32)(s32)27, (u8)cpu->gpr[5]);   /* stb r5,27(r8) */
label_8006963C:;
    cpu->gpr[5] = mem_read8(cpu, cpu->gpr[6] + (u32)(s32)3);   /* lbz r5,3(r6) */
label_80069640:;
    mem_write8(cpu, cpu->gpr[8] + (u32)(s32)28, (u8)cpu->gpr[4]);   /* stb r4,28(r8) */
label_80069644:;
    mem_write8(cpu, cpu->gpr[8] + (u32)(s32)29, (u8)cpu->gpr[3]);   /* stb r3,29(r8) */
label_80069648:;
    mem_write8(cpu, cpu->gpr[8] + (u32)(s32)30, (u8)cpu->gpr[0]);   /* stb r0,30(r8) */
label_8006964C:;
    mem_write8(cpu, cpu->gpr[8] + (u32)(s32)31, (u8)cpu->gpr[5]);   /* stb r5,31(r8) */
label_80069650:;
    cpu->gpr[8] = cpu->gpr[8] + 32u;   /* addi r8,r8,32 */
label_80069654:;
    if ((--cpu->ctr) != 0u) {
        if (cpu->downcount <= tls_oracle_chain_threshold())
            return 0x800694B8u;   /* loop yield: hand the head back */
        goto label_800694B8;
    }   /* 16, 0, 0x800694B8 */
label_80069658:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[4] = cpu->gpr[31];   /* or r4, r31, r31 */
label_8006965C:;
    cpu->gpr[3] = cpu->gpr[1] + 8u;   /* addi r3,r1,8 */
label_80069660:;
    cpu->lr = 0x80069664u;   /* the chunk's bl sets lr before it can suspend */
    if (cpu->downcount <= tls_oracle_chain_threshold())
        return 0x80069288u;   /* the chunk suspends AT the in-chunk call (the callee is BEHIND the site) */
    { s64 tls_cyc = 0;
      u32 tls_y = tls_native_guest_call_yield(cpu, 0x80069288u, &tls_cyc);   /* in-block call 0x80069288 */
      cpu->downcount -= tls_cyc;
      if (tls_y) return tls_y;   /* the callee SUSPENDED: hand it over */ }
    if (tls_native_call_continuation(cpu, 0x80069664u))
        return 0x80069664u;   /* the callee RETURNED and the chunk's return_dispatch test ends the dispatch at the continuation */
label_80069664:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[31] = cpu->gpr[31] + 8u;   /* addi r31,r31,8 */
label_80069668:;
    cpu->gpr[26] = cpu->gpr[26] + 16u;   /* addi r26,r26,16 */
label_8006966C:;
    cpu->gpr[21] = cpu->gpr[21] + 1u;   /* addi r21,r21,1 */
label_80069670:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[21]); s32 val_b = (s32)(cpu->gpr[25]); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpw r21, r25 */
label_80069674:;
    if ((cpu->cr & 0x80000000u) != 0u) {
        if (cpu->downcount <= tls_oracle_chain_threshold())
            return 0x800694A8u;   /* loop yield: hand the head back */
        goto label_800694A8;
    }   /* 12, 0, 0x800694A8 */
label_80069678:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    cpu->gpr[27] = cpu->gpr[27] + 4u;   /* addi r27,r27,4 */
label_8006967C:;
    cpu->gpr[22] = cpu->gpr[22] + 1u;   /* addi r22,r22,1 */
label_80069680:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[22]); s32 val_b = (s32)(cpu->gpr[24]); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpw r22, r24 */
label_80069684:;
    if ((cpu->cr & 0x80000000u) != 0u) {
        if (cpu->downcount <= tls_oracle_chain_threshold())
            return 0x8006949Cu;   /* loop yield: hand the head back */
        goto label_8006949C;
    }   /* 12, 0, 0x8006949C */
label_80069688:;
    cpu->downcount -= 16u;   /* the chunk pays this on entry */
    { u32 ea = cpu->gpr[1] + (u32)(s32)84; for (u32 k = 21u; k < 32u; k++) cpu->gpr[k] = mem_read32(cpu, ea + 4u * (k - 21u)); }   /* lmw r21, 84(r1) */
label_8006968C:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)132);   /* lwz r0,132(r1) */
label_80069690:;
    cpu->lr = cpu->gpr[0];   /* mtlr r0 */
label_80069694:;
    cpu->gpr[1] = cpu->gpr[1] + 128u;   /* addi r1,r1,128 */
label_80069698:;
    return cpu->lr;   /* blr */
}
