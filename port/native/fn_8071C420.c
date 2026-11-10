/* Port of fn_8071C420 (0x8071C420, 132 B, game_net_sdk_060.c) - a three-piece split whose FLOAT
 * argument is also a saved non-volatile register (f31), so the frame carries an f64.
 *
 *   PIECE 0  0x8071C420  frame; save lr, f31 (stfd), r31, r30; r31 = arg4, r30 = arg3;
 *                        f31 = f1 (the f32 argument);                bl 0x805F1E80
 *   PIECE 1  0x8071C448  walk up to *(self+2060) slots of 56 bytes, storing f31 as a SINGLE into
 *                        slot+2952 while the bit mask `mask` (r31) has its low bit set; `mask >>= 1`
 *                        after every slot and the walk stops early when the mask empties.
 *                                                                    bl 0x805F1EC0
 *   PIECE 2  0x8071C488  lwz lr / lfd f31 / lwz r31 / lwz r30 / drop the frame / blr
 *
 * TWO DETAILS. The count at +2060 is re-read EVERY pass (`lwz r0,2060(r30)` is inside the loop), and
 * the mask test comes AFTER the shift, so a mask of 1 stores one slot and then stops. The store is
 * `stfs`, not `stfd`: the f64 register is narrowed to a single, which is what the frame slot at +24
 * does NOT do (that one is a full 8-byte f64 save of the CALLER's f31).
 *
 * 5c.46 AP-DG: THE LAST PIECE IS A `ret:36` ROW NOW, and that is the only thing that changed since
 * AP-CS held this body. 0x8071C488 is a RETURNING piece - it restores the CALLER's lr from [r1+36]
 * with `lwz r0,36(r1)` / `mtlr r0` and ends in `blr` - so its target is data-dependent and, when the
 * caller lives in the piece's own 16 KiB chunk, the oracle used to chain into the caller and report a
 * wander as pc_end (AP-CS 5: MISMATCH-PC native=8071CCF0 oracle=805F1E80, guard=5). AP-DF's
 * tls_native_probe_piece_return() replaces that frame slot with the oracle sentinel for the duration
 * of the original's run, so the original's own `blr` leaves every chunk and the run stops at the
 * piece's return - no assumption, and the check is the piece's own return pc.
 *
 * HAND-WRITTEN, not emitted: piece 1 is a LOOP (the emitter's table has no branch chain), so this file
 * must never be rewritten by tools/port_emit_batch.py - which is why that tool now refuses to overwrite
 * a body whose header it does not recognise (AP-DG 6, measured: a batch run re-emitted this file down
 * to two of its three functions and dropped the loop).
 */
// PORT-ROW: 0x8071C420  tls_native_fn_8071C420  pc  u32,u32,f32  0x805F1E80  0x8071C448
// PORT-ROW: 0x8071C448  tls_native_fn_8071C448  pc  none  0x805F1EC0  0x8071C488
// PORT-ROW: 0x8071C488  tls_native_fn_8071C488  pc  none  ret:36
#include "cpu/cpu.h"
#include <string.h>

static u64 tls_f64_bits(f64 v) { u64 b; memcpy(&b, &v, sizeof(b)); return b; }
static u32 tls_f32_bits(f32 v) { u32 b; memcpy(&b, &v, sizeof(b)); return b; }

/* `cmpw`/`cmpwi`'s CR0, exactly as emitter.c inlines it (signed LT/GT/EQ plus SO from XER bit 0). */
static void tls_cr0_cmpi(CPUState* cpu, s32 a, s32 b) {
    u32 bits = 0;
    if (a < b) bits |= 0x8u;
    if (a > b) bits |= 0x4u;
    if (a == b) bits |= 0x2u;
    bits |= (cpu->xer >> 31) & 1u;
    cpu->cr = (cpu->cr & ~(0xFu << 28)) | (bits << 28);
}

