/* Port of fn_800A130C (0x800A130C, game_gauge.c) - 6 of its pieces, EMITTED by tools/port_emit_pieces.py from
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
// PORT-ROW: 0x800A130C  tls_native_fn_800A130C  pc  none  0x8008B138	0x800A1334   # piece 0
// PORT-ROW: 0x800A1334  tls_native_fn_800A1334  pc  none  0x804768B4	0x800A1340   # piece 1
// PORT-ROW: 0x800A1340  tls_native_fn_800A1340  pc  none  ret:708,yield:0x800A09D0,yield:0x800A1354   # piece 2 (returns the caller's lr from r1+708 - 4 columns?)
// PORT-ROW: 0x800A13E8  tls_native_fn_800A13E8  pc  none  ret:708,yield:0x800A1440,yield:0x800A1504,yield:0x800A1538   # piece 3 (returns the caller's lr from r1+708 - 4 columns?)
// PORT-ROW: 0x800A15C0  tls_native_fn_800A15C0  pc  none  0x800062F8	0x800A15D0   # piece 4
// PORT-ROW: 0x800A15D0  tls_native_fn_800A15D0  pc  none  ret:708   # piece 5 (returns the caller's lr from r1+708 - 4 columns?)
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

u32 tls_native_fn_800A130C(CPUState* cpu) {
    { u32 ea = cpu->gpr[1] + (u32)(s32)-704; mem_write32(cpu, ea, cpu->gpr[1]); cpu->gpr[1] = ea; }   /* stwu r1, -704(r1) */
    cpu->gpr[0] = cpu->lr;   /* mflr r0 */
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)708, cpu->gpr[0]);   /* stw r0,708(r1) */
    { u32 ea = cpu->gpr[1] + (u32)(s32)684; for (u32 k = 27u; k < 32u; k++) mem_write32(cpu, ea + 4u * (k - 27u), cpu->gpr[k]); }   /* stmw r27, 684(r1) */
    cpu->gpr[31] = cpu->gpr[5];   /* or r31, r5, r5 */
    cpu->gpr[28] = cpu->gpr[3];   /* or r28, r3, r3 */
    cpu->gpr[29] = cpu->gpr[4];   /* or r29, r4, r4 */
    cpu->gpr[30] = cpu->gpr[6];   /* or r30, r6, r6 */
    cpu->gpr[3] = cpu->gpr[31];   /* or r3, r31, r31 */
    cpu->lr = 0x800A1334u;
    return 0x8008B138u;
}

u32 tls_native_fn_800A1334(CPUState* cpu) {
    cpu->gpr[27] = cpu->gpr[3];   /* or r27, r3, r3 */
    cpu->gpr[3] = cpu->gpr[30];   /* or r3, r30, r30 */
    cpu->lr = 0x800A1340u;
    return 0x804768B4u;
}

u32 tls_native_fn_800A1340(CPUState* cpu) {
    goto label_800A1340;   /* the region is a graph: enter at the row's pc */
label_800A1340:;
    cpu->downcount -= 5u;   /* the chunk pays this on entry */
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)68, cpu->gpr[27]);   /* stw r27,68(r1) */
label_800A1344:;
    cpu->gpr[7] = cpu->gpr[29] + 20u;   /* addi r7,r29,20 */
label_800A1348:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)64, cpu->gpr[3]);   /* stw r3,64(r1) */
label_800A134C:;
    cpu->gpr[6] = mem_read32(cpu, cpu->gpr[29] + (u32)(s32)20);   /* lwz r6,20(r29) */
label_800A1350:;
    goto label_800A1380;   /* b 0x800A1380 */
label_800A1354:;
    cpu->downcount -= 7u;   /* the chunk pays this on entry */
    cpu->gpr[5] = mem_read32(cpu, cpu->gpr[6] + (u32)(s32)20);   /* lwz r5,20(r6) */
label_800A1358:;
    cpu->gpr[4] = mem_read32(cpu, cpu->gpr[6] + (u32)(s32)16);   /* lwz r4,16(r6) */
label_800A135C:;
    { u32 a = ~cpu->gpr[27]; u32 b = cpu->gpr[5];
      u64 wide = (u64)b + (u64)a + 1u;
      cpu->gpr[0] = (u32)wide;
      cpu->xer = (cpu->xer & ~0x20000000u) | (((u32)(wide >> 32) & 1u) << 29); }   /* subfc r0, r27, r5 */
label_800A1360:;
    { u32 a = ~cpu->gpr[3]; u32 b = cpu->gpr[4];
      u32 carry = (cpu->xer >> 29) & 1u;
      u64 wide = (u64)a + (u64)b + carry;
      cpu->gpr[0] = (u32)wide;
      cpu->xer = (cpu->xer & ~0x20000000u) | (((u32)(wide >> 32) & 1u) << 29); }   /* subfe r0, r3, r4 */
label_800A1364:;
    { u32 a = ~cpu->gpr[5]; u32 b = cpu->gpr[5];
      u32 carry = (cpu->xer >> 29) & 1u;
      u64 wide = (u64)a + (u64)b + carry;
      cpu->gpr[0] = (u32)wide;
      cpu->xer = (cpu->xer & ~0x20000000u) | (((u32)(wide >> 32) & 1u) << 29); }   /* subfe r0, r5, r5 */
label_800A1368:;
    cpu->gpr[0] = (u32)(0u - cpu->gpr[0]);   /* neg. */
    { u32 cr_bits = 0; s32 cr_value = (s32)(cpu->gpr[0]);
      if (cr_value < 0)  cr_bits |= 0x8u;
      if (cr_value > 0)  cr_bits |= 0x4u;
      if (cr_value == 0) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }
label_800A136C:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_800A137C;   /* 4, 2, 0x800A137C */
label_800A1370:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[7] = cpu->gpr[6];   /* or r7, r6, r6 */
label_800A1374:;
    cpu->gpr[6] = mem_read32(cpu, cpu->gpr[6] + (u32)(s32)0);   /* lwz r6,0(r6) */
label_800A1378:;
    goto label_800A1380;   /* b 0x800A1380 */
label_800A137C:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    cpu->gpr[6] = mem_read32(cpu, cpu->gpr[6] + (u32)(s32)4);   /* lwz r6,4(r6) */
label_800A1380:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[6]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r6, 0 */
label_800A1384:;
    if ((cpu->cr & 0x20000000u) == 0u) {
        if (cpu->downcount <= tls_oracle_chain_threshold())
            return 0x800A1354u;   /* loop yield: hand the head back */
        goto label_800A1354;
    }   /* 4, 2, 0x800A1354 */
label_800A1388:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[0] = cpu->gpr[29] + 20u;   /* addi r0,r29,20 */
label_800A138C:;
    { u32 val_a = (u32)(cpu->gpr[7]); u32 val_b = (u32)(cpu->gpr[0]); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplw r7, r0 */
label_800A1390:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_800A13B0;   /* 12, 2, 0x800A13B0 */
label_800A1394:;
    cpu->downcount -= 7u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[7] + (u32)(s32)20);   /* lwz r0,20(r7) */
label_800A1398:;
    cpu->gpr[4] = mem_read32(cpu, cpu->gpr[7] + (u32)(s32)16);   /* lwz r4,16(r7) */
label_800A139C:;
    { u32 a = ~cpu->gpr[0]; u32 b = cpu->gpr[27];
      u64 wide = (u64)b + (u64)a + 1u;
      cpu->gpr[0] = (u32)wide;
      cpu->xer = (cpu->xer & ~0x20000000u) | (((u32)(wide >> 32) & 1u) << 29); }   /* subfc r0, r0, r27 */
label_800A13A0:;
    { u32 a = ~cpu->gpr[4]; u32 b = cpu->gpr[3];
      u32 carry = (cpu->xer >> 29) & 1u;
      u64 wide = (u64)a + (u64)b + carry;
      cpu->gpr[0] = (u32)wide;
      cpu->xer = (cpu->xer & ~0x20000000u) | (((u32)(wide >> 32) & 1u) << 29); }   /* subfe r0, r4, r3 */
label_800A13A4:;
    { u32 a = ~cpu->gpr[27]; u32 b = cpu->gpr[27];
      u32 carry = (cpu->xer >> 29) & 1u;
      u64 wide = (u64)a + (u64)b + carry;
      cpu->gpr[0] = (u32)wide;
      cpu->xer = (cpu->xer & ~0x20000000u) | (((u32)(wide >> 32) & 1u) << 29); }   /* subfe r0, r27, r27 */
label_800A13A8:;
    cpu->gpr[0] = (u32)(0u - cpu->gpr[0]);   /* neg. */
    { u32 cr_bits = 0; s32 cr_value = (s32)(cpu->gpr[0]);
      if (cr_value < 0)  cr_bits |= 0x8u;
      if (cr_value > 0)  cr_bits |= 0x4u;
      if (cr_value == 0) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }
