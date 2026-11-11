/* =============================================================================================
 * 5c.46 AP-FB (BATCH 1): `src/game_drv_audio_mix.c`'s two audio-state getters, fn_805B6934 (f32)
 * and fn_805B6958 (u32).
 *
 * 36 PPC bytes each, 7-8 instructions, leaf, call nothing. They are a PAIR and are transliterated
 * together because they are the SAME SHAPE with a different field: test the word at 0xa0 of the
 * state block, and either read a field or return a constant. Keeping them adjacent is what makes
 * the one difference - `lfs` versus `lwz` - visible.
 *
 * Two readings:
 *   1. `src/game_drv_audio_mix.c` (the two `asm` blocks),
 *   2. the chunk, `chunk_0364_text1_805B41C0.c` `label_805B6934` / `label_805B6958`:
 *          gpr[3] = (u32)(s32)(-32643) << 16  == 0x807D0000
 *          gpr[3] += (u32)(s32)(-25952)       == 0xFFFF9AA0  ->  0x807C9AA0
 *          lwz r0, 160(r3) / cmpwi r0, 0 / bc 12, 2 (beq) / lfs|lwz ...
 *      - 160 == 0xa0, so the test is `g[0xa0] == 0` in SIGNED terms (`cmpwi`), and 0x4c / 0x50 are
 *      the two payload fields.
 *
 * `lfs f1, D(r3)` writes BOTH halves of the register (fpr[1] and ps1[1]) and the f32 return reads
 * the even one, so the port carries a `tls_ps` across the store and hands it to `tls_ps_f32` -
 * the chunk's own `fpr[d] = ps1[d] = extend_f32_bits` shape, not a `(f32)` cast of a load.
 * ============================================================================================= */

#include "tls_guest_api.h"
#include "tls_ps.h"
#include "tls_be.h"

/* `lfs fN, D(rA)` - the chunk's `dolrecomp_f32_from_bits(mem_read32(ea))` into both halves. */
static tls_ps tls_lfs_exact_bm(const void* ea) {
    tls_ps r;
    r.ps0 = r.ps1 = tls_ps_from_bits(tls_be32_ld(ea));
    return r;
}

/* ---------------------------------------------------------------------------------------------
 * f32 fn_805B6934(void)
 *
 *   805B6934: lis     r3, lbl_807C9AA0@ha
 *   805B6938: addi    r3, r3, lbl_807C9AA0@l
 *   805B693C: lwz     r0, 0xa0(r3)
 *   805B6940: cmpwi   r0, 0
 *   805B6944: beq     -> 805B6950
 *   805B6948: lfs     f1, 0x4c(r3)
 *   805B694C: blr
 *   805B6950: lfs     f1, lbl_808883DC      (0.0)
 *   805B6954: blr
 * ------------------------------------------------------------------------------------------- */
f32 fn_805B6934(void) {
    const u8* r3 = (const u8*)&lbl_807C9AA0;            /* lis/addi lbl_807C9AA0@ha/@l */
    u32 r0 = tls_be32_ld(r3 + 0xa0);                    /* lwz r0, 0xa0(r3)            */
    tls_ps f1;

    if ((s32)r0 == 0) {                                 /* cmpwi r0, 0 ; beq ...       */
        f1 = tls_lfs_exact_bm(&lbl_808883DC);           /* lfs f1, lbl_808883DC        */
        return tls_ps_f32(f1);
    }
    f1 = tls_lfs_exact_bm(r3 + 0x4c);                   /* lfs f1, 0x4c(r3)            */
    return tls_ps_f32(f1);
}

/* ---------------------------------------------------------------------------------------------
 * u32 fn_805B6958(void)
 *
 *   805B6958: lis     r3, lbl_807C9AA0@ha
 *   805B6958+: addi   r3, r3, lbl_807C9AA0@l
 *             lwz     r0, 0xa0(r3)
 *             cmpwi   r0, 0
 *             beq     -> 805B6968
 *             lwz     r3, 0x50(r3)
 *             blr
 *   805B6968: li      r3, 0
 *             blr
 * ------------------------------------------------------------------------------------------- */
u32 fn_805B6958(void) {
    const u8* r3 = (const u8*)&lbl_807C9AA0;            /* lis/addi lbl_807C9AA0@ha/@l  */
    u32 r0 = tls_be32_ld(r3 + 0xa0);                    /* lwz r0, 0xa0(r3)             */

    if ((s32)r0 == 0)                                   /* cmpwi r0, 0 ; beq ...        */
        return 0u;                                      /* li r3, 0                     */
    return tls_be32_ld(r3 + 0x50);                      /* lwz r3, 0x50(r3)             */
}
