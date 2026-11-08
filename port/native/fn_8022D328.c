/* Port of fn_8022D328 (0x8022D328, recomp/native/8022D328_fn_8022D328.c) - 1 of its pieces, EMITTED by tools/port_emit_pieces.py from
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
// PORT-ROW: 0x8022D328  tls_native_fn_8022D328  pc  none   # piece 0 (returns cpu->lr)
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

u32 tls_native_fn_8022D328(CPUState* cpu) {
    goto label_8022D328;   /* the region is a graph: enter at the row's pc */
label_8022D328:;
    cpu->gpr[6] = mem_read16(cpu, cpu->gpr[3] + (u32)(s32)24);   /* lhz r6,24(r3) */
label_8022D32C:;
    cpu->gpr[0] = cpu->gpr[6] & 0x00000004u;   /* rlwinm r0,r6,0,29,29 */
label_8022D330:;
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(4u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 4 */
label_8022D334:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_8022D348;   /* 12, 2, 0x8022D348 */
label_8022D338:;
    cpu->gpr[5] = cpu->gpr[6] & 0x00008000u;   /* rlwinm r5,r6,0,16,16 */
label_8022D33C:;
    cpu->gpr[0] = cpu->gpr[5] + 0x00000000u;   /* addis r0,r5,0 */
label_8022D340:;
    { u32 val_a = (u32)(cpu->gpr[0]); u32 val_b = (u32)(32768u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplwi r0, 0x8000 */
label_8022D344:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_8022D350;   /* 12, 2, 0x8022D350 */
label_8022D348:;
    cpu->gpr[3] = 0u;   /* li r3,0 */
label_8022D34C:;
    return cpu->lr;   /* blr */
label_8022D350:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[3] + (u32)(s32)56);   /* lwz r0,56(r3) */
label_8022D354:;
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(cpu->gpr[4]); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpw r0, r4 */
label_8022D358:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_8022D364;   /* 12, 2, 0x8022D364 */
label_8022D35C:;
    cpu->gpr[3] = 0u;   /* li r3,0 */
label_8022D360:;
    return cpu->lr;   /* blr */
label_8022D364:;
    cpu->gpr[4] = mem_read32(cpu, cpu->gpr[13] + (u32)(s32)-26380);   /* lwz r4,-26380(r13) */
label_8022D368:;
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[3] + (u32)(s32)192);   /* lwz r3,192(r3) */
label_8022D36C:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[4] + (u32)(s32)760);   /* lwz r0,760(r4) */
label_8022D370:;
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[3] + (u32)(s32)76);   /* lwz r3,76(r3) */
label_8022D374:;
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(4u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 4 */
label_8022D378:;
    cpu->gpr[4] = cpu->gpr[3] & 0x30000000u;   /* rlwinm r4,r3,0,2,3 */
label_8022D37C:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_8022D39C;   /* 12, 2, 0x8022D39C */
label_8022D380:;
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(6u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 6 */
label_8022D384:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_8022D3D4;   /* 12, 2, 0x8022D3D4 */
label_8022D388:;
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(18u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 18 */
label_8022D38C:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_8022D3FC;   /* 12, 2, 0x8022D3FC */
label_8022D390:;
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(19u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 19 */
label_8022D394:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_8022D424;   /* 12, 2, 0x8022D424 */
label_8022D398:;
    goto label_8022D44C;   /* b 0x8022D44C */
label_8022D39C:;
    cpu->gpr[0] = cpu->gpr[6] & 0x00000008u;   /* rlwinm r0,r6,0,28,28 */
label_8022D3A0:;
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(8u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 8 */
label_8022D3A4:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_8022D3B0;   /* 12, 2, 0x8022D3B0 */
label_8022D3A8:;
    cpu->gpr[3] = 0u;   /* li r3,0 */
label_8022D3AC:;
    return cpu->lr;   /* blr */
label_8022D3B0:;
    cpu->gpr[3] = cpu->gpr[3] & 0xC0000000u;   /* rlwinm r3,r3,0,0,1 */
label_8022D3B4:;
    cpu->gpr[0] = cpu->gpr[3] + 0xC0000000u;   /* addis r0,r3,-16384 */
label_8022D3B8:;
    { u32 val_a = (u32)(cpu->gpr[0]); u32 val_b = (u32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplwi r0, 0x0000 */
label_8022D3BC:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_8022D3CC;   /* 12, 2, 0x8022D3CC */
label_8022D3C0:;
    cpu->gpr[0] = cpu->gpr[3] + 0x80000000u;   /* addis r0,r3,-32768 */
label_8022D3C4:;
    { u32 val_a = (u32)(cpu->gpr[0]); u32 val_b = (u32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplwi r0, 0x0000 */
label_8022D3C8:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_8022D470;   /* 4, 2, 0x8022D470 */
label_8022D3CC:;
    cpu->gpr[3] = 0u;   /* li r3,0 */
label_8022D3D0:;
    return cpu->lr;   /* blr */
label_8022D3D4:;
    cpu->gpr[0] = cpu->gpr[6] & 0x00000010u;   /* rlwinm r0,r6,0,27,27 */
label_8022D3D8:;
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(16u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 16 */
label_8022D3DC:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_8022D3E8;   /* 4, 2, 0x8022D3E8 */
label_8022D3E0:;
    cpu->gpr[3] = 0u;   /* li r3,0 */
label_8022D3E4:;
    return cpu->lr;   /* blr */
label_8022D3E8:;
    cpu->gpr[0] = cpu->gpr[4] + 0xF0000000u;   /* addis r0,r4,-4096 */
label_8022D3EC:;
    { u32 val_a = (u32)(cpu->gpr[0]); u32 val_b = (u32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplwi r0, 0x0000 */
label_8022D3F0:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_8022D470;   /* 12, 2, 0x8022D470 */
label_8022D3F4:;
    cpu->gpr[3] = 0u;   /* li r3,0 */
label_8022D3F8:;
    return cpu->lr;   /* blr */
label_8022D3FC:;
    cpu->gpr[0] = cpu->gpr[6] & 0x00000010u;   /* rlwinm r0,r6,0,27,27 */
label_8022D400:;
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(16u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 16 */
label_8022D404:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_8022D410;   /* 4, 2, 0x8022D410 */
label_8022D408:;
    cpu->gpr[3] = 0u;   /* li r3,0 */
label_8022D40C:;
    return cpu->lr;   /* blr */
label_8022D410:;
    cpu->gpr[0] = cpu->gpr[4] + 0xE0000000u;   /* addis r0,r4,-8192 */
label_8022D414:;
    { u32 val_a = (u32)(cpu->gpr[0]); u32 val_b = (u32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplwi r0, 0x0000 */
label_8022D418:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_8022D470;   /* 12, 2, 0x8022D470 */
label_8022D41C:;
    cpu->gpr[3] = 0u;   /* li r3,0 */
label_8022D420:;
    return cpu->lr;   /* blr */
label_8022D424:;
    cpu->gpr[0] = cpu->gpr[6] & 0x00000010u;   /* rlwinm r0,r6,0,27,27 */
label_8022D428:;
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(16u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 16 */
label_8022D42C:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_8022D438;   /* 4, 2, 0x8022D438 */
label_8022D430:;
    cpu->gpr[3] = 0u;   /* li r3,0 */
label_8022D434:;
    return cpu->lr;   /* blr */
label_8022D438:;
    cpu->gpr[0] = cpu->gpr[4] + 0xD0000000u;   /* addis r0,r4,-12288 */
label_8022D43C:;
    { u32 val_a = (u32)(cpu->gpr[0]); u32 val_b = (u32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplwi r0, 0x0000 */
label_8022D440:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_8022D470;   /* 12, 2, 0x8022D470 */
label_8022D444:;
    cpu->gpr[3] = 0u;   /* li r3,0 */
label_8022D448:;
    return cpu->lr;   /* blr */
label_8022D44C:;
    cpu->gpr[0] = cpu->gpr[6] & 0x00000010u;   /* rlwinm r0,r6,0,27,27 */
label_8022D450:;
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(16u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 16 */
label_8022D454:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_8022D460;   /* 4, 2, 0x8022D460 */
label_8022D458:;
    cpu->gpr[3] = 0u;   /* li r3,0 */
label_8022D45C:;
    return cpu->lr;   /* blr */
label_8022D460:;
    { s32 val_a = (s32)(cpu->gpr[4]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r4, 0 */
label_8022D464:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_8022D470;   /* 12, 2, 0x8022D470 */
label_8022D468:;
    cpu->gpr[3] = 0u;   /* li r3,0 */
label_8022D46C:;
    return cpu->lr;   /* blr */
label_8022D470:;
    cpu->gpr[3] = 1u;   /* li r3,1 */
label_8022D474:;
    return cpu->lr;   /* blr */
}
