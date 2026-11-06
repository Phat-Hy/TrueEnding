/* Port of fn_80442FF4 (0x80442FF4, game_gmk_slot_anime.c) - 22 of its pieces, EMITTED by tools/port_emit_pieces.py from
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
// PORT-ROW: 0x80442FF4  tls_native_fn_80442FF4  pc  none  yield:0x80443070,yield:0x80443118   # piece 0 (returns cpu->lr)
// PORT-ROW: 0x80443154  tls_native_fn_80443154  pc  none  yield:0x80443140   # piece 1 (returns cpu->lr)
// PORT-ROW: 0x80443190  tls_native_fn_80443190  pc  none  0x806958E0	0x804431B4   # piece 2
// PORT-ROW: 0x804431B4  tls_native_fn_804431B4  pc  none  0x80006648	0x804431F4   # piece 3
// PORT-ROW: 0x804431F4  tls_native_fn_804431F4  pc  none  yield:0x804431C4   # piece 4 (returns cpu->lr)
// PORT-ROW: 0x8044323C  tls_native_fn_8044323C  pc  none  yield:0x8044320C   # piece 5 (returns cpu->lr)
// PORT-ROW: 0x80443284  tls_native_fn_80443284  pc  none  yield:0x80443254   # piece 6 (returns cpu->lr)
// PORT-ROW: 0x80443298  tls_native_fn_80443298  pc  none  0x80006648	0x804432F0   # piece 7
// PORT-ROW: 0x804432F0  tls_native_fn_804432F0  pc  none  0x80006648	0x80443320   # piece 8
// PORT-ROW: 0x80443320  tls_native_fn_80443320  pc  none  0x80006648	0x80443330   # piece 9
// PORT-ROW: 0x80443330  tls_native_fn_80443330  pc  none  0x802114E0	0x804433DC   # piece 10
// PORT-ROW: 0x804433DC  tls_native_fn_804433DC  pc  none  yield:0x804433D4   # piece 11 (returns cpu->lr)
// PORT-ROW: 0x80443420  tls_native_fn_80443420  pc  none  yield:0x80443430,yield:0x804435B4,yield:0x804435C4   # piece 12 (returns cpu->lr)
// PORT-ROW: 0x80443694  tls_native_fn_80443694  pc  none  yield:0x8044368C   # piece 13 (returns cpu->lr)
// PORT-ROW: 0x8044370C  tls_native_fn_8044370C  pc  none  ret:68,yield:0x80443704   # piece 14 (returns the caller's lr from r1+68 - 4 columns?)
// PORT-ROW: 0x8044373C  tls_native_fn_8044373C  pc  none   # piece 15 (returns cpu->lr)
// PORT-ROW: 0x8044374C  tls_native_fn_8044374C  pc  none  0x800062F8	0x80443760   # piece 16
// PORT-ROW: 0x80443760  tls_native_fn_80443760  pc  none   # piece 17 (returns cpu->lr)
// PORT-ROW: 0x80443770  tls_native_fn_80443770  pc  none   # piece 18 (returns cpu->lr)
// PORT-ROW: 0x80443784  tls_native_fn_80443784  pc  none  yield:0x804437B8   # piece 19 (returns cpu->lr)
// PORT-ROW: 0x80443800  tls_native_fn_80443800  pc  none  yield:0x80443768   # piece 20 (returns cpu->lr)
// PORT-ROW: 0x80443810  tls_native_fn_80443810  pc  none  ret:68,yield:0x80443704,yield:0x8044372C   # piece 21 (returns the caller's lr from r1+68 - 4 columns?)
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

u32 tls_native_fn_80442FF4(CPUState* cpu) {
    goto label_80442FF4;   /* the region is a graph: enter at the row's pc */
label_80442FF4:;
    cpu->downcount -= 24u;   /* the chunk pays this on entry */
    { u32 ea = cpu->gpr[1] + (u32)(s32)-64; mem_write32(cpu, ea, cpu->gpr[1]); cpu->gpr[1] = ea; }   /* stwu r1, -64(r1) */
label_80442FF8:;
    cpu->gpr[0] = cpu->lr;   /* mflr r0 */
label_80442FFC:;
    cpu->gpr[6] = cpu->gpr[3] + 16u;   /* addi r6,r3,16 */
label_80443000:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)68, cpu->gpr[0]);   /* stw r0,68(r1) */
label_80443004:;
    cpu->gpr[0] = cpu->gpr[3] + 24576u;   /* addi r0,r3,24576 */