label_800A13AC:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_800A13B4;   /* 12, 2, 0x800A13B4 */
label_800A13B0:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    cpu->gpr[7] = cpu->gpr[29] + 20u;   /* addi r7,r29,20 */
label_800A13B4:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[0] = cpu->gpr[29] + 20u;   /* addi r0,r29,20 */
label_800A13B8:;
    { u32 val_a = (u32)(cpu->gpr[7]); u32 val_b = (u32)(cpu->gpr[0]); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplw r7, r0 */
label_800A13BC:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_800A1874;   /* 4, 2, 0x800A1874 */
label_800A13C0:;
    cpu->downcount -= 6u;   /* the chunk pays this on entry */
    cpu->gpr[6] = mem_read32(cpu, cpu->gpr[31] + (u32)(s32)364);   /* lwz r6,364(r31) */
label_800A13C4:;
    cpu->gpr[4] = cpu->gpr[31];   /* or r4, r31, r31 */
label_800A13C8:;
    cpu->gpr[5] = cpu->gpr[30];   /* or r5, r30, r30 */
label_800A13CC:;
    cpu->gpr[3] = cpu->gpr[1] + 168u;   /* addi r3,r1,168 */
label_800A13D0:;
    cpu->gpr[27] = mem_read32(cpu, cpu->gpr[6] + (u32)(s32)68);   /* lwz r27,68(r6) */
label_800A13D4:;
    cpu->lr = 0x800A13D8u;   /* the chunk's bl sets lr before it can suspend */
    if (cpu->downcount <= tls_oracle_chain_threshold())
        return 0x800A09D0u;   /* the chunk suspends AT the in-chunk call (the callee is BEHIND the site) */
    { s64 tls_cyc = 0;
      u32 tls_y = tls_native_guest_call_yield(cpu, 0x800A09D0u, &tls_cyc);   /* in-block call 0x800A09D0 */
      cpu->downcount -= tls_cyc;
      if (tls_y) return tls_y;   /* the callee SUSPENDED: hand it over */ }
    if (tls_native_call_continuation(cpu, 0x800A13D8u))
        return 0x800A13D8u;   /* the callee RETURNED and the chunk's return_dispatch test ends the dispatch at the continuation */
label_800A13D8:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    cpu->gpr[31] = tls_rotl32(cpu->gpr[27], 1) & 0xFFFFFFFEu;   /* rlwinm r31, r27, 1, 0, 30 */
label_800A13DC:;
    cpu->gpr[3] = cpu->gpr[1] + 168u;   /* addi r3,r1,168 */
label_800A13E0:;
    cpu->gpr[4] = cpu->gpr[31];   /* or r4, r31, r31 */
label_800A13E4:;
    cpu->lr = 0x800A13E8u;   /* continuation of the call at 800A13E4 */
    return 0x800DC500u;
label_800A1874:;
    cpu->downcount -= 10u;   /* the chunk pays this on entry */
    cpu->gpr[4] = mem_read32(cpu, cpu->gpr[7] + (u32)(s32)32);   /* lwz r4,32(r7) */
label_800A1878:;
    cpu->gpr[27] = cpu->gpr[7] + 24u;   /* addi r27,r7,24 */
label_800A187C:;
    cpu->gpr[3] = cpu->gpr[29];   /* or r3, r29, r29 */
label_800A1880:;
    cpu->gpr[5] = cpu->gpr[1] + 20u;   /* addi r5,r1,20 */
label_800A1884:;
    cpu->gpr[0] = cpu->gpr[4] + 1u;   /* addi r0,r4,1 */
label_800A1888:;
    mem_write32(cpu, cpu->gpr[7] + (u32)(s32)32, cpu->gpr[0]);   /* stw r0,32(r7) */
label_800A188C:;
    cpu->gpr[4] = cpu->gpr[27];   /* or r4, r27, r27 */
label_800A1890:;
    cpu->gpr[6] = cpu->gpr[1] + 8u;   /* addi r6,r1,8 */
label_800A1894:;
    cpu->gpr[7] = cpu->gpr[1] + 9u;   /* addi r7,r1,9 */
label_800A1898:;
    cpu->lr = 0x800A189Cu;   /* the chunk's bl sets lr before it can suspend */
    { s64 tls_cyc = 0;
      u32 tls_y = tls_native_guest_call_yield(cpu, 0x800A1934u, &tls_cyc);   /* in-block call 0x800A1934 */
      cpu->downcount -= tls_cyc;
      if (tls_y) return tls_y;   /* the callee SUSPENDED: hand it over */ }
    if (tls_native_call_continuation(cpu, 0x800A189Cu))
        return 0x800A189Cu;   /* the callee RETURNED and the chunk's return_dispatch test ends the dispatch at the continuation */
label_800A189C:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    cpu->gpr[5] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)20);   /* lwz r5,20(r1) */
label_800A18A0:;
    cpu->gpr[4] = cpu->gpr[3];   /* or r4, r3, r3 */
label_800A18A4:;
    { s32 val_a = (s32)(cpu->gpr[5]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r5, 0 */
label_800A18A8:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_800A18D4;   /* 12, 2, 0x800A18D4 */
label_800A18AC:;
    cpu->downcount -= 10u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[27] + (u32)(s32)4);   /* lwz r0,4(r27) */
label_800A18B0:;
    cpu->gpr[7] = cpu->gpr[5] + 16u;   /* addi r7,r5,16 */
label_800A18B4:;
    cpu->gpr[6] = mem_read32(cpu, cpu->gpr[5] + (u32)(s32)20);   /* lwz r6,20(r5) */
label_800A18B8:;
    cpu->gpr[5] = mem_read32(cpu, cpu->gpr[5] + (u32)(s32)16);   /* lwz r5,16(r5) */
label_800A18BC:;
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[27] + (u32)(s32)0);   /* lwz r3,0(r27) */
label_800A18C0:;
    { u32 a = ~cpu->gpr[0]; u32 b = cpu->gpr[6];
      u64 wide = (u64)b + (u64)a + 1u;
      cpu->gpr[0] = (u32)wide;
      cpu->xer = (cpu->xer & ~0x20000000u) | (((u32)(wide >> 32) & 1u) << 29); }   /* subfc r0, r0, r6 */
label_800A18C4:;
    { u32 a = ~cpu->gpr[3]; u32 b = cpu->gpr[5];
      u32 carry = (cpu->xer >> 29) & 1u;
      u64 wide = (u64)a + (u64)b + carry;
      cpu->gpr[0] = (u32)wide;
      cpu->xer = (cpu->xer & ~0x20000000u) | (((u32)(wide >> 32) & 1u) << 29); }   /* subfe r0, r3, r5 */
label_800A18C8:;
    { u32 a = ~cpu->gpr[6]; u32 b = cpu->gpr[6];
      u32 carry = (cpu->xer >> 29) & 1u;
      u64 wide = (u64)a + (u64)b + carry;
      cpu->gpr[0] = (u32)wide;
      cpu->xer = (cpu->xer & ~0x20000000u) | (((u32)(wide >> 32) & 1u) << 29); }   /* subfe r0, r6, r6 */
label_800A18CC:;
    cpu->gpr[0] = (u32)(0u - cpu->gpr[0]);   /* neg. */
    { u32 cr_bits = 0; s32 cr_value = (s32)(cpu->gpr[0]);
      if (cr_value < 0)  cr_bits |= 0x8u;
      if (cr_value > 0)  cr_bits |= 0x4u;
      if (cr_value == 0) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }
label_800A18D0:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_800A1908;   /* 12, 2, 0x800A1908 */
label_800A18D4:;
    cpu->downcount -= 12u;   /* the chunk pays this on entry */
    cpu->gpr[6] = mem_read32(cpu, cpu->gpr[27] + (u32)(s32)0);   /* lwz r6,0(r27) */
label_800A18D8:;
    cpu->gpr[0] = 0u;   /* li r0,0 */
label_800A18DC:;
    cpu->gpr[5] = mem_read32(cpu, cpu->gpr[27] + (u32)(s32)4);   /* lwz r5,4(r27) */
label_800A18E0:;
    cpu->gpr[3] = cpu->gpr[29];   /* or r3, r29, r29 */
label_800A18E4:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)76, cpu->gpr[5]);   /* stw r5,76(r1) */
label_800A18E8:;
    cpu->gpr[7] = cpu->gpr[1] + 72u;   /* addi r7,r1,72 */
label_800A18EC:;
    cpu->gpr[5] = mem_read8(cpu, cpu->gpr[1] + (u32)(s32)8);   /* lbz r5,8(r1) */
label_800A18F0:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)72, cpu->gpr[6]);   /* stw r6,72(r1) */
label_800A18F4:;
    cpu->gpr[6] = mem_read8(cpu, cpu->gpr[1] + (u32)(s32)9);   /* lbz r6,9(r1) */
label_800A18F8:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)80, cpu->gpr[0]);   /* stw r0,80(r1) */
label_800A18FC:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)84, cpu->gpr[0]);   /* stw r0,84(r1) */
label_800A1900:;
    cpu->lr = 0x800A1904u;   /* the chunk's bl */
    goto label_800A1CE4;   /* INLINED: the callee cannot return, so its code is in this region */
label_800A1908:;
    cpu->downcount -= 6u;   /* the chunk pays this on entry */
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)64);   /* lwz r3,64(r1) */
label_800A190C:;
    cpu->gpr[4] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)68);   /* lwz r4,68(r1) */
label_800A1910:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[7] + (u32)(s32)8);   /* lwz r0,8(r7) */
label_800A1914:;
    mem_write32(cpu, cpu->gpr[28] + (u32)(s32)0, cpu->gpr[0]);   /* stw r0,0(r28) */
label_800A1918:;
    mem_write32(cpu, cpu->gpr[28] + (u32)(s32)12, cpu->gpr[4]);   /* stw r4,12(r28) */
label_800A191C:;
    mem_write32(cpu, cpu->gpr[28] + (u32)(s32)8, cpu->gpr[3]);   /* stw r3,8(r28) */
label_800A1920:;
    cpu->downcount -= 16u;   /* the chunk pays this on entry */
    { u32 ea = cpu->gpr[1] + (u32)(s32)684; for (u32 k = 27u; k < 32u; k++) cpu->gpr[k] = mem_read32(cpu, ea + 4u * (k - 27u)); }   /* lmw r27, 684(r1) */
label_800A1924:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)708);   /* lwz r0,708(r1) */
label_800A1928:;
    cpu->lr = cpu->gpr[0];   /* mtlr r0 */
label_800A192C:;
    cpu->gpr[1] = cpu->gpr[1] + 704u;   /* addi r1,r1,704 */
label_800A1930:;
    return cpu->lr;   /* blr */
label_800A1CE4:;
    cpu->downcount -= 23u;   /* the chunk pays this on entry */
    { u32 ea = cpu->gpr[1] + (u32)(s32)-48; mem_write32(cpu, ea, cpu->gpr[1]); cpu->gpr[1] = ea; }   /* stwu r1, -48(r1) */
label_800A1CE8:;
    cpu->gpr[0] = cpu->lr;   /* mflr r0 */
label_800A1CEC:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)52, cpu->gpr[0]);   /* stw r0,52(r1) */
label_800A1CF0:;
    { u32 ea = cpu->gpr[1] + (u32)(s32)24; for (u32 k = 26u; k < 32u; k++) mem_write32(cpu, ea + 4u * (k - 26u), cpu->gpr[k]); }   /* stmw r26, 24(r1) */
label_800A1CF4:;
    cpu->gpr[28] = cpu->gpr[3];   /* or r28, r3, r3 */
label_800A1CF8:;
    cpu->gpr[29] = cpu->gpr[4];   /* or r29, r4, r4 */
label_800A1CFC:;
    cpu->gpr[30] = cpu->gpr[5];   /* or r30, r5, r5 */
label_800A1D00:;
    cpu->gpr[31] = cpu->gpr[6];   /* or r31, r6, r6 */
label_800A1D04:;
    cpu->gpr[26] = cpu->gpr[7];   /* or r26, r7, r7 */
label_800A1D08:;
    cpu->gpr[8] = mem_read32(cpu, cpu->gpr[3] + (u32)(s32)0);   /* lwz r8,0(r3) */
