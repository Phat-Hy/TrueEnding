/* Port of fn_802371BC (0x802371BC, game_res_msg.c) - 1 of its pieces, EMITTED by tools/port_emit_pieces.py from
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
// PORT-ROW: 0x802371BC  tls_native_fn_802371BC  pc  none  yield:0x802371BC,yield:0x802371EC,yield:0x8023723C,yield:0x802372B0,yield:0x802372DC,yield:0x80237320,yield:0x80237350,yield:0x80237448,yield:0x802374D0   # piece 0 (returns cpu->lr)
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

u32 tls_native_fn_802371BC(CPUState* cpu) {
    goto label_802371BC;   /* the region is a graph: enter at the row's pc */
label_802371BC:;
    cpu->downcount -= 19u;   /* the chunk pays this on entry */
    { u32 ea = cpu->gpr[1] + (u32)(s32)-48; mem_write32(cpu, ea, cpu->gpr[1]); cpu->gpr[1] = ea; }   /* stwu r1, -48(r1) */
label_802371C0:;
    cpu->gpr[0] = cpu->lr;   /* mflr r0 */
label_802371C4:;
    { s32 val_a = (s32)(cpu->gpr[4]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r4, 0 */
label_802371C8:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)52, cpu->gpr[0]);   /* stw r0,52(r1) */
label_802371CC:;
    { u32 ea = cpu->gpr[1] + (u32)(s32)20; for (u32 k = 25u; k < 32u; k++) mem_write32(cpu, ea + 4u * (k - 25u), cpu->gpr[k]); }   /* stmw r25, 20(r1) */
label_802371D0:;
    cpu->gpr[27] = cpu->gpr[3];   /* or r27, r3, r3 */
label_802371D4:;
    cpu->gpr[28] = cpu->gpr[4];   /* or r28, r4, r4 */
label_802371D8:;
    cpu->gpr[30] = 0u;   /* li r30,0 */
label_802371DC:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_80237500;   /* 12, 2, 0x80237500 */
label_802371E0:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[31] = 0x00010000u;   /* lis r31,1 */
label_802371E4:;
    cpu->gpr[26] = 0xFF000000u;   /* lis r26,-256 */
label_802371E8:;
    goto label_802374F4;   /* b 0x802374F4 */
label_802371EC:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 0 */
label_802371F0:;
    cpu->gpr[29] = (u32)(s32)(s16)mem_read16(cpu, cpu->gpr[28] + (u32)(s32)2);   /* lha r29,2(r28) */
