/* =============================================================================================
 * 5c.46 AP-FG (BATCH 5): THE DESTRUCTOR'S CLOSURE - the queue's single internal fan-in point,
 * and the only batch left in the 173 that unblocks anything.
 *
 * AP-FD priced `dtor_80084684` (120 B) at **5 bodies / 2 744 PPC bytes + 6 symbols outside `src`**
 * and refused it. This file lands all five, in one unit because they are one closure:
 *
 *   d0  dtor_80084684        120 B  game_field.c        the singleton's lazy constructor/destructor
 *   d1  fn_80082970          344 B  game_dungeon.c      the field-context constructor
 *   d2  fn_80082CAC         1536 B  game_dungeon.c      the arena slicer (5 arenas + 2 vtables)
 *   d3  fn_80084EE8           72 B  game_field.c        "hand this arena a block of that size"
 *   d4  fn_8022AB18          672 B  game_res_texture.c  the block allocator the arenas sub-allocate
 *
 * **1 336 instructions, five bodies, and a sixth body the closure pricer could not see** - see
 * "THE SIXTH BODY" below, which is this batch's sharpest finding.
 *
 * THE TWO READINGS, and they agree instruction for instruction except where this file says so:
 *
 *   1. the five `asm` blocks in `src/` (game_field.c:443 and :1058, game_dungeon.c:873 and :1110,
 *      game_res_texture.c:56);
 *   2. the RETAL text, via the new `tools/port_retail.py` one command per body:
 *        python tools/port_retail.py 0x80084684 120 --follow   dtor_80084684
 *        python tools/port_retail.py 0x80082970 344            fn_80082970
 *        python tools/port_retail.py 0x80082CAC 1536           fn_80082CAC
 *        python tools/port_retail.py 0x80084EE8 72  --follow   fn_80084EE8
 *        python tools/port_retail.py 0x8022AB18 672 --follow   fn_8022AB18
 *
 * THREE CROSS-CHECKS CAME FREE, and they are worth recording because each one pins a different
 * derivation this project has made:
 *
 *   (a) THE SDA PAIR, a fifth time. Every `lbl_<ADDR>` in these bodies that the assembler encoded as
 *       an ABSOLUTE load is an `r13`-relative load in the retail text:
 *         dtor_80084684  lbz  r0, lbl_8087EF08        -> lbz  r0, -26552(r13)
 *         stb  r0, lbl_8087EF08                       -> stb  r0, -26552(r13)
 *       and `_SDA_BASE_` (0x808856C0, derived in AP-FA) minus 26552 IS 0x8087EF08.
 *   (b) `__register_global_object` IS 0x80695420: the retail's third `bl` in dtor_80084684 is
 *       `bl 0x80695420`, and `build/symbols.map` line 16170 names that address. The `asm` block's
 *       symbolic `bl` and the retail's numeric one agree.
 *   (c) `dungeon_destroyContext` IS 0x80082BE0, derived from the `lis`/`addi` PAIR the body builds
 *       (lis -32760 = 0x80080000, addi 11232 = 0x2BE0) - and it is in NO symbol table: not
 *       `build/symbols.map`, not the ELF symtab the other tools fall back to. Trap (B) says an
 *       address that is not in the symbol's NAME is not cross-checked; this one is not in a TABLE
 *       either, so the retail text is its only source, exactly as `town_updateInteractionPoints`
 *       (0x80083AD4) was in AP-FC.
 *
 * =============================================================================================
 * THE ARENA MODEL: A BOOT PARAMETER, AND THE TREE'S OWN FOUR GETTERS - not a new transcription.
 *
 * AP-FD left this as one of the three decisions this batch owes, phrased as "transcribe the getters
 * or read the boot info block, then say which". Measured, the answer is NEITHER, because the getters
 * ALREADY EXIST AND ALREADY COMPILE:
 *
 *     src/OSArena.c is not in `port/exclude.txt`, and `nm build/port_be/OSArena.o` reads
 *         T OSGetMEM1ArenaHi   T OSGetMEM1ArenaLo   T OSGetMEM2ArenaHi   T OSGetMEM2ArenaLo
 *         T OSAllocFromMEM1ArenaLo   T OSSetArenaHi   ...
 *
 * So the port CALLS THE TREE'S FOUR BODIES - no second implementation, no duplicate symbol - and the
 * only thing the code layer has to say about them is what they RETURN and WHEN. That is the decision:
 *
 *   THE FOUR VALUES ARE BOOT PARAMETERS, the same class as `_stack_addr` and the SDA pair.
 *   `OSArena.c` initialises them `s_mem2ArenaHi = 0`, `__OSArenaLo = s_mem2ArenaLo = (void *)-1`,
 *   and NOTHING IN THE RETAIL TREE ASSIGNS THE MEM2 PAIR AT ALL - a census over the units in `src/` finds
 *   **zero `bl OSSetMEM2Arena*` sites** (the 12 `bl OSSetArena*` sites are `__OSLaunchMenu`, the
 *   frame-fault printer `fn_805F3430` and the reboot path). So the retail's MEM2 span is
 *   `0 - 0xFFFFFFFF = 1`, not 64 MiB, and `fn_80082CAC` takes its SMALL branch on real hardware.
 *   The MEM1 pair is read from the boot info block by the OS init path, which is Phase 1 item (d);
 *   `tls_boot_state.arena_lo/arena_hi` already carries the derived 0x8089B3C0 / 0x81700000 and
 *   `tls_boot_apply_arena()` publishes all four into `OSArena.c`'s statics before any body runs.
 *
 * **WHAT THAT COSTS, STATED RATHER THAN DISCOVERED.** A call to `fn_80082CAC` before that publish
 * computes a span of 1 (MEM2) and a span of 1 (MEM1, `0 - 0xFFFFFFFF`), and would hand five
 * degenerate arenas to the field context. It would not crash - it would look like success. So the
 * precondition is NAMED here and enforced by the harnesses: every path that reaches `fn_80082CAC`
 * calls `tls_boot_apply_arena()` first. `port/code/code_probe.c` and `port/code/code_test.c` both
 * do, and `port/platform/boot_test.c` checks the four statics read back what was published.
 *
 * THE LARGE BRANCH IS STILL TRANSCRIBED, and the case generator drives BOTH branches by setting a
 * synthetic MEM2 pair - because the body is the specification, and a body whose dead branch is
 * absent is a body whose dead branch is unmeasured. It is dead on retail for the reason above, and
 * that reason is a NUMBER (0 `bl OSSetMEM2Arena*`), not a guess.
 *
 * =============================================================================================
 * THE SIXTH BODY: `dungeon_destroyContext`, AND WHY `port_chain.py` DID NOT SEE IT.
 *
 * `dtor_80084684` builds the ADDRESS of `dungeon_destroyContext` with a `lis`/`addi` pair and passes
 * it to `__register_global_object`. There is no `bl` to it anywhere in the tree, so a closure walker
 * that follows CALL edges (as `port_chain.py` does, from AP-FD onward) cannot see it: it is a
 * POINTER, not a call. That is AP-FD's trap (a) - "a callee that only an `asm` body calls is
 * invisible to a link-based graph" - arriving one level further out: **a callee whose ADDRESS is
 * TAKEN is invisible to a CALL-based graph.** `port_chain.py` now follows `<name>@ha`/`@l` pairs for
 * exactly this reason and prints them as `ADDRESS-TAKEN` edges.
 *
 * DECIDED, WITH ITS PRICE: `dungeon_destroyContext` is NOT transliterated this batch. It is 0xCC
 * bytes and it calls `fn_80084E78` five times, which calls `fn_8022ADB8` - a further two bodies that
 * are in neither the 173 nor this closure. The port defines it as a **named fatal** instead
 * (`tls_platform_halt`), because the port has NO CRT EXIT PATH: `__register_global_object` appends
 * the pair to `__global_destructor_chain`, and the only thing that walks that chain is
 * `__destroy_global_chain`, which runs at `exit()`. Nothing in the port calls it. If a future boot
 * path does, the halt names the body rather than silently doing nothing - the same decision the
 * layer already takes for `OSLoadContext`'s `rfi`, an enabled FP exception, and an unbound
 * `tls_guest_call`.
 *
 * =============================================================================================
 * `__register_global_object` IS A HOST-POINTER STRUCT WRITTEN THROUGH A 12-BYTE GUEST BLOCK.
 *
 * The tree defines it in `src/global_destructor_chain.c`, which compiles - so the port COULD call it.
 * It must not:
 *
 *     typedef struct { void* next; void* destructor; void* object; } DestructorChain;
 *
 * is **24 bytes on x86-64 and 12 on the guest** (`struct DestructorChain*` is a 4-byte guest pointer,
 * three times). The guest block `lbl_807C7090` is **0xC bytes** per `build/symbols.map`, and it sits
 * IMMEDIATELY BELOW the field-context singleton: 0x807C7090 + 12 = **0x807C709C = `lbl_807C709C`**.
 * The host build's `chain->destructor` store at offset 8 lands on 0x807C7098..0x807C709F, i.e. the
 * first FOUR BYTES OF THE CONTEXT the same function just initialised, and `chain->object` takes the
 * next eight. Measured sizes, not inferred: 12 vs 24, and the two symbols are adjacent.
 *
 * So the port transcribes it with the GUEST layout (`tls_register_global_object` below), which is
 * AP-FD's trap (f) - "an OS struct compiled with host pointers is not the guest's layout" - in its
 * destructive form. The tree's version stays defined (nothing else calls it) and the port does not
 * reference it.
 * ============================================================================================= */

#include "tls_platform.h"        /* tls_platform_halt, and `memset` with a u32 count via types.h */
#include "tls_guest_api.h"       /* the ONE prototype table */
#include "tls_guest_call.h"      /* AP-FD: the guest indirect call (the two `bctrl`s in fn_80082CAC) */
#include "tls_be.h"

#define GADR(x) ((const void*)(uintptr_t)(x))

/* ---------------------------------------------------------------------------------------------
 * THE PAD CALCULATION `fn_8022AB18` USES FOUR TIMES, as its own function because it reads as
 * nonsense inline and gets it wrong twice otherwise.
 *
 *   a = (x + 8) & 7 ; z = (a == 0) ; pad = z ? 0 : ((8 - a) & 7)
 *
 * The retail spells it `clrlwi / cntlzw / extrwi / subfic / neg / clrlwi / andc`: `cntlzw`
 * distinguishes "already aligned" (a == 0, cntlzw = 32, bit 26 set) from every other value
 * (cntlzw 29..31, bit 26 clear), so `neg` turns the test into a mask and `andc` zeroes the pad
 * instead of producing 8. A plain `(8 - a) & 7` is WRONG for a == 0 - it pads by 8.
 * ------------------------------------------------------------------------------------------- */
