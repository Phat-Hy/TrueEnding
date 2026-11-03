#include "revolution/types.h"
#include "revolution/os.h"
#include "revolution/os/OSInterrupt.h"
#include "revolution/os/OSThread.h"

/* GX internal state, partial: only the words the C bodies here touch (same construction as GXTev.c). */
typedef struct GXData {
    u16 pad00;              /* 0x0000 */
    u16 bpSentNot;          /* 0x0002 */
    u8  pad04[0x22c - 0x004];
    u32 peCtrl;             /* 0x022c */
} GXData;

/* The pixel-engine register file: a second SDA pointer global, with two-byte registers. */
typedef struct PEData {
    u16 word0;              /* 0x0000 */
    u16 word2;              /* 0x0002 */
    u16 word4;              /* 0x0004 */
    u16 word6;              /* 0x0006 */
    u16 word8;              /* 0x0008 */
    u16 wordA;              /* 0x000a */
    u16 wordC;              /* 0x000c */
    u16 wordE;              /* 0x000e */
} PEData;

/* One-bit fields of the PE halfwords (16-bit containers, so the pads are 15 minus the LSB index). */
typedef struct { u16 hi : 11; u16 bit4 : 1; u16 f3 : 3; u16 bit0 : 1; } PeWord0Bits;
typedef struct { u16 hi : 12; u16 f : 1; u16 lo : 3; } PeWord2Bit3;
typedef struct { u16 hi : 13; u16 f : 1; u16 lo : 2; } PeWord2Bit2;
typedef struct { u16 hi : 11; u16 f : 1; u16 lo : 4; } PeWord2Bit4;
typedef struct { u16 hi : 7; u16 bit8 : 1; u16 byte : 8; } PeWord4Bits;
typedef struct { u16 hi : 14; u16 f : 2; } PeWord8Bits;

#define GX_FIFO_U8(v)  (*(volatile u8 *)0xcc008000 = (v))
#define GX_FIFO_U32(v) (*(volatile u32 *)0xcc008000 = (v))

/* Runtime / ABI helpers */
extern void _savegpr_26(void);
extern void _savegpr_27(void);
extern void _restgpr_26(void);
extern void _restgpr_27(void);
extern void fn_805EAA00(void);

/* External functions referenced */
extern void __GXInitRevisionBits(void);
extern void fn_80612A50(void);
extern void fn_80612CD0(void);
extern void __GXSetDirtyState(void);

/* External SDA symbols */
extern GXData *__GXData;
extern u32 __memReg;
extern PEData *__peReg;
extern u8 lbl_808800A0[8];
extern u8 lbl_808800A8;
extern u32 lbl_808800AC;
extern u8 lbl_808800B0[8];

/* Function declarations */
void GXSetMisc(void);
void GXFlush(void);
void fn_80613CC0(void);
void fn_80613E30(void);
void GXSetDrawSync(void);
u16 fn_806140B0(void);
void fn_806140C0(void);
void __GXFlushPixelEngine(void);
void fn_806141C0(void);
void fn_806141D0(u32 a);
void fn_806141F0(u32 a);
void fn_80614210(void);
void fn_80614270(u32 a);
void fn_80614290(u32 a, u32 b);
void fn_806142B0(u32 a);
void fn_806142D0(u32 a, u32 b, u32 c);
void fn_806142F0(void);
void fn_80614340(void);
void fn_806143D0(void);
void fn_80614420(void);
void __GXPEInit(void);

