#ifndef TLS_GUEST_API_H
#define TLS_GUEST_API_H

/* =============================================================================================
 * 5c.46 AP-FA: DECISION (c) - THE GUEST FUNCTION PROTOTYPES, IN ONE PLACE.
 *
 * The problem, measured. `tools/port_split.py` removed every PowerPC `asm` body from a compiled
 * unit and left a DECLARATION behind, generated from nothing but the name - so the tree holds
 *   `extern void PSVECMag(void);`             in 231 units,
 *   `extern f32  PSVECMag(const void *v);`   in 1 unit (`game_scene.c`, hand-fixed),
 * and 990/990 compiles because each unit's declaration agrees with its own (absent) call sites.
 * That is the `__fabs` shape (AP-EZ lesson (lll)): a signature the compiler cannot check, which
 * compiles and produces wrong codegen the moment a body exists. Here the census is sharper than
 * `__fabs` and worth writing down exactly, because it decides how the header must be used:
 *
 *   symbol            (void) declarations   correct declarations   CALL SITES
 *   PSVECDotProduct        112                    0                1  - `PSVECDotProduct();`
 *   PSVECSquareMag         222                    1                1  - `PSVECSquareMag(v)` (correct)
 *   PSVECMag               231                    1                1  - `PSVECMag(v)`       (correct)
 *   PSMTXMultVec           322                    1                1  - `PSMTXMultVec(m, v, v)` (correct)
 *   PSMTXQuat                9                    0                1  - `PSMTXQuat();`
 *
 * (Measured by `python tools/port_code_proto.py`, which is the tool that must keep this table
 * honest: it parses THESE prototypes and censuses the tree against them.)
 *
 * So the `(void)` declarations are INERT (that unit never calls the symbol) and the three call
 * sites that exist all sit in units that already carry the correct prototype - which is why the
 * link is exact with no declaration rewritten. Two call sites CANNOT be made correct by any
 * transform, because the decompiled body passes NO ARGUMENTS (`game_stage_bgm.c:1338`'s
 * `vec3_dot()` and `game_quest_reward.c:108`): those are decompilation defects in a wrapper, they
 * are REFUSED and named by `tools/port_code_proto.py`, and inventing arguments for them would be
 * a guess wearing a repair's clothes.
 *
 * WHY A FORCE-INCLUDE IS NOT THE MECHANISM FOR THESE FIVE, stated because it is the obvious idea
 * and it FAILS MEASURED: force-including `f32 PSVECMag(const void *)` into the tree is a
 * redefinition error in all 230 units that declare `(void)` (C11 6.7p4), so the 990/990 would
 * break on 230 files before any of the port ran. The header below is therefore force-included into
 * the PORT'S OWN units (`tools/port_platform.py` adds `-include tls_guest_api.h` for
 * `port/code/`), which is where the `__fabs` lesson actually applies - new code with no visible
 * prototype - and the TREE'S side is CHECKED rather than edited: `tools/port_code_proto.py`
 * classifies every declaration and every call site of every implemented symbol and prints
 *     implemented = compatible call sites + refused call sites + declaration-only units
 * with the refusals named. That is the (c) decision: ONE canonical signature, a check that the
 * tree agrees where it matters, and a named refusal where the tree cannot.
 * ============================================================================================= */

#include "tls_port_types.h"

