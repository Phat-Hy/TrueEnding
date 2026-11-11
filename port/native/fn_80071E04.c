/* Port of gx_drawScreenQuad (0x80071E04, game_sequence.c) - 119 of its pieces, EMITTED by tools/port_emit_pieces.py from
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
// PORT-ROW: 0x80071E04  tls_native_fn_80071E04  pc  none  0x80695EA8	0x80071E18   # piece 0
// PORT-ROW: 0x80071E18  tls_native_fn_80071E18  pc  none  0x80074EC8	0x80071E40   # piece 1
// PORT-ROW: 0x80071E40  tls_native_fn_80071E40  pc  none  0x80618570	0x80071EC8   # piece 2
// PORT-ROW: 0x80071EC8  tls_native_fn_80071EC8  pc  none  0x80695D84	0x80071EEC   # piece 3
// PORT-ROW: 0x80071EEC  tls_native_fn_80071EEC  pc  none  0x80695D84	0x80071F14   # piece 4
// PORT-ROW: 0x80071F14  tls_native_fn_80071F14  pc  none  0x80695D84	0x80071F3C   # piece 5
// PORT-ROW: 0x80071F3C  tls_native_fn_80071F3C  pc  none  0x80695D84	0x80071F64   # piece 6
// PORT-ROW: 0x80071F64  tls_native_fn_80071F64  pc  none  0x806185C0	0x80071F74   # piece 7
// PORT-ROW: 0x80071F74  tls_native_fn_80071F74  pc  none  0x8009BF3C	0x80071F9C   # piece 8
// PORT-ROW: 0x80071F9C  tls_native_fn_80071F9C  pc  none  0x80613960	0x80071FF8   # piece 9
// PORT-ROW: 0x80071FF8  tls_native_fn_80071FF8  pc  none  0x80613960	0x80072014   # piece 10
// PORT-ROW: 0x80072014  tls_native_fn_80072014  pc  none  0x80613960	0x80072030   # piece 11
// PORT-ROW: 0x80072030  tls_native_fn_80072030  pc  none  0x80613960	0x8007204C   # piece 12
// PORT-ROW: 0x8007204C  tls_native_fn_8007204C  pc  none  0x80613960	0x80072068   # piece 13
// PORT-ROW: 0x80072068  tls_native_fn_80072068  pc  none  0x80613960	0x80072084   # piece 14
// PORT-ROW: 0x80072084  tls_native_fn_80072084  pc  none  0x80613960	0x800720A0   # piece 15
// PORT-ROW: 0x800720A0  tls_native_fn_800720A0  pc  none  0x80613960	0x800720BC   # piece 16
// PORT-ROW: 0x800720BC  tls_native_fn_800720BC  pc  none  0x80613BB0	0x800720C4   # piece 17
// PORT-ROW: 0x800720C4  tls_native_fn_800720C4  pc  none  0x806134E0	0x800720C8   # piece 18
// PORT-ROW: 0x800720C8  tls_native_fn_800720C8  pc  none  0x80613950	0x800720CC   # piece 19
// PORT-ROW: 0x800720CC  tls_native_fn_800720CC  pc  none  0x806149C0	0x800720D8   # piece 20
// PORT-ROW: 0x800720D8  tls_native_fn_800720D8  pc  none  0x80614A00	0x800720E4   # piece 21
// PORT-ROW: 0x800720E4  tls_native_fn_800720E4  pc  none  0x80614A40	0x800720F4   # piece 22
// PORT-ROW: 0x800720F4  tls_native_fn_800720F4  pc  none  0x80614A40	0x80072104   # piece 23
// PORT-ROW: 0x80072104  tls_native_fn_80072104  pc  none  0x80614A40	0x80072114   # piece 24
// PORT-ROW: 0x80072114  tls_native_fn_80072114  pc  none  0x80614A40	0x80072124   # piece 25
// PORT-ROW: 0x80072124  tls_native_fn_80072124  pc  none  0x80614A40	0x80072134   # piece 26
// PORT-ROW: 0x80072134  tls_native_fn_80072134  pc  none  0x80614A40	0x80072144   # piece 27
// PORT-ROW: 0x80072144  tls_native_fn_80072144  pc  none  0x80614A40	0x80072154   # piece 28
// PORT-ROW: 0x80072154  tls_native_fn_80072154  pc  none  0x80614A40	0x80072164   # piece 29
// PORT-ROW: 0x80072164  tls_native_fn_80072164  pc  none  0x80616840	0x80072178   # piece 30
// PORT-ROW: 0x80072178  tls_native_fn_80072178  pc  none  0x806168C0	0x80072188   # piece 31
// PORT-ROW: 0x80072188  tls_native_fn_80072188  pc  none  0x80616840	0x8007219C   # piece 32
// PORT-ROW: 0x8007219C  tls_native_fn_8007219C  pc  none  0x806168C0	0x800721AC   # piece 33
// PORT-ROW: 0x800721AC  tls_native_fn_800721AC  pc  none  0x80616840	0x800721C0   # piece 34
// PORT-ROW: 0x800721C0  tls_native_fn_800721C0  pc  none  0x806168C0	0x800721D0   # piece 35
// PORT-ROW: 0x800721D0  tls_native_fn_800721D0  pc  none  0x80616840	0x800721E4   # piece 36
// PORT-ROW: 0x800721E4  tls_native_fn_800721E4  pc  none  0x806168C0	0x800721F4   # piece 37
// PORT-ROW: 0x800721F4  tls_native_fn_800721F4  pc  none  0x80616840	0x80072208   # piece 38
// PORT-ROW: 0x80072208  tls_native_fn_80072208  pc  none  0x806168C0	0x80072218   # piece 39
// PORT-ROW: 0x80072218  tls_native_fn_80072218  pc  none  0x80616840	0x8007222C   # piece 40
// PORT-ROW: 0x8007222C  tls_native_fn_8007222C  pc  none  0x806168C0	0x8007223C   # piece 41
// PORT-ROW: 0x8007223C  tls_native_fn_8007223C  pc  none  0x80616840	0x80072250   # piece 42
// PORT-ROW: 0x80072250  tls_native_fn_80072250  pc  none  0x806168C0	0x80072260   # piece 43
// PORT-ROW: 0x80072260  tls_native_fn_80072260  pc  none  0x80616840	0x80072274   # piece 44
// PORT-ROW: 0x80072274  tls_native_fn_80072274  pc  none  0x806168C0	0x80072284   # piece 45
// PORT-ROW: 0x80072284  tls_native_fn_80072284  pc  none  0x80618350	0x800722C8   # piece 46
// PORT-ROW: 0x800722C8  tls_native_fn_800722C8  pc  none  0x806183A0	0x800722D4   # piece 47
// PORT-ROW: 0x800722D4  tls_native_fn_800722D4  pc  none  0x80618400	0x800722DC   # piece 48
// PORT-ROW: 0x800722DC  tls_native_fn_800722DC  pc  none  0x80618420	0x800722EC   # piece 49
// PORT-ROW: 0x800722EC  tls_native_fn_800722EC  pc  none  0x80618420	0x800722FC   # piece 50
// PORT-ROW: 0x800722FC  tls_native_fn_800722FC  pc  none  0x80618570	0x80072378   # piece 51
// PORT-ROW: 0x80072378  tls_native_fn_80072378  pc  none  0x80695D84	0x8007239C   # piece 52
// PORT-ROW: 0x8007239C  tls_native_fn_8007239C  pc  none  0x80695D84	0x800723C4   # piece 53
// PORT-ROW: 0x800723C4  tls_native_fn_800723C4  pc  none  0x80695D84	0x800723EC   # piece 54
// PORT-ROW: 0x800723EC  tls_native_fn_800723EC  pc  none  0x80695D84	0x80072414   # piece 55
// PORT-ROW: 0x80072414  tls_native_fn_80072414  pc  none  0x806185C0	0x80072424   # piece 56
// PORT-ROW: 0x80072424  tls_native_fn_80072424  pc  none  0x80614AB0	0x8007242C   # piece 57
// PORT-ROW: 0x8007242C  tls_native_fn_8007242C  pc  none  0x80614A80	0x80072434   # piece 58
// PORT-ROW: 0x80072434  tls_native_fn_80072434  pc  none  0x80618670	0x8007243C   # piece 59
// PORT-ROW: 0x8007243C  tls_native_fn_8007243C  pc  none  0x80618630	0x80072448   # piece 60
// PORT-ROW: 0x80072448  tls_native_fn_80072448  pc  none  0x80615D20	0x80072450   # piece 61
// PORT-ROW: 0x80072450  tls_native_fn_80072450  pc  none  0x80615D50	0x80072470   # piece 62
// PORT-ROW: 0x80072470  tls_native_fn_80072470  pc  none  0x80615B60	0x80072480   # piece 63
// PORT-ROW: 0x80072480  tls_native_fn_80072480  pc  none  0x80615C40	0x80072494   # piece 64
// PORT-ROW: 0x80072494  tls_native_fn_80072494  pc  none  0x80615D50	0x800724B4   # piece 65
// PORT-ROW: 0x800724B4  tls_native_fn_800724B4  pc  none  0x80615B60	0x800724C4   # piece 66
// PORT-ROW: 0x800724C4  tls_native_fn_800724C4  pc  none  0x80615C40	0x800724D8   # piece 67
// PORT-ROW: 0x800724D8  tls_native_fn_800724D8  pc  none  0x806167B0	0x800724DC   # piece 68
// PORT-ROW: 0x800724DC  tls_native_fn_800724DC  pc  none   # piece 69 (returns cpu->lr)
// PORT-ROW: 0x80072504  tls_native_fn_80072504  pc  none   # piece 70 (returns cpu->lr)
// PORT-ROW: 0x8007252C  tls_native_fn_8007252C  pc  none   # piece 71 (returns cpu->lr)
// PORT-ROW: 0x80072550  tls_native_fn_80072550  pc  none   # piece 72 (returns cpu->lr)
// PORT-ROW: 0x8007257C  tls_native_fn_8007257C  pc  none   # piece 73 (returns cpu->lr)
// PORT-ROW: 0x800725A0  tls_native_fn_800725A0  pc  none  0x80617880	0x800725C4   # piece 74
// PORT-ROW: 0x800725C4  tls_native_fn_800725C4  pc  none  0x80617880	0x800725D8   # piece 75
// PORT-ROW: 0x800725D8  tls_native_fn_800725D8  pc  none  0x80617880	0x800725EC   # piece 76
// PORT-ROW: 0x800725EC  tls_native_fn_800725EC  pc  none  0x80617880	0x80072600   # piece 77
// PORT-ROW: 0x80072600  tls_native_fn_80072600  pc  none  0x80617880	0x80072614   # piece 78
// PORT-ROW: 0x80072614  tls_native_fn_80072614  pc  none  0x80617880	0x80072628   # piece 79
// PORT-ROW: 0x80072628  tls_native_fn_80072628  pc  none  0x80617880	0x8007263C   # piece 80
// PORT-ROW: 0x8007263C  tls_native_fn_8007263C  pc  none  0x80617880	0x80072650   # piece 81
// PORT-ROW: 0x80072650  tls_native_fn_80072650  pc  none  0x80617880	0x80072664   # piece 82
// PORT-ROW: 0x80072664  tls_native_fn_80072664  pc  none  0x80617880	0x80072678   # piece 83
// PORT-ROW: 0x80072678  tls_native_fn_80072678  pc  none  0x80617880	0x8007268C   # piece 84
// PORT-ROW: 0x8007268C  tls_native_fn_8007268C  pc  none  0x80617880	0x800726A0   # piece 85
// PORT-ROW: 0x800726A0  tls_native_fn_800726A0  pc  none  0x80617880	0x800726B4   # piece 86
// PORT-ROW: 0x800726B4  tls_native_fn_800726B4  pc  none  0x80617880	0x800726C8   # piece 87
// PORT-ROW: 0x800726C8  tls_native_fn_800726C8  pc  none  0x80617880	0x800726DC   # piece 88
// PORT-ROW: 0x800726DC  tls_native_fn_800726DC  pc  none  0x80617880	0x800726F0   # piece 89
// PORT-ROW: 0x800726F0  tls_native_fn_800726F0  pc  none  0x806179E0	0x800726F8   # piece 90
// PORT-ROW: 0x800726F8  tls_native_fn_800726F8  pc  none  0x80617340	0x80072704   # piece 91
// PORT-ROW: 0x80072704  tls_native_fn_80072704  pc  none  0x806177B0	0x8007271C   # piece 92
// PORT-ROW: 0x8007271C  tls_native_fn_8007271C  pc  none  0x806177F0	0x8007272C   # piece 93
// PORT-ROW: 0x8007272C  tls_native_fn_8007272C  pc  none  0x80617650	0x8007273C   # piece 94
// PORT-ROW: 0x8007273C  tls_native_fn_8007273C  pc  none  0x806176A0	0x80072748   # piece 95
// PORT-ROW: 0x80072748  tls_native_fn_80072748  pc  none  0x806176F0	0x80072758   # piece 96
// PORT-ROW: 0x80072758  tls_native_fn_80072758  pc  none  yield:0x80072730   # piece 97 (returns cpu->lr)
// PORT-ROW: 0x8007277C  tls_native_fn_8007277C  pc  none  0x80617730	0x80072794   # piece 98
// PORT-ROW: 0x80072794  tls_native_fn_80072794  pc  none  0x80617730	0x800727AC   # piece 99
// PORT-ROW: 0x800727AC  tls_native_fn_800727AC  pc  none  0x80617730	0x800727C4   # piece 100
// PORT-ROW: 0x800727C4  tls_native_fn_800727C4  pc  none  0x80617220	0x800727D0   # piece 101
// PORT-ROW: 0x800727D0  tls_native_fn_800727D0  pc  none  yield:0x800727C8   # piece 102 (returns cpu->lr)
// PORT-ROW: 0x800727E4  tls_native_fn_800727E4  pc  none  0x80617030	0x800727F4   # piece 103
// PORT-ROW: 0x800727F4  tls_native_fn_800727F4  pc  none  0x80617030	0x80072804   # piece 104
// PORT-ROW: 0x80072804  tls_native_fn_80072804  pc  none  0x80617030	0x80072814   # piece 105
// PORT-ROW: 0x80072814  tls_native_fn_80072814  pc  none  0x80617030	0x80072824   # piece 106
// PORT-ROW: 0x80072824  tls_native_fn_80072824  pc  none  0x80617A10	0x80072848   # piece 107
// PORT-ROW: 0x80072848  tls_native_fn_80072848  pc  none  0x80617C40	0x80072858   # piece 108
// PORT-ROW: 0x80072858  tls_native_fn_80072858  pc  none  0x80617D50	0x8007286C   # piece 109
// PORT-ROW: 0x8007286C  tls_native_fn_8007286C  pc  none  0x80617DA0	0x80072874   # piece 110
// PORT-ROW: 0x80072874  tls_native_fn_80072874  pc  none  0x80617DD0	0x8007287C   # piece 111
// PORT-ROW: 0x8007287C  tls_native_fn_8007287C  pc  none  0x80617E00	0x8007288C   # piece 112
// PORT-ROW: 0x8007288C  tls_native_fn_8007288C  pc  none  0x80617E40	0x80072894   # piece 113
// PORT-ROW: 0x80072894  tls_native_fn_80072894  pc  none  0x80617F20	0x8007289C   # piece 114
// PORT-ROW: 0x8007289C  tls_native_fn_8007289C  pc  none  0x80617F50	0x800728A8   # piece 115
// PORT-ROW: 0x800728A8  tls_native_fn_800728A8  pc  none  0x800761A8	0x800728FC   # piece 116
// PORT-ROW: 0x800728FC  tls_native_fn_800728FC  pc  none  0x80695EF4	0x80072904   # piece 117
// PORT-ROW: 0x80072904  tls_native_fn_80072904  pc  none  ret:148   # piece 118 (returns the caller's lr from r1+148 - 4 columns?)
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

u32 tls_native_fn_80071E04(CPUState* cpu) {
    { u32 ea = cpu->gpr[1] + (u32)(s32)-144; mem_write32(cpu, ea, cpu->gpr[1]); cpu->gpr[1] = ea; }   /* stwu r1, -144(r1) */
    cpu->gpr[0] = cpu->lr;   /* mflr r0 */
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)148, cpu->gpr[0]);   /* stw r0,148(r1) */
    cpu->gpr[11] = cpu->gpr[1] + 144u;   /* addi r11,r1,144 */
    cpu->lr = 0x80071E18u;
    return 0x80695EA8u;
}

