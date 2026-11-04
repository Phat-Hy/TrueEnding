/* Port of fn_8008E818 (0x8008E818, game_marker.c) - 5 of its pieces, EMITTED by tools/port_emit_pieces.py from
 * `port_split_bl.py --plan --asm` (5c.46 AP-DB). Every instruction is rendered through the
 * translator's fixed table, which for the arithmetic/paired-single families calls THE SAME CORE
 * HELPER THE RECOMPILED CHUNK CALLS (ppc_psq_load_inline / ppc_fadds / ppc_fcmp / ppc_fma /
 * ppc_fres / ppc_fctiw ...), so a body cannot disagree with the reference about a semantics.
 * 5 pieces are REFUSED rather than approximated - every one of them is a branch chain
 * (cmpwi/bc/b/mtctr), i.e. the multi-exit shape AP-CT 4 says the manifest cannot express yet.
 *
 * A piece is dispatched with r1 already at the frame (a continuation) or is the entry (its
 * stwu/mflr/stmw frame lies below entry_sp and is reproduced anyway, AP-CX 4 / AP-CY 4), and the
 * rows are verified on the pc they continue at, the lr the callee returns through, and the stores
 * byte for byte (AP-CQ/AP-CS). Piece bodies read their registers directly, so `args` is `none`.
 */
// PORT-ROW: 0x8008E818  tls_native_fn_8008E818  pc  none  0x80695EA0  0x8008E8A4
// PORT-ROW: 0x8008ED70  tls_native_fn_8008ED70  pc  none  0x804761CC  0x8008ED7C
// PORT-ROW: 0x8008EE34  tls_native_fn_8008EE34  pc  none  0x8009B93C  0x8008EE3C
// PORT-ROW: 0x8008EE3C  tls_native_fn_8008EE3C  pc  none  0x80695EEC  0x8008EEBC
// PORT-ROW: 0x8008EEBC  tls_native_fn_8008EEBC  pc  none  ret:708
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

u32 tls_native_fn_8008E818(CPUState* cpu) {
    { u32 ea = cpu->gpr[1] + (u32)(s32)-704; mem_write32(cpu, ea, cpu->gpr[1]); cpu->gpr[1] = ea; }   /* stwu r1, -704(r1) */
    cpu->gpr[0] = cpu->lr;   /* mflr r0 */
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)708, cpu->gpr[0]);   /* stw r0,708(r1) */
    cpu->gpr[11] = cpu->gpr[1] + 464u;   /* addi r11,r1,464 */
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)688, cpu->fpr[31]);   /* stfd f31,688(r1) */
    ppc_psq_store_inline(cpu, 31u, cpu->gpr[1] + (u32)(s32)696, false, 0u, false, 0x8008E82Cu);   /* psq_st f31, 696(r1), 0, 0 */
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)672, cpu->fpr[30]);   /* stfd f30,672(r1) */
    ppc_psq_store_inline(cpu, 30u, cpu->gpr[1] + (u32)(s32)680, false, 0u, false, 0x8008E834u);   /* psq_st f30, 680(r1), 0, 0 */
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)656, cpu->fpr[29]);   /* stfd f29,656(r1) */
    ppc_psq_store_inline(cpu, 29u, cpu->gpr[1] + (u32)(s32)664, false, 0u, false, 0x8008E83Cu);   /* psq_st f29, 664(r1), 0, 0 */
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)640, cpu->fpr[28]);   /* stfd f28,640(r1) */
    ppc_psq_store_inline(cpu, 28u, cpu->gpr[1] + (u32)(s32)648, false, 0u, false, 0x8008E844u);   /* psq_st f28, 648(r1), 0, 0 */
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)624, cpu->fpr[27]);   /* stfd f27,624(r1) */
    ppc_psq_store_inline(cpu, 27u, cpu->gpr[1] + (u32)(s32)632, false, 0u, false, 0x8008E84Cu);   /* psq_st f27, 632(r1), 0, 0 */
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)608, cpu->fpr[26]);   /* stfd f26,608(r1) */
    ppc_psq_store_inline(cpu, 26u, cpu->gpr[1] + (u32)(s32)616, false, 0u, false, 0x8008E854u);   /* psq_st f26, 616(r1), 0, 0 */
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)592, cpu->fpr[25]);   /* stfd f25,592(r1) */
    ppc_psq_store_inline(cpu, 25u, cpu->gpr[1] + (u32)(s32)600, false, 0u, false, 0x8008E85Cu);   /* psq_st f25, 600(r1), 0, 0 */
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)576, cpu->fpr[24]);   /* stfd f24,576(r1) */
    ppc_psq_store_inline(cpu, 24u, cpu->gpr[1] + (u32)(s32)584, false, 0u, false, 0x8008E864u);   /* psq_st f24, 584(r1), 0, 0 */
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)560, cpu->fpr[23]);   /* stfd f23,560(r1) */
    ppc_psq_store_inline(cpu, 23u, cpu->gpr[1] + (u32)(s32)568, false, 0u, false, 0x8008E86Cu);   /* psq_st f23, 568(r1), 0, 0 */
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)544, cpu->fpr[22]);   /* stfd f22,544(r1) */
    ppc_psq_store_inline(cpu, 22u, cpu->gpr[1] + (u32)(s32)552, false, 0u, false, 0x8008E874u);   /* psq_st f22, 552(r1), 0, 0 */
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)528, cpu->fpr[21]);   /* stfd f21,528(r1) */
    ppc_psq_store_inline(cpu, 21u, cpu->gpr[1] + (u32)(s32)536, false, 0u, false, 0x8008E87Cu);   /* psq_st f21, 536(r1), 0, 0 */
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)512, cpu->fpr[20]);   /* stfd f20,512(r1) */
    ppc_psq_store_inline(cpu, 20u, cpu->gpr[1] + (u32)(s32)520, false, 0u, false, 0x8008E884u);   /* psq_st f20, 520(r1), 0, 0 */
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)496, cpu->fpr[19]);   /* stfd f19,496(r1) */
    ppc_psq_store_inline(cpu, 19u, cpu->gpr[1] + (u32)(s32)504, false, 0u, false, 0x8008E88Cu);   /* psq_st f19, 504(r1), 0, 0 */
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)480, cpu->fpr[18]);   /* stfd f18,480(r1) */
    ppc_psq_store_inline(cpu, 18u, cpu->gpr[1] + (u32)(s32)488, false, 0u, false, 0x8008E894u);   /* psq_st f18, 488(r1), 0, 0 */
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)464, cpu->fpr[17]);   /* stfd f17,464(r1) */
    ppc_psq_store_inline(cpu, 17u, cpu->gpr[1] + (u32)(s32)472, false, 0u, false, 0x8008E89Cu);   /* psq_st f17, 472(r1), 0, 0 */
    cpu->lr = 0x8008E8A4u;
    return 0x80695EA0u;
}

