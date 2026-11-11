/* Port of fn_800E0D70 (0x800E0D70, 532 B, game_particle.c) - one step of the XML-ish tag scanner that
 * drives a particle emitter file: it looks at the byte at obj->pos and moves the cursor and the scanner
 * state to the next interesting byte ('<', '>').
 *   ASM: src/game_particle.c:404
 *
 * STATE (word fields of r3):
 *
 *     +0x00  u8* text      buffer (the file image)
 *     +0x04  u32 len       byte length
 *     +0x08  u32 pos       cursor, always read and written through memory
 *     +0x124 s32 state     the mode; this function both switches on it and rewrites it
 *     +0x128 u32 flag      set to 0 here; set to 1 when "/>" is crossed inside a tag
 *
 *     state = obj->state;  obj->flag = 0;
 *     if (state == 2 || state == 3) goto L_5B0;   -- cmplwi state-2, 1 -> ble
 *     if (state == 1) goto L_508;
 *     if (state == 4) goto L_564;
 *     goto L_5C0;
 *
 *   L_508  (state 1, inside a tag) loop while pos < len:
 *              c = text[pos];
 *              if ((s8)c == '>')  { pos += 1; goto L_5C0; }
 *              if ((s8)c == '/' && text[pos+1] == '>') { flag = 1; pos += 2; goto L_5C0; }
 *              if (c >= 0x80) pos += 1;      -- a multi-byte UTF-8 lead byte counts double
 *              pos += 1;
 *   L_564  (state 4, inside <!-- -->) loop while pos < len:
 *              c = text[pos];
 *              if ((s8)c == '>') { pos += 1; goto L_5C0; }
 *              if (c >= 0x80) pos += 1;
 *              pos += 1;
 *   L_5B0  (states 2,3, between tags) loop while pos < len:
 *              c = text[pos];
 *              if ((s8)c == '<') goto L_5C0;      -- NOTE: stops ON the '<', no advance
 *              if (c >= 0x80) pos += 1;
 *              pos += 1;
 *
 *   L_5C0:  if (flag != 0) { state = 2; return; }
 *           c = text[pos];                       -- read UNCONDITIONALLY, may be text[len]
 *           if ((s8)c != '<') {
 *               state = (state == 1) ? 3 : 0;
 *               return;
 *           }
 *           switch ((s8)text[pos+1]) {
 *           case '/':  state = 2; pos += 2; return;                 -- </
 *           case '-':  if (text[pos+2] == '-') { state = 4; pos += 3; return; }  -- <!--
 *           default:   state = 1; pos += 1; return;                -- <tag
 *           }
 *
 * The `cmpwi` against the sign-extended byte (0x3E, 0x2F, 0x3C, 0x2D) and the `cmplwi` against 0x80
 * test the same byte differently, so both forms are kept: (s8)c == 0x3E for the character compares and
 * c >= 0x80u for the UTF-8 lead-byte test. Every `pos` update is a read-modify-write of obj->pos (the
 * original reloads it each time), which is why the body reads it back instead of keeping a local - that
 * also keeps the store values identical.
 *
 * The read at L_5C0 is NOT bounds-checked by the original: when pos == len it reads text[len], one byte
 * past the compare. Reproduced as written (the same byte the recompiled code would read).
 *
 * Two dead instructions are dropped: the `b L_5C0` at 0x800E0D80 is followed by an unreachable
 * `b L_508`, and `b L_5C0` at 0x800E0D704 is followed by an unreachable `b L_564`.
 *
 * No call, no MMIO, no FP: 1 argument (r3), r3 is never written -> void.
 */
// PORT-ROW: 0x800E0D70  tls_native_fn_800E0D70  void  u32
#include "cpu/cpu.h"
#include "tls_native_cr.h"

