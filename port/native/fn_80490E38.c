/* Port of fn_80490E38 (0x80490E38, 104 B, game_coliseum_enemy.c) - a counter bump with a CALL on one
 * path, and the first case that exercises the planner's MERGE hazard: the `beq` lands EXACTLY on the
 * call's continuation pc, so PIECE 0 must run the epilogue itself for that path.
 *
 *     frame; save r31; r31 = self
 *     w  = *(u32*)(self + 0x88)                      lwz r0,136(r3)
 *     lo = w & 0xFFFF                                rlwinm r4,r0,0,16,31
 *     hi = (w >> 16) & 0x7FFF                        rlwinm r0,r0,16,17,31
 *     s  = lo + hi                                   add r4,r4,r0
 *     a  = (s & 7) << 29                             rlwinm r0,r4,29,0,2
 *     b  = (s >> 31) & 1                             rlwinm r4,r4,1,31,31
 *     t  = ((a - b) << 3) + b                        subf / rlwinm / add.
 *     if (t != 0) goto 0x80490E78                    bc 4,2  <-- THE MERGE
 *     bl 0x8009EB20                                  (the call; it returns to 0x80490E78)
 *     0x80490E78:  r3 = (w >> 16) & 0x7FFF           lwz r4,136(r31) / rlwinm r3,r4,16,17,31
 *                  *(u32*)(self+0x88) = w with bits 1..15 = (r3 + 1)   rlwimi r4,r0,16,1,15
 *                  r31 = lr-from-frame; mtlr; drop frame; blr
 *
 * WHY PIECE 0 RUNS THE EPILOGUE. The branch at 0x80490E70 targets 0x80490E78, which is PIECE 1's
 * entry. The original's `goto` ran it INSIDE the same block. A body that instead returned that pc
 * would make the chassis dispatch piece 1 as an extra block - and the ORACLE's run for piece 0
 * followed the same goto and charged nothing - so the frame would be cut one block early per call on
 * that path. `tools/port_split_bl.py --plan 0x80490E38` prints this as `BRANCH … MERGE`. The body
 * therefore reproduces the epilogue inline on the skip path (the duplicated code is deliberate), and
 * only the CALL path hands 0x8009EB20 to the chassis.
 *
 * The counter is the HIGH 15 bits of the word at +0x88 (a saturating-ish tick), and the returned
 * value is the OLD counter - not the new one.
 */
// PORT-ROW: 0x80490E38  tls_native_fn_80490E38  pc  u32  0x8009EB20  0x80490E78
// PORT-ROW: 0x80490E78  tls_native_fn_80490E78  pc  none
#include "cpu/cpu.h"

/* `rlwinm rD,rS,SH,0,31` is a ROTATE, not a shift: the mask spans the whole word, so the bits that
 * leave on the left come back on the right. Writing `<< 3` here instead of rotl() is exactly the bug
 * the gate caught on this row (`MISMATCH-PC native=8009EB20 oracle=8049AACC`, plus a MISSING store):
 * for `(sum & 7) >= 4` the rotl keeps bits the shift discards and the branch flips. */
static u32 tls_rotl32(u32 v, u32 sh) {
    sh &= 31u;
    return sh ? ((v << sh) | (v >> (32u - sh))) : v;
}

/* 5c.46 AP-DT: THE REGISTERS THE FOLD DROPPED, and the CR0 of the record form. The register
 * comparison reported **gpr4 on 277 113 calls of this row and 34 641 of 0x80490E78** - the body
 * computes the intermediate `b` and the new counter word `nw` as locals and never writes the register
 * the original had them in:
 *
 *   `rlwinm r4,r4,1,31,31` leaves **r4 = b** on the CALL path (t == 0), which is the state handed
 *   over at `bl 0x8009EB20`; and `lwz r4,136(r31)` + `rlwimi r4,r0,16,1,15` leave **r4 = nw** on the
 *   MERGE path and at PIECE 1's `blr`. `add. r0,r0,r4` is a RECORD FORM: it writes CR0 from t, and
 *   `bc 4,2` tests it. Both are reproduced the way the chunk inlines them (`emit_compare_s32`:
 *   LT/GT/EQ bits plus SO from XER bit 0). */
