/* =============================================================================================
 * 5c.46 AP-FB (BATCH 1): `src/game_boss_cocoon_shockwave.c`'s atn_LoadHandle_constructor and
 * atn_LoadHandle_getData - the smallest complete PAIR in the queue (24 + 28 PPC bytes).
 *
 * They are the LoadHandle wrapper's construction and accessor: the constructor plants a vtable
 * ADDRESS and a null payload, and the accessor walks one indirection and returns a field or 0.
 *
 * Two readings:
 *   1. the two `asm` blocks in `src/game_boss_cocoon_shockwave.c`,
 *   2. the SAME instructions re-derived from the image, because THESE TWO ARE THE BATCH'S
 *      ADDRESS-RESOLUTION COUNTER-EXAMPLE and the brief asked for it to be stated rather than
 *      papered over: `atn_LoadHandle_constructor` has no `fn_<ADDR>` name, so its address comes
 *      from the decomp rebuild's ELF symtab (`build/SLSEXJ/main.elf`, 0x804727C4) - and 0x804727C4
 *      is NOT its retail body. `label_804727C4` exists in `chunk_0283_text1_804701C0.c` and the
 *      code there is `lfs f0, 12(r19) / fmuls f7, f28, f1 / stfs f0, 128(r1)`, i.e. another
 *      function entirely. So for these two the SECOND reading is the RETAIL IMAGE at the address
 *      the ELF gives, not the chunk: `tools/port_code_price.py`'s "21 land on a retail chunk
 *      label" is a statement about the 21 it CHECKED, and this pair shows the check is not a
 *      closure. What the image does say is enough, because both bodies are 3 and 5 instructions
 *      with no operand-order ambiguity: the constructor stores a 32-bit ADDRESS then a literal 0,
 *      and the accessor is a load / compare / branch / load.
 *
 * A `lis`/`addi` pair that produces an ADDRESS is a value, not a load, so the constructor stores
 * `(u32)(uintptr_t)&lbl_8078FD70`. That keeps the vtable in the DATA layer, where
 * `tools/port_defsym.py` places it by name - which is also the honest reading: the retail word is
 * a relocated address, and the port's relocation is the symbol's.
 * ============================================================================================= */

#include "tls_guest_api.h"
#include "tls_be.h"

/* ---------------------------------------------------------------------------------------------
 * void atn_LoadHandle_constructor(LoadHandle* self)
 *
 *   lis     r4, lbl_8078FD70@ha
 *   li      r0, 0x0
 *   addi    r4, r4, lbl_8078FD70@l
 *   stw     r4, 0x0(r3)          self->[0x00] = &vtable
 *   stw     r0, 0x4(r3)          self->[0x04] = 0
 *   blr
 * ------------------------------------------------------------------------------------------- */
void atn_LoadHandle_constructor(void* obj) {
    u8* r3 = (u8*)obj;
    u32 r4 = (u32)(uintptr_t)&lbl_8078FD70;         /* lis/addi lbl_8078FD70@ha/@l */
    u32 r0 = 0u;                                    /* li r0, 0x0                  */

    tls_be32_st(r3 + 0x0, r4);                      /* stw r4, 0x0(r3)             */
    tls_be32_st(r3 + 0x4, r0);                      /* stw r0, 0x4(r3)             */
}

/* ---------------------------------------------------------------------------------------------
 * u32 atn_LoadHandle_getData(const LoadHandle* self)
 *
 *   lwz     r3, 0x4(r3)          r3 = self->p
 *   cmpwi   r3, 0x0
 *   beq     -> li r3, 0 ; blr
 *   lwz     r3, 0x48(r3)         r3 = p->[0x48]
 *   blr
 * ------------------------------------------------------------------------------------------- */
u32 atn_LoadHandle_getData(const void* obj) {
    const u8* r3 = (const u8*)obj;
    u32 r3v;

    r3v = tls_be32_ld(r3 + 0x4);                    /* lwz r3, 0x4(r3)             */
    if (r3v == 0u)                                  /* cmpwi r3, 0x0 ; beq ...     */
        return 0u;                                  /* li r3, 0x0                  */
    return tls_be32_ld((const u8*)(uintptr_t)r3v + 0x48);   /* lwz r3, 0x48(r3)    */
}