label_800A1D0C:;
    cpu->gpr[0] = cpu->gpr[8] + 0x00010000u;   /* addis r0,r8,1 */
label_800A1D10:;
    { u32 val_a = (u32)(cpu->gpr[0]); u32 val_b = (u32)(65535u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplwi r0, 0xFFFF */
label_800A1D14:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_800A1D3C;   /* 4, 2, 0x800A1D3C */
label_800A1D18:;
    cpu->downcount -= 8u;   /* the chunk pays this on entry */
    cpu->gpr[4] = 0x80730000u;   /* lis r4,-32653 */
label_800A1D1C:;
    cpu->gpr[3] = 0x807C0000u;   /* lis r3,-32644 */
label_800A1D20:;
    cpu->gpr[4] = cpu->gpr[4] + 10088u;   /* addi r4,r4,10088 */
label_800A1D24:;
    cpu->gpr[3] = cpu->gpr[3] + 4294946600u;   /* addi r3,r3,-20696 */
label_800A1D28:;
    cpu->gpr[4] = cpu->gpr[4] + 1u;   /* addi r4,r4,1 */
label_800A1D2C:;
    cpu->gpr[3] = cpu->gpr[3] + 160u;   /* addi r3,r3,160 */
label_800A1D30:;
    { u32 a = (cpu->cr >> (31u - 6u)) & 1u;
      u32 b = (cpu->cr >> (31u - 6u)) & 1u;
      u32 mask = 0x02000000u;
      u32 value = (a ^ b) & 1u;
      cpu->cr = (cpu->cr & ~mask) | (value ? mask : 0u); }   /* crxor 6, 6, 6 */
label_800A1D34:;
    cpu->lr = 0x800A1D38u;   /* continuation of the call at 800A1D34 */
    return 0x80680770u;
label_800A1D3C:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    cpu->gpr[3] = 32u;   /* li r3,32 */
label_800A1D40:;
    cpu->lr = 0x800A1D44u;   /* continuation of the call at 800A1D40 */
    return 0x800844D8u;
}

u32 tls_native_fn_800A13E8(CPUState* cpu) {
    goto label_800A13E8;   /* the region is a graph: enter at the row's pc */
label_800A13E8:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[31]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0xF0FFFFFFu) | (cr_bits << 24u); }   /* cmpwi cr1, r31, 0 */
label_800A13EC:;
    cpu->gpr[0] = 5381u;   /* li r0,5381 */
label_800A13F0:;
    cpu->gpr[4] = 0u;   /* li r4,0 */
label_800A13F4:;
    if ((cpu->cr & 0x04000000u) == 0u) goto label_800A1520;   /* 4, 5, 0x800A1520 */
