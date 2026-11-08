/* Port of parse_format (0x8067E5FC, msl_c.c) - 3 of its pieces, EMITTED by tools/port_emit_pieces.py from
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
// PORT-ROW: 0x8067E5FC  tls_native_fn_8067E5FC  pc  none  yield:0x8067E67C,yield:0x8067E754,yield:0x8067E840   # piece 0 (returns cpu->lr)
// PORT-ROW: 0x8067E718  tls_native_fn_8067E718  pc  none  ret:52,yield:0x8067E840   # piece 1 (returns the caller's lr from r1+52 - 4 columns?)
// PORT-ROW: 0x8067E80C  tls_native_fn_8067E80C  pc  none  ret:52,dyn   # piece 2 (returns the caller's lr from r1+52 - 4 columns?)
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
static f64 tls_ps_from_bits(u32 bits) { u64 x = bits; u64 exp = (x >> 23) & 0xFFu; u64 frac = x & 0x007FFFFFu; u64 result; if (exp > 0 && exp < 255) {  u64 y = !(exp >> 7); u64 z = (y << 61) | (y << 60) | (y << 59);  result = ((x & 0xC0000000u) << 32) | z | ((x & 0x3FFFFFFFu) << 29); } else if (exp == 0 && frac != 0) {  exp = 1023 - 126;  do { frac <<= 1; exp -= 1; } while ((frac & 0x00800000u) == 0);  result = ((x & 0x80000000u) << 32) | (exp << 52) | ((frac & 0x007FFFFFu) << 29); } else {  u64 y = exp >> 7; u64 z = (y << 61) | (y << 60) | (y << 59);  result = ((x & 0xC0000000u) << 32) | z | ((x & 0x3FFFFFFFu) << 29); } f64 value; memcpy(&value, &result, sizeof(value)); return value; }
static u32 tls_ps_to_bits(f64 value) { u64 bits; memcpy(&bits, &value, sizeof(bits)); u32 exp = (u32)((bits >> 52) & 0x7FFu); if (exp > 896 || (bits & 0x7FFFFFFFFFFFFFFFull) == 0)  return (u32)(((bits >> 32) & 0xC0000000u) | ((bits >> 29) & 0x3FFFFFFFu)); if (exp >= 874) {  u32 result = (u32)(0x80000000u | ((bits & 0x000FFFFFFFFFFFFFull) >> 21));  result >>= 905 - exp; result |= (u32)((bits >> 32) & 0x80000000u); return result; } return (u32)(((bits >> 32) & 0xC0000000u) | ((bits >> 29) & 0x3FFFFFFFu)); }

u32 tls_native_fn_8067E5FC(CPUState* cpu) {
    goto label_8067E5FC;   /* the region is a graph: enter at the row's pc */
label_8067E5FC:;
    cpu->downcount -= 22u;   /* the chunk pays this on entry */
    { u32 ea = cpu->gpr[1] + (u32)(s32)-48; mem_write32(cpu, ea, cpu->gpr[1]); cpu->gpr[1] = ea; }   /* stwu r1, -48(r1) */
label_8067E600:;
    cpu->gpr[0] = cpu->lr;   /* mflr r0 */
label_8067E604:;
    cpu->gpr[7] = 0u;   /* li r7,0 */
label_8067E608:;
    cpu->gpr[6] = mem_read8(cpu, cpu->gpr[3] + (u32)(s32)1);   /* lbz r6,1(r3) */
label_8067E60C:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)52, cpu->gpr[0]);   /* stw r0,52(r1) */
label_8067E610:;
    cpu->gpr[8] = 1u;   /* li r8,1 */
label_8067E614:;
    cpu->gpr[6] = (u32)(s32)(s8)cpu->gpr[6];   /* extsb r6, r6 */
label_8067E618:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)44, cpu->gpr[31]);   /* stw r31,44(r1) */
label_8067E61C:;
    { s32 val_a = (s32)(cpu->gpr[6]); s32 val_b = (s32)(37u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r6, 37 */
label_8067E620:;
    cpu->gpr[31] = cpu->gpr[3] + 1u;   /* addi r31,r3,1 */
label_8067E624:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)40, cpu->gpr[30]);   /* stw r30,40(r1) */
label_8067E628:;
    cpu->gpr[30] = cpu->gpr[5];   /* or r30, r5, r5 */
label_8067E62C:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)36, cpu->gpr[29]);   /* stw r29,36(r1) */
label_8067E630:;
    cpu->gpr[29] = cpu->gpr[4];   /* or r29, r4, r4 */
label_8067E634:;
    mem_write8(cpu, cpu->gpr[1] + (u32)(s32)8, (u8)cpu->gpr[8]);   /* stb r8,8(r1) */
label_8067E638:;
    mem_write8(cpu, cpu->gpr[1] + (u32)(s32)9, (u8)cpu->gpr[7]);   /* stb r7,9(r1) */
label_8067E63C:;
    mem_write8(cpu, cpu->gpr[1] + (u32)(s32)10, (u8)cpu->gpr[7]);   /* stb r7,10(r1) */
label_8067E640:;
    mem_write8(cpu, cpu->gpr[1] + (u32)(s32)11, (u8)cpu->gpr[7]);   /* stb r7,11(r1) */
label_8067E644:;
    mem_write8(cpu, cpu->gpr[1] + (u32)(s32)12, (u8)cpu->gpr[7]);   /* stb r7,12(r1) */
label_8067E648:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)16, cpu->gpr[7]);   /* stw r7,16(r1) */
label_8067E64C:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)20, cpu->gpr[7]);   /* stw r7,20(r1) */
label_8067E650:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_8067E678;   /* 4, 2, 0x8067E678 */
label_8067E654:;
    cpu->downcount -= 9u;   /* the chunk pays this on entry */
    mem_write8(cpu, cpu->gpr[1] + (u32)(s32)13, (u8)cpu->gpr[6]);   /* stb r6,13(r1) */
label_8067E658:;
    cpu->gpr[3] = cpu->gpr[31] + 1u;   /* addi r3,r31,1 */
label_8067E65C:;
    cpu->gpr[4] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)8);   /* lwz r4,8(r1) */
label_8067E660:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)12);   /* lwz r0,12(r1) */
label_8067E664:;
    mem_write32(cpu, cpu->gpr[5] + (u32)(s32)0, cpu->gpr[4]);   /* stw r4,0(r5) */
label_8067E668:;
    mem_write32(cpu, cpu->gpr[5] + (u32)(s32)4, cpu->gpr[0]);   /* stw r0,4(r5) */
label_8067E66C:;
    mem_write32(cpu, cpu->gpr[5] + (u32)(s32)8, cpu->gpr[7]);   /* stw r7,8(r5) */
label_8067E670:;
    mem_write32(cpu, cpu->gpr[5] + (u32)(s32)12, cpu->gpr[7]);   /* stw r7,12(r5) */
label_8067E674:;
    goto label_8067EB9C;   /* b 0x8067EB9C */
