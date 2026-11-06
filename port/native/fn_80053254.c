/* Port of fn_80053254 (0x80053254, game_player.c) - 3 of its pieces, EMITTED by tools/port_emit_pieces.py from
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
// PORT-ROW: 0x80053254  tls_native_fn_80053254  pc  none   # piece 0 (returns cpu->lr)
// PORT-ROW: 0x800532DC  tls_native_fn_800532DC  pc  none  ret:84   # piece 1 (returns the caller's lr from r1+84 - 4 columns?)
// PORT-ROW: 0x80053304  tls_native_fn_80053304  pc  none  ret:-796,yield:0x80052760   # piece 2 (returns the caller's lr from r1+-796 - 4 columns?)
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

u32 tls_native_fn_80053254(CPUState* cpu) {
    goto label_80053254;   /* the region is a graph: enter at the row's pc */
label_80053254:;
    { u32 ea = cpu->gpr[1] + (u32)(s32)-80; mem_write32(cpu, ea, cpu->gpr[1]); cpu->gpr[1] = ea; }   /* stwu r1, -80(r1) */
label_80053258:;
    cpu->gpr[0] = cpu->lr;   /* mflr r0 */
label_8005325C:;
    { s32 val_a = (s32)(cpu->gpr[3]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r3, 0 */
label_80053260:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)84, cpu->gpr[0]);   /* stw r0,84(r1) */
label_80053264:;
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)64, cpu->fpr[31]);   /* stfd f31,64(r1) */
label_80053268:;
    ppc_psq_store_inline(cpu, 31u, cpu->gpr[1] + (u32)(s32)72, false, 0u, false, 0x80053268u);   /* psq_st f31, 72(r1), 0, 0 */
label_8005326C:;
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)48, cpu->fpr[30]);   /* stfd f30,48(r1) */
label_80053270:;
    ppc_psq_store_inline(cpu, 30u, cpu->gpr[1] + (u32)(s32)56, false, 0u, false, 0x80053270u);   /* psq_st f30, 56(r1), 0, 0 */
label_80053274:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)44, cpu->gpr[31]);   /* stw r31,44(r1) */
label_80053278:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)40, cpu->gpr[30]);   /* stw r30,40(r1) */
label_8005327C:;
    cpu->gpr[30] = cpu->gpr[5];   /* or r30, r5, r5 */
label_80053280:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)36, cpu->gpr[29]);   /* stw r29,36(r1) */
label_80053284:;
    cpu->gpr[29] = cpu->gpr[4];   /* or r29, r4, r4 */
label_80053288:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)32, cpu->gpr[28]);   /* stw r28,32(r1) */
label_8005328C:;
    cpu->gpr[28] = cpu->gpr[3];   /* or r28, r3, r3 */
label_80053290:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_8005329C;   /* 12, 2, 0x8005329C */
label_80053294:;
    cpu->gpr[0] = 0u;   /* li r0,0 */
label_80053298:;
    mem_write32(cpu, cpu->gpr[3] + (u32)(s32)0, cpu->gpr[0]);   /* stw r0,0(r3) */
label_8005329C:;
    cpu->fpr[3] = (f64)tls_ldf32(cpu, cpu->gpr[5] + (u32)(s32)56);   /* lfs f3,56(r5) */
    cpu->ps1[3] = cpu->fpr[3];   /* lfs writes the paired-single half too */
label_800532A0:;
    cpu->gpr[3] = cpu->gpr[1] + 8u;   /* addi r3,r1,8 */
label_800532A4:;
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[4] + (u32)(s32)8);   /* lfs f0,8(r4) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_800532A8:;
    cpu->fpr[5] = (f64)tls_ldf32(cpu, cpu->gpr[5] + (u32)(s32)52);   /* lfs f5,52(r5) */
    cpu->ps1[5] = cpu->fpr[5];   /* lfs writes the paired-single half too */
label_800532AC:;
    ppc_fsubs(cpu, 6u, 3u, 0u);   /* fsubs f6, f3, f0 */
