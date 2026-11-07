/* Port of fn_800ABD94 (0x800ABD94, game_pane.c) - 75 of its pieces, EMITTED by tools/port_emit_pieces.py from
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
// PORT-ROW: 0x800ABD94  tls_native_fn_800ABD94  pc  none  0x80695E90	0x800ABDA8   # piece 0
// PORT-ROW: 0x800ABDA8  tls_native_fn_800ABDA8  pc  none  yield:0x800A96AC   # piece 1 (returns cpu->lr)
// PORT-ROW: 0x800ABDCC  tls_native_fn_800ABDCC  pc  none  0x80695420	0x800ABDE4   # piece 2
// PORT-ROW: 0x800ABDE4  tls_native_fn_800ABDE4  pc  none  yield:0x800A96AC   # piece 3 (returns cpu->lr)
// PORT-ROW: 0x800ABE0C  tls_native_fn_800ABE0C  pc  none  yield:0x800A96AC   # piece 4 (returns cpu->lr)
// PORT-ROW: 0x800ABE70  tls_native_fn_800ABE70  pc  none  0x80616250	0x800ABE98   # piece 5
// PORT-ROW: 0x800ABE98  tls_native_fn_800ABE98  pc  none  yield:0x800A96AC   # piece 6 (returns cpu->lr)
// PORT-ROW: 0x800ABEEC  tls_native_fn_800ABEEC  pc  none  0x80616250	0x800ABF14   # piece 7
// PORT-ROW: 0x800ABF14  tls_native_fn_800ABF14  pc  none  yield:0x800A96AC   # piece 8 (returns cpu->lr)
// PORT-ROW: 0x800ABF58  tls_native_fn_800ABF58  pc  none  0x80614CC0	0x800ABF74   # piece 9
// PORT-ROW: 0x800ABF74  tls_native_fn_800ABF74  pc  none  0x80614D30	0x800ABF88   # piece 10
// PORT-ROW: 0x800ABF88  tls_native_fn_800ABF88  pc  none  0x80615560	0x800ABF94   # piece 11
// PORT-ROW: 0x800ABF94  tls_native_fn_800ABF94  pc  none  0x80614CC0	0x800ABFA8   # piece 12
// PORT-ROW: 0x800ABFA8  tls_native_fn_800ABFA8  pc  none  0x80614D30	0x800ABFBC   # piece 13
// PORT-ROW: 0x800ABFBC  tls_native_fn_800ABFBC  pc  none  0x80615560	0x800ABFC8   # piece 14
// PORT-ROW: 0x800ABFC8  tls_native_fn_800ABFC8  pc  none  0x80614190	0x800ABFCC   # piece 15
// PORT-ROW: 0x800ABFCC  tls_native_fn_800ABFCC  pc  none  0x80613BB0	0x800ABFD4   # piece 16
// PORT-ROW: 0x800ABFD4  tls_native_fn_800ABFD4  pc  none  0x80615D20	0x800ABFDC   # piece 17
// PORT-ROW: 0x800ABFDC  tls_native_fn_800ABFDC  pc  none  0x806179E0	0x800ABFE4   # piece 18
// PORT-ROW: 0x800ABFE4  tls_native_fn_800ABFE4  pc  none  0x80617D50	0x800ABFF8   # piece 19
// PORT-ROW: 0x800ABFF8  tls_native_fn_800ABFF8  pc  none  0x800763FC	0x800AC008   # piece 20
// PORT-ROW: 0x800AC008  tls_native_fn_800AC008  pc  none  0x80613960	0x800AC024   # piece 21
// PORT-ROW: 0x800AC024  tls_native_fn_800AC024  pc  none  0x80617340	0x800AC030   # piece 22
// PORT-ROW: 0x800AC030  tls_native_fn_800AC030  pc  none  0x80617880	0x800AC044   # piece 23
// PORT-ROW: 0x800AC044  tls_native_fn_800AC044  pc  none  0x80075F58	0x800AC05C   # piece 24
// PORT-ROW: 0x800AC05C  tls_native_fn_800AC05C  pc  none  0x800BFB70	0x800AC064   # piece 25
// PORT-ROW: 0x800AC064  tls_native_fn_800AC064  pc  none  0x80614CC0	0x800AC078   # piece 26
// PORT-ROW: 0x800AC078  tls_native_fn_800AC078  pc  none  0x80614D30	0x800AC08C   # piece 27
// PORT-ROW: 0x800AC08C  tls_native_fn_800AC08C  pc  none  0x80615560	0x800AC098   # piece 28
// PORT-ROW: 0x800AC098  tls_native_fn_800AC098  pc  none  0x80614190	0x800AC09C   # piece 29
// PORT-ROW: 0x800AC09C  tls_native_fn_800AC09C  pc  none  yield:0x800AB774   # piece 30 (returns cpu->lr)
// PORT-ROW: 0x800AC0D8  tls_native_fn_800AC0D8  pc  none  0x80613BB0	0x800AC0E0   # piece 31
// PORT-ROW: 0x800AC0E0  tls_native_fn_800AC0E0  pc  none  0x80615D20	0x800AC0E8   # piece 32
// PORT-ROW: 0x800AC0E8  tls_native_fn_800AC0E8  pc  none  0x806179E0	0x800AC0F0   # piece 33
// PORT-ROW: 0x800AC0F0  tls_native_fn_800AC0F0  pc  none  0x800763FC	0x800AC100   # piece 34
// PORT-ROW: 0x800AC100  tls_native_fn_800AC100  pc  none  0x80613960	0x800AC11C   # piece 35
// PORT-ROW: 0x800AC11C  tls_native_fn_800AC11C  pc  none  0x80617340	0x800AC128   # piece 36
// PORT-ROW: 0x800AC128  tls_native_fn_800AC128  pc  none  0x80617880	0x800AC13C   # piece 37
// PORT-ROW: 0x800AC13C  tls_native_fn_800AC13C  pc  none  0x80615D50	0x800AC15C   # piece 38
// PORT-ROW: 0x800AC15C  tls_native_fn_800AC15C  pc  none  0x80617220	0x800AC164   # piece 39
// PORT-ROW: 0x800AC164  tls_native_fn_800AC164  pc  none  0x80075F58	0x800AC17C   # piece 40
// PORT-ROW: 0x800AC17C  tls_native_fn_800AC17C  pc  none  0x800BFB70	0x800AC184   # piece 41
// PORT-ROW: 0x800AC184  tls_native_fn_800AC184  pc  none  0x80613BB0	0x800AC18C   # piece 42
// PORT-ROW: 0x800AC18C  tls_native_fn_800AC18C  pc  none  0x80615D20	0x800AC194   # piece 43
// PORT-ROW: 0x800AC194  tls_native_fn_800AC194  pc  none  0x806179E0	0x800AC19C   # piece 44
// PORT-ROW: 0x800AC19C  tls_native_fn_800AC19C  pc  none  0x80617200	0x800AC1A4   # piece 45
// PORT-ROW: 0x800AC1A4  tls_native_fn_800AC1A4  pc  none   # piece 46 (runs off the chunk boundary at 0x800AC1C0)
// PORT-ROW: 0x800AC1C0  tls_native_fn_800AC1C0  pc  none  0x80615D50	0x800AC1C4   # piece 47
// PORT-ROW: 0x800AC1C4  tls_native_fn_800AC1C4  pc  none  0x80615D50	0x800AC1E4   # piece 48
// PORT-ROW: 0x800AC1E4  tls_native_fn_800AC1E4  pc  none  0x800763FC	0x800AC1F8   # piece 49
// PORT-ROW: 0x800AC1F8  tls_native_fn_800AC1F8  pc  none  0x800763FC	0x800AC208   # piece 50
// PORT-ROW: 0x800AC208  tls_native_fn_800AC208  pc  none  0x80613960	0x800AC224   # piece 51
// PORT-ROW: 0x800AC224  tls_native_fn_800AC224  pc  none  0x80613960	0x800AC240   # piece 52
// PORT-ROW: 0x800AC240  tls_native_fn_800AC240  pc  none  0x80618420	0x800AC2AC   # piece 53
// PORT-ROW: 0x800AC2AC  tls_native_fn_800AC2AC  pc  none   # piece 54 (returns cpu->lr)
// PORT-ROW: 0x800AC3EC  tls_native_fn_800AC3EC  pc  none  0x80617650	0x800AC3F8   # piece 55
// PORT-ROW: 0x800AC3F8  tls_native_fn_800AC3F8  pc  none  0x806173E0	0x800AC410   # piece 56
// PORT-ROW: 0x800AC410  tls_native_fn_800AC410  pc  none  0x80617460	0x800AC42C   # piece 57
// PORT-ROW: 0x800AC42C  tls_native_fn_800AC42C  pc  none  0x80617880	0x800AC440   # piece 58
// PORT-ROW: 0x800AC440  tls_native_fn_800AC440  pc  none  0x80617220	0x800AC448   # piece 59
// PORT-ROW: 0x800AC448  tls_native_fn_800AC448  pc  none  0x806173E0	0x800AC460   # piece 60
// PORT-ROW: 0x800AC460  tls_native_fn_800AC460  pc  none  0x80617460	0x800AC47C   # piece 61
// PORT-ROW: 0x800AC47C  tls_native_fn_800AC47C  pc  none  0x806176A0	0x800AC488   # piece 62
// PORT-ROW: 0x800AC488  tls_native_fn_800AC488  pc  none  0x80617420	0x800AC4A0   # piece 63
// PORT-ROW: 0x800AC4A0  tls_native_fn_800AC4A0  pc  none  0x806174C0	0x800AC4BC   # piece 64
// PORT-ROW: 0x800AC4BC  tls_native_fn_800AC4BC  pc  none  0x80617880	0x800AC4D0   # piece 65
// PORT-ROW: 0x800AC4D0  tls_native_fn_800AC4D0  pc  none  0x80617220	0x800AC4D8   # piece 66
// PORT-ROW: 0x800AC4D8  tls_native_fn_800AC4D8  pc  none  0x80617D50	0x800AC4EC   # piece 67
// PORT-ROW: 0x800AC4EC  tls_native_fn_800AC4EC  pc  none  0x80075DEC	0x800AC4F4   # piece 68
// PORT-ROW: 0x800AC4F4  tls_native_fn_800AC4F4  pc  none  0x800BFB70	0x800AC4FC   # piece 69
// PORT-ROW: 0x800AC4FC  tls_native_fn_800AC4FC  pc  none  0x80617D50	0x800AC510   # piece 70
// PORT-ROW: 0x800AC510  tls_native_fn_800AC510  pc  none   # piece 71 (returns cpu->lr)
// PORT-ROW: 0x800AC574  tls_native_fn_800AC574  pc  none  0x8005DFC8	0x800AC5DC   # piece 72
// PORT-ROW: 0x800AC5DC  tls_native_fn_800AC5DC  pc  none  0x80695EDC	0x800AC5E4   # piece 73
// PORT-ROW: 0x800AC5E4  tls_native_fn_800AC5E4  pc  none  ret:244   # piece 74 (returns the caller's lr from r1+244 - 4 columns?)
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

u32 tls_native_fn_800ABD94(CPUState* cpu) {
    { u32 ea = cpu->gpr[1] + (u32)(s32)-240; mem_write32(cpu, ea, cpu->gpr[1]); cpu->gpr[1] = ea; }   /* stwu r1, -240(r1) */
    cpu->gpr[0] = cpu->lr;   /* mflr r0 */
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)244, cpu->gpr[0]);   /* stw r0,244(r1) */
    cpu->gpr[11] = cpu->gpr[1] + 240u;   /* addi r11,r1,240 */
    cpu->lr = 0x800ABDA8u;
    return 0x80695E90u;
}

