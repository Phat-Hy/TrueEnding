/* Port of cmpr_encodeTexture (0x80069288, 468 B, game_boss.c) - the named test for THE
 * STORE-CARRYING IN-BLOCK CALL (AP-CR §5, NEXT_SESSION_TRACK_B item 2). One whole-function `pc`
 * row; the two encoders it calls are BOTH in its own chunk, so both are in-block calls made by the
 * body itself, and both write the finished CMPR block through the destination pointer.
 *
 *   frame 16; save lr; r8/r7/r6 = src[0..2]; seed the two staged triples frame[8..10] =
 *   frame[12..14] = src[0..2]; r9 = src+4; r0 = 0; then 15 iterations of
 *        min into frame[12..14] and max into frame[8..10] from the four bytes at r9 (r,g,b,alpha),
 *        r0 |= (alpha < 0x7F)            <- "this block is not opaque"
 *   pack  min/max as RGB565 (r>>3)<<11 | (g>>2)<<5 | (b>>3);
 *   if (minpack > maxpack) { exchange the packs AND the two staged triples in the frame }
 *   else if ((minpack & 0xFFFF) == (maxpack & 0xFFFF)) r0 = 1;
 *   if (r0 != 0)  cmpr_encodeBlock (0x80069060)  else  fn_80068DB0
 *        with r3 = pack0, r4 = pack1, r5 = &frame[12], r6 = &frame[8], r7 = src, r8 = dst
 *   epilogue.
 *
 * WHY THIS ROW IS THE MEASUREMENT. `cmpr_encodeBlock` stores 8 bytes per call (a 32-byte block of
 * four 8-byte rows) through r8, and the row runs 129 750 times in the gate's 3 520 frames. The
 * journal is armed across the whole native body, so those stores are captured, compared byte for
 * byte against the original's and rolled back - the assertion AP-CR could only state by
 * construction. Unlike fn_8007A36C/fn_8007A41C, **both call sites are unconditional** (one on each
 * side of `cmpwi r0,0`), so `[NativeInline]` cannot stay at its old count: a zero there now means
 * the instrument is broken, not the data.
 *
 * THE BYTES. `lbz`/`stb` are the whole of the loop, so every access is mem_read8/mem_write8 - a
 * `(u8)mem_read32` here would read the wrong byte of the big-endian word (the AP-CT §3 bug).
 * The two staged triples live in the caller's own frame (dead memory w.r.t. the store comparison)
 * but they are LIVE arguments to the callee (r5/r6 point at them), so they are written to guest
 * memory exactly as the reference does, not kept in C locals.
 *
 * THE PACKING is `rlwinm`/`rlwimi` with partial masks, which are shifts and masks (AP-CS §3): the
 * emitter's own masks are 0x0000F800 / 0x000007E0 / 0x0000001F, i.e. (r>>3)<<11, (g>>2)<<5,
 * (b>>3). Written as those shifts rather than through a rotate helper because the masks do not
 * span the word - the rotate would agree here, but the mask is what the code means.
 */
// PORT-ROW: 0x80069288  tls_native_fn_80069288  pc  u32,u32
#include "cpu/cpu.h"
#include "tls_native_cr.h"
#include "tls_native_decls.h"          /* tls_native_guest_call */

