/* Port of fn_800C82FC (0x800C82FC, game_ik.c) - 5 of its pieces, EMITTED by tools/port_emit_pieces.py from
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
// PORT-ROW: 0x800C82FC  tls_native_fn_800C82FC  pc  none   # returns cpu->lr (4 columns)
// PORT-ROW: 0x800C86D0  tls_native_fn_800C86D0  pc  none  ret:36
// PORT-ROW: 0x800C86E4  tls_native_fn_800C86E4  pc  none  ret:36
// PORT-ROW: 0x800C872C  tls_native_fn_800C872C  pc  none  ret:36
// PORT-ROW: 0x800C8744  tls_native_fn_800C8744  pc  none  ret:36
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

u32 tls_native_fn_800C82FC(CPUState* cpu) {
label_800C82FC:;
    { u32 ea = cpu->gpr[1] + (u32)(s32)-32; mem_write32(cpu, ea, cpu->gpr[1]); cpu->gpr[1] = ea; }   /* stwu r1, -32(r1) */
label_800C8300:;
    cpu->gpr[0] = cpu->lr;   /* mflr r0 */
label_800C8304:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)36, cpu->gpr[0]);   /* stw r0,36(r1) */
label_800C8308:;
    ppc_fp_available_inline(cpu, 0x800C8308);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)16, cpu->fpr[31]);   /* stfd f31,16(r1) */
label_800C830C:;
    ppc_fp_available_inline(cpu, 0x800C830C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 31u, cpu->gpr[1] + (u32)(s32)24, false, 0u, false, 0x800C830Cu);   /* psq_st f31, 24(r1), 0, 0 */
label_800C8310:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)12, cpu->gpr[31]);   /* stw r31,12(r1) */
label_800C8314:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)8, cpu->gpr[30]);   /* stw r30,8(r1) */
label_800C8318:;
    cpu->gpr[30] = cpu->gpr[3];   /* or r30, r3, r3 */
label_800C831C:;
    cpu->gpr[0] = mem_read8(cpu, cpu->gpr[3] + (u32)(s32)248);   /* lbz r0,248(r3) */
label_800C8320:;
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 0 */
label_800C8324:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_800C8450;   /* 12, 2, 0x800C8450 */
label_800C8328:;
    ppc_fp_available_inline(cpu, 0x800C8328);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[3] + (u32)(s32)236);   /* lfs f0,236(r3) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_800C832C:;
    ppc_fp_available_inline(cpu, 0x800C832C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[5] = (f64)tls_ldf32(cpu, cpu->gpr[3] + (u32)(s32)244);   /* lfs f5,244(r3) */
    cpu->ps1[5] = cpu->fpr[5];   /* lfs writes the paired-single half too */
label_800C8330:;
    ppc_fp_available_inline(cpu, 0x800C8330);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[4] = (f64)tls_ldf32(cpu, cpu->gpr[2] + (u32)(s32)-29752);   /* lfs f4,-29752(r2) */
    cpu->ps1[4] = cpu->fpr[4];   /* lfs writes the paired-single half too */
label_800C8334:;
    ppc_fp_available_inline(cpu, 0x800C8334);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fadds(cpu, 0u, 0u, 5u);   /* fadds f0, f0, f5 */
label_800C8338:;
    ppc_fp_available_inline(cpu, 0x800C8338);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fcmp(cpu, 0u, cpu->fpr[5], cpu->fpr[4], true);   /* fcmpo cr0, f5, f4 */
label_800C833C:;
    ppc_fp_available_inline(cpu, 0x800C833C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[3] + (u32)(s32)236, (f32)cpu->fpr[0]);   /* stfs f0,236(r3) */
label_800C8340:;
    { u32 a = (cpu->cr >> (31u - 1u)) & 1u;
      u32 b = (cpu->cr >> (31u - 2u)) & 1u;
      u32 mask = 0x20000000u;
      u32 value = (a | b) & 1u;
      cpu->cr = (cpu->cr & ~mask) | (value ? mask : 0u); }   /* cror 2, 1, 2 */
label_800C8344:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_800C83CC;   /* 4, 2, 0x800C83CC */
label_800C8348:;
    ppc_fp_available_inline(cpu, 0x800C8348);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fcmp(cpu, 0u, cpu->fpr[0], cpu->fpr[4], true);   /* fcmpo cr0, f0, f4 */
label_800C834C:;
    if ((cpu->cr & 0x80000000u) == 0u) goto label_800C8360;   /* 4, 0, 0x800C8360 */
label_800C8350:;
    ppc_fp_available_inline(cpu, 0x800C8350);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[3] + (u32)(s32)252);   /* lfs f0,252(r3) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_800C8354:;
    ppc_fp_available_inline(cpu, 0x800C8354);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[3] + (u32)(s32)260, (f32)cpu->fpr[0]);   /* stfs f0,260(r3) */
label_800C8358:;
    ppc_fp_available_inline(cpu, 0x800C8358);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[3] + (u32)(s32)236, (f32)cpu->fpr[4]);   /* stfs f4,236(r3) */
label_800C835C:;
    goto label_800C8450;   /* b 0x800C8450 */
label_800C8360:;
    ppc_fp_available_inline(cpu, 0x800C8360);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[3] = (f64)tls_ldf32(cpu, cpu->gpr[3] + (u32)(s32)240);   /* lfs f3,240(r3) */
    cpu->ps1[3] = cpu->fpr[3];   /* lfs writes the paired-single half too */
label_800C8364:;
    ppc_fp_available_inline(cpu, 0x800C8364);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fcmp(cpu, 0u, cpu->fpr[0], cpu->fpr[3], true);   /* fcmpo cr0, f0, f3 */
label_800C8368:;
    if ((cpu->cr & 0x80000000u) == 0u) goto label_800C8398;   /* 4, 0, 0x800C8398 */
label_800C836C:;
    ppc_fp_available_inline(cpu, 0x800C836C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fdivs(cpu, 5u, 0u, 3u);   /* fdivs f5, f0, f3 */
label_800C8370:;
    ppc_fp_available_inline(cpu, 0x800C8370);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[3] = (f64)tls_ldf32(cpu, cpu->gpr[3] + (u32)(s32)256);   /* lfs f3,256(r3) */
    cpu->ps1[3] = cpu->fpr[3];   /* lfs writes the paired-single half too */
label_800C8374:;
    ppc_fp_available_inline(cpu, 0x800C8374);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[4] = (f64)tls_ldf32(cpu, cpu->gpr[3] + (u32)(s32)252);   /* lfs f4,252(r3) */
    cpu->ps1[4] = cpu->fpr[4];   /* lfs writes the paired-single half too */
label_800C8378:;
    ppc_fp_available_inline(cpu, 0x800C8378);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[3] + (u32)(s32)260);   /* lfs f0,260(r3) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_800C837C:;
    ppc_fp_available_inline(cpu, 0x800C837C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fsubs(cpu, 3u, 3u, 4u);   /* fsubs f3, f3, f4 */
label_800C8380:;
    ppc_fp_available_inline(cpu, 0x800C8380);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fmuls(cpu, 3u, 5u, 3u);   /* fmuls f3, f5, f3 */
label_800C8384:;
    ppc_fp_available_inline(cpu, 0x800C8384);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fadds(cpu, 3u, 4u, 3u);   /* fadds f3, f4, f3 */
label_800C8388:;
    ppc_fp_available_inline(cpu, 0x800C8388);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[3] + (u32)(s32)260, (f32)cpu->fpr[3]);   /* stfs f3,260(r3) */
label_800C838C:;
    ppc_fp_available_inline(cpu, 0x800C838C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fsubs(cpu, 0u, 3u, 0u);   /* fsubs f0, f3, f0 */
label_800C8390:;
    ppc_fp_available_inline(cpu, 0x800C8390);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[3] + (u32)(s32)264, (f32)cpu->fpr[0]);   /* stfs f0,264(r3) */
label_800C8394:;
    goto label_800C8450;   /* b 0x800C8450 */
label_800C8398:;
    ppc_fp_available_inline(cpu, 0x800C8398);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fcmp(cpu, 0u, cpu->fpr[5], cpu->fpr[4], true);   /* fcmpo cr0, f5, f4 */
label_800C839C:;
    { u32 a = (cpu->cr >> (31u - 1u)) & 1u;
      u32 b = (cpu->cr >> (31u - 2u)) & 1u;
      u32 mask = 0x20000000u;
      u32 value = (a | b) & 1u;
      cpu->cr = (cpu->cr & ~mask) | (value ? mask : 0u); }   /* cror 2, 1, 2 */