label_802371F4:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_8023721C;   /* 12, 2, 0x8023721C */
label_802371F8:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(1u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 1 */
label_802371FC:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_80237228;   /* 12, 2, 0x80237228 */
label_80237200:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(2u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 2 */
label_80237204:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_802372C8;   /* 12, 2, 0x802372C8 */
label_80237208:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(3u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 3 */
label_8023720C:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_80237338;   /* 12, 2, 0x80237338 */
label_80237210:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(4u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 4 */
label_80237214:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_802374C8;   /* 12, 2, 0x802374C8 */
label_80237218:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    goto label_802374F0;   /* b 0x802374F0 */
label_8023721C:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[27] = cpu->gpr[27] + cpu->gpr[29];   /* add r27, r27, r29 */
label_80237220:;
    cpu->gpr[30] = cpu->gpr[30] + cpu->gpr[29];   /* add r30, r30, r29 */
label_80237224:;
    goto label_802374F0;   /* b 0x802374F0 */
label_80237228:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[29]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r29, 0 */
label_8023722C:;
    if ((cpu->cr & 0x40000000u) == 0u) goto label_802374F0;   /* 4, 1, 0x802374F0 */
label_80237230:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    cpu->gpr[0] = tls_rotl32(cpu->gpr[29], 29) & 0x1FFFFFFFu;   /* rlwinm. r0, r29, 29, 3, 31 */
    { u32 cr_bits = 0; s32 cr_value = (s32)(cpu->gpr[0]);
      if (cr_value < 0)  cr_bits |= 0x8u;
      if (cr_value > 0)  cr_bits |= 0x4u;
      if (cr_value == 0) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }
label_80237234:;
    cpu->ctr = cpu->gpr[0];   /* mtctr r0 */
label_80237238:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_802372AC;   /* 12, 2, 0x802372AC */
label_8023723C:;
    cpu->downcount -= 26u;   /* the chunk pays this on entry */
    cpu->gpr[3] = mem_read16(cpu, cpu->gpr[27] + (u32)(s32)0);   /* lhz r3,0(r27) */
label_80237240:;
    cpu->gpr[0] = cpu->gpr[27] + 2u;   /* addi r0,r27,2 */
label_80237244:;
    { u32 ea = cpu->gpr[27]; u16 v = (u16)cpu->gpr[3]; mem_write8(cpu, ea, (u8)(v & 0xFFu)); mem_write8(cpu, ea + 1u, (u8)(v >> 8)); }   /* sthbrx r3, r0, r27 */
label_80237248:;
    cpu->gpr[30] = cpu->gpr[30] + 16u;   /* addi r30,r30,16 */
label_8023724C:;
    cpu->gpr[3] = mem_read16(cpu, cpu->gpr[27] + (u32)(s32)2);   /* lhz r3,2(r27) */
label_80237250:;
    { u32 ea = cpu->gpr[0]; u16 v = (u16)cpu->gpr[3]; mem_write8(cpu, ea, (u8)(v & 0xFFu)); mem_write8(cpu, ea + 1u, (u8)(v >> 8)); }   /* sthbrx r3, r0, r0 */
label_80237254:;
    cpu->gpr[0] = cpu->gpr[27] + 4u;   /* addi r0,r27,4 */
label_80237258:;
    cpu->gpr[3] = mem_read16(cpu, cpu->gpr[27] + (u32)(s32)4);   /* lhz r3,4(r27) */
label_8023725C:;
    { u32 ea = cpu->gpr[0]; u16 v = (u16)cpu->gpr[3]; mem_write8(cpu, ea, (u8)(v & 0xFFu)); mem_write8(cpu, ea + 1u, (u8)(v >> 8)); }   /* sthbrx r3, r0, r0 */
label_80237260:;
    cpu->gpr[0] = cpu->gpr[27] + 6u;   /* addi r0,r27,6 */
label_80237264:;
    cpu->gpr[3] = mem_read16(cpu, cpu->gpr[27] + (u32)(s32)6);   /* lhz r3,6(r27) */
label_80237268:;
    { u32 ea = cpu->gpr[0]; u16 v = (u16)cpu->gpr[3]; mem_write8(cpu, ea, (u8)(v & 0xFFu)); mem_write8(cpu, ea + 1u, (u8)(v >> 8)); }   /* sthbrx r3, r0, r0 */
label_8023726C:;
    cpu->gpr[0] = cpu->gpr[27] + 8u;   /* addi r0,r27,8 */
label_80237270:;
    cpu->gpr[3] = mem_read16(cpu, cpu->gpr[27] + (u32)(s32)8);   /* lhz r3,8(r27) */
label_80237274:;
    { u32 ea = cpu->gpr[0]; u16 v = (u16)cpu->gpr[3]; mem_write8(cpu, ea, (u8)(v & 0xFFu)); mem_write8(cpu, ea + 1u, (u8)(v >> 8)); }   /* sthbrx r3, r0, r0 */
label_80237278:;
    cpu->gpr[0] = cpu->gpr[27] + 10u;   /* addi r0,r27,10 */
label_8023727C:;
    cpu->gpr[3] = mem_read16(cpu, cpu->gpr[27] + (u32)(s32)10);   /* lhz r3,10(r27) */
label_80237280:;
    { u32 ea = cpu->gpr[0]; u16 v = (u16)cpu->gpr[3]; mem_write8(cpu, ea, (u8)(v & 0xFFu)); mem_write8(cpu, ea + 1u, (u8)(v >> 8)); }   /* sthbrx r3, r0, r0 */
label_80237284:;
    cpu->gpr[0] = cpu->gpr[27] + 12u;   /* addi r0,r27,12 */
label_80237288:;
    cpu->gpr[3] = mem_read16(cpu, cpu->gpr[27] + (u32)(s32)12);   /* lhz r3,12(r27) */
label_8023728C:;
    { u32 ea = cpu->gpr[0]; u16 v = (u16)cpu->gpr[3]; mem_write8(cpu, ea, (u8)(v & 0xFFu)); mem_write8(cpu, ea + 1u, (u8)(v >> 8)); }   /* sthbrx r3, r0, r0 */
label_80237290:;
    cpu->gpr[0] = cpu->gpr[27] + 14u;   /* addi r0,r27,14 */
label_80237294:;
    cpu->gpr[3] = mem_read16(cpu, cpu->gpr[27] + (u32)(s32)14);   /* lhz r3,14(r27) */
label_80237298:;
    cpu->gpr[27] = cpu->gpr[27] + 16u;   /* addi r27,r27,16 */
label_8023729C:;
    { u32 ea = cpu->gpr[0]; u16 v = (u16)cpu->gpr[3]; mem_write8(cpu, ea, (u8)(v & 0xFFu)); mem_write8(cpu, ea + 1u, (u8)(v >> 8)); }   /* sthbrx r3, r0, r0 */
label_802372A0:;
    if ((--cpu->ctr) != 0u) {
        if (cpu->downcount <= tls_oracle_chain_threshold())
            return 0x8023723Cu;   /* loop yield: hand the head back */
        goto label_8023723C;
    }   /* 16, 0, 0x8023723C */
label_802372A4:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    cpu->gpr[29] = cpu->gpr[29] & 0x00000007u;   /* andi. r29, r29, 0x0007 */
    { u32 cr_bits = 0; s32 cr_value = (s32)(cpu->gpr[29]);
      if (cr_value < 0)  cr_bits |= 0x8u;
      if (cr_value > 0)  cr_bits |= 0x4u;
      if (cr_value == 0) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }
label_802372A8:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_802374F0;   /* 12, 2, 0x802374F0 */
label_802372AC:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    cpu->ctr = cpu->gpr[29];   /* mtctr r29 */
label_802372B0:;
    cpu->downcount -= 5u;   /* the chunk pays this on entry */
    cpu->gpr[3] = mem_read16(cpu, cpu->gpr[27] + (u32)(s32)0);   /* lhz r3,0(r27) */
label_802372B4:;
    cpu->gpr[30] = cpu->gpr[30] + 2u;   /* addi r30,r30,2 */
label_802372B8:;
    { u32 ea = cpu->gpr[27]; u16 v = (u16)cpu->gpr[3]; mem_write8(cpu, ea, (u8)(v & 0xFFu)); mem_write8(cpu, ea + 1u, (u8)(v >> 8)); }   /* sthbrx r3, r0, r27 */
label_802372BC:;
    cpu->gpr[27] = cpu->gpr[27] + 2u;   /* addi r27,r27,2 */
label_802372C0:;
    if ((--cpu->ctr) != 0u) {
        if (cpu->downcount <= tls_oracle_chain_threshold())
            return 0x802372B0u;   /* loop yield: hand the head back */
        goto label_802372B0;
    }   /* 16, 0, 0x802372B0 */
label_802372C4:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    goto label_802374F0;   /* b 0x802374F0 */
label_802372C8:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[29]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r29, 0 */
label_802372CC:;
    if ((cpu->cr & 0x40000000u) == 0u) goto label_802374F0;   /* 4, 1, 0x802374F0 */
label_802372D0:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    cpu->gpr[0] = tls_rotl32(cpu->gpr[29], 30) & 0x3FFFFFFFu;   /* rlwinm. r0, r29, 30, 2, 31 */
    { u32 cr_bits = 0; s32 cr_value = (s32)(cpu->gpr[0]);
      if (cr_value < 0)  cr_bits |= 0x8u;
      if (cr_value > 0)  cr_bits |= 0x4u;
      if (cr_value == 0) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }
label_802372D4:;
    cpu->ctr = cpu->gpr[0];   /* mtctr r0 */
label_802372D8:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_8023731C;   /* 12, 2, 0x8023731C */
label_802372DC:;
    cpu->downcount -= 14u;   /* the chunk pays this on entry */
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[27] + (u32)(s32)0);   /* lwz r3,0(r27) */
label_802372E0:;
    cpu->gpr[0] = cpu->gpr[27] + 4u;   /* addi r0,r27,4 */
label_802372E4:;
    { u32 ea = cpu->gpr[27]; u32 v = cpu->gpr[3]; mem_write8(cpu, ea, (u8)(v & 0xFFu)); mem_write8(cpu, ea + 1u, (u8)((v >> 8) & 0xFFu)); mem_write8(cpu, ea + 2u, (u8)((v >> 16) & 0xFFu)); mem_write8(cpu, ea + 3u, (u8)(v >> 24)); }   /* stwbrx r3, r0, r27 */
label_802372E8:;
    cpu->gpr[30] = cpu->gpr[30] + 16u;   /* addi r30,r30,16 */
label_802372EC:;
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[27] + (u32)(s32)4);   /* lwz r3,4(r27) */
label_802372F0:;
    { u32 ea = cpu->gpr[0]; u32 v = cpu->gpr[3]; mem_write8(cpu, ea, (u8)(v & 0xFFu)); mem_write8(cpu, ea + 1u, (u8)((v >> 8) & 0xFFu)); mem_write8(cpu, ea + 2u, (u8)((v >> 16) & 0xFFu)); mem_write8(cpu, ea + 3u, (u8)(v >> 24)); }   /* stwbrx r3, r0, r0 */
label_802372F4:;
    cpu->gpr[0] = cpu->gpr[27] + 8u;   /* addi r0,r27,8 */
label_802372F8:;
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[27] + (u32)(s32)8);   /* lwz r3,8(r27) */
label_802372FC:;
    { u32 ea = cpu->gpr[0]; u32 v = cpu->gpr[3]; mem_write8(cpu, ea, (u8)(v & 0xFFu)); mem_write8(cpu, ea + 1u, (u8)((v >> 8) & 0xFFu)); mem_write8(cpu, ea + 2u, (u8)((v >> 16) & 0xFFu)); mem_write8(cpu, ea + 3u, (u8)(v >> 24)); }   /* stwbrx r3, r0, r0 */
label_80237300:;
    cpu->gpr[0] = cpu->gpr[27] + 12u;   /* addi r0,r27,12 */
label_80237304:;
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[27] + (u32)(s32)12);   /* lwz r3,12(r27) */
label_80237308:;
    cpu->gpr[27] = cpu->gpr[27] + 16u;   /* addi r27,r27,16 */