u32 tls_native_fn_800ABDA8(CPUState* cpu) {
    goto label_800ABDA8;   /* the region is a graph: enter at the row's pc */
label_800A96AC:;
    cpu->downcount -= 13u;   /* the chunk pays this on entry */
    { u32 ea = cpu->gpr[1] + (u32)(s32)-16; mem_write32(cpu, ea, cpu->gpr[1]); cpu->gpr[1] = ea; }   /* stwu r1, -16(r1) */
label_800A96B0:;
    cpu->gpr[0] = cpu->lr;   /* mflr r0 */
label_800A96B4:;
    cpu->gpr[7] = 0u;   /* li r7,0 */
label_800A96B8:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)20, cpu->gpr[0]);   /* stw r0,20(r1) */
label_800A96BC:;
    cpu->gpr[0] = cpu->gpr[5];   /* or r0, r5, r5 */
label_800A96C0:;
    cpu->gpr[5] = cpu->gpr[6];   /* or r5, r6, r6 */
label_800A96C4:;
    cpu->gpr[6] = 0u;   /* li r6,0 */
label_800A96C8:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)12, cpu->gpr[31]);   /* stw r31,12(r1) */
label_800A96CC:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)8, cpu->gpr[30]);   /* stw r30,8(r1) */
label_800A96D0:;
    cpu->gpr[30] = cpu->gpr[3];   /* or r30, r3, r3 */
label_800A96D4:;
    cpu->gpr[3] = cpu->gpr[4] & 0x0000FFFFu;   /* rlwinm r3,r4,0,16,31 */
label_800A96D8:;
    cpu->gpr[4] = cpu->gpr[0] & 0x0000FFFFu;   /* rlwinm r4,r0,0,16,31 */
label_800A96DC:;
    cpu->lr = 0x800A96E0u;   /* continuation of the call at 800A96DC */
    return 0x80615E00u;
label_800ABDA8:;
    cpu->downcount -= 6u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read8(cpu, cpu->gpr[13] + (u32)(s32)-26412);   /* lbz r0,-26412(r13) */
label_800ABDAC:;
    cpu->gpr[3] = 0x43300000u;   /* lis r3,17200 */
label_800ABDB0:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)144, cpu->gpr[3]);   /* stw r3,144(r1) */
label_800ABDB4:;
    cpu->gpr[0] = (u32)(s32)(s8)cpu->gpr[0];   /* extsb. */
    { u32 cr_bits = 0; s32 cr_value = (s32)(cpu->gpr[0]);
      if (cr_value < 0)  cr_bits |= 0x8u;
      if (cr_value > 0)  cr_bits |= 0x4u;
      if (cr_value == 0) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }
label_800ABDB8:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)152, cpu->gpr[3]);   /* stw r3,152(r1) */
label_800ABDBC:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_800ABDEC;   /* 4, 2, 0x800ABDEC */
label_800ABDC0:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[29] = 0x807C0000u;   /* lis r29,-32644 */
label_800ABDC4:;
    cpu->gpr[3] = cpu->gpr[29] + 29712u;   /* addi r3,r29,29712 */
label_800ABDC8:;
    cpu->lr = 0x800ABDCCu;   /* continuation of the call at 800ABDC8 */
    return 0x800D5738u;
label_800ABDEC:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[13] + (u32)(s32)-26416);   /* lwz r0,-26416(r13) */
label_800ABDF0:;
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 0 */
label_800ABDF4:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_800ABE14;   /* 4, 2, 0x800ABE14 */
label_800ABDF8:;
    cpu->downcount -= 5u;   /* the chunk pays this on entry */
    cpu->gpr[3] = 0x807C0000u;   /* lis r3,-32644 */
label_800ABDFC:;
    cpu->gpr[4] = 0x80730000u;   /* lis r4,-32653 */
label_800ABE00:;
    cpu->gpr[3] = cpu->gpr[3] + 29712u;   /* addi r3,r3,29712 */
label_800ABE04:;
    cpu->gpr[4] = cpu->gpr[4] + 11220u;   /* addi r4,r4,11220 */
label_800ABE08:;
    cpu->lr = 0x800ABE0Cu;   /* continuation of the call at 800ABE08 */
    return 0x800D594Cu;
label_800ABE14:;
    cpu->downcount -= 12u;   /* the chunk pays this on entry */
    cpu->gpr[4] = mem_read32(cpu, cpu->gpr[13] + (u32)(s32)-26592);   /* lwz r4,-26592(r13) */
label_800ABE18:;
    cpu->gpr[6] = 6u;   /* li r6,6 */
label_800ABE1C:;
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[13] + (u32)(s32)-26420);   /* lwz r3,-26420(r13) */
label_800ABE20:;
    cpu->gpr[31] = mem_read32(cpu, cpu->gpr[4] + (u32)(s32)60);   /* lwz r31,60(r4) */
label_800ABE24:;
    cpu->gpr[30] = mem_read32(cpu, cpu->gpr[4] + (u32)(s32)64);   /* lwz r30,64(r4) */
label_800ABE28:;
    { u32 value = cpu->gpr[31];
      cpu->gpr[0] = (u32)((s32)value >> 3u);
      cpu->xer = (cpu->xer & ~0x20000000u) |
             (((value & 0x80000000u) && ((value << (32u - 3)) != 0)) ? 0x20000000u : 0u); }   /* srawi r0, r31, 3 */
label_800ABE2C:;
    { u32 a = cpu->gpr[0];
      u64 wide = (u64)a + ((cpu->xer >> 29) & 1u);
      u32 res = (u32)wide;
      cpu->gpr[23] = res;
      cpu->xer = (cpu->xer & ~0x20000000u) | (((u32)(wide >> 32) & 1u) << 29); }   /* addze r23, r0 */
label_800ABE30:;
    { u32 value = cpu->gpr[30];
      cpu->gpr[0] = (u32)((s32)value >> 3u);
      cpu->xer = (cpu->xer & ~0x20000000u) |
             (((value & 0x80000000u) && ((value << (32u - 3)) != 0)) ? 0x20000000u : 0u); }   /* srawi r0, r30, 3 */
label_800ABE34:;
    { u32 a = cpu->gpr[0];
      u64 wide = (u64)a + ((cpu->xer >> 29) & 1u);
      u32 res = (u32)wide;
      cpu->gpr[22] = res;
      cpu->xer = (cpu->xer & ~0x20000000u) | (((u32)(wide >> 32) & 1u) << 29); }   /* addze r22, r0 */
label_800ABE38:;
    cpu->gpr[4] = cpu->gpr[23];   /* or r4, r23, r23 */
label_800ABE3C:;
    cpu->gpr[5] = cpu->gpr[22];   /* or r5, r22, r22 */
label_800ABE40:;
    cpu->lr = 0x800ABE44u;   /* the chunk's bl: the callee is BEHIND the site */
    if (cpu->downcount <= tls_oracle_chain_threshold())
        return 0x800A96ACu;   /* the chunk suspends AT the call (the callee is BEHIND the site) */
    goto label_800A96AC;   /* INLINED: the callee cannot return, so its code is in this region */
}

u32 tls_native_fn_800ABDCC(CPUState* cpu) {
    cpu->gpr[4] = 0x800D0000u;   /* lis r4,-32755 */
    cpu->gpr[5] = 0x807C0000u;   /* lis r5,-32644 */
    cpu->gpr[3] = cpu->gpr[29] + 29712u;   /* addi r3,r29,29712 */
    cpu->gpr[4] = cpu->gpr[4] + 22536u;   /* addi r4,r4,22536 */
    cpu->gpr[5] = cpu->gpr[5] + 29696u;   /* addi r5,r5,29696 */
    cpu->lr = 0x800ABDE4u;
    return 0x80695420u;
}

u32 tls_native_fn_800ABDE4(CPUState* cpu) {
    goto label_800ABDE4;   /* the region is a graph: enter at the row's pc */
label_800A96AC:;
    cpu->downcount -= 13u;   /* the chunk pays this on entry */
    { u32 ea = cpu->gpr[1] + (u32)(s32)-16; mem_write32(cpu, ea, cpu->gpr[1]); cpu->gpr[1] = ea; }   /* stwu r1, -16(r1) */
label_800A96B0:;
    cpu->gpr[0] = cpu->lr;   /* mflr r0 */
label_800A96B4:;
    cpu->gpr[7] = 0u;   /* li r7,0 */
label_800A96B8:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)20, cpu->gpr[0]);   /* stw r0,20(r1) */
label_800A96BC:;
    cpu->gpr[0] = cpu->gpr[5];   /* or r0, r5, r5 */
label_800A96C0:;
    cpu->gpr[5] = cpu->gpr[6];   /* or r5, r6, r6 */
label_800A96C4:;
    cpu->gpr[6] = 0u;   /* li r6,0 */
label_800A96C8:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)12, cpu->gpr[31]);   /* stw r31,12(r1) */
label_800A96CC:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)8, cpu->gpr[30]);   /* stw r30,8(r1) */
label_800A96D0:;
    cpu->gpr[30] = cpu->gpr[3];   /* or r30, r3, r3 */
label_800A96D4:;
    cpu->gpr[3] = cpu->gpr[4] & 0x0000FFFFu;   /* rlwinm r3,r4,0,16,31 */
label_800A96D8:;
    cpu->gpr[4] = cpu->gpr[0] & 0x0000FFFFu;   /* rlwinm r4,r0,0,16,31 */
label_800A96DC:;
    cpu->lr = 0x800A96E0u;   /* continuation of the call at 800A96DC */
    return 0x80615E00u;
label_800ABDE4:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    cpu->gpr[0] = 1u;   /* li r0,1 */
label_800ABDE8:;
    mem_write8(cpu, cpu->gpr[13] + (u32)(s32)-26412, (u8)cpu->gpr[0]);   /* stb r0,-26412(r13) */
label_800ABDEC:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[13] + (u32)(s32)-26416);   /* lwz r0,-26416(r13) */
label_800ABDF0:;
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 0 */
label_800ABDF4:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_800ABE14;   /* 4, 2, 0x800ABE14 */
label_800ABDF8:;
    cpu->downcount -= 5u;   /* the chunk pays this on entry */
    cpu->gpr[3] = 0x807C0000u;   /* lis r3,-32644 */
label_800ABDFC:;
    cpu->gpr[4] = 0x80730000u;   /* lis r4,-32653 */
label_800ABE00:;
    cpu->gpr[3] = cpu->gpr[3] + 29712u;   /* addi r3,r3,29712 */
label_800ABE04:;
    cpu->gpr[4] = cpu->gpr[4] + 11220u;   /* addi r4,r4,11220 */
label_800ABE08:;
    cpu->lr = 0x800ABE0Cu;   /* continuation of the call at 800ABE08 */
    return 0x800D594Cu;