label_800C83A0:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_800C83B4;   /* 4, 2, 0x800C83B4 */
label_800C83A4:;
    ppc_fp_available_inline(cpu, 0x800C83A4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[3] + (u32)(s32)256);   /* lfs f0,256(r3) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_800C83A8:;
    ppc_fp_available_inline(cpu, 0x800C83A8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[3] + (u32)(s32)260, (f32)cpu->fpr[0]);   /* stfs f0,260(r3) */
label_800C83AC:;
    ppc_fp_available_inline(cpu, 0x800C83AC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[3] + (u32)(s32)236, (f32)cpu->fpr[3]);   /* stfs f3,236(r3) */
label_800C83B0:;
    goto label_800C83C0;   /* b 0x800C83C0 */
label_800C83B4:;
    ppc_fp_available_inline(cpu, 0x800C83B4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[3] + (u32)(s32)252);   /* lfs f0,252(r3) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_800C83B8:;
    ppc_fp_available_inline(cpu, 0x800C83B8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[3] + (u32)(s32)260, (f32)cpu->fpr[0]);   /* stfs f0,260(r3) */
label_800C83BC:;
    ppc_fp_available_inline(cpu, 0x800C83BC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[3] + (u32)(s32)236, (f32)cpu->fpr[4]);   /* stfs f4,236(r3) */
label_800C83C0:;
    cpu->gpr[0] = 0u;   /* li r0,0 */
label_800C83C4:;
    mem_write8(cpu, cpu->gpr[3] + (u32)(s32)248, (u8)cpu->gpr[0]);   /* stb r0,248(r3) */
label_800C83C8:;
    goto label_800C8450;   /* b 0x800C8450 */
