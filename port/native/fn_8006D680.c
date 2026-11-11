/* Port of fn_8006D680 (0x8006D680, 304 B, game_gimmick.c) - the gimmick lookup: given a key it
 * searches up to two 0x70-byte layers of a 4-element row for a table entry, writing the hit's
 * (row, index, layer) into the caller's out-struct, and returns 1 if it found one. 80
 * instructions, two nested loops plus a binary search, no calls.
 *
 * WHAT IT DOES, read off the assembly (src/game_gimmick.c:1515):
 *
 *   layer = (f1 <= *(f32*)lbl_80880A44);      fcmpo cr0,f1,f0 ; cror eq,lt,eq ; bne  (unordered or
 *   off   = layer * 0x70;                                                              greater -> 0)
 *   *(u32*)(ctx + 0x0C) = r5;                 stw r5, 0xc(r6)   (a "current slot" index)
 *   while (layer >= 0) {                      cmpwi r12, 0 ; bge
 *       for (i = 0, o = 0; i < 4; i++, o += 0x1C) {      mtctr 4 ; bdnz
 *           if (i >= 1) *(u32*)(ctx+0x0C) = 1;           cmplwi r31,1 ; stw r8
 *           slot = *(u32*)(ctx + 0x0C);                  reloaded every pass
 *           row  = self + slot*0xE0 + layer*0x70 + o;     mulli 0xE0 / mulli 0x70 / add
 *           tbl  = *(u32*)(row + 0xA98);                 null -> ABORT THE WHOLE SEARCH (147C)
 *           if (key <= *(u16*)(row + 0xA82)) {           cmplw ; bgt -> next element
 *               cnt = *(u16*)(row + 0xA90);              if (cnt == 0) -> next element
 *               binary search lo=0, hi=cnt over 14-byte entries at tbl, u16 keys at +0:
 *                   mid = (lo+hi)>>1;  k = *(u16*)(tbl + mid*0xE);
 *                   k == key -> *(u32*)(ctx+0) = i; found = 1;
 *                               *(u32*)(ctx+4) = mid;  *(u32*)(ctx+8) = layer;
 *                   k <  key -> lo = mid+1;   k >= key -> hi = mid-1;   while (lo <= hi, signed)
 *               a hit ends the search; a miss falls through to the next element
 *           }
 *       }
 *       if (found) break;
 *       layer--; off -= 0x70;
 *   }
 *   return found;                             mr r3, r11
 *
 * THE FLOAT ARGUMENT: f1 is read by fcmpo before anything writes it, so it is an f32 argument; r3,
 * r4, r5 and r6 are the integer arguments. That is a MIXED argument list - u32,u32,u32,u32,f32 -
 * which the case generator now supports (integer k in gpr[3+k], float m in fpr[1+m]).
 *
 * THE CONSTANT IS A GUEST GLOBAL: f0 is an lfs from lbl_80880A44 (.sdata2, 4-byte float), read here
 * from guest memory at that address exactly as the original does. Its value is a threshold on the
 * blend, not a host constant, so hardcoding it would be a guess.
 *
 * OFFSETS, all inferred from the arithmetic: row stride 0xE0, layer stride 0x70, element stride
 * 0x1C, table-entry stride 0xE, and in-row fields +0xA82 (u16 max key), +0xA90 (u16 entry count),
 * +0xA98 (entry pointer). The out-struct is { u32 row; u32 index; u32 layer; u32 slot@0x0C }.
 *
 * ARGS: r3 self, r4 key, r5 slot, r6 out-struct, f1 blend. RET: u32 found (r11).
 */
// PORT-ROW: 0x8006D680  tls_native_fn_8006D680  u32  u32,u32,u32,u32,f32
#include "cpu/cpu.h"
#include "tls_native_cr.h"
#include <string.h>

/* Guest float in .sdata2 (lfs f0, lbl_80880A44) - a threshold on the caller's blend factor. */
#define TLS_LBL_80880A44 0x80880A44u