label_8067E678:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    cpu->gpr[0] = 2u;   /* li r0,2 */
label_8067E67C:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[6]); s32 val_b = (s32)(45u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r6, 45 */
label_8067E680:;
    cpu->gpr[4] = 1u;   /* li r4,1 */
label_8067E684:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_8067E6AC;   /* 12, 2, 0x8067E6AC */
label_8067E688:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[6]); s32 val_b = (s32)(43u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r6, 43 */
label_8067E68C:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_8067E6B4;   /* 12, 2, 0x8067E6B4 */
label_8067E690:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[6]); s32 val_b = (s32)(32u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r6, 32 */
label_8067E694:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_8067E6BC;   /* 12, 2, 0x8067E6BC */
label_8067E698:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[6]); s32 val_b = (s32)(35u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r6, 35 */
label_8067E69C:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_8067E6D0;   /* 12, 2, 0x8067E6D0 */
label_8067E6A0:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[6]); s32 val_b = (s32)(48u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r6, 48 */
label_8067E6A4:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_8067E6D8;   /* 12, 2, 0x8067E6D8 */
label_8067E6A8:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    goto label_8067E6EC;   /* b 0x8067E6EC */
label_8067E6AC:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    mem_write8(cpu, cpu->gpr[1] + (u32)(s32)8, (u8)cpu->gpr[7]);   /* stb r7,8(r1) */
label_8067E6B0:;
    goto label_8067E6F0;   /* b 0x8067E6F0 */
label_8067E6B4:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    mem_write8(cpu, cpu->gpr[1] + (u32)(s32)9, (u8)cpu->gpr[8]);   /* stb r8,9(r1) */
label_8067E6B8:;
    goto label_8067E6F0;   /* b 0x8067E6F0 */
label_8067E6BC:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[3] = mem_read8(cpu, cpu->gpr[1] + (u32)(s32)9);   /* lbz r3,9(r1) */
label_8067E6C0:;
    { u32 val_a = (u32)(cpu->gpr[3]); u32 val_b = (u32)(1u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplwi r3, 0x0001 */
label_8067E6C4:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_8067E6F0;   /* 12, 2, 0x8067E6F0 */
label_8067E6C8:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    mem_write8(cpu, cpu->gpr[1] + (u32)(s32)9, (u8)cpu->gpr[0]);   /* stb r0,9(r1) */
label_8067E6CC:;
    goto label_8067E6F0;   /* b 0x8067E6F0 */
label_8067E6D0:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    mem_write8(cpu, cpu->gpr[1] + (u32)(s32)11, (u8)cpu->gpr[8]);   /* stb r8,11(r1) */
label_8067E6D4:;
    goto label_8067E6F0;   /* b 0x8067E6F0 */
label_8067E6D8:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[3] = mem_read8(cpu, cpu->gpr[1] + (u32)(s32)8);   /* lbz r3,8(r1) */
label_8067E6DC:;
    { s32 val_a = (s32)(cpu->gpr[3]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r3, 0 */
label_8067E6E0:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_8067E6F0;   /* 12, 2, 0x8067E6F0 */
label_8067E6E4:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    mem_write8(cpu, cpu->gpr[1] + (u32)(s32)8, (u8)cpu->gpr[0]);   /* stb r0,8(r1) */
label_8067E6E8:;
    goto label_8067E6F0;   /* b 0x8067E6F0 */
label_8067E6EC:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    cpu->gpr[4] = 0u;   /* li r4,0 */
label_8067E6F0:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[4]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r4, 0 */
label_8067E6F4:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_8067E704;   /* 12, 2, 0x8067E704 */
label_8067E6F8:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    { u32 ea = cpu->gpr[31] + (u32)(s32)1; cpu->gpr[6] = mem_read8(cpu, ea); cpu->gpr[31] = ea; }   /* lbzu r6, 1(r31) */
label_8067E6FC:;
    cpu->gpr[6] = (u32)(s32)(s8)cpu->gpr[6];   /* extsb r6, r6 */
label_8067E700:;
    if (cpu->downcount <= tls_oracle_chain_threshold())
        return 0x8067E67Cu;   /* loop yield: hand the head back */
    goto label_8067E67C;   /* 0x8067E67C */
label_8067E704:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[6]); s32 val_b = (s32)(42u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r6, 42 */
label_8067E708:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_8067E744;   /* 4, 2, 0x8067E744 */
label_8067E70C:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[3] = cpu->gpr[29];   /* or r3, r29, r29 */
label_8067E710:;
    cpu->gpr[4] = 1u;   /* li r4,1 */
label_8067E714:;
    cpu->lr = 0x8067E718u;   /* continuation of the call at 8067E714 */
    return 0x80695358u;
label_8067E744:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    cpu->gpr[3] = 0x807C0000u;   /* lis r3,-32644 */
label_8067E748:;
    cpu->gpr[3] = cpu->gpr[3] + 4294947712u;   /* addi r3,r3,-19584 */
label_8067E74C:;
    cpu->gpr[4] = mem_read32(cpu, cpu->gpr[3] + (u32)(s32)56);   /* lwz r4,56(r3) */
label_8067E750:;
    goto label_8067E770;   /* b 0x8067E770 */
label_8067E754:;
    cpu->downcount -= 9u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)16);   /* lwz r0,16(r1) */
label_8067E758:;
    cpu->gpr[0] = (u32)((s32)cpu->gpr[0] * 10);   /* mulli r0, r0, 10 */
label_8067E75C:;
    cpu->gpr[3] = cpu->gpr[6] + cpu->gpr[0];   /* add r3, r6, r0 */
label_8067E760:;
    { u32 ea = cpu->gpr[31] + (u32)(s32)1; cpu->gpr[6] = mem_read8(cpu, ea); cpu->gpr[31] = ea; }   /* lbzu r6, 1(r31) */
label_8067E764:;
    cpu->gpr[0] = cpu->gpr[3] + 4294967248u;   /* addi r0,r3,-48 */
label_8067E768:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)16, cpu->gpr[0]);   /* stw r0,16(r1) */
label_8067E76C:;
    cpu->gpr[6] = (u32)(s32)(s8)cpu->gpr[6];   /* extsb r6, r6 */
label_8067E770:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    { u32 val_a = (u32)(cpu->gpr[6]); u32 val_b = (u32)(255u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplwi r6, 0x00FF */
label_8067E774:;
    cpu->gpr[0] = 1u;   /* li r0,1 */
label_8067E778:;
    if ((cpu->cr & 0x40000000u) != 0u) goto label_8067E780;   /* 12, 1, 0x8067E780 */
label_8067E77C:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    cpu->gpr[0] = 0u;   /* li r0,0 */
label_8067E780:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 0 */
label_8067E784:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_8067E790;   /* 12, 2, 0x8067E790 */
label_8067E788:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    cpu->gpr[0] = 0u;   /* li r0,0 */
label_8067E78C:;
    goto label_8067E7A0;   /* b 0x8067E7A0 */
label_8067E790:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[4] + (u32)(s32)8);   /* lwz r3,8(r4) */
label_8067E794:;
    cpu->gpr[0] = tls_rotl32(cpu->gpr[6], 1) & 0xFFFFFFFEu;   /* rlwinm r0, r6, 1, 0, 30 */
label_8067E798:;
    cpu->gpr[0] = mem_read16(cpu, cpu->gpr[3] + cpu->gpr[0]);   /* lhzx r0, r3, r0 */
label_8067E79C:;
    cpu->gpr[0] = cpu->gpr[0] & 0x00000008u;   /* rlwinm r0,r0,0,28,28 */
label_8067E7A0:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 0 */
label_8067E7A4:;
    if ((cpu->cr & 0x20000000u) == 0u) {
        if (cpu->downcount <= tls_oracle_chain_threshold())
            return 0x8067E754u;   /* loop yield: hand the head back */
        goto label_8067E754;
    }   /* 4, 2, 0x8067E754 */
label_8067E7A8:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[7] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)16);   /* lwz r7,16(r1) */
label_8067E7AC:;
    { s32 val_a = (s32)(cpu->gpr[7]); s32 val_b = (s32)(509u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r7, 509 */
label_8067E7B0:;
    if ((cpu->cr & 0x40000000u) == 0u) goto label_8067E7E0;   /* 4, 1, 0x8067E7E0 */
label_8067E7B4:;
    cpu->downcount -= 11u;   /* the chunk pays this on entry */
    cpu->gpr[0] = 255u;   /* li r0,255 */
label_8067E7B8:;
    mem_write8(cpu, cpu->gpr[1] + (u32)(s32)13, (u8)cpu->gpr[0]);   /* stb r0,13(r1) */
label_8067E7BC:;
    cpu->gpr[5] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)8);   /* lwz r5,8(r1) */