u32 tls_native_fn_80071E18(CPUState* cpu) {
    cpu->gpr[0] = 0x43300000u;   /* lis r0,17200 */
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)96, cpu->gpr[0]);   /* stw r0,96(r1) */
    cpu->gpr[29] = cpu->gpr[3];   /* or r29, r3, r3 */
    cpu->gpr[4] = 0u;   /* li r4,0 */
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)104, cpu->gpr[0]);   /* stw r0,104(r1) */
    cpu->gpr[5] = 0u;   /* li r5,0 */
    cpu->gpr[6] = 0u;   /* li r6,0 */
    cpu->gpr[7] = 0u;   /* li r7,0 */
    cpu->gpr[8] = 0u;   /* li r8,0 */
    cpu->lr = 0x80071E40u;
    return 0x80074EC8u;
}

u32 tls_native_fn_80071E40(CPUState* cpu) {
    cpu->gpr[30] = 0u;   /* li r30,0 */
    cpu->gpr[5] = mem_read32(cpu, cpu->gpr[29] + (u32)(s32)60);   /* lwz r5,60(r29) */
    cpu->gpr[0] = cpu->gpr[30] ^ 0x80000000u;   /* xoris r0, r30, 0x8000 */
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)100, cpu->gpr[0]);   /* stw r0,100(r1) */
    cpu->gpr[4] = mem_read32(cpu, cpu->gpr[29] + (u32)(s32)64);   /* lwz r4,64(r29) */
    cpu->gpr[31] = 0x80730000u;   /* lis r31,-32653 */
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)108, cpu->gpr[0]);   /* stw r0,108(r1) */
    cpu->gpr[3] = cpu->gpr[5] ^ 0x80000000u;   /* xoris r3, r5, 0x8000 */
    ppc_fp_available_inline(cpu, 0x80071E60);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[0] = tls_ldf64(cpu, cpu->gpr[1] + (u32)(s32)96);   /* lfd f0,96(r1) */
    cpu->gpr[0] = cpu->gpr[4] ^ 0x80000000u;   /* xoris r0, r4, 0x8000 */
    ppc_fp_available_inline(cpu, 0x80071E68);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[2] = tls_ldf64(cpu, cpu->gpr[1] + (u32)(s32)104);   /* lfd f2,104(r1) */
    ppc_fp_available_inline(cpu, 0x80071E6C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[6] = tls_ldf64(cpu, cpu->gpr[31] + (u32)(s32)5832);   /* lfd f6,5832(r31) */
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)100, cpu->gpr[3]);   /* stw r3,100(r1) */
    ppc_fp_available_inline(cpu, 0x80071E74);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fsubs(cpu, 5u, 0u, 6u);   /* fsubs f5, f0, f6 */
    ppc_fp_available_inline(cpu, 0x80071E78);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[7] = (f64)tls_ldf32(cpu, cpu->gpr[29] + (u32)(s32)88);   /* lfs f7,88(r29) */
    cpu->ps1[7] = cpu->fpr[7];   /* lfs writes the paired-single half too */
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)108, cpu->gpr[0]);   /* stw r0,108(r1) */
    ppc_fp_available_inline(cpu, 0x80071E80);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fsubs(cpu, 2u, 2u, 6u);   /* fsubs f2, f2, f6 */
    ppc_fp_available_inline(cpu, 0x80071E84);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[1] = tls_ldf64(cpu, cpu->gpr[1] + (u32)(s32)96);   /* lfd f1,96(r1) */
    ppc_fp_available_inline(cpu, 0x80071E88);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[0] = tls_ldf64(cpu, cpu->gpr[1] + (u32)(s32)104);   /* lfd f0,104(r1) */
    ppc_fp_available_inline(cpu, 0x80071E8C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fsubs(cpu, 3u, 1u, 6u);   /* fsubs f3, f1, f6 */
    ppc_fp_available_inline(cpu, 0x80071E90);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[4] = (f64)tls_ldf32(cpu, cpu->gpr[29] + (u32)(s32)92);   /* lfs f4,92(r29) */
    cpu->ps1[4] = cpu->fpr[4];   /* lfs writes the paired-single half too */
    ppc_fp_available_inline(cpu, 0x80071E94);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fsubs(cpu, 0u, 0u, 6u);   /* fsubs f0, f0, f6 */
    mem_write32(cpu, cpu->gpr[29] + (u32)(s32)220, cpu->gpr[30]);   /* stw r30,220(r29) */
    ppc_fp_available_inline(cpu, 0x80071E9C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fadds(cpu, 1u, 7u, 5u);   /* fadds f1, f7, f5 */
    ppc_fp_available_inline(cpu, 0x80071EA0);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[5] = (f64)tls_ldf32(cpu, cpu->gpr[2] + (u32)(s32)-31536);   /* lfs f5,-31536(r2) */
    cpu->ps1[5] = cpu->fpr[5];   /* lfs writes the paired-single half too */
    ppc_fp_available_inline(cpu, 0x80071EA4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fadds(cpu, 2u, 4u, 2u);   /* fadds f2, f4, f2 */
    mem_write32(cpu, cpu->gpr[29] + (u32)(s32)96, cpu->gpr[30]);   /* stw r30,96(r29) */
    ppc_fp_available_inline(cpu, 0x80071EAC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fadds(cpu, 3u, 3u, 7u);   /* fadds f3, f3, f7 */
    ppc_fp_available_inline(cpu, 0x80071EB0);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[6] = (f64)tls_ldf32(cpu, cpu->gpr[2] + (u32)(s32)-31532);   /* lfs f6,-31532(r2) */
    cpu->ps1[6] = cpu->fpr[6];   /* lfs writes the paired-single half too */
    ppc_fp_available_inline(cpu, 0x80071EB4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fadds(cpu, 4u, 0u, 4u);   /* fadds f4, f0, f4 */
    mem_write32(cpu, cpu->gpr[29] + (u32)(s32)100, cpu->gpr[30]);   /* stw r30,100(r29) */
    mem_write32(cpu, cpu->gpr[29] + (u32)(s32)104, cpu->gpr[5]);   /* stw r5,104(r29) */
    mem_write32(cpu, cpu->gpr[29] + (u32)(s32)108, cpu->gpr[4]);   /* stw r4,108(r29) */
    cpu->lr = 0x80071EC8u;
    return 0x80618570u;
}

u32 tls_native_fn_80071EC8(CPUState* cpu) {
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[29] + (u32)(s32)108);   /* lwz r0,108(r29) */
    ppc_fp_available_inline(cpu, 0x80071ECC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[2] = tls_ldf64(cpu, cpu->gpr[31] + (u32)(s32)5832);   /* lfd f2,5832(r31) */
    cpu->gpr[0] = cpu->gpr[0] ^ 0x80000000u;   /* xoris r0, r0, 0x8000 */
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)100, cpu->gpr[0]);   /* stw r0,100(r1) */
    ppc_fp_available_inline(cpu, 0x80071ED8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[29] + (u32)(s32)92);   /* lfs f0,92(r29) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
    ppc_fp_available_inline(cpu, 0x80071EDC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[1] = tls_ldf64(cpu, cpu->gpr[1] + (u32)(s32)96);   /* lfd f1,96(r1) */
    ppc_fp_available_inline(cpu, 0x80071EE0);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fsubs(cpu, 1u, 1u, 2u);   /* fsubs f1, f1, f2 */
    ppc_fp_available_inline(cpu, 0x80071EE4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fadds(cpu, 1u, 1u, 0u);   /* fadds f1, f1, f0 */
    cpu->lr = 0x80071EECu;
    return 0x80695D84u;
}

u32 tls_native_fn_80071EEC(CPUState* cpu) {
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[29] + (u32)(s32)104);   /* lwz r0,104(r29) */
    cpu->gpr[28] = cpu->gpr[3];   /* or r28, r3, r3 */
    ppc_fp_available_inline(cpu, 0x80071EF4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[2] = tls_ldf64(cpu, cpu->gpr[31] + (u32)(s32)5832);   /* lfd f2,5832(r31) */
    cpu->gpr[0] = cpu->gpr[0] ^ 0x80000000u;   /* xoris r0, r0, 0x8000 */
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)108, cpu->gpr[0]);   /* stw r0,108(r1) */
    ppc_fp_available_inline(cpu, 0x80071F00);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[29] + (u32)(s32)88);   /* lfs f0,88(r29) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
    ppc_fp_available_inline(cpu, 0x80071F04);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[1] = tls_ldf64(cpu, cpu->gpr[1] + (u32)(s32)104);   /* lfd f1,104(r1) */
    ppc_fp_available_inline(cpu, 0x80071F08);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fsubs(cpu, 1u, 1u, 2u);   /* fsubs f1, f1, f2 */
    ppc_fp_available_inline(cpu, 0x80071F0C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fadds(cpu, 1u, 1u, 0u);   /* fadds f1, f1, f0 */
    cpu->lr = 0x80071F14u;
    return 0x80695D84u;
}

u32 tls_native_fn_80071F14(CPUState* cpu) {
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[29] + (u32)(s32)100);   /* lwz r0,100(r29) */
    cpu->gpr[27] = cpu->gpr[3];   /* or r27, r3, r3 */
    ppc_fp_available_inline(cpu, 0x80071F1C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[1] = tls_ldf64(cpu, cpu->gpr[31] + (u32)(s32)5832);   /* lfd f1,5832(r31) */
    cpu->gpr[0] = cpu->gpr[0] ^ 0x80000000u;   /* xoris r0, r0, 0x8000 */
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)100, cpu->gpr[0]);   /* stw r0,100(r1) */
    ppc_fp_available_inline(cpu, 0x80071F28);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[2] = (f64)tls_ldf32(cpu, cpu->gpr[29] + (u32)(s32)92);   /* lfs f2,92(r29) */
    cpu->ps1[2] = cpu->fpr[2];   /* lfs writes the paired-single half too */
    ppc_fp_available_inline(cpu, 0x80071F2C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[0] = tls_ldf64(cpu, cpu->gpr[1] + (u32)(s32)96);   /* lfd f0,96(r1) */
    ppc_fp_available_inline(cpu, 0x80071F30);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fsubs(cpu, 0u, 0u, 1u);   /* fsubs f0, f0, f1 */
    ppc_fp_available_inline(cpu, 0x80071F34);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fadds(cpu, 1u, 2u, 0u);   /* fadds f1, f2, f0 */
    cpu->lr = 0x80071F3Cu;
    return 0x80695D84u;
}

