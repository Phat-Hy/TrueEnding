/* Port of atn_Matrix_copy (0x8008CD1C, 52 B, game_minimap.c) - the STORE half of the migration
 * protocol's first proof: the first function that WRITES guest memory to run as native C.
 *
 * WHAT IT DOES, read off the assembly (src/game_minimap.c:436):
 *
 *     psq_l f1..f6, 0..0x28(r4), 0, 0      six paired-single loads = all 48 bytes
 *     psq_st f1..f6, 0..0x28(r3), 0, 0     six paired-single stores = the same 48 bytes
 *     blr
 *
 * i.e. `dst[0..0x2F] = src[0..0x2F]` for two matrices (4x3 f32). ALL SIX LOADS HAPPEN BEFORE ANY
 * STORE, which is why an overlapping copy is still a snapshot copy, and the native body keeps that
 * order: read the 12 words into locals, then write them.
 *
 * THE PAIRED-SINGLE ROUND TRIP IS NOT A RAW COPY, and this is the one thing that makes the function
 * worth porting carefully. psq_l with GQR0 type float converts each f32 to the PSQ register's
 * double; psq_st converts back and - on Gekko and in this runner (cpu.c: psq_store_value) - FLUSHES
 * A DENORMAL RESULT TO +0. A plain 48-byte memcpy would therefore leave different bytes for a
 * denormal input, and the store comparison would report it. So each word goes through the same
 * documented rule here, as a bit test (no FP environment, no f32 helpers):
 *
 *     if (exponent == 0 && mantissa != 0) word = 0;      denormal -> +0
 *
 * Which leaves one honest gap: a NaN payload does not survive the double round trip in the
 * reference build (extend_f32_bits in cpu.c builds a double from the f32 bits, and the cast back
 * canonicalises the payload). Nothing in a model matrix is a NaN - if one ever reaches this
 * function, the memory comparison reports the differing bytes and the acceptance is void rather
 * than silent.
 *
 * ALSO NOT MODELLED, because the reference build's behaviour is an emulator artifact rather than a
 * program property: an UNALIGNED `dst`/`src` makes the original raise an alignment exception
 * (psq_access_is_valid), while the native body simply copies. Matrix pointers in this game are
 * 8-byte aligned; the differential oracle would report ORACLE-ABORT if it ever were not.
 *
 * MEMORY. Guest RAM is a big-endian PowerPC image, so every access is mem_read32/mem_write32 -
 * never a cast (port/include/tls_port_types.h maps the same names to byte-swapping loads in a
 * standalone native build).
 */
#include "cpu/cpu.h"

/* Gekko paired-single store, type float: a denormal result is written as +0 (cpu.c:
 * psq_store_value). Bit-level so the body needs no FP conversion and cannot itself raise. */
static u32 tls_psq_st_f32(u32 word) {
    if ((word & 0x7F800000u) == 0u && (word & 0x007FFFFFu) != 0u)
        return 0u;
    return word;
}

void tls_native_fn_8008CD1C(CPUState* cpu, u32 dst, u32 src) {
    u32 snapshot[12];

    /* All six psq_l first (the assembly's order - the snapshot survives an overlapping copy). */
    ppc_fp_available_inline(cpu, 0x8008CD1C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    for (u32 i = 0; i < 12u; i++)
        snapshot[i] = mem_read32(cpu, src + i * 4u);

    /* Then all six psq_st, each lane through the paired-single store rule. */
    ppc_fp_available_inline(cpu, 0x8008CD34);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    for (u32 i = 0; i < 12u; i++)
        mem_write32(cpu, dst + i * 4u, tls_psq_st_f32(snapshot[i]));
}
