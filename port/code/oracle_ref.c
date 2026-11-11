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
    (void)tls_case_guest_stub(0x805F3130u, g[30], g[4]);

    /* ---- region 0x38 : 0x80083B28 -> 0x80083B68, next 0x80083B8C ---- */
lbl_87C:
    g[12] = mem_read32(c, g[28] + 0x38u);           /* lwz  r12, 56(r28)  @0x80083B28 */
    g[3] = g[28] + 0x38u;                           /* addi r3, r28, 56   @0x80083B2C */
    g[31] = 0u;                                     /* li   r31, 0x0      @0x80083B30 */
    g[12] = mem_read32(c, g[12] + 0x18u);           /* lwz  r12, 24(r12)  @0x80083B34 */
    g[3] = tls_case_guest_stub(g[12], g[3], g[4]);  /* mtctr ; bctrl      @0x80083B38 */
    if (g[29] < g[3]) goto lbl_B68;                 /* cmplw ; blt        @0x80083B40 */
    g[12] = mem_read32(c, g[28] + 0x38u);           /* lwz  r12, 56(r28)  @0x80083B48 */
    g[3] = g[28] + 0x38u;                           /* addi r3, r28, 56   @0x80083B4C */
    g[12] = mem_read32(c, g[12] + 0x14u);           /* lwz  r12, 20(r12)  @0x80083B50 */
    g[3] = tls_case_guest_stub(g[12], g[3], g[4]);  /* mtctr ; bctrl      @0x80083B54 */
    if (g[29] > g[3]) goto lbl_B68;                 /* cmplw ; bgt        @0x80083B5C */
    g[31] = 1u;                                     /* li   r31, 0x1      @0x80083B64 */
lbl_B68:
    if (g[31] == 0u) goto lbl_B8C;                  /* cmpwi ; beq        @0x80083B68 */
    g[12] = mem_read32(c, g[28] + 0x38u);           /* lwz  r12, 56(r28)  @0x80083B70 */
    g[3] = g[28] + 0x38u;                           /* addi r3, r28, 56   @0x80083B74 */
    g[4] = g[29];                                   /* or   r4, r29, r29  @0x80083B78 */
    g[12] = mem_read32(c, g[12] + 0x10u);           /* lwz  r12, 16(r12)  @0x80083B7C */
    g[3] = tls_case_guest_stub(g[12], g[3], g[4]);  /* mtctr ; bctrl      @0x80083B80 */
    goto lbl_DE0;                                   /* b 0x80083DE0       @0x80083B88 */

    /* ---- region 0xc8 : 0x80083B8C -> 0x80083BCC, next 0x80083BF0 ---- */
lbl_B8C:
    g[12] = mem_read32(c, g[28] + 0xc8u);           /* lwz  r12, 200(r28) @0x80083B8C */
    g[3] = g[28] + 0xc8u;
    g[31] = 0u;
    g[12] = mem_read32(c, g[12] + 0x18u);
    g[3] = tls_case_guest_stub(g[12], g[3], g[4]);
    if (g[29] < g[3]) goto lbl_BCC;
    g[12] = mem_read32(c, g[28] + 0xc8u);
    g[3] = g[28] + 0xc8u;
    g[12] = mem_read32(c, g[12] + 0x14u);
    g[3] = tls_case_guest_stub(g[12], g[3], g[4]);
    if (g[29] > g[3]) goto lbl_BCC;
    g[31] = 1u;
lbl_BCC:
    if (g[31] == 0u) goto lbl_BF0;
    g[12] = mem_read32(c, g[28] + 0xc8u);
    g[3] = g[28] + 0xc8u;
    g[4] = g[29];
    g[12] = mem_read32(c, g[12] + 0x10u);
    g[3] = tls_case_guest_stub(g[12], g[3], g[4]);
    goto lbl_DE0;

    /* ---- region 0x138 : 0x80083BF0 -> 0x80083C30, next 0x80083C54 ---- */