label_800C83CC:;
    ppc_fp_available_inline(cpu, 0x800C83CC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fcmp(cpu, 0u, cpu->fpr[0], cpu->fpr[4], true);   /* fcmpo cr0, f0, f4 */
label_800C83D0:;
    if ((cpu->cr & 0x80000000u) == 0u) goto label_800C840C;   /* 4, 0, 0x800C840C */
label_800C83D4:;
    ppc_fp_available_inline(cpu, 0x800C83D4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fcmp(cpu, 0u, cpu->fpr[5], cpu->fpr[4], true);   /* fcmpo cr0, f5, f4 */
label_800C83D8:;
    { u32 a = (cpu->cr >> (31u - 1u)) & 1u;
      u32 b = (cpu->cr >> (31u - 2u)) & 1u;
      u32 mask = 0x20000000u;
      u32 value = (a | b) & 1u;
      cpu->cr = (cpu->cr & ~mask) | (value ? mask : 0u); }   /* cror 2, 1, 2 */
label_800C83DC:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_800C83F4;   /* 4, 2, 0x800C83F4 */
label_800C83E0:;
    ppc_fp_available_inline(cpu, 0x800C83E0);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[3] = (f64)tls_ldf32(cpu, cpu->gpr[3] + (u32)(s32)256);   /* lfs f3,256(r3) */
    cpu->ps1[3] = cpu->fpr[3];   /* lfs writes the paired-single half too */
label_800C83E4:;
    ppc_fp_available_inline(cpu, 0x800C83E4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[3] + (u32)(s32)240);   /* lfs f0,240(r3) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_800C83E8:;
    ppc_fp_available_inline(cpu, 0x800C83E8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[3] + (u32)(s32)260, (f32)cpu->fpr[3]);   /* stfs f3,260(r3) */
label_800C83EC:;
    ppc_fp_available_inline(cpu, 0x800C83EC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[3] + (u32)(s32)236, (f32)cpu->fpr[0]);   /* stfs f0,236(r3) */
label_800C83F0:;
    goto label_800C8400;   /* b 0x800C8400 */
label_800C83F4:;
    ppc_fp_available_inline(cpu, 0x800C83F4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[3] + (u32)(s32)252);   /* lfs f0,252(r3) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_800C83F8:;
    ppc_fp_available_inline(cpu, 0x800C83F8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[3] + (u32)(s32)260, (f32)cpu->fpr[0]);   /* stfs f0,260(r3) */
label_800C83FC:;
    ppc_fp_available_inline(cpu, 0x800C83FC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[3] + (u32)(s32)236, (f32)cpu->fpr[4]);   /* stfs f4,236(r3) */
label_800C8400:;
    cpu->gpr[0] = 0u;   /* li r0,0 */
label_800C8404:;
    mem_write8(cpu, cpu->gpr[3] + (u32)(s32)248, (u8)cpu->gpr[0]);   /* stb r0,248(r3) */
label_800C8408:;
    goto label_800C8450;   /* b 0x800C8450 */
label_800C840C:;
    ppc_fp_available_inline(cpu, 0x800C840C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[3] = (f64)tls_ldf32(cpu, cpu->gpr[3] + (u32)(s32)240);   /* lfs f3,240(r3) */
    cpu->ps1[3] = cpu->fpr[3];   /* lfs writes the paired-single half too */
label_800C8410:;
    ppc_fp_available_inline(cpu, 0x800C8410);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fcmp(cpu, 0u, cpu->fpr[0], cpu->fpr[3], true);   /* fcmpo cr0, f0, f3 */
label_800C8414:;
    if ((cpu->cr & 0x80000000u) == 0u) goto label_800C8444;   /* 4, 0, 0x800C8444 */
label_800C8418:;
    ppc_fp_available_inline(cpu, 0x800C8418);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fdivs(cpu, 5u, 0u, 3u);   /* fdivs f5, f0, f3 */
label_800C841C:;
    ppc_fp_available_inline(cpu, 0x800C841C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[3] = (f64)tls_ldf32(cpu, cpu->gpr[3] + (u32)(s32)256);   /* lfs f3,256(r3) */
    cpu->ps1[3] = cpu->fpr[3];   /* lfs writes the paired-single half too */
label_800C8420:;
    ppc_fp_available_inline(cpu, 0x800C8420);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[4] = (f64)tls_ldf32(cpu, cpu->gpr[3] + (u32)(s32)252);   /* lfs f4,252(r3) */
    cpu->ps1[4] = cpu->fpr[4];   /* lfs writes the paired-single half too */
label_800C8424:;
    ppc_fp_available_inline(cpu, 0x800C8424);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[3] + (u32)(s32)260);   /* lfs f0,260(r3) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_800C8428:;
    ppc_fp_available_inline(cpu, 0x800C8428);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fsubs(cpu, 3u, 3u, 4u);   /* fsubs f3, f3, f4 */
label_800C842C:;
    ppc_fp_available_inline(cpu, 0x800C842C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fmuls(cpu, 3u, 5u, 3u);   /* fmuls f3, f5, f3 */
label_800C8430:;
    ppc_fp_available_inline(cpu, 0x800C8430);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fadds(cpu, 3u, 4u, 3u);   /* fadds f3, f4, f3 */
label_800C8434:;
    ppc_fp_available_inline(cpu, 0x800C8434);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[3] + (u32)(s32)260, (f32)cpu->fpr[3]);   /* stfs f3,260(r3) */
label_800C8438:;
    ppc_fp_available_inline(cpu, 0x800C8438);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fsubs(cpu, 0u, 3u, 0u);   /* fsubs f0, f3, f0 */
label_800C843C:;
    ppc_fp_available_inline(cpu, 0x800C843C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[3] + (u32)(s32)264, (f32)cpu->fpr[0]);   /* stfs f0,264(r3) */
label_800C8440:;
    goto label_800C8450;   /* b 0x800C8450 */
label_800C8444:;
    ppc_fp_available_inline(cpu, 0x800C8444);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[3] + (u32)(s32)256);   /* lfs f0,256(r3) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_800C8448:;
    ppc_fp_available_inline(cpu, 0x800C8448);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[3] + (u32)(s32)260, (f32)cpu->fpr[0]);   /* stfs f0,260(r3) */
label_800C844C:;
    ppc_fp_available_inline(cpu, 0x800C844C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[3] + (u32)(s32)236, (f32)cpu->fpr[3]);   /* stfs f3,236(r3) */
label_800C8450:;
    cpu->gpr[0] = mem_read8(cpu, cpu->gpr[3] + (u32)(s32)280);   /* lbz r0,280(r3) */
label_800C8454:;
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 0 */
label_800C8458:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_800C8584;   /* 12, 2, 0x800C8584 */
label_800C845C:;
    ppc_fp_available_inline(cpu, 0x800C845C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[3] + (u32)(s32)268);   /* lfs f0,268(r3) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_800C8460:;
    ppc_fp_available_inline(cpu, 0x800C8460);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[5] = (f64)tls_ldf32(cpu, cpu->gpr[3] + (u32)(s32)276);   /* lfs f5,276(r3) */
    cpu->ps1[5] = cpu->fpr[5];   /* lfs writes the paired-single half too */
label_800C8464:;
    ppc_fp_available_inline(cpu, 0x800C8464);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[4] = (f64)tls_ldf32(cpu, cpu->gpr[2] + (u32)(s32)-29752);   /* lfs f4,-29752(r2) */
    cpu->ps1[4] = cpu->fpr[4];   /* lfs writes the paired-single half too */
label_800C8468:;
    ppc_fp_available_inline(cpu, 0x800C8468);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fadds(cpu, 0u, 0u, 5u);   /* fadds f0, f0, f5 */
label_800C846C:;
    ppc_fp_available_inline(cpu, 0x800C846C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fcmp(cpu, 0u, cpu->fpr[5], cpu->fpr[4], true);   /* fcmpo cr0, f5, f4 */
label_800C8470:;
    ppc_fp_available_inline(cpu, 0x800C8470);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[3] + (u32)(s32)268, (f32)cpu->fpr[0]);   /* stfs f0,268(r3) */
label_800C8474:;
    { u32 a = (cpu->cr >> (31u - 1u)) & 1u;
      u32 b = (cpu->cr >> (31u - 2u)) & 1u;
      u32 mask = 0x20000000u;
      u32 value = (a | b) & 1u;
      cpu->cr = (cpu->cr & ~mask) | (value ? mask : 0u); }   /* cror 2, 1, 2 */
label_800C8478:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_800C8500;   /* 4, 2, 0x800C8500 */
label_800C847C:;
    ppc_fp_available_inline(cpu, 0x800C847C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fcmp(cpu, 0u, cpu->fpr[0], cpu->fpr[4], true);   /* fcmpo cr0, f0, f4 */
label_800C8480:;
    if ((cpu->cr & 0x80000000u) == 0u) goto label_800C8494;   /* 4, 0, 0x800C8494 */
label_800C8484:;
    ppc_fp_available_inline(cpu, 0x800C8484);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[3] + (u32)(s32)284);   /* lfs f0,284(r3) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_800C8488:;
    ppc_fp_available_inline(cpu, 0x800C8488);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[3] + (u32)(s32)292, (f32)cpu->fpr[0]);   /* stfs f0,292(r3) */
label_800C848C:;
    ppc_fp_available_inline(cpu, 0x800C848C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[3] + (u32)(s32)268, (f32)cpu->fpr[4]);   /* stfs f4,268(r3) */
label_800C8490:;
    goto label_800C8584;   /* b 0x800C8584 */
label_800C8494:;
    ppc_fp_available_inline(cpu, 0x800C8494);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[3] = (f64)tls_ldf32(cpu, cpu->gpr[3] + (u32)(s32)272);   /* lfs f3,272(r3) */
    cpu->ps1[3] = cpu->fpr[3];   /* lfs writes the paired-single half too */
label_800C8498:;
    ppc_fp_available_inline(cpu, 0x800C8498);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fcmp(cpu, 0u, cpu->fpr[0], cpu->fpr[3], true);   /* fcmpo cr0, f0, f3 */
label_800C849C:;
    if ((cpu->cr & 0x80000000u) == 0u) goto label_800C84CC;   /* 4, 0, 0x800C84CC */
label_800C84A0:;
    ppc_fp_available_inline(cpu, 0x800C84A0);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fdivs(cpu, 5u, 0u, 3u);   /* fdivs f5, f0, f3 */
label_800C84A4:;
    ppc_fp_available_inline(cpu, 0x800C84A4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[3] = (f64)tls_ldf32(cpu, cpu->gpr[3] + (u32)(s32)288);   /* lfs f3,288(r3) */
    cpu->ps1[3] = cpu->fpr[3];   /* lfs writes the paired-single half too */
label_800C84A8:;
    ppc_fp_available_inline(cpu, 0x800C84A8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[4] = (f64)tls_ldf32(cpu, cpu->gpr[3] + (u32)(s32)284);   /* lfs f4,284(r3) */
    cpu->ps1[4] = cpu->fpr[4];   /* lfs writes the paired-single half too */
label_800C84AC:;
    ppc_fp_available_inline(cpu, 0x800C84AC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[3] + (u32)(s32)292);   /* lfs f0,292(r3) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_800C84B0:;
    ppc_fp_available_inline(cpu, 0x800C84B0);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fsubs(cpu, 3u, 3u, 4u);   /* fsubs f3, f3, f4 */
label_800C84B4:;
    ppc_fp_available_inline(cpu, 0x800C84B4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fmuls(cpu, 3u, 5u, 3u);   /* fmuls f3, f5, f3 */
label_800C84B8:;
    ppc_fp_available_inline(cpu, 0x800C84B8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fadds(cpu, 3u, 4u, 3u);   /* fadds f3, f4, f3 */
label_800C84BC:;
    ppc_fp_available_inline(cpu, 0x800C84BC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[3] + (u32)(s32)292, (f32)cpu->fpr[3]);   /* stfs f3,292(r3) */
label_800C84C0:;
    ppc_fp_available_inline(cpu, 0x800C84C0);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fsubs(cpu, 0u, 3u, 0u);   /* fsubs f0, f3, f0 */
label_800C84C4:;
    ppc_fp_available_inline(cpu, 0x800C84C4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[3] + (u32)(s32)296, (f32)cpu->fpr[0]);   /* stfs f0,296(r3) */
label_800C84C8:;
    goto label_800C8584;   /* b 0x800C8584 */
label_800C84CC:;
    ppc_fp_available_inline(cpu, 0x800C84CC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fcmp(cpu, 0u, cpu->fpr[5], cpu->fpr[4], true);   /* fcmpo cr0, f5, f4 */
label_800C84D0:;
    { u32 a = (cpu->cr >> (31u - 1u)) & 1u;
      u32 b = (cpu->cr >> (31u - 2u)) & 1u;
      u32 mask = 0x20000000u;
      u32 value = (a | b) & 1u;
      cpu->cr = (cpu->cr & ~mask) | (value ? mask : 0u); }   /* cror 2, 1, 2 */
label_800C84D4:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_800C84E8;   /* 4, 2, 0x800C84E8 */
label_800C84D8:;
    ppc_fp_available_inline(cpu, 0x800C84D8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[3] + (u32)(s32)288);   /* lfs f0,288(r3) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_800C84DC:;
    ppc_fp_available_inline(cpu, 0x800C84DC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[3] + (u32)(s32)292, (f32)cpu->fpr[0]);   /* stfs f0,292(r3) */
label_800C84E0:;
    ppc_fp_available_inline(cpu, 0x800C84E0);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[3] + (u32)(s32)268, (f32)cpu->fpr[3]);   /* stfs f3,268(r3) */
label_800C84E4:;
    goto label_800C84F4;   /* b 0x800C84F4 */
label_800C84E8:;
    ppc_fp_available_inline(cpu, 0x800C84E8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[3] + (u32)(s32)284);   /* lfs f0,284(r3) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_800C84EC:;
    ppc_fp_available_inline(cpu, 0x800C84EC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[3] + (u32)(s32)292, (f32)cpu->fpr[0]);   /* stfs f0,292(r3) */
label_800C84F0:;
    ppc_fp_available_inline(cpu, 0x800C84F0);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[3] + (u32)(s32)268, (f32)cpu->fpr[4]);   /* stfs f4,268(r3) */
label_800C84F4:;
    cpu->gpr[0] = 0u;   /* li r0,0 */
label_800C84F8:;
    mem_write8(cpu, cpu->gpr[3] + (u32)(s32)280, (u8)cpu->gpr[0]);   /* stb r0,280(r3) */
label_800C84FC:;
    goto label_800C8584;   /* b 0x800C8584 */
label_800C8500:;
    ppc_fp_available_inline(cpu, 0x800C8500);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fcmp(cpu, 0u, cpu->fpr[0], cpu->fpr[4], true);   /* fcmpo cr0, f0, f4 */
label_800C8504:;
    if ((cpu->cr & 0x80000000u) == 0u) goto label_800C8540;   /* 4, 0, 0x800C8540 */
label_800C8508:;
    ppc_fp_available_inline(cpu, 0x800C8508);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fcmp(cpu, 0u, cpu->fpr[5], cpu->fpr[4], true);   /* fcmpo cr0, f5, f4 */
label_800C850C:;
    { u32 a = (cpu->cr >> (31u - 1u)) & 1u;
      u32 b = (cpu->cr >> (31u - 2u)) & 1u;
      u32 mask = 0x20000000u;
      u32 value = (a | b) & 1u;
      cpu->cr = (cpu->cr & ~mask) | (value ? mask : 0u); }   /* cror 2, 1, 2 */
label_800C8510:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_800C8528;   /* 4, 2, 0x800C8528 */
label_800C8514:;
    ppc_fp_available_inline(cpu, 0x800C8514);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[3] = (f64)tls_ldf32(cpu, cpu->gpr[3] + (u32)(s32)288);   /* lfs f3,288(r3) */
    cpu->ps1[3] = cpu->fpr[3];   /* lfs writes the paired-single half too */
label_800C8518:;
    ppc_fp_available_inline(cpu, 0x800C8518);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[3] + (u32)(s32)272);   /* lfs f0,272(r3) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_800C851C:;
    ppc_fp_available_inline(cpu, 0x800C851C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[3] + (u32)(s32)292, (f32)cpu->fpr[3]);   /* stfs f3,292(r3) */
label_800C8520:;
    ppc_fp_available_inline(cpu, 0x800C8520);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[3] + (u32)(s32)268, (f32)cpu->fpr[0]);   /* stfs f0,268(r3) */
label_800C8524:;
    goto label_800C8534;   /* b 0x800C8534 */
label_800C8528:;
    ppc_fp_available_inline(cpu, 0x800C8528);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[3] + (u32)(s32)284);   /* lfs f0,284(r3) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_800C852C:;
    ppc_fp_available_inline(cpu, 0x800C852C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[3] + (u32)(s32)292, (f32)cpu->fpr[0]);   /* stfs f0,292(r3) */
label_800C8530:;
    ppc_fp_available_inline(cpu, 0x800C8530);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[3] + (u32)(s32)268, (f32)cpu->fpr[4]);   /* stfs f4,268(r3) */
label_800C8534:;
    cpu->gpr[0] = 0u;   /* li r0,0 */
label_800C8538:;
    mem_write8(cpu, cpu->gpr[3] + (u32)(s32)280, (u8)cpu->gpr[0]);   /* stb r0,280(r3) */
label_800C853C:;
    goto label_800C8584;   /* b 0x800C8584 */
label_800C8540:;
    ppc_fp_available_inline(cpu, 0x800C8540);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[3] = (f64)tls_ldf32(cpu, cpu->gpr[3] + (u32)(s32)272);   /* lfs f3,272(r3) */
    cpu->ps1[3] = cpu->fpr[3];   /* lfs writes the paired-single half too */
label_800C8544:;
    ppc_fp_available_inline(cpu, 0x800C8544);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fcmp(cpu, 0u, cpu->fpr[0], cpu->fpr[3], true);   /* fcmpo cr0, f0, f3 */
label_800C8548:;
    if ((cpu->cr & 0x80000000u) == 0u) goto label_800C8578;   /* 4, 0, 0x800C8578 */
label_800C854C:;
    ppc_fp_available_inline(cpu, 0x800C854C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fdivs(cpu, 5u, 0u, 3u);   /* fdivs f5, f0, f3 */
label_800C8550:;
    ppc_fp_available_inline(cpu, 0x800C8550);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[3] = (f64)tls_ldf32(cpu, cpu->gpr[3] + (u32)(s32)288);   /* lfs f3,288(r3) */
    cpu->ps1[3] = cpu->fpr[3];   /* lfs writes the paired-single half too */
label_800C8554:;
    ppc_fp_available_inline(cpu, 0x800C8554);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[4] = (f64)tls_ldf32(cpu, cpu->gpr[3] + (u32)(s32)284);   /* lfs f4,284(r3) */
    cpu->ps1[4] = cpu->fpr[4];   /* lfs writes the paired-single half too */
label_800C8558:;
    ppc_fp_available_inline(cpu, 0x800C8558);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[3] + (u32)(s32)292);   /* lfs f0,292(r3) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_800C855C:;
    ppc_fp_available_inline(cpu, 0x800C855C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fsubs(cpu, 3u, 3u, 4u);   /* fsubs f3, f3, f4 */
label_800C8560:;
    ppc_fp_available_inline(cpu, 0x800C8560);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fmuls(cpu, 3u, 5u, 3u);   /* fmuls f3, f5, f3 */
label_800C8564:;
    ppc_fp_available_inline(cpu, 0x800C8564);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fadds(cpu, 3u, 4u, 3u);   /* fadds f3, f4, f3 */
label_800C8568:;
    ppc_fp_available_inline(cpu, 0x800C8568);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[3] + (u32)(s32)292, (f32)cpu->fpr[3]);   /* stfs f3,292(r3) */