label_800532B0:;
    cpu->fpr[4] = (f64)tls_ldf32(cpu, cpu->gpr[4] + (u32)(s32)4);   /* lfs f4,4(r4) */
    cpu->ps1[4] = cpu->fpr[4];   /* lfs writes the paired-single half too */
label_800532B4:;
    cpu->fpr[3] = (f64)tls_ldf32(cpu, cpu->gpr[5] + (u32)(s32)48);   /* lfs f3,48(r5) */
    cpu->ps1[3] = cpu->fpr[3];   /* lfs writes the paired-single half too */
label_800532B8:;
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[4] + (u32)(s32)0);   /* lfs f0,0(r4) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_800532BC:;
    ppc_fsubs(cpu, 4u, 5u, 4u);   /* fsubs f4, f5, f4 */
label_800532C0:;
    cpu->fpr[31] = (f64)tls_ldf32(cpu, cpu->gpr[4] + (u32)(s32)12);   /* lfs f31,12(r4) */
    cpu->ps1[31] = cpu->fpr[31];   /* lfs writes the paired-single half too */
label_800532C4:;
    cpu->fpr[30] = (f64)tls_ldf32(cpu, cpu->gpr[5] + (u32)(s32)60);   /* lfs f30,60(r5) */
    cpu->ps1[30] = cpu->fpr[30];   /* lfs writes the paired-single half too */
label_800532C8:;
    ppc_fsubs(cpu, 0u, 3u, 0u);   /* fsubs f0, f3, f0 */
label_800532CC:;
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)8, (f32)cpu->fpr[0]);   /* stfs f0,8(r1) */
label_800532D0:;
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)12, (f32)cpu->fpr[4]);   /* stfs f4,12(r1) */
label_800532D4:;
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)16, (f32)cpu->fpr[6]);   /* stfs f6,16(r1) */
label_800532D8:;
    cpu->lr = 0x800532DCu;   /* continuation of the call at 800532D8 */
    return 0x805F9920u;
}

u32 tls_native_fn_800532DC(CPUState* cpu) {
    goto label_800532DC;   /* the region is a graph: enter at the row's pc */
label_800532DC:;
    ppc_fadds(cpu, 0u, 31u, 30u);   /* fadds f0, f31, f30 */
label_800532E0:;
    ppc_fmuls(cpu, 0u, 0u, 0u);   /* fmuls f0, f0, f0 */
label_800532E4:;
    ppc_fcmp(cpu, 0u, cpu->fpr[1], cpu->fpr[0], true);   /* fcmpo cr0, f1, f0 */
label_800532E8:;
    if ((cpu->cr & 0x40000000u) == 0u) goto label_800532F4;   /* 4, 1, 0x800532F4 */
label_800532EC:;
    cpu->gpr[3] = 0u;   /* li r3,0 */
label_800532F0:;
    goto label_8005336C;   /* b 0x8005336C */
label_800532F4:;
    cpu->gpr[31] = cpu->gpr[30] + 36u;   /* addi r31,r30,36 */
label_800532F8:;
    cpu->gpr[4] = cpu->gpr[1] + 8u;   /* addi r4,r1,8 */
label_800532FC:;
    cpu->gpr[3] = cpu->gpr[31];   /* or r3, r31, r31 */
label_80053300:;
    cpu->lr = 0x80053304u;   /* continuation of the call at 80053300 */
    return 0x805F9990u;
label_8005336C:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)84);   /* lwz r0,84(r1) */
label_80053370:;
    ppc_psq_load_inline(cpu, 31u, cpu->gpr[1] + (u32)(s32)72, false, 0u, false, 0x80053370u);   /* psq_l f31, 72(r1), 0, 0 */
label_80053374:;
    cpu->fpr[31] = tls_ldf64(cpu, cpu->gpr[1] + (u32)(s32)64);   /* lfd f31,64(r1) */