u32 tls_native_fn_80071F3C(CPUState* cpu) {
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[29] + (u32)(s32)96);   /* lwz r0,96(r29) */
    cpu->gpr[26] = cpu->gpr[3];   /* or r26, r3, r3 */
    ppc_fp_available_inline(cpu, 0x80071F44);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[1] = tls_ldf64(cpu, cpu->gpr[31] + (u32)(s32)5832);   /* lfd f1,5832(r31) */
    cpu->gpr[0] = cpu->gpr[0] ^ 0x80000000u;   /* xoris r0, r0, 0x8000 */
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)108, cpu->gpr[0]);   /* stw r0,108(r1) */
    ppc_fp_available_inline(cpu, 0x80071F50);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[2] = (f64)tls_ldf32(cpu, cpu->gpr[29] + (u32)(s32)88);   /* lfs f2,88(r29) */
    cpu->ps1[2] = cpu->fpr[2];   /* lfs writes the paired-single half too */
    ppc_fp_available_inline(cpu, 0x80071F54);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[0] = tls_ldf64(cpu, cpu->gpr[1] + (u32)(s32)104);   /* lfd f0,104(r1) */
    ppc_fp_available_inline(cpu, 0x80071F58);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fsubs(cpu, 0u, 0u, 1u);   /* fsubs f0, f0, f1 */
    ppc_fp_available_inline(cpu, 0x80071F5C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fadds(cpu, 1u, 2u, 0u);   /* fadds f1, f2, f0 */
    cpu->lr = 0x80071F64u;
    return 0x80695D84u;
}

u32 tls_native_fn_80071F64(CPUState* cpu) {
    cpu->gpr[4] = cpu->gpr[26];   /* or r4, r26, r26 */
    cpu->gpr[5] = cpu->gpr[27];   /* or r5, r27, r27 */
    cpu->gpr[6] = cpu->gpr[28];   /* or r6, r28, r28 */
    cpu->lr = 0x80071F74u;
    return 0x806185C0u;
}

u32 tls_native_fn_80071F74(CPUState* cpu) {
    ppc_fp_available_inline(cpu, 0x80071F74);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[2] + (u32)(s32)-31532);   /* lfs f0,-31532(r2) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
    cpu->gpr[6] = cpu->gpr[1] + 32u;   /* addi r6,r1,32 */
    ppc_fp_available_inline(cpu, 0x80071F7C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)32, (f32)cpu->fpr[0]);   /* stfs f0,32(r1) */
    cpu->gpr[3] = 0u;   /* li r3,0 */
    cpu->gpr[4] = 0u;   /* li r4,0 */
    cpu->gpr[5] = 0u;   /* li r5,0 */
    ppc_fp_available_inline(cpu, 0x80071F8C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)36, (f32)cpu->fpr[0]);   /* stfs f0,36(r1) */
    ppc_fp_available_inline(cpu, 0x80071F90);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)40, (f32)cpu->fpr[0]);   /* stfs f0,40(r1) */
    ppc_fp_available_inline(cpu, 0x80071F94);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)44, (f32)cpu->fpr[0]);   /* stfs f0,44(r1) */
    cpu->lr = 0x80071F9Cu;
    return 0x8009BF3Cu;
}

u32 tls_native_fn_80071F9C(CPUState* cpu) {
    mem_write32(cpu, cpu->gpr[29] + (u32)(s32)128, cpu->gpr[30]);   /* stw r30,128(r29) */
    cpu->gpr[3] = 0u;   /* li r3,0 */
    cpu->gpr[4] = 1u;   /* li r4,1 */
    cpu->gpr[5] = 4u;   /* li r5,4 */
    mem_write32(cpu, cpu->gpr[29] + (u32)(s32)132, cpu->gpr[30]);   /* stw r30,132(r29) */
    cpu->gpr[6] = 60u;   /* li r6,60 */
    cpu->gpr[7] = 0u;   /* li r7,0 */
    cpu->gpr[8] = 125u;   /* li r8,125 */
    mem_write32(cpu, cpu->gpr[29] + (u32)(s32)136, cpu->gpr[30]);   /* stw r30,136(r29) */
    mem_write32(cpu, cpu->gpr[29] + (u32)(s32)140, cpu->gpr[30]);   /* stw r30,140(r29) */
    mem_write32(cpu, cpu->gpr[29] + (u32)(s32)144, cpu->gpr[30]);   /* stw r30,144(r29) */
    mem_write32(cpu, cpu->gpr[29] + (u32)(s32)148, cpu->gpr[30]);   /* stw r30,148(r29) */
    mem_write32(cpu, cpu->gpr[29] + (u32)(s32)152, cpu->gpr[30]);   /* stw r30,152(r29) */
    mem_write32(cpu, cpu->gpr[29] + (u32)(s32)156, cpu->gpr[30]);   /* stw r30,156(r29) */
    mem_write32(cpu, cpu->gpr[29] + (u32)(s32)160, cpu->gpr[30]);   /* stw r30,160(r29) */
    mem_write32(cpu, cpu->gpr[29] + (u32)(s32)164, cpu->gpr[30]);   /* stw r30,164(r29) */
    mem_write32(cpu, cpu->gpr[29] + (u32)(s32)168, cpu->gpr[30]);   /* stw r30,168(r29) */
    mem_write32(cpu, cpu->gpr[29] + (u32)(s32)172, cpu->gpr[30]);   /* stw r30,172(r29) */
    mem_write32(cpu, cpu->gpr[29] + (u32)(s32)176, cpu->gpr[30]);   /* stw r30,176(r29) */
    mem_write32(cpu, cpu->gpr[29] + (u32)(s32)180, cpu->gpr[30]);   /* stw r30,180(r29) */
    mem_write32(cpu, cpu->gpr[29] + (u32)(s32)184, cpu->gpr[30]);   /* stw r30,184(r29) */
    mem_write32(cpu, cpu->gpr[29] + (u32)(s32)188, cpu->gpr[30]);   /* stw r30,188(r29) */
    cpu->lr = 0x80071FF8u;
    return 0x80613960u;
}

u32 tls_native_fn_80071FF8(CPUState* cpu) {
    cpu->gpr[3] = 1u;   /* li r3,1 */
    cpu->gpr[4] = 1u;   /* li r4,1 */
    cpu->gpr[5] = 5u;   /* li r5,5 */
    cpu->gpr[6] = 60u;   /* li r6,60 */
    cpu->gpr[7] = 0u;   /* li r7,0 */
    cpu->gpr[8] = 125u;   /* li r8,125 */
    cpu->lr = 0x80072014u;
    return 0x80613960u;
}

u32 tls_native_fn_80072014(CPUState* cpu) {
    cpu->gpr[3] = 2u;   /* li r3,2 */
    cpu->gpr[4] = 1u;   /* li r4,1 */
    cpu->gpr[5] = 6u;   /* li r5,6 */
    cpu->gpr[6] = 60u;   /* li r6,60 */
    cpu->gpr[7] = 0u;   /* li r7,0 */
    cpu->gpr[8] = 125u;   /* li r8,125 */
    cpu->lr = 0x80072030u;
    return 0x80613960u;
}

u32 tls_native_fn_80072030(CPUState* cpu) {
    cpu->gpr[3] = 3u;   /* li r3,3 */
    cpu->gpr[4] = 1u;   /* li r4,1 */
    cpu->gpr[5] = 7u;   /* li r5,7 */
    cpu->gpr[6] = 60u;   /* li r6,60 */
    cpu->gpr[7] = 0u;   /* li r7,0 */
    cpu->gpr[8] = 125u;   /* li r8,125 */
    cpu->lr = 0x8007204Cu;
    return 0x80613960u;
}

u32 tls_native_fn_8007204C(CPUState* cpu) {
    cpu->gpr[3] = 4u;   /* li r3,4 */
    cpu->gpr[4] = 1u;   /* li r4,1 */
    cpu->gpr[5] = 8u;   /* li r5,8 */
    cpu->gpr[6] = 60u;   /* li r6,60 */
    cpu->gpr[7] = 0u;   /* li r7,0 */
    cpu->gpr[8] = 125u;   /* li r8,125 */
    cpu->lr = 0x80072068u;
    return 0x80613960u;
}

u32 tls_native_fn_80072068(CPUState* cpu) {
    cpu->gpr[3] = 5u;   /* li r3,5 */
    cpu->gpr[4] = 1u;   /* li r4,1 */
    cpu->gpr[5] = 9u;   /* li r5,9 */
    cpu->gpr[6] = 60u;   /* li r6,60 */
    cpu->gpr[7] = 0u;   /* li r7,0 */
    cpu->gpr[8] = 125u;   /* li r8,125 */
    cpu->lr = 0x80072084u;
    return 0x80613960u;
}

u32 tls_native_fn_80072084(CPUState* cpu) {
    cpu->gpr[3] = 6u;   /* li r3,6 */
    cpu->gpr[4] = 1u;   /* li r4,1 */
    cpu->gpr[5] = 10u;   /* li r5,10 */
    cpu->gpr[6] = 60u;   /* li r6,60 */
    cpu->gpr[7] = 0u;   /* li r7,0 */
    cpu->gpr[8] = 125u;   /* li r8,125 */
    cpu->lr = 0x800720A0u;
    return 0x80613960u;
}

u32 tls_native_fn_800720A0(CPUState* cpu) {
    cpu->gpr[3] = 7u;   /* li r3,7 */
    cpu->gpr[4] = 1u;   /* li r4,1 */
    cpu->gpr[5] = 11u;   /* li r5,11 */
    cpu->gpr[6] = 60u;   /* li r6,60 */
    cpu->gpr[7] = 0u;   /* li r7,0 */
    cpu->gpr[8] = 125u;   /* li r8,125 */
    cpu->lr = 0x800720BCu;
    return 0x80613960u;
}

u32 tls_native_fn_800720BC(CPUState* cpu) {
    cpu->gpr[3] = 1u;   /* li r3,1 */
    cpu->lr = 0x800720C4u;
    return 0x80613BB0u;
}

u32 tls_native_fn_800720C4(CPUState* cpu) {
    cpu->lr = 0x800720C8u;
    return 0x806134E0u;
}

u32 tls_native_fn_800720C8(CPUState* cpu) {
    cpu->lr = 0x800720CCu;
    return 0x80613950u;
}