label_8067E7C0:;
    cpu->gpr[3] = cpu->gpr[31] + 1u;   /* addi r3,r31,1 */
label_8067E7C4:;
    cpu->gpr[4] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)12);   /* lwz r4,12(r1) */
label_8067E7C8:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)20);   /* lwz r0,20(r1) */
label_8067E7CC:;
    mem_write32(cpu, cpu->gpr[30] + (u32)(s32)0, cpu->gpr[5]);   /* stw r5,0(r30) */
label_8067E7D0:;
    mem_write32(cpu, cpu->gpr[30] + (u32)(s32)4, cpu->gpr[4]);   /* stw r4,4(r30) */
label_8067E7D4:;
    mem_write32(cpu, cpu->gpr[30] + (u32)(s32)8, cpu->gpr[7]);   /* stw r7,8(r30) */
label_8067E7D8:;
    mem_write32(cpu, cpu->gpr[30] + (u32)(s32)12, cpu->gpr[0]);   /* stw r0,12(r30) */
label_8067E7DC:;
    goto label_8067EB9C;   /* b 0x8067EB9C */
label_8067E7E0:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[6]); s32 val_b = (s32)(46u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r6, 46 */
label_8067E7E4:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_8067E894;   /* 4, 2, 0x8067E894 */
label_8067E7E8:;
    cpu->downcount -= 6u;   /* the chunk pays this on entry */
    { u32 ea = cpu->gpr[31] + (u32)(s32)1; cpu->gpr[6] = mem_read8(cpu, ea); cpu->gpr[31] = ea; }   /* lbzu r6, 1(r31) */
label_8067E7EC:;
    cpu->gpr[0] = 1u;   /* li r0,1 */
label_8067E7F0:;
    mem_write8(cpu, cpu->gpr[1] + (u32)(s32)10, (u8)cpu->gpr[0]);   /* stb r0,10(r1) */
label_8067E7F4:;
    cpu->gpr[6] = (u32)(s32)(s8)cpu->gpr[6];   /* extsb r6, r6 */
label_8067E7F8:;
    { s32 val_a = (s32)(cpu->gpr[6]); s32 val_b = (s32)(42u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r6, 42 */
label_8067E7FC:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_8067E830;   /* 4, 2, 0x8067E830 */
label_8067E800:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[3] = cpu->gpr[29];   /* or r3, r29, r29 */
label_8067E804:;
    cpu->gpr[4] = 1u;   /* li r4,1 */
label_8067E808:;
    cpu->lr = 0x8067E80Cu;   /* continuation of the call at 8067E808 */
    return 0x80695358u;
label_8067E830:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    cpu->gpr[3] = 0x807C0000u;   /* lis r3,-32644 */
label_8067E834:;
    cpu->gpr[3] = cpu->gpr[3] + 4294947712u;   /* addi r3,r3,-19584 */
label_8067E838:;
    cpu->gpr[4] = mem_read32(cpu, cpu->gpr[3] + (u32)(s32)56);   /* lwz r4,56(r3) */
label_8067E83C:;
    goto label_8067E85C;   /* b 0x8067E85C */
label_8067E840:;
    cpu->downcount -= 9u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)20);   /* lwz r0,20(r1) */
label_8067E844:;
    cpu->gpr[0] = (u32)((s32)cpu->gpr[0] * 10);   /* mulli r0, r0, 10 */
label_8067E848:;
    cpu->gpr[3] = cpu->gpr[6] + cpu->gpr[0];   /* add r3, r6, r0 */
label_8067E84C:;
    { u32 ea = cpu->gpr[31] + (u32)(s32)1; cpu->gpr[6] = mem_read8(cpu, ea); cpu->gpr[31] = ea; }   /* lbzu r6, 1(r31) */
label_8067E850:;
    cpu->gpr[0] = cpu->gpr[3] + 4294967248u;   /* addi r0,r3,-48 */
label_8067E854:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)20, cpu->gpr[0]);   /* stw r0,20(r1) */
label_8067E858:;
    cpu->gpr[6] = (u32)(s32)(s8)cpu->gpr[6];   /* extsb r6, r6 */