label_800C856C:;
    ppc_fp_available_inline(cpu, 0x800C856C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fsubs(cpu, 0u, 3u, 0u);   /* fsubs f0, f3, f0 */
label_800C8570:;
    ppc_fp_available_inline(cpu, 0x800C8570);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[3] + (u32)(s32)296, (f32)cpu->fpr[0]);   /* stfs f0,296(r3) */
label_800C8574:;
    goto label_800C8584;   /* b 0x800C8584 */
label_800C8578:;
    ppc_fp_available_inline(cpu, 0x800C8578);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[3] + (u32)(s32)288);   /* lfs f0,288(r3) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_800C857C:;
    ppc_fp_available_inline(cpu, 0x800C857C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[3] + (u32)(s32)292, (f32)cpu->fpr[0]);   /* stfs f0,292(r3) */
label_800C8580:;
    ppc_fp_available_inline(cpu, 0x800C8580);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[3] + (u32)(s32)268, (f32)cpu->fpr[3]);   /* stfs f3,268(r3) */
label_800C8584:;
    cpu->gpr[0] = mem_read8(cpu, cpu->gpr[3] + (u32)(s32)312);   /* lbz r0,312(r3) */
label_800C8588:;
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 0 */
label_800C858C:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_800C86B8;   /* 12, 2, 0x800C86B8 */
label_800C8590:;
    ppc_fp_available_inline(cpu, 0x800C8590);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[3] + (u32)(s32)300);   /* lfs f0,300(r3) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_800C8594:;
    ppc_fp_available_inline(cpu, 0x800C8594);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[5] = (f64)tls_ldf32(cpu, cpu->gpr[3] + (u32)(s32)308);   /* lfs f5,308(r3) */
    cpu->ps1[5] = cpu->fpr[5];   /* lfs writes the paired-single half too */
label_800C8598:;
    ppc_fp_available_inline(cpu, 0x800C8598);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[4] = (f64)tls_ldf32(cpu, cpu->gpr[2] + (u32)(s32)-29752);   /* lfs f4,-29752(r2) */
    cpu->ps1[4] = cpu->fpr[4];   /* lfs writes the paired-single half too */
label_800C859C:;
    ppc_fp_available_inline(cpu, 0x800C859C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fadds(cpu, 0u, 0u, 5u);   /* fadds f0, f0, f5 */
label_800C85A0:;
    ppc_fp_available_inline(cpu, 0x800C85A0);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fcmp(cpu, 0u, cpu->fpr[5], cpu->fpr[4], true);   /* fcmpo cr0, f5, f4 */
label_800C85A4:;
    ppc_fp_available_inline(cpu, 0x800C85A4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[3] + (u32)(s32)300, (f32)cpu->fpr[0]);   /* stfs f0,300(r3) */
label_800C85A8:;
    { u32 a = (cpu->cr >> (31u - 1u)) & 1u;
      u32 b = (cpu->cr >> (31u - 2u)) & 1u;
      u32 mask = 0x20000000u;
      u32 value = (a | b) & 1u;
      cpu->cr = (cpu->cr & ~mask) | (value ? mask : 0u); }   /* cror 2, 1, 2 */
label_800C85AC:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_800C8634;   /* 4, 2, 0x800C8634 */
label_800C85B0:;
    ppc_fp_available_inline(cpu, 0x800C85B0);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fcmp(cpu, 0u, cpu->fpr[0], cpu->fpr[4], true);   /* fcmpo cr0, f0, f4 */
label_800C85B4:;
    if ((cpu->cr & 0x80000000u) == 0u) goto label_800C85C8;   /* 4, 0, 0x800C85C8 */
label_800C85B8:;
    ppc_fp_available_inline(cpu, 0x800C85B8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[3] + (u32)(s32)316);   /* lfs f0,316(r3) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_800C85BC:;
    ppc_fp_available_inline(cpu, 0x800C85BC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[3] + (u32)(s32)324, (f32)cpu->fpr[0]);   /* stfs f0,324(r3) */
label_800C85C0:;
    ppc_fp_available_inline(cpu, 0x800C85C0);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[3] + (u32)(s32)300, (f32)cpu->fpr[4]);   /* stfs f4,300(r3) */
label_800C85C4:;
    goto label_800C86B8;   /* b 0x800C86B8 */