void tls_native_fn_800E0D70(CPUState* cpu, u32 obj) {
    const u32 state = mem_read32(cpu, obj + 0x124u);   /* lwz r4, 0x124(r3) */
    u32 pos;
    u32 text;
    u32 addr;
    u8  c;

    mem_write32(cpu, obj + 0x128u, 0u);                /* li r0, 0x0; stw r0, 0x128(r3) */

    tls_cr0_u32(cpu, state - 2u, 1u);                   /* subi r0,r4,2; cmplwi r0,1 */
    if ((u32)(state - 2u) <= 1u)
        goto L_5B0;
    tls_cr0_s32(cpu, (s32)state, 1);                    /* cmpwi r4, 0x1; beq */
    if (state == 1u)
        goto L_508;
    tls_cr0_s32(cpu, (s32)state, 4);                    /* cmpwi r4, 0x4; beq */
    if (state == 4u)
        goto L_564;
    goto L_5C0;

L_508:                                                 /* inside a tag: stop after '>' */
    for (;;) {
        pos = mem_read32(cpu, obj + 0x08u);            /* lwz r4, 0x8(r3) */
        const u32 len = mem_read32(cpu, obj + 0x04u);
        tls_cr0_u32(cpu, pos, len);                     /* cmplw r4,r0; blt */
        if (!(pos < len))
            goto L_5C0;
        addr = mem_read32(cpu, obj + 0x00u) + pos;     /* lbzux r5, r4, r0  -> addr */
        c = mem_read8(cpu, addr);                      /*                     and byte */
        tls_cr0_s32(cpu, (s32)(s8)c, 0x3E);             /* extsb; cmpwi 0x3e */
        if ((s8)c == 0x3E) {
            pos = mem_read32(cpu, obj + 0x08u);
            mem_write32(cpu, obj + 0x08u, pos + 1u);
            goto L_5C0;
        }
        {
            const u32 c1 = mem_read8(cpu, addr + 1u);
            int isend = 0;
            tls_cr0_s32(cpu, (s32)(s8)c, 0x2F);              /* extsb; cmpwi 0x2f */
            if ((s8)c == 0x2F) {
                tls_cr0_s32(cpu, (s32)c1, 0x3E);             /* cmpwi 0x3e */
                isend = (c1 == 0x3Eu);
            }
            if (isend) {
            pos = mem_read32(cpu, obj + 0x08u);
            mem_write32(cpu, obj + 0x128u, 1u);        /* li r0,0x1; stw 0x128(r3) */
            mem_write32(cpu, obj + 0x08u, pos + 2u);
            goto L_5C0;
        }
        }
        tls_cr0_u32(cpu, c, 0x80u);                    /* cmplwi r5, 0x80; blt */
        if (c >= 0x80u) {
            pos = mem_read32(cpu, obj + 0x08u);
            mem_write32(cpu, obj + 0x08u, pos + 1u);
        }
        pos = mem_read32(cpu, obj + 0x08u);
        mem_write32(cpu, obj + 0x08u, pos + 1u);
    }

L_564:                                                 /* inside <!-- -->: stop after '>' */
    for (;;) {
        pos = mem_read32(cpu, obj + 0x08u);            /* lwz r5, 0x8(r3) */
        const u32 len = mem_read32(cpu, obj + 0x04u);
        tls_cr0_u32(cpu, pos, len);                     /* cmplw r5,r0; blt */
        if (!(pos < len))
            goto L_5C0;
        c = mem_read8(cpu, mem_read32(cpu, obj + 0x00u) + pos);   /* lbzx r4, r4, r5 */
        tls_cr0_s32(cpu, (s32)(s8)c, 0x3E);             /* extsb; cmpwi 0x3e */
        if ((s8)c == 0x3E) {
            pos = mem_read32(cpu, obj + 0x08u);
            mem_write32(cpu, obj + 0x08u, pos + 1u);
            goto L_5C0;
        }
        tls_cr0_u32(cpu, c, 0x80u);                    /* cmplwi r4, 0x80; blt */
        if (c >= 0x80u) {
            pos = mem_read32(cpu, obj + 0x08u);
            mem_write32(cpu, obj + 0x08u, pos + 1u);
        }
        pos = mem_read32(cpu, obj + 0x08u);
        mem_write32(cpu, obj + 0x08u, pos + 1u);
    }

L_5B0:                                                 /* between tags: stop ON '<' */
    for (;;) {
        pos = mem_read32(cpu, obj + 0x08u);            /* lwz r5, 0x8(r3) */
        const u32 len = mem_read32(cpu, obj + 0x04u);
        tls_cr0_u32(cpu, pos, len);                     /* cmplw r5,r0; blt */
        if (!(pos < len))
            goto L_5C0;
        c = mem_read8(cpu, mem_read32(cpu, obj + 0x00u) + pos);   /* lbzx r4, r4, r5 */
        tls_cr0_s32(cpu, (s32)(s8)c, 0x3C);            /* extsb; cmpwi 0x3c; beq */
        if ((s8)c == 0x3C)
            goto L_5C0;
        tls_cr0_u32(cpu, c, 0x80u);                    /* cmplwi r4, 0x80; blt */
        if (c >= 0x80u) {
            pos = mem_read32(cpu, obj + 0x08u);
            mem_write32(cpu, obj + 0x08u, pos + 1u);
        }
        pos = mem_read32(cpu, obj + 0x08u);
        mem_write32(cpu, obj + 0x08u, pos + 1u);
    }

L_5C0:
    {
        const u32 flag = mem_read32(cpu, obj + 0x128u);
        tls_cr0_s32(cpu, (s32)flag, 0);                /* cmpwi r0, 0 */
        if (flag != 0u) {
        mem_write32(cpu, obj + 0x124u, 2u);            /* li r0,0x2; stw r0,0x124(r3) */
        return;
    }
    }

    pos  = mem_read32(cpu, obj + 0x08u);               /* lwz r5, 0x8(r3) */
    text = mem_read32(cpu, obj + 0x00u);               /* lwz r4, 0x0(r3) */
    c    = mem_read8(cpu, text + pos);                 /* lbzx r0, r4, r5 (unchecked) */
    tls_cr0_s32(cpu, (s32)(s8)c, 0x3C);               /* extsb; cmpwi 0x3c; bne */
    if ((s8)c == 0x3C) {
        addr = text + pos;                             /* add r4, r5, r4 */
        const u32 b1 = mem_read8(cpu, addr + 1u);       /* lbz 0x1(r4) */
        tls_cr0_s32(cpu, (s32)(s8)b1, 0x2F);           /* extsb; cmpwi 0x2f */
        if ((s8)b1 == 0x2F) {
            mem_write32(cpu, obj + 0x124u, 2u);        /* </ : li r4,0x2 */
            mem_write32(cpu, obj + 0x08u, pos + 2u);   /* addi r0, r5, 0x2 */
            return;
        }
        const u32 d2 = mem_read8(cpu, addr + 2u);      /* lbz 0x2(r4) */
        int iscmt = 0;
        tls_cr0_s32(cpu, (s32)(s8)b1, 0x2D);           /* cmpwi 0x2d */
        if ((s8)b1 == 0x2D) {
            tls_cr0_s32(cpu, (s32)d2, 0x2D);           /* cmpwi 0x2d */
            iscmt = (d2 == 0x2Du);
        }
        if (iscmt) {
            mem_write32(cpu, obj + 0x124u, 4u);        /* <!-- : li r4,0x4 */
            mem_write32(cpu, obj + 0x08u, pos + 3u);   /* addi r0, r5, 0x3 */
            return;
        }
        mem_write32(cpu, obj + 0x124u, 1u);            /* <tag : li r0,0x1 */
        mem_write32(cpu, obj + 0x08u, pos + 1u);
        return;
    }

    {
        const u32 state2 = mem_read32(cpu, obj + 0x124u);
        tls_cr0_s32(cpu, (s32)state2, 1);              /* cmpwi r0, 0x1 */
        if (state2 == 1u) {
        mem_write32(cpu, obj + 0x124u, 3u);            /* li r0,0x3 */
        return;
        }
    }
    mem_write32(cpu, obj + 0x124u, 0u);                /* li r0,0x0 */
}