label_8067E85C:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    { u32 val_a = (u32)(cpu->gpr[6]); u32 val_b = (u32)(255u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplwi r6, 0x00FF */
label_8067E860:;
    cpu->gpr[0] = 1u;   /* li r0,1 */
label_8067E864:;
    if ((cpu->cr & 0x40000000u) != 0u) goto label_8067E86C;   /* 12, 1, 0x8067E86C */
label_8067E868:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    cpu->gpr[0] = 0u;   /* li r0,0 */
label_8067E86C:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 0 */
label_8067E870:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_8067E87C;   /* 12, 2, 0x8067E87C */
label_8067E874:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    cpu->gpr[0] = 0u;   /* li r0,0 */
label_8067E878:;
    goto label_8067E88C;   /* b 0x8067E88C */
label_8067E87C:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[4] + (u32)(s32)8);   /* lwz r3,8(r4) */
label_8067E880:;
    cpu->gpr[0] = tls_rotl32(cpu->gpr[6], 1) & 0xFFFFFFFEu;   /* rlwinm r0, r6, 1, 0, 30 */
label_8067E884:;
    cpu->gpr[0] = mem_read16(cpu, cpu->gpr[3] + cpu->gpr[0]);   /* lhzx r0, r3, r0 */
label_8067E888:;
    cpu->gpr[0] = cpu->gpr[0] & 0x00000008u;   /* rlwinm r0,r0,0,28,28 */
label_8067E88C:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 0 */
label_8067E890:;
    if ((cpu->cr & 0x20000000u) == 0u) {
        if (cpu->downcount <= tls_oracle_chain_threshold())
            return 0x8067E840u;   /* loop yield: hand the head back */
        goto label_8067E840;
    }   /* 4, 2, 0x8067E840 */
label_8067E894:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[6]); s32 val_b = (s32)(104u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r6, 104 */
label_8067E898:;
    cpu->gpr[4] = 1u;   /* li r4,1 */
label_8067E89C:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_8067E8CC;   /* 12, 2, 0x8067E8CC */
label_8067E8A0:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[6]); s32 val_b = (s32)(108u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r6, 108 */
label_8067E8A4:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_8067E8F8;   /* 12, 2, 0x8067E8F8 */
label_8067E8A8:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[6]); s32 val_b = (s32)(76u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r6, 76 */
label_8067E8AC:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_8067E924;   /* 12, 2, 0x8067E924 */
label_8067E8B0:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[6]); s32 val_b = (s32)(106u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r6, 106 */
label_8067E8B4:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_8067E930;   /* 12, 2, 0x8067E930 */
label_8067E8B8:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[6]); s32 val_b = (s32)(116u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r6, 116 */
label_8067E8BC:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_8067E93C;   /* 12, 2, 0x8067E93C */
label_8067E8C0:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[6]); s32 val_b = (s32)(122u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r6, 122 */
label_8067E8C4:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_8067E948;   /* 12, 2, 0x8067E948 */
label_8067E8C8:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    goto label_8067E954;   /* b 0x8067E954 */
label_8067E8CC:;
    cpu->downcount -= 6u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read8(cpu, cpu->gpr[31] + (u32)(s32)1);   /* lbz r0,1(r31) */
label_8067E8D0:;
    cpu->gpr[3] = 2u;   /* li r3,2 */
label_8067E8D4:;
    mem_write8(cpu, cpu->gpr[1] + (u32)(s32)12, (u8)cpu->gpr[3]);   /* stb r3,12(r1) */
label_8067E8D8:;
    cpu->gpr[3] = (u32)(s32)(s8)cpu->gpr[0];   /* extsb r3, r0 */
label_8067E8DC:;
    { s32 val_a = (s32)(cpu->gpr[3]); s32 val_b = (s32)(104u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r3, 104 */
label_8067E8E0:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_8067E958;   /* 4, 2, 0x8067E958 */
label_8067E8E4:;
    cpu->downcount -= 5u;   /* the chunk pays this on entry */
    cpu->gpr[0] = 1u;   /* li r0,1 */
label_8067E8E8:;
    mem_write8(cpu, cpu->gpr[1] + (u32)(s32)12, (u8)cpu->gpr[0]);   /* stb r0,12(r1) */
label_8067E8EC:;
    cpu->gpr[6] = cpu->gpr[3];   /* or r6, r3, r3 */
label_8067E8F0:;
    cpu->gpr[31] = cpu->gpr[31] + 1u;   /* addi r31,r31,1 */
label_8067E8F4:;
    goto label_8067E958;   /* b 0x8067E958 */
label_8067E8F8:;
    cpu->downcount -= 6u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read8(cpu, cpu->gpr[31] + (u32)(s32)1);   /* lbz r0,1(r31) */
label_8067E8FC:;
    cpu->gpr[3] = 3u;   /* li r3,3 */
label_8067E900:;
    mem_write8(cpu, cpu->gpr[1] + (u32)(s32)12, (u8)cpu->gpr[3]);   /* stb r3,12(r1) */
label_8067E904:;
    cpu->gpr[3] = (u32)(s32)(s8)cpu->gpr[0];   /* extsb r3, r0 */
label_8067E908:;
    { s32 val_a = (s32)(cpu->gpr[3]); s32 val_b = (s32)(108u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r3, 108 */
label_8067E90C:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_8067E958;   /* 4, 2, 0x8067E958 */
label_8067E910:;
    cpu->downcount -= 5u;   /* the chunk pays this on entry */
    cpu->gpr[0] = 4u;   /* li r0,4 */
label_8067E914:;
    mem_write8(cpu, cpu->gpr[1] + (u32)(s32)12, (u8)cpu->gpr[0]);   /* stb r0,12(r1) */
label_8067E918:;
    cpu->gpr[6] = cpu->gpr[3];   /* or r6, r3, r3 */
label_8067E91C:;
    cpu->gpr[31] = cpu->gpr[31] + 1u;   /* addi r31,r31,1 */
label_8067E920:;
    goto label_8067E958;   /* b 0x8067E958 */
label_8067E924:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[0] = 9u;   /* li r0,9 */
label_8067E928:;
    mem_write8(cpu, cpu->gpr[1] + (u32)(s32)12, (u8)cpu->gpr[0]);   /* stb r0,12(r1) */
label_8067E92C:;
    goto label_8067E958;   /* b 0x8067E958 */
label_8067E930:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[0] = 6u;   /* li r0,6 */
label_8067E934:;
    mem_write8(cpu, cpu->gpr[1] + (u32)(s32)12, (u8)cpu->gpr[0]);   /* stb r0,12(r1) */
label_8067E938:;
    goto label_8067E958;   /* b 0x8067E958 */
label_8067E93C:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[0] = 8u;   /* li r0,8 */
label_8067E940:;
    mem_write8(cpu, cpu->gpr[1] + (u32)(s32)12, (u8)cpu->gpr[0]);   /* stb r0,12(r1) */
label_8067E944:;
    goto label_8067E958;   /* b 0x8067E958 */
label_8067E948:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[0] = 7u;   /* li r0,7 */
label_8067E94C:;
    mem_write8(cpu, cpu->gpr[1] + (u32)(s32)12, (u8)cpu->gpr[0]);   /* stb r0,12(r1) */
label_8067E950:;
    goto label_8067E958;   /* b 0x8067E958 */
label_8067E954:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    cpu->gpr[4] = 0u;   /* li r4,0 */
label_8067E958:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[4]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r4, 0 */
label_8067E95C:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_8067E968;   /* 12, 2, 0x8067E968 */
label_8067E960:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { u32 ea = cpu->gpr[31] + (u32)(s32)1; cpu->gpr[6] = mem_read8(cpu, ea); cpu->gpr[31] = ea; }   /* lbzu r6, 1(r31) */
label_8067E964:;
    cpu->gpr[6] = (u32)(s32)(s8)cpu->gpr[6];   /* extsb r6, r6 */
label_8067E968:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    cpu->gpr[0] = cpu->gpr[6] + 4294967231u;   /* addi r0,r6,-65 */
label_8067E96C:;
    mem_write8(cpu, cpu->gpr[1] + (u32)(s32)13, (u8)cpu->gpr[6]);   /* stb r6,13(r1) */
label_8067E970:;
    { u32 val_a = (u32)(cpu->gpr[0]); u32 val_b = (u32)(55u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplwi r0, 0x0037 */
label_8067E974:;
    if ((cpu->cr & 0x40000000u) != 0u) goto label_8067EB70;   /* 12, 1, 0x8067EB70 */
label_8067E978:;
    cpu->downcount -= 7u;   /* the chunk pays this on entry */
    cpu->gpr[3] = 0x807C0000u;   /* lis r3,-32644 */
label_8067E97C:;
    cpu->gpr[0] = tls_rotl32(cpu->gpr[0], 2) & 0xFFFFFFFCu;   /* rlwinm r0, r0, 2, 0, 29 */
label_8067E980:;
    cpu->gpr[3] = cpu->gpr[3] + 4294947784u;   /* addi r3,r3,-19512 */
label_8067E984:;
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[3] + cpu->gpr[0]);   /* lwzx r3, r3, r0 */
label_8067E988:;
    cpu->ctr = cpu->gpr[3];   /* mtctr r3 */
label_8067E98C:;
    return cpu->ctr & ~3u;   /* bctr: the target is DATA-DEPENDENT - the chassis dispatches it, and lr is untouched (no link) */
label_8067EB70:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    cpu->gpr[0] = 255u;   /* li r0,255 */
label_8067EB74:;
    mem_write8(cpu, cpu->gpr[1] + (u32)(s32)13, (u8)cpu->gpr[0]);   /* stb r0,13(r1) */
label_8067EB78:;
    cpu->downcount -= 9u;   /* the chunk pays this on entry */
    cpu->gpr[6] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)8);   /* lwz r6,8(r1) */
label_8067EB7C:;
    cpu->gpr[3] = cpu->gpr[31] + 1u;   /* addi r3,r31,1 */
label_8067EB80:;
    cpu->gpr[5] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)12);   /* lwz r5,12(r1) */
label_8067EB84:;
    cpu->gpr[4] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)16);   /* lwz r4,16(r1) */
label_8067EB88:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)20);   /* lwz r0,20(r1) */
label_8067EB8C:;
    mem_write32(cpu, cpu->gpr[30] + (u32)(s32)0, cpu->gpr[6]);   /* stw r6,0(r30) */
label_8067EB90:;
    mem_write32(cpu, cpu->gpr[30] + (u32)(s32)4, cpu->gpr[5]);   /* stw r5,4(r30) */