label_800C85C8:;
    ppc_fp_available_inline(cpu, 0x800C85C8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[3] = (f64)tls_ldf32(cpu, cpu->gpr[3] + (u32)(s32)304);   /* lfs f3,304(r3) */
    cpu->ps1[3] = cpu->fpr[3];   /* lfs writes the paired-single half too */
label_800C85CC:;
    ppc_fp_available_inline(cpu, 0x800C85CC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fcmp(cpu, 0u, cpu->fpr[0], cpu->fpr[3], true);   /* fcmpo cr0, f0, f3 */
label_800C85D0:;
    if ((cpu->cr & 0x80000000u) == 0u) goto label_800C8600;   /* 4, 0, 0x800C8600 */
label_800C85D4:;
    ppc_fp_available_inline(cpu, 0x800C85D4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fdivs(cpu, 5u, 0u, 3u);   /* fdivs f5, f0, f3 */
label_800C85D8:;
    ppc_fp_available_inline(cpu, 0x800C85D8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[3] = (f64)tls_ldf32(cpu, cpu->gpr[3] + (u32)(s32)320);   /* lfs f3,320(r3) */
    cpu->ps1[3] = cpu->fpr[3];   /* lfs writes the paired-single half too */
label_800C85DC:;
    ppc_fp_available_inline(cpu, 0x800C85DC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[4] = (f64)tls_ldf32(cpu, cpu->gpr[3] + (u32)(s32)316);   /* lfs f4,316(r3) */
    cpu->ps1[4] = cpu->fpr[4];   /* lfs writes the paired-single half too */
label_800C85E0:;
    ppc_fp_available_inline(cpu, 0x800C85E0);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[3] + (u32)(s32)324);   /* lfs f0,324(r3) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_800C85E4:;
    ppc_fp_available_inline(cpu, 0x800C85E4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fsubs(cpu, 3u, 3u, 4u);   /* fsubs f3, f3, f4 */
label_800C85E8:;
    ppc_fp_available_inline(cpu, 0x800C85E8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fmuls(cpu, 3u, 5u, 3u);   /* fmuls f3, f5, f3 */
label_800C85EC:;
    ppc_fp_available_inline(cpu, 0x800C85EC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fadds(cpu, 3u, 4u, 3u);   /* fadds f3, f4, f3 */
label_800C85F0:;
    ppc_fp_available_inline(cpu, 0x800C85F0);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[3] + (u32)(s32)324, (f32)cpu->fpr[3]);   /* stfs f3,324(r3) */
label_800C85F4:;
    ppc_fp_available_inline(cpu, 0x800C85F4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fsubs(cpu, 0u, 3u, 0u);   /* fsubs f0, f3, f0 */
label_800C85F8:;
    ppc_fp_available_inline(cpu, 0x800C85F8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[3] + (u32)(s32)328, (f32)cpu->fpr[0]);   /* stfs f0,328(r3) */
label_800C85FC:;
    goto label_800C86B8;   /* b 0x800C86B8 */
label_800C8600:;
    ppc_fp_available_inline(cpu, 0x800C8600);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fcmp(cpu, 0u, cpu->fpr[5], cpu->fpr[4], true);   /* fcmpo cr0, f5, f4 */
label_800C8604:;
    { u32 a = (cpu->cr >> (31u - 1u)) & 1u;
      u32 b = (cpu->cr >> (31u - 2u)) & 1u;
      u32 mask = 0x20000000u;
      u32 value = (a | b) & 1u;
      cpu->cr = (cpu->cr & ~mask) | (value ? mask : 0u); }   /* cror 2, 1, 2 */
label_800C8608:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_800C861C;   /* 4, 2, 0x800C861C */
label_800C860C:;
    ppc_fp_available_inline(cpu, 0x800C860C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[3] + (u32)(s32)320);   /* lfs f0,320(r3) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_800C8610:;
    ppc_fp_available_inline(cpu, 0x800C8610);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[3] + (u32)(s32)324, (f32)cpu->fpr[0]);   /* stfs f0,324(r3) */
label_800C8614:;
    ppc_fp_available_inline(cpu, 0x800C8614);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[3] + (u32)(s32)300, (f32)cpu->fpr[3]);   /* stfs f3,300(r3) */
label_800C8618:;
    goto label_800C8628;   /* b 0x800C8628 */
label_800C861C:;
    ppc_fp_available_inline(cpu, 0x800C861C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[3] + (u32)(s32)316);   /* lfs f0,316(r3) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_800C8620:;
    ppc_fp_available_inline(cpu, 0x800C8620);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[3] + (u32)(s32)324, (f32)cpu->fpr[0]);   /* stfs f0,324(r3) */
label_800C8624:;
    ppc_fp_available_inline(cpu, 0x800C8624);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[3] + (u32)(s32)300, (f32)cpu->fpr[4]);   /* stfs f4,300(r3) */
label_800C8628:;
    cpu->gpr[0] = 0u;   /* li r0,0 */
label_800C862C:;
    mem_write8(cpu, cpu->gpr[3] + (u32)(s32)312, (u8)cpu->gpr[0]);   /* stb r0,312(r3) */
label_800C8630:;
    goto label_800C86B8;   /* b 0x800C86B8 */
label_800C8634:;
    ppc_fp_available_inline(cpu, 0x800C8634);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fcmp(cpu, 0u, cpu->fpr[0], cpu->fpr[4], true);   /* fcmpo cr0, f0, f4 */
label_800C8638:;
    if ((cpu->cr & 0x80000000u) == 0u) goto label_800C8674;   /* 4, 0, 0x800C8674 */
label_800C863C:;
    ppc_fp_available_inline(cpu, 0x800C863C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fcmp(cpu, 0u, cpu->fpr[5], cpu->fpr[4], true);   /* fcmpo cr0, f5, f4 */
label_800C8640:;
    { u32 a = (cpu->cr >> (31u - 1u)) & 1u;
      u32 b = (cpu->cr >> (31u - 2u)) & 1u;
      u32 mask = 0x20000000u;
      u32 value = (a | b) & 1u;
      cpu->cr = (cpu->cr & ~mask) | (value ? mask : 0u); }   /* cror 2, 1, 2 */
label_800C8644:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_800C865C;   /* 4, 2, 0x800C865C */
label_800C8648:;
    ppc_fp_available_inline(cpu, 0x800C8648);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[3] = (f64)tls_ldf32(cpu, cpu->gpr[3] + (u32)(s32)320);   /* lfs f3,320(r3) */
    cpu->ps1[3] = cpu->fpr[3];   /* lfs writes the paired-single half too */
label_800C864C:;
    ppc_fp_available_inline(cpu, 0x800C864C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[3] + (u32)(s32)304);   /* lfs f0,304(r3) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_800C8650:;
    ppc_fp_available_inline(cpu, 0x800C8650);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[3] + (u32)(s32)324, (f32)cpu->fpr[3]);   /* stfs f3,324(r3) */
label_800C8654:;
    ppc_fp_available_inline(cpu, 0x800C8654);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[3] + (u32)(s32)300, (f32)cpu->fpr[0]);   /* stfs f0,300(r3) */
label_800C8658:;
    goto label_800C8668;   /* b 0x800C8668 */
label_800C865C:;
    ppc_fp_available_inline(cpu, 0x800C865C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[3] + (u32)(s32)316);   /* lfs f0,316(r3) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_800C8660:;
    ppc_fp_available_inline(cpu, 0x800C8660);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[3] + (u32)(s32)324, (f32)cpu->fpr[0]);   /* stfs f0,324(r3) */
label_800C8664:;
    ppc_fp_available_inline(cpu, 0x800C8664);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[3] + (u32)(s32)300, (f32)cpu->fpr[4]);   /* stfs f4,300(r3) */
label_800C8668:;
    cpu->gpr[0] = 0u;   /* li r0,0 */
label_800C866C:;
    mem_write8(cpu, cpu->gpr[3] + (u32)(s32)312, (u8)cpu->gpr[0]);   /* stb r0,312(r3) */
label_800C8670:;
    goto label_800C86B8;   /* b 0x800C86B8 */
label_800C8674:;
    ppc_fp_available_inline(cpu, 0x800C8674);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[3] = (f64)tls_ldf32(cpu, cpu->gpr[3] + (u32)(s32)304);   /* lfs f3,304(r3) */
    cpu->ps1[3] = cpu->fpr[3];   /* lfs writes the paired-single half too */
label_800C8678:;
    ppc_fp_available_inline(cpu, 0x800C8678);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fcmp(cpu, 0u, cpu->fpr[0], cpu->fpr[3], true);   /* fcmpo cr0, f0, f3 */
label_800C867C:;
    if ((cpu->cr & 0x80000000u) == 0u) goto label_800C86AC;   /* 4, 0, 0x800C86AC */
label_800C8680:;
    ppc_fp_available_inline(cpu, 0x800C8680);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fdivs(cpu, 5u, 0u, 3u);   /* fdivs f5, f0, f3 */
label_800C8684:;
    ppc_fp_available_inline(cpu, 0x800C8684);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[3] = (f64)tls_ldf32(cpu, cpu->gpr[3] + (u32)(s32)320);   /* lfs f3,320(r3) */
    cpu->ps1[3] = cpu->fpr[3];   /* lfs writes the paired-single half too */
label_800C8688:;
    ppc_fp_available_inline(cpu, 0x800C8688);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[4] = (f64)tls_ldf32(cpu, cpu->gpr[3] + (u32)(s32)316);   /* lfs f4,316(r3) */
    cpu->ps1[4] = cpu->fpr[4];   /* lfs writes the paired-single half too */
label_800C868C:;
    ppc_fp_available_inline(cpu, 0x800C868C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[3] + (u32)(s32)324);   /* lfs f0,324(r3) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_800C8690:;
    ppc_fp_available_inline(cpu, 0x800C8690);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fsubs(cpu, 3u, 3u, 4u);   /* fsubs f3, f3, f4 */
label_800C8694:;
    ppc_fp_available_inline(cpu, 0x800C8694);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fmuls(cpu, 3u, 5u, 3u);   /* fmuls f3, f5, f3 */
label_800C8698:;
    ppc_fp_available_inline(cpu, 0x800C8698);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fadds(cpu, 3u, 4u, 3u);   /* fadds f3, f4, f3 */
label_800C869C:;
    ppc_fp_available_inline(cpu, 0x800C869C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[3] + (u32)(s32)324, (f32)cpu->fpr[3]);   /* stfs f3,324(r3) */
label_800C86A0:;
    ppc_fp_available_inline(cpu, 0x800C86A0);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fsubs(cpu, 0u, 3u, 0u);   /* fsubs f0, f3, f0 */
label_800C86A4:;
    ppc_fp_available_inline(cpu, 0x800C86A4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[3] + (u32)(s32)328, (f32)cpu->fpr[0]);   /* stfs f0,328(r3) */
label_800C86A8:;
    goto label_800C86B8;   /* b 0x800C86B8 */
label_800C86AC:;
    ppc_fp_available_inline(cpu, 0x800C86AC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[3] + (u32)(s32)320);   /* lfs f0,320(r3) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_800C86B0:;
    ppc_fp_available_inline(cpu, 0x800C86B0);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[3] + (u32)(s32)324, (f32)cpu->fpr[0]);   /* stfs f0,324(r3) */
label_800C86B4:;
    ppc_fp_available_inline(cpu, 0x800C86B4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[3] + (u32)(s32)300, (f32)cpu->fpr[3]);   /* stfs f3,300(r3) */
label_800C86B8:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[3] + (u32)(s32)4);   /* lwz r0,4(r3) */
label_800C86BC:;
    ppc_fp_available_inline(cpu, 0x800C86BC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[1] = (f64)tls_ldf32(cpu, cpu->gpr[3] + (u32)(s32)260);   /* lfs f1,260(r3) */
    cpu->ps1[1] = cpu->fpr[1];   /* lfs writes the paired-single half too */
label_800C86C0:;
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 0 */
label_800C86C4:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_800C86D0;   /* 12, 2, 0x800C86D0 */
label_800C86C8:;
    cpu->gpr[3] = cpu->gpr[0];   /* or r3, r0, r0 */
label_800C86CC:;
    cpu->lr = 0x800C86D0u;   /* continuation of the call at 800C86CC */
    return 0x8070AD40u;
label_800C86D0:;
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[30] + (u32)(s32)4);   /* lwz r3,4(r30) */
label_800C86D4:;
    cpu->fpr[1] = (f64)tls_ldf32(cpu, cpu->gpr[30] + (u32)(s32)292);   /* lfs f1,292(r30) */
    cpu->ps1[1] = cpu->fpr[1];   /* lfs writes the paired-single half too */
label_800C86D8:;
    { s32 val_a = (s32)(cpu->gpr[3]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r3, 0 */
label_800C86DC:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_800C86E4;   /* 12, 2, 0x800C86E4 */
label_800C86E0:;
    cpu->lr = 0x800C86E4u;   /* continuation of the call at 800C86E0 */
    return 0x8070AD50u;
label_800C86E4:;
    cpu->gpr[31] = mem_read32(cpu, cpu->gpr[30] + (u32)(s32)200);   /* lwz r31,200(r30) */
label_800C86E8:;
    cpu->gpr[0] = 0u;   /* li r0,0 */
label_800C86EC:;
    cpu->fpr[31] = (f64)tls_ldf32(cpu, cpu->gpr[30] + (u32)(s32)324);   /* lfs f31,324(r30) */
    cpu->ps1[31] = cpu->fpr[31];   /* lfs writes the paired-single half too */
label_800C86F0:;
    { u32 val_a = (u32)(cpu->gpr[31]); u32 val_b = (u32)(127u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplwi r31, 0x007F */
label_800C86F4:;
    if ((cpu->cr & 0x40000000u) != 0u) goto label_800C86FC;   /* 12, 1, 0x800C86FC */
label_800C86F8:;
    cpu->gpr[0] = 1u;   /* li r0,1 */
label_800C86FC:;
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 0 */
label_800C8700:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_800C872C;   /* 4, 2, 0x800C872C */
label_800C8704:;
    cpu->gpr[3] = 0x80780000u;   /* lis r3,-32648 */
label_800C8708:;
    cpu->gpr[5] = 0x80780000u;   /* lis r5,-32648 */
label_800C870C:;
    cpu->gpr[6] = cpu->gpr[31];   /* or r6, r31, r31 */
label_800C8710:;
    cpu->gpr[4] = 128u;   /* li r4,128 */
label_800C8714:;
    cpu->gpr[3] = cpu->gpr[3] + 4294940076u;   /* addi r3,r3,-27220 */
label_800C8718:;
    cpu->gpr[5] = cpu->gpr[5] + 4294940016u;   /* addi r5,r5,-27280 */
label_800C871C:;
    cpu->gpr[7] = 0u;   /* li r7,0 */
label_800C8720:;
    cpu->gpr[8] = 127u;   /* li r8,127 */
label_800C8724:;
    { u32 a = (cpu->cr >> (31u - 6u)) & 1u;
      u32 b = (cpu->cr >> (31u - 6u)) & 1u;
      u32 mask = 0x02000000u;
      u32 value = (a ^ b) & 1u;
      cpu->cr = (cpu->cr & ~mask) | (value ? mask : 0u); }   /* crxor 6, 6, 6 */
label_800C8728:;
    cpu->lr = 0x800C872Cu;   /* continuation of the call at 800C8728 */
    return 0x80724DF0u;
label_800C872C:;
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[30] + (u32)(s32)4);   /* lwz r3,4(r30) */
label_800C8730:;
    { s32 val_a = (s32)(cpu->gpr[3]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r3, 0 */
label_800C8734:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_800C8744;   /* 12, 2, 0x800C8744 */
label_800C8738:;
    cpu->fpr[1] = cpu->fpr[31];   /* fmr f1, f31 */
label_800C873C:;
    cpu->gpr[4] = cpu->gpr[31];   /* or r4, r31, r31 */
label_800C8740:;
    cpu->lr = 0x800C8744u;   /* continuation of the call at 800C8740 */
    return 0x8070AD60u;
label_800C8744:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[30] + (u32)(s32)212);   /* lwz r0,212(r30) */
label_800C8748:;
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 0 */
label_800C874C:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_800C8760;   /* 12, 2, 0x800C8760 */
label_800C8750:;
    ppc_psq_load_inline(cpu, 1u, cpu->gpr[30] + (u32)(s32)112, false, 0u, false, 0x800C8750u);   /* psq_l f1, 112(r30), 0, 0 */
label_800C8754:;
    cpu->fpr[2] = (f64)tls_ldf32(cpu, cpu->gpr[30] + (u32)(s32)120);   /* lfs f2,120(r30) */
    cpu->ps1[2] = cpu->fpr[2];   /* lfs writes the paired-single half too */
label_800C8758:;
    ppc_psq_store_inline(cpu, 1u, cpu->gpr[30] + (u32)(s32)216, false, 0u, false, 0x800C8758u);   /* psq_st f1, 216(r30), 0, 0 */
label_800C875C:;
    tls_stf32(cpu, cpu->gpr[30] + (u32)(s32)224, (f32)cpu->fpr[2]);   /* stfs f2,224(r30) */
label_800C8760:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)36);   /* lwz r0,36(r1) */
label_800C8764:;
    ppc_psq_load_inline(cpu, 31u, cpu->gpr[1] + (u32)(s32)24, false, 0u, false, 0x800C8764u);   /* psq_l f31, 24(r1), 0, 0 */
label_800C8768:;
    cpu->fpr[31] = tls_ldf64(cpu, cpu->gpr[1] + (u32)(s32)16);   /* lfd f31,16(r1) */
label_800C876C:;
    cpu->gpr[31] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)12);   /* lwz r31,12(r1) */
label_800C8770:;
    cpu->gpr[30] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)8);   /* lwz r30,8(r1) */