static u32 tls_dungeon_pad8(u32 x) {
    u32 a = (x + 8u) & 7u;
    u32 z = (u32)(__cntlzw(a) & 0x20u) >> 5;     /* cntlzw + extrwi r3, r0, 1, 26 */
    u32 pad = (8u - a) & 7u;                     /* subfic + clrlwi              */
    return (u32)(pad & ~(0u - z));               /* neg + andc                   */
}

/* ---------------------------------------------------------------------------------------------
 * void tls_register_global_object(void* object, void* destructor, u8* chain)
 *
 * A TRANSCRIPTION of `src/global_destructor_chain.c`'s `__register_global_object`, with the guest's
 * THREE 4-BYTE POINTERS instead of the host's three 8-byte ones (see the header). Returns `object`,
 * as the original does.
 * ------------------------------------------------------------------------------------------- */
static u8* s_tls_destructor_chain;               /* the port's chain head; nothing walks it */

static void* tls_register_global_object(void* object, void* destructor, u8* chain) {
    u32 o = (u32)(uintptr_t)object;
    u32 d = (u32)(uintptr_t)destructor;

    tls_be32_st(chain + 0x0u, (u32)(uintptr_t)s_tls_destructor_chain);  /* chain->next       */
    tls_be32_st(chain + 0x4u, d);                                      /* chain->destructor */
    tls_be32_st(chain + 0x8u, o);                                      /* chain->object     */
    s_tls_destructor_chain = chain;
    return object;
}

/* ---------------------------------------------------------------------------------------------
 * `dungeon_destroyContext`'s GUEST ADDRESS, derived from the `lis`/`addi` PAIR `dtor_80084684`
 * builds and confirmed by the retail text's `addi r4, r4, 11232` over `lis r4, -32760`:
 *     0x80080000 + 0x2BE0 = **0x80082BE0**
 * It is in NO symbol table - `build/symbols.map` has no entry, and neither does the rebuild's ELF
 * symtab - so this pair is its only source, exactly as it was for `town_updateInteractionPoints`.
 *
 * WHY THIS CONSTANT AND NOT `&dungeon_destroyContext`. The chain node's `destructor` field is a
 * FOUR-BYTE GUEST POINTER, and the port's `dungeon_destroyContext` has no guest address at all -
 * taking the host function's address and storing it in a guest word would be AP-EY's pass-3 defect
 * with a 64-bit value in a 32-bit field, and it would make the node's contents differ from the
 * retail's for no behavioural reason. The field therefore holds the GUEST address, which is a
 * BINDING TARGET like every other guest function pointer this layer stores; a chain walker (which
 * the port does not have) would resolve it through `tls_guest_call`, and the stub below is what it
 * would find. `code_test.c` binds the two together and asserts the field reads 0x80082BE0.
 * ------------------------------------------------------------------------------------------- */
#define TLS_ADDR_DESTROY_CONTEXT 0x80082BE0u

/* ---------------------------------------------------------------------------------------------
 * u32 fn_8022ADB8(void* arena)   -- 28 PPC bytes, 7 instructions, src/game_res_texture.c:234
 *                                   retail 0x8022ADB8
 *
 *   addi r3, r3, 0x1b8          r3 = arena + 0x1b8
 *   b    -> cmpwi r3, 0
 *   loop: lwz r3, 0x8(r3)       follow the +8 link
 *         cmpwi r3, 0 ; bne loop
 *   li r3, 0 ; blr
 *
 * A FREE-LIST WALK: `fn_8022AB18`'s payload carries a chain head at +0x1b8, and this walks it to
 * its end and returns 0. Note the chain is followed from `payload + 0x1b8` itself, not from the word
 * stored there - the first link is `*(payload + 0x1c0)`, which `fn_8022AB18`'s `memset` leaves at
 * zero. That is why the walk on a freshly allocated block terminates after one step, and why the
 * case generator's poisoned payloads cannot make it run away.
 * ------------------------------------------------------------------------------------------- */
u32 fn_8022ADB8(void* arenap) {
    u32 r3 = (u32)(uintptr_t)arenap + 0x1b8u;          /* addi r3, r3, 0x1b8   @0x8022ADB8 */
    while (r3 != 0u) {                                 /* cmpwi r3, 0 ; bne    @0x8022ADC4 */
        r3 = tls_be32_ld((const u8*)(uintptr_t)(r3 + 0x8u));   /* lwz r3, 0x8(r3) @0x8022ADC0 */
    }
    return 0u;                                         /* li r3, 0             @0x8022ADCC */
}

/* ---------------------------------------------------------------------------------------------
 * void* fn_80084E78(void* ctx, void* flag)   -- 112 PPC bytes, 28 instructions
 *                                               src/game_field.c:1023, retail 0x80084E78
 *
 * RELEASE ONE FIELD CONTEXT: reset its vtable, free its arena's chain, and - only when `flag` is
 * POSITIVE - recurse into `dtor_80084684`:
 *
 *   if (ctx == 0) return 0;                    cmpwi r3,0 ; beq
 *   r0 = ctx[+0x14]                            lwz r0, 0x14(r3)      the arena payload
 *   ctx[+0x0] = &lbl_807785D8                  stw r4, 0(r3)         the vtable reset
 *   if (r0 != 0) fn_8022ADB8(r0)               bl 0x8022ADB8
 *   if ((s32)flag > 0) dtor_80084684(ctx)      cmpwi r31,0 ; blt -> skip
 *   return ctx                                 mr r3, r30
 *
 * **THE SIGN OF `flag` IS THE WHOLE API.** `dungeon_destroyContext` passes `li r4, -1`, i.e. a
 * SIGNED -1, so the `ble` skips the recursion; a caller passing 0 or a positive value gets different
 * behaviour. `(s32)` is therefore part of the transliteration and not a style choice.
 * ------------------------------------------------------------------------------------------- */
void* fn_80084E78(void* ctxp, void* flagp) {
    u8* r30 = (u8*)ctxp;                               /* or   r30, r3, r3     @0x80084E94 */
    u32 r31 = (u32)(uintptr_t)flagp;                   /* or   r31, r4, r4     @0x80084E8C */
    u32 r0;

    if (r30 == 0u)                                     /* cmpwi r3, 0 ; beq    @0x80084E98 */
        return (void*)0;
    r0 = tls_be32_ld(r30 + 0x14u);                      /* lwz r0, 0x14(r3)    @0x80084E9C */
    tls_be32_st(r30 + 0x0u, (u32)(uintptr_t)&lbl_807785D8);   /* stw r4, 0(r3) @0x80084EA8 */
    if (r0 != 0u)                                      /* cmpwi r0, 0 ; beq   @0x80084EB0 */
        fn_8022ADB8((void*)(uintptr_t)r0);             /* bl fn_8022ADB8      @0x80084EB8 */
    if ((s32)r31 > 0)                                  /* cmpwi r31,0 ; bgt   @0x80084EC0 */
        dtor_80084684((void*)(uintptr_t)r30);          /* bl dtor_80084684    @0x80084EC8 */
    return (void*)(uintptr_t)r30;                      /* mr r3, r30          @0x80084ECC */
}

/* ---------------------------------------------------------------------------------------------
 * void dungeon_destroyContext(void* self, void* flag)  -- 204 PPC bytes, 51 instructions
 *                                    RETAIL 0x80082BE0, src/game_dungeon.c:1052
 *
 * The field-context singleton's CHAIN DESTRUCTOR, registered by `__register_global_object` in
 * `dtor_80084684`/`dungeon_destroyContext` itself and run by `__destroy_global_chain` at exit:
 *
 *   if (self == 0) return;                                       cmpwi r3,0 ; beq
 *   fn_80084E78(self + 0x198, -1);                               the five field contexts,
 *   fn_80084E78(self + 0x180, -1);                               in DESCENDING offset order
 *   fn_80084E78(self + 0x168, -1);                               (0x198, 0x180, 0x168, 0x150, 0x138)
 *   fn_80084E78(self + 0x150, -1);
 *   fn_80084E78(self + 0x138, -1);
 *   if ((s32)flag <= 0) return;                                  cmpwi r31,0 ; ble
 *   if ((s8)lbl_8087EF08 == 0) { re-run the constructor, re-register, set the flag }
 *   town_updateInteractionPoints(&lbl_807C709C, self);
 *
 * IT IS `dtor_80084684` PLUS THE FIVE RELEASES, and the difference is worth stating because the two
 * are otherwise identical: `dtor_80084684` never releases the field contexts, and this one releases
 * them and only then (with a positive flag) does the guard-and-dispatch the destructor does. The
 * release order is DESCENDING here, where `fn_80082CAC` hands them out ASCENDING - a re-derivation
 * that assumed one order for both would be silently wrong in one of them.
 *
 * LANDED IN AP-FH. AP-FG left it a named fatal with its price measured at 2 bodies / 140 bytes; the
 * three bodies together are 344 PPC bytes, and the price was right.
 * ------------------------------------------------------------------------------------------- */
void dungeon_destroyContext(void* selfp, void* flagp) {
    u8* r30 = (u8*)selfp;                              /* or   r30, r3, r3     @0x80082BFC */
    u32 r31 = (u32)(uintptr_t)flagp;                   /* or   r31, r4, r4     @0x80082BF4 */
    u8* flag = (u8*)&lbl_8087EF08;
    u8* ctx = (u8*)&lbl_807C709C;

    if (r30 == 0u)                                     /* cmpwi r3, 0 ; beq    @0x80082C00 */
        return;
    fn_80084E78(r30 + 0x198u, (void*)(uintptr_t)0xFFFFFFFFu);   /* li r4,-1 ; bl @0x80082C0C */
    fn_80084E78(r30 + 0x180u, (void*)(uintptr_t)0xFFFFFFFFu);   /* @0x80082C18 */
    fn_80084E78(r30 + 0x168u, (void*)(uintptr_t)0xFFFFFFFFu);   /* @0x80082C24 */
    fn_80084E78(r30 + 0x150u, (void*)(uintptr_t)0xFFFFFFFFu);   /* @0x80082C30 */
    fn_80084E78(r30 + 0x138u, (void*)(uintptr_t)0xFFFFFFFFu);   /* @0x80082C3C */
    if ((s32)r31 <= 0)                                 /* cmpwi r31,0 ; ble    @0x80082C44 */
        return;
    if ((s8)(*flag) == 0) {                            /* lbz ; extsb. ; bne   @0x80082C50 */
        fn_80082970((void*)(uintptr_t)ctx);            /* bl fn_80082970       @0x80082C5C */
        tls_register_global_object((void*)(uintptr_t)ctx,
                                   (void*)(uintptr_t)TLS_ADDR_DESTROY_CONTEXT,
                                   (u8*)&lbl_807C7090);          /* bl @0x80082C74 */
        *flag = 1u;                                    /* li r0,1 ; stb        @0x80082C7C */
    }
    town_updateInteractionPoints((void*)(uintptr_t)ctx,
                                 (void*)(uintptr_t)r30);   /* bl fn_80083AD4   @0x80082C8C */
}

