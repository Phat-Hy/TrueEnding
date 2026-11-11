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

/* =============================================================================================
 * 5c.46 AP-FF (BATCH 4): THE COCOON-SHOCKWAVE UNIT'S REMAINING QUEUE ENTRIES, and its LoadHandle
 * wrapper completed - `atn_LoadHandle_getName` (28 B), `shockwave_freeEmitter` (68 B) and the
 * reference-counted destructor it calls, `fn_804730E4` (32 B). **128 PPC bytes, three bodies, and
 * `port_chain.py` reads zero symbols outside them** - the cheapest closed closure left in the queue
 * (handover AP-FE section 8).
 *
 * The two retail addresses are the RETARGETED ones `tools/port_bytes.py` derived (`atn_LoadHandle_getName`
 * ELF 0x80472868 -> retail **0x80473F18**, `shockwave_freeEmitter` ELF 0x804728D8 -> retail
 * **0x80473F88**), and the retail text at both addresses matches the `asm` block instruction for
 * instruction - which is the fourth time a RETARGET has been confirmed by reading the function it
 * landed on.
 *
 * THE r13 CROSS-CHECK CAME FREE AGAIN. `fn_804730E4`'s `asm` block writes `lwz r3, lbl_8087F518`
 * (an ABSOLUTE load of 0x8087F518) while the retail instruction is `lwz r3, -25000(r13)` - and
 * `_SDA_BASE_` (0x808856C0, derived in AP-FA from the image) minus 25000 IS 0x8087F518. So the SDA
 * pair is now cross-checked by a fourth function it was not derived from.
 * ============================================================================================= */

/* ---------------------------------------------------------------------------------------------
 * const char* atn_LoadHandle_getName(const void* handle)   -- 28 PPC bytes, retail 0x80473F18
 *
 *   lwz   r3, 0x4(r3)          r3 = handle->p
 *   cmpwi r3, 0x0
 *   beq   -> li r3, 0 ; blr
 *   addi  r3, r3, 0x6          return p + 6      (the NAME sits 6 bytes into the payload)
 *   blr
 *
 * The return is a GUEST POINTER, and the port declares it as one (`const char *`) because that is
 * what the tree's own call site does - `game_map.c:89  return atn_LoadHandle_getName((u8 *)p + 0x164);`
 * behind `extern const char *atn_LoadHandle_getName(const void *handle);`. It is 4 bytes on the
 * guest and a host pointer here only because MEM1 is mapped at its guest address (the precondition
 * `port/include/tls_be.h` states), which is the same contract PSMTXMultVec's arguments use.
 * ------------------------------------------------------------------------------------------- */
const char* atn_LoadHandle_getName(const void* handle) {
    u32 r3 = tls_be32_ld((const u8*)handle + 0x4u);   /* lwz  r3, 0x4(r3)   */
    if (r3 == 0u)                                     /* cmpwi r3, 0x0      */
        return (const char*)0;                        /* li   r3, 0x0       */
    return (const char*)(uintptr_t)(r3 + 0x6u);       /* addi r3, r3, 0x6   */
}

/* ---------------------------------------------------------------------------------------------
 * void fn_804730E4(void* obj)                        -- 32 PPC bytes, retail 0x804730E4
 *
 *   lwz    r0, 0x4c(r3)        the reference count
 *   addic. r0, r0, -1          decrement and RECORD (CR0)
 *   stw    r0, 0x4c(r3)
 *   bnelr                      not zero -> return
 *   lwz    r3, lbl_8087F518    the manager pointer (r13 - 25000 in the retail text)
 *   li     r0, 0x1
 *   stw    r0, 0x3edc(r3)      the "one was destroyed" flag
 *   blr
 *
 * `addic.` sets CR0 AND the XER carry; only CR0 is read (`bnelr`), so the carry is not modelled -
 * stated because it is the one thing in this body the port does not reproduce, and nothing can
 * observe it here.
 * ------------------------------------------------------------------------------------------- */
void fn_804730E4(void* objp) {
    u8* r3 = (u8*)objp;
    u32 r0 = tls_be32_ld(r3 + 0x4cu);                 /* lwz    r0, 0x4c(r3) */
    r0 -= 1u;                                         /* addic. r0, r0, -1   */
    tls_be32_st(r3 + 0x4cu, r0);                      /* stw    r0, 0x4c(r3) */
    if (r0 != 0u)                                     /* bnelr               */
        return;
    r3 = (u8*)(uintptr_t)tls_be32_ld(&lbl_8087F518);  /* lwz    r3, lbl_8087F518 */
    r0 = 1u;                                          /* li     r0, 0x1      */
    tls_be32_st(r3 + 0x3edcu, r0);                    /* stw    r0, 0x3edc(r3) */
}

/* ---------------------------------------------------------------------------------------------
 * void shockwave_freeEmitter(void* handle)           -- 68 PPC bytes, retail 0x80473F88
 *
 *   lwz  r0, 0x4(r3)
 *   cmpwi r0, 0x0 ; beq done
 *   mr   r3, r0 ; bl fn_804730E4      (release the payload)
 *   li   r0, 0x0 ; stw r0, 0x4(r3)    (and clear the handle's pointer)
 * done: blr
 * ------------------------------------------------------------------------------------------- */
void shockwave_freeEmitter(void* handlep) {
    u8* r31 = (u8*)handlep;                           /* or   r31, r3, r3    */
    u32 r0 = tls_be32_ld(r31 + 0x4u);                 /* lwz  r0, 0x4(r3)    */
    if (r0 == 0u)                                     /* cmpwi r0, 0x0       */
        return;                                       /* beq                 */
    fn_804730E4((void*)(uintptr_t)r0);                /* mr r3,r0 ; bl       */
    tls_be32_st(r31 + 0x4u, 0u);                      /* li r0,0 ; stw       */
}
