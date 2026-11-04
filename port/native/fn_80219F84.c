/* Port of fn_80219F84 (0x80219F84, 1352 B, game_sys_task_queue.c) - FIFTY-SIX of its 121 pieces: the
 * whole of its FIELD PARSER (pieces 0-55) and none of its string/vector half (56-120).
 *
 * WHAT THE FIFTY-SIX ARE. One repeated shape, ~1.8 instructions per row: a token fetch (`bl 0x8005B3CC`
 * for an integer, `bl 0x80684600` for something else, `bl 0x800DC288`/`0x801125F8` for a float in f1)
 * returns in r3/f1, and the NEXT row stores it into the record at r27 and fetches again. So the bodies
 * alternate between "store the callee's result, set r3 = r28, hand the next fetch over" and "just hand
 * the fetch over" - the cheapest rows in the queue at 2-3 instructions each.
 *
 * WHY THE STORE IS FIRST IN THE BODY. The original's store uses the PREVIOUS callee's r3, which the
 * chassis left there; `or r3,r28,r28` then loads the next argument. Writing them in the other order
 * would store the argument instead of the token - the store comparison would name it immediately
 * (these stores land in MEM1/MEM2 through a pointer, so they ARE compared byte for byte).
 *
 * `stfs` stores the SINGLE (AP-CW 4a): the FPR holds a double, so tls_stf32 keeps the semantics.
 *
 * THE ENTRY PIECE (0) is an ENTRY piece: its `stwu`/`stw`/`stmw` frame is BELOW entry_sp and is not
 * compared, but piece 120 (skipped, chunked) restores r27-r31 with `lmw r27,716(r1)` - so the stmw is
 * reproduced for the epilogue's sake, exactly as AP-CX 4 did for a stfd spill.
 *
 * The 65 pieces NOT taken include the init/branch chain (63, 71, 78, 86, 94, 101, 106 are the
 * MERGE/CROSS shapes), the string/vector helpers 0x800ECxxx and the loop at 0x8021A1D0-0x8021A258.
 */

