#include "revolution/types.h"

/* GX internal state, partial: only the words the C bodies here touch (same construction as GXTev.c). */
typedef struct GXData {
    u16 pad00;              /* 0x0000 */
    u16 bpSentNot;          /* 0x0002 */
    u8  pad04[0x07c - 0x004];
    u32 xf0;                /* 0x007c */
    u8  pad80[0x108 - 0x080];
    u32 xf1[16];            /* 0x0108 */
    u8  pad148[0x254 - 0x148];
    u32 xf2;                /* 0x0254 */
} GXData;

/* 0x7c: byte at LSB 0..7 and a 3-bit field at LSB 16..18. */
typedef struct { u32 hi : 13; u32 f : 3; u32 mid : 8; u32 lo : 8; } Xf0ABits;
/* 0x7c: byte at LSB 8..15 and a 3-bit field at LSB 19..21. */
typedef struct { u32 hi : 10; u32 f : 3; u32 mid : 3; u32 byte : 8; u32 lo : 8; } Xf0BBits;
/* 0x108[n]: two adjacent single bits at LSB 18 and LSB 19. */
typedef struct { u32 hi : 12; u32 b19 : 1; u32 b18 : 1; u32 lo : 18; } Xf1Bits;
/* 0x254: a single bit at LSB 19. */
typedef struct { u32 hi : 12; u32 f : 1; u32 lo : 19; } Xf2Bits;

#define GX_FIFO_U8(v)  (*(volatile u8 *)0xcc008000 = (v))
#define GX_FIFO_U32(v) (*(volatile u32 *)0xcc008000 = (v))


/* Runtime / ABI helpers */
extern void _savegpr_22(void);
extern void _restgpr_22(void);

/* External functions referenced */
extern void __GXSetVtxDescs(void);
extern void fn_806133B0(void);
extern void fn_80613890(void);
extern void fn_806169C0(void);
extern void fn_806172D0(void);
extern void fn_80618240(void);
extern void fn_806184E0(void);
extern void GXSetIndTexCoordScale(void);

/* External SDA symbols */
extern GXData *__GXData;

/* Function declarations */
void __GXSetDirtyState(void);
void GXBegin(void);
void fn_806148E0(void);
void fn_806149C0(u32 a, u32 b);
void fn_80614A00(u32 a, u32 b);
void fn_80614A40(u32 idx, u32 a, u32 b);
void fn_80614A80(void);
void fn_80614AB0(u32 v);
void fn_80614AF0(void);
void fn_80614B20(void);