label_800ABE14:;
    cpu->downcount -= 12u;   /* the chunk pays this on entry */
    cpu->gpr[4] = mem_read32(cpu, cpu->gpr[13] + (u32)(s32)-26592);   /* lwz r4,-26592(r13) */
label_800ABE18:;
    cpu->gpr[6] = 6u;   /* li r6,6 */
label_800ABE1C:;
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[13] + (u32)(s32)-26420);   /* lwz r3,-26420(r13) */
label_800ABE20:;
    cpu->gpr[31] = mem_read32(cpu, cpu->gpr[4] + (u32)(s32)60);   /* lwz r31,60(r4) */
label_800ABE24:;
    cpu->gpr[30] = mem_read32(cpu, cpu->gpr[4] + (u32)(s32)64);   /* lwz r30,64(r4) */
label_800ABE28:;
    { u32 value = cpu->gpr[31];
      cpu->gpr[0] = (u32)((s32)value >> 3u);
      cpu->xer = (cpu->xer & ~0x20000000u) |
             (((value & 0x80000000u) && ((value << (32u - 3)) != 0)) ? 0x20000000u : 0u); }   /* srawi r0, r31, 3 */
label_800ABE2C:;
    { u32 a = cpu->gpr[0];
      u64 wide = (u64)a + ((cpu->xer >> 29) & 1u);
      u32 res = (u32)wide;
      cpu->gpr[23] = res;
      cpu->xer = (cpu->xer & ~0x20000000u) | (((u32)(wide >> 32) & 1u) << 29); }   /* addze r23, r0 */
label_800ABE30:;
    { u32 value = cpu->gpr[30];
      cpu->gpr[0] = (u32)((s32)value >> 3u);
      cpu->xer = (cpu->xer & ~0x20000000u) |
             (((value & 0x80000000u) && ((value << (32u - 3)) != 0)) ? 0x20000000u : 0u); }   /* srawi r0, r30, 3 */
label_800ABE34:;
    { u32 a = cpu->gpr[0];
      u64 wide = (u64)a + ((cpu->xer >> 29) & 1u);
      u32 res = (u32)wide;
      cpu->gpr[22] = res;
      cpu->xer = (cpu->xer & ~0x20000000u) | (((u32)(wide >> 32) & 1u) << 29); }   /* addze r22, r0 */
label_800ABE38:;
    cpu->gpr[4] = cpu->gpr[23];   /* or r4, r23, r23 */
label_800ABE3C:;
    cpu->gpr[5] = cpu->gpr[22];   /* or r5, r22, r22 */
label_800ABE40:;
    cpu->lr = 0x800ABE44u;   /* the chunk's bl: the callee is BEHIND the site */
    if (cpu->downcount <= tls_oracle_chain_threshold())
        return 0x800A96ACu;   /* the chunk suspends AT the call (the callee is BEHIND the site) */
    goto label_800A96AC;   /* INLINED: the callee cannot return, so its code is in this region */
}

u32 tls_native_fn_800ABE0C(CPUState* cpu) {
    goto label_800ABE0C;   /* the region is a graph: enter at the row's pc */
label_800A96AC:;
    cpu->downcount -= 13u;   /* the chunk pays this on entry */
    { u32 ea = cpu->gpr[1] + (u32)(s32)-16; mem_write32(cpu, ea, cpu->gpr[1]); cpu->gpr[1] = ea; }   /* stwu r1, -16(r1) */
label_800A96B0:;
    cpu->gpr[0] = cpu->lr;   /* mflr r0 */
label_800A96B4:;
    cpu->gpr[7] = 0u;   /* li r7,0 */
label_800A96B8:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)20, cpu->gpr[0]);   /* stw r0,20(r1) */
label_800A96BC:;
    cpu->gpr[0] = cpu->gpr[5];   /* or r0, r5, r5 */
label_800A96C0:;
    cpu->gpr[5] = cpu->gpr[6];   /* or r5, r6, r6 */
label_800A96C4:;
    cpu->gpr[6] = 0u;   /* li r6,0 */
label_800A96C8:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)12, cpu->gpr[31]);   /* stw r31,12(r1) */
label_800A96CC:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)8, cpu->gpr[30]);   /* stw r30,8(r1) */
label_800A96D0:;
    cpu->gpr[30] = cpu->gpr[3];   /* or r30, r3, r3 */
label_800A96D4:;
    cpu->gpr[3] = cpu->gpr[4] & 0x0000FFFFu;   /* rlwinm r3,r4,0,16,31 */
label_800A96D8:;
    cpu->gpr[4] = cpu->gpr[0] & 0x0000FFFFu;   /* rlwinm r4,r0,0,16,31 */
label_800A96DC:;
    cpu->lr = 0x800A96E0u;   /* continuation of the call at 800A96DC */
    return 0x80615E00u;
label_800ABE0C:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    cpu->gpr[0] = 1u;   /* li r0,1 */
label_800ABE10:;
    mem_write32(cpu, cpu->gpr[13] + (u32)(s32)-26416, cpu->gpr[0]);   /* stw r0,-26416(r13) */
label_800ABE14:;
    cpu->downcount -= 12u;   /* the chunk pays this on entry */
    cpu->gpr[4] = mem_read32(cpu, cpu->gpr[13] + (u32)(s32)-26592);   /* lwz r4,-26592(r13) */
label_800ABE18:;
    cpu->gpr[6] = 6u;   /* li r6,6 */
label_800ABE1C:;
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[13] + (u32)(s32)-26420);   /* lwz r3,-26420(r13) */
label_800ABE20:;
    cpu->gpr[31] = mem_read32(cpu, cpu->gpr[4] + (u32)(s32)60);   /* lwz r31,60(r4) */
label_800ABE24:;
    cpu->gpr[30] = mem_read32(cpu, cpu->gpr[4] + (u32)(s32)64);   /* lwz r30,64(r4) */
label_800ABE28:;
    { u32 value = cpu->gpr[31];
      cpu->gpr[0] = (u32)((s32)value >> 3u);
      cpu->xer = (cpu->xer & ~0x20000000u) |
             (((value & 0x80000000u) && ((value << (32u - 3)) != 0)) ? 0x20000000u : 0u); }   /* srawi r0, r31, 3 */
label_800ABE2C:;
    { u32 a = cpu->gpr[0];
      u64 wide = (u64)a + ((cpu->xer >> 29) & 1u);
      u32 res = (u32)wide;
      cpu->gpr[23] = res;
      cpu->xer = (cpu->xer & ~0x20000000u) | (((u32)(wide >> 32) & 1u) << 29); }   /* addze r23, r0 */
label_800ABE30:;
    { u32 value = cpu->gpr[30];
      cpu->gpr[0] = (u32)((s32)value >> 3u);
      cpu->xer = (cpu->xer & ~0x20000000u) |
             (((value & 0x80000000u) && ((value << (32u - 3)) != 0)) ? 0x20000000u : 0u); }   /* srawi r0, r30, 3 */
label_800ABE34:;
    { u32 a = cpu->gpr[0];
      u64 wide = (u64)a + ((cpu->xer >> 29) & 1u);
      u32 res = (u32)wide;
      cpu->gpr[22] = res;
      cpu->xer = (cpu->xer & ~0x20000000u) | (((u32)(wide >> 32) & 1u) << 29); }   /* addze r22, r0 */
label_800ABE38:;
    cpu->gpr[4] = cpu->gpr[23];   /* or r4, r23, r23 */
label_800ABE3C:;
    cpu->gpr[5] = cpu->gpr[22];   /* or r5, r22, r22 */
label_800ABE40:;
    cpu->lr = 0x800ABE44u;   /* the chunk's bl: the callee is BEHIND the site */
    if (cpu->downcount <= tls_oracle_chain_threshold())
        return 0x800A96ACu;   /* the chunk suspends AT the call (the callee is BEHIND the site) */
    goto label_800A96AC;   /* INLINED: the callee cannot return, so its code is in this region */
}

u32 tls_native_fn_800ABE70(CPUState* cpu) {
    cpu->fpr[1] = (f64)tls_ldf32(cpu, cpu->gpr[2] + (u32)(s32)-30760);   /* lfs f1,-30760(r2) */
    cpu->ps1[1] = cpu->fpr[1];   /* lfs writes the paired-single half too */
    cpu->gpr[3] = cpu->gpr[29] + 29760u;   /* addi r3,r29,29760 */
    cpu->gpr[4] = 1u;   /* li r4,1 */
    cpu->gpr[5] = 1u;   /* li r5,1 */
    cpu->fpr[2] = cpu->fpr[1];   /* fmr f2, f1 */
    cpu->gpr[6] = 0u;   /* li r6,0 */
    cpu->fpr[3] = cpu->fpr[1];   /* fmr f3, f1 */
    cpu->gpr[7] = 0u;   /* li r7,0 */
    cpu->gpr[8] = 0u;   /* li r8,0 */
    cpu->lr = 0x800ABE98u;
    return 0x80616250u;
}

u32 tls_native_fn_800ABE98(CPUState* cpu) {
    goto label_800ABE98;   /* the region is a graph: enter at the row's pc */
label_800A96AC:;
    cpu->downcount -= 13u;   /* the chunk pays this on entry */
    { u32 ea = cpu->gpr[1] + (u32)(s32)-16; mem_write32(cpu, ea, cpu->gpr[1]); cpu->gpr[1] = ea; }   /* stwu r1, -16(r1) */
label_800A96B0:;
    cpu->gpr[0] = cpu->lr;   /* mflr r0 */
label_800A96B4:;
    cpu->gpr[7] = 0u;   /* li r7,0 */
label_800A96B8:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)20, cpu->gpr[0]);   /* stw r0,20(r1) */
label_800A96BC:;
    cpu->gpr[0] = cpu->gpr[5];   /* or r0, r5, r5 */
label_800A96C0:;
    cpu->gpr[5] = cpu->gpr[6];   /* or r5, r6, r6 */
label_800A96C4:;
    cpu->gpr[6] = 0u;   /* li r6,0 */
label_800A96C8:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)12, cpu->gpr[31]);   /* stw r31,12(r1) */
label_800A96CC:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)8, cpu->gpr[30]);   /* stw r30,8(r1) */
label_800A96D0:;
    cpu->gpr[30] = cpu->gpr[3];   /* or r30, r3, r3 */
label_800A96D4:;
    cpu->gpr[3] = cpu->gpr[4] & 0x0000FFFFu;   /* rlwinm r3,r4,0,16,31 */
label_800A96D8:;
    cpu->gpr[4] = cpu->gpr[0] & 0x0000FFFFu;   /* rlwinm r4,r0,0,16,31 */
label_800A96DC:;
    cpu->lr = 0x800A96E0u;   /* continuation of the call at 800A96DC */
    return 0x80615E00u;
label_800ABE98:;
    cpu->downcount -= 11u;   /* the chunk pays this on entry */
    cpu->gpr[3] = tls_rotl32(cpu->gpr[30], 1) & 0x00000001u;   /* rlwinm r3, r30, 1, 31, 31 */
label_800ABE9C:;
    cpu->gpr[0] = tls_rotl32(cpu->gpr[31], 1) & 0x00000001u;   /* rlwinm r0, r31, 1, 31, 31 */
label_800ABEA0:;
    cpu->gpr[4] = cpu->gpr[3] + cpu->gpr[30];   /* add r4, r3, r30 */