u32 tls_native_fn_8006D680(CPUState* cpu, u32 self, u32 key, u32 slot_value, u32 ctx, f32 blend) {
    f32 threshold;
    {
    ppc_fp_available_inline(cpu, 0x8006D688);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
        const u32 bits = mem_read32(cpu, TLS_LBL_80880A44);
        memcpy(&threshold, &bits, sizeof(threshold));
    }

    /* fcmpo / cror eq,lt,eq / bne: <= is false for a NaN blend, exactly like the cror. */
    ppc_fp_available_inline(cpu, 0x8006D694);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    s32 layer = (blend <= threshold) ? 1 : 0;
    u32 off = (u32)layer * 0x70u; /* mulli r9, r12, 0x70 ; -0x70 per layer */
    u32 found = 0u;               /* li r11, 0 */

    mem_write32(cpu, ctx + 0xCu, slot_value); /* stw r5, 0xc(r6) */

    for (;;) {           /* lbl_148C: cmpwi r12, 0 ; bge */
        tls_cr0_s32(cpu, layer, 0);
        if (!(layer >= 0))
            break;
        u32 i = 0u;      /* r31 */
        u32 o = 0u;      /* r10 */
        u32 ctr = 4u;    /* mtctr r0, r0 == 4 */
        do {
            tls_cr0_u32(cpu, i, 1u);              /* cmplwi r31, 0x1 ; blt */
            if (i >= 1u)
                mem_write32(cpu, ctx + 0xCu, 1u);

            const u32 slot = mem_read32(cpu, ctx + 0xCu); /* reloaded, it may have been rewritten */
            const u32 row = self + slot * 0xE0u + off + o;
            const u32 tbl = mem_read32(cpu, row + 0xA98u);

            tls_cr0_s32(cpu, (s32)tbl, 0);         /* cmpwi r30, 0 */
            if (tbl == 0u)
                break;

            const u32 hw = (u32)mem_read16(cpu, row + 0xA82u);
            tls_cr0_u32(cpu, key, hw);           /* cmplw r4, r5 */
            if (key <= hw) {
                const u32 cnt = (u32)mem_read16(cpu, row + 0xA90u);
                tls_cr0_s32(cpu, (s32)cnt, 0);   /* cmpwi r29, 0 */
                if (cnt != 0u) {
                    s32 lo = 0, hi = (s32)cnt; /* li r7, 0 ; r29 = count */
                    for (;;) {
                        const s32 mid = (lo + hi) >> 1;               /* srawi r28, r5, 1 */
                        const u32 k = (u32)mem_read16(cpu, tbl + (u32)mid * 0xEu);
                        tls_cr0_u32(cpu, key, k);          /* cmplw r4, r5 */
                        if (key == k) {
                            mem_write32(cpu, ctx, i);
                            found = 1u;
                            mem_write32(cpu, ctx + 4u, (u32)mid);
                            mem_write32(cpu, ctx + 8u, (u32)layer);
                            break;
                        }
                        tls_cr0_u32(cpu, k, key);          /* cmplw r5, r4 ; bge */
                        if (k < key)
                            lo = mid + 1;
                        tls_cr0_u32(cpu, k, key);          /* cmplw r5, r4 ; blt */
                        if (k >= key)
                            hi = mid - 1;
                        tls_cr0_s32(cpu, lo, hi);          /* cmpw r7, r29 ; ble */
                        if (!(lo <= hi))
                            break;
                    }
                    tls_cr0_s32(cpu, (s32)found, 0);   /* cmpwi r11, 0 ; bne */
                    if (found != 0u)
                        break;
                }
            }
            o += 0x1Cu; /* addi r10, r10, 0x1c */
            i += 1u;
        } while (--ctr != 0u); /* bdnz */

        tls_cr0_s32(cpu, (s32)found, 0);          /* cmpwi r11, 0 */
        if (found != 0u)
            break;
        off -= 0x70u;
        layer -= 1;
    }
    return found;
}