label_800A13F8:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[31]); s32 val_b = (s32)(8u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r31, 8 */
label_800A13FC:;
    cpu->gpr[7] = cpu->gpr[31] + 4294967288u;   /* addi r7,r31,-8 */
label_800A1400:;
    if ((cpu->cr & 0x40000000u) == 0u) goto label_800A14EC;   /* 4, 1, 0x800A14EC */
label_800A1404:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    cpu->gpr[6] = 0u;   /* li r6,0 */
label_800A1408:;
    if ((cpu->cr & 0x08000000u) != 0u) goto label_800A1420;   /* 12, 4, 0x800A1420 */
label_800A140C:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    cpu->gpr[5] = 0x80000000u;   /* lis r5,-32768 */
label_800A1410:;
    cpu->gpr[5] = cpu->gpr[5] + 4294967294u;   /* addi r5,r5,-2 */
label_800A1414:;
    { s32 val_a = (s32)(cpu->gpr[31]); s32 val_b = (s32)(cpu->gpr[5]); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpw r31, r5 */
label_800A1418:;
    if ((cpu->cr & 0x40000000u) != 0u) goto label_800A1420;   /* 12, 1, 0x800A1420 */
label_800A141C:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    cpu->gpr[6] = 1u;   /* li r6,1 */
label_800A1420:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[6]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r6, 0 */
label_800A1424:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_800A14EC;   /* 12, 2, 0x800A14EC */
label_800A1428:;
    cpu->downcount -= 7u;   /* the chunk pays this on entry */
    cpu->gpr[6] = cpu->gpr[7] + 7u;   /* addi r6,r7,7 */
label_800A142C:;
    cpu->gpr[5] = cpu->gpr[1] + 168u;   /* addi r5,r1,168 */
label_800A1430:;
    cpu->gpr[6] = tls_rotl32(cpu->gpr[6], 29) & 0x1FFFFFFFu;   /* rlwinm r6, r6, 29, 3, 31 */
label_800A1434:;
    cpu->ctr = cpu->gpr[6];   /* mtctr r6 */
label_800A1438:;
    { s32 val_a = (s32)(cpu->gpr[7]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r7, 0 */
label_800A143C:;
    if ((cpu->cr & 0x40000000u) == 0u) goto label_800A14EC;   /* 4, 1, 0x800A14EC */
label_800A1440:;
    cpu->downcount -= 43u;   /* the chunk pays this on entry */
    cpu->gpr[8] = mem_read8(cpu, cpu->gpr[5] + (u32)(s32)0);   /* lbz r8,0(r5) */
label_800A1444:;
    cpu->gpr[7] = tls_rotl32(cpu->gpr[0], 5) & 0xFFFFFFE0u;   /* rlwinm r7, r0, 5, 0, 26 */
label_800A1448:;
    cpu->gpr[6] = mem_read8(cpu, cpu->gpr[5] + (u32)(s32)1);   /* lbz r6,1(r5) */
label_800A144C:;
    cpu->gpr[4] = cpu->gpr[4] + 8u;   /* addi r4,r4,8 */
label_800A1450:;
    cpu->gpr[8] = (u32)(s32)(s8)cpu->gpr[8];   /* extsb r8, r8 */
label_800A1454:;
    cpu->gpr[11] = mem_read8(cpu, cpu->gpr[5] + (u32)(s32)2);   /* lbz r11,2(r5) */
label_800A1458:;
    cpu->gpr[0] = cpu->gpr[0] + cpu->gpr[8];   /* add r0, r0, r8 */
label_800A145C:;
    cpu->gpr[12] = (u32)(s32)(s8)cpu->gpr[6];   /* extsb r12, r6 */
label_800A1460:;
    cpu->gpr[0] = cpu->gpr[7] + cpu->gpr[0];   /* add r0, r7, r0 */
label_800A1464:;
    cpu->gpr[10] = mem_read8(cpu, cpu->gpr[5] + (u32)(s32)3);   /* lbz r10,3(r5) */
label_800A1468:;
    cpu->gpr[30] = tls_rotl32(cpu->gpr[0], 5) & 0xFFFFFFE0u;   /* rlwinm r30, r0, 5, 0, 26 */
label_800A146C:;
    cpu->gpr[9] = mem_read8(cpu, cpu->gpr[5] + (u32)(s32)4);   /* lbz r9,4(r5) */
label_800A1470:;
    cpu->gpr[0] = cpu->gpr[0] + cpu->gpr[30];   /* add r0, r0, r30 */
label_800A1474:;
    cpu->gpr[8] = mem_read8(cpu, cpu->gpr[5] + (u32)(s32)5);   /* lbz r8,5(r5) */
label_800A1478:;
    cpu->gpr[0] = cpu->gpr[12] + cpu->gpr[0];   /* add r0, r12, r0 */
label_800A147C:;
    cpu->gpr[7] = mem_read8(cpu, cpu->gpr[5] + (u32)(s32)6);   /* lbz r7,6(r5) */
label_800A1480:;
    cpu->gpr[12] = tls_rotl32(cpu->gpr[0], 5) & 0xFFFFFFE0u;   /* rlwinm r12, r0, 5, 0, 26 */
label_800A1484:;
    cpu->gpr[6] = mem_read8(cpu, cpu->gpr[5] + (u32)(s32)7);   /* lbz r6,7(r5) */
label_800A1488:;
    cpu->gpr[11] = (u32)(s32)(s8)cpu->gpr[11];   /* extsb r11, r11 */
label_800A148C:;
    cpu->gpr[10] = (u32)(s32)(s8)cpu->gpr[10];   /* extsb r10, r10 */
label_800A1490:;
    cpu->gpr[0] = cpu->gpr[0] + cpu->gpr[12];   /* add r0, r0, r12 */
label_800A1494:;
    cpu->gpr[9] = (u32)(s32)(s8)cpu->gpr[9];   /* extsb r9, r9 */
label_800A1498:;
    cpu->gpr[0] = cpu->gpr[11] + cpu->gpr[0];   /* add r0, r11, r0 */
label_800A149C:;
    cpu->gpr[8] = (u32)(s32)(s8)cpu->gpr[8];   /* extsb r8, r8 */
label_800A14A0:;
    cpu->gpr[11] = tls_rotl32(cpu->gpr[0], 5) & 0xFFFFFFE0u;   /* rlwinm r11, r0, 5, 0, 26 */
label_800A14A4:;
    cpu->gpr[7] = (u32)(s32)(s8)cpu->gpr[7];   /* extsb r7, r7 */
label_800A14A8:;
    cpu->gpr[0] = cpu->gpr[0] + cpu->gpr[11];   /* add r0, r0, r11 */
label_800A14AC:;
    cpu->gpr[6] = (u32)(s32)(s8)cpu->gpr[6];   /* extsb r6, r6 */
label_800A14B0:;
    cpu->gpr[0] = cpu->gpr[10] + cpu->gpr[0];   /* add r0, r10, r0 */
label_800A14B4:;
    cpu->gpr[5] = cpu->gpr[5] + 8u;   /* addi r5,r5,8 */
label_800A14B8:;
    cpu->gpr[10] = tls_rotl32(cpu->gpr[0], 5) & 0xFFFFFFE0u;   /* rlwinm r10, r0, 5, 0, 26 */
label_800A14BC:;
    cpu->gpr[0] = cpu->gpr[0] + cpu->gpr[10];   /* add r0, r0, r10 */
label_800A14C0:;
    cpu->gpr[0] = cpu->gpr[9] + cpu->gpr[0];   /* add r0, r9, r0 */
label_800A14C4:;
    cpu->gpr[9] = tls_rotl32(cpu->gpr[0], 5) & 0xFFFFFFE0u;   /* rlwinm r9, r0, 5, 0, 26 */
label_800A14C8:;
    cpu->gpr[0] = cpu->gpr[0] + cpu->gpr[9];   /* add r0, r0, r9 */
label_800A14CC:;
    cpu->gpr[0] = cpu->gpr[8] + cpu->gpr[0];   /* add r0, r8, r0 */
label_800A14D0:;
    cpu->gpr[8] = tls_rotl32(cpu->gpr[0], 5) & 0xFFFFFFE0u;   /* rlwinm r8, r0, 5, 0, 26 */
label_800A14D4:;
    cpu->gpr[0] = cpu->gpr[0] + cpu->gpr[8];   /* add r0, r0, r8 */
label_800A14D8:;
    cpu->gpr[0] = cpu->gpr[7] + cpu->gpr[0];   /* add r0, r7, r0 */
label_800A14DC:;
    cpu->gpr[7] = tls_rotl32(cpu->gpr[0], 5) & 0xFFFFFFE0u;   /* rlwinm r7, r0, 5, 0, 26 */
label_800A14E0:;
    cpu->gpr[0] = cpu->gpr[0] + cpu->gpr[7];   /* add r0, r0, r7 */
label_800A14E4:;
    cpu->gpr[0] = cpu->gpr[6] + cpu->gpr[0];   /* add r0, r6, r0 */
label_800A14E8:;
    if ((--cpu->ctr) != 0u) {
        if (cpu->downcount <= tls_oracle_chain_threshold())
            return 0x800A1440u;   /* loop yield: hand the head back */
        goto label_800A1440;
    }   /* 16, 0, 0x800A1440 */
label_800A14EC:;
    cpu->downcount -= 7u;   /* the chunk pays this on entry */
    cpu->gpr[6] = cpu->gpr[1] + 168u;   /* addi r6,r1,168 */
label_800A14F0:;
    cpu->gpr[5] = cpu->gpr[31] - cpu->gpr[4];   /* subf r5, r4, r31 */
label_800A14F4:;
    cpu->gpr[6] = cpu->gpr[6] + cpu->gpr[4];   /* add r6, r6, r4 */
label_800A14F8:;
    cpu->ctr = cpu->gpr[5];   /* mtctr r5 */
label_800A14FC:;
    { s32 val_a = (s32)(cpu->gpr[4]); s32 val_b = (s32)(cpu->gpr[31]); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpw r4, r31 */
label_800A1500:;
    if ((cpu->cr & 0x80000000u) == 0u) goto label_800A1520;   /* 4, 0, 0x800A1520 */
label_800A1504:;
    cpu->downcount -= 7u;   /* the chunk pays this on entry */
    cpu->gpr[5] = mem_read8(cpu, cpu->gpr[6] + (u32)(s32)0);   /* lbz r5,0(r6) */
label_800A1508:;
    cpu->gpr[4] = tls_rotl32(cpu->gpr[0], 5) & 0xFFFFFFE0u;   /* rlwinm r4, r0, 5, 0, 26 */
label_800A150C:;
    cpu->gpr[6] = cpu->gpr[6] + 1u;   /* addi r6,r6,1 */
label_800A1510:;
    cpu->gpr[5] = (u32)(s32)(s8)cpu->gpr[5];   /* extsb r5, r5 */
label_800A1514:;
    cpu->gpr[0] = cpu->gpr[0] + cpu->gpr[5];   /* add r0, r0, r5 */
label_800A1518:;
    cpu->gpr[0] = cpu->gpr[4] + cpu->gpr[0];   /* add r0, r4, r0 */
label_800A151C:;
    if ((--cpu->ctr) != 0u) {
        if (cpu->downcount <= tls_oracle_chain_threshold())
            return 0x800A1504u;   /* loop yield: hand the head back */
        goto label_800A1504;
    }   /* 16, 0, 0x800A1504 */
label_800A1520:;
    cpu->downcount -= 6u;   /* the chunk pays this on entry */
    cpu->gpr[6] = cpu->gpr[0] & 0x7FFFFFFFu;   /* rlwinm r6,r0,0,1,31 */
label_800A1524:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)60, cpu->gpr[3]);   /* stw r3,60(r1) */
label_800A1528:;
    cpu->gpr[8] = cpu->gpr[29] + 4u;   /* addi r8,r29,4 */
label_800A152C:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)56, cpu->gpr[6]);   /* stw r6,56(r1) */
label_800A1530:;
    cpu->gpr[7] = mem_read32(cpu, cpu->gpr[29] + (u32)(s32)4);   /* lwz r7,4(r29) */
label_800A1534:;
    goto label_800A1564;   /* b 0x800A1564 */
label_800A1538:;
    cpu->downcount -= 7u;   /* the chunk pays this on entry */
    cpu->gpr[5] = mem_read32(cpu, cpu->gpr[7] + (u32)(s32)20);   /* lwz r5,20(r7) */
label_800A153C:;
    cpu->gpr[4] = mem_read32(cpu, cpu->gpr[7] + (u32)(s32)16);   /* lwz r4,16(r7) */
label_800A1540:;
    { u32 a = ~cpu->gpr[3]; u32 b = cpu->gpr[5];
      u64 wide = (u64)b + (u64)a + 1u;
      cpu->gpr[0] = (u32)wide;
      cpu->xer = (cpu->xer & ~0x20000000u) | (((u32)(wide >> 32) & 1u) << 29); }   /* subfc r0, r3, r5 */
label_800A1544:;
    { u32 a = ~cpu->gpr[6]; u32 b = cpu->gpr[4];
      u32 carry = (cpu->xer >> 29) & 1u;
      u64 wide = (u64)a + (u64)b + carry;
      cpu->gpr[0] = (u32)wide;
      cpu->xer = (cpu->xer & ~0x20000000u) | (((u32)(wide >> 32) & 1u) << 29); }   /* subfe r0, r6, r4 */
label_800A1548:;
    { u32 a = ~cpu->gpr[5]; u32 b = cpu->gpr[5];
      u32 carry = (cpu->xer >> 29) & 1u;
      u64 wide = (u64)a + (u64)b + carry;
      cpu->gpr[0] = (u32)wide;
      cpu->xer = (cpu->xer & ~0x20000000u) | (((u32)(wide >> 32) & 1u) << 29); }   /* subfe r0, r5, r5 */
label_800A154C:;
    cpu->gpr[0] = (u32)(0u - cpu->gpr[0]);   /* neg. */
    { u32 cr_bits = 0; s32 cr_value = (s32)(cpu->gpr[0]);
      if (cr_value < 0)  cr_bits |= 0x8u;
      if (cr_value > 0)  cr_bits |= 0x4u;
      if (cr_value == 0) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }
label_800A1550:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_800A1560;   /* 4, 2, 0x800A1560 */
label_800A1554:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[8] = cpu->gpr[7];   /* or r8, r7, r7 */
label_800A1558:;
    cpu->gpr[7] = mem_read32(cpu, cpu->gpr[7] + (u32)(s32)0);   /* lwz r7,0(r7) */
label_800A155C:;
    goto label_800A1564;   /* b 0x800A1564 */
label_800A1560:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    cpu->gpr[7] = mem_read32(cpu, cpu->gpr[7] + (u32)(s32)4);   /* lwz r7,4(r7) */
label_800A1564:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[7]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r7, 0 */
label_800A1568:;
    if ((cpu->cr & 0x20000000u) == 0u) {
        if (cpu->downcount <= tls_oracle_chain_threshold())
            return 0x800A1538u;   /* loop yield: hand the head back */
        goto label_800A1538;
    }   /* 4, 2, 0x800A1538 */
label_800A156C:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[0] = cpu->gpr[29] + 4u;   /* addi r0,r29,4 */
label_800A1570:;
    { u32 val_a = (u32)(cpu->gpr[8]); u32 val_b = (u32)(cpu->gpr[0]); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplw r8, r0 */
label_800A1574:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_800A1594;   /* 12, 2, 0x800A1594 */
label_800A1578:;
    cpu->downcount -= 7u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[8] + (u32)(s32)20);   /* lwz r0,20(r8) */
label_800A157C:;
    cpu->gpr[4] = mem_read32(cpu, cpu->gpr[8] + (u32)(s32)16);   /* lwz r4,16(r8) */
label_800A1580:;
    { u32 a = ~cpu->gpr[0]; u32 b = cpu->gpr[3];
      u64 wide = (u64)b + (u64)a + 1u;
      cpu->gpr[0] = (u32)wide;
      cpu->xer = (cpu->xer & ~0x20000000u) | (((u32)(wide >> 32) & 1u) << 29); }   /* subfc r0, r0, r3 */
label_800A1584:;
    { u32 a = ~cpu->gpr[4]; u32 b = cpu->gpr[6];
      u32 carry = (cpu->xer >> 29) & 1u;
      u64 wide = (u64)a + (u64)b + carry;
      cpu->gpr[0] = (u32)wide;
      cpu->xer = (cpu->xer & ~0x20000000u) | (((u32)(wide >> 32) & 1u) << 29); }   /* subfe r0, r4, r6 */
label_800A1588:;
    { u32 a = ~cpu->gpr[3]; u32 b = cpu->gpr[3];
      u32 carry = (cpu->xer >> 29) & 1u;
      u64 wide = (u64)a + (u64)b + carry;
      cpu->gpr[0] = (u32)wide;
      cpu->xer = (cpu->xer & ~0x20000000u) | (((u32)(wide >> 32) & 1u) << 29); }   /* subfe r0, r3, r3 */
label_800A158C:;
    cpu->gpr[0] = (u32)(0u - cpu->gpr[0]);   /* neg. */
    { u32 cr_bits = 0; s32 cr_value = (s32)(cpu->gpr[0]);
      if (cr_value < 0)  cr_bits |= 0x8u;
      if (cr_value > 0)  cr_bits |= 0x4u;
      if (cr_value == 0) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }
label_800A1590:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_800A1598;   /* 12, 2, 0x800A1598 */
label_800A1594:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    cpu->gpr[8] = cpu->gpr[29] + 4u;   /* addi r8,r29,4 */
label_800A1598:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[0] = cpu->gpr[29] + 4u;   /* addi r0,r29,4 */
label_800A159C:;
    { u32 val_a = (u32)(cpu->gpr[8]); u32 val_b = (u32)(cpu->gpr[0]); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplw r8, r0 */
label_800A15A0:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_800A1728;   /* 4, 2, 0x800A1728 */
label_800A15A4:;
    cpu->downcount -= 7u;   /* the chunk pays this on entry */
    cpu->gpr[5] = 0x80730000u;   /* lis r5,-32653 */
label_800A15A8:;
    cpu->gpr[3] = cpu->gpr[31];   /* or r3, r31, r31 */
label_800A15AC:;
    cpu->gpr[5] = cpu->gpr[5] + 10088u;   /* addi r5,r5,10088 */
label_800A15B0:;
    cpu->gpr[4] = 6u;   /* li r4,6 */
label_800A15B4:;
    cpu->gpr[6] = cpu->gpr[5];   /* or r6, r5, r5 */
label_800A15B8:;
    cpu->gpr[7] = 0u;   /* li r7,0 */
label_800A15BC:;
    cpu->lr = 0x800A15C0u;   /* continuation of the call at 800A15BC */
    return 0x800846FCu;
label_800A1728:;
    cpu->downcount -= 6u;   /* the chunk pays this on entry */
    cpu->gpr[3] = cpu->gpr[29] + 16u;   /* addi r3,r29,16 */
label_800A172C:;
    cpu->gpr[4] = cpu->gpr[1] + 64u;   /* addi r4,r1,64 */
label_800A1730:;
    cpu->gpr[5] = cpu->gpr[1] + 28u;   /* addi r5,r1,28 */
label_800A1734:;
    cpu->gpr[6] = cpu->gpr[1] + 12u;   /* addi r6,r1,12 */
label_800A1738:;
    cpu->gpr[7] = cpu->gpr[1] + 13u;   /* addi r7,r1,13 */
label_800A173C:;
    cpu->lr = 0x800A1740u;   /* the chunk's bl sets lr before it can suspend */
    { s64 tls_cyc = 0;
      u32 tls_y = tls_native_guest_call_yield(cpu, 0x800A19B8u, &tls_cyc);   /* in-block call 0x800A19B8 */
      cpu->downcount -= tls_cyc;
      if (tls_y) return tls_y;   /* the callee SUSPENDED: hand it over */ }
    if (tls_native_call_continuation(cpu, 0x800A1740u))
        return 0x800A1740u;   /* the callee RETURNED and the chunk's return_dispatch test ends the dispatch at the continuation */
label_800A1740:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[4] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)28);   /* lwz r4,28(r1) */
label_800A1744:;
    { s32 val_a = (s32)(cpu->gpr[4]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r4, 0 */
label_800A1748:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_800A1774;   /* 12, 2, 0x800A1774 */
label_800A174C:;
    cpu->downcount -= 10u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)68);   /* lwz r0,68(r1) */