label_80443008:;
    { u32 val_a = (u32)(cpu->gpr[6]); u32 val_b = (u32)(cpu->gpr[0]); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplw r6, r0 */
label_8044300C:;
    { u32 ea = cpu->gpr[1] + (u32)(s32)20; for (u32 k = 21u; k < 32u; k++) mem_write32(cpu, ea + 4u * (k - 21u), cpu->gpr[k]); }   /* stmw r21, 20(r1) */
label_80443010:;
    cpu->gpr[0] = 0u;   /* li r0,0 */
label_80443014:;
    cpu->gpr[23] = cpu->gpr[3];   /* or r23, r3, r3 */
label_80443018:;
    mem_write32(cpu, cpu->gpr[3] + (u32)(s32)0, cpu->gpr[0]);   /* stw r0,0(r3) */
label_8044301C:;
    mem_write32(cpu, cpu->gpr[3] + (u32)(s32)4, cpu->gpr[0]);   /* stw r0,4(r3) */
label_80443020:;
    mem_write16(cpu, cpu->gpr[3] + (u32)(s32)8, (u16)cpu->gpr[0]);   /* sth r0,8(r3) */
label_80443024:;
    mem_write32(cpu, cpu->gpr[3] + (u32)(s32)12, cpu->gpr[0]);   /* stw r0,12(r3) */
label_80443028:;
    if ((cpu->cr & 0x80000000u) == 0u) goto label_80443130;   /* 4, 0, 0x80443130 */
label_8044302C:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    cpu->gpr[5] = cpu->gpr[3] + 24448u;   /* addi r5,r3,24448 */
label_80443030:;
    cpu->gpr[0] = 0u;   /* li r0,0 */
label_80443034:;
    cpu->gpr[4] = 0u;   /* li r4,0 */
label_80443038:;
    if ((cpu->cr & 0x40000000u) != 0u) goto label_80443040;   /* 12, 1, 0x80443040 */
label_8044303C:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    cpu->gpr[4] = 1u;   /* li r4,1 */
label_80443040:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[4]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r4, 0 */
label_80443044:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_8044304C;   /* 12, 2, 0x8044304C */
label_80443048:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    cpu->gpr[0] = 1u;   /* li r0,1 */
label_8044304C:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 0 */
label_80443050:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_804430F8;   /* 12, 2, 0x804430F8 */
label_80443054:;
    cpu->downcount -= 8u;   /* the chunk pays this on entry */
    cpu->gpr[0] = cpu->gpr[5] + 127u;   /* addi r0,r5,127 */
label_80443058:;
    cpu->gpr[4] = 0u;   /* li r4,0 */
label_8044305C:;
    cpu->gpr[0] = cpu->gpr[0] - cpu->gpr[6];   /* subf r0, r6, r0 */
label_80443060:;
    cpu->gpr[0] = tls_rotl32(cpu->gpr[0], 25) & 0x01FFFFFFu;   /* rlwinm r0, r0, 25, 7, 31 */
label_80443064:;
    cpu->ctr = cpu->gpr[0];   /* mtctr r0 */
label_80443068:;
    { u32 val_a = (u32)(cpu->gpr[6]); u32 val_b = (u32)(cpu->gpr[5]); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplw r6, r5 */
label_8044306C:;
    if ((cpu->cr & 0x80000000u) == 0u) goto label_804430F8;   /* 4, 0, 0x804430F8 */
label_80443070:;
    cpu->downcount -= 34u;   /* the chunk pays this on entry */
    mem_write32(cpu, cpu->gpr[6] + (u32)(s32)0, cpu->gpr[4]);   /* stw r4,0(r6) */
label_80443074:;
    mem_write32(cpu, cpu->gpr[6] + (u32)(s32)4, cpu->gpr[4]);   /* stw r4,4(r6) */
label_80443078:;
    mem_write16(cpu, cpu->gpr[6] + (u32)(s32)8, (u16)cpu->gpr[4]);   /* sth r4,8(r6) */
label_8044307C:;
    mem_write32(cpu, cpu->gpr[6] + (u32)(s32)12, cpu->gpr[4]);   /* stw r4,12(r6) */
label_80443080:;
    mem_write32(cpu, cpu->gpr[6] + (u32)(s32)16, cpu->gpr[4]);   /* stw r4,16(r6) */
label_80443084:;
    mem_write32(cpu, cpu->gpr[6] + (u32)(s32)20, cpu->gpr[4]);   /* stw r4,20(r6) */
label_80443088:;
    mem_write16(cpu, cpu->gpr[6] + (u32)(s32)24, (u16)cpu->gpr[4]);   /* sth r4,24(r6) */
label_8044308C:;
    mem_write32(cpu, cpu->gpr[6] + (u32)(s32)28, cpu->gpr[4]);   /* stw r4,28(r6) */
label_80443090:;
    mem_write32(cpu, cpu->gpr[6] + (u32)(s32)32, cpu->gpr[4]);   /* stw r4,32(r6) */
label_80443094:;
    mem_write32(cpu, cpu->gpr[6] + (u32)(s32)36, cpu->gpr[4]);   /* stw r4,36(r6) */
label_80443098:;
    mem_write16(cpu, cpu->gpr[6] + (u32)(s32)40, (u16)cpu->gpr[4]);   /* sth r4,40(r6) */
label_8044309C:;
    mem_write32(cpu, cpu->gpr[6] + (u32)(s32)44, cpu->gpr[4]);   /* stw r4,44(r6) */
label_804430A0:;
    mem_write32(cpu, cpu->gpr[6] + (u32)(s32)48, cpu->gpr[4]);   /* stw r4,48(r6) */
label_804430A4:;
    mem_write32(cpu, cpu->gpr[6] + (u32)(s32)52, cpu->gpr[4]);   /* stw r4,52(r6) */
label_804430A8:;
    mem_write16(cpu, cpu->gpr[6] + (u32)(s32)56, (u16)cpu->gpr[4]);   /* sth r4,56(r6) */
label_804430AC:;
    mem_write32(cpu, cpu->gpr[6] + (u32)(s32)60, cpu->gpr[4]);   /* stw r4,60(r6) */
label_804430B0:;
    mem_write32(cpu, cpu->gpr[6] + (u32)(s32)64, cpu->gpr[4]);   /* stw r4,64(r6) */
label_804430B4:;
    mem_write32(cpu, cpu->gpr[6] + (u32)(s32)68, cpu->gpr[4]);   /* stw r4,68(r6) */
label_804430B8:;
    mem_write16(cpu, cpu->gpr[6] + (u32)(s32)72, (u16)cpu->gpr[4]);   /* sth r4,72(r6) */
label_804430BC:;
    mem_write32(cpu, cpu->gpr[6] + (u32)(s32)76, cpu->gpr[4]);   /* stw r4,76(r6) */
label_804430C0:;
    mem_write32(cpu, cpu->gpr[6] + (u32)(s32)80, cpu->gpr[4]);   /* stw r4,80(r6) */
label_804430C4:;
    mem_write32(cpu, cpu->gpr[6] + (u32)(s32)84, cpu->gpr[4]);   /* stw r4,84(r6) */
label_804430C8:;
    mem_write16(cpu, cpu->gpr[6] + (u32)(s32)88, (u16)cpu->gpr[4]);   /* sth r4,88(r6) */
label_804430CC:;
    mem_write32(cpu, cpu->gpr[6] + (u32)(s32)92, cpu->gpr[4]);   /* stw r4,92(r6) */
label_804430D0:;
    mem_write32(cpu, cpu->gpr[6] + (u32)(s32)96, cpu->gpr[4]);   /* stw r4,96(r6) */
label_804430D4:;
    mem_write32(cpu, cpu->gpr[6] + (u32)(s32)100, cpu->gpr[4]);   /* stw r4,100(r6) */
label_804430D8:;
    mem_write16(cpu, cpu->gpr[6] + (u32)(s32)104, (u16)cpu->gpr[4]);   /* sth r4,104(r6) */
label_804430DC:;
    mem_write32(cpu, cpu->gpr[6] + (u32)(s32)108, cpu->gpr[4]);   /* stw r4,108(r6) */
label_804430E0:;
    mem_write32(cpu, cpu->gpr[6] + (u32)(s32)112, cpu->gpr[4]);   /* stw r4,112(r6) */
label_804430E4:;
    mem_write32(cpu, cpu->gpr[6] + (u32)(s32)116, cpu->gpr[4]);   /* stw r4,116(r6) */
label_804430E8:;
    mem_write16(cpu, cpu->gpr[6] + (u32)(s32)120, (u16)cpu->gpr[4]);   /* sth r4,120(r6) */
label_804430EC:;
    mem_write32(cpu, cpu->gpr[6] + (u32)(s32)124, cpu->gpr[4]);   /* stw r4,124(r6) */
label_804430F0:;
    cpu->gpr[6] = cpu->gpr[6] + 128u;   /* addi r6,r6,128 */
label_804430F4:;
    if ((--cpu->ctr) != 0u) {
        if (cpu->downcount <= tls_oracle_chain_threshold())
            return 0x80443070u;   /* loop yield: hand the head back */
        goto label_80443070;
    }   /* 16, 0, 0x80443070 */
label_804430F8:;
    cpu->downcount -= 9u;   /* the chunk pays this on entry */
    cpu->gpr[4] = cpu->gpr[3] + 24576u;   /* addi r4,r3,24576 */
label_804430FC:;
    cpu->gpr[5] = 0u;   /* li r5,0 */
label_80443100:;
    cpu->gpr[0] = cpu->gpr[4] + 15u;   /* addi r0,r4,15 */
label_80443104:;
    cpu->gpr[0] = cpu->gpr[0] - cpu->gpr[6];   /* subf r0, r6, r0 */
label_80443108:;
    cpu->gpr[0] = tls_rotl32(cpu->gpr[0], 28) & 0x0FFFFFFFu;   /* rlwinm r0, r0, 28, 4, 31 */
label_8044310C:;
    cpu->ctr = cpu->gpr[0];   /* mtctr r0 */
label_80443110:;
    { u32 val_a = (u32)(cpu->gpr[6]); u32 val_b = (u32)(cpu->gpr[4]); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplw r6, r4 */
label_80443114:;
    if ((cpu->cr & 0x80000000u) == 0u) goto label_80443130;   /* 4, 0, 0x80443130 */
label_80443118:;
    cpu->downcount -= 6u;   /* the chunk pays this on entry */
    mem_write32(cpu, cpu->gpr[6] + (u32)(s32)0, cpu->gpr[5]);   /* stw r5,0(r6) */
label_8044311C:;
    mem_write32(cpu, cpu->gpr[6] + (u32)(s32)4, cpu->gpr[5]);   /* stw r5,4(r6) */
label_80443120:;
    mem_write16(cpu, cpu->gpr[6] + (u32)(s32)8, (u16)cpu->gpr[5]);   /* sth r5,8(r6) */
label_80443124:;
    mem_write32(cpu, cpu->gpr[6] + (u32)(s32)12, cpu->gpr[5]);   /* stw r5,12(r6) */
label_80443128:;
    cpu->gpr[6] = cpu->gpr[6] + 16u;   /* addi r6,r6,16 */
label_8044312C:;
    if ((--cpu->ctr) != 0u) {
        if (cpu->downcount <= tls_oracle_chain_threshold())
            return 0x80443118u;   /* loop yield: hand the head back */
        goto label_80443118;
    }   /* 16, 0, 0x80443118 */
label_80443130:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    cpu->gpr[21] = 0u;   /* li r21,0 */
label_80443134:;
    mem_write32(cpu, cpu->gpr[3] + (u32)(s32)24604, cpu->gpr[21]);   /* stw r21,24604(r3) */
label_80443138:;
    cpu->gpr[22] = cpu->gpr[3] + 24608u;   /* addi r22,r3,24608 */
label_8044313C:;
    cpu->gpr[24] = cpu->gpr[3] + 25760u;   /* addi r24,r3,25760 */
label_80443140:;
    cpu->downcount -= 5u;   /* the chunk pays this on entry */
    mem_write32(cpu, cpu->gpr[22] + (u32)(s32)0, cpu->gpr[21]);   /* stw r21,0(r22) */
label_80443144:;
    cpu->gpr[3] = cpu->gpr[22] + 4u;   /* addi r3,r22,4 */
label_80443148:;
    cpu->gpr[4] = 0u;   /* li r4,0 */
label_8044314C:;
    cpu->gpr[5] = 124u;   /* li r5,124 */
label_80443150:;
    cpu->lr = 0x80443154u;   /* continuation of the call at 80443150 */
    return 0x80006648u;
}

u32 tls_native_fn_80443154(CPUState* cpu) {
    goto label_80443154;   /* the region is a graph: enter at the row's pc */
label_80443140:;
    cpu->downcount -= 5u;   /* the chunk pays this on entry */
    mem_write32(cpu, cpu->gpr[22] + (u32)(s32)0, cpu->gpr[21]);   /* stw r21,0(r22) */
label_80443144:;
    cpu->gpr[3] = cpu->gpr[22] + 4u;   /* addi r3,r22,4 */
label_80443148:;
    cpu->gpr[4] = 0u;   /* li r4,0 */
label_8044314C:;
    cpu->gpr[5] = 124u;   /* li r5,124 */
label_80443150:;
    cpu->lr = 0x80443154u;   /* continuation of the call at 80443150 */
    return 0x80006648u;
label_80443154:;
    cpu->downcount -= 7u;   /* the chunk pays this on entry */
    mem_write32(cpu, cpu->gpr[22] + (u32)(s32)128, cpu->gpr[21]);   /* stw r21,128(r22) */
label_80443158:;
    mem_write32(cpu, cpu->gpr[22] + (u32)(s32)132, cpu->gpr[21]);   /* stw r21,132(r22) */
label_8044315C:;
    mem_write32(cpu, cpu->gpr[22] + (u32)(s32)136, cpu->gpr[21]);   /* stw r21,136(r22) */
label_80443160:;
    mem_write32(cpu, cpu->gpr[22] + (u32)(s32)140, cpu->gpr[21]);   /* stw r21,140(r22) */
label_80443164:;
    cpu->gpr[22] = cpu->gpr[22] + 144u;   /* addi r22,r22,144 */
label_80443168:;
    { u32 val_a = (u32)(cpu->gpr[22]); u32 val_b = (u32)(cpu->gpr[24]); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplw r22, r24 */
label_8044316C:;
    if ((cpu->cr & 0x80000000u) != 0u) {
        if (cpu->downcount <= tls_oracle_chain_threshold())
            return 0x80443140u;   /* loop yield: hand the head back */
        goto label_80443140;
    }   /* 12, 0, 0x80443140 */
label_80443170:;
    cpu->downcount -= 8u;   /* the chunk pays this on entry */
    cpu->gpr[4] = 0x80130000u;   /* lis r4,-32749 */
label_80443174:;
    cpu->gpr[5] = 0x80130000u;   /* lis r5,-32749 */
label_80443178:;
    cpu->gpr[3] = cpu->gpr[23] + 25836u;   /* addi r3,r23,25836 */
label_8044317C:;
    cpu->gpr[6] = 1084u;   /* li r6,1084 */
label_80443180:;
    cpu->gpr[4] = cpu->gpr[4] + 4294946992u;   /* addi r4,r4,-20304 */
label_80443184:;
    cpu->gpr[5] = cpu->gpr[5] + 4294947752u;   /* addi r5,r5,-19544 */
label_80443188:;
    cpu->gpr[7] = 7u;   /* li r7,7 */
label_8044318C:;
    cpu->lr = 0x80443190u;   /* continuation of the call at 8044318C */
    return 0x806958E0u;
}

u32 tls_native_fn_80443190(CPUState* cpu) {
    cpu->gpr[3] = cpu->gpr[23] + 0x00010000u;   /* addis r3,r23,1 */
    cpu->gpr[4] = 0x803C0000u;   /* lis r4,-32708 */
    cpu->gpr[5] = 0x80120000u;   /* lis r5,-32750 */
    cpu->gpr[6] = 724u;   /* li r6,724 */
    cpu->gpr[4] = cpu->gpr[4] + 4294947776u;   /* addi r4,r4,-19520 */
    cpu->gpr[7] = 28u;   /* li r7,28 */
    cpu->gpr[5] = cpu->gpr[5] + 4294942412u;   /* addi r5,r5,-24884 */
    cpu->gpr[3] = cpu->gpr[3] + 4294935632u;   /* addi r3,r3,-31664 */
    cpu->lr = 0x804431B4u;
    return 0x806958E0u;
}

u32 tls_native_fn_804431B4(CPUState* cpu) {
    cpu->gpr[22] = cpu->gpr[23] + 0x00010000u;   /* addis r22,r23,1 */
    cpu->gpr[21] = 4294967295u;   /* li r21,-1 */
    cpu->gpr[24] = cpu->gpr[22] + 4294956352u;   /* addi r24,r22,-10944 */
    cpu->gpr[22] = cpu->gpr[22] + 4294955904u;   /* addi r22,r22,-11392 */
    mem_write32(cpu, cpu->gpr[22] + (u32)(s32)0, cpu->gpr[21]);   /* stw r21,0(r22) */
    cpu->gpr[3] = cpu->gpr[22] + 32u;   /* addi r3,r22,32 */
    cpu->gpr[4] = 0u;   /* li r4,0 */
    cpu->gpr[5] = 32u;   /* li r5,32 */
    mem_write32(cpu, cpu->gpr[22] + (u32)(s32)4, cpu->gpr[21]);   /* stw r21,4(r22) */
    mem_write32(cpu, cpu->gpr[22] + (u32)(s32)8, cpu->gpr[21]);   /* stw r21,8(r22) */
    mem_write32(cpu, cpu->gpr[22] + (u32)(s32)12, cpu->gpr[21]);   /* stw r21,12(r22) */
    mem_write32(cpu, cpu->gpr[22] + (u32)(s32)16, cpu->gpr[21]);   /* stw r21,16(r22) */
    mem_write32(cpu, cpu->gpr[22] + (u32)(s32)20, cpu->gpr[21]);   /* stw r21,20(r22) */
    mem_write32(cpu, cpu->gpr[22] + (u32)(s32)24, cpu->gpr[21]);   /* stw r21,24(r22) */
    mem_write32(cpu, cpu->gpr[22] + (u32)(s32)28, cpu->gpr[21]);   /* stw r21,28(r22) */
    cpu->lr = 0x804431F4u;
    return 0x80006648u;
}

u32 tls_native_fn_804431F4(CPUState* cpu) {
    goto label_804431F4;   /* the region is a graph: enter at the row's pc */
label_804431C4:;
    cpu->downcount -= 12u;   /* the chunk pays this on entry */
    mem_write32(cpu, cpu->gpr[22] + (u32)(s32)0, cpu->gpr[21]);   /* stw r21,0(r22) */
label_804431C8:;
    cpu->gpr[3] = cpu->gpr[22] + 32u;   /* addi r3,r22,32 */
label_804431CC:;
    cpu->gpr[4] = 0u;   /* li r4,0 */
label_804431D0:;
    cpu->gpr[5] = 32u;   /* li r5,32 */
label_804431D4:;
    mem_write32(cpu, cpu->gpr[22] + (u32)(s32)4, cpu->gpr[21]);   /* stw r21,4(r22) */
label_804431D8:;
    mem_write32(cpu, cpu->gpr[22] + (u32)(s32)8, cpu->gpr[21]);   /* stw r21,8(r22) */
label_804431DC:;
    mem_write32(cpu, cpu->gpr[22] + (u32)(s32)12, cpu->gpr[21]);   /* stw r21,12(r22) */
label_804431E0:;
    mem_write32(cpu, cpu->gpr[22] + (u32)(s32)16, cpu->gpr[21]);   /* stw r21,16(r22) */
label_804431E4:;
    mem_write32(cpu, cpu->gpr[22] + (u32)(s32)20, cpu->gpr[21]);   /* stw r21,20(r22) */
label_804431E8:;
    mem_write32(cpu, cpu->gpr[22] + (u32)(s32)24, cpu->gpr[21]);   /* stw r21,24(r22) */
label_804431EC:;
    mem_write32(cpu, cpu->gpr[22] + (u32)(s32)28, cpu->gpr[21]);   /* stw r21,28(r22) */
label_804431F0:;
    cpu->lr = 0x804431F4u;   /* continuation of the call at 804431F0 */
    return 0x80006648u;
label_804431F4:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[22] = cpu->gpr[22] + 64u;   /* addi r22,r22,64 */
label_804431F8:;
    { u32 val_a = (u32)(cpu->gpr[22]); u32 val_b = (u32)(cpu->gpr[24]); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplw r22, r24 */
label_804431FC:;
    if ((cpu->cr & 0x80000000u) != 0u) {
        if (cpu->downcount <= tls_oracle_chain_threshold())
            return 0x804431C4u;   /* loop yield: hand the head back */
        goto label_804431C4;
    }   /* 12, 0, 0x804431C4 */
label_80443200:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[3] = cpu->gpr[23] + 0x00010000u;   /* addis r3,r23,1 */
label_80443204:;
    cpu->gpr[21] = 4294967295u;   /* li r21,-1 */
label_80443208:;
    cpu->gpr[22] = cpu->gpr[3] + 4294957376u;   /* addi r22,r3,-9920 */
label_8044320C:;
    cpu->downcount -= 12u;   /* the chunk pays this on entry */
    mem_write32(cpu, cpu->gpr[24] + (u32)(s32)0, cpu->gpr[21]);   /* stw r21,0(r24) */
label_80443210:;
    cpu->gpr[3] = cpu->gpr[24] + 32u;   /* addi r3,r24,32 */
label_80443214:;
    cpu->gpr[4] = 0u;   /* li r4,0 */
label_80443218:;
    cpu->gpr[5] = 32u;   /* li r5,32 */
label_8044321C:;
    mem_write32(cpu, cpu->gpr[24] + (u32)(s32)4, cpu->gpr[21]);   /* stw r21,4(r24) */
label_80443220:;
    mem_write32(cpu, cpu->gpr[24] + (u32)(s32)8, cpu->gpr[21]);   /* stw r21,8(r24) */
label_80443224:;
    mem_write32(cpu, cpu->gpr[24] + (u32)(s32)12, cpu->gpr[21]);   /* stw r21,12(r24) */
label_80443228:;
    mem_write32(cpu, cpu->gpr[24] + (u32)(s32)16, cpu->gpr[21]);   /* stw r21,16(r24) */
label_8044322C:;
    mem_write32(cpu, cpu->gpr[24] + (u32)(s32)20, cpu->gpr[21]);   /* stw r21,20(r24) */
label_80443230:;
    mem_write32(cpu, cpu->gpr[24] + (u32)(s32)24, cpu->gpr[21]);   /* stw r21,24(r24) */
label_80443234:;
    mem_write32(cpu, cpu->gpr[24] + (u32)(s32)28, cpu->gpr[21]);   /* stw r21,28(r24) */
label_80443238:;
    cpu->lr = 0x8044323Cu;   /* continuation of the call at 80443238 */
    return 0x80006648u;
}

u32 tls_native_fn_8044323C(CPUState* cpu) {
    goto label_8044323C;   /* the region is a graph: enter at the row's pc */
label_8044320C:;
    cpu->downcount -= 12u;   /* the chunk pays this on entry */
    mem_write32(cpu, cpu->gpr[24] + (u32)(s32)0, cpu->gpr[21]);   /* stw r21,0(r24) */
label_80443210:;
    cpu->gpr[3] = cpu->gpr[24] + 32u;   /* addi r3,r24,32 */
label_80443214:;
    cpu->gpr[4] = 0u;   /* li r4,0 */
label_80443218:;
    cpu->gpr[5] = 32u;   /* li r5,32 */
label_8044321C:;
    mem_write32(cpu, cpu->gpr[24] + (u32)(s32)4, cpu->gpr[21]);   /* stw r21,4(r24) */
label_80443220:;
    mem_write32(cpu, cpu->gpr[24] + (u32)(s32)8, cpu->gpr[21]);   /* stw r21,8(r24) */
label_80443224:;
    mem_write32(cpu, cpu->gpr[24] + (u32)(s32)12, cpu->gpr[21]);   /* stw r21,12(r24) */
label_80443228:;
    mem_write32(cpu, cpu->gpr[24] + (u32)(s32)16, cpu->gpr[21]);   /* stw r21,16(r24) */
label_8044322C:;
    mem_write32(cpu, cpu->gpr[24] + (u32)(s32)20, cpu->gpr[21]);   /* stw r21,20(r24) */
label_80443230:;
    mem_write32(cpu, cpu->gpr[24] + (u32)(s32)24, cpu->gpr[21]);   /* stw r21,24(r24) */
label_80443234:;
    mem_write32(cpu, cpu->gpr[24] + (u32)(s32)28, cpu->gpr[21]);   /* stw r21,28(r24) */
label_80443238:;
    cpu->lr = 0x8044323Cu;   /* continuation of the call at 80443238 */
    return 0x80006648u;
label_8044323C:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[24] = cpu->gpr[24] + 64u;   /* addi r24,r24,64 */
label_80443240:;
    { u32 val_a = (u32)(cpu->gpr[24]); u32 val_b = (u32)(cpu->gpr[22]); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplw r24, r22 */
label_80443244:;
    if ((cpu->cr & 0x80000000u) != 0u) {
        if (cpu->downcount <= tls_oracle_chain_threshold())
            return 0x8044320Cu;   /* loop yield: hand the head back */
        goto label_8044320C;
    }   /* 12, 0, 0x8044320C */
label_80443248:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[3] = cpu->gpr[23] + 0x00010000u;   /* addis r3,r23,1 */
label_8044324C:;
    cpu->gpr[21] = 4294967295u;   /* li r21,-1 */
label_80443250:;
    cpu->gpr[25] = cpu->gpr[3] + 4294957824u;   /* addi r25,r3,-9472 */
label_80443254:;
    cpu->downcount -= 12u;   /* the chunk pays this on entry */
    mem_write32(cpu, cpu->gpr[22] + (u32)(s32)0, cpu->gpr[21]);   /* stw r21,0(r22) */
label_80443258:;
    cpu->gpr[3] = cpu->gpr[22] + 32u;   /* addi r3,r22,32 */
label_8044325C:;
    cpu->gpr[4] = 0u;   /* li r4,0 */
label_80443260:;
    cpu->gpr[5] = 32u;   /* li r5,32 */
label_80443264:;
    mem_write32(cpu, cpu->gpr[22] + (u32)(s32)4, cpu->gpr[21]);   /* stw r21,4(r22) */
label_80443268:;
    mem_write32(cpu, cpu->gpr[22] + (u32)(s32)8, cpu->gpr[21]);   /* stw r21,8(r22) */
label_8044326C:;
    mem_write32(cpu, cpu->gpr[22] + (u32)(s32)12, cpu->gpr[21]);   /* stw r21,12(r22) */
label_80443270:;
    mem_write32(cpu, cpu->gpr[22] + (u32)(s32)16, cpu->gpr[21]);   /* stw r21,16(r22) */
label_80443274:;
    mem_write32(cpu, cpu->gpr[22] + (u32)(s32)20, cpu->gpr[21]);   /* stw r21,20(r22) */
label_80443278:;
    mem_write32(cpu, cpu->gpr[22] + (u32)(s32)24, cpu->gpr[21]);   /* stw r21,24(r22) */
label_8044327C:;
    mem_write32(cpu, cpu->gpr[22] + (u32)(s32)28, cpu->gpr[21]);   /* stw r21,28(r22) */
label_80443280:;
    cpu->lr = 0x80443284u;   /* continuation of the call at 80443280 */
    return 0x80006648u;
}

u32 tls_native_fn_80443284(CPUState* cpu) {
    goto label_80443284;   /* the region is a graph: enter at the row's pc */
label_80443254:;
    cpu->downcount -= 12u;   /* the chunk pays this on entry */
    mem_write32(cpu, cpu->gpr[22] + (u32)(s32)0, cpu->gpr[21]);   /* stw r21,0(r22) */
label_80443258:;
    cpu->gpr[3] = cpu->gpr[22] + 32u;   /* addi r3,r22,32 */
label_8044325C:;
    cpu->gpr[4] = 0u;   /* li r4,0 */
label_80443260:;
    cpu->gpr[5] = 32u;   /* li r5,32 */
label_80443264:;
    mem_write32(cpu, cpu->gpr[22] + (u32)(s32)4, cpu->gpr[21]);   /* stw r21,4(r22) */
label_80443268:;
    mem_write32(cpu, cpu->gpr[22] + (u32)(s32)8, cpu->gpr[21]);   /* stw r21,8(r22) */
label_8044326C:;
    mem_write32(cpu, cpu->gpr[22] + (u32)(s32)12, cpu->gpr[21]);   /* stw r21,12(r22) */
label_80443270:;
    mem_write32(cpu, cpu->gpr[22] + (u32)(s32)16, cpu->gpr[21]);   /* stw r21,16(r22) */
label_80443274:;
    mem_write32(cpu, cpu->gpr[22] + (u32)(s32)20, cpu->gpr[21]);   /* stw r21,20(r22) */
label_80443278:;
    mem_write32(cpu, cpu->gpr[22] + (u32)(s32)24, cpu->gpr[21]);   /* stw r21,24(r22) */
label_8044327C:;
    mem_write32(cpu, cpu->gpr[22] + (u32)(s32)28, cpu->gpr[21]);   /* stw r21,28(r22) */
label_80443280:;
    cpu->lr = 0x80443284u;   /* continuation of the call at 80443280 */
    return 0x80006648u;
label_80443284:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[22] = cpu->gpr[22] + 64u;   /* addi r22,r22,64 */
label_80443288:;
    { u32 val_a = (u32)(cpu->gpr[22]); u32 val_b = (u32)(cpu->gpr[25]); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplw r22, r25 */
label_8044328C:;
    if ((cpu->cr & 0x80000000u) != 0u) {
        if (cpu->downcount <= tls_oracle_chain_threshold())
            return 0x80443254u;   /* loop yield: hand the head back */
        goto label_80443254;
    }   /* 12, 0, 0x80443254 */
label_80443290:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    cpu->gpr[3] = cpu->gpr[25];   /* or r3, r25, r25 */
label_80443294:;
    cpu->lr = 0x80443298u;   /* continuation of the call at 80443294 */
    return 0x80473E74u;
}

u32 tls_native_fn_80443298(CPUState* cpu) {
    cpu->gpr[3] = 0x80790000u;   /* lis r3,-32647 */
    cpu->gpr[6] = cpu->gpr[23] + 0x00010000u;   /* addis r6,r23,1 */
    cpu->gpr[22] = 0u;   /* li r22,0 */
    cpu->gpr[24] = 1u;   /* li r24,1 */
    cpu->gpr[21] = 4294967295u;   /* li r21,-1 */
    cpu->gpr[3] = cpu->gpr[3] + 4294966192u;   /* addi r3,r3,-1104 */
    mem_write32(cpu, cpu->gpr[25] + (u32)(s32)0, cpu->gpr[3]);   /* stw r3,0(r25) */
    cpu->gpr[3] = cpu->gpr[6] + 4294958900u;   /* addi r3,r6,-8396 */
    cpu->gpr[4] = 0u;   /* li r4,0 */
    cpu->gpr[5] = 124u;   /* li r5,124 */
    mem_write32(cpu, cpu->gpr[6] + (u32)(s32)-9464, cpu->gpr[24]);   /* stw r24,-9464(r6) */
    mem_write32(cpu, cpu->gpr[6] + (u32)(s32)-9460, cpu->gpr[24]);   /* stw r24,-9460(r6) */
    mem_write32(cpu, cpu->gpr[6] + (u32)(s32)-9456, cpu->gpr[24]);   /* stw r24,-9456(r6) */
    mem_write32(cpu, cpu->gpr[6] + (u32)(s32)-9452, cpu->gpr[22]);   /* stw r22,-9452(r6) */
    mem_write32(cpu, cpu->gpr[6] + (u32)(s32)-9448, cpu->gpr[21]);   /* stw r21,-9448(r6) */
    mem_write32(cpu, cpu->gpr[6] + (u32)(s32)-9444, cpu->gpr[21]);   /* stw r21,-9444(r6) */
    mem_write32(cpu, cpu->gpr[6] + (u32)(s32)-9440, cpu->gpr[21]);   /* stw r21,-9440(r6) */
    mem_write32(cpu, cpu->gpr[6] + (u32)(s32)-9436, cpu->gpr[22]);   /* stw r22,-9436(r6) */
    mem_write32(cpu, cpu->gpr[6] + (u32)(s32)-9432, cpu->gpr[22]);   /* stw r22,-9432(r6) */
    mem_write32(cpu, cpu->gpr[6] + (u32)(s32)-9428, cpu->gpr[22]);   /* stw r22,-9428(r6) */
    mem_write32(cpu, cpu->gpr[6] + (u32)(s32)-8400, cpu->gpr[22]);   /* stw r22,-8400(r6) */
    cpu->lr = 0x804432F0u;
    return 0x80006648u;
}

u32 tls_native_fn_804432F0(CPUState* cpu) {
    cpu->gpr[6] = cpu->gpr[23] + 0x00010000u;   /* addis r6,r23,1 */
    cpu->gpr[0] = 1000u;   /* li r0,1000 */
    mem_write32(cpu, cpu->gpr[6] + (u32)(s32)-8272, cpu->gpr[22]);   /* stw r22,-8272(r6) */
    cpu->gpr[3] = cpu->gpr[23] + 24580u;   /* addi r3,r23,24580 */
    cpu->gpr[4] = 0u;   /* li r4,0 */
    cpu->gpr[5] = 8u;   /* li r5,8 */
    mem_write32(cpu, cpu->gpr[6] + (u32)(s32)-8268, cpu->gpr[22]);   /* stw r22,-8268(r6) */
    mem_write32(cpu, cpu->gpr[6] + (u32)(s32)-8264, cpu->gpr[22]);   /* stw r22,-8264(r6) */
    mem_write32(cpu, cpu->gpr[6] + (u32)(s32)-8260, cpu->gpr[22]);   /* stw r22,-8260(r6) */
    mem_write32(cpu, cpu->gpr[6] + (u32)(s32)-8256, cpu->gpr[22]);   /* stw r22,-8256(r6) */
    mem_write32(cpu, cpu->gpr[23] + (u32)(s32)24576, cpu->gpr[0]);   /* stw r0,24576(r23) */
    cpu->lr = 0x80443320u;
    return 0x80006648u;
}

u32 tls_native_fn_80443320(CPUState* cpu) {
    cpu->gpr[3] = cpu->gpr[23] + 24588u;   /* addi r3,r23,24588 */
    cpu->gpr[4] = 0u;   /* li r4,0 */
    cpu->gpr[5] = 8u;   /* li r5,8 */
    cpu->lr = 0x80443330u;
    return 0x80006648u;
}

u32 tls_native_fn_80443330(CPUState* cpu) {
    mem_write32(cpu, cpu->gpr[23] + (u32)(s32)24604, cpu->gpr[22]);   /* stw r22,24604(r23) */
    cpu->gpr[6] = 2u;   /* li r6,2 */
    cpu->gpr[5] = 3u;   /* li r5,3 */
    cpu->gpr[4] = 4u;   /* li r4,4 */
    mem_write32(cpu, cpu->gpr[23] + (u32)(s32)24596, cpu->gpr[22]);   /* stw r22,24596(r23) */
    cpu->gpr[3] = 5u;   /* li r3,5 */
    cpu->gpr[8] = 6u;   /* li r8,6 */
    cpu->gpr[7] = 7u;   /* li r7,7 */
    mem_write32(cpu, cpu->gpr[23] + (u32)(s32)24600, cpu->gpr[22]);   /* stw r22,24600(r23) */
    cpu->gpr[0] = 18u;   /* li r0,18 */
    cpu->gpr[26] = 0u;   /* li r26,0 */
    cpu->gpr[25] = 0u;   /* li r25,0 */
    mem_write32(cpu, cpu->gpr[23] + (u32)(s32)25760, cpu->gpr[22]);   /* stw r22,25760(r23) */
    mem_write32(cpu, cpu->gpr[23] + (u32)(s32)25764, cpu->gpr[24]);   /* stw r24,25764(r23) */
    mem_write32(cpu, cpu->gpr[23] + (u32)(s32)25768, cpu->gpr[6]);   /* stw r6,25768(r23) */
    cpu->gpr[6] = 8u;   /* li r6,8 */
    mem_write32(cpu, cpu->gpr[23] + (u32)(s32)25772, cpu->gpr[5]);   /* stw r5,25772(r23) */
    cpu->gpr[5] = 9u;   /* li r5,9 */
    mem_write32(cpu, cpu->gpr[23] + (u32)(s32)25776, cpu->gpr[4]);   /* stw r4,25776(r23) */
    cpu->gpr[4] = 10u;   /* li r4,10 */
    mem_write32(cpu, cpu->gpr[23] + (u32)(s32)25780, cpu->gpr[3]);   /* stw r3,25780(r23) */
    cpu->gpr[3] = 11u;   /* li r3,11 */
    mem_write32(cpu, cpu->gpr[23] + (u32)(s32)25784, cpu->gpr[8]);   /* stw r8,25784(r23) */
    cpu->gpr[8] = 12u;   /* li r8,12 */
    mem_write32(cpu, cpu->gpr[23] + (u32)(s32)25788, cpu->gpr[7]);   /* stw r7,25788(r23) */
    cpu->gpr[7] = 13u;   /* li r7,13 */
    mem_write32(cpu, cpu->gpr[23] + (u32)(s32)25792, cpu->gpr[6]);   /* stw r6,25792(r23) */
    cpu->gpr[6] = 14u;   /* li r6,14 */
    mem_write32(cpu, cpu->gpr[23] + (u32)(s32)25796, cpu->gpr[5]);   /* stw r5,25796(r23) */
    cpu->gpr[5] = 15u;   /* li r5,15 */
    mem_write32(cpu, cpu->gpr[23] + (u32)(s32)25800, cpu->gpr[4]);   /* stw r4,25800(r23) */
    cpu->gpr[4] = 16u;   /* li r4,16 */
    mem_write32(cpu, cpu->gpr[23] + (u32)(s32)25804, cpu->gpr[3]);   /* stw r3,25804(r23) */
    cpu->gpr[3] = 17u;   /* li r3,17 */
    mem_write32(cpu, cpu->gpr[23] + (u32)(s32)25808, cpu->gpr[8]);   /* stw r8,25808(r23) */
    mem_write32(cpu, cpu->gpr[23] + (u32)(s32)25812, cpu->gpr[7]);   /* stw r7,25812(r23) */
    mem_write32(cpu, cpu->gpr[23] + (u32)(s32)25816, cpu->gpr[6]);   /* stw r6,25816(r23) */
    mem_write32(cpu, cpu->gpr[23] + (u32)(s32)25820, cpu->gpr[5]);   /* stw r5,25820(r23) */
    mem_write32(cpu, cpu->gpr[23] + (u32)(s32)25824, cpu->gpr[4]);   /* stw r4,25824(r23) */
    mem_write32(cpu, cpu->gpr[23] + (u32)(s32)25828, cpu->gpr[3]);   /* stw r3,25828(r23) */
    mem_write32(cpu, cpu->gpr[23] + (u32)(s32)25832, cpu->gpr[0]);   /* stw r0,25832(r23) */
    cpu->gpr[3] = cpu->gpr[26];   /* or r3, r26, r26 */
    cpu->lr = 0x804433DCu;
    return 0x802114E0u;
}

u32 tls_native_fn_804433DC(CPUState* cpu) {
    goto label_804433DC;   /* the region is a graph: enter at the row's pc */
label_804433D4:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    cpu->gpr[3] = cpu->gpr[26];   /* or r3, r26, r26 */
label_804433D8:;
    cpu->lr = 0x804433DCu;   /* continuation of the call at 804433D8 */
    return 0x802114E0u;
label_804433DC:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[3]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r3, 0 */
label_804433E0:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_804433FC;   /* 12, 2, 0x804433FC */
label_804433E4:;
    cpu->downcount -= 6u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[3] + (u32)(s32)4);   /* lwz r0,4(r3) */
label_804433E8:;
    cpu->gpr[4] = cpu->gpr[23] + cpu->gpr[25];   /* add r4, r23, r25 */
label_804433EC:;
    mem_write32(cpu, cpu->gpr[23] + cpu->gpr[25], cpu->gpr[0]);   /* stwx r0, r23, r25 */
label_804433F0:;
    mem_write32(cpu, cpu->gpr[4] + (u32)(s32)4, cpu->gpr[22]);   /* stw r22,4(r4) */
label_804433F4:;
    mem_write16(cpu, cpu->gpr[4] + (u32)(s32)8, (u16)cpu->gpr[26]);   /* sth r26,8(r4) */
label_804433F8:;
    goto label_8044340C;   /* b 0x8044340C */
label_804433FC:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    mem_write32(cpu, cpu->gpr[23] + cpu->gpr[25], cpu->gpr[21]);   /* stwx r21, r23, r25 */
label_80443400:;
    cpu->gpr[3] = cpu->gpr[23] + cpu->gpr[25];   /* add r3, r23, r25 */
label_80443404:;
    mem_write32(cpu, cpu->gpr[3] + (u32)(s32)4, cpu->gpr[22]);   /* stw r22,4(r3) */
label_80443408:;
    mem_write16(cpu, cpu->gpr[3] + (u32)(s32)8, (u16)cpu->gpr[22]);   /* sth r22,8(r3) */
label_8044340C:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    cpu->gpr[26] = cpu->gpr[26] + 1u;   /* addi r26,r26,1 */
label_80443410:;
    cpu->gpr[25] = cpu->gpr[25] + 16u;   /* addi r25,r25,16 */
label_80443414:;
    { s32 val_a = (s32)(cpu->gpr[26]); s32 val_b = (s32)(1536u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r26, 1536 */
label_80443418:;
    if ((cpu->cr & 0x80000000u) != 0u) {
        if (cpu->downcount <= tls_oracle_chain_threshold())
            return 0x804433D4u;   /* loop yield: hand the head back */
        goto label_804433D4;
    }   /* 12, 0, 0x804433D4 */
label_8044341C:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    cpu->lr = 0x80443420u;   /* continuation of the call at 8044341C */
    return 0x80210AC4u;
}

u32 tls_native_fn_80443420(CPUState* cpu) {
    goto label_80443420;   /* the region is a graph: enter at the row's pc */
label_80443420:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[3]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r3, 0 */
label_80443424:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_80443580;   /* 12, 2, 0x80443580 */
label_80443428:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    cpu->gpr[21] = cpu->gpr[3];   /* or r21, r3, r3 */
label_8044342C:;
    cpu->gpr[22] = 0u;   /* li r22,0 */
label_80443430:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[4] = mem_read32(cpu, cpu->gpr[21] + (u32)(s32)0);   /* lwz r4,0(r21) */
label_80443434:;
    { s32 val_a = (s32)(cpu->gpr[4]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r4, 0 */
label_80443438:;
    if ((cpu->cr & 0x40000000u) == 0u) goto label_8044345C;   /* 4, 1, 0x8044345C */
label_8044343C:;
    cpu->downcount -= 8u;   /* the chunk pays this on entry */
    cpu->gpr[5] = mem_read32(cpu, cpu->gpr[21] + (u32)(s32)4);   /* lwz r5,4(r21) */
label_80443440:;
    cpu->gpr[3] = cpu->gpr[23];   /* or r3, r23, r23 */
label_80443444:;
    cpu->gpr[6] = 1u;   /* li r6,1 */
label_80443448:;
    cpu->gpr[7] = 0u;   /* li r7,0 */
label_8044344C:;
    cpu->gpr[8] = 0u;   /* li r8,0 */
label_80443450:;
    cpu->gpr[9] = 1u;   /* li r9,1 */
label_80443454:;
    cpu->gpr[10] = 1u;   /* li r10,1 */
label_80443458:;
    cpu->lr = 0x8044345Cu;   /* the chunk's bl */
    goto label_804439FC;   /* INLINED: the callee cannot return, so its code is in this region */
label_8044345C:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    cpu->gpr[22] = cpu->gpr[22] + 1u;   /* addi r22,r22,1 */
label_80443460:;
    cpu->gpr[21] = cpu->gpr[21] + 8u;   /* addi r21,r21,8 */
label_80443464:;
    { s32 val_a = (s32)(cpu->gpr[22]); s32 val_b = (s32)(32u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r22, 32 */
label_80443468:;
    if ((cpu->cr & 0x80000000u) != 0u) {
        if (cpu->downcount <= tls_oracle_chain_threshold())
            return 0x80443430u;   /* loop yield: hand the head back */
        goto label_80443430;
    }   /* 12, 0, 0x80443430 */
label_8044346C:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[13] + (u32)(s32)-26136);   /* lwz r3,-26136(r13) */
label_80443470:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[3] + (u32)(s32)404);   /* lwz r0,404(r3) */
label_80443474:;
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 0 */
label_80443478:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_80443580;   /* 12, 2, 0x80443580 */
label_8044347C:;
    cpu->downcount -= 10u;   /* the chunk pays this on entry */
    cpu->gpr[21] = 0x00020000u;   /* lis r21,2 */
label_80443480:;
    cpu->gpr[3] = cpu->gpr[23];   /* or r3, r23, r23 */
label_80443484:;
    cpu->gpr[4] = cpu->gpr[21] + 4294936537u;   /* addi r4,r21,-30759 */
label_80443488:;
    cpu->gpr[5] = 1u;   /* li r5,1 */
label_8044348C:;
    cpu->gpr[6] = 1u;   /* li r6,1 */
label_80443490:;
    cpu->gpr[7] = 0u;   /* li r7,0 */
label_80443494:;
    cpu->gpr[8] = 0u;   /* li r8,0 */
label_80443498:;
    cpu->gpr[9] = 1u;   /* li r9,1 */
label_8044349C:;
    cpu->gpr[10] = 1u;   /* li r10,1 */
label_804434A0:;
    cpu->lr = 0x804434A4u;   /* the chunk's bl */
    goto label_804439FC;   /* INLINED: the callee cannot return, so its code is in this region */
label_80443580:;
    cpu->downcount -= 6u;   /* the chunk pays this on entry */
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[13] + (u32)(s32)-26136);   /* lwz r3,-26136(r13) */
label_80443584:;
    cpu->gpr[7] = 0x80750000u;   /* lis r7,-32651 */
label_80443588:;
    cpu->gpr[7] = cpu->gpr[7] + 18000u;   /* addi r7,r7,18000 */
label_8044358C:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[3] + (u32)(s32)404);   /* lwz r0,404(r3) */
label_80443590:;
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 0 */
label_80443594:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_804435A0;   /* 12, 2, 0x804435A0 */
label_80443598:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    cpu->gpr[7] = 0x80750000u;   /* lis r7,-32651 */
label_8044359C:;
    cpu->gpr[7] = cpu->gpr[7] + 18112u;   /* addi r7,r7,18112 */
label_804435A0:;
    cpu->downcount -= 5u;   /* the chunk pays this on entry */
    cpu->gpr[8] = cpu->gpr[23];   /* or r8, r23, r23 */
label_804435A4:;
    cpu->gpr[12] = 0u;   /* li r12,0 */
label_804435A8:;
    cpu->gpr[9] = 0u;   /* li r9,0 */
label_804435AC:;
    cpu->gpr[3] = 4294967295u;   /* li r3,-1 */
label_804435B0:;
    cpu->gpr[0] = 2u;   /* li r0,2 */
label_804435B4:;
    cpu->downcount -= 5u;   /* the chunk pays this on entry */
    cpu->gpr[10] = cpu->gpr[8];   /* or r10, r8, r8 */
label_804435B8:;
    cpu->gpr[11] = cpu->gpr[7];   /* or r11, r7, r7 */
label_804435BC:;
    cpu->gpr[21] = 0u;   /* li r21,0 */
label_804435C0:;
    cpu->ctr = cpu->gpr[0];   /* mtctr r0 */
label_804435C4:;
    cpu->downcount -= 12u;   /* the chunk pays this on entry */
    cpu->gpr[6] = tls_rotl32(cpu->gpr[21], 1) & 0x00000001u;   /* rlwinm r6, r21, 1, 31, 31 */
label_804435C8:;
    cpu->gpr[4] = cpu->gpr[21] & 0x00000001u;   /* rlwinm r4,r21,0,31,31 */
label_804435CC:;
    cpu->gpr[4] = cpu->gpr[4] ^ cpu->gpr[6];   /* xor r4, r4, r6 */
label_804435D0:;
    cpu->gpr[5] = cpu->gpr[10] + 0x00010000u;   /* addis r5,r10,1 */
label_804435D4:;
    cpu->gpr[6] = cpu->gpr[4] - cpu->gpr[6];   /* subf r6, r6, r4 */
label_804435D8:;
    { s32 val_a = (s32)(cpu->gpr[21]); s32 val_b = (s32)(2u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r21, 2 */
label_804435DC:;
    cpu->gpr[6] = tls_rotl32(cpu->gpr[6], 2) & 0xFFFFFFFCu;   /* rlwinm r6, r6, 2, 0, 29 */
label_804435E0:;
    cpu->gpr[4] = cpu->gpr[21] + cpu->gpr[9];   /* add r4, r21, r9 */
label_804435E4:;
    cpu->gpr[6] = mem_read32(cpu, cpu->gpr[7] + cpu->gpr[6]);   /* lwzx r6, r7, r6 */
label_804435E8:;
    mem_write32(cpu, cpu->gpr[5] + (u32)(s32)-32112, cpu->gpr[6]);   /* stw r6,-32112(r5) */
label_804435EC:;
    mem_write32(cpu, cpu->gpr[5] + (u32)(s32)-32108, cpu->gpr[4]);   /* stw r4,-32108(r5) */
label_804435F0:;
    if ((cpu->cr & 0x80000000u) == 0u) goto label_80443604;   /* 4, 0, 0x80443604 */
label_804435F4:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    cpu->gpr[4] = mem_read32(cpu, cpu->gpr[11] + (u32)(s32)8);   /* lwz r4,8(r11) */
label_804435F8:;
    mem_write32(cpu, cpu->gpr[5] + (u32)(s32)-32080, cpu->gpr[4]);   /* stw r4,-32080(r5) */
label_804435FC:;
    mem_write32(cpu, cpu->gpr[5] + (u32)(s32)-32076, cpu->gpr[3]);   /* stw r3,-32076(r5) */
label_80443600:;
    goto label_8044360C;   /* b 0x8044360C */
label_80443604:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    mem_write32(cpu, cpu->gpr[5] + (u32)(s32)-32080, cpu->gpr[3]);   /* stw r3,-32080(r5) */
label_80443608:;
    mem_write32(cpu, cpu->gpr[5] + (u32)(s32)-32076, cpu->gpr[3]);   /* stw r3,-32076(r5) */
label_8044360C:;
    cpu->downcount -= 14u;   /* the chunk pays this on entry */
    cpu->gpr[21] = cpu->gpr[21] + 1u;   /* addi r21,r21,1 */
label_80443610:;
    cpu->gpr[10] = cpu->gpr[10] + 8u;   /* addi r10,r10,8 */
label_80443614:;
    cpu->gpr[6] = tls_rotl32(cpu->gpr[21], 1) & 0x00000001u;   /* rlwinm r6, r21, 1, 31, 31 */
label_80443618:;
    cpu->gpr[4] = cpu->gpr[21] & 0x00000001u;   /* rlwinm r4,r21,0,31,31 */
label_8044361C:;
    cpu->gpr[5] = cpu->gpr[10] + 0x00010000u;   /* addis r5,r10,1 */
label_80443620:;
    cpu->gpr[4] = cpu->gpr[4] ^ cpu->gpr[6];   /* xor r4, r4, r6 */
label_80443624:;
    { s32 val_a = (s32)(cpu->gpr[21]); s32 val_b = (s32)(2u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r21, 2 */
label_80443628:;
    cpu->gpr[6] = cpu->gpr[4] - cpu->gpr[6];   /* subf r6, r6, r4 */
label_8044362C:;
    cpu->gpr[6] = tls_rotl32(cpu->gpr[6], 2) & 0xFFFFFFFCu;   /* rlwinm r6, r6, 2, 0, 29 */
label_80443630:;
    cpu->gpr[4] = cpu->gpr[21] + cpu->gpr[9];   /* add r4, r21, r9 */
label_80443634:;
    cpu->gpr[6] = mem_read32(cpu, cpu->gpr[7] + cpu->gpr[6]);   /* lwzx r6, r7, r6 */
label_80443638:;
    mem_write32(cpu, cpu->gpr[5] + (u32)(s32)-32112, cpu->gpr[6]);   /* stw r6,-32112(r5) */
label_8044363C:;
    mem_write32(cpu, cpu->gpr[5] + (u32)(s32)-32108, cpu->gpr[4]);   /* stw r4,-32108(r5) */
label_80443640:;
    if ((cpu->cr & 0x80000000u) == 0u) goto label_80443654;   /* 4, 0, 0x80443654 */
label_80443644:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    cpu->gpr[4] = mem_read32(cpu, cpu->gpr[11] + (u32)(s32)12);   /* lwz r4,12(r11) */
label_80443648:;
    mem_write32(cpu, cpu->gpr[5] + (u32)(s32)-32080, cpu->gpr[4]);   /* stw r4,-32080(r5) */
label_8044364C:;
    mem_write32(cpu, cpu->gpr[5] + (u32)(s32)-32076, cpu->gpr[3]);   /* stw r3,-32076(r5) */
label_80443650:;
    goto label_8044365C;   /* b 0x8044365C */
label_80443654:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    mem_write32(cpu, cpu->gpr[5] + (u32)(s32)-32080, cpu->gpr[3]);   /* stw r3,-32080(r5) */
label_80443658:;
    mem_write32(cpu, cpu->gpr[5] + (u32)(s32)-32076, cpu->gpr[3]);   /* stw r3,-32076(r5) */
label_8044365C:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    cpu->gpr[10] = cpu->gpr[10] + 8u;   /* addi r10,r10,8 */
label_80443660:;
    cpu->gpr[11] = cpu->gpr[11] + 8u;   /* addi r11,r11,8 */
label_80443664:;
    cpu->gpr[21] = cpu->gpr[21] + 1u;   /* addi r21,r21,1 */
label_80443668:;
    if ((--cpu->ctr) != 0u) {
        if (cpu->downcount <= tls_oracle_chain_threshold())
            return 0x804435C4u;   /* loop yield: hand the head back */
        goto label_804435C4;
    }   /* 16, 0, 0x804435C4 */
label_8044366C:;
    cpu->downcount -= 6u;   /* the chunk pays this on entry */
    cpu->gpr[12] = cpu->gpr[12] + 1u;   /* addi r12,r12,1 */
label_80443670:;
    cpu->gpr[8] = cpu->gpr[8] + 64u;   /* addi r8,r8,64 */
label_80443674:;
    { s32 val_a = (s32)(cpu->gpr[12]); s32 val_b = (s32)(7u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r12, 7 */
label_80443678:;
    cpu->gpr[9] = cpu->gpr[9] + 4u;   /* addi r9,r9,4 */
label_8044367C:;
    cpu->gpr[7] = cpu->gpr[7] + 16u;   /* addi r7,r7,16 */
label_80443680:;
    if ((cpu->cr & 0x80000000u) != 0u) {
        if (cpu->downcount <= tls_oracle_chain_threshold())
            return 0x804435B4u;   /* loop yield: hand the head back */
        goto label_804435B4;
    }   /* 12, 0, 0x804435B4 */
label_80443684:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    cpu->gpr[22] = 0u;   /* li r22,0 */
label_80443688:;
    cpu->gpr[21] = 0u;   /* li r21,0 */
label_8044368C:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    cpu->gpr[3] = cpu->gpr[22];   /* or r3, r22, r22 */
label_80443690:;
    cpu->lr = 0x80443694u;   /* continuation of the call at 80443690 */
    return 0x8020C000u;
label_804439FC:;
    cpu->downcount -= 26u;   /* the chunk pays this on entry */
    { u32 ea = cpu->gpr[1] + (u32)(s32)-64; mem_write32(cpu, ea, cpu->gpr[1]); cpu->gpr[1] = ea; }   /* stwu r1, -64(r1) */
label_80443A00:;
    cpu->gpr[0] = cpu->lr;   /* mflr r0 */
label_80443A04:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)68, cpu->gpr[0]);   /* stw r0,68(r1) */
label_80443A08:;
    { u32 ea = cpu->gpr[1] + (u32)(s32)28; for (u32 k = 23u; k < 32u; k++) mem_write32(cpu, ea + 4u * (k - 23u), cpu->gpr[k]); }   /* stmw r23, 28(r1) */
label_80443A0C:;
    cpu->gpr[24] = cpu->gpr[6];   /* or r24, r6, r6 */
label_80443A10:;
    cpu->gpr[25] = cpu->gpr[3];   /* or r25, r3, r3 */
label_80443A14:;
    cpu->gpr[23] = cpu->gpr[7];   /* or r23, r7, r7 */
label_80443A18:;
    cpu->gpr[26] = cpu->gpr[8];   /* or r26, r8, r8 */
label_80443A1C:;
    cpu->gpr[27] = cpu->gpr[9];   /* or r27, r9, r9 */
label_80443A20:;
    cpu->gpr[28] = cpu->gpr[10];   /* or r28, r10, r10 */
label_80443A24:;
    cpu->gpr[6] = 0u;   /* li r6,0 */
label_80443A28:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)8, cpu->gpr[4]);   /* stw r4,8(r1) */
label_80443A2C:;
    cpu->gpr[4] = cpu->gpr[1] + 8u;   /* addi r4,r1,8 */
label_80443A30:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)12, cpu->gpr[5]);   /* stw r5,12(r1) */
label_80443A34:;
    cpu->gpr[5] = cpu->gpr[1] + 12u;   /* addi r5,r1,12 */
label_80443A38:;
    cpu->lr = 0x80443A3Cu;   /* continuation of the call at 80443A38 */
    return 0x80445130u;
}

u32 tls_native_fn_80443694(CPUState* cpu) {
    goto label_80443694;   /* the region is a graph: enter at the row's pc */
label_8044368C:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    cpu->gpr[3] = cpu->gpr[22];   /* or r3, r22, r22 */
label_80443690:;
    cpu->lr = 0x80443694u;   /* continuation of the call at 80443690 */
    return 0x8020C000u;
label_80443694:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[3]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r3, 0 */
label_80443698:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_804436E4;   /* 12, 2, 0x804436E4 */
label_8044369C:;
    cpu->downcount -= 18u;   /* the chunk pays this on entry */
    cpu->gpr[4] = cpu->gpr[23] + cpu->gpr[21];   /* add r4, r23, r21 */
label_804436A0:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[3] + (u32)(s32)0);   /* lwz r0,0(r3) */
label_804436A4:;
    cpu->gpr[4] = cpu->gpr[4] + 0x00010000u;   /* addis r4,r4,1 */
label_804436A8:;
    mem_write32(cpu, cpu->gpr[4] + (u32)(s32)-9920, cpu->gpr[0]);   /* stw r0,-9920(r4) */
label_804436AC:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[3] + (u32)(s32)4);   /* lwz r0,4(r3) */
label_804436B0:;
    mem_write32(cpu, cpu->gpr[4] + (u32)(s32)-9916, cpu->gpr[0]);   /* stw r0,-9916(r4) */
label_804436B4:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[3] + (u32)(s32)8);   /* lwz r0,8(r3) */
label_804436B8:;
    mem_write32(cpu, cpu->gpr[4] + (u32)(s32)-9912, cpu->gpr[0]);   /* stw r0,-9912(r4) */
label_804436BC:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[3] + (u32)(s32)12);   /* lwz r0,12(r3) */
label_804436C0:;
    mem_write32(cpu, cpu->gpr[4] + (u32)(s32)-9908, cpu->gpr[0]);   /* stw r0,-9908(r4) */
label_804436C4:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[3] + (u32)(s32)16);   /* lwz r0,16(r3) */
label_804436C8:;
    mem_write32(cpu, cpu->gpr[4] + (u32)(s32)-9904, cpu->gpr[0]);   /* stw r0,-9904(r4) */
label_804436CC:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[3] + (u32)(s32)20);   /* lwz r0,20(r3) */
label_804436D0:;
    mem_write32(cpu, cpu->gpr[4] + (u32)(s32)-9900, cpu->gpr[0]);   /* stw r0,-9900(r4) */
label_804436D4:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[3] + (u32)(s32)24);   /* lwz r0,24(r3) */
label_804436D8:;
    mem_write32(cpu, cpu->gpr[4] + (u32)(s32)-9896, cpu->gpr[0]);   /* stw r0,-9896(r4) */
label_804436DC:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[3] + (u32)(s32)28);   /* lwz r0,28(r3) */
label_804436E0:;
    mem_write32(cpu, cpu->gpr[4] + (u32)(s32)-9892, cpu->gpr[0]);   /* stw r0,-9892(r4) */