static void tls_cr0_set(CPUState* cpu, u32 bits) {
    cpu->cr = (cpu->cr & ~0xF0000000u) | ((bits | (((u32)cpu->xer >> 31) & 1u)) << 28);
}
static u32 tls_cmp_bits_s32(s32 a, s32 b) {
    u32 bits = 0u;
    if (a < b) bits |= 0x8u;
    if (a > b) bits |= 0x4u;
    if (a == b) bits |= 0x2u;
    return bits;
}

u32 tls_native_fn_80490E38(CPUState* cpu, u32 self) {
    const u32 entry_sp = cpu->gpr[1];
    const u32 frame = entry_sp - 16u;
    mem_write32(cpu, frame, entry_sp);                  /* stwu r1,-16(r1) */
    cpu->gpr[1] = frame;
    mem_write32(cpu, frame + 20u, cpu->lr);             /* stw r0,20(r1) */
    mem_write32(cpu, frame + 12u, cpu->gpr[31]);        /* stw r31,12(r1) */
    cpu->gpr[31] = self;                                /* or r31,r3,r3 */

    const u32 w = mem_read32(cpu, self + 0x88u);        /* lwz r0,136(r3) */
    const u32 sum = (w & 0xFFFFu) + ((w >> 16) & 0x7FFFu);
    const u32 a = (sum & 7u) << 29;                     /* rlwinm r0,r4,29,0,2 (mask keeps 3 bits) */
    const u32 b = (sum >> 31) & 1u;                     /* rlwinm r4,r4,1,31,31 */
    cpu->gpr[4] = b;                                    /* r4 = b on the CALL path (AP-DT) */
    const u32 t = (u32)(tls_rotl32(a - b, 3u) + b);     /* rlwinm r0,r0,3,0,31 (ROTATE) / add. */
    tls_cr0_set(cpu, tls_cmp_bits_s32((s32)t, 0));      /* add. is a record form: CR0 = t (AP-DT) */

    if (t != 0u) {
        /* THE MERGE PATH: run PIECE 1's epilogue here, in this block (see the note above). */
        const u32 old = (w >> 16) & 0x7FFFu;            /* rlwinm r3,r4,16,17,31 */
        const u32 nw = (w & 0x8000FFFFu) | (((old + 1u) & 0x7FFFu) << 16);
        mem_write32(cpu, self + 0x88u, nw);             /* stw r4,136(r31) */
        cpu->gpr[3] = old;
        cpu->gpr[4] = nw;                               /* lwz r4,136(r31); rlwimi (AP-DT) */
        cpu->gpr[31] = mem_read32(cpu, frame + 12u);    /* lwz r31,12(r1) */
        cpu->lr = mem_read32(cpu, frame + 20u);         /* lwz r0,20(r1); mtlr r0 */
        cpu->gpr[1] = frame + 16u;                      /* addi r1,r1,16 */
        return cpu->lr;
    }

    cpu->lr = 0x80490E78u;                              /* the continuation the callee returns to */
    return 0x8009EB20u;                                 /* bl 0x8009EB20 */
}

/* PIECE 1 - 0x80490E78: the call path's continuation. Re-reads the word (the callee may have changed
 * it), bumps the 15-bit counter, restores r31 + lr from the frame, and returns the caller's lr.
 * r3 carries the OLD counter back to the caller. */
u32 tls_native_fn_80490E78(CPUState* cpu) {
    const u32 frame = cpu->gpr[1];
    const u32 self = cpu->gpr[31];                      /* r31, set by piece 0 */
    const u32 w = mem_read32(cpu, self + 0x88u);        /* lwz r4,136(r31) */
    const u32 old = (w >> 16) & 0x7FFFu;                /* rlwinm r3,r4,16,17,31 */
    const u32 nw = (w & 0x8000FFFFu) | (((old + 1u) & 0x7FFFu) << 16);   /* rlwimi r4,r0,16,1,15 */
    mem_write32(cpu, self + 0x88u, nw);                 /* stw r4,136(r31) */
    cpu->gpr[3] = old;
    cpu->gpr[4] = nw;                                   /* rlwimi leaves r4 = the new word (AP-DT) */
    cpu->gpr[31] = mem_read32(cpu, frame + 12u);        /* lwz r31,12(r1) */
    cpu->lr = mem_read32(cpu, frame + 20u);             /* lwz r0,20(r1); mtlr r0 */
    cpu->gpr[1] = frame + 16u;                          /* addi r1,r1,16 */
    return cpu->lr;                                     /* blr */
}