label_8067EB94:;
    mem_write32(cpu, cpu->gpr[30] + (u32)(s32)8, cpu->gpr[4]);   /* stw r4,8(r30) */
label_8067EB98:;
    mem_write32(cpu, cpu->gpr[30] + (u32)(s32)12, cpu->gpr[0]);   /* stw r0,12(r30) */
label_8067EB9C:;
    cpu->downcount -= 8u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)52);   /* lwz r0,52(r1) */
label_8067EBA0:;
    cpu->gpr[31] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)44);   /* lwz r31,44(r1) */
label_8067EBA4:;
    cpu->gpr[30] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)40);   /* lwz r30,40(r1) */
label_8067EBA8:;
    cpu->gpr[29] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)36);   /* lwz r29,36(r1) */
label_8067EBAC:;
    cpu->lr = cpu->gpr[0];   /* mtlr r0 */
label_8067EBB0:;
    cpu->gpr[1] = cpu->gpr[1] + 48u;   /* addi r1,r1,48 */
label_8067EBB4:;
    return cpu->lr;   /* blr */
}

u32 tls_native_fn_8067E718(CPUState* cpu) {
    goto label_8067E718;   /* the region is a graph: enter at the row's pc */
label_8067E718:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[3] + (u32)(s32)0);   /* lwz r0,0(r3) */
label_8067E71C:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)16, cpu->gpr[0]);   /* stw r0,16(r1) */
label_8067E720:;
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 0 */
label_8067E724:;
    if ((cpu->cr & 0x80000000u) == 0u) goto label_8067E738;   /* 4, 0, 0x8067E738 */
label_8067E728:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    cpu->gpr[0] = 0u - cpu->gpr[0];   /* neg r0, r0 */
label_8067E72C:;
    cpu->gpr[3] = 0u;   /* li r3,0 */
label_8067E730:;
    mem_write8(cpu, cpu->gpr[1] + (u32)(s32)8, (u8)cpu->gpr[3]);   /* stb r3,8(r1) */
label_8067E734:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)16, cpu->gpr[0]);   /* stw r0,16(r1) */
label_8067E738:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    { u32 ea = cpu->gpr[31] + (u32)(s32)1; cpu->gpr[6] = mem_read8(cpu, ea); cpu->gpr[31] = ea; }   /* lbzu r6, 1(r31) */
label_8067E73C:;
    cpu->gpr[6] = (u32)(s32)(s8)cpu->gpr[6];   /* extsb r6, r6 */
label_8067E740:;
    goto label_8067E7A8;   /* b 0x8067E7A8 */
label_8067E7A8:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[7] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)16);   /* lwz r7,16(r1) */
label_8067E7AC:;
    { s32 val_a = (s32)(cpu->gpr[7]); s32 val_b = (s32)(509u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r7, 509 */
label_8067E7B0:;
    if ((cpu->cr & 0x40000000u) == 0u) goto label_8067E7E0;   /* 4, 1, 0x8067E7E0 */
label_8067E7B4:;
    cpu->downcount -= 11u;   /* the chunk pays this on entry */
    cpu->gpr[0] = 255u;   /* li r0,255 */
label_8067E7B8:;
    mem_write8(cpu, cpu->gpr[1] + (u32)(s32)13, (u8)cpu->gpr[0]);   /* stb r0,13(r1) */
label_8067E7BC:;
    cpu->gpr[5] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)8);   /* lwz r5,8(r1) */
label_8067E7C0:;
    cpu->gpr[3] = cpu->gpr[31] + 1u;   /* addi r3,r31,1 */
label_8067E7C4:;
    cpu->gpr[4] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)12);   /* lwz r4,12(r1) */
label_8067E7C8:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)20);   /* lwz r0,20(r1) */
label_8067E7CC:;
    mem_write32(cpu, cpu->gpr[30] + (u32)(s32)0, cpu->gpr[5]);   /* stw r5,0(r30) */
label_8067E7D0:;
    mem_write32(cpu, cpu->gpr[30] + (u32)(s32)4, cpu->gpr[4]);   /* stw r4,4(r30) */
label_8067E7D4:;
    mem_write32(cpu, cpu->gpr[30] + (u32)(s32)8, cpu->gpr[7]);   /* stw r7,8(r30) */
label_8067E7D8:;
    mem_write32(cpu, cpu->gpr[30] + (u32)(s32)12, cpu->gpr[0]);   /* stw r0,12(r30) */
label_8067E7DC:;
    goto label_8067EB9C;   /* b 0x8067EB9C */
label_8067E7E0:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[6]); s32 val_b = (s32)(46u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r6, 46 */
label_8067E7E4:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_8067E894;   /* 4, 2, 0x8067E894 */
label_8067E7E8:;
    cpu->downcount -= 6u;   /* the chunk pays this on entry */
    { u32 ea = cpu->gpr[31] + (u32)(s32)1; cpu->gpr[6] = mem_read8(cpu, ea); cpu->gpr[31] = ea; }   /* lbzu r6, 1(r31) */
label_8067E7EC:;
    cpu->gpr[0] = 1u;   /* li r0,1 */
label_8067E7F0:;
    mem_write8(cpu, cpu->gpr[1] + (u32)(s32)10, (u8)cpu->gpr[0]);   /* stb r0,10(r1) */
label_8067E7F4:;
    cpu->gpr[6] = (u32)(s32)(s8)cpu->gpr[6];   /* extsb r6, r6 */
label_8067E7F8:;
    { s32 val_a = (s32)(cpu->gpr[6]); s32 val_b = (s32)(42u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r6, 42 */
label_8067E7FC:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_8067E830;   /* 4, 2, 0x8067E830 */
label_8067E800:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[3] = cpu->gpr[29];   /* or r3, r29, r29 */
label_8067E804:;
    cpu->gpr[4] = 1u;   /* li r4,1 */
label_8067E808:;
    cpu->lr = 0x8067E80Cu;   /* continuation of the call at 8067E808 */
    return 0x80695358u;
label_8067E830:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    cpu->gpr[3] = 0x807C0000u;   /* lis r3,-32644 */
label_8067E834:;
    cpu->gpr[3] = cpu->gpr[3] + 4294947712u;   /* addi r3,r3,-19584 */
label_8067E838:;
    cpu->gpr[4] = mem_read32(cpu, cpu->gpr[3] + (u32)(s32)56);   /* lwz r4,56(r3) */
label_8067E83C:;
    goto label_8067E85C;   /* b 0x8067E85C */
label_8067E840:;
    cpu->downcount -= 9u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)20);   /* lwz r0,20(r1) */
label_8067E844:;
    cpu->gpr[0] = (u32)((s32)cpu->gpr[0] * 10);   /* mulli r0, r0, 10 */
label_8067E848:;
    cpu->gpr[3] = cpu->gpr[6] + cpu->gpr[0];   /* add r3, r6, r0 */
label_8067E84C:;
    { u32 ea = cpu->gpr[31] + (u32)(s32)1; cpu->gpr[6] = mem_read8(cpu, ea); cpu->gpr[31] = ea; }   /* lbzu r6, 1(r31) */
label_8067E850:;
    cpu->gpr[0] = cpu->gpr[3] + 4294967248u;   /* addi r0,r3,-48 */
label_8067E854:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)20, cpu->gpr[0]);   /* stw r0,20(r1) */
label_8067E858:;
    cpu->gpr[6] = (u32)(s32)(s8)cpu->gpr[6];   /* extsb r6, r6 */