/* ---------------------------------------------------------------------------------------------
 * void* fn_8022AB18(void* ptr, u32 size, u32 arg3)   -- 672 PPC bytes, 168 instructions
 *                                                     src/game_res_texture.c:56, retail 0x8022AB18
 *
 * A BLOCK ALLOCATOR with one statically-initialised cache header (`lbl_807C80B0`) and a first block
 * at `lbl_807C80C8`. Given (ptr, size) it carves `ptr[0 .. size)` into:
 *
 *     ptr                : header, aligned so that header+8 is 8-aligned
 *     header[+4]  = 0x1d3  "0x1d0 bytes, flag bits 0 and 1"
 *     payload     = header + 8, 0x1d0 bytes (memset to 0)
 *     payload[+0xc]  = the free region's size       payload[+0x18] = the free region's address
 *     payload[+0x1c] = 0x200000 (the cache's hunk size)
 *     payload[+0x1c4] = 8
 *     payload[+0x24 + k*8] for k = 0..31: a self-linked 8-byte node (next@+8, prev@+0xc = itself)
 *     the free region, whose header is `freeSize | 1` and whose trailing sentinel is 0x28 bytes
 *   returns payload, or 0 when `size <= 0x1f8` (0x1d0 + 0x28) or the size would overflow.
 *
 * THE ASSERT, AND THE ONE `abort` IN THIS CLOSURE. `lis r3,0x1 ; subi r0,r3,1 ; rlwinm. r0,r0,0,15,15`
 * tests bit 15 of 0xFFFF - always clear, so CR0[EQ] is set, `bne` is never taken and `bl abort` is
 * UNREACHABLE. It is a compile-time assertion that 0x10000 is a power of two, and the compiled body
 * is `if (0) abort();`. The port keeps it as the DECISION the layer owes for `abort` (AP-FE section
 * 2's table): the host's `abort` is NOT byte-exact - it raises SIGABRT and dies silently, while the
 * guest's reports first - so an `abort` in transliterated code is a NAMED FATAL through
 * `tls_platform_halt()`. Here it is a branch that cannot be taken; the port says so in the code
 * rather than deleting the arm, so the next body that reaches `abort` inherits the policy instead
 * of reinventing it.
 *
 * THE 8-WAY UNROLL IS NOT TRANSCRIBED AS AN UNROLL. 32 of the 168 instructions are the compiler's
 * 8-way unrolled loop that clears `payload[0x24 .. 0x128)`; the retail's own split (`count <= 8` ->
 * tail only, else `(count-1)/8` unrolled passes then a tail) is a code-generation artefact whose
 * ONLY observable is the same set of stores. The port writes the 32 nodes in one loop, in index
 * order, and this paragraph is the statement that it is the same set - the two stores per node
 * (node+8 = node, node+0xc = node) never alias another node's, so the order is not observable
 * either.
 * ------------------------------------------------------------------------------------------- */
void* fn_8022AB18(void* ptrp, u32 size, u32 arg3) {
    u8* cache = (u8*)&lbl_807C80B0;                  /* lis/addi lbl_807C80B0@ha/@l  @0x8022AB20 */
    u32 r28 = (u32)(uintptr_t)ptrp;                  /* or   r28, r3, r3             @0x8022AB3C */
    u32 r29 = size;                                  /* or   r29, r4, r4             @0x8022AB3C */
    u32 r31 = tls_be32_ld(cache + 0x4u);             /* lwz  r31, 0x4(r6)            @0x8022AB40 */
    u32 r30 = 0u;                                    /* li   r30, 0x0               @0x8022AB38 */
    u32 r0, r3, r4, r5, r6, r7, r8, r9;
    int i;

    (void)arg3;                                      /* `li r5, 1` is the caller's, not used here */

    if (r31 == 0u) {                                 /* cmpwi r31, 0x0 ; bne 0xA8   @0x8022AB44 */
        r0 = tls_be32_ld(cache + 0x0u);              /* lwz  r0, lbl_807C80B0@l(r7) @0x8022AB4C */
        tls_be32_st(cache + 0xcu, 0xFFFFFFFFu);      /* stw  r4(-1), 0xc(r6)        @0x8022AB60 */
        tls_be32_st(cache + 0x10u, 0x200000u);       /* stw  r3(0x200000), 0x10(r6) @0x8022AB64 */
        tls_be32_st(cache + 0x14u, 0x4u);            /* stw  r5(4), 0x14(r6)        @0x8022AB68 */
        if (r0 == 0u) {                              /* cmpwi r0, 0x0 ; bne 0x78    @0x8022AB6C */
            /* the first block's own tag, and the "4" at lbl_807C80C8 + 0x1b4 */
            tls_be32_st(cache + 0x0u, 0xB0B0u);      /* stw  r0(0xB0B0), lbl_807C80B0 @0x8022AB80 */
            tls_be32_st((u8*)&lbl_807C80C8 + 0x1b4u, 0x4u);   /* stw r5, 0x1b4(r3) @0x8022AB84 */
        }
        r3 = 0x10000u;                               /* lis  r3, 0x1                @0x8022AB88 */
        r0 = r3 - 1u;                                /* subi r0, r3, 0x1            @0x8022AB90 */
        tls_be32_st(cache + 0x4u, 0x1000u);          /* stw  r5(0x1000), 0x4(r4)    @0x8022AB98 */
        tls_be32_st(cache + 0x8u, r3);               /* stw  r3(0x10000), 0x8(r4)   @0x8022AB9C */
        if ((r0 & 0x10000u) == 0u) {                 /* rlwinm. r0, r0, 0, 15, 15   @0x8022AB94 */
            r31 = 0x1000u;                           /* li   r31, 0x1000            @0x8022ABA0 */
        } else {
            tls_platform_halt("fn_8022AB18: the 0x10000 block-size assertion failed - the guest "
                              "executes `bl abort`, and this port's `abort` is a named fatal "
                              "because the host's is not byte-exact (AP-FE section 2)");
        }
    }

    if (r29 <= 0x1f8u)                              /* cmplwi r29, 0x1f8 ; ble 0x27C @0x8022ABA8 */
        return (void*)0;                             /* li r3, 0 ; b 0x27C          @0x8022AB00 */
    r0 = (u32)(0u - (r31 + 0x1f8u));                 /* addi r0,r31,0x1f8 ; neg r0  @0x8022ABA8 */
    if (r29 >= r0)                                   /* cmplw r29, r0 ; bge 0x27C   @0x8022ABB0 */
        return (void*)0;

    r6 = (r28 + 8u) & 7u;                            /* clrlwi r6, r0, 29           @0x8022ABBC */
    r0 = tls_dungeon_pad8(r28);                      /* the four-instruction pad    @0x8022ABC0 */
    r31 = r28 + r0;                                  /* add r31, r28, r0            @0x8022ABDC */
    r30 = r31 + 8u;                                  /* addi r30, r31, 0x8          @0x8022ABE0 */

    memset((void*)(uintptr_t)r30, 0, 0x1d0u);        /* mr r3,r30 ; li r4,0 ; li r5,0x1d0 @0x8022ABE4 */
    (void)r6;

    tls_be32_st((u8*)(uintptr_t)(r31 + 0x4u), 0x1d3u);   /* stw r0(0x1d3), 0x4(r31) @0x8022ABE8 */
    tls_be32_st((u8*)(uintptr_t)(r30 + 0x10u), r28);     /* stw r28, 0x10(r30)      @0x8022ABFC */
    tls_be32_st((u8*)(uintptr_t)(r30 + 0x1b8u), r28);    /* stw r28, 0x1b8(r30)     @0x8022AC10 */
    tls_be32_st((u8*)(uintptr_t)(r30 + 0x1b0u), r29);    /* stw r29, 0x1b0(r30)     @0x8022AC14 */
    tls_be32_st((u8*)(uintptr_t)(r30 + 0x1acu), r29);    /* stw r29, 0x1ac(r30)     @0x8022AC1C */
    tls_be32_st((u8*)(uintptr_t)(r30 + 0x1bcu), r29);    /* stw r29, 0x1bc(r30)     @0x8022AC20 */
    r6 = tls_be32_ld(cache + 0x0u);                  /* lwz  r6, lbl_807C80B0@l(r6) @0x8022AC24 */
    tls_be32_st((u8*)(uintptr_t)(r30 + 0x20u), r6);      /* stw r6, 0x20(r30)       @0x8022AC28 */
    r5 = tls_be32_ld(cache + 0x14u);                 /* lwz  r5, 0x14(r5)           @0x8022AC2C */
    r5 |= 0x4u;                                      /* ori  r5, r5, 0x4            @0x8022AC30 */
    tls_be32_st((u8*)(uintptr_t)(r30 + 0x1b4u), r5);     /* stw r5, 0x1b4(r30)      @0x8022AC34 */

    /* the 32 self-linked nodes (the compiler's 8-way unroll, written as one loop - see above) */
    for (i = 0; i < 32; ++i) {
        u32 n = r30 + 0x24u + (u32)i * 8u;
        tls_be32_st((u8*)(uintptr_t)(n + 0x8u), n);      /* stw r6, 0x8(r6)         @0x8022AC48 */
        tls_be32_st((u8*)(uintptr_t)(n + 0xcu), n);      /* stw r6, 0xc(r6)         @0x8022AC40 */
    }

    r0 = tls_be32_ld((u8*)(uintptr_t)(r30 - 0x4u));  /* lwz  r0, -0x4(r30)          @0x8022AC90 */
    r7 = r30 - 8u;                                   /* subi r7, r30, 0x8           @0x8022AC98 */
    r6 = r28 + r29;                                  /* add  r6, r28, r29           @0x8022AC9C */
    r4 = r0 & 0xFFFFFFFCu;                           /* clrrwi r4, r0, 2            @0x8022ACA0 */
    r5 = 0x28u;                                      /* li   r5, 0x28               @0x8022ACA4 */
    r8 = r7 + r4;                                    /* add  r8, r7, r4             @0x8022ACA8 */
    r0 = 8u;                                         /* li   r0, 0x8                @0x8022ACAC */
    r9 = (r8 + 8u) & 7u;                             /* clrlwi r9, r4, 29           @0x8022ACB4 */
    r7 = (u32)(r6 - r8);                             /* subf r7, r8, r6             @0x8022ACB8 */
    r4 = tls_dungeon_pad8(r8);                       /* cntlzw/extrwi/subfic/neg/andc @0x8022ACBC */
    r7 = (u32)(r7 - 0x28u);                          /* subi r7, r7, 0x28           @0x8022ACCC */
    r8 = r8 + r4;                                    /* add  r8, r8, r4             @0x8022ACD8 */
    tls_be32_st((u8*)(uintptr_t)(r30 + 0x18u), r8);      /* stw r8, 0x18(r30)       @0x8022ACDC */
    r7 = (u32)(r7 - r4);                             /* subf r7, r4, r7             @0x8022ACE0 */
    tls_be32_st((u8*)(uintptr_t)(r30 + 0xcu), r7);       /* stw r7, 0xc(r30)        @0x8022ACE4 */
    r6 = r7 | 0x1u;                                  /* ori  r6, r7, 0x1            @0x8022ACE8 */
    r4 = r8 + r7;                                    /* add  r4, r8, r7             @0x8022ACEC */
    tls_be32_st((u8*)(uintptr_t)(r8 + 0x4u), r6);        /* stw r6, 0x4(r8)         @0x8022ACF0 */
    tls_be32_st((u8*)(uintptr_t)(r4 + 0x4u), r5);        /* stw r5(0x28), 0x4(r4)   @0x8022ACF4 */
    r3 = tls_be32_ld(cache + 0x10u);                 /* lwz  r3, 0x10(r3)           @0x8022ACF8 */
    tls_be32_st((u8*)(uintptr_t)(r30 + 0x1cu), r3);      /* stw r3, 0x1c(r30)       @0x8022ACFC */
    tls_be32_st((u8*)(uintptr_t)(r30 + 0x1c4u), r0);     /* stw r0(8), 0x1c4(r30)   @0x8022AD00 */
    (void)r9;
    return (void*)(uintptr_t)r30;                    /* mr r3, r30                  @0x8022AD04 */
}