#ifdef __cplusplus
extern "C" {
#endif

/* ---- guest DATA the transliterated bodies read (placed by tools/port_defsym.py; the values come
 * from the RETAIL image, so a read must go through the big-endian accessor - `tls_bef32_ld`). */
extern f32 lbl_80888550;   /* 1.0  - PSMTXQuat's `lfs f1`   (0x3F800000 in orig/main.dol) */
extern f32 lbl_80888578;   /* 0.5  - PSVECMag's `lfs f4`    (0x3F000000) */
extern f32 lbl_8088857C;   /* 3.0  - PSVECMag's `lfs f3`    (0x40400000) */
/* 5c.46 AP-FL: PSMTXConcat's `psq_l f31, 0(r6)` pair - {0.0, 1.0} in the image, the affine "1"
 * the three `ps_madds1 fN, f31, fM, ...` steps broadcast from the ODD half. */
extern f32 lbl_8087E7B8[2];

/* ---- vec.c (GEKKO paired-single vector math; body: src/vec.c's `asm` block) ----------------- */
f32  PSVECDotProduct(const void *a, const void *b);
f32  PSVECSquareMag(const void *v);
f32  PSVECMag(const void *v);

/* ---- mtx.c --------------------------------------------------------------------------------- */
/* 5c.46 AP-FL: `PSMTXConcat` - the affine product. The tree's own `asm` block declares it
 * `void PSMTXConcat(const void* a, const void* b, void* ab)` (`src/PSMTX.c:43`), so its arity and
 * types are the tree's, not a choice. Its one `lfs`-class read is the PAIR at lbl_8087E7B8. */
void PSMTXMultVec(const void *m, const void *src, void *dst);
void PSMTXQuat(void *m, const void *q);
void PSMTXConcat(const void *a, const void *b, void *ab);

/* 5c.46 AP-FL: `game_minimap.c`'s two matrix bodies. The tree declares both `(void)` (the bodies
 * were removed with the `asm` block, so the slot list was lost), so the port's arity here is
 * derived from the BODIES and from the tree's own call sites:
 *   - `atn_Matrix_copy` reads r4 and writes r3, and `src/game_audio_env_echo.c`'s call site puts the
 *     source in r4 and the object's field in r3 -> (dst, src).
 *   - `atn_Matrix_concat` ROTATES r3 and r5 before tail-calling PSMTXConcat, so (ab, b, a) with the
 *     result in the FIRST slot. `port_code_proto.py` will read these as zero call sites (the names
 *     are called only from `asm` bodies), which is why they carry their evidence here. */
void atn_Matrix_copy(void *dst, const void *src);
void atn_Matrix_concat(void *ab, const void *b, const void *a);

/* ---- focus.c ------------------------------------------------------------------------------- */
/* 5c.46 AP-FM: `game_focus.c`'s matrix-array walker. The tree declares it `(void)` in 30 units
 * and NEVER calls it from C, so - exactly like the three names above - the five slots come from the
 * instruction stream plus the ONE caller (`src/game_compass.c:543`), which is the whole evidence:
 *   r3 = the DESTINATION array (the caller passes `lis r3, 0xe000`, i.e. 0xE0000000, the locked L1
 *        scratchpad this layer maps - see the platform layer's part 6);
 *   r4 = source array A, r5 = source array B (both advance by one Mtx per iteration);
 *   r6 = the COUNT (`mr r6, r3` after `bl area_getAreaId`, so the retail's count is an AREA ID);
 *   r7 = ONE parent matrix that does NOT advance.
 * The body is `out[i] = parent * (B[i] * A[i])`, and the ORDER is the instruction stream's: the
 * first `bl PSMTXConcat` is (r30, r31, r27) = (B, A, out). `port_code_proto.py` reads zero call
 * sites for it, which is why the evidence lives here. */
void fn_8009A490(void *dst, const void *a, const void *b, u32 count, const void *parent);
/* 5c.46 AP-FO: `fn_8009A504` - the INDEXED sibling of `fn_8009A490` in the same unit (and the same
 * caller, `atn_Model_updateMatrices`, on its other path). Six slots, read out of the body:
 *   r3 = the destination array, r4 = source A (advances), r5 = source B (INDEXED, fixed),
 *   r6 = the INDEX array (one word per iteration), r7 = the COUNT, r8 = one fixed parent matrix.
 * The body is `out[i] = parent * (B[idx[i]] * A[i])`, and the index is multiplied by 0x30 with a
 * SIGNED `mulli` and never bounds-checked - a negative or huge index wraps. */
void fn_8009A504(void *out, const void *a, const void *b, const u32 *idx, u32 count, const void *parent);

/* =============================================================================================
 * 5c.46 AP-FB (BATCH 1): THE INTEGER / POINTER CLASS. The five above are GEKKO paired-single
 * math; these seven are the OTHER shape the remaining queue is made of - a leaf that touches a
 * GLOBAL by absolute address, tests a word, and returns a word or stores one. Every one of them
 * was taken by measured share and PRICED FOR DEPENDENCE FIRST: all seven call nothing, so none of
 * them waits behind another of the 184 (the queue is a dependency graph, not a flat list). The
 * queue's head by share, `fn_805ED2C0` (0.513 %), was priced and REFUSED this batch - see
 * `docs/PHASE1_CODE_LAYER.md` section 9: it is 1 536 `dcbz_l`/`dcbst` instructions over the
 * locked L1 scratchpad, and the reference's `ppc_dcbz_l` carries a machine-check exception that
 * this layer has no model for.
 *
 * THE ADDRESSES BELOW ARE THE DECOMP'S OWN `lbl_<ADDR>` NAMES, which is why the data layer places
 * them by name with no derivation: the name IS the address, and `tools/port_defsym.py` prints them
 * as NEWLY undefined on the first link after these bodies land. That is the AP-FA shape (it
 * introduced and supplied three; this batch introduces seven) and it is why the batch's data
 * consequence is a printed line rather than an assumption.
 * --------------------------------------------------------------------------------------------- */

/* ---- guest DATA the seven bodies read or take the address of --------------------------------- */
extern f32 lbl_80880C98;   /* 0.0 - fn_800A08E0's `lfs f1, -30984(r2)`  (== r2 - 30984) */
extern f32 lbl_80880C9C;   /* 1.0 - fn_800A08E0's `lfs f0, -30980(r2)`  (== r2 - 30980) */
extern f32 lbl_808883DC;   /* 0.0 - fn_805B6934's fallback `lfs f1, lbl_808883DC` */
extern u8  lbl_807CA2D8;   /* the GX vertex-cache hook fn_805E09A0 publishes */
extern u8  lbl_807C9AA0;   /* the audio-mix state block (fn_805B6934/58 read it by offset) */
extern u8  lbl_807C2710;   /* the net-SDK 025 block (fn_806D4030 reads 0x68/0x6c) */
extern u8  lbl_8078FD70;   /* the LoadHandle vtable whose ADDRESS the constructor stores */

/* ---- game_gauge.c: 1 word + 10 single-precision stores, from the two .sdata2 constants -------- */
void fn_800A08E0(void *obj);

/* ---- game_drv_gx_vertex_cache.c: `*(u32 *)0x807CA2D8 = value` --------------------------------- */
void fn_805E09A0(u32 value);

/* ---- game_net_sdk_025.c: out[0] = g[0x6c] ; return g[0x68] ----------------------------------- */
u32 fn_806D4030(void *out);

/* ---- game_drv_audio_mix.c: g[0xa0] ? g[0x4c] : lbl_808883DC  /  g[0xa0] ? g[0x50] : 0 --------- */
f32 fn_805B6934(void);
u32 fn_805B6958(void);

/* ---- game_boss_cocoon_shockwave.c: obj[0] = &vtable ; obj[4] = 0  /  obj->p ? p->[0x48] : 0 --- */
void atn_LoadHandle_constructor(void *obj);
u32 atn_LoadHandle_getData(const void *obj);

/* =============================================================================================
 * 5c.46 AP-FD (BATCH 2): THE FIRST NON-LEAF.
 *
 * Every body above is a LEAF, and that is why the mechanism looked complete: a leaf needs only
 * tls_ps / tls_bef32 / tls_be32 and two guest addresses. `town_updateInteractionPoints` (828 B,
 * 0.032 %, READY, boot layer 3) is the queue's head by DEPENDENCE - the 16 symbols behind
 * `dtor_80084684` wait on it - and it is SEVEN `bctrl`s through vtable slots read out of guest
 * memory, so landing it needed a model the layer did not have: `port/include/tls_guest_call.h`.
 *
 * `field_initContext` (40 B) is landed with it because the destructor's closure reaches it
 * (`port/code/town.c`'s tail note prices that closure at 7 bodies / 3 612 bytes, which is why
 * `dtor_80084684` itself is REFUSED this batch rather than half-landed).
 * --------------------------------------------------------------------------------------------- */

/* ---- guest DATA the two bodies read (placed by tools/port_defsym.py; lbl_<ADDR> = by name) -- */
extern u8  lbl_807785D8;   /* the field-context vtable whose ADDRESS field_initContext stores */

/* ---- game_town.c: the seven-region container update, under the object's own mutex ------------
 * THE SECOND PARAMETER IS A GUEST POINTER, and `tools/port_code_proto.py` proved it: the tree's one
 * call site is `game_depth.c:163  town_updateInteractionPoints(heap, buffer);`, and the first
 * version of this table declared the slot `u32 id` - ABI-correct (the body only ever compares r4 as
 * an unsigned 32-bit quantity) and semantically wrong. The object `fn_80082970` builds is a set of
 * ARENAS (`fn_80082CAC` hands each one a slice of MEM1/MEM2), so r4 is an arena-owned ADDRESS.
 * Declared the way the tree and the call site do; the body narrows it to u32 inside, because a guest
 * pointer is four bytes. */
void town_updateInteractionPoints(void *container, void *value);

/* ---- game_field.c: six stores and one vtable address ---------------------------------------- */
void field_initContext(void *context);

/* ---- game_town.c (AP-FN): the field context's ALLOCATOR -------------------------------------
 * `fn_800832AC(self, request, arg3, kind)` - 872 PPC bytes, retail 0x800832AC, 218 instructions, and
 * the body `mem_alloc` dispatches into. The tree declares it `(void)` and never calls it from C, so
 * the four slots come from the BODY plus its one caller (`mem_alloc`'s tail:
 * `fn_800832AC(&lbl_807C709C, r29, ctx[4], r30)`, i.e. `(ctx, request, arg3, kind)`).
 *   r3 = the context, r4 = the requested SIZE (compared with 0x60/0x40, UNSIGNED), r5 = a value
 *        threaded straight through to the callee (`ctx[4]` = 0x20 when mem_alloc calls), and
 *   r6 = the CLASS (`0xd`, `0xe`, `0x9` are special-cased; anything else walks the container order).
 * It RETURNS the callee's result (`u32`), which is why the port returns u32 rather than void. */
u32 fn_800832AC(void *self, u32 request, u32 arg3, u32 kind);

/* =============================================================================================
 * 5c.46 AP-FF (BATCH 4): THE COCOON-SHOCKWAVE UNIT'S REMAINING QUEUE ENTRIES.
 *
 * `atn_LoadHandle_getName` (28 B) completes the LoadHandle wrapper AP-FB started,
 * `shockwave_freeEmitter` (68 B) is its counterpart, and `fn_804730E4` (32 B) is the
 * reference-counted destructor the free path calls. **128 PPC bytes, three bodies, and
 * `port_chain.py` reads zero symbols outside them** - the cheapest closed closure in the queue.
 *
 * `lbl_8087F518` is the one data symbol: the manager pointer `fn_804730E4` loads, which the RETAIL
 * text reaches as `lwz r3, -25000(r13)` - and `_SDA_BASE_` (0x808856C0) minus 25000 IS 0x8087F518,
 * so the SDA pair derived in AP-FA is cross-checked by a fourth function it was not derived from.
 * --------------------------------------------------------------------------------------------- */

/* ---- guest DATA ------------------------------------------------------------------------------- */
extern u8  lbl_8087F518;

/* ---- game_boss_cocoon_shockwave.c / game_boss_cocoon_rush.c ---------------------------------- */
const char *atn_LoadHandle_getName(const void *handle);

/* 5c.46 AP-GS (BATCH 43): `atn_LoadHandle_getStatus` - retail 0x80473EFC, 28 B, 7 instructions,
 * `src/game_boss_cocoon_shockwave.c:413`, `port/code/cocoon_shockwave.c`. The FOURTH LoadHandle member
 * and a CITATION SHIFT from the line above: the handle's payload pointer at +4, a null guard, then
 * **`lbz r3, 4(r3)`** - the status BYTE - where `getName` has `addi r3, r3, 6`. The two bodies are
 * sixteen bytes apart and their first four instructions are identical. `lbz` reads the MOST
 * SIGNIFICANT byte of the word at +4, so a case must plant `byte << 24` and not the byte. */
u32 atn_LoadHandle_getStatus(const void *handle);
/* 5c.46 AP-GT (BATCH 44): `fn_80477FA4` - retail 0x80477FA4, 28 B, 7 instructions,
 * `src/game_event_cutscene_cam.c`, `port/code/event_cutscene_cam.c`. A handle getter:
 * `handle->payload ? payload[100 / 4] : 0` - i.e. the word at payload+100. **It is ONE OF FOUR
 * ADJACENT 28-BYTE BODIES** (0x80477FA4/FC0/FDC/FF8, exactly 0x1C apart) whose instruction streams are
 * identical except for that ONE immediate: +96, +100, +104, +108 - a 4-byte-stride window at
 * payload+96..+111, in an address order that is NOT the offset order. The tree declares it
 * `(void)`; this prototype returns `u32`. */
u32 fn_80477FA4(const void *handle);

/* 5c.46 AP-GU (BATCH 45): `fn_80477FC0` - retail 0x80477FC0, 28 B, 7 instructions, the SAME
 * family: `handle->payload ? payload[108 / 4] : 0`, i.e. `lwz r3, 108(r3)` where its sibling
 * above has `100`. One immediate apart, and its three wrong displacements ARE the other three
 * bodies - including `fn_80477FA4` itself. */
u32 fn_80477FC0(const void *handle);

/* 5c.46 AP-GV (BATCH 46): the family’s LAST TWO - `fn_80477FDC` (retail 0x80477FDC, 28 B, 7
 * instructions, `lwz r3, 96(r3)`) and `fn_80477FF8` (retail 0x80477FF8, 28 B, 7 instructions,
 * `lwz r3, 104(r3)`). With them all four bodies of the `payload+96..+111` window are native. */
u32 fn_80477FDC(const void *handle);
u32 fn_80477FF8(const void *handle);
void shockwave_freeEmitter(void *handle);
void fn_804730E4(void *obj);

/* =============================================================================================
 * 5c.46 AP-FE (BATCH 3): THE QUEUE'S SHARED DEPENDENCY LAYER.
 *
 * `str_findChar` (460 B, 0.152 % of the timeline) is called by **397 of the 15 499 `asm` bodies**,
 * and `strlen` - which it calls - by **523**. Neither is in the 176 the link reports, because the
 * 990 transformed C units never call them; a ranking by measured share over the link's missing set
 * therefore cannot see that this is the layer the rest of the queue stands on. `atn_Model_findBoneIndex`
 * (156 B) is the body that calls it, and AP-FC's graph lists it as the one blocker of
 * `dialog_renderWindow`.
 *
 * The pair is a CRC-32 (MSB-first, polynomial 0x04C11DB7) over a bone NAME and a table search for
 * the entry that caches it. `port/code/strings.c` states the CRT substitution policy (the host's
 * `strlen` IS the guest's, whose retail body at 0x8069533C is a 4-instruction byte loop) and the
 * `clrlslwi` macro ambiguity the retail text resolved.
 * --------------------------------------------------------------------------------------------- */

/* ---- guest DATA: the 256-entry CRC table the string hash indexes (values from the image) ------ */
extern u8  lbl_807348A0;

/* ---- game_sky.c: u32 crc32_msbfirst(const char* s) ; returns ~crc ---------------------------- */
u32 str_findChar(const void *s);

/* ---- game_compass.c: the model's bone-table lookup; -1 when absent ---------------------------
 * The prototype is the TREE's (`extern s32 atn_Model_findBoneIndex(void*, u32, int);` in the 990
 * units, called at `game_manager.c:240` with three arguments), so the middle slot is `u32` even
 * though the value is an address - it is handed straight to `str_findChar`. */
s32 atn_Model_findBoneIndex(void *model, u32 bone_id, int slot);

/* =============================================================================================
 * 5c.46 AP-FG (BATCH 5): THE DESTRUCTOR'S CLOSURE - `dtor_80084684` and the five bodies it owes.
 *
 * **1 336 instructions / 2 744 PPC bytes**, and it is the queue's single internal fan-in point: all
 * 16 BLOCKED symbols call the destructor's guard. Four of the five bodies are NOT in the link's
 * 173 (nothing in the 990 C units calls them; only an `asm` body does), which is AP-FD's finding
 * arriving in its final form - `port_chain.py` is what sees them.
 *
 * THE ADDRESSES BELOW ARE `lbl_<ADDR>` NAMES, so the data layer places them by name with no
 * derivation (AP-FA's shape). There are TWELVE of them, the largest single-batch introduction the
 * layer has made, and the first link after these bodies land must print them as its own
 * `NEWLY undefined (n)` line.
 * --------------------------------------------------------------------------------------------- */

/* ---- guest DATA ------------------------------------------------------------------------------- */
extern u8  lbl_8087EF08;   /* the field-context one-shot flag; the retail reads it `-26552(r13)`    */
extern u8  lbl_807C709C;   /* THE SINGLETON - 0x1CC bytes of field context (symbols.map agrees)     */
extern u8  lbl_807C7090;   /* the 12-byte destructor-chain node, IMMEDIATELY BELOW lbl_807C709C     */
extern u8  lbl_80778598;   /* the +0x38 sub-container's vtable                                       */
extern u8  lbl_80732048;   /* the +0x40 item table: 8 entries x 8 bytes                              */
extern u8  lbl_80778560;   /* the +0xc8 sub-container's vtable                                       */
extern u8  lbl_80732088;   /* the +0xd0 item table: 6 entries x 8 bytes                              */
extern u8  lbl_807320F4;   /* the arena NAME strings the allocator is handed (+1, +0xf, +0x14, ...) */
extern u8  lbl_80778550;   /* stored at singleton +0x8 and +0x18                                      */
extern u8  lbl_80778558;   /* stored at singleton +0x28                                               */
extern u8  lbl_807C80B0;   /* the texture-cache header: {0xB0B0, 0x1000, 0x10000, -1, 0x200000, 4}   */
extern u8  lbl_807C80C8;   /* the cache's first block (its +0x1b4 is written by fn_8022AB18)         */

/* ---- game_field.c ----------------------------------------------------------------------------- */
/* `dtor_80084684(void* arg)` - the lazy constructor; `arg` is what town_updateInteractionPoints
 * receives as its second slot, i.e. an arena-owned ADDRESS (AP-FD's own finding, kept). */
void  dtor_80084684(void *arg);
/* `fn_80084EE8(block, lo, size, name)` - the fourth slot (the name) is DEAD in the body. */
void  fn_80084EE8(void *block, void *lo, u32 size, const void *name);

/* ---- game_dungeon.c --------------------------------------------------------------------------- */
/* The field-context constructor, returning `self` as the retail does. */
void *fn_80082970(void *self);
/* The arena slicer; TWO guest indirect calls through the sub-containers' vtable slot +0xc. */
void  fn_80082CAC(void *self);

/* ---- game_res_texture.c ----------------------------------------------------------------------- */
/* The block allocator. Returns the payload (`ptr`-aligned), or 0 for a size <= 0x1f8. */
void *fn_8022AB18(void *ptr, u32 size, u32 arg3);

/* ---- the ADDRESS-TAKEN sixth body and its two callees, LANDED IN AP-FH -----------------------
 * Retail 0x80082BE0 / 0x80084E78 / 0x8022ADB8 — **344 PPC bytes**, and `dungeon_destroyContext` is
 * present in NO symbol table, so the retail text (via the `lis`/`addi` pair in `dtor_80084684`) is
 * its only source. AP-FG refused them with a measured price of 2 bodies / 140 B for the callees;
 * this batch pays it.
 *
 * The two-argument shape is the BODY's, not the tree's `(void)` declaration: `dungeon_destroyContext`
 * reads r4 as a SIGNED flag (`cmpwi r31,0 ; ble`), and `__destroy_global_chain` calls it through
 * `(void (*)(void*, short))` with -1. The `(void)` declarations in the tree are INERT (nothing
 * calls it by name), which is why the census stays clean. */
void *fn_80084E78(void *ctx, void *flag);
u32   fn_8022ADB8(void *arena);
void  dungeon_destroyContext(void *self, void *flag);

/* =============================================================================================
 * 5c.46 AP-FI (BATCH 7): THE HID0 TRIO - a DECISION with an instrument instead of a comparison.
 *
 * `DCEnable` (20 B), `ICEnable` (20 B), `ICFlashInvalidate` (16 B): **56 PPC bytes**, on the BOOT
 * PATH at layer 3, and refused since AP-FC because the chunks render `mfhid0`/`mthid0` as
 * `ppc_fallback_instruction` - **which returns from the block**, so the reference's `DCEnable` is
 * `ppc_memory_fence(); return;` and never even executes the `ori` between them.
 *
 * So the port takes the HARDWARE's side and these three get **no case kind**: the comparison's rule
 * is "the port agrees with the reference model", and here agreement would mean writing nothing. The
 * proof is `port/code/code_test.c`'s `test_hid0_trio()`, which states each body's effect on the
 * modelled register, the three bit positions, and idempotence. `port/code/cache.c` holds that
 * argument in full. */
void DCEnable(void);
void ICEnable(void);
void ICFlashInvalidate(void);

/* =============================================================================================
 * 5c.46 AP-FJ (BATCH 8): TWO PROTOTYPES, AND BOTH OF THEM ARE THE BODY'S RATHER THAN THE TREE'S.
 *
 * `fn_805ED2C0(void)` - the locked-cache enable. 204 PPC bytes, retail 0x805ED2C0, the queue's HEAD
 * BY SHARE (0.513 %). Its one call site in `src/` is `fn_805ED390`, which is itself an `asm` body, so
 * the tree declares it in `src/OSCache.c` and never calls it from a compiled unit - a `(void)` shape
 * on both sides, and 0 case-site pressure.
 *
 * `mem_getAllocSize(void *arg)` - THE NAME IS THE TREE'S AND IT IS WRONG: the body at retail
 * 0x80084C24 is the field-context singleton's constructor, and it reads r3 (it hands it to
 * `town_updateInteractionPoints` as the arena-owned address - AP-FD's second-slot finding). Hundreds
 * of units declare `extern void mem_getAllocSize(void);` and used to call it from `asm` bodies that
 * `port_split.py` removed, so those declarations are INERT (nothing calls it in the 990) and the
 * one-slot prototype here is the body's, exactly as `dungeon_destroyContext`'s two-slot shape is
 * (AP-FH). The declarations are read by `tools/port_code_proto.py` as `(void) N inert`, not as
 * incompatibilities - measured this batch, because `N` is in the hundreds.
 * ============================================================================================= */
void fn_805ED2C0(void);
void mem_getAllocSize(void *arg);

/* =============================================================================================
 * 5c.46 AP-FK (BATCH 9): ONE PROTOTYPE, AND THE THREE CALLEES IT DELIBERATELY DOES NOT LIST.
 *
 * `fn_800D6898(self, obj, index)` - 272 PPC bytes, retail 0x800D6898, the #2 body by share
 * (0.290 %), REFUSED from AP-FB to AP-FJ on a premise that was false (its callees are three C
 * accessors in `src/GXTexture.c`, already `T` in the 990 tree). It returns a GUEST POINTER (0 or an
 * address inside `self`), so it is `u32` here - AP-EY's pass 3, in a return type this time.
 *
 * `fn_806163B0` / `fn_80616400` / `fn_80616430` are NOT declared in this table: they are the TREE's
 * bodies, borrowed the way `OSArena.c`'s getters are, and a declaration here would make
 * `port_code_proto.py` demand a definition the port must not supply (AP-FG's note on the arena pair,
 * same reason). `port/code/depth.c` declares them itself. */
u32 fn_800D6898(void *self, void *obj, u32 index);

/* ---- the arena pair the two bodies call: the TREE's own bodies in src/OSArena.c ----------------
 * NOT declared here, deliberately. `src/OSArena.c` is not in `port/exclude.txt`, so the 990 tree
 * already defines all four getters and `port/code/dungeon.c` reaches them through `tls_platform.h`
 * (-> `revolution/os.h` -> `revolution/os/OSArena.h`), which is the SDK's own prototype. A copy
 * here would be a promise this header's census would have to see a DEFINITION for - and the
 * definition is in the tree, not in `port/code/`. `tools/port_code_proto.py` reads
 * `28 implemented = 24 defined + 4 not` if these four are listed; it reads `24 = 24 + 0` without
 * them, which is the honest count: the layer supplies 24 bodies and BORROWS four.
 *
 * The VALUES are the part the layer owes, and `port/platform/tls_platform_boot.h`'s
 * `tls_boot_apply_arena()` is where they are published. */

/* =============================================================================================
 * 5c.46 AP-FP (BATCH 14): ONE PROTOTYPE, AND IT IS THE THIRD COPY OF A BODY ALREADY HERE TWICE.
 *
 * `mem_alloc(request, kind)` - 440 PPC bytes, retail **0x80084320**, 110 instructions, the ONLY body
 * left in front of `atn_HUD_projectWorldPoints`'s closure beyond `atn_Lockon_updateTargetTextures`
 * (`mem_alloc` -> `fn_800832AC`, both native after this batch).
 *
 * The tree declares it `void mem_alloc(void)` in every unit that mentions it (1 216 `bl mem_alloc`
 * sites, all of them `asm` bodies `port_split.py` removed) and its own definition in
 * `src/game_field.c` is `asm void mem_alloc(void)`, so - exactly like `mem_getAllocSize` - those
 * declarations are INERT and the two slots here are the BODY's:
 *   r3 = the requested SIZE (handed to `fn_800832AC` as its `request`, compared UNSIGNED with
 *        0x60/0x40 there),
 *   r4 = the CLASS (`kind`, the value `fn_800832AC` special-cases as 0xd/0xe/0x9).
 * It RETURNS the allocator's answer: the epilogue does not touch r3, so `mem_alloc`'s return value
 * IS `fn_800832AC`'s. The other two copies return nothing, which is why this is `u32` rather than
 * `void` - the value is a case's compared output.
 *
 * NOT a re-derivation: `dungeon.c` says which registers hold what and quotes the retail words. */
u32 mem_alloc(u32 request, u32 kind);

/* =============================================================================================
 * 5c.46 AP-FQ (BATCH 15): `atn_Lockon_updateTargetTextures` - 628 PPC bytes, retail 0x800954DC,
 * 0.282 % of the accepted timeline, and the last leaf of `atn_HUD_projectWorldPoints`'s closure
 * that is not `atn_Model_updateMatrices` itself.
 *
 * The tree declares it `void atn_Lockon_updateTargetTextures(void)` (`src/game_lockon.c:80`, inert -
 * its only caller is the `asm` body `atn_Model_updateMatrices`), so the FOUR slots are the BODY's:
 *   r3 = the lockon context (reads +0x104 the target COUNT, +0x108 the pointer-array, +0x130 the
 *        index-array),
 *   r4 = the TARGET pointer, stored into every updated entry's +4 (and skipped entirely when 0),
 *   r5 = a TWO-FLOAT vector whose [0] and [4] go into the record's +0xc and +0x10,
 *   f1 = the ALPHA float, stored at the record's +0 and +4 (`fmr f25, f1` at 0x80095528).
 * A float argument travels in f1, so it is LAST in the prototype - the integer registers are filled
 * first by the ABI, and getting that order wrong would move one pointer into f1's slot.
 *
 * The five `.sdata2` floats it initialises every fresh record with. Measured out of `orig/main.dol`:
 * {1.0, 1.0, 0.0, 0.0, 0.0} - and the three zeros are why the case set poisons a record before the
 * body writes it: a 0.0 initialisation is only distinguishable from "never written" by the poison. */
extern f32 lbl_80880B88;   /* 1.0 - `lfs f27, -31256(r2)` */
extern f32 lbl_80880B8C;   /* 1.0 - `lfs f28, -31252(r2)` */
extern f32 lbl_80880B90;   /* 0.0 - `lfs f29, -31248(r2)` */
extern f32 lbl_80880B94;   /* 0.0 - `lfs f30, -31244(r2)` */
extern f32 lbl_80880B98;   /* 0.0 - `lfs f31, -31240(r2)` */

void atn_Lockon_updateTargetTextures(void *self, void *target, const void *vec2, f32 alpha);

/* =============================================================================================
 * 5c.46 AP-FR (BATCH 16): FOUR PROTOTYPES, and every one of their call sites is a `bl` inside an
 * `asm` body - so, exactly like `mem_alloc`/`atn_Lockon_updateTargetTextures`, the slots are the
 * BODY's and the tree's `void f(void)` declarations are INERT (`port_code_proto.py` counts them).
 *
 * ---- game_focus.c: the two MATRIX-BLEND loops, d2 leaves of `atn_Model_updateMatrices` ---------
 *   r3 = the record array (advances 0x14 / 0x1c), r4 = the source matrix array (the record's index
 *   fields are byte displacements of 0x30 apiece), r5 = the destination, r6 = the count. They
 *   RETURN `record + count * stride`: the loop's `addi r3, r3, 20` is inside it and the epilogue
 *   does not restore r3 - the retail's own caller ignores it (it re-loads r3 from r28), which is
 *   why the tree's declaration says `void` and why the value is compared here.
 *   `fn_8009A018` is the same body with a THIRD term (`+0x14` index, `+0x18` weight, stride 0x1c). */
u32 fn_80099F74(void *rec, const void *src, void *out, u32 count);
u32 fn_8009A018(void *rec, const void *src, void *out, u32 count);

/* ---- OSCache.c: the dcbz range zeroer, retail 0x805ED220 -------------------------------------
 * `asm void DCZeroRange(register void* addr, register u32 nBytes)` in `src/OSCache.c:93` and every
 * mention elsewhere is `extern void DCZeroRange(void);` (3 units, inert). The caller is
 * `atn_Model_updateMatrices` (`src/game_compass.c:493`: `lwz r0, 0x10(r29)` / `mulli r4, r0, 0x30`
 * / `bl DCZeroRange`), i.e. r3 = a buffer and r4 = a MATRIX COUNT TIMES 0x30 - so the count is a
 * byte count, and it is the value the do-while's block count is derived from. */
void DCZeroRange(void *addr, u32 nBytes);

/* ---- game_event_cutscene_mgr.c: the two-load getter, retail 0x80476130 ------------------------
 * `u32 fn_80476130(const void* self)` = `self->[4] ? self->[4]->[0x6c] : 0`. One slot in, one out;
 * the tree declares it `(void)` in three units and calls it only from `asm` (`game_compass.c:488`
 * hands it `r30` and stores the answer). */
u32 fn_80476130(const void *self);

/* =============================================================================================
 * 5c.46 AP-FS (BATCH 17): THREE PROTOTYPES - the two `game_radar.c` matrix-slice loops and the DMA
 * queue spin. As always, every call site of these is a `bl` inside an `asm` body and the tree's
 * declarations are `(void)`/inert, so the SLOTS are the bodies':
 *
 *   fn_80090834(dst, a, src, idx, count, parent)   dst[i] = parent * ( src[ idx[i] ] * a[i] )
 *   fn_800908FC(dst, a, b, count, parent)          dst[i] = parent * (      b[i]     * a[i] )
 *
 * - six and five integer registers, `count` a UNSIGNED bound tested before the body (`cmplw`), so a
 * count of 0 is a normal case and writes nothing. `fn_80090834`'s fifth slot is the INDEX array,
 * one WORD per output matrix, scaled by a signed `mulli ..., 0x30` with no bounds check.
 *
 * `fn_805ED5A0(len)` takes one register and returns nothing (`asm void fn_805ED5A0(register u32
 * len)` in `src/OSCache.c:282`): it spins while HID2's DMA queue length (bits 24..27 of HID2, read
 * as `(HID2 >> 24) & 0xF` - CORRECTED by AP-FV; it was landed as `>> 8`, see cache.c) is GREATER
 * than `len`, compared SIGNED. A `len` with the top bit set never exits, and so does any
 * `DMAQL > len` - the retail relies on the DMA engine draining, which no transcription of the guest
 * can do. **AP-GC's engine is SYNCHRONOUS and DRAINS that field on every transfer**, so the spin is
 * unreachable-after-a-DMA in this layer; the case set still drives `len >= DMAQL` only, and seeds
 * the queue by hand, because that is the only way to drive the body at all. */
void fn_80090834(void *dst, const void *a, const void *src, const u32 *idx, u32 count, const void *parent);
void fn_800908FC(void *dst, const void *a, const void *b, u32 count, const void *parent);
void fn_805ED5A0(u32 len);

/* =============================================================================================
 * 5c.46 AP-FV (BATCH 20): THE TWO LOCKED-CACHE DMA PROGRAMMERS, `src/OSCache.c:222` and `:235`,
 * 36 PPC bytes and 9 instructions each, retail 0x805ED400 (**LOAD**: main memory -> locked cache)
 * and 0x805ED430 (**STORE**: locked cache -> main memory).
 *
 * They are the callees of `fn_805ED460`/`fn_805ED500` (COMPILED bodies in the 990 tree), i.e. the
 * last two names in front of the focus pair `fn_8009A0F8` / `fn_8009A2C0`.
 *
 * `dest`/`src` are GUEST addresses and `blocks` is a 32-byte block count. `dest` is the DESTINATION
 * of the transfer in both bodies - the locked cache for 400, main memory for 430 - which is the
 * argument order `fn_805ED460`'s callers use. **AP-GC MODELLED THE TRANSFER** (the platform's
 * `tls_platform_set_dma_l`), so the observable is the DMA_U/DMA_L pair PLUS the bytes that arrive;
 * **AP-GC ALSO CORRECTED THE TWO DIRECTION LABELS, WHICH WERE INVERTED** - see `port/code/cache.c`.
 *
 * THE TREE'S TYPES WIN AND THEY ARE NOT `const`: `include/revolution/os/OSCache.h:24` declares
 * `void fn_805ED400(void* dest, void* src, u32 blocks)`, and `src/OSCache.c:248`'s compiled
 * `fn_805ED460` calls it. A `const void*` here is a CONFLICTING DECLARATION, not a style choice. */
void fn_805ED400(void *dest, void *src, u32 blocks);
void fn_805ED430(void *dest, void *src, u32 blocks);

/* =============================================================================================
 * 5c.46 AP-FW (BATCH 21): THE FOCUS PIPELINE - `fn_8009A0F8` (456 B, 114 instructions, retail
 * 0x8009A0F8, `src/game_focus.c:1112`) and `fn_8009A2C0` (464 B, 116, retail 0x8009A2C0, `:1239`),
 * the last two leaves of `atn_Model_updateMatrices`'s closure before `fn_800910D4`.
 *
 * Each slices the caller's records into runs of at most 32, DMAs a run into one of two locked-cache
 * buffers (`0xE0001800` and `0xE0001AA0` / `0xE0001BA0`), blends the run the PREVIOUS iteration
 * fetched while the next is queued, and waits on the queue once per iteration. FOUR slots:
 * `(destination, source matrices, cursor, count)`, where `cursor` is the RAM address the records are
 * DMA'd FROM and whose LOW FIVE BITS pick the record inside the buffer
 * (`rec = base[i] + (cursor & 31) * stride` - not a byte offset).
 *
 * **`fn_8009A0F8`'s first slot is the destination ARRAY; `fn_8009A2C0`'s is the ADDRESS of a 4-byte
 * POINTER WORD** that it reads after each queue wait and advances by `n * 0x30` (trap (QQQ), the same
 * shape `fn_80090C58` has). Both are `(void*)` to the tree, which declares them `(void)`.
 *
 * COUNT 0 RETURNS IMMEDIATELY (`cmpwi r6, 0 ; beq`), and every comparison in the body is SIGNED, so
 * a count with the top bit set is NEGATIVE - it never stops and turns a `mulli` into a wild byte
 * count. Derived, not driven (AP-FM's unclamped count).
 *
 * **AP-GC: THE RUN REALLY ARRIVES NOW.** These two are the first landed bodies whose behaviour
 * depends on the locked-cache DMA moving bytes, and until AP-GC the buffers held whatever the CASE
 * seeded (trap (PP)). `fn_805ED460` (the tree's compiled caller, transcribed for the two code
 * harnesses in `port/code/focus_dma.c`) DMAs `count * stride` bytes from `cursor` rounded down to a
 * 32-byte block, so a body reading a record past the end of its run reads the PREVIOUS buffer's
 * leftovers - which is why the two blends index with the raw word rather than a bounded one, and
 * why the case seeds the locked cache with a VALID alternative pattern rather than poison. */
void fn_8009A0F8(void *dst, const void *src, u32 cursor, u32 count);
void fn_8009A2C0(void *dstp, const void *src, u32 cursor, u32 count);

/* =============================================================================================
 * 5c.46 AP-FT (BATCH 18): `fn_800909B0(dst, src, rec, count)` - the third `game_radar.c` leaf, 680
 * PPC bytes, 170 instructions, retail 0x800909B0. FOUR slots, the record array last.
 *
 * It is the one body in this closure that uses NO `PSMTXConcat`: per 0x14-byte record it computes
 * `dst = src[rec[+4]]*rec[+8] + src[rec[+0xc]]*rec[+0x10]` with twenty-four `fmuls`, twelve
 * `fadds` and twenty-four `stfs`, i.e. `dst[i] = round(round(m1*w1) + round(m2*w2))` per word.
 * The first half OVERWRITES the destination (through a stack temp and six `psq_st` pairs) and the
 * second ACCUMULATES onto what that wrote - not onto what the destination held on entry.
 *
 * COUNT 0 IS SAFE (`mtctr r6` / `cmpwi r6, 0` / `ble` at 0x800909B4, plus the `bdnz` at the bottom),
 * so the case generator drives 0..3 and the destination is poisoned whole. */
void fn_800909B0(void *dst, const void *src, const void *rec, u32 count);

/* =============================================================================================
 * 5c.46 AP-FU (BATCH 19): `fn_80090C58(dstp, src, rec, count)` - the FOURTH and last
 * `game_radar.c` leaf, 1 148 PPC bytes, 287 instructions, retail 0x80090C58, `src/game_radar.c:718`.
 *
 * `fn_800909B0` with a THIRD term and one structural change: **the destination is not an argument,
 * it is a WORD THE CALLER PASSES THE ADDRESS OF.** r3 holds the address of a 4-byte guest pointer;
 * the body reloads that pointer three times per record, writes the twelve floats through it, and
 * STORES BACK `pointer + 0x30` at the bottom. So `dstp` is `(void*)` for the tree's benefit (every
 * call site declares these `(void)`) and its VALUE is a guest address, never a host pointer.
 *
 * Per 0x1c-byte record: `dst = A*wA + B*wB + C*wC` with `A = src[rec[+4]]`, `wA = rec[+8]`,
 * `B = src[rec[+0xc]]`, `wB = rec[+0x10]`, `C = src[rec[+0x14]]`, `wC = rec[+0x18]` - the first
 * term OVERWRITES, the second and third accumulate in that order, so each word is
 * `round(round(round(A*wA) + round(B*wB)) + round(C*wC))`.
 *
 * COUNT 0 IS SAFE (`mtctr r6` / `cmpwi r6, 0` / `ble` at 0x80090CE8, plus the `bdnz` at the bottom)
 * and is driven, exactly as its three siblings' is. */
void fn_80090C58(void *dstp, const void *src, const void *rec, u32 count);

/* =============================================================================================
 * 5c.46 AP-FX (BATCH 22): `fn_800910D4(dstp, src, rec, count)` - `src/game_compass.c:66`, 1 456 PPC
 * bytes, 364 instructions, retail 0x800910D4. The largest single leaf left, and the last name in
 * `atn_Model_updateMatrices`'s closure that is not the root.
 *
 * `fn_80090C58` with a FOURTH term and a wider record: stride 0x24 with the four index/weight pairs
 * at `+0x04/+0x08`, `+0x0c/+0x10`, `+0x14/+0x18` and `+0x1c/+0x20`. Per record,
 * `dst = A*wA + B*wB + C*wC + D*wD` where each `X = src[rec[+off]]`, the A term OVERWRITES the
 * destination (through a stack temp and six `psq_st` pairs) and the other three accumulate in order.
 *
 * **The destination is not an argument** - `dstp` is the ADDRESS of a 4-byte guest pointer, reloaded
 * four times per record and stored back advanced by 0x30 (trap (QQQ)'s third body) - so it is
 * `(void*)` for the tree's benefit and its VALUE is a guest address, never a host pointer.
 *
 * COUNT <= 0 IS SAFE AND SIGNED (`mtctr r6` / `cmpwi r6, 0` / `bc 4,1` = `ble` @0x8009116C), so this
 * body's guard is `(s32)count <= 0` and NOT `count == 0u`: a count with the top bit set returns
 * without an iteration in the retail, and the `== 0u` spelling its three siblings use would loop
 * 2^31 times. Nothing drives that cell (trap (MMM)) - it is derived, not driven. */
void fn_800910D4(void *dstp, const void *src, const void *rec, u32 count);

/* =============================================================================================
 * 5c.46 AP-FY (BATCH 23): `atn_Model_updateMatrices(self, a, idx)` - `src/game_compass.c:437`,
 * 1 036 PPC bytes, 259 instructions, retail 0x80091684. THE ROOT of the compass closure: the last
 * body of weight in the project, the only remaining user of `DCZeroRange` and `atn_Matrix_concat`,
 * and the dispatcher that calls `fn_8009A504`/`fn_8009A490` or `fn_80090834`/`fn_800908FC` and then
 * the whole focus pipeline.
 *
 * THREE POINTER SLOTS. `self` is the model object (`+0x58` the destination POINTER WORD, `+0x5c`
 * a word it writes, `+0x60..+0x8f` the caller's matrix copied in, `+0x20c` the flag word, and the
 * two sub-contexts at `+0x164`/`+0x1c4`); `a` is a `Mtx`; `idx` is a `u32` index array which is
 * ALSO tested for NULL - non-NULL takes the INDEXED bodies and copy loops, NULL the `mulli` ones.
 *
 * **IT IS THE FIRST BODY WHOSE OWN STACK FRAME IS OBSERVABLE**: it hands `r1+0xa0`/`+0x70`/`+0x40`/
 * `+0x10` to `atn_Matrix_concat` as the output matrix and `r1+0x8` to `fn_8009A0F8`/`fn_8009A2C0`/
 * `fn_800910D4` as the ADDRESS OF A POINTER WORD, so the port gives it a modelled `r1`
 * (`TLS_GUEST_CODE_FRAME`, `port/platform/tls_platform.h` part 7) rather than C locals.
 *
 * The five borrowed callees (`fn_8008D784`, `fn_8008E2D4`, `fn_8008EECC`, `area_getAreaId`,
 * `sys_getMainManager`) are COMPILED bodies in the 990 tree: the real port links the tree's own
 * copies, and `port/code/code_cases.h` supplies the recorders the two harnesses link instead. */
void atn_Model_updateMatrices(void *self, const void *a, const u32 *idx);

/* =============================================================================================
 * 5c.46 AP-GE (BATCH 29): THE ENTRY CHAIN'S LAST TWO BODIES BEFORE `main`.
 *
 * `__init_user` (retail 0x805F88C0, 32 B, 8 instructions) is the guest's own C-runtime start-up:
 * `__start` calls it at 0x800041A4, three instructions before `bl main`. Its tree is
 * `src/init_user.c`, which is in `port/exclude.txt` - because its OTHER export, `exit`, shadowed
 * the CRT's (AP-GD) - so the port is the only definition in the native link, and this declaration
 * is the only promise about it. `port/code/init_user.c` supplies it and its `static __init_cpp`.
 *
 * `_ctors` IS A DATA SYMBOL AND IT IS THE POINT OF THE PAIR. The body walks the DOL's data2 section
 * (0x8072D2A0..0x8072D440, 416 bytes = 104 words, file offset 0x7293A0) and calls every non-zero
 * word in it. MEASURED from `orig/main.dol`: **101 of the 104 words are function pointers**, the
 * first is 0x80696578 (`__init_cpp_exceptions`), and the first NULL is at 0x8072D434. Not one of
 * the 101 is in the link's 165-name gap or in `port_code_price.py`, because a body reachable only
 * through a TABLE is invisible to every name-based instrument - `port_chain.py`'s closure walk cannot
 * climb it, the price list cannot rank it, and `port_entry_chain.py` could not see the entry either.
 * Placing this symbol is what makes the entry chain EXECUTABLE rather than a census: it is the first
 * data symbol the code layer has placed since AP-GA removed one. */
/* AP-GJ: the shared transcription of `src/global_destructor_chain.c`'s `__register_global_object`
 * with the GUEST's three 4-byte pointers. It lived as a `static` in `port/code/dungeon.c` until
 * `mem_free`/`field_initGridPoints` needed the SAME call - and a second transcription would have been
 * trap (VVV) with a side effect, because the chain head is a `static` and two copies would register
 * into two chains. */
void* tls_register_global_object(void* object, void* destructor, u8* chain);

void __init_user(void);
extern u8 _ctors;                  /* the .ctors table: data2 of the DOL, 104 words            */

/* =============================================================================================
 * 5c.46 AP-GG (BATCH 31): `atn_HUD_projectWorldPoints(self, obj)` - `src/game_hud.c:1412`,
 * 476 PPC bytes, 119 instructions, retail **0x8009F4AC** (and NOT the rebuild ELF's 0x8009DE28,
 * which is a different function - AP-GF §39). **THE LAST BODY OF THE PHASE 1 TIMELINE.**
 *
 * TWO POINTER SLOTS, AND THE SECOND ONE IS THE ROOT'S OWN `self`. `self` carries a 0x30-byte matrix
 * at `+0x30` (copied into the body's frame), the flag word at `+0x6c`, the vec2 at `+0x74`, the
 * alpha at `+0x70`, the lockon target at `+0x7c`, the alternate matrix source at `+0x80` and one
 * word at `+0x04` that the body USES AS AN EQUALITY with its second argument:
 * `obj == self->0x4 + 0x10` gates the lockon tail. `obj` is a HUD model object that the body hands
 * to `atn_Model_updateMatrices` as that body's `self` (`mr r3, r31` at 0x8009F620), so in the retail
 * ONE object carries both layouts - which is why the case seeds one block with both.
 *
 * THREE CALLEES, ALL LANDED, NONE BORROWED: `PSMTXConcat` (AP-FL), `atn_Model_updateMatrices`
 * (AP-FY - THE ROOT, and this is the only body in the tree that calls it) and
 * `atn_Lockon_updateTargetTextures` (AP-FQ).
 *
 * **TWO DATA SYMBOLS, AND THEY ARE POINTER WORDS.** `lbl_8087EFB4` (0x8087EFB4) holds a pointer to a
 * struct whose `+0x2f8` is compared with 4, whose `+0x2fc` is dereferenced and offset by `+0x124`
 * into a `Mtx`, and whose `+0x15c` is the `Mtx` handed to the ROOT as its `a` argument.
 * `lbl_8087EF40` (0x8087EF40) holds the base pointer of the GLOBAL MATRIX ARRAY the loop copies each
 * `dst[i]` into BEFORE it concatenates. Both live in the DOL's `.bss` (the section runs
 * 0x807C66C0..0x808893B0), so both are placed by the data layer from this file's tracked list and
 * the layer's census moves by exactly two. */
void atn_HUD_projectWorldPoints(void *self, void *obj);
extern u8 lbl_8087EFB4;    /* a pointer WORD: the struct the concat arm and the ROOT read  */
extern u8 lbl_8087EF40;    /* a pointer WORD: the global matrix array the loop fills       */

/* =============================================================================================
 * 5c.46 AP-GI (BATCH 33): THE GAME'S `main` - `src/game_event_cutscene_actor.c:463`, retail
 * **0x80479A18, `size:0x488` = 1 160 B, 290 instructions**, `port/code/main.c`.
 *
 * THE SYMBOL IS `guest_main`, AND THE RETAIL'S NAME IS REFUSED ON PURPOSE: the host CRT owns
 * `main` and `tools/port_native_link.py`'s boot harness DEFINES it, so a second definition does not
 * link. No compiled unit in the tree references the guest `main` - its only caller is the
 * `bl main` at 0x800041B0 inside `__start`, an `asm` scaffold with no C body - so nothing is lost
 * except `--call main`.
 *
 * **ONE DECLARATION IS HERE AND TWENTY-FIVE ARE NOT, AND THAT IS MEASURED.** `port_native_link.py`
 * emits `void <name>(void) { halt; }` for every name in the link's gap and compiles that file with
 * this header FORCE-INCLUDED, so a prototype with parameters here is a `conflicting types` ERROR on
 * the stub - 38 diagnostics on the first link after `main` landed. This header is the LAYER'S API:
 * the bodies the port IMPLEMENTS. `main`'s 21 callees and its 19 data symbols are declared in
 * `port/code/main.c`, where they are USED, because every one of them is a REFERENCE and not an
 * implementation: 20 of the 21 are new names in that link's gap (AP-GH's prediction, measured one
 * link later) and the 21st, `strcpy`, is the CRT's.
 * ============================================================================================= */
/* AP-GK: MSLs reference-count release - retail 0x806952C4, 30 instructions,
 * `src/msl_cpp.c`, `port/code/msl_cpp.c`. It is a LANDED body now, so its prototype lives HERE (the
 * layer's API); `main.c` no longer declares it. Two counters (+4 secondary, +8 primary) and a vtable
 * dispatch per counter that reaches zero (slots 4 then 2). */
/* AP-GL: the locked cache's disable - retail 0x805ED3D0, 40 B, 10 instructions, `src/OSCache.c:207`,
 * `port/code/lcdisable.c`. NO callees, NO indirect dispatch, NO frame, NO data: 512 `dcbi`s over the
 * whole locked cache and ONE HID2 bit cleared (`rlwinm r4,r4,0,4,2` wraps, so only 0x10000000 goes). */
void LCDisable(void);

void msl_releaseRefCount(void *p);

void guest_main(void);

/* 5c.46 AP-GM (BATCH 37): MSL's `__cvt_fp2unsigned` - retail 0x80695D84, 92 B, 23 instructions,
 * `src/runtime.c:844`, `port/code/runtime.c`. **THE TREE'S OWN DECLARATION IS WRONG AND THIS IS THE
 * CANONICAL ONE**: 55 units declare `extern void runtime_clampDouble(void);` (the shape
 * `tools/port_split.py` generates from the NAME when it removes an `asm` body), while the retail's
 * call sites are `fmuls f1,... ; bl runtime_clampDouble ; cmpwi r3,0 ; stw r3,...` - a DOUBLE
 * argument in f1 and a u32 RESULT in r3. `src/OSContext.c:10` names it: `// __cvt_fp2unsigned`.
 * Those 55 declarations are INERT by `port_code_proto.py`'s own definition (their units never call
 * it once the `asm` bodies are gone), so this line moves that count 0 -> 55 and breaks nothing. */
u32 runtime_clampDouble(f64 x);

/* 5c.46 AP-GM: the body's ONE data address, and `port_body_price.py` cannot see it: the retail
 * computes it with `lis r4,-32650` + `addi r4,r4,26560` = 0x807667C0, which is not the `.sda21`
 * form the price tool's scan matches (it reports "0 data references"). It is a 24-byte `.sdata2`
 * table in the image's data4 section whose three doubles ARE the conversion's semantics:
 *   +0x0  0.0     the lower guard        (fcmpu cr0)
 *   +0x8  2^32    the UPPER clamp        (fcmpu cr6, `bge` = LT==0)
 *   +0x10 2^31    the unsigned offset    (fcmpu cr7, the `fsub`/`addis` path)
 * - the two big ones in the REVERSE of their natural order. Placed by this batch. */
extern u8 lbl_807667C0;

/* 5c.46 AP-GN (BATCH 38): the GX driver's state block POINTER - `.sda21` (`lwz r4, 376(r2)`, i.e.
 * 0x80888718 = _SDA2_BASE_ 0x808885A0 + 376), placed by the 990-tree data layer since AP-EX
 * (`symbols.map` has it by NAME, 0x80888718, size 4), and named by the code layer for the first
 * time here. `port/code/gx_framebuf.c`'s ONE instruction that touches it is `lwz r4, __GXData`, and
 * the case plants a pointer to ITS OWN object there, so the word the body writes is case memory. */
extern u8 __GXData;

/* 5c.46 AP-GN: `fn_80615400` - retail 0x80615400, 20 B, 5 instructions, `src/GXFrameBuf.c:572`,
 * `port/code/gx_framebuf.c`. A two-bit FIELD INSERT: the word at `__GXData+0x23C` keeps everything
 * except bits 7..8, which become bits 14..15 of the argument (`rlwimi r0, r3, 7, 23, 24`).
 * **THE TREE'S DECLARATION IS `(void)` IN FIVE UNITS AND IT TAKES r3**: all five are INERT by
 * `port_code_proto.py`'s definition (their call sites are inside `asm` bodies that `port_split.py`
 * removed), so this line moves the inert count 0 -> 5 and breaks nothing. */
void fn_80615400(u32 gamma);

/* 5c.46 AP-GO (BATCH 39): `fn_800BDB40` - retail 0x800BDB40, 24 B, 6 instructions,
 * `src/game_model.c:217`, `port/code/game_model.c`. The one-field setter: write the value at
 * `self+0x2FC`; if it was ZERO, write the `.sda21` global `lbl_8087EFB8` instead. **THE FIRST STORE
 * HAPPENS BEFORE THE TEST**, which is invisible except on an object whose field aliases that global.
 * **THE TREE DECLARES IT `(void)` AND IT TAKES TWO ARGUMENTS** (r3 = the object, r4 = the value); the
 * declarations are INERT by `port_code_proto.py`'s definition, so this line only moves that count. */
void fn_800BDB40(void *self, u32 value);

/* 5c.46 AP-GO: `fn_800BDB40`'s ONE data address - `lbl_8087EFB8`, the `.sda21` global the body reads
 * as its DEFAULT when the argument is 0 (`lwz r0, -26376(r13)`; _SDA_BASE_ 0x808856C0 - 0x6708).
 * Already placed by the 990-tree data layer (it is one of the words `atn_Model_updateAnimation`'s own
 * price table lists), and named by the code layer for the first time here. */
extern u8 lbl_8087EFB8;

/* 5c.46 AP-GP (BATCH 40): `fn_80607120` - retail 0x80607120, 32 B, 8 instructions, `src/vi.c:3126`,
 * `port/code/vi.c`. The change-detecting enqueue: if r3 differs from the LATCH `lbl_8087FEA4`, store
 * it there and OR 0x10 into the pending-bit word `lbl_8087FE98`; if it is equal, do nothing at all.
 * **THE TREE DECLARES IT `(void)`** in two units (the `port_split.py` shape) while the retail reads
 * r3 and leaves it UNCHANGED on both paths - so this prototype returns it, the way AP-FR's
 * `fn_80099F74` does. Both tree declarations are INERT by `port_code_proto.py`'s definition (their
 * call sites are inside `asm` bodies that `port_split.py` removed), so this line only moves that
 * count. */
u32 fn_80607120(u32 mode);

/* 5c.46 AP-GP: the body's TWO data addresses, 12 bytes apart, both `.sda21`:
 *   `lbl_8087FEA4`  `lwz r0, -22556(r13)` at 0x80607120 and `stw r3, -22556(r13)` at 0x80607130 -
 *                   the LATCH (a mode value; `fn_80607100` strides a 0x22-byte table by it).
 *   `lbl_8087FE98`  `lwz r0, -22568(r13)` at 0x8060712C and `stw r0, -22568(r13)` at 0x80607138 -
 *                   the PENDING-BIT WORD: five sibling `ori` sites set 0x02/0x04/0x10/0x40/0x80 and
 *                   `VIConfigure` drains it highest-bit-first.
 * `-22556` = `0x808856C0 - 0x581C` and `-22568` = `0x808856C0 - 0x5828`; `lbl_8087FE98` has been in
 * the data layer since AP-EX (it is in `build/link_undefined.txt` - the transformed tree's own units
 * read it), while **`lbl_8087FEA4` is placed BY THIS BATCH** and is the census's one move. */
extern u8 lbl_8087FEA4;
extern u8 lbl_8087FE98;

/* 5c.46 AP-GQ (BATCH 41): `fn_806163C0` - retail 0x806163C0, 20 B, 5 instructions,
 * `src/GXTexture.c:74`, `port/code/gx_texture.c`. A field getter on a texture object:
 * `((*(u32 *)(obj + 8) & 0x3FF) + 1) & 0xFFFF`. Its sister `fn_806163E0` (retail 0x806163E0, 28 B,
 * `src/GXTexture.c:84`) reads the SAME word and returns `((w >> 10) & 0x3FF) + 1` - two ten-bit
 * extents packed into one word, each returned as field + 1. **THE TREE DECLARES BOTH `(void)`** (the
 * `port_split.py` shape) while the retail reads r3 and returns a value in r3; this prototype returns
 * `u32` the way AP-GP's `fn_80607120` and AP-FR's `fn_80099F74` do, and every tree declaration is
 * INERT (all eighteen call sites are inside `asm` blocks), so it only moves that count. */
u32 fn_806163C0(const void *obj);

/* 5c.46 AP-GR (BATCH 42): `fn_806163E0` - retail 0x806163E0, **20 B** (NOT the 28 B AP-GQ's record
 * said: `port_body_price.py` reads `size:0x14` and the two `.long 0` words after it are padding),
 * 5 instructions, `src/GXTexture.c:84`, `port/code/gx_texture.c`. The SISTER of the line above: the
 * same word at `obj + 8`, the same `+1`, the same sixteen-bit clamp, and `extrwi r3,r0,10,12` instead
 * of `clrlwi r3,r0,22` - so `((*(u32 *)(obj + 8) >> 10) & 0x3FF) + 1`, the other ten-bit extent.
 * `asm_diff` expands `extrwi` by its ISA rule and reads 5 = 5 with **0 differences**. */
u32 fn_806163E0(const void *obj);

/* 5c.46 AP-GW (BATCH 47): `fn_80615700` - retail 0x80615700, `size:0x1C` = **28 B**,
 * **7 instructions**, `src/GXLight.c:60`, `port/code/gx_light.c` (a NEW unit). Six consecutive
 * `stfs` into `obj+0x10..+0x27` and a `blr`: NO frame, NO callee, NO branch, NO load, NO indirect
 * site, NO data reference - 28 bytes and ONE field window, the cheapest slice left on the chain now
 * that the `payload+96..+111` family is closed. **THE TREE DECLARES IT `(void)`** in three units
 * (`GXLight.c:41`, `game_scenario.c:28`, `game_sequence.c:60` - the `port_split.py` shape, because
 * the decompiler could not see six FLOAT arguments) while every call site is `lfs f1..f6` + `mr
 * r3, r30` inside an `asm` block: `src/game_scenario.c:908` and `:944` load all six constants and
 * call it. All three tree declarations are INERT by `port_code_proto.py`'s definition (no call site
 * outside an `asm` body), so this line only moves that count. The six arguments are `f32` because
 * `stfs fN, D(r3)` stores the FPR's single-precision BITS - the prototype returns `void` because
 * the retail writes `r3` and returns it unread. */
void fn_80615700(void *obj, f32 a, f32 b, f32 c, f32 d, f32 e, f32 f);

/* 5c.46 AP-GX (BATCH 48): `fn_80478198` - retail 0x80478198, `size:0x20` = **32 B**, **8
 * instructions**, `src/game_event_cutscene_cam.c:846`, `port/code/event_cutscene_cam.c` (its FIFTH
 * body). A TWO-LEVEL getter: `handle->payload`, a null guard, then `lwz r3, 84(r3)` and
 * `lwz r3, 44(r3)` - **the second load's BASE is the first load's RESULT**, so the word at
 * `payload+0x54` is a pointer and the answer is that object's `+0x2C` word. **The FIRST displacement
 * is LARGER than the second**, which is the pair a reader can derive backwards; **FIVE units declare
 * it `(void)`** (`game_cull.c`, `game_dialogue.c`, `game_event_cutscene_cam.c`, `game_occ.c`,
 * `game_reticle.c`) and all five are INERT - the call sites are `asm` blocks, and one of them
 * (`game_cull.c:335`) is a TAIL `b` rather than a `bl`, so the callee returns to the caller's caller.
 * This prototype returns the word the retail leaves in r3. */
u32 fn_80478198(const void *handle);

/* 5c.46 AP-GY (BATCH 49): `GXInitLightDistAttn` - retail 0x80615D20, `size:0x24` = **36 B**,
 * **9 instructions**, `src/GXLight.c:519`, `port/code/gx_light.c` (its SECOND body). The AP-GN shape
 * twice in one function: a 3-bit field insert into `__GXData+0x254` and a 2-bit OR into
 * `__GXData+0x5FC` (`oris r0,r0,0x100` / `ori r0,r0,0x4`). NO frame, NO callee, NO branch, NO
 * indirect site, ONE data reference (`__GXData`, placed since AP-EX).
 *
 * **THE FIELD IS THE ARGUMENT'S LOW THREE BITS, AND THAT IS THIS BATCH'S MEASURED CORRECTION**:
 * `rlwimi r0,r3,4,25,27` masks PPC bits 25..27 of the ROTATED word, i.e. value mask 0x70, and a left
 * rotate by 4 fills value bits 6,5,4 from value bits 2,1,0 - so the source is r3's value 0..2 (PPC
 * 29..31), NOT PPC 21..23. AP-GX's record and this batch's brief both wrote the subtraction
 * (`(r3 & 0x700) >> 4`), which is a different function; the oracle's `rotl32(sel,4) & 0x70` and the
 * emitter's `tls_rotl32` + mask definition are the two readings that caught it, and the retail's own
 * callers confirm it - **67 of 67 literal call sites pass 0 or 1, none passes anything outside 0..7**
 * (`build/a24_callers_r3.py`), which a field fed value bits 8..10 could not do.
 *
 * **THE NAME IS A DECISION AND IT IS WRITTEN IN THE UNIT (trap (GGGGGG))**: `config/symbols.txt:14297`
 * calls this address `GXInitLightDistAttn` and `build/symbols.map` calls it `fn_80615D20`, while the
 * SDK's API of that name takes a light object and TWO FLOATS. The body has NO FPR access at all and
 * the 71 `bl` sites to it pass a small integer in r3 with nothing in f1..f3 (`build/a24_callers.py`
 * counts both), so the ADDRESS is certain, the NAME is not, and the layer keeps the tree's vocabulary
 * - as `runtime_clampDouble` does. The canonical signature takes the ONE integer. Every tree
 * declaration is `(void)` and every call site is a `bl` inside an `asm` body, so all of them are
 * INERT by `port_code_proto.py`'s definition. */
void GXInitLightDistAttn(u32 sel);

/* 5c.46 AP-GZ (BATCH 50): `fn_806159A0` - retail 0x806159A0, `size:0x1C` = **28 B**, **7
 * instructions**, `src/GXLight.c:260`, `port/code/gx_light.c` (its THIRD body). Three `fneg` then
 * three `stfs`: `obj+0x34 = -f1`, `obj+0x38 = -f2`, `obj+0x3C = -f3`. NO frame, NO callee, NO branch,
 * NO load, NO indirect site, **NO data reference** - so nothing is placed for it.
 *
 * **THE FIRST BODY IN THE LAYER WHOSE ANSWER IS A COMPUTED FLOAT**, and `fneg` is a SIGN-BIT
 * operation: `build/a25_neg.c` MEASURES that this host's `-a` is the same flip for `+0.0`, `-0.0`,
 * `+/-INF`, a qNaN with a payload, the smallest denormal AND an sNaN, while `0.0f - a` differs on
 * `+0.0` and on a qNaN's sign and QUIETENS an sNaN. So the three arguments are `f32` (the retail
 * negates the FPR that holds them), the prototype returns `void` (the body writes no r3), and **an
 * sNaN still cannot be a case input** - the oracle's double round trip quietens it, which is AP-GW's
 * (FFFFFF) re-measured. **BOTH NAME TABLES AGREE** on `fn_806159A0` (config/symbols.txt:14291 and
 * build/symbols.map), so there is no name decision here; the tree declares it `(void)` in `GXLight.c`
 * and every call site is a `bl` inside an `asm` block, so the declaration is INERT. */
void fn_806159A0(void *obj, f32 a, f32 b, f32 c);

/* 5c.46 AP-HA (BATCH 51): `GXSetCurrentMtx` - retail **0x80618400**, `config/symbols.txt:14374`
 * (`size:0x20` = **32 B**), **8 instructions**, `src/GXTev.c:1089`, `port/code/gx_tev.c` (a NEW unit,
 * the thirty-fifth). The AP-GY shape one field wider: a **6-bit** insert into `__GXData+0x80` and a
 * dirty-state OR into `__GXData+0x5FC` (`oris r0,r0,0x400` -> `|= 0x04000000`). NO frame, NO callee,
 * NO branch, NO indirect site, ONE data reference (`__GXData`, placed since AP-EX).
 *
 * **SH = 0 IS THE FINDING**: `rlwimi r0,r3,0,26,31` masks PPC 26..31 = value 0x3F, and a left rotate
 * by 0 maps value bit `v` to `v`, so the source mask `rotr(0x3F, 0)` IS `0x3F` - the argument's LOW
 * SIX BITS, and **AP-GY's two wrong folds collapse into the correct function** (both subtract
 * something from the destination's bit numbers; at SH = 0 there is nothing to subtract). The census
 * therefore ASSERTS their blindness is 28 of 28 rather than measuring two functions, and what remains
 * to get wrong is the mask's EXTENT.
 *
 * **THE NAME**: `config/symbols.txt:14374` and the tree's own `asm` block both call it
 * `GXSetCurrentMtx`; `build/symbols.map` calls it `fn_80618400`. The layer keeps the tree's
 * vocabulary (as `runtime_clampDouble` and `GXInitLightDistAttn` do) - and here, unlike AP-GY, **the
 * SDK's ONE-integer operand count AGREES with the code** (all 35 `bl` sites pass `li r3, 0` and none
 * loads f1..f3). The canonical signature takes the one integer; the tree's `(void)` declarations in
 * FIFTEEN units are INERT (`port_code_proto`: 15 inert / 0 incompatible) because every call site is a
 * `bl` inside an `asm` body. */
void GXSetCurrentMtx(u32 id);

/* 5c.46 AP-HB (BATCH 52): `GXSetTexCoordScaleManually` - retail **0x80617200**,
 * `config/symbols.txt:14333` (`size:0x20` = **32 B**), **8 instructions**, `src/GXTexture.c:1088`,
 * `port/code/gx_texture.c` (its THIRD body, so the unit count stays 35). A **3-bit** insert into
 * `__GXData+0x254` from the argument's LOW THREE BITS (`rlwimi r0,r3,16,13,15` - destination mask
 * PPC 13..15 = 0x00070000, source mask `rotr(0x70000,16)` = 0x00000007, shift 16), then ONE `ori`
 * (`0x6`) into `__GXData+0x5FC`. NO frame, NO callee, NO branch, NO indirect site, ONE data
 * reference (`__GXData`, placed since AP-EX) - so nothing is placed and no `defsym` line is added.
 *
 * **SH = 16 IS THE SECOND DEGENERATE SHIFT AND IT REFUSES BOTH OF AP-GY'S WRONG FOLDS** (trap
 * (HHHHHH)): PPC 13..15 +16 and -16 are both 29..31 because 2*SH = 0 (mod 32), and
 * `rotl(x,16) == rotr(x,16)` for every word - so both are DERIVED identities, refused with a
 * prediction of 0 and asserted blind on every row rather than measured. What IS live is the rotate
 * being OMITTED (`arg & 0x70000`), which is blind only on arguments 0 and 8. `build/a27_third.py`
 * asserts both degeneracies from the RETAIL text and over the whole 32-bit word range.
 *
 * **THE NAME, DECIDED BY THE OPERAND COUNT (trap (GGGGGG))**: `config/symbols.txt:14333` and the
 * tree's own `asm` block call this address `GXSetTexCoordScaleManually`; `build/symbols.map` calls
 * it `fn_80617200`. The SDK's API of that name takes FOUR arguments and this body reads ONE GPR, so
 * **the SDK reading is recorded as UNSUPPORTED** (AP-GY's precedent) and the symbol keeps the
 * tree's vocabulary. The 45 `bl` sites agree with the mechanism, not the API: 43 of 45 carry a
 * literal `li r3, N` (35x0, 7x1, 1x3), 43 of 43 literals are in 0..7, and 0 of 45 load f1..f3. The
 * tree's `(void)` declarations are INERT to `port_code_proto.py` because it is an `asm` body. */
void GXSetTexCoordScaleManually(u32 coord);

/* 5c.46 AP-HD (BATCH 54): `mem_realloc(old, size)` - retail **0x800846FC**, `config/symbols.txt:1567`
 * (`size:0x1B8` = **440 B**), **110 instructions**, `src/game_field.c:479`, `port/code/field.c` (its
 * THIRD body, so the unit count stays 35). The initialisation its siblings perform, then
 * `fn_800832AC(&record, old, *(record + 4), size)`.
 *
 * **IT IS `mem_free`'s BODY WITH ONE ARGUMENT DIFFERENT, AND THAT IS A MEASUREMENT.** A multiset
 * difference of the two retail streams (110 vs 107 lines) leaves only the frame (0x20 vs 0x10), one
 * extra saved register (r29), and **`or r6, r30, r30` where `mem_free` has `li r6, 0`** - so the
 * size travels exactly where the sibling puts a constant. That also makes the sibling-carryover
 * mutation exact rather than hypothetical: `or r6,r30,r30` -> `li r6,0` is a body already in this
 * tree.
 *
 * NO frame handed to a callee, NO indirect site, ONE branch (the lazy guard), **8 `bl` sites to 4
 * distinct targets all already native**, and **8 distinct data addresses, ALL placed** (seven via
 * `lis`/`addi`, one via `.sda21`) - so nothing is placed and no `defsym` is added. The NAME is both
 * tables' (`mem_realloc` in `config/symbols.txt:1567`; `build/symbols.map` calls it `fn_800846FC`),
 * so there is no (GGGGGG) decision to make: the tree's name is the one the tree's 734 call sites
 * use. The canonical signature takes the two integers and returns the callee's `r3`, which is what
 * the retail leaves there. */
void *mem_realloc(u32 old, u32 size);

/* THE 19 DATA SYMBOLS `main` READS OR WRITES, AND THEY ARE EXTERNS HERE (the 25 PROTOTYPES are
 * not - see the note above: a prototype with parameters breaks the stub generator, a data extern
 * cannot). Sixteen are `.sda21` pointer/byte words (the price tool counts 15 of them;
 * `lbl_8087EFB4` was already placed by AP-GG), `lbl_807C8A98` is the `lis`-based two-word vtable,
 * and the four `lbl_80775B*` are `lis`/`addi` object/string addresses the `.sda21` scan cannot see
 * - so the body's data REFERENCES are 37 sites / 19 distinct addresses, and the "14 unplaced" in
 * AP-GH's table is the instrument's blind spot rather than the count. */
extern u8 lbl_8087EE90;    /* a pointer WORD: `fn_80047DCC`'s argument                      */
extern u8 lbl_8087EE94;    /* a pointer WORD: g_TaskManager - `[0]` count, `[8]` entry array */
extern u8 lbl_8087EE98;    /* a pointer WORD: read five times as a call argument              */
extern u8 lbl_8087EEB8;    /* a pointer WORD: `fn_80069E50`'s argument                        */
extern u8 lbl_8087EEE0;    /* a pointer WORD: `fn_80071D60`'s argument                        */
extern u8 lbl_8087EF70;    /* a pointer WORD: `fn_800A5554`'s argument                        */
extern u8 lbl_8087EFE8;    /* a pointer WORD: the two light calls' argument                   */
extern u8 lbl_8087F0A8;    /* a pointer WORD: the struct with +8/+0x10/+0x14/+0x30/+0x4c      */
extern u8 lbl_8087F4E8;    /* a pointer WORD: its object's +0x84 is compared with 1           */
extern u8 lbl_8087F530;    /* a pointer WORD: three call arguments                            */
extern u8 lbl_8087F534;    /* a pointer WORD: THE CLOCK STRUCT - six 64-bit deltas land here  */
extern u8 lbl_8087F538;    /* a BYTE FLAG: the two lazy-init guards, read and written         */
extern u8 lbl_8087F540;    /* a pointer WORD: its object's +0x1eb4 takes the one float store  */
extern u8 lbl_8087F9A0;    /* a pointer WORD: the home-menu call's argument                   */
extern u8 lbl_807C8A98;    /* the TWO-WORD VTABLE the lazy-init writes and both dispatches read */
extern u8 lbl_80775B30;    /* a 0x10-byte object address the work block stores into a frame   */
extern u8 lbl_80775B60;    /* a 0x10-byte object address, same                                */
extern u8 lbl_80775B98;    /* a 0x14-byte object address, same                                */
extern u8 lbl_80775BC8;    /* a 0x1e-byte string the work block's strlen/strcpy read          */

#ifdef __cplusplus
}
#endif

#endif /* TLS_GUEST_API_H */