label_80053378:;
    ppc_psq_load_inline(cpu, 30u, cpu->gpr[1] + (u32)(s32)56, false, 0u, false, 0x80053378u);   /* psq_l f30, 56(r1), 0, 0 */
label_8005337C:;
    cpu->fpr[30] = tls_ldf64(cpu, cpu->gpr[1] + (u32)(s32)48);   /* lfd f30,48(r1) */
label_80053380:;
    cpu->gpr[31] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)44);   /* lwz r31,44(r1) */
label_80053384:;
    cpu->gpr[30] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)40);   /* lwz r30,40(r1) */
label_80053388:;
    cpu->gpr[29] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)36);   /* lwz r29,36(r1) */
label_8005338C:;
    cpu->gpr[28] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)32);   /* lwz r28,32(r1) */
label_80053390:;
    cpu->lr = cpu->gpr[0];   /* mtlr r0 */
label_80053394:;
    cpu->gpr[1] = cpu->gpr[1] + 80u;   /* addi r1,r1,80 */
label_80053398:;
    return cpu->lr;   /* blr */
}

u32 tls_native_fn_80053304(CPUState* cpu) {
    goto label_80053304;   /* the region is a graph: enter at the row's pc */
label_80052760:;
    cpu->downcount -= 41u;   /* the chunk pays this on entry */
    { u32 ea = cpu->gpr[1] + (u32)(s32)-880; mem_write32(cpu, ea, cpu->gpr[1]); cpu->gpr[1] = ea; }   /* stwu r1, -880(r1) */
label_80052764:;
    cpu->gpr[0] = cpu->lr;   /* mflr r0 */
label_80052768:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)884, cpu->gpr[0]);   /* stw r0,884(r1) */
label_8005276C:;
    cpu->gpr[11] = cpu->gpr[1] + 592u;   /* addi r11,r1,592 */
label_80052770:;
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)864, cpu->fpr[31]);   /* stfd f31,864(r1) */
label_80052774:;
    ppc_psq_store_inline(cpu, 31u, cpu->gpr[1] + (u32)(s32)872, false, 0u, false, 0x80052774u);   /* psq_st f31, 872(r1), 0, 0 */
label_80052778:;
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)848, cpu->fpr[30]);   /* stfd f30,848(r1) */
label_8005277C:;
    ppc_psq_store_inline(cpu, 30u, cpu->gpr[1] + (u32)(s32)856, false, 0u, false, 0x8005277Cu);   /* psq_st f30, 856(r1), 0, 0 */
label_80052780:;
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)832, cpu->fpr[29]);   /* stfd f29,832(r1) */
label_80052784:;
    ppc_psq_store_inline(cpu, 29u, cpu->gpr[1] + (u32)(s32)840, false, 0u, false, 0x80052784u);   /* psq_st f29, 840(r1), 0, 0 */
label_80052788:;
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)816, cpu->fpr[28]);   /* stfd f28,816(r1) */
label_8005278C:;
    ppc_psq_store_inline(cpu, 28u, cpu->gpr[1] + (u32)(s32)824, false, 0u, false, 0x8005278Cu);   /* psq_st f28, 824(r1), 0, 0 */
label_80052790:;
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)800, cpu->fpr[27]);   /* stfd f27,800(r1) */
label_80052794:;
    ppc_psq_store_inline(cpu, 27u, cpu->gpr[1] + (u32)(s32)808, false, 0u, false, 0x80052794u);   /* psq_st f27, 808(r1), 0, 0 */
label_80052798:;
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)784, cpu->fpr[26]);   /* stfd f26,784(r1) */
label_8005279C:;
    ppc_psq_store_inline(cpu, 26u, cpu->gpr[1] + (u32)(s32)792, false, 0u, false, 0x8005279Cu);   /* psq_st f26, 792(r1), 0, 0 */