u32 tls_native_fn_800720CC(CPUState* cpu) {
    cpu->gpr[3] = 6u;   /* li r3,6 */
    cpu->gpr[4] = 0u;   /* li r4,0 */
    cpu->lr = 0x800720D8u;
    return 0x806149C0u;
}

u32 tls_native_fn_800720D8(CPUState* cpu) {
    cpu->gpr[3] = 6u;   /* li r3,6 */
    cpu->gpr[4] = 0u;   /* li r4,0 */
    cpu->lr = 0x800720E4u;
    return 0x80614A00u;
}

u32 tls_native_fn_800720E4(CPUState* cpu) {
    cpu->gpr[3] = 0u;   /* li r3,0 */
    cpu->gpr[4] = 0u;   /* li r4,0 */
    cpu->gpr[5] = 0u;   /* li r5,0 */
    cpu->lr = 0x800720F4u;
    return 0x80614A40u;
}

u32 tls_native_fn_800720F4(CPUState* cpu) {
    cpu->gpr[3] = 1u;   /* li r3,1 */
    cpu->gpr[4] = 0u;   /* li r4,0 */
    cpu->gpr[5] = 0u;   /* li r5,0 */
    cpu->lr = 0x80072104u;
    return 0x80614A40u;
}

u32 tls_native_fn_80072104(CPUState* cpu) {
    cpu->gpr[3] = 2u;   /* li r3,2 */
    cpu->gpr[4] = 0u;   /* li r4,0 */
    cpu->gpr[5] = 0u;   /* li r5,0 */
    cpu->lr = 0x80072114u;
    return 0x80614A40u;
}

u32 tls_native_fn_80072114(CPUState* cpu) {
    cpu->gpr[3] = 3u;   /* li r3,3 */
    cpu->gpr[4] = 0u;   /* li r4,0 */
    cpu->gpr[5] = 0u;   /* li r5,0 */
    cpu->lr = 0x80072124u;
    return 0x80614A40u;
}

u32 tls_native_fn_80072124(CPUState* cpu) {
    cpu->gpr[3] = 4u;   /* li r3,4 */
    cpu->gpr[4] = 0u;   /* li r4,0 */
    cpu->gpr[5] = 0u;   /* li r5,0 */
    cpu->lr = 0x80072134u;
    return 0x80614A40u;
}

u32 tls_native_fn_80072134(CPUState* cpu) {
    cpu->gpr[3] = 5u;   /* li r3,5 */
    cpu->gpr[4] = 0u;   /* li r4,0 */
    cpu->gpr[5] = 0u;   /* li r5,0 */
    cpu->lr = 0x80072144u;
    return 0x80614A40u;
}

u32 tls_native_fn_80072144(CPUState* cpu) {
    cpu->gpr[3] = 6u;   /* li r3,6 */
    cpu->gpr[4] = 0u;   /* li r4,0 */
    cpu->gpr[5] = 0u;   /* li r5,0 */
    cpu->lr = 0x80072154u;
    return 0x80614A40u;
}

u32 tls_native_fn_80072154(CPUState* cpu) {
    cpu->gpr[3] = 7u;   /* li r3,7 */
    cpu->gpr[4] = 0u;   /* li r4,0 */
    cpu->gpr[5] = 0u;   /* li r5,0 */
    cpu->lr = 0x80072164u;
    return 0x80614A40u;
}

u32 tls_native_fn_80072164(CPUState* cpu) {
    cpu->gpr[3] = 0u;   /* li r3,0 */
    cpu->gpr[4] = 0u;   /* li r4,0 */
    cpu->gpr[5] = 0u;   /* li r5,0 */
    cpu->gpr[6] = 0u;   /* li r6,0 */
    cpu->lr = 0x80072178u;
    return 0x80616840u;
}

u32 tls_native_fn_80072178(CPUState* cpu) {
    cpu->gpr[3] = 0u;   /* li r3,0 */
    cpu->gpr[4] = 0u;   /* li r4,0 */
    cpu->gpr[5] = 0u;   /* li r5,0 */
    cpu->lr = 0x80072188u;
    return 0x806168C0u;
}

u32 tls_native_fn_80072188(CPUState* cpu) {
    cpu->gpr[3] = 1u;   /* li r3,1 */
    cpu->gpr[4] = 0u;   /* li r4,0 */
    cpu->gpr[5] = 0u;   /* li r5,0 */
    cpu->gpr[6] = 0u;   /* li r6,0 */
    cpu->lr = 0x8007219Cu;
    return 0x80616840u;
}

u32 tls_native_fn_8007219C(CPUState* cpu) {
    cpu->gpr[3] = 1u;   /* li r3,1 */
    cpu->gpr[4] = 0u;   /* li r4,0 */
    cpu->gpr[5] = 0u;   /* li r5,0 */
    cpu->lr = 0x800721ACu;
    return 0x806168C0u;
}

u32 tls_native_fn_800721AC(CPUState* cpu) {
    cpu->gpr[3] = 2u;   /* li r3,2 */
    cpu->gpr[4] = 0u;   /* li r4,0 */
    cpu->gpr[5] = 0u;   /* li r5,0 */
    cpu->gpr[6] = 0u;   /* li r6,0 */
    cpu->lr = 0x800721C0u;
    return 0x80616840u;
}

u32 tls_native_fn_800721C0(CPUState* cpu) {
    cpu->gpr[3] = 2u;   /* li r3,2 */
    cpu->gpr[4] = 0u;   /* li r4,0 */
    cpu->gpr[5] = 0u;   /* li r5,0 */
    cpu->lr = 0x800721D0u;
    return 0x806168C0u;
}

u32 tls_native_fn_800721D0(CPUState* cpu) {
    cpu->gpr[3] = 3u;   /* li r3,3 */
    cpu->gpr[4] = 0u;   /* li r4,0 */
    cpu->gpr[5] = 0u;   /* li r5,0 */
    cpu->gpr[6] = 0u;   /* li r6,0 */
    cpu->lr = 0x800721E4u;
    return 0x80616840u;
}

u32 tls_native_fn_800721E4(CPUState* cpu) {
    cpu->gpr[3] = 3u;   /* li r3,3 */
    cpu->gpr[4] = 0u;   /* li r4,0 */
    cpu->gpr[5] = 0u;   /* li r5,0 */
    cpu->lr = 0x800721F4u;
    return 0x806168C0u;
}

u32 tls_native_fn_800721F4(CPUState* cpu) {
    cpu->gpr[3] = 4u;   /* li r3,4 */
    cpu->gpr[4] = 0u;   /* li r4,0 */
    cpu->gpr[5] = 0u;   /* li r5,0 */
    cpu->gpr[6] = 0u;   /* li r6,0 */
    cpu->lr = 0x80072208u;
    return 0x80616840u;
}

u32 tls_native_fn_80072208(CPUState* cpu) {
    cpu->gpr[3] = 4u;   /* li r3,4 */
    cpu->gpr[4] = 0u;   /* li r4,0 */
    cpu->gpr[5] = 0u;   /* li r5,0 */
    cpu->lr = 0x80072218u;
    return 0x806168C0u;
}

u32 tls_native_fn_80072218(CPUState* cpu) {
    cpu->gpr[3] = 5u;   /* li r3,5 */
    cpu->gpr[4] = 0u;   /* li r4,0 */
    cpu->gpr[5] = 0u;   /* li r5,0 */
    cpu->gpr[6] = 0u;   /* li r6,0 */
    cpu->lr = 0x8007222Cu;
    return 0x80616840u;
}

u32 tls_native_fn_8007222C(CPUState* cpu) {
    cpu->gpr[3] = 5u;   /* li r3,5 */
    cpu->gpr[4] = 0u;   /* li r4,0 */
    cpu->gpr[5] = 0u;   /* li r5,0 */
    cpu->lr = 0x8007223Cu;
    return 0x806168C0u;
}

u32 tls_native_fn_8007223C(CPUState* cpu) {
    cpu->gpr[3] = 6u;   /* li r3,6 */
    cpu->gpr[4] = 0u;   /* li r4,0 */
    cpu->gpr[5] = 0u;   /* li r5,0 */
    cpu->gpr[6] = 0u;   /* li r6,0 */
    cpu->lr = 0x80072250u;
    return 0x80616840u;
}

u32 tls_native_fn_80072250(CPUState* cpu) {
    cpu->gpr[3] = 6u;   /* li r3,6 */
    cpu->gpr[4] = 0u;   /* li r4,0 */
    cpu->gpr[5] = 0u;   /* li r5,0 */
    cpu->lr = 0x80072260u;
    return 0x806168C0u;
}

u32 tls_native_fn_80072260(CPUState* cpu) {
    cpu->gpr[3] = 7u;   /* li r3,7 */
    cpu->gpr[4] = 0u;   /* li r4,0 */
    cpu->gpr[5] = 0u;   /* li r5,0 */
    cpu->gpr[6] = 0u;   /* li r6,0 */
    cpu->lr = 0x80072274u;
    return 0x80616840u;
}

u32 tls_native_fn_80072274(CPUState* cpu) {
    cpu->gpr[3] = 7u;   /* li r3,7 */
    cpu->gpr[4] = 0u;   /* li r4,0 */
    cpu->gpr[5] = 0u;   /* li r5,0 */
    cpu->lr = 0x80072284u;
    return 0x806168C0u;
}

u32 tls_native_fn_80072284(CPUState* cpu) {
    ppc_fp_available_inline(cpu, 0x80072284);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[1] = (f64)tls_ldf32(cpu, cpu->gpr[2] + (u32)(s32)-31536);   /* lfs f1,-31536(r2) */
    cpu->ps1[1] = cpu->fpr[1];   /* lfs writes the paired-single half too */
    cpu->gpr[3] = cpu->gpr[1] + 48u;   /* addi r3,r1,48 */
    ppc_fp_available_inline(cpu, 0x8007228C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[2] + (u32)(s32)-31532);   /* lfs f0,-31532(r2) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
    cpu->gpr[4] = 0u;   /* li r4,0 */
    ppc_fp_available_inline(cpu, 0x80072294);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)92, (f32)cpu->fpr[1]);   /* stfs f1,92(r1) */
    ppc_fp_available_inline(cpu, 0x80072298);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)84, (f32)cpu->fpr[1]);   /* stfs f1,84(r1) */
    ppc_fp_available_inline(cpu, 0x8007229C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)80, (f32)cpu->fpr[1]);   /* stfs f1,80(r1) */
    ppc_fp_available_inline(cpu, 0x800722A0);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)76, (f32)cpu->fpr[1]);   /* stfs f1,76(r1) */
    ppc_fp_available_inline(cpu, 0x800722A4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)72, (f32)cpu->fpr[1]);   /* stfs f1,72(r1) */
    ppc_fp_available_inline(cpu, 0x800722A8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)64, (f32)cpu->fpr[1]);   /* stfs f1,64(r1) */
    ppc_fp_available_inline(cpu, 0x800722AC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)60, (f32)cpu->fpr[1]);   /* stfs f1,60(r1) */
    ppc_fp_available_inline(cpu, 0x800722B0);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)56, (f32)cpu->fpr[1]);   /* stfs f1,56(r1) */
    ppc_fp_available_inline(cpu, 0x800722B4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)52, (f32)cpu->fpr[1]);   /* stfs f1,52(r1) */
    ppc_fp_available_inline(cpu, 0x800722B8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)88, (f32)cpu->fpr[0]);   /* stfs f0,88(r1) */
    ppc_fp_available_inline(cpu, 0x800722BC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)68, (f32)cpu->fpr[0]);   /* stfs f0,68(r1) */
    ppc_fp_available_inline(cpu, 0x800722C0);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)48, (f32)cpu->fpr[0]);   /* stfs f0,48(r1) */
    cpu->lr = 0x800722C8u;
    return 0x80618350u;
}

u32 tls_native_fn_800722C8(CPUState* cpu) {
    cpu->gpr[3] = cpu->gpr[1] + 48u;   /* addi r3,r1,48 */
    cpu->gpr[4] = 0u;   /* li r4,0 */
    cpu->lr = 0x800722D4u;
    return 0x806183A0u;
}

u32 tls_native_fn_800722D4(CPUState* cpu) {
    cpu->gpr[3] = 0u;   /* li r3,0 */
    cpu->lr = 0x800722DCu;
    return 0x80618400u;
}