label_800ABEA4:;
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[13] + (u32)(s32)-26420);   /* lwz r3,-26420(r13) */
label_800ABEA8:;
    { u32 value = cpu->gpr[4];
      cpu->gpr[28] = (u32)((s32)value >> 1u);
      cpu->xer = (cpu->xer & ~0x20000000u) |
             (((value & 0x80000000u) && ((value << (32u - 1)) != 0)) ? 0x20000000u : 0u); }   /* srawi r28, r4, 1 */
label_800ABEAC:;
    cpu->gpr[0] = cpu->gpr[0] + cpu->gpr[31];   /* add r0, r0, r31 */
label_800ABEB0:;
    { u32 value = cpu->gpr[0];
      cpu->gpr[27] = (u32)((s32)value >> 1u);
      cpu->xer = (cpu->xer & ~0x20000000u) |
             (((value & 0x80000000u) && ((value << (32u - 1)) != 0)) ? 0x20000000u : 0u); }   /* srawi r27, r0, 1 */
label_800ABEB4:;
    cpu->gpr[6] = 6u;   /* li r6,6 */
label_800ABEB8:;
    cpu->gpr[4] = cpu->gpr[27];   /* or r4, r27, r27 */
label_800ABEBC:;
    cpu->gpr[5] = cpu->gpr[28];   /* or r5, r28, r28 */
label_800ABEC0:;
    cpu->lr = 0x800ABEC4u;   /* the chunk's bl: the callee is BEHIND the site */
    if (cpu->downcount <= tls_oracle_chain_threshold())
        return 0x800A96ACu;   /* the chunk suspends AT the call (the callee is BEHIND the site) */
    goto label_800A96AC;   /* INLINED: the callee cannot return, so its code is in this region */
}

u32 tls_native_fn_800ABEEC(CPUState* cpu) {
    cpu->fpr[1] = (f64)tls_ldf32(cpu, cpu->gpr[2] + (u32)(s32)-30760);   /* lfs f1,-30760(r2) */
    cpu->ps1[1] = cpu->fpr[1];   /* lfs writes the paired-single half too */
    cpu->gpr[3] = cpu->gpr[1] + 64u;   /* addi r3,r1,64 */
    cpu->gpr[4] = 1u;   /* li r4,1 */
    cpu->gpr[5] = 1u;   /* li r5,1 */
    cpu->fpr[2] = cpu->fpr[1];   /* fmr f2, f1 */
    cpu->gpr[6] = 0u;   /* li r6,0 */
    cpu->fpr[3] = cpu->fpr[1];   /* fmr f3, f1 */
    cpu->gpr[7] = 0u;   /* li r7,0 */
    cpu->gpr[8] = 0u;   /* li r8,0 */
    cpu->lr = 0x800ABF14u;
    return 0x80616250u;
}

u32 tls_native_fn_800ABF14(CPUState* cpu) {
    goto label_800ABF14;   /* the region is a graph: enter at the row's pc */
label_800A96AC:;
    cpu->downcount -= 13u;   /* the chunk pays this on entry */
    { u32 ea = cpu->gpr[1] + (u32)(s32)-16; mem_write32(cpu, ea, cpu->gpr[1]); cpu->gpr[1] = ea; }   /* stwu r1, -16(r1) */
label_800A96B0:;
    cpu->gpr[0] = cpu->lr;   /* mflr r0 */
label_800A96B4:;
    cpu->gpr[7] = 0u;   /* li r7,0 */
label_800A96B8:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)20, cpu->gpr[0]);   /* stw r0,20(r1) */
label_800A96BC:;
    cpu->gpr[0] = cpu->gpr[5];   /* or r0, r5, r5 */
label_800A96C0:;
    cpu->gpr[5] = cpu->gpr[6];   /* or r5, r6, r6 */
label_800A96C4:;
    cpu->gpr[6] = 0u;   /* li r6,0 */
label_800A96C8:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)12, cpu->gpr[31]);   /* stw r31,12(r1) */
label_800A96CC:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)8, cpu->gpr[30]);   /* stw r30,8(r1) */
label_800A96D0:;
    cpu->gpr[30] = cpu->gpr[3];   /* or r30, r3, r3 */
label_800A96D4:;
    cpu->gpr[3] = cpu->gpr[4] & 0x0000FFFFu;   /* rlwinm r3,r4,0,16,31 */
label_800A96D8:;
    cpu->gpr[4] = cpu->gpr[0] & 0x0000FFFFu;   /* rlwinm r4,r0,0,16,31 */
label_800A96DC:;
    cpu->lr = 0x800A96E0u;   /* continuation of the call at 800A96DC */
    return 0x80615E00u;
label_800ABF14:;
    cpu->downcount -= 7u;   /* the chunk pays this on entry */
    cpu->gpr[27] = tls_rotl32(cpu->gpr[22], 1) & 0xFFFFFFFEu;   /* rlwinm r27, r22, 1, 0, 30 */
label_800ABF18:;
    cpu->gpr[28] = tls_rotl32(cpu->gpr[23], 1) & 0xFFFFFFFEu;   /* rlwinm r28, r23, 1, 0, 30 */
label_800ABF1C:;
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[13] + (u32)(s32)-26420);   /* lwz r3,-26420(r13) */
label_800ABF20:;
    cpu->gpr[4] = cpu->gpr[28];   /* or r4, r28, r28 */
label_800ABF24:;
    cpu->gpr[5] = cpu->gpr[27];   /* or r5, r27, r27 */
label_800ABF28:;
    cpu->gpr[6] = 6u;   /* li r6,6 */
label_800ABF2C:;
    cpu->lr = 0x800ABF30u;   /* the chunk's bl: the callee is BEHIND the site */
    if (cpu->downcount <= tls_oracle_chain_threshold())
        return 0x800A96ACu;   /* the chunk suspends AT the call (the callee is BEHIND the site) */
    goto label_800A96AC;   /* INLINED: the callee cannot return, so its code is in this region */
}

u32 tls_native_fn_800ABF58(CPUState* cpu) {
    cpu->gpr[26] = tls_rotl32(cpu->gpr[22], 1) & 0x0001FFFEu;   /* rlwinm r26, r22, 1, 15, 30 */
    cpu->gpr[25] = tls_rotl32(cpu->gpr[23], 1) & 0x0001FFFEu;   /* rlwinm r25, r23, 1, 15, 30 */
    cpu->gpr[5] = tls_rotl32(cpu->gpr[23], 1) & 0x0000FFFEu;   /* rlwinm r5, r23, 1, 16, 30 */
    cpu->gpr[6] = tls_rotl32(cpu->gpr[22], 1) & 0x0000FFFEu;   /* rlwinm r6, r22, 1, 16, 30 */
    cpu->gpr[3] = 0u;   /* li r3,0 */
    cpu->gpr[4] = 0u;   /* li r4,0 */
    cpu->lr = 0x800ABF74u;
    return 0x80614CC0u;
}

u32 tls_native_fn_800ABF74(CPUState* cpu) {
    cpu->gpr[3] = cpu->gpr[25] & 0x0000FFFFu;   /* rlwinm r3,r25,0,16,31 */
    cpu->gpr[4] = cpu->gpr[26] & 0x0000FFFFu;   /* rlwinm r4,r26,0,16,31 */
    cpu->gpr[5] = 6u;   /* li r5,6 */
    cpu->gpr[6] = 0u;   /* li r6,0 */
    cpu->lr = 0x800ABF88u;
    return 0x80614D30u;
}

u32 tls_native_fn_800ABF88(CPUState* cpu) {
    cpu->gpr[3] = cpu->gpr[20];   /* or r3, r20, r20 */
    cpu->gpr[4] = 0u;   /* li r4,0 */
    cpu->lr = 0x800ABF94u;
    return 0x80615560u;
}

u32 tls_native_fn_800ABF94(CPUState* cpu) {
    cpu->gpr[5] = cpu->gpr[31] & 0x0000FFFFu;   /* rlwinm r5,r31,0,16,31 */
    cpu->gpr[6] = cpu->gpr[30] & 0x0000FFFFu;   /* rlwinm r6,r30,0,16,31 */
    cpu->gpr[3] = 0u;   /* li r3,0 */
    cpu->gpr[4] = 0u;   /* li r4,0 */
    cpu->lr = 0x800ABFA8u;
    return 0x80614CC0u;
}

u32 tls_native_fn_800ABFA8(CPUState* cpu) {
    cpu->gpr[3] = tls_rotl32(cpu->gpr[31], 31) & 0x00007FFFu;   /* rlwinm r3, r31, 31, 17, 31 */
    cpu->gpr[4] = tls_rotl32(cpu->gpr[30], 31) & 0x00007FFFu;   /* rlwinm r4, r30, 31, 17, 31 */
    cpu->gpr[5] = 6u;   /* li r5,6 */
    cpu->gpr[6] = 1u;   /* li r6,1 */
    cpu->lr = 0x800ABFBCu;
    return 0x80614D30u;
}

u32 tls_native_fn_800ABFBC(CPUState* cpu) {
    cpu->gpr[3] = cpu->gpr[21];   /* or r3, r21, r21 */
    cpu->gpr[4] = 0u;   /* li r4,0 */
    cpu->lr = 0x800ABFC8u;
    return 0x80615560u;
}

u32 tls_native_fn_800ABFC8(CPUState* cpu) {
    cpu->lr = 0x800ABFCCu;
    return 0x80614190u;
}

u32 tls_native_fn_800ABFCC(CPUState* cpu) {
    cpu->gpr[3] = 1u;   /* li r3,1 */
    cpu->lr = 0x800ABFD4u;
    return 0x80613BB0u;
}

u32 tls_native_fn_800ABFD4(CPUState* cpu) {
    cpu->gpr[3] = 0u;   /* li r3,0 */
    cpu->lr = 0x800ABFDCu;
    return 0x80615D20u;
}

u32 tls_native_fn_800ABFDC(CPUState* cpu) {
    cpu->gpr[3] = 1u;   /* li r3,1 */
    cpu->lr = 0x800ABFE4u;
    return 0x806179E0u;
}

u32 tls_native_fn_800ABFE4(CPUState* cpu) {
    cpu->gpr[3] = 0u;   /* li r3,0 */
    cpu->gpr[4] = 1u;   /* li r4,1 */
    cpu->gpr[5] = 0u;   /* li r5,0 */
    cpu->gpr[6] = 3u;   /* li r6,3 */
    cpu->lr = 0x800ABFF8u;
    return 0x80617D50u;
}

u32 tls_native_fn_800ABFF8(CPUState* cpu) {
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[13] + (u32)(s32)-26592);   /* lwz r3,-26592(r13) */
    cpu->gpr[4] = cpu->gpr[1] + 64u;   /* addi r4,r1,64 */
    cpu->gpr[5] = 0u;   /* li r5,0 */
    cpu->lr = 0x800AC008u;
    return 0x800763FCu;
}

u32 tls_native_fn_800AC008(CPUState* cpu) {
    cpu->gpr[3] = 0u;   /* li r3,0 */
    cpu->gpr[4] = 1u;   /* li r4,1 */
    cpu->gpr[5] = 4u;   /* li r5,4 */
    cpu->gpr[6] = 60u;   /* li r6,60 */
    cpu->gpr[7] = 0u;   /* li r7,0 */
    cpu->gpr[8] = 125u;   /* li r8,125 */
    cpu->lr = 0x800AC024u;
    return 0x80613960u;
}

