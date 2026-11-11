/* recomp/tls_native_cr.h - 5c.46 AP-ET: THE CR SHAPE OF A COMPARE, for hand-written native bodies.
 *
 * A compare is a guest REGISTER WRITE. `cmpwi`/`cmpw`/`cmplwi`/`cmplw` (and their `crN` forms, and
 * every trailing-`.` record form) writes a 4-bit field of CR, and a LATER block can branch on that
 * field - the guest's CR is not a scratch register. A hand-written body that folds the compare into a
 * C `if` and never writes CR reads **0 register disagreements only while the ambient value happens to
 * match**: AP-ES's `0x80490EA0` read 0 for sessions, then 10 966 / 18 841 `first=cr` the moment a
 * timeline shift changed the ambient value.
 *
 * The shape is the chunk's own (cpu.c `ppc_compare` and the emitter's `CMP_MNEMS` arm): LT=8, GT=4,
 * EQ=2 in bits 28..31 of CR for CR0, shifted down by four for each further field, OR XER[SO] (XER
 * bit 0 -> CR bit 3). The unsigned forms (`cmpl*`) compare as u32, the signed forms as s32.
 *
 * WHY THIS HEADER LIVES IN recomp/: the build's header-dependency check (recomp_harness.py) tracks
 * `*.h` mtimes under `recomp/`, `include/` and `tools/DolRecomp/src`. A header under `port/native/`
 * is invisible to it, so editing one there would leave every port body compiled against the old text.
 */
#ifndef TLS_NATIVE_CR_H
#define TLS_NATIVE_CR_H

#include "cpu/cpu.h"

/* The four compare bits (CR field layout), with XER[SO] in bit 0 -> CR bit 3. */
static inline u32 tls_cmp_bits_s32(CPUState* cpu, s32 a, s32 b) {
    u32 bits = ((u32)cpu->xer >> 31) & 1u;
    if (a < b) bits |= 0x8u;
    if (a > b) bits |= 0x4u;
    if (a == b) bits |= 0x2u;
    return bits;
}

static inline u32 tls_cmp_bits_u32(CPUState* cpu, u32 a, u32 b) {
    u32 bits = ((u32)cpu->xer >> 31) & 1u;
    if (a < b) bits |= 0x8u;
    if (a > b) bits |= 0x4u;
    if (a == b) bits |= 0x2u;
    return bits;
}

/* Write one CR field (crf 0..7) and leave the other seven alone. */
static inline void tls_cr_write(CPUState* cpu, u32 bits, u32 crf) {
    const u32 shift = 28u - 4u * crf;
    cpu->cr = (cpu->cr & ~(0xFu << shift)) | ((bits & 0xFu) << shift);
}

/* The three forms a body needs, named after the instruction that produced the value. */
static inline void tls_cr0_s32(CPUState* cpu, s32 a, s32 b) {
    tls_cr_write(cpu, tls_cmp_bits_s32(cpu, a, b), 0u);
}

static inline void tls_cr0_u32(CPUState* cpu, u32 a, u32 b) {
    tls_cr_write(cpu, tls_cmp_bits_u32(cpu, a, b), 0u);
}

static inline void tls_crn_s32(CPUState* cpu, u32 crf, s32 a, s32 b) {
    tls_cr_write(cpu, tls_cmp_bits_s32(cpu, a, b), crf);
}

static inline void tls_crn_u32(CPUState* cpu, u32 crf, u32 a, u32 b) {
    tls_cr_write(cpu, tls_cmp_bits_u32(cpu, a, b), crf);
}

#endif /* TLS_NATIVE_CR_H */
