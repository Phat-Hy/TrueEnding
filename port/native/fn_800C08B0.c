/* Port of fn_800C08B0 (0x800C08B0, 80 B, game_motion.c) - THE ENTRY PIECE of the first `bl` CALLER
 * split into a continuation. The function is two guest pcs, not one:
 *
 *   PIECE 0  0x800C08B0 (this file)  the guarded path that calls 0x80617A10
 *   PIECE 1  0x800C08F0              the epilogue: restore lr, drop the frame, return
 *
 * and the chassis dispatches each of them, exactly as the original chunk did (`ctx->lr = 0x800C08F0;
 * ctx->pc = 0x80617A10; return;` at the `bl`). The split rule and the manifest's 6th column are in
 * port/native/manifest.tsv; the piece table comes from tools/port_split_bl.py, which reads it off the
 * generated chunk so it cannot disagree with the recompiler.
 *
 * WHAT IT DOES, read off the assembly (src/game_motion.c:1827):
 *
 *     stwu r1, -0x10(r1)                 ; frame, and the CALLER's linkage area at entry_sp+4
 *     mflr r0 / stw r0, 0x14(r1)         ; save lr for the epilogue in PIECE 1
 *     lwz r0, 0x890(r3) / cmpwi r0, 0
 *     beq 0x800C08F0                     ; not pending -> the epilogue, INSIDE THIS SAME BLOCK
 *     stw r0(=0), 0x890(r3)              ; clear the pending flag
 *     lfs f1, lbl_80881088               ; a .sdata2 constant (r2 = 0x808885A0, so -0x7518)
 *     addi r4, r1, 0x8 / stw r0, 0x8(r1) ; an out-parameter: the frame's second word, zeroed
 *     fmr f2, f1 / lfs f4, 0x1D0(r3) / lfs f3, 0x1CC(r3)
 *     li r3, 0                           ; the first parameter
 *     bl 0x80617A10                      ; PIECE 1 continues at 0x800C08F0
 *
 * SO THE PIECE HAS TWO EXITS AND BOTH ARE CHECKED: it either hands the chassis the callee
 * (0x80617A10, with lr = 0x800C08F0) or returns to its own caller (the `beq` path, where the
 * original's epilogue ran inside this block, not as a dispatch). `tls_native_verify_piece` compares
 * BOTH against the pc the original's block actually ended at, so a wrong branch here is a
 * MISMATCH-PC naming this row, not a silent picture change.
 *
 * THE FRAME IS GUEST MEMORY AND IS REPRODUCED LITERALLY, unlike a whole-function body: the callee
 * runs between the two pieces, so r1 must be the original's r1 when it is dispatched (it builds its
 * own frame from it), and the lr PIECE 1 restores has to be in the frame where PIECE 1 looks for it.
 * All three stores land in dead memory (below entry_sp, and in the caller's 8-byte linkage area at
 * entry_sp+4) - the probe excludes that window and still rolls the stores back, so nothing here is
 * compared, but the callee and the continuation read it, which is what makes the split faithful.
 *
 * CHARGING. This piece charges NOTHING and that is the point: it replaces a dispatch 1:1 (the block
 * the original chunk ran from 0x800C08B0), its loop-free body consumes exactly the cycles the
 * original block did (6 at the entry label, 10 more at 0x800C08C8 - the oracle measures them and
 * they are charged back), and the callee's own dispatches stay the chassis's. Measured on the gate:
 * [NativeCharge] unchanged after adding this row.
 *
 * NOT MODELLED: the FP-availability check the chunk emits before each `lfs`
 * (ppc_fp_available_inline) - FP is always available in this runner - and the NaN payload of an
 * `lfs` of a NaN (the f32 -> f64 widen here is the compiler's cvtss2sd, exact for every finite
 * value; a NaN there would have to be in the game's own constant or object field).
 */
// PORT-ROW: 0x800C08B0  tls_native_fn_800C08B0  pc  u32  0x80617A10  0x800C08F0
#include "cpu/cpu.h"
#include <string.h>

static f64 tls_fn800C08B0_f32_of(u32 bits) {
    f32 v;
    memcpy(&v, &bits, sizeof(v));
    return (f64)v;
}