label_800A1750:;
    cpu->gpr[8] = cpu->gpr[4] + 16u;   /* addi r8,r4,16 */
label_800A1754:;
    cpu->gpr[6] = mem_read32(cpu, cpu->gpr[4] + (u32)(s32)20);   /* lwz r6,20(r4) */
label_800A1758:;
    cpu->gpr[5] = mem_read32(cpu, cpu->gpr[4] + (u32)(s32)16);   /* lwz r5,16(r4) */
label_800A175C:;
    cpu->gpr[4] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)64);   /* lwz r4,64(r1) */
label_800A1760:;
    { u32 a = ~cpu->gpr[0]; u32 b = cpu->gpr[6];
      u64 wide = (u64)b + (u64)a + 1u;
      cpu->gpr[0] = (u32)wide;
      cpu->xer = (cpu->xer & ~0x20000000u) | (((u32)(wide >> 32) & 1u) << 29); }   /* subfc r0, r0, r6 */
label_800A1764:;
    { u32 a = ~cpu->gpr[4]; u32 b = cpu->gpr[5];
      u32 carry = (cpu->xer >> 29) & 1u;
      u64 wide = (u64)a + (u64)b + carry;
      cpu->gpr[0] = (u32)wide;
      cpu->xer = (cpu->xer & ~0x20000000u) | (((u32)(wide >> 32) & 1u) << 29); }   /* subfe r0, r4, r5 */
label_800A1768:;
    { u32 a = ~cpu->gpr[6]; u32 b = cpu->gpr[6];
      u32 carry = (cpu->xer >> 29) & 1u;
      u64 wide = (u64)a + (u64)b + carry;
      cpu->gpr[0] = (u32)wide;
      cpu->xer = (cpu->xer & ~0x20000000u) | (((u32)(wide >> 32) & 1u) << 29); }   /* subfe r0, r6, r6 */
label_800A176C:;
    cpu->gpr[0] = (u32)(0u - cpu->gpr[0]);   /* neg. */
    { u32 cr_bits = 0; s32 cr_value = (s32)(cpu->gpr[0]);
      if (cr_value < 0)  cr_bits |= 0x8u;
      if (cr_value > 0)  cr_bits |= 0x4u;
      if (cr_value == 0) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }
label_800A1770:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_800A17B0;   /* 12, 2, 0x800A17B0 */
label_800A1774:;
    cpu->downcount -= 14u;   /* the chunk pays this on entry */
    cpu->gpr[6] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)64);   /* lwz r6,64(r1) */
label_800A1778:;
    cpu->gpr[0] = 0u;   /* li r0,0 */
label_800A177C:;
    cpu->gpr[5] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)68);   /* lwz r5,68(r1) */
label_800A1780:;
    cpu->gpr[4] = cpu->gpr[3];   /* or r4, r3, r3 */
label_800A1784:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)124, cpu->gpr[5]);   /* stw r5,124(r1) */
label_800A1788:;
    cpu->gpr[3] = cpu->gpr[29] + 16u;   /* addi r3,r29,16 */
label_800A178C:;
    cpu->gpr[5] = mem_read8(cpu, cpu->gpr[1] + (u32)(s32)12);   /* lbz r5,12(r1) */
label_800A1790:;
    cpu->gpr[7] = cpu->gpr[1] + 120u;   /* addi r7,r1,120 */
label_800A1794:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)120, cpu->gpr[6]);   /* stw r6,120(r1) */
label_800A1798:;
    cpu->gpr[6] = mem_read8(cpu, cpu->gpr[1] + (u32)(s32)13);   /* lbz r6,13(r1) */
label_800A179C:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)132, cpu->gpr[0]);   /* stw r0,132(r1) */
label_800A17A0:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)128, cpu->gpr[0]);   /* stw r0,128(r1) */
label_800A17A4:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)136, cpu->gpr[0]);   /* stw r0,136(r1) */
label_800A17A8:;
    cpu->lr = 0x800A17ACu;   /* the chunk's bl */
    goto label_800A1A3C;   /* INLINED: the callee cannot return, so its code is in this region */
label_800A17B0:;
    cpu->downcount -= 12u;   /* the chunk pays this on entry */
    cpu->gpr[7] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)56);   /* lwz r7,56(r1) */
label_800A17B4:;
    cpu->gpr[0] = 1u;   /* li r0,1 */
label_800A17B8:;
    cpu->gpr[4] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)60);   /* lwz r4,60(r1) */
label_800A17BC:;
    cpu->gpr[3] = cpu->gpr[29];   /* or r3, r29, r29 */
label_800A17C0:;
    mem_write32(cpu, cpu->gpr[8] + (u32)(s32)12, cpu->gpr[4]);   /* stw r4,12(r8) */
label_800A17C4:;
    cpu->gpr[4] = cpu->gpr[1] + 56u;   /* addi r4,r1,56 */
label_800A17C8:;
    cpu->gpr[5] = cpu->gpr[1] + 24u;   /* addi r5,r1,24 */
label_800A17CC:;
    cpu->gpr[6] = cpu->gpr[1] + 10u;   /* addi r6,r1,10 */
label_800A17D0:;
    mem_write32(cpu, cpu->gpr[8] + (u32)(s32)8, cpu->gpr[7]);   /* stw r7,8(r8) */
label_800A17D4:;
    cpu->gpr[7] = cpu->gpr[1] + 11u;   /* addi r7,r1,11 */
label_800A17D8:;
    mem_write32(cpu, cpu->gpr[8] + (u32)(s32)16, cpu->gpr[0]);   /* stw r0,16(r8) */
label_800A17DC:;
    cpu->lr = 0x800A17E0u;   /* the chunk's bl sets lr before it can suspend */
    { s64 tls_cyc = 0;
      u32 tls_y = tls_native_guest_call_yield(cpu, 0x800A1934u, &tls_cyc);   /* in-block call 0x800A1934 */
      cpu->downcount -= tls_cyc;
      if (tls_y) return tls_y;   /* the callee SUSPENDED: hand it over */ }
    if (tls_native_call_continuation(cpu, 0x800A17E0u))
        return 0x800A17E0u;   /* the callee RETURNED and the chunk's return_dispatch test ends the dispatch at the continuation */
label_800A17E0:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    cpu->gpr[5] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)24);   /* lwz r5,24(r1) */
label_800A17E4:;
    cpu->gpr[4] = cpu->gpr[3];   /* or r4, r3, r3 */
label_800A17E8:;
    { s32 val_a = (s32)(cpu->gpr[5]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r5, 0 */
label_800A17EC:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_800A1818;   /* 12, 2, 0x800A1818 */
label_800A17F0:;
    cpu->downcount -= 10u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)60);   /* lwz r0,60(r1) */
label_800A17F4:;
    cpu->gpr[7] = cpu->gpr[5] + 16u;   /* addi r7,r5,16 */
label_800A17F8:;
    cpu->gpr[6] = mem_read32(cpu, cpu->gpr[5] + (u32)(s32)20);   /* lwz r6,20(r5) */
label_800A17FC:;
    cpu->gpr[5] = mem_read32(cpu, cpu->gpr[5] + (u32)(s32)16);   /* lwz r5,16(r5) */
label_800A1800:;
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)56);   /* lwz r3,56(r1) */
label_800A1804:;
    { u32 a = ~cpu->gpr[0]; u32 b = cpu->gpr[6];
      u64 wide = (u64)b + (u64)a + 1u;
      cpu->gpr[0] = (u32)wide;
      cpu->xer = (cpu->xer & ~0x20000000u) | (((u32)(wide >> 32) & 1u) << 29); }   /* subfc r0, r0, r6 */
label_800A1808:;
    { u32 a = ~cpu->gpr[3]; u32 b = cpu->gpr[5];
      u32 carry = (cpu->xer >> 29) & 1u;
      u64 wide = (u64)a + (u64)b + carry;
      cpu->gpr[0] = (u32)wide;
      cpu->xer = (cpu->xer & ~0x20000000u) | (((u32)(wide >> 32) & 1u) << 29); }   /* subfe r0, r3, r5 */
