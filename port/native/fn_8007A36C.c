/* Port of fn_8007A36C (0x8007A36C, 176 B, game_scenario.c) - A `bl` CALLER THAT DOES BOTH THINGS AT
 * ONCE: two CROSS-CHUNK calls (the continuation split) and one IN-CHUNK call (an in-block call). It is
 * the first row set that proves the two mechanisms COMPOSE.
 *
 *   PIECE 0  0x8007A36C (this file)  frame + lr, then `bl _savegpr_27` (0x80695EAC, another chunk)
 *   PIECE 1  0x8007A380              zero + 4.0f-fill a 36-byte object, then walk `count` 68-byte
 *                                    records calling fn_80079EFC IN-CHUNK on the non-empty ones, then
 *                                    `bl _restgpr_27` (0x80695EF8, another chunk)
 *   PIECE 2  0x8007A40C              lwz r0,0x24(r1) / mtlr r0 / addi r1,r1,0x20 / blr
 *
 * WHAT IT DOES, read off the assembly (src/game_scenario.c) and the emitted code:
 *
 *     stwu r1,-0x20(r1); mflr r0; stw r0,0x24(r1)     ; frame; lr survives at entry_sp+4
 *     addi r11, r1, 0x20                              ; r11 = entry_sp: _savegpr_27's save area
 *     bl   _savegpr_27                                ; CROSS-CHUNK -> piece 0 ends, chassis dispatches
 *     *(u32*)(obj+0x00) = 0; *(u32*)(obj+0x04) = 0;   ; the 36-byte object: five zero words and
 *     *(f32*)(obj+0x14) = f0; *(u32*)(obj+0x08) = 0;  ; four floats of f0 = *(f32*)(r2-31328)
 *     ... (0x14, 0x18, 0x1C, 0x20 in that interleaved order)
 *     count = 4; if (arg4->field_4 != 4) count = arg4->field_4      ; cmplwi + beq
 *     for (i = 0; i < count; i++, off += 68) {        ; the LIST POINTER IS RE-READ EVERY PASS
 *         rec = *(u32*)(arg4) + off;                  ; lwz r0,0(r28); add r4,r0,r31
 *         if (*(u32*)(rec+4) == 0) continue;
 *         f1 = *(f32*)(r2-31324);                     ; lfs f1
 *         r3 = obj;
 *         fn_80079EFC(r3, f1);                       ; bl 0x80079EFC - IN THE SAME CHUNK
 *     }
 *     addi r11, r1, 0x20; bl _restgpr_27             ; CROSS-CHUNK -> piece 1 ends
 *     lwz r0,0x24(r1); mtlr r0; addi r1,r1,0x20; blr ; piece 2: returns the CALLER's lr
 *
 * THE THREE TRANSFERS THE RECOMPILER EMITTED (tools/port_split_bl.py --plan 0x8007A36C):
 *
 *     0x8007A37C  ctx->lr = 0x8007A380u; ctx->pc = 0x80695EACu; return;   cross-chunk  -> PIECE 0 ends
 *     0x8007A3F0  ctx->lr = 0x8007A3F4u; goto label_80079EFC;             IN-CHUNK     -> in-block call
 *     0x8007A408  ctx->lr = 0x8007A40Cu; ctx->pc = 0x80695EF8u; return;   cross-chunk  -> PIECE 1 ends
 *
 * The middle one is why this file exists: cutting there would add two chassis dispatches the original
 * never spent (it was a `goto`), so PIECE 1 makes it IN ITS OWN BLOCK with tls_native_guest_call() -
 * and that callee STORES (fn_80079EFC writes the record it is given), so the run's store comparison
 * covers a callee's writes as well as the piece's own. The oracle cannot stop mid-block, which is
 * exactly right here: its run for piece 1 executes the callee inside the same block too, so the
 * `guard` it charges already contains the callee's yields (20.1 dispatches per call on the gauge row
 * that already landed).
 *
 * WHY THE SPLIT PIECES ARE CUT WHERE THEY ARE. A cross-chunk call leaves the chunk, so the original's
 * block ended there and the chassis dispatched the callee; each piece is a row keyed by the pc the
 * chassis dispatches, charges its OWN guard, and hands the callee over exactly as the original did.
 * Nothing is given back (AP-CQ's rule): a piece's charge is the oracle's further dispatches for that
 * piece alone.
 *
 * THE SAVE/RESTORE HELPERS ARE ORDINARY CALLS. _savegpr_27 saves the CALLER's r27..r31 into
 * [r11-20, r11) = inside this frame, and _restgpr_27 reloads them; both are guest code in another
 * chunk, so they are the chassis's dispatches and this file only sets r11 (and lr, for the return
 * pc). r27..r31 are therefore safe for PIECE 1's own use, exactly as the assembly assumes.
 *
 * FLOATS AS BITS. `lfs f0` / `lfs f1` widen a single to a double (dolrecomp_f32_from_bits), and
 * `stfs f0` narrows it back (dolrecomp_f32_to_bits) - a round trip that returns the SAME WORD for a
 * value that is never arithmetic, which is why the four object fills store the loaded word directly
 * and only f1 (the callee's argument) goes through the float register.
 */