u32 tls_native_fn_800AC024(CPUState* cpu) {
    cpu->gpr[3] = 0u;   /* li r3,0 */
    cpu->gpr[4] = 3u;   /* li r4,3 */
    cpu->lr = 0x800AC030u;
    return 0x80617340u;
}

u32 tls_native_fn_800AC030(CPUState* cpu) {
    cpu->gpr[3] = 0u;   /* li r3,0 */
    cpu->gpr[4] = 0u;   /* li r4,0 */
    cpu->gpr[5] = 0u;   /* li r5,0 */
    cpu->gpr[6] = 255u;   /* li r6,255 */
    cpu->lr = 0x800AC044u;
    return 0x80617880u;
}

u32 tls_native_fn_800AC044(CPUState* cpu) {
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[13] + (u32)(s32)-26592);   /* lwz r3,-26592(r13) */
    cpu->gpr[6] = cpu->gpr[28];   /* or r6, r28, r28 */
    cpu->gpr[7] = cpu->gpr[27];   /* or r7, r27, r27 */
    cpu->gpr[4] = 0u;   /* li r4,0 */
    cpu->gpr[5] = 0u;   /* li r5,0 */
    cpu->lr = 0x800AC05Cu;
    return 0x80075F58u;
}

u32 tls_native_fn_800AC05C(CPUState* cpu) {
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[13] + (u32)(s32)-26380);   /* lwz r3,-26380(r13) */
    cpu->lr = 0x800AC064u;
    return 0x800BFB70u;
}

u32 tls_native_fn_800AC064(CPUState* cpu) {
    cpu->gpr[5] = cpu->gpr[25] & 0x0000FFFFu;   /* rlwinm r5,r25,0,16,31 */
    cpu->gpr[6] = cpu->gpr[26] & 0x0000FFFFu;   /* rlwinm r6,r26,0,16,31 */
    cpu->gpr[3] = 0u;   /* li r3,0 */
    cpu->gpr[4] = 0u;   /* li r4,0 */
    cpu->lr = 0x800AC078u;
    return 0x80614CC0u;
}

u32 tls_native_fn_800AC078(CPUState* cpu) {
    cpu->gpr[3] = cpu->gpr[23] & 0x0000FFFFu;   /* rlwinm r3,r23,0,16,31 */
    cpu->gpr[4] = cpu->gpr[22] & 0x0000FFFFu;   /* rlwinm r4,r22,0,16,31 */
    cpu->gpr[5] = 6u;   /* li r5,6 */
    cpu->gpr[6] = 1u;   /* li r6,1 */
    cpu->lr = 0x800AC08Cu;
    return 0x80614D30u;
}

u32 tls_native_fn_800AC08C(CPUState* cpu) {
    cpu->gpr[3] = cpu->gpr[24];   /* or r3, r24, r24 */
    cpu->gpr[4] = 1u;   /* li r4,1 */
    cpu->lr = 0x800AC098u;
    return 0x80615560u;
}

u32 tls_native_fn_800AC098(CPUState* cpu) {
    cpu->lr = 0x800AC09Cu;
    return 0x80614190u;
}

u32 tls_native_fn_800AC09C(CPUState* cpu) {
    goto label_800AC09C;   /* the region is a graph: enter at the row's pc */
label_800AB774:;
    cpu->downcount -= 13u;   /* the chunk pays this on entry */
    { u32 ea = cpu->gpr[1] + (u32)(s32)-464; mem_write32(cpu, ea, cpu->gpr[1]); cpu->gpr[1] = ea; }   /* stwu r1, -464(r1) */
label_800AB778:;
    cpu->gpr[0] = cpu->lr;   /* mflr r0 */
label_800AB77C:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)468, cpu->gpr[0]);   /* stw r0,468(r1) */
label_800AB780:;
    cpu->gpr[11] = cpu->gpr[1] + 400u;   /* addi r11,r1,400 */
label_800AB784:;
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)448, cpu->fpr[31]);   /* stfd f31,448(r1) */
label_800AB788:;
    ppc_psq_store_inline(cpu, 31u, cpu->gpr[1] + (u32)(s32)456, false, 0u, false, 0x800AB788u);   /* psq_st f31, 456(r1), 0, 0 */
label_800AB78C:;
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)432, cpu->fpr[30]);   /* stfd f30,432(r1) */
label_800AB790:;
    ppc_psq_store_inline(cpu, 30u, cpu->gpr[1] + (u32)(s32)440, false, 0u, false, 0x800AB790u);   /* psq_st f30, 440(r1), 0, 0 */
label_800AB794:;
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)416, cpu->fpr[29]);   /* stfd f29,416(r1) */
label_800AB798:;
    ppc_psq_store_inline(cpu, 29u, cpu->gpr[1] + (u32)(s32)424, false, 0u, false, 0x800AB798u);   /* psq_st f29, 424(r1), 0, 0 */
label_800AB79C:;
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)400, cpu->fpr[28]);   /* stfd f28,400(r1) */
label_800AB7A0:;
    ppc_psq_store_inline(cpu, 28u, cpu->gpr[1] + (u32)(s32)408, false, 0u, false, 0x800AB7A0u);   /* psq_st f28, 408(r1), 0, 0 */
label_800AB7A4:;
    cpu->lr = 0x800AB7A8u;   /* continuation of the call at 800AB7A4 */
    return 0x80695EA8u;
label_800AC09C:;
    cpu->downcount -= 10u;   /* the chunk pays this on entry */
    cpu->gpr[7] = mem_read32(cpu, cpu->gpr[13] + (u32)(s32)-26392);   /* lwz r7,-26392(r13) */
label_800AC0A0:;
    cpu->gpr[4] = cpu->gpr[24];   /* or r4, r24, r24 */
label_800AC0A4:;
    cpu->gpr[5] = cpu->gpr[23];   /* or r5, r23, r23 */
label_800AC0A8:;
    cpu->gpr[6] = cpu->gpr[22];   /* or r6, r22, r22 */
label_800AC0AC:;
    cpu->fpr[1] = (f64)tls_ldf32(cpu, cpu->gpr[7] + (u32)(s32)908);   /* lfs f1,908(r7) */
    cpu->ps1[1] = cpu->fpr[1];   /* lfs writes the paired-single half too */
label_800AC0B0:;
    cpu->gpr[3] = cpu->gpr[29] + 29760u;   /* addi r3,r29,29760 */
label_800AC0B4:;
    cpu->fpr[2] = (f64)tls_ldf32(cpu, cpu->gpr[7] + (u32)(s32)912);   /* lfs f2,912(r7) */
    cpu->ps1[2] = cpu->fpr[2];   /* lfs writes the paired-single half too */
label_800AC0B8:;
    cpu->gpr[7] = 6u;   /* li r7,6 */
label_800AC0BC:;
    cpu->gpr[8] = 0u;   /* li r8,0 */
label_800AC0C0:;
    cpu->lr = 0x800AC0C4u;   /* the chunk's bl: the callee is BEHIND the site */
    if (cpu->downcount <= tls_oracle_chain_threshold())
        return 0x800AB774u;   /* the chunk suspends AT the call (the callee is BEHIND the site) */
    goto label_800AB774;   /* INLINED: the callee cannot return, so its code is in this region */
}

u32 tls_native_fn_800AC0D8(CPUState* cpu) {
    cpu->gpr[3] = 1u;   /* li r3,1 */
    cpu->lr = 0x800AC0E0u;
    return 0x80613BB0u;
}

u32 tls_native_fn_800AC0E0(CPUState* cpu) {
    cpu->gpr[3] = 1u;   /* li r3,1 */
    cpu->lr = 0x800AC0E8u;
    return 0x80615D20u;
}

u32 tls_native_fn_800AC0E8(CPUState* cpu) {
    cpu->gpr[3] = 1u;   /* li r3,1 */
    cpu->lr = 0x800AC0F0u;
    return 0x806179E0u;
}

u32 tls_native_fn_800AC0F0(CPUState* cpu) {
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[13] + (u32)(s32)-26592);   /* lwz r3,-26592(r13) */
    cpu->gpr[4] = cpu->gpr[1] + 32u;   /* addi r4,r1,32 */
    cpu->gpr[5] = 0u;   /* li r5,0 */
    cpu->lr = 0x800AC100u;
    return 0x800763FCu;
}

u32 tls_native_fn_800AC100(CPUState* cpu) {
    cpu->gpr[3] = 0u;   /* li r3,0 */
    cpu->gpr[4] = 1u;   /* li r4,1 */
    cpu->gpr[5] = 4u;   /* li r5,4 */
    cpu->gpr[6] = 60u;   /* li r6,60 */
    cpu->gpr[7] = 0u;   /* li r7,0 */
    cpu->gpr[8] = 125u;   /* li r8,125 */
    cpu->lr = 0x800AC11Cu;
    return 0x80613960u;
}

u32 tls_native_fn_800AC11C(CPUState* cpu) {
    cpu->gpr[3] = 0u;   /* li r3,0 */
    cpu->gpr[4] = 0u;   /* li r4,0 */
    cpu->lr = 0x800AC128u;
    return 0x80617340u;
}

u32 tls_native_fn_800AC128(CPUState* cpu) {
    cpu->gpr[3] = 0u;   /* li r3,0 */
    cpu->gpr[4] = 0u;   /* li r4,0 */
    cpu->gpr[5] = 0u;   /* li r5,0 */
    cpu->gpr[6] = 4u;   /* li r6,4 */
    cpu->lr = 0x800AC13Cu;
    return 0x80617880u;
}

u32 tls_native_fn_800AC13C(CPUState* cpu) {
    cpu->gpr[3] = 4u;   /* li r3,4 */
    cpu->gpr[4] = 0u;   /* li r4,0 */
    cpu->gpr[5] = 1u;   /* li r5,1 */
    cpu->gpr[6] = 1u;   /* li r6,1 */
    cpu->gpr[7] = 1u;   /* li r7,1 */
    cpu->gpr[8] = 0u;   /* li r8,0 */
    cpu->gpr[9] = 2u;   /* li r9,2 */
    cpu->lr = 0x800AC15Cu;
    return 0x80615D50u;
}

u32 tls_native_fn_800AC15C(CPUState* cpu) {
    cpu->gpr[3] = 0u;   /* li r3,0 */
    cpu->lr = 0x800AC164u;
    return 0x80617220u;
}

u32 tls_native_fn_800AC164(CPUState* cpu) {
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[13] + (u32)(s32)-26592);   /* lwz r3,-26592(r13) */
    cpu->gpr[6] = cpu->gpr[28];   /* or r6, r28, r28 */
    cpu->gpr[7] = cpu->gpr[27];   /* or r7, r27, r27 */
    cpu->gpr[4] = 0u;   /* li r4,0 */
    cpu->gpr[5] = 0u;   /* li r5,0 */
    cpu->lr = 0x800AC17Cu;
    return 0x80075F58u;
}

u32 tls_native_fn_800AC17C(CPUState* cpu) {
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[13] + (u32)(s32)-26380);   /* lwz r3,-26380(r13) */
    cpu->lr = 0x800AC184u;
    return 0x800BFB70u;
}

