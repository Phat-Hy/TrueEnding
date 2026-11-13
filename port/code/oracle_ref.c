/* =============================================================================================
 * 5c.46 AP-FA: THE ORACLE - the five transliterated functions written a SECOND time, against
 * `tools/DolRecomp/src/cpu/cpu.h`'s own instruction models (`ppc_ps_*`, `ppc_f*`, `ppc_psq_*`).
 *
 * This is not a product file. It exists so that "the transliteration is the same function" is a
 * measurement: `tools/port_code_check.py` builds this program and `port/code/code_probe.c` from
 * the SAME case generator (`code_cases.h`), runs both, and compares every output word. A
 * difference is a model difference, because the inputs, the operand addresses and the printing are
 * shared.
 *
 * Why it is a second reading rather than a call into the port: the two implementations must not
 * share the code under test. Here each instruction is a call into cpu.c's model with explicit
 * register numbers, exactly as the chunk's own rendering does; in `port/code/*.c` each instruction
 * is a call into the port's transcribed model with C locals. Agreement for 2 048 cases over all
 * five functions is what makes the pair evidence.
 *
 * Two bits of plumbing, both named: `cpu->ram`/`ram_size` stand in for MEM1 (0x80000000), so the
 * guest addresses are the same VALUES the port uses; and the .sdata2 constants
 * (lbl_80888550 = 1.0, lbl_80888578 = 0.5, lbl_8088857C = 3.0) are written here at their literal
 * addresses, while the port's probe reads them from the RETAIL image - so if the image ever
 * disagreed about a constant, this comparison would fail.
 * ============================================================================================= */

#include <stdio.h>
#include <string.h>
#include "cpu.h"
#include "code_cases.h"

/* ---- the harness's stand-ins -----------------------------------------------------------------
 * cpu.c already defines its own store/read-watch hooks and the slow memory paths (it is the
 * standalone CPU core), so the only global this program has to supply is the one the RUNNER owns:
 * `g_runner_current_frame`, referenced from a cpu.c function that --gc-sections then drops. */
unsigned int g_runner_current_frame = 0u;

static CPUState s_cpu;
static u8 s_ram[64u * 1024u * 1024u];

/* AP-FJ: THE LOCKED L1 SCRATCHPAD, as the RUNNER models it. `cpu.h`'s `g_locked_cache` is a
 * dedicated 64 KiB buffer that the guest memory accessors reach through the executor's own external
 * hooks (recomp/replacements.c), and `cpu.c`'s `ppc_dcbz_l` writes the 32-byte block by calling
 * `mem_write32` - so the oracle's model of `dcbz_l` NEEDS the same hook, or its zeroing goes
 * nowhere and the comparison would be against a model that cannot write.
 *
 * The hook is installed for the whole program and only answers the 0xE0000000 range; every other
 * unmapped address keeps cpu.c's own behaviour (which, in a 2 048-case run over mapped MEM1, is
 * never reached). */
static u8 s_o_locked[0x10000];

static u64 o_external_read(CPUState* c, u32 ea, u8 size) {
    u64 v = 0;
    u8 i;
    u32 off = ea - 0xE0000000u;
    (void)c;
    if (off >= sizeof(s_o_locked))
        return 0;
    for (i = 0; i < size; ++i)
        v = (v << 8) | s_o_locked[off + i];
    return v;
}

static void o_external_write(CPUState* c, u32 ea, u64 value, u8 size) {
    u32 off = ea - 0xE0000000u;
    u8 i;
    (void)c;
    if (off >= sizeof(s_o_locked) || (u32)size > sizeof(s_o_locked) - off)
        return;
    for (i = 0; i < size; ++i)
        s_o_locked[off + i] = (u8)(value >> (8u * (u32)(size - 1u - i)));
}

/* the tag-array accessors the SHARED digest loop reads (the port passes its own) */
static int o_lc_valid(int slot) { return s_cpu.locked_cache_valid[slot] ? 1 : 0; }
static unsigned int o_lc_tag(int slot) { return s_cpu.locked_cache_tag[slot]; }

/* AP-FG: the case index the shared arena-pair function is derived from, and the destructor chain's
 * head as this side models it. Both are per-case state, reset in the loop. */
static int s_o_case_index;
static u32 s_o_chain_head;

/* AP-FG forward declarations: the closure is mutually recursive in construction order. */
static void o_field_initContext(CPUState* c, u32 obj);
static void o_fn_80082CAC(CPUState* c, u32 self);
static void o_town_updateInteractionPoints(CPUState* c, u32 self, u32 id);
static u32 o_fn_8022AB18(CPUState* c, u32 ptr, u32 size);
/* AP-FQ: the lockon update is modelled ABOVE the allocator (it sits in the retail before it in the
 * file, and the union the batch is in calls it four times per iteration), so its callee needs a
 * declaration here. */
static u32 o_mem_alloc(CPUState* c, u32 request, u32 kind);

/* AP-FT: `fn_800909B0`'s model sits at the END of this file (it is the largest model in it, 170
 * instructions) and the driver below calls it, so it needs a declaration here. */
static void o_fn_800909B0(CPUState* c, u32 dst, u32 src, u32 rec, u32 count);
/* AP-FU: the same for `fn_80090C58` - 287 instructions, and it is the LAST model in the file. */
static void o_fn_80090C58(CPUState* c, u32 pp, u32 src, u32 rec, u32 count);
/* AP-FX: `fn_800910D4` - 364 instructions, the largest model in the file (289 in the loop body). */
static void o_fn_800910D4(CPUState* c, u32 pp, u32 src, u32 rec, u32 count);
/* AP-FY: THE ROOT - 259 instructions, and the only model whose own FRAME is guest memory. */
static void o_atn_Model_updateMatrices(CPUState* c, u32 self_, u32 a_, u32 idx_);
/* AP-FW: the focus pipeline, the tree's n_805ED460 and its two callees. */
static u32 o_fn_805ED460(CPUState* c, u32 dest, u32 src, u32 nBytes);
static void o_fn_8009A0F8(CPUState* c, u32 r24, u32 r25, u32 cursor, u32 count);
static void o_fn_8009A2C0(CPUState* c, u32 r24, u32 r25, u32 cursor, u32 count);
/* AP-GE: THE ENTRY CHAIN - `__init_user` and the `static __init_cpp` inside it. The pair is the
 * unit `src/init_user.c`, retail 0x805F88C0 / 0x805F88E0, and their whole observable is the table
 * walk through 0x8072D2A0. */
static void o___init_user(CPUState* c);
static void o___init_cpp(CPUState* c, u32 r1_in);
/* AP-GG: `atn_HUD_projectWorldPoints` - 119 instructions, and the only model that dispatches the
 * ROOT with ITS OWN first argument (`mr r3, r31`), i.e. the object it was handed is the ROOT's `self`
 * as well. It sits at the END of this file. */
static void o_atn_HUD_projectWorldPoints(CPUState* c, u32 self_, u32 obj_);
/* AP-GJ / AP-GK: the field allocator pair and MSL's release. They are DEFINED late in this file (the
 * file's order is by batch) and CALLED from `o_guest_main`, which is EARLIER - so they need these
 * forward declarations, or the call site gets an implicit `int` prototype and the POINTER argument is
 * truncated to 32 bits on the way in (the calls are in `main`'s undriven block, so nothing has run
 * them yet, and that is exactly the kind of latent defect that only shows when a case reaches it). */
static u32 o_mem_free(CPUState* c, u32 arg);
static u32 o_mem_realloc(CPUState* c, u32 old, u32 size);
static u32 o_field_initGridPoints(CPUState* c, u32 arg);
static void o_msl_releaseRefCount(CPUState* c, u32 p);
static void o_LCDisable(CPUState* c);
/* AP-GI: THE GAME'S main - 290 instructions, or (;;), and the only model that runs a LOOP BOUND
 * (two iterations, the harness's one statement with no retail word). Its clock counter is a case
 * input, pinned by the driver arm below. */
static void o_guest_main(CPUState* c);
static u64 s_o_clock;

static void clear_fprs(CPUState* c) { int i; for (i = 0; i < 32; ++i) { c->fpr[i] = 0.0; c->ps1[i] = 0.0; } }

static void cpu_setup(void) {
    s_cpu.ram = s_ram;
    s_cpu.ram_size = sizeof(s_ram);
    s_cpu.hid2 = PPC_HID2_PSE | PPC_HID2_LSQE;
    s_cpu.fpscr = 0u;
    s_cpu.msr = 0x00002000u;    /* MSR[FP]: the guest has the FPU on by the time these run */
    /* AP-FJ: the scratchpad, exactly as the executor wires it (recomp/replacements.c) */
    s_cpu.external_read = o_external_read;
    s_cpu.external_write = o_external_write;
}

/* `lfs`: both halves, extended from the f32 bit pattern (the chunk's own rendering). */
static void o_lfs(CPUState* c, int d, u32 ea) {
    f32 value;
    u32 bits = mem_read32(c, ea);
    __builtin_memcpy(&value, &bits, 4);
    c->fpr[d] = (f64)value;
    c->ps1[d] = (f64)value;
}

/* AP-GM: the DOUBLE load, mirroring the emitted chunk's `tls_ldf64` (mem_read64 + memcpy). `lfd`
 * writes fpr[d] only - it is not a paired-single load, so ps1 is untouched. */
static void o_lfd(CPUState* c, int d, u32 ea) {
    u64 bits = mem_read64(c, ea);
    f64 value;
    __builtin_memcpy(&value, &bits, 8);
    c->fpr[d] = value;
}

static void o_psq_l(CPUState* c, int d, u32 ea, int w) {
    ppc_psq_load(c, (u8)d, ea, w != 0, 0u, false, 0u);
}

static void o_psq_st(CPUState* c, int d, u32 ea, int w) {
    ppc_psq_store(c, (u8)d, ea, w != 0, 0u, false, 0u);
}

/* ---- f32 PSVECDotProduct(const void* a, const void* b) --------------------------------------- */
static f32 o_PSVECDotProduct(CPUState* c) {
    u32 a = c->gpr[3], b = c->gpr[4];
    o_psq_l(c, 2, a + 4u, 0);
    o_psq_l(c, 3, b + 4u, 0);
    ppc_ps_mul_op(c, 2, 2, 3);
    o_psq_l(c, 5, a + 0u, 0);
    o_psq_l(c, 4, b + 0u, 0);
    ppc_ps_madd_op(c, 3, 5, 4, 2, false, false);
    ppc_ps_sum0(c, 1, 3, 2, 2);
    return (f32)c->fpr[1];
}

/* ---- f32 PSVECSquareMag(const void* v) -------------------------------------------------------- */
static f32 o_PSVECSquareMag(CPUState* c) {
    u32 a = c->gpr[3];
    o_psq_l(c, 0, a + 0u, 0);
    o_lfs(c, 1, a + 8u);
    ppc_ps_mul_op(c, 0, 0, 0);
    ppc_ps_madd_op(c, 1, 1, 1, 0, false, false);
    ppc_ps_sum0(c, 1, 1, 0, 0);
    return (f32)c->fpr[1];
}

/* ---- f32 PSVECMag(const void* v) -------------------------------------------------------------- */
static f32 o_PSVECMag(CPUState* c) {
    u32 a = c->gpr[3];
    f64 result;
    o_psq_l(c, 0, a + 0u, 0);
    o_lfs(c, 4, 0x80888578u);    /* lfs f4, lbl_80888578  = 0.5 */
    ppc_ps_mul_op(c, 0, 0, 0);
    o_lfs(c, 1, a + 8u);
    ppc_fsubs(c, 2, 4, 4);
    ppc_ps_madd_op(c, 1, 1, 1, 0, false, false);
    ppc_ps_sum0(c, 1, 1, 0, 0);
    ppc_fcmp(c, 0, c->fpr[1], c->fpr[2], false);
    if ((c->cr >> 28) & 2u)     /* beqlr on CR0[EQ] */
        return (f32)c->fpr[1];
    if (ppc_frsqrte(c, c->fpr[1], &result))
        c->fpr[0] = result;
    o_lfs(c, 3, 0x8088857Cu);    /* lfs f3, lbl_8088857C  = 3.0 */
    ppc_fmuls(c, 2, 0, 0);
    ppc_fmuls(c, 0, 0, 4);
    ppc_fma(c, c->fpr[2], c->fpr[1], c->fpr[3], true, true, true, &result);
    c->fpr[2] = (f64)(f32)result;
    ppc_fmuls(c, 0, 2, 0);
    ppc_fmuls(c, 1, 1, 0);
    return (f32)c->fpr[1];
}

/* ---- void PSMTXMultVec(const void* m, const void* src, void* dst) ------------------------------ */
static void o_PSMTXMultVec(CPUState* c, u32 m, u32 src, u32 dst) {
    o_psq_l(c, 0, src + 0u, 0);
    o_psq_l(c, 2, m + 0u, 0);
    o_psq_l(c, 1, src + 8u, 1);
    ppc_ps_mul_op(c, 4, 2, 0);
    o_psq_l(c, 3, m + 8u, 0);
    ppc_ps_madd_op(c, 5, 3, 1, 4, false, false);
    o_psq_l(c, 8, m + 0x10u, 0);
    ppc_ps_sum0(c, 6, 5, 6, 5);
    o_psq_l(c, 9, m + 0x18u, 0);
    ppc_ps_mul_op(c, 10, 8, 0);
    o_psq_st(c, 6, dst + 0u, 1);
    ppc_ps_madd_op(c, 11, 9, 1, 10, false, false);
    o_psq_l(c, 2, m + 0x20u, 0);
    ppc_ps_sum0(c, 12, 11, 12, 11);
    o_psq_l(c, 3, m + 0x28u, 0);
    ppc_ps_mul_op(c, 4, 2, 0);
    o_psq_st(c, 12, dst + 4u, 1);
    ppc_ps_madd_op(c, 5, 3, 1, 4, false, false);
    ppc_ps_sum0(c, 6, 5, 6, 5);
    o_psq_st(c, 6, dst + 8u, 1);
}

/* ---- void PSMTXQuat(void* m, const void* q) --------------------------------------------------- */
static void o_PSMTXQuat(CPUState* c, u32 m, u32 q) {
    o_psq_l(c, 4, q + 0x0u, 0);
    o_psq_l(c, 5, q + 0x8u, 0);
    ppc_ps_mul_op(c, 6, 4, 4);
    o_lfs(c, 1, 0x80888550u);                    /* lfs f1, lbl_80888550  = 1.0 */
    c->fpr[9] = c->ps1[4]; c->ps1[9] = c->fpr[4];/* ps_merge10 f9, f4, f4 */
    ppc_fsubs(c, 0, 1, 1);
    ppc_ps_madd_op(c, 8, 5, 5, 6, false, false);
    ppc_ps_muls1(c, 10, 5, 5);
    o_psq_st(c, 0, m + 0xcu, 1);
    ppc_fadds(c, 2, 1, 1);
    ppc_ps_sum0(c, 3, 8, 8, 8);
    o_psq_st(c, 0, m + 0x2cu, 1);
    ppc_ps_mul_op(c, 7, 5, 5);
    ppc_ps_madd_op(c, 12, 4, 9, 10, false, false);
    { f64 result; if (ppc_fres(c, c->fpr[3], &result)) c->fpr[13] = c->ps1[13] = result; }
    ppc_ps_madd_op(c, 3, 3, 13, 2, true, true);
    ppc_ps_muls1(c, 11, 9, 5);
    ppc_ps_madd_op(c, 10, 4, 9, 10, true, false);
    ppc_ps_mul_op(c, 3, 13, 3);
    ppc_ps_madds0(c, 9, 4, 5, 11);
    ppc_ps_sum1(c, 8, 7, 8, 6);
    ppc_fmuls(c, 3, 3, 2);
    ppc_ps_madd_op(c, 11, 11, 2, 9, true, true);
    ppc_ps_sum0(c, 6, 6, 6, 6);
    ppc_ps_mul_op(c, 9, 9, 3);
    ppc_ps_mul_op(c, 11, 11, 3);
    ppc_ps_madd_op(c, 8, 8, 3, 1, true, true);
    o_psq_st(c, 9, m + 0x8u, 1);
    ppc_ps_mul_op(c, 12, 12, 3);
    ppc_ps_mul_op(c, 10, 10, 3);
    c->fpr[7] = c->ps1[11]; c->ps1[7] = c->fpr[0];   /* ps_merge10 f7, f11, f0 */
    c->fpr[5] = c->fpr[12]; c->ps1[5] = c->fpr[8];   /* ps_merge00 f5, f12, f8 */
    c->fpr[4] = c->ps1[8];  c->ps1[4] = c->fpr[10];  /* ps_merge10 f4, f8, f10 */
    o_psq_st(c, 7, m + 0x18u, 0);
    c->fpr[13] = c->fpr[11]; c->ps1[13] = c->ps1[9]; /* ps_merge01 f13, f11, f9 */
    ppc_ps_madd_op(c, 6, 6, 3, 1, true, true);
    o_psq_st(c, 5, m + 0x10u, 0);
    o_psq_st(c, 6, m + 0x28u, 1);
    o_psq_st(c, 4, m + 0x0u, 0);
    o_psq_st(c, 13, m + 0x20u, 0);
}

/* ---- void PSMTXConcat(const void* a, const void* b, void* ab) ----------------------------------
 * 5c.46 AP-FL: the affine product written a SECOND time against cpu.c's own paired-single models,
 * with the retail register numbers and in the retail instruction order (`src/PSMTX.c:43` and
 * `port_retail.py 0x805F89F0 204` agree). The only read that is not a case input is `f31`, the
 * {0.0, 1.0} pair at 0x8087E7B8; the port reads it from the image and this side is given the same
 * two words by `main()`, so the pair is compared as well.
 *
 * NOTE THE THREE `ps_madds1 fN, f31, fM, ...` STEPS add the translation term to the ODD half only:
 * `ps_madds1` broadcasts f31's odd element (1.0) and f31's even element is 0.0, so f31 must be a
 * PAIR here and not a broadcast - in the port's `tls_ps` terms, `tls_ps_madds1(f31, ...)`, NOT
 * `tls_bc(1.0)`.                                                              */
static void o_PSMTXConcat(CPUState* c, u32 a, u32 b, u32 ab) {
    o_psq_l(c, 0, a + 0x0u, 0);
    o_psq_l(c, 6, b + 0x0u, 0);
    o_psq_l(c, 7, b + 0x8u, 0);
    o_psq_l(c, 8, b + 0x10u, 0);
    ppc_ps_muls0(c, 12, 6, 0);
    o_psq_l(c, 2, a + 0x10u, 0);
    ppc_ps_muls0(c, 13, 7, 0);
    o_psq_l(c, 31, 0x8087E7B8u, 0);
    ppc_ps_muls0(c, 14, 6, 2);
    o_psq_l(c, 9, b + 0x18u, 0);
    ppc_ps_muls0(c, 15, 7, 2);
    o_psq_l(c, 1, a + 0x8u, 0);
    ppc_ps_madds1(c, 12, 8, 0, 12);
    o_psq_l(c, 3, a + 0x18u, 0);
    ppc_ps_madds1(c, 14, 8, 2, 14);
    o_psq_l(c, 10, b + 0x20u, 0);
    ppc_ps_madds1(c, 13, 9, 0, 13);
    o_psq_l(c, 11, b + 0x28u, 0);
    ppc_ps_madds1(c, 15, 9, 2, 15);
    o_psq_l(c, 4, a + 0x20u, 0);
    o_psq_l(c, 5, a + 0x28u, 0);
    ppc_ps_madds0(c, 12, 10, 1, 12);
    ppc_ps_madds0(c, 13, 11, 1, 13);
    ppc_ps_madds0(c, 14, 10, 3, 14);
    ppc_ps_madds0(c, 15, 11, 3, 15);
    o_psq_st(c, 12, ab + 0x0u, 0);
    ppc_ps_muls0(c, 2, 6, 4);
    ppc_ps_madds1(c, 13, 31, 1, 13);
    ppc_ps_muls0(c, 0, 7, 4);
    o_psq_st(c, 14, ab + 0x10u, 0);
    ppc_ps_madds1(c, 15, 31, 3, 15);
    o_psq_st(c, 13, ab + 0x8u, 0);
    ppc_ps_madds1(c, 2, 8, 4, 2);
    ppc_ps_madds1(c, 0, 9, 4, 0);
    ppc_ps_madds0(c, 2, 10, 5, 2);
    o_psq_st(c, 15, ab + 0x18u, 0);
    ppc_ps_madds0(c, 0, 11, 5, 0);
    o_psq_st(c, 2, ab + 0x20u, 0);
    ppc_ps_madds1(c, 0, 31, 5, 0);
    o_psq_st(c, 0, ab + 0x28u, 0);
}

/* ---- void atn_Matrix_copy(void* dst, const void* src)  (retail 0x8008CD1C, 13 instructions) --- */
static void o_atn_Matrix_copy(CPUState* c, u32 dst, u32 src) {
    o_psq_l(c, 1, src + 0x0u, 0);
    o_psq_l(c, 2, src + 0x8u, 0);
    o_psq_l(c, 3, src + 0x10u, 0);
    o_psq_l(c, 4, src + 0x18u, 0);
    o_psq_l(c, 5, src + 0x20u, 0);
    o_psq_l(c, 6, src + 0x28u, 0);
    o_psq_st(c, 1, dst + 0x0u, 0);
    o_psq_st(c, 2, dst + 0x8u, 0);
    o_psq_st(c, 3, dst + 0x10u, 0);
    o_psq_st(c, 4, dst + 0x18u, 0);
    o_psq_st(c, 5, dst + 0x20u, 0);
    o_psq_st(c, 6, dst + 0x28u, 0);
}

/* ---- void atn_Matrix_concat(void* ab, const void* b, const void* a)  (retail 0x8008CD50, 4) ---
 * Three `or`s and a TAIL branch. The oracle performs the register rotation on its OWN modelled GPRs
 * and then calls its own PSMTXConcat model with the rotated slots - so a port that "simplified" the
 * rotation into a straight `PSMTXConcat(a, b, ab)` disagrees here on twelve words, and one that
 * wrote the output into the third argument instead of the first disagrees on all twelve.          */
static void o_atn_Matrix_concat(CPUState* c, u32 ab, u32 b, u32 a) {
    c->gpr[3] = ab;
    c->gpr[4] = b;
    c->gpr[5] = a;
    c->gpr[0] = c->gpr[3] | c->gpr[3];       /* or r0, r3, r3 */
    c->gpr[3] = c->gpr[5] | c->gpr[5];       /* or r3, r5, r5 */
    c->gpr[5] = c->gpr[0] | c->gpr[0];       /* or r5, r0, r0 */
    o_PSMTXConcat(c, c->gpr[3], c->gpr[4], c->gpr[5]);   /* b PSMTXConcat */
}

/* ---- void fn_8009A490(void* dst, const void* a, const void* b, u32 count, const void* parent) --
 * 29 instructions, retail 0x8009A490, 116 PPC bytes. Note what the argument slots ARE in this
 * order: the SECOND source array is PSMTXConcat's first matrix (`or r3, r30, r30` after
 * `or r30, r5, r5`), so the product is `B * A` and then `parent * (B * A)`.
 *
 * THE PROLOGUE IS MODELLED, NOT SKIPPED. `stmw r27, 12(r1)` / `lmw r27, 12(r1)` are the ABI's
 * promise that r27..r31 come back, and a model that assigns `c->gpr[27..31]` without restoring them
 * is AP-FH trap (a) exactly (there a modelled callee's `r31` changed its caller's `cmpwi r31, 0`).
 * The guest FRAME (r1) is not reconstructed - this layer has no guest stack (AP-FD refusal #3) - so
 * the five save slots are C locals, which is what `stmw`/`lmw` mean for this body.
 *
 * The loop is TEST-FIRST (`b 0x8009A4E8` before the body), and `bc 4, 2` is `bne` because the `bc`
 * sense bit is BO bit 3, not the low bit (AP-FG trap (a)).                             */
static void o_fn_8009A490(CPUState* c, u32 dst, u32 a, u32 b, u32 count, u32 parent) {
    u32 save[5];                                        /* stmw r27, 12(r1) */

    save[0] = c->gpr[27];
    save[1] = c->gpr[28];
    save[2] = c->gpr[29];
    save[3] = c->gpr[30];
    save[4] = c->gpr[31];
    c->gpr[27] = dst;                                   /* or   r27, r3, r3    */
    c->gpr[31] = a;                                     /* or   r31, r4, r4    */
    c->gpr[30] = b;                                     /* or   r30, r5, r5    */
    c->gpr[28] = count;                                 /* or   r28, r6, r6    */
    c->gpr[29] = parent;                                /* or   r29, r7, r7    */
    while (c->gpr[28] != 0u) {                          /* cmpwi r28, 0 ; bne  */
        o_PSMTXConcat(c, c->gpr[30], c->gpr[31], c->gpr[27]);   /* bl 0x805F89F0 */
        o_PSMTXConcat(c, c->gpr[29], c->gpr[27], c->gpr[27]);   /* bl 0x805F89F0 */
        c->gpr[27] += 0x30u;                            /* addi r27, r27, 48   */
        c->gpr[28] -= 1u;                               /* addi r28, r28, -1   */
        c->gpr[31] += 0x30u;                            /* addi r31, r31, 48   */
        c->gpr[30] += 0x30u;                            /* addi r30, r30, 48   */
    }
    c->gpr[27] = save[0];                               /* lmw r27, 12(r1)     */
    c->gpr[28] = save[1];
    c->gpr[29] = save[2];
    c->gpr[30] = save[3];
    c->gpr[31] = save[4];
}

/* ---- void fn_8009A504(void* out, const void* a, const void* b, const u32* idx, u32 count,
 *                       const void* parent)      retail 0x8009A504, 32 instructions --------------
 * The indexed walker. Same discipline: retail register numbers, the callee-saved set is SAVED and
 * RESTORED (`stmw r26, 8(r1)` / `lmw r26, 8(r1)`), and the index is a WORD scaled by 0x30 with the
 * signed `mulli` the retail uses.                                                              */
static void o_fn_8009A504(CPUState* c, u32 out, u32 a, u32 b, u32 idx, u32 count, u32 parent) {
    u32 save[6];
    u32* g = c->gpr;
    u32 i;

    for (i = 0; i < 6u; ++i) save[i] = g[26 + i];       /* stmw r26, 8(r1)      @0x8009A510 */
    g[26] = out;                                        /* or r26, r3, r3       @0x8009A514 */
    g[30] = a;                                          /* or r30, r4, r4       @0x8009A518 */
    g[27] = b;                                          /* or r27, r5, r5       @0x8009A51C */
    g[31] = idx;                                        /* or r31, r6, r6       @0x8009A520 */
    g[28] = count;                                      /* or r28, r7, r7       @0x8009A524 */
    g[29] = parent;                                     /* or r29, r8, r8       @0x8009A528 */
    while (g[28] != 0u) {                               /* cmpwi r28, 0 ; bne   @0x8009A568 */
        g[0] = mem_read32(c, g[31]);                    /* lwz r0, 0(r31)       @0x8009A530 */
        g[4] = g[30];                                   /* or r4, r30, r30      @0x8009A534 */
        g[5] = g[26];                                   /* or r5, r26, r26      @0x8009A538 */
        g[0] = (u32)((s32)g[0] * 0x30);                 /* mulli r0, r0, 48     @0x8009A53C */
        g[3] = g[27] + g[0];                            /* add r3, r27, r0      @0x8009A540 */
        o_PSMTXConcat(c, g[3], g[4], g[5]);             /* bl 0x805F89F0        @0x8009A544 */
        o_PSMTXConcat(c, g[29], g[26], g[26]);          /* bl 0x805F89F0        @0x8009A554 */
        g[26] += 0x30u;                                 /* addi r26, r26, 48    @0x8009A558 */
        g[30] += 0x30u;                                 /* addi r30, r30, 48    @0x8009A55C */
        g[31] += 4u;                                    /* addi r31, r31, 4     @0x8009A560 */
        g[28] -= 1u;                                    /* addi r28, r28, -1    @0x8009A564 */
    }
    for (i = 0; i < 6u; ++i) g[26 + i] = save[i];       /* lmw r26, 8(r1)       @0x8009A570 */
}

/* =============================================================================================
 * 5c.46 AP-FR (BATCH 16): the four remaining leaves of `atn_Model_updateMatrices`'s closure, read a
 * SECOND time against cpu.c's paired-single models.
 *
 * The two blend loops are the same twelve-instruction idiom repeated six times per matrix, so the
 * three idioms are factored ONCE each, with the retail's own instructions in the comment - and the
 * bodies below keep the retail's register numbers, its `mulli` (SIGNED, `(u32)((s64)(s32)x * 48)`
 * exactly as the chunk renders it) and its DO-WHILE (`bc 16, 0` = `bdnz`, tested AFTER the
 * decrement, so a count of 0 walks 2^32 matrices).
 *
 * A LOAD THAT FAULTS does not update its GPR in the reference (`if (ctx->exception) return;` comes
 * BEFORE `gpr[7] = ea` in the chunk's rendering), and these models ignore the bool for the same
 * reason the file's `o_psq_l` wrapper always has: a fault cannot happen here, because the case set
 * keeps every operand inside mapped MEM1. Stated rather than silently assumed.
 * ============================================================================================= */
/* `psq_lux fD, rN, r4, 0, 0` then five `psq_lu 8(rN)`: ONE Mtx into fD..fD+5, and the UPDATE form
 * walks `*reg` (the chunk renders every one of the six as `gpr = ea`). */
static void o_psq_mtx6(CPUState* c, u8 first, u32* reg, u32 base, u32 cia) {
    u32 ea = *reg + base;                           /* psq_lux: ea = rN + r4, INDEXED */
    u8 k;
    ppc_psq_load(c, first, ea, false, 0u, true, cia);
    *reg = ea;
    for (k = 1u; k < 6u; ++k) {                     /* psq_lu f(D+k), 8(rN), 0, 0 */
        ea = *reg + 8u;
        ppc_psq_load(c, (u8)(first + k), ea, false, 0u, false, cia);
        *reg = ea;
    }
}
/* six `psq_stu fD, 8(r5)`: the destination register starts EIGHT BYTES BELOW the first write. */
static void o_psq_st_mtx6(CPUState* c, u8 first, u32* reg) {
    u8 k;
    for (k = 0u; k < 6u; ++k) {
        u32 ea = *reg + 8u;
        ppc_psq_store(c, (u8)(first + k), ea, false, 0u, false, 0u);
        *reg = ea;
    }
}
/* the six lanes of `ps_muls0 fN, fN, fW` and of `ps_madds0 fN, fS, fW, fN` - one instruction each */
static void o_blend_muls0(CPUState* c, u8 first, u8 w) {
    u8 k;
    for (k = 0u; k < 6u; ++k) ppc_ps_muls0(c, (u8)(first + k), (u8)(first + k), w);
}
static void o_blend_madds0(CPUState* c, u8 first, u8 src, u8 w) {
    u8 k;
    for (k = 0u; k < 6u; ++k) ppc_ps_madds0(c, (u8)(first + k), (u8)(src + k), w, (u8)(first + k));
}

/* ---- u32 fn_80099F74(u32 rec, u32 src, u32 out, u32 count)   retail 0x80099F74, 41 instructions */
static u32 o_fn_80099F74(CPUState* c, u32 rec, u32 src, u32 out, u32 count) {
    u32* g = c->gpr;

    g[3] = rec;                                     /* r3 = the record array  */
    g[4] = src;                                     /* r4 = the source array  */
    g[5] = out;                                     /* r5 = the destination   */
    g[6] = count;                                   /* r6 = the count         */
    c->ctr = g[6];                                  /* mtctr r6               @0x80099F74 */
    g[5] = g[5] + (u32)(s32)(-8);                   /* addi r5, r5, -8        @0x80099F78 */
    do {
        g[7] = mem_read32(c, g[3] + 4u);            /* lwz r7, 4(r3)          @0x80099F7C */
        g[8] = mem_read32(c, g[3] + 12u);           /* lwz r8, 12(r3)         @0x80099F80 */
        o_lfs(c, 0, g[3] + 8u);                     /* lfs f0, 8(r3)          @0x80099F84 */
        o_lfs(c, 1, g[3] + 16u);                    /* lfs f1, 16(r3)         @0x80099F88 */
        g[7] = (u32)((s64)(s32)g[7] * (s64)(s32)48);   /* mulli r7, r7, 48   @0x80099F8C */
        g[8] = (u32)((s64)(s32)g[8] * (s64)(s32)48);   /* mulli r8, r8, 48   @0x80099F90 */
        o_psq_mtx6(c, 2u, &g[7], g[4], 0x80099F94u);   /* psq_lux f2,f3,f4,f5,f6,f7  @0x80099F94 */
        o_psq_mtx6(c, 8u, &g[8], g[4], 0x80099FACu);   /* psq_lux f8..f13            @0x80099FAC */
        o_blend_muls0(c, 2u, 0u);                   /* ps_muls0 fN, fN, f0    @0x80099FC4 */
        o_blend_madds0(c, 2u, 8u, 1u);              /* ps_madds0 fN, f(N+6), f1, fN @0x80099FDC */
        o_psq_st_mtx6(c, 2u, &g[5]);                /* psq_stu f2..f7         @0x80099FF4 */
        g[3] = g[3] + (u32)(s32)(20);               /* addi r3, r3, 20        @0x8009A00C */
    } while (--c->ctr != 0u);                       /* bc 16, 0, 0x80099F7C   @0x8009A010 */
    return g[3];                                    /* r3 comes back ADVANCED */
}

/* ---- u32 fn_8009A018(u32 rec, u32 src, u32 out, u32 count)   retail 0x8009A018, 56 instructions */
static u32 o_fn_8009A018(CPUState* c, u32 rec, u32 src, u32 out, u32 count) {
    u32* g = c->gpr;

    g[3] = rec;
    g[4] = src;
    g[5] = out;
    g[6] = count;
    c->ctr = g[6];                                  /* mtctr r6               @0x8009A018 */
    g[5] = g[5] + (u32)(s32)(-8);                   /* addi r5, r5, -8        @0x8009A01C */
    do {
        g[7] = mem_read32(c, g[3] + 4u);            /* lwz r7, 4(r3)          @0x8009A020 */
        g[8] = mem_read32(c, g[3] + 12u);           /* lwz r8, 12(r3)         @0x8009A024 */
        o_lfs(c, 0, g[3] + 8u);                     /* lfs f0, 8(r3)          @0x8009A028 */
        o_lfs(c, 1, g[3] + 16u);                    /* lfs f1, 16(r3)         @0x8009A02C */
        g[7] = (u32)((s64)(s32)g[7] * (s64)(s32)48);   /* mulli r7, r7, 48   @0x8009A030 */
        g[8] = (u32)((s64)(s32)g[8] * (s64)(s32)48);   /* mulli r8, r8, 48   @0x8009A034 */
        o_psq_mtx6(c, 2u, &g[7], g[4], 0x8009A038u);   /* psq_lux f2..f7      @0x8009A038 */
        o_psq_mtx6(c, 8u, &g[8], g[4], 0x8009A050u);   /* psq_lux f8..f13     @0x8009A050 */
        o_blend_muls0(c, 2u, 0u);                   /* ps_muls0 fN, fN, f0    @0x8009A068 */
        o_blend_madds0(c, 2u, 8u, 1u);              /* ps_madds0 fN, f(N+6), f1, fN @0x8009A080 */
        g[8] = mem_read32(c, g[3] + 20u);           /* lwz r8, 20(r3)         @0x8009A098 */
        o_lfs(c, 1, g[3] + 24u);                    /* lfs f1, 24(r3)         @0x8009A09C */
        g[8] = (u32)((s64)(s32)g[8] * (s64)(s32)48);   /* mulli r8, r8, 48   @0x8009A0A0 */
        o_psq_mtx6(c, 8u, &g[8], g[4], 0x8009A0A4u);   /* psq_lux f8..f13     @0x8009A0A4 */
        o_blend_madds0(c, 2u, 8u, 1u);              /* ps_madds0 fN, f(N+6), f1, fN @0x8009A0BC */
        o_psq_st_mtx6(c, 2u, &g[5]);                /* psq_stu f2..f7         @0x8009A0D4 */
        g[3] = g[3] + (u32)(s32)(28);               /* addi r3, r3, 28        @0x8009A0EC */
    } while (--c->ctr != 0u);                       /* bc 16, 0, 0x8009A020   @0x8009A0F0 */
    return g[3];
}

/* ---- void DCZeroRange(u32 addr, u32 nBytes)   retail 0x805ED220, 11 instructions --------------
 * `cpu.c` has NO `ppc_dcbz`; the accepted rendering INLINES it (chunk_0378's `label_805ED23C`:
 * `ea &= ~31` then eight `mem_write32(ctx, ea + i, 0)`), so `o_dcbz32` is that same model and the
 * comparison is between the chunk's rendering and the port's transcription of it - which is the
 * strongest pair available for an instruction the reference does not have a function for. */
static void o_dcbz32(CPUState* c, u32 ea) {
    u32 base = ea & ~31u;
    u32 i;
    for (i = 0u; i < 32u; i += 4u) mem_write32(c, base + i, 0u);
}
static void o_DCZeroRange(CPUState* c, u32 addr, u32 nBytes) {
    u32 r3 = addr;
    u32 r4 = nBytes;
    u32 r5;

    if (r4 == 0u) return;                           /* cmplwi r4, 0 ; bclr 4, 1  @0x805ED220 */
    r5 = r3 & 31u;                                  /* rlwinm r5, r3, 0, 27, 31  @0x805ED228 */
    r4 = r4 + r5;                                   /* add r4, r4, r5            @0x805ED22C */
    r4 = r4 + 31u;                                  /* addi r4, r4, 31           @0x805ED230 */
    r4 = r4 >> 5;                                   /* rlwinm r4, r4, 27, 5, 31  @0x805ED234 */
    c->ctr = r4;                                    /* mtctr r4                  @0x805ED238 */
    do {
        o_dcbz32(c, r3);                            /* dcbz 0, r3                @0x805ED23C */
        r3 = r3 + 32u;                              /* addi r3, r3, 32           @0x805ED240 */
    } while (--c->ctr != 0u);                       /* bc 16, 0, 0x805ED23C      @0x805ED244 */
}

/* ---- u32 fn_80476130(u32 self)   retail 0x80476130, 6 instructions ----------------------------- */
static u32 o_fn_80476130(CPUState* c, u32 self) {
    u32 r3 = mem_read32(c, self + 4u);              /* lwz r3, 4(r3)      @0x80476130 */
    if (r3 == 0u)                                   /* cmpwi r3, 0 ; beq  @0x80476134 */
        return 0u;                                  /* li r3, 0           @0x80476144 */
    return mem_read32(c, r3 + 108u);                /* lwz r3, 108(r3)    @0x8047613C */
}

/* =============================================================================================
 * 5c.46 AP-FS (BATCH 17): the radar tier and the DMA spin, read a SECOND time against cpu.c.
 *
 * The two loops keep the retail's register numbers and its callee-saved save/restore (`stwu` /
 * `mflr` / `_savegpr_22` .. `_restgpr_22` is `stmw r22, ...` / `lmw r22, ...` for this purpose): the
 * model works in `c->gpr[]`, so a modelled callee must preserve r22..r31 exactly as the ABI helper
 * does (AP-FH trap (a)). The port has no guest stack and uses C locals instead - the same split
 * AP-FM recorded for `fn_8009A490`.
 *
 * The 48-byte copy out is six `psq_l` / `psq_st` pairs through the body's own stack temp. The asm
 * interleaves them; the order is NOT observable because the temp and the destination never alias,
 * so both sides take them in offset order and the difference is stated rather than hidden.
 * ============================================================================================= */
static void o_psq_copy48(CPUState* c, u32 dst, u32 src) {
    u32 k;
    for (k = 0u; k < 0x30u; k += 8u) {              /* psq_l fN, k(rT) ; psq_st fN, k(rD) */
        ppc_psq_load(c, (u8)(1u + k / 8u), src + k, false, 0u, false, 0u);
        ppc_psq_store(c, (u8)(1u + k / 8u), dst + k, false, 0u, false, 0u);
    }
}

/* ---- void fn_80090834(u32 dst, u32 a, u32 src, u32 idx, u32 count, u32 parent)  @0x80090834 --- */
static void o_fn_80090834(CPUState* c, u32 dst, u32 a, u32 src, u32 idx, u32 count, u32 parent) {
    u32 save[10];
    u32* g = c->gpr;
    u32 r1 = 0x81000000u;                    /* the frame the body would carve: a scratch temp */
    u32 i;

    for (i = 0; i < 10u; ++i) save[i] = g[22 + i];      /* _savegpr_22 (stmw r22 / stw r11) */
    g[22] = dst;                             /* mr r22, r3  @0x80090834+0x10 */
    g[23] = a;                               /* mr r23, r4 */
    g[24] = src;                             /* mr r24, r5 */
    g[25] = idx;                             /* mr r25, r6 */
    g[26] = count;                           /* mr r26, r7 */
    g[27] = parent;                          /* mr r27, r8 */
    g[28] = 0u;                              /* li r28, 0   - i        @0x80090834+0x24 */
    g[31] = 0u;                              /* li r31, 0   - i * 0x30 */
    g[30] = 0u;                              /* li r30, 0   - i * 4    */
    while (g[28] < g[26]) {                  /* cmplw r28, r26 ; blt (UNSIGNED, test-first) */
        g[0] = mem_read32(c, g[25] + g[30]);            /* lwzx r0, r25, r30 */
        g[4] = g[23] + g[31];                           /* add r4, r23, r31  */
        g[5] = r1 + 0x8u;                               /* addi r5, r1, 0x8  */
        g[0] = (u32)((s32)g[0] * 0x30);                 /* mulli r0, r0, 0x30 */
        g[3] = g[24] + g[0];                            /* add r3, r24, r0   */
        o_PSMTXConcat(c, g[3], g[4], g[5]);             /* bl PSMTXConcat: src[idx] * a */
        g[3] = g[27];                                   /* mr r3, r27        */
        g[4] = r1 + 0x8u;                               /* addi r4, r1, 0x8  */
        g[5] = r1 + 0x38u;                              /* addi r5, r1, 0x38 */
        o_PSMTXConcat(c, g[3], g[4], g[5]);             /* bl PSMTXConcat: parent * that */
        g[3] = g[22] + g[31];                           /* add r3, r22, r31  */
        o_psq_copy48(c, g[3], r1 + 0x38u);              /* the six psq_l / psq_st pairs */
        g[28] = g[28] + 1u;                             /* addi r28, r28, 0x1  */
        g[31] = g[31] + 0x30u;                          /* addi r31, r31, 0x30 */
        g[30] = g[30] + 4u;                             /* addi r30, r30, 0x4  */
    }
    for (i = 0; i < 10u; ++i) g[22 + i] = save[i];      /* _restgpr_22 (lmw r22 / lwz r11) */
}

/* ---- void fn_800908FC(u32 dst, u32 a, u32 b, u32 count, u32 parent)   retail 0x800908FC -------- */
static void o_fn_800908FC(CPUState* c, u32 dst, u32 a, u32 b, u32 count, u32 parent) {
    u32 save[8];
    u32* g = c->gpr;
    u32 r1 = 0x81000000u;
    u32 i;

    for (i = 0; i < 8u; ++i) save[i] = g[24 + i];       /* _savegpr_24 */
    g[24] = dst;                             /* mr r24, r3 */
    g[25] = a;                               /* mr r25, r4 */
    g[26] = b;                               /* mr r26, r5 */
    g[27] = count;                           /* mr r27, r6 */
    g[28] = parent;                          /* mr r28, r7 */
    g[29] = 0u;                              /* li r29, 0  - i */
    g[31] = 0u;                              /* li r31, 0  - i * 0x30 */
    while (g[29] < g[27]) {                  /* cmplw r29, r27 ; blt */
        g[3] = g[26] + g[31];                           /* add r3, r26, r31  - B FIRST */
        g[4] = g[25] + g[31];                           /* add r4, r25, r31  */
        g[5] = r1 + 0x8u;                               /* addi r5, r1, 0x8  */
        o_PSMTXConcat(c, g[3], g[4], g[5]);             /* bl PSMTXConcat: b[i] * a[i] */
        g[3] = g[28];                                   /* mr r3, r28        */
        g[4] = r1 + 0x8u;                               /* addi r4, r1, 0x8  */
        g[5] = r1 + 0x38u;                              /* addi r5, r1, 0x38 */
        o_PSMTXConcat(c, g[3], g[4], g[5]);             /* bl PSMTXConcat: parent * that */
        g[3] = g[24] + g[31];                           /* add r3, r24, r31  */
        o_psq_copy48(c, g[3], r1 + 0x38u);
        g[29] = g[29] + 1u;                             /* addi r29, r29, 0x1  */
        g[31] = g[31] + 0x30u;                          /* addi r31, r31, 0x30 */
    }
    for (i = 0; i < 8u; ++i) g[24 + i] = save[i];       /* _restgpr_24 */
}

/* ---- void fn_805ED5A0(u32 len)   retail 0x805ED5A0, 5 instructions -----------------------------
 * The loop re-reads HID2 every iteration, so in a model where nothing drains the queue it is an
 * infinite loop for `DMAQL > len`; the case set never drives that (see code_cases.h). `cmpw` is
 * SIGNED, which is why a `len` with the top bit set never exits.
 *
 * AP-FV CORRECTED THE SHIFT. This model and the port BOTH said `(HID2 >> 8) & 0xF` - they shared one
 * wrong reading, which is the one thing a two-implementation comparison CANNOT catch: the only
 * branch that separates `>> 8` from `>> 24` is the permanent spin, and the case set is confined to
 * the cell that terminates for every 4-bit extraction (trap (MMM)). The instruction is
 * `rlwinm r4,r4,8,28,31` = `rotl32(v,8) & 0xF` = `(v >> 24) & 0xF`; the evidence is in
 * `port/code/cache.c`'s note (the renderer's mask convention, the enable/disable pair on
 * 0x10000000, and every other `rlwinm` expression already in this layer). */
static void o_fn_805ED5A0(CPUState* c, u32 len) {
    u32 r4;
    do {
        r4 = c->hid2;                                   /* mfhid2 r4                 @0x805ED5A0 */
        r4 = (r4 >> 24) & 0x0Fu;                        /* rlwinm r4, r4, 8, 28, 31  @0x805ED5A4 */
    } while ((s32)r4 > (s32)len);                       /* cmpw r4, len ; bgt        @0x805ED5A8 */
}

/* ---- void fn_805ED400(void* dest, void* src, u32 blocks)   retail 0x805ED400, 9 instructions ----
 * and  ---- void fn_805ED430(...)                           retail 0x805ED430, 9 instructions ----
 * AP-FV. Two SPR writes each and nothing else. The model keeps them in two statics of its own
 * because `cpu.c` has NO DMA register at all (`mtdmau`/`mtdmal` render as
 * `ppc_fallback_instruction`, chunk `:16371`), so the comparison is between two transcriptions of
 * ONE rendering - the AP-FR `dcbz` situation, stated so it is not mistaken for a model.
 *
 * THE TWO `rlwinm`s ARE THE RENDERER'S, not a fold: `rlwinm rA,rS,SH,MB,ME` is
 * `rotl32(v,SH) & mask` with the mask counting MB..ME **from the MSB** (trap (TTT)), and each mask
 * below is the one the chunk emits for that word (`:16351`, `:16358`).
 *
 * **AP-GC MODELLED THE ENGINE HERE, AND CORRECTED WHAT EACH WORD HOLDS.** `DMA_U` is the
 * MAIN-MEMORY address masked to 27 bits (the physical space) and `DMA_L` is the LOCKED-CACHE
 * address plus the count's low two bits, the enable and the direction - so `fn_805ED400` LOADS
 * (main memory -> locked cache, nibble 0x12) and `fn_805ED430` STORES (0x02). The three readings
 * that settle it are on `port/code/cache.c`'s copy of the note; the decisive one is the CALL SITE,
 * which passes `base[i]` = 0xE0001800-based as the FIRST argument and the RAM cursor as the
 * SECOND, while the body masks the SECOND. The pair of implementations agreed on the inverted
 * labels for seven batches because nothing moved bytes (trap (UUU)).
 *
 * THIS IS THE PLATFORM MODEL ON THE ORACLE'S SIDE, mirroring `tls_platform_set_dma_l` exactly: the
 * write to L runs the engine, synchronously, and drains `HID2[DMAQL]` because a synchronous engine
 * leaves the queue empty. It lives INSIDE the two bodies because they are where this model's
 * register writes happen - `o_fn_805ED460` calls `o_fn_805ED400`, exactly as the tree's body does,
 * so the focus kinds reach the transfer through the same nine instructions the guest does. */
static u32 s_o_dma_u;
static u32 s_o_dma_l;
static unsigned s_o_dma_transfers;

static u32 o_rotl32(u32 value, u32 sh) {
    sh &= 31u;
    return sh ? ((value << sh) | (value >> (32u - sh))) : value;
}

/* the decode, from the two published words - the oracle's OWN, so a decode that disagrees with the
 * port's is a differing line rather than a shared assumption. AP-GC: `blocks` 0 IS 128. */
#define O_DMA_L_START 0x00000002u
#define O_DMA_L_LOAD  0x00000010u

static u32 o_dma_blocks(void) {
    u32 b = ((s_o_dma_u & 0x0000001Fu) << 2) | ((s_o_dma_l & 0x0000000Cu) >> 2);
    return b ? b : 128u;
}

/* THE ENGINE: `blocks` 32-byte blocks between the main-memory physical address in U (reconstructed
 * as KSEG0) and the locked-cache address in L, in the direction L's bit 4 names. Word-wise through
 * the runner's own accessors, which is what makes the locked-cache side land in `s_o_locked` and
 * the main-memory side in MEM1. */
static void o_dma_run(CPUState* c, u32 lc, u32 mem, u32 blocks, int load) {
    u32 bytes, i;
    if (blocks == 0u)
        blocks = 128u;
    bytes = blocks * 32u;
    if (load) {
        for (i = 0; i < bytes; i += 4u)
            mem_write32(c, lc + i, mem_read32(c, mem + i));
    } else {
        for (i = 0; i < bytes; i += 4u)
            mem_write32(c, mem + i, mem_read32(c, lc + i));
    }
    c->hid2 &= ~0x0F000000u;                        /* HID2[DMAQL] - the queue drained */
    ++s_o_dma_transfers;
}

/* `l` was just written: if the enable is in it, the engine runs (the trigger is FORCED to be the L
 * write because U carries only five of the count's seven bits). */
static void o_dma_l_written(CPUState* c) {
    u32 blocks, lc, mem;
    if ((s_o_dma_l & O_DMA_L_START) == 0u)
        return;
    blocks = o_dma_blocks();
    lc = s_o_dma_l & ~0x0000001Fu;
    mem = 0x80000000u | (s_o_dma_u & 0x1FFFFFE0u);
    o_dma_run(c, lc, mem, blocks, (s_o_dma_l & O_DMA_L_LOAD) ? 1 : 0);
}

static void o_fn_805ED400(CPUState* c, u32 dest, u32 src, u32 blocks) {
    u32 r6, r4;
    r6 = o_rotl32(blocks, 30u) & 0x0000001Fu;       /* rlwinm r6, r5, 30, 27, 31  @0x805ED400 */
    r4 = src & 0x1FFFFFFFu;                         /* rlwinm r4, r4, 0, 3, 31    @0x805ED404 */
    r6 = r6 | r4;                                   /* or     r6, r6, r4          @0x805ED408 */
    s_o_dma_u = r6;                                 /* mtdmau r6                  @0x805ED40C */
    r6 = o_rotl32(blocks, 2u) & 0x0000000Cu;        /* rlwinm r6, r5, 2, 28, 29   @0x805ED410 */
    r6 = r6 | dest;                                 /* or     r6, r6, r3          @0x805ED414 */
    r6 = r6 | 0x12u;                                /* ori    r6, r6, 0x12        @0x805ED418 */
    s_o_dma_l = r6;                                 /* mtdmal r6                  @0x805ED41C */
    o_dma_l_written(c);                             /* AP-GC: the engine                */
}

static void o_fn_805ED430(CPUState* c, u32 dest, u32 src, u32 blocks) {
    u32 r6, r3;
    r6 = o_rotl32(blocks, 30u) & 0x0000001Fu;       /* rlwinm r6, r5, 30, 27, 31  @0x805ED430 */
    r3 = dest & 0x1FFFFFFFu;                        /* rlwinm r3, r3, 0, 3, 31    @0x805ED434 */
    r6 = r6 | r3;                                   /* or     r6, r6, r3          @0x805ED438 */
    s_o_dma_u = r6;                                 /* mtdmau r6                  @0x805ED43C */
    r6 = o_rotl32(blocks, 2u) & 0x0000000Cu;        /* rlwinm r6, r5, 2, 28, 29   @0x805ED440 */
    r6 = r6 | src;                                  /* or     r6, r6, r4          @0x805ED444 */
    r6 = r6 | 0x02u;                                /* ori    r6, r6, 0x02        @0x805ED448 */
    s_o_dma_l = r6;                                 /* mtdmal r6                  @0x805ED44C */
    o_dma_l_written(c);                             /* AP-GC: the engine                */
}

/* ---- the driver ------------------------------------------------------------------------------ */
static void store_word(u32 addr, u32 bits) { mem_write32(&s_cpu, addr, bits); }static u32 load_word(u32 addr) { return mem_read32(&s_cpu, addr); }


static u32 bits_of_f32(float v) {
    u32 bits;
    __builtin_memcpy(&bits, &v, 4);
    return bits;
}

/* =============================================================================================
 * 5c.46 AP-FB (BATCH 1): the SEVEN INTEGER / POINTER LEAVES, a second time.
 *
 * The FP five above are checked against cpu.c's `ppc_ps_*`/`ppc_f*` models, because those are
 * MODELLED operations with no host equivalent. These seven are not: their instructions are loads,
 * stores and integer tests, so cpu.c's own model of them is `mem_read32`/`mem_write32` plus a C
 * comparison - and the second reading here is therefore the CHUNK's rendering, transcribed
 * instruction by instruction with explicit register numbers (`gpr[4] = 0x807CA2D8` for a
 * `lis`/`addi` pair, `gpr[0] = mem_read32(...)` for a `lwz`, `mem_write32` for an `stw`). The
 * evidence is not "two different FP models agree" but "two independent transcriptions of the same
 * instruction list, driven by one shared case generator over the same guest memory, produce the
 * same words" - which is the same instrument `port/native/fn_*.c` gives the runner, applied to a
 * second implementation. It is stated this way because the claim must match the instrument.
 *
 * Both sides take the GLOBALS' addresses from the decomp's own `lbl_<ADDR>` names; the port takes
 * them BY SYMBOL (so the data layer's placement is exercised) and this side writes them as
 * literals, so a misplacement fails the comparison.
 * ============================================================================================= */

/* ---- void fn_800A08E0(void* obj) -------------------------------------------------------------- */
static void o_fn_800A08E0(CPUState* c, u32 obj) {
    static const u32 off[10] = { 0x04u, 0x08u, 0x0cu, 0x10u, 0x14u,
                                 0x18u, 0x1cu, 0x20u, 0x24u, 0x28u };
    int i;
    o_lfs(c, 1, 0x80880C98u);                       /* lfs  f1, -30984(r2)  = 0.0 */
    c->gpr[0] = 0u;                                 /* li   r0, 0               */
    o_lfs(c, 0, 0x80880C9Cu);                       /* lfs  f0, -30980(r2)  = 1.0 */
    mem_write32(c, obj + 0x00u, c->gpr[0]);         /* stw  r0, 0(r3)           */
    for (i = 0; i < 10; ++i)                        /* stfs f1 x7, then f0 x3   */
        mem_write32(c, obj + off[i], bits_of_f32((float)c->fpr[i < 7 ? 1 : 0]));
}

/* ---- void fn_805E09A0(u32 value) -------------------------------------------------------------- */
static void o_fn_805E09A0(CPUState* c) {
    c->gpr[4] = 0x807CA2D8u;                        /* lis/addi lbl_807CA2D8@ha/@l */
    mem_write32(c, c->gpr[4] + 0x00u, c->gpr[3]);   /* stw  r3, 0(r4)              */
}

/* ---- u32 fn_806D4030(u32* out) ---------------------------------------------------------------- */
static u32 o_fn_806D4030(CPUState* c, u32 out) {
    c->gpr[4] = 0x807C2710u;                        /* lis/addi lbl_807C2710@ha/@l */
    c->gpr[0] = mem_read32(c, c->gpr[4] + 0x6cu);   /* lwz  r0, 0x6c(r4)           */
    mem_write32(c, out, c->gpr[0]);                 /* stw  r0, 0x0(r3)            */
    c->gpr[3] = mem_read32(c, c->gpr[4] + 0x68u);   /* lwz  r3, 0x68(r4)           */
    return c->gpr[3];
}

/* ---- f32 fn_805B6934(void) -------------------------------------------------------------------- */
static f32 o_fn_805B6934(CPUState* c) {
    c->gpr[3] = 0x807C9AA0u;                        /* lis/addi lbl_807C9AA0@ha/@l */
    c->gpr[0] = mem_read32(c, c->gpr[3] + 0xa0u);   /* lwz  r0, 0xa0(r3)           */
    if ((s32)c->gpr[0] == 0) {                      /* cmpwi r0, 0 ; beq ...       */
        o_lfs(c, 1, 0x808883DCu);                   /* lfs  f1, lbl_808883DC       */
        return (f32)c->fpr[1];
    }
    o_lfs(c, 1, c->gpr[3] + 0x4cu);                 /* lfs  f1, 0x4c(r3)           */
    return (f32)c->fpr[1];
}

/* ---- u32 fn_805B6958(void) -------------------------------------------------------------------- */
static u32 o_fn_805B6958(CPUState* c) {
    c->gpr[3] = 0x807C9AA0u;                        /* lis/addi lbl_807C9AA0@ha/@l */
    c->gpr[0] = mem_read32(c, c->gpr[3] + 0xa0u);   /* lwz  r0, 0xa0(r3)           */
    if ((s32)c->gpr[0] == 0) {                      /* cmpwi r0, 0 ; beq ...       */
        c->gpr[3] = 0u;                             /* li   r3, 0                  */
        return c->gpr[3];
    }
    c->gpr[3] = mem_read32(c, c->gpr[3] + 0x50u);   /* lwz  r3, 0x50(r3)           */
    return c->gpr[3];
}

/* ---- void atn_LoadHandle_constructor(void* self) ---------------------------------------------- */
static void o_atn_LoadHandle_constructor(CPUState* c, u32 obj) {
    c->gpr[4] = 0x8078FD70u;                        /* lis/addi lbl_8078FD70@ha/@l */
    c->gpr[0] = 0u;                                 /* li   r0, 0x0                */
    mem_write32(c, obj + 0x0u, c->gpr[4]);          /* stw  r4, 0x0(r3)            */
    mem_write32(c, obj + 0x4u, c->gpr[0]);          /* stw  r0, 0x4(r3)            */
}

/* ---- u32 atn_LoadHandle_getData(const void* self) ---------------------------------------------- */
static u32 o_atn_LoadHandle_getData(CPUState* c, u32 obj) {
    c->gpr[3] = mem_read32(c, obj + 0x4u);          /* lwz    r3, 0x4(r3)          */
    if ((s32)c->gpr[3] == 0) {                      /* cmpwi  r3, 0x0 ; beq ...    */
        c->gpr[3] = 0u;                             /* li     r3, 0x0              */
        return c->gpr[3];
    }
    c->gpr[3] = mem_read32(c, c->gpr[3] + 0x48u);   /* lwz    r3, 0x48(r3)         */
    return c->gpr[3];
}

/* =============================================================================================
 * AP-FD: THE FIRST NON-LEAF, MODELLED AS THE INSTRUCTION LIST IT IS.
 *
 * `town_updateInteractionPoints`'s calls are the thing to prove, so this side does not call a C
 * function: it performs exactly what the retail text does, with the RETAIL REGISTER NUMBERS
 * (`c->gpr[28]` is r28, `c->gpr[12]` is the vtable slot r12 that `mtctr` loads), and the `bctrl` is
 * `tls_case_guest_stub()` - the same stub the port reaches through `tls_guest_call`'s resolver, so
 * both sides record the same call log through the same recorder.
 *
 * The seven blocks are written out in the order the retail text has them (0x38, 0xc8, 0x138,
 * 0x198, 0x150, 0x168, 0x180 - NOT ascending) and each block's addresses are the retail ones.
 * ============================================================================================= */

/* ---- void field_initContext(void* self) -------------------------------------------------------- */
static void o_field_initContext(CPUState* c, u32 obj) {
    c->gpr[4] = 0x807785D8u;                        /* lis/addi lbl_807785D8@ha/@l */
    c->gpr[0] = 0u;                                 /* li   r0, 0x0                */
    mem_write32(c, obj + 0x00u, c->gpr[4]);         /* stw r4, 0x00(r3)            */
    mem_write32(c, obj + 0x04u, c->gpr[0]);         /* stw r0, 0x04(r3)            */
    mem_write32(c, obj + 0x08u, c->gpr[0]);         /* stw r0, 0x08(r3)            */
    mem_write32(c, obj + 0x0cu, c->gpr[0]);         /* stw r0, 0x0c(r3)            */
    mem_write32(c, obj + 0x10u, c->gpr[0]);         /* stw r0, 0x10(r3)            */
    mem_write32(c, obj + 0x14u, c->gpr[0]);         /* stw r0, 0x14(r3)            */
}

/* ---- void town_updateInteractionPoints(void* self, u32 id) ------------------------------------- */
static void o_town_updateInteractionPoints(CPUState* c, u32 self, u32 id) {
    u32* g = c->gpr;

    g[28] = self;                                   /* or   r28, r3, r3   @0x80083AF8 */
    g[29] = id;                                     /* or   r29, r4, r4   @0x80083AF0 */
    if (g[4] == 0u)                                 /* cmpwi r4, 0x0      @0x80083ADC */
        goto lbl_DF0;                               /* beq  -> 0x80083DF0 */
    g[0] = mem_read32(c, g[3] + 0x1b0u);            /* lwz  r0, 432(r3)   @0x80083B00 */
    if (g[0] == 0u)                                 /* cmpwi r0, 0x0      @0x80083B04 */
        goto lbl_868;
    g[30] = g[3] + 0x1b4u;                          /* addi r30, r3, 436  @0x80083B0C */
    goto lbl_86C;
lbl_868:
    g[30] = 0u;                                     /* li   r30, 0x0      @0x80083B14 */
lbl_86C:
    if (g[30] == 0u)                                /* cmpwi r30, 0x0     @0x80083B18 */
        goto lbl_87C;
    /* `bl OSLockMutex` (0x805F3130) - never reached by the comparison cases, which keep the
     * mutex pointer zero; recorded as the event it is so the model states the call. */
    (void)tls_case_guest_stub(0x805F3130u, g[30], g[4], 0u, 0u, 0u);

    /* ---- region 0x38 : 0x80083B28 -> 0x80083B68, next 0x80083B8C ---- */
lbl_87C:
    g[12] = mem_read32(c, g[28] + 0x38u);           /* lwz  r12, 56(r28)  @0x80083B28 */
    g[3] = g[28] + 0x38u;                           /* addi r3, r28, 56   @0x80083B2C */
    g[31] = 0u;                                     /* li   r31, 0x0      @0x80083B30 */
    g[12] = mem_read32(c, g[12] + 0x18u);           /* lwz  r12, 24(r12)  @0x80083B34 */
    g[3] = tls_case_guest_stub(g[12], g[3], g[4], 0u, 0u, 0u);  /* mtctr ; bctrl      @0x80083B38 */
    if (g[29] < g[3]) goto lbl_B68;                 /* cmplw ; blt        @0x80083B40 */
    g[12] = mem_read32(c, g[28] + 0x38u);           /* lwz  r12, 56(r28)  @0x80083B48 */
    g[3] = g[28] + 0x38u;                           /* addi r3, r28, 56   @0x80083B4C */
    g[12] = mem_read32(c, g[12] + 0x14u);           /* lwz  r12, 20(r12)  @0x80083B50 */
    g[3] = tls_case_guest_stub(g[12], g[3], g[4], 0u, 0u, 0u);  /* mtctr ; bctrl      @0x80083B54 */
    if (g[29] > g[3]) goto lbl_B68;                 /* cmplw ; bgt        @0x80083B5C */
    g[31] = 1u;                                     /* li   r31, 0x1      @0x80083B64 */
lbl_B68:
    if (g[31] == 0u) goto lbl_B8C;                  /* cmpwi ; beq        @0x80083B68 */
    g[12] = mem_read32(c, g[28] + 0x38u);           /* lwz  r12, 56(r28)  @0x80083B70 */
    g[3] = g[28] + 0x38u;                           /* addi r3, r28, 56   @0x80083B74 */
    g[4] = g[29];                                   /* or   r4, r29, r29  @0x80083B78 */
    g[12] = mem_read32(c, g[12] + 0x10u);           /* lwz  r12, 16(r12)  @0x80083B7C */
    g[3] = tls_case_guest_stub(g[12], g[3], g[4], 0u, 0u, 0u);  /* mtctr ; bctrl      @0x80083B80 */
    goto lbl_DE0;                                   /* b 0x80083DE0       @0x80083B88 */

    /* ---- region 0xc8 : 0x80083B8C -> 0x80083BCC, next 0x80083BF0 ---- */
lbl_B8C:
    g[12] = mem_read32(c, g[28] + 0xc8u);           /* lwz  r12, 200(r28) @0x80083B8C */
    g[3] = g[28] + 0xc8u;
    g[31] = 0u;
    g[12] = mem_read32(c, g[12] + 0x18u);
    g[3] = tls_case_guest_stub(g[12], g[3], g[4], 0u, 0u, 0u);
    if (g[29] < g[3]) goto lbl_BCC;
    g[12] = mem_read32(c, g[28] + 0xc8u);
    g[3] = g[28] + 0xc8u;
    g[12] = mem_read32(c, g[12] + 0x14u);
    g[3] = tls_case_guest_stub(g[12], g[3], g[4], 0u, 0u, 0u);
    if (g[29] > g[3]) goto lbl_BCC;
    g[31] = 1u;
lbl_BCC:
    if (g[31] == 0u) goto lbl_BF0;
    g[12] = mem_read32(c, g[28] + 0xc8u);
    g[3] = g[28] + 0xc8u;
    g[4] = g[29];
    g[12] = mem_read32(c, g[12] + 0x10u);
    g[3] = tls_case_guest_stub(g[12], g[3], g[4], 0u, 0u, 0u);
    goto lbl_DE0;

    /* ---- region 0x138 : 0x80083BF0 -> 0x80083C30, next 0x80083C54 ---- */
lbl_BF0:
    g[12] = mem_read32(c, g[28] + 0x138u);          /* lwz  r12, 312(r28) @0x80083BF0 */
    g[3] = g[28] + 0x138u;
    g[31] = 0u;
    g[12] = mem_read32(c, g[12] + 0x18u);
    g[3] = tls_case_guest_stub(g[12], g[3], g[4], 0u, 0u, 0u);
    if (g[29] < g[3]) goto lbl_C30;
    g[12] = mem_read32(c, g[28] + 0x138u);
    g[3] = g[28] + 0x138u;
    g[12] = mem_read32(c, g[12] + 0x14u);
    g[3] = tls_case_guest_stub(g[12], g[3], g[4], 0u, 0u, 0u);
    if (g[29] > g[3]) goto lbl_C30;
    g[31] = 1u;
lbl_C30:
    if (g[31] == 0u) goto lbl_C54;
    g[12] = mem_read32(c, g[28] + 0x138u);
    g[3] = g[28] + 0x138u;
    g[4] = g[29];
    g[12] = mem_read32(c, g[12] + 0x10u);
    g[3] = tls_case_guest_stub(g[12], g[3], g[4], 0u, 0u, 0u);
    goto lbl_DE0;

    /* ---- region 0x198 : 0x80083C54 -> 0x80083C94, next 0x80083CB8 ---- */
lbl_C54:
    g[12] = mem_read32(c, g[28] + 0x198u);          /* lwz  r12, 408(r28) @0x80083C54 */
    g[3] = g[28] + 0x198u;
    g[31] = 0u;
    g[12] = mem_read32(c, g[12] + 0x18u);
    g[3] = tls_case_guest_stub(g[12], g[3], g[4], 0u, 0u, 0u);
    if (g[29] < g[3]) goto lbl_C94;
    g[12] = mem_read32(c, g[28] + 0x198u);
    g[3] = g[28] + 0x198u;
    g[12] = mem_read32(c, g[12] + 0x14u);
    g[3] = tls_case_guest_stub(g[12], g[3], g[4], 0u, 0u, 0u);
    if (g[29] > g[3]) goto lbl_C94;
    g[31] = 1u;
lbl_C94:
    if (g[31] == 0u) goto lbl_CB8;
    g[12] = mem_read32(c, g[28] + 0x198u);
    g[3] = g[28] + 0x198u;
    g[4] = g[29];
    g[12] = mem_read32(c, g[12] + 0x10u);
    g[3] = tls_case_guest_stub(g[12], g[3], g[4], 0u, 0u, 0u);
    goto lbl_DE0;

    /* ---- region 0x150 : 0x80083CB8 -> 0x80083CF8, next 0x80083D1C ---- */
lbl_CB8:
    g[12] = mem_read32(c, g[28] + 0x150u);          /* lwz  r12, 336(r28) @0x80083CB8 */
    g[3] = g[28] + 0x150u;
    g[31] = 0u;
    g[12] = mem_read32(c, g[12] + 0x18u);
    g[3] = tls_case_guest_stub(g[12], g[3], g[4], 0u, 0u, 0u);
    if (g[29] < g[3]) goto lbl_CF8;
    g[12] = mem_read32(c, g[28] + 0x150u);
    g[3] = g[28] + 0x150u;
    g[12] = mem_read32(c, g[12] + 0x14u);
    g[3] = tls_case_guest_stub(g[12], g[3], g[4], 0u, 0u, 0u);
    if (g[29] > g[3]) goto lbl_CF8;
    g[31] = 1u;
lbl_CF8:
    if (g[31] == 0u) goto lbl_D1C;
    g[12] = mem_read32(c, g[28] + 0x150u);
    g[3] = g[28] + 0x150u;
    g[4] = g[29];
    g[12] = mem_read32(c, g[12] + 0x10u);
    g[3] = tls_case_guest_stub(g[12], g[3], g[4], 0u, 0u, 0u);
    goto lbl_DE0;

    /* ---- region 0x168 : 0x80083D1C -> 0x80083D5C, next 0x80083D80 ---- */
lbl_D1C:
    g[12] = mem_read32(c, g[28] + 0x168u);          /* lwz  r12, 360(r28) @0x80083D1C */
    g[3] = g[28] + 0x168u;
    g[31] = 0u;
    g[12] = mem_read32(c, g[12] + 0x18u);
    g[3] = tls_case_guest_stub(g[12], g[3], g[4], 0u, 0u, 0u);
    if (g[29] < g[3]) goto lbl_D5C;
    g[12] = mem_read32(c, g[28] + 0x168u);
    g[3] = g[28] + 0x168u;
    g[12] = mem_read32(c, g[12] + 0x14u);
    g[3] = tls_case_guest_stub(g[12], g[3], g[4], 0u, 0u, 0u);
    if (g[29] > g[3]) goto lbl_D5C;
    g[31] = 1u;
lbl_D5C:
    if (g[31] == 0u) goto lbl_D80;
    g[12] = mem_read32(c, g[28] + 0x168u);
    g[3] = g[28] + 0x168u;
    g[4] = g[29];
    g[12] = mem_read32(c, g[12] + 0x10u);
    g[3] = tls_case_guest_stub(g[12], g[3], g[4], 0u, 0u, 0u);
    goto lbl_DE0;

    /* ---- region 0x180 : 0x80083D80 -> 0x80083DC0, FALLS THROUGH ---- */
lbl_D80:
    g[12] = mem_read32(c, g[28] + 0x180u);          /* lwz  r12, 384(r28) @0x80083D80 */
    g[3] = g[28] + 0x180u;
    g[31] = 0u;
    g[12] = mem_read32(c, g[12] + 0x18u);
    g[3] = tls_case_guest_stub(g[12], g[3], g[4], 0u, 0u, 0u);
    if (g[29] < g[3]) goto lbl_DC0;
    g[12] = mem_read32(c, g[28] + 0x180u);
    g[3] = g[28] + 0x180u;
    g[12] = mem_read32(c, g[12] + 0x14u);
    g[3] = tls_case_guest_stub(g[12], g[3], g[4], 0u, 0u, 0u);
    if (g[29] > g[3]) goto lbl_DC0;
    g[31] = 1u;
lbl_DC0:
    if (g[31] == 0u) goto lbl_DE0;
    g[12] = mem_read32(c, g[28] + 0x180u);
    g[3] = g[28] + 0x180u;
    g[4] = g[29];
    g[12] = mem_read32(c, g[12] + 0x10u);
    g[3] = tls_case_guest_stub(g[12], g[3], g[4], 0u, 0u, 0u);  /* falls through      @0x80083DDC */
lbl_DE0:
    if (g[30] == 0u) goto lbl_DF0;                  /* cmpwi r30, 0x0     @0x80083DE0 */
    (void)tls_case_guest_stub(0x805F3210u, g[30], g[4], 0u, 0u, 0u);  /* bl OSUnlockMutex */
lbl_DF0:
    return;
}

/* =============================================================================================
 * AP-FN: THE FIELD CONTEXT'S ALLOCATOR, MODELLED - `fn_800832AC`, 218 instructions.
 *
 * Same discipline as the town dispatch above: RETAIL REGISTER NUMBERS, one statement per
 * instruction, the `bctrl` is the shared stub, and the `bl OSLockMutex`/`OSUnlockMutex` are the
 * stub's recorded events. Two things are modelled that the port does not need to:
 *
 *   - THE PROLOGUE IS MODELLED (`stmw r25, 0x14(r1)` / `lmw r25, 0x14(r1)`), because the body writes
 *     r25..r31 and a model that leaves them changed is AP-FH trap (a);
 *   - the guest FRAME (r1) is not reconstructed - the save slots are C locals.
 *
 * THE ORDER OF THE ARMS IS THE SUBJECT: 0xd/0xe are single-container shortcuts, the mode word is
 * loaded ONCE at 0x80083340 and compared twice (r3 == 0 and, at 0x80083454, r3 == 1), the class-9 arm
 * at 0x800834BC is unconditional, and the last two arms walk 0x138/0x150/0x168 (mode 0) or
 * 0x150/0x168 (mode != 0) stopping at the first non-zero.            */
static void o_alloc_dispatch(CPUState* c, u32* g, u32 off) {
    g[12] = mem_read32(c, g[29] + off);                    /* lwz r12, off(r29)             */
    g[7] = 0x807320F4u;                                    /* lis/addi lbl_807320F4@ha/@l   */
    g[3] = g[29] + off;                                    /* addi r3, r29, off             */
    g[4] = g[30];                                          /* mr r4, r30                    */
    g[12] = mem_read32(c, g[12] + 0xcu);                   /* lwz r12, 0xc(r12)             */
    g[5] = g[31];                                          /* mr r5, r31                    */
    g[6] = g[25];                                          /* mr r6, r25                    */
    g[3] = tls_case_guest_stub(g[12], g[3], g[4], g[5], g[6], g[7]);   /* mtctr ; bctrl     */
}

static u32 o_fn_800832AC(CPUState* c, u32 self, u32 request, u32 arg3, u32 kind) {
    u32 save[7];                                    /* stmw r25, 0x14(r1) - r25..r31 */
    u32* g = c->gpr;
    u32 i;

    for (i = 0; i < 7u; ++i)
        save[i] = g[25 + i];
    g[29] = self;                                   /* or r29, r3, r3    @0x800832BC */
    g[30] = request;                                /* or r30, r4, r4    @0x800832C0 */
    g[31] = arg3;                                   /* or r31, r5, r5    @0x800832C4 */
    g[25] = kind;                                   /* or r25, r6, r6    @0x800832C8 */
    g[0] = mem_read32(c, g[29] + 0x1b0u);           /* lwz r0, 432(r29)  @0x800832CC */
    if (g[0] == 0u)                                 /* cmpwi r0, 0       @0x800832D0 */
        g[27] = 0u;                                 /* li r27, 0         @0x800832E0 */
    else
        g[27] = g[29] + 0x1b4u;                     /* addi r27, r3, 436 @0x800832D8 */
    if (g[27] != 0u) {                              /* cmpwi r27, 0      @0x800832E4 */
        g[3] = g[27];
        (void)tls_case_guest_stub(0x805F3130u, g[3], g[4], 0u, 0u, 0u);  /* bl OSLockMutex */
    }

    /* ---- kind 0xd: the +0x168 container, unconditionally ------------------------------------ */
    if (g[25] == 0xdu) {                            /* cmpwi r25, 13     @0x800832F4 */
        o_alloc_dispatch(c, g, 0x168u);
        g[28] = g[3];                               /* or r28, r3, r3    @0x80083328 */
        if (g[27] != 0u) {                          /* cmpwi r27, 0      @0x80083324 */
            g[3] = g[27];
            (void)tls_case_guest_stub(0x805F3210u, g[3], g[4], 0u, 0u, 0u);
        }
        g[3] = g[28];                               /* mr r3, r28        @0x8008333C */
        goto done;
    }
    /* ---- kind 0xe: the +0x180 container, unconditionally ------------------------------------ */
    if (g[25] == 0xeu) {                            /* cmpwi r25, 14     @0x80083340 */
        o_alloc_dispatch(c, g, 0x180u);
        g[26] = g[3];                               /* or r26, r3, r3    @0x80083370 */
        if (g[27] != 0u) {                          /* cmpwi r27, 0      @0x80083374 */
            g[3] = g[27];
            (void)tls_case_guest_stub(0x805F3210u, g[3], g[4], 0u, 0u, 0u);
        }
        g[3] = g[26];                               /* mr r3, r26        @0x80083388 */
        goto done;
    }

    /* ---- the mode word is loaded ONCE here, and BOTH test arms compare THIS register --------- */
    g[3] = mem_read32(c, g[29] + 0x0u);             /* lwz r3, 0(r29)    @0x8008338C */
    if (g[3] != 0u) goto lbl_3454;                  /* cmpwi ; bne       @0x80083390 */
    if ((u32)g[30] > 0x60u) goto lbl_34BC;          /* cmplwi r30, 96    @0x80083398 */
    g[0] = mem_read32(c, g[29] + 0x3cu);            /* lwz r0, 60(r29)   @0x800833A0 */
    if (g[0] == 0u) goto lbl_34BC;                  /* cmpwi ; beq       @0x800833A4 */
    o_alloc_dispatch(c, g, 0x38u);
    g[26] = g[3];                                   /* or r26, r3, r3    @0x800833CC */
    if (g[3] != 0u) {                               /* cmpwi r3, 0       @0x800833C8 */
        if (g[27] != 0u) {
            g[3] = g[27];
            (void)tls_case_guest_stub(0x805F3210u, g[3], g[4], 0u, 0u, 0u);
        }
        g[3] = g[26];
        goto done;
    }
    if ((u32)g[30] > 0x40u) goto lbl_34BC;          /* cmplwi r30, 64    @0x800833E4 */
    g[0] = mem_read32(c, g[29] + 0xccu);            /* lwz r0, 204(r29)  @0x800833EC */
    if (g[0] == 0u) goto lbl_34BC;                  /* cmpwi ; beq       @0x800833F0 */
    o_alloc_dispatch(c, g, 0xc8u);
    g[26] = g[3];                                   /* or r26, r3, r3    @0x80083418 */
    if (g[3] != 0u) {                               /* cmpwi r3, 0       @0x80083414 */
        if (g[27] != 0u) {
            g[3] = g[27];
            (void)tls_case_guest_stub(0x805F3210u, g[3], g[4], 0u, 0u, 0u);
        }
        g[3] = g[26];
        goto done;
    }
    goto lbl_34BC;                                  /* b 0x800834BC      @0x8008342C */

lbl_3454:                                           /* cmpwi r3, 1       @0x80083454 */
    if (g[3] != 1u) goto lbl_34BC;                  /* bne               @0x80083458 */
    if ((u32)g[30] > 0x40u) goto lbl_34BC;          /* cmplwi r30, 64    @0x8008345C */
    g[0] = mem_read32(c, g[29] + 0xccu);            /* lwz r0, 204(r29)  @0x80083464 */
    if (g[0] == 0u) goto lbl_34BC;                  /* cmpwi ; beq       @0x80083468 */
    o_alloc_dispatch(c, g, 0xc8u);
    g[26] = g[3];                                   /* or r26, r3, r3    @0x80083490 */
    if (g[3] == 0u) goto lbl_34BC;                  /* cmpwi r3, 0 ; beq @0x8008348C */
    if (g[27] != 0u) {
        g[3] = g[27];
        (void)tls_case_guest_stub(0x805F3210u, g[3], g[4], 0u, 0u, 0u);
    }
    g[3] = g[26];
    goto done;

lbl_34BC:                                           /* cmpwi r25, 9      @0x800834BC */
    if (g[25] == 0x9u) {
        o_alloc_dispatch(c, g, 0x198u);
        g[26] = g[3];                               /* mr r26, r3        @0x800834EC */
        goto lbl_35e4;
    }
    g[0] = mem_read32(c, g[29] + 0x0u);             /* lwz r0, 0(r29)    @0x800834C4 */
    if (g[0] != 0u) goto lbl_3538;                  /* cmpwi ; bne       @0x800834C8 */
    o_alloc_dispatch(c, g, 0x138u);
    g[26] = g[3];                                   /* or r26, r3, r3    @0x800834FC */
    if (g[3] != 0u) goto lbl_35e4;                  /* cmpwi ; bne       @0x800834F8 */
    o_alloc_dispatch(c, g, 0x150u);
    g[26] = g[3];                                   /* or r26, r3, r3    @0x80083528 */
    if (g[3] != 0u) goto lbl_35e4;                  /* cmpwi ; bne       @0x80083524 */
    o_alloc_dispatch(c, g, 0x168u);
    g[26] = g[3];                                   /* mr r26, r3        @0x80083554 */
    goto lbl_35e4;

lbl_3538:                                           /* the mode != 0 order: 0x150, 0x168 ------- */
    o_alloc_dispatch(c, g, 0x150u);
    g[26] = g[3];                                   /* or r26, r3, r3    @0x8008355C */
    if (g[3] != 0u) goto lbl_35e4;                  /* cmpwi ; bne       @0x80083558 */
    o_alloc_dispatch(c, g, 0x168u);
    g[26] = g[3];                                   /* mr r26, r3        @0x80083588 */

lbl_35e4:                                           /* cmpwi r27, 0      @0x800835E4 */
    if (g[27] != 0u) {
        g[3] = g[27];
        (void)tls_case_guest_stub(0x805F3210u, g[3], g[4], 0u, 0u, 0u);
    }
    g[3] = g[26];                                   /* mr r3, r26        @0x800835FC */

done:
    for (i = 0; i < 7u; ++i)                        /* lmw r25, 0x14(r1) */
        g[25 + i] = save[i];
    return g[3];
}

/* =============================================================================================
 * AP-FE: THE SHARED DEPENDENCY LAYER, MODELLED.
 *
 * `str_findChar` is a CRC-32 over a NUL-terminated string, MSB-first, polynomial 0x04C11DB7, and it
 * reads a 256-entry table from the guest image at `lbl_807348A0`. This side therefore needs the
 * table too - and the table's provenance is the interesting part, so it is DERIVED here from the
 * polynomial rather than copied out of the image. That makes the comparison do two jobs at once:
 * the port reads the IMAGE's table and this side computes the textbook one, so a wrong table, a
 * wrong index mask or a wrong shift direction each turns a hit case into a miss. (The same table is
 * what `code_cases.h`'s bitwise `tls_case_crc` uses to decide which element SHOULD match, so the
 * image, this derivation and the expected id are three independent statements.)
 *
 * `strlen` is the HOST's, which is the substitution `port/code/strings.c` argues for and prices:
 * the guest's is a 4-instruction byte loop at retail 0x8069533C, and both sides call the same host
 * function, so this comparison cannot prove it - the retail text is the evidence.
 * ============================================================================================= */
/* The guest's `strlen` (retail 0x8069533C, 28 bytes: `li r3,-1 ; { lbzu r0,1(r4) ; addi r3,r3,1 ;
 * cmpwi r0,0 ; bne }`). THIS SIDE MUST MODEL IT rather than call the host's, and the reason is the
 * one asymmetry between the two programs: `port/code/code_probe.c` maps MEM1 AT ITS GUEST ADDRESSES,
 * so a host `strlen` on 0x81702600 really reads guest bytes; this program keeps MEM1 in `s_ram` and
 * reaches it only through `mem_read8`, so a host `strlen` on a guest address is a wild pointer - the
 * first run of this batch died there, on case 14. The two are byte-identical loops; the port's use
 * of the host function is the substitution `port/code/strings.c` argues for and prices. */
static u32 o_strlen(CPUState* c, u32 s) {
    u32 n = 0u;
    while (mem_read8(c, s + n) != 0u)
        ++n;
    return n;
}

static void o_crc32_table_init(void) {
    unsigned int i, j, c;
    for (i = 0; i < 256u; ++i) {
        c = i << 24;
        for (j = 0; j < 8u; ++j)
            c = (c & 0x80000000u) ? ((c << 1) ^ 0x04C11DB7u) : (c << 1);
        mem_write32(&s_cpu, 0x807348A0u + 4u * i, c);
    }
}

/* One byte of the guest's step: `rlwinm r9,r0,8,24,31 ; extsb ; xor ; rlwinm (2,22,29) ; lwzx ;
 * rlwinm r0<<8,0,23 ; xor`. Kept as an inline so both loops below read like the retail text. */
static u32 o_crc_step(CPUState* c, u32 crc, u32 byte) {
    u32 idx = ((((crc >> 24) ^ (u32)(s32)(s8)(u8)byte) & 0xFFu) << 2);
    return ((crc << 8) & 0xFFFFFF00u) ^ mem_read32(c, 0x807348A0u + idx);
}

/* ---- u32 str_findChar(const void* s) --------------------------------------------------------- */
static u32 o_str_findChar(CPUState* c, u32 s) {
    u32* g = c->gpr;
    u32 len, i, crc, ctr, k;

    g[31] = s;                                  /* or   r31, r3, r3   @0x800DC6C4 */
    len = o_strlen(c, s);                       /* bl strlen          @0x800DC6D0 */
    g[3] = len;                                 /* bl strlen          @0x800DC6D0 */
    crc = 0xFFFFFFFFu;                          /* li   r0, -0x1      @0x800DC6D8 */
    i = 0u;                                     /* li   r5, 0x0       @0x800DC6DC */
    if (len == 0u)                              /* cmpwi r3, 0x0      @0x800DC6D4 */
        goto done;
    if (len <= 8u)                              /* cmplwi r3, 0x8     @0x800DC6E4 */
        goto tail;
    ctr = ((len - 8u) + 7u) >> 3;               /* addi r6,r7,7 ; srwi @0x800DC6F0 */
    if ((s32)(len - 8u) <= 0)                   /* cmplwi r7, 0x0     @0x800DC6FC */
        goto tail;
    while (ctr-- != 0u) {                       /* mtctr/bdnz         @0x800DC700 */
        for (k = 0; k < 8u; ++k)                /* 8x unrolled        @0x800DC704..814 */
            crc = o_crc_step(c, crc, mem_read8(c, s + i + k));
        i += 8u;                                /* addi r5, r5, 8     @0x800DC740 */
    }
tail:
    if (i >= len)                               /* cmplw r5, r3       @0x800DC82C */
        goto done;
    ctr = len - i;                              /* subf r4, r5, r3    @0x800DC81C */
    while (ctr-- != 0u) {                       /* mtctr/bdnz         @0x800DC828 */
        crc = o_crc_step(c, crc, mem_read8(c, s + i));   /* lbz r3,0(r6) @0x800DC834 */
        i += 1u;                                /* addi r6, r6, 1     @0x800DC840 */
    }
done:
    return crc ^ 0xFFFFFFFFu;                   /* li r3,-1 ; xor     @0x800DC85C */
}

/* ---- s32 atn_Model_findBoneIndex(void* model, u32 bone_id, int slot) -------------------------- */
static s32 o_atn_Model_findBoneIndex(CPUState* c, u32 model, u32 bone_id, u32 slot) {
    u32* g = c->gpr;
    u32 ptr, count, idx, elem, id;

    g[31] = slot;                               /* or   r31, r5, r5   @0x80092824 */
    g[30] = model;                              /* or   r30, r3, r3   @0x8009282C */
    g[3] = o_str_findChar(c, bone_id);          /* or r3,r4,r4 ; bl   @0x80092830 */
    g[4] = model + slot * 0x18u;                /* mulli ; add        @0x80092838 */
    ptr = mem_read32(c, g[4] + 0x16cu);         /* lwz r5, 364(r4)    @0x80092840 */
    if (ptr == 0u)                              /* cmpwi r5, 0x0      @0x80092844 */
        return -1;                              /* li   r6, -0x1      @0x8009284C */
    count = mem_read32(c, ptr + 0x44u);         /* lwz r0, 68(r5)     @0x80092854 */
    if ((s32)count <= 0)                        /* cmpwi r0, 0x0      @0x80092864 */
        return -1;                              /* li   r6, -0x1      @0x80092890 */
    idx = 0u;                                   /* li   r7, 0x0       @0x8009285C */
    for (;;) {
        elem = mem_read32(c, mem_read32(c, ptr + 0x48u) + idx);   /* lwzx r4, r4, r7 */
        id = mem_read32(c, elem + 0x14u);       /* lwz r0, 20(r4)     @0x80092874 */
        if (g[3] == id)                         /* cmplw r3, r0       @0x80092878 */
            return (s32)(idx / 4u);             /* or r3, r6, r6      @0x80092898 */
        idx += 4u;                              /* addi r7, r7, 4     @0x80092884 */
        if (--count == 0u)                      /* bdnz               @0x8009288C */
            return -1;                          /* li   r6, -0x1      @0x80092890 */
    }
}


/* =============================================================================================
 * AP-FF: THE COCOON-SHOCKWAVE TRIO, MODELLED with the retail register numbers.
 * ============================================================================================= */
/* ---- const char* atn_LoadHandle_getName(const void* handle) ---------------------------------- */
static u32 o_atn_LoadHandle_getName(CPUState* c, u32 handle) {
    c->gpr[3] = mem_read32(c, handle + 0x4u);       /* lwz  r3, 0x4(r3)   @0x80473F18 */
    if ((s32)c->gpr[3] == 0) {                      /* cmpwi r3, 0x0      @0x80473F1C */
        c->gpr[3] = 0u;                             /* li   r3, 0x0       @0x80473F2C */
        return c->gpr[3];
    }
    c->gpr[3] += 0x6u;                              /* addi r3, r3, 0x6   @0x80473F24 */
    return c->gpr[3];
}

/* ---- u32 atn_LoadHandle_getStatus(const void* handle) ---------------------------------------- */
/* AP-GS: the FOURTH LoadHandle member, sixteen bytes BELOW `getName` and with the same first four
 * instructions. The one statement that differs is `lbz r3, 0x4(r3)` against `addi r3, r3, 0x6`, and
 * this model keeps the two dereference levels explicit - `handle + 4` gives the POINTER, then
 * `r3 + 4` gives the BYTE - because the displacements are equal and only the register's value
 * separates them (trap (CCCCCC)). `mem_read8` is the byte the retail's `lbz` reads. */
static u32 o_atn_LoadHandle_getStatus(CPUState* c, u32 handle) {
    u32 r3 = mem_read32(c, handle + 0x4u);          /* lwz   r3, 0x4(r3)  @0x80473EFC */
    if (r3 == 0u) return 0u;                        /* cmpwi r3, 0x0      @0x80473F00 */
                                                    /* bc 12,2 (beq)      @0x80473F04 */
    return (u32)mem_read8(c, r3 + 0x4u);            /* lbz   r3, 0x4(r3)  @0x80473F08 */
}

/* ---- u32 fn_80477FA4(const void* handle) ------------------------------------------------------ */
/* AP-GT: the first of FOUR ADJACENT 28-BYTE BODIES (0x80477FA4/FC0/FDC/FF8, 0x1C apart) whose streams
 * are identical except for the one immediate - and **the offsets are +96, +100, +104, +108 in an ADDRESS
 * order that is NOT the offset order**. This model writes the displacement as a NAMED constant so the
 * three siblings can be reached by changing one line, which is exactly what the mutation suite does. */
static u32 o_fn_80477FA4(CPUState* c, u32 handle) {
    u32 r3 = mem_read32(c, handle + 0x4u);          /* lwz   r3, 0x4(r3)    @0x80477FA4 */
    if (r3 == 0u) return 0u;                        /* cmpwi r3, 0x0        @0x80477FA8 */
                                                    /* bc 12,2 (beq)        @0x80477FAC */
    return mem_read32(c, r3 + 100u);                /* lwz   r3, 100(r3)    @0x80477FB0 */
}

/* ---- u32 fn_80477FC0(const void* handle) ------------------------------------------------------ */
/* AP-GU: the family's `+108` member. Its siblings read `+96`, `+100` and `+104`, so the three wrong
 * displacements of THIS body are the other three bodies - written out here as a second model rather
 * than folded into the first, because a single parameterised function would be one reading of both. */
static u32 o_fn_80477FC0(CPUState* c, u32 handle) {
    u32 r3 = mem_read32(c, handle + 0x4u);          /* lwz   r3, 0x4(r3)    @0x80477FC0 */
    if (r3 == 0u) return 0u;                        /* cmpwi r3, 0x0        @0x80477FC4 */
                                                    /* bc 12,2 (beq)        @0x80477FC8 */
    return mem_read32(c, r3 + 108u);                /* lwz   r3, 108(r3)    @0x80477FCC */
}

/* ---- u32 fn_80477FDC / fn_80477FF8(const void* handle) ---------------------------------------- */
/* AP-GV: the family's `+96` and `+104` members, written as TWO models for the same reason the first two
 * are: one parameterised function would be one reading of four bodies, and the batch's whole point is
 * that the four bodies differ. */
static u32 o_fn_80477FDC(CPUState* c, u32 handle) {
    u32 r3 = mem_read32(c, handle + 0x4u);          /* lwz   r3, 0x4(r3)    @0x80477FDC */
    if (r3 == 0u) return 0u;                        /* cmpwi r3, 0x0        @0x80477FE0 */
                                                    /* bc 12,2 (beq)        @0x80477FE4 */
    return mem_read32(c, r3 + 96u);                 /* lwz   r3, 96(r3)     @0x80477FE8 */
}

static u32 o_fn_80477FF8(CPUState* c, u32 handle) {
    u32 r3 = mem_read32(c, handle + 0x4u);          /* lwz   r3, 0x4(r3)    @0x80477FF8 */
    if (r3 == 0u) return 0u;                        /* cmpwi r3, 0x0        @0x80477FFC */
                                                    /* bc 12,2 (beq)        @0x80478000 */
    return mem_read32(c, r3 + 104u);                /* lwz   r3, 104(r3)    @0x80478004 */
}

/* ---- void fn_804730E4(void* obj) ------------------------------------------------------------- */
static void o_fn_804730E4(CPUState* c, u32 obj) {
    u32 r0 = mem_read32(c, obj + 0x4cu);            /* lwz    r0, 0x4c(r3) @0x804730E4 */
    r0 -= 1u;                                       /* addic. r0, r0, -1   @0x804730E8 */
    mem_write32(c, obj + 0x4cu, r0);                /* stw    r0, 0x4c(r3) @0x804730EC */
    if (r0 != 0u)                                   /* bnelr               @0x804730F0 */
        return;
    c->gpr[3] = mem_read32(c, 0x8087F518u);         /* lwz    r3, lbl_8087F518 @0x804730F4 */
    mem_write32(c, c->gpr[3] + 0x3edcu, 1u);        /* stw    r0, 0x3edc(r3)   @0x804730FC */
}

/* ---- void shockwave_freeEmitter(void* handle) ------------------------------------------------ */
static void o_shockwave_freeEmitter(CPUState* c, u32 handle) {
    u32 r0 = mem_read32(c, handle + 0x4u);          /* lwz  r0, 0x4(r3)   @0x80473F9C */
    if (r0 == 0u)                                   /* cmpwi r0, 0x0      @0x80473FA0 */
        return;                                     /* beq 0x80473FB8     @0x80473FA4 */
    o_fn_804730E4(c, r0);                           /* mr r3,r0 ; bl      @0x80473FAC */
    mem_write32(c, handle + 0x4u, 0u);              /* li r0,0 ; stw      @0x80473FB4 */
}

/* =============================================================================================
 * AP-FG: THE DESTRUCTOR'S CLOSURE, MODELLED with the retail register numbers.
 *
 * Five bodies, and they are modelled as THE INSTRUCTION LISTS THEY ARE - `mem_read32`/`mem_write32`
 * for the loads and stores, `c->gpr[n]` for the registers the retail text names, and
 * `tls_case_guest_stub` for the two `bctrl`s (the same stub the port reaches through
 * `tls_guest_call5`'s resolver, so both sides fill ONE call log).
 *
 * The two `bl`s into the TREE's own bodies (`OSGetMEM1ArenaHi/Lo`, `OSGetMEM2ArenaHi/Lo`) are
 * modelled from `tls_case_arena_pair`, the SAME function the probe publishes into `OSArena.c`, so
 * the pair is a case input on both sides and cannot drift.
 *
 * The retail's 8-way unroll of the two accumulation loops is written as ONE loop here too, for the
 * reason `port/code/dungeon.c` states: its only observable is the sum.
 * ============================================================================================= */

/* the two sub-containers' 8-byte-entry tables: SUM of y*(x<<5) + (y<<2), mod 2^32 */
static u32 o_cac_sum(CPUState* c, u32 table, s32 n) {
    u32 acc = 0u, i;
    if (n <= 0) return 0u;
    for (i = 0; i < (u32)n; ++i) {
        u32 x = mem_read32(c, table + i * 8u);          /* lwz  r0, 0(r6)  @0x80082E30 */
        u32 y = mem_read32(c, table + i * 8u + 4u);     /* lwz  r8, 4(r6)  @0x80082E34 */
        acc += (u32)(y * (x << 5)) + (y << 2);          /* mullw / slwi / add     */
    }
    return acc;
}

/* ---- void* fn_8022AB18(void* ptr, u32 size) --------------------------------------------------- */
static u32 o_fn_8022AB18(CPUState* c, u32 ptr, u32 size) {
    u32 r0, r5, r6, r7, r8, r9, r31, r30;
    int i;

    c->gpr[28] = ptr;
    c->gpr[29] = size;
    r6 = 0x807C80B0u;                                   /* addi r6, r7, @l     @0x8022AB24 */
    r31 = mem_read32(c, r6 + 0x4u);                     /* lwz  r31, 0x4(r6)   @0x8022AB40 */
    if (r31 == 0u) {                                    /* cmpwi r31,0 ; bne   @0x8022AB48 */
        r0 = mem_read32(c, r6 + 0x0u);                  /* lwz  r0, 0(r7)      @0x8022AB4C */
        mem_write32(c, r6 + 0xcu, 0xFFFFFFFFu);
        mem_write32(c, r6 + 0x10u, 0x200000u);
        mem_write32(c, r6 + 0x14u, 0x4u);
        if (r0 == 0u) {                                 /* cmpwi r0,0 ; bne    @0x8022AB78 */
            mem_write32(c, r6 + 0x0u, 0xB0B0u);
            mem_write32(c, 0x807C80C8u + 0x1b4u, 0x4u);
        }
        mem_write32(c, r6 + 0x4u, 0x1000u);
        mem_write32(c, r6 + 0x8u, 0x10000u);
        if ((0xFFFFu & 0x10000u) != 0u)
            return 0u;                                  /* the unreachable `bl abort` arm */
        r31 = 0x1000u;
    }
    if (c->gpr[29] <= 0x1f8u)                           /* cmplwi r29,0x1f8 ; ble @0x8022ABAC */
        return 0u;
    r0 = (u32)(0u - (r31 + 0x1f8u));                    /* addi/neg            @0x8022ABBC */
    if (c->gpr[29] >= r0)                               /* cmplw r29,r0 ; bge  @0x8022ABB4 */
        return 0u;

    r0 = mem_read32(c, 0x807C80B0u + 0x0u);             /* the pad's `a` value uses r28+8  */
    (void)r0;
    {
        u32 a = (ptr + 8u) & 7u;                        /* clrlwi r6, r0, 29           @0x8022ABCC */
        u32 z = (a == 0u) ? 1u : 0u;                    /* cntlzw/extrwi r3, r0, 1, 26 @0x8022ABD0 */
        r0 = (u32)(((8u - a) & 7u) & ~(0u - z));        /* subfic/clrlwi/neg/andc      @0x8022ABD8 */
    }
    r31 = ptr + r0;                                     /* add r31, r28, r0    @0x8022ABE0 */
    r30 = r31 + 8u;                                     /* addi r30, r31, 0x8  @0x8022ABE4 */
    for (i = 0; i < 0x1d0 / 4; ++i)                     /* bl memset(...,0,0x1d0) @0x8022ABE8 */
        mem_write32(c, r30 + (u32)i * 4u, 0u);
    mem_write32(c, r31 + 0x4u, 0x1d3u);                 /* stw r0, 4(r31)      @0x8022ABF0 */
    mem_write32(c, r30 + 0x10u, ptr);                   /* stw r28, 0x10(r30)  @0x8022AC00 */
    mem_write32(c, r30 + 0x1b8u, ptr);                  /* stw r28, 0x1b8(r30) @0x8022AC14 */
    mem_write32(c, r30 + 0x1b0u, size);
    mem_write32(c, r30 + 0x1acu, size);
    mem_write32(c, r30 + 0x1bcu, size);
    mem_write32(c, r30 + 0x20u, mem_read32(c, 0x807C80B0u));   /* stw r6, 0x20(r30) */
    mem_write32(c, r30 + 0x1b4u, 0x4u);                 /* ori r5,r5,4 ; stw   @0x8022AC38 */
    for (i = 0; i < 32; ++i) {                          /* the 32 self-linked nodes */
        u32 node = r30 + 0x24u + (u32)i * 8u;
        mem_write32(c, node + 0x8u, node);
        mem_write32(c, node + 0xcu, node);
    }
    /* the free block: header at r8, sentinel at r8 + freeSize */
    r7 = r30 - 8u;                                      /* subi r7, r30, 0x8   @0x8022AC9C */
    r6 = ptr + size;                                    /* add r6, r28, r29    @0x8022ACA0 */
    r5 = mem_read32(c, r30 - 0x4u) & 0xFFFFFFFCu;       /* lwz/clrrwi          @0x8022AC94 */
    r8 = r7 + r5;                                       /* add r8, r7, r4      @0x8022ACAC */
    r7 = (u32)(r6 - r8);                                /* subf                @0x8022ACB8 */
    {
        u32 a = (r8 + 8u) & 7u;
        u32 z = (a == 0u) ? 1u : 0u;
        u32 pad2 = (u32)(((8u - a) & 7u) & ~(0u - z));
        r7 = (u32)(r7 - 0x28u);                         /* subi r7, r7, 0x28   @0x8022ACCC */
        r8 += pad2;                                     /* add r8, r8, r4      @0x8022ACDC */
        mem_write32(c, r30 + 0x18u, r8);                /* stw r8, 0x18(r30)   @0x8022ACE0 */
        r7 = (u32)(r7 - pad2);                          /* subf r7, r4, r7     @0x8022ACE4 */
    }
    mem_write32(c, r30 + 0xcu, r7);                     /* stw r7, 0xc(r30)    @0x8022ACE8 */
    mem_write32(c, r8 + 0x4u, r7 | 0x1u);               /* stw r6, 4(r8)       @0x8022ACF4 */
    mem_write32(c, r8 + r7 + 0x4u, 0x28u);              /* stw r5, 4(r4)       @0x8022ACF8 */
    mem_write32(c, r30 + 0x1cu, mem_read32(c, 0x807C80B0u + 0x10u));
    mem_write32(c, r30 + 0x1c4u, 0x8u);
    (void)r9;
    return r30;
}

/* ---- void fn_80084EE8(void* block, void* lo, u32 size) ---------------------------------------- */
static void o_fn_80084EE8(CPUState* c, u32 block, u32 lo, u32 size) {
    mem_write32(c, block + 0x4u, lo);                    /* stw r4, 4(r3)   @0x80084F04 */
    mem_write32(c, block + 0x8u, size);                  /* stw r5, 8(r3)   @0x80084F0C */
    mem_write32(c, block + 0x14u, o_fn_8022AB18(c, lo, size));   /* bl @0x80084F18 */
}

/* ---- void* fn_80082970(void* self) ------------------------------------------------------------ */
static u32 o_fn_80082970(CPUState* c, u32 self) {
    u32 r6 = 0x80778598u, r5 = 0x80732048u, r8 = 0u, r7 = 0x20u, r0 = 8u, r9, r4;
    int i;

    r9 = self + 0x58u;                                  /* addi r9, r3, 0x58   @0x80082984 */
    r4 = self + 0xc8u;                                  /* addi r4, r3, 0xc8   @0x80082988 */
    mem_write32(c, self + 0x0u, r8);                    /* @0x800829A8 */
    mem_write32(c, self + 0x4u, r7);                    /* @0x800829B0 */
    mem_write32(c, self + 0x38u, r6);                   /* @0x800829B4 */
    mem_write32(c, self + 0x3cu, r8);
    mem_write32(c, self + 0x40u, r5);
    mem_write32(c, self + 0x44u, r0);
    mem_write32(c, self + 0x50u, r8);
    mem_write32(c, self + 0x54u, r8);
    mem_write32(c, self + 0x48u, r8);
    mem_write32(c, self + 0x4cu, r8);
    if (r9 < r4) {                                      /* cmplw r9,r4 ; bge  @0x800829D8 */
        for (i = 0; i < 7; ++i) {                       /* cnt = ((r4+15)-r9)>>4     */
            mem_write32(c, r9 + 0x8u, r8);
            mem_write32(c, r9 + 0xcu, r8);
            mem_write32(c, r9 + 0x0u, r8);
            mem_write32(c, r9 + 0x4u, r8);
            r9 += 0x10u;
        }
    }
    r6 = self + 0xe8u;                                  /* addi r8, r3, 0xe8   @0x80082A04 */
    r5 = self + 0x138u;                                 /* addi r4, r3, 0x138  @0x80082A08 */
    mem_write32(c, self + 0xc8u, 0x80778560u);          /* @0x80082A28 */
    mem_write32(c, self + 0xccu, 0u);
    mem_write32(c, self + 0xd0u, 0x80732088u);
    mem_write32(c, self + 0xd4u, 6u);
    mem_write32(c, self + 0xe0u, 0u);
    mem_write32(c, self + 0xe4u, 0u);
    mem_write32(c, self + 0xd8u, 0u);
    mem_write32(c, self + 0xdcu, 0u);
    if (r6 < r5) {                                      /* cmplw r8,r4 ; bge  @0x80082A4C */
        for (i = 0; i < 5; ++i) {
            mem_write32(c, r6 + 0x8u, 0u);
            mem_write32(c, r6 + 0xcu, 0u);
            mem_write32(c, r6 + 0x0u, 0u);
            mem_write32(c, r6 + 0x4u, 0u);
            r6 += 0x10u;
        }
    }
    o_field_initContext(c, self + 0x138u);              /* @0x80082A7C */
    o_field_initContext(c, self + 0x150u);              /* @0x80082A84 */
    o_field_initContext(c, self + 0x168u);
    o_field_initContext(c, self + 0x180u);
    o_field_initContext(c, self + 0x198u);
    mem_write32(c, self + 0x1b0u, 0u);                  /* @0x80082AA4 */
    o_fn_80082CAC(c, self);                             /* @0x80082AAC */
    return self;                                        /* @0x80082AB0 */
}

/* ---- void fn_80082CAC(void* self) -------------------------------------------------------------
 * The half that runs twice: one vtable `bctrl` (modelled as the shared stub, reached in the port
 * through `tls_guest_call5`), then the two carving passes. */
static void o_cac_block(CPUState* c, u32 self, u32 items_off, u32 count_off, u32 vt_off, u32 res_off,
                        u32 elem_off, u32 grid_off, u32 name_delta, u32 total) {
    u32 items = mem_read32(c, self + items_off);
    s32 n = (s32)mem_read32(c, count_off + self);
    u32 r12, r3, r7, r31;
    s32 i;

    r12 = mem_read32(c, self + vt_off);                  /* lwz  r12, 0x138(r30) @0x80082F5C */
    r3 = self + vt_off;                                  /* addi r3, r30, 312                */
    r12 = mem_read32(c, r12 + 0xcu);                     /* lwz  r12, 12(r12)                */
    r7 = 0x807320F4u + name_delta;                       /* addi r7, r6, 42 / 47             */
    r31 = tls_case_guest_stub(r12, r3, total, 0x20u, 0u, r7);   /* mtctr r12 ; bctrl          */
    mem_write32(c, self + res_off, r31);
    for (i = 0; i < n; ++i) {
        u32 y = mem_read32(c, items + (u32)i * 8u + 4u);
        u32 sz = y << 2;
        u32 k;
        mem_write32(c, self + elem_off + (u32)i * 0x10u, r31);   /* stw r31, 72(r27)  */
        for (k = 0; k < sz / 4u; ++k)                            /* bl memset          */
            mem_write32(c, r31 + k * 4u, 0u);
        r31 += sz;
    }
    for (i = 0; i < n; ++i) {
        u32 x = mem_read32(c, items + (u32)i * 8u);
        u32 y = mem_read32(c, items + (u32)i * 8u + 4u);
        mem_write32(c, self + grid_off + (u32)i * 0x10u, r31);   /* stw r31, 76(r5)   */
        r31 += (u32)(y * (x << 5));
    }
}

static void o_fn_80082CAC(CPUState* c, u32 self) {
    u32 m1lo, m1hi, m2lo, m2hi, r26, r28, r25, r4, r6, r5;
    s32 n;
    unsigned int idx = (unsigned int)s_o_case_index;    /* the case the pair is derived from */

    tls_case_arena_pair(idx, &m1lo, &m1hi, &m2lo, &m2hi);

    r26 = m1hi - m1lo;                                   /* subf r26, r3, r31  @0x80082CDC */
    r28 = m1lo;
    o_fn_80084EE8(c, self + 0x198u, r28, 0x10000u);      /* @0x80082CEC */
    o_fn_80084EE8(c, self + 0x138u, r28 + 0x10000u, (u32)(r26 - 0x10000u));   /* @0x80082D00 */

    r26 = m2hi - m2lo;                                   /* subf               @0x80082D14 */
    r28 = m2lo;
    if (r26 <= 0x400u) {                                 /* cmplw ; ble        @0x80082D24 */
        o_fn_80084EE8(c, self + 0x150u, r28, r26);       /* @0x80082D84 */
    } else {
        r25 = (u32)(r26 - 0x4100000u);                   /* subis r25, r26, 0x410 */
        o_fn_80084EE8(c, self + 0x150u, r28, r25);
        r28 = (u32)(r25 + r28);
        o_fn_80084EE8(c, self + 0x168u, r28 + 0x20u, (u32)((r26 - r25) - 0x20u));
        o_fn_80084EE8(c, self + 0x180u, r28, 0x20u);
    }

    n = (s32)mem_read32(c, self + 0x44u);                /* lwz r8, 0x44(r30)  @0x80082D88 */
    r6 = 0x80778550u;
    r5 = 0x80778558u;
    mem_write32(c, self + 0xcu, 0u);
    mem_write32(c, self + 0x8u, r6);
    mem_write32(c, self + 0x10u, 0u);
    mem_write32(c, self + 0x14u, 0u);
    mem_write32(c, self + 0x18u, r6);
    mem_write32(c, self + 0x1cu, 0u);
    mem_write32(c, self + 0x20u, 0u);
    mem_write32(c, self + 0x24u, 0u);
    mem_write32(c, self + 0x28u, r5);
    mem_write32(c, self + 0x2cu, 0u);
    mem_write32(c, self + 0x30u, 0u);
    mem_write32(c, self + 0x34u, 0u);

    r4 = o_cac_sum(c, mem_read32(c, self + 0x40u), n);
    o_cac_block(c, self, 0x40u, 0x44u, 0x138u, 0x3cu, 0x48u, 0x4cu, 0x2au, r4);
    n = (s32)mem_read32(c, self + 0xd4u);
    r4 = o_cac_sum(c, mem_read32(c, self + 0xd0u), n);
    o_cac_block(c, self, 0xd0u, 0xd4u, 0x150u, 0xccu, 0xd8u, 0xdcu, 0x2fu, r4);
}

/* ---- void dtor_80084684(void* arg) ------------------------------------------------------------ */
static void o_dtor_80084684(CPUState* c, u32 arg) {
    u8 flag = mem_read8(c, 0x8087EF08u);                 /* lbz  r0, lbl_8087EF08 @0x8008469C */
    if ((s8)flag == 0) {                                 /* extsb. ; bne          @0x800846A4 */
        o_fn_80082970(c, 0x807C709Cu);                   /* bl fn_80082970        @0x800846B4 */
        /* `__register_global_object` with the GUEST's three 4-byte pointers (port/code/dungeon.c's
         * header: the tree's version writes 24 bytes through a 12-byte block). The node is
         * lbl_807C7090 and its `next` is whatever the case leaves there and the port's own chain
         * head, which is NOT guest memory - so this side models `next` as the previous chain
         * head, which starts NULL and is set to 0x807C7090 by the first registration. */
        mem_write32(c, 0x807C7090u, s_o_chain_head);
        mem_write32(c, 0x807C7094u, 0x80082BE0u);        /* dungeon_destroyContext            */
        mem_write32(c, 0x807C7098u, 0x807C709Cu);        /* the object                        */
        s_o_chain_head = 0x807C7090u;
        mem_write8(c, 0x8087EF08u, 1u);                  /* li r0,1 ; stb         @0x800846D4 */
    }
    o_town_updateInteractionPoints(c, 0x807C709Cu, arg); /* bl fn_80083AD4       @0x800846E4 */
}

/* =============================================================================================
 * AP-FH: THE CLOSURE'S 140-BYTE TAIL, MODELLED with the retail register numbers.
 * `fn_8022ADB8` (28 B), `fn_80084E78` (112 B) and `dungeon_destroyContext` (204 B, retail
 * 0x80082BE0 - an address in no symbol table, derived from the `lis`/`addi` pair in `dtor_80084684`).
 * ============================================================================================= */

/* ---- u32 fn_8022ADB8(void* arena) ------------------------------------------------------------- */
static u32 o_fn_8022ADB8(CPUState* c, u32 arena) {
    u32 r3 = arena + 0x1b8u;                            /* addi r3, r3, 0x1b8   @0x8022ADB8 */
    while (r3 != 0u) {                                  /* cmpwi r3, 0 ; bne    @0x8022ADC4 */
        r3 = mem_read32(c, r3 + 0x8u);                  /* lwz r3, 0x8(r3)      @0x8022ADC0 */
    }
    c->gpr[3] = 0u;                                     /* li r3, 0             @0x8022ADCC */
    return 0u;
}

/* ---- void* fn_80084E78(void* ctx, void* flag) --------------------------------------------------
 * TWO CALLEE-SAVED REGISTERS HAVE TO BE MODELLED HERE, AND THAT IS NOT A DETAIL. The retail's
 * prologue is `stw r31, 12(r1)` / `stw r30, 8(r1)` and its epilogue restores both, because the PPC
 * EABI makes r30/r31 NON-VOLATILE. This side keeps ONE `CPUState`, so a body that assigns
 * `c->gpr[30]` (as this one does) silently changes its CALLER's r30 as well - which is exactly why
 * the first run of AP-FH read as `dungeon_destroyContext` never taking its positive-flag branch:
 * the callee set `gpr[31]` to the -1 it was passed, and the caller's own `cmpwi r31, 0` then saw -1.
 * The model therefore restores what the hardware's callee-saved set restores. */
static u32 o_fn_80084E78(CPUState* c, u32 ctx, u32 flag) {
    u32 r0, saved30 = ctx;
    c->gpr[30] = ctx;                                   /* or   r30, r3, r3     @0x80084E94 */
    c->gpr[31] = flag;                                  /* or   r31, r4, r4     @0x80084E8C */
    if (ctx == 0u) {                                    /* cmpwi r3, 0 ; beq    @0x80084E98 */
        c->gpr[3] = saved30;
        return c->gpr[3];
    }
    r0 = mem_read32(c, ctx + 0x14u);                    /* lwz r0, 0x14(r3)     @0x80084E9C */
    mem_write32(c, ctx + 0x0u, 0x807785D8u);            /* stw r4, 0(r3)        @0x80084EA8 */
    if (r0 != 0u)                                       /* cmpwi r0, 0 ; beq    @0x80084EB0 */
        o_fn_8022ADB8(c, r0);                           /* bl fn_8022ADB8       @0x80084EB8 */
    if ((s32)flag > 0)                                  /* cmpwi r31,0 ; bgt    @0x80084EC0 */
        o_dtor_80084684(c, saved30);                    /* bl dtor_80084684     @0x80084EC8 */
    c->gpr[30] = saved30;                               /* lwz r30, 8(r1)       @0x80084ED4 */
    c->gpr[31] = flag;                                  /* lwz r31, 12(r1)      @0x80084ED0 */
    c->gpr[3] = saved30;                                /* mr r3, r30           @0x80084ECC */
    return c->gpr[3];
}

/* ---- void dungeon_destroyContext(void* self, void* flag) ---------------------------------------
 * The five releases each clobber `gpr[30]`/`gpr[31]` with their own registers; the retail keeps its
 * copies on the stack, so the model keeps them in C locals and puts them back after the calls. */
static void o_dungeon_destroyContext(CPUState* c, u32 self, u32 flag) {
    c->gpr[30] = self;                                  /* or   r30, r3, r3     @0x80082BFC */
    c->gpr[31] = flag;                                  /* or   r31, r4, r4     @0x80082BF4 */
    if (self == 0u) {                                   /* cmpwi r3, 0 ; beq    @0x80082C00 */
        c->gpr[3] = self;
        return;
    }
    o_fn_80084E78(c, self + 0x198u, 0xFFFFFFFFu);       /* @0x80082C0C */
    o_fn_80084E78(c, self + 0x180u, 0xFFFFFFFFu);       /* @0x80082C18 */
    o_fn_80084E78(c, self + 0x168u, 0xFFFFFFFFu);       /* @0x80082C24 */
    o_fn_80084E78(c, self + 0x150u, 0xFFFFFFFFu);       /* @0x80082C30 */
    o_fn_80084E78(c, self + 0x138u, 0xFFFFFFFFu);       /* @0x80082C3C */
    c->gpr[30] = self;                                  /* the callee-saved set survives a call */
    c->gpr[31] = flag;
    if ((s32)c->gpr[31] <= 0) {                         /* cmpwi r31,0 ; ble    @0x80082C44 */
        c->gpr[3] = self;
        return;
    }
    if ((s8)mem_read8(c, 0x8087EF08u) == 0) {           /* lbz ; extsb. ; bne   @0x80082C50 */
        o_fn_80082970(c, 0x807C709Cu);                  /* @0x80082C5C */
        mem_write32(c, 0x807C7090u, s_o_chain_head);    /* __register_global_object, 4-byte  */
        mem_write32(c, 0x807C7094u, 0x80082BE0u);
        mem_write32(c, 0x807C7098u, 0x807C709Cu);
        s_o_chain_head = 0x807C7090u;
        mem_write8(c, 0x8087EF08u, 1u);                 /* @0x80082C7C */
    }
    o_town_updateInteractionPoints(c, 0x807C709Cu, self);   /* @0x80082C8C */
    c->gpr[3] = self;
}

/* =============================================================================================
 * AP-FJ: THE TWO BODIES, EACH RENDERED FROM ITS RETAIL TEXT WITH THE RETAIL REGISTER NUMBERS.
 * ============================================================================================= */

/* ---- void mem_getAllocSize(void* arg) - 420 PPC bytes, retail 0x80084C24 ----------------------
 * The singleton's constructor, SECOND COPY: `fn_80082970`'s body written out inline, then the
 * registration and the dispatch. The two counts are derived the retail's way (`(end + 15 - start)
 * >> 4`) rather than hardcoded, because the `cmplw`/`bge` guard is part of the instruction stream. */
static void o_mem_getAllocSize(CPUState* c, u32 arg) {
    u32 self = 0x807C709Cu;
    u32 r3, r4, r5, r6, r7, r8, r9, r0;
    int i;

    c->gpr[30] = arg;                                   /* or   r30, r3, r3    @0x80084C38 */
    if ((s8)mem_read8(c, 0x8087EF08u) != 0)             /* lbz ; extsb. ; bne  @0x80084C3C */
        goto l_dispatch;

    r8 = 0x807C0000u;                                   /* lis r8, lbl_807C709C@ha @0x80084C48 */
    r5 = 0x80778598u;                                   /* lis/addi lbl_80778598   @0x80084C4C */
    r7 = 0u;
    r9 = self + 0x58u;
    r3 = self + 0xc8u;
    r4 = 0x80732048u;                                   /* lis/addi lbl_80732048   @0x80084C5C */
    r6 = 0x20u;
    r0 = 8u;
    mem_write32(c, self + 0x0u, r7);                    /* stw r7, 28828(r8)   @0x80084C78 */
    mem_write32(c, self + 0x4u, r6);
    mem_write32(c, self + 0x38u, r5);
    mem_write32(c, self + 0x3cu, r7);
    mem_write32(c, self + 0x40u, r4);
    mem_write32(c, self + 0x44u, r0);
    mem_write32(c, self + 0x50u, r7);
    mem_write32(c, self + 0x54u, r7);
    mem_write32(c, self + 0x48u, r7);
    mem_write32(c, self + 0x4cu, r7);
    if (r9 < r3) {                                      /* cmplw r9,r3 ; bge  @0x80084C74 */
        u32 n = ((r3 + 15u) - r9) >> 4;                 /* addi/subf/rlwinm   @0x80084CA4 */
        for (i = 0; i < (int)n; ++i) {
            mem_write32(c, r9 + 0x8u, r7);
            mem_write32(c, r9 + 0xcu, r7);
            mem_write32(c, r9 + 0x0u, r7);
            mem_write32(c, r9 + 0x4u, r7);
            r9 += 0x10u;
        }
    }
    r7 = self + 0xe8u;                                  /* addi r7, r31, 232   @0x80084CD0 */
    r3 = self + 0x138u;                                 /* addi r3, r31, 312   @0x80084CD4 */
    r6 = 0x80778560u;                                   /* lis/addi lbl_80778560   @0x80084CD8 */
    r4 = 0x80732088u;                                   /* lis/addi lbl_80732088   @0x80084CDC */
    r5 = 0u;
    r0 = 6u;
    mem_write32(c, self + 0xc8u, r6);
    mem_write32(c, self + 0xccu, r5);
    mem_write32(c, self + 0xd0u, r4);
    mem_write32(c, self + 0xd4u, r0);
    mem_write32(c, self + 0xe0u, r5);
    mem_write32(c, self + 0xe4u, r5);
    mem_write32(c, self + 0xd8u, r5);
    mem_write32(c, self + 0xdcu, r5);
    if (r7 < r3) {                                      /* cmplw r7,r3 ; bge  @0x80084CF0 */
        u32 n = ((r3 + 15u) - r7) >> 4;
        for (i = 0; i < (int)n; ++i) {
            mem_write32(c, r7 + 0x8u, r5);
            mem_write32(c, r7 + 0xcu, r5);
            mem_write32(c, r7 + 0x0u, r5);
            mem_write32(c, r7 + 0x4u, r5);
            r7 += 0x10u;
        }
    }
    o_field_initContext(c, self + 0x138u);              /* bl 0x80084E50 x5  @0x80084D48 */
    o_field_initContext(c, self + 0x150u);
    o_field_initContext(c, self + 0x168u);
    o_field_initContext(c, self + 0x180u);
    o_field_initContext(c, self + 0x198u);
    mem_write32(c, self + 0x1b0u, 0u);                  /* stw r0, 432(r31)  @0x80084D70 */
    o_fn_80082CAC(c, self);                             /* bl 0x80082CAC     @0x80084D78 */
    /* __register_global_object(&lbl_807C709C, dungeon_destroyContext, &lbl_807C7090) @0x80084D94,
     * with the guest's 12-byte node (three 4-byte pointers) - AP-FG's host-pointer finding. */
    mem_write32(c, 0x807C7090u, s_o_chain_head);
    mem_write32(c, 0x807C7094u, 0x80082BE0u);
    mem_write32(c, 0x807C7098u, self);
    s_o_chain_head = 0x807C7090u;
    mem_write8(c, 0x8087EF08u, 1u);                     /* li r0,1 ; stb     @0x80084D9C */

l_dispatch:
    o_town_updateInteractionPoints(c, self, c->gpr[30]); /* bl 0x80083AD4    @0x80084DAC */
}

/* =============================================================================================
 * AP-FQ: THE LOCKON TARGET-TEXTURE UPDATE, MODELLED - `atn_Lockon_updateTargetTextures`, retail
 * 0x800954DC, 157 instructions.
 *
 * Same discipline as the two bodies above, with TWO additions this kind forced:
 *
 *   - THE CALLEE-SAVED SET IS C LOCALS (r24..r31 and f25..f31). The body calls `mem_alloc` up to four
 *     times per iteration, and `o_mem_alloc` -> `o_fn_800832AC` writes `c->gpr[29]`/`c->gpr[30]`
 *     (AP-FP's trap (EEE): a callee-saved register read from the model after a call is the CALLEE's
 *     scratch). Keeping them as locals is what the retail's frame reloads do.
 *   - THE FLOAT ARGUMENT IS MODELLED AS BITS. `fmr f25, f1` then `stfs f25, ...` is a bit copy, and
 *     so is `lfs`/`stfs` throughout this layer; storing the case's alpha BITS (and the two vec words
 *     straight out of guest memory) keeps a NaN or a denormal exact on both sides.
 *
 * The five `.sdata2` constants are hard-coded here, like every other constant in this file: the port
 * reads them out of the image (~1.0, 1.0, 0.0, 0.0, 0.0), so a wrong image or a wrong address is a
 * differing record.
 * ============================================================================================= */
static u32 o_atn_Lockon_updateTargetTextures(CPUState* c, u32 self, u32 target, u32 vec,
                                             u32 alpha_bits) {
    u32 r24 = 0u, r25 = 0u, r26, r27, r28, r29 = 0u, r30, r31 = 0u;   /* the callee-saved set */
    u32 f25 = alpha_bits, f26;
    const u32 f27 = 0x3F800000u, f28 = 0x3F800000u;    /* {1.0, 1.0, 0.0, 0.0, 0.0} */
    const u32 f29 = 0u, f30 = 0u, f31 = 0u;

    r26 = self;                                          /* or   r26, r3, r3   @0x80095530 */
    r27 = target;                                        /* or   r27, r4, r4   @0x80095534 */
    r28 = vec;                                           /* or   r28, r5, r5   @0x80095538 */
    if (r27 == 0u)                                       /* cmpwi r4, 0 ; bc 12,2 @0x8009552C */
        goto lbl_done;
    r30 = mem_read32(c, r26 + 0x104u);                   /* lwz r30, 260(r26)  @0x80095540 */
    while (r29 < r30) {                                  /* cmplw ; blt        @0x800956F8/FC */
        u32 a, b, ent;

        a = mem_read32(c, mem_read32(c, r26 + 0x130u) + r31);   /* lwzx r0,r3,r31 @0x80095568/70 */
        b = mem_read32(c, mem_read32(c, r26 + 0x108u) + r31);   /* lwzx r3,r4,r31 @0x8009556C/74 */
        if ((s32)a <= -1)                                /* cmpwi r0,-1 ; bc 4,1 @0x80095578/7C */
            goto lbl_next;
        ent = mem_read32(c, b + 0xcu) + (u32)((s32)a * 0x18);   /* lwz 12(r3) ; mulli ; add */
                                                        /*                    @0x80095580/84/88 */

        if (mem_read32(c, ent + 0x8u) == 0u) {           /* lwz r0,8(ent) ; cmpwi @0x8009558C/90 */
            c->gpr[3] = o_mem_alloc(c, 0x14u, 0x6u);     /* li/li/bl 0x80084320 @0x80095598-AC */
            if (c->gpr[3] != 0u) {                       /* cmpwi ; bc 12,2     @0x800955B0/B4 */
                mem_write32(c, c->gpr[3] + 0x0u, f27);   /* stfs f27, 0(r3)     @0x800955B8 */
                mem_write32(c, c->gpr[3] + 0x4u, f28);   /* @0x800955BC */
                mem_write32(c, c->gpr[3] + 0x8u, f29);   /* @0x800955C0 */
                mem_write32(c, c->gpr[3] + 0xcu, f30);   /* @0x800955C4 */
                mem_write32(c, c->gpr[3] + 0x10u, f31);  /* @0x800955C8 */
            }
            mem_write32(c, ent + 0x8u, c->gpr[3]);       /* stw r3, 8(r24)      @0x800955CC */
        }
        c->gpr[3] = mem_read32(c, ent + 0x8u);           /* lwz r3, 8(r24)      @0x800955D0 */
        mem_write32(c, c->gpr[3] + 0x0u, f25);           /* stfs f25, 0(r3)     @0x800955D4 */

        if (mem_read32(c, ent + 0x8u) == 0u) {           /* @0x800955D8/DC/E0 */
            c->gpr[3] = o_mem_alloc(c, 0x14u, 0x6u);     /* the SECOND site     @0x800955E4-F8 */
            if (c->gpr[3] != 0u) {
                mem_write32(c, c->gpr[3] + 0x0u, f27);
                mem_write32(c, c->gpr[3] + 0x4u, f28);
                mem_write32(c, c->gpr[3] + 0x8u, f29);
                mem_write32(c, c->gpr[3] + 0xcu, f30);
                mem_write32(c, c->gpr[3] + 0x10u, f31);
            }
            mem_write32(c, ent + 0x8u, c->gpr[3]);       /* @0x80095618 */
        }
        c->gpr[3] = mem_read32(c, ent + 0x8u);           /* @0x8009561C */
        mem_write32(c, c->gpr[3] + 0x4u, f25);           /* stfs f25, 4(r3)     @0x80095620 */

        c->gpr[0] = mem_read32(c, ent + 0x8u);           /* @0x80095624 */
        f26 = mem_read32(c, vec + 0x0u);                 /* lfs f26, 0(r28)     @0x80095628 */
        if (c->gpr[0] == 0u) {                           /* @0x8009562C/30 */
            c->gpr[3] = o_mem_alloc(c, 0x14u, 0x6u);     /* the THIRD site      @0x80095634-48 */
            if (c->gpr[3] != 0u) {
                mem_write32(c, c->gpr[3] + 0x0u, f27);
                mem_write32(c, c->gpr[3] + 0x4u, f28);
                mem_write32(c, c->gpr[3] + 0x8u, f29);
                mem_write32(c, c->gpr[3] + 0xcu, f30);
                mem_write32(c, c->gpr[3] + 0x10u, f31);
            }
            mem_write32(c, ent + 0x8u, c->gpr[3]);       /* @0x80095668 */
        }
        c->gpr[3] = mem_read32(c, ent + 0x8u);           /* @0x8009566C */
        mem_write32(c, c->gpr[3] + 0xcu, f26);           /* stfs f26, 12(r3)    @0x80095670 */

        c->gpr[0] = mem_read32(c, ent + 0x8u);           /* @0x80095674 */
        f26 = mem_read32(c, vec + 0x4u);                 /* lfs f26, 4(r28)     @0x80095678 */
        if (c->gpr[0] == 0u) {                           /* @0x8009567C/80 */
            c->gpr[3] = o_mem_alloc(c, 0x14u, 0x6u);     /* the FOURTH site     @0x80095684-98 */
            if (c->gpr[3] != 0u) {
                mem_write32(c, c->gpr[3] + 0x0u, f27);
                mem_write32(c, c->gpr[3] + 0x4u, f28);
                mem_write32(c, c->gpr[3] + 0x8u, f29);
                mem_write32(c, c->gpr[3] + 0xcu, f30);
                mem_write32(c, c->gpr[3] + 0x10u, f31);
            }
            mem_write32(c, ent + 0x8u, c->gpr[3]);       /* @0x800956B8 */
        }
        c->gpr[3] = mem_read32(c, ent + 0x8u);           /* @0x800956BC */
        mem_write32(c, c->gpr[3] + 0x10u, f26);          /* stfs f26, 16(r3)    @0x800956C0 */

        /* ---- the free's two guards, then the unconditional target store ------------------ */
        if (mem_read8(c, ent + 0x11u) == 0u)             /* lbz r0,17(ent) ; cmpwi ; bc 12,2 */
            goto lbl_keep;                               /*                    @0x800956C4-CC */
        c->gpr[3] = mem_read32(c, ent + 0x4u);           /* lwz r3, 4(r24)      @0x800956D0 */
        if (c->gpr[3] == 0u)                             /* cmpwi ; bc 12,2     @0x800956D4/D8 */
            goto lbl_keep;
        /* the borrowed tree body: record the call and return `this` - the SAME transcription the
         * harness links for the port's side (`code_cases.h`), so the event is comparable. */
        tls_case_call_rec(TLS_CASE_MT_FREE_FN, c->gpr[3], 1u, 0u, 0u, 0u);   /* li r4,1 ; bl */
        mem_write8(c, ent + 0x11u, (u8)r25);             /* stb r25, 17(r24)    @0x800956E4 */
        mem_write32(c, ent + 0x4u, r25);                 /* stw r25, 4(r24)     @0x800956E8 */
    lbl_keep:
        mem_write32(c, ent + 0x4u, r27);                 /* stw r27, 4(r24)     @0x800956EC */
    lbl_next:
        r31 += 4u;                                       /* addi r31,r31,4      @0x800956F0 */
        r29 += 1u;                                       /* addi r29,r29,1      @0x800956F4 */
    }
lbl_done:
    (void)r24; (void)f25; (void)f26;
    return 0u;                                           /* a `void` body: no `mr r3` in the epilogue */
}

/* ---- u32 mem_alloc(u32 request, u32 kind) - 440 PPC bytes, retail 0x80084320 ------------------
 * The THIRD copy of the constructor, and the only one whose tail is the ALLOCATOR. Modelled from
 * `python tools/port_retail.py 0x80084320 440 --follow` with the retail register numbers, so the
 * one structural difference from `o_mem_getAllocSize` above is visible: r30 holds the KIND (the
 * caller's r4) and r29 the REQUEST (the caller's r3), and the dispatch hand-off is
 *
 *     lwz r5, 4(r3)   <- ctx[4], threaded through as the allocator's arg3
 *     or  r4, r29, r29
 *     or  r6, r30, r30
 *     bl  0x800832AC  <- the return of THIS call is the body's return
 *
 * The two zero-fill loops are the retail's own idiom: the block count is `((end + 15) - start) >> 4`
 * and the SECOND `bc 4,0` of each loop re-tests the CR0 the `cmplw` set, because the `subf` between
 * them carries Rc=0 (word 7C090050) and therefore does NOT touch CR0 - so the loop RUNS. */
static u32 o_mem_alloc(CPUState* c, u32 request, u32 kind) {
    u32 self = 0x807C709Cu;
    u32 save29 = request;                               /* the retail's r29, spilled in the frame */
    u32 save30 = kind;                                  /* the retail's r30                       */
    u32 r3, r4, r5, r6, r7, r8, r9, r0;
    int i;

    c->gpr[30] = kind;                                  /* or   r30, r4, r4    @0x80084334 */
    c->gpr[29] = request;                               /* or   r29, r3, r3    @0x8008433C */
    if ((s8)mem_read8(c, 0x8087EF08u) != 0)             /* lbz ; extsb. ; bne  @0x80084340 */
        goto l_dispatch;

    r8 = 0x807C0000u;                                   /* lis r8, lbl_807C709C@ha @0x8008434C */
    r5 = 0x80778598u;                                   /* lis/addi lbl_80778598   @0x80084350 */
    r7 = 0u;
    r9 = self + 0x58u;
    r3 = self + 0xc8u;
    r4 = 0x80732048u;                                   /* lis/addi lbl_80732048   @0x80084360 */
    r6 = 0x20u;
    r0 = 8u;
    mem_write32(c, self + 0x0u, r7);                    /* stw r7, 28828(r8)   @0x8008437C */
    mem_write32(c, self + 0x4u, r6);
    mem_write32(c, self + 0x38u, r5);
    mem_write32(c, self + 0x3cu, r7);
    mem_write32(c, self + 0x40u, r4);
    mem_write32(c, self + 0x44u, r0);
    mem_write32(c, self + 0x50u, r7);
    mem_write32(c, self + 0x54u, r7);
    mem_write32(c, self + 0x48u, r7);
    mem_write32(c, self + 0x4cu, r7);
    if (r9 < r3) {                                      /* cmplw r9,r3 ; bge  @0x800843A4 */
        u32 n = ((r3 + 15u) - r9) >> 4;                 /* addi/subf/rlwinm   @0x800843A8 */
        for (i = 0; i < (int)n; ++i) {
            mem_write32(c, r9 + 0x8u, r7);
            mem_write32(c, r9 + 0xcu, r7);
            mem_write32(c, r9 + 0x0u, r7);
            mem_write32(c, r9 + 0x4u, r7);
            r9 += 0x10u;
        }
    }
    r7 = self + 0xe8u;                                  /* addi r7, r31, 232   @0x800843D4 */
    r3 = self + 0x138u;                                 /* addi r3, r31, 312   @0x800843D8 */
    r6 = 0x80778560u;                                   /* lis/addi lbl_80778560  @0x800843DC */
    r4 = 0x80732088u;                                   /* lis/addi lbl_80732088  @0x800843E0 */
    r5 = 0u;
    r0 = 6u;
    mem_write32(c, self + 0xc8u, r6);
    mem_write32(c, self + 0xccu, r5);
    mem_write32(c, self + 0xd0u, r4);
    mem_write32(c, self + 0xd4u, r0);
    mem_write32(c, self + 0xe0u, r5);
    mem_write32(c, self + 0xe4u, r5);
    mem_write32(c, self + 0xd8u, r5);
    mem_write32(c, self + 0xdcu, r5);
    if (r7 < r3) {                                      /* cmplw r7,r3 ; bge  @0x80084418 */
        u32 n = ((r3 + 15u) - r7) >> 4;
        for (i = 0; i < (int)n; ++i) {
            mem_write32(c, r7 + 0x8u, r5);
            mem_write32(c, r7 + 0xcu, r5);
            mem_write32(c, r7 + 0x0u, r5);
            mem_write32(c, r7 + 0x4u, r5);
            r7 += 0x10u;
        }
    }
    o_field_initContext(c, self + 0x138u);              /* bl 0x80084E50 x5  @0x80084448 */
    o_field_initContext(c, self + 0x150u);
    o_field_initContext(c, self + 0x168u);
    o_field_initContext(c, self + 0x180u);
    o_field_initContext(c, self + 0x198u);
    mem_write32(c, self + 0x1b0u, 0u);                  /* stw r0, 432(r31)  @0x80084474 */
    o_fn_80082CAC(c, self);                             /* bl 0x80082CAC     @0x8008447C */
    mem_write32(c, 0x807C7090u, s_o_chain_head);        /* __register_global_object @0x80084498 */
    mem_write32(c, 0x807C7094u, 0x80082BE0u);
    mem_write32(c, 0x807C7098u, self);
    s_o_chain_head = 0x807C7090u;
    mem_write8(c, 0x8087EF08u, 1u);                     /* li r0,1 ; stb     @0x800844A0 */

l_dispatch:
    /* THE TWO ARGUMENT REGISTERS ARE CALLEE-SAVED, so the retail's r29/r30 still hold the CALLER's
     * values here - and this model has to say so: `o_fn_80084EE8` -> `o_fn_8022AB18` writes
     * `c->gpr[29] = size`, so reading `c->gpr[29]` for the request after a constructor run is a
     * number the constructor left behind (measured: the request came out as the LAST block size, 0
     * for a zero-span arena). The spills above are the frame slots the retail's epilogue reloads. */
    c->gpr[29] = save29;
    c->gpr[30] = save30;
    c->gpr[3] = self;                                   /* lis/addi r3, 0x709C @0x800844A4/AC */
    c->gpr[4] = save29;                                 /* or   r4, r29, r29   @0x800844A8 */
    c->gpr[6] = save30;                                 /* or   r6, r30, r30   @0x800844B0 */
    c->gpr[5] = mem_read32(c, c->gpr[3] + 0x4u);        /* lwz  r5, 4(r3)      @0x800844B4 */
    return o_fn_800832AC(c, c->gpr[3], save29, c->gpr[5], save30);   /* bl 0x800832AC */
}

/* ---- void fn_805ED2C0(void) - 204 PPC bytes, retail 0x805ED2C0 -------------------------------
 * Each instruction as the RUNNER renders it: `dcbt` emits nothing, `dcbst`/`mtdbat3l`/`mtdbat3u`
 * are the instruction fallback (pc advance, no state), and `dcbz_l` is `ppc_dcbz_l` - the real
 * model, which is the part that matters. */
static void o_fn_805ED2C0(CPUState* c) {
    u32 r3, r4, r5, r6, ctr;

    r5 = c->msr;                                        /* mfmsr r5            @0x805ED2C0 */
    c->gpr[5] = r5 | 0x1000u;                           /* ori r5,r5,0x1000    @0x805ED2C4 */
    c->msr = c->gpr[5];                                 /* mtmsr r5            @0x805ED2C8 */
    c->gpr[3] = 0x80000000u;                            /* lis r3, 0x8000      @0x805ED2CC */
    c->gpr[4] = 1024u;                                  /* li r4,1024          @0x805ED2D0 */
    c->ctr = c->gpr[4];                                 /* mtctr r4            @0x805ED2D4 */
    for (;;) {
        /* dcbt 0,r3 : the chunk emits `(void)ctx;`. dcbst 0,r3 : the fallback advances pc.  */
        c->gpr[3] = c->gpr[3] + 32u;                    /* addi r3,r3,32       @0x805ED2E0 */
        c->ctr--;                                       /* bc 16,0             @0x805ED2E4 */
        if (c->ctr == 0u)
            break;
    }
    r4 = c->hid2;                                       /* mfhid2 r4           @0x805ED2E8 */
    c->gpr[4] = r4 | 0x100F0000u;                       /* oris r4,r4,0x100F   @0x805ED2EC */
    c->hid2 = c->gpr[4];                                /* mthid2 r4           @0x805ED2F0 */
    /* twelve nops, then the two BAT writes the runner's fallback skips, then isync */
    c->gpr[3] = 0xE0000000u;                            /* lis r3, 0xE000      @0x805ED324 */
    c->gpr[3] = c->gpr[3] | 0x0002u;                    /* ori                 @0x805ED328 */
    /* mtdbat3l r3 -> fallback */
    c->gpr[3] = c->gpr[3] | 0x01FEu;                    /* ori                 @0x805ED330 */
    /* mtdbat3u r3 -> fallback */
    ppc_memory_fence();                                 /* isync               @0x805ED338 */
    c->gpr[3] = 0xE0000000u;                            /* lis r3, 0xE000      @0x805ED33C */
    r6 = 512u;                                          /* li r6,512           @0x805ED340 */
    c->ctr = r6;                                        /* mtctr r6            @0x805ED344 */
    c->gpr[6] = 0u;                                     /* li r6,0             @0x805ED348 */
    for (;;) {
        u32 ea = c->gpr[6] + c->gpr[3];
        ppc_dcbz_l(c, ea, 0x805ED34Cu);                 /* dcbz_l r6,r3        @0x805ED34C */
        c->gpr[3] = c->gpr[3] + 32u;                    /* addi r3,r3,32       @0x805ED350 */
        c->ctr--;                                       /* bc 16,0             @0x805ED354 */
        if (c->ctr == 0u)
            break;
    }
}

/* ---- u32 fn_800D6898(void* self, void* obj, u32 index) - 272 PPC bytes, retail 0x800D6898 -----
 * THE SECOND READING OF THE THREE CALLEES TOO: the port calls the tree's own C bodies
 * (`src/GXTexture.c`), so the oracle reads the same three words itself - `obj+0x14` as a guest word,
 * `obj+0x1f` as a byte, and `((obj[0xc] & 0xFFFFFF) << 5)` as the key. The comparison therefore
 * covers the borrowed bodies as well as this one. */
static u32 o_fn_800D6898(CPUState* c, u32 self, u32 obj, u32 index) {
    u32 r27 = obj, r31 = self, r28 = index;
    u32 r30, r29, r3, r5, r6, r7, r4, r0;
    s32 ctr;

    r3 = mem_read32(c, r27 + 0x14u);                    /* bl fn_80616400       @0x800D68B8 */
    r30 = r3;                                           /* or r30, r3, r3       @0x800D68BC */
    r3 = (u32)mem_read8(c, r27 + 0x1fu);                /* bl fn_80616430       @0x800D68C4 */
    r29 = r3 & 0xFFu;                                   /* rlwinm r29,r3,0,24,31 @0x800D68C8 */
    r3 = (mem_read32(c, r27 + 0x0cu) & 0x00FFFFFFu) << 5;   /* bl fn_806163B0   @0x800D68D0 */
    r5 = mem_read32(c, r31 + 0x8u);                     /* lwz  r5, 8(r31)      @0x800D68D4 */
    r4 = r31;                                           /* or   r4, r31, r31    @0x800D68D8 */
    r6 = 0xFFFFFFFFu;                                   /* li   r6, -1          @0x800D68DC */
    r7 = 0u;                                            /* li   r7, 0           @0x800D68E0 */
    ctr = (s32)r5;                                      /* mtctr r5             @0x800D68E4 */
    if (ctr > 0) {                                      /* cmpwi r5,0 ; ble     @0x800D68E8 */
        do {
            r0 = mem_read32(c, r4 + 0x18Cu);            /* lwz r0,396(r4)       @0x800D68F0 */
            if (r3 == r0) {                             /* cmplw r3,r0 ; bne    @0x800D68F4 */
                r6 = r7;
                break;
            }
            r4 += 4u;
            r7 += 1u;
            --ctr;
        } while (ctr != 0);
    }
    if (r6 == 0xFFFFFFFFu) {                            /* cmpwi r6,-1 ; bne    @0x800D6910 */
        if ((s32)r5 == 0) {
            /* the guest traps; the oracle records the fact instead of dividing */
            c->gpr[3] = 0u;
            return 0u;
        }
        r0 = (u32)((s32)r28 / (s32)r5);                 /* divw r0, r28, r5     @0x800D6918 */
        r0 = r0 * r5;                                   /* mullw                @0x800D691C */
        r6 = r28 - r0;                                  /* subf                 @0x800D6920 */
        r4 = r31 + (r6 << 2);                           /* slwi/add             @0x800D6924 */
        mem_write32(c, r4 + 0x18Cu, r3);                /* stw r3,396(r4)       @0x800D692C */
    }
    r0 = r30 - 8u;                                      /* subi r0, r30, 8      @0x800D6930 */
    r3 = 0u;                                            /* li   r3, 0           @0x800D6934 */
    if (r0 > 2u) {                                      /* cmplwi r0,2 ; ble    @0x800D6938 */
        if (r30 == 6u) {                                /* cmpwi r30,6 ; bne    @0x800D693C */
            r3 = r31 + (r6 << 4) + ((r29 != 0u) ? 0x10Cu : 0x0Cu);
        } else {
            r3 = r31 + (r6 << 4) + ((r29 != 0u) ? 0x0Cu : 0x8Cu);
        }
    }
    return r3;
}


/* =============================================================================================
 * AP-GJ: `mem_free` AND `field_initGridPoints`, AS A SECOND READING.
 *
 * 107 instructions each, one call into cpu.c's models per instruction and one call into the o_ models
 * of the four callees - which are the SAME models the rest of this file already carries
 * (`o_field_initContext`, `o_fn_80082CAC`, `o_fn_800832AC`), so this kind runs the REAL pipeline on
 * both sides and nothing is a recorder.
 *
 * THE DIFFERENCES FROM THE PORT, and every one is forced:
 *   - memory goes through `mem_read32`/`mem_write32`/`mem_read8`/`mem_write8`, so a `stw` is a guest
 *     store and not a host block copy;
 *   - `__register_global_object` is the INLINE 12-byte chain write this file already uses for
 *     `dtor_80084684`, with the same `s_o_chain_head` - the port calls the shared
 *     `tls_register_global_object` transcription instead, which writes the same three words;
 *   - both bodies are `static` here because the oracle's driver names them.
 * ============================================================================================= */
/* `s_o_chain_head` is ALREADY a static in this file (the model of `dtor_80084684` writes it), so the
 * registration below shares it rather than defining a second chain head. */

static u32 o_mem_free(CPUState* c, u32 arg) {
    u32 r1 = TLS_CASE_FLD_R1_MEM - 0x10u;                       /* stwu r1, -16(r1)      @0x800844D8 */
    u32 r0, r3, r4, r5, r6, r7, r8, r9, ctr;
    u32 r30 = 0u, r31 = 0u;                              /* the CALLEE-SAVED entry values, DECLARED 0 */

    r0 = 0u;                                       /* mflr r0               @0x800844DC */
    mem_write32(c, r1 + 0x14u, r0);    /* stw  r0, 20(r1)       @0x800844E0 */
    mem_write32(c, r1 + 0x0Cu, r31);   /* stw  r31, 12(r1)      @0x800844E4 */
    mem_write32(c, r1 + 0x08u, r30);   /* stw  r30, 8(r1)       @0x800844E8 */
    r30 = arg;                           /* mr   r30, r3          @0x800844EC */
    r0 = mem_read8(c, 0x8087EF08u);     /* lbz  r0, -26552(r13)  @0x800844F0 */
    r0 = (u32)(s32)(s8)(u8)r0;                           /* extsb. r0, r0         @0x800844F4 */
    if (r0 != 0u) goto l_tail;                           /* bne  0x80084654       @0x800844F8 */

    /* ---- 1. the static record, and the two zeroed arrays -------------------------------------- */
    r8 = 0x807C709Cu - 0x709Cu;        /* lis  r8, lbl_807C709C@ha @0x800844FC */
    r31 = r8 + 0x709Cu;                                  /* addi r31, r8, @l      @0x80084504 */
    r7 = 0u;                                             /* li   r7, 0            @0x80084508 */
    r9 = r31 + 0x58u;                                    /* addi r9, r31, 88      @0x8008450C */
    r3 = r31 + 0xC8u;                                    /* addi r3, r31, 200     @0x80084514 */
    r5 = 0x80778598u;                  /* lis/addi r5, lbl_80778598 @0x80084500 @0x80084518 */
    r4 = 0x80732048u;                  /* lis/addi r4, lbl_80732048 @0x80084510 @0x8008451C */
    r6 = 0x20u;                                          /* li   r6, 32           @0x80084520 */
    r0 = 0x08u;                                          /* li   r0, 8            @0x80084524 */
    /*                              cmplw r9, r3 - the CR0 the `bge` below reads   @0x80084528 */
    if (r9 >= r3) goto l_second;                         /* bge  0x80084584       @0x80084554 */
    mem_write32(c, r8 + 0x709Cu, r7);  /* stw  r7, @l(r8)       @0x8008452C */
    mem_write32(c, r31 + 0x04u, r6);   /* stw  r6, 4(r31)       @0x80084530 */
    mem_write32(c, r31 + 0x38u, r5);   /* stw  r5, 56(r31)      @0x80084534 */
    mem_write32(c, r31 + 0x3Cu, r7);   /* stw  r7, 60(r31)      @0x80084538 */
    mem_write32(c, r31 + 0x40u, r4);   /* stw  r4, 64(r31)      @0x8008453C */
    mem_write32(c, r31 + 0x44u, r0);   /* stw  r0, 68(r31)      @0x80084540 */
    mem_write32(c, r31 + 0x50u, r7);   /* stw  r7, 80(r31)      @0x80084544 */
    mem_write32(c, r31 + 0x54u, r7);   /* stw  r7, 84(r31)      @0x80084548 */
    mem_write32(c, r31 + 0x48u, r7);   /* stw  r7, 72(r31)      @0x8008454C */
    mem_write32(c, r31 + 0x4Cu, r7);   /* stw  r7, 76(r31)      @0x80084550 */
    r0 = r3 + 0x0Fu;                                     /* addi r0, r3, 15       @0x80084558 */
    r0 = r0 - r9;                                        /* subf r0, r9, r0       @0x8008455C */
    r0 = r0 >> 4;                                        /* srwi r0, r0, 4        @0x80084560 */
    ctr = r0;                                            /* mtctr r0              @0x80084564 */
    /*                              bge 0x80084584 (the SAME CR0)                  @0x80084568 */
    do {
        mem_write32(c, r9 + 0x08u, r7);   /* stw r7, 8(r9)     @0x8008456C */
        mem_write32(c, r9 + 0x0Cu, r7);   /* stw r7, 12(r9)    @0x80084570 */
        mem_write32(c, r9, r7);             /* stw r7, 0(r9)     @0x80084574 */
        mem_write32(c, r9 + 0x04u, r7);   /* stw r7, 4(r9)     @0x80084578 */
        r9 = r9 + 0x10u;                                    /* addi r9, r9, 16   @0x8008457C */
    } while (--ctr != 0u);                               /* bdnz 0x8008456C       @0x80084580 */

l_second:
    r7 = r31 + 0xE8u;                                    /* addi r7, r31, 232     @0x80084584 */
    r3 = r31 + 0x138u;                                   /* addi r3, r31, 312     @0x80084588 */
    r5 = 0u;                                             /* li   r5, 0            @0x80084594 */
    r0 = 0x06u;                                          /* li   r0, 6            @0x80084598 */
    r6 = 0x80778560u;                  /* lis/addi r6, lbl_80778560 @0x8008458C @0x8008459C */
    r4 = 0x80732088u;                  /* lis/addi r4, lbl_80732088 @0x80084590 @0x800845A0 */
    /*                              cmplw r7, r3 - the CR0 the `bge` below reads   @0x800845A4 */
    if (r7 >= r3) goto l_calls;                          /* bge  0x800845F8       @0x800845C8 */
    mem_write32(c, r31 + 0xC8u, r6);   /* stw  r6, 200(r31)     @0x800845A8 */
    mem_write32(c, r31 + 0xCCu, r5);   /* stw  r5, 204(r31)     @0x800845AC */
    mem_write32(c, r31 + 0xD0u, r4);   /* stw  r4, 208(r31)     @0x800845B0 */
    mem_write32(c, r31 + 0xD4u, r0);   /* stw  r0, 212(r31)     @0x800845B4 */
    mem_write32(c, r31 + 0xE0u, r5);   /* stw  r5, 224(r31)     @0x800845B8 */
    mem_write32(c, r31 + 0xE4u, r5);   /* stw  r5, 228(r31)     @0x800845BC */
    mem_write32(c, r31 + 0xD8u, r5);   /* stw  r5, 216(r31)     @0x800845C0 */
    mem_write32(c, r31 + 0xDCu, r5);   /* stw  r5, 220(r31)     @0x800845C4 */
    r0 = r3 + 0x0Fu;                                     /* addi r0, r3, 15       @0x800845CC */
    r0 = r0 - r7;                                        /* subf r0, r7, r0       @0x800845D0 */
    r0 = r0 >> 4;                                        /* srwi r0, r0, 4        @0x800845D4 */
    ctr = r0;                                            /* mtctr r0              @0x800845D8 */
    /*                              bge 0x800845F8 (the SAME CR0)                  @0x800845DC */
    do {
        mem_write32(c, r7 + 0x08u, r5);   /* stw r5, 8(r7)     @0x800845E0 */
        mem_write32(c, r7 + 0x0Cu, r5);   /* stw r5, 12(r7)    @0x800845E4 */
        mem_write32(c, r7, r5);             /* stw r5, 0(r7)     @0x800845E8 */
        mem_write32(c, r7 + 0x04u, r5);   /* stw r5, 4(r7)     @0x800845EC */
        r7 = r7 + 0x10u;                                    /* addi r7, r7, 16   @0x800845F0 */
    } while (--ctr != 0u);                               /* bdnz 0x800845E0       @0x800845F4 */

l_calls:
    /* ---- 2./3. five sub-contexts, the vtable, the chain node and the flag ---------------------- */
    r3 = r31 + 0x138u;                                   /* addi r3, r31, 312     @0x800845F8 */
    o_field_initContext(c, r3);            /* bl   field_initContext @0x800845FC */
    r3 = r31 + 0x150u;                                   /* addi r3, r31, 336     @0x80084600 */
    o_field_initContext(c, r3);            /* bl   field_initContext @0x80084604 */
    r3 = r31 + 0x168u;                                   /* addi r3, r31, 360     @0x80084608 */
    o_field_initContext(c, r3);            /* bl   field_initContext @0x8008460C */
    r3 = r31 + 0x180u;                                   /* addi r3, r31, 384     @0x80084610 */
    o_field_initContext(c, r3);            /* bl   field_initContext @0x80084614 */
    r3 = r31 + 0x198u;                                   /* addi r3, r31, 408     @0x80084618 */
    o_field_initContext(c, r3);            /* bl   field_initContext @0x8008461C */
    r0 = 0u;                                             /* li   r0, 0            @0x80084620 */
    mem_write32(c, r31 + 0x1B0u, r0);  /* stw  r0, 432(r31)     @0x80084624 */
    r3 = r31;                                            /* mr   r3, r31          @0x80084628 */
    o_fn_80082CAC(c, r3);                  /* bl   fn_80082CAC      @0x8008462C */
    r3 = 0x807C709Cu;                  /* lis/addi r3, lbl_807C709C @0x80084630 @0x8008463C */
    r5 = 0x807C7090u;                  /* lis/addi r5, lbl_807C7090 @0x80084638 @0x80084644 */
    r4 = 0x80082BE0u;                                     /* lis/addi r4, dungeon_destroyContext @0x80084634 @0x80084640 */
    /* the chain node, written inline as o_dtor_80084684 does - the SAME three words the port's
     * shared transcription writes.                                             @0x80084BE8 */
    mem_write32(c, 0x807C7090u, s_o_chain_head);   /* chain->next       @0x80084648 */
    mem_write32(c, 0x807C7094u, 0x80082BE0u);       /* chain->destructor  @0x80084648 */
    mem_write32(c, 0x807C7098u, 0x807C709Cu);       /* chain->object      @0x80084648 */
    s_o_chain_head = 0x807C7090u;
    r0 = 1u;                                             /* li   r0, 1            @0x8008464C */
    mem_write8(c, 0x8087EF08u, (u8)r0);            /* stb  r0, -26552(r13)  @0x80084650 */

l_tail:
    /* ---- 4. the ONLY thing every call does --------------------------------------------------- */
    r3 = 0x807C709Cu;                  /* lis/addi r3, lbl_807C709C @0x80084654 @0x8008465C */
    r4 = r30;                                            /* mr   r4, r30          @0x80084658 */
    r6 = 0u;                                             /* li   r6, 0            @0x80084660 */
    r5 = mem_read32(c, r3 + 0x04u); /* lwz r5, 4(r3)     @0x80084664 */
    r3 = o_fn_800832AC(c, r3, r4, r5, r6);     /* bl fn_800832AC    @0x80084668 */
    r0 = mem_read32(c, r1 + 0x14u); /* lwz r0, 20(r1)    @0x8008466C */
    r31 = mem_read32(c, r1 + 0x0Cu); /* lwz r31, 12(r1)  @0x80084670 */
    r30 = mem_read32(c, r1 + 0x08u); /* lwz r30, 8(r1)   @0x80084674 */
    (void)r0;                                            /* mtlr r0              @0x80084678 */
    r1 = r1 + 0x10u;                                     /* addi r1, r1, 16       @0x8008467C */
    (void)r1;                                            /* blr                   @0x80084680 */
}

/* =============================================================================================
 * AP-HD: `mem_realloc` - retail 0x800846FC, **110 instructions**, `src/game_field.c:479`. A SECOND
 * READING of a body that is `mem_free`'s with one instruction changed, and the model is written to
 * make that visible rather than to be short: the frame is 0x20 at its own address, THREE registers
 * are saved (r29, r30, r31), `r30 = r4` and `r29 = r3` are kept, and the tail's `r6` is **r30** -
 * where the sibling three dozen lines up writes `li r6, 0`.
 *
 * **THE MODEL IS DELIBERATELY NOT FACTORED INTO THE SIBLING.** Factoring the shared initialisation
 * into a helper would be the tempting edit and the one that destroys the proof: the two bodies would
 * then share a THIRD copy of the semantics, and a mutation aimed at the shared helper would be
 * invisible in both (trap (VVV) with a side effect). Written out, `or r6, r30, r30` vs `li r6, 0` is
 * the ONLY line that differs and the diff is the finding.
 *
 * `o_fn_800832AC` is the same model the port's `fn_800832AC` transcribes, so the chain
 * `mem_realloc -> fn_800832AC` runs the real allocator behind the call on BOTH sides.
 * ============================================================================================= */
static u32 o_mem_realloc(CPUState* c, u32 old, u32 size) {
    u32 r1 = TLS_CASE_FLD_R1_REAL - 0x20u;                      /* stwu r1, -32(r1)      @0x800846FC */
    u32 r0, r3, r4, r5, r6, r7, r8, r9, ctr;
    u32 r29 = 0u, r30 = 0u, r31 = 0u;                    /* the CALLEE-SAVED entry values, DECLARED 0 */

    r0 = 0u;                                       /* mflr r0               @0x80084700 */
    mem_write32(c, r1 + 0x24u, r0);    /* stw  r0, 36(r1)       @0x80084704 */
    mem_write32(c, r1 + 0x1Cu, r31);   /* stw  r31, 28(r1)      @0x80084708 */
    mem_write32(c, r1 + 0x18u, r30);   /* stw  r30, 24(r1)      @0x8008470C */
    r30 = size;                          /* or   r30, r4, r4      @0x80084710 */
    mem_write32(c, r1 + 0x14u, r29);   /* stw  r29, 20(r1)      @0x80084714 */
    r29 = old;                           /* or   r29, r3, r3      @0x80084718 */
    r0 = mem_read8(c, 0x8087EF08u);     /* lbz  r0, -26552(r13)  @0x8008471C */
    r0 = (u32)(s32)(s8)(u8)r0;                           /* extsb. r0, r0         @0x80084720 */
    if (r0 != 0u) goto l_tail;                           /* bne  0x80084880       @0x80084724 */

    /* ---- 1. the static record, and the two zeroed arrays -------------------------------------- */
    r8 = 0x807C709Cu - 0x709Cu;        /* lis  r8, lbl_807C709C@ha @0x80084728 */
    r31 = r8 + 0x709Cu;                                  /* addi r31, r8, @l      @0x80084730 */
    r7 = 0u;                                             /* li   r7, 0            @0x80084734 */
    r9 = r31 + 0x58u;                                    /* addi r9, r31, 88      @0x80084738 */
    r3 = r31 + 0xC8u;                                    /* addi r3, r31, 200     @0x80084740 */
    r5 = 0x80778598u;                  /* lis/addi r5, lbl_80778598 @0x8008472C @0x80084744 */
    r4 = 0x80732048u;                  /* lis/addi r4, lbl_80732048 @0x8008473C @0x80084748 */
    r6 = 0x20u;                                          /* li   r6, 32           @0x8008474C */
    r0 = 0x08u;                                          /* li   r0, 8            @0x80084750 */
    /*                              cmplw r9, r3 - the CR0 both `bge`s read  @0x80084754 */
    if (r9 >= r3) goto l_second;                         /* bge  0x800847B0       @0x80084780 */
    mem_write32(c, r8 + 0x709Cu, r7);  /* stw  r7, @l(r8)       @0x80084758 */
    mem_write32(c, r31 + 0x04u, r6);   /* stw  r6, 4(r31)       @0x8008475C */
    mem_write32(c, r31 + 0x38u, r5);   /* stw  r5, 56(r31)      @0x80084760 */
    mem_write32(c, r31 + 0x3Cu, r7);   /* stw  r7, 60(r31)      @0x80084764 */
    mem_write32(c, r31 + 0x40u, r4);   /* stw  r4, 64(r31)      @0x80084768 */
    mem_write32(c, r31 + 0x44u, r0);   /* stw  r0, 68(r31)      @0x8008476C */
    mem_write32(c, r31 + 0x50u, r7);   /* stw  r7, 80(r31)      @0x80084770 */
    mem_write32(c, r31 + 0x54u, r7);   /* stw  r7, 84(r31)      @0x80084774 */
    mem_write32(c, r31 + 0x48u, r7);   /* stw  r7, 72(r31)      @0x80084778 */
    mem_write32(c, r31 + 0x4Cu, r7);   /* stw  r7, 76(r31)      @0x8008477C */
    r0 = r3 + 0x0Fu;                                     /* addi r0, r3, 15       @0x80084784 */
    r0 = r0 - r9;                                        /* subf r0, r9, r0       @0x80084788 */
    r0 = r0 >> 4;                                        /* srwi r0, r0, 4        @0x8008478C */
    ctr = r0;                                            /* mtctr r0              @0x80084790 */
    /*                              bge 0x800847B0 (the SAME CR0)             @0x80084794 */
    do {
        mem_write32(c, r9 + 0x08u, r7);   /* stw r7, 8(r9)     @0x80084798 */
        mem_write32(c, r9 + 0x0Cu, r7);   /* stw r7, 12(r9)    @0x8008479C */
        mem_write32(c, r9, r7);             /* stw r7, 0(r9)     @0x800847A0 */
        mem_write32(c, r9 + 0x04u, r7);   /* stw r7, 4(r9)     @0x800847A4 */
        r9 = r9 + 0x10u;                                    /* addi r9, r9, 16   @0x800847A8 */
    } while (--ctr != 0u);                               /* bdnz 0x80084798       @0x800847AC */

l_second:
    r7 = r31 + 0xE8u;                                    /* addi r7, r31, 232     @0x800847B0 */
    r3 = r31 + 0x138u;                                   /* addi r3, r31, 312     @0x800847B4 */
    r5 = 0u;                                             /* li   r5, 0            @0x800847C0 */
    r0 = 0x06u;                                          /* li   r0, 6            @0x800847C4 */
    r6 = 0x80778560u;                  /* lis/addi r6, lbl_80778560 @0x800847B8 @0x800847C8 */
    r4 = 0x80732088u;                  /* lis/addi r4, lbl_80732088 @0x800847BC @0x800847CC */
    /*                              cmplw r7, r3 - the CR0 both `bge`s read  @0x800847D0 */
    if (r7 >= r3) goto l_calls;                          /* bge  0x80084824       @0x800847F4 */
    mem_write32(c, r31 + 0xC8u, r6);   /* stw  r6, 200(r31)     @0x800847D4 */
    mem_write32(c, r31 + 0xCCu, r5);   /* stw  r5, 204(r31)     @0x800847D8 */
    mem_write32(c, r31 + 0xD0u, r4);   /* stw  r4, 208(r31)     @0x800847DC */
    mem_write32(c, r31 + 0xD4u, r0);   /* stw  r0, 212(r31)     @0x800847E0 */
    mem_write32(c, r31 + 0xE0u, r5);   /* stw  r5, 224(r31)     @0x800847E4 */
    mem_write32(c, r31 + 0xE4u, r5);   /* stw  r5, 228(r31)     @0x800847E8 */
    mem_write32(c, r31 + 0xD8u, r5);   /* stw  r5, 216(r31)     @0x800847EC */
    mem_write32(c, r31 + 0xDCu, r5);   /* stw  r5, 220(r31)     @0x800847F0 */
    r0 = r3 + 0x0Fu;                                     /* addi r0, r3, 15       @0x800847F8 */
    r0 = r0 - r7;                                        /* subf r0, r7, r0       @0x800847FC */
    r0 = r0 >> 4;                                        /* srwi r0, r0, 4        @0x80084800 */
    ctr = r0;                                            /* mtctr r0              @0x80084804 */
    /*                              bge 0x80084824 (the SAME CR0)             @0x80084808 */
    do {
        mem_write32(c, r7 + 0x08u, r5);   /* stw r5, 8(r7)     @0x8008480C */
        mem_write32(c, r7 + 0x0Cu, r5);   /* stw r5, 12(r7)    @0x80084810 */
        mem_write32(c, r7, r5);             /* stw r5, 0(r7)     @0x80084814 */
        mem_write32(c, r7 + 0x04u, r5);   /* stw r5, 4(r7)     @0x80084818 */
        r7 = r7 + 0x10u;                                    /* addi r7, r7, 16   @0x8008481C */
    } while (--ctr != 0u);                               /* bdnz 0x8008480C       @0x80084820 */

l_calls:
    /* ---- 2./3. five sub-contexts, the vtable, the chain node and the flag ---------------------- */
    r3 = r31 + 0x138u;                                   /* addi r3, r31, 312     @0x80084824 */
    o_field_initContext(c, r3);            /* bl   field_initContext @0x80084828 */
    r3 = r31 + 0x150u;                                   /* addi r3, r31, 336     @0x8008482C */
    o_field_initContext(c, r3);            /* bl   field_initContext @0x80084830 */
    r3 = r31 + 0x168u;                                   /* addi r3, r31, 360     @0x80084834 */
    o_field_initContext(c, r3);            /* bl   field_initContext @0x80084838 */
    r3 = r31 + 0x180u;                                   /* addi r3, r31, 384     @0x8008483C */
    o_field_initContext(c, r3);            /* bl   field_initContext @0x80084840 */
    r3 = r31 + 0x198u;                                   /* addi r3, r31, 408     @0x80084844 */
    o_field_initContext(c, r3);            /* bl   field_initContext @0x80084848 */
    r0 = 0u;                                             /* li   r0, 0            @0x8008484C */
    mem_write32(c, r31 + 0x1B0u, r0);  /* stw  r0, 432(r31)     @0x80084850 */
    r3 = r31;                                            /* mr   r3, r31          @0x80084854 */
    o_fn_80082CAC(c, r3);                  /* bl   fn_80082CAC      @0x80084858 */
    r3 = 0x807C709Cu;                  /* lis/addi r3, lbl_807C709C @0x8008485C @0x80084868 */
    r5 = 0x807C7090u;                  /* lis/addi r5, lbl_807C7090 @0x80084864 @0x80084870 */
    r4 = 0x80082BE0u;                                     /* lis/addi r4, dungeon_destroyContext @0x80084860 @0x8008486C */
    /* the chain node, written inline as `o_mem_free` does - the SAME three words the port's shared
     * transcription writes. */
    mem_write32(c, 0x807C7090u, s_o_chain_head);   /* chain->next       @0x80084874 */
    mem_write32(c, 0x807C7094u, 0x80082BE0u);       /* chain->destructor  @0x80084874 */
    mem_write32(c, 0x807C7098u, 0x807C709Cu);       /* chain->object      @0x80084874 */
    s_o_chain_head = 0x807C7090u;
    r0 = 1u;                                             /* li   r0, 1            @0x80084878 */
    mem_write8(c, 0x8087EF08u, (u8)r0);            /* stb  r0, -26552(r13)  @0x8008487C */

l_tail:
    /* ---- 4. the ONLY thing every call does --------------------------------------------------- */
    /* **THE ONE LINE THAT DIFFERS FROM `mem_free`:** the sibling writes `r6 = 0` at 0x80084660;
     * this body moves r30 - the SIZE argument - into r6 at 0x8008488C. */
    r3 = 0x807C709Cu;                  /* lis/addi r3, lbl_807C709C @0x80084880 @0x80084888 */
    r4 = r29;                                            /* or   r4, r29, r29     @0x80084884 */
    r6 = r30;                                            /* or   r6, r30, r30     @0x8008488C */
    r5 = mem_read32(c, r3 + 0x04u); /* lwz r5, 4(r3)     @0x80084890 */
    r3 = o_fn_800832AC(c, r3, r4, r5, r6);     /* bl fn_800832AC    @0x80084894 */
    r0 = mem_read32(c, r1 + 0x24u); /* lwz r0, 36(r1)    @0x80084898 */
    r31 = mem_read32(c, r1 + 0x1Cu); /* lwz r31, 28(r1)  @0x8008489C */
    r30 = mem_read32(c, r1 + 0x18u); /* lwz r30, 24(r1)  @0x800848A0 */
    r29 = mem_read32(c, r1 + 0x14u); /* lwz r29, 20(r1)  @0x800848A4 */
    (void)r0;                                            /* mtlr r0              @0x800848A8 */
    r1 = r1 + 0x20u;                                     /* addi r1, r1, 32       @0x800848AC */
    (void)r1;                                            /* blr                   @0x800848B0 */
    return r3;
}

static u32 o_field_initGridPoints(CPUState* c, u32 arg) {
    u32 r1 = TLS_CASE_FLD_R1_GRID - 0x10u;                      /* stwu r1, -16(r1)      @0x80084A78 */
    u32 r0, r3, r4, r5, r6, r7, r8, r9, ctr;
    u32 r30 = 0u, r31 = 0u;                              /* the CALLEE-SAVED entry values, DECLARED 0 */

    r0 = 0u;                                       /* mflr r0               @0x80084A7C */
    mem_write32(c, r1 + 0x14u, r0);    /* stw  r0, 20(r1)       @0x80084A80 */
    mem_write32(c, r1 + 0x0Cu, r31);   /* stw  r31, 12(r1)      @0x80084A84 */
    mem_write32(c, r1 + 0x08u, r30);   /* stw  r30, 8(r1)       @0x80084A88 */
    r30 = arg;                           /* mr   r30, r3          @0x80084A8C */
    r0 = mem_read8(c, 0x8087EF08u);     /* lbz  r0, -26552(r13)  @0x80084A90 */
    r0 = (u32)(s32)(s8)(u8)r0;                           /* extsb. r0, r0         @0x80084A94 */
    if (r0 != 0u) goto l_tail;                           /* bne  0x80084654       @0x80084A98 */

    /* ---- 1. the static record, and the two zeroed arrays -------------------------------------- */
    r8 = 0x807C709Cu - 0x709Cu;        /* lis  r8, lbl_807C709C@ha @0x80084A9C */
    r31 = r8 + 0x709Cu;                                  /* addi r31, r8, @l      @0x80084AA4 */
    r7 = 0u;                                             /* li   r7, 0            @0x80084AA8 */
    r9 = r31 + 0x58u;                                    /* addi r9, r31, 88      @0x80084AAC */
    r3 = r31 + 0xC8u;                                    /* addi r3, r31, 200     @0x80084AB4 */
    r5 = 0x80778598u;                  /* lis/addi r5, lbl_80778598 @0x80084AA0 @0x80084AB8 */
    r4 = 0x80732048u;                  /* lis/addi r4, lbl_80732048 @0x80084AB0 @0x80084ABC */
    r6 = 0x20u;                                          /* li   r6, 32           @0x80084AC0 */
    r0 = 0x08u;                                          /* li   r0, 8            @0x80084AC4 */
    /*                              cmplw r9, r3 - the CR0 the `bge` below reads   @0x80084AC8 */
    if (r9 >= r3) goto l_second;                         /* bge  0x80084584       @0x80084AF4 */
    mem_write32(c, r8 + 0x709Cu, r7);  /* stw  r7, @l(r8)       @0x80084ACC */
    mem_write32(c, r31 + 0x04u, r6);   /* stw  r6, 4(r31)       @0x80084AD0 */
    mem_write32(c, r31 + 0x38u, r5);   /* stw  r5, 56(r31)      @0x80084AD4 */
    mem_write32(c, r31 + 0x3Cu, r7);   /* stw  r7, 60(r31)      @0x80084AD8 */
    mem_write32(c, r31 + 0x40u, r4);   /* stw  r4, 64(r31)      @0x80084ADC */
    mem_write32(c, r31 + 0x44u, r0);   /* stw  r0, 68(r31)      @0x80084AE0 */
    mem_write32(c, r31 + 0x50u, r7);   /* stw  r7, 80(r31)      @0x80084AE4 */
    mem_write32(c, r31 + 0x54u, r7);   /* stw  r7, 84(r31)      @0x80084AE8 */
    mem_write32(c, r31 + 0x48u, r7);   /* stw  r7, 72(r31)      @0x80084AEC */
    mem_write32(c, r31 + 0x4Cu, r7);   /* stw  r7, 76(r31)      @0x80084AF0 */
    r0 = r3 + 0x0Fu;                                     /* addi r0, r3, 15       @0x80084AF8 */
    r0 = r0 - r9;                                        /* subf r0, r9, r0       @0x80084AFC */
    r0 = r0 >> 4;                                        /* srwi r0, r0, 4        @0x80084B00 */
    ctr = r0;                                            /* mtctr r0              @0x80084B04 */
    /*                              bge 0x80084584 (the SAME CR0)                  @0x80084B08 */
    do {
        mem_write32(c, r9 + 0x08u, r7);   /* stw r7, 8(r9)     @0x80084B0C */
        mem_write32(c, r9 + 0x0Cu, r7);   /* stw r7, 12(r9)    @0x80084B10 */
        mem_write32(c, r9, r7);             /* stw r7, 0(r9)     @0x80084B14 */
        mem_write32(c, r9 + 0x04u, r7);   /* stw r7, 4(r9)     @0x80084B18 */
        r9 = r9 + 0x10u;                                    /* addi r9, r9, 16   @0x80084B1C */
    } while (--ctr != 0u);                               /* bdnz 0x8008456C       @0x80084B20 */

l_second:
    r7 = r31 + 0xE8u;                                    /* addi r7, r31, 232     @0x80084B24 */
    r3 = r31 + 0x138u;                                   /* addi r3, r31, 312     @0x80084B28 */
    r5 = 0u;                                             /* li   r5, 0            @0x80084B34 */
    r0 = 0x06u;                                          /* li   r0, 6            @0x80084B38 */
    r6 = 0x80778560u;                  /* lis/addi r6, lbl_80778560 @0x80084B2C @0x80084B3C */
    r4 = 0x80732088u;                  /* lis/addi r4, lbl_80732088 @0x80084B30 @0x80084B40 */
    /*                              cmplw r7, r3 - the CR0 the `bge` below reads   @0x80084B44 */
    if (r7 >= r3) goto l_calls;                          /* bge  0x800845F8       @0x80084B68 */
    mem_write32(c, r31 + 0xC8u, r6);   /* stw  r6, 200(r31)     @0x80084B48 */
    mem_write32(c, r31 + 0xCCu, r5);   /* stw  r5, 204(r31)     @0x80084B4C */
    mem_write32(c, r31 + 0xD0u, r4);   /* stw  r4, 208(r31)     @0x80084B50 */
    mem_write32(c, r31 + 0xD4u, r0);   /* stw  r0, 212(r31)     @0x80084B54 */
    mem_write32(c, r31 + 0xE0u, r5);   /* stw  r5, 224(r31)     @0x80084B58 */
    mem_write32(c, r31 + 0xE4u, r5);   /* stw  r5, 228(r31)     @0x80084B5C */
    mem_write32(c, r31 + 0xD8u, r5);   /* stw  r5, 216(r31)     @0x80084B60 */
    mem_write32(c, r31 + 0xDCu, r5);   /* stw  r5, 220(r31)     @0x80084B64 */
    r0 = r3 + 0x0Fu;                                     /* addi r0, r3, 15       @0x80084B6C */
    r0 = r0 - r7;                                        /* subf r0, r7, r0       @0x80084B70 */
    r0 = r0 >> 4;                                        /* srwi r0, r0, 4        @0x80084B74 */
    ctr = r0;                                            /* mtctr r0              @0x80084B78 */
    /*                              bge 0x800845F8 (the SAME CR0)                  @0x80084B7C */
    do {
        mem_write32(c, r7 + 0x08u, r5);   /* stw r5, 8(r7)     @0x80084B80 */
        mem_write32(c, r7 + 0x0Cu, r5);   /* stw r5, 12(r7)    @0x80084B84 */
        mem_write32(c, r7, r5);             /* stw r5, 0(r7)     @0x80084B88 */
        mem_write32(c, r7 + 0x04u, r5);   /* stw r5, 4(r7)     @0x80084B8C */
        r7 = r7 + 0x10u;                                    /* addi r7, r7, 16   @0x80084B90 */
    } while (--ctr != 0u);                               /* bdnz 0x800845E0       @0x80084B94 */

l_calls:
    /* ---- 2./3. five sub-contexts, the vtable, the chain node and the flag ---------------------- */
    r3 = r31 + 0x138u;                                   /* addi r3, r31, 312     @0x80084B98 */
    o_field_initContext(c, r3);            /* bl   field_initContext @0x80084B9C */
    r3 = r31 + 0x150u;                                   /* addi r3, r31, 336     @0x80084BA0 */
    o_field_initContext(c, r3);            /* bl   field_initContext @0x80084BA4 */
    r3 = r31 + 0x168u;                                   /* addi r3, r31, 360     @0x80084BA8 */
    o_field_initContext(c, r3);            /* bl   field_initContext @0x80084BAC */
    r3 = r31 + 0x180u;                                   /* addi r3, r31, 384     @0x80084BB0 */
    o_field_initContext(c, r3);            /* bl   field_initContext @0x80084BB4 */
    r3 = r31 + 0x198u;                                   /* addi r3, r31, 408     @0x80084BB8 */
    o_field_initContext(c, r3);            /* bl   field_initContext @0x80084BBC */
    r0 = 0u;                                             /* li   r0, 0            @0x80084BC0 */
    mem_write32(c, r31 + 0x1B0u, r0);  /* stw  r0, 432(r31)     @0x80084BC4 */
    r3 = r31;                                            /* mr   r3, r31          @0x80084BC8 */
    o_fn_80082CAC(c, r3);                  /* bl   fn_80082CAC      @0x80084BCC */
    r3 = 0x807C709Cu;                  /* lis/addi r3, lbl_807C709C @0x80084BD0 @0x80084BDC */
    r5 = 0x807C7090u;                  /* lis/addi r5, lbl_807C7090 @0x80084BD8 @0x80084BE4 */
    r4 = 0x80082BE0u;                                     /* lis/addi r4, dungeon_destroyContext @0x80084BD4 @0x80084BE0 */
    /* the chain node, written inline as o_dtor_80084684 does - the SAME three words the port's
     * shared transcription writes.                                             @0x80084BE8 */
    mem_write32(c, 0x807C7090u, s_o_chain_head);   /* chain->next       @0x80084BE8 */
    mem_write32(c, 0x807C7094u, 0x80082BE0u);       /* chain->destructor  @0x80084BE8 */
    mem_write32(c, 0x807C7098u, 0x807C709Cu);       /* chain->object      @0x80084BE8 */
    s_o_chain_head = 0x807C7090u;
    r0 = 1u;                                             /* li   r0, 1            @0x80084BEC */
    mem_write8(c, 0x8087EF08u, (u8)r0);            /* stb  r0, -26552(r13)  @0x80084BF0 */

l_tail:
    /* ---- 4. the ONLY thing every call does --------------------------------------------------- */
    r3 = 0x807C709Cu;                  /* lis/addi r3, lbl_807C709C @0x80084BF4 @0x80084BFC */
    r4 = r30;                                            /* mr   r4, r30          @0x80084BF8 */
    r6 = 0u;                                             /* li   r6, 0            @0x80084C00 */
    r5 = mem_read32(c, r3 + 0x04u); /* lwz r5, 4(r3)     @0x80084C04 */
    r3 = o_fn_800832AC(c, r3, r4, r5, r6);     /* bl fn_800832AC    @0x80084C08 */
    r0 = mem_read32(c, r1 + 0x14u); /* lwz r0, 20(r1)    @0x80084C0C */
    r31 = mem_read32(c, r1 + 0x0Cu); /* lwz r31, 12(r1)  @0x80084C10 */
    r30 = mem_read32(c, r1 + 0x08u); /* lwz r30, 8(r1)   @0x80084C14 */
    (void)r0;                                            /* mtlr r0              @0x80084C18 */
    r1 = r1 + 0x10u;                                     /* addi r1, r1, 16       @0x80084C1C */
    (void)r1;                                            /* blr                   @0x80084C20 */
}


/* =============================================================================================
 * AP-GK: `msl_releaseRefCount` - 30 instructions, retail 0x806952C4, one call into cpu.c's model per
 * instruction and one call into the SHARED recording stub per `bctrl` (the port reaches the same stub
 * through `tls_guest_call5`). TWO COUNTERS AND TWO DISPATCHES, and nothing else: `obj+4` decremented
 * and, at zero, vtable slot 4 called with the object; then `obj+8` decremented and, at zero, slot 2
 * called with `(obj, 1)`. The `cmpwi r31, 0` at 0x80695308 is DEAD (r31 is the argument and never
 * written) and is modelled anyway, cited, as every dead instruction in this file is.
 * ============================================================================================= */
static void o_msl_releaseRefCount(CPUState* c, u32 p) {
    u32 r1 = TLS_CASE_MSL_R1 - 0x10u;                    /* stwu r1, -16(r1)      @0x806952C4 */
    u32 r0, r3, r4, r12;
    u32 r31 = 0u;                                        /* the saved register, DECLARED 0 */

    r0 = 0u;                                             /* mflr r0               @0x806952C8 */
    mem_write32(c, r1 + 0x14u, r0);                      /* stw  r0, 20(r1)       @0x806952CC */
    mem_write32(c, r1 + 0x0Cu, r31);                     /* stw  r31, 12(r1)      @0x806952D0 */
    r31 = p;                                             /* or   r31, r3, r3      @0x806952D4 */
    r3 = r31;
    r0 = mem_read32(c, r3 + 0x04u);                      /* lwz  r0, 4(r3)        @0x806952D8 */
    r0 = r0 - 1u;                                        /* addic. r0, r0, -1     @0x806952DC */
    mem_write32(c, r3 + 0x04u, r0);                      /* stw  r0, 4(r3)        @0x806952E0 */
    if (r0 != 0u) goto l_msl_end;                        /* bc 4,2 (bne)          @0x806952E4 */
    r12 = mem_read32(c, r3);                             /* lwz  r12, 0(r3)       @0x806952E8 */
    r12 = mem_read32(c, r12 + 0x10u);                    /* lwz  r12, 16(r12)     @0x806952EC */
    (void)tls_case_guest_stub(r12, r3, 0u, 0u, 0u, 0u);  /* mtctr r12 ; bctrl     @0x806952F0 @0x806952F4 */
    r0 = mem_read32(c, r31 + 0x08u);                     /* lwz  r0, 8(r31)       @0x806952F8 */
    r0 = r0 - 1u;                                        /* addic. r0, r0, -1     @0x806952FC */
    mem_write32(c, r31 + 0x08u, r0);                     /* stw  r0, 8(r31)       @0x80695300 */
    if (r0 != 0u) goto l_msl_end;                        /* bc 4,2 (bne)          @0x80695304 */
    if (r31 == 0u) goto l_msl_end;                       /* cmpwi r31,0 ; bc 12,2 @0x80695308 @0x8069530C */
    r12 = mem_read32(c, r31);                            /* lwz  r12, 0(r31)      @0x80695310 */
    r3 = r31;                                            /* or   r3, r31, r31     @0x80695314 */
    r4 = 1u;                                             /* li   r4, 1            @0x80695318 */
    r12 = mem_read32(c, r12 + 0x08u);                    /* lwz  r12, 8(r12)      @0x8069531C */
    (void)tls_case_guest_stub(r12, r3, r4, 0u, 0u, 0u);  /* mtctr r12 ; bctrl     @0x80695320 @0x80695324 */

l_msl_end:
    r0 = mem_read32(c, r1 + 0x14u);                      /* lwz  r0, 20(r1)       @0x80695328 */
    r31 = mem_read32(c, r1 + 0x0Cu);                     /* lwz  r31, 12(r1)      @0x8069532C */
    (void)r0;                                            /* mtlr r0               @0x80695330 */
    r1 = r1 + 0x10u;                                     /* addi r1, r1, 16       @0x80695334 */
    (void)r1;                                            /* blr                   @0x80695338 */
}

/* =============================================================================================
 * AP-GL: `LCDisable` - retail 0x805ED3D0, 10 instructions. Model of the body and of the THREE things
 * it changes, because the oracle does not link the platform that owns them:
 *   s_o_hid2      the HID2 register (the body clears ONE bit of it - see the `rlwinm` note in
 *                 `port/code/lcdisable.c`: MB=4, ME=2 WRAPS, so only MSB bit 3 (0x10000000) goes)
 *   s_o_lc_valid  the locked cache's 512 valid bits, the same array AP-GC's DMA engine fills
 *   s_o_lc_dcbi   how many `dcbi`s ran - the only way a case can tell 512 from 511, because both
 *                 leave the array EMPTY
 * The three are published into the case's block by the driver arm, exactly as kind 12 publishes
 * MSR/HID2, so the two programs compare three words of memory and not a platform API.
 * ============================================================================================= */
static u32 s_o_hid2;
static u8  s_o_lc_valid[TLS_CASE_LC_BLOCKS];
static u32 s_o_lc_dcbi;

static void o_LCDisable(CPUState* c) {
    u32 r3 = 0xE0000000u;                                /* lis  r3, -8192        @0x805ED3D0 */
    u32 r4 = 512u;                                       /* li   r4, 512          @0x805ED3D4 */
    u32 ctr = r4;                                        /* mtctr r4              @0x805ED3D8 */
    (void)c;
    do {
        u32 off = (r3 - 0xE0000000u) & 0xFFFFu;          /* dcbi 0, r3            @0x805ED3DC */
        u32 slot = off >> 5;
        ++s_o_lc_dcbi;
        if (slot < TLS_CASE_LC_BLOCKS)
            s_o_lc_valid[slot] = 0u;
        r3 = r3 + 32u;                                   /* addi r3, r3, 32       @0x805ED3E0 */
    } while (--ctr != 0u);                               /* bdnz 0x805ED3DC       @0x805ED3E4 */
    r4 = s_o_hid2;                                       /* mfhid2 r4             @0x805ED3E8 */
    r4 = r4 & ~0x10000000u;                              /* rlwinm r4,r4,0,4,2    @0x805ED3EC */
    s_o_hid2 = r4;                                       /* mthid2 r4             @0x805ED3F0 */
    /*                                                              blr                    @0x805ED3F4 */
}

static u32 o_lc_valid_count(void) {
    u32 n = 0u, i;
    for (i = 0; i < TLS_CASE_LC_BLOCKS; ++i)
        if (s_o_lc_valid[i]) ++n;
    return n;
}

/* =============================================================================================
 * AP-GM: `runtime_clampDouble` - retail 0x80695D84, 23 instructions, MSL's `__cvt_fp2unsigned`.
 * A SECOND READING written instruction by instruction against `cpu.c`'s models, and it is a
 * DIFFERENT SHAPE from the port's: every branch here is the raw `cr` BIT the emitter prints
 * (`bc 12,0` = LT set, `bc 4,24` = cr6's LT CLEAR, `bc 12,28` = cr7's LT set), so the "the `bge` is
 * taken for NaN too" fact is visible in this file as `(c->cr & 0x80) == 0` rather than as a C
 * comparison an author could have written either way.
 *
 * The three constants are planted at lbl_807667C0 by `main` from the IMAGE's measured words (the
 * port reads the image itself, so this is the shared table both sides convert against).
 *
 * `stfd f2,8(r1)` IS MODELLED AS 8 BYTES, and they are the model's `ppc_fctiw` result bits -
 * including the 0xFFF80000 high half the ISA calls UNDEFINED. The payload does not compare that
 * half (port/code/runtime.c does not write it), so this model's choice there is not a claim about
 * hardware, only the model's own behaviour.
 * ============================================================================================= */
static u32 o_runtime_clampDouble(CPUState* c) {
    u32 r1 = TLS_CASE_CLAMP_R1 - 0x10u;                  /* stwu r1, -16(r1)      @0x80695D84 */
    u32 r3, r4;

    r4 = 0x807667C0u;                                    /* lis  r4, lbl@ha       @0x80695D88 */
                                                         /* addi r4, r4, lbl@l    @0x80695D8C */
    r3 = 0u;                                             /* li   r3, 0            @0x80695D90 */
    o_lfd(c, 0, r4 + 0x0u);                              /* lfd  f0, 0(r4)        @0x80695D94 */
    o_lfd(c, 3, r4 + 0x8u);                              /* lfd  f3, 8(r4)        @0x80695D98 */
    o_lfd(c, 4, r4 + 0x10u);                             /* lfd  f4, 16(r4)       @0x80695D9C */
    ppc_fcmp(c, 0u, c->fpr[1], c->fpr[0], false);        /* fcmpu cr0, f1, f0     @0x80695DA0 */
    ppc_fcmp(c, 6u, c->fpr[1], c->fpr[3], false);        /* fcmpu cr6, f1, f3     @0x80695DA4 */
    if ((c->cr & 0x80000000u) != 0u) goto l_clamp_end;   /* bc 12,0 (blt cr0)     @0x80695DA8 */
    r3 = r3 - 1u;                                        /* addi r3, r3, -1       @0x80695DAC */
    if ((c->cr & 0x00000080u) == 0u) goto l_clamp_end;   /* bc 4,24 (bge cr6: LT CLEAR, i.e. NaN too) @0x80695DB0 */
    ppc_fcmp(c, 7u, c->fpr[1], c->fpr[4], false);        /* fcmpu cr7, f1, f4     @0x80695DB4 */
    c->fpr[2] = c->fpr[1];                               /* fmr  f2, f1           @0x80695DB8 */
    if ((c->cr & 0x00000008u) != 0u) goto l_clamp_trunc; /* bc 12,28 (blt cr7)    @0x80695DBC */
    ppc_fsub(c, 2, 1, 4);                                /* fsub f2, f1, f4       @0x80695DC0 */
l_clamp_trunc:
    {   /* fctiwz f2, f2 @0x80695DC4 ; stfd f2, 8(r1) @0x80695DC8 - the store writes fpr[2] whatever
         * the model did with it, exactly as the chunk's own rendering does (`if (ppc_fctiw(...))
         * cpu->fpr[2] = ...` and then the `stfd` stores `cpu->fpr[2]`). */
        u64 result = 0u, bits;
        if (ppc_fctiw(c, c->fpr[2], true, &result)) {
            f64 v;
            __builtin_memcpy(&v, &result, 8);
            c->fpr[2] = v;
        }
        __builtin_memcpy(&bits, &c->fpr[2], 8);
        mem_write64(c, r1 + 0x08u, bits);
    }
    r3 = mem_read32(c, r1 + 0x0Cu);                      /* lwz  r3, 12(r1)       @0x80695DCC */
    if ((c->cr & 0x00000008u) != 0u) goto l_clamp_end;   /* bc 12,28 (blt cr7)    @0x80695DD0 */
    r3 = r3 + 0x80000000u;                               /* addis r3, r3, 0x8000  @0x80695DD4 */

l_clamp_end:
    r1 = r1 + 0x10u;                                     /* addi r1, r1, 16       @0x80695DD8 */
    (void)r1;
    return r3;                                           /* blr                   @0x80695DDC */
}

/* =============================================================================================
 * AP-GN: `fn_80615400` - retail 0x80615400, 5 instructions. A SECOND READING whose `rlwimi` is the
 * INSTRUMENT'S rendering, not the port's folded one:
 *
 *     `rlwimi rA, rS, SH, MB, ME` = rA with bits MB..ME (MSB-numbered, inclusive) replaced by the
 *     same bits of `rotl(rS, SH)` - so here `(r0 & ~0x180) | (o_rotl32(r3, 7) & 0x180)`.
 *
 * `port/code/gx_framebuf.c` writes the FOLD of that expression, `(((r3 >> 14) & 3) << 7)`, so the
 * two sides disagree about the algebra and agree about the function - which is the whole point of
 * having two readings. The `.sda21` load is resolved to the image's own address (0x80888718 =
 * _SDA2_BASE_ 0x808885A0 + 376), exactly as every other `-N(r13)` load in this file is.
 * ============================================================================================= */
static void o_fn_80615400(CPUState* c, u32 gamma) {
    u32 r0, r4;

    r4 = mem_read32(c, 0x80888718u);                     /* lwz  r4, __GXData     @0x80615400 */
    r0 = mem_read32(c, r4 + 0x23Cu);                     /* lwz  r0, 0x23c(r4)    @0x80615404 */
    r0 = (r0 & ~0x00000180u) | (o_rotl32(gamma, 7u) & 0x00000180u);  /* rlwimi r0,r3,7,23,24 @0x80615408 */
    mem_write32(c, r4 + 0x23Cu, r0);                     /* stw  r0, 0x23c(r4)    @0x8061540C */
    /*                                                              blr                    @0x80615410 */
}


/* =============================================================================================
 * AP-GY: `GXInitLightDistAttn` - retail 0x80615D20, **9 instructions**, `src/GXLight.c:519`. A SECOND
 * READING written the way the DISASSEMBLER reads it, which is the only way to say what a transcription
 * can get wrong: every instruction is one line with its own `@0x` citation, and `rlwimi` is expanded
 * BY ITS DEFINITION (`o_rotl32(sel, 4) & 0x70`) rather than folded into `(sel & 7) << 4` as
 * `port/code/gx_light.c` writes it. **THAT DIFFERENCE IS THIS BATCH'S FINDING**: the first version of
 * the port carried the brief's `(sel & 0x700) >> 4` - the source field taken as PPC bits 21..23 -
 * which is a different function, and the comparison printed 4 differing rows (lattice patterns 1, 2,
 * 3 and 6). `rlwimi`'s mask names the DESTINATION in MSB-first numbering (25..27 = value 0x70) and a
 * LEFT rotate by 4 fills those bits from value bits 0..2, so the source is the argument's LOW three
 * bits; the retail's 67 literal call sites pass only 0 or 1, which no other reading survives.
 *
 * THE TWO ORs ARE TWO STATEMENTS, in the retail's order: a body that merged them into
 * `r0 | 0x01000004` would agree on every row, so the ORDER is written here and the merge is refused
 * rather than tested (trap (VVVVV): a difference with no observable cannot be measured).
 * ============================================================================================= */
static void o_fn_80615D20(CPUState* c, u32 sel) {
    u32 r0, r4;

    r4 = mem_read32(c, 0x80888718u);                                   /* lwz    r4, __GXData   @0x80615D20 */
    r0 = mem_read32(c, r4 + 0x254u);                                   /* lwz    r0, 0x254(r4)  @0x80615D24 */
    r0 = (r0 & ~0x00000070u) | (o_rotl32(sel, 4u) & 0x00000070u);      /* rlwimi r0,r3,4,25,27  @0x80615D28 */
    mem_write32(c, r4 + 0x254u, r0);                                   /* stw    r0, 0x254(r4)  @0x80615D2C */
    r0 = mem_read32(c, r4 + 0x5FCu);                                   /* lwz    r0, 0x5fc(r4)  @0x80615D30 */
    r0 = r0 | 0x01000000u;                                             /* oris   r0, r0, 0x100  @0x80615D34 */
    r0 = r0 | 0x00000004u;                                             /* ori    r0, r0, 0x4    @0x80615D38 */
    mem_write32(c, r4 + 0x5FCu, r0);                                   /* stw    r0, 0x5fc(r4)  @0x80615D3C */
    /*                                                                        blr                  @0x80615D40 */
}


/* =============================================================================================
 * AP-HA: `GXSetCurrentMtx` - retail 0x80618400, **8 instructions**, `src/GXTev.c:1089`. A SECOND
 * READING written the way the DISASSEMBLER reads it: `rlwimi r0, r3, 0, 26, 31` is expanded BY ITS
 * DEFINITION, `o_rotl32(id, 0) & 0x3F`, and NOT folded into `id & 0x3F` as `port/code/gx_tev.c`
 * writes it. **THE ROTATE IS THE IDENTITY HERE AND THAT IS THE BATCH'S FINDING**: the mask's numbers
 * (PPC 26..31) are the DESTINATION, source value bit `v` lands at `v + SH`, so the source field is
 * `rotr(0x3F, 0) = 0x3F` - the argument's low six bits. **AP-GY's two wrong folds are therefore the
 * CORRECT function at this instruction** (both of them move the destination's bit numbers by SH, and
 * SH is 0), which is why the census ASSERTS their blindness is every row instead of measuring them.
 *
 * The `oris` is one statement and one immediate: `r0 | 0x0400 << 16`, so the bit it sets is 26.
 * ============================================================================================= */
static void o_fn_80618400(CPUState* c, u32 id) {
    u32 r0, r4;

    r4 = mem_read32(c, 0x80888718u);                                   /* lwz    r4, __GXData   @0x80618400 */
    r0 = mem_read32(c, r4 + 0x80u);                                    /* lwz    r0, 128(r4)    @0x80618404 */
    r0 = (r0 & ~0x0000003Fu) | (o_rotl32(id, 0u) & 0x0000003Fu);       /* rlwimi r0,r3,0,26,31  @0x80618408 */
    mem_write32(c, r4 + 0x80u, r0);                                    /* stw    r0, 128(r4)    @0x8061840C */
    r0 = mem_read32(c, r4 + 0x5FCu);                                   /* lwz    r0, 1532(r4)   @0x80618410 */
    r0 = r0 | 0x04000000u;                                             /* oris   r0, r0, 0x400  @0x80618414 */
    mem_write32(c, r4 + 0x5FCu, r0);                                   /* stw    r0, 1532(r4)   @0x80618418 */
    /*                                                                        blr                  @0x8061841C */
}


/* =============================================================================================
 * AP-HB: `GXSetTexCoordScaleManually` - retail 0x80617200, **8 instructions**, `src/GXTexture.c:1088`.
 * A SECOND READING written the way the DISASSEMBLER reads it: `rlwimi r0, r3, 16, 13, 15` is expanded
 * BY ITS DEFINITION, `o_rotl32(coord, 16) & 0x00070000`, and NOT folded into
 * `(coord & 7) << 16` as `port/code/gx_texture.c` writes it. **THAT FOLD IS THE ONE THING THIS BODY
 * CAN GET WRONG, AND IT IS THIS BATCH'S M1**: the mask's numbers (`13..15`) name the DESTINATION in
 * MSB-first numbering, and a left rotate by 16 moves source value bit `v` to `v+16`, so the source
 * field is the argument's LOW THREE BITS - not the mask's own bits.
 *
 * **THE TWO DEGENERACIES OF SH = 16 ARE NOT APPLIED HERE, THEY ARE LEFT FOR THE THIRD READING TO
 * ASSERT.** `build/a27_third.py` builds the destination mask from MB/ME rather than typing `0x70000`,
 * derives the source mask by rotating it BACK by SH, and then checks the two identities this model
 * would otherwise silently rely on: `mask(mb,me) == rotr32(mask(mb,me), 16)` (the direction of the
 * rotation has no observable, because 16 is its own inverse) and `13..15 + 16 == 13..15 - 16` in PPC
 * numbering (the subtraction fold is the same fold, because 2*SH = 0 mod 32). A model cannot prove
 * either about itself, so it does not claim to.
 *
 * The `ori` is ONE statement: `ori rA, rS, IMM` zero-extends its immediate, so `0x6` sets value bits
 * 1 and 2 and touches nothing else - an `oris 0x6` would set bits 17 and 18, which is why the case's
 * second seed carries `0x00060006`.
 * ============================================================================================= */
static void o_fn_80617200(CPUState* c, u32 coord) {
    u32 r0, r4;

    r4 = mem_read32(c, 0x80888718u);                                   /* lwz    r4, __GXData   @0x80617200 */
    r0 = mem_read32(c, r4 + 0x254u);                                   /* lwz    r0, 596(r4)    @0x80617204 */
    r0 = (r0 & ~0x00070000u) | (o_rotl32(coord, 16u) & 0x00070000u);   /* rlwimi r0,r3,16,13,15 @0x80617208 */
    mem_write32(c, r4 + 0x254u, r0);                                   /* stw    r0, 596(r4)    @0x8061720C */
    r0 = mem_read32(c, r4 + 0x5FCu);                                   /* lwz    r0, 1532(r4)   @0x80617210 */
    r0 = r0 | 0x00000006u;                                             /* ori    r0, r0, 0x6    @0x80617214 */
    mem_write32(c, r4 + 0x5FCu, r0);                                   /* stw    r0, 1532(r4)   @0x80617218 */
    /*                                                                        blr                  @0x8061721C */
}


/* =============================================================================================
 * AP-GO: `fn_800BDB40` - retail 0x800BDB40, 6 instructions. A SECOND READING whose ORDER is written
 * exactly as the retail's, because the order IS the batch: `cmpwi` (on the REGISTER), the `stw` of
 * the argument, the `bnelr`, and then the default's `lwz`/`stw`. A reader who "simplifies" it to
 * `field = value ? value : global` gets every ordinary row right and the aliased ones wrong, which is
 * what mutation M1 measures.
 * ============================================================================================= */
static void o_fn_800BDB40(CPUState* c, u32 self_, u32 value) {
    u32 r0, r3 = self_, r4 = value;

    (void)(r4 == 0u);                                    /* cmpwi r4, 0           @0x800BDB40 */
    mem_write32(c, r3 + 0x2FCu, r4);                     /* stw  r4, 0x2fc(r3)    @0x800BDB44 */
    if (r4 != 0u)                                        /* bnelr                 @0x800BDB48 */
        return;
    r0 = mem_read32(c, 0x8087EFB8u);                     /* lwz  r0, -26376(r13)  @0x800BDB4C */
    mem_write32(c, r3 + 0x2FCu, r0);                     /* stw  r0, 0x2fc(r3)    @0x800BDB50 */
    /*                                                              blr                    @0x800BDB54 */
}


/* =============================================================================================
 * AP-GP: `fn_80607120` - retail 0x80607120, 8 instructions. A SECOND READING in which the ONE
 * instruction whose semantics could be argued about is written out rather than folded: `cmpw` is
 * cr0's **SIGNED** compare, so the model builds L, G and E as three separate bits and then branches
 * on E alone, because `bclr 12, 2` is BO 12 / BI 2 - "the EQ bit". **The signedness is therefore
 * provably irrelevant here** (EQ is sign-agnostic), and writing it this way means a later reader can
 * see that instead of being told it: the alternative reading `cmpw` -> `cmplw` cannot move any
 * compared field, so it is a difference with no observable and the mutation suite REFUSES to ask the
 * case to see it (trap (VVVVV)).
 *
 * Everything else is the retail's own order: the latch is read, then - only on the unequal path -
 * the pending word is read, the latch is stored, `ori` puts 0x10 in, and the pending word is stored.
 * `ori rA, rS, IMM` is `rA = rS | (0x00000000_0000IMM)` - a ZERO-EXTENDED 16-bit immediate, so
 * `ori r0, r0, 0x0010` sets bit 4 of a full 32-bit word and touches nothing else; `oris` would set
 * bit 20 and `andi.` would clear instead, which is what mutations M2/M3 measure.
 * ============================================================================================= */
static u32 o_fn_80607120(CPUState* c, u32 mode) {
    u32 r0, r3 = mode;
    u32 cr0_lt, cr0_gt, cr0_eq;

    r0 = mem_read32(c, 0x8087FEA4u);                     /* lwz  r0, -22556(r13)  @0x80607120 */
    /* cmpw r0, r3 @0x80607124 - SIGNED (L field 0). Built as three bits on purpose. */
    cr0_lt = ((s32)r0 < (s32)r3) ? 1u : 0u;
    cr0_gt = ((s32)r0 > (s32)r3) ? 1u : 0u;
    cr0_eq = (r0 == r3) ? 1u : 0u;
    (void)cr0_lt;
    (void)cr0_gt;
    if (cr0_eq != 0u) return r3;                         /* bclr 12, 2 (beqlr)    @0x80607128 */
    r0 = mem_read32(c, 0x8087FE98u);                     /* lwz  r0, -22568(r13)  @0x8060712C */
    mem_write32(c, 0x8087FEA4u, r3);                     /* stw  r3, -22556(r13)  @0x80607130 */
    r0 = r0 | 0x0010u;                                   /* ori  r0, r0, 0x0010   @0x80607134 */
    mem_write32(c, 0x8087FE98u, r0);                     /* stw  r0, -22568(r13)  @0x80607138 */
    return r3;                                           /* blr                   @0x8060713C */
}



/* =============================================================================================
 * AP-GQ: `fn_806163C0` - retail 0x806163C0, 5 instructions. A SECOND READING that spells the two
 * masks as the `rlwinm` the retail prints rather than the `clrlwi` the decomp writes, so the
 * DERIVATION of the mask is visible as a derivation:
 *
 *     `clrlwi rA, rS, n`  =  `rlwinm rA, rS, 0, n, 31`  - clear the n LEFTMOST (MSB) bits, i.e. KEEP
 *     MSB bits n..31, which are the LOW `32 - n` bits. So n = 22 keeps TEN (`0x3FF`) and n = 16 keeps
 *     SIXTEEN (`0xFFFF`).
 *
 * Nothing here is folded: the two masks appear as the same `o_rlwinm_mask(mb, me)` the other bodies
 * use, so a batch that got the DIRECTION wrong in both readings would still have to get it wrong in
 * the same place twice (trap (RRRRR) is why that matters, and (YYYYY) is why the mnemonic is a trap).
 *
 * **THE LAST INSTRUCTION IS PROVABLY DEAD** and the model keeps it anyway: `x & 0x3FF` is in
 * [0, 0x3FF], so `+1` is in [1, 0x400] and `& 0xFFFF` cannot clear a set bit. Modelling it costs
 * nothing and lets the mutation suite MEASURE the zero it predicts (trap (XXXXX)).
 * ============================================================================================= */
static u32 o_fn_806163C0(CPUState* c, u32 obj) {
    u32 r0, r3 = obj;

    r0 = mem_read32(c, r3 + 0x8u);                       /* lwz  r0, 0x8(r3)      @0x806163C0 */
    r3 = r0 & 0x000003FFu;                               /* rlwinm r3,r0,0,22,31  @0x806163C4 */
    r0 = r3 + 1u;                                        /* addi r0, r3, 0x1      @0x806163C8 */
    r3 = r0 & 0x0000FFFFu;                               /* rlwinm r3,r0,0,16,31  @0x806163CC */
    return r3;                                           /* blr                   @0x806163D0 */
}


/* =============================================================================================
 * AP-GR: `fn_806163E0` - retail 0x806163E0, 5 instructions. The SISTER of the body above, written the
 * same way and for the same reason: the decomp spells the middle instruction `extrwi r3,r0,10,12` and
 * the retail prints `rlwinm r3,r0,22,22,31`, so this model states the ROTATE and the MASK separately
 * rather than folding them into `>> 10`:
 *
 *     `extrwi rA,rS,n,b` = `rlwinm rA,rS, b+n, 32-n, 31`   ->   SH = 12+10 = 22, MB = 22, ME = 31
 *     `rlwinm` rotates LEFT by 22 (= RIGHT by 10) and keeps MSB bits 22..31, i.e. the low ten.
 *
 * **`rlwinm` ROTATES; IT DOES NOT SHIFT.** The fold to `>> 10` is a derivation with a direction in it
 * (trap (RRRRR)), and the mutation that flips it is the case's first-class witness - see M1.
 * The final clamp is kept even though it is dead here too (trap (XXXXX)).
 * ============================================================================================= */
static u32 o_fn_806163E0(CPUState* c, u32 obj) {
    u32 r0, r3 = obj;

    r0 = mem_read32(c, r3 + 0x8u);                       /* lwz    r0, 0x8(r3)      @0x806163E0 */
    r3 = o_rotl32(r0, 22u) & 0x000003FFu;                /* rlwinm r3,r0,22,22,31  @0x806163E4 */
    r0 = r3 + 1u;                                        /* addi   r0, r3, 0x1     @0x806163E8 */
    r3 = r0 & 0x0000FFFFu;                               /* rlwinm r3,r0,0,16,31   @0x806163EC */
    return r3;                                           /* blr                    @0x806163F0 */
}


/* =============================================================================================
 * 5c.46 AP-GW (BATCH 47): `fn_80615700` - retail 0x80615700, `size:0x1C` = 28 B, 7 instructions.
 * SIX `stfs` into `obj+0x10..+0x24`, then `blr`.
 *
 * A SECOND READING that keeps the CONVERSION visible instead of folding it away: each store is
 * `mem_write32(addr, bits_of_f32((f32)c->fpr[n]))` - the same expression AP-FQ's lockon model uses
 * for its float stores, and the shape the emitted chunk gives `stfs`. **`c->fpr` IS A C `double`**
 * (`cpu.h`: `f64 fpr[32]`), so the model spells the ABI's single-precision argument as
 * `(f64)f32 -> (f32)`; that round trip is EXACT for all six specials this case plants (+0.0, -0.0,
 * +INF, -INF, the smallest denormal and a qNaN WITH A PAYLOAD) and it is NOT exact for a
 * SIGNALLING NaN - x86's d2s conversion quietens it (MEASURED: 0x7F800001 -> 0x7FC00001). **The
 * case therefore may not carry an sNaN**: the port copies bits, the model converts, and planting
 * one would compare the MODEL's conversion with the body's store instead of comparing two readings
 * of the body. See (FFFFFF) in the batch record.
 *
 * THE FPR NUMBERS ARE 1..6, not 0..5: `stfs f1` reads FPR1, and the PowerPC EABI's first six float
 * arguments are f1..f6. An off-by-one here would store f0 (always 0.0 after `clear_fprs`) six times
 * and every row would answer six zeros that no argument produces.
 * ============================================================================================= */
/* 5c.46 AP-GX (BATCH 48): `fn_80478198` - retail 0x80478198, 32 B, 8 instructions. TWO LEVELS at
 * TWO DIFFERENT DISPLACEMENTS: `handle+4` -> payload, a guard, `payload+0x54` -> a pointer, and the
 * word at that pointer's `+0x2C`.
 *
 * A SECOND READING that keeps the two numbers and the two LEVELS separate: the second `mem_read32`
 * is based on the FIRST's result, so a model that used the payload for both would be a different
 * function - and a model that used the same displacement twice would answer the decoy. **The guard
 * is on level 1 only**, exactly as the retail prints it: the second load has no null check, so the
 * model must not invent one (a defensive `if (r3 == 0)` here would hide a case that plants a null
 * pointer at `payload+0x54`, and the case does not, because that would fault the port).
 * ============================================================================================= */
static u32 o_fn_80478198(CPUState* c, u32 handle) {
    u32 r3 = mem_read32(c, handle + 0x4u);          /* lwz r3, 4(r3)   @0x80478198 */
    if (r3 == 0u)                                   /* cmpwi r3, 0x0   @0x8047819C */
        return 0u;                                  /* bc 12,2 / li    @0x804781A0/0x804781B0 */
    r3 = mem_read32(c, r3 + 84u);                   /* lwz r3, 84(r3)  @0x804781A4 */
    return mem_read32(c, r3 + 44u);                 /* lwz r3, 44(r3)  @0x804781A8 */
}

static void o_fn_80615700(CPUState* c, u32 obj) {
    mem_write32(c, obj + 0x10u, bits_of_f32((f32)c->fpr[1]));  /* stfs f1, 16(r3)  @0x80615700 */
    mem_write32(c, obj + 0x14u, bits_of_f32((f32)c->fpr[2]));  /* stfs f2, 20(r3)  @0x80615704 */
    mem_write32(c, obj + 0x18u, bits_of_f32((f32)c->fpr[3]));  /* stfs f3, 24(r3)  @0x80615708 */
    mem_write32(c, obj + 0x1Cu, bits_of_f32((f32)c->fpr[4]));  /* stfs f4, 28(r3)  @0x8061570C */
    mem_write32(c, obj + 0x20u, bits_of_f32((f32)c->fpr[5]));  /* stfs f5, 32(r3)  @0x80615710 */
    mem_write32(c, obj + 0x24u, bits_of_f32((f32)c->fpr[6]));  /* stfs f6, 36(r3)  @0x80615714 */
                                                              /* blr              @0x80615718 */
}

/* =============================================================================================
 * AP-GZ: `fn_806159A0` - retail 0x806159A0, **7 instructions**, `src/GXLight.c:260`. A SECOND READING
 * in which the one instruction whose meaning could be argued about is written BY ITS DEFINITION:
 * `fneg` flips the DOUBLE's sign bit (no arithmetic, no rounding, no quietening) and each `stfs` is
 * the DOUBLE->SINGLE conversion of the register the retail names. The PORT writes `-a` on an f32,
 * measured to be the same sign flip (`build/a25_neg.c`), so the two readings differ in the OPERAND
 * WIDTH and in the register numbering - which is the point: the retail's shuffle (`f4 <- -f1`,
 * `f1 <- -f2`, `f0 <- -f3`, then `stfs f4`, `stfs f1`, `stfs f0`) is reproduced HERE by register
 * number, not by position, so a transcription that matched positions would have to be right for the
 * wrong reason to pass.
 * ============================================================================================= */
static void o_fn_806159A0(CPUState* c, u32 obj) {
    c->fpr[4] = -c->fpr[1];                                    /* fneg f4, f1              @0x806159A0 */
    c->fpr[1] = -c->fpr[2];                                    /* fneg f1, f2              @0x806159A4 */
    c->fpr[0] = -c->fpr[3];                                    /* fneg f0, f3              @0x806159A8 */
    mem_write32(c, obj + 0x34u, bits_of_f32((f32)c->fpr[4]));  /* stfs f4, 52(r3)          @0x806159AC */
    mem_write32(c, obj + 0x38u, bits_of_f32((f32)c->fpr[1]));  /* stfs f1, 56(r3)          @0x806159B0 */
    mem_write32(c, obj + 0x3Cu, bits_of_f32((f32)c->fpr[0]));  /* stfs f0, 60(r3)          @0x806159B4 */
                                                               /* blr                      @0x806159B8 */
}

int main(void) {
    unsigned int index;

    /* A HARNESS THAT CAN CRASH MUST SAY HOW FAR IT GOT. When the output is a pipe it is
     * fully buffered, so a fault anywhere loses every line - and this project has already
     * spent time on a blank-output mystery. Unbuffered costs one write per case. */
    setvbuf(stdout, (char*)0, _IONBF, 0);
    cpu_setup();
    /* the .sdata2 / .sdata constants at their retail addresses (the port reads them from the image) */
    mem_write32(&s_cpu, 0x80888550u, 0x3F800000u);   /* 1.0 */
    mem_write32(&s_cpu, 0x80888578u, 0x3F000000u);   /* 0.5 */
    mem_write32(&s_cpu, 0x8088857Cu, 0x40400000u);   /* 3.0 */
    mem_write32(&s_cpu, 0x80880C98u, 0x00000000u);   /* 0.0 - fn_800A08E0's f1 */
    mem_write32(&s_cpu, 0x80880C9Cu, 0x3F800000u);   /* 1.0 - fn_800A08E0's f0 */
    mem_write32(&s_cpu, 0x808883DCu, 0x00000000u);   /* 0.0 - fn_805B6934's fallback */
    /* AP-FL: PSMTXConcat's `psq_l f31, 0(r6)` pair - {0.0, 1.0} at 0x8087E7B8. The port reads the
     * image's own bytes, so this is where the two sides are given the same pair. */
    mem_write32(&s_cpu, 0x8087E7B8u, 0x00000000u);
    mem_write32(&s_cpu, 0x8087E7BCu, 0x3F800000u);
    /* AP-FE: the 256-entry CRC-32 table, DERIVED from the polynomial (see o_crc32_table_init) -
     * the port reads the image's copy at lbl_807348A0, so this comparison also checks the image. */
    o_crc32_table_init();
    /* AP-GM: `runtime_clampDouble`'s THREE DOUBLES at lbl_807667C0, MEASURED off `orig/main.dol`
     * (data4 section, file offset 0x729560 + 0x23940): {0.0, 2^32, 2^31} IN THAT ORDER. The port
     * reads the image's own bytes at that address, so this is where the two sides are given the same
     * table - and the ORDER is a fact, not a convenience: a swapped pair is a body that saturates at
     * 2^31 and never runs the `fsub`/`addis` path (see the batch's port file). */
    mem_write32(&s_cpu, 0x807667C0u, 0x00000000u);   /* 0.0   - the lower guard */
    mem_write32(&s_cpu, 0x807667C4u, 0x00000000u);
    mem_write32(&s_cpu, 0x807667C8u, 0x41F00000u);   /* 2^32  - the UPPER clamp  */
    mem_write32(&s_cpu, 0x807667CCu, 0x00000000u);
    mem_write32(&s_cpu, 0x807667D0u, 0x41E00000u);   /* 2^31  - the unsigned offset */
    mem_write32(&s_cpu, 0x807667D4u, 0x00000000u);
    /* AP-GI: the FRAME WRITER the two frame-writing recorders need. `fn_80479EA0` and
     * `fn_8047A158` store a pointer into the CALLER'S FRAME, which is a guest address, so the
     * recorder writes through this hook - the probe installs its `tls_be32_st`, this side its
     * `mem_write32`. One hook, no second copy of the semantics. */
    tls_case_set_writer(store_word);

    for (index = 0; index < 2048u; ++index) {
        unsigned int ret = 0u;
        int fn = tls_case_function(index);
        s_o_case_index = (int)index;        /* AP-FG: the shared arena pair is derived from it */
        clear_fprs(&s_cpu);
        tls_case_write(index, store_word);
        if (fn == TLS_CASE_MTXQUAT) {
            o_PSMTXQuat(&s_cpu, TLS_CASE_MTX, TLS_CASE_Q);
        } else if (fn == TLS_CASE_MTXMULTVEC) {
            o_PSMTXMultVec(&s_cpu, TLS_CASE_M, TLS_CASE_SRC, TLS_CASE_DST);
        } else if (fn == TLS_CASE_GAUGE_INIT) {
            o_fn_800A08E0(&s_cpu, TLS_CASE_OBJ);
        } else if (fn == TLS_CASE_VTXHOOK) {
            s_cpu.gpr[3] = tls_case_vtxhook_value(index);
            o_fn_805E09A0(&s_cpu);
        } else if (fn == TLS_CASE_NETSDK) {
            ret = o_fn_806D4030(&s_cpu, TLS_CASE_OBJ);
        } else if (fn == TLS_CASE_AUDIO_F) {
            ret = bits_of_f32(o_fn_805B6934(&s_cpu));
        } else if (fn == TLS_CASE_AUDIO_U) {
            ret = o_fn_805B6958(&s_cpu);
        } else if (fn == TLS_CASE_LH_CTOR) {
            o_atn_LoadHandle_constructor(&s_cpu, TLS_CASE_OBJ);
        } else if (fn == TLS_CASE_LH_GETDATA) {
            ret = o_atn_LoadHandle_getData(&s_cpu, TLS_CASE_OBJ);
        } else if (fn == TLS_CASE_TOWN) {
            /* AP-FD: the id each case aims at is shared (`tls_case_town_id`), so the two sides
             * cannot disagree about which boundary they are testing. */
            s_cpu.gpr[3] = TLS_CASE_TOWN_OBJ;
            s_cpu.gpr[4] = tls_case_town_id(index);
            o_town_updateInteractionPoints(&s_cpu, TLS_CASE_TOWN_OBJ, s_cpu.gpr[4]);
            ret = 0u;
        } else if (fn == TLS_CASE_FIELD_INIT) {
            o_field_initContext(&s_cpu, TLS_CASE_OBJ);
            ret = 0u;
        } else if (fn == TLS_CASE_STRCRC) {
            ret = o_str_findChar(&s_cpu, TLS_CASE_STR);
        } else if (fn == TLS_CASE_BONEINDEX) {
            ret = (u32)o_atn_Model_findBoneIndex(&s_cpu, TLS_CASE_BONE_MODEL, TLS_CASE_STR,
                                                 tls_case_bone_slot(index));
        } else if (fn == TLS_CASE_LH_NAME) {
            ret = o_atn_LoadHandle_getName(&s_cpu, TLS_CASE_OBJ);
        } else if (fn == TLS_CASE_CAMPTR) {
            /* AP-GX: `fn_80478198` - the case planted FOUR objects (the handle, the payload, INNER
             * and INNER2) and both decoys are valid words, so this side walks the same chain the
             * port does - and the swap decoy at `payload+0x2C` is a real pointer on BOTH sides, so a
             * swapped model reads mapped memory instead of faulting. */
            ret = o_fn_80478198(&s_cpu, TLS_CASE_CPTR_H);
        } else if (fn == TLS_CASE_LIGHTATTN) {
            /* AP-GW: `fn_80615700(obj, a..f)` - the retail's own call sites load the six arguments
             * with `lfs` and `mr r3`, so this side puts the case's six words into f1..f6 the way
             * those sites do (a `(f64)` promotion of the single-precision value, which the body's
             * `stfs` model converts back) and hands it the same object block the probe gets. */
            int k7;
            for (k7 = 0; k7 < 6; ++k7) {
                u32 argbits = tls_case_gxl_word(index, (unsigned int)k7);
                f32 argv;
                __builtin_memcpy(&argv, &argbits, 4);
                s_cpu.fpr[k7 + 1] = (f64)argv;
            }
            o_fn_80615700(&s_cpu, TLS_CASE_GXL_OBJ);
            ret = 0u;
        } else if (fn == TLS_CASE_GXNEG) {
            /* AP-GZ: `fn_806159A0` - the case planted the three argument words as BITS and this side
             * puts each into an FPR the way the ABI does (`(f64)f32`, which is exact for every value
             * the table admits and QUIETENS an sNaN - hence no sNaN cell). The model then negates the
             * DOUBLES and converts each back for its `stfs`. */
            unsigned int k9;
            for (k9 = 0; k9 < 3u; ++k9) {
                u32 argbits = tls_case_gxn_word(index, k9);
                f32 argv;
                __builtin_memcpy(&argv, &argbits, 4);
                s_cpu.fpr[k9 + 1] = (f64)argv;
            }
            o_fn_806159A0(&s_cpu, TLS_CASE_GXN_OBJ);
            ret = 0u;
        } else if (fn == TLS_CASE_CAMFIELD3) {
            ret = o_fn_80477FDC(&s_cpu, TLS_CASE_CAM_H);
        } else if (fn == TLS_CASE_CAMFIELD4) {
            ret = o_fn_80477FF8(&s_cpu, TLS_CASE_CAM_H);
        } else if (fn == TLS_CASE_CAMFIELD2) {
            /* AP-GU: the family's second member, handed the same handle block as kind 64's arm. */
            ret = o_fn_80477FC0(&s_cpu, TLS_CASE_CAM_H);
        } else if (fn == TLS_CASE_CAMFIELD) {
            /* AP-GT: the four-body family's first member. `TLS_CASE_CAM_H` is a block whose +4 is the
             * payload POINTER, so the payload can be planted null and non-null. */
            ret = o_fn_80477FA4(&s_cpu, TLS_CASE_CAM_H);
        } else if (fn == TLS_CASE_LHSTATUS) {
            /* AP-GS: the handle AP-FF's arm does NOT use - `TLS_CASE_LHS_H` is the case's own block,
             * because this body's +4 is a POINTER TO A PAYLOAD and the payload must be plantable both
             * non-null and null. The probe is handed the same address. */
            ret = o_atn_LoadHandle_getStatus(&s_cpu, TLS_CASE_LHS_H);
        } else if (fn == TLS_CASE_SHOCK_FREE) {
            o_shockwave_freeEmitter(&s_cpu, TLS_CASE_OBJ);
            ret = 0u;
        } else if (fn >= TLS_CASE_DTOR && fn < TLS_CASE_DESTROY) {
            /* ---- AP-FG: the destructor's closure ------------------------------------------ */
            if (fn == TLS_CASE_DTOR) {
                o_dtor_80084684(&s_cpu, TLS_CASE_DUNGEON);   /* the singleton is hardcoded */
                ret = 0u;
            } else if (fn == TLS_CASE_CTXINIT) {
                ret = o_fn_80082970(&s_cpu, TLS_G_LBL_807C709C);
            } else if (fn == TLS_CASE_ARENAS) {
                o_fn_80082CAC(&s_cpu, TLS_CASE_DUNGEON);
                ret = 0u;
            } else if (fn == TLS_CASE_ARENABLOCK) {
                u32 m = index / (unsigned int)TLS_CASE_KINDS;
                u32 sizes[6] = { 0u, 0x1f8u, 0x1f9u, 0x400u, 0x1000u, 0x2000u };
                u32 lo = TLS_CASE_DUNGEON_MEM + (m % 8u);
                o_fn_80084EE8(&s_cpu, TLS_CASE_DUNGEON_BLK, lo, sizes[m % 6u]);
                ret = 0u;
            } else {
                u32 m = index / (unsigned int)TLS_CASE_KINDS;
                u32 sizes[6] = { 0u, 0x1f8u, 0x1f9u, 0x1ffu, 0x400u, 0x1000u };
                ret = o_fn_8022AB18(&s_cpu, TLS_CASE_DUNGEON_MEM + (m % 8u), sizes[m % 6u]);
            }
        } else if (fn == TLS_CASE_MEMGET) {
            /* AP-FJ: the constructor's second copy. `arg` is the arena-owned address the retail
             * keeps in r30 and hands to the dispatch; the case uses the scratch context address so
             * a wrong register is a differing call log. */
            o_mem_getAllocSize(&s_cpu, TLS_CASE_DUNGEON);
            ret = 0u;
        } else if (fn == TLS_CASE_LCENABLE) {
            /* AP-FJ: the locked-cache enable. The MODEL state is seeded from the shared
             * `tls_case_lc_*` functions and published into four guest words, because the digest
             * loop has to be the same code on both sides. */
            u32 msr = tls_case_lc_msr(index);
            u32 hid2 = tls_case_lc_hid2(index);
            u32 calls = tls_case_lc_calls(index);
            u32 k;
            int i;
            unsigned int valid = 0u;
            for (i = 0; i < 512; ++i) {
                s_cpu.locked_cache_valid[i] = false;
                s_cpu.locked_cache_tag[i] = 0u;
            }
            s_cpu.msr = msr;
            s_cpu.hid2 = hid2;
            for (k = 0; k < calls; ++k)
                o_fn_805ED2C0(&s_cpu);
            for (i = 0; i < 512; ++i)
                if (s_cpu.locked_cache_valid[i])
                    ++valid;
            mem_write32(&s_cpu, TLS_CASE_MODEL + 0x0u, s_cpu.msr);
            mem_write32(&s_cpu, TLS_CASE_MODEL + 0x4u, s_cpu.hid2);
            mem_write32(&s_cpu, TLS_CASE_MODEL + 0x8u, valid);
            mem_write32(&s_cpu, TLS_CASE_MODEL + 0xcu, tls_case_lc_digest(o_lc_valid, o_lc_tag));
            s_cpu.msr = 0x00002000u;
            s_cpu.hid2 = PPC_HID2_PSE | PPC_HID2_LSQE;
            ret = 0u;
        } else if (fn == TLS_CASE_DEPTHGET) {
            u32 n, cls, flag, arg, key;
            int hit;
            tls_case_depth_params(index, &n, &hit, &cls, &flag, &arg, &key);
            ret = o_fn_800D6898(&s_cpu, TLS_CASE_DEPTH, TLS_CASE_DEPTH_OBJ, arg);
        } else if (fn == TLS_CASE_MTXCONCAT) {
            /* AP-FL: the head's closure's three matrix leaves. Placed BEFORE the `fn >=
             * TLS_CASE_DESTROY` arm on purpose: that arm is an ordinal RANGE, so a kind added
             * above DESTROY falls into it and silently runs `fn_80084E78` instead of its own body
             * (AP-FK trap (b) one level out - there it was the REPORT arm, here it would be the
             * DRIVER). */
            o_PSMTXConcat(&s_cpu, TLS_CASE_M, TLS_CASE_M2, TLS_CASE_MTX);
            ret = 0u;
        } else if (fn == TLS_CASE_MCOPY) {
            o_atn_Matrix_copy(&s_cpu, TLS_CASE_MTX2, TLS_CASE_M2);
            ret = 0u;
        } else if (fn == TLS_CASE_MCONCAT) {
            o_atn_Matrix_concat(&s_cpu, TLS_CASE_MTX, TLS_CASE_M2, TLS_CASE_M);
            ret = 0u;
        } else if (fn == TLS_CASE_FOCUSMV) {
            /* AP-FM: the array walker over the three matrix leaves. The COUNT comes from the shared
             * generator, so the two sides cannot disagree about how many matrices they walk, and
             * count 0 is the case that proves the loop is test-first. */
            o_fn_8009A490(&s_cpu, TLS_CASE_FOCUS_OUT, TLS_CASE_FOCUS_A, TLS_CASE_FOCUS_B,
                          tls_case_focus_count(index), TLS_CASE_FOCUS_P);
            ret = 0u;
        } else if (fn == TLS_CASE_FOCUSIDX) {
            /* AP-FO: the indexed walker. The indices come from the shared permutation, so the two
             * sides cannot disagree about WHICH B matrix each output uses. */
            o_fn_8009A504(&s_cpu, TLS_CASE_FOCUS_OUT, TLS_CASE_FOCUS_A, TLS_CASE_FOCUS_B,
                          TLS_CASE_FOCUS_IDX, tls_case_focus_count(index), TLS_CASE_FOCUS_P);
            ret = 0u;
        } else if (fn == TLS_CASE_ALLOC) {
            /* AP-FN: the field context's allocator - the body `mem_alloc` dispatches into. Nothing
             * is returned by writing memory here: the payload is the DISPATCH LOG, filled by the same
             * stub the port reaches through `tls_guest_call5`, plus the returned value. */
            ret = o_fn_800832AC(&s_cpu, TLS_CASE_ALLOC_OBJ, tls_case_alloc_request(index),
                                tls_case_alloc_arg3(index), tls_case_alloc_kind(index));
        } else if (fn == TLS_CASE_MEMALLOC) {
            /* AP-FP: the third copy of the constructor plus the allocator's tail. The case owns the
             * cold/warm split, the poison and the answering set (`tls_case_write`), so this arm is
             * only the two argument registers - exactly as the retail body takes them. */
            ret = o_mem_alloc(&s_cpu, tls_case_ma_request(index), tls_case_ma_kind(index));
        } else if (fn == TLS_CASE_MEMTEX) {
            /* AP-FQ: the lockon target-texture update - four slots, and the alpha as BITS. */
            ret = o_atn_Lockon_updateTargetTextures(&s_cpu, TLS_CASE_MT_SELF,
                                                    tls_case_mt_target(index), TLS_CASE_MT_VEC,
                                                    tls_case_mt_alpha(index));
        } else if (fn == TLS_CASE_BLEND2) {
            /* AP-FR: the two-term blend. The COUNT comes from the shared generator and is 1..3 -
             * never 0, because the body's `bdnz` makes 0 a 2^32-iteration walk (see code_cases.h). */
            ret = o_fn_80099F74(&s_cpu, TLS_CASE_BLEND_REC, TLS_CASE_BLEND_SRC,
                                TLS_CASE_BLEND_OUT, tls_case_bl_count(index));
        } else if (fn == TLS_CASE_BLEND3) {
            ret = o_fn_8009A018(&s_cpu, TLS_CASE_BLEND_REC, TLS_CASE_BLEND_SRC,
                                TLS_CASE_BLEND_OUT, tls_case_bl_count(index));
        } else if (fn == TLS_CASE_DCZERO) {
            /* AP-FR: the dcbz range over a poisoned block; the two arguments are the case. */
            o_DCZeroRange(&s_cpu, TLS_CASE_DCZ + tls_case_dcz_offset(index),
                          tls_case_dcz_count(index));
            ret = 0u;
        } else if (fn == TLS_CASE_EVMGR) {
            ret = o_fn_80476130(&s_cpu, TLS_CASE_EVMGR_SELF);
        } else if (fn == TLS_CASE_RADARMV) {
            /* AP-FS: the indexed radar loop. The permutation comes from the shared generator, so a
             * wrong index is a differing word in a known position - and count 0 is the case that
             * proves the loop is test-first. */
            o_fn_80090834(&s_cpu, TLS_CASE_FOCUS_OUT, TLS_CASE_FOCUS_A, TLS_CASE_FOCUS_B,
                          TLS_CASE_FOCUS_IDX, tls_case_rd_count(index), TLS_CASE_FOCUS_P);
            ret = 0u;
        } else if (fn == TLS_CASE_RADARB) {
            o_fn_800908FC(&s_cpu, TLS_CASE_FOCUS_OUT, TLS_CASE_FOCUS_A, TLS_CASE_FOCUS_B,
                          tls_case_rd_count(index), TLS_CASE_FOCUS_P);
            ret = 0u;
        } else if (fn == TLS_CASE_DMAWAIT) {
            /* AP-FS: the DMA spin. HID2 is the operand; the model state is published into the same
             * three words the port writes, and the baseline is restored to PSE | LSQE because the
             * `psq_l` of every later matrix kind needs LSQE here. */
            u32 hid2 = tls_case_dm_hid2(index);
            u32 len = tls_case_dm_len(index);
            s_cpu.hid2 = hid2;
            o_fn_805ED5A0(&s_cpu, len);
            mem_write32(&s_cpu, TLS_CASE_MODEL + 0x0u, hid2);
            mem_write32(&s_cpu, TLS_CASE_MODEL + 0x4u, s_cpu.hid2);
            mem_write32(&s_cpu, TLS_CASE_MODEL + 0x8u, len);
            s_cpu.hid2 = PPC_HID2_PSE | PPC_HID2_LSQE;
            ret = 0u;
        } else if (fn == TLS_CASE_ARBLEND) {
            /* AP-FT: the accumulating radar leaf - scalar arithmetic, no `PSMTXConcat`. Its second
             * half reads the destination the first half wrote, so the case's poison is irrelevant
             * for count >= 1 and decisive for count 0. */
            o_fn_800909B0(&s_cpu, TLS_CASE_FOCUS_OUT, TLS_CASE_FOCUS_B, TLS_CASE_BLEND_REC,
                          tls_case_ar_count(index));
            ret = 0u;
        } else if (fn == TLS_CASE_ARBLEND3) {
            /* AP-FU: the three-term leaf. The destination is the POINTER WORD at TLS_CASE_AC_PP -
             * the case seeds it and the body advances it - so the report's first payload field is
             * that word and the second is the array it pointed at on entry. */
            o_fn_80090C58(&s_cpu, TLS_CASE_AC_PP, TLS_CASE_FOCUS_B, TLS_CASE_BLEND_REC,
                          tls_case_ac_count(index));
            ret = 0u;
        } else if (fn == TLS_CASE_ARBLEND4) {
            /* AP-FX: the FOUR-term leaf, and the same operand SHAPES as its three-term sibling with
             * a wider record: the destination is the pointer word at TLS_CASE_AC_PP, the four source
             * matrices are TLS_CASE_FOCUS_B, and the records are TLS_CASE_A4_REC at stride 0x24
             * (its own block, because 0x1c's block is 0x60 bytes and three 0x24 records need 0x6C
             * of room BEFORE the next case block starts). */
            o_fn_800910D4(&s_cpu, TLS_CASE_AC_PP, TLS_CASE_FOCUS_B, TLS_CASE_A4_REC,
                          tls_case_a4_count(index));
            ret = 0u;
        } else if (fn == TLS_CASE_MODELMTX) {
            /* AP-FY: THE ROOT. Its five borrowed callees are the RECORDERS `code_cases.h` defines
             * (the case plants their answers, which is how the branches are driven); everything else
             * it calls is a landed model in this file. `idx` is the case's index array when the row
             * says non-null and 0 when it says null - the body's own `cmpwi r27, 0` split. */
            o_atn_Model_updateMatrices(&s_cpu, TLS_CASE_MD_SELF, TLS_CASE_MD_R5,
                                       tls_case_md_bit(index, 1u) ? 0u : TLS_CASE_MD_IDX);
            ret = 0u;
        } else if (fn == TLS_CASE_LCDMAOUT || fn == TLS_CASE_LCDMAIN) {
            /* AP-FV: the two DMA programmers. Their observable is the model's own DMA_U/DMA_L, so
             * the driver publishes them into the same words the port's platform accessors feed -
             * zeroed by the case first, so a driver that forgot is a differing line.
             *
             * AP-GC: `fn_805ED400` takes the LOCKED CACHE first and main memory second (it LOADS),
             * `fn_805ED430` takes main memory first and the locked cache second (it STORES) - the
             * retail callers' own argument order. And FOUR more words are published, from THIS
             * model's decode, because the engine now moves bytes: the block count, the two
             * addresses and how many transfers this case ran. */
            u32 lc = tls_case_lcdma_lc(index);
            u32 ram = tls_case_lcdma_ram(index);
            unsigned before = s_o_dma_transfers;
            if (fn == TLS_CASE_LCDMAOUT)
                o_fn_805ED400(&s_cpu, lc, ram, tls_case_lcdma_block(index));
            else
                o_fn_805ED430(&s_cpu, ram, lc, tls_case_lcdma_block(index));
            mem_write32(&s_cpu, TLS_CASE_DMA_ST + 0x0u, s_o_dma_u);
            mem_write32(&s_cpu, TLS_CASE_DMA_ST + 0x4u, s_o_dma_l);
            mem_write32(&s_cpu, TLS_CASE_DMA_ST + 0x8u, o_dma_blocks());
            mem_write32(&s_cpu, TLS_CASE_DMA_ST + 0xcu, s_o_dma_l & ~0x0000001Fu);
            mem_write32(&s_cpu, TLS_CASE_DMA_ST + 0x10u, 0x80000000u | (s_o_dma_u & 0x1FFFFFE0u));
            mem_write32(&s_cpu, TLS_CASE_DMA_ST + 0x14u, s_o_dma_transfers - before);
            ret = 0u;
            /* AP-FW: the focus pipeline. `dstp` is the destination ARRAY for A0F8 and the ADDRESS of
             * the pointer word for A2C0; `cursor` is the RAM address whose low five bits pick the
             * record inside the locked-cache buffer, and the records themselves are SEEDED into the
             * locked cache by the case (no DMA is modelled - trap (PP)). */
        } else if (fn == TLS_CASE_FPA || fn == TLS_CASE_FPB) {
            if (fn == TLS_CASE_FPA)
                o_fn_8009A0F8(&s_cpu, TLS_CASE_FP_DST, TLS_CASE_FOCUS_B,
                              TLS_CASE_FP_SRC + tls_case_fp_align(index),
                              tls_case_fp_count(index));
            else
                o_fn_8009A2C0(&s_cpu, TLS_CASE_FP_PP, TLS_CASE_FOCUS_B,
                              TLS_CASE_FP_SRC + tls_case_fp_align(index),
                              tls_case_fp_count(index));
            ret = 0u;
        } else if (fn == TLS_CASE_DESTROY || fn == TLS_CASE_RELEASE) {
            /* AP-FH: the closure's tail. `dungeon_destroyContext` releases the five field contexts
             * and then, on a positive flag, does the guard-and-dispatch; `fn_80084E78` is driven
             * directly with all three flag classes (-1, 0, +1).
             *
             * AP-FM: THIS WAS `fn >= TLS_CASE_DESTROY`, AN OPEN RANGE, i.e. AP-FK trap (b) waiting
             * for the next kind - and AP-FM's kind is above it. It is now the CLOSED pair
             * (`DESTROY`, `RELEASE`), the same structural fix AP-FL made to the report arm's
             * interval: a kind added above cannot inherit this arm's body by existing. */
            u32 m = index / (unsigned int)TLS_CASE_KINDS;
            if (fn == TLS_CASE_DESTROY) {
                o_dungeon_destroyContext(&s_cpu, TLS_G_LBL_807C709C, (m & 1u) ? 1u : 0u);
                ret = 0u;
            } else {
                u32 flags[3] = { 0xFFFFFFFFu, 0u, 1u };
                ret = o_fn_80084E78(&s_cpu, TLS_CASE_DUNGEON, flags[m % 3u]);
            }
        } else if (fn == TLS_CASE_INITUSER) {
            /* AP-GE: THE ENTRY CHAIN. `__init_user` is a `void(void)` body, so there is no argument
             * to hand it and no return to compare - the compared line is the LOG the shared recording
             * stub fills, plus the three frame words the bodies write. Every `.ctors` entry the walk
             * reaches goes through `tls_case_guest_stub`, which is the same object the port's
             * `tls_guest_call` resolver reaches. */
            o___init_user(&s_cpu);
            ret = 0u;
        } else if (fn == TLS_CASE_HUDPROJ) {
            /* AP-GG: THE LAST BODY OF PHASE 1. Two pointer arguments and NO return, so `ret` stays 0
             * exactly as it does for the port's `void` body - the compared line is memory.
             *
             * THE TWO GLOBALS ARE READ, NOT PASSED. `lbl_8087EFB4` and `lbl_8087EF40` are pointer
             * WORDS in the image's `.bss`, and the case plants them at their own addresses (see the
             * seeding arm), so this model reads the same words the port's `&lbl_...` resolves to -
             * which means a wrong DEFSYM PLACEMENT is a differing line rather than a silent split.
             * That is the same instrument `port_code_price.py --check-addresses` applies statically:
             * the address is checked by being USED. */
            o_atn_HUD_projectWorldPoints(&s_cpu, TLS_CASE_HP_SELF, TLS_CASE_HP_OBJ);
            ret = 0u;
        } else if (fn == TLS_CASE_MAIN) {
            /* AP-GI: THE GAME'S `main`. No arguments and no return, so `ret` stays 0 exactly as it
             * does for the port's `void guest_main(void)` - the compared line is the CALL LOG the
             * body fills, the frame it writes and the clock struct it subtracts into. **THE CLOCK IS
             * PINNED HERE** from the case's own two constants, so this side's six reads per
             * iteration are the same numbers the platform's virtual clock returns once
             * `code_probe.c` pins the same base and step. */
            s_o_clock = (u64)TLS_CASE_MAIN_TICK_BASE;
            o_guest_main(&s_cpu);
            ret = 0u;
        } else if (fn == TLS_CASE_FIELD) {
            /* AP-GJ: THE LAZILY-BUILT ALLOCATOR. The same alternating sequence `code_probe.c` runs -
             * `mem_free`, `field_initGridPoints`, `mem_free`, ... - with each call freeing a
             * DIFFERENT 8-byte slot, and the COUNT from the case's second axis. The two bodies are
             * the same 107 instructions at a 0x5A0 offset, so alternating them is what makes a
             * transcription error in EITHER one a differing line rather than a shared one. */
            unsigned int k, calls = tls_case_fld_calls(index);
            unsigned int row = tls_case_fld_row(index);
            for (k = 0; k < calls; ++k) {
                u32 a = (u32)(TLS_CASE_FLD_BLK + (unsigned int)TLS_CASE_FLD_BLKSZ * row + 8u * k);
                if ((k & 1u) == 0u)
                    o_mem_free(&s_cpu, a);
                else
                    o_field_initGridPoints(&s_cpu, a);
            }
            ret = 0u;
        } else if (fn == TLS_CASE_MSL) {
            /* AP-GK: MSL's reference-count release - the same object the probe is handed, and the
             * same two dispatches through the SHARED recording stub (the port reaches them through
             * `tls_guest_call5`). */
            o_msl_releaseRefCount(&s_cpu, TLS_CASE_MSL_OBJ);
            ret = 0u;
        } else if (fn == TLS_CASE_GXLDIST) {
            /* AP-GY: `GXInitLightDistAttn` - the case planted the `__GXData` POINTER at the image's
             * own 0x80888718 and seeded BOTH fields (+0x254 and +0x5FC), so this side reads the same
             * two words the port's body does and the compared value is the guest memory it left
             * behind - the same handoff kind 58 makes, one field wider. */
            o_fn_80615D20(&s_cpu, tls_case_gxd_arg(index));
            ret = 0u;
        } else if (fn == TLS_CASE_MEMREALLOC) {
            /* AP-HD: `mem_realloc` - the same handoff kinds 43/44 make (the RECORD is at its own
             * image address, so there is nothing to plant: the case seeded it and both drivers read
             * it back from there), and the same call COUNT, because the `c` axis is the lazy guard's.
             * `ret` is the callee's r3 - the one value the body returns. */
            unsigned int k;
            for (k = 0; k < tls_case_rea_calls(index); ++k)
                ret = o_mem_realloc(&s_cpu, tls_case_rea_old(index), tls_case_rea_size(index));
        } else if (fn == TLS_CASE_GTXSCALE) {
            /* AP-HB: `GXSetTexCoordScaleManually` - the same handoff as AP-GY's and AP-HA's kinds
             * (the case planted the `__GXData` pointer at the image's own 0x80888718 and seeded
             * +0x254 and +0x5FC), so the compared value is the guest memory this model left behind.
             * What separates the three kinds is the WORDS, not the pointer: a 3-bit field at 16 with
             * ONE `ori 0x6` here, a 3-bit field at 4 with `oris 0x100 | ori 0x4` at kind 70, a 6-bit
             * field at 0 with `oris 0x400` at kind 72. `ret` is 0: the body returns nothing. */
            o_fn_80617200(&s_cpu, tls_case_gtx_arg(index));
            ret = 0u;
        } else if (fn == TLS_CASE_GXCURMTX) {
            /* AP-HA: `GXSetCurrentMtx` - the same handoff as AP-GY's kind, at the SAME two
             * displacements (+0x80 and +0x5FC) with a SIX-bit insert and a one-bit OR, so the two
             * kinds are told apart by the words they leave and not by the pointer they leave them
             * behind. `ret` is 0: the body returns nothing and r3 is an input. */
            o_fn_80618400(&s_cpu, tls_case_gxc_arg(index));
            ret = 0u;
        } else if (fn == TLS_CASE_GXGAMMA) {
            /* AP-GN: `fn_80615400` - the case planted the `__GXData` POINTER at the image's own
             * 0x80888718 and seeded the word at +0x23C, so this side reads the same two words the
             * port's body does and the compared value is the guest memory it left behind. */
            o_fn_80615400(&s_cpu, tls_case_gx_value(index));
            ret = 0u;
        } else if (fn == TLS_CASE_TEXEXT2) {
            /* AP-GR: `fn_806163E0` - the same object kind 61's sibling takes, and the same handoff. */
            ret = o_fn_806163E0(&s_cpu, tls_case_tx2_obj(index));
        } else if (fn == TLS_CASE_TEXEXT) {
            /* AP-GQ: `fn_806163C0` - the case planted TWO objects and this side is handed the same
             * one the probe is, so `ret` is the answer and the two input words are the case's. */
            ret = o_fn_806163C0(&s_cpu, tls_case_tx_obj(index));
        } else if (fn == TLS_CASE_VIDMODE) {
            /* AP-GP: `fn_80607120` - the case planted BOTH real words (the pending-bit word at the
             * image's own 0x8087FE98 and the latch at 0x8087FEA4) and poisoned the three words
             * between and after them, so this side reads the same guest memory the port's body does.
             * `ret` is r3 - the retail returns the argument unchanged on BOTH paths, so the return
             * word is a compared field and not a formality. */
            ret = o_fn_80607120(&s_cpu, tls_case_vm_value(index));
        } else if (fn == TLS_CASE_MODELSET) {
            /* AP-GO: `fn_800BDB40` - the case planted the default global at the image's own
             * 0x8087EFB8 and owns the object, including the ALIASED pointer half the rows use. */
            o_fn_800BDB40(&s_cpu, tls_case_gom_self(index), tls_case_gom_value(index));
            ret = 0u;
        } else if (fn == TLS_CASE_CLAMP) {
            /* AP-GM: `runtime_clampDouble` - the case wrote the input DOUBLE at TLS_CASE_CLAMP_X and
             * BOTH drivers load f1 from those same 8 bytes: `mem_read64` + memcpy here (the emitted
             * chunk's own `tls_ldf64` shape), `tls_bef64_ld` in the probe. The frame the body writes
             * into is the case's (`TLS_CASE_CLAMP_R1`, poisoned), so `cv=`/`fl=`/`fo=` are memory. */
            u64 bits = mem_read64(&s_cpu, TLS_CASE_CLAMP_X);
            __builtin_memcpy(&s_cpu.fpr[1], &bits, 8);
            ret = o_runtime_clampDouble(&s_cpu);
        } else if (fn == TLS_CASE_LCDISABLE) {
            /* AP-GL: `LCDisable` - the case seeds the ORACLE's own locked-cache array and its HID2
             * word from the same two bits the probe's arm seeds the PLATFORM from, then publishes the
             * same three words into the case's block (kind 12's idiom: the comparison is memory). */
            unsigned int slots = tls_case_lc_slots(index), k;
            s_o_hid2 = 0x10000000u | (tls_case_lc_bit(index, 0u) ? TLS_CASE_LC_OTHER : 0u);
            for (k = 0; k < TLS_CASE_LC_BLOCKS; ++k) s_o_lc_valid[k] = 0u;
            for (k = 0; k < slots; ++k) s_o_lc_valid[k] = 1u;
            s_o_lc_dcbi = 0u;
            o_LCDisable(&s_cpu);
            mem_write32(&s_cpu, TLS_CASE_LC_ST + 0x0u, s_o_hid2);
            mem_write32(&s_cpu, TLS_CASE_LC_ST + 0x4u, o_lc_valid_count());
            mem_write32(&s_cpu, TLS_CASE_LC_ST + 0x8u, s_o_lc_dcbi);
            ret = 0u;        } else if (fn == TLS_CASE_DOT || fn == TLS_CASE_SQUAREMAG || fn == TLS_CASE_MAG) {
            s_cpu.gpr[3] = TLS_CASE_A;
            s_cpu.gpr[4] = TLS_CASE_B;
            if (fn == TLS_CASE_DOT)
                ret = bits_of_f32(o_PSVECDotProduct(&s_cpu));
            else if (fn == TLS_CASE_SQUAREMAG)
                ret = bits_of_f32(o_PSVECSquareMag(&s_cpu));
            else
                ret = bits_of_f32(o_PSVECMag(&s_cpu));
        } else {
            /* A KIND WITH NO ARM IS A HARNESS HOLE, NOT A CASE. The old last branch was
             * `else` -> PSVECMag, so ANY kind without an arm above ran the vector magnitude - and
             * if the probe ran nothing at all, `ret` agreed (0 == 0) whenever the compared region
             * was not poisoned. Fail LOUDLY instead: the comparison cannot see this class on its
             * own (AP-FF trap (c), AP-FK trap (b), AP-FL's write arm - the third occurrence is why
             * this arm exists rather than another comment). */
            __builtin_printf("ORACLE: no arm for kind %d at index %u - a kind that is not listed\n"
                             "        here would run ANOTHER body's code in its place\n", fn, index);
            return 2;
        }
        tls_case_report(index, load_word, ret);
    }
    return 0;
}


/* ---- `fn_800909B0(dst, src, rec, count)` - the third radar leaf, retail 0x800909B0 ----------
 * SCALAR single-precision, not `PSMTXConcat`: per 0x14-byte record, twelve `lfs`/`fmuls`/`stfs`
 * triples write `src[rec[+4]] * rec[+8]` into the destination, and twelve
 * `lfs`/`fmuls`/`fadds`/`stfs` triples ADD `src[rec[+0xc]] * rec[+0x10]` to it.
 *
 * THE RETAIL'S REGISTER JUGGLING IS NOT LOAD-BEARING, AND THAT IS WHY THIS READING IS DRIVEN BY A
 * TABLE RATHER THAN BY 170 HAND-WRITTEN LINES: every product is computed before any `fadds` runs, so
 * which f24..f31/f0/f7 each product lands in is INTERNAL. What IS observable is which matrix offset
 * each product reads and which destination word it is stored to - and the tables below are the
 * retail's own mapping, read out of the instruction stream, with the register numbers kept in them
 * so a reader can compare them against `port_retail.py`. A port that read the wrong offset, or
 * published slot k to the wrong word, differs; a port that used a different internal register would
 * not, and could not. */
static const struct { u8 reg; u8 off; } s_ar_prod[12] = {
    /* the retail's twelve `fmuls`, in slot order, with the register each product lands in:
     *   slot 0  f9  <- m[0]   @0x800909D0     slot 6  f30 <- m[6]   @0x80090A54
     *   slot 1  f10 <- m[1]   @0x80090A24     slot 7  f31 <- m[7]   @0x80090A4C
     *   slot 2  f11 <- m[2]   @0x80090A2C     slot 8  f28 <- m[8]   @0x80090A64
     *   slot 3  f12 <- m[3]   @0x80090A34     slot 9  f27 <- m[9]   @0x80090A5C
     *   slot 4  f13 <- m[4]   @0x80090A3C     slot 10 f0  <- m[10]  @0x80090A74
     *   slot 5  f29 <- m[5]   @0x80090A44     slot 11 f7  <- m[11]  @0x80090A6C  */
    { 9u, 0u }, { 10u, 4u }, { 11u, 8u }, { 12u, 12u }, { 13u, 16u }, { 29u, 20u },
    { 30u, 24u }, { 31u, 28u }, { 28u, 32u }, { 27u, 36u }, { 0u, 40u }, { 7u, 44u }
};
static void o_stfs(CPUState* c, u8 d, u32 ea) {
    f32 v = (f32)c->fpr[d];
    u32 bits;
    __builtin_memcpy(&bits, &v, 4);
    mem_write32(c, ea, bits);                    /* stfs: dolrecomp_f32_to_bits(fpr[d]) */
}

/* THE SECOND HALF'S REGISTER ASSIGNMENT IS DIFFERENT, AND THAT IS THE FINDING OF THIS MODEL. MWCC
 * reassigns across the two halves - slot 9's product is f27 in the FIRST half (@0x80090A5C) and f11
 * in the SECOND (@0x80090B48), and f27 is the WEIGHT register there - so a table copied from the
 * first half destroys the weight and silently corrupts the last two slots. This model's FIRST
 * version did exactly that and the comparison caught it in slots 7, 10 and 11 (see §27);
 * `port/code/radar.c` was right because it was transcribed instruction by instruction.
 *   slot 0 f28, 1 f26, 2 f25, 3 f24, 4 f0, 5 f7, 6 f8, 7 f9, 8 f10, 9 f11, 10 f12, 11 f13
 * and the accumulator the retail uses for slots 4..11 is f0, which collides with slot 4's OWN
 * product - the retail reads it as `fadds f0, f31, f0` (@0x80090BA0), i.e. f31 holds the destination
 * word and f0 the product. This model uses f31 for all twelve accumulators, which is the same
 * arithmetic without the collision, and no second-half product is in f31. */
static const u8 s_ar_prod2[12] = { 28u, 26u, 25u, 24u, 0u, 7u, 8u, 9u, 10u, 11u, 12u, 13u };

static void o_fn_800909B0(CPUState* c, u32 dst, u32 src, u32 rec, u32 count) {
    u32 r1 = 0x81000000u;                    /* the frame temp the retail uses at r1+0x38 */
    u32 ctr = count;
    u32 k;

    if ((s32)count <= 0)                         /* cmpwi r6, 0 ; ble  @0x800909B8 */
        return;
    do {
        u32 r0 = mem_read32(c, rec + 4u);              /* lwz r0, 4(r5)     @0x800909BC */
        u32 m;
        o_lfs(c, 8, rec + 8u);                         /* lfs f8, 8(r5) = w1 @0x800909C4 */
        r0 = r0 * 0x30u;                               /* mulli r0, r0, 0x30 */
        m = src + r0;                                  /* add r6, r4, r0     @0x800909C8 */

        for (k = 0u; k < 12u; ++k) {                   /* the twelve lfs / fmuls triples */
            o_lfs(c, 20, m + s_ar_prod[k].off);         /* lfs f20, <off>(r6) - or lfsx for m[0] */
            ppc_fmuls(c, s_ar_prod[k].reg, 20u, 8u);    /* fmuls f<reg>, f20, f8 */
            o_stfs(c, s_ar_prod[k].reg, r1 + 0x38u + 4u * k);   /* stfs f<reg>, 56+4k(r1) */
        }
        for (k = 0u; k < 0x30u; k += 8u) {             /* six psq_l / psq_st pairs -> the dst */
            ppc_psq_load(c, (u8)(1u + k / 8u), r1 + 0x38u + k, false, 0u, false, 0u);
            ppc_psq_store(c, (u8)(1u + k / 8u), dst + k, false, 0u, false, 0u);
        }

        r0 = mem_read32(c, rec + 12u);                 /* lwz r0, 12(r5)     @0x80090AD4 */
        o_lfs(c, 27, rec + 16u);                       /* lfs f27, 16(r5) = w2 @0x80090AD8 */
        r0 = r0 * 0x30u;
        m = src + r0;                                  /* add r6, r4, r0     @0x80090AE0 */
        for (k = 0u; k < 12u; ++k) {                   /* the second twelve, same slots */
            o_lfs(c, 20, m + s_ar_prod[k].off);
            ppc_fmuls(c, s_ar_prod2[k], 20u, 27u);       /* fmuls f<reg>, f20, f27 */
            o_stfs(c, s_ar_prod[k].reg, r1 + 0x8u + 4u * k);    /* stfs f<reg>, 8+4k(r1) */
        }
        for (k = 0u; k < 12u; ++k) {                   /* dst[k] = fadds(dst[k], product_k) */
            o_lfs(c, 31, dst + 4u * k);                /* lfs f31, 4k(r3) */
            ppc_fadds(c, 31, 31, s_ar_prod2[k]);       /* fadds f31, f31, f<reg> */
            o_stfs(c, 31, dst + 4u * k);               /* stfs f31, 4k(r3) */
        }
        rec += 0x14u;                                  /* addi r5, r5, 0x14  @0x80090B40 */
        dst += 0x30u;                                  /* addi r3, r3, 0x30  @0x80090B4C */
    } while (--ctr != 0u);                             /* bc 16, 0, 0x80090A00 @0x80090B50 */
}

/* ---- `fn_80090C58(dstp, src, rec, count)` - the FOURTH radar leaf, retail 0x80090C58 -------------
 * AP-FU (BATCH 19). `fn_800909B0` with a third term, and its destination is not an argument: r3 is
 * the ADDRESS of the caller's 4-byte pointer word, the body reloads `*(u32*)r3` three times per
 * record and finally stores `+0x30` back.
 *
 * THIS MODEL IS ONE LINE PER INSTRUCTION WITH EXPLICIT REGISTER NUMBERS, deliberately, and that is
 * the batch's design answer to AP-FT's two traps rather than an accident of size. AP-FT's model was
 * TABLE-DRIVEN on the (correct) argument that every product is computed before any `fadds` runs, so
 * which internal register a product lands in is unobservable - and the table was still wrong, twice,
 * because MWCC reassigns across the halves of the same body (trap (OOO)) and because a "scratch"
 * register was one half's product register (trap (PPP)). This body has THREE assignment regions in
 * one iteration: `f28` is wB and then B[9]*wB (the last read of wB, @0x80090DE4), `f0` is wC and then
 * the third term's slot 2 (@0x80090F08, after the slot 5 and slot 3 multiplies), and `f8`/`f15` are
 * the SECOND term's slot 0 and slot 10 before they are the THIRD term's slot 1 and slots 10/8/6. A
 * model that is a table of slots cannot express any of that, so this one is a transcription of the
 * instruction stream and the PORT is the independent second reading (it keeps one C local per
 * register for the same reason, but its arithmetic runs through `tls_fmuls`/`tls_fadds`).
 *
 * The three temps are the retail's own frame: r1+0x68 (term 1, published by six `psq_st` pairs),
 * r1+0x38 (term 2, DEAD) and r1+0x08 (term 3, DEAD). `r1 = 0x81000000` is MEM1 above the image, the
 * same choice AP-FT made; nothing in the case generator places anything there. */
static void o_fn_80090C58(CPUState* c, u32 pp, u32 src, u32 rec, u32 count) {
    u32 r1 = 0x81000000u;                            /* the frame: temps at r1+0x68 / +0x38 / +0x08 */
    u32 r3 = pp, r4 = src, r5 = rec;
    u32 r0, r6, r7, r9, k;
    u32 ctr = count;

    if ((s32)count <= 0)                                 /* cmpwi r6, 0 ; bc 4,1 (ble)  @0x80090CF0 */
        return;
    do {
        /* ---- the FIRST term: 12 lfs/fmuls triples, written to r1+0x68 and published by psq ----- */
        r6 = mem_read32(c, r5 + 4u);                 /* lwz   r6, 4(r5)      @0x80090CF4 */
        r0 = mem_read32(c, r5 + 12u);                /* lwz   r0, 12(r5)     @0x80090CF8 */
        r6 = r6 * 0x30u;                             /* mulli r6, r6, 48     @0x80090CFC */
        o_lfs(c, 8, r5 + 8u);                        /* lfs   f8, 8(r5)   wA @0x80090D00 */
        r7 = mem_read32(c, r3);                      /* lwz   r7, 0(r3)   dst @0x80090D04 */
        o_lfs(c, 28, r5 + 16u);                      /* lfs   f28, 16(r5) wB @0x80090D08 */
        r6 = r4 + r6;                                /* add   r6, r4, r6 = A @0x80090D0C */
        o_lfs(c, 7, r6 + 4u);                        /* lfs   f7, 4(r6)      @0x80090D10 */
        r0 = r0 * 0x30u;                             /* mulli r0, r0, 48     @0x80090D14 */
        o_lfs(c, 0, r6 + 0u);                        /* lfs   f0, 0(r6)      @0x80090D18 */
        ppc_fmuls(c, 15u, 7u, 8u);                   /* fmuls f15, f7, f8    @0x80090D1C */
        o_lfs(c, 7, r6 + 12u);                       /* lfs   f7, 12(r6)     @0x80090D20 */
        ppc_fmuls(c, 16u, 0u, 8u);                   /* fmuls f16, f0, f8    @0x80090D24 */
        o_lfs(c, 0, r6 + 8u);                        /* lfs   f0, 8(r6)      @0x80090D28 */
        ppc_fmuls(c, 24u, 7u, 8u);                   /* fmuls f24, f7, f8    @0x80090D2C */
        o_lfs(c, 7, r6 + 20u);                       /* lfs   f7, 20(r6)     @0x80090D30 */
        ppc_fmuls(c, 25u, 0u, 8u);                   /* fmuls f25, f0, f8    @0x80090D34 */
        o_lfs(c, 0, r6 + 16u);                       /* lfs   f0, 16(r6)     @0x80090D38 */
        ppc_fmuls(c, 22u, 7u, 8u);                   /* fmuls f22, f7, f8    @0x80090D3C */
        o_lfs(c, 7, r6 + 28u);                       /* lfs   f7, 28(r6)     @0x80090D40 */
        ppc_fmuls(c, 23u, 0u, 8u);                   /* fmuls f23, f0, f8    @0x80090D44 */
        o_lfs(c, 0, r6 + 24u);                       /* lfs   f0, 24(r6)     @0x80090D48 */
        ppc_fmuls(c, 20u, 7u, 8u);                   /* fmuls f20, f7, f8    @0x80090D4C */
        o_lfs(c, 7, r6 + 36u);                       /* lfs   f7, 36(r6)     @0x80090D50 */
        r9 = r4 + r0;                                /* add   r9, r4, r0 = B @0x80090D54 */
        ppc_fmuls(c, 21u, 0u, 8u);                   /* fmuls f21, f0, f8    @0x80090D58 */
        ppc_fmuls(c, 18u, 7u, 8u);                   /* fmuls f18, f7, f8    @0x80090D5C */
        o_lfs(c, 0, r6 + 32u);                       /* lfs   f0, 32(r6)     @0x80090D60 */
        ppc_fmuls(c, 19u, 0u, 8u);                   /* fmuls f19, f0, f8    @0x80090D64 */
        o_lfs(c, 7, r6 + 44u);                       /* lfs   f7, 44(r6)     @0x80090D68 */
        o_lfs(c, 0, r6 + 40u);                       /* lfs   f0, 40(r6)     @0x80090D6C */
        ppc_fmuls(c, 7u, 7u, 8u);                    /* fmuls f7, f7, f8 (11)@0x80090D70 */

        /* the second term's twelve products, interleaved with the first term's last two */
        o_lfs(c, 9, r9 + 32u);                       /* lfs   f9, 32(r9)     @0x80090D74 */
        ppc_fmuls(c, 0u, 0u, 8u);                    /* fmuls f0, f0, f8 (10)@0x80090D78 */
        ppc_fmuls(c, 29u, 9u, 28u);                  /* fmuls f29, f9, f28   @0x80090D7C */
        o_lfs(c, 8, r9 + 28u);                       /* lfs   f8, 28(r9)     @0x80090D80 */
        o_lfs(c, 10, r9 + 24u);                      /* lfs   f10, 24(r9)    @0x80090D84 */
        ppc_fmuls(c, 30u, 8u, 28u);                  /* fmuls f30, f8, f28   @0x80090D88 */
        o_lfs(c, 9, r9 + 20u);                       /* lfs   f9, 20(r9)     @0x80090D8C */
        ppc_fmuls(c, 31u, 10u, 28u);                 /* fmuls f31, f10, f28  @0x80090D90 */
        ppc_fmuls(c, 13u, 9u, 28u);                  /* fmuls f13, f9, f28   @0x80090D94 */
        o_lfs(c, 8, r9 + 16u);                       /* lfs   f8, 16(r9)     @0x80090D98 */
        o_lfs(c, 11, r9 + 12u);                      /* lfs   f11, 12(r9)    @0x80090D9C */
        ppc_fmuls(c, 12u, 8u, 28u);                  /* fmuls f12, f8, f28   @0x80090DA0 */
        o_lfs(c, 10, r9 + 8u);                       /* lfs   f10, 8(r9)     @0x80090DA4 */
        o_lfs(c, 9, r9 + 4u);                        /* lfs   f9, 4(r9)      @0x80090DA8 */
        o_lfs(c, 8, r4 + r0);                        /* lfsx  f8, r4, r0 =B[0] @0x80090DAC */
        ppc_fmuls(c, 11u, 11u, 28u);                 /* fmuls f11, f11, f28  @0x80090DB0 */
        o_lfs(c, 26, r9 + 44u);                      /* lfs   f26, 44(r9)    @0x80090DB4 */
        o_lfs(c, 27, r9 + 40u);                      /* lfs   f27, 40(r9)    @0x80090DB8 */
        ppc_fmuls(c, 10u, 10u, 28u);                 /* fmuls f10, f10, f28  @0x80090DBC */
        ppc_fmuls(c, 9u, 9u, 28u);                   /* fmuls f9, f9, f28    @0x80090DC0 */
        o_stfs(c, 16, r1 + 0x68u + 0u);              /* stfs  f16, 104(r1)   @0x80090DC4 */
        ppc_fmuls(c, 8u, 8u, 28u);                   /* fmuls f8, f8, f28    @0x80090DC8 */
        o_lfs(c, 17, r9 + 36u);                      /* lfs   f17, 36(r9)    @0x80090DCC */
        o_stfs(c, 15, r1 + 0x68u + 4u);              /* stfs  f15, 108(r1)   @0x80090DD0 */
        ppc_fmuls(c, 26u, 26u, 28u);                 /* fmuls f26, f26, f28  @0x80090DD4 */
        ppc_fmuls(c, 27u, 27u, 28u);                 /* fmuls f27, f27, f28  @0x80090DDC */
        o_stfs(c, 25, r1 + 0x68u + 8u);              /* stfs  f25, 112(r1)   @0x80090DE0 */
        ppc_fmuls(c, 28u, 17u, 28u);                 /* fmuls f28, f17, f28 - LAST read of wB @0x80090DE4 */
        o_stfs(c, 24, r1 + 0x68u + 12u);             /* stfs  f24, 116(r1)   @0x80090DE8 */
        o_stfs(c, 23, r1 + 0x68u + 16u);             /* stfs  f23, 120(r1)   @0x80090DF4 */
        o_stfs(c, 22, r1 + 0x68u + 20u);             /* stfs  f22, 124(r1)   @0x80090DF8 */
        o_stfs(c, 21, r1 + 0x68u + 24u);             /* stfs  f21, 128(r1)   @0x80090E04 */
        o_stfs(c, 20, r1 + 0x68u + 28u);             /* stfs  f20, 132(r1)   @0x80090E08 */
        o_stfs(c, 19, r1 + 0x68u + 32u);             /* stfs  f19, 136(r1)   @0x80090E14 */
        o_stfs(c, 18, r1 + 0x68u + 36u);             /* stfs  f18, 140(r1)   @0x80090E18 */
        o_stfs(c, 0,  r1 + 0x68u + 40u);             /* stfs  f0,  144(r1)   @0x80090E24 */
        o_stfs(c, 7,  r1 + 0x68u + 44u);             /* stfs  f7,  148(r1)   @0x80090E28 */
        for (k = 0u; k < 0x30u; k += 8u) {           /* the six psq_l / psq_st pairs -> the dst */
            ppc_psq_load(c, (u8)(1u + k / 8u), r1 + 0x68u + k, false, 0u, false, 0u);
            ppc_psq_store(c, (u8)(1u + k / 8u), r7 + k, false, 0u, false, 0u);
        }

        /* the second term's twelve products to their DEAD temp */
        o_stfs(c, 8,  r1 + 0x38u + 0u);              /* stfs  f8,  56(r1)    @0x80090E38 */
        o_stfs(c, 9,  r1 + 0x38u + 4u);              /* stfs  f9,  60(r1)    @0x80090E3C */
        o_stfs(c, 10, r1 + 0x38u + 8u);              /* stfs  f10, 64(r1)    @0x80090E40 */
        o_stfs(c, 11, r1 + 0x38u + 12u);             /* stfs  f11, 68(r1)    @0x80090E44 */
        o_stfs(c, 12, r1 + 0x38u + 16u);             /* stfs  f12, 72(r1)    @0x80090E48 */
        o_stfs(c, 13, r1 + 0x38u + 20u);             /* stfs  f13, 76(r1)    @0x80090E4C */
        o_stfs(c, 31, r1 + 0x38u + 24u);             /* stfs  f31, 80(r1)    @0x80090E50 */
        o_stfs(c, 30, r1 + 0x38u + 28u);             /* stfs  f30, 84(r1)    @0x80090E54 */
        o_stfs(c, 29, r1 + 0x38u + 32u);             /* stfs  f29, 88(r1)    @0x80090E58 */

        /* ---- the SECOND term is added to what the first wrote, while the THIRD is multiplied ---- */
        r6 = mem_read32(c, r3);                      /* lwz   r6, 0(r3)   dst @0x80090E5C */
        r0 = mem_read32(c, r5 + 20u);                /* lwz   r0, 20(r5)     @0x80090E60 */
        o_lfs(c, 7, r6 + 0u);                        /* lfs   f7, 0(r6)      @0x80090E64 */
        r0 = r0 * 0x30u;                             /* mulli r0, r0, 48     @0x80090E68 */
        o_lfs(c, 0, r5 + 24u);                       /* lfs   f0, 24(r5)  wC @0x80090E6C */
        ppc_fadds(c, 7u, 7u, 8u);                    /* fadds f7, f7, f8     @0x80090E70 */
        o_stfs(c, 28, r1 + 0x38u + 36u);             /* stfs  f28, 92(r1)    @0x80090E74 */
        o_stfs(c, 7, r6 + 0u);                       /* stfs  f7, 0(r6)      @0x80090E78 */
        r7 = r4 + r0;                                /* add   r7, r4, r0 = C @0x80090E7C */
        o_lfs(c, 7, r4 + r0);                        /* lfsx  f7, r4, r0 =C[0] @0x80090E80 */
        o_lfs(c, 15, r6 + 4u);                       /* lfs   f15, 4(r6)     @0x80090E84 */
        ppc_fmuls(c, 7u, 7u, 0u);                    /* fmuls f7, f7, f0     @0x80090E88 */
        o_lfs(c, 8, r7 + 4u);                        /* lfs   f8, 4(r7)      @0x80090E8C */
        ppc_fadds(c, 16u, 15u, 9u);                  /* fadds f16, f15, f9   @0x80090E90 */
        o_lfs(c, 9, r7 + 44u);                       /* lfs   f9, 44(r7)     @0x80090E94 */
        o_lfs(c, 15, r7 + 40u);                      /* lfs   f15, 40(r7)    @0x80090E98 */
        ppc_fmuls(c, 8u, 8u, 0u);                    /* fmuls f8, f8, f0     @0x80090E9C */
        o_stfs(c, 16, r6 + 4u);                      /* stfs  f16, 4(r6)     @0x80090EA0 */
        ppc_fmuls(c, 20u, 9u, 0u);                   /* fmuls f20, f9, f0    @0x80090EA4 */
        ppc_fmuls(c, 19u, 15u, 0u);                  /* fmuls f19, f15, f0   @0x80090EA8 */
        o_lfs(c, 9, r7 + 36u);                       /* lfs   f9, 36(r7)     @0x80090EAC */
        o_lfs(c, 16, r6 + 8u);                       /* lfs   f16, 8(r6)     @0x80090EB0 */
        ppc_fmuls(c, 18u, 9u, 0u);                   /* fmuls f18, f9, f0    @0x80090EB4 */
        o_lfs(c, 15, r7 + 32u);                      /* lfs   f15, 32(r7)    @0x80090EB8 */
        ppc_fadds(c, 16u, 16u, 10u);                 /* fadds f16, f16, f10  @0x80090EBC */
        ppc_fmuls(c, 17u, 15u, 0u);                  /* fmuls f17, f15, f0   @0x80090EC0 */
        o_lfs(c, 9, r7 + 24u);                       /* lfs   f9, 24(r7)     @0x80090EC4 */
        o_stfs(c, 16, r6 + 8u);                      /* stfs  f16, 8(r6)     @0x80090EC8 */
        ppc_fmuls(c, 15u, 9u, 0u);                   /* fmuls f15, f9, f0    @0x80090ECC */
        o_lfs(c, 10, r7 + 28u);                      /* lfs   f10, 28(r7)    @0x80090ED0 */
        o_lfs(c, 21, r6 + 12u);                      /* lfs   f21, 12(r6)    @0x80090ED4 */
        ppc_fmuls(c, 16u, 10u, 0u);                  /* fmuls f16, f10, f0   @0x80090ED8 */
        o_lfs(c, 10, r7 + 16u);                      /* lfs   f10, 16(r7)    @0x80090EDC */
        ppc_fadds(c, 11u, 21u, 11u);                 /* fadds f11, f21, f11  @0x80090EE0 */
        o_lfs(c, 22, r7 + 20u);                      /* lfs   f22, 20(r7)    @0x80090EE4 */
        ppc_fmuls(c, 10u, 10u, 0u);                  /* fmuls f10, f10, f0   @0x80090EE8 */
        o_stfs(c, 11, r6 + 12u);                     /* stfs  f11, 12(r6)    @0x80090EEC */
        ppc_fmuls(c, 11u, 22u, 0u);                  /* fmuls f11, f22, f0   @0x80090EF0 */
        o_lfs(c, 9, r7 + 12u);                       /* lfs   f9, 12(r7)     @0x80090EF4 */
        o_lfs(c, 22, r6 + 16u);                      /* lfs   f22, 16(r6)    @0x80090EF8 */
        ppc_fmuls(c, 9u, 9u, 0u);                    /* fmuls f9, f9, f0     @0x80090EFC */
        o_lfs(c, 21, r7 + 8u);                       /* lfs   f21, 8(r7)     @0x80090F00 */
        ppc_fadds(c, 12u, 22u, 12u);                 /* fadds f12, f22, f12  @0x80090F04 */
        ppc_fmuls(c, 0u, 21u, 0u);                   /* fmuls f0, f21, f0 - LAST read of wC @0x80090F08 */
        o_stfs(c, 7,  r1 + 0x08u + 0u);              /* stfs  f7,  8(r1)     @0x80090F0C */
        o_stfs(c, 12, r6 + 16u);                     /* stfs  f12, 16(r6)    @0x80090F10 */
        o_lfs(c, 12, r6 + 20u);                      /* lfs   f12, 20(r6)    @0x80090F14 */
        o_stfs(c, 27, r1 + 0x38u + 40u);             /* stfs  f27, 96(r1)    @0x80090F18 */
        ppc_fadds(c, 12u, 12u, 13u);                 /* fadds f12, f12, f13  @0x80090F1C */
        o_stfs(c, 26, r1 + 0x38u + 44u);             /* stfs  f26, 100(r1)   @0x80090F20 */
        o_stfs(c, 12, r6 + 20u);                     /* stfs  f12, 20(r6)    @0x80090F24 */
        o_lfs(c, 12, r6 + 24u);                      /* lfs   f12, 24(r6)    @0x80090F28 */
        o_stfs(c, 8,  r1 + 0x08u + 4u);              /* stfs  f8,  12(r1)    @0x80090F2C */
        ppc_fadds(c, 12u, 12u, 31u);                 /* fadds f12, f12, f31  @0x80090F30 */
        o_stfs(c, 0,  r1 + 0x08u + 8u);              /* stfs  f0,  16(r1)    @0x80090F34 */
        o_stfs(c, 12, r6 + 24u);                     /* stfs  f12, 24(r6)    @0x80090F38 */
        o_lfs(c, 12, r6 + 28u);                      /* lfs   f12, 28(r6)    @0x80090F3C */
        o_stfs(c, 9,  r1 + 0x08u + 12u);             /* stfs  f9,  20(r1)    @0x80090F40 */
        ppc_fadds(c, 12u, 12u, 30u);                 /* fadds f12, f12, f30  @0x80090F44 */
        o_stfs(c, 10, r1 + 0x08u + 16u);             /* stfs  f10, 24(r1)    @0x80090F48 */
        o_stfs(c, 12, r6 + 28u);                     /* stfs  f12, 28(r6)    @0x80090F4C */
        o_lfs(c, 12, r6 + 32u);                      /* lfs   f12, 32(r6)    @0x80090F50 */
        o_stfs(c, 11, r1 + 0x08u + 20u);             /* stfs  f11, 28(r1)    @0x80090F54 */
        ppc_fadds(c, 12u, 12u, 29u);                 /* fadds f12, f12, f29  @0x80090F58 */
        o_stfs(c, 15, r1 + 0x08u + 24u);             /* stfs  f15, 32(r1)    @0x80090F5C */
        o_stfs(c, 12, r6 + 32u);                     /* stfs  f12, 32(r6)    @0x80090F60 */
        o_lfs(c, 12, r6 + 36u);                      /* lfs   f12, 36(r6)    @0x80090F64 */
        o_stfs(c, 16, r1 + 0x08u + 28u);             /* stfs  f16, 36(r1)    @0x80090F68 */
        ppc_fadds(c, 12u, 12u, 28u);                 /* fadds f12, f12, f28  @0x80090F6C */
        o_stfs(c, 17, r1 + 0x08u + 32u);             /* stfs  f17, 40(r1)    @0x80090F70 */
        o_stfs(c, 12, r6 + 36u);                     /* stfs  f12, 36(r6)    @0x80090F74 */
        o_lfs(c, 12, r6 + 40u);                      /* lfs   f12, 40(r6)    @0x80090F78 */
        o_stfs(c, 18, r1 + 0x08u + 36u);             /* stfs  f18, 44(r1)    @0x80090F7C */
        ppc_fadds(c, 12u, 12u, 27u);                 /* fadds f12, f12, f27  @0x80090F80 */
        o_stfs(c, 19, r1 + 0x08u + 40u);             /* stfs  f19, 48(r1)    @0x80090F84 */
        o_stfs(c, 12, r6 + 40u);                     /* stfs  f12, 40(r6)    @0x80090F88 */
        o_lfs(c, 12, r6 + 44u);                      /* lfs   f12, 44(r6)    @0x80090F8C */
        o_stfs(c, 20, r1 + 0x08u + 44u);             /* stfs  f20, 52(r1)    @0x80090F90 */
        ppc_fadds(c, 12u, 12u, 26u);                 /* fadds f12, f12, f26  @0x80090F94 */
        o_stfs(c, 12, r6 + 44u);                     /* stfs  f12, 44(r6)    @0x80090F98 */

        /* ---- the THIRD term is added, and the pointer is the last thing written ---------------- */
        r6 = mem_read32(c, r3);                      /* lwz   r6, 0(r3)   dst @0x80090F9C */
        o_lfs(c, 12, r6 + 0u);                       /* lfs   f12, 0(r6)     @0x80090FA0 */
        ppc_fadds(c, 7u, 12u, 7u);                   /* fadds f7, f12, f7    @0x80090FA4 */
        o_stfs(c, 7, r6 + 0u);                       /* stfs  f7, 0(r6)      @0x80090FA8 */
        o_lfs(c, 7, r6 + 4u);                        /* lfs   f7, 4(r6)      @0x80090FAC */
        ppc_fadds(c, 7u, 7u, 8u);                    /* fadds f7, f7, f8     @0x80090FB0 */
        o_stfs(c, 7, r6 + 4u);                       /* stfs  f7, 4(r6)      @0x80090FB4 */
        o_lfs(c, 7, r6 + 8u);                        /* lfs   f7, 8(r6)      @0x80090FB8 */
        r5 += 0x1cu;                                 /* addi  r5, r5, 28     @0x80090FBC */
        ppc_fadds(c, 0u, 7u, 0u);                    /* fadds f0, f7, f0     @0x80090FC0 */
        o_stfs(c, 0, r6 + 8u);                       /* stfs  f0, 8(r6)      @0x80090FC4 */
        o_lfs(c, 0, r6 + 12u);                       /* lfs   f0, 12(r6)     @0x80090FC8 */
        ppc_fadds(c, 0u, 0u, 9u);                    /* fadds f0, f0, f9     @0x80090FCC */
        o_stfs(c, 0, r6 + 12u);                      /* stfs  f0, 12(r6)     @0x80090FD0 */
        o_lfs(c, 0, r6 + 16u);                       /* lfs   f0, 16(r6)     @0x80090FD4 */
        ppc_fadds(c, 0u, 0u, 10u);                   /* fadds f0, f0, f10    @0x80090FD8 */
        o_stfs(c, 0, r6 + 16u);                      /* stfs  f0, 16(r6)     @0x80090FDC */
        o_lfs(c, 0, r6 + 20u);                       /* lfs   f0, 20(r6)     @0x80090FE0 */
        ppc_fadds(c, 0u, 0u, 11u);                   /* fadds f0, f0, f11    @0x80090FE4 */
        o_stfs(c, 0, r6 + 20u);                      /* stfs  f0, 20(r6)     @0x80090FE8 */
        o_lfs(c, 0, r6 + 24u);                       /* lfs   f0, 24(r6)     @0x80090FEC */
        ppc_fadds(c, 0u, 0u, 15u);                   /* fadds f0, f0, f15    @0x80090FF0 */
        o_stfs(c, 0, r6 + 24u);                      /* stfs  f0, 24(r6)     @0x80090FF4 */
        o_lfs(c, 0, r6 + 28u);                       /* lfs   f0, 28(r6)     @0x80090FF8 */
        ppc_fadds(c, 0u, 0u, 16u);                   /* fadds f0, f0, f16    @0x80090FFC */
        o_stfs(c, 0, r6 + 28u);                      /* stfs  f0, 28(r6)     @0x80091000 */
        o_lfs(c, 0, r6 + 32u);                       /* lfs   f0, 32(r6)     @0x80091004 */
        ppc_fadds(c, 0u, 0u, 17u);                   /* fadds f0, f0, f17    @0x80091008 */
        o_stfs(c, 0, r6 + 32u);                      /* stfs  f0, 32(r6)     @0x8009100C */
        o_lfs(c, 0, r6 + 36u);                       /* lfs   f0, 36(r6)     @0x80091010 */
        ppc_fadds(c, 0u, 0u, 18u);                   /* fadds f0, f0, f18    @0x80091014 */
        o_stfs(c, 0, r6 + 36u);                      /* stfs  f0, 36(r6)     @0x80091018 */
        o_lfs(c, 0, r6 + 40u);                       /* lfs   f0, 40(r6)     @0x8009101C */
        ppc_fadds(c, 0u, 0u, 19u);                   /* fadds f0, f0, f19    @0x80091020 */
        o_stfs(c, 0, r6 + 40u);                      /* stfs  f0, 40(r6)     @0x80091024 */
        o_lfs(c, 0, r6 + 44u);                       /* lfs   f0, 44(r6)     @0x80091028 */
        ppc_fadds(c, 0u, 0u, 20u);                   /* fadds f0, f0, f20    @0x8009102C */
        o_stfs(c, 0, r6 + 44u);                      /* stfs  f0, 44(r6)     @0x80091030 */

        r6 = mem_read32(c, r3);                      /* lwz   r6, 0(r3)      @0x80091034 */
        r0 = r6 + 0x30u;                             /* addi  r0, r6, 48     @0x80091038 */
        mem_write32(c, r3, r0);                      /* stw   r0, 0(r3)      @0x8009103C */
    } while (--ctr != 0u);                           /* bc 16, 0, 0x80090CF4 @0x80091040 */
}


/* ---- void fn_800910D4(void* pp, const void* src, const void* rec, u32 count) -----------------
 * 5c.46 AP-FX (BATCH 22). `fn_80090C58` with a FOURTH term and a wider record (0x24, not 0x1c):
 *
 *     A = src + rec[+0x04]*0x30   wA = rec[+0x08]
 *     B = src + rec[+0x0c]*0x30   wB = rec[+0x10]
 *     C = src + rec[+0x14]*0x30   wC = rec[+0x18]
 *     D = src + rec[+0x1c]*0x30   wD = rec[+0x20]
 *     dst = A*wA (OVERWRITE) + B*wB + C*wC + D*wD, and *(u32*)r3 advances by 0x30 per record.
 *
 * ONE LINE PER INSTRUCTION WITH EXPLICIT REGISTER NUMBERS, for AP-FU's reason and one more: this
 * body has FOUR assignment regions in one iteration and MWCC fused them (the B term's products are
 * computed in the A term's block, C's while B is added, D's while C is added), so five registers
 * carry two meanings each:
 *
 *   f8   wA -> B[0]*wB -> C[1]*wC -> D[1]*wD
 *   f0   A[0] -> wC -> C[2]*wC -> wD -> D[5]*wD -> the last region's scratch
 *   f28  wB -> B[9]*wB (the LAST read of wB, @0x80091260)
 *   f15  A[1]*wA -> dst[1] -> C[6]*wC -> D[5]*wD -> dst[11] -> D[0]*wD
 *   f12  B[4]*wB -> C[4]*wC -> D[3]*wD -> D[4]*wD -> the C region's dst[11] scratch
 *
 * AP-FT lost two batches to a TABLE of slots for exactly this (`f28` was the weight and then the
 * ninth product, in one body); a table cannot express a reassignment, so this model does not decide
 * anything - it just executes the stream.
 *
 * The four temps are the retail's own frame: r1+0x98 (A, published by six `psq_st` pairs - the ONLY
 * one read back), r1+0x68 (B), r1+0x38 (C) and r1+0x08 (D), the last three DEAD. `r1 = 0x81000000`
 * is MEM1 above the image, the choice AP-FT/AP-FU made; nothing in the case generator places
 * anything there. */
static void o_fn_800910D4(CPUState* c, u32 pp, u32 src, u32 rec, u32 count) {
    u32 r1 = 0x81000000u;                            /* the frame: temps at r1+0x98/+0x68/+0x38/+0x08 */
    u32 r3 = pp, r4 = src, r5 = rec;
    u32 r0, r6, r7, r9, k;
    u32 ctr = count;

    if ((s32)count <= 0)                             /* cmpwi r6, 0 ; bc 4,1 (ble)  @0x8009116C */
        return;
    do {
        /* ---- the A term's twelve products, interleaved with the B term's ----------------------- */
        r6 = mem_read32(c, r5 + 4u);                 /* lwz   r6, 4(r5)      @0x80091170 */
        r0 = mem_read32(c, r5 + 12u);                /* lwz   r0, 12(r5)     @0x80091174 */
        r6 = r6 * 0x30u;                             /* mulli r6, r6, 48     @0x80091178 */
        o_lfs(c, 8, r5 + 8u);                        /* lfs   f8, 8(r5)   wA @0x8009117C */
        r7 = mem_read32(c, r3);                      /* lwz   r7, 0(r3)   dst @0x80091180 */
        o_lfs(c, 28, r5 + 16u);                      /* lfs   f28, 16(r5) wB @0x80091184 */
        r6 = r4 + r6;                                /* add   r6, r4, r6 = A @0x80091188 */
        o_lfs(c, 7, r6 + 4u);                        /* lfs   f7, 4(r6)      @0x8009118C */
        r0 = r0 * 0x30u;                             /* mulli r0, r0, 48     @0x80091190 */
        o_lfs(c, 0, r6 + 0u);                        /* lfs   f0, 0(r6)      @0x80091194 */
        ppc_fmuls(c, 15u, 7u, 8u);                   /* fmuls f15, f7, f8    @0x80091198 */
        o_lfs(c, 7, r6 + 12u);                       /* lfs   f7, 12(r6)     @0x8009119C */
        ppc_fmuls(c, 16u, 0u, 8u);                   /* fmuls f16, f0, f8    @0x800911A0 */
        o_lfs(c, 0, r6 + 8u);                        /* lfs   f0, 8(r6)      @0x800911A4 */
        ppc_fmuls(c, 24u, 7u, 8u);                   /* fmuls f24, f7, f8    @0x800911A8 */
        o_lfs(c, 7, r6 + 20u);                       /* lfs   f7, 20(r6)     @0x800911AC */
        ppc_fmuls(c, 25u, 0u, 8u);                   /* fmuls f25, f0, f8    @0x800911B0 */
        o_lfs(c, 0, r6 + 16u);                       /* lfs   f0, 16(r6)     @0x800911B4 */
        ppc_fmuls(c, 22u, 7u, 8u);                   /* fmuls f22, f7, f8    @0x800911B8 */
        o_lfs(c, 7, r6 + 28u);                       /* lfs   f7, 28(r6)     @0x800911BC */
        ppc_fmuls(c, 23u, 0u, 8u);                   /* fmuls f23, f0, f8    @0x800911C0 */
        o_lfs(c, 0, r6 + 24u);                       /* lfs   f0, 24(r6)     @0x800911C4 */
        ppc_fmuls(c, 20u, 7u, 8u);                   /* fmuls f20, f7, f8    @0x800911C8 */
        o_lfs(c, 7, r6 + 36u);                       /* lfs   f7, 36(r6)     @0x800911CC */
        r9 = r4 + r0;                                /* add   r9, r4, r0 = B @0x800911D0 */
        ppc_fmuls(c, 21u, 0u, 8u);                   /* fmuls f21, f0, f8    @0x800911D4 */
        ppc_fmuls(c, 18u, 7u, 8u);                   /* fmuls f18, f7, f8    @0x800911D8 */
        o_lfs(c, 0, r6 + 32u);                       /* lfs   f0, 32(r6)     @0x800911DC */
        ppc_fmuls(c, 19u, 0u, 8u);                   /* fmuls f19, f0, f8    @0x800911E0 */
        o_lfs(c, 7, r6 + 44u);                       /* lfs   f7, 44(r6)     @0x800911E4 */
        o_lfs(c, 0, r6 + 40u);                       /* lfs   f0, 40(r6)     @0x800911E8 */
        ppc_fmuls(c, 7u, 7u, 8u);                    /* fmuls f7, f7, f8 (11)@0x800911EC */

        o_lfs(c, 9, r9 + 32u);                       /* lfs   f9, 32(r9)     @0x800911F0 */
        ppc_fmuls(c, 0u, 0u, 8u);                    /* fmuls f0, f0, f8 (10)@0x800911F4 */
        ppc_fmuls(c, 29u, 9u, 28u);                  /* fmuls f29, f9, f28   @0x800911F8 */
        o_lfs(c, 8, r9 + 28u);                       /* lfs   f8, 28(r9)     @0x800911FC */
        o_lfs(c, 10, r9 + 24u);                      /* lfs   f10, 24(r9)    @0x80091200 */
        ppc_fmuls(c, 30u, 8u, 28u);                  /* fmuls f30, f8, f28   @0x80091204 */
        o_lfs(c, 9, r9 + 20u);                       /* lfs   f9, 20(r9)     @0x80091208 */
        ppc_fmuls(c, 31u, 10u, 28u);                 /* fmuls f31, f10, f28  @0x8009120C */
        ppc_fmuls(c, 13u, 9u, 28u);                  /* fmuls f13, f9, f28   @0x80091210 */
        o_lfs(c, 8, r9 + 16u);                       /* lfs   f8, 16(r9)     @0x80091214 */
        o_lfs(c, 11, r9 + 12u);                      /* lfs   f11, 12(r9)    @0x80091218 */
        ppc_fmuls(c, 12u, 8u, 28u);                  /* fmuls f12, f8, f28   @0x8009121C */
        o_lfs(c, 10, r9 + 8u);                       /* lfs   f10, 8(r9)     @0x80091220 */
        o_lfs(c, 9, r9 + 4u);                        /* lfs   f9, 4(r9)      @0x80091224 */
        o_lfs(c, 8, r4 + r0);                        /* lfsx  f8, r4, r0 =B[0] @0x80091228 */
        ppc_fmuls(c, 11u, 11u, 28u);                 /* fmuls f11, f11, f28  @0x8009122C */
        o_lfs(c, 26, r9 + 44u);                      /* lfs   f26, 44(r9)    @0x80091230 */
        o_lfs(c, 27, r9 + 40u);                      /* lfs   f27, 40(r9)    @0x80091234 */
        ppc_fmuls(c, 10u, 10u, 28u);                 /* fmuls f10, f10, f28  @0x80091238 */
        ppc_fmuls(c, 9u, 9u, 28u);                   /* fmuls f9, f9, f28    @0x8009123C */
        o_stfs(c, 16, r1 + 0x98u + 0u);              /* stfs  f16, 152(r1)   @0x80091240 */
        ppc_fmuls(c, 8u, 8u, 28u);                   /* fmuls f8, f8, f28    @0x80091244 */
        o_lfs(c, 17, r9 + 36u);                      /* lfs   f17, 36(r9)    @0x80091248 */
        o_stfs(c, 15, r1 + 0x98u + 4u);              /* stfs  f15, 156(r1)   @0x8009124C */
        ppc_fmuls(c, 26u, 26u, 28u);                 /* fmuls f26, f26, f28  @0x80091250 */
        ppc_fmuls(c, 27u, 27u, 28u);                 /* fmuls f27, f27, f28  @0x80091258 */
        o_stfs(c, 25, r1 + 0x98u + 8u);              /* stfs  f25, 160(r1)   @0x8009125C */
        ppc_fmuls(c, 28u, 17u, 28u);                 /* fmuls f28, f17, f28 - LAST read of wB @0x80091260 */
        o_stfs(c, 24, r1 + 0x98u + 12u);             /* stfs  f24, 164(r1)   @0x80091264 */
        o_stfs(c, 23, r1 + 0x98u + 16u);             /* stfs  f23, 168(r1)   @0x80091270 */
        o_stfs(c, 22, r1 + 0x98u + 20u);             /* stfs  f22, 172(r1)   @0x80091274 */
        o_stfs(c, 21, r1 + 0x98u + 24u);             /* stfs  f21, 176(r1)   @0x80091280 */
        o_stfs(c, 20, r1 + 0x98u + 28u);             /* stfs  f20, 180(r1)   @0x80091284 */
        o_stfs(c, 19, r1 + 0x98u + 32u);             /* stfs  f19, 184(r1)   @0x80091290 */
        o_stfs(c, 18, r1 + 0x98u + 36u);             /* stfs  f18, 188(r1)   @0x80091294 */
        o_stfs(c, 0,  r1 + 0x98u + 40u);             /* stfs  f0,  192(r1)   @0x800912A0 */
        o_stfs(c, 7,  r1 + 0x98u + 44u);             /* stfs  f7,  196(r1)   @0x800912A4 */
        for (k = 0u; k < 0x30u; k += 8u) {           /* the six psq_l / psq_st pairs -> the dst */
            ppc_psq_load(c, (u8)(1u + k / 8u), r1 + 0x98u + k, false, 0u, false, 0u);
            ppc_psq_store(c, (u8)(1u + k / 8u), r7 + k, false, 0u, false, 0u);
        }

        /* the B term's twelve products to their DEAD temp */
        o_stfs(c, 8,  r1 + 0x68u + 0u);              /* stfs  f8,  104(r1)   @0x800912B4 */
        o_stfs(c, 9,  r1 + 0x68u + 4u);              /* stfs  f9,  108(r1)   @0x800912B8 */
        o_stfs(c, 10, r1 + 0x68u + 8u);              /* stfs  f10, 112(r1)   @0x800912BC */
        o_stfs(c, 11, r1 + 0x68u + 12u);             /* stfs  f11, 116(r1)   @0x800912C0 */
        o_stfs(c, 12, r1 + 0x68u + 16u);             /* stfs  f12, 120(r1)   @0x800912C4 */
        o_stfs(c, 13, r1 + 0x68u + 20u);             /* stfs  f13, 124(r1)   @0x800912C8 */
        o_stfs(c, 31, r1 + 0x68u + 24u);             /* stfs  f31, 128(r1)   @0x800912CC */
        o_stfs(c, 30, r1 + 0x68u + 28u);             /* stfs  f30, 132(r1)   @0x800912D0 */
        o_stfs(c, 29, r1 + 0x68u + 32u);             /* stfs  f29, 136(r1)   @0x800912D4 */

        /* ---- the B term is ADDED to what A wrote, while the C term is multiplied -------------- */
        r6 = mem_read32(c, r3);                      /* lwz   r6, 0(r3)   dst @0x800912D8 */
        r0 = mem_read32(c, r5 + 20u);                /* lwz   r0, 20(r5)     @0x800912DC */
        o_lfs(c, 7, r6 + 0u);                        /* lfs   f7, 0(r6)      @0x800912E0 */
        r0 = r0 * 0x30u;                             /* mulli r0, r0, 48     @0x800912E4 */
        o_lfs(c, 0, r5 + 24u);                       /* lfs   f0, 24(r5)  wC @0x800912E8 */
        ppc_fadds(c, 7u, 7u, 8u);                    /* fadds f7, f7, f8     @0x800912EC */
        o_stfs(c, 28, r1 + 0x68u + 36u);             /* stfs  f28, 140(r1)   @0x800912F0 */
        o_stfs(c, 7, r6 + 0u);                       /* stfs  f7, 0(r6)      @0x800912F4 */
        r7 = r4 + r0;                                /* add   r7, r4, r0 = C @0x800912F8 */
        o_lfs(c, 7, r4 + r0);                        /* lfsx  f7, r4, r0 =C[0] @0x800912FC */
        o_lfs(c, 15, r6 + 4u);                       /* lfs   f15, 4(r6)     @0x80091300 */
        ppc_fmuls(c, 7u, 7u, 0u);                    /* fmuls f7, f7, f0     @0x80091304 */
        o_lfs(c, 8, r7 + 4u);                        /* lfs   f8, 4(r7)      @0x80091308 */
        ppc_fadds(c, 16u, 15u, 9u);                  /* fadds f16, f15, f9   @0x8009130C */
        o_lfs(c, 9, r7 + 44u);                       /* lfs   f9, 44(r7)     @0x80091310 */
        o_lfs(c, 15, r7 + 40u);                      /* lfs   f15, 40(r7)    @0x80091314 */
        ppc_fmuls(c, 8u, 8u, 0u);                    /* fmuls f8, f8, f0     @0x80091318 */
        o_stfs(c, 16, r6 + 4u);                      /* stfs  f16, 4(r6)     @0x8009131C */
        ppc_fmuls(c, 20u, 9u, 0u);                   /* fmuls f20, f9, f0    @0x80091320 */
        ppc_fmuls(c, 19u, 15u, 0u);                  /* fmuls f19, f15, f0   @0x80091324 */
        o_lfs(c, 9, r7 + 36u);                       /* lfs   f9, 36(r7)     @0x80091328 */
        o_lfs(c, 16, r6 + 8u);                       /* lfs   f16, 8(r6)     @0x8009132C */
        ppc_fmuls(c, 18u, 9u, 0u);                   /* fmuls f18, f9, f0    @0x80091330 */
        o_lfs(c, 15, r7 + 32u);                      /* lfs   f15, 32(r7)    @0x80091334 */
        ppc_fadds(c, 16u, 16u, 10u);                 /* fadds f16, f16, f10  @0x80091338 */
        ppc_fmuls(c, 17u, 15u, 0u);                  /* fmuls f17, f15, f0   @0x8009133C */
        o_lfs(c, 9, r7 + 24u);                       /* lfs   f9, 24(r7)     @0x80091340 */
        o_stfs(c, 16, r6 + 8u);                      /* stfs  f16, 8(r6)     @0x80091344 */
        ppc_fmuls(c, 15u, 9u, 0u);                   /* fmuls f15, f9, f0    @0x80091348 */
        o_lfs(c, 10, r7 + 28u);                      /* lfs   f10, 28(r7)    @0x8009134C */
        o_lfs(c, 21, r6 + 12u);                      /* lfs   f21, 12(r6)    @0x80091350 */
        ppc_fmuls(c, 16u, 10u, 0u);                  /* fmuls f16, f10, f0   @0x80091354 */
        o_lfs(c, 10, r7 + 16u);                      /* lfs   f10, 16(r7)    @0x80091358 */
        ppc_fadds(c, 11u, 21u, 11u);                 /* fadds f11, f21, f11  @0x8009135C */
        o_lfs(c, 22, r7 + 20u);                      /* lfs   f22, 20(r7)    @0x80091360 */
        ppc_fmuls(c, 10u, 10u, 0u);                  /* fmuls f10, f10, f0   @0x80091364 */
        o_stfs(c, 11, r6 + 12u);                     /* stfs  f11, 12(r6)    @0x80091368 */
        ppc_fmuls(c, 11u, 22u, 0u);                  /* fmuls f11, f22, f0   @0x8009136C */
        o_lfs(c, 9, r7 + 12u);                       /* lfs   f9, 12(r7)     @0x80091370 */
        o_lfs(c, 22, r6 + 16u);                      /* lfs   f22, 16(r6)    @0x80091374 */
        ppc_fmuls(c, 9u, 9u, 0u);                    /* fmuls f9, f9, f0     @0x80091378 */
        o_lfs(c, 21, r7 + 8u);                       /* lfs   f21, 8(r7)     @0x8009137C */
        ppc_fadds(c, 12u, 22u, 12u);                 /* fadds f12, f22, f12  @0x80091380 */
        ppc_fmuls(c, 0u, 21u, 0u);                   /* fmuls f0, f21, f0 - LAST read of wC @0x80091384 */
        o_stfs(c, 7,  r1 + 0x38u + 0u);              /* stfs  f7,  56(r1)    @0x80091388 */
        o_stfs(c, 12, r6 + 16u);                     /* stfs  f12, 16(r6)    @0x8009138C */
        o_lfs(c, 12, r6 + 20u);                      /* lfs   f12, 20(r6)    @0x80091390 */
        o_stfs(c, 27, r1 + 0x68u + 40u);             /* stfs  f27, 144(r1)   @0x80091394 */
        ppc_fadds(c, 12u, 12u, 13u);                 /* fadds f12, f12, f13  @0x80091398 */
        o_stfs(c, 26, r1 + 0x68u + 44u);             /* stfs  f26, 148(r1)   @0x8009139C */
        o_stfs(c, 12, r6 + 20u);                     /* stfs  f12, 20(r6)    @0x800913A0 */
        o_lfs(c, 12, r6 + 24u);                      /* lfs   f12, 24(r6)    @0x800913A4 */
        o_stfs(c, 8,  r1 + 0x38u + 4u);              /* stfs  f8,  60(r1)    @0x800913A8 */
        ppc_fadds(c, 12u, 12u, 31u);                 /* fadds f12, f12, f31  @0x800913AC */
        o_stfs(c, 0,  r1 + 0x38u + 8u);              /* stfs  f0,  64(r1)    @0x800913B0 */
        o_stfs(c, 12, r6 + 24u);                     /* stfs  f12, 24(r6)    @0x800913B4 */
        o_lfs(c, 12, r6 + 28u);                      /* lfs   f12, 28(r6)    @0x800913B8 */
        o_stfs(c, 9,  r1 + 0x38u + 12u);             /* stfs  f9,  68(r1)    @0x800913BC */
        ppc_fadds(c, 12u, 12u, 30u);                 /* fadds f12, f12, f30  @0x800913C0 */
        o_stfs(c, 10, r1 + 0x38u + 16u);             /* stfs  f10, 72(r1)    @0x800913C4 */
        o_stfs(c, 12, r6 + 28u);                     /* stfs  f12, 28(r6)    @0x800913C8 */
        o_lfs(c, 12, r6 + 32u);                      /* lfs   f12, 32(r6)    @0x800913CC */
        o_stfs(c, 11, r1 + 0x38u + 20u);             /* stfs  f11, 76(r1)    @0x800913D0 */
        ppc_fadds(c, 12u, 12u, 29u);                 /* fadds f12, f12, f29  @0x800913D4 */
        o_stfs(c, 15, r1 + 0x38u + 24u);             /* stfs  f15, 80(r1)    @0x800913D8 */
        o_stfs(c, 12, r6 + 32u);                     /* stfs  f12, 32(r6)    @0x800913DC */
        o_lfs(c, 12, r6 + 36u);                      /* lfs   f12, 36(r6)    @0x800913E0 */
        o_stfs(c, 16, r1 + 0x38u + 28u);             /* stfs  f16, 84(r1)    @0x800913E4 */
        ppc_fadds(c, 12u, 12u, 28u);                 /* fadds f12, f12, f28  @0x800913E8 */
        o_stfs(c, 17, r1 + 0x38u + 32u);             /* stfs  f17, 88(r1)    @0x800913EC */
        o_stfs(c, 12, r6 + 36u);                     /* stfs  f12, 36(r6)    @0x800913F0 */
        o_lfs(c, 12, r6 + 40u);                      /* lfs   f12, 40(r6)    @0x800913F4 */
        o_stfs(c, 18, r1 + 0x38u + 36u);             /* stfs  f18, 92(r1)    @0x800913F8 */
        ppc_fadds(c, 12u, 12u, 27u);                 /* fadds f12, f12, f27  @0x800913FC */
        o_stfs(c, 19, r1 + 0x38u + 40u);             /* stfs  f19, 96(r1)    @0x80091400 */
        o_stfs(c, 12, r6 + 40u);                     /* stfs  f12, 40(r6)    @0x80091404 */
        o_lfs(c, 12, r6 + 44u);                      /* lfs   f12, 44(r6)    @0x80091408 */
        o_stfs(c, 20, r1 + 0x38u + 44u);             /* stfs  f20, 100(r1)   @0x8009140C */
        ppc_fadds(c, 12u, 12u, 26u);                 /* fadds f12, f12, f26  @0x80091410 */
        o_stfs(c, 12, r6 + 44u);                     /* stfs  f12, 44(r6)    @0x80091414 */

        /* ---- the C term is ADDED, while the D term is multiplied ------------------------------ */
        r6 = mem_read32(c, r3);                      /* lwz   r6, 0(r3)   dst @0x80091418 */
        o_lfs(c, 12, r6 + 0u);                       /* lfs   f12, 0(r6)     @0x8009141C */
        ppc_fadds(c, 7u, 12u, 7u);                   /* fadds f7, f12, f7    @0x80091420 */
        o_stfs(c, 7, r6 + 0u);                       /* stfs  f7, 0(r6)      @0x80091424 */
        o_lfs(c, 7, r6 + 4u);                        /* lfs   f7, 4(r6)      @0x80091428 */
        ppc_fadds(c, 7u, 7u, 8u);                    /* fadds f7, f7, f8     @0x8009142C */
        o_stfs(c, 7, r6 + 4u);                       /* stfs  f7, 4(r6)      @0x80091430 */
        o_lfs(c, 7, r6 + 8u);                        /* lfs   f7, 8(r6)      @0x80091434 */
        r0 = mem_read32(c, r5 + 28u);                /* lwz   r0, 28(r5)     @0x80091438 */
        ppc_fadds(c, 7u, 7u, 0u);                    /* fadds f7, f7, f0     @0x8009143C */
        o_lfs(c, 0, r5 + 32u);                       /* lfs   f0, 32(r5)  wD @0x80091440 */
        r0 = r0 * 0x30u;                             /* mulli r0, r0, 48     @0x80091444 */
        o_stfs(c, 7, r6 + 8u);                       /* stfs  f7, 8(r6)      @0x80091448 */
        o_lfs(c, 8, r6 + 12u);                       /* lfs   f8, 12(r6)     @0x8009144C */
        r7 = r4 + r0;                                /* add   r7, r4, r0 = D @0x80091450 */
        o_lfs(c, 21, r7 + 44u);                      /* lfs   f21, 44(r7)    @0x80091454 */
        ppc_fadds(c, 12u, 8u, 9u);                   /* fadds f12, f8, f9    @0x80091458 */
        o_lfs(c, 7, r4 + r0);                        /* lfsx  f7, r4, r0 =D[0] @0x8009145C */
        ppc_fmuls(c, 24u, 21u, 0u);                  /* fmuls f24, f21, f0   @0x80091460 */
        o_lfs(c, 21, r7 + 40u);                      /* lfs   f21, 40(r7)    @0x80091464 */
        o_stfs(c, 12, r6 + 12u);                     /* stfs  f12, 12(r6)    @0x80091468 */
        ppc_fmuls(c, 7u, 7u, 0u);                    /* fmuls f7, f7, f0     @0x8009146C */
        o_lfs(c, 13, r6 + 16u);                      /* lfs   f13, 16(r6)    @0x80091470 */
        ppc_fmuls(c, 23u, 21u, 0u);                  /* fmuls f23, f21, f0   @0x80091474 */
        o_lfs(c, 8, r7 + 4u);                        /* lfs   f8, 4(r7)      @0x80091478 */
        ppc_fadds(c, 22u, 13u, 10u);                 /* fadds f22, f13, f10  @0x8009147C */
        o_lfs(c, 12, r7 + 12u);                      /* lfs   f12, 12(r7)    @0x80091480 */
        o_lfs(c, 9, r7 + 8u);                        /* lfs   f9, 8(r7)      @0x80091484 */
        ppc_fmuls(c, 8u, 8u, 0u);                    /* fmuls f8, f8, f0     @0x80091488 */
        o_lfs(c, 13, r7 + 16u);                      /* lfs   f13, 16(r7)    @0x8009148C */
        ppc_fmuls(c, 10u, 12u, 0u);                  /* fmuls f10, f12, f0   @0x80091490 */
        ppc_fmuls(c, 12u, 13u, 0u);                  /* fmuls f12, f13, f0   @0x80091494 */
        o_stfs(c, 22, r6 + 16u);                     /* stfs  f22, 16(r6)    @0x80091498 */
        ppc_fmuls(c, 9u, 9u, 0u);                    /* fmuls f9, f9, f0     @0x8009149C */
        o_lfs(c, 13, r6 + 20u);                      /* lfs   f13, 20(r6)    @0x800914A0 */
        o_stfs(c, 7, r1 + 0x08u + 0u);               /* stfs  f7,  8(r1)     @0x800914A4 */
        ppc_fadds(c, 22u, 13u, 11u);                 /* fadds f22, f13, f11  @0x800914A8 */
        o_lfs(c, 11, r7 + 32u);                      /* lfs   f11, 32(r7)    @0x800914AC */
        o_lfs(c, 13, r7 + 36u);                      /* lfs   f13, 36(r7)    @0x800914B0 */
        o_stfs(c, 22, r6 + 20u);                     /* stfs  f22, 20(r6)    @0x800914B4 */
        ppc_fmuls(c, 21u, 11u, 0u);                  /* fmuls f21, f11, f0   @0x800914B8 */
        ppc_fmuls(c, 22u, 13u, 0u);                  /* fmuls f22, f13, f0   @0x800914BC */
        o_lfs(c, 25, r6 + 24u);                      /* lfs   f25, 24(r6)    @0x800914C0 */
        o_lfs(c, 13, r7 + 28u);                      /* lfs   f13, 28(r7)    @0x800914C4 */
        ppc_fadds(c, 25u, 25u, 15u);                 /* fadds f25, f25, f15  @0x800914C8 */
        o_lfs(c, 11, r7 + 24u);                      /* lfs   f11, 24(r7)    @0x800914CC */
        ppc_fmuls(c, 13u, 13u, 0u);                  /* fmuls f13, f13, f0   @0x800914D0 */
        o_lfs(c, 15, r7 + 20u);                      /* lfs   f15, 20(r7)    @0x800914D4 */
        o_stfs(c, 25, r6 + 24u);                     /* stfs  f25, 24(r6)    @0x800914D8 */
        ppc_fmuls(c, 11u, 11u, 0u);                  /* fmuls f11, f11, f0   @0x800914DC */
        ppc_fmuls(c, 0u, 15u, 0u);                   /* fmuls f0, f15, f0 - LAST read of wD @0x800914E0 */
        o_lfs(c, 25, r6 + 28u);                      /* lfs   f25, 28(r6)    @0x800914E4 */
        o_stfs(c, 8, r1 + 0x08u + 4u);               /* stfs  f8,  12(r1)    @0x800914E8 */
        ppc_fadds(c, 15u, 25u, 16u);                 /* fadds f15, f25, f16  @0x800914EC */
        o_stfs(c, 9, r1 + 0x08u + 8u);               /* stfs  f9,  16(r1)    @0x800914F0 */
        o_stfs(c, 15, r6 + 28u);                     /* stfs  f15, 28(r6)    @0x800914F4 */
        o_lfs(c, 15, r6 + 32u);                      /* lfs   f15, 32(r6)    @0x800914F8 */
        o_stfs(c, 10, r1 + 0x08u + 12u);             /* stfs  f10, 20(r1)    @0x800914FC */
        ppc_fadds(c, 15u, 15u, 17u);                 /* fadds f15, f15, f17  @0x80091500 */
        o_stfs(c, 12, r1 + 0x08u + 16u);             /* stfs  f12, 24(r1)    @0x80091504 */
        o_stfs(c, 15, r6 + 32u);                     /* stfs  f15, 32(r6)    @0x80091508 */
        o_lfs(c, 15, r6 + 36u);                      /* lfs   f15, 36(r6)    @0x8009150C */
        o_stfs(c, 0, r1 + 0x08u + 20u);              /* stfs  f0,  28(r1)    @0x80091510 */
        ppc_fadds(c, 15u, 15u, 18u);                 /* fadds f15, f15, f18  @0x80091514 */
        o_stfs(c, 11, r1 + 0x08u + 24u);             /* stfs  f11, 32(r1)    @0x80091518 */
        o_stfs(c, 15, r6 + 36u);                     /* stfs  f15, 36(r6)    @0x8009151C */
        o_lfs(c, 15, r6 + 40u);                      /* lfs   f15, 40(r6)    @0x80091520 */
        o_stfs(c, 13, r1 + 0x08u + 28u);             /* stfs  f13, 36(r1)    @0x80091524 */
        ppc_fadds(c, 15u, 15u, 19u);                 /* fadds f15, f15, f19  @0x80091528 */
        o_stfs(c, 21, r1 + 0x08u + 32u);             /* stfs  f21, 40(r1)    @0x8009152C */
        o_stfs(c, 15, r6 + 40u);                     /* stfs  f15, 40(r6)    @0x80091530 */
        o_lfs(c, 15, r6 + 44u);                      /* lfs   f15, 44(r6)    @0x80091534 */
        o_stfs(c, 22, r1 + 0x08u + 36u);             /* stfs  f22, 44(r1)    @0x80091538 */
        ppc_fadds(c, 15u, 15u, 20u);                 /* fadds f15, f15, f20  @0x8009153C */
        o_stfs(c, 23, r1 + 0x08u + 40u);             /* stfs  f23, 48(r1)    @0x80091540 */
        o_stfs(c, 15, r6 + 44u);                     /* stfs  f15, 44(r6)    @0x80091544 */

        /* ---- the D term is ADDED, the record advances, and the pointer word is last ---------- */
        r6 = mem_read32(c, r3);                      /* lwz   r6, 0(r3)   dst @0x80091548 */
        o_stfs(c, 24, r1 + 0x08u + 44u);             /* stfs  f24, 52(r1)    @0x8009154C */
        o_lfs(c, 15, r6 + 0u);                       /* lfs   f15, 0(r6)     @0x80091550 */
        ppc_fadds(c, 7u, 15u, 7u);                   /* fadds f7, f15, f7    @0x80091554 */
        o_stfs(c, 7, r6 + 0u);                       /* stfs  f7, 0(r6)      @0x80091558 */
        o_lfs(c, 7, r6 + 4u);                        /* lfs   f7, 4(r6)      @0x8009155C */
        ppc_fadds(c, 7u, 7u, 8u);                    /* fadds f7, f7, f8     @0x80091560 */
        o_stfs(c, 7, r6 + 4u);                       /* stfs  f7, 4(r6)      @0x80091564 */
        o_lfs(c, 7, r6 + 8u);                        /* lfs   f7, 8(r6)      @0x80091568 */
        ppc_fadds(c, 7u, 7u, 9u);                    /* fadds f7, f7, f9     @0x8009156C */
        o_stfs(c, 7, r6 + 8u);                       /* stfs  f7, 8(r6)      @0x80091570 */
        o_lfs(c, 7, r6 + 12u);                       /* lfs   f7, 12(r6)     @0x80091574 */
        ppc_fadds(c, 7u, 7u, 10u);                   /* fadds f7, f7, f10    @0x80091578 */
        o_stfs(c, 7, r6 + 12u);                      /* stfs  f7, 12(r6)     @0x8009157C */
        o_lfs(c, 7, r6 + 16u);                       /* lfs   f7, 16(r6)     @0x80091580 */
        ppc_fadds(c, 7u, 7u, 12u);                   /* fadds f7, f7, f12    @0x80091584 */
        o_stfs(c, 7, r6 + 16u);                      /* stfs  f7, 16(r6)     @0x80091588 */
        o_lfs(c, 7, r6 + 20u);                       /* lfs   f7, 20(r6)     @0x8009158C */
        r5 += 0x24u;                                 /* addi  r5, r5, 36     @0x80091590 */
        ppc_fadds(c, 0u, 7u, 0u);                    /* fadds f0, f7, f0     @0x80091594 */
        o_stfs(c, 0, r6 + 20u);                      /* stfs  f0, 20(r6)     @0x80091598 */
        o_lfs(c, 0, r6 + 24u);                       /* lfs   f0, 24(r6)     @0x8009159C */
        ppc_fadds(c, 0u, 0u, 11u);                   /* fadds f0, f0, f11    @0x800915A0 */
        o_stfs(c, 0, r6 + 24u);                      /* stfs  f0, 24(r6)     @0x800915A4 */
        o_lfs(c, 0, r6 + 28u);                       /* lfs   f0, 28(r6)     @0x800915A8 */
        ppc_fadds(c, 0u, 0u, 13u);                   /* fadds f0, f0, f13    @0x800915AC */
        o_stfs(c, 0, r6 + 28u);                      /* stfs  f0, 28(r6)     @0x800915B0 */
        o_lfs(c, 0, r6 + 32u);                       /* lfs   f0, 32(r6)     @0x800915B4 */
        ppc_fadds(c, 0u, 0u, 21u);                   /* fadds f0, f0, f21    @0x800915B8 */
        o_stfs(c, 0, r6 + 32u);                      /* stfs  f0, 32(r6)     @0x800915BC */
        o_lfs(c, 0, r6 + 36u);                       /* lfs   f0, 36(r6)     @0x800915C0 */
        ppc_fadds(c, 0u, 0u, 22u);                   /* fadds f0, f0, f22    @0x800915C4 */
        o_stfs(c, 0, r6 + 36u);                      /* stfs  f0, 36(r6)     @0x800915C8 */
        o_lfs(c, 0, r6 + 40u);                       /* lfs   f0, 40(r6)     @0x800915CC */
        ppc_fadds(c, 0u, 0u, 23u);                   /* fadds f0, f0, f23    @0x800915D0 */
        o_stfs(c, 0, r6 + 40u);                      /* stfs  f0, 40(r6)     @0x800915D4 */
        o_lfs(c, 0, r6 + 44u);                       /* lfs   f0, 44(r6)     @0x800915D8 */
        ppc_fadds(c, 0u, 0u, 24u);                   /* fadds f0, f0, f24    @0x800915DC */
        o_stfs(c, 0, r6 + 44u);                      /* stfs  f0, 44(r6)     @0x800915E0 */

        r6 = mem_read32(c, r3);                      /* lwz   r6, 0(r3)      @0x800915E4 */
        r0 = r6 + 0x30u;                             /* addi  r0, r6, 48     @0x800915E8 */
        mem_write32(c, r3, r0);                      /* stw   r0, 0(r3)      @0x800915EC */
    } while (--ctr != 0u);                           /* bc 16, 0, 0x80091170 @0x800915F0 */
}


/* ---- u32 fn_805ED460(void* dest, void* src, u32 nBytes)   retail 0x805ED460, 41 instructions ----
 * AP-FW: the TREES OWN compiled body (`src/OSCache.c:248`), modelled here because the two focus
 * pipelines call it and a harness has no 990 objects. It slices the transfer into 128-block runs
 * (`blocks >= 128` -> `fn_805ED400(dest, src, 0)`, which the DMA engine reads as the full 128) and
 * returns the number of runs - the value `fn_805ED5A0` is then asked to wait for.
 *
 * THE RETURN IS THE WHOLE REASON THIS IS MODELLED RATHER THAN STUBBED: `r3` from this body is what
 * the caller hands the wait, and the case's `after=`/queue words would otherwise have nothing to
 * compare. Transcribed from the tree's C, which is already `fn_805ED400`'s caller - the arity and
 * the types are the tree's (`u32 fn_805ED460(void* dest, void* src, u32 nBytes)`). */
static u32 o_fn_805ED460(CPUState* c, u32 dest, u32 src, u32 nBytes) {
    u32 blocks = (nBytes + 31u) >> 5;
    u32 count = (blocks + 127u) >> 7;
    while (blocks != 0u) {
        if (blocks < 128u) {
            o_fn_805ED400(c, dest, src, blocks);
            blocks = 0u;
        } else {
            o_fn_805ED400(c, dest, src, 0u);
            blocks -= 128u;
            dest += 0x1000u;
            src += 0x1000u;
        }
    }
    return count;
}

/* ---- void fn_8009A0F8(dst, src, cursor, count)   retail 0x8009A0F8, 114 instructions ------------
 * and  ---- void fn_8009A2C0(dstp, src, cursor, count)  retail 0x8009A2C0, 116 --------------------
 * AP-FW: THE FOCUS PIPELINE. The model keeps the body's own five-word state block and two-word
 * record table as C locals (nothing observes their addresses), and it follows the retail's
 * SIGNED compares exactly: `cmpwi`/`bge`/`bgt`, so a count with the top bit set is negative and
 * takes a different path - derived by the case set, never driven.
 *
 * THE TWO BODIES DIFFER IN FOUR WORDS AND EACH IS IN BOTH READINGS: the record stride (0x14/0x1c),
 * the second buffer (0xE0001AA0/0xE0001BA0), the blend (`fn_80099F74` two terms / `fn_8009A018`
 * three) and the destination (an array / the ADDRESS of a pointer word - trap (QQQ), and the
 * pointer is read AFTER the wait, `lwz r5, 0(r24)` at 0x8009A44C being below the `bl` at 0x8009A448).
 *
 * THE RECORDS ARE READ OUT OF THE LOCKED CACHE (`base[i] + table[i] * stride`), which the case
 * seeds at 0xE0001800 / 0xE0001AA0 / 0xE0001BA0: no DMA is modelled, so the `fn_805ED460` call here
 * programs the two SPRs and copies NOTHING, on both sides (trap (PP)). */
static void o_fn_8009A0F8(CPUState* c, u32 r24, u32 r25, u32 cursor, u32 count) {
    u32 r26 = count;
    u32 base[2], table[2];
    u32 remaining, i, r3, r4, r5, r6, r27, r28, r29, r30;

    if (count == 0u)                                        /* cmpwi r6,0 ; bc 12,2  @0x8009A118 */
        return;
    base[0] = 0xE0001800u;                                  /* addi r4, r3, 6144     @0x8009A124 */
    base[1] = 0xE0001AA0u;                                  /* addi r0, r3, 6816     @0x8009A12C */
    remaining = count;                                      /* stw r6, 12(r1)        @0x8009A138 */
    i = 0u;                                                 /* stw r7, 16(r1)        @0x8009A13C */
    r27 = 32u;                                              /* li r27, 32            @0x8009A134 */
    if ((s32)count < 32)                                    /* cmpwi r6,32 ; bc 4,0  @0x8009A148 */
        r27 = r26;                                          /* or r27, r26, r26      @0x8009A14C */
    if (r27 != 0u) {                                        /* cmpwi r27,0 ; bc 12,2 @0x8009A154 */
        table[i] = cursor & 0x1Fu;                          /* rlwinm r4,r4,0,27,31  @0x8009A16C */
        r5 = r27 * 20u;                                     /* mulli r5, r27, 20     @0x8009A174 */
        r3 = o_fn_805ED460(c, base[i], cursor - table[i], r5);   /* bl               @0x8009A190 */
        (void)r3;
        cursor = cursor + r27 * 20u;                        /* mulli r3,r27,20 ; add @0x8009A1A0 */
        remaining -= r27;                                   /* subf r0, r27, r0      @0x8009A1A4 */
    }
    r27 = 0u;                                               /* li r27, 0             @0x8009A1B4 */
    do {
        if ((s32)r26 > 32)                                  /* cmpwi r26,32 ; bc 12,1 @0x8009A1B8 */
            r29 = 32u;                                      /* li r29, 32            @0x8009A1BC */
        else
            r29 = r26;                                      /* or r29, r26, r26      @0x8009A1C4 */
        r28 = base[i] + table[i] * 20u;                     /* lwz r5,12(r5) ; mulli ; add r28,r5,r4 @0x8009A208 */
        i = (i + 1u) & 1u;                                  /* rlwinm/xor/subf       @0x8009A204 */
        r6 = remaining;                                     /* lwz r6, 12(r1)        @0x8009A1D0 */
        if ((s32)r6 >= 32)                                  /* cmpwi r6,32 ; bc 4,0  @0x8009A1E4 */
            r30 = 32u;                                      /* li r30, 32            @0x8009A1D4 */
        else
            r30 = r6;                                       /* or r30, r6, r6        @0x8009A210 */
        if (r30 != 0u) {                                    /* cmpwi r30,0 ; bc 12,2 @0x8009A214 */
            table[i] = cursor & 0x1Fu;                      /* rlwinm r0,r4,0,27,31  @0x8009A230 */
            r5 = r30 * 20u;                                 /* mulli r5, r30, 20     @0x8009A220 */
            r3 = o_fn_805ED460(c, base[i], cursor - table[i], r5);   /* bl             @0x8009A254 */
            cursor = cursor + r30 * 20u;                    /* mulli r4,r30,20 ; add @0x8009A264 */
            remaining -= r30;                               /* subf r0, r30, r0      @0x8009A268 */
        } else {
            r3 = 0u;                                        /* li r3, 0              @0x8009A278 */
        }
        o_fn_805ED5A0(c, r3 + r27);                         /* add r3,r27,r3 ; bl    @0x8009A280 */
        o_fn_80099F74(c, r28, r25, r24, r29);               /* mr r3,r28 ; bl fn_80099F74 @0x8009A298 */
        r26 = r26 - r29;                                    /* subf. r26, r29, r26   @0x8009A2A0 */
        r24 += r29 * 0x30u;                                 /* mulli r0,r29,48 ; add @0x8009A2A4 */
    } while ((s32)r26 > 0);                                 /* bc 12,1               @0x8009A2A8 */
}

static void o_fn_8009A2C0(CPUState* c, u32 r24, u32 r25, u32 cursor, u32 count) {
    u32 r26 = count;
    u32 base[2], table[2];
    u32 remaining, i, r3, r4, r5, r6, r27, r28, r29, r30;

    if (count == 0u)                                        /* cmpwi r6,0 ; bc 12,2  @0x8009A2E0 */
        return;
    base[0] = 0xE0001800u;                                  /* addi r4, r3, 6144     @0x8009A2EC */
    base[1] = 0xE0001BA0u;                                  /* addi r0, r3, 7072     @0x8009A2F4 */
    remaining = count;                                      /* stw r6, 12(r1)        @0x8009A300 */
    i = 0u;                                                 /* stw r7, 16(r1)        @0x8009A304 */
    r27 = 32u;                                              /* li r27, 32            @0x8009A2FC */
    if ((s32)count < 32)                                    /* cmpwi r6,32 ; bc 4,0  @0x8009A310 */
        r27 = r26;                                          /* or r27, r26, r26      @0x8009A314 */
    if (r27 != 0u) {                                        /* cmpwi r27,0 ; bc 12,2 @0x8009A31C */
        table[i] = cursor & 0x1Fu;                          /* rlwinm r4,r4,0,27,31  @0x8009A334 */
        r5 = r27 * 28u;                                     /* mulli r5, r27, 28     @0x8009A33C */
        r3 = o_fn_805ED460(c, base[i], cursor - table[i], r5);   /* bl               @0x8009A358 */
        (void)r3;
        cursor = cursor + r27 * 28u;                        /* mulli r3,r27,28 ; add @0x8009A368 */
        remaining -= r27;                                   /* subf r0, r27, r0      @0x8009A36C */
    }
    r27 = 0u;                                               /* li r27, 0             @0x8009A37C */
    do {
        if ((s32)r26 > 32)                                  /* cmpwi r26,32 ; bc 12,1 @0x8009A380 */
            r29 = 32u;                                      /* li r29, 32            @0x8009A384 */
        else
            r29 = r26;                                      /* or r29, r26, r26      @0x8009A38C */
        r28 = base[i] + table[i] * 28u;                     /* lwz r5,12(r5) ; mulli ; add r28,r5,r4 @0x8009A3D0 */
        i = (i + 1u) & 1u;                                  /* rlwinm/xor/subf       @0x8009A3CC */
        r6 = remaining;                                     /* lwz r6, 12(r1)        @0x8009A398 */
        if ((s32)r6 >= 32)                                  /* cmpwi r6,32 ; bc 4,0  @0x8009A3AC */
            r30 = 32u;                                      /* li r30, 32            @0x8009A39C */
        else
            r30 = r6;                                       /* or r30, r6, r6        @0x8009A3D8 */
        if (r30 != 0u) {                                    /* cmpwi r30,0 ; bc 12,2 @0x8009A3DC */
            table[i] = cursor & 0x1Fu;                      /* rlwinm r0,r4,0,27,31  @0x8009A3F8 */
            r5 = r30 * 28u;                                 /* mulli r5, r30, 28     @0x8009A3E8 */
            r3 = o_fn_805ED460(c, base[i], cursor - table[i], r5);   /* bl             @0x8009A41C */
            cursor = cursor + r30 * 28u;                    /* mulli r4,r30,28 ; add @0x8009A42C */
            remaining -= r30;                               /* subf r0, r30, r0      @0x8009A430 */
        } else {
            r3 = 0u;                                        /* li r3, 0              @0x8009A440 */
        }
        o_fn_805ED5A0(c, r3 + r27);                         /* add r3,r27,r3 ; bl    @0x8009A448 */
        r6 = mem_read32(c, r24);                            /* lwz r5, 0(r24) AFTER the wait @0x8009A44C */
        o_fn_8009A018(c, r28, r25, r6, r29);                /* mr r3,r28 ; bl fn_8009A018 @0x8009A460 */
        r5 = mem_read32(c, r24);                            /* lwz r3, 0(r24)        @0x8009A468 */
        r26 = r26 - r29;                                    /* subf. r26, r29, r26   @0x8009A46C */
        mem_write32(c, r24, r5 + r29 * 0x30u);              /* mulli ; add ; stw     @0x8009A474 */
    } while ((s32)r26 > 0);                                 /* bc 12,1               @0x8009A478 */
}
static u32 tls_rotl32(u32 value, u32 sh) {
    sh &= 31u;
    return sh ? ((value << sh) | (value >> (32u - sh))) : value;
}


/* ---- void atn_Model_updateMatrices(void* self, const void* a, const u32* idx) ----
 * 5c.46 AP-FY (BATCH 23). THE ROOT: a DISPATCHER whose branches are the object graph, not
 * arithmetic. `r1` is modelled at 0x81000000 (MEM1 above the image, the choice AP-FT/AP-FU/AP-FX
 * made) because FOUR of its callees receive the ADDRESS of its own stack slot and two receive the
 * addresses of its own stack TEMPS - so this model's frame is GUEST MEMORY, not a C local. The
 * port uses the code layer's modelled frame (0x817FF000, `tls_platform.h` part 7) for the same
 * reason; the two addresses never have to agree because every temp is transient.
 */
static void o_atn_Model_updateMatrices(CPUState* c, u32 self_, u32 a_, u32 idx_) {
    u32 r26 = self_;
    u32 r24 = a_;
    u32 r27 = idx_;
    u32 r31, r30, r29, r28, r25;
    u32 r1 = 0x81200000u;   /* THE ROOT'S OWN FRAME - and NOT 0x81000000, which every LEAF model in
                             * this file already uses for ITS frame (`o_fn_80090C58` and
                             * `o_fn_800910D4` put a temp at r1+0x08, i.e. exactly where this body's
                             * destination pointer WORD lives). A modelled frame is a GLOBAL guest
                             * address, so two models that share one ALIAS each other: the first run of
                             * this batch put the root at 0x81000000 and the callees' temp stores
                             * overwrote the caller's pointer word - 18 of 2 048 cases differed and
                             * every one had count >= 1, i.e. exactly the cases that call a callee. */
    u32 r0, r3, r4, r5, r6, r7, r8;

    /* the prologue (`stwu r1,-0xf0` / `mflr` / `stw` / `stmw r24,0xd0`) and the epilogue
     * (`lmw r24,0xd0` / `lwz` / `mtlr` / `addi` / `blr`) are the ABI, not the body: this layer has
     * no guest stack (AP-FD refusal #3) - EXCEPT that this body hands its own stack ADDRESSES to its
     * callees, so `r1` IS modelled (0x81000000, MEM1 above the image). The three `or`s below ARE the
     * argument moves. */
    r26 = r26 | r26;                                  /* or r26, r3, r3        @0x80091694 */
    r24 = r24 | r24;                                  /* or r24, r4, r4        @0x80091698 */
    r27 = r27 | r27;                                  /* or r27, r5, r5        @0x8009169C */
    r31 = (u32)(uintptr_t)fn_8008D784((void*)(uintptr_t)r26);  /* bl fn_8008D784 @0x800916A0 */
    r31 = r31 | r31;                                  /* or r31, r3, r3        @0x800916A4 */
    r4 = r24 | r24;                                   /* or r4, r24, r24       @0x800916A8 */
    r3 = r26 + 0x60u;                                 /* addi r3, r26, 96      @0x800916AC */
    o_atn_Matrix_copy(c, r3, r4);   /* @0x800916B0 */
    r0 = mem_read32(c, r31 + 0x48u);            /* lwz r0, 72(r31) @0x800916B4 */
    mem_write32(c, r26 + 0x5cu, r0);                   /* stw r0, 92(r26) @0x800916B8 */
    r3 = mem_read32(c, r26 + 0x20cu);           /* lwz r3, 524(r26) @0x800916BC */
    r4 = mem_read32(c, r31 + 0x48u);            /* lwz r4, 72(r31) @0x800916C0 */
    r0 = tls_rotl32(r3, 27u) & 0xC0000000u;           /* extlwi r0,r3,2,27 = rlwinm r0,r3,27,0,1 @0x800916C4 */
    r4 = r4 * 0x18u;                                  /* mulli r4, r4, 24      @0x800916C8 */
    r0 = (u32)((s32)r0 >> 31);                        /* srawi. r0, r0, 31     @0x800916CC */
    r4 = r26 + r4;                                    /* add r4, r26, r4       @0x800916D0 */
    r30 = r4 + 0x164u;                                /* addi r30, r4, 356     @0x800916D4 */
    if (r0 == 0u) goto l_704;                          /* bc 12,2 (beq)         @0x800916D8 */
    r0 = tls_rotl32(r3, 26u) & 0xC0000000u;           /* extlwi r0,r3,2,26 = rlwinm r0,r3,26,0,1 @0x800916DC */
    r0 = (u32)((s32)r0 >> 31);                        /* srawi. r0, r0, 31     @0x800916E0 */
    if (r0 == 0u) goto l_704;                          /* bc 12,2 (beq)         @0x800916E4 */
    r3 = sys_getMainManager();                        /* bl fn_8008B964        @0x800916E8 */
    r3 = (u32)(uintptr_t)fn_8008E2D4((void*)(uintptr_t)r3);  /* bl fn_8008E2D4 @0x800916EC */
    if ((s32)r3 != 3) goto l_704;                     /* cmp*  @0x800916F0 ; cmpwi r3, 3 ; bc 4,2 (bne) @0x800916F4 */
    r0 = 0xFFFFFFFFu;                                 /* li r0, -1             @0x800916F8 */
    mem_write32(c, r26 + 0x5cu, r0); /* stw r0, 92(r26)       @0x800916FC */
    r30 = r26 + 0x1c4u;                               /* addi r30, r26, 452    @0x80091700 */
l_704:
    r3 = r31 + 0x30u;                                 /* addi r3, r31, 48      @0x80091704 */
    r3 = area_getAreaId((const u32*)(uintptr_t)r3);   /* bl fn_80089ACC        @0x80091708 */
    r5 = r3 * 0x30u;                                  /* mulli r5, r3, 48      @0x8009170C */
    r3 = mem_read32(c, r30 + 0x8u);             /* lwz r3, 8(r30)  @0x80091710 */
    r4 = 0x1800u;                                     /* li r4, 6144           @0x80091714 */
    r29 = mem_read32(c, r3 + 0x38u);            /* lwz r29, 56(r3) @0x80091718 */
    r3 = r31 + 0x30u;                                 /* addi r3, r31, 48      @0x8009171C */
    r0 = 0x1800u - r5;                                /* subfic r0, r5, 6144   @0x80091720 */
    r4 = r4 | ~r5;                                    /* orc r4, r4, r5        @0x80091724 */
    r0 = r0 >> 1;                                     /* srwi r0, r0, 1        @0x80091728 */
    r0 = r4 - r0;                                     /* subf r0, r0, r4       @0x8009172C */
    r25 = r0 >> 31;                                   /* srwi r25, r0, 31      @0x80091730 */
    r3 = (u32)(uintptr_t)fn_8008EECC((void*)(uintptr_t)r3);  /* bl fn_8008EECC @0x80091734 */
    r28 = r3 | r3;                                    /* or r28, r3, r3        @0x80091738 */
    r3 = r30 | r30;                                   /* or r3, r30, r30       @0x8009173C */
    r3 = o_fn_80476130(c, r3);     /* bl fn_80476130        @0x80091740 */
    r0 = mem_read32(c, r26 + 0x58u);            /* lwz r0, 88(r26) @0x80091744 */
    r24 = r3 | r3;                                    /* or r24, r3, r3        @0x80091748 */
    mem_write32(c, r1 + 0x8u, r0);   /* stw r0, 8(r1)         @0x8009174C */
    r3 = r0 | r0;                                     /* or r3, r0, r0         @0x80091750 */
    r0 = mem_read32(c, r29 + 0x10u);            /* lwz r0, 16(r29) @0x80091754 */
    r4 = r0 * 0x30u;                                  /* mulli r4, r0, 48      @0x80091758 */
    o_DCZeroRange(c, r3, r4);            /* bl DCZeroRange        @0x8009175C */
    if (r25 == 0u) goto l_918F4;                       /* cmp*  @0x80091760 ; cmpwi r25,0 ; bc 12,2 @0x80091764 */
    if (r27 == 0u) goto l_917F4;                       /* cmp*  @0x80091768 ; cmpwi r27,0 ; bc 12,2 @0x8009176C */
    /* ---- HALF ONE, indexed: fn_8009A504 fills the destination, then the loop --------------- */
    r3 = mem_read32(c, r30 + 0x8u);             /* lwz r3, 8(r30)  @0x80091770 */
    r4 = r24 | r24;                                   /* or r4, r24, r24       @0x80091774 */
    r5 = r28 | r28;                                   /* or r5, r28, r28       @0x80091778 */
    r6 = r27 | r27;                                   /* or r6, r27, r27       @0x8009177C */
    r7 = mem_read32(c, r3 + 0x44u);             /* lwz r7, 68(r3)  @0x80091780 */
    r8 = r26 + 0x60u;                                 /* addi r8, r26, 96      @0x80091784 */
    r3 = 0xE0000000u;                                 /* lis r3, -8192         @0x80091788 */
    o_fn_8009A504(c, r3, r4, r5, r6, r7, r8);   /* @0x8009178C */
    r24 = 0u;                                         /* li r24, 0             @0x80091790 */
    r30 = 0u;                                         /* li r30, 0             @0x80091794 */
    goto l_917E4;                                     /* b 0x800917E4          @0x80091798 */
l_9179C:
    r0 = mem_read32(c, r29 + 0x18u);            /* lwz r0, 24(r29) @0x8009179C */
    r3 = r1 + 0xa0u;                         /* addi r3, r1, 160      @0x800917A0 */
    r5 = r26 + 0x60u;                                 /* addi r5, r26, 96      @0x800917A4 */
    r4 = r0 + r30;                                    /* add r4, r0, r30       @0x800917A8 */
    r0 = mem_read32(c, r4 + 0x4u);              /* lwz r0, 4(r4)   @0x800917AC */
    r0 = r0 << 2;                                     /* slwi r0, r0, 2        @0x800917B0 */
    r0 = mem_read32(c, r27 + r0);               /* lwzx r0, r27, r0 @0x800917B4 */
    r0 = r0 * 0x30u;                                  /* mulli r0, r0, 48      @0x800917B8 */
    r4 = r28 + r0;                                    /* add r4, r28, r0       @0x800917BC */
    o_atn_Matrix_concat(c, r3, r4, r5);    /* bl atn_Matrix_concat  @0x800917C0 */
    r3 = mem_read32(c, r1 + 0x8u);                   /* lwz r3, 8(r1)   @0x800917C4 */
    r4 = r1 + 0xa0u;                         /* addi r4, r1, 160      @0x800917C8 */
    o_atn_Matrix_copy(c, r3, r4);  /* bl atn_Matrix_copy @0x800917CC */
    r3 = mem_read32(c, r1 + 0x8u);                   /* lwz r3, 8(r1)   @0x800917D0 */
    r30 = r30 + 8u;                                   /* addi r30, r30, 8      @0x800917D4 */
    r24 = r24 + 1u;                                   /* addi r24, r24, 1      @0x800917D8 */
    r0 = r3 + 0x30u;                                  /* addi r0, r3, 48       @0x800917DC */
    mem_write32(c, r1 + 0x8u, r0);   /* stw r0, 8(r1)         @0x800917E0 */
l_917E4:
    r0 = mem_read32(c, r29 + 0x14u);            /* lwz r0, 20(r29) @0x800917E4 */
    if ((s32)r24 < (s32)r0) goto l_9179C;              /* cmp*  @0x800917E8 ; cmpw r24,r0 ; bc 12,0 (blt) @0x800917EC */
    goto l_9186C;                                     /* b 0x8009186C          @0x800917F0 */
l_917F4:
    /* ---- HALF ONE, not indexed: fn_8009A490, then the loop --------------------------------- */
    r3 = r31 + 0x30u;                                 /* addi r3, r31, 48      @0x800917F4 */
    r3 = area_getAreaId((const u32*)(uintptr_t)r3);   /* bl fn_80089ACC        @0x800917F8 */
    r6 = r3 | r3;                                     /* or r6, r3, r3         @0x800917FC */
    r4 = r24 | r24;                                   /* or r4, r24, r24       @0x80091800 */
    r5 = r28 | r28;                                   /* or r5, r28, r28       @0x80091804 */
    r7 = r26 + 0x60u;                                 /* addi r7, r26, 96      @0x80091808 */
    r3 = 0xE0000000u;                                 /* lis r3, -8192         @0x8009180C */
    o_fn_8009A490(c, r3, r4, r5, r6, r7);      /* bl fn_8009A490        @0x80091810 */
    r24 = 0u;                                         /* li r24, 0             @0x80091814 */
    r27 = 0u;                                         /* li r27, 0             @0x80091818 */
    goto l_91860;                                     /* b 0x80091860          @0x8009181C */
l_91820:
    r0 = mem_read32(c, r29 + 0x18u);            /* lwz r0, 24(r29) @0x80091820 */
    r3 = r1 + 0x70u;                         /* addi r3, r1, 112      @0x80091824 */
    r5 = r26 + 0x60u;                                 /* addi r5, r26, 96      @0x80091828 */
    r4 = r0 + r27;                                    /* add r4, r0, r27       @0x8009182C */
    r0 = mem_read32(c, r4 + 0x4u);              /* lwz r0, 4(r4)   @0x80091830 */
    r0 = r0 * 0x30u;                                  /* mulli r0, r0, 48      @0x80091834 */
    r4 = r28 + r0;                                    /* add r4, r28, r0       @0x80091838 */
    o_atn_Matrix_concat(c, r3, r4, r5);    /* bl atn_Matrix_concat  @0x8009183C */
    r3 = mem_read32(c, r1 + 0x8u);                   /* lwz r3, 8(r1)   @0x80091840 */
    r4 = r1 + 0x70u;                         /* addi r4, r1, 112      @0x80091844 */
    o_atn_Matrix_copy(c, r3, r4);  /* bl atn_Matrix_copy @0x80091848 */
    r3 = mem_read32(c, r1 + 0x8u);                   /* lwz r3, 8(r1)   @0x8009184C */
    r27 = r27 + 8u;                                   /* addi r27, r27, 8      @0x80091850 */
    r24 = r24 + 1u;                                   /* addi r24, r24, 1      @0x80091854 */
    r0 = r3 + 0x30u;                                  /* addi r0, r3, 48       @0x80091858 */
    mem_write32(c, r1 + 0x8u, r0);   /* stw r0, 8(r1)         @0x8009185C */
l_91860:
    r0 = mem_read32(c, r29 + 0x14u);            /* lwz r0, 20(r29) @0x80091860 */
    if ((s32)r24 < (s32)r0) goto l_91820;              /* cmp*  @0x80091864 ; cmpw r24,r0 ; blt     @0x80091868 */
l_9186C:
    /* ---- the pipeline's three-way gate, then the three FOCUS calls -------------------------- */
    r6 = mem_read32(c, r29 + 0x1cu);            /* lwz r6, 28(r29) @0x8009186C */
    if ((s32)r6 != 0) goto l_91890;                    /* cmp*  @0x80091870 ; cmpwi r6,0 ; bc 4,2 (bne) @0x80091874 */
    r0 = mem_read32(c, r29 + 0x24u);            /* lwz r0, 36(r29) @0x80091878 */
    if ((s32)r0 != 0) goto l_91890;                    /* cmp*  @0x8009187C ; cmpwi r0,0 ; bne      @0x80091880 */
    r0 = mem_read32(c, r29 + 0x2cu);            /* lwz r0, 44(r29) @0x80091884 */
    if ((s32)r0 == 0) goto l_91A7C;                    /* cmp*  @0x80091888 ; cmpwi r0,0 ; beq      @0x8009188C */
l_91890:
    r3 = mem_read32(c, r1 + 0x8u);                   /* lwz r3, 8(r1)   @0x80091890 */
    r4 = 0xE0000000u;                                 /* lis r4, -8192         @0x80091894 */
    r5 = mem_read32(c, r29 + 0x20u);            /* lwz r5, 32(r29) @0x80091898 */
    o_fn_8009A0F8(c, r3, r4, r5, r6);   /* @0x8009189C */
    r0 = mem_read32(c, r29 + 0x1cu);            /* lwz r0, 28(r29) @0x800918A0 */
    r3 = r1 + 0x8u;                      /* addi r3, r1, 8        @0x800918A4 */
    r5 = mem_read32(c, r1 + 0x8u);                   /* lwz r5, 8(r1)   @0x800918A8 */
    r4 = 0xE0000000u;                                 /* lis r4, -8192         @0x800918AC */
    r0 = r0 * 0x30u;                                  /* mulli r0, r0, 48      @0x800918B0 */
    r0 = r5 + r0;                                     /* add r0, r5, r0        @0x800918B4 */
    mem_write32(c, r1 + 0x8u, r0);   /* stw r0, 8(r1)         @0x800918B8 */
    r5 = mem_read32(c, r29 + 0x28u);            /* lwz r5, 40(r29) @0x800918BC */
    r6 = mem_read32(c, r29 + 0x24u);            /* lwz r6, 36(r29) @0x800918C0 */
    o_fn_8009A2C0(c, r3, r4, r5, r6);   /* @0x800918C4 */
    r0 = mem_read32(c, r29 + 0x24u);            /* lwz r0, 36(r29) @0x800918C8 */
    r3 = r1 + 0x8u;                      /* addi r3, r1, 8        @0x800918CC */
    r5 = mem_read32(c, r1 + 0x8u);                   /* lwz r5, 8(r1)   @0x800918D0 */
    r4 = 0xE0000000u;                                 /* lis r4, -8192         @0x800918D4 */
    r0 = r0 * 0x30u;                                  /* mulli r0, r0, 48      @0x800918D8 */
    r0 = r5 + r0;                                     /* add r0, r5, r0        @0x800918DC */
    mem_write32(c, r1 + 0x8u, r0);   /* stw r0, 8(r1)         @0x800918E0 */
    r5 = mem_read32(c, r29 + 0x30u);            /* lwz r5, 48(r29) @0x800918E4 */
    r6 = mem_read32(c, r29 + 0x2cu);            /* lwz r6, 44(r29) @0x800918E8 */
    o_fn_800910D4(c, r3, r4, r5, r6); /* @0x800918EC */
    goto l_91A7C;                                     /* b 0x80091A7C          @0x800918F0 */
l_918F4:
    /* ---- HALF TWO, indexed: fn_80090834, then the loop ------------------------------------- */
    if (r27 == 0u) goto l_91980;                       /* cmp*  @0x800918F4 ; cmpwi r27,0 ; bc 12,2 @0x800918F8 */
    r3 = mem_read32(c, r30 + 0x8u);             /* lwz r3, 8(r30)  @0x800918FC */
    r4 = r24 | r24;                                   /* or r4, r24, r24       @0x80091900 */
    r5 = r28 | r28;                                   /* or r5, r28, r28       @0x80091904 */
    r6 = r27 | r27;                                   /* or r6, r27, r27       @0x80091908 */
    r7 = mem_read32(c, r3 + 0x44u);             /* lwz r7, 68(r3)  @0x8009190C */
    r8 = r26 + 0x60u;                                 /* addi r8, r26, 96      @0x80091910 */
    r3 = 0xE0000000u;                                 /* lis r3, -8192         @0x80091914 */
    o_fn_80090834(c, r3, r4, r5, r6, r7, r8);   /* @0x80091918 */
    r24 = 0u;                                         /* li r24, 0             @0x8009191C */
    r30 = 0u;                                         /* li r30, 0             @0x80091920 */
    goto l_91970;                                     /* b 0x80091970          @0x80091924 */
l_91928:
    r0 = mem_read32(c, r29 + 0x18u);            /* lwz r0, 24(r29) @0x80091928 */
    r3 = r1 + 0x40u;                         /* addi r3, r1, 64       @0x8009192C */
    r5 = r26 + 0x60u;                                 /* addi r5, r26, 96      @0x80091930 */
    r4 = r0 + r30;                                    /* add r4, r0, r30       @0x80091934 */
    r0 = mem_read32(c, r4 + 0x4u);              /* lwz r0, 4(r4)   @0x80091938 */
    r0 = r0 << 2;                                     /* slwi r0, r0, 2        @0x8009193C */
    r0 = mem_read32(c, r27 + r0);               /* lwzx r0, r27, r0 @0x80091940 */
    r0 = r0 * 0x30u;                                  /* mulli r0, r0, 48      @0x80091944 */
    r4 = r28 + r0;                                    /* add r4, r28, r0       @0x80091948 */
    o_atn_Matrix_concat(c, r3, r4, r5);    /* bl atn_Matrix_concat  @0x8009194C */
    r3 = mem_read32(c, r1 + 0x8u);                   /* lwz r3, 8(r1)   @0x80091950 */
    r4 = r1 + 0x40u;                         /* addi r4, r1, 64       @0x80091954 */
    o_atn_Matrix_copy(c, r3, r4);  /* bl atn_Matrix_copy @0x80091958 */
    r3 = mem_read32(c, r1 + 0x8u);                   /* lwz r3, 8(r1)   @0x8009195C */
    r30 = r30 + 8u;                                   /* addi r30, r30, 8      @0x80091960 */
    r24 = r24 + 1u;                                   /* addi r24, r24, 1      @0x80091964 */
    r0 = r3 + 0x30u;                                  /* addi r0, r3, 48       @0x80091968 */
    mem_write32(c, r1 + 0x8u, r0);   /* stw r0, 8(r1)         @0x8009196C */
l_91970:
    r0 = mem_read32(c, r29 + 0x14u);            /* lwz r0, 20(r29) @0x80091970 */
    if ((s32)r24 < (s32)r0) goto l_91928;              /* cmp*  @0x80091974 ; cmpw r24,r0 ; blt     @0x80091978 */
    goto l_919F8;                                     /* b 0x800919F8          @0x8009197C */
l_91980:
    /* ---- HALF TWO, not indexed: fn_800908FC, then the loop --------------------------------- */
    r3 = r31 + 0x30u;                                 /* addi r3, r31, 48      @0x80091980 */
    r3 = area_getAreaId((const u32*)(uintptr_t)r3);   /* bl fn_80089ACC        @0x80091984 */
    r6 = r3 | r3;                                     /* or r6, r3, r3         @0x80091988 */
    r4 = r24 | r24;                                   /* or r4, r24, r24       @0x8009198C */
    r5 = r28 | r28;                                   /* or r5, r28, r28       @0x80091990 */
    r7 = r26 + 0x60u;                                 /* addi r7, r26, 96      @0x80091994 */
    r3 = 0xE0000000u;                                 /* lis r3, -8192         @0x80091998 */
    o_fn_800908FC(c, r3, r4, r5, r6, r7);      /* bl fn_800908FC        @0x8009199C */
    r24 = 0u;                                         /* li r24, 0             @0x800919A0 */
    r27 = 0u;                                         /* li r27, 0             @0x800919A4 */
    goto l_919EC;                                     /* b 0x800919EC          @0x800919A8 */
l_919AC:
    r0 = mem_read32(c, r29 + 0x18u);            /* lwz r0, 24(r29) @0x800919AC */
    r3 = r1 + 0x10u;                         /* addi r3, r1, 16       @0x800919B0 */
    r5 = r26 + 0x60u;                                 /* addi r5, r26, 96      @0x800919B4 */
    r4 = r0 + r27;                                    /* add r4, r0, r27       @0x800919B8 */
    r0 = mem_read32(c, r4 + 0x4u);              /* lwz r0, 4(r4)   @0x800919BC */
    r0 = r0 * 0x30u;                                  /* mulli r0, r0, 48      @0x800919C0 */
    r4 = r28 + r0;                                    /* add r4, r28, r0       @0x800919C4 */
    o_atn_Matrix_concat(c, r3, r4, r5);    /* bl atn_Matrix_concat  @0x800919C8 */
    r3 = mem_read32(c, r1 + 0x8u);                   /* lwz r3, 8(r1)   @0x800919CC */
    r4 = r1 + 0x10u;                         /* addi r4, r1, 16       @0x800919D0 */
    o_atn_Matrix_copy(c, r3, r4);  /* bl atn_Matrix_copy @0x800919D4 */
    r3 = mem_read32(c, r1 + 0x8u);                   /* lwz r3, 8(r1)   @0x800919D8 */
    r27 = r27 + 8u;                                   /* addi r27, r27, 8      @0x800919DC */
    r24 = r24 + 1u;                                   /* addi r24, r24, 1      @0x800919E0 */
    r0 = r3 + 0x30u;                                  /* addi r0, r3, 48       @0x800919E4 */
    mem_write32(c, r1 + 0x8u, r0);   /* stw r0, 8(r1)         @0x800919E8 */
l_919EC:
    r0 = mem_read32(c, r29 + 0x14u);            /* lwz r0, 20(r29) @0x800919EC */
    if ((s32)r24 < (s32)r0) goto l_919AC;              /* cmp*  @0x800919F0 ; cmpw r24,r0 ; blt     @0x800919F4 */
l_919F8:
    r6 = mem_read32(c, r29 + 0x1cu);            /* lwz r6, 28(r29) @0x800919F8 */
    if ((s32)r6 != 0) goto l_91A1C;                    /* cmp*  @0x800919FC ; cmpwi r6,0 ; bne      @0x80091A00 */
    r0 = mem_read32(c, r29 + 0x24u);            /* lwz r0, 36(r29) @0x80091A04 */
    if ((s32)r0 != 0) goto l_91A1C;                    /* cmp*  @0x80091A08 ; cmpwi r0,0 ; bne      @0x80091A0C */
    r0 = mem_read32(c, r29 + 0x2cu);            /* lwz r0, 44(r29) @0x80091A10 */
    if ((s32)r0 == 0) goto l_91A7C;                    /* cmp*  @0x80091A14 ; cmpwi r0,0 ; beq      @0x80091A18 */
l_91A1C:
    r3 = mem_read32(c, r1 + 0x8u);                   /* lwz r3, 8(r1)   @0x80091A1C */
    r4 = 0xE0000000u;                                 /* lis r4, -8192         @0x80091A20 */
    r5 = mem_read32(c, r29 + 0x20u);            /* lwz r5, 32(r29) @0x80091A24 */
    o_fn_800909B0(c, r3, r4, r5, r6); /* @0x80091A28 */
    r0 = mem_read32(c, r29 + 0x1cu);            /* lwz r0, 28(r29) @0x80091A2C */
    r3 = r1 + 0x8u;                      /* addi r3, r1, 8        @0x80091A30 */
    r5 = mem_read32(c, r1 + 0x8u);                   /* lwz r5, 8(r1)   @0x80091A34 */
    r4 = 0xE0000000u;                                 /* lis r4, -8192         @0x80091A38 */
    r0 = r0 * 0x30u;                                  /* mulli r0, r0, 48      @0x80091A3C */
    r0 = r5 + r0;                                     /* add r0, r5, r0        @0x80091A40 */
    mem_write32(c, r1 + 0x8u, r0);   /* stw r0, 8(r1)         @0x80091A44 */
    r5 = mem_read32(c, r29 + 0x28u);            /* lwz r5, 40(r29) @0x80091A48 */
    r6 = mem_read32(c, r29 + 0x24u);            /* lwz r6, 36(r29) @0x80091A4C */
    o_fn_80090C58(c, r3, r4, r5, r6); /* @0x80091A50 */
    r0 = mem_read32(c, r29 + 0x24u);            /* lwz r0, 36(r29) @0x80091A54 */
    r3 = r1 + 0x8u;                      /* addi r3, r1, 8        @0x80091A58 */
    r5 = mem_read32(c, r1 + 0x8u);                   /* lwz r5, 8(r1)   @0x80091A5C */
    r4 = 0xE0000000u;                                 /* lis r4, -8192         @0x80091A60 */
    r0 = r0 * 0x30u;                                  /* mulli r0, r0, 48      @0x80091A64 */
    r0 = r5 + r0;                                     /* add r0, r5, r0        @0x80091A68 */
    mem_write32(c, r1 + 0x8u, r0);   /* stw r0, 8(r1)         @0x80091A6C */
    r5 = mem_read32(c, r29 + 0x30u);            /* lwz r5, 48(r29) @0x80091A70 */
    r6 = mem_read32(c, r29 + 0x2cu);            /* lwz r6, 44(r29) @0x80091A74 */
    o_fn_800910D4(c, r3, r4, r5, r6); /* @0x80091A78 */
l_91A7C:
    return;
}


/* =============================================================================================
 * 5c.46 AP-GE (BATCH 29): `__init_user` AND `__init_cpp` - THE ENTRY CHAIN's last two bodies.
 *
 * Both models are INSTRUCTION FOR INSTRUCTION against the retail text, and they are the first in
 * this file whose subject is a MEMORY TABLE rather than an operand: `__init_cpp` computes `_ctors`
 * (0x8072D2A0) from a `lis`/`addi` pair, so the table's ADDRESS is part of the body and the table's
 * CONTENT is the case's - which is why these two models read guest memory and never the case's
 * generator.
 *
 * THE FRAME IS A SHARED ADDRESS FOR THIS KIND (`TLS_CASE_INIT_FRAME`), which trap (CCCC) otherwise
 * forbids: the two words the bodies write ARE part of the compared line, so the two models have to
 * write the same addresses. They never coexist - the oracle keeps MEM1 in `s_ram` and the probe
 * maps it - and a mismatch shows up as the 0xA5A5A5A5 poison in one side's `lr=`.
 *
 * WHAT EACH MODEL DECLARES AT ENTRY, and why (port/code/init_user.c says the same thing):
 *   - `c->lr` = 0x800041A8, the retail's return address at `__start`'s `bl __init_user`; the body
 *     stores it and restores it, and the stored word is a compared field.
 *   - `gpr[31]` = 0, the value nothing in the loop reads. The PROBE cannot accept an entry register
 *     (a C body has arguments, not a register file), so the model declares it instead of inheriting
 *     the last case's.
 * ============================================================================================= */
static void o___init_user(CPUState* c) {
    u32* g = c->gpr;

    g[1] = TLS_CASE_INIT_FRAME;                     /* the entry r1 the case and the port share */
    c->lr = 0x800041A8u;                            /* the LR at `bl __init_user`   @0x800041A4 */
    g[1] = g[1] - 16u;                              /* stwu r1, -16(r1)             @0x805F88C0 */
    g[0] = c->lr;                                   /* mflr r0                      @0x805F88C4 */
    mem_write32(c, g[1] + 0x14u, g[0]);             /* stw  r0, 20(r1)              @0x805F88C8 */
    /* THE `bl` WRITES LR TOO, and that is what the callee's `mflr` reads: the instruction after the
     * branch is 0x805F88D0. The port cannot write a guest LR from C, so `port/code/init_user.c`
     * declares the same value as `INIT_CPP_LR` - stated on both sides, and this arm existed with the
     * CALLER's LR here until the comparison named it (`clr=800041A8` vs `805F88D0`, every case,
     * one field: trap (XX) - the first failure was the model of the CALL, not of the table). */
    c->lr = 0x805F88D0u;                            /* the LR `bl __init_cpp` installs @0x805F88CC */
    o___init_cpp(c, g[1]);                          /* bl   __init_cpp              @0x805F88CC */
    g[0] = mem_read32(c, g[1] + 0x14u);             /* lwz  r0, 20(r1)              @0x805F88D0 */
    c->lr = g[0];                                   /* mtlr r0                      @0x805F88D4 */
    g[1] = g[1] + 16u;                              /* addi r1, r1, 16              @0x805F88D8 */
    /* blr                                                                         @0x805F88DC */
}

static void o___init_cpp(CPUState* c, u32 r1_in) {
    u32* g = c->gpr;

    g[1] = r1_in;
    g[1] = g[1] - 16u;                              /* stwu r1, -16(r1)             @0x805F88E0 */
    g[0] = c->lr;                                   /* mflr r0                      @0x805F88E4 */
    mem_write32(c, g[1] + 0x14u, g[0]);             /* stw  r0, 20(r1)              @0x805F88E8 */
    g[31] = 0u;                                     /* THE ENTRY r31, declared      (see above) */
    mem_write32(c, g[1] + 0x0cu, g[31]);            /* stw  r31, 12(r1)             @0x805F88EC */
    g[31] = TLS_CASE_INIT_CTORS;                    /* lis  r31, _ctors@h           @0x805F88F0 */
                                                    /* addi r31, r31, _ctors@l      @0x805F88F4 */
    goto l_805F8908;                                /* b    0x805F8908              @0x805F88F8 */
l_805F88FC:
    /* mtctr r12 ; bctrl - the SHARED recording stub, which is the port's resolver as well. */
    g[3] = tls_case_guest_stub(g[12], 0u, 0u, 0u, 0u, 0u);   /* @0x805F88FC-0x805F8900 */
    g[31] = g[31] + 4u;                             /* addi r31, r31, 4             @0x805F8904 */
l_805F8908:
    g[12] = mem_read32(c, g[31]);                   /* lwz  r12, 0(r31)             @0x805F8908 */
    if (g[12] != 0u)                                /* cmpwi r12, 0                 @0x805F890C */
        goto l_805F88FC;                            /* bc   4,2 (bne)               @0x805F8910 */
    g[0] = mem_read32(c, g[1] + 0x14u);             /* lwz  r0, 20(r1)              @0x805F8914 */
    g[31] = mem_read32(c, g[1] + 0x0cu);            /* lwz  r31, 12(r1)             @0x805F8918 */
    c->lr = g[0];                                   /* mtlr r0                      @0x805F891C */
    g[1] = g[1] + 16u;                              /* addi r1, r1, 16              @0x805F8920 */
    /* blr                                                                         @0x805F8924 */
}

/* =============================================================================================
 * 5c.46 AP-GG (BATCH 31): `atn_HUD_projectWorldPoints` - retail 0x8009F4AC, 476 B, 119 instructions,
 * `src/game_hud.c:1412`. **THE LAST BODY OF THE PHASE 1 TIMELINE.**
 *
 * This model is what `port/code/hud.c` is compared against, statement for statement, and the two
 * were written from the SAME 119 retail words - which is why neither of them is the specification
 * (trap (UUU)). The three independent readings are `build/asm_diff.py` (119 = 119), the `@0x`
 * citation audit (`tools/cite_diff.py`) and the tracked test's hand-computed expectations.
 *
 * THREE THINGS THIS MODEL HAS THAT NO MODEL BEFORE IT DID:
 *
 *   1. **IT DISPATCHES THE ROOT WITH ITS OWN FIRST ARGUMENT.** `mr r3, r31` at 0x8009F620 makes the
 *      object the body was HANDED the ROOT's `self`, so the case has to seed one block with two
 *      layouts (`TLS_CASE_HP_OBJ`) - and `tls_case_md_seed` is shared with kind 50 so the two kinds
 *      cannot plant the ROOT's eleven blocks differently.
 *   2. **IT CALLS THREE LANDED MODELS IN ONE PATH**: `PSMTXConcat`, `atn_Model_updateMatrices` (whose
 *      own closure is the whole focus/radar pipeline) and `atn_Lockon_updateTargetTextures`. The
 *      `nr=` field of the compared line is the ROOT's recorder count, so "the ROOT ran" is measured
 *      and not inferred.
 *   3. **IT HAS ITS OWN FRAME, THIRD IN THE FILE.** `r1+0x8` is handed to the lockon body as a READ
 *      pointer and `r1+0x10`/`r1+0x40`/`r1+0x70` are `PSMTXConcat` outputs, so the frame must be
 *      guest memory. It is 0x81301F40 (base 0x81302000): distinct from the ROOT's 0x81200000 and
 *      from every LEAF's 0x81000000 - trap (CCCC), and this body CALLS both of those.
 *
 * THE RETURN ADDRESS IS DECLARED, NOT DERIVED, exactly as the port declares it: nothing in the image
 * calls this body by name (`port_boot_order.py` lists it among the 68 never called), so there is no
 * retail LR to transcribe, and the slot is outside every case block.
 * ============================================================================================= */
static void o_atn_HUD_projectWorldPoints(CPUState* c, u32 self_, u32 obj_) {
    u32 r30 = self_;                                  /* or   r30, r3, r3   @0x8009F4CC */
    u32 r31 = obj_;                                   /* or   r31, r4, r4   @0x8009F4D4 */
    u32 r1 = 0x81301F40u;   /* stwu r1, -192(r1) from base 0x81302000      @0x8009F4AC */
    u32 r0, r3, r4, r5, r27, r28, r29;

    r0 = 0u;                                          /* mflr r0 - DECLARED        @0x8009F4B0 */
    mem_write32(c, r1 + 0xC4u, r0);                   /* stw  r0, 196(r1)          @0x8009F4B4 */
    /* `addi r11, r1, 192` and `bl _savegpr_27` are the ABI, not the body.  @0x8009F4B8-4BC */

    /* ---- step 1: `self+0x30..0x5f` -> the frame Mtx, in the retail's interleaved order ---------- */
    o_psq_l(c, 1, r30 + 0x30u, 0);                    /* psq_l f1, 48(r3)          @0x8009F4C0 */
    r29 = r1 + 0x70u;                                 /* addi r29, r1, 112         @0x8009F4C4 */
    o_psq_l(c, 2, r30 + 0x38u, 0);                    /* psq_l f2, 56(r3)          @0x8009F4C8 */
    o_psq_l(c, 3, r30 + 0x40u, 0);                    /* psq_l f3, 64(r3)          @0x8009F4D0 */
    o_psq_l(c, 4, r30 + 0x48u, 0);                    /* psq_l f4, 72(r3)          @0x8009F4D8 */
    o_psq_l(c, 5, r30 + 0x50u, 0);                    /* psq_l f5, 80(r3)          @0x8009F4DC */
    o_psq_l(c, 6, r30 + 0x58u, 0);                    /* psq_l f6, 88(r3)          @0x8009F4E0 */
    o_psq_st(c, 6, r29 + 0x28u, 0);                   /* psq_st f6, 40(r29)        @0x8009F4E4 */
    o_psq_st(c, 1, r29 + 0x00u, 0);                   /* psq_st f1, 0(r29)         @0x8009F4E8 */
    o_psq_st(c, 2, r29 + 0x08u, 0);                   /* psq_st f2, 8(r29)         @0x8009F4EC */
    o_psq_st(c, 3, r29 + 0x10u, 0);                   /* psq_st f3, 16(r29)        @0x8009F4F0 */
    o_psq_st(c, 4, r29 + 0x18u, 0);                   /* psq_st f4, 24(r29)        @0x8009F4F4 */
    o_psq_st(c, 5, r29 + 0x20u, 0);                   /* psq_st f5, 32(r29)        @0x8009F4F8 */

    /* ---- step 2: the TWO-conjunct arm --------------------------------------------------------- */
    r3 = mem_read32(c, r30 + 0x6Cu);                  /* lwz r0, 108(r3)           @0x8009F4FC */
    r0 = r3 & 0x00000400u;      /* rlwinm r0, r0, 0, 21, 21 - MB = ME = 21  @0x8009F500 */
    if (r0 == 0x00000400u) {                          /* cmpwi r0, 1024 ; bc 4,2   @0x8009F504-8 */
        r3 = mem_read32(c, 0x8087EFB4u);        /* lwz r3, -26380(r13)       @0x8009F50C */
        r0 = mem_read32(c, r3 + 0x2F8u);              /* lwz r0, 760(r3)           @0x8009F510 */
        if (r0 == 4u) {                               /* cmpwi r0, 4 ; bc 4,2      @0x8009F514-8 */
            r3 = mem_read32(c, r3 + 0x2FCu);          /* lwz r3, 764(r3)           @0x8009F51C */
            r4 = r29;                                 /* or   r4, r29, r29         @0x8009F520 */
            r5 = r1 + 0x40u;                          /* addi r5, r1, 64           @0x8009F524 */
            r3 = r3 + 0x124u;                         /* addi r3, r3, 292          @0x8009F528 */
            o_PSMTXConcat(c, r3, r4, r5);             /* bl   PSMTXConcat          @0x8009F52C */
            r3 = r1 + 0x40u;                          /* addi r3, r1, 64           @0x8009F530 */
            o_psq_l(c, 1, r3 + 0x00u, 0);             /* psq_l f1, 0(r3)           @0x8009F534 */
            o_psq_l(c, 2, r3 + 0x08u, 0);             /* psq_l f2, 8(r3)           @0x8009F538 */
            o_psq_l(c, 3, r3 + 0x10u, 0);             /* psq_l f3, 16(r3)          @0x8009F53C */
            o_psq_l(c, 4, r3 + 0x18u, 0);             /* psq_l f4, 24(r3)          @0x8009F540 */
            o_psq_l(c, 5, r3 + 0x20u, 0);             /* psq_l f5, 32(r3)          @0x8009F544 */
            o_psq_l(c, 6, r3 + 0x28u, 0);             /* psq_l f6, 40(r3)          @0x8009F548 */
            o_psq_st(c, 1, r29 + 0x00u, 0);           /* psq_st f1, 0(r29)         @0x8009F54C */
            o_psq_st(c, 2, r29 + 0x08u, 0);           /* psq_st f2, 8(r29)         @0x8009F550 */
            o_psq_st(c, 3, r29 + 0x10u, 0);           /* psq_st f3, 16(r29)        @0x8009F554 */
            o_psq_st(c, 4, r29 + 0x18u, 0);           /* psq_st f4, 24(r29)        @0x8009F558 */
            o_psq_st(c, 5, r29 + 0x20u, 0);           /* psq_st f5, 32(r29)        @0x8009F55C */
            o_psq_st(c, 6, r29 + 0x28u, 0);           /* psq_st f6, 40(r29)        @0x8009F560 */
        }
    }
    /* ---- step 3: the copy-out then copy-back loop (TEST-FIRST, UNSIGNED) ---------------------- */
    r29 = mem_read32(c, r31 + 0x3Cu);                 /* lwz r29, 60(r31)          @0x8009F564 */
    r27 = 0u;                                         /* li  r27, 0                @0x8009F568 */
    r28 = 0u;                                         /* li  r28, 0                @0x8009F56C */
    goto l_HUD610;                                    /* b   0x8009F610            @0x8009F570 */
l_HUD574:
    r4 = r29 + r28;                                   /* add r4, r29, r28          @0x8009F574 */
    r0 = mem_read32(c, 0x8087EF40u);            /* lwz r0, -26496(r13)       @0x8009F578 */
    o_psq_l(c, 2, r4 + 0x08u, 0);                     /* psq_l f2, 8(r4)           @0x8009F57C */
    o_psq_l(c, 3, r4 + 0x10u, 0);                     /* psq_l f3, 16(r4)          @0x8009F580 */
    r3 = r0 + r28;                                    /* add r3, r0, r28           @0x8009F584 */
    o_psq_l(c, 4, r4 + 0x18u, 0);                     /* psq_l f4, 24(r4)          @0x8009F588 */
    o_psq_l(c, 5, r4 + 0x20u, 0);                     /* psq_l f5, 32(r4)          @0x8009F58C */
    o_psq_l(c, 6, r4 + 0x28u, 0);                     /* psq_l f6, 40(r4)          @0x8009F590 */
    o_psq_l(c, 1, r4 + 0x00u, 0);                     /* psq_l f1, 0(r4)           @0x8009F594 */
    /* THE GLOBAL GETS THE ORIGINAL `dst[i]` - this store block is ABOVE the branch. */
    o_psq_st(c, 1, r3 + 0x00u, 0);                    /* psq_st f1, 0(r3)          @0x8009F598 */
    o_psq_st(c, 2, r3 + 0x08u, 0);                    /* psq_st f2, 8(r3)          @0x8009F59C */
    o_psq_st(c, 3, r3 + 0x10u, 0);                    /* psq_st f3, 16(r3)         @0x8009F5A0 */
    o_psq_st(c, 4, r3 + 0x18u, 0);                    /* psq_st f4, 24(r3)         @0x8009F5A4 */
    o_psq_st(c, 5, r3 + 0x20u, 0);                    /* psq_st f5, 32(r3)         @0x8009F5A8 */
    o_psq_st(c, 6, r3 + 0x28u, 0);                    /* psq_st f6, 40(r3)         @0x8009F5AC */
    r0 = mem_read32(c, r30 + 0x80u);                  /* lwz r0, 128(r30)          @0x8009F5B0 */
    if (r0 != 0u) {                                   /* cmpwi r0, 0 ; bc 12,2     @0x8009F5B4-8 */
        r4 = r0 + r28;                                /* add r4, r0, r28           @0x8009F5BC */
        goto l_HUD5D4;                                /* b   0x8009F5D4            @0x8009F5C0 */
    }
    r3 = r1 + 0x70u;                                  /* addi r3, r1, 112          @0x8009F5C4 */
    r5 = r1 + 0x10u;                                  /* addi r5, r1, 16           @0x8009F5C8 */
    o_PSMTXConcat(c, r3, r4, r5);                     /* bl PSMTXConcat            @0x8009F5CC */
    r4 = r1 + 0x10u;                                  /* addi r4, r1, 16           @0x8009F5D0 */
l_HUD5D4:
    o_psq_l(c, 2, r4 + 0x08u, 0);                     /* psq_l f2, 8(r4)           @0x8009F5D4 */
    r3 = r29 + r28;                                   /* add r3, r29, r28          @0x8009F5D8 */
    o_psq_l(c, 3, r4 + 0x10u, 0);                     /* psq_l f3, 16(r4)          @0x8009F5DC */
    r27 = r27 + 1u;                                   /* addi r27, r27, 1          @0x8009F5E0 */
    o_psq_l(c, 4, r4 + 0x18u, 0);                     /* psq_l f4, 24(r4)          @0x8009F5E4 */
    r28 = r28 + 0x30u;                                /* addi r28, r28, 48         @0x8009F5E8 */
    o_psq_l(c, 5, r4 + 0x20u, 0);                     /* psq_l f5, 32(r4)          @0x8009F5EC */
    o_psq_l(c, 6, r4 + 0x28u, 0);                     /* psq_l f6, 40(r4)          @0x8009F5F0 */
    o_psq_l(c, 1, r4 + 0x00u, 0);                     /* psq_l f1, 0(r4)           @0x8009F5F4 */
    o_psq_st(c, 1, r3 + 0x00u, 0);                    /* psq_st f1, 0(r3)          @0x8009F5F8 */
    o_psq_st(c, 2, r3 + 0x08u, 0);                    /* psq_st f2, 8(r3)          @0x8009F5FC */
    o_psq_st(c, 3, r3 + 0x10u, 0);                    /* psq_st f3, 16(r3)         @0x8009F600 */
    o_psq_st(c, 4, r3 + 0x18u, 0);                    /* psq_st f4, 24(r3)         @0x8009F604 */
    o_psq_st(c, 5, r3 + 0x20u, 0);                    /* psq_st f5, 32(r3)         @0x8009F608 */
    o_psq_st(c, 6, r3 + 0x28u, 0);                    /* psq_st f6, 40(r3)         @0x8009F60C */
l_HUD610:
    r0 = mem_read32(c, r31 + 0x38u);                  /* lwz r0, 56(r31)           @0x8009F610 */
    if (r27 < r0)                                     /* cmplw r27, r0 ; bc 12,0   @0x8009F614-8 */
        goto l_HUD574;

    /* ---- step 4: THE ROOT, with this body's object as ITS `self` ----------------------------- */
    r0 = mem_read32(c, r31 + 0x50u);                  /* lwz r0, 80(r31)           @0x8009F61C */
    r3 = r31;                                         /* or  r3, r31, r31          @0x8009F620 */
    r4 = mem_read32(c, 0x8087EFB4u);            /* lwz r4, -26380(r13)       @0x8009F624 */
    r0 = r0 * 0x18u;                                  /* mulli r0, r0, 24          @0x8009F628 */
    r4 = r4 + 0x15Cu;                                 /* addi r4, r4, 348          @0x8009F62C */
    r5 = r31 + r0;                                    /* add r5, r31, r0           @0x8009F630 */
    r5 = mem_read32(c, r5 + 0x178u);                  /* lwz r5, 376(r5)           @0x8009F634 */
    o_atn_Model_updateMatrices(c, r3, r4, r5);        /* bl atn_Model_updateMatrices @0x8009F638 */

    /* ---- step 5: the tail -------------------------------------------------------------------- */
    r3 = mem_read32(c, r30 + 0x04u);                  /* lwz r3, 4(r30)            @0x8009F63C */
    r0 = r3 + 0x10u;                                  /* addi r0, r3, 16           @0x8009F640 */
    if (r31 != r0)                                    /* cmplw r31, r0 ; bc 4,2    @0x8009F644-8 */
        goto l_HUD670;
    r4 = mem_read32(c, r30 + 0x7Cu);                  /* lwz r4, 124(r30)          @0x8009F64C */
    if (r4 == 0u)                                     /* cmpwi r4, 0 ; bc 12,2     @0x8009F650-4 */
        goto l_HUD670;
    r5 = r1 + 0x08u;                                  /* addi r5, r1, 8            @0x8009F658 */
    o_psq_l(c, 1, r30 + 0x74u, 0);                    /* psq_l f1, 116(r30)        @0x8009F65C */
    o_psq_st(c, 1, r5 + 0x00u, 0);                    /* psq_st f1, 0(r5)          @0x8009F660 */
    r3 = r31;                                         /* or  r3, r31, r31          @0x8009F664 */
    o_lfs(c, 1, r30 + 0x70u);                         /* lfs f1, 112(r30)          @0x8009F668 */
    /* the callee takes the alpha as BITS, which is what `lfs` put in f1; the PORT passes the f32
     * VALUE and its own body stores it back as bits - both round-trip the same word. */
    (void)o_atn_Lockon_updateTargetTextures(c, r3, r4, r5, bits_of_f32((f32)c->fpr[1]));
    /*                                          bl atn_Lockon_updateTargetTextures  @0x8009F66C */
l_HUD670:
    /* `addi r11, r1, 192` / `bl _restgpr_27` / `lwz r0, 196(r1)` / `mtlr` / `addi r1` are the ABI and
     * the declared LR slot; nothing reads r0 afterwards.          @0x8009F670-0x8009F684 */
    r0 = mem_read32(c, r1 + 0xC4u);
    (void)r0;
}
/* =============================================================================================
 * 5c.46 AP-GI (BATCH 33): THE GAME'S `main`, AS A SECOND READING.
 *
 * 290 instructions, retail 0x80479A18, one call into cpu.c's models per instruction and one call
 * into the SHARED RECORDERS per `bl` - the same recorders `port/code/main.c` calls, so a missing,
 * extra or reordered call is a differing line and not an invisible control-flow difference.
 *
 * THE FOUR THINGS THIS MODEL DOES NOT SHARE WITH THE PORT, all stated:
 *   - MEMORY GOES THROUGH `mem_read32`/`mem_write8`, so a `stmw` is 18 stores and not a host block
 *     copy. The frame is at the SAME guest address as the port's (`TLS_CASE_MAIN_FRAME`).
 *   - `strlen` IS MODELLED (`o_strlen`), because this program keeps MEM1 in `s_ram` and a host
 *     `strlen` on a guest address would be a wild pointer. The port calls the CRT's - the one
 *     asymmetry between the two programs, and it is stated in `code_probe.c`'s own header.
 *   - `OSGetTime` IS A CASE COUNTER: `s_o_clock += STEP` per read from `TLS_CASE_MAIN_TICK_BASE`,
 *     which is exactly what the platform's virtual clock does when `code_probe.c` pins both.
 *   - `mem_getAllocSize` IS A NO-OP HERE: the only call to it (0x80479E20) is dead by construction
 *     (`r24` is `li r24, 0` and never written again), so the port's real body is never entered
 *     either. Stated rather than silently dropped.
 * ============================================================================================= */
static u32 o_cntlzw(u32 v) {
    u32 n = 0u;
    while (n < 32u && (v & (0x80000000u >> n)) == 0u) ++n;
    return n;
}

static void o_guest_main(CPUState* c) {
    u32 r1 = TLS_CASE_MAIN_FRAME;
    u32 r0, r3, r4, r5, r6, r7, r8, r12;
    u32 r14 = 0u, r15 = 0u, r16 = 0u, r17 = 0u, r18 = 0u;
    u32 r19, r20, r21, r22, r23, r24, r25, r26, r27, r28, r29, r30, r31;
    u32 iter = 0u;
    u32 ca, t0;
    u64 now;

    mem_write32(c, r1, TLS_CASE_MAIN_FRAME + 0xA0u);  /* stwu r1, -160(r1)  @0x80479A18 */
    r0 = 0x800041B4u;                                 /* mflr r0            @0x80479A1C */
    mem_write32(c, r1 + 0xA4u, r0);                   /* stw  r0, 164(r1)   @0x80479A20 */
    mem_write32(c, r1 + 0x58u, r14);                  /* stmw r14, 88(r1)   @0x80479A24 */
    mem_write32(c, r1 + 0x5Cu, r15);
    mem_write32(c, r1 + 0x60u, r16);
    mem_write32(c, r1 + 0x64u, r17);
    mem_write32(c, r1 + 0x68u, r18);
    mem_write32(c, r1 + 0x6Cu, r19);
    mem_write32(c, r1 + 0x70u, r20);
    mem_write32(c, r1 + 0x74u, r21);
    mem_write32(c, r1 + 0x78u, r22);
    mem_write32(c, r1 + 0x7Cu, r23);
    mem_write32(c, r1 + 0x80u, r24);
    mem_write32(c, r1 + 0x84u, r25);
    mem_write32(c, r1 + 0x88u, r26);
    mem_write32(c, r1 + 0x8Cu, r27);
    mem_write32(c, r1 + 0x90u, r28);
    mem_write32(c, r1 + 0x94u, r29);
    mem_write32(c, r1 + 0x98u, r30);
    mem_write32(c, r1 + 0x9Cu, r31);
    taskManager_initSystem();                         /* bl taskManager_initSystem @0x80479A28 */

    r20 = 0x8047A410u;                       /* lis/addi r20 fn_8047A410 @0x80479A2C+68 */
    r21 = 0x8047A424u;                       /* lis/addi r21 fn_8047A424 @0x80479A30+6C */
    r23 = 0x80775B60u;              /* lis/addi r23 lbl_80775B60 @0x80479A34+54 */
    r29 = 0x80775B98u;              /* lis/addi r29 lbl_80775B98 @0x80479A38+5C */
    r30 = 0x80775B30u;              /* lis/addi r30 lbl_80775B30 @0x80479A3C+60 */
    r22 = 0x80479998u;                       /* lis/addi r22 fn_80479998 @0x80479A40+70 */
    r14 = 0x804799CCu;                           /* lis/addi r14 perf_recordElapsedTime @0x80479A44+74 */
    r0 = 0u;                                          /* li   r0, 0         @0x80479A48 */
    mem_write32(c, r1 + 0x4Cu, r0);                   /* stw  r0, 76(r1)    @0x80479A4C */
    r19 = 0x807C8A98u;              /* lis r19, lbl_807C8A98@ha @0x80479A50 */
    r27 = r1 + 0x08u;                                 /* addi r27, r1, 8    @0x80479A58 */
    r17 = r1 + 0x18u;                                 /* addi r17, r1, 24   @0x80479A64 */
    r24 = 0u;                                         /* li   r24, 0        @0x80479A78 */
    r25 = 0x80775BC8u;              /* lis r25, lbl_80775BC8@ha @0x80479A7C */
    r28 = 1u;                                         /* li   r28, 1        @0x80479A80 */

l_MN_A84:
    r0 = (u32)mem_read8(c, 0x8087F538u);   /* lbz r0,-24968(r13) @0x80479A84 */
    mem_write32(c, r1 + 0x38u, r24);                  /* stw  r24, 56(r1)   @0x80479A88 */
    r0 = (u32)(s32)(s8)(u8)r0;                        /* extsb. r0, r0      @0x80479A8C */
    if (r0 != 0u) goto l_MN_AA4;                      /* bc 4,2 (bne)       @0x80479A90 */
    r3 = r19;                                         /* addi r3, r19, -30056 @0x80479A94 */
    mem_write32(c, r19, r21);                         /* stw  r21, -30056(r19) @0x80479A98 */
    mem_write32(c, r3 + 0x04u, r20);                  /* stw  r20, 4(r3)    @0x80479A9C */
    mem_write8(c, 0x8087F538u, (u8)r28);   /* stb r28,-24968(r13) @0x80479AA0 */
l_MN_AA4:
    r12 = mem_read32(c, r19);                         /* lwz  r12,-30056(r19) @0x80479AA4 */
    if (r12 == 0u) goto l_MN_AC4;                     /* cmpwi r12,0 ; bc 12,2 @0x80479AA8-AC */
    r3 = r1 + 0x3Cu;                                  /* addi r3, r1, 60    @0x80479AB0 */
    r5 = 1u;                                          /* li   r5, 1         @0x80479AB4 */
    r4 = r3;                                          /* or   r4, r3, r3    @0x80479AB8 */
    (void)tls_case_guest_stub(r12, r3, r4, r5, 0u, 0u);   /* mtctr r12 ; bctrl @0x80479ABC-AC0 */
l_MN_AC4:
    r0 = 0u;
    if (r22 != 0u) {                                  /* cmpwi r22,0 ; bc 12,2 @0x80479AC4-8 */
        mem_write32(c, r1 + 0x3Cu, r22);              /* stw  r22, 60(r1)   @0x80479ACC */
        r0 = 1u;                                      /* li   r0, 1         @0x80479AD0 */
    }
    if (r0 == 0u) goto l_MN_AF0;                      /* cmpwi r0,0 ; bc 12,2 @0x80479ADC-E0 */
    r3 = r19;                                         /* addi r3, r19, -30056 @0x80479AE4 */
    mem_write32(c, r1 + 0x38u, r3);                   /* stw  r3, 56(r1)    @0x80479AE8 */
    goto l_MN_AF4;                                    /* b 0x80479AF4       @0x80479AEC */
l_MN_AF0:
    mem_write32(c, r1 + 0x38u, r24);                  /* stw  r24, 56(r1)   @0x80479AF0 */
l_MN_AF4:
    r3 = mem_read32(c, 0x8087EFB4u);   /* lwz r3,-26380(r13) @0x80479AF4 */
    r4 = r1 + 0x38u;                                  /* addi r4, r1, 56    @0x80479AF8 */
    r5 = 0u;                                          /* li   r5, 0         @0x80479AFC */
    fn_80479EA0((void*)(uintptr_t)r3, (void*)(uintptr_t)r4, r5);  /* bl fn_80479EA0 @0x80479B00 */
    r0 = r1 + 0x38u;                                  /* addic. r0, r1, 56  @0x80479B04 */
    if (r0 == 0u) goto l_MN_B40;                      /* bc 12,2            @0x80479B08 */
    r3 = mem_read32(c, r1 + 0x38u);                   /* lwz  r3, 56(r1)    @0x80479B0C */
    if (r3 == 0u) goto l_MN_B40;                      /* cmpwi r3,0 ; bc 12,2 @0x80479B10-14 */
    r12 = mem_read32(c, r3);                          /* lwz  r12, 0(r3)    @0x80479B18 */
    if (r12 == 0u) goto l_MN_B3C;                     /* cmpwi r12,0 ; bc 12,2 @0x80479B1C-20 */
    r3 = r0;                                          /* or   r3, r0, r0    @0x80479B24 */
    r5 = 1u;                                          /* li   r5, 1         @0x80479B28 */
    r3 = r3 + 0x04u;                                  /* addi r3, r3, 4     @0x80479B2C */
    r4 = r3;                                          /* or   r4, r3, r3    @0x80479B30 */
    (void)tls_case_guest_stub(r12, r3, r4, r5, 0u, 0u);   /* mtctr r12 ; bctrl @0x80479B34-38 */
l_MN_B3C:
    mem_write32(c, r1 + 0x38u, r24);                  /* stw  r24, 56(r1)   @0x80479B3C */
l_MN_B40:
    r0 = (u32)mem_read8(c, 0x8087F538u);   /* lbz r0,-24968(r13) @0x80479B40 */
    mem_write32(c, r1 + 0x24u, r24);                  /* stw  r24, 36(r1)   @0x80479B44 */
    r0 = (u32)(s32)(s8)(u8)r0;                        /* extsb. r0, r0      @0x80479B48 */
    if (r0 != 0u) goto l_MN_B60;                      /* bc 4,2 (bne)       @0x80479B4C */
    r3 = r19;                                         /* addi r3, r19, -30056 @0x80479B50 */
    mem_write32(c, r19, r21);                         /* stw  r21,-30056(r19) @0x80479B54 */
    mem_write32(c, r3 + 0x04u, r20);                  /* stw  r20, 4(r3)    @0x80479B58 */
    mem_write8(c, 0x8087F538u, (u8)r28);   /* stb r28,-24968(r13) @0x80479B5C */
l_MN_B60:
    r12 = mem_read32(c, r19);                         /* lwz  r12,-30056(r19) @0x80479B60 */
    if (r12 == 0u) goto l_MN_B80;                     /* cmpwi r12,0 ; bc 12,2 @0x80479B64-68 */
    r3 = r1 + 0x28u;                                  /* addi r3, r1, 40    @0x80479B6C */
    r5 = 1u;                                          /* li   r5, 1         @0x80479B70 */
    r4 = r3;                                          /* or   r4, r3, r3    @0x80479B74 */
    (void)tls_case_guest_stub(r12, r3, r4, r5, 0u, 0u);   /* mtctr r12 ; bctrl @0x80479B78-7C */
l_MN_B80:
    r0 = 0u;
    if (r14 != 0u) {                                  /* cmpwi r14,0 ; bc 12,2 @0x80479B80-4 */
        mem_write32(c, r1 + 0x28u, r14);              /* stw  r14, 40(r1)   @0x80479B88 */
        r0 = 1u;                                      /* li   r0, 1         @0x80479B8C */
    }
    if (r0 == 0u) goto l_MN_BAC;                      /* cmpwi r0,0 ; bc 12,2 @0x80479B98-9C */
    r3 = r19;                                         /* addi r3, r19, -30056 @0x80479BA0 */
    mem_write32(c, r1 + 0x24u, r3);                   /* stw  r3, 36(r1)    @0x80479BA4 */
    goto l_MN_BB0;                                    /* b 0x80479BB0       @0x80479BA8 */
l_MN_BAC:
    mem_write32(c, r1 + 0x24u, r24);                  /* stw  r24, 36(r1)   @0x80479BAC */
l_MN_BB0:
    r3 = mem_read32(c, 0x8087EFB4u);   /* lwz r3,-26380(r13) @0x80479BB0 */
    r4 = r1 + 0x24u;                                  /* addi r4, r1, 36    @0x80479BB4 */
    r5 = 0u;                                          /* li   r5, 0         @0x80479BB8 */
    fn_8047A158((void*)(uintptr_t)r3, (void*)(uintptr_t)r4, r5);  /* bl fn_8047A158 @0x80479BBC */
    r0 = r1 + 0x24u;                                  /* addic. r0, r1, 36  @0x80479BC0 */
    if (r0 == 0u) goto l_MN_BFC;                      /* bc 12,2            @0x80479BC4 */
    r3 = mem_read32(c, r1 + 0x24u);                   /* lwz  r3, 36(r1)    @0x80479BC8 */
    if (r3 == 0u) goto l_MN_BFC;                      /* cmpwi r3,0 ; bc 12,2 @0x80479BCC-D0 */
    r12 = mem_read32(c, r3);                          /* lwz  r12, 0(r3)    @0x80479BD4 */
    if (r12 == 0u) goto l_MN_BF8;                     /* cmpwi r12,0 ; bc 12,2 @0x80479BD8-DC */
    r3 = r0;                                          /* or   r3, r0, r0    @0x80479BE0 */
    r5 = 1u;                                          /* li   r5, 1         @0x80479BE4 */
    r3 = r3 + 0x04u;                                  /* addi r3, r3, 4     @0x80479BE8 */
    r4 = r3;                                          /* or   r4, r3, r3    @0x80479BEC */
    (void)tls_case_guest_stub(r12, r3, r4, r5, 0u, 0u);   /* mtctr r12 ; bctrl @0x80479BF0-4 */
l_MN_BF8:
    mem_write32(c, r1 + 0x24u, r24);                  /* stw  r24, 36(r1)   @0x80479BF8 */
l_MN_BFC:
    r3 = mem_read32(c, 0x8087F534u);   /* lwz r3,-24972(r13) @0x80479BFC */
    fn_805A6BD8((void*)(uintptr_t)r3);                /* bl  fn_805A6BD8    @0x80479C00 */
    r15 = mem_read32(c, 0x8087F534u);  /* lwz r15,-24972(r13) @0x80479C04 */
    s_o_clock += (u64)TLS_CASE_MAIN_TICK_STEP;        /* bl  OSGetTime      @0x80479C08 */
    now = s_o_clock;
    r4 = (u32)(now & 0xFFFFFFFFu);
    r3 = (u32)(now >> 32);
    mem_write32(c, r15 + 0x04u, r4);                  /* stw  r4, 4(r15)    @0x80479C0C */
    mem_write32(c, r15, r3);                          /* stw  r3, 0(r15)    @0x80479C10 */
    r0 = mem_read32(c, 0x8087F540u);   /* lwz r0,-24960(r13) @0x80479C14 */
    if (r0 == 0u) goto l_MN_C30;                      /* cmpwi r0,0 ; bc 12,2 @0x80479C18-1C */
    r3 = mem_read32(c, 0x8087F534u);   /* lwz r3,-24972(r13) @0x80479C20 */
    {
        f32 fv = fn_805A6D14();                       /* bl  fn_805A6D14    @0x80479C24 */
        r3 = mem_read32(c, 0x8087F540u);  /* lwz r3,-24960(r13) @0x80479C28 */
        mem_write32(c, r3 + 0x1EB4u, bits_of_f32(fv)); /* stfs f1, 7860(r3) @0x80479C2C */
    }
l_MN_C30:
    r3 = mem_read32(c, 0x8087EF70u);   /* lwz r3,-26448(r13) @0x80479C30 */
    fn_800A5554((void*)(uintptr_t)r3);                /* bl  fn_800A5554    @0x80479C34 */
    r3 = mem_read32(c, 0x8087EFB4u);   /* lwz r3,-26380(r13) @0x80479C38 */
    atn_Model_updateAnimation((void*)(uintptr_t)r3);  /* bl atn_Model_updateAnimation @0x80479C3C */
    r15 = mem_read32(c, 0x8087F534u);  /* lwz r15,-24972(r13) @0x80479C40 */
    s_o_clock += (u64)TLS_CASE_MAIN_TICK_STEP;        /* bl  OSGetTime      @0x80479C44 */
    now = s_o_clock;
    r4 = (u32)(now & 0xFFFFFFFFu);
    r3 = (u32)(now >> 32);
    mem_write32(c, r15 + 0x1Cu, r4);                  /* stw  r4, 28(r15)   @0x80479C48 */
    mem_write32(c, r15 + 0x18u, r3);                  /* stw  r3, 24(r15)   @0x80479C4C */
    r3 = mem_read32(c, 0x8087F4E8u);   /* lwz r3,-25048(r13) @0x80479C50 */
    r0 = mem_read32(c, r3 + 0x84u);                   /* lwz  r0, 132(r3)   @0x80479C54 */
    if (r0 == 1u) goto l_MN_C70;                      /* cmpwi r0,1 ; bc 12,2 @0x80479C58-5C */
    r3 = mem_read32(c, 0x8087F530u);   /* lwz r3,-24976(r13) @0x80479C60 */
    atn_Fog_apply((void*)(uintptr_t)r3);              /* bl  atn_Fog_apply  @0x80479C64 */
    r3 = mem_read32(c, 0x8087EE98u);   /* lwz r3,-26664(r13) @0x80479C68 */
    fn_8004D124((void*)(uintptr_t)r3);                /* bl  fn_8004D124    @0x80479C6C */
l_MN_C70:
    r15 = mem_read32(c, 0x8087F534u);  /* lwz r15,-24972(r13) @0x80479C70 */
    s_o_clock += (u64)TLS_CASE_MAIN_TICK_STEP;        /* bl  OSGetTime      @0x80479C74 */
    now = s_o_clock;
    r4 = (u32)(now & 0xFFFFFFFFu);
    r3 = (u32)(now >> 32);
    mem_write32(c, r15 + 0x24u, r4);                  /* stw  r4, 36(r15)   @0x80479C78 */
    mem_write32(c, r15 + 0x20u, r3);                  /* stw  r3, 32(r15)   @0x80479C7C */
    r0 = mem_read32(c, r15 + 0x1Cu);                  /* lwz  r0, 28(r15)   @0x80479C80 */
    r5 = mem_read32(c, r15 + 0x18u);                  /* lwz  r5, 24(r15)   @0x80479C84 */
    t0 = r0;
    r0 = r4 - t0;                                     /* subfc r0, r0, r4   @0x80479C88 */
    ca = (r4 >= t0) ? 1u : 0u;
    mem_write32(c, r15 + 0x2Cu, r0);                  /* stw  r0, 44(r15)   @0x80479C8C */
    r0 = r3 - r5 - (ca ^ 1u);                         /* subfe r0, r5, r3   @0x80479C90 */
    mem_write32(c, r15 + 0x28u, r0);                  /* stw  r0, 40(r15)   @0x80479C94 */
    r3 = mem_read32(c, 0x8087F530u);   /* lwz r3,-24976(r13) @0x80479C98 */
    fn_800D2D7C((void*)(uintptr_t)r3);                /* bl  fn_800D2D7C    @0x80479C9C */
    r3 = mem_read32(c, 0x8087F530u);   /* lwz r3,-24976(r13) @0x80479CA0 */
    atn_Task_pause((void*)(uintptr_t)r3);             /* bl  atn_Task_pause @0x80479CA4 */
    r3 = mem_read32(c, 0x8087F4E8u);   /* lwz r3,-25048(r13) @0x80479CA8 */
    fn_8044073C((void*)(uintptr_t)r3);                /* bl  fn_8044073C    @0x80479CAC */
    r7 = mem_read32(c, 0x8087F0A8u);   /* lwz r7,-26136(r13) @0x80479CB0 */
    r0 = mem_read32(c, r7 + 0x08u);                   /* lwz  r0, 8(r7)     @0x80479CB4 */
    if (r0 == 0u) goto l_MN_CDC;                      /* cmpwi r0,0 ; bc 12,2 @0x80479CB8-BC */
    r3 = mem_read32(c, 0x8087EE98u);   /* lwz r3,-26664(r13) @0x80479CC0 */
    r4 = 1u;                                          /* li   r4, 1         @0x80479CC4 */
    r6 = mem_read32(c, r7 + 0x10u);                   /* lwz  r6, 16(r7)    @0x80479CC8 */
    r5 = 0u;                                          /* li   r5, 0         @0x80479CCC */
    r8 = mem_read32(c, r7 + 0x14u);                   /* lwz  r8, 20(r7)    @0x80479CD0 */
    r7 = 0xFFFFFFFFu;                                 /* li   r7, -1        @0x80479CD4 */
    fn_8004D258((void*)(uintptr_t)r3, r4, r5, r6, r7, r8);  /* bl fn_8004D258 @0x80479CD8 */
l_MN_CDC:
    r4 = mem_read32(c, 0x8087F0A8u);   /* lwz r4,-26136(r13) @0x80479CDC */
    r3 = mem_read32(c, 0x8087EEB8u);   /* lwz r3,-26632(r13) @0x80479CE0 */
    r4 = mem_read32(c, r4 + 0x4Cu);                   /* lwz  r4, 76(r4)    @0x80479CE4 */
    fn_80069E50((void*)(uintptr_t)r3, r4);            /* bl  fn_80069E50    @0x80479CE8 */
    r3 = mem_read32(c, 0x8087EFB4u);   /* lwz r3,-26380(r13) @0x80479CEC */
    fn_800BFAC4((void*)(uintptr_t)r3);                /* bl  fn_800BFAC4    @0x80479CF0 */
    r15 = mem_read32(c, 0x8087F534u);  /* lwz r15,-24972(r13) @0x80479CF4 */
    s_o_clock += (u64)TLS_CASE_MAIN_TICK_STEP;        /* bl  OSGetTime      @0x80479CF8 */
    now = s_o_clock;
    r4 = (u32)(now & 0xFFFFFFFFu);
    r3 = (u32)(now >> 32);
    mem_write32(c, r15 + 0x4Cu, r4);                  /* stw  r4, 76(r15)   @0x80479CFC */
    mem_write32(c, r15 + 0x48u, r3);                  /* stw  r3, 72(r15)   @0x80479D00 */
    r3 = mem_read32(c, 0x8087EE90u);   /* lwz r3,-26672(r13) @0x80479D04 */
    fn_80047DCC((void*)(uintptr_t)r3);                /* bl  fn_80047DCC    @0x80479D08 */
    r3 = mem_read32(c, 0x8087EFE8u);   /* lwz r3,-26328(r13) @0x80479D0C */
    fn_800CE6E0((void*)(uintptr_t)r3);                /* bl  fn_800CE6E0    @0x80479D10 */
    r3 = mem_read32(c, 0x8087EFE8u);   /* lwz r3,-26328(r13) @0x80479D14 */
    fn_800CECF0((void*)(uintptr_t)r3);                /* bl  fn_800CECF0    @0x80479D18 */
    r15 = mem_read32(c, 0x8087F534u);  /* lwz r15,-24972(r13) @0x80479D1C */
    s_o_clock += (u64)TLS_CASE_MAIN_TICK_STEP;        /* bl  OSGetTime      @0x80479D20 */
    now = s_o_clock;
    r4 = (u32)(now & 0xFFFFFFFFu);
    r3 = (u32)(now >> 32);
    mem_write32(c, r15 + 0x54u, r4);                  /* stw  r4, 84(r15)   @0x80479D24 */
    mem_write32(c, r15 + 0x50u, r3);                  /* stw  r3, 80(r15)   @0x80479D28 */
    t0 = mem_read32(c, r15 + 0x4Cu);                  /* lwz  r0, 76(r15)   @0x80479D2C */
    r5 = mem_read32(c, r15 + 0x48u);                  /* lwz  r5, 72(r15)   @0x80479D30 */
    r0 = r4 - t0;                                     /* subfc r0, r0, r4   @0x80479D34 */
    ca = (r4 >= t0) ? 1u : 0u;
    mem_write32(c, r15 + 0x5Cu, r0);                  /* stw  r0, 92(r15)   @0x80479D38 */
    r0 = r3 - r5 - (ca ^ 1u);                         /* subfe r0, r5, r3   @0x80479D3C */
    mem_write32(c, r15 + 0x58u, r0);                  /* stw  r0, 88(r15)   @0x80479D40 */
    r15 = mem_read32(c, 0x8087F534u);  /* lwz r15,-24972(r13) @0x80479D44 */
    s_o_clock += (u64)TLS_CASE_MAIN_TICK_STEP;        /* bl  OSGetTime      @0x80479D48 */
    now = s_o_clock;
    r4 = (u32)(now & 0xFFFFFFFFu);
    r3 = (u32)(now >> 32);
    mem_write32(c, r15 + 0x0Cu, r4);                  /* stw  r4, 12(r15)   @0x80479D4C */
    mem_write32(c, r15 + 0x08u, r3);                  /* stw  r3, 8(r15)    @0x80479D50 */
    t0 = mem_read32(c, r15 + 0x04u);                  /* lwz  r0, 4(r15)    @0x80479D54 */
    r5 = mem_read32(c, r15);                          /* lwz  r5, 0(r15)    @0x80479D58 */
    r0 = r4 - t0;                                     /* subfc r0, r0, r4   @0x80479D5C */
    ca = (r4 >= t0) ? 1u : 0u;
    mem_write32(c, r15 + 0x14u, r0);                  /* stw  r0, 20(r15)   @0x80479D60 */
    r0 = r3 - r5 - (ca ^ 1u);                         /* subfe r0, r5, r3   @0x80479D64 */
    mem_write32(c, r15 + 0x10u, r0);                  /* stw  r0, 16(r15)   @0x80479D68 */
    r3 = mem_read32(c, 0x8087F534u);   /* lwz r3,-24972(r13) @0x80479D6C */
    archive_mountCheckStatus((void*)(uintptr_t)r3);   /* bl archive_mountCheckStatus @0x80479D70 */
    r4 = mem_read32(c, 0x8087F0A8u);   /* lwz r4,-26136(r13) @0x80479D74 */
    r3 = mem_read32(c, 0x8087EEE0u);   /* lwz r3,-26592(r13) @0x80479D78 */
    r4 = mem_read32(c, r4 + 0x30u);                   /* lwz  r4, 48(r4)    @0x80479D7C */
    r0 = r4 - 30u;                                    /* addi r0, r4, -30   @0x80479D80 */
    r0 = o_cntlzw(r0);                                /* cntlzw r0, r0      @0x80479D84 */
    r4 = r0 >> 5;                                     /* rlwinm r4,r0,27,5,31 @0x80479D88 */
    fn_80071D60((void*)(uintptr_t)r3, r4);            /* bl  fn_80071D60    @0x80479D8C */
    r3 = mem_read32(c, 0x8087F9A0u);   /* lwz r3,-23840(r13) @0x80479D90 */
    homeMenu_returnToWiiMenu((void*)(uintptr_t)r3);   /* bl homeMenu_returnToWiiMenu @0x80479D94 */

    r18 = mem_read32(c, 0x8087EE94u);  /* lwz r18,-26668(r13) @0x80479D98 */
    r16 = 0u;                                         /* li   r16, 0        @0x80479D9C */
    r31 = 0u;                                         /* li   r31, 0        @0x80479DA0 */
    goto l_MN_E7C;                                    /* b    0x80479E7C    @0x80479DA4 */
l_MN_DA8:
    r0 = mem_read32(c, r18 + 0x08u);                  /* lwz  r0, 8(r18)    @0x80479DA8 */
    r15 = r0 + r31;                                   /* add  r15, r0, r31  @0x80479DAC */
    r0 = mem_read32(c, r31 + r0);                     /* lwzx r0, r31, r0   @0x80479DB0 */
    if (r0 != 0u) goto l_MN_E60;                      /* cmpwi r0,0 ; bc 4,2 @0x80479DB4-B8 */
    /* THE BLOCK THAT IS NOT DRIVEN (see port/code/main.c's header): reproduced so a case that ever
     * reached it would agree until the wild read at 0x80479E60, which is where the two models part
     * company. No case reaches it. */
    mem_write32(c, r1 + 0x18u, r23);                  /* stw  r23, 24(r1)   @0x80479DBC */
    r3 = r25;                                         /* addi r3, r25, 23496 @0x80479DC0 */
    mem_write8(c, r1 + 0x08u, (u8)r24);               /* stb  r24, 8(r1)    @0x80479DC4 */
    r3 = o_strlen(c, r3);                             /* bl   strlen        @0x80479DC8 */
    r3 = r3 + 1u;                                     /* addi r3, r3, 1     @0x80479DCC */
    r0 = r3 << 1;                                     /* rlwinm r0,r3,1,0,30 @0x80479DD0 */
    r3 = r0 - r3;                                     /* subf r3, r3, r0    @0x80479DD4 */
    r3 = o_field_initGridPoints(c, r3);               /* bl field_initGridPoints @0x80479DD8 */
    mem_write32(c, r1 + 0x1Cu, r3);                   /* stw  r3, 28(r1)    @0x80479DDC */
    r26 = r3;                                         /* or   r26, r3, r3   @0x80479DE0 */
    mem_write32(c, r1 + 0x10u, r3);                   /* stw  r3, 16(r1)    @0x80479DE4 */
    r3 = 16u;                                         /* li   r3, 16        @0x80479DE8 */
    mem_write32(c, r1 + 0x14u, r27);                  /* stw  r27, 20(r1)   @0x80479DEC */
    r3 = o_mem_free(c, r3);                           /* bl   mem_free      @0x80479DF0 */
    if (r3 == 0u) goto l_MN_E0C;                      /* cmpwi r3,0 ; bc 12,2 @0x80479DF4-8 */
    mem_write32(c, r3 + 0x04u, r28);                  /* stw  r28, 4(r3)    @0x80479DFC */
    mem_write32(c, r3 + 0x08u, r28);                  /* stw  r28, 8(r3)    @0x80479E00 */
    mem_write32(c, r3, r29);                          /* stw  r29, 0(r3)    @0x80479E04 */
    mem_write32(c, r3 + 0x0Cu, r26);                  /* stw  r26, 12(r3)   @0x80479E08 */
l_MN_E0C:
    mem_write32(c, r1 + 0x20u, r3);                   /* stw  r3, 32(r1)    @0x80479E10 */
    mem_write32(c, r1 + 0x10u, r24);                  /* stw  r24, 16(r1)   @0x80479E14 */
    if (r24 == 0u) goto l_MN_E24;                     /* cmpwi r24,0 ; bc 12,2 @0x80479E0C-18 */
    r3 = 0u;                                          /* li   r3, 0         @0x80479E1C */
    o_mem_getAllocSize(c, r3);                        /* bl   mem_getAllocSize @0x80479E20 */
l_MN_E24:
    r3 = mem_read32(c, r1 + 0x1Cu);                   /* lwz  r3, 28(r1)    @0x80479E24 */
    r4 = r25;                                         /* addi r4, r25, 23496 @0x80479E28 */
    {   /* `strcpy` MODELLED byte by byte: the port calls the CRT's on mapped MEM1, this program has
         * no host pointer to the guest address, and the two are the same loop. */
        u32 d = r3, s = r4;
        u32 b;
        do { b = mem_read8(c, s); mem_write8(c, d, (u8)b); ++d; ++s; } while (b != 0u);
    }                                                 /* bl   strcpy        @0x80479E2C */
    mem_write32(c, r1 + 0x18u, r30);                  /* stw  r30, 24(r1)   @0x80479E30 */
    r3 = r1 + 0x18u;                                  /* addi r3, r1, 24    @0x80479E34 */
    sky_renderStub((void*)(uintptr_t)r3);             /* bl   sky_renderStub @0x80479E38 */
    if (r17 == 0u) goto l_MN_E60;                     /* cmpwi r17,0 ; bc 12,2 @0x80479E3C-40 */
    r3 = r17 + 0x04u;                                 /* addic. r3, r17, 4  @0x80479E44 */
    if (r3 == 0u) goto l_MN_E60;                      /* bc 12,2            @0x80479E48 */
    if (r3 == 0u) goto l_MN_E60;                      /* bc 12,2 (same CR0) @0x80479E4C */
    r3 = mem_read32(c, r3 + 0x04u);                   /* lwz  r3, 4(r3)     @0x80479E50 */
    if (r3 == 0u) goto l_MN_E60;                      /* cmpwi r3,0 ; bc 12,2 @0x80479E54-58 */
    o_msl_releaseRefCount(c, r3);                     /* bl msl_releaseRefCount @0x80479E5C */
l_MN_E60:
    r4 = mem_read32(c, r15);                          /* lwz  r4, 0(r15)    @0x80479E60 */
    r3 = r15 + 0x04u;                                 /* addi r3, r15, 4    @0x80479E64 */
    r12 = mem_read32(c, r4 + 0x04u);                  /* lwz  r12, 4(r4)    @0x80479E68 */
    (void)tls_case_guest_stub(r12, r3, r4, r5, 0u, 0u);   /* mtctr r12 ; bctrl @0x80479E6C-70 */
    r16 = r16 + 1u;                                   /* addi r16, r16, 1   @0x80479E74 */
    r31 = r31 + 20u;                                  /* addi r31, r31, 20  @0x80479E78 */
l_MN_E7C:
    r0 = mem_read32(c, r18);                          /* lwz  r0, 0(r18)    @0x80479E7C */
    if (r16 < r0) goto l_MN_DA8;                      /* cmplw r16,r0 ; bc 12,0 @0x80479E80-84 */
    r0 = mem_read32(c, r1 + 0x4Cu);                   /* lwz  r0, 76(r1)    @0x80479E88 */
    if (r0 == 2u) {                                   /* cmpwi r0,2 ; bc 4,2 @0x80479E8C-90 */
        r0 = 0u;                                      /* li   r0, 0         @0x80479E94 */
        mem_write32(c, r1 + 0x4Cu, r0);               /* stw  r0, 76(r1)    @0x80479E98 */
    }
    /* THE HARNESS'S BOUND, at the back-edge 0x80479E9C - the same two iterations the port runs. */
    if (++iter >= 2u) return;
    goto l_MN_A84;
}