// PORT-ROW: 0x8007A36C  tls_native_fn_8007A36C  pc  none  0x80695EAC  0x8007A380
// PORT-ROW: 0x8007A380  tls_native_fn_8007A380  pc  u32,u32  0x80695EF8  0x8007A40C
// PORT-ROW: 0x8007A40C  tls_native_fn_8007A40C  pc  none
#include "cpu/cpu.h"
#include "tls_native_cr.h"
/* tls_native_guest_call (recomp/tls_native_decls.h, generated from this manifest). */
#include "tls_native_decls.h"
#include <string.h>

/* PIECE 0 - 0x8007A36C: the frame, the saved lr, and the save-registers helper. r3/r4 are the
 * function's arguments and are NOT touched: the chassis dispatches _savegpr_27 with them live, exactly
 * as the original `bl` did (the helper only reads r11). */
u32 tls_native_fn_8007A36C(CPUState* cpu) {
    const u32 entry_sp = cpu->gpr[1];
    const u32 frame = entry_sp - 0x20u;
    mem_write32(cpu, frame, entry_sp);             /* stwu r1, -0x20(r1) */
    cpu->gpr[1] = frame;
    mem_write32(cpu, frame + 0x24u, cpu->lr);      /* mflr r0; stw r0, 0x24(r1) -> entry_sp + 4 */
    cpu->gpr[11] = frame + 0x20u;                  /* addi r11, r1, 0x20: the save area's top */
    cpu->lr = 0x8007A380u;                         /* the continuation the helper returns to */
    return 0x80695EACu;                            /* bl _savegpr_27 */
}

/* PIECE 1 - 0x8007A380: initialize the object, then walk the record list and call fn_80079EFC
 * IN-BLOCK for every record whose field_4 is non-zero. */