label_8067E85C:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    { u32 val_a = (u32)(cpu->gpr[6]); u32 val_b = (u32)(255u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplwi r6, 0x00FF */
label_8067E860:;
    cpu->gpr[0] = 1u;   /* li r0,1 */
label_8067E864:;
    if ((cpu->cr & 0x40000000u) != 0u) goto label_8067E86C;   /* 12, 1, 0x8067E86C */
label_8067E868:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    cpu->gpr[0] = 0u;   /* li r0,0 */
label_8067E86C:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 0 */
label_8067E870:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_8067E87C;   /* 12, 2, 0x8067E87C */
label_8067E874:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    cpu->gpr[0] = 0u;   /* li r0,0 */
label_8067E878:;
    goto label_8067E88C;   /* b 0x8067E88C */
label_8067E87C:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[4] + (u32)(s32)8);   /* lwz r3,8(r4) */
label_8067E880:;
    cpu->gpr[0] = tls_rotl32(cpu->gpr[6], 1) & 0xFFFFFFFEu;   /* rlwinm r0, r6, 1, 0, 30 */
label_8067E884:;
    cpu->gpr[0] = mem_read16(cpu, cpu->gpr[3] + cpu->gpr[0]);   /* lhzx r0, r3, r0 */
label_8067E888:;
    cpu->gpr[0] = cpu->gpr[0] & 0x00000008u;   /* rlwinm r0,r0,0,28,28 */
label_8067E88C:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 0 */
label_8067E890:;
    if ((cpu->cr & 0x20000000u) == 0u) {
        if (cpu->downcount <= tls_oracle_chain_threshold())
            return 0x8067E840u;   /* loop yield: hand the head back */
        goto label_8067E840;
    }   /* 4, 2, 0x8067E840 */
label_8067E894:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[6]); s32 val_b = (s32)(104u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r6, 104 */
label_8067E898:;
    cpu->gpr[4] = 1u;   /* li r4,1 */
label_8067E89C:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_8067E8CC;   /* 12, 2, 0x8067E8CC */
label_8067E8A0:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[6]); s32 val_b = (s32)(108u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r6, 108 */
label_8067E8A4:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_8067E8F8;   /* 12, 2, 0x8067E8F8 */
label_8067E8A8:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[6]); s32 val_b = (s32)(76u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r6, 76 */
label_8067E8AC:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_8067E924;   /* 12, 2, 0x8067E924 */
label_8067E8B0:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[6]); s32 val_b = (s32)(106u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r6, 106 */
label_8067E8B4:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_8067E930;   /* 12, 2, 0x8067E930 */
label_8067E8B8:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[6]); s32 val_b = (s32)(116u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r6, 116 */
label_8067E8BC:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_8067E93C;   /* 12, 2, 0x8067E93C */
label_8067E8C0:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[6]); s32 val_b = (s32)(122u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r6, 122 */
label_8067E8C4:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_8067E948;   /* 12, 2, 0x8067E948 */
label_8067E8C8:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    goto label_8067E954;   /* b 0x8067E954 */
label_8067E8CC:;
    cpu->downcount -= 6u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read8(cpu, cpu->gpr[31] + (u32)(s32)1);   /* lbz r0,1(r31) */
label_8067E8D0:;
    cpu->gpr[3] = 2u;   /* li r3,2 */
label_8067E8D4:;
    mem_write8(cpu, cpu->gpr[1] + (u32)(s32)12, (u8)cpu->gpr[3]);   /* stb r3,12(r1) */
label_8067E8D8:;
    cpu->gpr[3] = (u32)(s32)(s8)cpu->gpr[0];   /* extsb r3, r0 */
label_8067E8DC:;
    { s32 val_a = (s32)(cpu->gpr[3]); s32 val_b = (s32)(104u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r3, 104 */
label_8067E8E0:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_8067E958;   /* 4, 2, 0x8067E958 */
label_8067E8E4:;
    cpu->downcount -= 5u;   /* the chunk pays this on entry */
    cpu->gpr[0] = 1u;   /* li r0,1 */
label_8067E8E8:;
    mem_write8(cpu, cpu->gpr[1] + (u32)(s32)12, (u8)cpu->gpr[0]);   /* stb r0,12(r1) */
label_8067E8EC:;
    cpu->gpr[6] = cpu->gpr[3];   /* or r6, r3, r3 */
label_8067E8F0:;
    cpu->gpr[31] = cpu->gpr[31] + 1u;   /* addi r31,r31,1 */
label_8067E8F4:;
    goto label_8067E958;   /* b 0x8067E958 */
label_8067E8F8:;
    cpu->downcount -= 6u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read8(cpu, cpu->gpr[31] + (u32)(s32)1);   /* lbz r0,1(r31) */
label_8067E8FC:;
    cpu->gpr[3] = 3u;   /* li r3,3 */
label_8067E900:;
    mem_write8(cpu, cpu->gpr[1] + (u32)(s32)12, (u8)cpu->gpr[3]);   /* stb r3,12(r1) */
label_8067E904:;
    cpu->gpr[3] = (u32)(s32)(s8)cpu->gpr[0];   /* extsb r3, r0 */
label_8067E908:;
    { s32 val_a = (s32)(cpu->gpr[3]); s32 val_b = (s32)(108u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r3, 108 */
label_8067E90C:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_8067E958;   /* 4, 2, 0x8067E958 */
label_8067E910:;
    cpu->downcount -= 5u;   /* the chunk pays this on entry */
    cpu->gpr[0] = 4u;   /* li r0,4 */
label_8067E914:;
    mem_write8(cpu, cpu->gpr[1] + (u32)(s32)12, (u8)cpu->gpr[0]);   /* stb r0,12(r1) */
label_8067E918:;
    cpu->gpr[6] = cpu->gpr[3];   /* or r6, r3, r3 */
label_8067E91C:;
    cpu->gpr[31] = cpu->gpr[31] + 1u;   /* addi r31,r31,1 */
label_8067E920:;
    goto label_8067E958;   /* b 0x8067E958 */
label_8067E924:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[0] = 9u;   /* li r0,9 */
label_8067E928:;
    mem_write8(cpu, cpu->gpr[1] + (u32)(s32)12, (u8)cpu->gpr[0]);   /* stb r0,12(r1) */
label_8067E92C:;
    goto label_8067E958;   /* b 0x8067E958 */
label_8067E930:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[0] = 6u;   /* li r0,6 */
label_8067E934:;
    mem_write8(cpu, cpu->gpr[1] + (u32)(s32)12, (u8)cpu->gpr[0]);   /* stb r0,12(r1) */
label_8067E938:;
    goto label_8067E958;   /* b 0x8067E958 */
label_8067E93C:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[0] = 8u;   /* li r0,8 */
label_8067E940:;
    mem_write8(cpu, cpu->gpr[1] + (u32)(s32)12, (u8)cpu->gpr[0]);   /* stb r0,12(r1) */
label_8067E944:;
    goto label_8067E958;   /* b 0x8067E958 */
label_8067E948:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[0] = 7u;   /* li r0,7 */
label_8067E94C:;
    mem_write8(cpu, cpu->gpr[1] + (u32)(s32)12, (u8)cpu->gpr[0]);   /* stb r0,12(r1) */
label_8067E950:;
    goto label_8067E958;   /* b 0x8067E958 */
label_8067E954:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    cpu->gpr[4] = 0u;   /* li r4,0 */
label_8067E958:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[4]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r4, 0 */
label_8067E95C:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_8067E968;   /* 12, 2, 0x8067E968 */
label_8067E960:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { u32 ea = cpu->gpr[31] + (u32)(s32)1; cpu->gpr[6] = mem_read8(cpu, ea); cpu->gpr[31] = ea; }   /* lbzu r6, 1(r31) */
label_8067E964:;
    cpu->gpr[6] = (u32)(s32)(s8)cpu->gpr[6];   /* extsb r6, r6 */
label_8067E968:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    cpu->gpr[0] = cpu->gpr[6] + 4294967231u;   /* addi r0,r6,-65 */
label_8067E96C:;
    mem_write8(cpu, cpu->gpr[1] + (u32)(s32)13, (u8)cpu->gpr[6]);   /* stb r6,13(r1) */
label_8067E970:;
    { u32 val_a = (u32)(cpu->gpr[0]); u32 val_b = (u32)(55u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplwi r0, 0x0037 */
label_8067E974:;
    if ((cpu->cr & 0x40000000u) != 0u) goto label_8067EB70;   /* 12, 1, 0x8067EB70 */
label_8067E978:;
    cpu->downcount -= 7u;   /* the chunk pays this on entry */
    cpu->gpr[3] = 0x807C0000u;   /* lis r3,-32644 */
label_8067E97C:;
    cpu->gpr[0] = tls_rotl32(cpu->gpr[0], 2) & 0xFFFFFFFCu;   /* rlwinm r0, r0, 2, 0, 29 */
label_8067E980:;
    cpu->gpr[3] = cpu->gpr[3] + 4294947784u;   /* addi r3,r3,-19512 */
label_8067E984:;
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[3] + cpu->gpr[0]);   /* lwzx r3, r3, r0 */
label_8067E988:;
    cpu->ctr = cpu->gpr[3];   /* mtctr r3 */
label_8067E98C:;
    return cpu->ctr & ~3u;   /* bctr: the target is DATA-DEPENDENT - the chassis dispatches it, and lr is untouched (no link) */
label_8067EB70:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    cpu->gpr[0] = 255u;   /* li r0,255 */
label_8067EB74:;
    mem_write8(cpu, cpu->gpr[1] + (u32)(s32)13, (u8)cpu->gpr[0]);   /* stb r0,13(r1) */
label_8067EB78:;
    cpu->downcount -= 9u;   /* the chunk pays this on entry */
    cpu->gpr[6] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)8);   /* lwz r6,8(r1) */
label_8067EB7C:;
    cpu->gpr[3] = cpu->gpr[31] + 1u;   /* addi r3,r31,1 */
label_8067EB80:;
    cpu->gpr[5] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)12);   /* lwz r5,12(r1) */
label_8067EB84:;
    cpu->gpr[4] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)16);   /* lwz r4,16(r1) */