u32 tls_native_fn_8071C420(CPUState* cpu, u32 a, u32 b, f32 f1) {
    const u32 entry_sp = cpu->gpr[1];
    const u32 frame = entry_sp - 32u;
    mem_write32(cpu, frame, entry_sp);                  /* stwu r1,-32(r1) */
    cpu->gpr[1] = frame;
    mem_write32(cpu, frame + 36u, cpu->lr);             /* stw r0,36(r1) */
    ppc_fp_available_inline(cpu, 0x8071C42C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    mem_write64(cpu, frame + 24u, tls_f64_bits(cpu->fpr[31]));   /* stfd f31,24(r1) */
    ppc_fp_available_inline(cpu, 0x8071C430);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[31] = (f64)f1;                             /* fmr f31,f1 */
    mem_write32(cpu, frame + 20u, cpu->gpr[31]);        /* stw r31,20(r1) */
    cpu->gpr[31] = b;                                   /* or r31,r4,r4 */
    mem_write32(cpu, frame + 16u, cpu->gpr[30]);        /* stw r30,16(r1) */
    cpu->gpr[30] = a;                                   /* or r30,r3,r3 */
    cpu->lr = 0x8071C448u;
    return 0x805F1E80u;                                 /* bl 0x805F1E80 */
}

/* 5c.46 AP-DV: THE WALK RUNS IN THE GUEST'S OWN REGISTERS. `mask` was a C copy of r31 and `base`/`i`
 * were locals, so r4 (the slot pointer), r5 (the slot index) and r31 (the shifting mask) never
 * reached the guest - the register comparison reported first=gpr4 with native=1,2,4,8,... (the
 * caller's mask, i.e. the value r4 held on entry, never overwritten) against the original's
 * base pointer. Every compare's CR0 is written too, including the RECORD FORM `rlwinm. r0,r31,0,31,31`
 * at 0x8071C458 and the two exit tests, so the exit CR0 is the last compare on the path taken
 * (AP-DU section 3). The loop, the re-read count and the `stfs` narrowing are unchanged. */
u32 tls_native_fn_8071C448(CPUState* cpu) {
    const u32 stored = tls_f32_bits((f32)cpu->fpr[31]); /* stfs f31 narrows to a single */

    cpu->gpr[4] = cpu->gpr[30];                         /* or r4,r30,r30 */
    cpu->gpr[5] = 0u;                                   /* li r5,0 */
    for (;;) {
        cpu->gpr[0] = mem_read32(cpu, cpu->gpr[30] + 2060u);   /* lwz r0,2060(r30) */
        tls_cr0_cmpi(cpu, (s32)cpu->gpr[5], (s32)cpu->gpr[0]); /* cmpw r5,r0 */
        if ((s32)cpu->gpr[5] >= (s32)cpu->gpr[0]) break;       /* bc 4,0 -> 0x8071C484 */
        tls_cr0_cmpi(cpu, (s32)cpu->gpr[31], 0);               /* cmpwi r31,0 */
        if ((s32)cpu->gpr[31] == 0) break;                     /* bc 4,2 -> 0x8071C484 */
        cpu->gpr[0] = cpu->gpr[31] & 1u;                       /* rlwinm. r0,r31,0,31,31 */
        tls_cr0_cmpi(cpu, (s32)cpu->gpr[0], 0);                /* its record form's CR0 */
        if ((cpu->gpr[31] & 1u) != 0u)                         /* bc 12,2 -> skip the store */
            mem_write32(cpu, cpu->gpr[4] + 2952u, stored);     /* stfs f31,2952(r4) */
        cpu->gpr[31] = (cpu->gpr[31] >> 1) & 0x7FFFFFFFu;      /* rlwinm r31,r31,31,1,31 */
        cpu->gpr[4] += 56u;                                    /* addi r4,r4,56 */
        cpu->gpr[5] += 1u;                                     /* addi r5,r5,1 */
    }

    cpu->lr = 0x8071C488u;
    return 0x805F1EC0u;                                 /* bl 0x805F1EC0 */
}

u32 tls_native_fn_8071C488(CPUState* cpu) {
    const u32 frame = cpu->gpr[1];
    const u64 f31_bits = mem_read64(cpu, frame + 24u);   /* lfd f31,24(r1) */
    cpu->lr = mem_read32(cpu, frame + 36u);             /* lwz r0,36(r1); mtlr r0 */
    memcpy(&cpu->fpr[31], &f31_bits, sizeof(f64));
    cpu->gpr[31] = mem_read32(cpu, frame + 20u);        /* lwz r31,20(r1) */
    cpu->gpr[30] = mem_read32(cpu, frame + 16u);        /* lwz r30,16(r1) */
    cpu->gpr[1] = frame + 32u;                          /* addi r1,r1,32 */
    return cpu->lr;                                     /* blr */
}