label_800527A0:;
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)768, cpu->fpr[25]);   /* stfd f25,768(r1) */
label_800527A4:;
    ppc_psq_store_inline(cpu, 25u, cpu->gpr[1] + (u32)(s32)776, false, 0u, false, 0x800527A4u);   /* psq_st f25, 776(r1), 0, 0 */
label_800527A8:;
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)752, cpu->fpr[24]);   /* stfd f24,752(r1) */
label_800527AC:;
    ppc_psq_store_inline(cpu, 24u, cpu->gpr[1] + (u32)(s32)760, false, 0u, false, 0x800527ACu);   /* psq_st f24, 760(r1), 0, 0 */
label_800527B0:;
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)736, cpu->fpr[23]);   /* stfd f23,736(r1) */
label_800527B4:;
    ppc_psq_store_inline(cpu, 23u, cpu->gpr[1] + (u32)(s32)744, false, 0u, false, 0x800527B4u);   /* psq_st f23, 744(r1), 0, 0 */
label_800527B8:;
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)720, cpu->fpr[22]);   /* stfd f22,720(r1) */
label_800527BC:;
    ppc_psq_store_inline(cpu, 22u, cpu->gpr[1] + (u32)(s32)728, false, 0u, false, 0x800527BCu);   /* psq_st f22, 728(r1), 0, 0 */
label_800527C0:;
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)704, cpu->fpr[21]);   /* stfd f21,704(r1) */
label_800527C4:;
    ppc_psq_store_inline(cpu, 21u, cpu->gpr[1] + (u32)(s32)712, false, 0u, false, 0x800527C4u);   /* psq_st f21, 712(r1), 0, 0 */
label_800527C8:;
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)688, cpu->fpr[20]);   /* stfd f20,688(r1) */
label_800527CC:;
    ppc_psq_store_inline(cpu, 20u, cpu->gpr[1] + (u32)(s32)696, false, 0u, false, 0x800527CCu);   /* psq_st f20, 696(r1), 0, 0 */
label_800527D0:;
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)672, cpu->fpr[19]);   /* stfd f19,672(r1) */
label_800527D4:;
    ppc_psq_store_inline(cpu, 19u, cpu->gpr[1] + (u32)(s32)680, false, 0u, false, 0x800527D4u);   /* psq_st f19, 680(r1), 0, 0 */
label_800527D8:;
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)656, cpu->fpr[18]);   /* stfd f18,656(r1) */
label_800527DC:;
    ppc_psq_store_inline(cpu, 18u, cpu->gpr[1] + (u32)(s32)664, false, 0u, false, 0x800527DCu);   /* psq_st f18, 664(r1), 0, 0 */
label_800527E0:;
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)640, cpu->fpr[17]);   /* stfd f17,640(r1) */
label_800527E4:;
    ppc_psq_store_inline(cpu, 17u, cpu->gpr[1] + (u32)(s32)648, false, 0u, false, 0x800527E4u);   /* psq_st f17, 648(r1), 0, 0 */
label_800527E8:;
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)624, cpu->fpr[16]);   /* stfd f16,624(r1) */
label_800527EC:;
    ppc_psq_store_inline(cpu, 16u, cpu->gpr[1] + (u32)(s32)632, false, 0u, false, 0x800527ECu);   /* psq_st f16, 632(r1), 0, 0 */
label_800527F0:;
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)608, cpu->fpr[15]);   /* stfd f15,608(r1) */
label_800527F4:;
    ppc_psq_store_inline(cpu, 15u, cpu->gpr[1] + (u32)(s32)616, false, 0u, false, 0x800527F4u);   /* psq_st f15, 616(r1), 0, 0 */
label_800527F8:;
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)592, cpu->fpr[14]);   /* stfd f14,592(r1) */
label_800527FC:;
    ppc_psq_store_inline(cpu, 14u, cpu->gpr[1] + (u32)(s32)600, false, 0u, false, 0x800527FCu);   /* psq_st f14, 600(r1), 0, 0 */
label_80052800:;
    cpu->lr = 0x80052804u;   /* continuation of the call at 80052800 */
    return 0x80695EA4u;