/* ---------------------------------------------------------------------------------------------
 * void fn_80084EE8(void* block, void* lo, u32 size, const void* name)
 *                                    -- 72 PPC bytes, 18 instructions, src/game_field.c:1058
 *
 *   stw  r4, 0x4(r3)     block->lo   = lo
 *   stw  r5, 0x8(r3)     block->size = size
 *   mr   r3, r0 (=r4) ; mr r4, r5 ; li r5, 1 ; bl fn_8022AB18
 *   stw  r3, 0x14(r31)   block->alloc = the allocator's payload
 *
 * THE FOURTH ARGUMENT IS DEAD. r6 carries a name string (`lbl_807320F4 + 1/0xf/0x14/...` in
 * fn_80082CAC) and the body never stores or forwards it - the retail text agrees (r6 is written by
 * the caller and never read here). The port keeps the parameter so its call sites stay readable,
 * and says so rather than dropping it and making the caller's intent disappear.
 * ------------------------------------------------------------------------------------------- */
void fn_80084EE8(void* block, void* lo, u32 size, const void* name) {
    u8* r31 = (u8*)block;                            /* or   r31, r3, r3   @0x80084EFC */
    u32 r0 = (u32)(uintptr_t)lo;                     /* or   r0, r4, r4    @0x80084EF4 */
    u32 r3;

    (void)name;

    tls_be32_st(r31 + 0x4u, r0);                     /* stw  r4, 0x4(r3)   @0x80084F00 */
    tls_be32_st(r31 + 0x8u, size);                   /* stw  r5, 0x8(r3)   @0x80084F08 */
    r3 = (u32)(uintptr_t)fn_8022AB18((void*)(uintptr_t)r0, size, 1u);   /* bl @0x80084F14 */
    tls_be32_st(r31 + 0x14u, r3);                    /* stw  r3, 0x14(r31) @0x80084F18 */
}

/* ---------------------------------------------------------------------------------------------
 * void town's sibling: `fn_80082970(void* self)`   -- 344 PPC bytes, 86 instructions
 *                                                     src/game_dungeon.c:873, retail 0x80082970
 *
 * THE FIELD-CONTEXT CONSTRUCTOR for the singleton at `lbl_807C709C` (0x1CC bytes). It writes two
 * 0x20-byte sub-container headers, clears the two 0x10-byte-strided regions between them, initialises
 * five field contexts, clears the mutex pointer, and hands the object to `fn_80082CAC`:
 *
 *   +0x00 = 0                      +0x08 = &lbl_80778550   +0x18 = &lbl_80778550
 *   +0x04 = 0x20                   +0x0c = 0               +0x1c..0x24 = 0
 *   +0x28 = &lbl_80778558          +0x2c..0x34 = 0
 *   +0x38 = &lbl_80778598 (vtable) +0x3c = 0   +0x40 = &lbl_80732048 (8 x 8-byte entries)
 *   +0x44 = 8
 *   +0x48..+0xc7 cleared in 0x10 strides (7 stores of 4 words)
 *   +0xc8 = &lbl_80778560 (vtable) +0xcc = 0   +0xd0 = &lbl_80732088 (6 x 8-byte entries)
 *   +0xd4 = 6
 *   +0xd8..+0x137 cleared in 0x10 strides (5 stores of 4 words)
 *   +0x138, +0x150, +0x168, +0x180, +0x198 : field_initContext
 *   +0x1b0 = 0 (no mutex)
 *   fn_80082CAC(self) ; return self
 *
 * THE TWO LOOPS ARE COUNTED, NOT DERIVED. `srwi r0, r0, 4` over `(end + 15) - start` gives exactly
 * `(0xc8 - 0x58)/16 = 7` and `(0x138 - 0xe8)/16 = 5`; the second of each pair of `bge`s is the
 * compiler's zero-trip guard on the same CR0. Both read as `rlwinm r0, r0, 28, 4, 31` in the retail
 * text, which is AP-FE's trap (b) - a shift is an `rlwinm` and its mask is the whole width.
 * ------------------------------------------------------------------------------------------- */
void* fn_80082970(void* selfp) {
    u8* r3 = (u8*)selfp;                             /* or   r31, r3, r3    @0x800829AC */
    u32 r31v = (u32)(uintptr_t)r3;
    u32 r6, r5, r0, r8, r9, r4;
    u32 r7, r8b, r4b;
    int i;

    r6 = (u32)(uintptr_t)&lbl_80778598;              /* lis/addi lbl_80778598@ha/@l @0x8008299C */
    r5 = (u32)(uintptr_t)&lbl_80732048;              /* lis/addi lbl_80732048@ha/@l @0x800829A0 */
    r8 = 0u;                                         /* li   r8, 0x0                @0x8008298C */
    r7 = 0x20u;                                      /* li   r7, 32                 @0x80082994 */
    r0 = 8u;                                         /* li   r0, 8                  @0x800829A4 */
    r9 = r31v + 0x58u;                               /* addi r9, r3, 0x58           @0x80082984 */
    r4 = r31v + 0xc8u;                               /* addi r4, r3, 0xc8           @0x80082988 */

    tls_be32_st(r3 + 0x0u, r8);                      /* stw r8, 0x0(r3)             @0x800829A8 */
    tls_be32_st(r3 + 0x4u, r7);                      /* stw r7, 0x4(r3)             @0x800829B0 */
    tls_be32_st(r3 + 0x38u, r6);                     /* stw r6, 0x38(r3)            @0x800829B4 */
    tls_be32_st(r3 + 0x3cu, r8);                     /* stw r8, 0x3c(r3)            @0x800829B8 */
    tls_be32_st(r3 + 0x40u, r5);                     /* stw r5, 0x40(r3)            @0x800829BC */
    tls_be32_st(r3 + 0x44u, r0);                     /* stw r0, 0x44(r3)            @0x800829C0 */
    tls_be32_st(r3 + 0x50u, r8);                     /* stw r8, 0x50(r3)            @0x800829C4 */
    tls_be32_st(r3 + 0x54u, r8);                     /* stw r8, 0x54(r3)            @0x800829C8 */
    tls_be32_st(r3 + 0x48u, r8);                     /* stw r8, 0x48(r3)            @0x800829CC */
    tls_be32_st(r3 + 0x4cu, r8);                     /* stw r8, 0x4c(r3)            @0x800829D0 */

    /* cmplw r9, r4 ; bge 0x80082A04 ; count = ((r4 + 15) - r9) >> 4 = 7 */
    if ((u32)(r9 - r4) >= 0x80000000u || r9 < r4) {  /* `cmplw r9, r4` ; `bge` is !LT */
        for (i = 0; i < 7; ++i) {
            tls_be32_st((u8*)(uintptr_t)(r9 + 0x8u), r8);      /* stw r8, 0x8(r9)  @0x800829EC */
            tls_be32_st((u8*)(uintptr_t)(r9 + 0xcu), r8);      /* stw r8, 0xc(r9)  @0x800829F0 */
            tls_be32_st((u8*)(uintptr_t)(r9 + 0x0u), r8);      /* stw r8, 0x0(r9)  @0x800829F4 */
            tls_be32_st((u8*)(uintptr_t)(r9 + 0x4u), r8);      /* stw r8, 0x4(r9)  @0x800829F8 */
            r9 += 0x10u;                                        /* addi r9, r9, 16  @0x800829FC */
        }
    }

    r8b = r31v + 0xe8u;                              /* addi r8, r3, 0xe8           @0x80082A04 */
    r4b = r31v + 0x138u;                             /* addi r4, r3, 0x138          @0x80082A08 */
    r7 = (u32)(uintptr_t)&lbl_80778560;              /* lis/addi lbl_80778560@ha/@l @0x80082A1C */
    r5 = (u32)(uintptr_t)&lbl_80732088;              /* lis/addi lbl_80732088@ha/@l @0x80082A20 */
    r6 = 0u;                                         /* li   r6, 0x0                @0x80082A14 */
    r0 = 6u;                                         /* li   r0, 6                  @0x80082A18 */

    tls_be32_st(r3 + 0xc8u, r7);                     /* stw r7, 0xc8(r3)            @0x80082A28 */
    tls_be32_st(r3 + 0xccu, r6);                     /* stw r6, 0xcc(r3)            @0x80082A2C */
    tls_be32_st(r3 + 0xd0u, r5);                     /* stw r5, 0xd0(r3)            @0x80082A30 */
    tls_be32_st(r3 + 0xd4u, r0);                     /* stw r0, 0xd4(r3)            @0x80082A34 */
    tls_be32_st(r3 + 0xe0u, r6);                     /* stw r6, 0xe0(r3)            @0x80082A38 */
    tls_be32_st(r3 + 0xe4u, r6);                     /* stw r6, 0xe4(r3)            @0x80082A3C */
    tls_be32_st(r3 + 0xd8u, r6);                     /* stw r6, 0xd8(r3)            @0x80082A40 */
    tls_be32_st(r3 + 0xdcu, r6);                     /* stw r6, 0xdc(r3)            @0x80082A44 */

    if (r8b < r4b) {                                 /* cmplw r8,r4 ; bge 0x80082A78 @0x80082A48 */
        for (i = 0; i < 5; ++i) {
            tls_be32_st((u8*)(uintptr_t)(r8b + 0x8u), r6);     /* stw r6, 0x8(r8)  @0x80082A60 */
            tls_be32_st((u8*)(uintptr_t)(r8b + 0xcu), r6);     /* stw r6, 0xc(r8)  @0x80082A64 */
            tls_be32_st((u8*)(uintptr_t)(r8b + 0x0u), r6);     /* stw r6, 0x0(r8)  @0x80082A68 */
            tls_be32_st((u8*)(uintptr_t)(r8b + 0x4u), r6);     /* stw r6, 0x4(r8)  @0x80082A6C */
            r8b += 0x10u;                                       /* addi r8, r8, 16  @0x80082A70 */
        }
    }

    field_initContext((void*)(uintptr_t)(r31v + 0x138u));   /* addi r3,r3,312 ; bl @0x80082A78 */
    field_initContext((void*)(uintptr_t)(r31v + 0x150u));   /* addi r3,r31,336 ; bl @0x80082A80 */
    field_initContext((void*)(uintptr_t)(r31v + 0x168u));   /* addi r3,r31,360 ; bl @0x80082A88 */
    field_initContext((void*)(uintptr_t)(r31v + 0x180u));   /* addi r3,r31,384 ; bl @0x80082A90 */
    field_initContext((void*)(uintptr_t)(r31v + 0x198u));   /* addi r3,r31,408 ; bl @0x80082A98 */
    tls_be32_st(r3 + 0x1b0u, 0u);                    /* li r0,0 ; stw r0, 432(r31)  @0x80082AA4 */

    fn_80082CAC((void*)(uintptr_t)r31v);             /* or r3,r31 ; bl fn_80082CAC  @0x80082AAC */
    return (void*)(uintptr_t)r31v;                   /* or r3, r31, r31             @0x80082AB0 */
}