label_8023730C:;
    { u32 ea = cpu->gpr[0]; u32 v = cpu->gpr[3]; mem_write8(cpu, ea, (u8)(v & 0xFFu)); mem_write8(cpu, ea + 1u, (u8)((v >> 8) & 0xFFu)); mem_write8(cpu, ea + 2u, (u8)((v >> 16) & 0xFFu)); mem_write8(cpu, ea + 3u, (u8)(v >> 24)); }   /* stwbrx r3, r0, r0 */
label_80237310:;
    if ((--cpu->ctr) != 0u) {
        if (cpu->downcount <= tls_oracle_chain_threshold())
            return 0x802372DCu;   /* loop yield: hand the head back */
        goto label_802372DC;
    }   /* 16, 0, 0x802372DC */
label_80237314:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    cpu->gpr[29] = cpu->gpr[29] & 0x00000003u;   /* andi. r29, r29, 0x0003 */
    { u32 cr_bits = 0; s32 cr_value = (s32)(cpu->gpr[29]);
      if (cr_value < 0)  cr_bits |= 0x8u;
      if (cr_value > 0)  cr_bits |= 0x4u;
      if (cr_value == 0) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }
label_80237318:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_802374F0;   /* 12, 2, 0x802374F0 */
label_8023731C:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    cpu->ctr = cpu->gpr[29];   /* mtctr r29 */
label_80237320:;
    cpu->downcount -= 5u;   /* the chunk pays this on entry */
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[27] + (u32)(s32)0);   /* lwz r3,0(r27) */
label_80237324:;
    cpu->gpr[30] = cpu->gpr[30] + 4u;   /* addi r30,r30,4 */
