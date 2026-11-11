/* Port of talk_parseDialogueTokens (0x8005B8F8, 180 B, game_talk.c) - advances a dialogue-text cursor
 * to the end of the current run of characters, stepping over doubled quotes, and returns 1 when a CR
 * was reached before the end of the buffer.
 *   ASM: src/game_talk.c:700
 *
 * WHAT IT DOES, read off the assembly. The context (r3) is:
 *
 *     +0x04  u16* text        (UTF-16)
 *     +0x08  s32  length      number of u16 units
 *     +0x0C  s32  pos         cursor, read and incremented
 *
 *     in_quotes = 0;                              li r6, 0
 *     for (;;) {                                  cmpw r5, r0; blt (unsigned cmplw)
 *         pos = ctx->pos; len = ctx->length;
 *         if (!((u32)pos < (u32)len)) break;
 *         c = ctx->text[pos];                     lhzx / lhzux
 *         if (in_quotes) {
 *             if (c == '""') {                     0x22 twice = an escaped quote
 *                 if (ctx->text[pos+1] == 0x22) { ctx->pos = pos + 1; }  (then pos++ below)
 *                 else in_quotes = 0;
 *             }
 *         } else if (c == 0x22) {
 *             in_quotes = 1;
 *         } else if (c == 0x0D) {                 CR of a CRLF
 *             newpos = pos + 2;  ctx->pos = newpos;
 *             return (len > newpos);              see the shift trick below
 *         }
 *         ctx->pos = ctx->pos + 1;
 *     }
 *     return 0;                                   li r3, 0
 *
 * THE RETURN VALUE IS COMPUTED WITH A BIT TRICK, not a comparison: `xor r0, len, newpos; cntlzw;
 * slw; srwi 31` shifts len left by the index of the highest bit where it differs from newpos, so bit
 * 31 is exactly "len > newpos" for unsigned values. Reproduced as the same three operations, using
 * the runner's own `slw` semantics (emitter.c: `sh = b & 0x3F; sh > 31 ? 0 : a << sh`, so the equal
 * case - cntlzw(0) == 32 - yields 0 rather than len's sign bit).
 *
 * Only r3 is an input: r6 (`in_quotes`) is `li r6, 0` before any read and r5 is re-read from the
 * context on every pass, so the row takes one argument.
 *
 * The two stores are ordinary MEM1 word stores; there is no call, no MMIO and no floating point.
 */
// PORT-ROW: 0x8005B8F8  tls_native_fn_8005B8F8  u32  u32
#include "cpu/cpu.h"
#include "tls_native_cr.h"

/* The runner's slw: a shift count of 32 or more produces 0 (emitter.c: PPC_OP_SLW). */
static u32 tls_slw(u32 value, u32 sh) {
    sh &= 0x3Fu;
    return sh > 31u ? 0u : (value << sh);
}

/* The runner's cntlzw: 0 -> 32, else the number of leading zero bits (emitter.c: PPC_OP_CNTLZW). */
static u32 tls_cntlzw(u32 v) {
    u32 n = 0u;
    while (n < 32u && ((v & (0x80000000u >> n)) == 0u))
        n++;
    return n;
}

u32 tls_native_fn_8005B8F8(CPUState* cpu, u32 ctx) {
    u32 in_quotes = 0u;                                        /* li r6, 0x0 */

    for (;;) {
        const u32 pos   = mem_read32(cpu, ctx + 0x0Cu);        /* lwz r5, 0xc(r3) */
        const u32 len   = mem_read32(cpu, ctx + 0x08u);        /* lwz r0, 0x8(r3) */
        const u32 text  = mem_read32(cpu, ctx + 0x04u);        /* lwz r4, 0x4(r3) */

        tls_cr0_u32(cpu, pos, len);                           /* cmplw r5, r0; blt */
        if (!(pos < len))
            break;

        tls_cr0_s32(cpu, (s32)in_quotes, 0);                  /* cmpwi r6, 0 */
        if (in_quotes != 0u) {
            /* lwz r4,0x4(r3); slwi r0,r5,1; lhzux r0, r4, r0 -> r4 = &text[pos] */
            const u16 c = mem_read16(cpu, text + pos * 2u);
            tls_cr0_u32(cpu, c, 0x22u);                       /* cmplwi r0, 0x22   */
            if (c == 0x22u) {
                const u16 c2 = mem_read16(cpu, text + pos * 2u + 2u);
                tls_cr0_u32(cpu, c2, 0x22u);               /* cmplwi r0, 0x22   */
                if (c2 == 0x22u) {
                    /* doubled quote: skip one extra unit (the store below adds the second) */
                    mem_write32(cpu, ctx + 0x0Cu,
                                mem_read32(cpu, ctx + 0x0Cu) + 1u);
                } else {
                    in_quotes = 0u;                            /* lbl_8DC: li r6, 0 */
                }
            }
        } else {
            const u16 c = mem_read16(cpu, text + pos * 2u);    /* lhzx r0, r4, r0   */
            tls_cr0_u32(cpu, c, 0x22u);                       /* cmplwi r0, 0x22   */
            if (c == 0x22u) {
                in_quotes = 1u;                                /* li r6, 0x1        */
            } else if ((tls_cr0_u32(cpu, c, 0x0Du), (c == 0x0Du))) {   /* cmplwi r0, 0xd */
                const u32 cur = mem_read32(cpu, ctx + 0x0Cu);  /* lwz r5, 0xc(r3)   */
                const u32 newpos = cur + 2u;                   /* addi r0, r5, 0x2  */
                mem_write32(cpu, ctx + 0x0Cu, newpos);         /* stw r0, 0xc(r3)   */
                /* xor r0,len,newpos; cntlzw; slw; srwi r3,r0,31 -> (len > newpos) */
                return (tls_slw(len, tls_cntlzw(len ^ newpos))) >> 31;
            }
        }

        /* lbl_92C: ctx->pos = ctx->pos + 1 */
        mem_write32(cpu, ctx + 0x0Cu, mem_read32(cpu, ctx + 0x0Cu) + 1u);
    }

    return 0u;                                                 /* li r3, 0x0 */
}