label_8067EB88:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)20);   /* lwz r0,20(r1) */
label_8067EB8C:;
    mem_write32(cpu, cpu->gpr[30] + (u32)(s32)0, cpu->gpr[6]);   /* stw r6,0(r30) */
label_8067EB90:;
    mem_write32(cpu, cpu->gpr[30] + (u32)(s32)4, cpu->gpr[5]);   /* stw r5,4(r30) */
label_8067EB94:;
    mem_write32(cpu, cpu->gpr[30] + (u32)(s32)8, cpu->gpr[4]);   /* stw r4,8(r30) */
label_8067EB98:;
    mem_write32(cpu, cpu->gpr[30] + (u32)(s32)12, cpu->gpr[0]);   /* stw r0,12(r30) */
label_8067EB9C:;
    cpu->downcount -= 8u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)52);   /* lwz r0,52(r1) */
label_8067EBA0:;
    cpu->gpr[31] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)44);   /* lwz r31,44(r1) */
label_8067EBA4:;
    cpu->gpr[30] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)40);   /* lwz r30,40(r1) */
label_8067EBA8:;
    cpu->gpr[29] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)36);   /* lwz r29,36(r1) */
label_8067EBAC:;
    cpu->lr = cpu->gpr[0];   /* mtlr r0 */
label_8067EBB0:;
    cpu->gpr[1] = cpu->gpr[1] + 48u;   /* addi r1,r1,48 */
label_8067EBB4:;
    return cpu->lr;   /* blr */
}

u32 tls_native_fn_8067E80C(CPUState* cpu) {
    goto label_8067E80C;   /* the region is a graph: enter at the row's pc */
label_8067E80C:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[3] + (u32)(s32)0);   /* lwz r0,0(r3) */
label_8067E810:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)20, cpu->gpr[0]);   /* stw r0,20(r1) */
label_8067E814:;
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 0 */
label_8067E818:;
    if ((cpu->cr & 0x80000000u) == 0u) goto label_8067E824;   /* 4, 0, 0x8067E824 */
label_8067E81C:;
    cpu->gpr[0] = 0u;   /* li r0,0 */
label_8067E820:;
    mem_write8(cpu, cpu->gpr[1] + (u32)(s32)10, (u8)cpu->gpr[0]);   /* stb r0,10(r1) */
label_8067E824:;
    { u32 ea = cpu->gpr[31] + (u32)(s32)1; cpu->gpr[6] = mem_read8(cpu, ea); cpu->gpr[31] = ea; }   /* lbzu r6, 1(r31) */
label_8067E828:;
    cpu->gpr[6] = (u32)(s32)(s8)cpu->gpr[6];   /* extsb r6, r6 */
label_8067E82C:;
    goto label_8067E894;   /* b 0x8067E894 */