label_80237328:;
    { u32 ea = cpu->gpr[27]; u32 v = cpu->gpr[3]; mem_write8(cpu, ea, (u8)(v & 0xFFu)); mem_write8(cpu, ea + 1u, (u8)((v >> 8) & 0xFFu)); mem_write8(cpu, ea + 2u, (u8)((v >> 16) & 0xFFu)); mem_write8(cpu, ea + 3u, (u8)(v >> 24)); }   /* stwbrx r3, r0, r27 */
label_8023732C:;
    cpu->gpr[27] = cpu->gpr[27] + 4u;   /* addi r27,r27,4 */
label_80237330:;
    if ((--cpu->ctr) != 0u) {
        if (cpu->downcount <= tls_oracle_chain_threshold())
            return 0x80237320u;   /* loop yield: hand the head back */
        goto label_80237320;
    }   /* 16, 0, 0x80237320 */
label_80237334:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    goto label_802374F0;   /* b 0x802374F0 */
label_80237338:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[29]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r29, 0 */
label_8023733C:;
    cpu->gpr[10] = cpu->gpr[31] + 4294967040u;   /* addi r10,r31,-256 */
label_80237340:;
    if ((cpu->cr & 0x40000000u) == 0u) goto label_802374F0;   /* 4, 1, 0x802374F0 */
label_80237344:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    cpu->gpr[0] = tls_rotl32(cpu->gpr[29], 31) & 0x7FFFFFFFu;   /* rlwinm. r0, r29, 31, 1, 31 */
    { u32 cr_bits = 0; s32 cr_value = (s32)(cpu->gpr[0]);
      if (cr_value < 0)  cr_bits |= 0x8u;
      if (cr_value > 0)  cr_bits |= 0x4u;
      if (cr_value == 0) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }
label_80237348:;
    cpu->ctr = cpu->gpr[0];   /* mtctr r0 */
label_8023734C:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_80237444;   /* 12, 2, 0x80237444 */
label_80237350:;
    cpu->downcount -= 59u;   /* the chunk pays this on entry */
    cpu->gpr[11] = mem_read32(cpu, cpu->gpr[27] + (u32)(s32)0);   /* lwz r11,0(r27) */
label_80237354:;
    cpu->gpr[30] = cpu->gpr[30] + 16u;   /* addi r30,r30,16 */
label_80237358:;
    cpu->gpr[12] = mem_read32(cpu, cpu->gpr[27] + (u32)(s32)4);   /* lwz r12,4(r27) */
label_8023735C:;
    cpu->gpr[9] = tls_rotl32(cpu->gpr[11], 24) & 0x00FFFFFFu;   /* rlwinm r9, r11, 24, 8, 31 */
label_80237360:;
    cpu->gpr[8] = tls_rotl32(cpu->gpr[11], 24) & 0xFF000000u;   /* rlwinm r8, r11, 24, 0, 7 */
label_80237364:;
    cpu->gpr[4] = tls_rotl32(cpu->gpr[12], 24) & 0xFFFFFFFFu;   /* rlwinm r4, r12, 24, 0, 31 */