/* ---------------------------------------------------------------------------------------------
 * void fn_80082CAC(void* self)   -- 1536 PPC bytes, 384 instructions
 *                                  src/game_dungeon.c:1110, retail 0x80082CAC
 *
 * THE ARENA SLICER. It reads the two arena pairs, hands six slices to `fn_80084EE8`, then builds
 * the two self-describing sub-containers' element and grid arrays out of two STATIC item tables
 * (`lbl_80732048`, 8 entries; `lbl_80732088`, 6 entries), and gets its two blocks from the two
 * sub-containers' own vtable slot +0xc - **TWO `bctrl`s, i.e. the second and third guest INDIRECT
 * calls in the code layer** and the first that take more than two registers.
 *
 *   MEM1: fn_80084EE8(+0x198, lo,         0x10000,       name+1)   a 64 KiB arena at the bottom
 *         fn_80084EE8(+0x138, lo+0x10000, span-0x10000,  name+0xf) everything else
 *   MEM2: span <= 0x400 ?  fn_80084EE8(+0x150, lo, span, name+0x14)
 *         span >  0x400 ?  fn_80084EE8(+0x150, lo, span-0x4100000, name+0x14)
 *                          fn_80084EE8(+0x168, lo', (span-r25)-0x200000, name+0x19)
 *                          fn_80084EE8(+0x180, lo', 0x200000, name+0x22)
 *
 * and the two blocks:
 *   total(+0x40 array) = SUM over 8 entries of  y*(x<<5) + (y<<2)     x = entry[0], y = entry[1]
 *   block = vtable[+0xc]( self+0x138, total, 0x20, 0, name+0x2a )
 *   for i in 0..7: self[+0x48 + 0x10i] = cursor ; memset(cursor, 0, entry[i].y << 2)
 *                  cursor += entry[i].y << 2
 *   for i in 0..7: self[+0x4c + 0x10i] = cursor ; cursor += entry[i].y * (entry[i].x << 5)
 * and the same for the 6-entry table at +0xd0, with +0xd8/+0xdc, +0xcc and vtable +0x150.
 *
 * THE SUM IS WRITTEN AS ONE LOOP, NOT AS THE RETAIL'S UNROLL + TAIL. 200 of the 384 instructions
 * are two copies of an 8-way unrolled accumulation (`count > 8` -> `(count-1)/8` passes then a
 * scalar tail) whose only observable is the SUM. Both halves add `y*(x<<5)` and `y<<2` per 8-byte
 * entry in index order, mod 2^32 (`mullw`, `slwi`), and a case can only see the total. The
 * unroll's guard also skips the sum entirely for a count that is not in `0 .. 0x7FFFFFFE`, which
 * the `(s32)n > 0` test below reproduces exactly.
 *
 * THE BRANCH THAT DECIDES WHICH MEM2 PATH RUNS IS `ble`, NOT `bgt` - and settling that took three
 * readings. `bc 4, 1` at 0x80082D20 renders in the raw form and the BO field's SENSE bit is
 * **0x08, not the low bit**: `tools/DolRecomp/src/ir/dolir_builder.c`'s `branch_condition` tests
 * `(bo >> 3) & 1` for the sense and `(bo & 0x10) == 0` for "test CR at all", which makes
 * `bc 12,2` = beq, `bc 4,1` = ble, `bc 12,1` = bgt and `bc 16,0` = bdnz. Under that reading every
 * one of this body's 12 branches agrees with the `src` asm block; under the LSB reading every
 * `ble`/`bge` inverts. **A decoder that uses the low bit of BO inverts half the conditional
 * branches in the game**, and the way to settle it is the emitter's own source, not the mnemonic.
 * ------------------------------------------------------------------------------------------- */

/* `total = SUM over the first n entries of table of y*(x<<5) + (y<<2)`, mod 2^32. */
static u32 tls_cac_sum(u32 table, s32 n) {
    u32 acc = 0u, i;
    if (n <= 0)
        return 0u;
    for (i = 0; i < (u32)n; ++i) {
        u32 p = table + i * 8u;
        u32 x = tls_be32_ld((const u8*)(uintptr_t)p);
        u32 y = tls_be32_ld((const u8*)(uintptr_t)(p + 4u));
        acc += (u32)(y * (x << 5)) + (y << 2);
    }
    return acc;
}

/* The half of `fn_80082CAC` that is performed twice: get a block from a sub-container's vtable
 * slot +0xc, then carve it in two passes over that sub-container's 8-byte item table.
 *
 *   r12 = self[vt_off] ; r12 = *(r12 + 0xc) ; bctrl(self+vt_off, total, 0x20, 0, name)
 *   self[res_off] = r3
 *   pass 1: self[elem_off + 0x10i] = cursor ; memset(cursor, 0, y[i] << 2) ; cursor += y[i] << 2
 *   pass 2: self[grid_off + 0x10i] = cursor ;                                 cursor += y[i] * (x[i] << 5)
 */
static void tls_cac_block(u8* self, u32 items_off, u32 count_off, u32 vt_off, u32 res_off,
                          u32 elem_off, u32 grid_off, u32 name_delta, u32 total) {
    u32 items = tls_be32_ld(self + items_off);       /* lwz  r0, 0x40(r30)   @0x80082E24 */
    s32 n = (s32)tls_be32_ld(self + count_off);      /* lwz  r0, 0x44(r30)   @0x80082FDC */
    u32 r12, r3, r6, r7, r31;
    s32 i;

    r12 = tls_be32_ld(self + vt_off);                /* lwz  r12, 0x138(r30) @0x80082F5C */
    r6 = (u32)(uintptr_t)&lbl_807320F4;              /* lis/addi lbl_807320F4@ha/@l      */
    r3 = (u32)(uintptr_t)(self + vt_off);            /* addi r3, r30, 312                */
    r12 = tls_be32_ld((const u8*)(uintptr_t)(r12 + 0xcu));   /* lwz r12, 12(r12)         */
    r7 = r6 + name_delta;                            /* addi r7, r6, 42 / 47             */
    /* bctrl, with the five argument registers the method actually reads. `tls_guest_call`'s
     * two-register form cannot express it; AP-FD's header says a wider shape gets a wider
     * typedef rather than a reinterpreted one, so `tls_guest_call5` is that typedef. */
    r31 = tls_guest_call5(r12, r3, total, 0x20u, 0u, r7);    /* mtctr r12 ; bctrl        */
    tls_be32_st(self + res_off, r31);                /* stw  r3, 60(r30) / 204(r30)      */

    for (i = 0; i < n; ++i) {                        /* b 0x80082FDC ; blt 0x80082F9C    */
        u32 y = tls_be32_ld((const u8*)(uintptr_t)(items + (u32)i * 8u + 4u));
        u32 sz = y << 2;                             /* slwi r5, r0, 2                   */
        tls_be32_st(self + elem_off + (u32)i * 0x10u, r31);   /* stw r31, 72(r27)       */
        memset((void*)(uintptr_t)r31, 0, sz);        /* bl memset                        */
        r31 += sz;                                   /* add r31, r31, r0                 */
    }
    for (i = 0; i < n; ++i) {                        /* b 0x80082FDC -> 0x80083014       */
        u32 p = items + (u32)i * 8u;
        u32 x = tls_be32_ld((const u8*)(uintptr_t)p);
        u32 y = tls_be32_ld((const u8*)(uintptr_t)(p + 4u));
        tls_be32_st(self + grid_off + (u32)i * 0x10u, r31);   /* stw r31, 76(r5)        */
        r31 += (u32)(y * (x << 5));                  /* mullw r0, r3, r0                 */
    }
}