// PORT-ROW: 0x80219F84  tls_native_fn_80219F84  pc  none  0x8005B3CC  0x80219FA4
// PORT-ROW: 0x80219FA4  tls_native_fn_80219FA4  pc  none  0x80684600  0x80219FA8
// PORT-ROW: 0x80219FA8  tls_native_fn_80219FA8  pc  none  0x8005B3CC  0x80219FB4
// PORT-ROW: 0x80219FB4  tls_native_fn_80219FB4  pc  none  0x8005B3CC  0x80219FBC
// PORT-ROW: 0x80219FBC  tls_native_fn_80219FBC  pc  none  0x8005B3CC  0x80219FC4
// PORT-ROW: 0x80219FC4  tls_native_fn_80219FC4  pc  none  0x8005B3CC  0x80219FCC
// PORT-ROW: 0x80219FCC  tls_native_fn_80219FCC  pc  none  0x80684600  0x80219FD0
// PORT-ROW: 0x80219FD0  tls_native_fn_80219FD0  pc  none  0x8005B3CC  0x80219FDC
// PORT-ROW: 0x80219FDC  tls_native_fn_80219FDC  pc  none  0x80684600  0x80219FE0
// PORT-ROW: 0x80219FE0  tls_native_fn_80219FE0  pc  none  0x8005B3CC  0x80219FEC
// PORT-ROW: 0x80219FEC  tls_native_fn_80219FEC  pc  none  0x80684600  0x80219FF0
// PORT-ROW: 0x80219FF0  tls_native_fn_80219FF0  pc  none  0x8005B3CC  0x80219FFC
// PORT-ROW: 0x80219FFC  tls_native_fn_80219FFC  pc  none  0x80684600  0x8021A000
// PORT-ROW: 0x8021A000  tls_native_fn_8021A000  pc  none  0x8005B3CC  0x8021A00C
// PORT-ROW: 0x8021A00C  tls_native_fn_8021A00C  pc  none  0x80684600  0x8021A010
// PORT-ROW: 0x8021A010  tls_native_fn_8021A010  pc  none  0x8005B3CC  0x8021A01C
// PORT-ROW: 0x8021A01C  tls_native_fn_8021A01C  pc  none  0x80684600  0x8021A020
// PORT-ROW: 0x8021A020  tls_native_fn_8021A020  pc  none  0x8005B3CC  0x8021A02C
// PORT-ROW: 0x8021A02C  tls_native_fn_8021A02C  pc  none  0x80684600  0x8021A030
// PORT-ROW: 0x8021A030  tls_native_fn_8021A030  pc  none  0x8005B3CC  0x8021A03C
// PORT-ROW: 0x8021A03C  tls_native_fn_8021A03C  pc  none  0x80684600  0x8021A040
// PORT-ROW: 0x8021A040  tls_native_fn_8021A040  pc  none  0x8005B3CC  0x8021A04C
// PORT-ROW: 0x8021A04C  tls_native_fn_8021A04C  pc  none  0x800DC288  0x8021A050
// PORT-ROW: 0x8021A050  tls_native_fn_8021A050  pc  none  0x8005B3CC  0x8021A05C
// PORT-ROW: 0x8021A05C  tls_native_fn_8021A05C  pc  none  0x800DC288  0x8021A060
// PORT-ROW: 0x8021A060  tls_native_fn_8021A060  pc  none  0x8005B3CC  0x8021A06C
// PORT-ROW: 0x8021A06C  tls_native_fn_8021A06C  pc  none  0x800DC288  0x8021A070
// PORT-ROW: 0x8021A070  tls_native_fn_8021A070  pc  none  0x8005B3CC  0x8021A07C
// PORT-ROW: 0x8021A07C  tls_native_fn_8021A07C  pc  none  0x800DC288  0x8021A080
// PORT-ROW: 0x8021A080  tls_native_fn_8021A080  pc  none  0x8005B3CC  0x8021A08C
// PORT-ROW: 0x8021A08C  tls_native_fn_8021A08C  pc  none  0x800DC288  0x8021A090
// PORT-ROW: 0x8021A090  tls_native_fn_8021A090  pc  none  0x8005B3CC  0x8021A09C
// PORT-ROW: 0x8021A09C  tls_native_fn_8021A09C  pc  none  0x80684600  0x8021A0A0
// PORT-ROW: 0x8021A0A0  tls_native_fn_8021A0A0  pc  none  0x8005B3CC  0x8021A0AC
// PORT-ROW: 0x8021A0AC  tls_native_fn_8021A0AC  pc  none  0x800DC288  0x8021A0B0
// PORT-ROW: 0x8021A0B0  tls_native_fn_8021A0B0  pc  none  0x8005B3CC  0x8021A0BC
// PORT-ROW: 0x8021A0BC  tls_native_fn_8021A0BC  pc  none  0x800DC288  0x8021A0C0
// PORT-ROW: 0x8021A0C0  tls_native_fn_8021A0C0  pc  none  0x8005B3CC  0x8021A0CC
// PORT-ROW: 0x8021A0CC  tls_native_fn_8021A0CC  pc  none  0x80684600  0x8021A0D0
// PORT-ROW: 0x8021A0D0  tls_native_fn_8021A0D0  pc  none  0x8005B3CC  0x8021A0DC
// PORT-ROW: 0x8021A0DC  tls_native_fn_8021A0DC  pc  none  0x800DC288  0x8021A0E0
// PORT-ROW: 0x8021A0E0  tls_native_fn_8021A0E0  pc  none  0x8005B3CC  0x8021A0EC
// PORT-ROW: 0x8021A0EC  tls_native_fn_8021A0EC  pc  none  0x800DC288  0x8021A0F0
// PORT-ROW: 0x8021A0F0  tls_native_fn_8021A0F0  pc  none  0x801125F8  0x8021A0F4
// PORT-ROW: 0x8021A0F4  tls_native_fn_8021A0F4  pc  none  0x8005B3CC  0x8021A100
// PORT-ROW: 0x8021A100  tls_native_fn_8021A100  pc  none  0x800DC288  0x8021A104
// PORT-ROW: 0x8021A104  tls_native_fn_8021A104  pc  none  0x8005B3CC  0x8021A110
// PORT-ROW: 0x8021A110  tls_native_fn_8021A110  pc  none  0x800DC288  0x8021A114
// PORT-ROW: 0x8021A114  tls_native_fn_8021A114  pc  none  0x8005B3CC  0x8021A120
// PORT-ROW: 0x8021A120  tls_native_fn_8021A120  pc  none  0x80684600  0x8021A124
// PORT-ROW: 0x8021A124  tls_native_fn_8021A124  pc  none  0x8005B3CC  0x8021A130
// PORT-ROW: 0x8021A130  tls_native_fn_8021A130  pc  none  0x80684600  0x8021A134
// PORT-ROW: 0x8021A134  tls_native_fn_8021A134  pc  none  0x8005B3CC  0x8021A140
// PORT-ROW: 0x8021A140  tls_native_fn_8021A140  pc  none  0x80684600  0x8021A144
// PORT-ROW: 0x8021A144  tls_native_fn_8021A144  pc  none  0x8005B3CC  0x8021A150
// PORT-ROW: 0x8021A150  tls_native_fn_8021A150  pc  none  0x80684600  0x8021A154
#include <string.h>
#include "cpu/cpu.h"