u32 tls_native_fn_80069288(CPUState* cpu, u32 src, u32 dst) {
    const u32 entry_sp = cpu->gpr[1];
    const u32 frame = entry_sp - 16u;
    mem_write32(cpu, frame, entry_sp);                  /* stwu r1,-16(r1) */
    cpu->gpr[1] = frame;

    u32 r8 = mem_read8(cpu, src + 0u);                   /* lbz r8,0(r3) */
    u32 r5 = 15u;                                        /* li r5,15 */
    mem_write32(cpu, frame + 20u, cpu->lr);              /* mflr r0; stw r0,20(r1) */
    u32 r9 = src + 4u;                                   /* addi r9,r3,4 */
    u32 r7 = mem_read8(cpu, src + 1u);                   /* lbz r7,1(r3) */
    u32 r0 = 0u;                                         /* li r0,0 */
    u32 r6 = mem_read8(cpu, src + 2u);                   /* lbz r6,2(r3) */
    mem_write8(cpu, frame + 12u, (u8)r8);                /* stb r8,12(r1) */
    mem_write8(cpu, frame + 13u, (u8)r7);                /* stb r7,13(r1) */
    mem_write8(cpu, frame + 14u, (u8)r6);                /* stb r6,14(r1) */
    mem_write8(cpu, frame + 8u, (u8)r8);                 /* stb r8,8(r1) */
    mem_write8(cpu, frame + 9u, (u8)r7);                 /* stb r7,9(r1) */
    mem_write8(cpu, frame + 10u, (u8)r6);                /* stb r6,10(r1) */

    /* mtctr r5 ; ... ; bdnz  -- 15 rows of four bytes, 12 at a time. The loop suspends in the
     * recompiled code; a native body runs it straight through, and the row's charge is the
     * oracle's own guard, which counts every one of those suspensions (AP-CR §3). */
    for (u32 iter = 0; iter < 15u; iter++) {
        r7 = mem_read8(cpu, frame + 12u);                /* lbz r7,12(r1) */
        r5 = mem_read8(cpu, r9 + 0u);                    /* lbz r5,0(r9) */
        tls_cr0_u32(cpu, r5, r7);                       /* cmplw r5, r7 */
        if (r5 < r7) r7 = r5;
        r6 = mem_read8(cpu, frame + 13u);                /* lbz r6,13(r1) */
        r5 = mem_read8(cpu, r9 + 1u);                    /* lbz r5,1(r9) */
        mem_write8(cpu, frame + 12u, (u8)r7);            /* stb r7,12(r1) */
        tls_cr0_u32(cpu, r5, r6);                       /* cmplw r5, r6 */
        if (r5 < r6) r6 = r5;
        r7 = mem_read8(cpu, frame + 14u);                /* lbz r7,14(r1) */
        r5 = mem_read8(cpu, r9 + 2u);                    /* lbz r5,2(r9) */
        mem_write8(cpu, frame + 13u, (u8)r6);            /* stb r6,13(r1) */
        tls_cr0_u32(cpu, r5, r7);                       /* cmplw r5, r7 */
        if (r5 < r7) r7 = r5;
        r8 = mem_read8(cpu, frame + 8u);                 /* lbz r8,8(r1) */
        r5 = mem_read8(cpu, r9 + 0u);                    /* lbz r5,0(r9) */
        mem_write8(cpu, frame + 14u, (u8)r7);            /* stb r7,14(r1) */
        tls_cr0_u32(cpu, r5, r8);                       /* cmplw r5, r8 */
        if (r5 > r8) r8 = r5;
        r6 = mem_read8(cpu, frame + 9u);                 /* lbz r6,9(r1) */
        r5 = mem_read8(cpu, r9 + 1u);                    /* lbz r5,1(r9) */
        mem_write8(cpu, frame + 8u, (u8)r8);             /* stb r8,8(r1) */
        tls_cr0_u32(cpu, r5, r6);                       /* cmplw r5, r6 */
        if (r5 > r6) r6 = r5;
        r7 = mem_read8(cpu, frame + 10u);                /* lbz r7,10(r1) */
        r5 = mem_read8(cpu, r9 + 2u);                    /* lbz r5,2(r9) */
        mem_write8(cpu, frame + 9u, (u8)r6);             /* stb r6,9(r1) */
        tls_cr0_u32(cpu, r5, r7);                       /* cmplw r5, r7 */
        if (r5 > r7) r7 = r5;

        /* 0x80069354: r0 |= (r0 != 0) || (alpha < 0x7F) */
        const u32 r0_old = r0;
        mem_write8(cpu, frame + 10u, (u8)r7);            /* stb r7,10(r1) */
        r0 = 0u;                                         /* li r0,0 */
        tls_cr0_s32(cpu, (s32)r0_old, 0);               /* cmpwi r0, 0 */
        if (r0_old != 0u) {
            r0 = 1u;                                     /* bc 4,2 -> li r0,1 */
        } else {
            r5 = mem_read8(cpu, r9 + 3u);                /* lbz r5,3(r9) */
            tls_cr0_u32(cpu, r5, 0x7Fu);                /* cmplwi r5, 0x7F */
            if (r5 < 0x7Fu) r0 = 1u;
        }
        r9 += 4u;                                        /* addi r9,r9,4 */
    }

    /* RGB565 of the staged triples: min from frame[12..14], max from frame[8..10]. */
    u32 pack_min = ((u32)(mem_read8(cpu, frame + 12u) >> 3) & 0x1Fu) << 11;   /* rlwinm r8,r6,8,16,20 */
    u32 pack_max = ((u32)(mem_read8(cpu, frame + 8u) >> 3) & 0x1Fu) << 11;    /* rlwinm r12,r5,8,16,20 */
    pack_min |= ((u32)(mem_read8(cpu, frame + 13u) >> 2) & 0x3Fu) << 5;       /* rlwimi r8,r6,3,21,26 */
    pack_max |= ((u32)(mem_read8(cpu, frame + 9u) >> 2) & 0x3Fu) << 5;
    pack_min |= ((u32)mem_read8(cpu, frame + 14u) >> 3) & 0x1Fu;              /* rlwimi r8,r7,29,27,31 */
    pack_max |= ((u32)mem_read8(cpu, frame + 10u) >> 3) & 0x1Fu;

    u32 r11 = pack_min;                                  /* or r11,r8,r8 */
    u32 r12 = pack_max;
    tls_cr0_u32(cpu, pack_min, pack_max);             /* cmplw r8, r12 */
    if (pack_min > pack_max) {
        r11 = pack_max;                                  /* or r11,r12,r12 */
        r12 = pack_min;                                  /* or r12,r8,r8 */
        /* Exchange the two staged triples: the c0 triple and the c1 triple go with the packs. */
        const u32 a = mem_read8(cpu, frame + 12u);       /* r9 */
        const u32 b = mem_read8(cpu, frame + 8u);        /* r7 */
        const u32 c = mem_read8(cpu, frame + 13u);       /* r8 */
        const u32 d = mem_read8(cpu, frame + 9u);        /* r6 */
        const u32 e = mem_read8(cpu, frame + 14u);       /* r10 */
        const u32 f = mem_read8(cpu, frame + 10u);       /* r5 */
        mem_write8(cpu, frame + 12u, (u8)b);             /* stb r7,12(r1) */
        mem_write8(cpu, frame + 13u, (u8)d);             /* stb r6,13(r1) */
        mem_write8(cpu, frame + 14u, (u8)f);             /* stb r5,14(r1) */
        mem_write8(cpu, frame + 8u, (u8)a);              /* stb r9,8(r1) */
        mem_write8(cpu, frame + 9u, (u8)c);              /* stb r8,9(r1) */
        mem_write8(cpu, frame + 10u, (u8)e);             /* stb r10,10(r1) */
    } else {
        /* 0x800693F4: the two packs agree in their low half -> take the alpha encoder. */
        tls_cr0_u32(cpu, pack_min & 0xFFFFu, pack_max & 0xFFFFu);   /* cmplw r6, r5 */
        if ((pack_min & 0xFFFFu) == (pack_max & 0xFFFFu)) r0 = 1u;
    }

    cpu->gpr[7] = src;                                   /* or r7,r3,r3 */
    cpu->gpr[8] = dst;                                   /* or r8,r4,r4 */
    cpu->gpr[3] = r11 & 0xFFFFu;                         /* rlwinm r3,r11,0,16,31 */
    cpu->gpr[4] = r12 & 0xFFFFu;                         /* rlwinm r4,r12,0,16,31 */
    cpu->gpr[5] = frame + 12u;                           /* addi r5,r1,12 */
    cpu->gpr[6] = frame + 8u;                            /* addi r6,r1,8 */
    cpu->gpr[0] = r0;
    cpu->gpr[9] = r9;
    cpu->gpr[11] = r11;
    cpu->gpr[12] = r12;

    tls_cr0_s32(cpu, (s32)r0, 0);                       /* cmpwi r0, 0 */
    if (r0 != 0u) {
        /* 80069428: bl 0x80069060 - in the SAME chunk: the original's block ran it here. */
        tls_native_guest_call(cpu, 0x80069060u);
    } else {
        /* 80069448: bl 0x80068DB0 - also in-chunk. */
        tls_native_guest_call(cpu, 0x80068DB0u);
    }

    /* 0x8006944C: lwz r0,20(r1); mtlr r0; addi r1,r1,16; blr */
    cpu->lr = mem_read32(cpu, frame + 20u);
    cpu->gpr[1] = frame + 16u;
    return cpu->lr;
}
