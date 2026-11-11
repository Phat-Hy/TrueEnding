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

#include "cpu.h"
#include "code_cases.h"

/* ---- the harness's stand-ins -----------------------------------------------------------------
 * cpu.c already defines its own store/read-watch hooks and the slow memory paths (it is the
 * standalone CPU core), so the only global this program has to supply is the one the RUNNER owns:
 * `g_runner_current_frame`, referenced from a cpu.c function that --gc-sections then drops. */
unsigned int g_runner_current_frame = 0u;

static CPUState s_cpu;
static u8 s_ram[64u * 1024u * 1024u];

static void clear_fprs(CPUState* c) { int i; for (i = 0; i < 32; ++i) { c->fpr[i] = 0.0; c->ps1[i] = 0.0; } }

static void cpu_setup(void) {
    s_cpu.ram = s_ram;
    s_cpu.ram_size = sizeof(s_ram);
    s_cpu.hid2 = PPC_HID2_PSE | PPC_HID2_LSQE;
    s_cpu.fpscr = 0u;
    s_cpu.msr = 0x00002000u;    /* MSR[FP]: the guest has the FPU on by the time these run */
}

/* `lfs`: both halves, extended from the f32 bit pattern (the chunk's own rendering). */
static void o_lfs(CPUState* c, int d, u32 ea) {
    f32 value;
    u32 bits = mem_read32(c, ea);
    __builtin_memcpy(&value, &bits, 4);
    c->fpr[d] = (f64)value;
    c->ps1[d] = (f64)value;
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

/* ---- the driver ------------------------------------------------------------------------------ */
static void store_word(u32 addr, u32 bits) { mem_write32(&s_cpu, addr, bits); }
static u32 load_word(u32 addr) { return mem_read32(&s_cpu, addr); }

static u32 bits_of_f32(float v) {
    u32 bits;
    __builtin_memcpy(&bits, &v, 4);
    return bits;
}

int main(void) {
    unsigned int index;
    cpu_setup();
    /* the three .sdata2 constants at their retail addresses (the port reads them from the image) */
    mem_write32(&s_cpu, 0x80888550u, 0x3F800000u);   /* 1.0 */
    mem_write32(&s_cpu, 0x80888578u, 0x3F000000u);   /* 0.5 */
    mem_write32(&s_cpu, 0x8088857Cu, 0x40400000u);   /* 3.0 */

    for (index = 0; index < 2048u; ++index) {
        float result = 0.0f;
        int fn = tls_case_function(index);
        clear_fprs(&s_cpu);
        tls_case_write(index, store_word);
        if (fn == TLS_CASE_MTXQUAT) {
            o_PSMTXQuat(&s_cpu, TLS_CASE_MTX, TLS_CASE_Q);
        } else if (fn == TLS_CASE_MTXMULTVEC) {
            o_PSMTXMultVec(&s_cpu, TLS_CASE_M, TLS_CASE_SRC, TLS_CASE_DST);
        } else {
            s_cpu.gpr[3] = TLS_CASE_A;
            s_cpu.gpr[4] = TLS_CASE_B;
            if (fn == TLS_CASE_DOT)
                result = o_PSVECDotProduct(&s_cpu);
            else if (fn == TLS_CASE_SQUAREMAG)
                result = o_PSVECSquareMag(&s_cpu);
            else
                result = o_PSVECMag(&s_cpu);
        }
        tls_case_report(index, load_word, bits_of_f32, result);
    }
    return 0;
}