void fn_80082CAC(void* selfp) {
    u8* self = (u8*)selfp;
    u32 r26, r28, r25, r4, r6, r5;
    u32 names = (u32)(uintptr_t)&lbl_807320F4;
    u32 lo, hi;
    s32 n;

    hi = (u32)(uintptr_t)OSGetMEM1ArenaHi();         /* bl OSGetMEM1ArenaHi   @0x80082CC0 */
    lo = (u32)(uintptr_t)OSGetMEM1ArenaLo();         /* bl OSGetMEM1ArenaLo   @0x80082CC8 */
    r26 = (u32)(hi - lo);                            /* subf r26, r3, r31     @0x80082CD8 */
    r28 = lo;

    fn_80084EE8(self + 0x198u, (void*)(uintptr_t)r28, 0x10000u,
                (const void*)(uintptr_t)(names + 1u));            /* @0x80082CEC */
    fn_80084EE8(self + 0x138u, (void*)(uintptr_t)(r28 + 0x10000u), (u32)(r26 - 0x10000u),
                (const void*)(uintptr_t)(names + 0xfu));          /* @0x80082D00 */

    hi = (u32)(uintptr_t)OSGetMEM2ArenaHi();         /* bl OSGetMEM2ArenaHi   @0x80082D04 */
    lo = (u32)(uintptr_t)OSGetMEM2ArenaLo();         /* bl OSGetMEM2ArenaLo   @0x80082D0C */
    r26 = (u32)(hi - lo);                            /* subf r26, r3, r31     @0x80082D10 */
    r28 = lo;

    if (r26 <= 0x400u) {                             /* cmplw r26,0x400 ; ble @0x80082D20 */
        fn_80084EE8(self + 0x150u, (void*)(uintptr_t)r28, r26,
                    (const void*)(uintptr_t)(names + 0x14u));     /* @0x80082D80 */
    } else {
        r25 = (u32)(r26 - 0x4100000u);               /* subis r25, r26, 0x410  @0x80082D24 */
        fn_80084EE8(self + 0x150u, (void*)(uintptr_t)r28, r25,
                    (const void*)(uintptr_t)(names + 0x14u));     /* @0x80082D38 */
        r28 = (u32)(r25 + r28);                      /* add  r28, r25, r28     @0x80082D3C */
        fn_80084EE8(self + 0x168u, (void*)(uintptr_t)(r28 + 0x20u),
                    (u32)((r26 - r25) - 0x20u),
                    (const void*)(uintptr_t)(names + 0x19u));     /* @0x80082D54 */
        fn_80084EE8(self + 0x180u, (void*)(uintptr_t)r28, 0x20u,
                    (const void*)(uintptr_t)(names + 0x22u));     /* @0x80082D68 */
    }

    n = (s32)tls_be32_ld(self + 0x44u);              /* lwz  r8, 0x44(r30)    @0x80082D84 */
    r6 = (u32)(uintptr_t)&lbl_80778550;              /* lis/addi lbl_80778550 @0x80082D9C */
    r5 = (u32)(uintptr_t)&lbl_80778558;              /* lis/addi lbl_80778558 @0x80082DA0 */

    tls_be32_st(self + 0xcu, 0u);                    /* stw r0, 12(r30)       @0x80082D98 */
    tls_be32_st(self + 0x8u, r6);                    /* stw r6, 8(r30)        @0x80082DA4 */
    tls_be32_st(self + 0x10u, 0u);                   /* stw r0, 16(r30)       @0x80082DB0 */
    tls_be32_st(self + 0x14u, 0u);                   /* stw r0, 20(r30)       @0x80082DB4 */
    tls_be32_st(self + 0x18u, r6);                   /* stw r6, 24(r30)       @0x80082DB8 */
    tls_be32_st(self + 0x1cu, 0u);                   /* stw r0, 28(r30)       @0x80082DBC */
    tls_be32_st(self + 0x20u, 0u);                   /* stw r0, 32(r30)       @0x80082DC0 */
    tls_be32_st(self + 0x24u, 0u);                   /* stw r0, 36(r30)       @0x80082DC4 */
    tls_be32_st(self + 0x28u, r5);                   /* stw r5, 40(r30)       @0x80082DC8 */
    tls_be32_st(self + 0x2cu, 0u);                   /* stw r0, 44(r30)       @0x80082DCC */
    tls_be32_st(self + 0x30u, 0u);                   /* stw r0, 48(r30)       @0x80082DD0 */
    tls_be32_st(self + 0x34u, 0u);                   /* stw r0, 52(r30)       @0x80082DD4 */

    /* ---- the 8-entry table at +0x40, count +0x44 ------------------------------------------- */
    r4 = tls_cac_sum(tls_be32_ld(self + 0x40u), n);  /* the unrolled loop + tail @0x80082E24/0x80082F30 */
    tls_cac_block(self, 0x40u, 0x44u, 0x138u, 0x3cu, 0x48u, 0x4cu, 0x2au, r4);

    /* ---- the 6-entry table at +0xd0, count +0xd4 ------------------------------------------- */
    n = (s32)tls_be32_ld(self + 0xd4u);              /* lwz  r8, 0xd4(r30)                    */
    r4 = tls_cac_sum(tls_be32_ld(self + 0xd0u), n);
    tls_cac_block(self, 0xd0u, 0xd4u, 0x150u, 0xccu, 0xd8u, 0xdcu, 0x2fu, r4);

    (void)r6; (void)r5;
}

/* ---------------------------------------------------------------------------------------------
 * void dtor_80084684(void* self)   -- 120 PPC bytes, 30 instructions, src/game_field.c:443
 *                                    retail 0x80084684
 *
 * THE FIELD-CONTEXT SINGLETON'S LAZY CONSTRUCTOR, called with the address to release:
 *
 *   if ((s8)lbl_8087EF08 == 0) {          lbz / extsb. / bne
 *       fn_80082970(&lbl_807C709C);       the constructor
 *       __register_global_object(&lbl_807C709C, dungeon_destroyContext, &lbl_807C7090);
 *       lbl_8087EF08 = 1;
 *   }
 *   town_updateInteractionPoints(&lbl_807C709C, self);
 *
 * `lbl_8087EF08` is the ONE-SHOT FLAG, and it is `extsb.`-tested, so it is a SIGNED byte: a value
 * of 0x80 would test nonzero and skip the constructor. The port reproduces `(s8)` rather than
 * `!= 0`.
 *
 * Both `r13`-relative loads are `-26552(r13)` in the retail text, and `_SDA_BASE_` minus 26552 IS
 * `lbl_8087EF08` (0x8087EF08) - the SDA pair's fifth independent cross-check.
 * ------------------------------------------------------------------------------------------- */
void dtor_80084684(void* argp) {
    u32 r30 = (u32)(uintptr_t)argp;                  /* or   r30, r3, r3      @0x80084698 */
    u8* flag = (u8*)&lbl_8087EF08;                   /* lbz  r0, lbl_8087EF08 @0x8008469C */
    u8* ctx = (u8*)&lbl_807C709C;
    u32 r31;

    if ((s8)(*flag) == 0) {                          /* extsb. r0, r0 ; bne   @0x800846A0 */
        r31 = (u32)(uintptr_t)ctx;                   /* lis  r31, lbl_807C709C@ha @0x800846A8 */
        fn_80082970((void*)(uintptr_t)r31);          /* bl fn_80082970        @0x800846B0 */
        tls_register_global_object((void*)(uintptr_t)r31,
                                   (void*)(uintptr_t)TLS_ADDR_DESTROY_CONTEXT,
                                   (u8*)&lbl_807C7090);          /* bl __register_global_object */
        *flag = 1u;                                  /* li r0,1 ; stb r0      @0x800846D0 */
    }
    town_updateInteractionPoints((void*)(uintptr_t)ctx,
                                 (void*)(uintptr_t)r30);   /* bl fn_80083AD4 @0x800846E0 */
}
/* =============================================================================================
 * 5c.46 AP-FJ (BATCH 8): `mem_getAllocSize` - 420 PPC bytes, 105 instructions, retail 0x80084C24.
 *
 * THE NAME IS WRONG AND THE BODY IS NOT, and that is the first thing this body teaches. Hundreds of
 * units in `src/` declare `extern void mem_getAllocSize(void);` and call it with a block pointer in
 * r3, which reads like the Metrowerks CRT's allocation-size query. The body on disk - and the retail
 * text at the address the decomp gives that name, checked instruction for instruction with
 * `tools/port_retail.py 0x80084C24 420` - is the FIELD-CONTEXT SINGLETON'S CONSTRUCTOR, and it is
 * the SAME constructor `dtor_80084684` reaches through `fn_80082970`, only INLINED:
 *
 *   if ((s8)lbl_8087EF08 == 0) {                 lbz / extsb. / bc 4,2 -> bne
 *       ... 0x1cc bytes of singleton setup, character for character fn_80082970's body ...
 *       lbl_807C709C + 0x1b0 = 0                 the mutex pointer
 *       fn_80082CAC(&lbl_807C709C)               the arena slicer
 *       __register_global_object(&lbl_807C709C, dungeon_destroyContext, &lbl_807C7090);
 *       *(u8*)lbl_8087EF08 = 1;                  stb, one BYTE
 *   }
 *   town_updateInteractionPoints(&lbl_807C709C, r3);   bl 0x80083AD4
 *
 * The retail's callees, named by `port_retail.py`: `bl 0x80084E50` five times (= `field_initContext`,
 * whose body the tree names `fn_80084E50`), `bl 0x80082CAC`, `bl 0x80695420`
 * (`__register_global_object`), `bl 0x80083AD4` (= `town_updateInteractionPoints`, AP-FC's own
 * derivation of that address). So this body is a SECOND COPY of the constructor, and the copy is
 * the point: the port already has `fn_80082970`, and the test compares the two implementations'
 * output word for word (`code_test.c`'s `test_mem_get_alloc_size`).
 *
 * THE INLINED COPY IS WRITTEN OUT, NOT CALLED. `fn_80082970(ctx)` would produce the same stores,
 * and would be the one-line "simplification" that makes this body stop being a transliteration: the
 * retail does not call anything here, and the two copies are independent evidence about each other.
 *
 * TWO THINGS A RE-DERIVATION GETS WRONG:
 *   - the zero-fill loops' count is `((end + 15) - start) >> 4`, i.e. 7 and 5, and each loop is
 *     guarded by `cmplw` + `bge` so a wrapped self pointer skips rather than runs 2^28 times;
 *   - the flag write is `stb` (a BYTE), and the flag READ is `lbz` + `extsb.` (a SIGNED byte), so
 *     0x80 reads as nonzero and skips the constructor. Writing a big-endian WORD here would put
 *     the byte at +3 and the next call would rebuild the singleton - AP-FG's trap (KK).
 * ============================================================================================= */