/* 5c.46 AP-DT: THE CR0 OF `cmpwi r0,0`. The register comparison reported this row 255 501 times with
 * `first=cr`: the body folded the compare into `== 0u` and never wrote the architected CR0, which is a
 * guest register like any other (a later block can branch on it). Reproduced the way the chunk inlines
 * every compare - `emitter.c emit_compare_s32`: LT/GT/EQ bits plus SO from XER bit 0. This block has
 * exactly one compare and both of its exits keep that value, so one write is the whole story. */
static u32 tls_cmp_bits_s32(s32 a, s32 b) {
    u32 bits = 0u;
    if (a < b) bits |= 0x8u;
    if (a > b) bits |= 0x4u;
    if (a == b) bits |= 0x2u;
    return bits;
}
static void tls_cr0_set(CPUState* cpu, u32 bits) {
    cpu->cr = (cpu->cr & ~0xF0000000u) | ((bits | (((u32)cpu->xer >> 31) & 1u)) << 28);
}

u32 tls_native_fn_800C08B0(CPUState* cpu, u32 self) {
    /* stwu r1, -0x10(r1): the store writes the OLD r1, then r1 moves. */
    const u32 caller_sp = cpu->gpr[1];
    const u32 frame = caller_sp - 16u;
    mem_write32(cpu, frame, caller_sp);
    cpu->gpr[1] = frame;

    /* mflr r0; stw r0, 0x14(r1)  ->  entry_sp + 4, the linkage area PIECE 1 restores lr from. */
    mem_write32(cpu, frame + 20u, cpu->lr);

    /* lwz r0, 0x890(r3); cmpwi r0, 0; beq 0x800C08F0. The take-branch path runs the epilogue inside
     * this same block, so the piece RETURNS the caller's lr rather than dispatching anything. */
    const u32 flag = mem_read32(cpu, self + 2192u);     /* lwz r0,0x890(r3) */
    tls_cr0_set(cpu, tls_cmp_bits_s32((s32)flag, 0));   /* cmpwi r0,0 (AP-DT) */
    if (flag == 0u) {
        cpu->gpr[1] = frame + 16u;          /* addi r1, r1, 0x10 */
        return cpu->lr;                     /* blr */
    }

    /* stw r0(=0), 0x890(r3): the pending flag is cleared before the call. */
    mem_write32(cpu, self + 2192u, 0u);

    /* lfs f1, lbl_80881088 - read through r2 exactly as the chunk does (r2 = 0x808885A0 in the
     * guest, so the address is 0x80881088), and mirrored into ps1 like every generated `lfs`. */
    ppc_fp_available_inline(cpu, 0x800C08D0);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    const f64 c = tls_fn800C08B0_f32_of(mem_read32(cpu, cpu->gpr[2] - 29976u));
    cpu->fpr[1] = c;
    cpu->ps1[1] = c;

    /* addi r4, r1, 0x8; stw r0, 0x8(r1): the out-parameter points at the frame's second word. */
    cpu->gpr[4] = frame + 8u;
    mem_write32(cpu, frame + 8u, 0u);

    /* fmr f2, f1 - the generated `fmr` copies fpr only (no ps1), and that is what the callee sees. */
    ppc_fp_available_inline(cpu, 0x800C08DC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[2] = cpu->fpr[1];

    ppc_fp_available_inline(cpu, 0x800C08E0);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    const f64 f4 = tls_fn800C08B0_f32_of(mem_read32(cpu, self + 464u));
    cpu->fpr[4] = f4;
    cpu->ps1[4] = f4;

    ppc_fp_available_inline(cpu, 0x800C08E4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    const f64 f3 = tls_fn800C08B0_f32_of(mem_read32(cpu, self + 460u));
    cpu->fpr[3] = f3;
    cpu->ps1[3] = f3;

    /* li r3, 0; bl 0x80617A10 - lr is the continuation, and the callee returns through it. */
    cpu->gpr[3] = 0u;
    cpu->lr = 0x800C08F0u;
    return 0x80617A10u;
}