label_800C8774:;
    cpu->lr = cpu->gpr[0];   /* mtlr r0 */
label_800C8778:;
    cpu->gpr[1] = cpu->gpr[1] + 32u;   /* addi r1,r1,32 */
label_800C877C:;
    return cpu->lr;   /* blr */
}

u32 tls_native_fn_800C86D0(CPUState* cpu) {
label_800C86D0:;
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[30] + (u32)(s32)4);   /* lwz r3,4(r30) */
label_800C86D4:;
    cpu->fpr[1] = (f64)tls_ldf32(cpu, cpu->gpr[30] + (u32)(s32)292);   /* lfs f1,292(r30) */
    cpu->ps1[1] = cpu->fpr[1];   /* lfs writes the paired-single half too */
label_800C86D8:;
    { s32 val_a = (s32)(cpu->gpr[3]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r3, 0 */
label_800C86DC:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_800C86E4;   /* 12, 2, 0x800C86E4 */
label_800C86E0:;
    cpu->lr = 0x800C86E4u;   /* continuation of the call at 800C86E0 */
    return 0x8070AD50u;
label_800C86E4:;
    cpu->gpr[31] = mem_read32(cpu, cpu->gpr[30] + (u32)(s32)200);   /* lwz r31,200(r30) */
label_800C86E8:;
    cpu->gpr[0] = 0u;   /* li r0,0 */
label_800C86EC:;
    cpu->fpr[31] = (f64)tls_ldf32(cpu, cpu->gpr[30] + (u32)(s32)324);   /* lfs f31,324(r30) */
    cpu->ps1[31] = cpu->fpr[31];   /* lfs writes the paired-single half too */
label_800C86F0:;
    { u32 val_a = (u32)(cpu->gpr[31]); u32 val_b = (u32)(127u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplwi r31, 0x007F */
label_800C86F4:;
    if ((cpu->cr & 0x40000000u) != 0u) goto label_800C86FC;   /* 12, 1, 0x800C86FC */
label_800C86F8:;
    cpu->gpr[0] = 1u;   /* li r0,1 */
label_800C86FC:;
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 0 */
label_800C8700:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_800C872C;   /* 4, 2, 0x800C872C */
label_800C8704:;
    cpu->gpr[3] = 0x80780000u;   /* lis r3,-32648 */
label_800C8708:;
    cpu->gpr[5] = 0x80780000u;   /* lis r5,-32648 */
label_800C870C:;
    cpu->gpr[6] = cpu->gpr[31];   /* or r6, r31, r31 */
label_800C8710:;
    cpu->gpr[4] = 128u;   /* li r4,128 */
label_800C8714:;
    cpu->gpr[3] = cpu->gpr[3] + 4294940076u;   /* addi r3,r3,-27220 */
label_800C8718:;
    cpu->gpr[5] = cpu->gpr[5] + 4294940016u;   /* addi r5,r5,-27280 */
label_800C871C:;
    cpu->gpr[7] = 0u;   /* li r7,0 */
label_800C8720:;
    cpu->gpr[8] = 127u;   /* li r8,127 */
label_800C8724:;
    { u32 a = (cpu->cr >> (31u - 6u)) & 1u;
      u32 b = (cpu->cr >> (31u - 6u)) & 1u;
      u32 mask = 0x02000000u;
      u32 value = (a ^ b) & 1u;
      cpu->cr = (cpu->cr & ~mask) | (value ? mask : 0u); }   /* crxor 6, 6, 6 */
label_800C8728:;
    cpu->lr = 0x800C872Cu;   /* continuation of the call at 800C8728 */
    return 0x80724DF0u;
label_800C872C:;
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[30] + (u32)(s32)4);   /* lwz r3,4(r30) */
label_800C8730:;
    { s32 val_a = (s32)(cpu->gpr[3]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r3, 0 */
label_800C8734:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_800C8744;   /* 12, 2, 0x800C8744 */
label_800C8738:;
    cpu->fpr[1] = cpu->fpr[31];   /* fmr f1, f31 */
label_800C873C:;
    cpu->gpr[4] = cpu->gpr[31];   /* or r4, r31, r31 */
label_800C8740:;
    cpu->lr = 0x800C8744u;   /* continuation of the call at 800C8740 */
    return 0x8070AD60u;
label_800C8744:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[30] + (u32)(s32)212);   /* lwz r0,212(r30) */
label_800C8748:;
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 0 */
label_800C874C:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_800C8760;   /* 12, 2, 0x800C8760 */
label_800C8750:;
    ppc_psq_load_inline(cpu, 1u, cpu->gpr[30] + (u32)(s32)112, false, 0u, false, 0x800C8750u);   /* psq_l f1, 112(r30), 0, 0 */
label_800C8754:;
    cpu->fpr[2] = (f64)tls_ldf32(cpu, cpu->gpr[30] + (u32)(s32)120);   /* lfs f2,120(r30) */
    cpu->ps1[2] = cpu->fpr[2];   /* lfs writes the paired-single half too */
label_800C8758:;
    ppc_psq_store_inline(cpu, 1u, cpu->gpr[30] + (u32)(s32)216, false, 0u, false, 0x800C8758u);   /* psq_st f1, 216(r30), 0, 0 */
label_800C875C:;
    tls_stf32(cpu, cpu->gpr[30] + (u32)(s32)224, (f32)cpu->fpr[2]);   /* stfs f2,224(r30) */
label_800C8760:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)36);   /* lwz r0,36(r1) */
label_800C8764:;
    ppc_psq_load_inline(cpu, 31u, cpu->gpr[1] + (u32)(s32)24, false, 0u, false, 0x800C8764u);   /* psq_l f31, 24(r1), 0, 0 */
label_800C8768:;
    cpu->fpr[31] = tls_ldf64(cpu, cpu->gpr[1] + (u32)(s32)16);   /* lfd f31,16(r1) */
label_800C876C:;
    cpu->gpr[31] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)12);   /* lwz r31,12(r1) */