label_800A180C:;
    { u32 a = ~cpu->gpr[6]; u32 b = cpu->gpr[6];
      u32 carry = (cpu->xer >> 29) & 1u;
      u64 wide = (u64)a + (u64)b + carry;
      cpu->gpr[0] = (u32)wide;
      cpu->xer = (cpu->xer & ~0x20000000u) | (((u32)(wide >> 32) & 1u) << 29); }   /* subfe r0, r6, r6 */
label_800A1810:;
    cpu->gpr[0] = (u32)(0u - cpu->gpr[0]);   /* neg. */
    { u32 cr_bits = 0; s32 cr_value = (s32)(cpu->gpr[0]);
      if (cr_value < 0)  cr_bits |= 0x8u;
      if (cr_value > 0)  cr_bits |= 0x4u;
      if (cr_value == 0) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }
label_800A1814:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_800A184C;   /* 12, 2, 0x800A184C */
label_800A1818:;
    cpu->downcount -= 12u;   /* the chunk pays this on entry */
    cpu->gpr[6] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)56);   /* lwz r6,56(r1) */
label_800A181C:;
    cpu->gpr[0] = 0u;   /* li r0,0 */
label_800A1820:;
    cpu->gpr[5] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)60);   /* lwz r5,60(r1) */
label_800A1824:;
    cpu->gpr[3] = cpu->gpr[29];   /* or r3, r29, r29 */
label_800A1828:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)92, cpu->gpr[5]);   /* stw r5,92(r1) */
label_800A182C:;
    cpu->gpr[7] = cpu->gpr[1] + 88u;   /* addi r7,r1,88 */
label_800A1830:;
    cpu->gpr[5] = mem_read8(cpu, cpu->gpr[1] + (u32)(s32)10);   /* lbz r5,10(r1) */
label_800A1834:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)88, cpu->gpr[6]);   /* stw r6,88(r1) */
label_800A1838:;
    cpu->gpr[6] = mem_read8(cpu, cpu->gpr[1] + (u32)(s32)11);   /* lbz r6,11(r1) */
label_800A183C:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)96, cpu->gpr[0]);   /* stw r0,96(r1) */
label_800A1840:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)100, cpu->gpr[0]);   /* stw r0,100(r1) */
label_800A1844:;
    cpu->lr = 0x800A1848u;   /* the chunk's bl */
    goto label_800A1CE4;   /* INLINED: the callee cannot return, so its code is in this region */
label_800A184C:;
    cpu->downcount -= 10u;   /* the chunk pays this on entry */
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[7] + (u32)(s32)12);   /* lwz r3,12(r7) */
label_800A1850:;
    cpu->gpr[0] = cpu->gpr[3] + 1u;   /* addi r0,r3,1 */
label_800A1854:;
    mem_write32(cpu, cpu->gpr[7] + (u32)(s32)12, cpu->gpr[0]);   /* stw r0,12(r7) */
label_800A1858:;
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)64);   /* lwz r3,64(r1) */
label_800A185C:;
    cpu->gpr[4] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)68);   /* lwz r4,68(r1) */
label_800A1860:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[7] + (u32)(s32)8);   /* lwz r0,8(r7) */
label_800A1864:;
    mem_write32(cpu, cpu->gpr[28] + (u32)(s32)0, cpu->gpr[0]);   /* stw r0,0(r28) */
label_800A1868:;
    mem_write32(cpu, cpu->gpr[28] + (u32)(s32)12, cpu->gpr[4]);   /* stw r4,12(r28) */
label_800A186C:;
    mem_write32(cpu, cpu->gpr[28] + (u32)(s32)8, cpu->gpr[3]);   /* stw r3,8(r28) */
label_800A1870:;
    goto label_800A1920;   /* b 0x800A1920 */
label_800A1920:;
    cpu->downcount -= 16u;   /* the chunk pays this on entry */
    { u32 ea = cpu->gpr[1] + (u32)(s32)684; for (u32 k = 27u; k < 32u; k++) cpu->gpr[k] = mem_read32(cpu, ea + 4u * (k - 27u)); }   /* lmw r27, 684(r1) */
label_800A1924:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)708);   /* lwz r0,708(r1) */
label_800A1928:;
    cpu->lr = cpu->gpr[0];   /* mtlr r0 */
label_800A192C:;
    cpu->gpr[1] = cpu->gpr[1] + 704u;   /* addi r1,r1,704 */
label_800A1930:;
    return cpu->lr;   /* blr */
label_800A1A3C:;
    cpu->downcount -= 23u;   /* the chunk pays this on entry */
    { u32 ea = cpu->gpr[1] + (u32)(s32)-48; mem_write32(cpu, ea, cpu->gpr[1]); cpu->gpr[1] = ea; }   /* stwu r1, -48(r1) */
label_800A1A40:;
    cpu->gpr[0] = cpu->lr;   /* mflr r0 */
label_800A1A44:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)52, cpu->gpr[0]);   /* stw r0,52(r1) */
label_800A1A48:;
    { u32 ea = cpu->gpr[1] + (u32)(s32)24; for (u32 k = 26u; k < 32u; k++) mem_write32(cpu, ea + 4u * (k - 26u), cpu->gpr[k]); }   /* stmw r26, 24(r1) */
label_800A1A4C:;
    cpu->gpr[28] = cpu->gpr[3];   /* or r28, r3, r3 */
label_800A1A50:;
    cpu->gpr[29] = cpu->gpr[4];   /* or r29, r4, r4 */
label_800A1A54:;
    cpu->gpr[30] = cpu->gpr[5];   /* or r30, r5, r5 */
label_800A1A58:;
    cpu->gpr[31] = cpu->gpr[6];   /* or r31, r6, r6 */
label_800A1A5C:;
    cpu->gpr[26] = cpu->gpr[7];   /* or r26, r7, r7 */
label_800A1A60:;
    cpu->gpr[8] = mem_read32(cpu, cpu->gpr[3] + (u32)(s32)0);   /* lwz r8,0(r3) */
label_800A1A64:;
    cpu->gpr[0] = cpu->gpr[8] + 0x00010000u;   /* addis r0,r8,1 */
label_800A1A68:;
    { u32 val_a = (u32)(cpu->gpr[0]); u32 val_b = (u32)(65535u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplwi r0, 0xFFFF */
label_800A1A6C:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_800A1A94;   /* 4, 2, 0x800A1A94 */
label_800A1A70:;
    cpu->downcount -= 8u;   /* the chunk pays this on entry */
    cpu->gpr[4] = 0x80730000u;   /* lis r4,-32653 */
label_800A1A74:;
    cpu->gpr[3] = 0x807C0000u;   /* lis r3,-32644 */
label_800A1A78:;
    cpu->gpr[4] = cpu->gpr[4] + 10088u;   /* addi r4,r4,10088 */
label_800A1A7C:;
    cpu->gpr[3] = cpu->gpr[3] + 4294946600u;   /* addi r3,r3,-20696 */
label_800A1A80:;
    cpu->gpr[4] = cpu->gpr[4] + 1u;   /* addi r4,r4,1 */
label_800A1A84:;
    cpu->gpr[3] = cpu->gpr[3] + 160u;   /* addi r3,r3,160 */
label_800A1A88:;
    { u32 a = (cpu->cr >> (31u - 6u)) & 1u;
      u32 b = (cpu->cr >> (31u - 6u)) & 1u;
      u32 mask = 0x02000000u;
      u32 value = (a ^ b) & 1u;
      cpu->cr = (cpu->cr & ~mask) | (value ? mask : 0u); }   /* crxor 6, 6, 6 */
label_800A1A8C:;
    cpu->lr = 0x800A1A90u;   /* continuation of the call at 800A1A8C */
    return 0x80680770u;
label_800A1A94:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    cpu->gpr[3] = 40u;   /* li r3,40 */
label_800A1A98:;
    cpu->lr = 0x800A1A9Cu;   /* continuation of the call at 800A1A98 */
    return 0x800844D8u;
label_800A1CE4:;
    cpu->downcount -= 23u;   /* the chunk pays this on entry */
    { u32 ea = cpu->gpr[1] + (u32)(s32)-48; mem_write32(cpu, ea, cpu->gpr[1]); cpu->gpr[1] = ea; }   /* stwu r1, -48(r1) */
label_800A1CE8:;
    cpu->gpr[0] = cpu->lr;   /* mflr r0 */
label_800A1CEC:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)52, cpu->gpr[0]);   /* stw r0,52(r1) */
label_800A1CF0:;
    { u32 ea = cpu->gpr[1] + (u32)(s32)24; for (u32 k = 26u; k < 32u; k++) mem_write32(cpu, ea + 4u * (k - 26u), cpu->gpr[k]); }   /* stmw r26, 24(r1) */
label_800A1CF4:;
    cpu->gpr[28] = cpu->gpr[3];   /* or r28, r3, r3 */
label_800A1CF8:;
    cpu->gpr[29] = cpu->gpr[4];   /* or r29, r4, r4 */
label_800A1CFC:;
    cpu->gpr[30] = cpu->gpr[5];   /* or r30, r5, r5 */
label_800A1D00:;
    cpu->gpr[31] = cpu->gpr[6];   /* or r31, r6, r6 */
label_800A1D04:;
    cpu->gpr[26] = cpu->gpr[7];   /* or r26, r7, r7 */
label_800A1D08:;
    cpu->gpr[8] = mem_read32(cpu, cpu->gpr[3] + (u32)(s32)0);   /* lwz r8,0(r3) */
label_800A1D0C:;
    cpu->gpr[0] = cpu->gpr[8] + 0x00010000u;   /* addis r0,r8,1 */
