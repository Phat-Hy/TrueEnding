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

void tls_native_fn_800E0D70(CPUState* cpu, u32 obj) {
    const u32 state = mem_read32(cpu, obj + 0x124u);   /* lwz r4, 0x124(r3) */
    u32 pos;
    u32 text;
    u32 addr;
    u8  c;

    mem_write32(cpu, obj + 0x128u, 0u);                /* li r0, 0x0; stw r0, 0x128(r3) */

    if ((u32)(state - 2u) <= 1u)                       /* subi r0,r4,2; cmplwi r0,1; ble */
        goto L_5B0;
    if (state == 1u)                                   /* cmpwi r4, 0x1; beq */
        goto L_508;
    if (state == 4u)                                   /* cmpwi r4, 0x4; beq */
        goto L_564;
    goto L_5C0;

L_508:                                                 /* inside a tag: stop after '>' */
    for (;;) {
        pos = mem_read32(cpu, obj + 0x08u);            /* lwz r4, 0x8(r3) */
        if (!(pos < mem_read32(cpu, obj + 0x04u)))     /* cmplw r4,r0; blt */
            goto L_5C0;
        addr = mem_read32(cpu, obj + 0x00u) + pos;     /* lbzux r5, r4, r0  -> addr */
        c = mem_read8(cpu, addr);                      /*                     and byte */
        if ((s8)c == 0x3E) {                           /* extsb; cmpwi 0x3e */
            pos = mem_read32(cpu, obj + 0x08u);
            mem_write32(cpu, obj + 0x08u, pos + 1u);
            goto L_5C0;
        }
        if ((s8)c == 0x2F && mem_read8(cpu, addr + 1u) == 0x3Eu) {   /* '/' then '>' */
            pos = mem_read32(cpu, obj + 0x08u);
            mem_write32(cpu, obj + 0x128u, 1u);        /* li r0,0x1; stw 0x128(r3) */
            mem_write32(cpu, obj + 0x08u, pos + 2u);
            goto L_5C0;
        }
        if (c >= 0x80u) {                              /* cmplwi r5, 0x80; blt */
            pos = mem_read32(cpu, obj + 0x08u);
            mem_write32(cpu, obj + 0x08u, pos + 1u);
        }
        pos = mem_read32(cpu, obj + 0x08u);
        mem_write32(cpu, obj + 0x08u, pos + 1u);
    }

L_564:                                                 /* inside <!-- -->: stop after '>' */
    for (;;) {
        pos = mem_read32(cpu, obj + 0x08u);            /* lwz r5, 0x8(r3) */
        if (!(pos < mem_read32(cpu, obj + 0x04u)))     /* cmplw r5,r0; blt */
            goto L_5C0;
        c = mem_read8(cpu, mem_read32(cpu, obj + 0x00u) + pos);   /* lbzx r4, r4, r5 */
        if ((s8)c == 0x3E) {                           /* extsb; cmpwi 0x3e */
            pos = mem_read32(cpu, obj + 0x08u);
            mem_write32(cpu, obj + 0x08u, pos + 1u);
            goto L_5C0;
        }
        if (c >= 0x80u) {                              /* cmplwi r4, 0x80; blt */
            pos = mem_read32(cpu, obj + 0x08u);
            mem_write32(cpu, obj + 0x08u, pos + 1u);
        }
        pos = mem_read32(cpu, obj + 0x08u);
        mem_write32(cpu, obj + 0x08u, pos + 1u);
    }

L_5B0:                                                 /* between tags: stop ON '<' */
    for (;;) {
        pos = mem_read32(cpu, obj + 0x08u);            /* lwz r5, 0x8(r3) */
        if (!(pos < mem_read32(cpu, obj + 0x04u)))     /* cmplw r5,r0; blt */
            goto L_5C0;
        c = mem_read8(cpu, mem_read32(cpu, obj + 0x00u) + pos);   /* lbzx r4, r4, r5 */
        if ((s8)c == 0x3C)                             /* extsb; cmpwi 0x3c; beq */
            goto L_5C0;
        if (c >= 0x80u) {                              /* cmplwi r4, 0x80; blt */
            pos = mem_read32(cpu, obj + 0x08u);
            mem_write32(cpu, obj + 0x08u, pos + 1u);
        }
        pos = mem_read32(cpu, obj + 0x08u);
        mem_write32(cpu, obj + 0x08u, pos + 1u);
    }

L_5C0:
    if (mem_read32(cpu, obj + 0x128u) != 0u) {         /* lwz r0,0x128(r3); cmpwi; beq */
        mem_write32(cpu, obj + 0x124u, 2u);            /* li r0,0x2; stw r0,0x124(r3) */
        return;
    }

    pos  = mem_read32(cpu, obj + 0x08u);               /* lwz r5, 0x8(r3) */
    text = mem_read32(cpu, obj + 0x00u);               /* lwz r4, 0x0(r3) */
    c    = mem_read8(cpu, text + pos);                 /* lbzx r0, r4, r5 (unchecked) */
    if ((s8)c == 0x3C) {                               /* extsb; cmpwi 0x3c; bne */
        addr = text + pos;                             /* add r4, r5, r4 */
        if (((s8)mem_read8(cpu, addr + 1u)) == 0x2F) { /* lbz; extsb; cmpwi 0x2f */
            mem_write32(cpu, obj + 0x124u, 2u);        /* </ : li r4,0x2 */
            mem_write32(cpu, obj + 0x08u, pos + 2u);   /* addi r0, r5, 0x2 */
            return;
        }
        if (((s8)mem_read8(cpu, addr + 1u)) == 0x2D &&  /* cmpwi 0x2d */
            mem_read8(cpu, addr + 2u) == 0x2Du) {       /* lbz 0x2(r4); cmpwi 0x2d */
            mem_write32(cpu, obj + 0x124u, 4u);        /* <!-- : li r4,0x4 */
            mem_write32(cpu, obj + 0x08u, pos + 3u);   /* addi r0, r5, 0x3 */
            return;
        }
        mem_write32(cpu, obj + 0x124u, 1u);            /* <tag : li r0,0x1 */
        mem_write32(cpu, obj + 0x08u, pos + 1u);
        return;
    }

    if (mem_read32(cpu, obj + 0x124u) == 1u) {         /* lwz r0,0x124(r3); cmpwi 0x1 */
        mem_write32(cpu, obj + 0x124u, 3u);            /* li r0,0x3 */
        return;
    }
    mem_write32(cpu, obj + 0x124u, 0u);                /* li r0,0x0 */
}