u32 tls_native_fn_8008ED70(CPUState* cpu) {
    cpu->gpr[27] = cpu->gpr[3];   /* or r27, r3, r3 */
    cpu->gpr[3] = cpu->gpr[29];   /* or r3, r29, r29 */
    cpu->lr = 0x8008ED7Cu;
    return 0x804761CCu;
}

u32 tls_native_fn_8008EE34(CPUState* cpu) {
    cpu->gpr[3] = cpu->gpr[1] + 232u;   /* addi r3,r1,232 */
    cpu->lr = 0x8008EE3Cu;
    return 0x8009B93Cu;
}

u32 tls_native_fn_8008EE3C(CPUState* cpu) {
    cpu->gpr[11] = cpu->gpr[1] + 464u;   /* addi r11,r1,464 */
    ppc_psq_load_inline(cpu, 31u, cpu->gpr[1] + (u32)(s32)696, false, 0u, false, 0x8008EE40u);   /* psq_l f31, 696(r1), 0, 0 */
    cpu->fpr[31] = tls_ldf64(cpu, cpu->gpr[1] + (u32)(s32)688);   /* lfd f31,688(r1) */
    ppc_psq_load_inline(cpu, 30u, cpu->gpr[1] + (u32)(s32)680, false, 0u, false, 0x8008EE48u);   /* psq_l f30, 680(r1), 0, 0 */
    cpu->fpr[30] = tls_ldf64(cpu, cpu->gpr[1] + (u32)(s32)672);   /* lfd f30,672(r1) */
    ppc_psq_load_inline(cpu, 29u, cpu->gpr[1] + (u32)(s32)664, false, 0u, false, 0x8008EE50u);   /* psq_l f29, 664(r1), 0, 0 */
    cpu->fpr[29] = tls_ldf64(cpu, cpu->gpr[1] + (u32)(s32)656);   /* lfd f29,656(r1) */
    ppc_psq_load_inline(cpu, 28u, cpu->gpr[1] + (u32)(s32)648, false, 0u, false, 0x8008EE58u);   /* psq_l f28, 648(r1), 0, 0 */
    cpu->fpr[28] = tls_ldf64(cpu, cpu->gpr[1] + (u32)(s32)640);   /* lfd f28,640(r1) */
    ppc_psq_load_inline(cpu, 27u, cpu->gpr[1] + (u32)(s32)632, false, 0u, false, 0x8008EE60u);   /* psq_l f27, 632(r1), 0, 0 */
    cpu->fpr[27] = tls_ldf64(cpu, cpu->gpr[1] + (u32)(s32)624);   /* lfd f27,624(r1) */
    ppc_psq_load_inline(cpu, 26u, cpu->gpr[1] + (u32)(s32)616, false, 0u, false, 0x8008EE68u);   /* psq_l f26, 616(r1), 0, 0 */
    cpu->fpr[26] = tls_ldf64(cpu, cpu->gpr[1] + (u32)(s32)608);   /* lfd f26,608(r1) */
    ppc_psq_load_inline(cpu, 25u, cpu->gpr[1] + (u32)(s32)600, false, 0u, false, 0x8008EE70u);   /* psq_l f25, 600(r1), 0, 0 */
    cpu->fpr[25] = tls_ldf64(cpu, cpu->gpr[1] + (u32)(s32)592);   /* lfd f25,592(r1) */
    ppc_psq_load_inline(cpu, 24u, cpu->gpr[1] + (u32)(s32)584, false, 0u, false, 0x8008EE78u);   /* psq_l f24, 584(r1), 0, 0 */
    cpu->fpr[24] = tls_ldf64(cpu, cpu->gpr[1] + (u32)(s32)576);   /* lfd f24,576(r1) */
    ppc_psq_load_inline(cpu, 23u, cpu->gpr[1] + (u32)(s32)568, false, 0u, false, 0x8008EE80u);   /* psq_l f23, 568(r1), 0, 0 */
    cpu->fpr[23] = tls_ldf64(cpu, cpu->gpr[1] + (u32)(s32)560);   /* lfd f23,560(r1) */
    ppc_psq_load_inline(cpu, 22u, cpu->gpr[1] + (u32)(s32)552, false, 0u, false, 0x8008EE88u);   /* psq_l f22, 552(r1), 0, 0 */
    cpu->fpr[22] = tls_ldf64(cpu, cpu->gpr[1] + (u32)(s32)544);   /* lfd f22,544(r1) */
    ppc_psq_load_inline(cpu, 21u, cpu->gpr[1] + (u32)(s32)536, false, 0u, false, 0x8008EE90u);   /* psq_l f21, 536(r1), 0, 0 */
    cpu->fpr[21] = tls_ldf64(cpu, cpu->gpr[1] + (u32)(s32)528);   /* lfd f21,528(r1) */
    ppc_psq_load_inline(cpu, 20u, cpu->gpr[1] + (u32)(s32)520, false, 0u, false, 0x8008EE98u);   /* psq_l f20, 520(r1), 0, 0 */
    cpu->fpr[20] = tls_ldf64(cpu, cpu->gpr[1] + (u32)(s32)512);   /* lfd f20,512(r1) */
    ppc_psq_load_inline(cpu, 19u, cpu->gpr[1] + (u32)(s32)504, false, 0u, false, 0x8008EEA0u);   /* psq_l f19, 504(r1), 0, 0 */
    cpu->fpr[19] = tls_ldf64(cpu, cpu->gpr[1] + (u32)(s32)496);   /* lfd f19,496(r1) */
    ppc_psq_load_inline(cpu, 18u, cpu->gpr[1] + (u32)(s32)488, false, 0u, false, 0x8008EEA8u);   /* psq_l f18, 488(r1), 0, 0 */
    cpu->fpr[18] = tls_ldf64(cpu, cpu->gpr[1] + (u32)(s32)480);   /* lfd f18,480(r1) */
    ppc_psq_load_inline(cpu, 17u, cpu->gpr[1] + (u32)(s32)472, false, 0u, false, 0x8008EEB0u);   /* psq_l f17, 472(r1), 0, 0 */
    cpu->fpr[17] = tls_ldf64(cpu, cpu->gpr[1] + (u32)(s32)464);   /* lfd f17,464(r1) */
    cpu->lr = 0x8008EEBCu;
    return 0x80695EECu;
}

u32 tls_native_fn_8008EEBC(CPUState* cpu) {
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)708);   /* lwz r0,708(r1) */
    cpu->lr = cpu->gpr[0];   /* mtlr r0 */
    cpu->gpr[1] = cpu->gpr[1] + 704u;   /* addi r1,r1,704 */
    return cpu->lr;   /* blr */
}