static void tls_stf32(CPUState* cpu, u32 ea, f32 v) { u32 b; memcpy(&b, &v, sizeof(b)); mem_write32(cpu, ea, b); }

u32 tls_native_fn_80219F84(CPUState* cpu) {
    const u32 entry_sp = cpu->gpr[1];
    const u32 frame = entry_sp - 736u;
    mem_write32(cpu, frame, entry_sp);                 /* stwu r1,-736(r1) */
    cpu->gpr[1] = frame;
    cpu->gpr[0] = cpu->lr;                             /* mflr r0 */
    mem_write32(cpu, frame + 740u, cpu->lr);           /* stw r0,740(r1) */
    /* stmw r27,716(r1): r27-r31, five words. Piece 120 (chunked) reloads them. */
    mem_write32(cpu, frame + 716u, cpu->gpr[27]);
    mem_write32(cpu, frame + 720u, cpu->gpr[28]);
    mem_write32(cpu, frame + 724u, cpu->gpr[29]);
    mem_write32(cpu, frame + 728u, cpu->gpr[30]);
    mem_write32(cpu, frame + 732u, cpu->gpr[31]);
    cpu->gpr[28] = cpu->gpr[4];                        /* or r28,r4,r4 */
    cpu->gpr[27] = cpu->gpr[3];                        /* or r27,r3,r3 */
    cpu->gpr[3] = cpu->gpr[28];                        /* or r3,r28,r28 */
    cpu->lr = 0x80219FA4u;
    return 0x8005B3CCu;
}

u32 tls_native_fn_80219FA4(CPUState* cpu) {
    /* bl 0x80684600 */
    cpu->lr = 0x80219FA8u;
    return 0x80684600u;
}

u32 tls_native_fn_80219FA8(CPUState* cpu) {
    mem_write32(cpu, cpu->gpr[27] + 4u, cpu->gpr[3]);    /* stw r3,4(r27) */
    cpu->gpr[3] = cpu->gpr[28];                        /* or r3,r28,r28 */
    cpu->lr = 0x80219FB4u;
    return 0x8005B3CCu;
}

u32 tls_native_fn_80219FB4(CPUState* cpu) {
    cpu->gpr[3] = cpu->gpr[28];                        /* or r3,r28,r28 */
    cpu->lr = 0x80219FBCu;
    return 0x8005B3CCu;
}

u32 tls_native_fn_80219FBC(CPUState* cpu) {
    cpu->gpr[3] = cpu->gpr[28];                        /* or r3,r28,r28 */
    cpu->lr = 0x80219FC4u;
    return 0x8005B3CCu;
}

u32 tls_native_fn_80219FC4(CPUState* cpu) {
    cpu->gpr[3] = cpu->gpr[28];                        /* or r3,r28,r28 */
    cpu->lr = 0x80219FCCu;
    return 0x8005B3CCu;
}

u32 tls_native_fn_80219FCC(CPUState* cpu) {
    /* bl 0x80684600 */
    cpu->lr = 0x80219FD0u;
    return 0x80684600u;
}

u32 tls_native_fn_80219FD0(CPUState* cpu) {
    mem_write8(cpu, cpu->gpr[27] + 1u, (u8)cpu->gpr[3]); /* stb r3,1(r27) */
    cpu->gpr[3] = cpu->gpr[28];                        /* or r3,r28,r28 */
    cpu->lr = 0x80219FDCu;
    return 0x8005B3CCu;
}

u32 tls_native_fn_80219FDC(CPUState* cpu) {
    /* bl 0x80684600 */
    cpu->lr = 0x80219FE0u;
    return 0x80684600u;
}

u32 tls_native_fn_80219FE0(CPUState* cpu) {
    mem_write32(cpu, cpu->gpr[27] + 16u, cpu->gpr[3]);    /* stw r3,16(r27) */
    cpu->gpr[3] = cpu->gpr[28];                        /* or r3,r28,r28 */
    cpu->lr = 0x80219FECu;
    return 0x8005B3CCu;
}