void mem_getAllocSize(void* argp) {
    u32 r30 = (u32)(uintptr_t)argp;                  /* or   r30, r3, r3            @0x80084C38 */
    u8* ctx = (u8*)&lbl_807C709C;                    /* lis r8 ; addi r31, r8, 0x709C @0x80084C48 */
    u32 r31 = (u32)(uintptr_t)ctx;
    u32 r3, r4, r5, r6, r7, r8, r9, r0;
    int i;

    if ((s8)lbl_8087EF08 != 0)                       /* lbz ; extsb. ; bc 4,2       @0x80084C3C */
        goto l_dispatch;

    r8 = (u32)(uintptr_t)&lbl_807C709C;              /* lis r8, lbl_807C709C@ha     @0x80084C48 */
    r5 = (u32)(uintptr_t)&lbl_80778598;              /* lis/addi lbl_80778598@ha/@l @0x80084C4C/64
                                                      * (the two halves collapse: the symbol IS the
                                                      * address in this port) */
    r7 = 0u;                                         /* li   r7, 0                  @0x80084C54 */
    r9 = r31 + 0x58u;                                /* addi r9, r31, 88            @0x80084C58 */
    r3 = r31 + 0xc8u;                                /* addi r3, r31, 200           @0x80084C60 */
    r4 = (u32)(uintptr_t)&lbl_80732048;              /* lis/addi lbl_80732048@ha/@l @0x80084C5C/68 */
    r6 = 0x20u;                                      /* li   r6, 32                 @0x80084C6C */
    r0 = 8u;                                         /* li   r0, 8                  @0x80084C70 */

    tls_be32_st(ctx + 0x0u, r7);                     /* stw r7, 0x709C(r8)          @0x80084C78 */
    tls_be32_st(ctx + 0x4u, r6);                     /* stw r6, 4(r31)              @0x80084C7C */
    tls_be32_st(ctx + 0x38u, r5);                    /* stw r5, 56(r31)             @0x80084C80 */
    tls_be32_st(ctx + 0x3cu, r7);                    /* stw r7, 60(r31)             @0x80084C84 */
    tls_be32_st(ctx + 0x40u, r4);                    /* stw r4, 64(r31)             @0x80084C88 */
    tls_be32_st(ctx + 0x44u, r0);                    /* stw r0, 68(r31)             @0x80084C8C */
    tls_be32_st(ctx + 0x50u, r7);                    /* stw r7, 80(r31)             @0x80084C90 */
    tls_be32_st(ctx + 0x54u, r7);                    /* stw r7, 84(r31)             @0x80084C94 */
    tls_be32_st(ctx + 0x48u, r7);                    /* stw r7, 72(r31)             @0x80084C98 */
    tls_be32_st(ctx + 0x4cu, r7);                    /* stw r7, 76(r31)             @0x80084C9C */

    /* cmplw r9, r3 ; bc 4,0 -> bge 0x80084CD0 ; count = ((r3 + 15) - r9) >> 4 = 7 */
    if (r9 < r3) {
        r0 = r3 + 15u;                               /* addi r0, r3, 15             @0x80084CA4 */
        r0 = r0 - r9;                                /* subf r0, r9, r0             @0x80084CA8 */
        r0 = r0 >> 4;                                /* rlwinm r0, r0, 28, 4, 31    @0x80084CAC */
        for (i = 0; i < (int)r0; ++i) {              /* mtctr r0 ; bge ; bdnz       @0x80084CB0 */
            tls_be32_st((u8*)(uintptr_t)(r9 + 0x8u), r7);    /* stw r7, 8(r9)   @0x80084CB8 */
            tls_be32_st((u8*)(uintptr_t)(r9 + 0xcu), r7);    /* stw r7, 12(r9)  @0x80084CBC */
            tls_be32_st((u8*)(uintptr_t)(r9 + 0x0u), r7);    /* stw r7, 0(r9)   @0x80084CC0 */
            tls_be32_st((u8*)(uintptr_t)(r9 + 0x4u), r7);    /* stw r7, 4(r9)   @0x80084CC4 */
            r9 += 0x10u;                                     /* addi r9, r9, 16 @0x80084CC8 */
        }
    }

    r7 = r31 + 0xe8u;                                /* addi r7, r31, 232           @0x80084CD0 */
    r3 = r31 + 0x138u;                               /* addi r3, r31, 312           @0x80084CD4 */
    r6 = (u32)(uintptr_t)&lbl_80778560;              /* lis/addi lbl_80778560@ha/@l @0x80084CD8/E8 */
    r4 = (u32)(uintptr_t)&lbl_80732088;              /* lis/addi lbl_80732088@ha/@l @0x80084CDC/EC */
    r5 = 0u;                                         /* li   r5, 0                  @0x80084CE0 */
    r0 = 6u;                                         /* li   r0, 6                  @0x80084CE4 */

    tls_be32_st(ctx + 0xc8u, r6);                    /* stw r6, 200(r31)            @0x80084CF4 */
    tls_be32_st(ctx + 0xccu, r5);                    /* stw r5, 204(r31)            @0x80084CF8 */
    tls_be32_st(ctx + 0xd0u, r4);                    /* stw r4, 208(r31)            @0x80084CFC */
    tls_be32_st(ctx + 0xd4u, r0);                    /* stw r0, 212(r31)            @0x80084D00 */
    tls_be32_st(ctx + 0xe0u, r5);                    /* stw r5, 224(r31)            @0x80084D04 */
    tls_be32_st(ctx + 0xe4u, r5);                    /* stw r5, 228(r31)            @0x80084D08 */
    tls_be32_st(ctx + 0xd8u, r5);                    /* stw r5, 216(r31)            @0x80084D0C */
    tls_be32_st(ctx + 0xdcu, r5);                    /* stw r5, 220(r31)            @0x80084D10 */

    /* cmplw r7, r3 ; bc 4,0 -> bge 0x80084D44 ; count = ((r3 + 15) - r7) >> 4 = 5 */
    if (r7 < r3) {
        r0 = r3 + 15u;                               /* addi r0, r3, 15             @0x80084D18 */
        r0 = r0 - r7;                                /* subf r0, r7, r0             @0x80084D1C */
        r0 = r0 >> 4;                                /* rlwinm r0, r0, 28, 4, 31    @0x80084D20 */
        for (i = 0; i < (int)r0; ++i) {
            tls_be32_st((u8*)(uintptr_t)(r7 + 0x8u), r5);    /* stw r5, 8(r7)   @0x80084D30 */
            tls_be32_st((u8*)(uintptr_t)(r7 + 0xcu), r5);    /* stw r5, 12(r7)  @0x80084D34 */
            tls_be32_st((u8*)(uintptr_t)(r7 + 0x0u), r5);    /* stw r5, 0(r7)   @0x80084D38 */
            tls_be32_st((u8*)(uintptr_t)(r7 + 0x4u), r5);    /* stw r5, 4(r7)   @0x80084D3C */
            r7 += 0x10u;                                     /* addi r7, r7, 16 @0x80084D40 */
        }
    }

    field_initContext((void*)(uintptr_t)(r31 + 0x138u));   /* addi r3,r31,312 ; bl @0x80084D44 */
    field_initContext((void*)(uintptr_t)(r31 + 0x150u));   /* addi r3,r31,336 ; bl @0x80084D4C */
    field_initContext((void*)(uintptr_t)(r31 + 0x168u));   /* addi r3,r31,360 ; bl @0x80084D54 */
    field_initContext((void*)(uintptr_t)(r31 + 0x180u));   /* addi r3,r31,384 ; bl @0x80084D5C */
    field_initContext((void*)(uintptr_t)(r31 + 0x198u));   /* addi r3,r31,408 ; bl @0x80084D64 */
    tls_be32_st(ctx + 0x1b0u, 0u);                   /* li r0,0 ; stw r0, 432(r31)  @0x80084D70 */
    fn_80082CAC((void*)(uintptr_t)r31);              /* or r3,r31 ; bl fn_80082CAC  @0x80084D78 */

    (void)r8;
    tls_register_global_object((void*)(uintptr_t)r31,
                               (void*)(uintptr_t)TLS_ADDR_DESTROY_CONTEXT,
                               (u8*)&lbl_807C7090);          /* bl __register_global_object @0x80084D94 */
    *(u8*)&lbl_8087EF08 = 1u;                        /* li r0,1 ; stb r0, -26552(r13) @0x80084D9C */

l_dispatch:
    town_updateInteractionPoints((void*)(uintptr_t)ctx,
                                 (void*)(uintptr_t)r30);   /* lis/or r4,r30 ; bl 0x80083AD4 */
}

/* =============================================================================================
 * 5c.46 AP-FP (BATCH 14): `mem_alloc` - 440 PPC bytes, 110 instructions, retail 0x80084320, the
 * THIRD COPY of the field-context singleton's constructor, and the body `atn_Lockon_-
 * updateTargetTextures` waits on (the closure pricer's chain is `that -> mem_alloc -> fn_800832AC`).
 *
 * THE THREE COPIES, and why keeping all three is the point:
 *   `fn_80082970`      (retail 0x80082970)  out of line, dispatched through town_updateInteractionPoints
 *   `mem_getAllocSize` (retail 0x80084C24)  inlined + that same town dispatch          [AP-FJ]
 *   `mem_alloc`        (retail 0x80084320)  inlined + the ALLOCATOR dispatch          [this batch]
 * The 0x1cc bytes each builds are identical by construction, and `code_test.c` compares them.
 *
 * TWO READINGS, and they agree instruction for instruction:
 *   1. the `asm` block, `src/game_field.c:206-324`;
 *   2. `python tools/port_retail.py 0x80084320 440 --follow` - 110 instructions in
 *      [0x80084320, 0x800844D8) with the tail's one `bl` named against `build/symbols.map`.
 * `build/asm_diff.py` is the mechanical form of that comparison (AP-FN's instrument).
 *
 * THE ONE THING THIS BODY HAS THAT THE SECOND COPY DOES NOT is the tail, and it is not a detail:
 *
 *     lwz  r5, 4(r3)          r5 = ctx[4]      <- the 0x20 item limit the constructor stored
 *     or   r4, r29, r29       r4 = the caller's request
 *     or   r6, r30, r30       r6 = the caller's KIND
 *     bl   0x800832AC         fn_800832AC(ctx, request, ctx[4], kind)
 *     <epilogue>              r3 is NOT touched after the call
 *
 * so `mem_alloc` RETURNS the allocator's answer (a guest pointer or 0) - the only one of the three
 * copies that returns anything at all.
 *
 * AND THE INTERLOCK THIS BODY PROVES, which is why the next batch's body is priced at 440 B rather
 * than 1 812 B: `fn_80082CAC` (the arena slicer the constructor calls) writes its two
 * sub-allocation results at **ctx+0x3c and ctx+0xcc** (retail `bctrl` @0x80082F80 / `stw r3,
 * 60(r30)` @0x80082F84 and `bctrl` @0x800831E8 / `stw r3, 204(r30)` @0x800831EC - checked in the
 * retail text, not inferred). Those two words are EXACTLY the "guards" `fn_800832AC` tests before it
 * tries the +0x38 and +0xc8 containers (`lwz r0, 60(r29)` / `lwz r0, 204(r29)` at 0x800833A0 /
 * 0x800833EC). **So after a successful constructor run the two small containers are ALWAYS tried** -
 * `ctx[0x3c]`/`ctx[0xcc]` are not flags a caller sets, they are the block POINTERS the slicer
 * carved. A cold-flag case of this kind therefore makes FIVE recorded dispatches, not three, and
 * that five is the retail's behaviour rather than a defect.
 *
 * THE SECOND GUARD BRANCH IS NOT ITS ARITHMETIC'S, and this is the trap of the batch. Both loops are
 *
 *     cmplw r9, r3 ; bc 4,0 -> skip        (lo < hi : the loop's own guard)
 *     addi  r0, r3, 15
 *     subf  r0, r9, r0                     ** Rc = 0 ** (word 7C090050 at 0x800843AC)
 *     rlwinm r0, r0, 28, 4, 31             (= >> 4, the block COUNT)
 *     mtctr r0
 *     bc 4,0 -> skip                       <- re-tests the CR0 the `cmplw` above set
 *
 * The `subf` has Rc=0, so it does NOT set CR0: the second `bc 4,0` is a redundant re-test of
 * `lo < hi`, it is NOT taken, and **the loop runs** (7 and 5 blocks). A transcription that read the
 * second branch as "skip if (hi + 15 - lo) >= 0" would drop both zero-fill loops - in `mem_alloc`,
 * in `mem_getAllocSize`, and in `fn_80082970`'s model - and every one of those copies would still
 * AGREE with the others, which is why the Rc bit is the instrument and not the comparison.
 * (Third reading: the raw word out of `build/guest_image.mem1`. The `asm` block's two `bge`s and
 * `port_retail.py`'s two `bc 4,0`s are the first two readings and neither one can see Rc.)
 * ============================================================================================= */