u32 tls_native_fn_800722DC(CPUState* cpu) {
    cpu->gpr[3] = cpu->gpr[1] + 48u;   /* addi r3,r1,48 */
    cpu->gpr[4] = 60u;   /* li r4,60 */
    cpu->gpr[5] = 0u;   /* li r5,0 */
    cpu->lr = 0x800722ECu;
    return 0x80618420u;
}

u32 tls_native_fn_800722EC(CPUState* cpu) {
    cpu->gpr[3] = cpu->gpr[1] + 48u;   /* addi r3,r1,48 */
    cpu->gpr[4] = 125u;   /* li r4,125 */
    cpu->gpr[5] = 0u;   /* li r5,0 */
    cpu->lr = 0x800722FCu;
    return 0x80618420u;
}

u32 tls_native_fn_800722FC(CPUState* cpu) {
    cpu->gpr[0] = cpu->gpr[30] ^ 0x80000000u;   /* xoris r0, r30, 0x8000 */
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)100, cpu->gpr[0]);   /* stw r0,100(r1) */
    cpu->gpr[5] = mem_read32(cpu, cpu->gpr[29] + (u32)(s32)60);   /* lwz r5,60(r29) */
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)108, cpu->gpr[0]);   /* stw r0,108(r1) */
    cpu->gpr[4] = mem_read32(cpu, cpu->gpr[29] + (u32)(s32)64);   /* lwz r4,64(r29) */
    cpu->gpr[3] = cpu->gpr[5] ^ 0x80000000u;   /* xoris r3, r5, 0x8000 */
    ppc_fp_available_inline(cpu, 0x80072314);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[1] = tls_ldf64(cpu, cpu->gpr[1] + (u32)(s32)96);   /* lfd f1,96(r1) */
    ppc_fp_available_inline(cpu, 0x80072318);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[6] = tls_ldf64(cpu, cpu->gpr[31] + (u32)(s32)5832);   /* lfd f6,5832(r31) */
    cpu->gpr[0] = cpu->gpr[4] ^ 0x80000000u;   /* xoris r0, r4, 0x8000 */
    ppc_fp_available_inline(cpu, 0x80072320);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[0] = tls_ldf64(cpu, cpu->gpr[1] + (u32)(s32)104);   /* lfd f0,104(r1) */
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)100, cpu->gpr[3]);   /* stw r3,100(r1) */
    ppc_fp_available_inline(cpu, 0x80072328);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fsubs(cpu, 5u, 1u, 6u);   /* fsubs f5, f1, f6 */
    ppc_fp_available_inline(cpu, 0x8007232C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fsubs(cpu, 2u, 0u, 6u);   /* fsubs f2, f0, f6 */
    ppc_fp_available_inline(cpu, 0x80072330);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[4] = (f64)tls_ldf32(cpu, cpu->gpr[29] + (u32)(s32)92);   /* lfs f4,92(r29) */
    cpu->ps1[4] = cpu->fpr[4];   /* lfs writes the paired-single half too */
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)108, cpu->gpr[0]);   /* stw r0,108(r1) */
    ppc_fp_available_inline(cpu, 0x80072338);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[1] = tls_ldf64(cpu, cpu->gpr[1] + (u32)(s32)96);   /* lfd f1,96(r1) */
    ppc_fp_available_inline(cpu, 0x8007233C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[0] = tls_ldf64(cpu, cpu->gpr[1] + (u32)(s32)104);   /* lfd f0,104(r1) */
    ppc_fp_available_inline(cpu, 0x80072340);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fadds(cpu, 2u, 4u, 2u);   /* fadds f2, f4, f2 */
    ppc_fp_available_inline(cpu, 0x80072344);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fsubs(cpu, 3u, 1u, 6u);   /* fsubs f3, f1, f6 */
    ppc_fp_available_inline(cpu, 0x80072348);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[7] = (f64)tls_ldf32(cpu, cpu->gpr[29] + (u32)(s32)88);   /* lfs f7,88(r29) */
    cpu->ps1[7] = cpu->fpr[7];   /* lfs writes the paired-single half too */
    ppc_fp_available_inline(cpu, 0x8007234C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fsubs(cpu, 0u, 0u, 6u);   /* fsubs f0, f0, f6 */
    mem_write32(cpu, cpu->gpr[29] + (u32)(s32)96, cpu->gpr[30]);   /* stw r30,96(r29) */
    ppc_fp_available_inline(cpu, 0x80072354);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fadds(cpu, 1u, 7u, 5u);   /* fadds f1, f7, f5 */
    ppc_fp_available_inline(cpu, 0x80072358);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fadds(cpu, 3u, 3u, 7u);   /* fadds f3, f3, f7 */
    ppc_fp_available_inline(cpu, 0x8007235C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fadds(cpu, 4u, 0u, 4u);   /* fadds f4, f0, f4 */
    ppc_fp_available_inline(cpu, 0x80072360);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[5] = (f64)tls_ldf32(cpu, cpu->gpr[2] + (u32)(s32)-31536);   /* lfs f5,-31536(r2) */
    cpu->ps1[5] = cpu->fpr[5];   /* lfs writes the paired-single half too */
    mem_write32(cpu, cpu->gpr[29] + (u32)(s32)100, cpu->gpr[30]);   /* stw r30,100(r29) */
    ppc_fp_available_inline(cpu, 0x80072368);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[6] = (f64)tls_ldf32(cpu, cpu->gpr[2] + (u32)(s32)-31532);   /* lfs f6,-31532(r2) */
    cpu->ps1[6] = cpu->fpr[6];   /* lfs writes the paired-single half too */
    mem_write32(cpu, cpu->gpr[29] + (u32)(s32)104, cpu->gpr[5]);   /* stw r5,104(r29) */
    mem_write32(cpu, cpu->gpr[29] + (u32)(s32)108, cpu->gpr[4]);   /* stw r4,108(r29) */
    cpu->lr = 0x80072378u;
    return 0x80618570u;
}

u32 tls_native_fn_80072378(CPUState* cpu) {
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[29] + (u32)(s32)108);   /* lwz r0,108(r29) */
    ppc_fp_available_inline(cpu, 0x8007237C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[2] = tls_ldf64(cpu, cpu->gpr[31] + (u32)(s32)5832);   /* lfd f2,5832(r31) */
    cpu->gpr[0] = cpu->gpr[0] ^ 0x80000000u;   /* xoris r0, r0, 0x8000 */
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)100, cpu->gpr[0]);   /* stw r0,100(r1) */
    ppc_fp_available_inline(cpu, 0x80072388);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[29] + (u32)(s32)92);   /* lfs f0,92(r29) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
    ppc_fp_available_inline(cpu, 0x8007238C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[1] = tls_ldf64(cpu, cpu->gpr[1] + (u32)(s32)96);   /* lfd f1,96(r1) */
    ppc_fp_available_inline(cpu, 0x80072390);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fsubs(cpu, 1u, 1u, 2u);   /* fsubs f1, f1, f2 */
    ppc_fp_available_inline(cpu, 0x80072394);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fadds(cpu, 1u, 1u, 0u);   /* fadds f1, f1, f0 */
    cpu->lr = 0x8007239Cu;
    return 0x80695D84u;
}

u32 tls_native_fn_8007239C(CPUState* cpu) {
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[29] + (u32)(s32)104);   /* lwz r0,104(r29) */
    cpu->gpr[26] = cpu->gpr[3];   /* or r26, r3, r3 */
    ppc_fp_available_inline(cpu, 0x800723A4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[2] = tls_ldf64(cpu, cpu->gpr[31] + (u32)(s32)5832);   /* lfd f2,5832(r31) */
    cpu->gpr[0] = cpu->gpr[0] ^ 0x80000000u;   /* xoris r0, r0, 0x8000 */
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)108, cpu->gpr[0]);   /* stw r0,108(r1) */
    ppc_fp_available_inline(cpu, 0x800723B0);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[29] + (u32)(s32)88);   /* lfs f0,88(r29) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
    ppc_fp_available_inline(cpu, 0x800723B4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[1] = tls_ldf64(cpu, cpu->gpr[1] + (u32)(s32)104);   /* lfd f1,104(r1) */
    ppc_fp_available_inline(cpu, 0x800723B8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fsubs(cpu, 1u, 1u, 2u);   /* fsubs f1, f1, f2 */
    ppc_fp_available_inline(cpu, 0x800723BC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fadds(cpu, 1u, 1u, 0u);   /* fadds f1, f1, f0 */
    cpu->lr = 0x800723C4u;
    return 0x80695D84u;
}

u32 tls_native_fn_800723C4(CPUState* cpu) {
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[29] + (u32)(s32)100);   /* lwz r0,100(r29) */
    cpu->gpr[27] = cpu->gpr[3];   /* or r27, r3, r3 */
    ppc_fp_available_inline(cpu, 0x800723CC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[1] = tls_ldf64(cpu, cpu->gpr[31] + (u32)(s32)5832);   /* lfd f1,5832(r31) */
    cpu->gpr[0] = cpu->gpr[0] ^ 0x80000000u;   /* xoris r0, r0, 0x8000 */
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)100, cpu->gpr[0]);   /* stw r0,100(r1) */
    ppc_fp_available_inline(cpu, 0x800723D8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[2] = (f64)tls_ldf32(cpu, cpu->gpr[29] + (u32)(s32)92);   /* lfs f2,92(r29) */
    cpu->ps1[2] = cpu->fpr[2];   /* lfs writes the paired-single half too */
    ppc_fp_available_inline(cpu, 0x800723DC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[0] = tls_ldf64(cpu, cpu->gpr[1] + (u32)(s32)96);   /* lfd f0,96(r1) */
    ppc_fp_available_inline(cpu, 0x800723E0);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fsubs(cpu, 0u, 0u, 1u);   /* fsubs f0, f0, f1 */
    ppc_fp_available_inline(cpu, 0x800723E4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fadds(cpu, 1u, 2u, 0u);   /* fadds f1, f2, f0 */
    cpu->lr = 0x800723ECu;
    return 0x80695D84u;
}

u32 tls_native_fn_800723EC(CPUState* cpu) {
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[29] + (u32)(s32)96);   /* lwz r0,96(r29) */
    cpu->gpr[28] = cpu->gpr[3];   /* or r28, r3, r3 */
    ppc_fp_available_inline(cpu, 0x800723F4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[1] = tls_ldf64(cpu, cpu->gpr[31] + (u32)(s32)5832);   /* lfd f1,5832(r31) */
    cpu->gpr[0] = cpu->gpr[0] ^ 0x80000000u;   /* xoris r0, r0, 0x8000 */
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)108, cpu->gpr[0]);   /* stw r0,108(r1) */
    ppc_fp_available_inline(cpu, 0x80072400);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[2] = (f64)tls_ldf32(cpu, cpu->gpr[29] + (u32)(s32)88);   /* lfs f2,88(r29) */
    cpu->ps1[2] = cpu->fpr[2];   /* lfs writes the paired-single half too */
    ppc_fp_available_inline(cpu, 0x80072404);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[0] = tls_ldf64(cpu, cpu->gpr[1] + (u32)(s32)104);   /* lfd f0,104(r1) */
    ppc_fp_available_inline(cpu, 0x80072408);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fsubs(cpu, 0u, 0u, 1u);   /* fsubs f0, f0, f1 */
    ppc_fp_available_inline(cpu, 0x8007240C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fadds(cpu, 1u, 2u, 0u);   /* fadds f1, f2, f0 */
    cpu->lr = 0x80072414u;
    return 0x80695D84u;
}

u32 tls_native_fn_80072414(CPUState* cpu) {
    cpu->gpr[4] = cpu->gpr[28];   /* or r4, r28, r28 */
    cpu->gpr[5] = cpu->gpr[27];   /* or r5, r27, r27 */
    cpu->gpr[6] = cpu->gpr[26];   /* or r6, r26, r26 */
    cpu->lr = 0x80072424u;
    return 0x806185C0u;
}

u32 tls_native_fn_80072424(CPUState* cpu) {
    cpu->gpr[3] = 0u;   /* li r3,0 */
    cpu->lr = 0x8007242Cu;
    return 0x80614AB0u;
}

u32 tls_native_fn_8007242C(CPUState* cpu) {
    cpu->gpr[3] = 2u;   /* li r3,2 */
    cpu->lr = 0x80072434u;
    return 0x80614A80u;
}

u32 tls_native_fn_80072434(CPUState* cpu) {
    cpu->gpr[3] = 0u;   /* li r3,0 */
    cpu->lr = 0x8007243Cu;
    return 0x80618670u;
}

u32 tls_native_fn_8007243C(CPUState* cpu) {
    cpu->gpr[3] = 0u;   /* li r3,0 */
    cpu->gpr[4] = 0u;   /* li r4,0 */
    cpu->lr = 0x80072448u;
    return 0x80618630u;
}

u32 tls_native_fn_80072448(CPUState* cpu) {
    cpu->gpr[3] = 0u;   /* li r3,0 */
    cpu->lr = 0x80072450u;
    return 0x80615D20u;
}

u32 tls_native_fn_80072450(CPUState* cpu) {
    cpu->gpr[3] = 4u;   /* li r3,4 */
    cpu->gpr[4] = 0u;   /* li r4,0 */
    cpu->gpr[5] = 0u;   /* li r5,0 */
    cpu->gpr[6] = 1u;   /* li r6,1 */
    cpu->gpr[7] = 0u;   /* li r7,0 */
    cpu->gpr[8] = 0u;   /* li r8,0 */
    cpu->gpr[9] = 2u;   /* li r9,2 */
    cpu->lr = 0x80072470u;
    return 0x80615D50u;
}

u32 tls_native_fn_80072470(CPUState* cpu) {
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)24, cpu->gpr[30]);   /* stw r30,24(r1) */
    cpu->gpr[4] = cpu->gpr[1] + 24u;   /* addi r4,r1,24 */
    cpu->gpr[3] = 4u;   /* li r3,4 */
    cpu->lr = 0x80072480u;
    return 0x80615B60u;
}