label_80237368:;
    cpu->gpr[7] = tls_rotl32(cpu->gpr[12], 8) & 0xFFFFFFFFu;   /* rlwinm r7, r12, 8, 0, 31 */
label_8023736C:;
    { u32 rot = tls_rotl32(cpu->gpr[11], 24u);
      cpu->gpr[4] = (cpu->gpr[4] & 0x00FFFFFFu) | (rot & 0xFF000000u); }   /* rlwimi r4, r11, 24, 0, 7 */
label_80237370:;
    cpu->gpr[5] = tls_rotl32(cpu->gpr[11], 8) & 0x000000FFu;   /* rlwinm r5, r11, 8, 24, 31 */
label_80237374:;
    { u32 rot = tls_rotl32(cpu->gpr[11], 8u);
      cpu->gpr[7] = (cpu->gpr[7] & 0x000000FFu) | (rot & 0xFFFFFF00u); }   /* rlwimi r7, r11, 8, 0, 23 */
label_80237378:;
    cpu->gpr[6] = tls_rotl32(cpu->gpr[11], 8) & 0xFFFFFF00u;   /* rlwinm r6, r11, 8, 0, 23 */
label_8023737C:;
    cpu->gpr[4] = cpu->gpr[4] & cpu->gpr[26];   /* and r4, r4, r26 */
label_80237380:;
    { u32 rot = tls_rotl32(cpu->gpr[12], 24u);
      cpu->gpr[8] = (cpu->gpr[8] & 0xFF000000u) | (rot & 0x00FFFFFFu); }   /* rlwimi r8, r12, 24, 8, 31 */
label_80237384:;
    cpu->gpr[7] = cpu->gpr[7] & 0x00FF0000u;   /* rlwinm r7,r7,0,8,15 */
label_80237388:;
    { u32 rot = tls_rotl32(cpu->gpr[12], 8u);
      cpu->gpr[6] = (cpu->gpr[6] & 0xFFFFFF00u) | (rot & 0x000000FFu); }   /* rlwimi r6, r12, 8, 24, 31 */
label_8023738C:;
    cpu->gpr[5] = cpu->gpr[4] | cpu->gpr[5];   /* or r5, r4, r5 */
label_80237390:;
    cpu->gpr[9] = cpu->gpr[9] & cpu->gpr[10];   /* and r9, r9, r10 */
label_80237394:;
    cpu->gpr[4] = cpu->gpr[6] & 0x000000FFu;   /* rlwinm r4,r6,0,24,31 */
label_80237398:;
    cpu->gpr[6] = tls_rotl32(cpu->gpr[12], 8) & 0x00FF0000u;   /* rlwinm r6, r12, 8, 8, 15 */
label_8023739C:;
    cpu->gpr[5] = cpu->gpr[7] | cpu->gpr[5];   /* or r5, r7, r5 */
label_802373A0:;
    cpu->gpr[3] = cpu->gpr[9] | cpu->gpr[5];   /* or r3, r9, r5 */
label_802373A4:;
    mem_write32(cpu, cpu->gpr[27] + (u32)(s32)4, cpu->gpr[3]);   /* stw r3,4(r27) */
label_802373A8:;
    cpu->gpr[5] = cpu->gpr[8] & cpu->gpr[10];   /* and r5, r8, r10 */
label_802373AC:;
    { u32 rot = tls_rotl32(cpu->gpr[12], 24u);
      cpu->gpr[4] = (cpu->gpr[4] & 0x00FFFFFFu) | (rot & 0xFF000000u); }   /* rlwimi r4, r12, 24, 0, 7 */
label_802373B0:;
    cpu->gpr[5] = cpu->gpr[6] | cpu->gpr[5];   /* or r5, r6, r5 */
label_802373B4:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)12, cpu->gpr[3]);   /* stw r3,12(r1) */
label_802373B8:;
    cpu->gpr[0] = cpu->gpr[5] | cpu->gpr[4];   /* or r0, r5, r4 */
label_802373BC:;
    mem_write32(cpu, cpu->gpr[27] + (u32)(s32)0, cpu->gpr[0]);   /* stw r0,0(r27) */
label_802373C0:;
    cpu->gpr[11] = mem_read32(cpu, cpu->gpr[27] + (u32)(s32)8);   /* lwz r11,8(r27) */
label_802373C4:;
    cpu->gpr[12] = mem_read32(cpu, cpu->gpr[27] + (u32)(s32)12);   /* lwz r12,12(r27) */
label_802373C8:;
    cpu->gpr[9] = tls_rotl32(cpu->gpr[11], 24) & 0x00FFFFFFu;   /* rlwinm r9, r11, 24, 8, 31 */
label_802373CC:;
    cpu->gpr[8] = tls_rotl32(cpu->gpr[11], 24) & 0xFF000000u;   /* rlwinm r8, r11, 24, 0, 7 */
label_802373D0:;
    cpu->gpr[4] = tls_rotl32(cpu->gpr[12], 24) & 0xFFFFFFFFu;   /* rlwinm r4, r12, 24, 0, 31 */