u32 tls_native_fn_80219FEC(CPUState* cpu) {
    /* bl 0x80684600 */
    cpu->lr = 0x80219FF0u;
    return 0x80684600u;
}

u32 tls_native_fn_80219FF0(CPUState* cpu) {
    mem_write8(cpu, cpu->gpr[27] + 3u, (u8)cpu->gpr[3]); /* stb r3,3(r27) */
    cpu->gpr[3] = cpu->gpr[28];                        /* or r3,r28,r28 */
    cpu->lr = 0x80219FFCu;
    return 0x8005B3CCu;
}

u32 tls_native_fn_80219FFC(CPUState* cpu) {
    /* bl 0x80684600 */
    cpu->lr = 0x8021A000u;
    return 0x80684600u;
}

u32 tls_native_fn_8021A000(CPUState* cpu) {
    mem_write8(cpu, cpu->gpr[27] + 2u, (u8)cpu->gpr[3]); /* stb r3,2(r27) */
    cpu->gpr[3] = cpu->gpr[28];                        /* or r3,r28,r28 */
    cpu->lr = 0x8021A00Cu;
    return 0x8005B3CCu;
}

u32 tls_native_fn_8021A00C(CPUState* cpu) {
    /* bl 0x80684600 */
    cpu->lr = 0x8021A010u;
    return 0x80684600u;
}

u32 tls_native_fn_8021A010(CPUState* cpu) {
    mem_write32(cpu, cpu->gpr[27] + 20u, cpu->gpr[3]);    /* stw r3,20(r27) */
    cpu->gpr[3] = cpu->gpr[28];                        /* or r3,r28,r28 */
    cpu->lr = 0x8021A01Cu;
    return 0x8005B3CCu;
}

u32 tls_native_fn_8021A01C(CPUState* cpu) {
    /* bl 0x80684600 */
    cpu->lr = 0x8021A020u;
    return 0x80684600u;
}

u32 tls_native_fn_8021A020(CPUState* cpu) {
    mem_write32(cpu, cpu->gpr[27] + 24u, cpu->gpr[3]);    /* stw r3,24(r27) */
    cpu->gpr[3] = cpu->gpr[28];                        /* or r3,r28,r28 */
    cpu->lr = 0x8021A02Cu;
    return 0x8005B3CCu;
}

u32 tls_native_fn_8021A02C(CPUState* cpu) {
    /* bl 0x80684600 */
    cpu->lr = 0x8021A030u;
    return 0x80684600u;
}

u32 tls_native_fn_8021A030(CPUState* cpu) {
    mem_write32(cpu, cpu->gpr[27] + 28u, cpu->gpr[3]);    /* stw r3,28(r27) */
    cpu->gpr[3] = cpu->gpr[28];                        /* or r3,r28,r28 */
    cpu->lr = 0x8021A03Cu;
    return 0x8005B3CCu;
}

u32 tls_native_fn_8021A03C(CPUState* cpu) {
    /* bl 0x80684600 */
    cpu->lr = 0x8021A040u;
    return 0x80684600u;
}

u32 tls_native_fn_8021A040(CPUState* cpu) {
    mem_write32(cpu, cpu->gpr[27] + 32u, cpu->gpr[3]);    /* stw r3,32(r27) */
    cpu->gpr[3] = cpu->gpr[28];                        /* or r3,r28,r28 */
    cpu->lr = 0x8021A04Cu;
    return 0x8005B3CCu;
}

u32 tls_native_fn_8021A04C(CPUState* cpu) {
    /* bl 0x800DC288 */
    cpu->lr = 0x8021A050u;
    return 0x800DC288u;
}

u32 tls_native_fn_8021A050(CPUState* cpu) {
    tls_stf32(cpu, cpu->gpr[27] + 40u, (f32)cpu->fpr[1]); /* stfs f1,40(r27) */
    cpu->gpr[3] = cpu->gpr[28];                        /* or r3,r28,r28 */
    cpu->lr = 0x8021A05Cu;
    return 0x8005B3CCu;
}

u32 tls_native_fn_8021A05C(CPUState* cpu) {
    /* bl 0x800DC288 */
    cpu->lr = 0x8021A060u;
    return 0x800DC288u;
}