u32 tls_native_fn_80072480(CPUState* cpu) {
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[2] + (u32)(s32)-31528);   /* lwz r0,-31528(r2) */
    cpu->gpr[4] = cpu->gpr[1] + 20u;   /* addi r4,r1,20 */
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)20, cpu->gpr[0]);   /* stw r0,20(r1) */
    cpu->gpr[3] = 4u;   /* li r3,4 */
    cpu->lr = 0x80072494u;
    return 0x80615C40u;
}

u32 tls_native_fn_80072494(CPUState* cpu) {
    cpu->gpr[3] = 5u;   /* li r3,5 */
    cpu->gpr[4] = 0u;   /* li r4,0 */
    cpu->gpr[5] = 0u;   /* li r5,0 */
    cpu->gpr[6] = 1u;   /* li r6,1 */
    cpu->gpr[7] = 0u;   /* li r7,0 */
    cpu->gpr[8] = 0u;   /* li r8,0 */
    cpu->gpr[9] = 2u;   /* li r9,2 */
    cpu->lr = 0x800724B4u;
    return 0x80615D50u;
}

u32 tls_native_fn_800724B4(CPUState* cpu) {
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)16, cpu->gpr[30]);   /* stw r30,16(r1) */
    cpu->gpr[4] = cpu->gpr[1] + 16u;   /* addi r4,r1,16 */
    cpu->gpr[3] = 5u;   /* li r3,5 */
    cpu->lr = 0x800724C4u;
    return 0x80615B60u;
}

u32 tls_native_fn_800724C4(CPUState* cpu) {
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[2] + (u32)(s32)-31524);   /* lwz r0,-31524(r2) */
    cpu->gpr[4] = cpu->gpr[1] + 12u;   /* addi r4,r1,12 */
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)12, cpu->gpr[0]);   /* stw r0,12(r1) */
    cpu->gpr[3] = 5u;   /* li r3,5 */
    cpu->lr = 0x800724D8u;
    return 0x80615C40u;
}

u32 tls_native_fn_800724D8(CPUState* cpu) {
    cpu->lr = 0x800724DCu;
    return 0x806167B0u;
}