label_802373D4:;
    cpu->gpr[7] = tls_rotl32(cpu->gpr[12], 8) & 0xFFFFFFFFu;   /* rlwinm r7, r12, 8, 0, 31 */
label_802373D8:;
    { u32 rot = tls_rotl32(cpu->gpr[11], 24u);
      cpu->gpr[4] = (cpu->gpr[4] & 0x00FFFFFFu) | (rot & 0xFF000000u); }   /* rlwimi r4, r11, 24, 0, 7 */
label_802373DC:;
    cpu->gpr[6] = tls_rotl32(cpu->gpr[11], 8) & 0xFFFFFF00u;   /* rlwinm r6, r11, 8, 0, 23 */
label_802373E0:;
    { u32 rot = tls_rotl32(cpu->gpr[11], 8u);
      cpu->gpr[7] = (cpu->gpr[7] & 0x000000FFu) | (rot & 0xFFFFFF00u); }   /* rlwimi r7, r11, 8, 0, 23 */
label_802373E4:;
    cpu->gpr[5] = tls_rotl32(cpu->gpr[11], 8) & 0x000000FFu;   /* rlwinm r5, r11, 8, 24, 31 */
label_802373E8:;
    cpu->gpr[4] = cpu->gpr[4] & cpu->gpr[26];   /* and r4, r4, r26 */
label_802373EC:;
    { u32 rot = tls_rotl32(cpu->gpr[12], 24u);
      cpu->gpr[8] = (cpu->gpr[8] & 0xFF000000u) | (rot & 0x00FFFFFFu); }   /* rlwimi r8, r12, 24, 8, 31 */
label_802373F0:;
    cpu->gpr[7] = cpu->gpr[7] & 0x00FF0000u;   /* rlwinm r7,r7,0,8,15 */
label_802373F4:;
    { u32 rot = tls_rotl32(cpu->gpr[12], 8u);
      cpu->gpr[6] = (cpu->gpr[6] & 0xFFFFFF00u) | (rot & 0x000000FFu); }   /* rlwimi r6, r12, 8, 24, 31 */
label_802373F8:;
    cpu->gpr[5] = cpu->gpr[4] | cpu->gpr[5];   /* or r5, r4, r5 */
label_802373FC:;
    cpu->gpr[9] = cpu->gpr[9] & cpu->gpr[10];   /* and r9, r9, r10 */
label_80237400:;
    cpu->gpr[4] = cpu->gpr[6] & 0x000000FFu;   /* rlwinm r4,r6,0,24,31 */
label_80237404:;
    cpu->gpr[6] = tls_rotl32(cpu->gpr[12], 8) & 0x00FF0000u;   /* rlwinm r6, r12, 8, 8, 15 */
label_80237408:;
    cpu->gpr[5] = cpu->gpr[7] | cpu->gpr[5];   /* or r5, r7, r5 */
label_8023740C:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)8, cpu->gpr[0]);   /* stw r0,8(r1) */
label_80237410:;
    cpu->gpr[3] = cpu->gpr[9] | cpu->gpr[5];   /* or r3, r9, r5 */
label_80237414:;
    { u32 rot = tls_rotl32(cpu->gpr[12], 24u);
      cpu->gpr[4] = (cpu->gpr[4] & 0x00FFFFFFu) | (rot & 0xFF000000u); }   /* rlwimi r4, r12, 24, 0, 7 */
label_80237418:;
    cpu->gpr[5] = cpu->gpr[8] & cpu->gpr[10];   /* and r5, r8, r10 */
label_8023741C:;
    mem_write32(cpu, cpu->gpr[27] + (u32)(s32)12, cpu->gpr[3]);   /* stw r3,12(r27) */
label_80237420:;
    cpu->gpr[5] = cpu->gpr[6] | cpu->gpr[5];   /* or r5, r6, r5 */
label_80237424:;
    cpu->gpr[0] = cpu->gpr[5] | cpu->gpr[4];   /* or r0, r5, r4 */
label_80237428:;
    mem_write32(cpu, cpu->gpr[27] + (u32)(s32)8, cpu->gpr[0]);   /* stw r0,8(r27) */
label_8023742C:;
    cpu->gpr[27] = cpu->gpr[27] + 16u;   /* addi r27,r27,16 */
label_80237430:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)12, cpu->gpr[3]);   /* stw r3,12(r1) */
label_80237434:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)8, cpu->gpr[0]);   /* stw r0,8(r1) */
label_80237438:;
    if ((--cpu->ctr) != 0u) {
        if (cpu->downcount <= tls_oracle_chain_threshold())
            return 0x80237350u;   /* loop yield: hand the head back */
        goto label_80237350;
    }   /* 16, 0, 0x80237350 */