asm void __GXSetDirtyState(void)
{
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    stw r0, 0x14(r1)
    stw r31, 0xc(r1)
    lwz r31, __GXData
    stw r30, 0x8(r1)
    lwz r30, 0x5fc(r31)
    clrlwi. r0, r30, 31
    beq lbl___GXSetDirtyState_00000028
    bl fn_806169C0
lbl___GXSetDirtyState_00000028:
    rlwinm. r0, r30, 0, 30, 30
    beq lbl___GXSetDirtyState_00000034
    bl fn_806172D0
lbl___GXSetDirtyState_00000034:
    rlwinm. r0, r30, 0, 29, 29
    beq lbl___GXSetDirtyState_0000005C
    lis r4, 0xcc01
    li r0, 0x61
    stb r0, -0x8000(r4)
    li r0, 0x0
    lwz r5, __GXData
    lwz r3, 0x254(r5)
    stw r3, -0x8000(r4)
    sth r0, 0x2(r5)
lbl___GXSetDirtyState_0000005C:
    rlwinm. r0, r30, 0, 28, 28
    beq lbl___GXSetDirtyState_00000068
    bl __GXSetVtxDescs
lbl___GXSetDirtyState_00000068:
    rlwinm. r0, r30, 0, 27, 27
    beq lbl___GXSetDirtyState_00000074
    bl fn_80613890
lbl___GXSetDirtyState_00000074:
    rlwinm. r0, r30, 0, 27, 28
    beq lbl___GXSetDirtyState_00000080
    bl fn_806133B0
lbl___GXSetDirtyState_00000080:
    clrrwi. r30, r30, 8
    beq lbl___GXSetDirtyState_00000260
    rlwinm. r4, r30, 0, 20, 23
    beq lbl___GXSetDirtyState_00000120
    rlwinm. r0, r4, 0, 23, 23
    beq lbl___GXSetDirtyState_000000B4
    lis r3, 0xcc01
    li r0, 0x10
    stb r0, -0x8000(r3)
    li r0, 0x100a
    stw r0, -0x8000(r3)
    lwz r0, 0xa8(r31)
    stw r0, -0x8000(r3)
lbl___GXSetDirtyState_000000B4:
    rlwinm. r0, r4, 0, 22, 22
    beq lbl___GXSetDirtyState_000000D8
    lis r3, 0xcc01
    li r0, 0x10
    stb r0, -0x8000(r3)
    li r0, 0x100b
    stw r0, -0x8000(r3)
    lwz r0, 0xac(r31)
    stw r0, -0x8000(r3)
lbl___GXSetDirtyState_000000D8:
    rlwinm. r0, r4, 0, 21, 21
    beq lbl___GXSetDirtyState_000000FC
    lis r3, 0xcc01
    li r0, 0x10
    stb r0, -0x8000(r3)
    li r0, 0x100c
    stw r0, -0x8000(r3)
    lwz r0, 0xb0(r31)
    stw r0, -0x8000(r3)
lbl___GXSetDirtyState_000000FC:
    rlwinm. r0, r4, 0, 20, 20
    beq lbl___GXSetDirtyState_00000120
    lis r3, 0xcc01
    li r0, 0x10
    stb r0, -0x8000(r3)
    li r0, 0x100d
    stw r0, -0x8000(r3)
    lwz r0, 0xb4(r31)
    stw r0, -0x8000(r3)
lbl___GXSetDirtyState_00000120:
    rlwinm r7, r30, 0, 7, 7
    rlwimi. r7, r30, 0, 16, 19
    beq lbl___GXSetDirtyState_0000019C
    rlwinm. r0, r7, 0, 7, 7
    li r6, 0x100e
    beq lbl___GXSetDirtyState_00000158
    lwz r5, 0x254(r31)
    lis r3, 0xcc01
    li r4, 0x10
    li r0, 0x1009
    stb r4, -0x8000(r3)
    extrwi r4, r5, 3, 25
    stw r0, -0x8000(r3)
    stw r4, -0x8000(r3)
lbl___GXSetDirtyState_00000158:
    mr r5, r31
    extrwi r7, r7, 4, 16
    li r4, 0x10
    lis r3, 0xcc01
    b lbl___GXSetDirtyState_00000194
    nop
lbl___GXSetDirtyState_00000170:
    clrlwi. r0, r7, 31
    beq lbl___GXSetDirtyState_00000188
    stb r4, -0x8000(r3)
    stw r6, -0x8000(r3)
    lwz r0, 0xb8(r5)
    stw r0, -0x8000(r3)
lbl___GXSetDirtyState_00000188:
    srwi r7, r7, 1
    addi r5, r5, 0x4
    addi r6, r6, 0x1
lbl___GXSetDirtyState_00000194:
    cmpwi r7, 0x0
    bne lbl___GXSetDirtyState_00000170
lbl___GXSetDirtyState_0000019C:
    andis. r8, r30, 0x2ff
    beq lbl___GXSetDirtyState_00000228
    rlwinm. r0, r8, 0, 6, 6
    li r6, 0x1040
    beq lbl___GXSetDirtyState_000001D0
    lwz r5, 0x254(r31)
    lis r3, 0xcc01
    li r4, 0x10
    li r0, 0x103f
    stb r4, -0x8000(r3)
    clrlwi r4, r5, 28
    stw r0, -0x8000(r3)
    stw r4, -0x8000(r3)
lbl___GXSetDirtyState_000001D0:
    mr r7, r31
    extrwi r8, r8, 8, 8
    li r4, 0x10
    lis r3, 0xcc01
    b lbl___GXSetDirtyState_00000220
    nop
lbl___GXSetDirtyState_000001E8:
    clrlwi. r0, r8, 31
    addi r5, r6, 0x10
    beq lbl___GXSetDirtyState_00000214
    stb r4, -0x8000(r3)
    stw r6, -0x8000(r3)
    lwz r0, 0xc8(r7)
    stw r0, -0x8000(r3)
    stb r4, -0x8000(r3)
    stw r5, -0x8000(r3)
    lwz r0, 0xe8(r7)
    stw r0, -0x8000(r3)
lbl___GXSetDirtyState_00000214:
    srwi r8, r8, 1
    addi r6, r6, 0x1
    addi r7, r7, 0x4
lbl___GXSetDirtyState_00000220:
    cmpwi r8, 0x0
    bne lbl___GXSetDirtyState_000001E8
lbl___GXSetDirtyState_00000228:
    rlwinm. r0, r30, 0, 5, 5
    beq lbl___GXSetDirtyState_00000240
    li r3, 0x0
    bl GXSetIndTexCoordScale
    li r3, 0x5
    bl GXSetIndTexCoordScale
lbl___GXSetDirtyState_00000240:
    rlwinm. r0, r30, 0, 3, 3
    beq lbl___GXSetDirtyState_0000024C
    bl fn_806184E0
lbl___GXSetDirtyState_0000024C:
    rlwinm. r0, r30, 0, 4, 4
    beq lbl___GXSetDirtyState_00000258
    bl fn_80618240
lbl___GXSetDirtyState_00000258:
    li r0, 0x1
    sth r0, 0x2(r31)
lbl___GXSetDirtyState_00000260:
    li r0, 0x0
    stw r0, 0x5fc(r31)
    lwz r31, 0xc(r1)
    lwz r30, 0x8(r1)
    lwz r0, 0x14(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void GXBegin(void)
{
    nofralloc
    stwu r1, -0x20(r1)
    mflr r0
    stw r0, 0x24(r1)
    stw r31, 0x1c(r1)
    lwz r31, __GXData
    stw r30, 0x18(r1)
    mr r30, r5
    stw r29, 0x14(r1)
    mr r29, r4
    stw r28, 0x10(r1)
    mr r28, r3
    lwz r0, 0x5fc(r31)
    cmpwi r0, 0x0
    beq lbl_GXBegin_000002BC
    bl __GXSetDirtyState
lbl_GXBegin_000002BC:
    lwz r0, 0x0(r31)
    cmpwi r0, 0x0
    bne lbl_GXBegin_0000039C
    lwz r7, __GXData
    lis r3, 0xcc01
    li r0, 0x98
    li r6, 0x0
    lhz r5, 0x4(r7)
    lhz r4, 0x6(r7)
    mullw. r5, r5, r4
    stb r0, -0x8000(r3)
    lhz r0, 0x4(r7)
    sth r0, -0x8000(r3)
    beq lbl_GXBegin_00000394
    addi r3, r5, 0x3
    subi r7, r5, 0x20
    srwi r0, r3, 2
    cmplwi r0, 0x8
    ble lbl_GXBegin_0000036C
    cmplwi r3, 0x3
    li r0, 0x0
    blt lbl_GXBegin_00000320
    cmplw r5, r3
    bgt lbl_GXBegin_00000320
    li r0, 0x1
lbl_GXBegin_00000320:
    cmpwi r0, 0x0
    beq lbl_GXBegin_0000036C
    addi r0, r7, 0x1f
    li r4, 0x0
    srwi r0, r0, 5
    lis r3, 0xcc01
    mtctr r0
    cmplwi r7, 0x0
    ble lbl_GXBegin_0000036C
lbl_GXBegin_00000344:
    stw r4, -0x8000(r3)
    addi r6, r6, 0x20
    stw r4, -0x8000(r3)
    stw r4, -0x8000(r3)
    stw r4, -0x8000(r3)
    stw r4, -0x8000(r3)
    stw r4, -0x8000(r3)
    stw r4, -0x8000(r3)
    stw r4, -0x8000(r3)
    bdnz lbl_GXBegin_00000344
lbl_GXBegin_0000036C:
    addi r0, r5, 0x3
    li r4, 0x0
    subf r0, r6, r0
    lis r3, 0xcc01
    srwi r0, r0, 2
    mtctr r0
    cmplw r6, r5
    bge lbl_GXBegin_00000394
lbl_GXBegin_0000038C:
    stw r4, -0x8000(r3)
    bdnz lbl_GXBegin_0000038C
lbl_GXBegin_00000394:
    li r0, 0x1
    sth r0, 0x2(r31)
lbl_GXBegin_0000039C:
    lis r3, 0xcc01
    or r0, r29, r28
    stb r0, -0x8000(r3)
    sth r30, -0x8000(r3)
    lwz r0, 0x24(r1)
    lwz r31, 0x1c(r1)
    lwz r30, 0x18(r1)
    lwz r29, 0x14(r1)
    lwz r28, 0x10(r1)
    mtlr r0
    addi r1, r1, 0x20
    blr
}

asm void fn_806148E0(void)
{
    nofralloc
    lwz r6, __GXData
    lis r3, 0xcc01
    li r0, 0x98
    li r7, 0x0
    lhz r5, 0x4(r6)
    lhz r4, 0x6(r6)
    mullw. r8, r5, r4
    stb r0, -0x8000(r3)
    lhz r0, 0x4(r6)
    sth r0, -0x8000(r3)
    beq lbl_fn_806148E0_0000049C
    addi r3, r8, 0x3
    subi r5, r8, 0x20
    srwi r0, r3, 2
    cmplwi r0, 0x8
    ble lbl_fn_806148E0_00000474
    cmplwi r3, 0x3
    li r0, 0x0
    blt lbl_fn_806148E0_00000428
    cmplw r8, r3
    bgt lbl_fn_806148E0_00000428
    li r0, 0x1
lbl_fn_806148E0_00000428:
    cmpwi r0, 0x0
    beq lbl_fn_806148E0_00000474
    addi r0, r5, 0x1f
    li r4, 0x0
    srwi r0, r0, 5
    lis r3, 0xcc01
    mtctr r0
    cmplwi r5, 0x0
    ble lbl_fn_806148E0_00000474
lbl_fn_806148E0_0000044C:
    stw r4, -0x8000(r3)
    addi r7, r7, 0x20
    stw r4, -0x8000(r3)
    stw r4, -0x8000(r3)
    stw r4, -0x8000(r3)
    stw r4, -0x8000(r3)
    stw r4, -0x8000(r3)
    stw r4, -0x8000(r3)
    stw r4, -0x8000(r3)
    bdnz lbl_fn_806148E0_0000044C
lbl_fn_806148E0_00000474:
    addi r0, r8, 0x3
    li r4, 0x0
    subf r0, r7, r0
    lis r3, 0xcc01
    srwi r0, r0, 2
    mtctr r0
    cmplw r7, r8
    bge lbl_fn_806148E0_0000049C
lbl_fn_806148E0_00000494:
    stw r4, -0x8000(r3)
    bdnz lbl_fn_806148E0_00000494
lbl_fn_806148E0_0000049C:
    li r0, 0x1
    sth r0, 0x2(r6)
    blr
}

void fn_806149C0(u32 a, u32 b)
{
    GXData *gx;
    u32 reg;

    gx = __GXData;
    reg = gx->xf0;
    ((Xf0ABits *)&reg)->lo = a;
    ((Xf0ABits *)&reg)->f = b;
    gx->xf0 = reg;
    GX_FIFO_U8(0x61);
    GX_FIFO_U32(gx->xf0);
    gx->bpSentNot = 0;
}

void fn_80614A00(u32 a, u32 b)
{
    GXData *gx;
    u32 reg;

    gx = __GXData;
    reg = gx->xf0;
    ((Xf0BBits *)&reg)->byte = a;
    ((Xf0BBits *)&reg)->f = b;
    gx->xf0 = reg;
    GX_FIFO_U8(0x61);
    GX_FIFO_U32(gx->xf0);
    gx->bpSentNot = 0;
}

void fn_80614A40(u32 idx, u32 a, u32 b)
{
    GXData *gx;
    u32 reg;

    gx = __GXData;
    reg = gx->xf1[idx];
    ((Xf1Bits *)&reg)->b18 = a;
    ((Xf1Bits *)&reg)->b19 = b;
    gx->xf1[idx] = reg;
    GX_FIFO_U8(0x61);
    GX_FIFO_U32(gx->xf1[idx]);
    gx->bpSentNot = 0;
}

asm void fn_80614A80(void)
{
    nofralloc
    lwz r4, __GXData
    extrwi r5, r3, 1, 30
    rlwimi r5, r3, 1, 30, 30
    lwz r0, 0x254(r4)
    rlwimi r0, r5, 14, 16, 17
    stw r0, 0x254(r4)
    lwz r0, 0x5fc(r4)
    ori r0, r0, 0x4
    stw r0, 0x5fc(r4)
    blr
}

void fn_80614AB0(u32 v)
{
    GXData *gx;

    gx = __GXData;
    ((Xf2Bits *)&gx->xf2)->f = v;
    GX_FIFO_U8(0x61);
    GX_FIFO_U32(0xfe080000);
    GX_FIFO_U8(0x61);
    GX_FIFO_U32(gx->xf2);
    gx->bpSentNot = 0;
}

void fn_80614AF0(void)
{
    GXData *gx;

    GX_FIFO_U8(0x61);
    gx = __GXData;
    GX_FIFO_U32(gx->xf2);
    gx->bpSentNot = 0;
}

asm void fn_80614B20(void)
{
    nofralloc
    stwu r1, -0x30(r1)
    mflr r0
    stw r0, 0x34(r1)
    addi r11, r1, 0x30
    bl _savegpr_22
    cmplw r3, r4
    clrlslwi r0, r5, 17, 1
    clrlslwi r7, r6, 17, 1
    beq lbl_fn_80614B20_000006AC
    lwz r22, 0x0(r3)
    lwz r23, 0x4(r3)
    lwz r24, 0x8(r3)
    lwz r25, 0xc(r3)
    lwz r26, 0x10(r3)
    lwz r27, 0x14(r3)
    lwz r28, 0x18(r3)
    lwz r29, 0x1c(r3)
    lwz r30, 0x20(r3)
    lwz r31, 0x24(r3)
    lwz r12, 0x28(r3)
    lwz r11, 0x2c(r3)
    lwz r10, 0x30(r3)
    lwz r9, 0x34(r3)
    lwz r8, 0x38(r3)
    stw r22, 0x0(r4)
    stw r23, 0x4(r4)
    stw r24, 0x8(r4)
    stw r25, 0xc(r4)
    stw r26, 0x10(r4)
    stw r27, 0x14(r4)
    stw r28, 0x18(r4)
    stw r29, 0x1c(r4)
    stw r30, 0x20(r4)
    stw r31, 0x24(r4)
    stw r12, 0x28(r4)
    stw r11, 0x2c(r4)
    stw r10, 0x30(r4)
    stw r9, 0x34(r4)
    stw r8, 0x38(r4)
lbl_fn_80614B20_000006AC:
    lhz r22, 0x6(r3)
    lwz r8, 0x14(r3)
    mullw r10, r7, r22
    lhz r11, 0x4(r3)
    lhz r9, 0x8(r3)
    cmpwi r8, 0x0
    subf r11, r0, r11
    lwz r12, 0x0(r3)
    divwu r8, r10, r9
    sth r11, 0x4(r4)
    clrlwi r10, r12, 30
    subf r8, r8, r22
    sth r8, 0x6(r4)
    bne lbl_fn_80614B20_000006FC
    cmpwi r10, 0x0
    bne lbl_fn_80614B20_000006FC
    extrwi r8, r7, 15, 16
    subf r8, r8, r9
    sth r8, 0x8(r4)
    b lbl_fn_80614B20_00000708
lbl_fn_80614B20_000006FC:
    lhz r8, 0x8(r3)
    subf r8, r7, r8
    sth r8, 0x8(r4)
lbl_fn_80614B20_00000708:
    lhz r8, 0xe(r3)
    cmplwi r10, 0x1
    subf r0, r0, r8
    sth r0, 0xe(r4)
    bne lbl_fn_80614B20_00000730
    lhz r0, 0x10(r3)
    clrlslwi r7, r7, 16, 1
    subf r0, r7, r0
    sth r0, 0x10(r4)
    b lbl_fn_80614B20_0000073C
lbl_fn_80614B20_00000730:
    lhz r0, 0x10(r3)
    subf r0, r7, r0
    sth r0, 0x10(r4)
lbl_fn_80614B20_0000073C:
    lhz r0, 0xc(r3)
    addi r11, r1, 0x30
    lhz r7, 0xa(r3)
    add r0, r0, r6
    sth r0, 0xc(r4)
    add r3, r7, r5
    sth r3, 0xa(r4)
    bl _restgpr_22
    lwz r0, 0x34(r1)
    mtlr r0
    addi r1, r1, 0x30
    blr
}
