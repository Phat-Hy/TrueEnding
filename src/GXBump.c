#include "revolution/types.h"

/* GX internal state, partial: only the words the C bodies here touch (same construction as GXTev.c). */
typedef struct GXData {
    u16 pad00;              /* 0x0000 */
    u16 bpSentNot;          /* 0x0002 */
    u8  pad04[0x180 - 0x004];
    u32 tevColorIn[16];     /* 0x0180 */
    u32 tevColorOp[16];     /* 0x01c0 */
} GXData;

/* Bitfield views: the first member takes the MSBs, so a field at LSB k needs hi : 31-k. */
typedef struct { u32 hi : 16; u32 a : 4; u32 b : 4; u32 c : 4; u32 d : 4; } TevColorInBits;
typedef struct { u32 hi : 16; u32 a : 3; u32 b : 3; u32 c : 3; u32 d : 3; u32 lo : 4; } TevColorOpBits;

#define GX_FIFO_U8(v)  (*(volatile u8 *)0xcc008000 = (v))
#define GX_FIFO_U32(v) (*(volatile u32 *)0xcc008000 = (v))

/* External symbols referenced */
extern GXData *__GXData;
extern u8 lbl_807B0DC0[];

/* Function declarations */
void GXSetTevDirect(void);
void GXSetTevColorIn(u32 stage, u32 a, u32 b, u32 c, u32 d);
void GXSetTevColorOp(u32 stage, u32 a, u32 b, u32 c, u32 d);
void GXSetTevIndirect(void);
void GXSetTevIndTile(void);
void fn_80617520(void);
void fn_80617580(void);
void GXSetIndTexMatrix(void);

asm void GXSetTevDirect(void)
{
    nofralloc
    cmpwi r3, 0x0
    lis r5, lbl_807B0DC0@ha
    addi r5, r5, lbl_807B0DC0@l
    bne lbl_GXSetTevDirect_00000028
    slwi r6, r4, 2
    addi r4, r5, 0x0
    addi r0, r5, 0x28
    add r8, r4, r6
    add r9, r0, r6
    b lbl_GXSetTevDirect_0000003C
lbl_GXSetTevDirect_00000028:
    slwi r6, r4, 2
    addi r4, r5, 0x14
    addi r0, r5, 0x3c
    add r8, r4, r6
    add r9, r0, r6
lbl_GXSetTevDirect_0000003C:
    lwz r7, __GXData
    slwi r0, r3, 2
    lwz r3, 0x0(r8)
    lis r4, 0xcc01
    add r6, r7, r0
    li r5, 0x61
    lwz r8, 0x180(r6)
    li r0, 0x0
    stb r5, -0x8000(r4)
    clrrwi r8, r8, 24
    rlwimi r8, r3, 0, 8, 31
    stw r8, -0x8000(r4)
    stw r8, 0x180(r6)
    lwz r8, 0x1c0(r6)
    lwz r3, 0x0(r9)
    rlwinm r8, r8, 0, 28, 7
    stb r5, -0x8000(r4)
    rlwimi r8, r3, 0, 8, 27
    stw r8, -0x8000(r4)
    stw r8, 0x1c0(r6)
    sth r0, 0x2(r7)
    blr
}

void GXSetTevColorIn(u32 stage, u32 a, u32 b, u32 c, u32 d)
{
    GXData *gx;
    u32 reg;

    gx = __GXData;
    reg = gx->tevColorIn[stage];
    ((TevColorInBits *)&reg)->a = a;
    ((TevColorInBits *)&reg)->b = b;
    ((TevColorInBits *)&reg)->c = c;
    ((TevColorInBits *)&reg)->d = d;
    GX_FIFO_U8(0x61);
    GX_FIFO_U32(reg);
    gx->tevColorIn[stage] = reg;
    gx->bpSentNot = 0;
}

void GXSetTevColorOp(u32 stage, u32 a, u32 b, u32 c, u32 d)
{
    GXData *gx;
    u32 reg;

    gx = __GXData;
    reg = gx->tevColorOp[stage];
    ((TevColorOpBits *)&reg)->a = a;
    ((TevColorOpBits *)&reg)->b = b;
    ((TevColorOpBits *)&reg)->c = c;
    ((TevColorOpBits *)&reg)->d = d;
    GX_FIFO_U8(0x61);
    GX_FIFO_U32(reg);
    gx->tevColorOp[stage] = reg;
    gx->bpSentNot = 0;
}

