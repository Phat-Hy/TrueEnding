/* Port of fn_800763C0 (0x800763C0, 60 B, game_sequence.c) - a slot setter with a TAIL CALL on one
 * path only, so the body has to return EITHER lr (the two `beqlr` exits) OR the callee's pc.
 *
 *   ASM: src/game_sequence.c:5004
 *       cmpwi r5,0 ; li r6,0 ; beq L1 ; mr r6,r5
 *   L1: slwi r0,r4,2 ; add r3,r3,r0 ; lwz r0,0x80(r3)     ; addr = self + index*4 + 0x80
 *       cmplw r0,r6 ; beqlr                               ; unchanged -> return
 *       cmpwi r6,0 ; stw r6,0x80(r3) ; beqlr               ; STORE FIRST, then test zero
 *       mr r3,r6 ; b fn_806165B0                            ; else tail call with r3 = value
 *
 * r3 ends as `addr` on the two return paths and as the value on the call path; both are reproduced
 * because a caller may read r3. A `pc` row: the generated case hands the returned pc to the chassis,
 * and `lr` is untouched when it is a call.
 */
// PORT-ROW: 0x800763C0  tls_native_fn_800763C0  pc  u32,u32,u32
#include "cpu/cpu.h"

u32 tls_native_fn_800763C0(CPUState* cpu, u32 self, u32 index, u32 value) {
    const u32 v = (value != 0u) ? value : 0u;        /* cmpwi/mr: zero stays zero, else the value */
    const u32 addr = self + index * 4u;             /* slwi r0,r4,2 ; add r3,r3,r0 */
    cpu->gpr[3] = addr;
    if (mem_read32(cpu, addr + 0x80u) == v)
        return cpu->lr;                              /* beqlr */
    mem_write32(cpu, addr + 0x80u, v);               /* stw r6,0x80(r3) - before the zero test */
    if (v == 0u)
        return cpu->lr;                              /* beqlr */
    cpu->gpr[3] = v;                                 /* mr r3,r6 */
    return 0x806165B0u;                              /* b fn_806165B0 */
}
