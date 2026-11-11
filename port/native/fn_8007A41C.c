/* Port of fn_8007A41C (0x8007A41C, 176 B, game_scenario.c) - the TWIN of the accepted fn_8007A36C,
 * 0xB0 bytes later: the same 36-byte object fill, the same 68-byte record walk, the same in-chunk call
 * to fn_80079EFC, and the same `_savegpr_27` / `_restgpr_27` pair split across the chunk boundary.
 * Three pieces, one of which (piece 1) also makes an in-block call.
 *
 *   PIECE 0  0x8007A41C  stwu / mflr+stw / addi r11,r1,32 / bl _savegpr_27 (0x80695EAC)
 *   PIECE 1  0x8007A430  zero+4.0f-fill the object, count = 4 unless obj->field_4 says otherwise,
 *                        walk `count` records of 68 bytes and call fn_80079EFC IN-BLOCK on the
 *                        non-empty ones, then addi r11,r1,32 / bl _restgpr_27 (0x80695EF8)
 *   PIECE 2  0x8007A4BC  lwz r0,0x24(r1) / mtlr r0 / addi r1,r1,0x20 / blr
 *
 * Read port/native/fn_8007A36C.c for the full commentary: the two files differ only in their
 * addresses. It was priced `mixed` by `tools/port_split_bl.py --classify`, and the in-block call is
 * behind `if (*(u32*)(rec+4) != 0)` - the same data-dependent guard as its twin, so whether it FIRES
 * in the gate's frames is answered by `[NativeInline]`, not assumed.
 */
// PORT-ROW: 0x8007A41C  tls_native_fn_8007A41C  pc  none  0x80695EAC  0x8007A430
// PORT-ROW: 0x8007A430  tls_native_fn_8007A430  pc  u32,u32  0x80695EF8  0x8007A4BC
// PORT-ROW: 0x8007A4BC  tls_native_fn_8007A4BC  pc  none
#include "cpu/cpu.h"
#include "tls_native_cr.h"
#include "tls_native_decls.h"
#include <string.h>

u32 tls_native_fn_8007A41C(CPUState* cpu) {
    const u32 entry_sp = cpu->gpr[1];
    const u32 frame = entry_sp - 0x20u;
    mem_write32(cpu, frame, entry_sp);                  /* stwu r1,-0x20(r1) */
    cpu->gpr[1] = frame;
    mem_write32(cpu, frame + 0x24u, cpu->lr);           /* mflr r0; stw r0,0x24(r1) */
    cpu->gpr[11] = frame + 0x20u;                       /* addi r11,r1,0x20 */
    cpu->lr = 0x8007A430u;
    return 0x80695EACu;                                 /* bl _savegpr_27 */
}

u32 tls_native_fn_8007A430(CPUState* cpu, u32 obj, u32 arg4) {
    const u32 frame = cpu->gpr[1];
    const u32 sdabase = cpu->gpr[2];
    const u32 fill = mem_read32(cpu, sdabase + (u32)(s32)(-31328));   /* lfs f0,-31328(r2) */
    const u32 zero = 0u;

    mem_write32(cpu, obj + 0x00u, zero);
    mem_write32(cpu, obj + 0x04u, zero);
    mem_write32(cpu, obj + 0x14u, fill);
    mem_write32(cpu, obj + 0x08u, zero);
    mem_write32(cpu, obj + 0x18u, fill);
    mem_write32(cpu, obj + 0x0Cu, zero);
    mem_write32(cpu, obj + 0x1Cu, fill);
    mem_write32(cpu, obj + 0x10u, zero);
    mem_write32(cpu, obj + 0x20u, fill);

    u32 count = 4u;                                     /* li r30,4 */
    const u32 raw = mem_read32(cpu, arg4 + 0x4u);
    tls_cr0_u32(cpu, raw, 4u);                         /* cmplwi r0,0x4; beq keeps 4 */
    if (raw != 4u)
        count = raw;

    const u32 f1_bits = mem_read32(cpu, sdabase + (u32)(s32)(-31324));   /* lfs f1 */
    f32 arg_f1;
    memcpy(&arg_f1, &f1_bits, sizeof(arg_f1));

    /* 5c.46 AP-DU: THE REGISTERS THE WALK OWNS - the same mechanism, and the same shape, as the
     * sibling row 0x8007A380 (see fn_8007A36C.c): r27 = obj, r28 = arg4, r30 = count, r29 = the pass
     * counter, r31 = the 68-byte stride, r4 = the record pointer re-read every pass, and CR0 from the
     * loop's own `cmpw r29,r30`. The register comparison reported this row 120 685 times, first=gpr27.
     * Both `addi`s sit AFTER the skip branch, so they run on the skip path too: the counters are
     * hoisted out of the for so the increments are not skipped by `continue`. */
    u32 i = 0u;                                          /* r29 */
    u32 off = 0u;                                        /* r31 */
    cpu->gpr[27] = obj;
    cpu->gpr[28] = arg4;
    cpu->gpr[30] = count;
    cpu->gpr[29] = 0u;
    cpu->gpr[31] = 0u;

    for (; (s32)i < (s32)count; i++, off += 68u) {
        const u32 rec = mem_read32(cpu, arg4) + off;     /* the list pointer is re-read every pass */
        cpu->gpr[4] = rec;                               /* add r4,r0,r31 */
        cpu->gpr[29] = i;
        cpu->gpr[31] = off;
        const u32 q0 = mem_read32(cpu, rec + 0x4u);
        tls_cr0_s32(cpu, (s32)q0, 0);                     /* cmpwi r0,0 */
        if (q0 == 0u) {
            cpu->gpr[29] = i + 1u;                       /* the increments still run */
            cpu->gpr[31] = off + 68u;
            continue;
        }
        cpu->fpr[1] = (f64)arg_f1;                       /* lfs f1,-31324(r2) */
        cpu->ps1[1] = cpu->fpr[1];
        cpu->gpr[3] = obj;                               /* or r3,r27,r27 */
        tls_native_guest_call(cpu, 0x80079EFCu);         /* bl fn_80079EFC - IN THIS BLOCK */
        cpu->gpr[29] = i + 1u;
        cpu->gpr[31] = off + 68u;
    }

    cpu->gpr[29] = i;                                    /* the operands of the final cmpw */
    cpu->gpr[31] = off;
    {   /* 0x8007A4AC: cmpw r29,r30 - the last compare before the block hands over. */
        u32 bits = 0u;
        const s32 a = (s32)i, b = (s32)count;
        if (a < b) bits |= 0x8u;
        if (a > b) bits |= 0x4u;
        if (a == b) bits |= 0x2u;
        cpu->cr = (cpu->cr & ~0xF0000000u) | ((bits | (((u32)cpu->xer >> 31) & 1u)) << 28);
    }

    cpu->gpr[11] = frame + 0x20u;                        /* addi r11,r1,0x20 */
    cpu->lr = 0x8007A4BCu;
    return 0x80695EF8u;                                  /* bl _restgpr_27 */
}

u32 tls_native_fn_8007A4BC(CPUState* cpu) {
    const u32 frame = cpu->gpr[1];
    const u32 ret = mem_read32(cpu, frame + 0x24u);      /* lwz r0,0x24(r1) */
    cpu->lr = ret;                                       /* mtlr r0 */
    cpu->gpr[1] = frame + 0x20u;                         /* addi r1,r1,0x20 */
    return ret;                                          /* blr */
}