label_800A1D10:;
    { u32 val_a = (u32)(cpu->gpr[0]); u32 val_b = (u32)(65535u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplwi r0, 0xFFFF */
label_800A1D14:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_800A1D3C;   /* 4, 2, 0x800A1D3C */
label_800A1D18:;
    cpu->downcount -= 8u;   /* the chunk pays this on entry */
    cpu->gpr[4] = 0x80730000u;   /* lis r4,-32653 */
label_800A1D1C:;
    cpu->gpr[3] = 0x807C0000u;   /* lis r3,-32644 */
label_800A1D20:;
    cpu->gpr[4] = cpu->gpr[4] + 10088u;   /* addi r4,r4,10088 */
label_800A1D24:;
    cpu->gpr[3] = cpu->gpr[3] + 4294946600u;   /* addi r3,r3,-20696 */
label_800A1D28:;
    cpu->gpr[4] = cpu->gpr[4] + 1u;   /* addi r4,r4,1 */
label_800A1D2C:;
    cpu->gpr[3] = cpu->gpr[3] + 160u;   /* addi r3,r3,160 */
label_800A1D30:;
    { u32 a = (cpu->cr >> (31u - 6u)) & 1u;
      u32 b = (cpu->cr >> (31u - 6u)) & 1u;
      u32 mask = 0x02000000u;
      u32 value = (a ^ b) & 1u;
      cpu->cr = (cpu->cr & ~mask) | (value ? mask : 0u); }   /* crxor 6, 6, 6 */
label_800A1D34:;
    cpu->lr = 0x800A1D38u;   /* continuation of the call at 800A1D34 */
    return 0x80680770u;
label_800A1D3C:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    cpu->gpr[3] = 32u;   /* li r3,32 */
label_800A1D40:;
    cpu->lr = 0x800A1D44u;   /* continuation of the call at 800A1D40 */
    return 0x800844D8u;
}

u32 tls_native_fn_800A15C0(CPUState* cpu) {
    cpu->gpr[30] = cpu->gpr[3];   /* or r30, r3, r3 */
    cpu->gpr[5] = cpu->gpr[31];   /* or r5, r31, r31 */
    cpu->gpr[4] = cpu->gpr[1] + 168u;   /* addi r4,r1,168 */
    cpu->lr = 0x800A15D0u;
    return 0x800062F8u;
}

u32 tls_native_fn_800A15D0(CPUState* cpu) {
    goto label_800A15D0;   /* the region is a graph: enter at the row's pc */
label_800A15D0:;
    cpu->gpr[3] = cpu->gpr[29];   /* or r3, r29, r29 */
label_800A15D4:;
    cpu->gpr[4] = cpu->gpr[1] + 56u;   /* addi r4,r1,56 */
label_800A15D8:;
    cpu->gpr[5] = cpu->gpr[1] + 36u;   /* addi r5,r1,36 */
label_800A15DC:;
    cpu->gpr[6] = cpu->gpr[1] + 16u;   /* addi r6,r1,16 */
label_800A15E0:;
    cpu->gpr[7] = cpu->gpr[1] + 17u;   /* addi r7,r1,17 */
label_800A15E4:;
    tls_native_guest_call(cpu, 0x800A1934u);   /* in-block call 0x800A1934 */
label_800A15E8:;
    cpu->gpr[5] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)36);   /* lwz r5,36(r1) */
label_800A15EC:;
    cpu->gpr[4] = cpu->gpr[3];   /* or r4, r3, r3 */
label_800A15F0:;
    { s32 val_a = (s32)(cpu->gpr[5]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r5, 0 */
label_800A15F4:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_800A1620;   /* 12, 2, 0x800A1620 */
label_800A15F8:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)60);   /* lwz r0,60(r1) */
label_800A15FC:;
    cpu->gpr[8] = cpu->gpr[5] + 16u;   /* addi r8,r5,16 */
label_800A1600:;
    cpu->gpr[6] = mem_read32(cpu, cpu->gpr[5] + (u32)(s32)20);   /* lwz r6,20(r5) */
label_800A1604:;
    cpu->gpr[5] = mem_read32(cpu, cpu->gpr[5] + (u32)(s32)16);   /* lwz r5,16(r5) */
label_800A1608:;
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)56);   /* lwz r3,56(r1) */
label_800A160C:;
    { u32 a = ~cpu->gpr[0]; u32 b = cpu->gpr[6];
      u64 wide = (u64)b + (u64)a + 1u;
      cpu->gpr[0] = (u32)wide;
      cpu->xer = (cpu->xer & ~0x20000000u) | (((u32)(wide >> 32) & 1u) << 29); }   /* subfc r0, r0, r6 */
label_800A1610:;
    { u32 a = ~cpu->gpr[3]; u32 b = cpu->gpr[5];
      u32 carry = (cpu->xer >> 29) & 1u;
      u64 wide = (u64)a + (u64)b + carry;
      cpu->gpr[0] = (u32)wide;
      cpu->xer = (cpu->xer & ~0x20000000u) | (((u32)(wide >> 32) & 1u) << 29); }   /* subfe r0, r3, r5 */
label_800A1614:;
    { u32 a = ~cpu->gpr[6]; u32 b = cpu->gpr[6];
      u32 carry = (cpu->xer >> 29) & 1u;
      u64 wide = (u64)a + (u64)b + carry;
      cpu->gpr[0] = (u32)wide;
      cpu->xer = (cpu->xer & ~0x20000000u) | (((u32)(wide >> 32) & 1u) << 29); }   /* subfe r0, r6, r6 */
label_800A1618:;
    cpu->gpr[0] = (u32)(0u - cpu->gpr[0]);   /* neg. */
    { u32 cr_bits = 0; s32 cr_value = (s32)(cpu->gpr[0]);
      if (cr_value < 0)  cr_bits |= 0x8u;
      if (cr_value > 0)  cr_bits |= 0x4u;
      if (cr_value == 0) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }
label_800A161C:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_800A1654;   /* 12, 2, 0x800A1654 */
label_800A1620:;
    cpu->gpr[6] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)56);   /* lwz r6,56(r1) */
label_800A1624:;
    cpu->gpr[0] = 0u;   /* li r0,0 */
label_800A1628:;
    cpu->gpr[5] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)60);   /* lwz r5,60(r1) */
label_800A162C:;
    cpu->gpr[3] = cpu->gpr[29];   /* or r3, r29, r29 */
label_800A1630:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)108, cpu->gpr[5]);   /* stw r5,108(r1) */
label_800A1634:;
    cpu->gpr[7] = cpu->gpr[1] + 104u;   /* addi r7,r1,104 */
label_800A1638:;
    cpu->gpr[5] = mem_read8(cpu, cpu->gpr[1] + (u32)(s32)16);   /* lbz r5,16(r1) */
label_800A163C:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)104, cpu->gpr[6]);   /* stw r6,104(r1) */
label_800A1640:;
    cpu->gpr[6] = mem_read8(cpu, cpu->gpr[1] + (u32)(s32)17);   /* lbz r6,17(r1) */
label_800A1644:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)112, cpu->gpr[0]);   /* stw r0,112(r1) */
label_800A1648:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)116, cpu->gpr[0]);   /* stw r0,116(r1) */
label_800A164C:;
    cpu->lr = 0x800A1650u;   /* the chunk's bl */
    goto label_800A1CE4;   /* INLINED: the callee cannot return, so its code is in this region */
label_800A1654:;
    mem_write32(cpu, cpu->gpr[8] + (u32)(s32)8, cpu->gpr[30]);   /* stw r30,8(r8) */
label_800A1658:;
    cpu->gpr[0] = 1u;   /* li r0,1 */
label_800A165C:;
    cpu->gpr[3] = cpu->gpr[29] + 16u;   /* addi r3,r29,16 */
label_800A1660:;
    cpu->gpr[4] = cpu->gpr[1] + 64u;   /* addi r4,r1,64 */
label_800A1664:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)40, cpu->gpr[30]);   /* stw r30,40(r1) */
label_800A1668:;
    cpu->gpr[5] = cpu->gpr[1] + 32u;   /* addi r5,r1,32 */
label_800A166C:;
    cpu->gpr[6] = cpu->gpr[1] + 14u;   /* addi r6,r1,14 */
label_800A1670:;
    cpu->gpr[7] = cpu->gpr[1] + 15u;   /* addi r7,r1,15 */
label_800A1674:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)44, cpu->gpr[0]);   /* stw r0,44(r1) */
label_800A1678:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)48, cpu->gpr[30]);   /* stw r30,48(r1) */
label_800A167C:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)52, cpu->gpr[0]);   /* stw r0,52(r1) */
label_800A1680:;
    mem_write32(cpu, cpu->gpr[8] + (u32)(s32)12, cpu->gpr[0]);   /* stw r0,12(r8) */
label_800A1684:;
    tls_native_guest_call(cpu, 0x800A19B8u);   /* in-block call 0x800A19B8 */
label_800A1688:;
    cpu->gpr[4] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)32);   /* lwz r4,32(r1) */
label_800A168C:;
    { s32 val_a = (s32)(cpu->gpr[4]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r4, 0 */
label_800A1690:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_800A16BC;   /* 12, 2, 0x800A16BC */
label_800A1694:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)68);   /* lwz r0,68(r1) */
label_800A1698:;
    cpu->gpr[7] = cpu->gpr[4] + 16u;   /* addi r7,r4,16 */
label_800A169C:;
    cpu->gpr[6] = mem_read32(cpu, cpu->gpr[4] + (u32)(s32)20);   /* lwz r6,20(r4) */
label_800A16A0:;
    cpu->gpr[5] = mem_read32(cpu, cpu->gpr[4] + (u32)(s32)16);   /* lwz r5,16(r4) */
label_800A16A4:;
    cpu->gpr[4] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)64);   /* lwz r4,64(r1) */
label_800A16A8:;
    { u32 a = ~cpu->gpr[0]; u32 b = cpu->gpr[6];
      u64 wide = (u64)b + (u64)a + 1u;
      cpu->gpr[0] = (u32)wide;
      cpu->xer = (cpu->xer & ~0x20000000u) | (((u32)(wide >> 32) & 1u) << 29); }   /* subfc r0, r0, r6 */
label_800A16AC:;
    { u32 a = ~cpu->gpr[4]; u32 b = cpu->gpr[5];
      u32 carry = (cpu->xer >> 29) & 1u;
      u64 wide = (u64)a + (u64)b + carry;
      cpu->gpr[0] = (u32)wide;
      cpu->xer = (cpu->xer & ~0x20000000u) | (((u32)(wide >> 32) & 1u) << 29); }   /* subfe r0, r4, r5 */
label_800A16B0:;
    { u32 a = ~cpu->gpr[6]; u32 b = cpu->gpr[6];
      u32 carry = (cpu->xer >> 29) & 1u;
      u64 wide = (u64)a + (u64)b + carry;
      cpu->gpr[0] = (u32)wide;
      cpu->xer = (cpu->xer & ~0x20000000u) | (((u32)(wide >> 32) & 1u) << 29); }   /* subfe r0, r6, r6 */
label_800A16B4:;
    cpu->gpr[0] = (u32)(0u - cpu->gpr[0]);   /* neg. */
    { u32 cr_bits = 0; s32 cr_value = (s32)(cpu->gpr[0]);
      if (cr_value < 0)  cr_bits |= 0x8u;
      if (cr_value > 0)  cr_bits |= 0x4u;
      if (cr_value == 0) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }
label_800A16B8:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_800A16F8;   /* 12, 2, 0x800A16F8 */
label_800A16BC:;
    cpu->gpr[6] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)64);   /* lwz r6,64(r1) */