u32 tls_native_fn_800AC184(CPUState* cpu) {
    cpu->gpr[3] = 2u;   /* li r3,2 */
    cpu->lr = 0x800AC18Cu;
    return 0x80613BB0u;
}

u32 tls_native_fn_800AC18C(CPUState* cpu) {
    cpu->gpr[3] = 0u;   /* li r3,0 */
    cpu->lr = 0x800AC194u;
    return 0x80615D20u;
}

u32 tls_native_fn_800AC194(CPUState* cpu) {
    cpu->gpr[3] = 2u;   /* li r3,2 */
    cpu->lr = 0x800AC19Cu;
    return 0x806179E0u;
}

u32 tls_native_fn_800AC19C(CPUState* cpu) {
    cpu->gpr[3] = 0u;   /* li r3,0 */
    cpu->lr = 0x800AC1A4u;
    return 0x80617200u;
}

u32 tls_native_fn_800AC1A4(CPUState* cpu) {
    cpu->gpr[3] = 4u;   /* li r3,4 */
    cpu->gpr[4] = 0u;   /* li r4,0 */
    cpu->gpr[5] = 1u;   /* li r5,1 */
    cpu->gpr[6] = 1u;   /* li r6,1 */
    cpu->gpr[7] = 0u;   /* li r7,0 */
    cpu->gpr[8] = 0u;   /* li r8,0 */
    cpu->gpr[9] = 2u;   /* li r9,2 */
    return 0x800AC1C0u;   /* runs off the 16 KiB chunk boundary */
}

u32 tls_native_fn_800AC1C0(CPUState* cpu) {
    cpu->lr = 0x800AC1C4u;
    return 0x80615D50u;
}

u32 tls_native_fn_800AC1C4(CPUState* cpu) {
    cpu->gpr[3] = 5u;   /* li r3,5 */
    cpu->gpr[4] = 0u;   /* li r4,0 */
    cpu->gpr[5] = 1u;   /* li r5,1 */
    cpu->gpr[6] = 1u;   /* li r6,1 */
    cpu->gpr[7] = 0u;   /* li r7,0 */
    cpu->gpr[8] = 0u;   /* li r8,0 */
    cpu->gpr[9] = 2u;   /* li r9,2 */
    cpu->lr = 0x800AC1E4u;
    return 0x80615D50u;
}

u32 tls_native_fn_800AC1E4(CPUState* cpu) {
    cpu->gpr[4] = 0x807C0000u;   /* lis r4,-32644 */
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[13] + (u32)(s32)-26592);   /* lwz r3,-26592(r13) */
    cpu->gpr[4] = cpu->gpr[4] + 29712u;   /* addi r4,r4,29712 */
    cpu->gpr[5] = 0u;   /* li r5,0 */
    cpu->lr = 0x800AC1F8u;
    return 0x800763FCu;
}

u32 tls_native_fn_800AC1F8(CPUState* cpu) {
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[13] + (u32)(s32)-26592);   /* lwz r3,-26592(r13) */
    cpu->gpr[4] = cpu->gpr[29] + 29760u;   /* addi r4,r29,29760 */
    cpu->gpr[5] = 1u;   /* li r5,1 */
    cpu->lr = 0x800AC208u;
    return 0x800763FCu;
}

u32 tls_native_fn_800AC208(CPUState* cpu) {
    cpu->gpr[3] = 0u;   /* li r3,0 */
    cpu->gpr[4] = 1u;   /* li r4,1 */
    cpu->gpr[5] = 4u;   /* li r5,4 */
    cpu->gpr[6] = 30u;   /* li r6,30 */
    cpu->gpr[7] = 0u;   /* li r7,0 */
    cpu->gpr[8] = 125u;   /* li r8,125 */
    cpu->lr = 0x800AC224u;
    return 0x80613960u;
}

u32 tls_native_fn_800AC224(CPUState* cpu) {
    cpu->gpr[3] = 1u;   /* li r3,1 */
    cpu->gpr[4] = 1u;   /* li r4,1 */
    cpu->gpr[5] = 4u;   /* li r5,4 */
    cpu->gpr[6] = 60u;   /* li r6,60 */
    cpu->gpr[7] = 0u;   /* li r7,0 */
    cpu->gpr[8] = 125u;   /* li r8,125 */
    cpu->lr = 0x800AC240u;
    return 0x80613960u;
}

u32 tls_native_fn_800AC240(CPUState* cpu) {
    cpu->gpr[4] = mem_read32(cpu, cpu->gpr[13] + (u32)(s32)-26392);   /* lwz r4,-26392(r13) */
    cpu->gpr[6] = 0x80730000u;   /* lis r6,-32653 */
    cpu->fpr[4] = (f64)tls_ldf32(cpu, cpu->gpr[2] + (u32)(s32)-30756);   /* lfs f4,-30756(r2) */
    cpu->ps1[4] = cpu->fpr[4];   /* lfs writes the paired-single half too */
    cpu->gpr[3] = cpu->gpr[1] + 96u;   /* addi r3,r1,96 */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[4] + (u32)(s32)916);   /* lfs f0,916(r4) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
    cpu->gpr[4] = 30u;   /* li r4,30 */
    cpu->fpr[1] = (f64)tls_ldf32(cpu, cpu->gpr[2] + (u32)(s32)-30760);   /* lfs f1,-30760(r2) */
    cpu->ps1[1] = cpu->fpr[1];   /* lfs writes the paired-single half too */
    cpu->gpr[5] = 1u;   /* li r5,1 */
    ppc_fadds(cpu, 3u, 4u, 0u);   /* fadds f3, f4, f0 */
    cpu->fpr[0] = tls_ldf64(cpu, cpu->gpr[6] + (u32)(s32)11192);   /* lfd f0,11192(r6) */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)140, (f32)cpu->fpr[1]);   /* stfs f1,140(r1) */
    ppc_fsubs(cpu, 2u, 3u, 4u);   /* fsubs f2, f3, f4 */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)132, (f32)cpu->fpr[1]);   /* stfs f1,132(r1) */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)128, (f32)cpu->fpr[1]);   /* stfs f1,128(r1) */
    ppc_fmul(cpu, 0u, 0u, 2u);   /* fmul f0, f0, f2 */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)120, (f32)cpu->fpr[1]);   /* stfs f1,120(r1) */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)112, (f32)cpu->fpr[1]);   /* stfs f1,112(r1) */
    ppc_frsp(cpu, 0u, 0u);   /* frsp f0, f0 */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)104, (f32)cpu->fpr[1]);   /* stfs f1,104(r1) */
    cpu->fpr[0] = tls_f64_from_bits(tls_f64_bits(cpu->fpr[0]) ^ 0x8000000000000000ull);   /* fneg f0, f0 */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)100, (f32)cpu->fpr[1]);   /* stfs f1,100(r1) */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)136, (f32)cpu->fpr[4]);   /* stfs f4,136(r1) */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)96, (f32)cpu->fpr[3]);   /* stfs f3,96(r1) */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)116, (f32)cpu->fpr[3]);   /* stfs f3,116(r1) */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)108, (f32)cpu->fpr[0]);   /* stfs f0,108(r1) */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)124, (f32)cpu->fpr[0]);   /* stfs f0,124(r1) */
    cpu->lr = 0x800AC2ACu;
    return 0x80618420u;
}

u32 tls_native_fn_800AC2AC(CPUState* cpu) {
    goto label_800AC2AC;   /* the region is a graph: enter at the row's pc */
label_800AC2AC:;
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[13] + (u32)(s32)-26392);   /* lwz r3,-26392(r13) */
label_800AC2B0:;
    cpu->fpr[1] = (f64)tls_ldf32(cpu, cpu->gpr[3] + (u32)(s32)896);   /* lfs f1,896(r3) */
    cpu->ps1[1] = cpu->fpr[1];   /* lfs writes the paired-single half too */
label_800AC2B4:;
    cpu->fpr[3] = (f64)tls_ldf32(cpu, cpu->gpr[3] + (u32)(s32)900);   /* lfs f3,900(r3) */
    cpu->ps1[3] = cpu->fpr[3];   /* lfs writes the paired-single half too */
label_800AC2B8:;
    cpu->fpr[2] = (f64)tls_ldf32(cpu, cpu->gpr[3] + (u32)(s32)892);   /* lfs f2,892(r3) */
    cpu->ps1[2] = cpu->fpr[2];   /* lfs writes the paired-single half too */
label_800AC2BC:;
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[3] + (u32)(s32)904);   /* lfs f0,904(r3) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_800AC2C0:;
    ppc_fcmp(cpu, 0u, cpu->fpr[3], cpu->fpr[1], true);   /* fcmpo cr0, f3, f1 */
label_800AC2C4:;
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)16, (f32)cpu->fpr[2]);   /* stfs f2,16(r1) */
label_800AC2C8:;
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)20, (f32)cpu->fpr[1]);   /* stfs f1,20(r1) */
label_800AC2CC:;
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)24, (f32)cpu->fpr[3]);   /* stfs f3,24(r1) */
label_800AC2D0:;
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)28, (f32)cpu->fpr[0]);   /* stfs f0,28(r1) */
label_800AC2D4:;
    if ((cpu->cr & 0x40000000u) == 0u) goto label_800AC2DC;   /* 4, 1, 0x800AC2DC */
label_800AC2D8:;
    goto label_800AC2E0;   /* b 0x800AC2E0 */
label_800AC2DC:;
    cpu->fpr[3] = cpu->fpr[1];   /* fmr f3, f1 */
label_800AC2E0:;
    cpu->fpr[1] = (f64)tls_ldf32(cpu, cpu->gpr[1] + (u32)(s32)16);   /* lfs f1,16(r1) */
    cpu->ps1[1] = cpu->fpr[1];   /* lfs writes the paired-single half too */
label_800AC2E4:;
    ppc_fcmp(cpu, 0u, cpu->fpr[1], cpu->fpr[3], true);   /* fcmpo cr0, f1, f3 */
label_800AC2E8:;
    if ((cpu->cr & 0x40000000u) == 0u) goto label_800AC2F0;   /* 4, 1, 0x800AC2F0 */
label_800AC2EC:;
    goto label_800AC308;   /* b 0x800AC308 */
label_800AC2F0:;
    cpu->fpr[1] = (f64)tls_ldf32(cpu, cpu->gpr[1] + (u32)(s32)24);   /* lfs f1,24(r1) */
    cpu->ps1[1] = cpu->fpr[1];   /* lfs writes the paired-single half too */
label_800AC2F4:;
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[1] + (u32)(s32)20);   /* lfs f0,20(r1) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_800AC2F8:;
    ppc_fcmp(cpu, 0u, cpu->fpr[1], cpu->fpr[0], true);   /* fcmpo cr0, f1, f0 */
label_800AC2FC:;
    if ((cpu->cr & 0x40000000u) == 0u) goto label_800AC304;   /* 4, 1, 0x800AC304 */
label_800AC300:;
    goto label_800AC308;   /* b 0x800AC308 */
label_800AC304:;
    cpu->fpr[1] = cpu->fpr[0];   /* fmr f1, f0 */
