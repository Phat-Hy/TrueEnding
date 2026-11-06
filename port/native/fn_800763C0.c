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
 *
 * 5c.46 AP-DT: `r6` AND THE TWO COMPARES' CR0 ARE NOW REPRODUCED. The register comparison
 * (`TLS_NATIVE_REGS=1;TLS_NATIVE_CHECK=1`) reported this row **1 440 332 times, first=gpr6** - the
 * body folded the value into the local `v` and never wrote the register the original had it in, and
 * a folded instruction drops its ARCHITECTED EFFECTS as well as its destination: `cmpwi r5,0`,
 * `cmplw r0,r6` and `cmpwi r6,0` each write CR0, and CR0 is a guest register like any other. Both are
 * reproduced here exactly as the recompiled chunk inlines them (`emitter.c emit_compare_s32/_u32`:
 * LT/GT/EQ bits plus SO from XER bit 0). The last compare before an exit is the one that survives:
 * `cmplw` for the first `beqlr`, `cmpwi` for the second and for the tail call.
 */
// PORT-ROW: 0x800763C0  tls_native_fn_800763C0  pc  u32,u32,u32
#include "cpu/cpu.h"

/* The chunk's own compare encoding, inline (emitter.c emit_compare_s32/_u32). */
static u32 tls_cmp_bits_s32(s32 a, s32 b) {
    u32 bits = 0u;
    if (a < b) bits |= 0x8u;
    if (a > b) bits |= 0x4u;
    if (a == b) bits |= 0x2u;
    return bits;
}
static u32 tls_cmp_bits_u32(u32 a, u32 b) {
    u32 bits = 0u;
    if (a < b) bits |= 0x8u;
    if (a > b) bits |= 0x4u;
    if (a == b) bits |= 0x2u;
    return bits;
}
static void tls_cr0_set(CPUState* cpu, u32 bits) {
    cpu->cr = (cpu->cr & ~0xF0000000u) | ((bits | (((u32)cpu->xer >> 31) & 1u)) << 28);
}

u32 tls_native_fn_800763C0(CPUState* cpu, u32 self, u32 index, u32 value) {
    tls_cr0_set(cpu, tls_cmp_bits_s32((s32)value, 0));   /* cmpwi r5,0 */
    const u32 v = (value != 0u) ? value : 0u;           /* li r6,0 ; beq ; mr r6,r5 */
    cpu->gpr[6] = v;
    const u32 addr = self + index * 4u;                 /* slwi r0,r4,2 ; add r3,r3,r0 */
    cpu->gpr[3] = addr;
    const u32 word = mem_read32(cpu, addr + 0x80u);     /* lwz r0,0x80(r3) */
    tls_cr0_set(cpu, tls_cmp_bits_u32(word, v));        /* cmplw r0,r6 */
    if (word == v)
        return cpu->lr;                                 /* beqlr */
    tls_cr0_set(cpu, tls_cmp_bits_s32((s32)v, 0));      /* cmpwi r6,0 */
    mem_write32(cpu, addr + 0x80u, v);                  /* stw r6,0x80(r3) - before the zero test */
    if (v == 0u)
        return cpu->lr;                                 /* beqlr */
    cpu->gpr[3] = v;                                    /* mr r3,r6 */
    return 0x806165B0u;                                 /* b fn_806165B0 */
}