label_8023743C:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    cpu->gpr[29] = cpu->gpr[29] & 0x00000001u;   /* andi. r29, r29, 0x0001 */
    { u32 cr_bits = 0; s32 cr_value = (s32)(cpu->gpr[29]);
      if (cr_value < 0)  cr_bits |= 0x8u;
      if (cr_value > 0)  cr_bits |= 0x4u;
      if (cr_value == 0) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }
label_80237440:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_802374F0;   /* 12, 2, 0x802374F0 */
label_80237444:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    cpu->ctr = cpu->gpr[29];   /* mtctr r29 */
label_80237448:;
    cpu->downcount -= 31u;   /* the chunk pays this on entry */
    cpu->gpr[11] = mem_read32(cpu, cpu->gpr[27] + (u32)(s32)0);   /* lwz r11,0(r27) */
label_8023744C:;
    cpu->gpr[30] = cpu->gpr[30] + 8u;   /* addi r30,r30,8 */
label_80237450:;
    cpu->gpr[12] = mem_read32(cpu, cpu->gpr[27] + (u32)(s32)4);   /* lwz r12,4(r27) */
label_80237454:;
    cpu->gpr[9] = tls_rotl32(cpu->gpr[11], 24) & 0x00FFFFFFu;   /* rlwinm r9, r11, 24, 8, 31 */
label_80237458:;
    cpu->gpr[8] = tls_rotl32(cpu->gpr[11], 24) & 0xFF000000u;   /* rlwinm r8, r11, 24, 0, 7 */
label_8023745C:;
    cpu->gpr[4] = tls_rotl32(cpu->gpr[12], 24) & 0xFFFFFFFFu;   /* rlwinm r4, r12, 24, 0, 31 */
label_80237460:;
    cpu->gpr[7] = tls_rotl32(cpu->gpr[12], 8) & 0xFFFFFFFFu;   /* rlwinm r7, r12, 8, 0, 31 */
label_80237464:;
    { u32 rot = tls_rotl32(cpu->gpr[11], 24u);
      cpu->gpr[4] = (cpu->gpr[4] & 0x00FFFFFFu) | (rot & 0xFF000000u); }   /* rlwimi r4, r11, 24, 0, 7 */
label_80237468:;
    cpu->gpr[5] = tls_rotl32(cpu->gpr[11], 8) & 0x000000FFu;   /* rlwinm r5, r11, 8, 24, 31 */
label_8023746C:;
    { u32 rot = tls_rotl32(cpu->gpr[11], 8u);
      cpu->gpr[7] = (cpu->gpr[7] & 0x000000FFu) | (rot & 0xFFFFFF00u); }   /* rlwimi r7, r11, 8, 0, 23 */
label_80237470:;
    cpu->gpr[6] = tls_rotl32(cpu->gpr[11], 8) & 0xFFFFFF00u;   /* rlwinm r6, r11, 8, 0, 23 */
label_80237474:;
    cpu->gpr[4] = cpu->gpr[4] & cpu->gpr[26];   /* and r4, r4, r26 */
label_80237478:;
    { u32 rot = tls_rotl32(cpu->gpr[12], 24u);
      cpu->gpr[8] = (cpu->gpr[8] & 0xFF000000u) | (rot & 0x00FFFFFFu); }   /* rlwimi r8, r12, 24, 8, 31 */
label_8023747C:;
    cpu->gpr[7] = cpu->gpr[7] & 0x00FF0000u;   /* rlwinm r7,r7,0,8,15 */
label_80237480:;
    { u32 rot = tls_rotl32(cpu->gpr[12], 8u);
      cpu->gpr[6] = (cpu->gpr[6] & 0xFFFFFF00u) | (rot & 0x000000FFu); }   /* rlwimi r6, r12, 8, 24, 31 */
label_80237484:;
    cpu->gpr[5] = cpu->gpr[4] | cpu->gpr[5];   /* or r5, r4, r5 */
label_80237488:;
    cpu->gpr[9] = cpu->gpr[9] & cpu->gpr[10];   /* and r9, r9, r10 */
label_8023748C:;
    cpu->gpr[4] = cpu->gpr[6] & 0x000000FFu;   /* rlwinm r4,r6,0,24,31 */
label_80237490:;
    cpu->gpr[6] = tls_rotl32(cpu->gpr[12], 8) & 0x00FF0000u;   /* rlwinm r6, r12, 8, 8, 15 */
label_80237494:;
    cpu->gpr[5] = cpu->gpr[7] | cpu->gpr[5];   /* or r5, r7, r5 */
label_80237498:;
    cpu->gpr[3] = cpu->gpr[9] | cpu->gpr[5];   /* or r3, r9, r5 */
label_8023749C:;
    mem_write32(cpu, cpu->gpr[27] + (u32)(s32)4, cpu->gpr[3]);   /* stw r3,4(r27) */
label_802374A0:;
    cpu->gpr[5] = cpu->gpr[8] & cpu->gpr[10];   /* and r5, r8, r10 */