label_800AC308:;
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[2] + (u32)(s32)-30744);   /* lfs f0,-30744(r2) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_800AC30C:;
    ppc_fcmp(cpu, 0u, cpu->fpr[1], cpu->fpr[0], true);   /* fcmpo cr0, f1, f0 */
label_800AC310:;
    if ((cpu->cr & 0x40000000u) == 0u) goto label_800AC31C;   /* 4, 1, 0x800AC31C */
label_800AC314:;
    cpu->gpr[28] = 2u;   /* li r28,2 */
label_800AC318:;
    goto label_800AC334;   /* b 0x800AC334 */
label_800AC31C:;
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[2] + (u32)(s32)-30756);   /* lfs f0,-30756(r2) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_800AC320:;
    ppc_fcmp(cpu, 0u, cpu->fpr[1], cpu->fpr[0], true);   /* fcmpo cr0, f1, f0 */
label_800AC324:;
    if ((cpu->cr & 0x40000000u) == 0u) goto label_800AC330;   /* 4, 1, 0x800AC330 */
label_800AC328:;
    cpu->gpr[28] = 1u;   /* li r28,1 */
label_800AC32C:;
    goto label_800AC334;   /* b 0x800AC334 */
label_800AC330:;
    cpu->gpr[28] = 0u;   /* li r28,0 */
label_800AC334:;
    cpu->gpr[0] = 1u;   /* li r0,1 */
label_800AC338:;
    cpu->gpr[29] = 0x80730000u;   /* lis r29,-32653 */
label_800AC33C:;
    { u32 sh = cpu->gpr[28] & 63u; cpu->gpr[0] = (sh > 31u) ? 0u : (cpu->gpr[0] << sh); }   /* slw r0, r0, r28 */
label_800AC340:;
    cpu->fpr[5] = (f64)tls_ldf32(cpu, cpu->gpr[2] + (u32)(s32)-30756);   /* lfs f5,-30756(r2) */
    cpu->ps1[5] = cpu->fpr[5];   /* lfs writes the paired-single half too */
label_800AC344:;
    cpu->gpr[0] = cpu->gpr[0] ^ 0x80000000u;   /* xoris r0, r0, 0x8000 */
label_800AC348:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)148, cpu->gpr[0]);   /* stw r0,148(r1) */
label_800AC34C:;
    cpu->fpr[3] = (f64)tls_ldf32(cpu, cpu->gpr[2] + (u32)(s32)-30752);   /* lfs f3,-30752(r2) */
    cpu->ps1[3] = cpu->fpr[3];   /* lfs writes the paired-single half too */
label_800AC350:;
    cpu->gpr[4] = cpu->gpr[1] + 12u;   /* addi r4,r1,12 */
label_800AC354:;
    cpu->fpr[2] = tls_ldf64(cpu, cpu->gpr[29] + (u32)(s32)11184);   /* lfd f2,11184(r29) */
label_800AC358:;
    cpu->gpr[3] = 0u;   /* li r3,0 */
label_800AC35C:;
    cpu->fpr[1] = tls_ldf64(cpu, cpu->gpr[1] + (u32)(s32)144);   /* lfd f1,144(r1) */
label_800AC360:;
    ppc_fmuls(cpu, 0u, 3u, 5u);   /* fmuls f0, f3, f5 */
label_800AC364:;
    cpu->fpr[4] = (f64)tls_ldf32(cpu, cpu->gpr[1] + (u32)(s32)16);   /* lfs f4,16(r1) */
    cpu->ps1[4] = cpu->fpr[4];   /* lfs writes the paired-single half too */
label_800AC368:;
    ppc_fsubs(cpu, 6u, 1u, 2u);   /* fsubs f6, f1, f2 */
label_800AC36C:;
    cpu->fpr[2] = (f64)tls_ldf32(cpu, cpu->gpr[1] + (u32)(s32)20);   /* lfs f2,20(r1) */
    cpu->ps1[2] = cpu->fpr[2];   /* lfs writes the paired-single half too */
label_800AC370:;
    { u64 r; if (ppc_fctiw(cpu, cpu->fpr[0], true, &r)) cpu->fpr[0] = tls_f64_from_bits(r); }   /* fctiwz f0, f0 */
label_800AC374:;
    cpu->fpr[1] = (f64)tls_ldf32(cpu, cpu->gpr[1] + (u32)(s32)24);   /* lfs f1,24(r1) */
    cpu->ps1[1] = cpu->fpr[1];   /* lfs writes the paired-single half too */
label_800AC378:;
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)28, (f32)cpu->fpr[5]);   /* stfs f5,28(r1) */
label_800AC37C:;
    ppc_fdivs(cpu, 6u, 5u, 6u);   /* fdivs f6, f5, f6 */
label_800AC380:;
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)184, cpu->fpr[0]);   /* stfd f0,184(r1) */
label_800AC384:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)188);   /* lwz r0,188(r1) */
label_800AC388:;
    mem_write8(cpu, cpu->gpr[1] + (u32)(s32)11, (u8)cpu->gpr[0]);   /* stb r0,11(r1) */
label_800AC38C:;
    ppc_fmuls(cpu, 5u, 4u, 6u);   /* fmuls f5, f4, f6 */
label_800AC390:;
    ppc_fmuls(cpu, 0u, 2u, 6u);   /* fmuls f0, f2, f6 */
label_800AC394:;
    ppc_fmuls(cpu, 4u, 1u, 6u);   /* fmuls f4, f1, f6 */
label_800AC398:;
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)16, (f32)cpu->fpr[5]);   /* stfs f5,16(r1) */
label_800AC39C:;
    ppc_fmuls(cpu, 2u, 3u, 5u);   /* fmuls f2, f3, f5 */
label_800AC3A0:;
    ppc_fmuls(cpu, 1u, 3u, 0u);   /* fmuls f1, f3, f0 */
label_800AC3A4:;
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)20, (f32)cpu->fpr[0]);   /* stfs f0,20(r1) */
label_800AC3A8:;
    ppc_fmuls(cpu, 0u, 3u, 4u);   /* fmuls f0, f3, f4 */
label_800AC3AC:;
    { u64 r; if (ppc_fctiw(cpu, cpu->fpr[2], true, &r)) cpu->fpr[2] = tls_f64_from_bits(r); }   /* fctiwz f2, f2 */
label_800AC3B0:;
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)24, (f32)cpu->fpr[4]);   /* stfs f4,24(r1) */
label_800AC3B4:;
    { u64 r; if (ppc_fctiw(cpu, cpu->fpr[1], true, &r)) cpu->fpr[1] = tls_f64_from_bits(r); }   /* fctiwz f1, f1 */
label_800AC3B8:;
    { u64 r; if (ppc_fctiw(cpu, cpu->fpr[0], true, &r)) cpu->fpr[0] = tls_f64_from_bits(r); }   /* fctiwz f0, f0 */
label_800AC3BC:;
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)160, cpu->fpr[2]);   /* stfd f2,160(r1) */
label_800AC3C0:;
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)168, cpu->fpr[1]);   /* stfd f1,168(r1) */
label_800AC3C4:;
    cpu->gpr[6] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)164);   /* lwz r6,164(r1) */
label_800AC3C8:;
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)176, cpu->fpr[0]);   /* stfd f0,176(r1) */
label_800AC3CC:;
    cpu->gpr[5] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)172);   /* lwz r5,172(r1) */
label_800AC3D0:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)180);   /* lwz r0,180(r1) */
label_800AC3D4:;
    mem_write8(cpu, cpu->gpr[1] + (u32)(s32)8, (u8)cpu->gpr[6]);   /* stb r6,8(r1) */
label_800AC3D8:;
    mem_write8(cpu, cpu->gpr[1] + (u32)(s32)9, (u8)cpu->gpr[5]);   /* stb r5,9(r1) */
label_800AC3DC:;
    mem_write8(cpu, cpu->gpr[1] + (u32)(s32)10, (u8)cpu->gpr[0]);   /* stb r0,10(r1) */
label_800AC3E0:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)8);   /* lwz r0,8(r1) */
label_800AC3E4:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)12, cpu->gpr[0]);   /* stw r0,12(r1) */
label_800AC3E8:;
    cpu->lr = 0x800AC3ECu;   /* continuation of the call at 800AC3E8 */
    return 0x806175F0u;
}

u32 tls_native_fn_800AC3EC(CPUState* cpu) {
    cpu->gpr[3] = 0u;   /* li r3,0 */
    cpu->gpr[4] = 12u;   /* li r4,12 */
    cpu->lr = 0x800AC3F8u;
    return 0x80617650u;
}

u32 tls_native_fn_800AC3F8(CPUState* cpu) {
    cpu->gpr[3] = 0u;   /* li r3,0 */
    cpu->gpr[4] = 15u;   /* li r4,15 */
    cpu->gpr[5] = 8u;   /* li r5,8 */
    cpu->gpr[6] = 14u;   /* li r6,14 */
    cpu->gpr[7] = 15u;   /* li r7,15 */
    cpu->lr = 0x800AC410u;
    return 0x806173E0u;
}

u32 tls_native_fn_800AC410(CPUState* cpu) {
    cpu->gpr[6] = cpu->gpr[28];   /* or r6, r28, r28 */
    cpu->gpr[3] = 0u;   /* li r3,0 */
    cpu->gpr[4] = 0u;   /* li r4,0 */
    cpu->gpr[5] = 0u;   /* li r5,0 */
    cpu->gpr[7] = 1u;   /* li r7,1 */
    cpu->gpr[8] = 0u;   /* li r8,0 */
    cpu->lr = 0x800AC42Cu;
    return 0x80617460u;
}

u32 tls_native_fn_800AC42C(CPUState* cpu) {
    cpu->gpr[3] = 0u;   /* li r3,0 */
    cpu->gpr[4] = 1u;   /* li r4,1 */
    cpu->gpr[5] = 1u;   /* li r5,1 */
    cpu->gpr[6] = 255u;   /* li r6,255 */
    cpu->lr = 0x800AC440u;
    return 0x80617880u;
}

u32 tls_native_fn_800AC440(CPUState* cpu) {
    cpu->gpr[3] = 0u;   /* li r3,0 */
    cpu->lr = 0x800AC448u;
    return 0x80617220u;
}

u32 tls_native_fn_800AC448(CPUState* cpu) {
    cpu->gpr[3] = 1u;   /* li r3,1 */
    cpu->gpr[4] = 15u;   /* li r4,15 */
    cpu->gpr[5] = 15u;   /* li r5,15 */
    cpu->gpr[6] = 15u;   /* li r6,15 */
    cpu->gpr[7] = 0u;   /* li r7,0 */
    cpu->lr = 0x800AC460u;
    return 0x806173E0u;
}

u32 tls_native_fn_800AC460(CPUState* cpu) {
    cpu->gpr[3] = 1u;   /* li r3,1 */
    cpu->gpr[4] = 0u;   /* li r4,0 */
    cpu->gpr[5] = 0u;   /* li r5,0 */
    cpu->gpr[6] = 0u;   /* li r6,0 */
    cpu->gpr[7] = 1u;   /* li r7,1 */
    cpu->gpr[8] = 0u;   /* li r8,0 */
    cpu->lr = 0x800AC47Cu;
    return 0x80617460u;
}