label_80053304:;
    cpu->downcount -= 5u;   /* the chunk pays this on entry */
    cpu->fpr[2] = tls_f64_from_bits(tls_f64_bits(cpu->fpr[1]) ^ 0x8000000000000000ull);   /* fneg f2, f1 */
label_80053308:;
    ppc_fmuls(cpu, 0u, 31u, 31u);   /* fmuls f0, f31, f31 */
label_8005330C:;
    ppc_fmuls(cpu, 3u, 2u, 2u);   /* fmuls f3, f2, f2 */
label_80053310:;
    ppc_fcmp(cpu, 0u, cpu->fpr[3], cpu->fpr[0], true);   /* fcmpo cr0, f3, f0 */
label_80053314:;
    if ((cpu->cr & 0x40000000u) == 0u) goto label_80053320;   /* 4, 1, 0x80053320 */
label_80053318:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    cpu->gpr[3] = 0u;   /* li r3,0 */
label_8005331C:;
    goto label_8005336C;   /* b 0x8005336C */
label_80053320:;
    cpu->downcount -= 8u;   /* the chunk pays this on entry */
    cpu->fpr[1] = cpu->fpr[31];   /* fmr f1, f31 */
label_80053324:;
    cpu->gpr[3] = cpu->gpr[28];   /* or r3, r28, r28 */
label_80053328:;
    cpu->gpr[4] = cpu->gpr[29];   /* or r4, r29, r29 */
label_8005332C:;
    cpu->gpr[5] = cpu->gpr[30];   /* or r5, r30, r30 */
label_80053330:;
    cpu->gpr[8] = cpu->gpr[31];   /* or r8, r31, r31 */
label_80053334:;
    cpu->gpr[6] = cpu->gpr[30] + 12u;   /* addi r6,r30,12 */
label_80053338:;
    cpu->gpr[7] = cpu->gpr[30] + 24u;   /* addi r7,r30,24 */
label_8005333C:;
    cpu->lr = 0x80053340u;   /* the chunk's bl: the callee is BEHIND the site */
    if (cpu->downcount <= tls_oracle_chain_threshold())
        return 0x80052760u;   /* the chunk suspends AT the call (the callee is BEHIND the site) */
    goto label_80052760;   /* INLINED: the callee cannot return, so its code is in this region */
label_8005336C:;
    cpu->downcount -= 13u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)84);   /* lwz r0,84(r1) */
label_80053370:;
    ppc_psq_load_inline(cpu, 31u, cpu->gpr[1] + (u32)(s32)72, false, 0u, false, 0x80053370u);   /* psq_l f31, 72(r1), 0, 0 */
label_80053374:;
    cpu->fpr[31] = tls_ldf64(cpu, cpu->gpr[1] + (u32)(s32)64);   /* lfd f31,64(r1) */
label_80053378:;
    ppc_psq_load_inline(cpu, 30u, cpu->gpr[1] + (u32)(s32)56, false, 0u, false, 0x80053378u);   /* psq_l f30, 56(r1), 0, 0 */
label_8005337C:;
    cpu->fpr[30] = tls_ldf64(cpu, cpu->gpr[1] + (u32)(s32)48);   /* lfd f30,48(r1) */
label_80053380:;
    cpu->gpr[31] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)44);   /* lwz r31,44(r1) */
label_80053384:;
    cpu->gpr[30] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)40);   /* lwz r30,40(r1) */
label_80053388:;
    cpu->gpr[29] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)36);   /* lwz r29,36(r1) */
label_8005338C:;
    cpu->gpr[28] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)32);   /* lwz r28,32(r1) */
label_80053390:;
    cpu->lr = cpu->gpr[0];   /* mtlr r0 */
label_80053394:;
    cpu->gpr[1] = cpu->gpr[1] + 80u;   /* addi r1,r1,80 */
label_80053398:;
    return cpu->lr;   /* blr */
}
