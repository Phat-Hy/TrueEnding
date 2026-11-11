/* =============================================================================================
 * 5c.46 AP-FB (BATCH 1): `src/game_drv_gx_vertex_cache.c`'s fn_805E09A0 - a ONE-INSTRUCTION setter.
 *
 * 12 PPC bytes, two instructions, leaf, calls nothing. It exists in the 184 because a call site in
 * the tree reaches it; the body is a global publish and nothing more.
 *
 * Two readings:
 *   1. `src/game_drv_gx_vertex_cache.c`:
 *          lis r4, lbl_807CA2D8@ha / stw r3, lbl_807CA2D8@l(r4) / blr
 *   2. the chunk, `chunk_0375_text1_805E01C0.c` `label_805E09A0`:
 *          gpr[4] = (u32)(s32)(-32643) << 16 ; gpr[4] += (u32)(s32)(-23848) ;
 *          mem_write32(ctx, gpr[4], gpr[3])
 *      - and -32643 << 16 == 0x807D0000, -23848 == 0xFFFFA2D8, so the effective address is
 *      0x807CA2D8, i.e. `-32643 << 16` alone is NOT the address: the pair has to be added, which
 *      is why the port takes the SYMBOL's address rather than copying the two immediates.
 *
 * The store is a GUEST word, so it goes through `tls_be32_st` (big-endian), and the symbol is a
 * `lbl_<ADDR>` name so `tools/port_defsym.py` places it with no derivation.
 * ============================================================================================= */

#include "tls_guest_api.h"
#include "tls_be.h"

/* ---------------------------------------------------------------------------------------------
 * void fn_805E09A0(u32 value)
 *
 *   805E09A0: lis     r4, lbl_807CA2D8@ha
 *   805E09A4: stw     r3, lbl_807CA2D8@l(r4)     -> *(u32 *)0x807CA2D8 = value
 *   805E09A8: blr
 * ------------------------------------------------------------------------------------------- */
void fn_805E09A0(u32 value) {
    u8* r4 = (u8*)&lbl_807CA2D8;                    /* lis/addi lbl_807CA2D8@ha/@l */
    tls_be32_st(r4 + 0x00, value);                  /* stw r3, 0(r4)               */
}