label_804436E4:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    cpu->gpr[22] = cpu->gpr[22] + 1u;   /* addi r22,r22,1 */
label_804436E8:;
    cpu->gpr[21] = cpu->gpr[21] + 64u;   /* addi r21,r21,64 */
label_804436EC:;
    { s32 val_a = (s32)(cpu->gpr[22]); s32 val_b = (s32)(7u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r22, 7 */
label_804436F0:;
    if ((cpu->cr & 0x80000000u) != 0u) {
        if (cpu->downcount <= tls_oracle_chain_threshold())
            return 0x8044368Cu;   /* loop yield: hand the head back */
        goto label_8044368C;
    }   /* 12, 0, 0x8044368C */
label_804436F4:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    cpu->gpr[29] = cpu->gpr[1] + 8u;   /* addi r29,r1,8 */
label_804436F8:;
    cpu->gpr[25] = 0u;   /* li r25,0 */
label_804436FC:;
    cpu->gpr[28] = 0u;   /* li r28,0 */
label_80443700:;
    cpu->gpr[21] = 1u;   /* li r21,1 */
label_80443704:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    cpu->gpr[3] = cpu->gpr[25];   /* or r3, r25, r25 */
label_80443708:;
    cpu->lr = 0x8044370Cu;   /* continuation of the call at 80443708 */
    return 0x8020C000u;
}

u32 tls_native_fn_8044370C(CPUState* cpu) {
    goto label_8044370C;   /* the region is a graph: enter at the row's pc */
label_80443704:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    cpu->gpr[3] = cpu->gpr[25];   /* or r3, r25, r25 */
label_80443708:;
    cpu->lr = 0x8044370Cu;   /* continuation of the call at 80443708 */
    return 0x8020C000u;
label_8044370C:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[3]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r3, 0 */
label_80443710:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_80443844;   /* 12, 2, 0x80443844 */
label_80443714:;
    cpu->downcount -= 6u;   /* the chunk pays this on entry */
    cpu->gpr[4] = cpu->gpr[28] + cpu->gpr[23];   /* add r4, r28, r23 */
label_80443718:;
    cpu->gpr[27] = cpu->gpr[3];   /* or r27, r3, r3 */
label_8044371C:;
    cpu->gpr[3] = cpu->gpr[4] + 0x00010000u;   /* addis r3,r4,1 */
label_80443720:;
    cpu->gpr[24] = 0u;   /* li r24,0 */
label_80443724:;
    cpu->gpr[22] = cpu->gpr[3] + 4294955904u;   /* addi r22,r3,-11392 */
label_80443728:;
    cpu->gpr[26] = 0u;   /* li r26,0 */
label_8044372C:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[27] + (u32)(s32)0);   /* lwz r0,0(r27) */
label_80443730:;
    mem_write32(cpu, cpu->gpr[22] + (u32)(s32)0, cpu->gpr[0]);   /* stw r0,0(r22) */
label_80443734:;
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[27] + (u32)(s32)0);   /* lwz r3,0(r27) */
label_80443738:;
    cpu->lr = 0x8044373Cu;   /* continuation of the call at 80443738 */
    return 0x8020BD3Cu;
