/* Port of fn_800CE6E0 (0x800CE6E0, 708 B, game_light.c) - THIRTEEN of its twenty pieces: the flat
 * prologue-and-handovers half of a light/environment setup routine, plus the epilogue pair. The
 * seven pieces the body does NOT take (9, 10, 11, 12, 14, 15, 17) are the ones whose branches leave
 * them into a path containing a DIFFERENT call - the multi-exit class AP-CT §4 named - and a piece
 * with no row is not a hole: the row before it hands over a pc, and a pc with no row simply runs the
 * recompiled code (which then sets the registers the next migrated piece reads).
 *
 *   PIECE 0   0x800CE6E0  frame 48; save lr; r11 = r1+48;            bl _savegpr_25
 *   PIECE 1   0x800CE6F4  r29 = self; r3 = *(r13-26672); r4 = *(u32*)(self+10768);  bl 0x800499F4
 *   PIECE 2   0x800CE704  r3 = *(r13-26672); f1 = lfs 10772(self);   bl 0x80049AAC
 *   PIECE 3   0x800CE710  r3 = *(r13-26672); r4 = *(u32*)(self+13500); bl 0x8004A388
 *   PIECE 4   0x800CE71C  f1 = lfs 13476(self); r3 = self+10632;     bl 0x80715D70
 *   PIECE 5   0x800CE728  f1 = lfs 13480(self); r3 = self+10632;     bl 0x80715D80
 *   PIECE 6   0x800CE734  f1 = lfs 13484(self); r3 = self+10632;     bl 0x80715D60
 *   PIECE 7   0x800CE740  r25 = self+4; r26 = 0; r3 = r25;           bl 0x800C82FC
 *   PIECE 8   0x800CE750  r3 = r25;                                  bl 0x800C8278
 *   (9-12 are the 32-entry table loop; 14-15/17 the trim loop - refused, see the header)
 *   PIECE 13  0x800CE82C  r5 = r3 (the trim's answer) + 1; r3 = r25; r4 = r27;  bl 0x800062F8
 *   PIECE 16  0x800CE8FC  the same shape on the second list: r3 = r26;           bl 0x800062F8
 *   PIECE 18  0x800CE98C  r11 = r1+48;                               bl _restgpr_25
 *   PIECE 19  0x800CE994  lwz lr / addi r1 / blr
 *
 * `r13` is the small-data base here (the project reads it through cpu->gpr[13], never as an assumed
 * address), and the three `lfs` arguments are singles promoted to the FPR's double form, so they go
 * to cpu->fpr[1] as (f64)value - the callee's chunk converts back exactly as the reference did.
 * No clean piece stores to guest memory except piece 0's prologue (an ENTRY piece, whose frame is
 * below sp_entry and therefore outside the store comparison), so there is no frame to reproduce.
 */
// PORT-ROW: 0x800CE6E0  tls_native_fn_800CE6E0  pc  none  0x80695EA4  0x800CE6F4
// PORT-ROW: 0x800CE6F4  tls_native_fn_800CE6F4  pc  none  0x800499F4  0x800CE704
// PORT-ROW: 0x800CE704  tls_native_fn_800CE704  pc  none  0x80049AAC  0x800CE710
// PORT-ROW: 0x800CE710  tls_native_fn_800CE710  pc  none  0x8004A388  0x800CE71C
// PORT-ROW: 0x800CE71C  tls_native_fn_800CE71C  pc  none  0x80715D70  0x800CE728
// PORT-ROW: 0x800CE728  tls_native_fn_800CE728  pc  none  0x80715D80  0x800CE734
// PORT-ROW: 0x800CE734  tls_native_fn_800CE734  pc  none  0x80715D60  0x800CE740
// PORT-ROW: 0x800CE740  tls_native_fn_800CE740  pc  none  0x800C82FC  0x800CE750
// PORT-ROW: 0x800CE750  tls_native_fn_800CE750  pc  none  0x800C8278  0x800CE758
// PORT-ROW: 0x800CE82C  tls_native_fn_800CE82C  pc  none  0x800062F8  0x800CE840
// PORT-ROW: 0x800CE8FC  tls_native_fn_800CE8FC  pc  none  0x800062F8  0x800CE910
// PORT-ROW: 0x800CE98C  tls_native_fn_800CE98C  pc  none  0x80695EF0  0x800CE994
// PORT-ROW: 0x800CE994  tls_native_fn_800CE994  pc  none
#include <string.h>
#include "cpu/cpu.h"

static f32 tls_f32_of(u32 bits) { f32 v; memcpy(&v, &bits, sizeof(v)); return v; }
static f32 tls_ldf32(CPUState* cpu, u32 ea) { return tls_f32_of(mem_read32(cpu, ea)); }   /* lfs */

u32 tls_native_fn_800CE6E0(CPUState* cpu) {
    const u32 entry_sp = cpu->gpr[1];
    const u32 frame = entry_sp - 48u;
    mem_write32(cpu, frame, entry_sp);                  /* stwu r1,-48(r1) */
    cpu->gpr[1] = frame;
    mem_write32(cpu, frame + 52u, cpu->lr);             /* stw r0,52(r1) */
    cpu->gpr[11] = frame + 48u;                         /* addi r11,r1,48 */
    cpu->lr = 0x800CE6F4u;
    return 0x80695EA4u;                                 /* bl _savegpr_25 */
}

