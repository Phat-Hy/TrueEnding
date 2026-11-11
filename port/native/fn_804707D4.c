/* Port of fn_804707D4 (0x804707D4, 216 B, game_boss_cocoon_spin.c) - the pointer-alignment
 * fix-up: it pads a cursor and then up to nine sub-table pointers so that (base + p) stays 4-byte
 * aligned. 67 instructions, one loop, no calls.
 *
 * WHAT IT DOES, read off the assembly (src/game_boss_cocoon_spin.c:189):
 *
 *   p = *(u32*)(self + 0x10);                    lwz r4, 0x10(r5)
 *   if (p == 0)                                  cmpwi r4, 0 ; bne
 *       aligned = 0;
 *   else {
 *       pad = ((*(u32*)r3 + p) & 3);             lwz r6, 0(r3) ; add ; clrlwi. 30
 *       if (pad != 0) p += 4 - pad;              subfic r0, r0, 4 ; add
 *       aligned = *(u32*)r3 + p;                 add r7, r6, r4
 *   }
 *   flags = *(u32*)(self + 0x18);                lwz r8, 0x18(r5)
 *   *(u32*)(self + 0x10) = aligned;              the two header stores, in this order
 *   *(u32*)(self + 0x1C) = self + 0x20;          the sub-table array is inline at +0x20
 *   n = 0;  if (flags & 1) n = 3;                li r9,0 / slw 1,0 / and. / li r9,3
 *           if (flags & 2) n += 3;               slw 1,1
 *           if (flags & 4) n += 3;               slw 1,2
 *   for (i = 0; i < n; i++) {                    mtctr r9 ; cmpwi r9,0 ; blelr ; bdnz
 *       sub = *(u32*)(self + 0x1C) + i*0x0C;     r0 = *(u32*)(r5+0x1c) reloaded; r4 += 0xc
 *       q = *(u32*)(sub + 8);
 *       if (q == 0) q_aligned = 0;
 *       else {
 *           pad = ((*(u32*)r3 + q) & 3);
 *           if (pad != 0) q += 4 - pad;
 *           q_aligned = *(u32*)r3 + q;
 *       }
 *       *(u32*)(sub + 8) = q_aligned;
 *   }
 *
 * So *(u32*)r3 is the block base the pointers are relative to, `p` is a running cursor, the flags at
 * self+0x18 select three optional sub-tables of 0x0C bytes each (count = 3 * popcount(flags & 7)),
 * and every pointer is snapped so that base+pointer is a multiple of 4. A zero pointer stays zero
 * rather than becoming base+0, which is why the zero test is in both halves.
 *
 * ARGS: r3 the base/alignment object, r5 the structure. r4 is NOT read (it is written at `lwz r4, 0x10(r5)` before any use), but the case generator passes integer argument k from gpr[3+k], so it still has to be DECLARED: the body takes (r3, r4 unused, r5) to keep the positions right. r6..r9 are all written before they are read.
 * RET: void - r3 is never written (the `blelr` path and the tail both leave it alone).
 */
// PORT-ROW: 0x804707D4  tls_native_fn_804707D4  void  u32,u32,u32
#include "cpu/cpu.h"
#include "tls_native_cr.h"

/* The original's align-up: pad = (base + p) & 3, and if pad != 0, p += 4 - pad. */
static u32 tls_align_ptr(u32 base, u32 p) {
    const u32 pad = (base + p) & 3u;
    if (pad != 0u)
        p += 4u - pad;
    return base + p;
}

/* 5c.46 AP-ET: the guest's alignment step is `add r0,r6,r4 ; rlwinm. r0,r0,0,30,31`, a
 * RECORD form: its result is `(base + p) & 3` and CR0 comes from that result vs 0. Both
 * call sites in the body are that same instruction, so one wrapper writes both. */
static u32 tls_align_ptr_cr(CPUState* cpu, u32 base, u32 p) {
    tls_cr0_s32(cpu, (s32)((base + p) & 3u), 0);   /* rlwinm. r0, r0, 0, 30, 31 */
    return tls_align_ptr(base, p);
}

void tls_native_fn_804707D4(CPUState* cpu, u32 aligner, u32 unused_r4, u32 self) {
    u32 p = mem_read32(cpu, self + 0x10u);
    u32 aligned = 0u;
    tls_cr0_s32(cpu, (s32)p, 0);                              /* cmpwi r4, 0 ; bne */
    if (p != 0u)
        aligned = tls_align_ptr_cr(cpu, mem_read32(cpu, aligner), p); /* lwz r6, 0(r3) */

    const u32 flags = mem_read32(cpu, self + 0x18u); /* lwz r8, 0x18(r5) */

    mem_write32(cpu, self + 0x10u, aligned); /* stw r7, 0x10(r5) */
    s32 n = 0;                               /* li r9, 0 */
    tls_cr0_s32(cpu, (s32)(flags & 1u), 0); /* slw 1,0 ; and. */
    if ((flags & 1u) != 0u)
        n = 3;
    mem_write32(cpu, self + 0x1Cu, self + 0x20u); /* stw r6, 0x1c(r5) */
    tls_cr0_s32(cpu, (s32)(flags & 2u), 0);     /* slw 1,1 ; and. */
    if ((flags & 2u) != 0u)
        n += 3;
    tls_cr0_s32(cpu, (s32)(flags & 4u), 0);   /* slw 1,2 ; and. */
    if ((flags & 4u) != 0u)
        n += 3;

    tls_cr0_s32(cpu, n, 0);   /* cmpwi r9, 0 ; blelr */
    if (n <= 0)
        return;

    u32 off = 0u; /* li r4, 0 ; addi r4, r4, 0xc */
    do {
        const u32 base = mem_read32(cpu, self + 0x1Cu); /* reloaded every pass */
        const u32 sub = base + off;
        const u32 q = mem_read32(cpu, sub + 0x8u);
        u32 out = 0u; /* li r0, 0 */
        tls_cr0_s32(cpu, (s32)q, 0);              /* cmpwi r6, 0 */
        if (q != 0u)
            out = tls_align_ptr_cr(cpu, mem_read32(cpu, aligner), q); /* lwz r7, 0(r3) */
        mem_write32(cpu, sub + 0x8u, out);
        off += 0xCu;
    } while (--n != 0);
}