u32 mem_alloc(u32 request, u32 kind) {
    u32 r30 = kind;                                  /* or   r30, r4, r4             @0x80084334 */
    u32 r29 = request;                               /* or   r29, r3, r3             @0x8008433C */
    u8* ctx = (u8*)&lbl_807C709C;                    /* lis/addi r31, r8, 0x709C     @0x8008434C */
    u32 r31 = (u32)(uintptr_t)ctx;
    u32 r3, r4, r5, r6, r7, r8, r9, r0;
    int i;

    if ((s8)lbl_8087EF08 != 0)                       /* lbz ; extsb. ; bne  @0x80084340 */
        goto l_dispatch;

    r8 = (u32)(uintptr_t)&lbl_807C709C;              /* lis r8, lbl_807C709C@ha      @0x8008434C */
    r5 = (u32)(uintptr_t)&lbl_80778598;              /* lis/addi lbl_80778598@ha/@l  @0x80084350/68 */
    r7 = 0u;                                         /* li   r7, 0                   @0x80084358 */
    r9 = r31 + 0x58u;                                /* addi r9, r31, 88             @0x8008435C */
    r3 = r31 + 0xc8u;                                /* addi r3, r31, 200            @0x80084364 */
    r4 = (u32)(uintptr_t)&lbl_80732048;              /* lis/addi lbl_80732048@ha/@l  @0x80084360/6C */
    r6 = 0x20u;                                      /* li   r6, 32                  @0x80084370 */
    r0 = 8u;                                         /* li   r0, 8                   @0x80084374 */

    tls_be32_st(ctx + 0x0u, r7);                     /* stw r7, 28828(r8)            @0x8008437C */
    tls_be32_st(ctx + 0x4u, r6);                     /* stw r6, 4(r31)               @0x80084380 */
    tls_be32_st(ctx + 0x38u, r5);                    /* stw r5, 56(r31)              @0x80084384 */
    tls_be32_st(ctx + 0x3cu, r7);                    /* stw r7, 60(r31)              @0x80084388 */
    tls_be32_st(ctx + 0x40u, r4);                    /* stw r4, 64(r31)              @0x8008438C */
    tls_be32_st(ctx + 0x44u, r0);                    /* stw r0, 68(r31)              @0x80084390 */
    tls_be32_st(ctx + 0x50u, r7);                    /* stw r7, 80(r31)              @0x80084394 */
    tls_be32_st(ctx + 0x54u, r7);                    /* stw r7, 84(r31)              @0x80084398 */
    tls_be32_st(ctx + 0x48u, r7);                    /* stw r7, 72(r31)              @0x8008439C */
    tls_be32_st(ctx + 0x4cu, r7);                    /* stw r7, 76(r31)              @0x800843A0 */

    /* cmplw r9, r3 ; bc 4,0 -> skip @0x800843A4 ; count = ((r3 + 15) - r9) >> 4 = 7 */
    if (r9 < r3) {
        r0 = r3 + 15u;                               /* addi r0, r3, 15              @0x800843A8 */
        r0 = r0 - r9;                                /* subf r0, r9, r0   (Rc=0)     @0x800843AC */
        r0 = r0 >> 4;                                /* rlwinm r0, 28, 4, 31         @0x800843B0 */
        for (i = 0; i < (int)r0; ++i) {              /* mtctr ; bc 4,0 (same CR0) ; bdnz @0x800843B4 */
            tls_be32_st((u8*)(uintptr_t)(r9 + 0x8u), r7);    /* stw r7, 8(r9)  @0x800843BC */
            tls_be32_st((u8*)(uintptr_t)(r9 + 0xcu), r7);    /* stw r7, 12(r9) @0x800843C0 */
            tls_be32_st((u8*)(uintptr_t)(r9 + 0x0u), r7);    /* stw r7, 0(r9)  @0x800843C4 */
            tls_be32_st((u8*)(uintptr_t)(r9 + 0x4u), r7);    /* stw r7, 4(r9)  @0x800843C8 */
            r9 += 0x10u;                                     /* addi r9, r9, 16 @0x800843CC */
        }
    }

    r7 = r31 + 0xe8u;                                /* addi r7, r31, 232            @0x800843D4 */
    r3 = r31 + 0x138u;                               /* addi r3, r31, 312            @0x800843D8 */
    r6 = (u32)(uintptr_t)&lbl_80778560;              /* lis/addi lbl_80778560@ha/@l  @0x800843DC/EC */
    r4 = (u32)(uintptr_t)&lbl_80732088;              /* lis/addi lbl_80732088@ha/@l  @0x800843E0/F0 */
    r5 = 0u;                                         /* li   r5, 0                   @0x800843E4 */
    r0 = 6u;                                         /* li   r0, 6                   @0x800843E8 */

    tls_be32_st(ctx + 0xc8u, r6);                    /* stw r6, 200(r31)             @0x800843F8 */
    tls_be32_st(ctx + 0xccu, r5);                    /* stw r5, 204(r31)             @0x800843FC */
    tls_be32_st(ctx + 0xd0u, r4);                    /* stw r4, 208(r31)             @0x80084400 */
    tls_be32_st(ctx + 0xd4u, r0);                    /* stw r0, 212(r31)             @0x80084404 */
    tls_be32_st(ctx + 0xe0u, r5);                    /* stw r5, 224(r31)             @0x80084408 */
    tls_be32_st(ctx + 0xe4u, r5);                    /* stw r5, 228(r31)             @0x8008440C */
    tls_be32_st(ctx + 0xd8u, r5);                    /* stw r5, 216(r31)             @0x80084410 */
    tls_be32_st(ctx + 0xdcu, r5);                    /* stw r5, 220(r31)             @0x80084414 */

    /* cmplw r7, r3 ; bc 4,0 -> skip @0x80084418 ; count = ((r3 + 15) - r7) >> 4 = 5 */
    if (r7 < r3) {
        r0 = r3 + 15u;                               /* addi r0, r3, 15              @0x8008441C */
        r0 = r0 - r7;                                /* subf r0, r7, r0   (Rc=0)     @0x80084420 */
        r0 = r0 >> 4;                                /* rlwinm r0, 28, 4, 31         @0x80084424 */
        for (i = 0; i < (int)r0; ++i) {
            tls_be32_st((u8*)(uintptr_t)(r7 + 0x8u), r5);    /* stw r5, 8(r7)  @0x80084430 */
            tls_be32_st((u8*)(uintptr_t)(r7 + 0xcu), r5);    /* stw r5, 12(r7) @0x80084434 */
            tls_be32_st((u8*)(uintptr_t)(r7 + 0x0u), r5);    /* stw r5, 0(r7)  @0x80084438 */
            tls_be32_st((u8*)(uintptr_t)(r7 + 0x4u), r5);    /* stw r5, 4(r7)  @0x8008443C */
            r7 += 0x10u;                                     /* addi r7, r7, 16 @0x80084440 */
        }
    }

    field_initContext((void*)(uintptr_t)(r31 + 0x138u));   /* addi r3,r31,312 ; bl @0x80084448 */
    field_initContext((void*)(uintptr_t)(r31 + 0x150u));   /* @0x80084450 */
    field_initContext((void*)(uintptr_t)(r31 + 0x168u));   /* @0x80084458 */
    field_initContext((void*)(uintptr_t)(r31 + 0x180u));   /* @0x80084460 */
    field_initContext((void*)(uintptr_t)(r31 + 0x198u));   /* @0x80084468 */
    tls_be32_st(ctx + 0x1b0u, 0u);                   /* li r0,0 ; stw r0, 432(r31)   @0x80084474 */
    fn_80082CAC((void*)(uintptr_t)r31);              /* or r3,r31 ; bl fn_80082CAC   @0x8008447C */
    /* __register_global_object(&lbl_807C709C, dungeon_destroyContext, &lbl_807C7090) @0x80084498 */
    tls_register_global_object((void*)(uintptr_t)r31,
                               (void*)(uintptr_t)TLS_ADDR_DESTROY_CONTEXT,
                               (u8*)&lbl_807C7090);
    *(u8*)&lbl_8087EF08 = 1u;                        /* li r0,1 ; stb r0,-26552(r13) @0x800844A0 */

l_dispatch:
    r3 = (u32)(uintptr_t)ctx;                        /* lis/addi r3, 0x709C          @0x800844A4/AC */
    r4 = r29;                                        /* or   r4, r29, r29            @0x800844A8 */
    r6 = r30;                                        /* or   r6, r30, r30            @0x800844B0 */
    r5 = tls_be32_ld(ctx + 0x4u);                    /* lwz  r5, 4(r3)               @0x800844B4 */
    return fn_800832AC((void*)(uintptr_t)r3, r4, r5, r6);   /* bl fn_800832AC         @0x800844B8 */
    /* the epilogue (@0x800844BC..0x800844D4) restores r29/r30/r31/lr and does NOT touch r3: the
     * allocator's return value IS this body's return value. */
}