asm void GXSetMisc(void)
{
    nofralloc
    cmpwi r3, 0x1
    beq lbl_GXSetMisc_0000001C
    cmpwi r3, 0x2
    beq lbl_GXSetMisc_00000050
    cmpwi r3, 0x3
    beq lbl_GXSetMisc_00000068
    blr
lbl_GXSetMisc_0000001C:
    lwz r5, __GXData
    clrlwi. r0, r4, 16
    sth r4, 0x4(r5)
    cntlzw r3, r0
    li r0, 0x1
    extrwi r3, r3, 16, 11
    sth r3, 0x0(r5)
    sth r0, 0x2(r5)
    beqlr
    lwz r0, 0x5fc(r5)
    ori r0, r0, 0x8
    stw r0, 0x5fc(r5)
    blr
lbl_GXSetMisc_00000050:
    neg r0, r4
    lwz r3, __GXData
    or r0, r0, r4
    srwi r0, r0, 31
    stb r0, 0x5f9(r3)
    blr
lbl_GXSetMisc_00000068:
    neg r0, r4
    lwz r3, __GXData
    or r0, r0, r4
    srwi r0, r0, 31
    stb r0, 0x5fa(r3)
    blr
}

asm void GXFlush(void)
{
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    lwz r3, __GXData
    stw r0, 0x14(r1)
    lwz r0, 0x5fc(r3)
    cmpwi r0, 0x0
    beq lbl_GXFlush_000000A0
    bl __GXSetDirtyState
lbl_GXFlush_000000A0:
    lis r3, 0xcc01
    li r0, 0x0
    stw r0, -0x8000(r3)
    stw r0, -0x8000(r3)
    stw r0, -0x8000(r3)
    stw r0, -0x8000(r3)
    stw r0, -0x8000(r3)
    stw r0, -0x8000(r3)
    stw r0, -0x8000(r3)
    stw r0, -0x8000(r3)
    bl fn_805EAA00
    lwz r0, 0x14(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void fn_80613CC0(void)
{
    nofralloc
    stwu r1, -0x20(r1)
    mflr r0
    stw r0, 0x24(r1)
    addi r11, r1, 0x20
    bl _savegpr_27
    lwz r3, __GXData
    lbz r0, 0x5fa(r3)
    cmpwi r0, 0x0
    beq lbl_fn_80613CC0_000001A0
    bl fn_80612A50
    clrlwi. r0, r3, 24
    beq lbl_fn_80613CC0_000001A0
    lwz r5, __memReg
    lhz r0, 0x4e(r5)
lbl_fn_80613CC0_00000118:
    mr r3, r0
    lhz r4, 0x50(r5)
    lhz r0, 0x4e(r5)
    cmplw r0, r3
    bne lbl_fn_80613CC0_00000118
    slwi r3, r0, 16
    li r0, 0x0
    or r27, r3, r4
    li r29, 0x8
    xoris r28, r0, 0x8000
lbl_fn_80613CC0_00000140:
    bl OSGetTime
    mr r31, r4
    mr r30, r3
lbl_fn_80613CC0_0000014C:
    bl OSGetTime
    subfc r4, r31, r4
    subfe r0, r30, r3
    xoris r3, r0, 0x8000
    subfc r0, r4, r29
    subfe r3, r3, r28
    subfe r3, r28, r28
    neg. r3, r3
    beq lbl_fn_80613CC0_0000014C
    lwz r5, __memReg
    lhz r0, 0x4e(r5)
lbl_fn_80613CC0_00000178:
    mr r3, r0
    lhz r4, 0x50(r5)
    lhz r0, 0x4e(r5)
    cmplw r0, r3
    bne lbl_fn_80613CC0_00000178
    slwi r0, r0, 16
    or r0, r0, r4
    cmplw r0, r27
    mr r27, r0
    bne lbl_fn_80613CC0_00000140
lbl_fn_80613CC0_000001A0:
    lis r3, 0xcc00
    li r0, 0x1
    stw r0, 0x3018(r3)
    bl OSGetTime
    li r0, 0x0
    mr r31, r4
    mr r30, r3
    li r29, 0x32
    xoris r28, r0, 0x8000
lbl_fn_80613CC0_000001C4:
    bl OSGetTime
    subfc r4, r31, r4
    subfe r0, r30, r3
    xoris r3, r0, 0x8000
    subfc r0, r4, r29
    subfe r3, r3, r28
    subfe r3, r28, r28
    neg. r3, r3
    beq lbl_fn_80613CC0_000001C4
    lis r3, 0xcc00
    li r30, 0x0
    stw r30, 0x3018(r3)
    bl OSGetTime
    xoris r31, r30, 0x8000
    mr r28, r4
    mr r29, r3
    li r30, 0x5
lbl_fn_80613CC0_00000208:
    bl OSGetTime
    subfc r4, r28, r4
    subfe r0, r29, r3
    xoris r3, r0, 0x8000
    subfc r0, r4, r30
    subfe r3, r3, r31
    subfe r3, r31, r31
    neg. r3, r3
    beq lbl_fn_80613CC0_00000208
    addi r11, r1, 0x20
    bl _restgpr_27
    lwz r0, 0x24(r1)
    mtlr r0
    addi r1, r1, 0x20
    blr
}

asm void fn_80613E30(void)
{
    nofralloc
    stwu r1, -0x20(r1)
    mflr r0
    stw r0, 0x24(r1)
    addi r11, r1, 0x20
    bl _savegpr_26
    lwz r31, __GXData
    lbz r0, 0x5fa(r31)
    cmpwi r0, 0x0
    beq lbl_fn_80613E30_00000310
    bl fn_80612A50
    clrlwi. r0, r3, 24
    beq lbl_fn_80613E30_00000310
    lwz r5, __memReg
    lhz r3, 0x4e(r5)
lbl_fn_80613E30_00000288:
    mr r0, r3
    lhz r4, 0x50(r5)
    lhz r3, 0x4e(r5)
    cmplw r3, r0
    bne lbl_fn_80613E30_00000288
    slwi r3, r3, 16
    li r0, 0x0
    or r26, r3, r4
    li r28, 0x8
    xoris r27, r0, 0x8000
lbl_fn_80613E30_000002B0:
    bl OSGetTime
    mr r30, r4
    mr r29, r3
lbl_fn_80613E30_000002BC:
    bl OSGetTime
    subfc r4, r30, r4
    subfe r0, r29, r3
    xoris r3, r0, 0x8000
    subfc r0, r4, r28
    subfe r3, r3, r27
    subfe r3, r27, r27
    neg. r3, r3
    beq lbl_fn_80613E30_000002BC
    lwz r5, __memReg
    lhz r4, 0x4e(r5)
lbl_fn_80613E30_000002E8:
    mr r0, r4
    lhz r3, 0x50(r5)
    lhz r4, 0x4e(r5)
    cmplw r4, r0
    bne lbl_fn_80613E30_000002E8
    slwi r0, r4, 16
    or r0, r0, r3
    cmplw r0, r26
    mr r26, r0
    bne lbl_fn_80613E30_000002B0
lbl_fn_80613E30_00000310:
    lis r3, 0xcc00
    li r0, 0x1
    stw r0, 0x3018(r3)
    bl OSGetTime
    li r0, 0x0
    mr r30, r4
    mr r29, r3
    li r28, 0x32
    xoris r27, r0, 0x8000
lbl_fn_80613E30_00000334:
    bl OSGetTime
    subfc r4, r30, r4
    subfe r0, r29, r3
    xoris r3, r0, 0x8000
    subfc r0, r4, r28
    subfe r3, r3, r27
    subfe r3, r27, r27
    neg. r3, r3
    beq lbl_fn_80613E30_00000334
    lis r3, 0xcc00
    li r29, 0x0
    stw r29, 0x3018(r3)
    bl OSGetTime
    xoris r30, r29, 0x8000
    mr r27, r4
    mr r28, r3
    li r29, 0x5
lbl_fn_80613E30_00000378:
    bl OSGetTime
    subfc r4, r27, r4
    subfe r0, r28, r3
    xoris r3, r0, 0x8000
    subfc r0, r4, r29
    subfe r3, r3, r30
    subfe r3, r30, r30
    neg. r3, r3
    beq lbl_fn_80613E30_00000378
    bl fn_80612A50
    clrlwi. r0, r3, 24
    beq lbl_fn_80613E30_000003EC
    bl fn_80612CD0
    bl __GXInitRevisionBits
    li r0, 0x0
    stw r0, 0x5fc(r31)
    b lbl_fn_80613E30_000003C0
    bl __GXSetDirtyState
lbl_fn_80613E30_000003C0:
    lis r3, 0xcc01
    li r0, 0x0
    stw r0, -0x8000(r3)
    stw r0, -0x8000(r3)
    stw r0, -0x8000(r3)
    stw r0, -0x8000(r3)
    stw r0, -0x8000(r3)
    stw r0, -0x8000(r3)
    stw r0, -0x8000(r3)
    stw r0, -0x8000(r3)
    bl fn_805EAA00
lbl_fn_80613E30_000003EC:
    addi r11, r1, 0x20
    bl _restgpr_26
    lwz r0, 0x24(r1)
    mtlr r0
    addi r1, r1, 0x20
    blr
}

asm void GXSetDrawSync(void)
{
    nofralloc
    stwu r1, -0x20(r1)
    mflr r0
    stw r0, 0x24(r1)
    stw r31, 0x1c(r1)
    stw r30, 0x18(r1)
    stw r29, 0x14(r1)
    mr r29, r3
    bl OSDisableInterrupts
    lis r4, 0xcc01
    li r5, 0x61
    stb r5, -0x8000(r4)
    oris r6, r29, 0x4800
    li r0, 0x47
    lwz r30, __GXData
    stw r6, -0x8000(r4)
    rlwimi r6, r29, 0, 16, 31
    rlwimi r6, r0, 24, 0, 7
    mr r29, r3
    stb r5, -0x8000(r4)
    stw r6, -0x8000(r4)
    lwz r0, 0x5fc(r30)
    cmpwi r0, 0x0
    beq lbl_GXSetDrawSync_00000470
    bl __GXSetDirtyState
lbl_GXSetDrawSync_00000470:
    lis r3, 0xcc01
    li r31, 0x0
    stw r31, -0x8000(r3)
    stw r31, -0x8000(r3)
    stw r31, -0x8000(r3)
    stw r31, -0x8000(r3)
    stw r31, -0x8000(r3)
    stw r31, -0x8000(r3)
    stw r31, -0x8000(r3)
    stw r31, -0x8000(r3)
    bl fn_805EAA00
    mr r3, r29
    bl OSRestoreInterrupts
    sth r31, 0x2(r30)
    lwz r31, 0x1c(r1)
    lwz r30, 0x18(r1)
    lwz r29, 0x14(r1)
    lwz r0, 0x24(r1)
    mtlr r0
    addi r1, r1, 0x20
    blr
}

u16 fn_806140B0(void)
{
    return __peReg->wordE;
}

asm void fn_806140C0(void)
{
    nofralloc
    stwu r1, -0x20(r1)
    mflr r0
    stw r0, 0x24(r1)
    stw r31, 0x1c(r1)
    stw r30, 0x18(r1)
    stw r29, 0x14(r1)
    bl OSDisableInterrupts
    lis r5, 0xcc01
    li r0, 0x61
    stb r0, -0x8000(r5)
    lis r4, 0x4500
    addi r0, r4, 0x2
    lwz r29, __GXData
    stw r0, -0x8000(r5)
    mr r30, r3
    lwz r0, 0x5fc(r29)
    cmpwi r0, 0x0
    beq lbl_fn_806140C0_0000052C
    bl __GXSetDirtyState
lbl_fn_806140C0_0000052C:
    lis r3, 0xcc01
    li r31, 0x0
    stw r31, -0x8000(r3)
    stw r31, -0x8000(r3)
    stw r31, -0x8000(r3)
    stw r31, -0x8000(r3)
    stw r31, -0x8000(r3)
    stw r31, -0x8000(r3)
    stw r31, -0x8000(r3)
    stw r31, -0x8000(r3)
    bl fn_805EAA00
    stb r31, lbl_808800A8
    mr r3, r30
    bl OSRestoreInterrupts
    sth r31, 0x2(r29)
    bl OSDisableInterrupts
    mr r30, r3
    b lbl_fn_806140C0_0000057C
lbl_fn_806140C0_00000574:
    la r3, lbl_808800A0
    bl OSSleepThread
lbl_fn_806140C0_0000057C:
    lbz r0, lbl_808800A8
    cmpwi r0, 0x0
    beq lbl_fn_806140C0_00000574
    mr r3, r30
    bl OSRestoreInterrupts
    lwz r0, 0x24(r1)
    lwz r31, 0x1c(r1)
    lwz r30, 0x18(r1)
    lwz r29, 0x14(r1)
    mtlr r0
    addi r1, r1, 0x20
    blr
}

void __GXFlushPixelEngine(void)
{
    GXData *gx;

    GX_FIFO_U8(0x61);
    gx = __GXData;
    GX_FIFO_U32(gx->peCtrl);
    gx->bpSentNot = 0;
}

asm void fn_806141C0(void)
{
    nofralloc
    lwz r5, __peReg
    rlwimi r4, r3, 8, 0, 23
    sth r4, 0x6(r5)
    blr
}

void fn_806141D0(u32 a)
{
    PEData *pe;
    u16 reg;

    pe = __peReg;
    reg = 0;
    ((PeWord8Bits *)&reg)->f = a;
    reg = reg | 4;
    pe->word8 = reg;
}

void fn_806141F0(u32 a)
{
    PEData *pe;
    u16 reg;

    pe = __peReg;
    reg = pe->word2;
    ((PeWord2Bit4 *)&reg)->f = a;
    pe->word2 = reg;
}

asm void fn_80614210(void)
{
    nofralloc
    lwz r7, __peReg
    cmpwi r3, 0x1
    li r0, 0x0
    lhz r9, 0x2(r7)
    beq lbl_fn_80614210_0000064C
    cmpwi r3, 0x3
    bne lbl_fn_80614210_00000650
lbl_fn_80614210_0000064C:
    li r0, 0x1
lbl_fn_80614210_00000650:
    subi r7, r3, 0x3
    rlwimi r9, r0, 0, 31, 31
    subi r0, r3, 0x2
    lwz r3, __peReg
    cntlzw r8, r7
    cntlzw r7, r0
    li r0, 0x41
    rlwimi r9, r8, 6, 20, 20
    rlwimi r9, r7, 28, 30, 30
    rlwimi r9, r6, 12, 16, 19
    rlwimi r9, r4, 8, 21, 23
    rlwimi r9, r5, 5, 24, 26
    rlwimi r9, r0, 24, 0, 7
    sth r9, 0x2(r3)
    blr
}

void fn_80614270(u32 a)
{
    PEData *pe;
    u16 reg;

    pe = __peReg;
    reg = pe->word2;
    ((PeWord2Bit3 *)&reg)->f = a;
    pe->word2 = reg;
}

void fn_80614290(u32 a, u32 b)
{
    PEData *pe;
    u16 reg;

    pe = __peReg;
    reg = 0;
    ((PeWord4Bits *)&reg)->byte = b;
    ((PeWord4Bits *)&reg)->bit8 = a;
    pe->word4 = reg;
}

void fn_806142B0(u32 a)
{
    PEData *pe;
    u16 reg;

    pe = __peReg;
    reg = pe->word2;
    ((PeWord2Bit2 *)&reg)->f = a;
    pe->word2 = reg;
}

void fn_806142D0(u32 a, u32 b, u32 c)
{
    PEData *pe;
    u16 reg;

    pe = __peReg;
    reg = 0;
    ((PeWord0Bits *)&reg)->bit0 = a;
    ((PeWord0Bits *)&reg)->f3 = b;
    ((PeWord0Bits *)&reg)->bit4 = c;
    pe->word0 = reg;
}

asm void fn_806142F0(void)
{
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    stw r0, 0x14(r1)
    stw r31, 0xc(r1)
    stw r30, 0x8(r1)
    mr r30, r3
    lwz r31, lbl_808800B0
    bl OSDisableInterrupts
    stw r30, lbl_808800B0
    bl OSRestoreInterrupts
    mr r3, r31
    lwz r31, 0xc(r1)
    lwz r30, 0x8(r1)
    lwz r0, 0x14(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void fn_80614340(void)
{
    nofralloc
    stwu r1, -0x2e0(r1)
    mflr r0
    stw r0, 0x2e4(r1)
    stw r31, 0x2dc(r1)
    stw r30, 0x2d8(r1)
    mr r30, r4
    lwz r0, lbl_808800B0
    lwz r3, __peReg
    cmpwi r0, 0x0
    lhz r31, 0xe(r3)
    beq lbl_fn_80614340_000007BC
    addi r3, r1, 0x8
    bl OSClearContext
    addi r3, r1, 0x8
    bl OSSetCurrentContext
    lwz r12, lbl_808800B0
    mr r3, r31
    mtctr r12
    bctrl
    addi r3, r1, 0x8
    bl OSClearContext
    mr r3, r30
    bl OSSetCurrentContext
lbl_fn_80614340_000007BC:
    lwz r3, __peReg
    lhz r0, 0xa(r3)
    ori r0, r0, 0x4
    sth r0, 0xa(r3)
    lwz r0, 0x2e4(r1)
    lwz r31, 0x2dc(r1)
    lwz r30, 0x2d8(r1)
    mtlr r0
    addi r1, r1, 0x2e0
    blr
}

asm void fn_806143D0(void)
{
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    stw r0, 0x14(r1)
    stw r31, 0xc(r1)
    stw r30, 0x8(r1)
    mr r30, r3
    lwz r31, lbl_808800AC
    bl OSDisableInterrupts
    stw r30, lbl_808800AC
    bl OSRestoreInterrupts
    mr r3, r31
    lwz r31, 0xc(r1)
    lwz r30, 0x8(r1)
    lwz r0, 0x14(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void fn_80614420(void)
{
    nofralloc
    stwu r1, -0x2e0(r1)
    mflr r0
    li r3, 0x1
    stw r0, 0x2e4(r1)
    stw r31, 0x2dc(r1)
    mr r31, r4
    lwz r5, __peReg
    lhz r0, 0xa(r5)
    ori r0, r0, 0x8
    sth r0, 0xa(r5)
    lwz r0, lbl_808800AC
    stb r3, lbl_808800A8
    cmpwi r0, 0x0
    beq lbl_fn_80614420_000008A4
    addi r3, r1, 0x8
    bl OSClearContext
    addi r3, r1, 0x8
    bl OSSetCurrentContext
    lwz r12, lbl_808800AC
    mtctr r12
    bctrl
    addi r3, r1, 0x8
    bl OSClearContext
    mr r3, r31
    bl OSSetCurrentContext
lbl_fn_80614420_000008A4:
    la r3, lbl_808800A0
    bl OSWakeupThread
    lwz r0, 0x2e4(r1)
    lwz r31, 0x2dc(r1)
    mtlr r0
    addi r1, r1, 0x2e0
    blr
}

asm void __GXPEInit(void)
{
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    lis r4, fn_80614340@ha
    li r3, 0x12
    stw r0, 0x14(r1)
    addi r4, r4, fn_80614340@l
    bl __OSSetInterruptHandler
    lis r4, fn_80614420@ha
    li r3, 0x13
    addi r4, r4, fn_80614420@l
    bl __OSSetInterruptHandler
    la r3, lbl_808800A0
    bl OSInitThreadQueue
    li r3, 0x2000
    bl __OSUnmaskInterrupts
    li r3, 0x1000
    bl __OSUnmaskInterrupts
    lwz r3, __peReg
    lhz r0, 0xa(r3)
    ori r0, r0, 0xf
    sth r0, 0xa(r3)
    lwz r0, 0x14(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}