label_802374A4:;
    { u32 rot = tls_rotl32(cpu->gpr[12], 24u);
      cpu->gpr[4] = (cpu->gpr[4] & 0x00FFFFFFu) | (rot & 0xFF000000u); }   /* rlwimi r4, r12, 24, 0, 7 */
label_802374A8:;
    cpu->gpr[5] = cpu->gpr[6] | cpu->gpr[5];   /* or r5, r6, r5 */
label_802374AC:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)12, cpu->gpr[3]);   /* stw r3,12(r1) */
label_802374B0:;
    cpu->gpr[0] = cpu->gpr[5] | cpu->gpr[4];   /* or r0, r5, r4 */
label_802374B4:;
    mem_write32(cpu, cpu->gpr[27] + (u32)(s32)0, cpu->gpr[0]);   /* stw r0,0(r27) */
label_802374B8:;
    cpu->gpr[27] = cpu->gpr[27] + 8u;   /* addi r27,r27,8 */
label_802374BC:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)8, cpu->gpr[0]);   /* stw r0,8(r1) */
label_802374C0:;
    if ((--cpu->ctr) != 0u) {
        if (cpu->downcount <= tls_oracle_chain_threshold())
            return 0x80237448u;   /* loop yield: hand the head back */
        goto label_80237448;
    }   /* 16, 0, 0x80237448 */
label_802374C4:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    goto label_802374F0;   /* b 0x802374F0 */
label_802374C8:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    cpu->gpr[25] = 0u;   /* li r25,0 */
label_802374CC:;
    goto label_802374E8;   /* b 0x802374E8 */
label_802374D0:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[4] = mem_read32(cpu, cpu->gpr[28] + (u32)(s32)4);   /* lwz r4,4(r28) */
label_802374D4:;
    cpu->gpr[3] = cpu->gpr[27];   /* or r3, r27, r27 */
label_802374D8:;
    cpu->lr = 0x802374DCu;   /* the chunk's bl sets lr before it can suspend */
    if (cpu->downcount <= tls_oracle_chain_threshold())
        return 0x802371BCu;   /* the chunk suspends AT the in-chunk call (the callee is BEHIND the site) */
    { s64 tls_cyc = 0;
      u32 tls_y = tls_native_guest_call_yield(cpu, 0x802371BCu, &tls_cyc);   /* in-block call 0x802371BC */
      cpu->downcount -= tls_cyc;
      if (tls_y) return tls_y;   /* the callee SUSPENDED: hand it over */ }
    if (tls_native_call_continuation(cpu, 0x802374DCu))
        return 0x802374DCu;   /* the callee RETURNED and the chunk's return_dispatch test ends the dispatch at the continuation */
label_802374DC:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[27] = cpu->gpr[27] + cpu->gpr[3];   /* add r27, r27, r3 */
label_802374E0:;
    cpu->gpr[30] = cpu->gpr[30] + cpu->gpr[3];   /* add r30, r30, r3 */
label_802374E4:;
    cpu->gpr[25] = cpu->gpr[25] + 1u;   /* addi r25,r25,1 */
label_802374E8:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[25]); s32 val_b = (s32)(cpu->gpr[29]); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpw r25, r29 */
label_802374EC:;
    if ((cpu->cr & 0x80000000u) != 0u) {
        if (cpu->downcount <= tls_oracle_chain_threshold())
            return 0x802374D0u;   /* loop yield: hand the head back */
        goto label_802374D0;
    }   /* 12, 0, 0x802374D0 */
label_802374F0:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    cpu->gpr[28] = cpu->gpr[28] + 8u;   /* addi r28,r28,8 */
label_802374F4:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[0] = (u32)(s32)(s16)mem_read16(cpu, cpu->gpr[28] + (u32)(s32)0);   /* lha r0,0(r28) */
label_802374F8:;
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(4294967295u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, -1 */
label_802374FC:;
    if ((cpu->cr & 0x20000000u) == 0u) {
        if (cpu->downcount <= tls_oracle_chain_threshold())
            return 0x802371ECu;   /* loop yield: hand the head back */
        goto label_802371EC;
    }   /* 4, 2, 0x802371EC */
label_80237500:;
    cpu->downcount -= 17u;   /* the chunk pays this on entry */
    cpu->gpr[3] = cpu->gpr[30];   /* or r3, r30, r30 */
label_80237504:;
    { u32 ea = cpu->gpr[1] + (u32)(s32)20; for (u32 k = 25u; k < 32u; k++) cpu->gpr[k] = mem_read32(cpu, ea + 4u * (k - 25u)); }   /* lmw r25, 20(r1) */
label_80237508:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)52);   /* lwz r0,52(r1) */
label_8023750C:;
    cpu->lr = cpu->gpr[0];   /* mtlr r0 */
label_80237510:;
    cpu->gpr[1] = cpu->gpr[1] + 48u;   /* addi r1,r1,48 */
label_80237514:;
    return cpu->lr;   /* blr */
}