lbl_BF0:
    g[12] = mem_read32(c, g[28] + 0x138u);          /* lwz  r12, 312(r28) @0x80083BF0 */
    g[3] = g[28] + 0x138u;
    g[31] = 0u;
    g[12] = mem_read32(c, g[12] + 0x18u);
    g[3] = tls_case_guest_stub(g[12], g[3], g[4]);
    if (g[29] < g[3]) goto lbl_C30;
    g[12] = mem_read32(c, g[28] + 0x138u);
    g[3] = g[28] + 0x138u;
    g[12] = mem_read32(c, g[12] + 0x14u);
    g[3] = tls_case_guest_stub(g[12], g[3], g[4]);
    if (g[29] > g[3]) goto lbl_C30;
    g[31] = 1u;
lbl_C30:
    if (g[31] == 0u) goto lbl_C54;
    g[12] = mem_read32(c, g[28] + 0x138u);
    g[3] = g[28] + 0x138u;
    g[4] = g[29];
    g[12] = mem_read32(c, g[12] + 0x10u);
    g[3] = tls_case_guest_stub(g[12], g[3], g[4]);
    goto lbl_DE0;

    /* ---- region 0x198 : 0x80083C54 -> 0x80083C94, next 0x80083CB8 ---- */
lbl_C54:
    g[12] = mem_read32(c, g[28] + 0x198u);          /* lwz  r12, 408(r28) @0x80083C54 */
    g[3] = g[28] + 0x198u;
    g[31] = 0u;
    g[12] = mem_read32(c, g[12] + 0x18u);
    g[3] = tls_case_guest_stub(g[12], g[3], g[4]);
    if (g[29] < g[3]) goto lbl_C94;
    g[12] = mem_read32(c, g[28] + 0x198u);
    g[3] = g[28] + 0x198u;
    g[12] = mem_read32(c, g[12] + 0x14u);
    g[3] = tls_case_guest_stub(g[12], g[3], g[4]);
    if (g[29] > g[3]) goto lbl_C94;
    g[31] = 1u;
lbl_C94:
    if (g[31] == 0u) goto lbl_CB8;
    g[12] = mem_read32(c, g[28] + 0x198u);
    g[3] = g[28] + 0x198u;
    g[4] = g[29];
    g[12] = mem_read32(c, g[12] + 0x10u);
    g[3] = tls_case_guest_stub(g[12], g[3], g[4]);
    goto lbl_DE0;

    /* ---- region 0x150 : 0x80083CB8 -> 0x80083CF8, next 0x80083D1C ---- */
lbl_CB8:
    g[12] = mem_read32(c, g[28] + 0x150u);          /* lwz  r12, 336(r28) @0x80083CB8 */
    g[3] = g[28] + 0x150u;
    g[31] = 0u;
    g[12] = mem_read32(c, g[12] + 0x18u);
    g[3] = tls_case_guest_stub(g[12], g[3], g[4]);
    if (g[29] < g[3]) goto lbl_CF8;
    g[12] = mem_read32(c, g[28] + 0x150u);
    g[3] = g[28] + 0x150u;
    g[12] = mem_read32(c, g[12] + 0x14u);
    g[3] = tls_case_guest_stub(g[12], g[3], g[4]);
    if (g[29] > g[3]) goto lbl_CF8;
    g[31] = 1u;
lbl_CF8:
    if (g[31] == 0u) goto lbl_D1C;
    g[12] = mem_read32(c, g[28] + 0x150u);
    g[3] = g[28] + 0x150u;
    g[4] = g[29];
    g[12] = mem_read32(c, g[12] + 0x10u);
    g[3] = tls_case_guest_stub(g[12], g[3], g[4]);
    goto lbl_DE0;

    /* ---- region 0x168 : 0x80083D1C -> 0x80083D5C, next 0x80083D80 ---- */