label_80443844:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    cpu->gpr[25] = cpu->gpr[25] + 1u;   /* addi r25,r25,1 */
label_80443848:;
    cpu->gpr[28] = cpu->gpr[28] + 64u;   /* addi r28,r28,64 */
label_8044384C:;
    { s32 val_a = (s32)(cpu->gpr[25]); s32 val_b = (s32)(7u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r25, 7 */
label_80443850:;
    if ((cpu->cr & 0x80000000u) != 0u) {
        if (cpu->downcount <= tls_oracle_chain_threshold())
            return 0x80443704u;   /* loop yield: hand the head back */
        goto label_80443704;
    }   /* 12, 0, 0x80443704 */
label_80443854:;
    cpu->downcount -= 17u;   /* the chunk pays this on entry */
    cpu->gpr[3] = cpu->gpr[23];   /* or r3, r23, r23 */
label_80443858:;
    { u32 ea = cpu->gpr[1] + (u32)(s32)20; for (u32 k = 21u; k < 32u; k++) cpu->gpr[k] = mem_read32(cpu, ea + 4u * (k - 21u)); }   /* lmw r21, 20(r1) */
label_8044385C:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)68);   /* lwz r0,68(r1) */
label_80443860:;
    cpu->lr = cpu->gpr[0];   /* mtlr r0 */