asm void GXSetTevIndirect(void)
{
    nofralloc
    lwz r10, __GXData
    slwi r0, r3, 2
    cmpwi r4, 0x1
    add r9, r10, r0
    lwz r11, 0x180(r9)
    rlwimi r11, r4, 18, 13, 13
    bgt lbl_GXSetTevIndirect_00000148
    rlwimi r11, r6, 20, 10, 11
    rlwimi r11, r5, 16, 14, 15
    b lbl_GXSetTevIndirect_00000150
lbl_GXSetTevIndirect_00000148:
    rlwimi r11, r4, 19, 10, 11
    oris r11, r11, 0x3
lbl_GXSetTevIndirect_00000150:
    lis r3, 0xcc01
    li r0, 0x61
    stb r0, -0x8000(r3)
    rlwimi r11, r7, 19, 12, 12
    rlwimi r11, r8, 22, 8, 9
    li r0, 0x0
    stw r11, -0x8000(r3)
    stw r11, 0x180(r9)
    sth r0, 0x2(r10)
    blr
}

asm void GXSetTevIndTile(void)
{
    nofralloc
    lwz r10, __GXData
    slwi r0, r3, 2
    cmpwi r4, 0x1
    add r9, r10, r0
    lwz r11, 0x1c0(r9)
    rlwimi r11, r4, 18, 13, 13
    bgt lbl_GXSetTevIndTile_000001A8
    rlwimi r11, r6, 20, 10, 11
    rlwimi r11, r5, 16, 14, 15
    b lbl_GXSetTevIndTile_000001B0
lbl_GXSetTevIndTile_000001A8:
    rlwimi r11, r4, 19, 10, 11
    oris r11, r11, 0x3
lbl_GXSetTevIndTile_000001B0:
    lis r3, 0xcc01
    li r0, 0x61
    stb r0, -0x8000(r3)
    rlwimi r11, r7, 19, 12, 12
    rlwimi r11, r8, 22, 8, 9
    li r0, 0x0
    stw r11, -0x8000(r3)
    stw r11, 0x1c0(r9)
    sth r0, 0x2(r10)
    blr
}

asm void fn_80617520(void)
{
    nofralloc
    lwz r8, 0x0(r4)
    slwi r3, r3, 1
    lis r4, 0xcc01
    li r5, 0x61
    stb r5, -0x8000(r4)
    addi r0, r3, 0xe0
    slwi r7, r0, 24
    rlwimi r7, r8, 8, 24, 31
    addi r0, r3, 0xe1
    rlwimi r7, r8, 12, 12, 19
    stw r7, -0x8000(r4)
    slwi r6, r0, 24
    lwz r3, __GXData
    stb r5, -0x8000(r4)
    rlwimi r6, r8, 24, 24, 31
    rlwimi r6, r8, 28, 12, 19
    li r0, 0x0
    stw r6, -0x8000(r4)
    stb r5, -0x8000(r4)
    stw r6, -0x8000(r4)
    stb r5, -0x8000(r4)
    stw r6, -0x8000(r4)
    sth r0, 0x2(r3)
    blr
}

asm void fn_80617580(void)
{
    nofralloc
    lwz r8, 0x0(r4)
    slwi r6, r3, 1
    lwz r9, 0x4(r4)
    lis r5, 0xcc01
    li r4, 0x61
    addi r0, r6, 0xe0
    stb r4, -0x8000(r5)
    slwi r7, r0, 24
    rlwimi r7, r8, 16, 21, 31
    addi r6, r6, 0xe1
    rlwimi r7, r9, 12, 9, 19
    stw r7, -0x8000(r5)
    slwi r6, r6, 24
    lwz r3, __GXData
    stb r4, -0x8000(r5)
    rlwimi r6, r9, 16, 21, 31
    rlwimi r6, r8, 12, 9, 19
    li r0, 0x0
    stw r6, -0x8000(r5)
    stb r4, -0x8000(r5)
    stw r6, -0x8000(r5)
    stb r4, -0x8000(r5)
    stw r6, -0x8000(r5)
    sth r0, 0x2(r3)
    blr
}

asm void GXSetIndTexMatrix(void)
{
    nofralloc
    lwz r9, 0x0(r4)
    slwi r3, r3, 1
    lis r4, 0xcc01
    li r5, 0x61
    stb r5, -0x8000(r4)
    addi r0, r3, 0xe0
    li r7, 0x8
    slwi r8, r0, 24
    addi r0, r3, 0xe1
    rlwimi r8, r9, 8, 24, 31
    lwz r3, __GXData
    rlwimi r8, r9, 12, 12, 19
    slwi r6, r0, 24
    rlwimi r8, r7, 20, 8, 11
    stw r8, -0x8000(r4)
    rlwimi r6, r9, 24, 24, 31
    li r0, 0x0
    rlwimi r6, r9, 28, 12, 19
    stb r5, -0x8000(r4)
    rlwimi r6, r7, 20, 8, 11
    stw r6, -0x8000(r4)
    sth r0, 0x2(r3)
    blr
}