label_800C8770:;
    cpu->gpr[30] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)8);   /* lwz r30,8(r1) */
label_800C8774:;
    cpu->lr = cpu->gpr[0];   /* mtlr r0 */
label_800C8778:;
    cpu->gpr[1] = cpu->gpr[1] + 32u;   /* addi r1,r1,32 */
label_800C877C:;
    return cpu->lr;   /* blr */
}

u32 tls_native_fn_800C86E4(CPUState* cpu) {
label_800C86E4:;
    cpu->gpr[31] = mem_read32(cpu, cpu->gpr[30] + (u32)(s32)200);   /* lwz r31,200(r30) */
label_800C86E8:;
    cpu->gpr[0] = 0u;   /* li r0,0 */
label_800C86EC:;
    cpu->fpr[31] = (f64)tls_ldf32(cpu, cpu->gpr[30] + (u32)(s32)324);   /* lfs f31,324(r30) */
    cpu->ps1[31] = cpu->fpr[31];   /* lfs writes the paired-single half too */
label_800C86F0:;
    { u32 val_a = (u32)(cpu->gpr[31]); u32 val_b = (u32)(127u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplwi r31, 0x007F */
label_800C86F4:;
    if ((cpu->cr & 0x40000000u) != 0u) goto label_800C86FC;   /* 12, 1, 0x800C86FC */
label_800C86F8:;
    cpu->gpr[0] = 1u;   /* li r0,1 */
label_800C86FC:;
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 0 */
label_800C8700:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_800C872C;   /* 4, 2, 0x800C872C */
label_800C8704:;
    cpu->gpr[3] = 0x80780000u;   /* lis r3,-32648 */
label_800C8708:;
    cpu->gpr[5] = 0x80780000u;   /* lis r5,-32648 */
label_800C870C:;
    cpu->gpr[6] = cpu->gpr[31];   /* or r6, r31, r31 */
label_800C8710:;
    cpu->gpr[4] = 128u;   /* li r4,128 */
label_800C8714:;
    cpu->gpr[3] = cpu->gpr[3] + 4294940076u;   /* addi r3,r3,-27220 */
label_800C8718:;
    cpu->gpr[5] = cpu->gpr[5] + 4294940016u;   /* addi r5,r5,-27280 */
label_800C871C:;
    cpu->gpr[7] = 0u;   /* li r7,0 */
label_800C8720:;
    cpu->gpr[8] = 127u;   /* li r8,127 */
label_800C8724:;
    { u32 a = (cpu->cr >> (31u - 6u)) & 1u;
      u32 b = (cpu->cr >> (31u - 6u)) & 1u;
      u32 mask = 0x02000000u;
      u32 value = (a ^ b) & 1u;
      cpu->cr = (cpu->cr & ~mask) | (value ? mask : 0u); }   /* crxor 6, 6, 6 */
label_800C8728:;
    cpu->lr = 0x800C872Cu;   /* continuation of the call at 800C8728 */
    return 0x80724DF0u;
label_800C872C:;
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[30] + (u32)(s32)4);   /* lwz r3,4(r30) */
label_800C8730:;
    { s32 val_a = (s32)(cpu->gpr[3]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r3, 0 */
label_800C8734:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_800C8744;   /* 12, 2, 0x800C8744 */
label_800C8738:;
    cpu->fpr[1] = cpu->fpr[31];   /* fmr f1, f31 */
label_800C873C:;
    cpu->gpr[4] = cpu->gpr[31];   /* or r4, r31, r31 */
label_800C8740:;
    cpu->lr = 0x800C8744u;   /* continuation of the call at 800C8740 */
    return 0x8070AD60u;
label_800C8744:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[30] + (u32)(s32)212);   /* lwz r0,212(r30) */
label_800C8748:;
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 0 */
label_800C874C:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_800C8760;   /* 12, 2, 0x800C8760 */
label_800C8750:;
    ppc_psq_load_inline(cpu, 1u, cpu->gpr[30] + (u32)(s32)112, false, 0u, false, 0x800C8750u);   /* psq_l f1, 112(r30), 0, 0 */
label_800C8754:;
    cpu->fpr[2] = (f64)tls_ldf32(cpu, cpu->gpr[30] + (u32)(s32)120);   /* lfs f2,120(r30) */
    cpu->ps1[2] = cpu->fpr[2];   /* lfs writes the paired-single half too */
label_800C8758:;
    ppc_psq_store_inline(cpu, 1u, cpu->gpr[30] + (u32)(s32)216, false, 0u, false, 0x800C8758u);   /* psq_st f1, 216(r30), 0, 0 */
label_800C875C:;
    tls_stf32(cpu, cpu->gpr[30] + (u32)(s32)224, (f32)cpu->fpr[2]);   /* stfs f2,224(r30) */
label_800C8760:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)36);   /* lwz r0,36(r1) */
label_800C8764:;
    ppc_psq_load_inline(cpu, 31u, cpu->gpr[1] + (u32)(s32)24, false, 0u, false, 0x800C8764u);   /* psq_l f31, 24(r1), 0, 0 */
label_800C8768:;
    cpu->fpr[31] = tls_ldf64(cpu, cpu->gpr[1] + (u32)(s32)16);   /* lfd f31,16(r1) */
label_800C876C:;
    cpu->gpr[31] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)12);   /* lwz r31,12(r1) */