label_80443864:;
    cpu->gpr[1] = cpu->gpr[1] + 64u;   /* addi r1,r1,64 */
label_80443868:;
    return cpu->lr;   /* blr */
}

u32 tls_native_fn_8044373C(CPUState* cpu) {
    goto label_8044373C;   /* the region is a graph: enter at the row's pc */
label_8044373C:;
    { u32 val_a = (u32)(cpu->gpr[3]); u32 val_b = (u32)(cpu->gpr[29]); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplw r3, r29 */
label_80443740:;
    cpu->gpr[30] = cpu->gpr[3];   /* or r30, r3, r3 */
label_80443744:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_80443760;   /* 12, 2, 0x80443760 */
label_80443748:;
    cpu->lr = 0x8044374Cu;   /* continuation of the call at 80443748 */
    return 0x8069533Cu;
label_80443760:;
    cpu->gpr[30] = 0u;   /* li r30,0 */
label_80443764:;
    goto label_804437FC;   /* b 0x804437FC */
label_804437FC:;
    cpu->lr = 0x80443800u;   /* continuation of the call at 804437FC */
    return 0x802114D8u;
}

u32 tls_native_fn_8044374C(CPUState* cpu) {
    cpu->gpr[5] = cpu->gpr[3];   /* or r5, r3, r3 */
    cpu->gpr[3] = cpu->gpr[29];   /* or r3, r29, r29 */
    cpu->gpr[4] = cpu->gpr[30];   /* or r4, r30, r30 */
    cpu->gpr[5] = cpu->gpr[5] + 1u;   /* addi r5,r5,1 */
    cpu->lr = 0x80443760u;
    return 0x800062F8u;
}

u32 tls_native_fn_80443760(CPUState* cpu) {
    goto label_80443760;   /* the region is a graph: enter at the row's pc */
label_80443760:;
    cpu->gpr[30] = 0u;   /* li r30,0 */
label_80443764:;
    goto label_804437FC;   /* b 0x804437FC */
label_804437FC:;
    cpu->lr = 0x80443800u;   /* continuation of the call at 804437FC */
    return 0x802114D8u;
}

u32 tls_native_fn_80443770(CPUState* cpu) {
    goto label_80443770;   /* the region is a graph: enter at the row's pc */
label_80443770:;
    { s32 val_a = (s32)(cpu->gpr[3]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r3, 0 */
label_80443774:;
    cpu->gpr[31] = cpu->gpr[3];   /* or r31, r3, r3 */
label_80443778:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_804437F8;   /* 12, 2, 0x804437F8 */
label_8044377C:;
    cpu->gpr[3] = cpu->gpr[3] + 276u;   /* addi r3,r3,276 */
label_80443780:;
    cpu->lr = 0x80443784u;   /* continuation of the call at 80443780 */
    return 0x8069533Cu;
label_804437F8:;
    cpu->gpr[30] = cpu->gpr[30] + 1u;   /* addi r30,r30,1 */
label_804437FC:;
    cpu->lr = 0x80443800u;   /* continuation of the call at 804437FC */
    return 0x802114D8u;
}

u32 tls_native_fn_80443784(CPUState* cpu) {
    goto label_80443784;   /* the region is a graph: enter at the row's pc */
label_80443784:;
    cpu->downcount -= 5u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read8(cpu, cpu->gpr[29] + cpu->gpr[3]);   /* lbzx r0, r29, r3 */
label_80443788:;
    cpu->gpr[0] = (u32)(s32)(s8)cpu->gpr[0];   /* extsb r0, r0 */
label_8044378C:;
    cpu->gpr[0] = cpu->gpr[0] ? (u32)__builtin_clz(cpu->gpr[0]) : 32u;   /* cntlzw r0, r0 */
label_80443790:;
    cpu->gpr[0] = tls_rotl32(cpu->gpr[0], 27) & 0x07FFFFFFu;   /* rlwinm. r0, r0, 27, 5, 31 */
    { u32 cr_bits = 0; s32 cr_value = (s32)(cpu->gpr[0]);
      if (cr_value < 0)  cr_bits |= 0x8u;
      if (cr_value > 0)  cr_bits |= 0x4u;
      if (cr_value == 0) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }
label_80443794:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_804437E8;   /* 12, 2, 0x804437E8 */
label_80443798:;
    cpu->downcount -= 9u;   /* the chunk pays this on entry */
    cpu->gpr[3] = cpu->gpr[31] + cpu->gpr[3];   /* add r3, r31, r3 */
label_8044379C:;
    cpu->gpr[4] = cpu->gpr[31] + 276u;   /* addi r4,r31,276 */
label_804437A0:;
    cpu->gpr[3] = cpu->gpr[3] + 276u;   /* addi r3,r3,276 */
label_804437A4:;
    cpu->gpr[5] = cpu->gpr[29];   /* or r5, r29, r29 */
label_804437A8:;
    cpu->gpr[0] = cpu->gpr[3] - cpu->gpr[4];   /* subf r0, r4, r3 */
label_804437AC:;
    cpu->ctr = cpu->gpr[0];   /* mtctr r0 */
label_804437B0:;
    { u32 val_a = (u32)(cpu->gpr[4]); u32 val_b = (u32)(cpu->gpr[3]); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplw r4, r3 */
label_804437B4:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_804437E4;   /* 12, 2, 0x804437E4 */
label_804437B8:;
    cpu->downcount -= 6u;   /* the chunk pays this on entry */
    cpu->gpr[3] = mem_read8(cpu, cpu->gpr[4] + (u32)(s32)0);   /* lbz r3,0(r4) */
label_804437BC:;
    cpu->gpr[0] = mem_read8(cpu, cpu->gpr[5] + (u32)(s32)0);   /* lbz r0,0(r5) */
label_804437C0:;
    cpu->gpr[3] = (u32)(s32)(s8)cpu->gpr[3];   /* extsb r3, r3 */
label_804437C4:;
    cpu->gpr[0] = (u32)(s32)(s8)cpu->gpr[0];   /* extsb r0, r0 */
label_804437C8:;
    { s32 val_a = (s32)(cpu->gpr[3]); s32 val_b = (s32)(cpu->gpr[0]); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpw r3, r0 */
label_804437CC:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_804437D8;   /* 12, 2, 0x804437D8 */
label_804437D0:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    cpu->gpr[0] = 0u;   /* li r0,0 */
label_804437D4:;
    goto label_804437E8;   /* b 0x804437E8 */
label_804437D8:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[4] = cpu->gpr[4] + 1u;   /* addi r4,r4,1 */
label_804437DC:;
    cpu->gpr[5] = cpu->gpr[5] + 1u;   /* addi r5,r5,1 */
label_804437E0:;
    if ((--cpu->ctr) != 0u) {
        if (cpu->downcount <= tls_oracle_chain_threshold())
            return 0x804437B8u;   /* loop yield: hand the head back */
        goto label_804437B8;
    }   /* 16, 0, 0x804437B8 */
label_804437E4:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    cpu->gpr[0] = 1u;   /* li r0,1 */
label_804437E8:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 0 */
label_804437EC:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_804437F8;   /* 12, 2, 0x804437F8 */
label_804437F0:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[31] + (u32)(s32)4);   /* lwz r3,4(r31) */
label_804437F4:;
    goto label_8044380C;   /* b 0x8044380C */
label_804437F8:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    cpu->gpr[30] = cpu->gpr[30] + 1u;   /* addi r30,r30,1 */
label_804437FC:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    cpu->lr = 0x80443800u;   /* continuation of the call at 804437FC */
    return 0x802114D8u;
label_8044380C:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    cpu->lr = 0x80443810u;   /* continuation of the call at 8044380C */
    return 0x8021150Cu;
}

u32 tls_native_fn_80443800(CPUState* cpu) {
    goto label_80443800;   /* the region is a graph: enter at the row's pc */
label_80443768:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    cpu->gpr[3] = cpu->gpr[30];   /* or r3, r30, r30 */
label_8044376C:;
    cpu->lr = 0x80443770u;   /* continuation of the call at 8044376C */
    return 0x802114E0u;
label_80443800:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[30]); s32 val_b = (s32)(cpu->gpr[3]); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpw r30, r3 */
label_80443804:;
    if ((cpu->cr & 0x80000000u) != 0u) {
        if (cpu->downcount <= tls_oracle_chain_threshold())
            return 0x80443768u;   /* loop yield: hand the head back */
        goto label_80443768;
    }   /* 12, 0, 0x80443768 */
label_80443808:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    cpu->gpr[3] = 0u;   /* li r3,0 */
label_8044380C:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    cpu->lr = 0x80443810u;   /* continuation of the call at 8044380C */
    return 0x8021150Cu;
}

u32 tls_native_fn_80443810(CPUState* cpu) {
    goto label_80443810;   /* the region is a graph: enter at the row's pc */
label_80443704:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    cpu->gpr[3] = cpu->gpr[25];   /* or r3, r25, r25 */
label_80443708:;
    cpu->lr = 0x8044370Cu;   /* continuation of the call at 80443708 */
    return 0x8020C000u;
label_8044372C:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[27] + (u32)(s32)0);   /* lwz r0,0(r27) */
label_80443730:;
    mem_write32(cpu, cpu->gpr[22] + (u32)(s32)0, cpu->gpr[0]);   /* stw r0,0(r22) */
label_80443734:;
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[27] + (u32)(s32)0);   /* lwz r3,0(r27) */
label_80443738:;
    cpu->lr = 0x8044373Cu;   /* continuation of the call at 80443738 */
    return 0x8020BD3Cu;
label_80443810:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[3]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r3, 0 */
label_80443814:;
    if ((cpu->cr & 0x80000000u) != 0u) goto label_8044382C;   /* 12, 0, 0x8044382C */
label_80443818:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[3]); s32 val_b = (s32)(1536u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r3, 1536 */
label_8044381C:;
    if ((cpu->cr & 0x80000000u) == 0u) goto label_8044382C;   /* 4, 0, 0x8044382C */
label_80443820:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[0] = tls_rotl32(cpu->gpr[3], 4) & 0xFFFFFFF0u;   /* rlwinm r0, r3, 4, 0, 27 */
label_80443824:;
    cpu->gpr[3] = cpu->gpr[23] + cpu->gpr[0];   /* add r3, r23, r0 */
label_80443828:;
    mem_write32(cpu, cpu->gpr[3] + (u32)(s32)4, cpu->gpr[21]);   /* stw r21,4(r3) */
label_8044382C:;
    cpu->downcount -= 6u;   /* the chunk pays this on entry */
    cpu->gpr[24] = cpu->gpr[24] + 1u;   /* addi r24,r24,1 */
label_80443830:;
    cpu->gpr[26] = cpu->gpr[26] + 4u;   /* addi r26,r26,4 */
label_80443834:;
    { s32 val_a = (s32)(cpu->gpr[24]); s32 val_b = (s32)(8u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r24, 8 */
label_80443838:;
    cpu->gpr[22] = cpu->gpr[22] + 4u;   /* addi r22,r22,4 */
label_8044383C:;
    cpu->gpr[27] = cpu->gpr[27] + 4u;   /* addi r27,r27,4 */
label_80443840:;
    if ((cpu->cr & 0x80000000u) != 0u) {
        if (cpu->downcount <= tls_oracle_chain_threshold())
            return 0x8044372Cu;   /* loop yield: hand the head back */
        goto label_8044372C;
    }   /* 12, 0, 0x8044372C */
label_80443844:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    cpu->gpr[25] = cpu->gpr[25] + 1u;   /* addi r25,r25,1 */
label_80443848:;
    cpu->gpr[28] = cpu->gpr[28] + 64u;   /* addi r28,r28,64 */
label_8044384C:;
    { s32 val_a = (s32)(cpu->gpr[25]); s32 val_b = (s32)(7u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r25, 7 */
label_80443850:;
    if ((cpu->cr & 0x80000000u) != 0u) {
        if (cpu->downcount <= tls_oracle_chain_threshold())
            return 0x80443704u;   /* loop yield: hand the head back */
        goto label_80443704;
    }   /* 12, 0, 0x80443704 */
label_80443854:;
    cpu->downcount -= 17u;   /* the chunk pays this on entry */
    cpu->gpr[3] = cpu->gpr[23];   /* or r3, r23, r23 */
label_80443858:;
    { u32 ea = cpu->gpr[1] + (u32)(s32)20; for (u32 k = 21u; k < 32u; k++) cpu->gpr[k] = mem_read32(cpu, ea + 4u * (k - 21u)); }   /* lmw r21, 20(r1) */
label_8044385C:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)68);   /* lwz r0,68(r1) */
label_80443860:;
    cpu->lr = cpu->gpr[0];   /* mtlr r0 */
label_80443864:;
    cpu->gpr[1] = cpu->gpr[1] + 64u;   /* addi r1,r1,64 */
label_80443868:;
    return cpu->lr;   /* blr */
}