lbl_D1C:
    g[12] = mem_read32(c, g[28] + 0x168u);          /* lwz  r12, 360(r28) @0x80083D1C */
    g[3] = g[28] + 0x168u;
    g[31] = 0u;
    g[12] = mem_read32(c, g[12] + 0x18u);
    g[3] = tls_case_guest_stub(g[12], g[3], g[4]);
    if (g[29] < g[3]) goto lbl_D5C;
    g[12] = mem_read32(c, g[28] + 0x168u);
    g[3] = g[28] + 0x168u;
    g[12] = mem_read32(c, g[12] + 0x14u);
    g[3] = tls_case_guest_stub(g[12], g[3], g[4]);
    if (g[29] > g[3]) goto lbl_D5C;
    g[31] = 1u;
lbl_D5C:
    if (g[31] == 0u) goto lbl_D80;
    g[12] = mem_read32(c, g[28] + 0x168u);
    g[3] = g[28] + 0x168u;
    g[4] = g[29];
    g[12] = mem_read32(c, g[12] + 0x10u);
    g[3] = tls_case_guest_stub(g[12], g[3], g[4]);
    goto lbl_DE0;

    /* ---- region 0x180 : 0x80083D80 -> 0x80083DC0, FALLS THROUGH ---- */
lbl_D80:
    g[12] = mem_read32(c, g[28] + 0x180u);          /* lwz  r12, 384(r28) @0x80083D80 */
    g[3] = g[28] + 0x180u;
    g[31] = 0u;
    g[12] = mem_read32(c, g[12] + 0x18u);
    g[3] = tls_case_guest_stub(g[12], g[3], g[4]);
    if (g[29] < g[3]) goto lbl_DC0;
    g[12] = mem_read32(c, g[28] + 0x180u);
    g[3] = g[28] + 0x180u;
    g[12] = mem_read32(c, g[12] + 0x14u);
    g[3] = tls_case_guest_stub(g[12], g[3], g[4]);
    if (g[29] > g[3]) goto lbl_DC0;
    g[31] = 1u;
lbl_DC0:
    if (g[31] == 0u) goto lbl_DE0;
    g[12] = mem_read32(c, g[28] + 0x180u);
    g[3] = g[28] + 0x180u;
    g[4] = g[29];
    g[12] = mem_read32(c, g[12] + 0x10u);
    g[3] = tls_case_guest_stub(g[12], g[3], g[4]);  /* falls through      @0x80083DDC */
lbl_DE0:
    if (g[30] == 0u) goto lbl_DF0;                  /* cmpwi r30, 0x0     @0x80083DE0 */
    (void)tls_case_guest_stub(0x805F3210u, g[30], g[4]);  /* bl OSUnlockMutex */
lbl_DF0:
    return;
}

int main(void) {
    unsigned int index;
    cpu_setup();
    /* the .sdata2 / .sdata constants at their retail addresses (the port reads them from the image) */
    mem_write32(&s_cpu, 0x80888550u, 0x3F800000u);   /* 1.0 */
    mem_write32(&s_cpu, 0x80888578u, 0x3F000000u);   /* 0.5 */
    mem_write32(&s_cpu, 0x8088857Cu, 0x40400000u);   /* 3.0 */
    mem_write32(&s_cpu, 0x80880C98u, 0x00000000u);   /* 0.0 - fn_800A08E0's f1 */
    mem_write32(&s_cpu, 0x80880C9Cu, 0x3F800000u);   /* 1.0 - fn_800A08E0's f0 */
    mem_write32(&s_cpu, 0x808883DCu, 0x00000000u);   /* 0.0 - fn_805B6934's fallback */

    for (index = 0; index < 2048u; ++index) {
        unsigned int ret = 0u;
        int fn = tls_case_function(index);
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
        } else {
            s_cpu.gpr[3] = TLS_CASE_A;
            s_cpu.gpr[4] = TLS_CASE_B;
            if (fn == TLS_CASE_DOT)
                ret = bits_of_f32(o_PSVECDotProduct(&s_cpu));
            else if (fn == TLS_CASE_SQUAREMAG)
                ret = bits_of_f32(o_PSVECSquareMag(&s_cpu));
            else
                ret = bits_of_f32(o_PSVECMag(&s_cpu));
        }
        tls_case_report(index, load_word, ret);
    }
    return 0;
}