label_800A16C0:;
    cpu->gpr[0] = 0u;   /* li r0,0 */
label_800A16C4:;
    cpu->gpr[5] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)68);   /* lwz r5,68(r1) */
label_800A16C8:;
    cpu->gpr[4] = cpu->gpr[3];   /* or r4, r3, r3 */
label_800A16CC:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)148, cpu->gpr[5]);   /* stw r5,148(r1) */
label_800A16D0:;
    cpu->gpr[3] = cpu->gpr[29] + 16u;   /* addi r3,r29,16 */
label_800A16D4:;
    cpu->gpr[5] = mem_read8(cpu, cpu->gpr[1] + (u32)(s32)14);   /* lbz r5,14(r1) */
label_800A16D8:;
    cpu->gpr[7] = cpu->gpr[1] + 144u;   /* addi r7,r1,144 */
label_800A16DC:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)144, cpu->gpr[6]);   /* stw r6,144(r1) */
label_800A16E0:;
    cpu->gpr[6] = mem_read8(cpu, cpu->gpr[1] + (u32)(s32)15);   /* lbz r6,15(r1) */
label_800A16E4:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)156, cpu->gpr[0]);   /* stw r0,156(r1) */
label_800A16E8:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)152, cpu->gpr[0]);   /* stw r0,152(r1) */
label_800A16EC:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)160, cpu->gpr[0]);   /* stw r0,160(r1) */
label_800A16F0:;
    cpu->lr = 0x800A16F4u;   /* the chunk's bl */
    goto label_800A1A3C;   /* INLINED: the callee cannot return, so its code is in this region */
label_800A16F8:;
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)56);   /* lwz r3,56(r1) */
label_800A16FC:;
    cpu->gpr[0] = 1u;   /* li r0,1 */
label_800A1700:;
    cpu->gpr[4] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)60);   /* lwz r4,60(r1) */
label_800A1704:;
    mem_write32(cpu, cpu->gpr[7] + (u32)(s32)12, cpu->gpr[4]);   /* stw r4,12(r7) */
label_800A1708:;
    mem_write32(cpu, cpu->gpr[7] + (u32)(s32)8, cpu->gpr[3]);   /* stw r3,8(r7) */
label_800A170C:;
    mem_write32(cpu, cpu->gpr[7] + (u32)(s32)16, cpu->gpr[0]);   /* stw r0,16(r7) */
label_800A1710:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)64);   /* lwz r0,64(r1) */
label_800A1714:;
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)68);   /* lwz r3,68(r1) */
label_800A1718:;
    mem_write32(cpu, cpu->gpr[28] + (u32)(s32)12, cpu->gpr[3]);   /* stw r3,12(r28) */
label_800A171C:;
    mem_write32(cpu, cpu->gpr[28] + (u32)(s32)0, cpu->gpr[30]);   /* stw r30,0(r28) */
label_800A1720:;
    mem_write32(cpu, cpu->gpr[28] + (u32)(s32)8, cpu->gpr[0]);   /* stw r0,8(r28) */
label_800A1724:;
    goto label_800A1920;   /* b 0x800A1920 */
label_800A1920:;
    { u32 ea = cpu->gpr[1] + (u32)(s32)684; for (u32 k = 27u; k < 32u; k++) cpu->gpr[k] = mem_read32(cpu, ea + 4u * (k - 27u)); }   /* lmw r27, 684(r1) */
label_800A1924:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)708);   /* lwz r0,708(r1) */
label_800A1928:;
    cpu->lr = cpu->gpr[0];   /* mtlr r0 */
label_800A192C:;
    cpu->gpr[1] = cpu->gpr[1] + 704u;   /* addi r1,r1,704 */
label_800A1930:;
    return cpu->lr;   /* blr */
label_800A1A3C:;
    { u32 ea = cpu->gpr[1] + (u32)(s32)-48; mem_write32(cpu, ea, cpu->gpr[1]); cpu->gpr[1] = ea; }   /* stwu r1, -48(r1) */
label_800A1A40:;
    cpu->gpr[0] = cpu->lr;   /* mflr r0 */
label_800A1A44:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)52, cpu->gpr[0]);   /* stw r0,52(r1) */
label_800A1A48:;
    { u32 ea = cpu->gpr[1] + (u32)(s32)24; for (u32 k = 26u; k < 32u; k++) mem_write32(cpu, ea + 4u * (k - 26u), cpu->gpr[k]); }   /* stmw r26, 24(r1) */
label_800A1A4C:;
    cpu->gpr[28] = cpu->gpr[3];   /* or r28, r3, r3 */
label_800A1A50:;
    cpu->gpr[29] = cpu->gpr[4];   /* or r29, r4, r4 */
label_800A1A54:;
    cpu->gpr[30] = cpu->gpr[5];   /* or r30, r5, r5 */
label_800A1A58:;
    cpu->gpr[31] = cpu->gpr[6];   /* or r31, r6, r6 */
label_800A1A5C:;
    cpu->gpr[26] = cpu->gpr[7];   /* or r26, r7, r7 */
label_800A1A60:;
    cpu->gpr[8] = mem_read32(cpu, cpu->gpr[3] + (u32)(s32)0);   /* lwz r8,0(r3) */
label_800A1A64:;
    cpu->gpr[0] = cpu->gpr[8] + 0x00010000u;   /* addis r0,r8,1 */
label_800A1A68:;
    { u32 val_a = (u32)(cpu->gpr[0]); u32 val_b = (u32)(65535u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplwi r0, 0xFFFF */
label_800A1A6C:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_800A1A94;   /* 4, 2, 0x800A1A94 */
label_800A1A70:;
    cpu->gpr[4] = 0x80730000u;   /* lis r4,-32653 */
label_800A1A74:;
    cpu->gpr[3] = 0x807C0000u;   /* lis r3,-32644 */
label_800A1A78:;
    cpu->gpr[4] = cpu->gpr[4] + 10088u;   /* addi r4,r4,10088 */
label_800A1A7C:;
    cpu->gpr[3] = cpu->gpr[3] + 4294946600u;   /* addi r3,r3,-20696 */
label_800A1A80:;
    cpu->gpr[4] = cpu->gpr[4] + 1u;   /* addi r4,r4,1 */
label_800A1A84:;
    cpu->gpr[3] = cpu->gpr[3] + 160u;   /* addi r3,r3,160 */
label_800A1A88:;
    { u32 a = (cpu->cr >> (31u - 6u)) & 1u;
      u32 b = (cpu->cr >> (31u - 6u)) & 1u;
      u32 mask = 0x02000000u;
      u32 value = (a ^ b) & 1u;
      cpu->cr = (cpu->cr & ~mask) | (value ? mask : 0u); }   /* crxor 6, 6, 6 */
label_800A1A8C:;
    cpu->lr = 0x800A1A90u;   /* continuation of the call at 800A1A8C */
    return 0x80680770u;
label_800A1A94:;
    cpu->gpr[3] = 40u;   /* li r3,40 */
label_800A1A98:;
    cpu->lr = 0x800A1A9Cu;   /* continuation of the call at 800A1A98 */
    return 0x800844D8u;
label_800A1CE4:;
    { u32 ea = cpu->gpr[1] + (u32)(s32)-48; mem_write32(cpu, ea, cpu->gpr[1]); cpu->gpr[1] = ea; }   /* stwu r1, -48(r1) */
label_800A1CE8:;
    cpu->gpr[0] = cpu->lr;   /* mflr r0 */
label_800A1CEC:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)52, cpu->gpr[0]);   /* stw r0,52(r1) */
label_800A1CF0:;
    { u32 ea = cpu->gpr[1] + (u32)(s32)24; for (u32 k = 26u; k < 32u; k++) mem_write32(cpu, ea + 4u * (k - 26u), cpu->gpr[k]); }   /* stmw r26, 24(r1) */
label_800A1CF4:;
    cpu->gpr[28] = cpu->gpr[3];   /* or r28, r3, r3 */
label_800A1CF8:;
    cpu->gpr[29] = cpu->gpr[4];   /* or r29, r4, r4 */
label_800A1CFC:;
    cpu->gpr[30] = cpu->gpr[5];   /* or r30, r5, r5 */
label_800A1D00:;
    cpu->gpr[31] = cpu->gpr[6];   /* or r31, r6, r6 */
label_800A1D04:;
    cpu->gpr[26] = cpu->gpr[7];   /* or r26, r7, r7 */
label_800A1D08:;
    cpu->gpr[8] = mem_read32(cpu, cpu->gpr[3] + (u32)(s32)0);   /* lwz r8,0(r3) */
label_800A1D0C:;
    cpu->gpr[0] = cpu->gpr[8] + 0x00010000u;   /* addis r0,r8,1 */
label_800A1D10:;
    { u32 val_a = (u32)(cpu->gpr[0]); u32 val_b = (u32)(65535u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplwi r0, 0xFFFF */
label_800A1D14:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_800A1D3C;   /* 4, 2, 0x800A1D3C */
label_800A1D18:;
    cpu->gpr[4] = 0x80730000u;   /* lis r4,-32653 */
label_800A1D1C:;
    cpu->gpr[3] = 0x807C0000u;   /* lis r3,-32644 */
label_800A1D20:;
    cpu->gpr[4] = cpu->gpr[4] + 10088u;   /* addi r4,r4,10088 */
label_800A1D24:;
    cpu->gpr[3] = cpu->gpr[3] + 4294946600u;   /* addi r3,r3,-20696 */
label_800A1D28:;
    cpu->gpr[4] = cpu->gpr[4] + 1u;   /* addi r4,r4,1 */
label_800A1D2C:;
    cpu->gpr[3] = cpu->gpr[3] + 160u;   /* addi r3,r3,160 */
label_800A1D30:;
    { u32 a = (cpu->cr >> (31u - 6u)) & 1u;
      u32 b = (cpu->cr >> (31u - 6u)) & 1u;
      u32 mask = 0x02000000u;
      u32 value = (a ^ b) & 1u;
      cpu->cr = (cpu->cr & ~mask) | (value ? mask : 0u); }   /* crxor 6, 6, 6 */
label_800A1D34:;
    cpu->lr = 0x800A1D38u;   /* continuation of the call at 800A1D34 */
    return 0x80680770u;
label_800A1D3C:;
    cpu->gpr[3] = 32u;   /* li r3,32 */
label_800A1D40:;
    cpu->lr = 0x800A1D44u;   /* continuation of the call at 800A1D40 */
    return 0x800844D8u;
}