u32 tls_native_fn_800CE6F4(CPUState* cpu) {
    const u32 self = cpu->gpr[3];
    cpu->gpr[29] = self;                                /* or r29,r3,r3 */
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[13] - 26672u);   /* lwz r3,-26672(r13) */
    cpu->gpr[4] = mem_read32(cpu, self + 10768u);       /* lwz r4,10768(r29) */
    cpu->lr = 0x800CE704u;
    return 0x800499F4u;
}

u32 tls_native_fn_800CE704(CPUState* cpu) {
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[13] - 26672u);   /* lwz r3,-26672(r13) */
    cpu->fpr[1] = (f64)tls_ldf32(cpu, cpu->gpr[29] + 10772u);   /* lfs f1,10772(r29) */
    cpu->ps1[1] = cpu->fpr[1];   /* lfs writes the paired-single half too */
    cpu->lr = 0x800CE710u;
    return 0x80049AACu;
}

u32 tls_native_fn_800CE710(CPUState* cpu) {
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[13] - 26672u);   /* lwz r3,-26672(r13) */
    cpu->gpr[4] = mem_read32(cpu, cpu->gpr[29] + 13500u);   /* lwz r4,13500(r29) */
    cpu->lr = 0x800CE71Cu;
    return 0x8004A388u;
}

u32 tls_native_fn_800CE71C(CPUState* cpu) {
    cpu->fpr[1] = (f64)tls_ldf32(cpu, cpu->gpr[29] + 13476u);   /* lfs f1,13476(r29) */
    cpu->ps1[1] = cpu->fpr[1];   /* lfs writes the paired-single half too */
    cpu->gpr[3] = cpu->gpr[29] + 10632u;                /* addi r3,r29,10632 */
    cpu->lr = 0x800CE728u;
    return 0x80715D70u;
}

u32 tls_native_fn_800CE728(CPUState* cpu) {
    cpu->fpr[1] = (f64)tls_ldf32(cpu, cpu->gpr[29] + 13480u);   /* lfs f1,13480(r29) */
    cpu->ps1[1] = cpu->fpr[1];   /* lfs writes the paired-single half too */
    cpu->gpr[3] = cpu->gpr[29] + 10632u;                /* addi r3,r29,10632 */
    cpu->lr = 0x800CE734u;
    return 0x80715D80u;
}

u32 tls_native_fn_800CE734(CPUState* cpu) {
    cpu->fpr[1] = (f64)tls_ldf32(cpu, cpu->gpr[29] + 13484u);   /* lfs f1,13484(r29) */
    cpu->ps1[1] = cpu->fpr[1];   /* lfs writes the paired-single half too */
    cpu->gpr[3] = cpu->gpr[29] + 10632u;                /* addi r3,r29,10632 */
    cpu->lr = 0x800CE740u;
    return 0x80715D60u;
}

u32 tls_native_fn_800CE740(CPUState* cpu) {
    cpu->gpr[25] = cpu->gpr[29] + 4u;                   /* addi r25,r29,4 */
    cpu->gpr[26] = 0u;                                  /* li r26,0 */
    cpu->gpr[3] = cpu->gpr[25];                         /* or r3,r25,r25 */
    cpu->lr = 0x800CE750u;
    return 0x800C82FCu;
}

u32 tls_native_fn_800CE750(CPUState* cpu) {
    cpu->gpr[3] = cpu->gpr[25];                         /* or r3,r25,r25 */
    cpu->lr = 0x800CE758u;
    return 0x800C8278u;
}

u32 tls_native_fn_800CE82C(CPUState* cpu) {
    cpu->gpr[5] = cpu->gpr[3] + 1u;                     /* or r5,r3,r3 ; addi r5,r5,1 */
    cpu->gpr[3] = cpu->gpr[25];                         /* or r3,r25,r25 */
    cpu->gpr[4] = cpu->gpr[27];                         /* or r4,r27,r27 */
    cpu->lr = 0x800CE840u;
    return 0x800062F8u;
}

u32 tls_native_fn_800CE8FC(CPUState* cpu) {
    cpu->gpr[5] = cpu->gpr[3] + 1u;                     /* or r5,r3,r3 ; addi r5,r5,1 */
    cpu->gpr[3] = cpu->gpr[26];                         /* or r3,r26,r26 */
    cpu->gpr[4] = cpu->gpr[27];                         /* or r4,r27,r27 */
    cpu->lr = 0x800CE910u;
    return 0x800062F8u;
}

u32 tls_native_fn_800CE98C(CPUState* cpu) {
    cpu->gpr[11] = cpu->gpr[1] + 48u;                   /* addi r11,r1,48 */
    cpu->lr = 0x800CE994u;
    return 0x80695EF0u;                                 /* bl _restgpr_25 */
}

u32 tls_native_fn_800CE994(CPUState* cpu) {
    const u32 frame = cpu->gpr[1];
    cpu->lr = mem_read32(cpu, frame + 52u);             /* lwz r0,52(r1); mtlr r0 */
    cpu->gpr[1] = frame + 48u;                          /* addi r1,r1,48 */
    return cpu->lr;                                     /* blr */
}
