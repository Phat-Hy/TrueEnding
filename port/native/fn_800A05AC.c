/* Port of fn_800A05AC (0x800A05AC, 80 B, game_gauge.c) - the native-replacement pilot.
 *
 * WHAT IT DOES, read off the PowerPC assembly in src/game_gauge.c:
 *
 *     node  = *(u32*)(self + 8)          lwz r6, 0x8(r3);  null -> return -1
 *     count = *(u32*)(node + 0x14)       lwz r8, 0x14(r6)
 *     if ((s32)start >= (s32)count)      cmpw r5, r8; bge -> -1
 *         return -1;
 *     for (i = start; i < count; i++) {  mtctr count-start; bdnz loop
 *         elem = ((u32*)(*(u32*)(node + 0x18)))[i];
 *         if (*(u32*)(elem + 0x14) == key)
 *             return i;                  beqlr (r3 was incremented each pass)
 *     }
 *     return -1;
 *
 * It is a linear search of a node's child array for a key at element offset 0x14, returning the
 * index or -1. In the runner it runs instead of 20 recompiled PowerPC blocks, which is the point:
 * the port grows one function at a time inside the running game, and the gate decides whether the
 * behaviour is right.
 *
 * ACCEPTED 2026-11-03 (5c.46 AP-CJ) - the first function of the shipped game that runs as native C.
 * Gate PASS attempt 1 with `TLS_NATIVE_CHARGE=1;TLS_NATIVE_CHECK=1`, handover 1680, popup
 * A81F3E35…, content 54CB46BD…, zero [NativeCheck] mismatches over 177 448 calls - and 3 387 720
 * dispatches charged (19.091 per call), because the recompiled chunks suspend this loop at every
 * back edge while the decrementer is exhausted, so the original cost ~19 dispatches per call rather
 * than one. Evidence: logs_ap/gate_native_accept.log.a1. The one-in-thousands disagreement AP-CI
 * recorded was the ORACLE's fault, not this body's: the oracle ran with a fresh decrementer and the
 * chunk chained this function's `blr` into the caller, so the compared r3 belonged to the caller.
 * See the clamp in recomp/host_runner.c (tls_oracle_downcount).
 *
 * MEMORY. Guest RAM in the runner is a big-endian PowerPC image, so the accesses go through
 * mem_read32() - never through a cast. A standalone native build compiles the same body with the
 * accessor mapped to a byte-swapping load (port/include/tls_port_types.h, read_be32); that is the
 * convention every migrated function follows.
 */
#include "cpu/cpu.h"
#include "tls_native_cr.h"
#include <stdio.h>
#include <stdlib.h>

s32 tls_native_fn_800A05AC(CPUState* cpu, u32 self, u32 key, u32 start) {
    const u32 node = mem_read32(cpu, self + 8u);
    tls_cr0_s32(cpu, (s32)node, 0);        /* cmpwi r6, 0 */
    if (node == 0u)
        return -1;
    const s32 count = (s32)mem_read32(cpu, node + 0x14u);
    tls_cr0_s32(cpu, (s32)start, count);   /* cmpw r5, r8 */
    if ((s32)start >= count)
        return -1;
    const u32 base = mem_read32(cpu, node + 0x18u);
    for (s32 i = (s32)start; i < count; i++) {
        const u32 elem = mem_read32(cpu, base + (u32)i * 4u);
        const u32 kv = mem_read32(cpu, elem + 0x14u);
        tls_cr0_u32(cpu, kv, key);            /* cmplw r0, r4 */
        if (kv == key)
            return i;
    }
    return -1;
}