label_8067E894:;
    { s32 val_a = (s32)(cpu->gpr[6]); s32 val_b = (s32)(104u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r6, 104 */
label_8067E898:;
    cpu->gpr[4] = 1u;   /* li r4,1 */
label_8067E89C:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_8067E8CC;   /* 12, 2, 0x8067E8CC */
label_8067E8A0:;
    { s32 val_a = (s32)(cpu->gpr[6]); s32 val_b = (s32)(108u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r6, 108 */
label_8067E8A4:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_8067E8F8;   /* 12, 2, 0x8067E8F8 */
label_8067E8A8:;
    { s32 val_a = (s32)(cpu->gpr[6]); s32 val_b = (s32)(76u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r6, 76 */
label_8067E8AC:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_8067E924;   /* 12, 2, 0x8067E924 */
label_8067E8B0:;
    { s32 val_a = (s32)(cpu->gpr[6]); s32 val_b = (s32)(106u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r6, 106 */
label_8067E8B4:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_8067E930;   /* 12, 2, 0x8067E930 */
label_8067E8B8:;
    { s32 val_a = (s32)(cpu->gpr[6]); s32 val_b = (s32)(116u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r6, 116 */
label_8067E8BC:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_8067E93C;   /* 12, 2, 0x8067E93C */
label_8067E8C0:;
    { s32 val_a = (s32)(cpu->gpr[6]); s32 val_b = (s32)(122u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r6, 122 */
label_8067E8C4:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_8067E948;   /* 12, 2, 0x8067E948 */
label_8067E8C8:;
    goto label_8067E954;   /* b 0x8067E954 */
label_8067E8CC:;
    cpu->gpr[0] = mem_read8(cpu, cpu->gpr[31] + (u32)(s32)1);   /* lbz r0,1(r31) */
label_8067E8D0:;
    cpu->gpr[3] = 2u;   /* li r3,2 */
label_8067E8D4:;
    mem_write8(cpu, cpu->gpr[1] + (u32)(s32)12, (u8)cpu->gpr[3]);   /* stb r3,12(r1) */
label_8067E8D8:;
    cpu->gpr[3] = (u32)(s32)(s8)cpu->gpr[0];   /* extsb r3, r0 */
label_8067E8DC:;
    { s32 val_a = (s32)(cpu->gpr[3]); s32 val_b = (s32)(104u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r3, 104 */
label_8067E8E0:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_8067E958;   /* 4, 2, 0x8067E958 */
label_8067E8E4:;
    cpu->gpr[0] = 1u;   /* li r0,1 */
label_8067E8E8:;
    mem_write8(cpu, cpu->gpr[1] + (u32)(s32)12, (u8)cpu->gpr[0]);   /* stb r0,12(r1) */
label_8067E8EC:;
    cpu->gpr[6] = cpu->gpr[3];   /* or r6, r3, r3 */
label_8067E8F0:;
    cpu->gpr[31] = cpu->gpr[31] + 1u;   /* addi r31,r31,1 */
label_8067E8F4:;
    goto label_8067E958;   /* b 0x8067E958 */
label_8067E8F8:;
    cpu->gpr[0] = mem_read8(cpu, cpu->gpr[31] + (u32)(s32)1);   /* lbz r0,1(r31) */
label_8067E8FC:;
    cpu->gpr[3] = 3u;   /* li r3,3 */
label_8067E900:;
    mem_write8(cpu, cpu->gpr[1] + (u32)(s32)12, (u8)cpu->gpr[3]);   /* stb r3,12(r1) */
label_8067E904:;
    cpu->gpr[3] = (u32)(s32)(s8)cpu->gpr[0];   /* extsb r3, r0 */
label_8067E908:;
    { s32 val_a = (s32)(cpu->gpr[3]); s32 val_b = (s32)(108u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r3, 108 */
label_8067E90C:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_8067E958;   /* 4, 2, 0x8067E958 */
label_8067E910:;
    cpu->gpr[0] = 4u;   /* li r0,4 */
label_8067E914:;
    mem_write8(cpu, cpu->gpr[1] + (u32)(s32)12, (u8)cpu->gpr[0]);   /* stb r0,12(r1) */
label_8067E918:;
    cpu->gpr[6] = cpu->gpr[3];   /* or r6, r3, r3 */
label_8067E91C:;
    cpu->gpr[31] = cpu->gpr[31] + 1u;   /* addi r31,r31,1 */
label_8067E920:;
    goto label_8067E958;   /* b 0x8067E958 */
label_8067E924:;
    cpu->gpr[0] = 9u;   /* li r0,9 */
label_8067E928:;
    mem_write8(cpu, cpu->gpr[1] + (u32)(s32)12, (u8)cpu->gpr[0]);   /* stb r0,12(r1) */
label_8067E92C:;
    goto label_8067E958;   /* b 0x8067E958 */
label_8067E930:;
    cpu->gpr[0] = 6u;   /* li r0,6 */
label_8067E934:;
    mem_write8(cpu, cpu->gpr[1] + (u32)(s32)12, (u8)cpu->gpr[0]);   /* stb r0,12(r1) */
label_8067E938:;
    goto label_8067E958;   /* b 0x8067E958 */
label_8067E93C:;
    cpu->gpr[0] = 8u;   /* li r0,8 */
label_8067E940:;
    mem_write8(cpu, cpu->gpr[1] + (u32)(s32)12, (u8)cpu->gpr[0]);   /* stb r0,12(r1) */
label_8067E944:;
    goto label_8067E958;   /* b 0x8067E958 */
label_8067E948:;
    cpu->gpr[0] = 7u;   /* li r0,7 */
label_8067E94C:;
    mem_write8(cpu, cpu->gpr[1] + (u32)(s32)12, (u8)cpu->gpr[0]);   /* stb r0,12(r1) */
label_8067E950:;
    goto label_8067E958;   /* b 0x8067E958 */
label_8067E954:;
    cpu->gpr[4] = 0u;   /* li r4,0 */
label_8067E958:;
    { s32 val_a = (s32)(cpu->gpr[4]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r4, 0 */
label_8067E95C:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_8067E968;   /* 12, 2, 0x8067E968 */
label_8067E960:;
    { u32 ea = cpu->gpr[31] + (u32)(s32)1; cpu->gpr[6] = mem_read8(cpu, ea); cpu->gpr[31] = ea; }   /* lbzu r6, 1(r31) */
label_8067E964:;
    cpu->gpr[6] = (u32)(s32)(s8)cpu->gpr[6];   /* extsb r6, r6 */
label_8067E968:;
    cpu->gpr[0] = cpu->gpr[6] + 4294967231u;   /* addi r0,r6,-65 */
label_8067E96C:;
    mem_write8(cpu, cpu->gpr[1] + (u32)(s32)13, (u8)cpu->gpr[6]);   /* stb r6,13(r1) */
label_8067E970:;
    { u32 val_a = (u32)(cpu->gpr[0]); u32 val_b = (u32)(55u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplwi r0, 0x0037 */
label_8067E974:;
    if ((cpu->cr & 0x40000000u) != 0u) goto label_8067EB70;   /* 12, 1, 0x8067EB70 */
label_8067E978:;
    cpu->gpr[3] = 0x807C0000u;   /* lis r3,-32644 */
label_8067E97C:;
    cpu->gpr[0] = tls_rotl32(cpu->gpr[0], 2) & 0xFFFFFFFCu;   /* rlwinm r0, r0, 2, 0, 29 */
label_8067E980:;
    cpu->gpr[3] = cpu->gpr[3] + 4294947784u;   /* addi r3,r3,-19512 */
label_8067E984:;
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[3] + cpu->gpr[0]);   /* lwzx r3, r3, r0 */
label_8067E988:;
    cpu->ctr = cpu->gpr[3];   /* mtctr r3 */
label_8067E98C:;
    return cpu->ctr & ~3u;   /* bctr: the target is DATA-DEPENDENT - the chassis dispatches it, and lr is untouched (no link) */
label_8067EB70:;
    cpu->gpr[0] = 255u;   /* li r0,255 */
label_8067EB74:;
    mem_write8(cpu, cpu->gpr[1] + (u32)(s32)13, (u8)cpu->gpr[0]);   /* stb r0,13(r1) */
label_8067EB78:;
    cpu->gpr[6] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)8);   /* lwz r6,8(r1) */
label_8067EB7C:;
    cpu->gpr[3] = cpu->gpr[31] + 1u;   /* addi r3,r31,1 */
label_8067EB80:;
    cpu->gpr[5] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)12);   /* lwz r5,12(r1) */
label_8067EB84:;
    cpu->gpr[4] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)16);   /* lwz r4,16(r1) */
label_8067EB88:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)20);   /* lwz r0,20(r1) */
label_8067EB8C:;
    mem_write32(cpu, cpu->gpr[30] + (u32)(s32)0, cpu->gpr[6]);   /* stw r6,0(r30) */
label_8067EB90:;
    mem_write32(cpu, cpu->gpr[30] + (u32)(s32)4, cpu->gpr[5]);   /* stw r5,4(r30) */
label_8067EB94:;
    mem_write32(cpu, cpu->gpr[30] + (u32)(s32)8, cpu->gpr[4]);   /* stw r4,8(r30) */
label_8067EB98:;
    mem_write32(cpu, cpu->gpr[30] + (u32)(s32)12, cpu->gpr[0]);   /* stw r0,12(r30) */
label_8067EB9C:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)52);   /* lwz r0,52(r1) */
label_8067EBA0:;
    cpu->gpr[31] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)44);   /* lwz r31,44(r1) */
label_8067EBA4:;
    cpu->gpr[30] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)40);   /* lwz r30,40(r1) */
label_8067EBA8:;
    cpu->gpr[29] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)36);   /* lwz r29,36(r1) */
label_8067EBAC:;
    cpu->lr = cpu->gpr[0];   /* mtlr r0 */
label_8067EBB0:;
    cpu->gpr[1] = cpu->gpr[1] + 48u;   /* addi r1,r1,48 */
label_8067EBB4:;
    return cpu->lr;   /* blr */
}