label_800C8770:;
    cpu->gpr[30] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)8);   /* lwz r30,8(r1) */
label_800C8774:;
    cpu->lr = cpu->gpr[0];   /* mtlr r0 */
label_800C8778:;
    cpu->gpr[1] = cpu->gpr[1] + 32u;   /* addi r1,r1,32 */
label_800C877C:;
    return cpu->lr;   /* blr */
}

u32 tls_native_fn_800C872C(CPUState* cpu) {
label_800C872C:;
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[30] + (u32)(s32)4);   /* lwz r3,4(r30) */
label_800C8730:;
    { s32 val_a = (s32)(cpu->gpr[3]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r3, 0 */
label_800C8734:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_800C8744;   /* 12, 2, 0x800C8744 */
label_800C8738:;
    cpu->fpr[1] = cpu->fpr[31];   /* fmr f1, f31 */
label_800C873C:;
    cpu->gpr[4] = cpu->gpr[31];   /* or r4, r31, r31 */
label_800C8740:;
    cpu->lr = 0x800C8744u;   /* continuation of the call at 800C8740 */
    return 0x8070AD60u;
label_800C8744:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[30] + (u32)(s32)212);   /* lwz r0,212(r30) */
label_800C8748:;
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 0 */
label_800C874C:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_800C8760;   /* 12, 2, 0x800C8760 */
label_800C8750:;
    ppc_psq_load_inline(cpu, 1u, cpu->gpr[30] + (u32)(s32)112, false, 0u, false, 0x800C8750u);   /* psq_l f1, 112(r30), 0, 0 */
label_800C8754:;
    cpu->fpr[2] = (f64)tls_ldf32(cpu, cpu->gpr[30] + (u32)(s32)120);   /* lfs f2,120(r30) */
    cpu->ps1[2] = cpu->fpr[2];   /* lfs writes the paired-single half too */
label_800C8758:;
    ppc_psq_store_inline(cpu, 1u, cpu->gpr[30] + (u32)(s32)216, false, 0u, false, 0x800C8758u);   /* psq_st f1, 216(r30), 0, 0 */
label_800C875C:;
    tls_stf32(cpu, cpu->gpr[30] + (u32)(s32)224, (f32)cpu->fpr[2]);   /* stfs f2,224(r30) */
label_800C8760:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)36);   /* lwz r0,36(r1) */
label_800C8764:;
    ppc_psq_load_inline(cpu, 31u, cpu->gpr[1] + (u32)(s32)24, false, 0u, false, 0x800C8764u);   /* psq_l f31, 24(r1), 0, 0 */
label_800C8768:;
    cpu->fpr[31] = tls_ldf64(cpu, cpu->gpr[1] + (u32)(s32)16);   /* lfd f31,16(r1) */
label_800C876C:;
    cpu->gpr[31] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)12);   /* lwz r31,12(r1) */
label_800C8770:;
    cpu->gpr[30] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)8);   /* lwz r30,8(r1) */
label_800C8774:;
    cpu->lr = cpu->gpr[0];   /* mtlr r0 */
label_800C8778:;
    cpu->gpr[1] = cpu->gpr[1] + 32u;   /* addi r1,r1,32 */
label_800C877C:;
    return cpu->lr;   /* blr */
}

u32 tls_native_fn_800C8744(CPUState* cpu) {
label_800C8744:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[30] + (u32)(s32)212);   /* lwz r0,212(r30) */
label_800C8748:;
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 0 */
label_800C874C:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_800C8760;   /* 12, 2, 0x800C8760 */
label_800C8750:;
    ppc_psq_load_inline(cpu, 1u, cpu->gpr[30] + (u32)(s32)112, false, 0u, false, 0x800C8750u);   /* psq_l f1, 112(r30), 0, 0 */
label_800C8754:;
    cpu->fpr[2] = (f64)tls_ldf32(cpu, cpu->gpr[30] + (u32)(s32)120);   /* lfs f2,120(r30) */
    cpu->ps1[2] = cpu->fpr[2];   /* lfs writes the paired-single half too */
label_800C8758:;
    ppc_psq_store_inline(cpu, 1u, cpu->gpr[30] + (u32)(s32)216, false, 0u, false, 0x800C8758u);   /* psq_st f1, 216(r30), 0, 0 */
label_800C875C:;
    tls_stf32(cpu, cpu->gpr[30] + (u32)(s32)224, (f32)cpu->fpr[2]);   /* stfs f2,224(r30) */
label_800C8760:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)36);   /* lwz r0,36(r1) */
label_800C8764:;
    ppc_psq_load_inline(cpu, 31u, cpu->gpr[1] + (u32)(s32)24, false, 0u, false, 0x800C8764u);   /* psq_l f31, 24(r1), 0, 0 */
label_800C8768:;
    cpu->fpr[31] = tls_ldf64(cpu, cpu->gpr[1] + (u32)(s32)16);   /* lfd f31,16(r1) */
label_800C876C:;
    cpu->gpr[31] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)12);   /* lwz r31,12(r1) */
label_800C8770:;
    cpu->gpr[30] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)8);   /* lwz r30,8(r1) */
label_800C8774:;
    cpu->lr = cpu->gpr[0];   /* mtlr r0 */
label_800C8778:;
    cpu->gpr[1] = cpu->gpr[1] + 32u;   /* addi r1,r1,32 */
label_800C877C:;
    return cpu->lr;   /* blr */
}