u32 tls_native_fn_8021A060(CPUState* cpu) {
    tls_stf32(cpu, cpu->gpr[27] + 44u, (f32)cpu->fpr[1]); /* stfs f1,44(r27) */
    cpu->gpr[3] = cpu->gpr[28];                        /* or r3,r28,r28 */
    cpu->lr = 0x8021A06Cu;
    return 0x8005B3CCu;
}

u32 tls_native_fn_8021A06C(CPUState* cpu) {
    /* bl 0x800DC288 */
    cpu->lr = 0x8021A070u;
    return 0x800DC288u;
}

u32 tls_native_fn_8021A070(CPUState* cpu) {
    tls_stf32(cpu, cpu->gpr[27] + 48u, (f32)cpu->fpr[1]); /* stfs f1,48(r27) */
    cpu->gpr[3] = cpu->gpr[28];                        /* or r3,r28,r28 */
    cpu->lr = 0x8021A07Cu;
    return 0x8005B3CCu;
}

u32 tls_native_fn_8021A07C(CPUState* cpu) {
    /* bl 0x800DC288 */
    cpu->lr = 0x8021A080u;
    return 0x800DC288u;
}

u32 tls_native_fn_8021A080(CPUState* cpu) {
    tls_stf32(cpu, cpu->gpr[27] + 52u, (f32)cpu->fpr[1]); /* stfs f1,52(r27) */
    cpu->gpr[3] = cpu->gpr[28];                        /* or r3,r28,r28 */
    cpu->lr = 0x8021A08Cu;
    return 0x8005B3CCu;
}

u32 tls_native_fn_8021A08C(CPUState* cpu) {
    /* bl 0x800DC288 */
    cpu->lr = 0x8021A090u;
    return 0x800DC288u;
}

u32 tls_native_fn_8021A090(CPUState* cpu) {
    tls_stf32(cpu, cpu->gpr[27] + 56u, (f32)cpu->fpr[1]); /* stfs f1,56(r27) */
    cpu->gpr[3] = cpu->gpr[28];                        /* or r3,r28,r28 */
    cpu->lr = 0x8021A09Cu;
    return 0x8005B3CCu;
}

u32 tls_native_fn_8021A09C(CPUState* cpu) {
    /* bl 0x80684600 */
    cpu->lr = 0x8021A0A0u;
    return 0x80684600u;
}

u32 tls_native_fn_8021A0A0(CPUState* cpu) {
    mem_write32(cpu, cpu->gpr[27] + 60u, cpu->gpr[3]);    /* stw r3,60(r27) */
    cpu->gpr[3] = cpu->gpr[28];                        /* or r3,r28,r28 */
    cpu->lr = 0x8021A0ACu;
    return 0x8005B3CCu;
}

u32 tls_native_fn_8021A0AC(CPUState* cpu) {
    /* bl 0x800DC288 */
    cpu->lr = 0x8021A0B0u;
    return 0x800DC288u;
}

u32 tls_native_fn_8021A0B0(CPUState* cpu) {
    tls_stf32(cpu, cpu->gpr[27] + 64u, (f32)cpu->fpr[1]); /* stfs f1,64(r27) */
    cpu->gpr[3] = cpu->gpr[28];                        /* or r3,r28,r28 */
    cpu->lr = 0x8021A0BCu;
    return 0x8005B3CCu;
}

u32 tls_native_fn_8021A0BC(CPUState* cpu) {
    /* bl 0x800DC288 */
    cpu->lr = 0x8021A0C0u;
    return 0x800DC288u;
}

u32 tls_native_fn_8021A0C0(CPUState* cpu) {
    tls_stf32(cpu, cpu->gpr[27] + 68u, (f32)cpu->fpr[1]); /* stfs f1,68(r27) */
    cpu->gpr[3] = cpu->gpr[28];                        /* or r3,r28,r28 */
    cpu->lr = 0x8021A0CCu;
    return 0x8005B3CCu;
}

u32 tls_native_fn_8021A0CC(CPUState* cpu) {
    /* bl 0x80684600 */
    cpu->lr = 0x8021A0D0u;
    return 0x80684600u;
}

u32 tls_native_fn_8021A0D0(CPUState* cpu) {
    mem_write32(cpu, cpu->gpr[27] + 72u, cpu->gpr[3]);    /* stw r3,72(r27) */
    cpu->gpr[3] = cpu->gpr[28];                        /* or r3,r28,r28 */
    cpu->lr = 0x8021A0DCu;
    return 0x8005B3CCu;
}