u32 tls_native_fn_800AC47C(CPUState* cpu) {
    cpu->gpr[3] = 1u;   /* li r3,1 */
    cpu->gpr[4] = 28u;   /* li r4,28 */
    cpu->lr = 0x800AC488u;
    return 0x806176A0u;
}

u32 tls_native_fn_800AC488(CPUState* cpu) {
    cpu->gpr[3] = 1u;   /* li r3,1 */
    cpu->gpr[4] = 6u;   /* li r4,6 */
    cpu->gpr[5] = 7u;   /* li r5,7 */
    cpu->gpr[6] = 4u;   /* li r6,4 */
    cpu->gpr[7] = 7u;   /* li r7,7 */
    cpu->lr = 0x800AC4A0u;
    return 0x80617420u;
}

u32 tls_native_fn_800AC4A0(CPUState* cpu) {
    cpu->gpr[3] = 1u;   /* li r3,1 */
    cpu->gpr[4] = 0u;   /* li r4,0 */
    cpu->gpr[5] = 0u;   /* li r5,0 */
    cpu->gpr[6] = 0u;   /* li r6,0 */
    cpu->gpr[7] = 1u;   /* li r7,1 */
    cpu->gpr[8] = 0u;   /* li r8,0 */
    cpu->lr = 0x800AC4BCu;
    return 0x806174C0u;
}

u32 tls_native_fn_800AC4BC(CPUState* cpu) {
    cpu->gpr[3] = 1u;   /* li r3,1 */
    cpu->gpr[4] = 0u;   /* li r4,0 */
    cpu->gpr[5] = 0u;   /* li r5,0 */
    cpu->gpr[6] = 255u;   /* li r6,255 */
    cpu->lr = 0x800AC4D0u;
    return 0x80617880u;
}

u32 tls_native_fn_800AC4D0(CPUState* cpu) {
    cpu->gpr[3] = 1u;   /* li r3,1 */
    cpu->lr = 0x800AC4D8u;
    return 0x80617220u;
}

u32 tls_native_fn_800AC4D8(CPUState* cpu) {
    cpu->gpr[3] = 1u;   /* li r3,1 */
    cpu->gpr[4] = 4u;   /* li r4,4 */
    cpu->gpr[5] = 5u;   /* li r5,5 */
    cpu->gpr[6] = 3u;   /* li r6,3 */
    cpu->lr = 0x800AC4ECu;
    return 0x80617D50u;
}

u32 tls_native_fn_800AC4EC(CPUState* cpu) {
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[13] + (u32)(s32)-26592);   /* lwz r3,-26592(r13) */
    cpu->lr = 0x800AC4F4u;
    return 0x80075DECu;
}

u32 tls_native_fn_800AC4F4(CPUState* cpu) {
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[13] + (u32)(s32)-26380);   /* lwz r3,-26380(r13) */
    cpu->lr = 0x800AC4FCu;
    return 0x800BFB70u;
}

u32 tls_native_fn_800AC4FC(CPUState* cpu) {
    cpu->gpr[3] = 0u;   /* li r3,0 */
    cpu->gpr[4] = 4u;   /* li r4,4 */
    cpu->gpr[5] = 1u;   /* li r5,1 */
    cpu->gpr[6] = 3u;   /* li r6,3 */
    cpu->lr = 0x800AC510u;
    return 0x80617D50u;
}

u32 tls_native_fn_800AC510(CPUState* cpu) {
    goto label_800AC510;   /* the region is a graph: enter at the row's pc */
label_800AC510:;
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[13] + (u32)(s32)-26392);   /* lwz r3,-26392(r13) */
label_800AC514:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[3] + (u32)(s32)888);   /* lwz r0,888(r3) */
label_800AC518:;
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 0 */
label_800AC51C:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_800AC5DC;   /* 12, 2, 0x800AC5DC */
label_800AC520:;
    cpu->gpr[0] = cpu->gpr[31] ^ 0x80000000u;   /* xoris r0, r31, 0x8000 */
label_800AC524:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)156, cpu->gpr[0]);   /* stw r0,156(r1) */
label_800AC528:;
    cpu->gpr[0] = cpu->gpr[30] ^ 0x80000000u;   /* xoris r0, r30, 0x8000 */
label_800AC52C:;
    cpu->fpr[1] = (f64)tls_ldf32(cpu, cpu->gpr[2] + (u32)(s32)-30724);   /* lfs f1,-30724(r2) */
    cpu->ps1[1] = cpu->fpr[1];   /* lfs writes the paired-single half too */
label_800AC530:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)148, cpu->gpr[0]);   /* stw r0,148(r1) */
label_800AC534:;
    cpu->gpr[5] = 0x807C0000u;   /* lis r5,-32644 */
label_800AC538:;
    cpu->fpr[4] = tls_ldf64(cpu, cpu->gpr[29] + (u32)(s32)11184);   /* lfd f4,11184(r29) */
label_800AC53C:;
    cpu->fpr[2] = cpu->fpr[1];   /* fmr f2, f1 */
label_800AC540:;
    cpu->fpr[3] = tls_ldf64(cpu, cpu->gpr[1] + (u32)(s32)152);   /* lfd f3,152(r1) */
label_800AC544:;
    cpu->gpr[5] = cpu->gpr[5] + 29760u;   /* addi r5,r5,29760 */
label_800AC548:;
    cpu->fpr[0] = tls_ldf64(cpu, cpu->gpr[1] + (u32)(s32)144);   /* lfd f0,144(r1) */
label_800AC54C:;
    cpu->gpr[4] = 4294967295u;   /* li r4,-1 */
label_800AC550:;
    ppc_fsubs(cpu, 3u, 3u, 4u);   /* fsubs f3, f3, f4 */
label_800AC554:;
    ppc_fsubs(cpu, 0u, 0u, 4u);   /* fsubs f0, f0, f4 */
label_800AC558:;
    cpu->fpr[5] = (f64)tls_ldf32(cpu, cpu->gpr[2] + (u32)(s32)-30736);   /* lfs f5,-30736(r2) */
    cpu->ps1[5] = cpu->fpr[5];   /* lfs writes the paired-single half too */
label_800AC55C:;
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[13] + (u32)(s32)-26640);   /* lwz r3,-26640(r13) */
label_800AC560:;
    cpu->gpr[6] = 0u;   /* li r6,0 */
label_800AC564:;
    ppc_fdivs(cpu, 4u, 3u, 5u);   /* fdivs f4, f3, f5 */
label_800AC568:;
    cpu->fpr[3] = (f64)tls_ldf32(cpu, cpu->gpr[2] + (u32)(s32)-30760);   /* lfs f3,-30760(r2) */
    cpu->ps1[3] = cpu->fpr[3];   /* lfs writes the paired-single half too */
label_800AC56C:;
    ppc_fdivs(cpu, 5u, 0u, 5u);   /* fdivs f5, f0, f5 */
label_800AC570:;
    cpu->lr = 0x800AC574u;   /* continuation of the call at 800AC570 */
    return 0x8005DF90u;
label_800AC5DC:;
    cpu->gpr[11] = cpu->gpr[1] + 240u;   /* addi r11,r1,240 */
label_800AC5E0:;
    cpu->lr = 0x800AC5E4u;   /* continuation of the call at 800AC5E0 */
    return 0x80695EDCu;
}

u32 tls_native_fn_800AC574(CPUState* cpu) {
    cpu->gpr[3] = cpu->gpr[30] ^ 0x80000000u;   /* xoris r3, r30, 0x8000 */
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)156, cpu->gpr[3]);   /* stw r3,156(r1) */
    cpu->gpr[0] = cpu->gpr[31] ^ 0x80000000u;   /* xoris r0, r31, 0x8000 */
    cpu->gpr[5] = 0x807C0000u;   /* lis r5,-32644 */
    cpu->fpr[0] = tls_ldf64(cpu, cpu->gpr[1] + (u32)(s32)152);   /* lfd f0,152(r1) */
    cpu->gpr[5] = cpu->gpr[5] + 29712u;   /* addi r5,r5,29712 */
    cpu->fpr[8] = tls_ldf64(cpu, cpu->gpr[29] + (u32)(s32)11184);   /* lfd f8,11184(r29) */
    cpu->gpr[4] = 4294967295u;   /* li r4,-1 */
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)148, cpu->gpr[0]);   /* stw r0,148(r1) */
    cpu->gpr[6] = 0u;   /* li r6,0 */
    ppc_fsubs(cpu, 1u, 0u, 8u);   /* fsubs f1, f0, f8 */
    cpu->fpr[7] = (f64)tls_ldf32(cpu, cpu->gpr[2] + (u32)(s32)-30736);   /* lfs f7,-30736(r2) */
    cpu->ps1[7] = cpu->fpr[7];   /* lfs writes the paired-single half too */
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)156, cpu->gpr[3]);   /* stw r3,156(r1) */
    cpu->fpr[2] = tls_ldf64(cpu, cpu->gpr[1] + (u32)(s32)144);   /* lfd f2,144(r1) */
    ppc_fdivs(cpu, 6u, 1u, 7u);   /* fdivs f6, f1, f7 */
    cpu->fpr[0] = tls_ldf64(cpu, cpu->gpr[1] + (u32)(s32)152);   /* lfd f0,152(r1) */
    cpu->fpr[5] = (f64)tls_ldf32(cpu, cpu->gpr[2] + (u32)(s32)-30720);   /* lfs f5,-30720(r2) */
    cpu->ps1[5] = cpu->fpr[5];   /* lfs writes the paired-single half too */
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[13] + (u32)(s32)-26640);   /* lwz r3,-26640(r13) */
    cpu->fpr[1] = (f64)tls_ldf32(cpu, cpu->gpr[2] + (u32)(s32)-30724);   /* lfs f1,-30724(r2) */
    cpu->ps1[1] = cpu->fpr[1];   /* lfs writes the paired-single half too */
    cpu->fpr[3] = (f64)tls_ldf32(cpu, cpu->gpr[2] + (u32)(s32)-30760);   /* lfs f3,-30760(r2) */
    cpu->ps1[3] = cpu->fpr[3];   /* lfs writes the paired-single half too */
    ppc_fsubs(cpu, 4u, 2u, 8u);   /* fsubs f4, f2, f8 */
    ppc_fsubs(cpu, 0u, 0u, 8u);   /* fsubs f0, f0, f8 */
    ppc_fadds(cpu, 2u, 5u, 6u);   /* fadds f2, f5, f6 */
    ppc_fdivs(cpu, 4u, 4u, 7u);   /* fdivs f4, f4, f7 */
    ppc_fdivs(cpu, 5u, 0u, 7u);   /* fdivs f5, f0, f7 */
    cpu->lr = 0x800AC5DCu;
    return 0x8005DFC8u;
}

u32 tls_native_fn_800AC5DC(CPUState* cpu) {
    cpu->gpr[11] = cpu->gpr[1] + 240u;   /* addi r11,r1,240 */
    cpu->lr = 0x800AC5E4u;
    return 0x80695EDCu;
}

u32 tls_native_fn_800AC5E4(CPUState* cpu) {
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)244);   /* lwz r0,244(r1) */
    cpu->lr = cpu->gpr[0];   /* mtlr r0 */
    cpu->gpr[1] = cpu->gpr[1] + 240u;   /* addi r1,r1,240 */
    return cpu->lr;   /* blr */
}