u32 tls_native_fn_8007A380(CPUState* cpu, u32 obj, u32 arg4) {
    const u32 frame = cpu->gpr[1];                  /* the frame PIECE 0 built */
    const u32 sdabase = cpu->gpr[2];
    /* lfs f0, -31328(r2): four fills of this exact word (stfs of the value lfs loaded). */
    const u32 fill = mem_read32(cpu, sdabase + (u32)(s32)(-31328));
    const u32 zero = 0u;

    /* The reference's interleaved store order: words 0..4 and floats 0x14..0x20. */
    mem_write32(cpu, obj + 0x00u, zero);
    mem_write32(cpu, obj + 0x04u, zero);
    mem_write32(cpu, obj + 0x14u, fill);
    mem_write32(cpu, obj + 0x08u, zero);
    mem_write32(cpu, obj + 0x18u, fill);
    mem_write32(cpu, obj + 0x0Cu, zero);
    mem_write32(cpu, obj + 0x1Cu, fill);
    mem_write32(cpu, obj + 0x10u, zero);
    mem_write32(cpu, obj + 0x20u, fill);

    /* count = 4, unless arg4->field_4 says otherwise (cmplwi r0,0x4 / beq keeps the 4). */
    u32 count = 4u;
    const u32 raw = mem_read32(cpu, arg4 + 0x4u);
    tls_cr0_u32(cpu, raw, 4u);                       /* cmplwi r0, 0x4 */
    if (raw != 4u)
        count = raw;

    const u32 f1_bits = mem_read32(cpu, sdabase + (u32)(s32)(-31324));   /* lfs f1 */
    f32 arg_f1;
    memcpy(&arg_f1, &f1_bits, sizeof(arg_f1));

    /* 5c.46 AP-DU: THE REGISTERS THE WALK OWNS. The register comparison reported this row 388 119
     * times, `first=gpr27`: the original's loop keeps its state in r27..r31, and the body kept it in
     * locals, so nothing but r3/r1/inline-call effects reached the guest.
     *
     *     or r27,r3,r3        r27 = obj (never reloaded - _savegpr_27 already saved the CALLER's r27)
     *     or r28,r4,r4        r28 = arg4
     *     li  r30,4 / or r30,r0,r0   r30 = the record count
     *     li  r29,0           r29 = the pass counter (`addi r29,r29,1`)
     *     li  r31,0           r31 = the 68-byte stride (`addi r31,r31,68`)
     *     lwz r0,0(r28) / add r4,r0,r31   r4 = the record pointer, RE-READ every pass
     *     cmpwi r0,0          CR0 for the skip test
     *     cmpw r29,r30 / blt  the loop test, whose CR0 is what the block hands over
     *
     * The loop's TWO increments run on the skip path too (the `addi`s sit after the branch target),
     * so they go at the bottom of the iteration and are not skipped by `continue` - hence the
     * counters are hoisted rather than declared in the for. */
    u32 i = 0u;                                     /* r29 */
    u32 off = 0u;                                   /* r31 */
    cpu->gpr[27] = obj;
    cpu->gpr[28] = arg4;
    cpu->gpr[30] = count;
    cpu->gpr[29] = 0u;
    cpu->gpr[31] = 0u;

    for (u32 skip = 0u; (s32)i < (s32)count; i++, off += 68u) {
        /* The list pointer is re-read EVERY pass (lwz r0, 0(r28) is inside the loop), so a callee
         * that changed it takes effect on the next record. */
        const u32 rec = mem_read32(cpu, arg4) + off;
        cpu->gpr[4] = rec;                          /* add r4,r0,r31 */
        cpu->gpr[29] = i;
        cpu->gpr[31] = off;
        const u32 q0 = mem_read32(cpu, rec + 0x4u);
        tls_cr0_s32(cpu, (s32)q0, 0);               /* cmpwi r0, 0 */
        skip = (q0 == 0u);
        if (skip) {
            cpu->gpr[29] = i + 1u;                  /* the increments still run */
            cpu->gpr[31] = off + 68u;
            continue;
        }        /* lfs f1 sets the register file (and its paired-single half) to the widened single. */
        cpu->fpr[1] = (f64)arg_f1;
        cpu->ps1[1] = cpu->fpr[1];
        cpu->gpr[3] = obj;
        tls_native_guest_call(cpu, 0x80079EFCu);    /* bl fn_80079EFC - IN THIS BLOCK */
        cpu->gpr[29] = i + 1u;
        cpu->gpr[31] = off + 68u;
    }

    cpu->gpr[29] = i;                               /* the final `cmpw r29,r30`'s operands */
    cpu->gpr[31] = off;
    {   /* 0x8007A3FC: cmpw r29,r30 - the last compare before the block hands over. */
        u32 bits = 0u;
        const s32 a = (s32)i, b = (s32)count;
        if (a < b) bits |= 0x8u;
        if (a > b) bits |= 0x4u;
        if (a == b) bits |= 0x2u;
        cpu->cr = (cpu->cr & ~0xF0000000u) | ((bits | (((u32)cpu->xer >> 31) & 1u)) << 28);
    }

    cpu->gpr[11] = frame + 0x20u;                   /* addi r11, r1, 0x20 */
    cpu->lr = 0x8007A40Cu;                          /* the continuation _restgpr_27 returns to */
    return 0x80695EF8u;                             /* bl _restgpr_27 */
}

/* PIECE 2 - 0x8007A40C: the epilogue. The return address is the one PIECE 0 saved (entry_sp + 4),
 * because _restgpr_27 restored r27..r31 and left lr on this piece. */
u32 tls_native_fn_8007A40C(CPUState* cpu) {
    const u32 frame = cpu->gpr[1];
    const u32 ret = mem_read32(cpu, frame + 0x24u);  /* lwz r0, 0x24(r1) */
    cpu->lr = ret;                                   /* mtlr r0 */
    cpu->gpr[1] = frame + 0x20u;                     /* addi r1, r1, 0x20 */
    return ret;                                      /* blr */
}