u32 tls_native_fn_800724DC(CPUState* cpu) {
    goto label_800724DC;   /* the region is a graph: enter at the row's pc */
label_800724DC:;
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[13] + (u32)(s32)-26392);   /* lwz r3,-26392(r13) */
label_800724E0:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[3] + (u32)(s32)936);   /* lwz r0,936(r3) */
label_800724E4:;
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(1u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 1 */
label_800724E8:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_80072514;   /* 12, 2, 0x80072514 */
label_800724EC:;
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(2u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 2 */
label_800724F0:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_80072564;   /* 12, 2, 0x80072564 */
label_800724F4:;
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[29] + (u32)(s32)2276);   /* lwz r3,2276(r29) */
label_800724F8:;
    { s32 val_a = (s32)(cpu->gpr[3]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r3, 0 */
label_800724FC:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_80072508;   /* 12, 2, 0x80072508 */
label_80072500:;
    cpu->lr = 0x80072504u;   /* continuation of the call at 80072500 */
    return 0x80616800u;
label_80072508:;
    cpu->gpr[0] = 0u;   /* li r0,0 */
label_8007250C:;
    mem_write32(cpu, cpu->gpr[29] + (u32)(s32)2272, cpu->gpr[0]);   /* stw r0,2272(r29) */
label_80072510:;
    goto label_800725B0;   /* b 0x800725B0 */
label_80072514:;
    cpu->gpr[0] = 0x807C0000u;   /* lis r0,-32644 */
label_80072518:;
    { u64 tls_res = (u64)cpu->gpr[0] + (u64)(u32)(s32)27656u;
      cpu->gpr[0] = (u32)tls_res;
      cpu->xer = (cpu->xer & ~0x20000000u) | (((u32)(tls_res >> 32) & 1u) << 29); }   /* addic. r0, r0, 27656 */
    { u32 cr_bits = 0; s32 cr_value = (s32)(cpu->gpr[0]);
      if (cr_value < 0)  cr_bits |= 0x8u;
      if (cr_value > 0)  cr_bits |= 0x4u;
      if (cr_value == 0) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }
label_8007251C:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_80072540;   /* 12, 2, 0x80072540 */
label_80072520:;
    cpu->gpr[3] = 0x80070000u;   /* lis r3,-32761 */
label_80072524:;
    cpu->gpr[3] = cpu->gpr[3] + 28628u;   /* addi r3,r3,28628 */
label_80072528:;
    cpu->lr = 0x8007252Cu;   /* continuation of the call at 80072528 */
    return 0x80616800u;
label_80072540:;
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[29] + (u32)(s32)2276);   /* lwz r3,2276(r29) */
label_80072544:;
    { s32 val_a = (s32)(cpu->gpr[3]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r3, 0 */
label_80072548:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_80072554;   /* 12, 2, 0x80072554 */
label_8007254C:;
    cpu->lr = 0x80072550u;   /* continuation of the call at 8007254C */
    return 0x80616800u;
label_80072554:;
    cpu->gpr[3] = 0x807C0000u;   /* lis r3,-32644 */
label_80072558:;
    cpu->gpr[3] = cpu->gpr[3] + 27656u;   /* addi r3,r3,27656 */
label_8007255C:;
    mem_write32(cpu, cpu->gpr[29] + (u32)(s32)2272, cpu->gpr[3]);   /* stw r3,2272(r29) */
label_80072560:;
    goto label_800725B0;   /* b 0x800725B0 */
label_80072564:;
    cpu->gpr[0] = 0x807C0000u;   /* lis r0,-32644 */
label_80072568:;
    { u64 tls_res = (u64)cpu->gpr[0] + (u64)(u32)(s32)28084u;
      cpu->gpr[0] = (u32)tls_res;
      cpu->xer = (cpu->xer & ~0x20000000u) | (((u32)(tls_res >> 32) & 1u) << 29); }   /* addic. r0, r0, 28084 */
    { u32 cr_bits = 0; s32 cr_value = (s32)(cpu->gpr[0]);
      if (cr_value < 0)  cr_bits |= 0x8u;
      if (cr_value > 0)  cr_bits |= 0x4u;
      if (cr_value == 0) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }
label_8007256C:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_80072590;   /* 12, 2, 0x80072590 */
label_80072570:;
    cpu->gpr[3] = 0x80070000u;   /* lis r3,-32761 */
label_80072574:;
    cpu->gpr[3] = cpu->gpr[3] + 28628u;   /* addi r3,r3,28628 */
label_80072578:;
    cpu->lr = 0x8007257Cu;   /* continuation of the call at 80072578 */
    return 0x80616800u;
label_80072590:;
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[29] + (u32)(s32)2276);   /* lwz r3,2276(r29) */
label_80072594:;
    { s32 val_a = (s32)(cpu->gpr[3]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r3, 0 */
label_80072598:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_800725A4;   /* 12, 2, 0x800725A4 */
label_8007259C:;
    cpu->lr = 0x800725A0u;   /* continuation of the call at 8007259C */
    return 0x80616800u;
label_800725A4:;
    cpu->gpr[3] = 0x807C0000u;   /* lis r3,-32644 */
label_800725A8:;
    cpu->gpr[3] = cpu->gpr[3] + 28084u;   /* addi r3,r3,28084 */
label_800725AC:;
    mem_write32(cpu, cpu->gpr[29] + (u32)(s32)2272, cpu->gpr[3]);   /* stw r3,2272(r29) */
label_800725B0:;
    cpu->gpr[3] = 0u;   /* li r3,0 */
label_800725B4:;
    cpu->gpr[4] = 0u;   /* li r4,0 */
label_800725B8:;
    cpu->gpr[5] = 0u;   /* li r5,0 */
label_800725BC:;
    cpu->gpr[6] = 4u;   /* li r6,4 */
label_800725C0:;
    cpu->lr = 0x800725C4u;   /* continuation of the call at 800725C0 */
    return 0x80617880u;
}

u32 tls_native_fn_80072504(CPUState* cpu) {
    goto label_80072504;   /* the region is a graph: enter at the row's pc */
label_80072504:;
    mem_write32(cpu, cpu->gpr[29] + (u32)(s32)2276, cpu->gpr[30]);   /* stw r30,2276(r29) */
label_80072508:;
    cpu->gpr[0] = 0u;   /* li r0,0 */
label_8007250C:;
    mem_write32(cpu, cpu->gpr[29] + (u32)(s32)2272, cpu->gpr[0]);   /* stw r0,2272(r29) */
label_80072510:;
    goto label_800725B0;   /* b 0x800725B0 */
label_800725B0:;
    cpu->gpr[3] = 0u;   /* li r3,0 */
label_800725B4:;
    cpu->gpr[4] = 0u;   /* li r4,0 */
label_800725B8:;
    cpu->gpr[5] = 0u;   /* li r5,0 */
label_800725BC:;
    cpu->gpr[6] = 4u;   /* li r6,4 */
label_800725C0:;
    cpu->lr = 0x800725C4u;   /* continuation of the call at 800725C0 */
    return 0x80617880u;
}

u32 tls_native_fn_8007252C(CPUState* cpu) {
    goto label_8007252C;   /* the region is a graph: enter at the row's pc */
label_8007252C:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[29] + (u32)(s32)2272);   /* lwz r0,2272(r29) */
label_80072530:;
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 0 */
label_80072534:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_80072554;   /* 4, 2, 0x80072554 */
label_80072538:;
    mem_write32(cpu, cpu->gpr[29] + (u32)(s32)2276, cpu->gpr[3]);   /* stw r3,2276(r29) */
label_8007253C:;
    goto label_80072554;   /* b 0x80072554 */
label_80072554:;
    cpu->gpr[3] = 0x807C0000u;   /* lis r3,-32644 */
label_80072558:;
    cpu->gpr[3] = cpu->gpr[3] + 27656u;   /* addi r3,r3,27656 */
label_8007255C:;
    mem_write32(cpu, cpu->gpr[29] + (u32)(s32)2272, cpu->gpr[3]);   /* stw r3,2272(r29) */
label_80072560:;
    goto label_800725B0;   /* b 0x800725B0 */
label_800725B0:;
    cpu->gpr[3] = 0u;   /* li r3,0 */
label_800725B4:;
    cpu->gpr[4] = 0u;   /* li r4,0 */
label_800725B8:;
    cpu->gpr[5] = 0u;   /* li r5,0 */
label_800725BC:;
    cpu->gpr[6] = 4u;   /* li r6,4 */
label_800725C0:;
    cpu->lr = 0x800725C4u;   /* continuation of the call at 800725C0 */
    return 0x80617880u;
}

u32 tls_native_fn_80072550(CPUState* cpu) {
    goto label_80072550;   /* the region is a graph: enter at the row's pc */
label_80072550:;
    mem_write32(cpu, cpu->gpr[29] + (u32)(s32)2276, cpu->gpr[30]);   /* stw r30,2276(r29) */
label_80072554:;
    cpu->gpr[3] = 0x807C0000u;   /* lis r3,-32644 */
label_80072558:;
    cpu->gpr[3] = cpu->gpr[3] + 27656u;   /* addi r3,r3,27656 */
label_8007255C:;
    mem_write32(cpu, cpu->gpr[29] + (u32)(s32)2272, cpu->gpr[3]);   /* stw r3,2272(r29) */
label_80072560:;
    goto label_800725B0;   /* b 0x800725B0 */
label_800725B0:;
    cpu->gpr[3] = 0u;   /* li r3,0 */
label_800725B4:;
    cpu->gpr[4] = 0u;   /* li r4,0 */
label_800725B8:;
    cpu->gpr[5] = 0u;   /* li r5,0 */
label_800725BC:;
    cpu->gpr[6] = 4u;   /* li r6,4 */
label_800725C0:;
    cpu->lr = 0x800725C4u;   /* continuation of the call at 800725C0 */
    return 0x80617880u;
}

u32 tls_native_fn_8007257C(CPUState* cpu) {
    goto label_8007257C;   /* the region is a graph: enter at the row's pc */
label_8007257C:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[29] + (u32)(s32)2272);   /* lwz r0,2272(r29) */
label_80072580:;
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 0 */
label_80072584:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_800725A4;   /* 4, 2, 0x800725A4 */
label_80072588:;
    mem_write32(cpu, cpu->gpr[29] + (u32)(s32)2276, cpu->gpr[3]);   /* stw r3,2276(r29) */
label_8007258C:;
    goto label_800725A4;   /* b 0x800725A4 */
label_800725A4:;
    cpu->gpr[3] = 0x807C0000u;   /* lis r3,-32644 */
label_800725A8:;
    cpu->gpr[3] = cpu->gpr[3] + 28084u;   /* addi r3,r3,28084 */
label_800725AC:;
    mem_write32(cpu, cpu->gpr[29] + (u32)(s32)2272, cpu->gpr[3]);   /* stw r3,2272(r29) */
label_800725B0:;
    cpu->gpr[3] = 0u;   /* li r3,0 */
label_800725B4:;
    cpu->gpr[4] = 0u;   /* li r4,0 */
label_800725B8:;
    cpu->gpr[5] = 0u;   /* li r5,0 */
label_800725BC:;
    cpu->gpr[6] = 4u;   /* li r6,4 */
label_800725C0:;
    cpu->lr = 0x800725C4u;   /* continuation of the call at 800725C0 */
    return 0x80617880u;
}

u32 tls_native_fn_800725A0(CPUState* cpu) {
    mem_write32(cpu, cpu->gpr[29] + (u32)(s32)2276, cpu->gpr[30]);   /* stw r30,2276(r29) */
    cpu->gpr[3] = 0x807C0000u;   /* lis r3,-32644 */
    cpu->gpr[3] = cpu->gpr[3] + 28084u;   /* addi r3,r3,28084 */
    mem_write32(cpu, cpu->gpr[29] + (u32)(s32)2272, cpu->gpr[3]);   /* stw r3,2272(r29) */
    cpu->gpr[3] = 0u;   /* li r3,0 */
    cpu->gpr[4] = 0u;   /* li r4,0 */
    cpu->gpr[5] = 0u;   /* li r5,0 */
    cpu->gpr[6] = 4u;   /* li r6,4 */
    cpu->lr = 0x800725C4u;
    return 0x80617880u;
}

u32 tls_native_fn_800725C4(CPUState* cpu) {
    cpu->gpr[3] = 1u;   /* li r3,1 */
    cpu->gpr[4] = 1u;   /* li r4,1 */
    cpu->gpr[5] = 1u;   /* li r5,1 */
    cpu->gpr[6] = 4u;   /* li r6,4 */
    cpu->lr = 0x800725D8u;
    return 0x80617880u;
}

u32 tls_native_fn_800725D8(CPUState* cpu) {
    cpu->gpr[3] = 2u;   /* li r3,2 */
    cpu->gpr[4] = 2u;   /* li r4,2 */
    cpu->gpr[5] = 2u;   /* li r5,2 */
    cpu->gpr[6] = 4u;   /* li r6,4 */
    cpu->lr = 0x800725ECu;
    return 0x80617880u;
}

u32 tls_native_fn_800725EC(CPUState* cpu) {
    cpu->gpr[3] = 3u;   /* li r3,3 */
    cpu->gpr[4] = 3u;   /* li r4,3 */
    cpu->gpr[5] = 3u;   /* li r5,3 */
    cpu->gpr[6] = 4u;   /* li r6,4 */
    cpu->lr = 0x80072600u;
    return 0x80617880u;
}

u32 tls_native_fn_80072600(CPUState* cpu) {
    cpu->gpr[3] = 4u;   /* li r3,4 */
    cpu->gpr[4] = 4u;   /* li r4,4 */
    cpu->gpr[5] = 4u;   /* li r5,4 */
    cpu->gpr[6] = 4u;   /* li r6,4 */
    cpu->lr = 0x80072614u;
    return 0x80617880u;
}

u32 tls_native_fn_80072614(CPUState* cpu) {
    cpu->gpr[3] = 5u;   /* li r3,5 */
    cpu->gpr[4] = 5u;   /* li r4,5 */
    cpu->gpr[5] = 5u;   /* li r5,5 */
    cpu->gpr[6] = 4u;   /* li r6,4 */
    cpu->lr = 0x80072628u;
    return 0x80617880u;
}

u32 tls_native_fn_80072628(CPUState* cpu) {
    cpu->gpr[3] = 6u;   /* li r3,6 */
    cpu->gpr[4] = 6u;   /* li r4,6 */
    cpu->gpr[5] = 6u;   /* li r5,6 */
    cpu->gpr[6] = 4u;   /* li r6,4 */
    cpu->lr = 0x8007263Cu;
    return 0x80617880u;
}

u32 tls_native_fn_8007263C(CPUState* cpu) {
    cpu->gpr[3] = 7u;   /* li r3,7 */
    cpu->gpr[4] = 7u;   /* li r4,7 */
    cpu->gpr[5] = 7u;   /* li r5,7 */
    cpu->gpr[6] = 4u;   /* li r6,4 */
    cpu->lr = 0x80072650u;
    return 0x80617880u;
}

u32 tls_native_fn_80072650(CPUState* cpu) {
    cpu->gpr[3] = 8u;   /* li r3,8 */
    cpu->gpr[4] = 255u;   /* li r4,255 */
    cpu->gpr[5] = 255u;   /* li r5,255 */
    cpu->gpr[6] = 255u;   /* li r6,255 */
    cpu->lr = 0x80072664u;
    return 0x80617880u;
}

u32 tls_native_fn_80072664(CPUState* cpu) {
    cpu->gpr[3] = 9u;   /* li r3,9 */
    cpu->gpr[4] = 255u;   /* li r4,255 */
    cpu->gpr[5] = 255u;   /* li r5,255 */
    cpu->gpr[6] = 255u;   /* li r6,255 */
    cpu->lr = 0x80072678u;
    return 0x80617880u;
}

u32 tls_native_fn_80072678(CPUState* cpu) {
    cpu->gpr[3] = 10u;   /* li r3,10 */
    cpu->gpr[4] = 255u;   /* li r4,255 */
    cpu->gpr[5] = 255u;   /* li r5,255 */
    cpu->gpr[6] = 255u;   /* li r6,255 */
    cpu->lr = 0x8007268Cu;
    return 0x80617880u;
}

u32 tls_native_fn_8007268C(CPUState* cpu) {
    cpu->gpr[3] = 11u;   /* li r3,11 */
    cpu->gpr[4] = 255u;   /* li r4,255 */
    cpu->gpr[5] = 255u;   /* li r5,255 */
    cpu->gpr[6] = 255u;   /* li r6,255 */
    cpu->lr = 0x800726A0u;
    return 0x80617880u;
}

u32 tls_native_fn_800726A0(CPUState* cpu) {
    cpu->gpr[3] = 12u;   /* li r3,12 */
    cpu->gpr[4] = 255u;   /* li r4,255 */
    cpu->gpr[5] = 255u;   /* li r5,255 */
    cpu->gpr[6] = 255u;   /* li r6,255 */
    cpu->lr = 0x800726B4u;
    return 0x80617880u;
}

u32 tls_native_fn_800726B4(CPUState* cpu) {
    cpu->gpr[3] = 13u;   /* li r3,13 */
    cpu->gpr[4] = 255u;   /* li r4,255 */
    cpu->gpr[5] = 255u;   /* li r5,255 */
    cpu->gpr[6] = 255u;   /* li r6,255 */
    cpu->lr = 0x800726C8u;
    return 0x80617880u;
}

u32 tls_native_fn_800726C8(CPUState* cpu) {
    cpu->gpr[3] = 14u;   /* li r3,14 */
    cpu->gpr[4] = 255u;   /* li r4,255 */
    cpu->gpr[5] = 255u;   /* li r5,255 */
    cpu->gpr[6] = 255u;   /* li r6,255 */
    cpu->lr = 0x800726DCu;
    return 0x80617880u;
}

u32 tls_native_fn_800726DC(CPUState* cpu) {
    cpu->gpr[3] = 15u;   /* li r3,15 */
    cpu->gpr[4] = 255u;   /* li r4,255 */
    cpu->gpr[5] = 255u;   /* li r5,255 */
    cpu->gpr[6] = 255u;   /* li r6,255 */
    cpu->lr = 0x800726F0u;
    return 0x80617880u;
}

u32 tls_native_fn_800726F0(CPUState* cpu) {
    cpu->gpr[3] = 1u;   /* li r3,1 */
    cpu->lr = 0x800726F8u;
    return 0x806179E0u;
}

u32 tls_native_fn_800726F8(CPUState* cpu) {
    cpu->gpr[3] = 0u;   /* li r3,0 */
    cpu->gpr[4] = 3u;   /* li r4,3 */
    cpu->lr = 0x80072704u;
    return 0x80617340u;
}

u32 tls_native_fn_80072704(CPUState* cpu) {
    cpu->gpr[3] = 7u;   /* li r3,7 */
    cpu->gpr[4] = 0u;   /* li r4,0 */
    cpu->gpr[5] = 0u;   /* li r5,0 */
    cpu->gpr[6] = 7u;   /* li r6,7 */
    cpu->gpr[7] = 0u;   /* li r7,0 */
    cpu->lr = 0x8007271Cu;
    return 0x806177B0u;
}

u32 tls_native_fn_8007271C(CPUState* cpu) {
    cpu->gpr[3] = 0u;   /* li r3,0 */
    cpu->gpr[4] = 17u;   /* li r4,17 */
    cpu->gpr[5] = 0u;   /* li r5,0 */
    cpu->lr = 0x8007272Cu;
    return 0x806177F0u;
}

u32 tls_native_fn_8007272C(CPUState* cpu) {
    cpu->gpr[26] = 0u;   /* li r26,0 */
    cpu->gpr[3] = cpu->gpr[26];   /* or r3, r26, r26 */
    cpu->gpr[4] = 6u;   /* li r4,6 */
    cpu->lr = 0x8007273Cu;
    return 0x80617650u;
}

u32 tls_native_fn_8007273C(CPUState* cpu) {
    cpu->gpr[3] = cpu->gpr[26];   /* or r3, r26, r26 */
    cpu->gpr[4] = 0u;   /* li r4,0 */
    cpu->lr = 0x80072748u;
    return 0x806176A0u;
}

u32 tls_native_fn_80072748(CPUState* cpu) {
    cpu->gpr[3] = cpu->gpr[26];   /* or r3, r26, r26 */
    cpu->gpr[4] = 0u;   /* li r4,0 */
    cpu->gpr[5] = 0u;   /* li r5,0 */
    cpu->lr = 0x80072758u;
    return 0x806176F0u;
}

u32 tls_native_fn_80072758(CPUState* cpu) {
    goto label_80072758;   /* the region is a graph: enter at the row's pc */
label_80072730:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[3] = cpu->gpr[26];   /* or r3, r26, r26 */
label_80072734:;
    cpu->gpr[4] = 6u;   /* li r4,6 */
label_80072738:;
    cpu->lr = 0x8007273Cu;   /* continuation of the call at 80072738 */
    return 0x80617650u;
label_80072758:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[26] = cpu->gpr[26] + 1u;   /* addi r26,r26,1 */
label_8007275C:;
    { s32 val_a = (s32)(cpu->gpr[26]); s32 val_b = (s32)(16u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r26, 16 */
label_80072760:;
    if ((cpu->cr & 0x80000000u) != 0u) {
        if (cpu->downcount <= tls_oracle_chain_threshold())
            return 0x80072730u;   /* loop yield: hand the head back */
        goto label_80072730;
    }   /* 12, 0, 0x80072730 */
label_80072764:;
    cpu->downcount -= 6u;   /* the chunk pays this on entry */
    cpu->gpr[3] = 0u;   /* li r3,0 */
label_80072768:;
    cpu->gpr[4] = 0u;   /* li r4,0 */
label_8007276C:;
    cpu->gpr[5] = 1u;   /* li r5,1 */
label_80072770:;
    cpu->gpr[6] = 2u;   /* li r6,2 */
label_80072774:;
    cpu->gpr[7] = 3u;   /* li r7,3 */
label_80072778:;
    cpu->lr = 0x8007277Cu;   /* continuation of the call at 80072778 */
    return 0x80617730u;
}

u32 tls_native_fn_8007277C(CPUState* cpu) {
    cpu->gpr[3] = 1u;   /* li r3,1 */
    cpu->gpr[4] = 0u;   /* li r4,0 */
    cpu->gpr[5] = 0u;   /* li r5,0 */
    cpu->gpr[6] = 0u;   /* li r6,0 */
    cpu->gpr[7] = 3u;   /* li r7,3 */
    cpu->lr = 0x80072794u;
    return 0x80617730u;
}

u32 tls_native_fn_80072794(CPUState* cpu) {
    cpu->gpr[3] = 2u;   /* li r3,2 */
    cpu->gpr[4] = 1u;   /* li r4,1 */
    cpu->gpr[5] = 1u;   /* li r5,1 */
    cpu->gpr[6] = 1u;   /* li r6,1 */
    cpu->gpr[7] = 3u;   /* li r7,3 */
    cpu->lr = 0x800727ACu;
    return 0x80617730u;
}

u32 tls_native_fn_800727AC(CPUState* cpu) {
    cpu->gpr[3] = 3u;   /* li r3,3 */
    cpu->gpr[4] = 2u;   /* li r4,2 */
    cpu->gpr[5] = 2u;   /* li r5,2 */
    cpu->gpr[6] = 2u;   /* li r6,2 */
    cpu->gpr[7] = 3u;   /* li r7,3 */
    cpu->lr = 0x800727C4u;
    return 0x80617730u;
}

u32 tls_native_fn_800727C4(CPUState* cpu) {
    cpu->gpr[26] = 0u;   /* li r26,0 */
    cpu->gpr[3] = cpu->gpr[26];   /* or r3, r26, r26 */
    cpu->lr = 0x800727D0u;
    return 0x80617220u;
}

u32 tls_native_fn_800727D0(CPUState* cpu) {
    goto label_800727D0;   /* the region is a graph: enter at the row's pc */
label_800727C8:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    cpu->gpr[3] = cpu->gpr[26];   /* or r3, r26, r26 */
label_800727CC:;
    cpu->lr = 0x800727D0u;   /* continuation of the call at 800727CC */
    return 0x80617220u;
label_800727D0:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[26] = cpu->gpr[26] + 1u;   /* addi r26,r26,1 */
label_800727D4:;
    { s32 val_a = (s32)(cpu->gpr[26]); s32 val_b = (s32)(16u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r26, 16 */
label_800727D8:;
    if ((cpu->cr & 0x80000000u) != 0u) {
        if (cpu->downcount <= tls_oracle_chain_threshold())
            return 0x800727C8u;   /* loop yield: hand the head back */
        goto label_800727C8;
    }   /* 12, 0, 0x800727C8 */
label_800727DC:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    cpu->gpr[3] = 0u;   /* li r3,0 */
label_800727E0:;
    cpu->lr = 0x800727E4u;   /* continuation of the call at 800727E0 */
    return 0x80617200u;
}

u32 tls_native_fn_800727E4(CPUState* cpu) {
    cpu->gpr[3] = 0u;   /* li r3,0 */
    cpu->gpr[4] = 0u;   /* li r4,0 */
    cpu->gpr[5] = 0u;   /* li r5,0 */
    cpu->lr = 0x800727F4u;
    return 0x80617030u;
}

u32 tls_native_fn_800727F4(CPUState* cpu) {
    cpu->gpr[3] = 1u;   /* li r3,1 */
    cpu->gpr[4] = 0u;   /* li r4,0 */
    cpu->gpr[5] = 0u;   /* li r5,0 */
    cpu->lr = 0x80072804u;
    return 0x80617030u;
}

u32 tls_native_fn_80072804(CPUState* cpu) {
    cpu->gpr[3] = 2u;   /* li r3,2 */
    cpu->gpr[4] = 0u;   /* li r4,0 */
    cpu->gpr[5] = 0u;   /* li r5,0 */
    cpu->lr = 0x80072814u;
    return 0x80617030u;
}

u32 tls_native_fn_80072814(CPUState* cpu) {
    cpu->gpr[3] = 3u;   /* li r3,3 */
    cpu->gpr[4] = 0u;   /* li r4,0 */
    cpu->gpr[5] = 0u;   /* li r5,0 */
    cpu->lr = 0x80072824u;
    return 0x80617030u;
}

u32 tls_native_fn_80072824(CPUState* cpu) {
    ppc_fp_available_inline(cpu, 0x80072824);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[2] = (f64)tls_ldf32(cpu, cpu->gpr[2] + (u32)(s32)-31532);   /* lfs f2,-31532(r2) */
    cpu->ps1[2] = cpu->fpr[2];   /* lfs writes the paired-single half too */
    cpu->gpr[0] = 0u;   /* li r0,0 */
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)8, cpu->gpr[0]);   /* stw r0,8(r1) */
    cpu->gpr[4] = cpu->gpr[1] + 8u;   /* addi r4,r1,8 */
    ppc_fp_available_inline(cpu, 0x80072834);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[4] = cpu->fpr[2];   /* fmr f4, f2 */
    ppc_fp_available_inline(cpu, 0x80072838);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[1] = (f64)tls_ldf32(cpu, cpu->gpr[2] + (u32)(s32)-31536);   /* lfs f1,-31536(r2) */
    cpu->ps1[1] = cpu->fpr[1];   /* lfs writes the paired-single half too */
    ppc_fp_available_inline(cpu, 0x8007283C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[3] = (f64)tls_ldf32(cpu, cpu->gpr[2] + (u32)(s32)-31520);   /* lfs f3,-31520(r2) */
    cpu->ps1[3] = cpu->fpr[3];   /* lfs writes the paired-single half too */
    cpu->gpr[3] = 0u;   /* li r3,0 */
    cpu->lr = 0x80072848u;
    return 0x80617A10u;
}

u32 tls_native_fn_80072848(CPUState* cpu) {
    cpu->gpr[3] = 0u;   /* li r3,0 */
    cpu->gpr[4] = 0u;   /* li r4,0 */
    cpu->gpr[5] = 0u;   /* li r5,0 */
    cpu->lr = 0x80072858u;
    return 0x80617C40u;
}

u32 tls_native_fn_80072858(CPUState* cpu) {
    cpu->gpr[3] = 0u;   /* li r3,0 */
    cpu->gpr[4] = 4u;   /* li r4,4 */
    cpu->gpr[5] = 5u;   /* li r5,5 */
    cpu->gpr[6] = 0u;   /* li r6,0 */
    cpu->lr = 0x8007286Cu;
    return 0x80617D50u;
}

u32 tls_native_fn_8007286C(CPUState* cpu) {
    cpu->gpr[3] = 1u;   /* li r3,1 */
    cpu->lr = 0x80072874u;
    return 0x80617DA0u;
}

u32 tls_native_fn_80072874(CPUState* cpu) {
    cpu->gpr[3] = 1u;   /* li r3,1 */
    cpu->lr = 0x8007287Cu;
    return 0x80617DD0u;
}

u32 tls_native_fn_8007287C(CPUState* cpu) {
    cpu->gpr[3] = 1u;   /* li r3,1 */
    cpu->gpr[4] = 3u;   /* li r4,3 */
    cpu->gpr[5] = 1u;   /* li r5,1 */
    cpu->lr = 0x8007288Cu;
    return 0x80617E00u;
}

u32 tls_native_fn_8007288C(CPUState* cpu) {
    cpu->gpr[3] = 1u;   /* li r3,1 */
    cpu->lr = 0x80072894u;
    return 0x80617E40u;
}

u32 tls_native_fn_80072894(CPUState* cpu) {
    cpu->gpr[3] = 0u;   /* li r3,0 */
    cpu->lr = 0x8007289Cu;
    return 0x80617F20u;
}

u32 tls_native_fn_8007289C(CPUState* cpu) {
    cpu->gpr[3] = 0u;   /* li r3,0 */
    cpu->gpr[4] = 0u;   /* li r4,0 */
    cpu->lr = 0x800728A8u;
    return 0x80617F50u;
}

u32 tls_native_fn_800728A8(CPUState* cpu) {
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[29] + (u32)(s32)208);   /* lwz r3,208(r29) */
    cpu->gpr[6] = 4u;   /* li r6,4 */
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[29] + (u32)(s32)216);   /* lwz r0,216(r29) */
    cpu->gpr[5] = 5u;   /* li r5,5 */
    cpu->gpr[3] = cpu->gpr[3] & 0x7FFFFFFFu;   /* rlwinm r3,r3,0,1,31 */
    cpu->gpr[4] = 2u;   /* li r4,2 */
    cpu->gpr[3] = cpu->gpr[3] | 0x70000000u;   /* oris r3, r3, 0x7000 */
    cpu->gpr[0] = cpu->gpr[0] | 0xFFF00000u;   /* oris r0, r0, 0xFFF0 */
    cpu->gpr[3] = cpu->gpr[3] & 0xF00FFFFFu;   /* rlwinm r3,r3,0,12,3 */
    mem_write32(cpu, cpu->gpr[29] + (u32)(s32)216, cpu->gpr[0]);   /* stw r0,216(r29) */
    cpu->gpr[0] = cpu->gpr[3] | 0x00080000u;   /* oris r0, r3, 0x0008 */
    { u32 rot = tls_rotl32(cpu->gpr[6], 16u);
      cpu->gpr[0] = (cpu->gpr[0] & 0xFFF8FFFFu) | (rot & 0x00070000u); }   /* rlwimi r0, r6, 16, 13, 15 */
    cpu->gpr[3] = cpu->gpr[29];   /* or r3, r29, r29 */
    { u32 rot = tls_rotl32(cpu->gpr[5], 13u);
      cpu->gpr[0] = (cpu->gpr[0] & 0xFFFF1FFFu) | (rot & 0x0000E000u); }   /* rlwimi r0, r5, 13, 16, 18 */
    cpu->gpr[0] = cpu->gpr[0] | 0x00001000u;   /* ori r0, r0, 0x1000 */
    cpu->gpr[0] = cpu->gpr[0] & 0xFFFFF7FFu;   /* rlwinm r0,r0,0,21,19 */
    cpu->gpr[0] = cpu->gpr[0] | 0x00000400u;   /* ori r0, r0, 0x0400 */
    { u32 rot = tls_rotl32(cpu->gpr[4], 7u);
      cpu->gpr[0] = (cpu->gpr[0] & 0xFFFFFC7Fu) | (rot & 0x00000380u); }   /* rlwimi r0, r4, 7, 22, 24 */
    cpu->gpr[0] = cpu->gpr[0] | 0x00000070u;   /* ori r0, r0, 0x0070 */
    mem_write32(cpu, cpu->gpr[29] + (u32)(s32)208, cpu->gpr[0]);   /* stw r0,208(r29) */
    cpu->lr = 0x800728FCu;
    return 0x800761A8u;
}

u32 tls_native_fn_800728FC(CPUState* cpu) {
    cpu->gpr[11] = cpu->gpr[1] + 144u;   /* addi r11,r1,144 */
    cpu->lr = 0x80072904u;
    return 0x80695EF4u;
}

u32 tls_native_fn_80072904(CPUState* cpu) {
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)148);   /* lwz r0,148(r1) */
    cpu->lr = cpu->gpr[0];   /* mtlr r0 */
    cpu->gpr[1] = cpu->gpr[1] + 144u;   /* addi r1,r1,144 */
    return cpu->lr;   /* blr */
}