u32 tls_native_fn_8021A0DC(CPUState* cpu) {
    /* bl 0x800DC288 */
    cpu->lr = 0x8021A0E0u;
    return 0x800DC288u;
}

u32 tls_native_fn_8021A0E0(CPUState* cpu) {
    tls_stf32(cpu, cpu->gpr[27] + 76u, (f32)cpu->fpr[1]); /* stfs f1,76(r27) */
    cpu->gpr[3] = cpu->gpr[28];                        /* or r3,r28,r28 */
    cpu->lr = 0x8021A0ECu;
    return 0x8005B3CCu;
}

u32 tls_native_fn_8021A0EC(CPUState* cpu) {
    /* bl 0x800DC288 */
    cpu->lr = 0x8021A0F0u;
    return 0x800DC288u;
}

u32 tls_native_fn_8021A0F0(CPUState* cpu) {
    /* bl 0x801125F8 */
    cpu->lr = 0x8021A0F4u;
    return 0x801125F8u;
}

u32 tls_native_fn_8021A0F4(CPUState* cpu) {
    tls_stf32(cpu, cpu->gpr[27] + 80u, (f32)cpu->fpr[1]); /* stfs f1,80(r27) */
    cpu->gpr[3] = cpu->gpr[28];                        /* or r3,r28,r28 */
    cpu->lr = 0x8021A100u;
    return 0x8005B3CCu;
}

u32 tls_native_fn_8021A100(CPUState* cpu) {
    /* bl 0x800DC288 */
    cpu->lr = 0x8021A104u;
    return 0x800DC288u;
}

u32 tls_native_fn_8021A104(CPUState* cpu) {
    tls_stf32(cpu, cpu->gpr[27] + 84u, (f32)cpu->fpr[1]); /* stfs f1,84(r27) */
    cpu->gpr[3] = cpu->gpr[28];                        /* or r3,r28,r28 */
    cpu->lr = 0x8021A110u;
    return 0x8005B3CCu;
}

u32 tls_native_fn_8021A110(CPUState* cpu) {
    /* bl 0x800DC288 */
    cpu->lr = 0x8021A114u;
    return 0x800DC288u;
}

u32 tls_native_fn_8021A114(CPUState* cpu) {
    tls_stf32(cpu, cpu->gpr[27] + 88u, (f32)cpu->fpr[1]); /* stfs f1,88(r27) */
    cpu->gpr[3] = cpu->gpr[28];                        /* or r3,r28,r28 */
    cpu->lr = 0x8021A120u;
    return 0x8005B3CCu;
}

u32 tls_native_fn_8021A120(CPUState* cpu) {
    /* bl 0x80684600 */
    cpu->lr = 0x8021A124u;
    return 0x80684600u;
}

u32 tls_native_fn_8021A124(CPUState* cpu) {
    mem_write32(cpu, cpu->gpr[27] + 92u, cpu->gpr[3]);    /* stw r3,92(r27) */
    cpu->gpr[3] = cpu->gpr[28];                        /* or r3,r28,r28 */
    cpu->lr = 0x8021A130u;
    return 0x8005B3CCu;
}

u32 tls_native_fn_8021A130(CPUState* cpu) {
    /* bl 0x80684600 */
    cpu->lr = 0x8021A134u;
    return 0x80684600u;
}

u32 tls_native_fn_8021A134(CPUState* cpu) {
    mem_write32(cpu, cpu->gpr[27] + 100u, cpu->gpr[3]);    /* stw r3,100(r27) */
    cpu->gpr[3] = cpu->gpr[28];                        /* or r3,r28,r28 */
    cpu->lr = 0x8021A140u;
    return 0x8005B3CCu;
}

u32 tls_native_fn_8021A140(CPUState* cpu) {
    /* bl 0x80684600 */
    cpu->lr = 0x8021A144u;
    return 0x80684600u;
}

u32 tls_native_fn_8021A144(CPUState* cpu) {
    mem_write32(cpu, cpu->gpr[27] + 104u, cpu->gpr[3]);    /* stw r3,104(r27) */
    cpu->gpr[3] = cpu->gpr[28];                        /* or r3,r28,r28 */
    cpu->lr = 0x8021A150u;
    return 0x8005B3CCu;
}

u32 tls_native_fn_8021A150(CPUState* cpu) {
    /* bl 0x80684600 */
    cpu->lr = 0x8021A154u;
    return 0x80684600u;
}
