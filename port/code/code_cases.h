/* 5c.46 AP-FA / AP-FB: the shared, MODEL-FREE case generator for the code layer's numeric proof.
 *
 * Included by BOTH sides of the comparison `tools/port_code_check.py` runs:
 *   - `port/code/oracle_ref.c`  - the functions written against cpu.c's own instruction models
 *                                 (the reference the runner's timeline was accepted on);
 *   - `port/code/code_probe.c`  - the same cases through the PORT's transliterations.
 * Because the generator is shared, the only difference between the two programs is the model, so a
 * differing output line is a model difference and nothing else.
 *
 * The store/read accessors are callbacks: the oracle passes `mem_write32`/`mem_read32` (the
 * runner's byte-swapping guest memory), the probe passes `tls_be32_st`/`tls_be32_ld`. Both write
 * BIG-ENDIAN guest words, so the memory the two programs build is byte-identical.
 *
 * AP-FB (BATCH 1) added the INTEGER / POINTER class: seven leaves that touch a GLOBAL at an
 * absolute address (the decomp's `lbl_<ADDR>` names), test a word and return or store one. Their
 * cases seed the globals they read and POISON the memory they write, so a missing store shows up
 * as a differing word rather than as a pass. Two of them read a case-supplied f32 word, so the
 * special patterns (qNaN, sNaN, denormal, +-inf, -0) reach the `lfs` path too.
 */
#ifndef TLS_CODE_CASES_H
#define TLS_CODE_CASES_H

#define TLS_CASE_WORDS 16
#define TLS_CASE_SCRATCH 0x81700000u   /* inside MEM1, past the image, unused by the game */

/* operand addresses inside the scratch block */
#define TLS_CASE_A     (TLS_CASE_SCRATCH + 0x000u)   /* vec a / v        */
#define TLS_CASE_B     (TLS_CASE_SCRATCH + 0x040u)   /* vec b            */
#define TLS_CASE_M     (TLS_CASE_SCRATCH + 0x100u)   /* Mtx  (12 words)  */
#define TLS_CASE_SRC   (TLS_CASE_SCRATCH + 0x200u)   /* src (3 words)    */
#define TLS_CASE_DST   (TLS_CASE_SCRATCH + 0x240u)   /* dst (3 words)    */
#define TLS_CASE_Q     (TLS_CASE_SCRATCH + 0x300u)   /* quaternion       */
#define TLS_CASE_MTX   (TLS_CASE_SCRATCH + 0x340u)   /* Mtx out (12)     */
/* 5c.46 AP-FL: the two matrices PSMTXConcat CONCATENATES and the destination the two copy paths
 * write. `PSMTXConcat(a, b, ab)` reads TWO 12-word operands, and `tls_case_words` fills sixteen
 * words, so the second operand is the same generator at a derived index (`tls_case_matrix_b`).
 * All four blocks are disjoint from each other and from TLS_CASE_OBJ at 0x400. */
#define TLS_CASE_M2    (TLS_CASE_SCRATCH + 0x380u)   /* Mtx b (12)       */
#define TLS_CASE_MTX2  (TLS_CASE_SCRATCH + 0x3c0u)   /* Mtx dst (12)     */
#define TLS_CASE_OBJ   (TLS_CASE_SCRATCH + 0x400u)   /* AP-FB: an object (12 words)      */
#define TLS_CASE_OBJ2  (TLS_CASE_SCRATCH + 0x500u)   /* AP-FB: the LoadHandle payload    */

/* 5c.46 AP-FM: `fn_8009A490`'s five slots. The DESTINATION is an ARRAY of THREE matrices (0x90
 * bytes) and it is poisoned whole, because the body writes exactly `count` of them and the count is
 * a case input (0..3): a matrix the body does not write has to be a differing word, not a leftover.
 * The two source arrays are three matrices each, so the per-iteration `addi ..., 0x30` advance is
 * observable; the PARENT is ONE matrix and must NOT advance (a body that advanced it too would
 * multiply element 0 of the parent into all three outputs, which the compared array shows).
 * Disjoint from every block this file already places - they top out at 0xC000 (the locked cache's
 * four model words), and this batch's four blocks sit at 0xE000..0xE3FF. */
#define TLS_CASE_FOCUS_OUT (TLS_CASE_SCRATCH + 0xE000u)   /* 3 x Mtx, the compared region */
#define TLS_CASE_FOCUS_A   (TLS_CASE_SCRATCH + 0xE100u)   /* 3 x Mtx, advanced            */
#define TLS_CASE_FOCUS_B   (TLS_CASE_SCRATCH + 0xE200u)   /* 3 x Mtx, advanced            */
#define TLS_CASE_FOCUS_P   (TLS_CASE_SCRATCH + 0xE300u)   /* 1 x Mtx, FIXED               */
#define TLS_CASE_FOCUS_IDX (TLS_CASE_SCRATCH + 0xE400u)   /* AP-FO: 4 index words, B holds 4 matrices */
#define TLS_CASE_FOCUS_MTXS 3u
#define TLS_CASE_FOCUS_WORDS (TLS_CASE_FOCUS_MTXS * 12u)  /* 36 compared words            */

/* 5c.46 AP-FN: `fn_800832AC`'s field context. The words the body reads: +0x0 (the MODE word),
 * +0x38/+0x3c and +0xc8/+0xcc (two sub-containers and their "in use" guards), +0x138/+0x150/+0x168/
 * +0x180/+0x198 (five more), +0x1b0 (the mutex POINTER - ZERO in every comparison case, see the
 * write arm) and +0x1b4 (the mutex itself). Each sub-container's word at +0 is a VTABLE whose +0xc is
 * a METHOD ADDRESS; those seven addresses are values that are never executed - they are looked up in
 * the shared stub - which is how the dispatch ORDER and the five arguments become the compared line. */
#define TLS_CASE_ALLOC_OBJ   (TLS_CASE_SCRATCH + 0xF000u)                     /* 0x200 bytes      */
#define TLS_CASE_ALLOC_VT(k) (TLS_CASE_SCRATCH + 0xF200u + (u32)(k) * 0x20u)  /* 7 vtables        */
#define TLS_CASE_ALLOC_FN(k) (TLS_CASE_SCRATCH + 0xF400u + (u32)(k) * 0x10u)  /* 7 method addrs   */
#define TLS_CASE_ALLOC_N     7u
#define TLS_CASE_ALLOC_MAXCALL 5u     /* the longest walk is 0x38,0xc8,0x138,0x150,0x168 */
/* AP-FP: `mem_alloc`'s log is LONGER than the allocator's own, and the extra slots are the point:
 * a COLD case first runs the constructor's arena slicer, which makes two `bctrl`s of its own (one
 * per carved block), and only then reaches the allocator's walk (up to five). 2 + 5 = 7, so eight
 * slots always print, and a case that recorded fewer than it should is a visible zero tail. */
#define TLS_CASE_MEMALLOC_MAXCALL 8u
/* AP-FQ: `atn_Lockon_updateTargetTextures`'s operands. The context is 0x140 bytes (its last read is
 * `+0x130`), each of the three target ENTRIES is 0x18 (the `mulli 0x18` stride), and each entry's
 * `+8` record is 0x14 bytes with the five floats. The "pre-set" records are separate blocks so a
 * case where the record already exists writes into a block the case POISONED - which is what makes
 * the four stores visible when no allocation happens. `TLS_CASE_MT_OLD` is the pointer the entry's
 * `+4` holds before the call, i.e. the object the free path hands to
 * `atn_LH_Texture_destructAndFree`. All six blocks sit at 0x10000.. and are disjoint from every
 * block above (the locked cache's four model words top out at 0xC010, the allocator's at 0xF470). */
#define TLS_CASE_MT_SELF  (TLS_CASE_SCRATCH + 0x10000u)   /* the lockon context, 0x140 B        */
#define TLS_CASE_MT_IDX   (TLS_CASE_SCRATCH + 0x10200u)   /* 3 index words (s32)                */
#define TLS_CASE_MT_PTRS  (TLS_CASE_SCRATCH + 0x10240u)   /* 3 pointers to the 3 objects        */
#define TLS_CASE_MT_OBJ   (TLS_CASE_SCRATCH + 0x10300u)   /* 3 objects, 0x20 each, +0xc = base  */
#define TLS_CASE_MT_ENT   (TLS_CASE_SCRATCH + 0x10400u)   /* 3 entries, 0x18 each               */
#define TLS_CASE_MT_PRE   (TLS_CASE_SCRATCH + 0x10500u)   /* 3 pre-set records, 0x20 each       */
#define TLS_CASE_MT_OLD   (TLS_CASE_SCRATCH + 0x10600u)   /* the "before" pointer in entry +4   */
#define TLS_CASE_MT_VEC   (TLS_CASE_SCRATCH + 0x10700u)   /* 2 floats: the r5 vector            */
#define TLS_CASE_MT_ENTS  3u
#define TLS_CASE_MT_ENTSTRIDE 0x18u
#define TLS_CASE_MT_ROWS  14u          /* the lattice's rows, one per `m / 4` block            */
#define TLS_CASE_MT_FREE_FN 0x800D5808u /* the retail address of `atn_LH_Texture_destructAndFree` */

/* 5c.46 AP-FR (BATCH 16): the four leaves of `atn_Model_updateMatrices`'s closure.
 *
 *   TLS_CASE_BLEND_REC  3 RECORDS for the two blend loops. The bodies walk them with a 0x14
 *                       (fn_80099F74) / 0x1c (fn_8009A018) stride; 0x60 holds three of the wider
 *                       one with room to spare.
 *   TLS_CASE_BLEND_SRC  FOUR matrices, because the tuple table indexes 0..3 and an index of 3 has
 *                       to be a real matrix - a case set that only ever addresses 0..2 cannot tell
 *                       a correct index from one clamped into range.
 *   TLS_CASE_BLEND_OUT  THREE matrices, POISONED whole: the destination has to be `count` matrices
 *                       long because the loop writes `count` of them, and the poison is what makes
 *                       a matrix the body did not write a differing word.
 *   TLS_CASE_DCZ        384 poisoned bytes for `DCZeroRange`. The longest case is 31 bytes of
 *                       unaligned offset plus 0x100 bytes of count = 9 blocks = 0x120 bytes zeroed,
 *                       so the block holds every byte that can be touched AND the words past it
 *                       (which must survive).
 *   TLS_CASE_EVMGR_*    the getter's `self` and the block its `+4` may point at (`+0x6c` is read).
 * --------------------------------------------------------------------------------------------- */
#define TLS_CASE_BLEND_REC   (TLS_CASE_SCRATCH + 0xE500u)   /* 3 records, 0x60 bytes          */
#define TLS_CASE_BLEND_SRC   (TLS_CASE_SCRATCH + 0xE600u)   /* 4 matrices, 0x30 each          */
#define TLS_CASE_BLEND_OUT   (TLS_CASE_SCRATCH + 0xE800u)   /* 3 matrices, poisoned           */
#define TLS_CASE_BLEND_MTXS  3u
#define TLS_CASE_BLEND_WORDS (TLS_CASE_BLEND_MTXS * 12u)    /* 36 compared words              */
#define TLS_CASE_DCZ         (TLS_CASE_SCRATCH + 0xEA00u)   /* 0x180 bytes, poisoned          */
#define TLS_CASE_DCZ_BYTES   0x180u
#define TLS_CASE_EVMGR_SELF  (TLS_CASE_SCRATCH + 0xEC00u)   /* the object                    */
#define TLS_CASE_EVMGR_TGT   (TLS_CASE_SCRATCH + 0xEC80u)   /* the block `self->[4]` points at */

/* 5c.46 AP-FU (BATCH 19): `fn_80090C58`'s ONE new operand - the WORD that holds the destination
 * pointer. This body does not take a destination: r3 is the ADDRESS of a 4-byte guest pointer, the
 * body reloads it three times per record and STORES `+0x30` back at the bottom, so the pointer word
 * is part of the output and the case has to seed it. The block sits between AP-FR's `BLEND_OUT`
 * (which ends at +0xE88F) and AP-FR's `DCZ` (0xEA00), so it collides with nothing. */
#define TLS_CASE_AC_PP       (TLS_CASE_SCRATCH + 0xE900u)   /* 4-byte guest pointer, seeded   */

/* 5c.46 AP-FV (BATCH 20) / AP-GC (BATCH 27): the two DMA programmers' PUBLISHED MODEL STATE.
 * `fn_805ED400`/`fn_805ED430` write DMA_U/DMA_L and nothing else; since AP-GC the platform's setter
 * also RUNS the engine, so the case has two observables - the two register words AND what the
 * transfer did to memory. Both are published here (§17.4's rule), by the DRIVER, from that side's
 * own decode: a decode that disagrees between the port and the oracle is therefore a differing
 * line and not a shared assumption (trap (VVV): the report must not re-derive the semantics).
 *
 *   +0x00 DMA_U              +0x04 DMA_L
 *   +0x08 the decoded BLOCK COUNT (0 read as 128)
 *   +0x0c the decoded LOCKED-CACHE address
 *   +0x10 the decoded MAIN-MEMORY address
 *   +0x14 how many transfers THIS case ran (0 or 1) - the engine's own counter, delta-ed
 *
 * The two memory blocks the transfer moves bytes between are `TLS_CASE_LCDMA_RAM` (main memory) and
 * `TLS_CASE_LCDMA_LC` (the locked cache at 0xE0004000, just past the 16 KiB `TLS_CASE_LOCKED` digest
 * window AP-FJ's LCEnable kind covers). Each is 0x1200 bytes, because the largest transfer any
 * `blocks` value can name is 128 blocks = 4 096 bytes and the block-index axis adds up to 96 more.
 * **THEY USED TO BE `TLS_CASE_LCDMA_SRC`/`DST`, 4 KiB apart in the scratch region, and that is
 * exactly the case AP-GC could no longer use**: with a real transfer, a 128-block run would have
 * written across other case blocks, and neither address was a locked-cache address at all. */
#define TLS_CASE_DMA_ST      (TLS_CASE_SCRATCH + 0xED00u)   /* six words, published by the driver   */
#define TLS_CASE_LCDMA_RAM   (TLS_CASE_SCRATCH + 0x30000u)  /* the main-memory side, 0x1200 bytes   */
#define TLS_CASE_LCDMA_LC    0xE0004000u                    /* the locked-cache side, 0x1200 bytes  */
#define TLS_CASE_LCDMA_BYTES 0x1200u                        /* 4 096 + 32 * 3 (the block axis)      */


/* 5c.46 AP-FW (BATCH 21): the FOCUS PIPELINE's operands. `fn_8009A0F8`/`fn_8009A2C0` write
 * `count` matrices (up to 40 in this case set) into ONE destination block and read their records
 * from the LOCKED CACHE, which the case must SEED because no DMA is modelled (trap (PP)).
 *
 *   TLS_CASE_LCREC   the locked-cache record area, at the guest address the bodies compute from
 *                    `lis r3,0xe000`: buffer 0 starts at 0xE0001800 and buffer 1 at 0xE0001AA0
 *                    (A0F8) / 0xE0001BA0 (A2C0). The case seeds 33 records from EACH base: 32 is the
 *                    largest slice and one more covers `table[i] == 1`.
 *   TLS_CASE_FP_DST  the destination: 42 matrices (0x7E0) of poison inside a 0x800-byte block, so
 *                    the DIGEST covers what the body must NOT have written as well.
 *   TLS_CASE_FP_PP   the pointer word `fn_8009A2C0` reads and advances (A0F8 takes the array
 *                    directly) - trap (QQQ) in a second body.
 *   TLS_CASE_FP_REC  AP-GC: the record array the TWO DMA RUNS read from, in MAIN MEMORY, and the
 *                    cursor the bodies are handed is `TLS_CASE_FP_REC + align` so the transfer's
 *                    source is the array base rounded DOWN. The bodies DMA it into the locked cache
 *                    themselves; before AP-GC the case planted the records in the LOCKED CACHE and
 *                    nothing moved (trap (PP)). The array carries the 33-record pattern TWICE, at
 *                    offsets 0 and `32 * stride` words, because the second run's source is the
 *                    cursor advanced by exactly 32 records - so the SECOND buffer still holds the
 *                    same 33 records it held when the case planted them directly, and every
 *                    compared value of the two kinds is unchanged.
 *   TLS_CASE_FP_DST  the destination: 42 matrices (0x7E0) of poison inside a 0x800-byte block, so
 *                    the DIGEST covers what the body must NOT have written as well.
 *   TLS_CASE_FP_PP   the pointer word `fn_8009A2C0` reads and advances (A0F8 takes the array
 *                    directly) - trap (QQQ) in a second body. */
#define TLS_CASE_LCREC      0xE0001800u                     /* the DMA's destination buffers   */
#define TLS_CASE_LCREC_WORDS 0x200u                         /* the seeded window, in words
                                                             * (0x1BA0 + 33 x 28 bytes ends at
                                                             * 0x1F3C, so 0x180 words is not
                                                             * enough)                        */
#define TLS_CASE_FP_DST      (TLS_CASE_SCRATCH + 0x20000u)  /* 0x800 bytes, poisoned           */
#define TLS_CASE_FP_DSTWORDS 0x200u                         /* the whole block, for the digest */
#define TLS_CASE_FP_PP       (TLS_CASE_SCRATCH + 0x20800u)  /* the pointer word (A2C0)         */
#define TLS_CASE_FP_REC      (TLS_CASE_SCRATCH + 0x20840u)  /* AP-GC: the DMA's SOURCE array   */
#define TLS_CASE_FP_RECWORDS 0x200u                         /* 2 x 33 records x 7 words        */
#define TLS_CASE_FP_SRC      TLS_CASE_FP_REC                /* AP-FW's name for the cursor base */
#define TLS_CASE_FP_MAXREC   33u


/* 5c.46 AP-FX (BATCH 22): `fn_800910D4`'s ONE new operand - the RECORD ARRAY, whose stride is
 * **0x24**, not the 0x1c its three-term sibling uses. The body writes at most three records
 * (count 0..3) = 0x6C bytes, and `TLS_CASE_BLEND_REC` is only 0x60 before the next case block
 * starts, so this kind gets its own block. 0xEF00..0xEFFF is free (AP-FV's `TLS_CASE_DMA_ST` is at
 * 0xED00 and never dereferenced past +4; AP-FN's allocator object starts at 0xF000).
 *
 * THE WHOLE 0x100 BYTES ARE SEEDED, NOT JUST THE THREE RECORDS THE BODY USES. MEASURED: with only
 * the three records planted, mutating the port's `r5 += 0x24` to the sibling's `0x1c` made the
 * probe read a record's fields out of the UNSEEDED tail - so the index word was the poison
 * 0xA5A5A5A5, the pointer went wild, and the run CRASHED instead of printing a differing word
 * (trap (RRR): a poisoned pointer field is a hang, not a failure). Seeded whole, a wrong stride
 * lands inside the block and reads a valid index 0..3, so the same mutation is a DIFFERING WORD.
 * 0x100 / 4 = 64 words; `word / 9` and `word % 9` lay a 9-word record (one spare + eight fields)
 * over the whole block, i.e. 7.1 records of pattern. */
#define TLS_CASE_A4_REC      (TLS_CASE_SCRATCH + 0xEF00u)   /* 0x100 bytes, seeded whole       */
#define TLS_CASE_A4_WORDS    64u
#define TLS_CASE_A4_RECS     3u

/* 5c.46 AP-FY (BATCH 23): `atn_Model_updateMatrices` - THE ROOT. Six planted blocks, because the
 * body is a DISPATCHER and every branch it takes reads a different one:
 *
 *   MD_SELF   `self`. +0x58 the destination POINTER WORD, +0x5c the word it writes, +0x60..+0x8f
 *             the caller's matrix copied in, +0x20c the flag word, and the two sub-contexts at
 *             +0x164 (+0x18k) and +0x1c4 - so 0x220 bytes and both sub-contexts' +8 planted.
 *   MD_CTX    what `fn_8008D784` returns: +0x14 the loop count, +0x18 the record array, +0x1c/0x20/
 *             +0x24/+0x28/+0x2c/+0x30 the pipeline's counts and cursors, +0x38 the MD_DEF pointer,
 *             +0x44 the focus call's count argument, +0x48 the index that picks the sub-context.
 *   MD_SUB    `*(r30+8)`: +0x38 the MD_DEF pointer and +0x44 the focus call's count argument.
 *   MD_DEF    the block the two loops and the pipeline read: +0x10 the DCZeroRange length in
 *             MATRICES, +0x14 the loop count, +0x18 the 8-byte-record array, +0x1c/+0x24/+0x2c the
 *             three pipeline counts and +0x20/+0x28/+0x30 their three RECORD/CURSOR words.
 *   MD_REC*   three SEPARATE record blocks, one per pipeline body, because the three strides are
 *             0x14 (`fn_800909B0`), 0x1c (`fn_80090C58`) and 0x24 (`fn_800910D4`) and one block
 *             cannot be all three.
 *   MD_IDX    the caller's `u32*` index array (argument 3).
 *   MD_MATS   the matrix array `fn_8008EECC` returns (four matrices, indexed 0..3).
 *   MD_R5     the ONE matrix `fn_80476130` returns (the focus calls' `a` argument).
 *   MD_DST    the destination the body zeroes and fills: 12 matrices, POISONED, 0x240 bytes, so a
 *             body that writes one matrix too few or too many differs in the digest.
 * All of it sits at 0x21000.. and above AP-FW's 0x20840, and below the modelled frame at 0x817FF000. */
#define TLS_CASE_MD_SELF   (TLS_CASE_SCRATCH + 0x21000u)   /* 0x220 bytes                        */
#define TLS_CASE_MD_CTX    (TLS_CASE_SCRATCH + 0x21400u)   /* r31                                */
#define TLS_CASE_MD_SUB    (TLS_CASE_SCRATCH + 0x21500u)   /* *(r30+8)                           */
#define TLS_CASE_MD_DEF    (TLS_CASE_SCRATCH + 0x21600u)   /* r29                                */
#define TLS_CASE_MD_REC14  (TLS_CASE_SCRATCH + 0x21680u)   /* stride 0x14, 3 records = 0x3c      */
#define TLS_CASE_MD_REC1C  (TLS_CASE_SCRATCH + 0x21700u)   /* stride 0x1c, 3 records = 0x54      */
#define TLS_CASE_MD_REC24  (TLS_CASE_SCRATCH + 0x21780u)   /* stride 0x24, 3 records = 0x6c      */
#define TLS_CASE_MD_IDX    (TLS_CASE_SCRATCH + 0x21800u)   /* 4 index words                      */
#define TLS_CASE_MD_MATS   (TLS_CASE_SCRATCH + 0x21840u)   /* 4 matrices, 0x30 each              */
#define TLS_CASE_MD_R5     (TLS_CASE_SCRATCH + 0x21900u)   /* the one matrix fn_80476130 returns */
#define TLS_CASE_MD_DST    (TLS_CASE_SCRATCH + 0x21A00u)   /* 20 matrices = 0x3c0, poisoned      */
#define TLS_CASE_MD_DSTW   240u                            /* 20 x 12 words, for the digest      */
#define TLS_CASE_MD_ROWS   10u
/* AP-FY: the TRACKED TEST's two extra blocks - a SECOND sub-context and its own definition block,
 * used to prove WHICH of `self+0x164` / `self+0x1c4` the body took (the two have different loop
 * counts, so the answer is a written matrix). Not used by the 2 048-case set. */
#define TLS_CASE_MD_SUB2   (TLS_CASE_SCRATCH + 0x21E00u)   /* 0x40                              */
#define TLS_CASE_MD_DEF2   (TLS_CASE_SCRATCH + 0x21E80u)   /* 0x40                              */

/* 5c.46 AP-GE (BATCH 29): `__init_user` / `__init_cpp` - THE ENTRY CHAIN'S LAST TWO BODIES.
 *
 * THE BLOCK IS NOT A SCRATCH BLOCK: it is the DOL's own `.ctors`, at its own address. `__init_cpp`
 * computes `_ctors` from a `lis`/`addi` pair, so the address is part of the BODY's specification;
 * a case that handed it a pointer would be testing a different function. 0x8072D2A0 is data2 of
 * `orig/main.dol` (416 bytes, file offset 0x7293A0), and every byte of it is real data the loader
 * puts there - so the case seeds the window it uses and leaves the rest alone.
 *
 * THE AXES ARE TWO AND THEY ARE THE TWO THINGS A TABLE WALK CAN GET WRONG:
 *   n   = `m % 5`, how many non-zero entries the loop must CALL (0..4). n = 0 is a driven cell and
 *         it is the one that separates `test-first` from `do-while`: a do-while calls the ZERO.
 *   mid = `(m / 5) % 2`, a zero planted at slot 1 with more entries AFTER it. The loop must stop
 *         there and call exactly one; a body that counted entries instead of testing the value
 *         calls all of them. The divisor is the modulus of the axis above it (trap (AAA)).
 *
 * THE SLOT AFTER THE TESTED ZERO IS POISON, ALWAYS, and that is the second instrument: an
 * advance-before-call spelling shifts the table by one word and calls the poison instead of the
 * first ctor, so the LOG names it. The poison is a case-owned address like the rest, so the shared
 * stub records it instead of halting (no `tls_guest_call` can be unbound inside a case).
 *
 * 39 ordinals over 52 kinds -> n = 0..3 occur 8 times and n = 4 seven times; `mid` splits them
 * 20/19. The census is printed and matched, not assumed. */
#define TLS_CASE_INIT_CTORS   0x8072D2A0u   /* `_ctors`, data2 of the DOL (0x8072D2A0..0x8072D440) */
#define TLS_CASE_INIT_CTORMAX 8u            /* the window the case seeds (the rest is untouched)   */
#define TLS_CASE_INIT_FN(k)   (TLS_CASE_SCRATCH + 0x11000u + (u32)(k) * 0x10u)  /* distinct, never run */
#define TLS_CASE_INIT_POISON  0xDEADBEEFu   /* a word the loop must NEVER call                     */
#define TLS_CASE_INIT_NSLOTS  5u            /* the `n` axis's modulus                              */
#define TLS_CASE_INIT_MIDS    2u            /* the `mid` axis's modulus                            */
/* THE ONE ADDRESS BOTH MODELS MUST AGREE ON, and the reason is in the seeding arm: the two frame
 * words the bodies write ARE part of this kind's payload, so unlike every other temp in this layer
 * they have to be at the same address on both sides. It is `port/code/init_user.c`'s
 * `TLS_GUEST_CODE_FRAME + 0x2000` (0x817FF000 + 0x2000), i.e. inside the 16 KiB modelled frame, and
 * a mismatch is not silent: the report would print the 0xA5A5A5A5 poison on one side only. */
#define TLS_CASE_INIT_FRAME   0x81801000u

/* 5c.46 AP-GG (BATCH 31): `atn_HUD_projectWorldPoints(self, obj)` - THE LAST BODY OF PHASE 1.
 *
 * NINE BLOCKS, AND THE SECOND ONE IS BOTH THE HUD OBJECT AND THE ROOT'S `self`.
 *
 *   HP_SELF  `self` (r3): `+0x30..0x5f` the 0x30-byte matrix the body copies into its frame, `+0x6c`
 *            the flag word (bit 10 = 0x400), `+0x70` the alpha, `+0x74` the vec2, `+0x7c` the lockon
 *            target, `+0x80` the ALTERNATE matrix source (0 = concatenate instead of copy) and
 *            `+0x04` the word the tail tests against `obj - 0x10`.
 *   HP_OBJ   `obj` (r4) - **AND THE ROOT'S OWN `self`**, because the body dispatches
 *            `atn_Model_updateMatrices` with `mr r3, r31`. So this one block carries the HUD's three
 *            fields (`+0x38` the loop count, `+0x3c` the destination array, `+0x50` the index for the
 *            ROOT's third argument at `+0x178 + 0x50*0x18`) AND the ROOT's (`+0x58`, `+0x5c`,
 *            `+0x20c`, `+0x164`, `+0x1c4`), which do not overlap. THE RETAIL HAS ONE OBJECT; a case
 *            that split it in two would not be this function.
 *   HP_DST   the destination array `obj->0x3c` points at: THREE matrices, POISONED WHOLE, because the
 *            loop writes `count` (0..3) of them and the ones it does not reach must stay poison.
 *   HP_SRC   the alternate source array `self->0x80` points at: three matrices, a DIFFERENT pattern
 *            from HP_DST so "which arm wrote this matrix" is a differing word in both directions.
 *   HP_GLOB  the GLOBAL matrix array `lbl_8087EF40` points at: poisoned, and the report digests it.
 *            It receives each `dst[i]` **BEFORE** the body concatenates, which is the ONLY place the
 *            order is observable (`g0=`/`dg=` hold the ORIGINAL, `d0=`/`dd=` the product).
 *   HP_GBL   the struct `lbl_8087EFB4` points at, poisoned whole: `+0x2f8` the value compared with 4,
 *            `+0x2fc` a pointer to HP_DIR (whose `+0x124` is the concatenation's LEFT operand), and
 *            `+0x15c` the `Mtx` handed to the ROOT as its `a` argument.
 *   HP_DIR   the block `HP_GBL+0x2fc` points at: only `+0x124..+0x153` is read.
 *   HP_LIDX/HP_LPTR/HP_LHDR/HP_ENT/HP_LREC  the LOCKON TAIL's inputs, because the tail is only a
 *            branch if it does something: one target whose 0x18-byte entry gets `entry->[4] = target`
 *            and whose 0x14-byte record gets the alpha and the vec2 written into it. Seeding
 *            `entry->[8]` (the record pointer) and `entry->[4] = 0` keeps `mem_alloc` and the free
 *            path OUT of this kind - they are kind 35's subject, not this one's.
 *
 * EVERYTHING SITS AT 0x22000..0x23713, AND THAT IS NAMED HERE ON PURPOSE: the last block ends at
 * 0x81723713, the ROOT's frame is at 0x817FF000 and this body's own frame at 0x81801F40 - so no two
 * models in one address space share a byte (trap (CCCC)), which matters because this body CALLS the
 * ROOT and the lockon body. */
#define TLS_CASE_HP_SELF   (TLS_CASE_SCRATCH + 0x22000u)   /* 0x100 bytes, poisoned                */
#define TLS_CASE_HP_OBJ    (TLS_CASE_SCRATCH + 0x22400u)   /* 0x220: the HUD object AND the ROOT's */
#define TLS_CASE_HP_DST    (TLS_CASE_SCRATCH + 0x22800u)   /* 0x100: three matrices, poisoned      */
#define TLS_CASE_HP_SRC    (TLS_CASE_SCRATCH + 0x22A00u)   /* 0x100: three matrices, the other arm */
#define TLS_CASE_HP_GLOB   (TLS_CASE_SCRATCH + 0x22C00u)   /* 0x100: the global array, poisoned    */
#define TLS_CASE_HP_GBL    (TLS_CASE_SCRATCH + 0x23000u)   /* 0x340: what lbl_8087EFB4 points at   */
#define TLS_CASE_HP_DIR    (TLS_CASE_SCRATCH + 0x23400u)   /* 0x200: what HP_GBL+0x2fc points at   */
#define TLS_CASE_HP_LIDX   (TLS_CASE_SCRATCH + 0x23600u)   /* the lockon index array (1 word)      */
#define TLS_CASE_HP_LPTR   (TLS_CASE_SCRATCH + 0x23640u)   /* the lockon pointer array (1 word)    */
#define TLS_CASE_HP_LHDR   (TLS_CASE_SCRATCH + 0x23680u)   /* +0xc -> HP_ENT                      */
#define TLS_CASE_HP_ENT    (TLS_CASE_SCRATCH + 0x236C0u)   /* 0x18: +4 target, +8 record          */
#define TLS_CASE_HP_LREC   (TLS_CASE_SCRATCH + 0x23700u)   /* 0x14: the five floats, poisoned      */
#define TLS_CASE_HP_TARGET (TLS_CASE_SCRATCH + 0x236C0u)   /* the lockon target word (non-zero)    */
#define TLS_CASE_HP_BYTES  0x100u                          /* the two compared matrix blocks       */
#define TLS_CASE_HP_WORDS  64u                             /* 0x100 bytes, for the digests         */
#define TLS_CASE_HP_ROWS   8u

/* AP-FD: the state `town_updateInteractionPoints` reads. The container is 0x1d0 bytes (the last
 * field it touches is the mutex pointer at +0x1b0), and each of its seven sub-containers publishes
 * a vtable whose +0x18/+0x14 bound the range and whose +0x10 is the dispatch method. The seven
 * METHOD ADDRESSES are values that are never executed: they are looked up in the stub below, which
 * is how the call SEQUENCE becomes the compared output instead of an unobservable side effect. */
#define TLS_CASE_TOWN_OBJ  (TLS_CASE_SCRATCH + 0x800u)   /* the container, 0x1d0 bytes        */
#define TLS_CASE_TOWN_VT(k) (TLS_CASE_SCRATCH + 0x1000u + (u32)(k) * 0x40u)  /* its 7 vtables */
#define TLS_CASE_FN_LO(k)  (TLS_CASE_SCRATCH + 0x1400u + (u32)(k) * 0x20u + 0x00u)
#define TLS_CASE_FN_HI(k)  (TLS_CASE_SCRATCH + 0x1400u + (u32)(k) * 0x20u + 0x04u)
#define TLS_CASE_FN_INS(k) (TLS_CASE_SCRATCH + 0x1400u + (u32)(k) * 0x20u + 0x08u)
#define TLS_CASE_TOWN_THREAD (TLS_CASE_SCRATCH + 0x1800u) /* only the tracked mutex test uses it */
#define TLS_CASE_TOWN_MUTEX  (TLS_CASE_SCRATCH + 0x1a00u)
#define TLS_CASE_TOWN_MAXCALL 16                          /* 7 ranges x 2 + 1 dispatch = 15 max */

/* AP-FE: the string hash and the bone table. The string lives at TLS_CASE_STR; the model is an
 * array of 0x18-byte entries at TLS_CASE_BONE_MODEL whose +0x16C (per slot) points at the list. */
#define TLS_CASE_STR          (TLS_CASE_SCRATCH + 0x2600u)  /* up to 64 bytes + terminator */
#define TLS_CASE_BONE_MODEL   (TLS_CASE_SCRATCH + 0x2800u)  /* >= 4 slots x 0x18 + 0x16C */
#define TLS_CASE_BONE_LIST    (TLS_CASE_SCRATCH + 0x2a00u)  /* +0x44 count, +0x48 pointer array */
#define TLS_CASE_BONE_PTRS    (TLS_CASE_SCRATCH + 0x2a80u)  /* count words */
#define TLS_CASE_BONE_ELEM    (TLS_CASE_SCRATCH + 0x2b00u)  /* count x 0x18, id at +0x14 */
#define TLS_CASE_STR_MAX      64

/* AP-FF: the LoadHandle payload, its reference count block, and the manager pointer's flag word. */
#define TLS_CASE_LH_PAYLOAD   (TLS_CASE_SCRATCH + 0x3000u)  /* +0x4c refcount, name at +6 */
#define TLS_CASE_LH_MGR       (TLS_CASE_SCRATCH + 0x3100u)  /* the block lbl_8087F518 points at, +0x3edc flag */
#define TLS_CASE_LH_FLAG      0x3edcu

/* AP-FG: the destructor's closure. The field-context SINGLETON is at its retail address (the body
 * hardcodes it), the block kind 21 writes is an ordinary scratch object, and the two SUB-ALLOCATION
 * buffers are two 0x2000-byte slices the allocator stub hands out (one per `bctrl`). */
#define TLS_CASE_DUNGEON      (TLS_CASE_SCRATCH + 0x8000u)  /* a scratch field context (0x1cc)   */
#define TLS_CASE_DUNGEON_BLK  (TLS_CASE_SCRATCH + 0x8200u)  /* kind 21's block descriptor        */
#define TLS_CASE_DUNGEON_MEM  (TLS_CASE_SCRATCH + 0x9000u)  /* the two sub-allocation buffers    */
#define TLS_CASE_DUNGEON_MEMSZ 0x2000u
#define TLS_CASE_CAC_ALLOC    0x5EED1000u   /* the address the case plants in vtable slot +0xc     */
/* The GLOBALS the closure reads, at their real guest addresses. The three item/structure tables are
 * PLANTED by the case generator (they are `.data` and the guest writes them too), so the sizes the
 * allocator is asked for are the case's, not the image's 2.5 MB. `code_test.c` cross-checks the
 * image's own values separately. */
#define TLS_G_LBL_80732048  0x80732048u     /* the +0x40 table: 8 entries x (x,y)                   */
#define TLS_G_LBL_80732088  0x80732088u     /* the +0xd0 table: 6 entries x (x,y)                   */
#define TLS_G_LBL_807785D8  0x807785D8u     /* the field-context vtable (field_initContext stores)  */
#define TLS_G_LBL_80778598  0x80778598u     /* the +0x38 sub-container's vtable                     */
#define TLS_G_LBL_80778560  0x80778560u     /* the +0xc8 sub-container's vtable                     */
#define TLS_G_VT_SLOT       0x0000000cu     /* the allocation method's slot                         */
#define TLS_G_LBL_807C709C  0x807C709Cu     /* THE SINGLETON                                        */
#define TLS_G_LBL_807C7090  0x807C7090u     /* the 12-byte destructor-chain node                    */
#define TLS_G_LBL_8087EF08  0x8087EF08u     /* the one-shot flag byte                               */
#define TLS_G_CTX_SIZE      0x1ccu
/* AP-FH: the free-list a field context's arena payload carries at +0x1b8, and the ONE place
 * `fn_8022ADB8` reads. The walk starts at `payload + 0x1b8` and follows `*(x + 8)`, so a terminating
 * chain is a word at `payload + 0x1c0` that is 0 (one step) or a node whose own +8 is 0 (two steps).
 * The case plants BOTH, because a walk that reads the wrong offset would run away into the poison
 * and fault - which is a loud failure rather than a silent pass. */
#define TLS_CASE_DUNGEON_CHAIN (TLS_CASE_SCRATCH + 0xa000u)   /* 0x1d0 bytes: +0x1b8, +0x1c0 */
#define TLS_CASE_DUNGEON_NODE2 (TLS_CASE_SCRATCH + 0xa400u)   /* a second link: +8 = 0      */

/* the guest GLOBALS the integer class touches - the decomp's own lbl_<ADDR> names, so these are
 * the same addresses `tools/port_defsym.py` places and the port takes by symbol. */
#define TLS_G_LBL_807CA2D8 0x807CA2D8u   /* the GX vertex-cache hook          */
#define TLS_G_LBL_807C9AA0 0x807C9AA0u   /* the audio-mix state block         */
#define TLS_G_LBL_807C2710 0x807C2710u   /* the net-SDK 025 block             */

/* AP-FJ: the LOCKED L1 SCRATCHPAD the locked-cache enable writes, and the state block the two
 * model-side observations are published into. The address is the PLATFORM's
 * (TLS_GUEST_LOCKED_BASE) and `code_test.c` asserts the two constants agree - this file cannot
 * include tls_platform.h, because `oracle_ref.c` is built against cpu.c alone. */
#define TLS_CASE_LOCKED      0xE0000000u
#define TLS_CASE_LOCKED_SIZE 0x10000u          /* 64 KiB: the runner's g_locked_cache      */
#define TLS_CASE_MODEL       (TLS_CASE_SCRATCH + 0xC000u)  /* 4 words: HID2, MSR, valid, tags */
#define TLS_CASE_LOCKED_BLOCKS 512u

/* AP-FK: the depth-sort container `fn_800D6898` searches and writes. It is 0x1B0 bytes (the key
 * table starts at +0x18C and the four 16-byte records at +0x0C / +0x8C / +0x10C), and the object it
 * is asked about is a separate 0x20-byte block (the three accessors read +0xc, +0x14 and +0x1f). */
#define TLS_CASE_DEPTH       (TLS_CASE_SCRATCH + 0xB800u)   /* the container, 0x1B0 bytes        */
#define TLS_CASE_DEPTH_OBJ   (TLS_CASE_SCRATCH + 0xBA00u)   /* the object the accessors read      */
/* The report's window is FIFTEEN words, not eight, because the modulus is SIGNED: a negative `arg`
 * gives a negative remainder (C's `%` on a signed dividend), so the body writes at
 * 0x18C + 4*(arg % n) with slot in (-n, n) - i.e. anywhere in 0x170..0x1A8 for n <= 8. A window of
 * the eight entries alone would not see half the writes, and `ret` alone would only imply the slot.
 * Fifteen is also the largest that fits a fixture row (`fixture.bits[16]`, one of them the return). */
#define TLS_CASE_DEPTH_KEYS  15u
#define TLS_CASE_DEPTH_WINOFF (TLS_CASE_DEPTH_KEYOFF - 7u * 4u)   /* 0x170: slots -7..+7 */
#define TLS_CASE_DEPTH_KEYOFF 0x18Cu

enum tls_case_fn {
    /* AP-FA: the five GEKKO paired-single bodies */
    TLS_CASE_DOT = 0,
    TLS_CASE_SQUAREMAG = 1,
    TLS_CASE_MAG = 2,
    TLS_CASE_MTXMULTVEC = 3,
    TLS_CASE_MTXQUAT = 4,
    /* AP-FB: the seven integer / pointer leaves */
    TLS_CASE_GAUGE_INIT = 5,     /* fn_800A08E0                    (game_gauge.c)          */
    TLS_CASE_VTXHOOK = 6,        /* fn_805E09A0                    (game_drv_gx_vertex...) */
    TLS_CASE_NETSDK = 7,         /* fn_806D4030                    (game_net_sdk_025.c)    */
    TLS_CASE_AUDIO_F = 8,        /* fn_805B6934                    (game_drv_audio_mix.c)  */
    TLS_CASE_AUDIO_U = 9,        /* fn_805B6958                    (game_drv_audio_mix.c)  */
    TLS_CASE_LH_CTOR = 10,       /* atn_LoadHandle_constructor     (cocoon_shockwave)      */
    TLS_CASE_LH_GETDATA = 11,    /* atn_LoadHandle_getData         (cocoon_shockwave)      */
    /* AP-FD: the first NON-LEAF and its leaf neighbour */
    TLS_CASE_TOWN = 12,          /* town_updateInteractionPoints   (game_town.c)           */
    TLS_CASE_FIELD_INIT = 13,    /* field_initContext              (game_field.c)          */
    /* AP-FE: the shared dependency layer */
    TLS_CASE_STRCRC = 14,        /* str_findChar                   (game_sky.c)            */
    TLS_CASE_BONEINDEX = 15,     /* atn_Model_findBoneIndex        (game_compass.c)        */
    /* AP-FF: the cocoon-shockwave unit's remaining entries (128 PPC bytes, 3 bodies) */
    TLS_CASE_LH_NAME = 16,       /* atn_LoadHandle_getName         (cocoon_shockwave)      */
    TLS_CASE_SHOCK_FREE = 17,    /* shockwave_freeEmitter -> fn_804730E4                   */
    /* AP-FG: the destructor's closure (2 744 PPC bytes, 5 bodies, ONE closure) */
    TLS_CASE_DTOR = 18,          /* dtor_80084684                  (game_field.c)          */
    TLS_CASE_CTXINIT = 19,       /* fn_80082970                    (game_dungeon.c)        */
    TLS_CASE_ARENAS = 20,        /* fn_80082CAC                    (game_dungeon.c)        */
    TLS_CASE_ARENABLOCK = 21,    /* fn_80084EE8 -> fn_8022AB18     (game_field.c)          */
    TLS_CASE_TEXALLOC = 22,      /* fn_8022AB18                    (game_res_texture.c)    */
    /* AP-FH: the closure's 140-byte tail - the address-taken sixth body and its two callees */
    TLS_CASE_DESTROY = 23,       /* dungeon_destroyContext         (retail 0x80082BE0)     */
    TLS_CASE_RELEASE = 24,       /* fn_80084E78 -> fn_8022ADB8     (game_field.c)          */
    /* AP-FJ: the boot path's last layer-3 symbol, and the queue's head by share */
    TLS_CASE_MEMGET = 25,        /* mem_getAllocSize               (retail 0x80084C24)     */
    TLS_CASE_LCENABLE = 26,      /* fn_805ED2C0                    (retail 0x805ED2C0)     */
    /* AP-FK: the depth-sort record lookup - the #2 body by share */
    TLS_CASE_DEPTHGET = 27,      /* fn_800D6898                    (retail 0x800D6898)     */
    /* AP-FL: the head's closure's three matrix leaves (272 PPC bytes, 0.958 % of the timeline) */
    TLS_CASE_MTXCONCAT = 28,     /* PSMTXConcat                    (retail 0x805F89F0)     */
    TLS_CASE_MCOPY = 29,         /* atn_Matrix_copy                (retail 0x8008CD1C)     */
    TLS_CASE_MCONCAT = 30,       /* atn_Matrix_concat              (retail 0x8008CD50)     */
    /* AP-FM: the head's closure's best bytes-per-share leaf - the array walker over PSMTXConcat */
    TLS_CASE_FOCUSMV = 31,       /* fn_8009A490                    (retail 0x8009A490)     */
    /* AP-FN: the field context's allocator - the body the head's closure's ROOT dispatches into */
    TLS_CASE_ALLOC = 32,         /* fn_800832AC                    (retail 0x800832AC)     */
    /* AP-FO: the INDEXED sibling of fn_8009A490 - `out[i] = parent * (B[idx[i]] * A[i])` */
    TLS_CASE_FOCUSIDX = 33,      /* fn_8009A504                    (retail 0x8009A504)     */
    /* AP-FP: the THIRD copy of the field context's constructor - the same 0x1cc bytes as kind 25,
     * with the ALLOCATOR for a tail instead of the town dispatch, and the only copy that RETURNS
     * anything. Its subject is the interlock the constructor creates: the two words the allocator
     * tests as "guards" (+0x3c/+0xcc) are the two block POINTERS `fn_80082CAC` carves. */
    TLS_CASE_MEMALLOC = 34,      /* mem_alloc                      (retail 0x80084320)     */
    /* AP-FQ: the last leaf of the head's closure that is not the root - the lockon target-texture
     * update. Its subject is a 0x18-byte ENTRY whose +8 record is allocated lazily by `mem_alloc`,
     * plus the two-guard free at the bottom, and a TEST-FIRST loop whose count is a case input. */
    TLS_CASE_MEMTEX = 35,        /* atn_Lockon_updateTargetTextures (retail 0x800954DC)    */

    /* ---- AP-FR (BATCH 16): the LAST LEAVES OF `atn_Model_updateMatrices`'s CLOSURE -------------
     * Four bodies and four kinds. They are the d2/d1 leaves that the closure pricer named AFTER
     * `atn_HUD_projectWorldPoints`'s own branch was paid: the root needs them, they do not need
     * the root, and three of them are pure arithmetic (a blend of two or three matrices, a dcbz
     * range, a two-load getter) rather than bookkeeping. */
    TLS_CASE_BLEND2 = 36,        /* fn_80099F74 - out = A*wA + B*wB        (retail 0x80099F74) */
    TLS_CASE_BLEND3 = 37,        /* fn_8009A018 - out = A*wA + B*wB + C*wC (retail 0x8009A018) */
    TLS_CASE_DCZERO = 38,        /* DCZeroRange - 32-byte blocks from an UNALIGNED start (0x805ED220) */
    TLS_CASE_EVMGR  = 39,        /* fn_80476130 - self->[4] ? self->[4]->[0x6c] : 0 (0x80476130) */

    /* ---- AP-FS (BATCH 17): the RADAR TIER of the same closure, plus the DMA queue spin ---------
     * Three more of `atn_Model_updateMatrices`'s leaves. Their own shares are 0.000 % / 0.000 % /
     * 0.004 % - they are taken because the ROOT (1 036 B, 0.784 %) cannot be written until every
     * name in its closure is native, and each of these prices as a ONE-BODY closure. */
    TLS_CASE_RADARMV = 40,       /* fn_80090834 - dst[i] = parent * (src[idx[i]] * a[i]) (0x80090834) */
    TLS_CASE_RADARB  = 41,       /* fn_800908FC - dst[i] = parent * (     b[i]     * a[i]) (0x800908FC) */
    TLS_CASE_DMAWAIT = 42,       /* fn_805ED5A0 - spin while HID2's DMAQL > len, SIGNED (0x805ED5A0) */

    /* ---- AP-FT (BATCH 18): the ACCUMULATING radar leaf -------------------------------------- */
    TLS_CASE_ARBLEND = 43,       /* fn_800909B0 - dst = src[idx1]*w1 + src[idx2]*w2 (0x800909B0) */

    /* ---- AP-FU (BATCH 19): the LAST radar leaf, and the only one whose subject is a POINTER ---
     * `fn_80090C58` is `fn_800909B0` with a THIRD term, and its destination is not an argument: it
     * is `*(u32*)r3`, reloaded three times per record and advanced by 0x30 at the bottom. So the
     * kind's observable is the destination ARRAY *and* the caller's pointer word. */
    TLS_CASE_ARBLEND3 = 44,      /* fn_80090C58 - *(u32*)pp = A*wA + B*wB + C*wC (0x80090C58) */

    /* ---- AP-FV (BATCH 20): the two LOCKED-CACHE DMA PROGRAMMERS, and the last names in front of
     * the focus pair. Nine instructions each, whose whole observable is the DMA_U/DMA_L pair plus,
     * since AP-GC, the transfer the pair starts. **AP-GC CORRECTED BOTH LABELS:** `fn_805ED400`
     * LOADS (main memory -> locked cache) and `fn_805ED430` STORES - `U` is the main-memory side and
     * `L` the locked cache, which is why 400 is handed the locked cache FIRST. */
    TLS_CASE_LCDMAOUT = 45,      /* fn_805ED400 - LOAD: U <= ram, L <= lc | 0x12 (0x805ED400) */
    TLS_CASE_LCDMAIN  = 46,      /* fn_805ED430 - STORE: U <= ram, L <= lc | 0x02 (0x805ED430) */

    /* ---- AP-FW (BATCH 21): THE FOCUS PIPELINE - the last two leaves of the root's closure ----
     * Double-buffered locked-cache slices of at most 32 records, a DMA and a queue wait per
     * iteration, and a blend of the slice the PREVIOUS iteration fetched. Two kinds because the two
     * bodies differ in four words: the record stride (0x14 / 0x1c), the second buffer
     * (0xE0001AA0 / 0xE0001BA0), the blend (two terms / three) and the destination (an array /
     * the ADDRESS of a pointer word). */
    TLS_CASE_FPA = 47,           /* fn_8009A0F8 - stride 0x14, 2-term blend  (retail 0x8009A0F8) */
    TLS_CASE_FPB = 48,           /* fn_8009A2C0 - stride 0x1c, 3-term blend, pointer dst (0x8009A2C0) */

    /* ---- AP-FX (BATCH 22): THE FOUR-TERM LEAF, and the last name in `atn_Model_updateMatrices`'s
     * closure that is not the root. `fn_800910D4` is `fn_80090C58`'s body one term wider and its
     * subject is exactly that: a FOURTH index/weight pair at record `+0x1c/+0x20` inside a 0x24-byte
     * record, which the three-term sibling's 0x1c stride cannot even express. */
    TLS_CASE_ARBLEND4 = 49,      /* fn_800910D4 - *(u32*)pp = A*wA + B*wB + C*wC + D*wD (0x800910D4) */

    /* ---- AP-FY (BATCH 23): THE ROOT - the last body of weight in the project, and the dispatcher
     * that calls the whole focus/radar pipeline. Its case set drives the THREE-WAY sub-context
     * guard, the five-instruction UNSIGNED RANGE TEST that picks the two halves of the function,
     * the `idx == 0` split between the indexed and non-indexed bodies, the pipeline's three-way
     * gate and the four copy loops. */
    TLS_CASE_MODELMTX = 50,      /* atn_Model_updateMatrices - the ROOT (retail 0x80091684) */

    /* ---- AP-GE (BATCH 29): THE ENTRY CHAIN. `__init_user` + its `static __init_cpp` are the last
     * two bodies between `OSInit` and the game's `main`, and their whole observable is the TABLE
     * WALK: which `.ctors` entries are called, in which order, and where the walk stops. One kind,
     * because the retail reaches them as one call and `__init_user`'s own eight instructions are a
     * frame around it. */
    TLS_CASE_INITUSER = 51,      /* __init_user -> __init_cpp: walk `_ctors` (0x805F88C0/0x805F88E0) */

    /* 5c.46 AP-GG (BATCH 31): THE LAST BODY OF THE PHASE 1 TIMELINE. Retail 0x8009F4AC, 476 B, 119
     * instructions, `src/game_hud.c:1412`. Its two callees that matter are LANDED (`PSMTXConcat`,
     * `atn_Model_updateMatrices` - the ROOT - and `atn_Lockon_updateTargetTextures`), so this kind
     * runs the REAL pipeline behind one dispatch, which is why its case has to bring the ROOT's own
     * blocks with it (`tls_case_md_seed`) or the harness dies on a zero cursor exactly as AP-GC's did.
     * Its report arm is `cnt= g0= gl= dg= d0= dd= nr= w5c= rd= la= lt=` (see the arm). */
    TLS_CASE_HUDPROJ = 52,       /* atn_HUD_projectWorldPoints (retail 0x8009F4AC) */

    /* 5c.46 AP-GI (BATCH 33): THE GAME'S `main`. Retail 0x80479A18, 1 160 B, 290 instructions,
     * `src/game_event_cutscene_actor.c:463`. **THE CASE IS 96 CALL-SITE LOG ENTRIES, NOT MEMORY**: the
     * body's observable is the sequence of 29 callees with their argument registers, and the only
     * memory it writes is one 0x60-byte clock struct, the 0xa8-byte frame (18 saved GPRs + the LR
     * slot + five temps) and the two-word vtable the lazy-init arm builds. Its report arm is
     * `it= n= lost= lg= fw= tw= v0= v1= fl= ft=` (see the arm). */
    TLS_CASE_MAIN = 53,          /* guest_main (retail `main`, 0x80479A18) */

    /* 5c.46 AP-GJ (BATCH 34): `mem_free` (0x800844D8) AND `field_initGridPoints` (0x80084A78) - the
     * SAME 107 instructions at a 0x5A0 offset, the lazily-built allocator. ONE kind, because the two
     * bodies are the same code and the case drives BOTH: the first call builds the static record and
     * frees, the second finds `lbl_8087EF08` set and only frees - which is the ONLY observable form
     * of the lazy guard (the init is idempotent otherwise, so a model that re-initialised would ZERO
     * the free list between two frees). Its report arm is `n= fl= rc= lg=` (see the arm). */
    TLS_CASE_FIELD = 54,         /* mem_free + field_initGridPoints */

    /* 5c.46 AP-GK (BATCH 35): `msl_releaseRefCount` - retail 0x806952C4, 30 instructions, 120 B,
     * `src/msl_cpp.c`. MSL's reference-count release: two counters at +4/+8, and a vtable dispatch
     * per counter that reaches zero (slots 4 then 2). Its report arm is
     * `row= cnt= n= lost= lg= c4= c8= d0= d1=` (see the arm). */
    TLS_CASE_MSL = 55,           /* msl_releaseRefCount (retail 0x806952C4) */

    /* 5c.46 AP-GL (BATCH 36): `LCDisable` - retail 0x805ED3D0, 40 B, **10 instructions**,
     * `src/OSCache.c:207`. 512 `dcbi`s over the whole locked cache and then ONE bit of HID2 cleared
     * (`rlwinm r4,r4,0,4,2` WRAPS: the kept bits are 4..31 and 0..2, so only MSB bit 3 = 0x10000000
     * goes). NO callees, NO indirect dispatch, NO frame, NO data - the smallest body in the layer.
     * Its report arm is `hid2= nv= dc= ` (see the arm). */
    TLS_CASE_LCDISABLE = 56,     /* LCDisable (retail 0x805ED3D0) */

    /* 5c.46 AP-GM (BATCH 37): `runtime_clampDouble` - retail 0x80695D84, 92 B, **23 instructions**,
     * `src/runtime.c:844`, i.e. MSL's `__cvt_fp2unsigned`. The body is `u32 f(f64)` - a DOUBLE in
     * f1 and a u32 in r3 - and it reads ONE 24-byte `.sdata2` table through a `lis`/`addi` pair.
     * NO callees, NO indirect dispatch. Its report arm is `pat= pz= x= cv= fo=` (see the arm). */
    TLS_CASE_CLAMP = 57,         /* runtime_clampDouble (retail 0x80695D84) */

    /* 5c.46 AP-GN (BATCH 38): `fn_80615400` - retail 0x80615400, 20 B, **5 instructions**,
     * `src/GXFrameBuf.c:572`. A two-bit FIELD INSERT into the word at `__GXData+0x23C`: bits 7..8
     * become bits 14..15 of the argument (`rlwimi r0,r3,7,23,24`). NO frame, NO callee, NO branch.
     * Its report arm is `pat= seed= w= lo= hi=` (see the arm). */
    TLS_CASE_GXGAMMA = 58,       /* fn_80615400 (retail 0x80615400) */

    /* 5c.46 AP-GO (BATCH 39): `fn_800BDB40` - retail 0x800BDB40, 24 B, **6 instructions**,
     * `src/game_model.c:217`. A one-field setter with a DEFAULT: `*(self+0x2FC) = value`, and if the
     * value was 0, `*(self+0x2FC) = lbl_8087EFB8`. NO frame, NO callee, NO indirect.
     * Its report arm is `v= g= al= w= nb= gr=` (see the arm). */
    TLS_CASE_MODELSET = 59,      /* fn_800BDB40 (retail 0x800BDB40) */

    /* 5c.46 AP-GP (BATCH 40): `fn_80607120` - retail 0x80607120, 32 B, **8 instructions**,
     * `src/vi.c:3126`. A CHANGE-DETECTING ENQUEUE: if r3 differs from the latch `lbl_8087FEA4`, store
     * it there and OR 0x10 into the pending-bit word `lbl_8087FE98`; if it is equal, do NOTHING.
     * NO frame, NO callee, NO indirect. Its report arm is
     * `v= hit= fs= ls= f= l= m0= m1= nb=` (see the arm). */
    TLS_CASE_VIDMODE = 60,       /* fn_80607120 (retail 0x80607120) */

    /* 5c.46 AP-GQ (BATCH 41): `fn_806163C0` - retail 0x806163C0, 20 B, **5 instructions**,
     * `src/GXTexture.c:74`. A field getter: `((*(u32 *)(obj + 8) & 0x3FF) + 1) & 0xFFFF`. Its sister
     * `fn_806163E0` reads the SAME word as `((w >> 10) & 0x3FF) + 1`, so the word holds two ten-bit
     * extents. NO frame, NO callee, NO branch, NO data. Its report arm is `f= g= sel=` and the ANSWER
     * is the return word, because a getter writes nothing (see the arm). */
    TLS_CASE_TEXEXT = 61,        /* fn_806163C0 (retail 0x806163C0) */

    /* 5c.46 AP-GR (BATCH 42): `fn_806163E0` - retail 0x806163E0, **20 B**, **5 instructions**,
     * `src/GXTexture.c:84`. The SISTER of kind 61: the same word at `obj+8`, the same `+1`, the same
     * sixteen-bit clamp, and `extrwi r3,r0,10,12` instead of `clrlwi r3,r0,22` - so the OTHER ten-bit
     * extent, `((w >> 10) & 0x3FF) + 1`. Its report arm is `f= g= sel=` and the ANSWER is the return
     * word, exactly as kind 61's. */
    TLS_CASE_TEXEXT2 = 62,       /* fn_806163E0 (retail 0x806163E0) */

    /* 5c.46 AP-GS (BATCH 43): `atn_LoadHandle_getStatus` - retail 0x80473EFC, 28 B, **7
     * instructions**, `src/game_boss_cocoon_shockwave.c:413`. The FOURTH LoadHandle member and a
     * CITATION SHIFT from `atn_LoadHandle_getName` (landed AP-FF): the payload pointer at handle+4, a
     * null guard, then **`lbz r3, 4(r3)`** - the status BYTE - where `getName` has `addi r3,r3,6`.
     * `lbz` takes the MOST SIGNIFICANT byte of the word at +4. Its report arm is `st= lo= nul= pw= hb=`
     * and the ANSWER is the return word. */
    TLS_CASE_LHSTATUS = 63,      /* atn_LoadHandle_getStatus (retail 0x80473EFC) */

    /* 5c.46 AP-GT (BATCH 44): `fn_80477FA4` - retail 0x80477FA4, 28 B, **7 instructions**,
     * `src/game_event_cutscene_cam.c`. A handle getter that returns the word at payload+100, and ONE
     * OF FOUR ADJACENT 28-BYTE BODIES (0x80477FA4/FC0/FDC/FF8, 0x1C apart) whose streams are identical
     * except for that one immediate: +96, +100, +104, +108. Its report arm is
     * `v= n0= n1= n2= nul=` and the ANSWER is the return word. */
    TLS_CASE_CAMFIELD = 64,      /* fn_80477FA4 (retail 0x80477FA4) */

    /* 5c.46 AP-GU (BATCH 45): `fn_80477FC0` - retail 0x80477FC0, 28 B, 7 instructions, the SAME family
     * with `lwz r3, 108(r3)` where kind 64's body has `100`. SAME case block, SAME five report fields,
     * and the only difference is WHICH of the four window words is `v=` - the answer - and which three
     * are the neighbours. Its report arm is `v= n0= n1= n2= nul=`. */
    TLS_CASE_CAMFIELD2 = 65,     /* fn_80477FC0 (retail 0x80477FC0) */

    /* 5c.46 AP-GV (BATCH 46): the family's LAST TWO - `fn_80477FDC` (retail 0x80477FDC, 28 B, 7
     * instructions, `lwz r3, 96(r3)`) and `fn_80477FF8` (retail 0x80477FF8, 28 B, 7 instructions,
     * `lwz r3, 104(r3)`). Same block, same five report fields, `v` on `+96` and `+104` respectively. */
    TLS_CASE_CAMFIELD3 = 66,     /* fn_80477FDC (retail 0x80477FDC) */
    TLS_CASE_CAMFIELD4 = 67,     /* fn_80477FF8 (retail 0x80477FF8) */

    /* 5c.46 AP-GW (BATCH 47): `fn_80615700` - retail 0x80615700, `size:0x1C` = 28 B, **7
     * instructions**, `src/GXLight.c:60`. SIX CONSECUTIVE `stfs` into `obj+0x10`, `+0x14`, `+0x18`,
     * `+0x1C`, `+0x20`, `+0x24` and a `blr` - one 24-byte field window, NO branch, NO load, NO
     * callee, NO data. **The first kind in the layer whose answer is SIX WORDS**: the body returns
     * nothing (r3 comes back unread), so the compared fields are the six words it wrote, the word
     * below the window and the word above it. Its report arm is `sd= a= b= c= d= e= f= w0= w1= w2=
     * w3= w4= w5= lo= hi=` (see the arm). */
    TLS_CASE_LIGHTATTN = 68,     /* fn_80615700 (retail 0x80615700) */

    /* 5c.46 AP-GX (BATCH 48): `fn_80478198` - retail 0x80478198, `size:0x20` = 32 B, **8
     * instructions**, `src/game_event_cutscene_cam.c:846`. A TWO-LEVEL getter: the handle's `+4`
     * word is a payload pointer, the payload's `+0x54` word is a SECOND pointer, and the answer is
     * that object's `+0x2C` word. The guard is on LEVEL 1 ONLY, and the FIRST displacement (0x54) is
     * LARGER than the second (0x2C). Its report arm is `v= d= nul=` plus the return word. */
    TLS_CASE_CAMPTR = 69,        /* fn_80478198 (retail 0x80478198) */

    /* 5c.46 AP-GY (BATCH 49): `GXInitLightDistAttn` - retail 0x80615D20, `size:0x24` = 36 B, **9
     * instructions**, `src/GXLight.c:519`. The AP-GN shape TWICE in one body: a 3-bit field insert
     * into `__GXData+0x254` from the argument's **LOW THREE BITS** (`rlwimi r0,r3,4,25,27` -
     * destination mask 0x70; the first version of this batch carried the brief's `(r3 & 0x700) >> 4`
     * and the comparison printed 4 differing rows, see the block), then a 2-bit OR into
     * `__GXData+0x5FC` (`oris` 0x01000000, `ori` 0x00000004). NO return word (r3 is read, not
     * written), so the compared fields are the TWO words the body rewrites plus the two poison words
     * around EACH of them - the store extent at both displacements. Its report arm is
     * `pat= arg= s1= s2= w1= w2= l1= h1= l2= h2=` (see the arm).
     *
     * THE LATTICE IS 7 ARGUMENT PATTERNS x 2 SEEDS AT +0x254 x 2 SEEDS AT +0x5FC = 28 CELLS, which
     * is EXACTLY the ordinal count kind 70 gets once `TLS_CASE_KINDS` is 71 - so every cell is
     * visited and the census can print `28 of 28`. The two wrong folds of the rotate are separated
     * on the SAME NUMBER of patterns but on DIFFERENT ones (see the block), so their blindness sets
     * differ and the mutation suite's six predictions differ too. */
    TLS_CASE_GXLDIST = 70,       /* GXInitLightDistAttn (retail 0x80615D20) */

    /* 5c.46 AP-GZ (BATCH 50): `fn_806159A0` - retail 0x806159A0, `size:0x1C` = 28 B, **7
     * instructions**, `src/GXLight.c:260`. THREE `fneg` then THREE `stfs`: `obj+0x34 = -f1`,
     * `obj+0x38 = -f2`, `obj+0x3C = -f3` - **the first kind in the layer whose answer is a COMPUTED
     * FLOAT**, which is why its case is the one that MEASURED what `-a` means on this host
     * (`build/a25_neg.c`) and why its specials cell may carry `+0.0`, `-0.0` and a qNaN but NOT an
     * sNaN. NO return word, so the compared fields are the three stored words plus the two poison
     * words around the 12-byte window, and the readback is `sd= a= b= c= w0= w1= w2= lo= hi=`. */
    TLS_CASE_GXNEG = 71,         /* fn_806159A0 (retail 0x806159A0) */

    /* 5c.46 AP-HA (BATCH 51): `GXSetCurrentMtx` - retail 0x80618400, `size:0x20` = 32 B, **8
     * instructions**, `src/GXTev.c:1089`. The AP-GY shape ONE FIELD WIDER and at the DEGENERATE
     * ROTATE: a 6-bit insert into `__GXData+0x80` from the argument's **LOW SIX BITS**
     * (`rlwimi r0,r3,0,26,31` - mask 0x3F, SH = 0, so `rotr(mask, 0) == mask`), then
     * `oris r0,r0,0x400` into `__GXData+0x5FC`. NO return word (r3 is read, not written), so the
     * compared fields are the TWO words the body rewrites plus the two poison words around EACH.
     * Its report arm is `arg= s1= s2= w1= w2= l1= h1= l2= h2=` (see the arm).
     *
     * **SH = 0 IS THE BATCH'S FINDING AND IT IS A REFUSAL**: AP-GY's two wrong folds both subtract
     * the shift from the destination's PPC bit numbers, so at SH = 0 they are the CORRECT function on
     * every input - the census ASSERTS their blindness is 28 of 28 and the mutation suite does not
     * pretend to measure them. What remains observable is the mask's EXTENT, which is why the
     * pattern axis carries a bit ABOVE the field (`0x40`) as well as each of the six bits alone.
     *
     * THE LATTICE IS 7 ARGUMENT PATTERNS x 2 SEEDS AT +0x80 x 2 SEEDS AT +0x5FC = 28 CELLS, exactly
     * the ordinal count kind 72 gets once `TLS_CASE_KINDS` is 73 (`2 048 / 73` leaves 28), so every
     * cell is visited and the census prints `28 of 28`. */
    TLS_CASE_GXCURMTX = 72,      /* GXSetCurrentMtx (retail 0x80618400) */

    /* 5c.46 AP-HB (BATCH 52): `GXSetTexCoordScaleManually` - retail 0x80617200,
     * `config/symbols.txt:14333` (`size:0x20` = 32 B), **8 instructions**, `src/GXTexture.c:1088`.
     * A 3-bit insert into `__GXData+0x254` from the argument's **LOW THREE BITS**
     * (`rlwimi r0,r3,16,13,15` - destination mask PPC 13..15 = 0x00070000, source mask
     * `rotr(0x70000,16)` = 0x00000007, shift 16), then ONE `ori` (**0x6**, bits 1 and 2 - NOT an
     * `oris`) into `__GXData+0x5FC`. NO return word (r3 is read, not written), so the compared
     * fields are the TWO words the body rewrites plus the two poison words around EACH. Its report
     * arm is `arg= s1= s2= w1= w2= l1= h1= l2= h2=` (see the arm).
     *
     * **SH = 16 IS THE SECOND DEGENERATE SHIFT, AND IT REFUSES BOTH OF AP-GY'S WRONG FOLDS**: the
     * subtraction fold is an identity because PPC 13..15 +-16 are both 29..31 (2*SH = 0 mod 32), and
     * `rotl(x,16) == rotr(x,16)` for every word, so the rotation's direction has no observable. Both
     * are asserted blind on every row by `build/a6_shape.py` and REFUSED, not measured. What IS live
     * is the rotate OMITTED (`arg & 0x70000`), blind only on arguments 0 and 8.
     *
     * THE LATTICE IS 9 ARGUMENT PATTERNS x 3 SEED PAIRS = 27 CELLS, exactly the ordinal count kind
     * 73 gets once `TLS_CASE_KINDS` is 74 (`2 048 = 74*27 + 50`, so kinds 50..73 get 27), so every
     * cell is visited exactly once and the census prints `27 of 27`.
     *
     * **(KKKKKK) IS PAID BY THIS KIND, AND THE BILL WAS *OPTION (a)*.** `TLS_CASE_KINDS` 73 -> 74
     * takes kinds 50..73 from 28 rows to 27 and kinds 0..3 from 29 to 28, and the two LANDED
     * exactly-28-cell designs - kind 70 (AP-GY) and kind 72 (AP-HA) - each lose ONE cell:
     * measured, both lose `(pattern 6, s1 = the second seed, s2 = the second seed)`, because
     * ordinal 27 of each is no longer generated. `build/a27_bill.py` re-derived both lattices at 27
     * rows and **neither gained a blindness collision** (the ADJACENT blindness sets stay
     * distinct), so the bill is the SMALL one: `build/a24_third.py`'s and `build/a26_third.py`'s
     * `len(cell) != len(pats) * 4` assertion now DERIVES the reachable cell count from
     * `TLS_CASE_KINDS` and `CASES` instead of assuming the full 28. `CASES` did NOT move, so the
     * fixture table and every historical record's own numbers stand as measured. */
    TLS_CASE_GTXSCALE = 73,      /* GXSetTexCoordScaleManually (retail 0x80617200) */

    /* 5c.46 AP-HD (BATCH 54): `mem_realloc` - retail 0x800846FC, `config/symbols.txt:1567`
     * (`size:0x1B8` = **440 B**), **110 instructions**, `src/game_field.c:479`, the THIRD body in
     * `port/code/field.c` - so the unit count stays **35**.
     *
     * **IT IS `mem_free`'s BODY (0x800844D8, 428 B, 107 instructions, landed AP-GJ) WITH ONE
     * INSTRUCTION CHANGED**: a multiset difference of the two retail streams leaves only the frame
     * (0x20 vs 0x10), one extra saved register (r29) and **`or r6, r30, r30` where the sibling has
     * `li r6, 0`** - the SIZE travels exactly where `mem_free` puts a constant. Everything else (the
     * lazy guard, the ~40-store initialisation, the two `bdnz` zeroing loops, the five
     * `field_initContext` calls, `fn_80082CAC`, `__register_global_object`, the flag) is the
     * sibling's, byte for byte.
     *
     * THE LATTICE IS 3 (old,size) PAIRS x 3 RECORD SEEDS x 3 CALL COUNTS = 27 CELLS, exactly the 27
     * ordinals kind 74 gets once `TLS_CASE_KINDS` is 75 (`2 048 = 75*27 + 23`). **Its named
     * coincidence is that pattern 0's size is 0, which makes the tail `fn_800832AC(record, old,
     * record[4], 0)` - i.e. THIS BODY WITH SIZE 0 IS `mem_free`**, so the sibling-carryover mutation
     * has a blind cell instead of being invisible everywhere. The `c` axis is the LAZY GUARD's: the
     * flag is seeded to 0, so call 1 initialises and calls 2..3 take the branch - which is where a
     * model that re-initialised would zero the free lists the tail appends to.
     *
     * Report arm: `sd= old= sz= c= fl= w4= w1B0= head= ri= dg=` (see the arm). **(KKKKKK)**: this
     * kind takes `TLS_CASE_KINDS` to 75, which turns `2 048 = 74*27 + 50` into `75*27 + 23` - so
     * kinds **0..22** keep 28 rows and kinds **23..74** get 27, and **the three lattices whose cell
     * count equals the ordinal count (kinds 70, 72 and 73) all STAY at 27, so NO CELL IS LOST**.
     * Measured with `build/a27_forward.py` before the kind was written. */
    TLS_CASE_MEMREALLOC = 74,    /* mem_realloc (retail 0x800846FC) */

    TLS_CASE_KINDS = 75
};

static unsigned int tls_case_lcg(unsigned int* s) {
    *s = *s * 1664525u + 1013904223u;
    return *s;
}

/* Values whose last bits, edge behaviour (zero, NaN, denormal, infinity) and magnitude all matter. */
static const unsigned int tls_case_specials[16] = {
    0x00000000u, 0x80000000u, 0x3F800000u, 0xBF800000u,
    0x00000001u, 0x007FFFFFu, 0x7F800000u, 0xFF800000u,
    0x7FC00000u, 0x7F800001u, 0x0C000000u, 0x4C000000u,
    0x40400000u, 0x40800000u, 0x3F000000u, 0x437F0000u,
};

/* The 16 input words of a case. Deterministic in `index`; every 8th case is drawn from the special
 * table so the edge behaviour is covered, and the rest are ordinary values in [-100, 100]. */
static void tls_case_words(unsigned int index, unsigned int w[TLS_CASE_WORDS]) {
    unsigned int s = 0x9E3779B9u ^ (index * 2654435761u);
    int i;
    for (i = 0; i < TLS_CASE_WORDS; ++i) {
        unsigned int r = tls_case_lcg(&s);
        if ((index & 7u) == 0u) {
            w[i] = tls_case_specials[(index / 8u + (unsigned int)i) & 15u];
        } else if ((index & 15u) == 3u) {
            w[i] = 0x41200000u + (r & 0x00FFFFFFu);         /* ~10.0 + a positive fraction */
        } else {
            /* a value in [-100, 100]: mantissa from the LCG, exponent in [0x4000..0x42C0] */
            w[i] = 0x40000000u + (r & 0x000FFFFFu);
            w[i] |= 0x02000000u & (r << 8);
            if (r & 0x80000000u)
                w[i] |= 0x80000000u;
        }
    }
}

static int tls_case_function(unsigned int index) { return (int)(index % (unsigned int)TLS_CASE_KINDS); }

/* The argument `fn_805E09A0` publishes. Shared so the two sides call it with the SAME value; it is
 * deliberately not a small constant, so a store the port loses is a differing WORD and not a pass. */
static unsigned int tls_case_vtxhook_value(unsigned int index) {
    return 0x5EED0000u ^ (index * 2654435761u);
}

/* 5c.46 AP-FL: the SECOND matrix operand. `tls_case_words` fills sixteen words and a concatenation
 * needs two twelve-word operands, so the second one is the SAME generator at a derived index -
 * deterministic, shared by both sides, and carrying the same special patterns (on every third
 * case the specials table reaches matrix b, which is what makes a NaN/inf in the second operand a
 * compared difference rather than an untested path). */
static void tls_case_matrix_b(unsigned int index, unsigned int w[TLS_CASE_WORDS]) {
    tls_case_words(index * 3u + 1u, w);
}

/* 5c.46 AP-FM: `fn_8009A490`'s COUNT, 0..3. It is the case's ORDINAL (`index / KINDS`), never
 * `index & 1` - for a fixed kind `index = 31 + 32m`, so `index & 1` is always 1 and the low half of
 * the range would never run (AP-FF trap (a), measured there as "the no-payload half never ran").
 *
 * ZERO IS THE IMPORTANT ONE: the body's loop is TEST-FIRST (`b` past the body to `cmpwi r28, 0`), so
 * a count of 0 writes NOTHING. A do-while - the "natural" C spelling of a loop whose counter is
 * decremented at the bottom - writes one matrix too many, and because the destination is poisoned
 * whole the extra matrix is a differing word instead of a silent no-op. */
static unsigned int tls_case_focus_count(unsigned int index) {
    return (index / (unsigned int)TLS_CASE_KINDS) % (TLS_CASE_FOCUS_MTXS + 1u);
}

/* AP-FO: the INDIRECTION. A PERMUTATION, not 0,1,2,3 - an ascending index makes the indexed walker
 * indistinguishable from its non-indexed sibling, which is exactly the misreading this kind exists to
 * catch. Four rows, cycled by the ordinal; the indices address B, which holds four matrices. */
static unsigned int tls_case_focus_index(unsigned int index, unsigned int k) {
    static const unsigned int perm[4][4] = {
        { 0u, 1u, 2u, 3u }, { 2u, 0u, 3u, 1u }, { 3u, 2u, 1u, 0u }, { 1u, 3u, 0u, 2u }
    };
    return perm[(index / (unsigned int)TLS_CASE_KINDS) % 4u][k & 3u];
}

/* AP-FO: the operand streams. A holds four matrices, B four, the parent one - all on ONE `index*13`
 * base with disjoint slots, so no two blocks share an LCG stream. */
static void tls_case_focusidx_words(unsigned int index, unsigned int slot, unsigned int w[TLS_CASE_WORDS]) {
    tls_case_words(index * 13u + slot, w);
}

/* AP-FM: element k of a source array (k < 3) for side 0 (array A) or 1 (array B), and the parent.
 * The six operand indices are `index*7 + 2k + side` = 0..5 and the parent's is `index*7 + 6`, so the
 * seven blocks are seven DIFFERENT LCG streams - distinct from each other and from the two AP-FL
 * matrices (`index` and `index * 3 + 1`). A shared stream would let a case compare a product of two
 * blocks that hold the same words, which is the shape that agrees on both sides for the wrong
 * reason. */
static void tls_case_focus_matrix(unsigned int index, unsigned int k, unsigned int side,
                                  unsigned int w[TLS_CASE_WORDS]) {
    tls_case_words(index * 7u + 2u * k + side, w);
}
static void tls_case_focus_parent(unsigned int index, unsigned int w[TLS_CASE_WORDS]) {
    tls_case_words(index * 7u + 6u, w);
}

/* 5c.46 AP-FN: `fn_800832AC`'s four inputs and its seven answers, as an EXPLICIT LATTICE over the
 * case's ordinal `m = index / KINDS` - and the reason for a lattice rather than four independent
 * modulo axes is a measurement: the first version used `m % 6` for the class and `(m / 2) % 3` for
 * the mode, and those two are CORRELATED (both have period 6 in m), so the (mode 0, ordinary class)
 * pair - the ONLY combination that walks all five containers - never occurred, and every one of the
 * 62 kind-32 cases made ONE or TWO dispatches. `differing: 0` over a set that never reaches an arm
 * is AP-FF trap (a) exactly ("a fixed kind makes `index & 1` a constant"), and READING THE EMITTED
 * LINES is what caught it (the log's `n=` column was 1 or 2 for all 62).
 *
 *   m  0..17  (mode, class) = (m % 3, (m / 3) % 6), request 0x10, guards 3, NOTHING answers
 *             -> all eighteen pairs, with the longest walk where the body allows it (5, 3, 2 or 1)
 *   m 18..35  the same eighteen pairs with request 0xFFFFFFF0 (LARGER than both boundaries)
 *   m 36..47  mode 0, ordinary class, request 0x10, ONE container answering at a time (bits 0..6)
 *   m 48..61  request x guards on a 14-case block (requests 0x10/0x40/0x41/0x60/0x61/0xFFFFFFF0,
 *             guards 0..3), mode 0, ordinary class, nothing answering */
static unsigned int tls_case_alloc_ord(unsigned int index) {
    return index / (unsigned int)TLS_CASE_KINDS;
}
static unsigned int tls_case_alloc_kind(unsigned int index) {
    static const unsigned int k[6] = { 0xdu, 0xeu, 0x9u, 0x0u, 0x1u, 0x2u };
    unsigned int m = tls_case_alloc_ord(index);
    if (m < 36u) return k[(m / 3u) % 6u];
    return 0x0u;                                   /* a class that is none of 0xd, 0xe, 0x9 */
}
static unsigned int tls_case_alloc_request(unsigned int index) {
    static const unsigned int r[6] = { 0x10u, 0x40u, 0x41u, 0x60u, 0x61u, 0xFFFFFFF0u };
    unsigned int m = tls_case_alloc_ord(index);
    if (m < 18u) return 0x10u;
    if (m < 36u) return 0xFFFFFFF0u;
    if (m < 48u) return 0x10u;
    return r[(m - 48u) % 6u];
}
static unsigned int tls_case_alloc_mode(unsigned int index) {
    unsigned int m = tls_case_alloc_ord(index);
    return (m < 36u) ? (m % 3u) : 0u;
}
static unsigned int tls_case_alloc_guards(unsigned int index) {   /* bit 0 = +0x3c, bit 1 = +0xcc */
    unsigned int m = tls_case_alloc_ord(index);
    return (m < 48u) ? 3u : (((m - 48u) / 6u) % 4u);
}
static unsigned int tls_case_alloc_answers(unsigned int index) {  /* seven bits, one per container */
    unsigned int m = tls_case_alloc_ord(index);
    if (m < 36u) return 0u;                        /* the LONG walks: nothing answers */
    if (m < 48u) return 1u << ((m - 36u) % 7u);    /* one container answers, cycling 0..6 */
    return 0u;
}
/* the value the body threads through r5 to every callee (`ctx[4]` = 0x20 in the real call). It is
 * NEVER zero, so a body that dropped the slot is a differing word in the log and not a coincidence. */
static unsigned int tls_case_alloc_arg3(unsigned int index) {
    return 0x20u + ((index / (unsigned int)TLS_CASE_KINDS) % 5u) * 0x11u;
}

/* =============================================================================================
 * 5c.46 AP-FP: `mem_alloc`'s case set - an EXPLICIT LATTICE over the ordinal `m = index / KINDS`,
 * and it is not the allocator's lattice with a different entry point.
 *
 * The body has TWO halves and the lattice drives both:
 *   1. `if ((s8)flag == 0)` - the 33 stores, the two zero-fill loops, the five `field_initContext`s,
 *      the arena slicer and the registration. COLD cases let it run and POISON the context first,
 *      so every word it is supposed to write is a difference if it does not;
 *   2. the allocator dispatch, which is where the interlock lives: `fn_80082CAC` writes the two
 *      carved block pointers at **ctx+0x3c and ctx+0xcc**, and `fn_800832AC` later tests THOSE TWO
 *      WORDS as the guards on the +0x38/+0xc8 containers. A cold, ordinary-class, request <= 0x40
 *      case therefore records FIVE dispatches (2 slicer + 3 allocator), not three.
 *
 *   m  0.. 5  COLD, class 0,     request = r[0..5]  (0x10 0x40 0x41 0x60 0x61 0xFFFFFFF0)
 *             -> crosses BOTH unsigned boundaries (<=0x60, <=0x40) while the two guards are the
 *                slicer's own non-zero pointers: n = 5, 5, 4, 4, 3, 3
 *   m  6..11  COLD, class 0xd/0xe/0x9 twice each (request 0x10, then 0xFF)
 *             -> the three single-container shortcuts, which ignore the mode and the request
 *   m 12..13  COLD, class 0, request 0x00 / 0x3F: the low end of both boundaries
 *   m 14..31  WARM (flag set), the {mode x guards x request} lattice, one cell per ordinal:
 *               mode    = (m-14) % 3            (0, 1, 2 - 2 is "neither", which reads NO guard)
 *               guards  = 3 if ((m-14)/3)%2      (both carved, or neither)
 *               request = r[((m-14)/6) % 3]      (0x10, 0x40, 0x41)
 *             -> 18 cells, 16 DISTINCT behaviours: the two mode-2 cells are the same run, because
 *                both guard tests live inside the mode==0 and mode==1 arms. Stated rather than
 *                hidden - counting the emitted `n=` shapes is what says so (AP-FN trap (AAA)).
 *   m 32..38  WARM, mode 0, both guards, request 0x10, ONE container answering: bit (m-32)
 *             -> the stop position of the five-step walk, one container at a time
 *   m 39..41  WARM, class 0xd/0xe/0x9, request 0x1000, nothing answering
 *   m 42..47  WARM, mode 0, both guards, the six-request boundary ladder again
 *   m 48..57  COLD, class 0, request 0x10 - ten cases whose ARENA PAIR differs
 *             (`tls_case_arena_pair` reads the same ordinal), i.e. the slicer's four MEM1 and
 *             three MEM2 behaviours reached THROUGH `mem_alloc`, which is the half a direct
 *             `fn_800832AC` case cannot see.
 *
 * 58 ordinals is what 2 048 / 35 gives (index = 34 + 35m <= 2047 -> m <= 57), and the lattice is
 * sized to it rather than to a round number.
 * ============================================================================================= */
static unsigned int tls_case_ma_ord(unsigned int index) {
    return index / (unsigned int)TLS_CASE_KINDS;
}
/* 1 = the constructor RUNS (the flag is cold) */
static unsigned int tls_case_ma_cold(unsigned int index) {
    unsigned int m = tls_case_ma_ord(index);
    return (m < 14u || m >= 48u) ? 1u : 0u;
}
static unsigned int tls_case_ma_request(unsigned int index) {
    static const unsigned int r[6] = { 0x10u, 0x40u, 0x41u, 0x60u, 0x61u, 0xFFFFFFF0u };
    unsigned int m = tls_case_ma_ord(index);
    if (m < 6u)  return r[m];
    if (m < 12u) return ((m - 6u) & 1u) ? 0xFFu : 0x10u;
    if (m < 14u) return ((m - 12u) & 1u) ? 0x3Fu : 0x00u;
    if (m < 32u) return r[((m - 14u) / 6u) % 3u];
    if (m < 39u) return 0x10u;
    if (m < 42u) return 0x1000u;
    if (m < 48u) return r[m - 42u];
    return 0x10u;
}
static unsigned int tls_case_ma_kind(unsigned int index) {
    static const unsigned int k[3] = { 0xdu, 0xeu, 0x9u };
    unsigned int m = tls_case_ma_ord(index);
    if (m >= 6u && m < 12u) return k[(m - 6u) / 2u];   /* 0xd 0xd 0xe 0xe 0x9 0x9 */
    if (m >= 39u && m < 42u) return k[m - 39u];
    return 0x0u;                                       /* a class that is none of the three */
}
static unsigned int tls_case_ma_mode(unsigned int index) {
    unsigned int m = tls_case_ma_ord(index);
    if (m < 14u || m >= 32u) return 0u;
    return (m - 14u) % 3u;
}
static unsigned int tls_case_ma_guards(unsigned int index) {   /* bit 0 = +0x3c, bit 1 = +0xcc */
    unsigned int m = tls_case_ma_ord(index);
    if (m < 14u) return 0u;                            /* the constructor writes both */
    if (m < 32u) return (((m - 14u) / 3u) % 2u) ? 3u : 0u;
    if (m < 39u) return 3u;
    if (m < 42u) return 0u;
    if (m < 48u) return 3u;
    return 0u;
}
static unsigned int tls_case_ma_answers(unsigned int index) {  /* bit k = container k answers */
    unsigned int m = tls_case_ma_ord(index);
    if (m >= 32u && m < 39u) return 1u << (m - 32u);
    return 0u;
}

/* =============================================================================================
 * 5c.46 AP-FQ: `atn_Lockon_updateTargetTextures`'s case set - an EXPLICIT LATTICE, and the row
 * table is the subject because the body's three per-entry branches have to be reachable in
 * COMBINATION, not one at a time.
 *
 * The body, per entry k < count:
 *   idx  = a[k]                       SIGNED; `idx <= -1` SKIPS the entry entirely
 *   ent  = *(b[k] + 0xc) + idx*0x18   the 0x18-byte entry
 *   ent[8] == 0  -> mem_alloc(0x14, 6)  (the record, four sites, the first one wins)
 *   ent[8] != 0  -> the four floats are written into the EXISTING record
 *   ent[0x11] != 0 && ent[4] != 0 -> atn_LH_Texture_destructAndFree(ent[4], 1), then clear both
 *   ent[4] = target                   ALWAYS
 *
 * so a row is three 5-bit classes, one per entry:
 *   bits 0..1  index class:  0 -> `a[k] = -1` (skip),  1/2/3 -> `a[k] = 0/1/2`
 *   bit  2     PRE-SET the record (`ent[8]` non-zero): the four stores then happen with NO
 *              allocation, which is the half a fresh-record row cannot see
 *   bit  3     the FREE is armed (`ent[0x11] = 1` and `ent[4] = TLS_CASE_MT_OLD`)
 *   bit  4     `ent[4] = 0` even though the free is armed - the `&& ent[4] != 0` half of the guard,
 *              i.e. the one branch that neither "armed" nor "clear" alone can reach
 *
 * `count = m % 4` and `row = (m / 4) % 14`: 56 cases is what 2 048 / 36 gives
 * (index = 35 + 36m <= 2047 -> m <= 55), i.e. four counts over each of the fourteen rows. Count 0
 * is the TEST-FIRST case (nothing is written at all); count 1..3 exercise the loop bound, which is
 * why row 0's three "allocate" entries only all fire when count == 3.
 * ============================================================================================= */
static const unsigned char tls_case_mt_row[TLS_CASE_MT_ROWS][3] = {
    { 0x01, 0x01, 0x01 },   /* every entry: fresh record, no free  -> three allocations            */
    { 0x02, 0x02, 0x02 },   /* stride 1 (idx 0 -> 1 -> 2 through the SAME base)                    */
    { 0x03, 0x03, 0x03 },   /* stride 2                                                            */
    { 0x05, 0x05, 0x05 },   /* pre-set record: four stores, NO allocation                          */
    { 0x09, 0x09, 0x09 },   /* fresh record AND the free armed                                     */
    { 0x0D, 0x0D, 0x0D },   /* pre-set record AND the free armed                                   */
    { 0x00, 0x00, 0x00 },   /* every entry SKIPPED (idx == -1): the body writes NOTHING            */
    { 0x09, 0x00, 0x01 },   /* free / skip / plain - the three paths in one row                    */
    { 0x0D, 0x01, 0x02 },   /* pre-set+free / plain / plain                                        */
    { 0x05, 0x00, 0x09 },   /* pre-set / skip / free                                               */
    { 0x02, 0x0A, 0x00 },   /* plain / free at stride 1 / skip                                     */
    { 0x0B, 0x03, 0x04 },   /* free at stride 2 / plain at stride 2 / skip                         */
    { 0x06, 0x06, 0x06 },   /* pre-set at stride 1                                                 */
    { 0x1E, 0x1E, 0x1E },   /* armed, pre-set AND `ent[4] == 0`: the SECOND half of the guard      */
};

static unsigned int tls_case_mt_ord(unsigned int index) {
    return index / (unsigned int)TLS_CASE_KINDS;
}
static unsigned int tls_case_mt_count(unsigned int index) {
    return tls_case_mt_ord(index) & 3u;
}
static unsigned int tls_case_mt_class(unsigned int index, unsigned int k) {
    return (unsigned int)tls_case_mt_row[(tls_case_mt_ord(index) >> 2) % TLS_CASE_MT_ROWS][k % 3u];
}
/* the f32 ARGUMENT (`fmr f25, f1`). Drawn from the case's own word table, so every 8th case hands
 * the body one of the SPECIAL patterns - a NaN or a denormal alpha then has to survive the five
 * record stores unchanged, and a body that did arithmetic instead of a copy would show it. */
static unsigned int tls_case_mt_alpha(unsigned int index) {
    unsigned int w[TLS_CASE_WORDS];
    tls_case_words(index, w);
    return w[2];
}
/* The TARGET pointer the body stores into every entry's +4 - and the ONE case where it is 0, which
 * makes the body return before the loop's first test (`cmpwi r4,0 ; bc 12,2` at 0x8009552C). The
 * other 55 cases must have a NON-NULL target or the whole lattice would be dead: a "natural" 50/50
 * split would waste half of it, so exactly one cell (m = 55, i.e. row 13 with count 3) carries the
 * null. `code_test.c` proves the null path a second time, where the empty log is asserted. */
static unsigned int tls_case_mt_target(unsigned int index) {
    if ((tls_case_mt_ord(index) >> 2) % TLS_CASE_MT_ROWS == TLS_CASE_MT_ROWS - 1u &&
        tls_case_mt_count(index) == 3u)
        return 0u;
    return TLS_CASE_MT_OLD;
}

/* =============================================================================================
 * 5c.46 AP-FR (BATCH 16): the case sets of `atn_Model_updateMatrices`'s four remaining leaves.
 *
 * THE BLEND LOOPS. Two axes, MIXED RADIX so the pair is a full lattice: `count = m % 3` (the radix
 * 3 axis) and `tuple = (m / 3) % 12` (the radix after it). m = 0..35 then covers all 36 cells
 * exactly once, and 2 048 / 40 gives 52 ordinals, so the lattice is covered with room to spare.
 * THE RADIX MUST READ THE PREVIOUS AXIS'S MODULUS - `(m / 2) % 3` on a `m % 6` axis is AP-FN's
 * trap (AAA): both had period 6, the one pair that mattered never occurred, and `differing: 0` was
 * true and worthless. Here the divisor is 3, exactly the modulus of the axis above it.
 *
 * THE COUNT IS 1..3 AND NEVER 0. Both bodies are `mtctr` + `bdnz` DO-WHILES, so a count of 0
 * decrements CTR to 0xFFFFFFFF and walks ~2^32 matrices through the destination - a hang, not a
 * failure (AP-FN trap (RR)'s worse half). The retail's own caller guards it, so count 0 is
 * unreachable in the game; it is DERIVED here and NOT DRIVEN, and `code_test.c` states it.
 *
 * THE INDICES come from a TWELVE-TUPLE table rather than `m % 4` per term, because three independent
 * modulo-4 axes over 52 ordinals only reach 52 of the 64 triples and, worse, the ORDER of the terms
 * would be uncorrelated with the count. The table is built so that 3 appears in every position,
 * `idxA != idxB` in most rows, and several rows have all three equal (which is the only way to tell
 * an implementation that skips the multiply from one that does not: a zero weight on a repeated
 * index is a different number from a missing term).
 *
 * THE WEIGHTS ARE RAW WORDS, stored where the body's `lfs` reads them. Every eighth case therefore
 * hands the multiply a NaN / infinity / denormal / ±0 from the shared specials table, and the two
 * implementations must agree BIT FOR BIT - the same exposure `PSMTXConcat`'s case set already has.
 * ============================================================================================= */
static unsigned int tls_case_bl_ord(unsigned int index) {
    return index / (unsigned int)TLS_CASE_KINDS;
}
static unsigned int tls_case_bl_count(unsigned int index) {
    return 1u + (tls_case_bl_ord(index) % 3u);          /* 1..3, never 0 (see above) */
}
static void tls_case_bl_idx(unsigned int index, unsigned int* ia, unsigned int* ib,
                            unsigned int* ic) {
    static const unsigned char tup[12][3] = {
        { 0u, 1u, 2u }, { 3u, 2u, 1u }, { 1u, 3u, 0u }, { 2u, 0u, 3u },
        { 3u, 3u, 2u }, { 0u, 2u, 1u }, { 1u, 1u, 3u }, { 2u, 3u, 0u },
        { 0u, 0u, 2u }, { 3u, 1u, 1u }, { 2u, 2u, 3u }, { 1u, 0u, 2u }
    };
    unsigned int t = (tls_case_bl_ord(index) / 3u) % 12u;
    *ia = (unsigned int)tup[t][0];
    *ib = (unsigned int)tup[t][1];
    *ic = (unsigned int)tup[t][2];
}
/* one LCG stream per SOURCE MATRIX, `index * 11 + k` for k = 0..3: four streams that share no base
 * with each other, with the AP-FM/AP-FO matrices (`index`, `index * 3`, `index * 7`, `index * 13`),
 * or with the weights below (`index * 11 + 4..6`). */
static void tls_case_bl_src(unsigned int index, unsigned int k, unsigned int w[TLS_CASE_WORDS]) {
    tls_case_words(index * 11u + k, w);
}
static unsigned int tls_case_bl_weight(unsigned int index, unsigned int slot) {
    unsigned int w[TLS_CASE_WORDS];
    tls_case_words(index * 11u + 4u + slot, w);
    return w[0];
}

/* `DCZeroRange`: THE OFFSET INSIDE THE 32-BYTE BLOCK IS THE CASE. `dcbz` aligns DOWN, so the count
 * adds `addr & 31` before rounding up; the pair (nBytes = 32, off = 0) makes ONE block while
 * (32, 1) makes TWO, and that pair is the whole idiom. Radix: `len = m % 6`, `off = (m / 6) % 8` -
 * 48 cells, and 2 048 / 40 gives 52 ordinals, so all 48 occur. The longest range (0x100 bytes at
 * off 31) zeroes 9 blocks = 0x120 bytes, which is why the block is 0x180 and its last 0x60 bytes
 * are the "nothing past the end" check. */
static const unsigned int tls_case_dcz_off[8] = { 0u, 1u, 4u, 8u, 16u, 24u, 28u, 31u };
static const unsigned int tls_case_dcz_len[6] = { 0u, 1u, 31u, 32u, 33u, 0x100u };
static unsigned int tls_case_dcz_offset(unsigned int index) {
    unsigned int m = tls_case_bl_ord(index);
    return tls_case_dcz_off[(m / 6u) % 8u];
}
static unsigned int tls_case_dcz_count(unsigned int index) {
    unsigned int m = tls_case_bl_ord(index);
    return tls_case_dcz_len[m % 6u];
}

/* `fn_80476130`: the NULL GUARD is the case, and it is split 1-in-3 rather than 1-in-2 because the
 * non-null arm carries the offset and the pointer width (AP-FQ trap (III): a dimension that
 * switches the body off must not be half the lattice). The word the getter returns and the word
 * just BELOW the offset are both generated, so `+0x6c` and not `+0x68` is a compared difference. */
static unsigned int tls_case_ev_null(unsigned int index) {
    return (tls_case_bl_ord(index) % 3u) == 0u ? 1u : 0u;
}
static unsigned int tls_case_ev_word(unsigned int index) {
    unsigned int w[TLS_CASE_WORDS];
    tls_case_words(index * 5u + 2u, w);
    return w[0];
}
static unsigned int tls_case_ev_word68(unsigned int index) {
    unsigned int w[TLS_CASE_WORDS];
    tls_case_words(index * 5u + 3u, w);
    return w[0] | 1u;                    /* never equal to the +0x6c word, by construction */
}

/* =============================================================================================
 * 5c.46 AP-FS (BATCH 17): the RADAR tier's two case sets and the DMA spin's.
 *
 * THE RADAR LOOPS ARE TEST-FIRST AND THEIR BOUND IS UNSIGNED, so - unlike AP-FR's blend loops -
 * **count 0 is a NORMAL CASE that writes nothing** and must be driven: it is the one input that
 * separates `while (i < count)` from a do-while, and the destination is poisoned whole so a body
 * that runs once too often is a differing word. `cmplw` (unsigned) is also why a count with the top
 * bit set is NOT driven: it is a bound of ~2^32 matrices, i.e. a hang, not a failure.
 *
 * THE LATTICE IS MIXED RADIX over the two axes that matter: `count = m % 4` and the index PERMUTATION
 * row `= (m / 4) % 4` - the divisor is the modulus of the axis above it, which is AP-FN trap
 * (AAA)'s rule and AP-FR trap (LLL)'s instrument. 2 048 / 43 gives 47 ordinals, so all 16 cells
 * occur. The permutation matters for `fn_80090834` and is IGNORED by `fn_800908FC` (which takes no
 * index array), so the two kinds share the generator and one of them cannot see half of it - stated
 * rather than "fixed" by giving them different generators, because a shared operand set is what
 * lets a wrong body show up as a differing word in a known position.
 * ============================================================================================= */
static unsigned int tls_case_rd_count(unsigned int index) {
    return (index / (unsigned int)TLS_CASE_KINDS) % 4u;             /* 0..3, and 0 is IMPORTANT */
}
static unsigned int tls_case_rd_index(unsigned int index, unsigned int k) {
    static const unsigned char perm[4][4] = {
        { 0u, 1u, 2u, 3u }, { 3u, 1u, 0u, 2u }, { 2u, 3u, 1u, 0u }, { 1u, 0u, 3u, 2u }
    };
    return (unsigned int)perm[(index / (unsigned int)TLS_CASE_KINDS / 4u) % 4u][k & 3u];
}

/* `fn_805ED5A0`: HID2 and `len`. THE ONLY TERMINATING INPUTS ARE `len >= DMAQL`, because the body
 * re-reads HID2 every iteration and nothing in it writes HID2 - the retail relies on a DMA engine
 * draining the queue, which no transcription of the guest can do. So the two axes are `DMAQL` (0..15)
 * and `len = 15 + 0..3`.
 *
 * **`len` IS NOT `DMAQL + k`, AND THE REASON IS THAT THE HARNESS MUST NOT BE ABLE TO HANG.** With
 * `len = DMAQL + k` a correct extraction returns, but a WRONG one - the top nibble of the seed is
 * 0xA, i.e. 10 - would read `q > len` and spin for ever, which the comparison tool shows as a stall
 * rather than as a failure (AP-FR trap (JJJ): a hang is worse than a fail). At `len >= 15` EVERY
 * 4-bit extraction terminates, so no future edit to the extraction can hang the 2 048-case run.
 *
 * THE PRICE IS NAMED RATHER THAN HIDDEN: this kind therefore CANNOT discriminate WHICH four bits the
 * body reads - the only branch that could tell them apart is a permanent spin. What it does prove is
 * that the body TERMINATES on every cell the two callers can reach and leaves HID2 alone (the line
 * prints `after=` beside `hid2=`), and the extraction itself is one line under the retail word it
 * transcribes. This is AP-FI's lesson ("a reference that no-ops is not a model") applied from the
 * other side: a case set that cannot reach the discriminating branch does not get to claim it. */
static unsigned int tls_case_dm_qlen(unsigned int index) {
    return (index / (unsigned int)TLS_CASE_KINDS) % 16u;
}
static unsigned int tls_case_dm_len(unsigned int index) {
    unsigned int m = index / (unsigned int)TLS_CASE_KINDS;
    return 15u + (m / 16u) % 4u;                                   /* >= any 4-bit extraction */
}
static unsigned int tls_case_dm_hid2(unsigned int index) {
    /* PSE and LSQE stay set: every other kind's `psq_l` needs them (the oracle's
     * `psq_check_enabled` raises an illegal instruction without them).
     *
     * AP-FV MOVED THE QUEUE FROM BITS 8..11 TO BITS **24..27**, which is where the body actually
     * reads it: `rlwinm r4, r4, 8, 28, 31` is `rotl32(v,8) & 0xF` = `(v >> 24) & 0xF` (see
     * `port/code/cache.c`). The seed kept `q` at bits 8..11 for two batches, i.e. the axis was
     * DEAD - the body read 0 from `0xA0000000` on every case and the `q` dimension only ever
     * reached the printed line. `0xA0000000`'s own bits 24..27 are ZERO, so `q` now IS the value the
     * loop compares, and `ql=` in the report is that value rather than a copy of the seed. */
    return 0xA0000000u | ((tls_case_dm_qlen(index) & 0xFu) << 24);
}

/* =============================================================================================
 * 5c.46 AP-FT (BATCH 18): `fn_800909B0`'s case set. The SAME two axes as AP-FS's siblings -
 * `count = m % 4` (0..3, and **0 is safe because the loop is GUARDED**: `mtctr` + `cmpwi` + `ble`
 * at 0x800909B4, plus the `bdnz` at the bottom) and the index PAIR from a four-tuple table at
 * `(m / 4) % 4` - so the pair is a full 4 x 4 lattice over the 46 ordinals that 2 048 / 44 gives.
 * **THE DIVISOR IS THE PREVIOUS AXIS'S MODULUS** (AP-FN trap (AAA)): `count = m % 4` and the tuple
 * divides by 4, so no two cells collapse.
 *
 * BOTH INDICES ADDRESS THE SAME FOUR-MATRIX ARRAY, which is what makes a swapped pair or a doubled
 * one a differing number: {0,1} and {1,0} give `m0*w1 + m1*w2` against `m1*w1 + m0*w2`, and only a
 * case that draws both can tell a body that reads `rec[+4]`/`rec[+0xc]` from one that reads them
 * the other way round. The record's two WEIGHTS are RAW WORDS, so every eighth case hands an
 * `fmuls` a NaN, an infinity or a denormal out of the shared specials table.
 * ============================================================================================= */
static unsigned int tls_case_ar_count(unsigned int index) {
    return (index / (unsigned int)TLS_CASE_KINDS) % 4u;             /* 0..3, and 0 is IMPORTANT */
}
static unsigned int tls_case_ar_index(unsigned int index, unsigned int which) {
    static const unsigned char pair[4][2] = { { 0u, 1u }, { 3u, 2u }, { 2u, 0u }, { 1u, 3u } };
    unsigned int m = (index / (unsigned int)TLS_CASE_KINDS) / 4u;
    return (unsigned int)pair[m % 4u][which & 1u];
}

/* =============================================================================================
 * 5c.46 AP-FU (BATCH 19): `fn_80090C58`'s case set - the same two axes as `TLS_CASE_ARBLEND`
 * (`count = m % 4`, and 0 IS SAFE because this loop is guarded) with the index axis widened from a
 * PAIR to a TRIPLE, because the body has three terms.
 *
 * THE RADIX IS STILL MIXED AND THE DIVISOR IS STILL THE MODULUS ABOVE IT (AP-FN trap (AAA)):
 * `count = m % 4`, `tuple = (m / 4) % 11`. 2 048 / 45 gives 45 ordinals, so `m / 4` runs 0..11 and
 * every one of the eleven tuples occurs with all four counts except the last, which occurs once at
 * count 0 - the predicted census is **12 / 11 / 11 / 11** and the run prints it.
 *
 * THE ELEVEN TUPLES ARE AP-FR's TWELVE WITH THE ROW THAT CONTAINS NO `3` DROPPED, and the reason is
 * the one thing the tuple axis has to reach: index 3 is the LAST of the four source matrices, so a
 * body that scaled by 0x30 and then masked, or that read `idx + 1`, has to differ from a correct one
 * in EVERY position. Checked row by row: position A has 3 in rows 1, 4 and 9; position B in rows 2,
 * 4 and 7; position C in rows 3, 6 and 10. Rows 4 (`{3,3,2}`), 6 (`{1,1,3}`) and 8 (`{0,0,2}`) put
 * the SAME matrix in two terms with DIFFERENT weights, which is what separates "the term is missing"
 * from "the weight is zero" - the discriminator AP-FT added after its own commutativity hole.
 *
 * THE THREE WEIGHTS ARE SEPARATE LCG STREAMS (`index * 11 + 4 + slot`, AP-FR's, extended to slot 2),
 * so every eighth case hands all three `fmuls` a NaN, an infinity, a denormal or a +-0 out of the
 * shared specials table, and the two implementations have to agree bit for bit.
 *
 * COUNT 0 IS DRIVEN AND IS THE RICHEST CASE IN THE SET: nothing is written, all thirty-six
 * destination words keep their poison, and the caller's pointer word keeps the value the case put
 * there. A body that ran one iteration too many differs in all thirty-seven compared words.
 * ============================================================================================= */
static unsigned int tls_case_ac_count(unsigned int index) {
    return (index / (unsigned int)TLS_CASE_KINDS) % 4u;             /* 0..3, and 0 is IMPORTANT */
}
static unsigned int tls_case_ac_index(unsigned int index, unsigned int which) {
    static const unsigned char tup[11][3] = {
        { 0u, 1u, 2u }, { 3u, 2u, 1u }, { 1u, 3u, 0u }, { 2u, 0u, 3u },
        { 3u, 3u, 2u }, { 0u, 2u, 1u }, { 1u, 1u, 3u }, { 2u, 3u, 0u },
        { 0u, 0u, 2u }, { 3u, 1u, 1u }, { 2u, 2u, 3u }
    };
    unsigned int m = (index / (unsigned int)TLS_CASE_KINDS) / 4u;
    return (unsigned int)tup[m % 11u][which % 3u];
}

/* =============================================================================================
 * 5c.46 AP-FV (BATCH 20): the two DMA programmers' case set. The body takes `(dest, src, blocks)`
 * and writes two words, so the two axes that matter are BLOCKS - which lands in BOTH fields, so a
 * table is needed rather than "0..N" - and the ADDRESS of the two pointers, because the body clears
 * the top three bits of one of them and the value that comes out is the observable.
 *
 * THE BLOCK TABLE IS SPARSE ON PURPOSE: `rotl32(blocks,30) & 0x1F` keeps blocks' bits 2..6 and
 * `rotl32(blocks,2) & 0x0C` keeps bits 0..1, so 0,1,2,3 only ever exercise the LOW field and
 * 0,4,8,... only the HIGH one. The eight values below put something in both, include the two ends
 * of the table (0 and 0xFFFFFFFF, where every field is saturated) and include 127/128 - the
 * boundary `fn_805ED460` itself branches on (`blocks < 128`).
 *
 * **AP-GC CHANGED THE SECOND AXIS FROM A BYTE ALIGNMENT TO A 32-BYTE BLOCK INDEX, AND THE REASON IS
 * THE TRANSFER.** With a copy to perform, an unaligned pointer is not a case the hardware can
 * express: `DMA_L`'s bits 2..4 are the count's low two bits, the enable and the direction, so a
 * pointer whose low five bits are not zero would have its address OR-ed together with the control
 * bits - the old axis drove exactly that corruption and `blocks * 32` bytes from it. The axis is now
 * WHICH 32-byte block of the two 0x1200-byte case blocks the run starts at (0..3), which exercises
 * the same address bits the old axis did (5..28) while keeping every pointer legal, and it makes the
 * transfer's destination observable: a model that ignored the low address bits transfers into block
 * 0 and reads a different pattern.
 *
 * THE RADIX IS MIXED AND THE DIVISOR IS THE MODULUS ABOVE IT (trap (AAA)): `blocks = m % 8`,
 * `blk = (m / 8) % 4`. 2 048 / 51 gives 40 ordinals per kind, so the predicted census is
 * **5 / 5 / 5 / 5 / 5 / 5 / 5 / 5** over the eight block values and **10 / 10 / 10 / 10** over the
 * four block indices.
 *
 * THE TWO CASE BLOCKS ARE SEEDED WITH DIFFERENT PATTERNS, WHOLE, EVERY CASE. The transfer moves
 * `blocks * 32` bytes - up to 4 096 - from one to the other, so the untouched tail is what proves
 * the LENGTH and the two patterns are what prove the DIRECTION: a run that went the wrong way, or
 * wrote one block too many, differs in the digest, and a case that seeded only the copied bytes
 * could not tell a correct transfer from no transfer at all.
 * ============================================================================================= */
static const unsigned int tls_case_lcdma_blocks[8] = {
    0u, 1u, 2u, 3u, 4u, 127u, 128u, 0xFFFFFFFFu
};
static unsigned int tls_case_lcdma_block(unsigned int index) {
    return tls_case_lcdma_blocks[(index / (unsigned int)TLS_CASE_KINDS) % 8u];
}
static unsigned int tls_case_lcdma_blk(unsigned int index) {
    return ((index / (unsigned int)TLS_CASE_KINDS) / 8u) % 4u;
}
/* the two 32-byte-aligned pointers. `fn_805ED400` masks the MAIN-MEMORY one into U and puts the
 * locked-cache one in L; `fn_805ED430` swaps which argument each is, and the drivers pass them in
 * the roles the retail callers do. */
static unsigned int tls_case_lcdma_ram(unsigned int index) {
    return TLS_CASE_LCDMA_RAM + 32u * tls_case_lcdma_blk(index);
}
static unsigned int tls_case_lcdma_lc(unsigned int index) {
    return TLS_CASE_LCDMA_LC + 32u * tls_case_lcdma_blk(index);
}
/* the seeded patterns: two INDEPENDENT LCG streams, so no byte of one side can match the other */
static unsigned int tls_case_lcdma_word(unsigned int side, unsigned int i) {
    unsigned int s = 0x5EED0000u ^ ((side + 1u) * 2654435761u) ^ (i * 2246822519u);
    return tls_case_lcg(&s);
}


/* =============================================================================================
 * 5c.46 AP-FW (BATCH 21): the FOCUS PIPELINE's case set - `fn_8009A0F8` and `fn_8009A2C0`.
 *
 * TWO AXES, mixed radix with the divisor equal to the modulus above it (trap (AAA)):
 *   - the COUNT, from a table that straddles the 32-record SLICE boundary in both directions:
 *     {0, 1, 2, 3, 31, 32, 33, 40}. 0 returns before touching anything; 1..31 is a single slice
 *     read from buffer 0; 32 is exactly one slice; 33 and 40 NEED A SECOND ITERATION and therefore
 *     the SECOND buffer and the `(i+1) & 1` fold. Without those two the double-buffering - the whole
 *     reason the body exists - would never run.
 *   - the CURSOR's low five bits, {aligned, +4}, because `table[i] = cursor & 31` multiplies into
 *     the RECORD BASE (`rec = base[i] + table[i] * stride`) - the brief's "not a byte offset".
 *     2 048 / 49 gives 41 ordinals, so the predicted census is 6 / 5 / 5 / 5 / 5 / 5 / 5 / 5 over the
 *     eight counts and 24 / 17 over the two alignments.
 *
 * THE RECORDS ARRIVE BY DMA, AND THE CASE SEEDS THE RUNS' **SOURCE** - AP-GC PAID TRAP (PP) FOR
 * THESE TWO KINDS. AP-FW planted the record arrays directly into the locked cache at 0xE0001800 /
 * 0xE0001AA0 / 0xE0001BA0, because the engine moved no bytes and the RAM the bodies hand
 * `fn_805ED460` was never read. Now it is: the case seeds `TLS_CASE_FP_REC` in MAIN MEMORY with the
 * pattern written TWICE (at offsets 0 and `32 * stride` words, because the second run's source is the
 * cursor advanced by exactly 32 records) and POISONS the two locked-cache buffers, so a transfer
 * that does not happen is a differing line instead of a stale match. The pattern's period is the
 * stride in words, which makes it INVARIANT under the record-base shift: record r's word k is a
 * function of (r, k) only, so `table = 0` and `table = 1` read DIFFERENT records with the same
 * layout, and a transcription that treated `cursor & 31` as a byte offset would read a different
 * pattern entirely. **Every compared value is what AP-FW measured**, because a correct transfer puts
 * exactly the bytes the case used to plant into exactly the addresses it used to plant them at.
 *
 * THE FIELD POSITIONS ARE THE TWO KINDS' OWN: stride 5 words puts the indices at k = 1, 3 and the
 * weights at k = 2, 4 (`+4/+8`, `+0xc/+0x10`); stride 7 puts them at k = 1, 3, 5 and k = 2, 4, 6.
 * Both are "odd k = index, even k (>= 2) = weight, k = 0 unused", which is why one generator serves
 * both and only the PERIOD differs.
 *
 * THE COUNT WITH THE TOP BIT SET IS DERIVED AND NOT DRIVEN: the body's comparisons are SIGNED
 * (`cmpwi`), so a negative count does not take the `>= 32` path, never stops the loop, and turns
 * `mulli n, 20` into a huge byte count - a wild DMA. Same rule as AP-FM's unclamped count and
 * AP-FK's signed modulus.
 * ============================================================================================= */
static const unsigned int tls_case_fp_counts[8] = { 0u, 1u, 2u, 3u, 31u, 32u, 33u, 40u };
static unsigned int tls_case_fp_count(unsigned int index) {
    return tls_case_fp_counts[(index / (unsigned int)TLS_CASE_KINDS) % 8u];
}
static unsigned int tls_case_fp_align(unsigned int index) {
    return ((index / (unsigned int)TLS_CASE_KINDS) / 8u) % 2u;      /* the cursor's low 5 bits */
}
/* the stride in WORDS: 5 for stride 0x14, 7 for 0x1c */
static unsigned int tls_case_fp_stride(unsigned int fn) {
    return (fn == TLS_CASE_FPA) ? 5u : 7u;
}
/* one record word: odd k is an INDEX (0..3), even k >= 2 a WEIGHT, k = 0 unused */
static unsigned int tls_case_fp_word(unsigned int index, unsigned int fn, unsigned int r, unsigned int k) {
    unsigned int w[TLS_CASE_WORDS];
    if (k == 0u) return 0xA5A5A5A5u;
    if ((k & 1u) != 0u) {
        /* the index stream: a four-tuple per RECORD, so `table = 0` and `table = 1` differ */
        tls_case_words(index * 9u + fn * 3u + (k / 2u) * 5u + r, w);
        return w[0] & 3u;
    }
    tls_case_words(index * 13u + fn * 5u + (k / 2u) * 7u + r * 2u, w);
    return w[0];                                                    /* a raw f32 word */
}

/* =============================================================================================
 * 5c.46 AP-FX (BATCH 22): `fn_800910D4`'s case set - the FOUR-TERM accumulation.
 *
 * The same two axes as its siblings (`count = m % 4`, and 0 IS SAFE because this loop is GUARDED)
 * with the index axis widened from a PAIR (AP-FT) and a TRIPLE (AP-FU) to a QUADRUPLE, because the
 * body has four terms. 2 048 / 50 gives **40 ordinals** (index = 49 + 50m <= 2047 -> m <= 39), so
 * `m / 4` runs 0..9 and the predicted census is **10 / 10 / 10 / 10** over the four counts, with
 * every one of the ten tuples occurring exactly four times (once per count).
 *
 * THE RADIX IS MIXED AND THE DIVISOR IS THE MODULUS ABOVE IT (AP-FN trap (AAA)): `count = m % 4`,
 * `tuple = (m / 4) % 10`.
 *
 * THE RECORD'S ROW DEPENDS ON THE RECORD (`(m + 3r) % 10`), and that is the one thing this
 * generator has to get right that its siblings did not: **THE RECORD STRIDE IS 0x24 AND THE
 * SIBLING'S IS 0x1c**. If every record carried the SAME indices and weights, then a body with the
 * wrong stride would read a neighbouring record's words - which, under an identical repeat, hold
 * the same values again - and agree. Three DIFFERENT rows make a wrong stride read a different
 * index/weight and produce a different number, so the stride is observable at count >= 2 (trap
 * (WWW)'s family: a case that does not make the axis bite cannot see the term).
 *
 * THE TEN TUPLES ARE BUILT SO THAT EVERY POSITION CARRIES A `3` (position A in rows 1/4/9, B in
 * 2/4/7, C in 3/6, D in 0/5), and four rows repeat an index across two terms with DIFFERENT weights
 * (rows 4, 6, 8 and 9) - AP-FT's discriminator, which separates "the term is missing" from "its
 * weight is zero". The FOURTH position differs from the THIRD in every row, so a transcription that
 * read the third pair twice differs on every single case.
 *
 * THE WEIGHTS ARE SEPARATE LCG STREAMS PER RECORD (`index * 17 + 4 + 4r + term` - a base no other
 * generator in this file uses, since `*3`..`*13` are taken), so every eighth case hands one of the
 * sixteen `fmuls` a NaN, an infinity, a denormal or a +-0 from the shared specials table.
 *
 * COUNT 0 IS DRIVEN AND IS THE RICHEST CELL: nothing is written, all thirty-six destination words
 * keep their poison, and the caller's pointer word keeps the value the case put there. A body that
 * ran one iteration too many differs in all thirty-seven compared words.
 * ============================================================================================= */
static unsigned int tls_case_a4_count(unsigned int index) {
    return (index / (unsigned int)TLS_CASE_KINDS) % 4u;             /* 0..3, and 0 is IMPORTANT */
}
static unsigned int tls_case_a4_index(unsigned int index, unsigned int rec, unsigned int term) {
    static const unsigned char tup[10][4] = {
        { 0u, 1u, 2u, 3u }, { 3u, 2u, 1u, 0u }, { 1u, 3u, 0u, 2u }, { 2u, 0u, 3u, 1u },
        { 3u, 3u, 2u, 0u }, { 0u, 2u, 1u, 3u }, { 1u, 1u, 3u, 2u }, { 2u, 3u, 0u, 0u },
        { 0u, 0u, 2u, 1u }, { 3u, 1u, 1u, 2u }
    };
    unsigned int m = (index / (unsigned int)TLS_CASE_KINDS) / 4u;
    return (unsigned int)tup[(m + 3u * (rec % TLS_CASE_A4_RECS)) % 10u][term % 4u];
}
static unsigned int tls_case_a4_weight(unsigned int index, unsigned int rec, unsigned int term) {
    unsigned int w[TLS_CASE_WORDS];
    tls_case_words(index * 17u + 4u + 4u * (rec % TLS_CASE_A4_RECS) + (term % 4u), w);
    return w[0];
}
/* One word of the record block, laid out as `word / 9` = the record and `word % 9` = the field:
 * 0 is the record's unused first word, then the four index/weight pairs. Used to seed the WHOLE
 * block (see `TLS_CASE_A4_REC`) so a body with the wrong STRIDE reads a valid index out of the
 * neighbouring pattern instead of walking off into poison. */
static unsigned int tls_case_a4_word(unsigned int index, unsigned int word) {
    unsigned int k = word % 9u;
    if (k == 0u)
        return 0xA5A5A5A5u;                                    /* the record's spare word */
    if ((k & 1u) != 0u)
        return tls_case_a4_index(index, word / 9u, (k - 1u) / 2u);
    return tls_case_a4_weight(index, word / 9u, (k / 2u) - 1u);
}

/* =============================================================================================
 * 5c.46 AP-FY (BATCH 23): THE ROOT's case set and the FIVE RECORDERS its borrowed callees need.
 *
 * THE RECORDERS FIRST, because they ARE the case for `fn_8008D784`/`fn_8008E2D4`/`fn_8008EECC`/
 * `area_getAreaId`/`sys_getMainManager`. All five are COMPILED bodies in the 990 tree, so the real
 * port links the tree's own copies and `port/code/compass.c` only DECLARES them (the AP-FQ rule);
 * the two code harnesses have no 990 objects, so these are what they link instead. Each returns a
 * CASE-PLANTED value and does nothing else - they must NOT call the code layer (trap (YYY)), and
 * they must not be clever: the root's branches read the values, so planting them is how the case
 * drives the branch.
 * ============================================================================================= */
static unsigned int s_md_ctx, s_md_area, s_md_mgr, s_md_em2, s_md_mats, s_md_nrec;

void* fn_8008D784(void* p) { (void)p; ++s_md_nrec; return (void*)(uintptr_t)s_md_ctx; }
void* fn_8008E2D4(void* p) { (void)p; ++s_md_nrec; return (void*)(uintptr_t)s_md_em2; }
void* fn_8008EECC(void* p) { (void)p; ++s_md_nrec; return (void*)(uintptr_t)s_md_mats; }
u32   area_getAreaId(const u32* p) { (void)p; ++s_md_nrec; return s_md_area; }
u32   sys_getMainManager(void) { ++s_md_nrec; return s_md_mgr; }

/* =============================================================================================
 * THE LATTICE. `count = m % 4` (the loop's and the pipeline's counts, 0..3) and
 * `row = (m / 4) % 10` - the divisor is the modulus of the axis above it (trap (AAA)) - so 2 048 /
 * 51 gives **40 ordinals** (index = 50 + 51m <= 2047 -> m <= 39) and the census is exactly
 * **10 / 10 / 10 / 10** over the four counts with every row occurring FOUR times, once per count.
 *
 * THE ROWS ARE THE FUNCTION'S OWN BRANCHES, one bit each:
 *   bit 0  the AREA CLASS. `area_getAreaId`'s answer goes through `subfic / orc / srwi / subf /
 *          srwi`, and the five instructions' `r25` picks the TWO HALVES of the whole function.
 *          MEASURED from that sequence: area 0 -> r25 = 1 (the A0F8/A2C0/910D4 half) and area
 *          0x08000000 -> r25 = 0 (the 909B0/90C58/910D4 half), because 0x08000000 * 48 ==
 *          0x80000000 (mod 2^32) is the smallest multiple of 48 that puts bit 31 into `r5`.
 *   bit 1  THE `idx == 0` CELL (argument 3): 1 means the argument is NULL, which takes the
 *          NON-indexed body and its `mulli` copy loop; 0 hands over the index array, which takes the
 *          INDEXED body (`lwzx r0, r27, r0`) and the `slwi` loop.
 *   bit 2  the PIPELINE GATE armed: `def->0x1c / 0x24 / 0x2c` all non-zero. Disarmed, all three are
 *          0 and the whole second half of the function is skipped at 0x8009188C / 0x80091A18.
 *   bit 3  the `-1` PATH: `self->0x20c` bits 4 AND 5 set AND `fn_8008E2D4(...) == 3`, which writes
 *          -1 into `self->0x5c` and switches the sub-context to `self+0x1c4`.
 * ============================================================================================= */
static unsigned int tls_case_md_ord(unsigned int index) {
    return index / (unsigned int)TLS_CASE_KINDS;
}
static unsigned int tls_case_md_count(unsigned int index) {
    return tls_case_md_ord(index) % 4u;                  /* 0..3, and 0 IS a driven cell */
}
static unsigned int tls_case_md_row(unsigned int index) {
    return (tls_case_md_ord(index) / 4u) % TLS_CASE_MD_ROWS;
}
/* the four bits above, one row each: {area-huge, idx-null, gate-armed, minus-one} */
static const unsigned char tls_case_md_rowbits[TLS_CASE_MD_ROWS][4] = {
    { 0u, 0u, 1u, 0u },   /* 0: half ONE, indexed, pipeline armed, ordinary sub-context          */
    { 1u, 0u, 1u, 0u },   /* 1: half TWO, indexed, pipeline armed, ordinary sub-context          */
    { 0u, 1u, 1u, 0u },   /* 2: half ONE, NOT indexed, pipeline armed                            */
    { 1u, 0u, 0u, 0u },   /* 3: half TWO, indexed, gate DISARMED                                 */
    { 0u, 0u, 0u, 0u },   /* 4: half ONE, indexed, gate DISARMED - the loops only                */
    { 0u, 1u, 0u, 0u },   /* 5: half ONE, NOT indexed, gate DISARMED                             */
    { 0u, 0u, 1u, 1u },   /* 6: the -1 PATH: half ONE, `self->0x5c = -1`, sub-context +0x1c4     */
    { 1u, 0u, 1u, 1u },   /* 7: the -1 PATH on half TWO, indexed                                 */
    { 0u, 1u, 0u, 1u },   /* 8: the -1 PATH, half ONE, NOT indexed, gate DISARMED                */
    { 1u, 0u, 0u, 1u },   /* 9: the -1 PATH on half TWO, gate DISARMED                           */
};
/* **THE `huge` AND `idx-null` BITS CANNOT BE SET TOGETHER, AND THAT IS A PROPERTY OF THE FUNCTION.**
 * In the `r25 == 0` half the two non-indexed bodies receive `area_getAreaId`'s answer as their
 * COUNT (`mr r6, r3` at 0x80091800 / 0x80091988), so the very value that produces `r25 == 0`
 * (`>= 0x08000000`) is also their iteration count: MEASURED, the oracle ran case 662 (row 3 of the
 * first table, which had both bits set) for twenty seconds without finishing. It is derived and NOT
 * driven - trap (MMM), the same rule AP-FS applied to `DMAQL > len` and AP-FW to a negative count.
 * The two cells are therefore confined to the `r25 == 1` half, where the area id is 0..3.
 *
 * AND THE SMALL-HALF AREA ID IS THE COUNT, which is why `tls_case_md_area` returns `count` rather
 * than 0 there: `fn_8009A490`/`fn_800908FC` take it as their count, so it drives those two bodies
 * for real instead of always handing them 0. */
static unsigned int tls_case_md_bit(unsigned int index, unsigned int k) {
    return (unsigned int)tls_case_md_rowbits[tls_case_md_row(index)][k % 4u];
}
static unsigned int tls_case_md_area(unsigned int index) {
    /* huge -> r25 = 0 (the 909B0/90C58/910D4 half); otherwise the COUNT, 0..3, which is also the
     * count `fn_8009A490`/`fn_800908FC` are handed (`mr r6, r3`) */
    return tls_case_md_bit(index, 0u) ? 0x08000000u : tls_case_md_count(index);
}
static unsigned int tls_case_md_em2(unsigned int index) {
    return tls_case_md_bit(index, 3u) ? 3u : 0u;            /* compared with 3 */
}
static unsigned int tls_case_md_flags(unsigned int index) {
    /* bits 4 and 5 of self+0x20c; both are required, and bit 3 is left CLEAR so a body that shifted
     * by one bit fails on every -1 row */
    return tls_case_md_bit(index, 3u) ? 0x30u : 0x00u;
}
/* one word of a record block, by stride in words: the four index/weight pairs of the three radar
 * bodies at k = 1,3,5,7 (stride 9) / k = 1,3,5 (stride 7) / k = 1,3,5 (stride 5)... and since
 * each body reads its OWN block, the layout is the body's own. */
static unsigned int tls_case_md_recword(unsigned int index, unsigned int stride, unsigned int r,
                                        unsigned int k) {
    unsigned int w[TLS_CASE_WORDS];
    if (k == 0u) return 0xA5A5A5A5u;                        /* the record's spare word */
    if ((k & 1u) != 0u) {
        tls_case_words(index * 19u + stride * 3u + (k / 2u) * 5u + r, w);
        return w[0] & 3u;                                   /* an INDEX, 0..3 */
    }
    tls_case_words(index * 19u + stride * 3u + (k / 2u) * 7u + r * 2u + 64u, w);
    return w[0];                                            /* a raw f32 WEIGHT */
}
/* the record block a stride needs: 3 records, `stride` words each */
static unsigned int tls_case_md_rec(unsigned int stride) {
    if (stride == 5u) return TLS_CASE_MD_REC14;
    if (stride == 7u) return TLS_CASE_MD_REC1C;
    return TLS_CASE_MD_REC24;
}

/* =============================================================================================
 * 5c.46 AP-GG (BATCH 31): THE ROOT'S SEEDING, EXTRACTED - ONE FUNCTION, TWO KINDS.
 *
 * `atn_Model_updateMatrices` used to be reached by exactly one kind (50). It is now reached by TWO:
 * kind 50 drives it as the SUBJECT, and kind 52 drives it as a CALLEE of
 * `atn_HUD_projectWorldPoints`, which hands its own object to it as the ROOT's `self`
 * (`mr r3, r31` at 0x8009F620). The `self` BLOCK IS THEREFORE A PARAMETER: kind 50 passes
 * `TLS_CASE_MD_SELF` and kind 52 passes `TLS_CASE_HP_OBJ`.
 *
 * This is not tidiness. Nine batches have now recorded that a second copy of an expression is a
 * THIRD copy of the semantics (traps (VVV)/(NNN)): two arms that plant the same eleven blocks would
 * disagree the first time either one was corrected, and this layer's whole verification story is
 * that the two MODELS are compared while the CASE is shared. Everything the ROOT reads that does
 * not depend on which kind is asking lives here; what stays in each arm is the poison of its own
 * `self` block, the four fields of `self` that are the ARM's (kind 50 plants none of the HUD's and
 * kind 52 plants no -1 path), and nothing else.
 *
 * The eleven blocks this plants, and which branch of the ROOT reads each:
 *
 *   `MD_CTX`   `fn_8008D784`'s answer: only `+0x48` is read (the sub-context index), and it is 0 so
 *              the default path lands on `self+0x164`.
 *   `MD_SUB`   `*(r30+8)`: `+0x38` -> MD_DEF and `+0x44` -> the focus call's count, and `+0x6c` ->
 *              MD_R5 for `fn_80476130`.
 *   `MD_DEF`   the two loops' and the pipeline's counts and pointers. **THE TWO HALVES GET
 *              DIFFERENT FIELDS**: in the `r25 == 1` half `+0x20`/`+0x28` are the focus pipeline's
 *              CURSORS and `+0x30` is the fourth body's RECORD pointer, while in the `r25 == 0` half
 *              all three are RECORD pointers - so `+0x1c` carries `fn_8009A0F8`'s count in one half
 *              and `fn_800909B0`'s in the other.
 *   `MD_SUB2`/`MD_DEF2`  the -1 path's OWN sub-context and definition block, with a DIFFERENT loop
 *              count: AP-FY's own measured hole was that both pointers aimed at one block, so a body
 *              that read the wrong one read an IDENTICAL one and agreed (trap (DDDD) - 0 mutations
 *              caught it before, 24 after).
 *   `MD_REC14/1C/24`  three record blocks, one per pipeline body's STRIDE (0x14 / 0x1c / 0x24 bytes),
 *              because one block cannot serve all three.
 *   `MD_IDX`   the caller's `u32*` index array (the ROOT's third argument), and also the copy loops'
 *              8-byte records' `+4` field.
 *   `MD_MATS`  the matrix array `fn_8008EECC` returns (four matrices, indexed 0..3).
 *   `MD_R5`    the ONE matrix `fn_80476130` returns (the focus calls' `a` argument).
 *   `MD_DST`   the destination `self+0x58` points at, POISONED whole: twenty matrices, because the
 *              worst case writes `4 * count` of them.
 *
 * AND THE LOCKED CACHE (AP-GC): the pipeline's records ARRIVE BY DMA, so the case points both focus
 * cursors at the record arrays above and seeds the cache with a VALID-BUT-DIFFERENT pattern - a
 * poison index word is a wild read (`0xE0000000 + idx * 0x30` with no bound check) and not a
 * differing line, which is trap (MMMM) measured three ways.
 *
 * The five RECORDERS' answers are set here too, because they are the same five for both kinds.
 * ============================================================================================= */
static void tls_case_md_seed(unsigned int index,
                             void (*store)(unsigned int addr, unsigned int bits),
                             unsigned int self) {
    unsigned int wf[TLS_CASE_WORDS];
    unsigned int cnt = tls_case_md_count(index);
    unsigned int armed = tls_case_md_bit(index, 2u);
    unsigned int huge = tls_case_md_bit(index, 0u);
    unsigned int i;
    int k2, r2;

    for (k2 = 0; k2 < 4; ++k2) {
        unsigned int off = 0x30u * (unsigned int)k2;
        tls_case_focusidx_words(index, 8u + (unsigned int)k2, wf);
        for (i = 0; i < 12u; ++i) store(TLS_CASE_MD_MATS + off + 4u * i, wf[i]);
    }
    tls_case_focusidx_words(index, 9u, wf);
    for (i = 0; i < 12u; ++i) store(TLS_CASE_MD_R5 + 4u * i, wf[i]);
    /* the index array: words 0..3 are the caller's indices (a rotation by the row, so 0,1,2,3 is
     * only one of the ten rows) and words 1/3/5 are the copy loops' 8-byte records' `+4` field */
    for (i = 0; i < 8u; ++i)
        store(TLS_CASE_MD_IDX + 4u * i, (i + tls_case_md_row(index)) & 3u);
    for (r2 = 0; r2 < 3; ++r2) {
        unsigned int r14 = TLS_CASE_MD_REC14 + 5u * 4u * (unsigned int)r2;
        unsigned int r1c = TLS_CASE_MD_REC1C + 7u * 4u * (unsigned int)r2;
        unsigned int r24 = TLS_CASE_MD_REC24 + 9u * 4u * (unsigned int)r2;
        for (k2 = 0; k2 < 5; ++k2)
            store(r14 + 4u * (unsigned int)k2, tls_case_md_recword(index, 5u, (unsigned int)r2, (unsigned int)k2));
        for (k2 = 0; k2 < 7; ++k2)
            store(r1c + 4u * (unsigned int)k2, tls_case_md_recword(index, 7u, (unsigned int)r2, (unsigned int)k2));
        for (k2 = 0; k2 < 9; ++k2)
            store(r24 + 4u * (unsigned int)k2, tls_case_md_recword(index, 9u, (unsigned int)r2, (unsigned int)k2));
    }
    /* AP-GC: THE PIPELINE'S RECORDS ARRIVE BY DMA NOW. AP-FY seeded AP-FW's stride-7 pattern into
     * the LOCKED CACHE, because the engine moved no bytes and `fn_8009A2C0` read its records from
     * `0xE0001800` directly. The DMA's SOURCE is the record pointer the definition block carries, so
     * the case now POISONS the locked cache - a transfer that does not happen is a differing line
     * instead of a stale match - and points BOTH focus cursors at the two record arrays it already
     * seeds for the radar leaves: `fn_8009A0F8` takes the 0x14 array and `fn_8009A2C0` the 0x1c one,
     * the same strides. Both carry 0..3 INDEX words at the same field positions.
     *
     * MEASURED: this is what a cursor of 0 costs now. With the A2C0 cursor left at 0 the transfer is
     * a DMA of the IMAGE's first bytes into the locked cache, the record's index word becomes
     * arbitrary, and `0xE0000000 + idx * 0x30` is a wild read - the harness died with an access
     * violation, not a differing line (trap (RR) in the engine's own case).
     *
     * AND THE CACHE IS SEEDED WITH A VALID-BUT-DIFFERENT PATTERN for the same reason: the blend
     * indexes a matrix array at 0xE0000000 with the record's index word UNMASKED, so a poison word
     * is a wild read and not a differing word. The alternative is AP-FW's stride-7 generator on the
     * NEXT case's stream - odd words are indices 0..3, even words are f32 weights - so even a
     * mis-strided read lands on an index at an odd word. */
    for (i = 0; i < TLS_CASE_LCREC_WORDS; ++i)
        store(TLS_CASE_LCREC + 4u * i,
              tls_case_fp_word(index + 1u, TLS_CASE_FPB, i / 7u, i % 7u));
    /* THE FOUR `self` FIELDS THE ROOT READS, and they are the only ones this function writes into
     * the caller's block: `+0x58` the destination POINTER WORD (trap (QQQ): it is part of the
     * output), `+0x5c` poisoned because the body writes it (the report prints it), `+0x20c` the flag
     * word, and the TWO sub-contexts at `+0x164` and `+0x1c4`, each with its `+4` (fn_80476130's
     * input) and `+8` (the sub-block pointer) planted. */
    store(self + 0x58u, TLS_CASE_MD_DST);
    store(self + 0x5cu, 0xA5A5A5A5u);
    store(self + 0x20cu, tls_case_md_flags(index));
    store(self + 0x164u + 0x4u, TLS_CASE_MD_SUB);
    store(self + 0x164u + 0x8u, TLS_CASE_MD_SUB);
    store(self + 0x1c4u + 0x4u, TLS_CASE_MD_SUB2);
    store(self + 0x1c4u + 0x8u, TLS_CASE_MD_SUB2);
    /* the model context and the two sub-blocks */
    for (i = 0; i < 0x50u / 4u; ++i) store(TLS_CASE_MD_CTX + 4u * i, 0u);
    for (i = 0; i < 0x80u / 4u; ++i) store(TLS_CASE_MD_SUB + 4u * i, 0u);
    store(TLS_CASE_MD_SUB + 0x38u, TLS_CASE_MD_DEF);
    store(TLS_CASE_MD_SUB + 0x44u, cnt);
    store(TLS_CASE_MD_SUB + 0x6cu, TLS_CASE_MD_R5);
    for (i = 0; i < 0x80u / 4u; ++i) store(TLS_CASE_MD_SUB2 + 4u * i, 0u);
    store(TLS_CASE_MD_SUB2 + 0x38u, TLS_CASE_MD_DEF2);
    store(TLS_CASE_MD_SUB2 + 0x44u, cnt);
    store(TLS_CASE_MD_SUB2 + 0x6cu, TLS_CASE_MD_R5);
    /* the two definition blocks */
    for (i = 0; i < 0x40u / 4u; ++i) store(TLS_CASE_MD_DEF + 4u * i, 0u);
    store(TLS_CASE_MD_DEF + 0x10u, 4u);                        /* DCZeroRange, in matrices     */
    store(TLS_CASE_MD_DEF + 0x14u, cnt);                       /* the copy loops' count        */
    store(TLS_CASE_MD_DEF + 0x18u, TLS_CASE_MD_IDX);           /* the loops' 8-byte records    */
    if (huge) {
        store(TLS_CASE_MD_DEF + 0x1cu, armed ? cnt : 0u);      /* fn_8009A0F8's count          */
        store(TLS_CASE_MD_DEF + 0x20u, TLS_CASE_MD_REC14);     /* ... its CURSOR (AP-GC: the   */
        store(TLS_CASE_MD_DEF + 0x24u, armed ? cnt : 0u);      /* DMA SOURCE, always seeded)   */
        store(TLS_CASE_MD_DEF + 0x28u, TLS_CASE_MD_REC1C);     /* ... its RECORD pointer       */
    } else {
        store(TLS_CASE_MD_DEF + 0x1cu, 0u);                    /* fn_8009A0F8 count 0          */
        store(TLS_CASE_MD_DEF + 0x20u, TLS_CASE_MD_REC14);     /* ... its cursor (unused here) */
        store(TLS_CASE_MD_DEF + 0x24u, armed ? cnt : 0u);      /* fn_8009A2C0's count          */
        store(TLS_CASE_MD_DEF + 0x28u, TLS_CASE_MD_REC1C);     /* ... its CURSOR: 0 would DMA  */
    }                                                          /* the IMAGE into the LC        */
    store(TLS_CASE_MD_DEF + 0x2cu, armed ? cnt : 0u);          /* fn_800910D4's count          */
    store(TLS_CASE_MD_DEF + 0x30u, TLS_CASE_MD_REC24);         /* ... its RECORD pointer       */
    /* THE SECOND SUB-CONTEXT IS THE SAME LAYOUT WITH A DIFFERENT LOOP COUNT, so a body that took
     * `self+0x1c4` when it should have taken `self+0x164` (or the other way round) writes a
     * DIFFERENT NUMBER of matrices. `(cnt + 1) & 3` keeps it in 0..3, so the destination bound
     * (4 writes of at most 3 matrices) still holds. */
    for (i = 0; i < 0x40u / 4u; ++i) store(TLS_CASE_MD_DEF2 + 4u * i, 0u);
    store(TLS_CASE_MD_DEF2 + 0x10u, 4u);
    store(TLS_CASE_MD_DEF2 + 0x14u, (cnt + 1u) & 3u);
    store(TLS_CASE_MD_DEF2 + 0x18u, TLS_CASE_MD_IDX);
    if (huge) {
        store(TLS_CASE_MD_DEF2 + 0x1cu, armed ? cnt : 0u);
        store(TLS_CASE_MD_DEF2 + 0x20u, TLS_CASE_MD_REC14);
        store(TLS_CASE_MD_DEF2 + 0x24u, armed ? cnt : 0u);
        store(TLS_CASE_MD_DEF2 + 0x28u, TLS_CASE_MD_REC1C);
    } else {
        store(TLS_CASE_MD_DEF2 + 0x1cu, 0u);
        store(TLS_CASE_MD_DEF2 + 0x20u, TLS_CASE_MD_REC14);
        store(TLS_CASE_MD_DEF2 + 0x24u, armed ? cnt : 0u);
        store(TLS_CASE_MD_DEF2 + 0x28u, TLS_CASE_MD_REC1C);
    }
    store(TLS_CASE_MD_DEF2 + 0x2cu, armed ? cnt : 0u);
    store(TLS_CASE_MD_DEF2 + 0x30u, TLS_CASE_MD_REC24);
    /* the destination, poisoned whole, and the five recorders' answers */
    for (i = 0; i < TLS_CASE_MD_DSTW; ++i) store(TLS_CASE_MD_DST + 4u * i, 0xA5A5A5A5u);
    s_md_ctx = TLS_CASE_MD_CTX;
    s_md_mgr = TLS_CASE_MD_SUB;
    s_md_em2 = tls_case_md_em2(index);
    s_md_mats = TLS_CASE_MD_MATS;
    s_md_area = tls_case_md_area(index);
    s_md_nrec = 0u;
}

/* =============================================================================================
 * 5c.46 AP-GG (BATCH 31): kind 52's lattice - `atn_HUD_projectWorldPoints`.
 *
 * TWO AXES, and the divisor is the modulus of the axis above it (trap (AAA)):
 *   row   = `m % 8`            which of EIGHT branch combinations
 *   count = `(m / 8) % 4`      the loop's count, 0..3, and 0 is a driven cell (the loop is TEST-FIRST
 *                              at 0x8009F610, so 0 writes nothing and must leave all three matrices
 *                              poisoned)
 *
 * 2 048 / 53 gives **38 ordinals** for this kind (index = 52 + 53m <= 2047 -> m <= 37), so the census
 * is 8 rows x (4..5) and counts `14 / 8 / 8 / 8` - printed by `build/a6_shape.py` and matched, not
 * assumed. The asymmetry is the radix (38 is not 32), not a hole: ALL EIGHT rows occur and all four
 * counts occur.
 *
 * THE ROWS ARE THE BODY'S OWN BRANCH CONDITION, one bit each:
 *   bit 0  `self->0x6c & 0x400` ARMED               (`rlwinm r0,r0,0,21,21 ; cmpwi r0,0x400`)
 *   bit 1  `*(lbl_8087EFB4 + 0x2f8) == 4`           (the SECOND conjunct of the same `if`)
 *   bit 2  `self->0x80 != 0` - the ALTERNATE matrix source instead of the concatenation
 *   bit 3  the LOCKON TAIL: `obj == self->0x4 + 0x10` AND `self->0x7c != 0`
 *
 * BITS 0 AND 1 ARE THE TWO HALVES OF ONE `&&`, AND THEY ARE DRIVEN APART ON PURPOSE: row 2 arms the
 * flag with the compare FALSE and row 3 does the opposite, so a body that dropped EITHER conjunct
 * takes the arm on a row where the retail does not - and the destination digest differs. A lattice
 * that only ever set them together could not see it.
 *
 * THE EIGHT ROWS COVER EVERY BIT BOTH WAYS AND EVERY CONJUNCTION THAT MATTERS:
 *   0  0,0,0,0   nothing                                 5  1,1,1,0  concat + alternate source
 *   1  1,1,1,1   all four                                6  0,0,1,0  alternate source only
 *   2  1,0,0,0   armed but the compare is false           7  0,0,0,1  the tail only
 *   3  0,1,0,0   the compare true but not armed
 *   4  1,1,0,1   concat + the tail
 * ============================================================================================= */
static unsigned int tls_case_hp_ord(unsigned int index) {
    return index / (unsigned int)TLS_CASE_KINDS;
}
static unsigned int tls_case_hp_row(unsigned int index) {
    return tls_case_hp_ord(index) % TLS_CASE_HP_ROWS;
}
static unsigned int tls_case_hp_count(unsigned int index) {
    return (tls_case_hp_ord(index) / TLS_CASE_HP_ROWS) % 4u;
}
static const unsigned char tls_case_hp_rowbits[TLS_CASE_HP_ROWS][4] = {
    { 0u, 0u, 0u, 0u },   /* 0: nothing                                             */
    { 1u, 1u, 1u, 1u },   /* 1: everything                                          */
    { 1u, 0u, 0u, 0u },   /* 2: the flag is set but `+0x2f8` is not 4               */
    { 0u, 1u, 0u, 0u },   /* 3: `+0x2f8` is 4 but the flag is NOT set               */
    { 1u, 1u, 0u, 1u },   /* 4: concat + the tail                                   */
    { 1u, 1u, 1u, 0u },   /* 5: concat + the alternate source                       */
    { 0u, 0u, 1u, 0u },   /* 6: the alternate source alone                          */
    { 0u, 0u, 0u, 1u },   /* 7: the tail alone                                      */
};
static unsigned int tls_case_hp_bit(unsigned int index, unsigned int k) {
    return (unsigned int)tls_case_hp_rowbits[tls_case_hp_row(index)][k % 4u];
}

/* A 12-word `Mtx` of SMALL INTEGERS (-16..15), and the reason is the THIRD READING.
 *
 * `PSMTXConcat` is 24 paired-single `ps_muls0`/`ps_madds0`/`ps_madds1`/`ps_madd` instructions, i.e. a
 * chain of SINGLE-ROUNDING fused multiply-adds whose last bits depend on cpu.c's `force_25_bit` and
 * its `correct_single_fma_tie` correction. A Python re-derivation of kind 52's line could not agree
 * with that chain bit-for-bit unless it reproduced both, so it would fail for the INSTRUMENT's reason
 * (traps (XX)/(AAAA)) rather than the body's. With every operand an integer small enough, every
 * product and every partial sum is EXACT in f32, and the affine product is the same bits under ANY
 * association or fma policy.
 *
 * **THE BOUND IS THE COMPOSED CHAIN, AND THAT IS THE MEASURED PART.** The first version used
 * -256..255, which is exact for ONE product; but this body CONCATENATES TWICE when its arm is armed
 * (`frame = dir * frame`, then `dst[i] = frame * dst[i]`), so the second pass multiplies a product of
 * two integers by a third: up to `3 * (3*256*256) * 256`, i.e. 1.5e8, which is past f32's 2^24. The
 * third reading read 37 of 38 lines and differed on ONE `dd=`, and that one case (index 688) is the
 * only one of the thirty-eight where the rounding shows (trap (XX): the first failure was the
 * INSTRUMENT's input range, and the shape - 37 of 38, one digest field - is what named it).
 * With -16..15 the whole chain is bounded by `3 * (3*16*16 + 16) * 16 + 784 = 38 416 < 2^24`.
 *
 * SO THE CELLS THIS BUYS ARE ABOUT THE BODY AND NOT ABOUT THE FPU: which matrices the two
 * concatenations read, which arm wrote each destination, and the order of the copy-out. The
 * arithmetic of `PSMTXConcat` ITSELF stays covered bit-exactly by kinds 28/30 with random data, and
 * the frame matrix's exactness is what makes `build/a7_third.py` an independent reading rather than a
 * second copy of the same fma chain. */
static void tls_case_hp_mtx(unsigned int index, unsigned int stream, unsigned int w[12]) {
    unsigned int raw[TLS_CASE_WORDS];
    int k;
    tls_case_words(index * 61u + stream * 7u, raw);
    for (k = 0; k < 12; ++k) {
        float v = (float)((int)(raw[k] & 0x1Fu) - 16);
        __builtin_memcpy(&w[k], &v, 4);
    }
}

/* =============================================================================================
 * 5c.46 AP-GE (BATCH 29) / AP-GG: `__init_user`'s two axes.
 * ============================================================================================= */

/* =============================================================================================
 * 5c.46 AP-GE (BATCH 29): THE `.ctors` WALK's two axes and the table itself.
 *
 * The table is a MIXED-RADIX lattice over the case's ordinal `m = index / KINDS`: `n = m % 5` and
 * `mid = (m / 5) % 2` - the divisor is the modulus above it (trap (AAA)), so all ten cells are
 * reached and 2 048 / 52 gives **39 ordinals** for the kind (index = 51 + 52m <= 2047 -> m <= 38).
 *
 * ONE FUNCTION BUILDS THE TABLE so the seeding arm, the oracle, the probe and the tracked test all
 * describe the same array - but the two MODELS never read it: they read it out of GUEST MEMORY,
 * which is the whole point. `tls_case_init_slot(index, k)` is what the seeding arm stores at
 * `_ctors + 4k`; a model that hard-coded it would be comparing the case with itself. */
static unsigned int tls_case_init_ord(unsigned int index) {
    return index / (unsigned int)TLS_CASE_KINDS;
}
/* how many non-zero entries the walk must CALL (0..4) */
static unsigned int tls_case_init_n(unsigned int index) {
    return tls_case_init_ord(index) % TLS_CASE_INIT_NSLOTS;
}
/* a zero planted at slot 1 with more entries AFTER it: the walk must stop there */
static unsigned int tls_case_init_mid(unsigned int index) {
    return (tls_case_init_ord(index) / TLS_CASE_INIT_NSLOTS) % TLS_CASE_INIT_MIDS;
}
/* how many of the n entries the walk is allowed to reach before the planted zero stops it */
static unsigned int tls_case_init_called(unsigned int index) {
    unsigned int n = tls_case_init_n(index);
    if (tls_case_init_mid(index) != 0u && n > 1u)
        return 1u;
    return n;
}
/* Word `k` of the table. Slots 0..n-1 are the entries (except the planted zero at slot 1 when the
 * `mid` bit is set), slot n is the TERMINATOR, slot n+1 is the POISON, and everything after that is
 * zero - so a walk that runs one entry too far calls the poison (the log names it) and a walk that
 * runs two too far calls 0 and keeps going into zeros (the log stays short and the count differs). */
static unsigned int tls_case_init_slot(unsigned int index, unsigned int k) {
    unsigned int n = tls_case_init_n(index);
    unsigned int mid = tls_case_init_mid(index);
    if (k >= n + 2u)
        return 0u;                                          /* past the poison: untouched zeros */
    if (k == n + 1u)
        return TLS_CASE_INIT_POISON;                        /* the word the walk must NOT call */
    if (k >= n)
        return 0u;                                          /* THE TERMINATOR                  */
    if (mid != 0u && k == 1u)
        return 0u;                                          /* the zero planted mid-table      */
    return TLS_CASE_INIT_FN(k);
}

/* =============================================================================================
 * 5c.46 AP-GI (BATCH 33): THE GAME'S `main` - THE BLOCKS, THE ROW LATTICE AND THE 25 RECORDERS.
 *
 * `guest_main` (retail 0x80479A18, 290 instructions) is the frame loop, and **its observable is a
 * CALL SEQUENCE**: 29 distinct callees, 34 `bl` sites and 5 `bctrl` sites, and the only memory it
 * writes is one 0x60-byte clock struct, its own 0xa8-byte frame and the two-word vtable the
 * lazy-init arm builds. Not one of its callees is landed (AP-GH measured 21 of the 29 as
 * "NEITHER"), and three of the twenty-one are bodies in their own right - so the case cannot be a
 * memory diff of the callees' work. It is a LOG of (function, r3..r7) per call, exactly the AP-FD
 * shape, at 96 slots because a case makes up to 91 calls (2 iterations x 30 + 2 tasks + the
 * prologue's own call).
 *
 * THE 19 POINTER/BYTE WORDS AT THEIR OWN IMAGE ADDRESSES ARE THE CASE'S INPUT, and planting them is
 * the point: the body loads each one with `lwz rX, -disp(r13)` and the two models read the SAME
 * word, so a wrong DEFSYM PLACEMENT in either link is a differing line rather than a silent split
 * (AP-GG's `lbl_8087EFB4`/`lbl_8087EF40` argument, at fifteen times the width). **Trap (RRRR)
 * applies to the whole arm**: these are FIXED IMAGE ADDRESSES, so the 2 048-case run writes over
 * the loaded image - `code_test.c`'s `test_guest_main()` therefore runs FIRST, restores what it
 * plants, and nothing else in this layer reads any of the nineteen.
 *
 * THE FRAME IS POISONED THROUGH `TLS_CASE_MAIN_FRAME`, NOT THROUGH A SCRATCH BLOCK, because the
 * modelled `r1` is a guest address the body hands to two callees (AP-FY part 7). It is 0xa8 bytes:
 * [0x81802F60, 0x81803008) - the `stwu`'s saved SP at -0xa0, the 18 `stmw` words at -0x48..-0x0c,
 * the LR slot at +4 and five temps.
 * ============================================================================================= */
#define TLS_CASE_MAIN_TR      (TLS_CASE_SCRATCH + 0x40000u)  /* 0x100: lbl_8087F534's struct    */
#define TLS_CASE_MAIN_MGR     (TLS_CASE_SCRATCH + 0x40200u)  /* 0x40: g_TaskManager            */
#define TLS_CASE_MAIN_TASKS   (TLS_CASE_SCRATCH + 0x40300u)  /* 0x60: 4 entries x 0x14         */
#define TLS_CASE_MAIN_OBJ     (TLS_CASE_SCRATCH + 0x40400u)  /* 0x40: two task objects         */
#define TLS_CASE_MAIN_VT0     (TLS_CASE_SCRATCH + 0x40500u)  /* 0x10: fn_80479EA0's answer      */
#define TLS_CASE_MAIN_VT1     (TLS_CASE_SCRATCH + 0x40600u)  /* 0x10: fn_8047A158's answer      */
#define TLS_CASE_MAIN_F0A8    (TLS_CASE_SCRATCH + 0x40700u)  /* 0x60: lbl_8087F0A8's struct     */
#define TLS_CASE_MAIN_F4E8    (TLS_CASE_SCRATCH + 0x40800u)  /* 0x90: lbl_8087F4E8's struct     */
#define TLS_CASE_MAIN_F540    (TLS_CASE_SCRATCH + 0x41000u)  /* 0x1ec0: lbl_8087F540's struct   */
#define TLS_CASE_MAIN_BUF     (TLS_CASE_SCRATCH + 0x43000u)  /* 0x100: field_initGridPoints'    */
#define TLS_CASE_MAIN_ALLOC   (TLS_CASE_SCRATCH + 0x43200u)  /* 0x40: mem_free's                */
#define TLS_CASE_MAIN_VTAB    (TLS_CASE_SCRATCH + 0x43300u)  /* 0x10: lbl_807C8A98, planted     */
#define TLS_CASE_MAIN_PT      (TLS_CASE_SCRATCH + 0x43400u)  /* 0x10: what lbl_8087EFB4 points at */
#define TLS_CASE_MAIN_MISC    (TLS_CASE_SCRATCH + 0x43500u)  /* 0x200: eight argument blocks    */
#define TLS_CASE_MAIN_FRAME   0x81802F60u                    /* THE MODELLED r1 - not scratch   */
#define TLS_CASE_MAIN_FRAME_W 42u                            /* 0xa8 bytes = 42 words           */
#define TLS_CASE_MAIN_VT0FN   0x80500100u                    /* the fn the case's vtables hold  */
#define TLS_CASE_MAIN_VT1FN   0x80500110u

/* **THE CLOCK IS AN INPUT, AND ITS STEP IS WHAT MAKES `subfc`/`subfe` OBSERVABLE.** The body reads
 * `OSGetTime` six times per iteration and stores six 64-bit deltas. With a STILL clock every delta
 * is 0 by construction and the operand ORDER of the three subfc/subfe pairs cannot be seen at all.
 * The base and the step are the same two numbers on both sides (the platform's
 * `tls_platform_set_virtual_time`/`_step` for the port, a modelled counter for the oracle), and the
 * step is chosen so that carries happen INSIDE one iteration: base lo `0xFFFFFF00` + `0x40000000`
 * carries into the high word on the first read, and again on the fifth - so at least one of the
 * three deltas has a NON-ZERO high half and the borrow chain differs between pairs. */
#define TLS_CASE_MAIN_TICK_BASE  0x00000010FFFFFF00ull
#define TLS_CASE_MAIN_TICK_STEP  0x40000000u

/* **THE ROW LATTICE: FIVE BITS, EIGHT ROWS, AND `tasks` AS THE SECOND AXIS.** 2 048 / 54 gives
 * **37 ordinals** (index = 53 + 54m <= 2 047 -> m <= 36), so `row = m % 8` and
 * `tasks = (m / 8) % 4` - the divisor is the modulus above it (trap (AAA)) - and the census is
 * 13 / 8 / 8 / 8 over the four task counts with **32 of 32 (row, count) cells** reached (m = 32..36
 * are the five extras, all at count 0).
 *
 * THE FIVE BITS ARE THE FOUR LIVE BRANCHES PLUS ONE ARM, one bit each:
 *   bit 0  `init_done` - `lbl_8087F538`'s byte. 0 = the body BUILDS the vtable at `lbl_807C8A98`
 *          (and the second iteration then finds the flag SET, so both paths run in every case);
 *          1 = the case planted a DIFFERENT vtable there, so a body that rebuilt would overwrite
 *          it AND call the wrong function. **This is the cell that makes the flag test observable**
 *          - with the flag clear the rebuild writes identical words and nothing would differ
 *          (trap (UUUU)'s family: a guard whose two arms write the same value is not driven).
 *   bit 1  `*(lbl_8087F4E8 + 0x84) == 1` - 1 SKIPS the fog/item arm. Both arms of the `bc 12,2`.
 *   bit 2  `*(lbl_8087F540) != 0` - the one `stfs` in the body.
 *   bit 3  `*(lbl_8087F0A8 + 8) != 0` - the `fn_8004D258` arm, and its r6/r8 arguments.
 *   bit 4  `*(lbl_8087F0A8 + 0x30) == 30` - the `cntlzw` pair at 0x80479D80, whose value is 1 or 0
 *          and is `fn_80071D60`'s second argument, so the branch is a LOGGED ARGUMENT and not a
 *          branch: 0x30 == 30 is the only input that makes the `srwi` produce 1.
 * **A ZERO TASK ENTRY IS NOT A ROW.** It reaches the block at 0x80479DBC (the `strlen`/allocate/
 * `strcpy`/`sky_renderStub` initialisation) and then falls into `lwz r12, 4(0)` at 0x80479E60 - a
 * wild read. The case therefore gives EVERY entry a non-zero object pointer, the seven callees in
 * that block are referenced but never executed, and the hole is measured by the mutation harness
 * rather than hidden (see `port/code/main.c`'s header and trap (MMM)). */
#define TLS_CASE_MAIN_ROWS 8u
static const unsigned char tls_case_mn_rowbits[TLS_CASE_MAIN_ROWS][5] = {
    { 0u, 0u, 0u, 0u, 0u },   /* 0: nothing armed - the widest path (all four live arms RUN) */
    { 1u, 0u, 0u, 0u, 0u },   /* 1: init_done                                                  */
    { 0u, 1u, 0u, 0u, 0u },   /* 2: the fog/item arm SKIPPED                                    */
    { 0u, 0u, 1u, 0u, 0u },   /* 3: the float store RUNS                                        */
    { 0u, 0u, 0u, 1u, 0u },   /* 4: fn_8004D258 RUNS                                            */
    { 0u, 0u, 0u, 0u, 1u },   /* 5: fn_80071D60's r4 == 1                                       */
    { 1u, 1u, 1u, 1u, 1u },   /* 6: all set                                                     */
    { 1u, 0u, 1u, 0u, 1u }    /* 7: a MIXED row - no two bits are collinear                     */
};
static unsigned int tls_case_mn_row(unsigned int index) {
    return (index / (unsigned int)TLS_CASE_KINDS) % TLS_CASE_MAIN_ROWS;
}
static unsigned int tls_case_mn_tasks(unsigned int index) {
    return ((index / (unsigned int)TLS_CASE_KINDS) / TLS_CASE_MAIN_ROWS) % 4u;
}
static unsigned int tls_case_mn_bit(unsigned int index, unsigned int k) {
    return (unsigned int)tls_case_mn_rowbits[tls_case_mn_row(index)][k % 5u];
}

/* ---- THE 96-SLOT CALL LOG. A SECOND LOG, not the town one: `main` makes up to 91 calls and the
 * 16-slot log's report is printed in full by four other kinds, so widening THAT one would have
 * changed their lines. The stub below writes both. */
#define TLS_CASE_MAIN_MAXCALL 96
static unsigned int s_mn_fn[TLS_CASE_MAIN_MAXCALL];
static unsigned int s_mn_r3[TLS_CASE_MAIN_MAXCALL];
static unsigned int s_mn_r4[TLS_CASE_MAIN_MAXCALL];
static unsigned int s_mn_r5[TLS_CASE_MAIN_MAXCALL];
static unsigned int s_mn_r6[TLS_CASE_MAIN_MAXCALL];
static unsigned int s_mn_r7[TLS_CASE_MAIN_MAXCALL];
static unsigned int s_mn_n;
static unsigned int s_mn_lost;
/* THE FRAME WRITER. `fn_80479EA0`/`fn_8047A158` store a POINTER into the CALLER'S FRAME, so the
 * recorder needs a guest store and the two programs each install their own (the probe's
 * `tls_be32_st` on mapped MEM1; the oracle's `mem_write32` into `s_ram`). One hook, one copy. */
static void (*s_mn_wr)(unsigned int addr, unsigned int bits);
static void tls_case_set_writer(void (*wr)(unsigned int addr, unsigned int bits)) { s_mn_wr = wr; }

static void tls_mn_reset(void) {
    int i;
    for (i = 0; i < TLS_CASE_MAIN_MAXCALL; ++i) {
        s_mn_fn[i] = 0u; s_mn_r3[i] = 0u; s_mn_r4[i] = 0u;
        s_mn_r5[i] = 0u; s_mn_r6[i] = 0u; s_mn_r7[i] = 0u;
    }
    s_mn_n = 0u;
    s_mn_lost = 0u;
}
static void tls_mn_rec(unsigned int fn, unsigned int r3, unsigned int r4,
                       unsigned int r5, unsigned int r6, unsigned int r7) {
    if (s_mn_n < (unsigned int)TLS_CASE_MAIN_MAXCALL) {
        s_mn_fn[s_mn_n] = fn; s_mn_r3[s_mn_n] = r3; s_mn_r4[s_mn_n] = r4;
        s_mn_r5[s_mn_n] = r5; s_mn_r6[s_mn_n] = r6; s_mn_r7[s_mn_n] = r7;
    } else {
        ++s_mn_lost;
    }
    ++s_mn_n;
}
static unsigned int tls_mn_digest(void) {
    unsigned int h = 2166136261u, k;
    for (k = 0; k < (unsigned int)TLS_CASE_MAIN_MAXCALL; ++k) {
        h ^= s_mn_fn[k]; h *= 16777619u;
        h ^= s_mn_r3[k]; h *= 16777619u;
        h ^= s_mn_r4[k]; h *= 16777619u;
        h ^= s_mn_r5[k]; h *= 16777619u;
        h ^= s_mn_r6[k]; h *= 16777619u;
        h ^= s_mn_r7[k]; h *= 16777619u;
    }
    h ^= s_mn_n; h *= 16777619u;
    h ^= s_mn_lost; h *= 16777619u;
    return h;
}

/* ---- THE 25 RECORDERS. Every one of `main`'s 29 callees that has no body in the tree is one of
 * these: it records (fn, r3..r7) and returns a CASE-PLANTED value where the body reads one. They
 * must NOT call the code layer (trap (YYY)) and they must not be clever - the body's branches are
 * driven by the BLOCKS, so a recorder that decided something would be a second case. The four that
 * are never called (`field_initGridPoints`, `mem_free`, `msl_releaseRefCount`, `sky_renderStub`) are
 * defined anyway: their addresses are in the body's text, so the LINK needs them - and that is
 * exactly the 20-name growth AP-GH predicted for the native build.
 *
 * THE ARGUMENTS `main` PASSES IN REGISTERS IT NEVER READS are recorded as they are: a `void(void)`
 * callee has no argument registers of its own, so `taskManager_initSystem` records zeros and the
 * statement is in the report. */
void taskManager_initSystem(void) {
    tls_mn_rec(0x8047A4C8u, 0u, 0u, 0u, 0u, 0u);
}
void fn_80479EA0(void *ctx, void *out, u32 flag) {
    tls_mn_rec(0x80479EA0u, (unsigned int)(uintptr_t)ctx, (unsigned int)(uintptr_t)out, flag, 0u, 0u);
    if (s_mn_wr) s_mn_wr((unsigned int)(uintptr_t)out, TLS_CASE_MAIN_VT0);
}
void fn_8047A158(void *ctx, void *out, u32 flag) {
    tls_mn_rec(0x8047A158u, (unsigned int)(uintptr_t)ctx, (unsigned int)(uintptr_t)out, flag, 0u, 0u);
    if (s_mn_wr) s_mn_wr((unsigned int)(uintptr_t)out, TLS_CASE_MAIN_VT1);
}
void fn_805A6BD8(void *p) {
    tls_mn_rec(0x805A6BD8u, (unsigned int)(uintptr_t)p, 0u, 0u, 0u, 0u);
}
f32 fn_805A6D14(void) {
    /* the ONE callee whose answer travels in f1 (`stfs f1, 7860(r3)` at 0x80479C2C). Its value is a
     * case constant, and it is FINITE so that the store is a bit-preserving word copy and not a NaN
     * policy question (trap (TTTT)). */
    tls_mn_rec(0x805A6D14u, 0u, 0u, 0u, 0u, 0u);
    return 1.5f;
}
void fn_800A5554(void *p) {
    tls_mn_rec(0x800A5554u, (unsigned int)(uintptr_t)p, 0u, 0u, 0u, 0u);
}
void atn_Model_updateAnimation(void *p) {
    tls_mn_rec(0x800BDBC8u, (unsigned int)(uintptr_t)p, 0u, 0u, 0u, 0u);
}
void atn_Fog_apply(void *p) {
    tls_mn_rec(0x800D2494u, (unsigned int)(uintptr_t)p, 0u, 0u, 0u, 0u);
}
void fn_8004D124(void *p) {
    tls_mn_rec(0x8004D124u, (unsigned int)(uintptr_t)p, 0u, 0u, 0u, 0u);
}
void fn_800D2D7C(void *p) {
    tls_mn_rec(0x800D2D7Cu, (unsigned int)(uintptr_t)p, 0u, 0u, 0u, 0u);
}
void atn_Task_pause(void *p) {
    tls_mn_rec(0x800D2AD8u, (unsigned int)(uintptr_t)p, 0u, 0u, 0u, 0u);
}
void fn_8044073C(void *p) {
    tls_mn_rec(0x8044073Cu, (unsigned int)(uintptr_t)p, 0u, 0u, 0u, 0u);
}
void fn_8004D258(void *a, u32 b, u32 c, u32 d, u32 e, u32 f) {
    tls_mn_rec(0x8004D258u, (unsigned int)(uintptr_t)a, b, c, d, e);
}
void fn_80069E50(void *a, u32 b) {
    tls_mn_rec(0x80069E50u, (unsigned int)(uintptr_t)a, b, 0u, 0u, 0u);
}
void fn_800BFAC4(void *p) {
    tls_mn_rec(0x800BFAC4u, (unsigned int)(uintptr_t)p, 0u, 0u, 0u, 0u);
}
void fn_80047DCC(void *p) {
    tls_mn_rec(0x80047DCCu, (unsigned int)(uintptr_t)p, 0u, 0u, 0u, 0u);
}
void fn_800CE6E0(void *p) {
    tls_mn_rec(0x800CE6E0u, (unsigned int)(uintptr_t)p, 0u, 0u, 0u, 0u);
}
void fn_800CECF0(void *p) {
    tls_mn_rec(0x800CECF0u, (unsigned int)(uintptr_t)p, 0u, 0u, 0u, 0u);
}
void archive_mountCheckStatus(void *p) {
    tls_mn_rec(0x805A6BDCu, (unsigned int)(uintptr_t)p, 0u, 0u, 0u, 0u);
}
void fn_80071D60(void *a, u32 b) {
    tls_mn_rec(0x80071D60u, (unsigned int)(uintptr_t)a, b, 0u, 0u, 0u);
}
void homeMenu_returnToWiiMenu(void *p) {
    tls_mn_rec(0x80570CFCu, (unsigned int)(uintptr_t)p, 0u, 0u, 0u, 0u);
}
/* AP-GJ: ield_initGridPoints and mem_free are NO LONGER recorders - they are LANDED bodies in
 * port/code/field.c, and the two definitions that stood here are why the first probe link after
 * this batch read multiple definition of mem_free. main's calls to them (in the undriven block)
 * now reach the real bodies. */

/* AP-GK: msl_releaseRefCount is NO LONGER a recorder - it is a LANDED body in
 * port/code/msl_cpp.c (retail 0x806952C4, 30 instructions). */

void sky_renderStub(void *p) {
    tls_mn_rec(0x800DCA6Cu, (unsigned int)(uintptr_t)p, 0u, 0u, 0u, 0u);
}

/* A 32-bit FNV-1a over the WHOLE call log - all 16 slots' six fields plus the count and the overflow
 * counter. AP-FQ needed it because this kind's log is longer than a line can print (a case can make
 * 2 slicer calls + up to 3 `mem_alloc` walks of 3 + up to 3 frees = 14), and a log that is only
 * PARTLY printed is AP-FF trap (c) again: a difference in the tail would be invisible and both sides
 * would agree. `tls_case_log_digest()` is defined AFTER the log it hashes, below the stub. */

/* =============================================================================================
 * AP-FD: THE CALL LOG AND THE STUB - how a NON-LEAF body becomes comparable.
 *
 * Every body landed before this batch writes its result, so `tls_case_report` could compare the
 * memory it wrote. `town_updateInteractionPoints` writes NOTHING: its entire observable behaviour
 * is the sequence of calls it makes (which vtable slot, with which r3/r4, in which order) and the
 * region it stops at. So the comparison's payload for that kind is a LOG, and both sides fill it
 * through the SAME recorder - which is the point: the oracle's model and the port's transliteration
 * must agree on the dispatch structure, and a log makes a disagreement a line in the diff instead
 * of an invisible difference in control flow.
 *
 * The stub is deliberately dumb. `TLS_CASE_FN_LO(k)` returns the k-th range's lower bound, `_HI(k)`
 * its upper bound, `_INS(k)` records and returns 0. The ranges are published by `tls_case_write`,
 * so both sides read them from the same case, and the ids are chosen to sit ON each range's
 * boundaries (below/at lo/middle/at hi/above hi) rather than only inside it.
 * ============================================================================================= */
static unsigned int s_town_lo[7];
static unsigned int s_town_hi[7];
static unsigned int s_call_fn[TLS_CASE_TOWN_MAXCALL];
static unsigned int s_call_r3[TLS_CASE_TOWN_MAXCALL];
static unsigned int s_call_r4[TLS_CASE_TOWN_MAXCALL];
/* AP-FG: the last three argument registers too, because `fn_80082CAC`'s two `bctrl`s hand the
 * callee `(self + 0x138, total, 0x20, 0, name)` and the tail is the half a two-register log cannot
 * see. The town report still prints only fn/r3/r4, so its line is unchanged. */
static unsigned int s_call_r5[TLS_CASE_TOWN_MAXCALL];
static unsigned int s_call_r6[TLS_CASE_TOWN_MAXCALL];
static unsigned int s_call_r7[TLS_CASE_TOWN_MAXCALL];
static unsigned int s_call_n;
static unsigned int s_call_lost;
/* AP-FG: the sub-allocation counter, so the two `bctrl`s in one case get two DIFFERENT buffers
 * (a shared buffer would let the second call's memsets overwrite the first's, which is a real
 * difference the comparison must be able to see as a difference). */
static unsigned int s_arena_calls;
/* AP-FN: which of `fn_800832AC`'s seven sub-containers ANSWER (non-zero) on this case. One bit per
 * container, consumed by the stub below, so the dispatch order and its short-circuit are driven by
 * the case and not by the body. */
static unsigned int s_alloc_ans;

/* The seven sub-containers, IN THE ORDER THE BODY CHECKS THEM. This is NOT ascending: 0x198 is
 * third from the end. A re-derivation that sorts these is silently wrong. */
static const unsigned int tls_case_region_off[7] = {
    0x38u, 0xc8u, 0x138u, 0x198u, 0x150u, 0x168u, 0x180u
};

static void tls_case_calls_reset(void) {
    int i;
    for (i = 0; i < TLS_CASE_TOWN_MAXCALL; ++i) {
        s_call_fn[i] = 0u;
        s_call_r3[i] = 0u;
        s_call_r4[i] = 0u;
        s_call_r5[i] = 0u;
        s_call_r6[i] = 0u;
        s_call_r7[i] = 0u;
    }
    s_call_n = 0u;
    s_call_lost = 0u;
    s_arena_calls = 0u;
}

static void tls_case_call_rec(unsigned int fn, unsigned int r3, unsigned int r4,
                              unsigned int r5, unsigned int r6, unsigned int r7) {
    if (s_call_n < (unsigned int)TLS_CASE_TOWN_MAXCALL) {
        s_call_fn[s_call_n] = fn;
        s_call_r3[s_call_n] = r3;
        s_call_r4[s_call_n] = r4;
        s_call_r5[s_call_n] = r5;
        s_call_r6[s_call_n] = r6;
        s_call_r7[s_call_n] = r7;
    } else {
        ++s_call_lost;
    }
    ++s_call_n;
}

/* Which of the 21 method slots `fn` is, or -1. 3 per region: 0 = lo bound, 1 = hi bound, 2 = method. */
static int tls_case_slot_of(unsigned int fn) {
    int k, j;
    for (k = 0; k < 7; ++k) {
        for (j = 0; j < 3; ++j) {
            unsigned int a = TLS_CASE_FN_LO((unsigned int)k) + 4u * (unsigned int)j;
            if (fn == a)
                return k * 3 + j;
        }
    }
    return -1;
}

/* THE STUB. The port reaches it through `tls_guest_call`'s resolver; the oracle's model calls it
 * directly, with the same arguments. Both record, so a missing or reordered call is a diff.
 *
 * AP-FG widened it to the five argument registers, and gave it a SECOND duty: the field-context
 * vtable's allocation slot (`TLS_CASE_CAC_ALLOC`) hands out the next 0x2000-byte slice of
 * `TLS_CASE_DUNGEON_MEM`, one per call. The slice is returned, not filled, so the two `bctrl`s in
 * `fn_80082CAC` carve two disjoint buffers exactly as the retail's own allocator would. */
static unsigned int tls_case_guest_stub(unsigned int addr, unsigned int r3, unsigned int r4,
                                        unsigned int r5, unsigned int r6, unsigned int r7) {
    int slot;
    tls_case_call_rec(addr, r3, r4, r5, r6, r7);
    /* AP-GI: the SAME five registers into `main`'s 96-slot log, because `main` is the first kind
     * whose bctrl sites are part of its payload and the town log is 16 slots. Both programs reach
     * this stub for a bctrl (the port through `tls_guest_call5`, the oracle by calling it), so the
     * two logs cannot drift. */
    tls_mn_rec(addr, r3, r4, r5, r6, r7);
    if (addr == TLS_CASE_CAC_ALLOC) {
        unsigned int p = TLS_CASE_DUNGEON_MEM + s_arena_calls * TLS_CASE_DUNGEON_MEMSZ;
        ++s_arena_calls;
        return p;
    }
    /* AP-FN: the allocator's seven sub-container methods. The case says which ones ANSWER; an
     * answering container returns a NON-ZERO value that carries its own index, so a body that asked
     * the wrong container cannot produce the right number by accident. */
    if (addr >= TLS_CASE_ALLOC_FN(0) && addr < TLS_CASE_ALLOC_FN(TLS_CASE_ALLOC_N)) {
        unsigned int k = (addr - TLS_CASE_ALLOC_FN(0)) / 0x10u;
        return ((s_alloc_ans >> k) & 1u) ? (0xA1100000u + k) : 0u;
    }
    slot = tls_case_slot_of(addr);
    if (slot < 0)
        return 0u;                              /* not one of ours: a value the case never uses */
    if (slot % 3 == 0)
        return s_town_lo[slot / 3];
    if (slot % 3 == 1)
        return s_town_hi[slot / 3];
    return 0u;                                  /* the dispatch method's return is unused */
}

/* ---- AP-FQ: the whole-log digest, and the borrowed free's transcription -------------------- */
static unsigned int tls_case_log_digest(void) {
    unsigned int h = 2166136261u, k;
    for (k = 0; k < (unsigned int)TLS_CASE_TOWN_MAXCALL; ++k) {
        h ^= s_call_fn[k]; h *= 16777619u;
        h ^= s_call_r3[k]; h *= 16777619u;
        h ^= s_call_r4[k]; h *= 16777619u;
        h ^= s_call_r5[k]; h *= 16777619u;
        h ^= s_call_r6[k]; h *= 16777619u;
        h ^= s_call_r7[k]; h *= 16777619u;
    }
    h ^= s_call_n; h *= 16777619u;
    h ^= s_call_lost; h *= 16777619u;
    return h;
}

/* =============================================================================================
 * 5c.46 AP-FQ: THE BORROWED FREE, TRANSCRIBED FOR THE HARNESSES.
 *
 * `atn_Lockon_updateTargetTextures` frees through `atn_LH_Texture_destructAndFree` - a COMPILED C
 * body in `src/game_depth.c` (`nm build/port_be/game_depth.o` -> `T`), so the REAL port links the
 * tree's own copy and `port/code/lockon.c` only declares it. The two harness programs have no 990
 * objects, so this is the transcription they link instead (the `test_guest_stubs.c` rule, kept here
 * because the recorder - and therefore the compared log - lives in THIS file).
 *
 * It RECORDS and returns `this`, and that is what makes the call comparable: the pointer and the
 * flags become an event in the same log the indirect dispatches use, so the free's two guards are
 * proved by the log's CONTENTS. The callee's own closure (`atn_LH_Texture_release_inline` ->
 * `atn_LoadHandle_destructor` -> `dtor_80084684`) is the tree's business and is NOT re-derived here,
 * and the difference that leaves - the real port's free has SIDE EFFECTS, this one has only a log
 * entry - is the reason the case set never frees a pointer the rest of the case then reads.
 * ============================================================================================= */
void* atn_LH_Texture_destructAndFree(void* thisp, s32 flags) {
    tls_case_call_rec(TLS_CASE_MT_FREE_FN, (unsigned int)(uintptr_t)thisp, (unsigned int)flags,
                      0u, 0u, 0u);
    return thisp;
}

/* The id each town case uses. `s` is the case's ordinal WITHIN the kind (index / KINDS, so it
 * advances by one as the index advances by KINDS). 9 behaviours x 5 boundary offsets. */
static unsigned int tls_case_town_id(unsigned int index) {
    unsigned int s = index / (unsigned int)TLS_CASE_KINDS;
    unsigned int behave = s % 9u;
    unsigned int delta = (s / 9u) % 5u;
    unsigned int k, base;

    if (behave == 7u)
        return 0u;                              /* the early-return path (cmpwi r4,0) */
    if (behave == 8u)
        return 0xF000u;                         /* in NO range: the body walks all seven */
    k = behave;                                 /* 0..6: aimed at region k */
    base = 0x100u * (k + 1u);
    switch (delta) {
    case 0u: return base;                       /* == lo  (blt NOT taken)  */
    case 1u: return base - 1u;                  /* <  lo  (blt taken)      */
    case 2u: return base + 0x40u;               /* == hi  (bgt NOT taken)  */
    case 3u: return base + 0x41u;               /* >  hi  (bgt taken)      */
    default: return base + 0x20u;               /* inside                  */
    }
}

/* =============================================================================================
 * AP-FE: the string an AP-FE case uses, and the BITWISE CRC the expected bone ids are built from.
 *
 * The case generator must know a bone name's hash in order to place the element that SHOULD match -
 * and it must not use the port's table-driven code to compute it, or the hit would be circular. So
 * the expected id comes from the textbook BITWISE definition (shift-and-xor, polynomial 0x04C11DB7,
 * MSB-first, init 0xFFFFFFFF, final complement) while the bodies use the IMAGE's 256-entry table.
 * Two implementations of the same function, one of which is the table the image actually ships: a
 * wrong table, a wrong index mask or a wrong shift direction each turn a hit case into a miss, and
 * the compared return value is -1 instead of the index.
 *
 * The strings carry the two things that make this function non-trivial: lengths that cross the
 * 8-byte chunk/tail boundary (0..40, so 0, <=8, exactly 8, 9, 16, 17, 24, 32, 40 all occur), bytes
 * with the HIGH BIT SET (the `extsb`/`& 0xFF` interaction the retail text settled), and one family
 * per cycle with an EMBEDDED NUL, which makes `strlen` truncate the hash to that prefix.
 * ============================================================================================= */
static unsigned int tls_case_string(unsigned int index, unsigned char* out) {
    unsigned int s = 0x5EEDBEEFu ^ (index * 2654435761u);
    unsigned int m = index / (unsigned int)TLS_CASE_KINDS;
    unsigned int len = m % 41u;
    unsigned int i;

    if (len > (unsigned int)TLS_CASE_STR_MAX)
        len = (unsigned int)TLS_CASE_STR_MAX;
    for (i = 0; i < len; ++i) {
        unsigned int b = tls_case_lcg(&s) & 0xFFu;
        if (b == 0u)
            b = 0xA5u;                              /* no accidental early terminator */
        if ((m & 1u) != 0u)
            b |= 0x80u;                             /* the sign-extension path */
        out[i] = (unsigned char)b;
    }
    out[len] = 0u;
    if ((m % 7u) == 3u && len > 2u)
        out[len / 2u] = 0u;                         /* an embedded NUL: strlen truncates */
    return len;
}

/* The bitwise CRC-32 the expected ids are derived from. NOT the port's implementation. */
static unsigned int tls_case_crc(const unsigned char* s) {
    unsigned int crc = 0xFFFFFFFFu, i, j;
    for (i = 0; s[i] != 0u; ++i) {
        crc ^= (unsigned int)s[i] << 24;
        for (j = 0; j < 8u; ++j)
            crc = (crc & 0x80000000u) ? ((crc << 1) ^ 0x04C11DB7u) : (crc << 1);
    }
    return crc ^ 0xFFFFFFFFu;
}

/* Write `buf[0..len]` (terminator included) as big-endian words, through the case's own store. */
static void tls_case_store_string(unsigned int addr, const unsigned char* buf, unsigned int len,
                                 void (*store)(unsigned int, unsigned int)) {
    unsigned int k;
    for (k = 0; k <= len; k += 4u) {
        unsigned int w = (unsigned int)buf[k] << 24;
        if (k + 1u <= len) w |= (unsigned int)buf[k + 1u] << 16;
        if (k + 2u <= len) w |= (unsigned int)buf[k + 2u] << 8;
        if (k + 3u <= len) w |= (unsigned int)buf[k + 3u];
        store(addr + k, w);
    }
}

/* The ids a BONEINDEX case places: the model's slot, the list's count, and the position (or
 * absence) of the matching entry. Shared so both sides cannot disagree about which case they are
 * running. */
static unsigned int tls_case_bone_slot(unsigned int index) {
    unsigned int m = index / (unsigned int)TLS_CASE_KINDS;
    return (m / 8u) % 4u;
}

/* =============================================================================================
 * AP-FG: THE ARENA PAIR, AND WHY THE LARGE BRANCH IS NOT IN THE CASE SET.
 *
 * `fn_80082CAC` slices whatever the two arena pairs say, so the pair is a CASE INPUT and both sides
 * must derive it the same way - hence this function rather than a literal on each side. The MEM1
 * half has four behaviours, chosen to reach `fn_8022AB18`'s three interesting sizes (a whole arena,
 * a ZERO-size arena from `span - 0x10000`, and a NEGATIVE size that the allocator REJECTS through
 * `size >= -(blocksize + 0x1f8)`).
 *
 * THE MEM2 HALF HAS THREE, ALL UNDER 0x400, AND THAT IS A MEASUREMENT RATHER THAN A CHOICE. The
 * body's branch is `span <= 0x400 ? one arena : three`; the three-arena arm computes
 * `r25 = span - 0x4100000` and then writes at `lo + r25`, `lo + r25 + 0x20` and at `lo + span`.
 * Every one of those must be WRITABLE, and the port maps exactly two 64 MiB regions
 * (0x80000000 and 0x90000000), so:
 *     both ends in ONE region  -> span <= 0x4000000, but the arm needs span > 0x4100000 : impossible
 *     ends in different regions -> span >= 0x10000000, so `lo + span - 0x4100000` is either in the
 *                                  0x84000000..0x90000000 hole or past the end of MEM2
 * i.e. **the large arm cannot be executed inside the port's own address space at all**, which is a
 * second, independent reason it is dead (the first being that the retail never sets those statics:
 * zero `bl OSSetMEM2Arena*` sites in `src/`). The port keeps the arm - the body is the spec - and
 * names it UNEXERCISED here rather than deleting it or feeding it a wild pair that would fault.
 * ============================================================================================= */
static void tls_case_arena_pair(unsigned int index, unsigned int* m1lo, unsigned int* m1hi,
                                unsigned int* m2lo, unsigned int* m2hi) {
    unsigned int m = index / (unsigned int)TLS_CASE_KINDS;
    unsigned int a = m % 4u;            /* MEM1 */
    unsigned int b = (m / 4u) % 3u;     /* MEM2, always span <= 0x400 */

    switch (a) {
    case 0u: *m1lo = 0x8089B3C0u; *m1hi = 0x81700000u; break;  /* the boot's derived pair */
    case 1u: *m1lo = 0x81000000u; *m1hi = 0x81010000u; break;  /* span == 0x10000: arena 2 is 0 */
    case 2u: *m1lo = 0x81000000u; *m1hi = 0x81020000u; break;  /* two 64 KiB arenas            */
    default: *m1lo = 0x81200000u; *m1hi = 0x81201000u; break;  /* span < 0x10000: arena 2 is - */
    }
    *m2lo = 0x90000000u;
    switch (b) {
    case 0u: *m2hi = 0x90000000u; break;                       /* span 0     */
    case 1u: *m2hi = 0x90000010u; break;                       /* span 0x10  */
    default: *m2hi = 0x90000400u; break;                       /* span 0x400, the boundary */
    }
}

/* =============================================================================================
 * AP-FJ: THE LOCKED-CACHE CASE'S PARAMETERS, and the one combination the generator REFUSES to emit.
 *
 * `fn_805ED2C0` is an all-or-nothing body: it sets MSR[ME], ORs `0x100F0000` into HID2 (LCE |
 * DCHEE | three more), and runs 512 `dcbz_l`. On the FIRST call every one of the 512 blocks misses
 * (the tag array is empty), so nothing can HIT and no machine check is possible whatever MSR says.
 * On a SECOND call every block hits, HID2[DCHERR] is set, and if MSR[EE] is ALSO set the model takes
 * a machine check - which this layer renders as a NAMED FATAL. So:
 *
 *   - `calls` is 1 or 2, by ordinal;
 *   - `msr` carries MSR[EE] on HALF the ordinals;
 *   - `hid2` carries a pre-existing bit on a third of them (PSE, or DCHERR itself);
 *   - **MSR[EE] and a second call are never emitted together unless DCHERR is ALREADY set** (which
 *     makes `first_hit_error` false and the check unreachable). That is not a silent omission: the
 *     pair IS the named fatal, `code_test.c` proves the fatal fires, and the comparison must not
 *     stop the process to compare a line.
 *
 * Both sides derive these values from the SAME functions, so the parameters cannot drift between the
 * oracle and the port - the AP-FG arena-pair rule, applied to model state instead of memory.
 * ============================================================================================= */
static unsigned int tls_case_lc_calls(unsigned int index) {
    return 1u + ((index / (unsigned int)TLS_CASE_KINDS) % 2u);
}

static unsigned int tls_case_lc_hid2(unsigned int index) {
    unsigned int m = index / (unsigned int)TLS_CASE_KINDS;
    switch ((m / 2u) % 3u) {
    case 0u:  return 0u;                    /* a cold HID2                         */
    case 1u:  return 0x20000000u;           /* PSE: an unrelated bit must survive  */
    default:  return 0x00800000u;           /* DCHERR already set: no FIRST error  */
    }
}

static unsigned int tls_case_lc_msr(unsigned int index) {
    unsigned int m = index / (unsigned int)TLS_CASE_KINDS;
    unsigned int ee = ((m / 3u) % 2u) ? 0x00008000u : 0u;   /* MSR[EE] */
    unsigned int calls = tls_case_lc_calls(index);
    /* the refusal above: EE + a HIT (a second call) + no prior DCHERR is the machine check */
    if (ee != 0u && calls > 1u && (tls_case_lc_hid2(index) & 0x00800000u) == 0u)
        return 0u;
    return ee;
}

/* =============================================================================================
 * AP-FK: THE DEPTH-SORT CASE'S PARAMETERS, shared so the two sides cannot disagree about them.
 *
 * `fn_800D6898` reads THREE fields of the object it is handed - `obj+0xc` (the key's 24 bits),
 * `obj+0x14` (the class word) and `obj+0x1f` (a one-bit flag) - and one field of the container
 * (`self+0x8`, a SIGNED count), then either finds the key in the count-entry table at `self+0x18C`
 * or writes it at `arg % count` and returns a record pointer chosen by the class and the flag.
 *
 * The twelve shapes below cover the three arms a reader has to see: a HIT, a MISS (the table write),
 * and the early return for classes 8/9/10 - plus `cls = 0`, which is BELOW 8 and therefore does NOT
 * take the early return (`cmplwi` is UNSIGNED: `0 - 8` wraps to 0xFFFFFFF8). A signed re-derivation
 * returns 0 for every class under 8 and would pass every case except that one.
 * ============================================================================================= */
static void tls_case_depth_params(unsigned int index, unsigned int* n, int* hit, unsigned int* cls,
                                  unsigned int* flag, unsigned int* arg, unsigned int* key) {
    unsigned int m = index / (unsigned int)TLS_CASE_KINDS;

    *n = 1u + (m % 8u);                              /* 1..8 entries                    */
    *flag = (m / 2u) % 2u;                           /* the bit at obj+0x1f             */
    switch ((m / 3u) % 4u) {
    case 0u:  *cls = 6u; break;                      /* the class-6 arm (two offsets)   */
    case 1u:  *cls = 8u + ((m / 12u) % 3u); break;   /* 8, 9, 10: the early return      */
    case 2u:  *cls = 0x08012345u; break;             /* an ordinary guest pointer       */
    default:  *cls = 0u; break;                      /* BELOW 8: the unsigned-wrap arm  */
    }
    *hit = ((m / 4u) % 2u) ? (int)((m / 8u) % *n) : -1;
    *arg = m * 2654435761u;                          /* r28 -> the MODULUS on a miss    */
    *key = (((m * 2654435761u) >> 3) & 0x00FFFFFFu) << 5;   /* exactly what obj+0xc yields */
}

/* THE TAG ARRAY'S DIGEST, with each side's own accessors passed in: the loop is shared, so the two
 * models cannot disagree about how the state is READ (only about what it IS). */
static unsigned int tls_case_lc_digest(int (*valid)(int), unsigned int (*tag)(int)) {
    unsigned int h = 2166136261u, i;
    for (i = 0; i < TLS_CASE_LOCKED_BLOCKS; ++i) {
        unsigned int w = valid((int)i) ? (0x80000000u | tag((int)i)) : 0u;
        h ^= w;
        h *= 16777619u;
    }
    return h;
}

/* A 32-bit FNV-1a over `words` guest words - the only way to compare a 460-byte context or a
 * 0x1c8-byte allocator payload without printing 115 words per case. Every kind that uses it ALSO
 * prints the specific words that matter, so a differing digest is still diagnosable. */
static unsigned int tls_case_digest(unsigned int addr, unsigned int words,
                                    unsigned int (*read)(unsigned int addr)) {
    unsigned int h = 2166136261u, i;
    for (i = 0; i < words; ++i) {
        h ^= read(addr + 4u * i);
        h *= 16777619u;
    }
    return h;
}

/* =============================================================================================
 * 5c.46 AP-GJ (BATCH 34): `mem_free` + `field_initGridPoints` - THE BLOCKS, THE TWO AXES AND THE
 * PAYLOAD.
 *
 * The two bodies are the SAME 107 instructions at a 0x5A0 offset, and their state is ONE static
 * record at a FIXED image address (`lbl_807C709C`, 0x1CC bytes) plus ONE byte flag
 * (`lbl_8087EF08`). So the case is not a lattice over a branch: **the body has exactly one branch
 * that matters (the lazy guard) and it is driven by CALLING THE BODY TWICE**, because the init is
 * idempotent on everything the case can compare except the free lists the tail appends to.
 *
 *   `row = m % 8`    which ARGUMENT BLOCK (SCRATCH + 0x44000 + 0x40 * row)
 *   `calls = 1 + (m / 8) % 4`   how many times the body is called: 1 = build+frees only,
 *                    2..4 = the second and later calls find the flag SET and only free. Call `i`
 *                    frees `block + 8*i`, so no two calls free the same pointer.
 * 2 048 / 55 gives **37 ordinals**, so the census is 13 / 8 / 8 / 8 over the four call counts and
 * **32 of 32 (row, count) cells** are reached (trap (AAA): the divisor is the modulus above it).
 *
 * **THE ARGUMENT BLOCK IS POISONED AND THE RECORD IS POISONED, AND THE RECORD IS THE PAYLOAD.** The
 * record is at the image's own address, so this arm WRITES OVER THE LOADED IMAGE (trap (RRRR)) -
 * `code_test.c`'s `test_field_allocator()` runs LAST, restores what it plants, and asserts the
 * restoration. Nothing else in this layer reads `lbl_807C709C` or `lbl_8087EF08`.
 * ============================================================================================= */
#define TLS_CASE_FLD_BLK      (TLS_CASE_SCRATCH + 0x44000u)  /* 8 argument blocks x 0x40          */
#define TLS_CASE_FLD_BLKSZ    0x40u
#define TLS_CASE_FLD_REC      0x807C709Cu                    /* lbl_807C709C - THE FIXED RECORD   */
#define TLS_CASE_FLD_RECW     0x74u                          /* 0x1D0 bytes / 4 = 116 words       */
#define TLS_CASE_FLD_FLAG     0x8087EF08u                    /* lbl_8087EF08 - the byte flag      */
#define TLS_CASE_FLD_R1_MEM   0x81804000u                    /* `mem_free`'s modelled r1 base     */
#define TLS_CASE_FLD_R1_GRID  0x81805000u                    /* `field_initGridPoints`'s          */

/* =============================================================================================
 * 5c.46 AP-HD (BATCH 54): kind 74 - `mem_realloc` (retail **0x800846FC**, 440 B, 110 instructions,
 * `src/game_field.c:479`). It is the THIRD body to use the field record, so `TLS_CASE_FLD_REC`
 * (0x807C709C) and `TLS_CASE_FLD_RECW` (116 words) are REUSED rather than duplicated - AP-GJ seated,
 * poisoned and restored that block for kinds 43/44 and the same block is this body's one absolute
 * base.
 *
 * **WHAT IS NEW IS ONE ARGUMENT.** `mem_free`'s tail is `fn_800832AC(record, arg, record[4], 0)`
 * (measured: `li r6, 0` at 0x80084660); this body's is the SAME call with `or r6, r30, r30` at
 * 0x8008488C - **the SIZE travels where the sibling puts a constant**. So the lattice's job is to
 * make the fourth argument observable, and the rest of the body (the lazy guard, the ~40-store
 * initialisation, the two `bdnz` loops, the five `field_initContext` calls, `fn_80082CAC`,
 * `__register_global_object`, the flag) is the sibling's, already covered by kinds 43/44.
 *
 * THE THREE AXES, 3 x 3 x 3 = 27 CELLS, exactly the 27 ordinals kind 74 gets once
 * `TLS_CASE_KINDS` is 75 (`2 048 = 75*27 + 23`, so kinds 23..74 get 27):
 *
 *   `p`   the (old, size) pair - **and pattern 0's size is 0, which makes the call
 *         fn_800832AC(record, old, record[4], 0) - i.e. mem_realloc WITH SIZE 0 IS mem_free,
 *         byte for byte on the tail.** That is the lattice's named coincidence, and it is why the
 *         sibling-carryover mutation (M1) has a blind cell rather than being invisible everywhere.
 *   `sd`  the record's seed BEFORE the call: all-0xA5A5A5A5, all-zero, all-0xFFFFFFFF. On the
 *         first call the initialisation overwrites the scattered words and both arrays, so the seed
 *         survives only where the init does NOT write - which is what makes a store that MOVED a
 *         differing digest rather than an assumption.
 *   `c`   the number of calls, 1..3. **THIS IS THE LAZY GUARD'S AXIS**: with the flag seeded to 0
 *         the FIRST call runs the whole initialisation and sets it to 1, and every later call takes
 *         the `bne` straight to the tail. A model that re-initialised would zero the free lists the
 *         tail appends to, so `c >= 2` is where that error is visible.
 *
 * The digest `dg=` covers all 116 words, so a store that moved, widened or vanished is a differing
 * word; `ri=` is the SIBLING's init digest (the twelve scattered stores, both arrays and +0x1B0, in
 * retail order), which separates "the init ran" from "the tail changed something".
 * ============================================================================================= */
#define TLS_CASE_FLD_R1_REAL  0x81807000u                    /* `mem_realloc`'s modelled r1 base  */
#define TLS_CASE_FLD_CHAIN    0x807C7090u                    /* lbl_807C7090 - the chain node     */
#define TLS_CASE_REA_PATS     3u
#define TLS_CASE_REA_SEEDS    3u
#define TLS_CASE_REA_CALLS    3u

/* the (old, size) pairs: an OFFSET into `TLS_CASE_FLD_BLK`, and the SIZE this body hands on.
 * Sizes 0, 4 and 0x20 are all small because the fourth argument is a SIZE CLASS the allocator
 * indexes with - a wild value would walk outside the record rather than prove anything. */
static const unsigned int tls_case_rea_arg[TLS_CASE_REA_PATS][2] = {
    { 0x000u, 0x0000u },   /* size 0: the tail IS `mem_free`'s - the named coincidence       */
    { 0x040u, 0x0004u },   /* one word                                                       */
    { 0x080u, 0x0020u },   /* the record's own default [ctx+4], so arg3 and kind coincide    */
};
static const unsigned int tls_case_rea_seed[TLS_CASE_REA_SEEDS] = {
    0xA5A5A5A5u,   /* the poison kinds 43/44 use: the init must overwrite what it owns   */
    0x00000000u,   /* a ZERO record: several of the init's stores write 0 over 0         */
    0xFFFFFFFFu,   /* the complement                                                     */
};

static unsigned int tls_case_rea_pattern(unsigned int index) {
    return (index / (unsigned int)TLS_CASE_KINDS) % TLS_CASE_REA_PATS;
}
static unsigned int tls_case_rea_sd(unsigned int index) {
    return ((index / (unsigned int)TLS_CASE_KINDS) / TLS_CASE_REA_PATS) % TLS_CASE_REA_SEEDS;
}
static unsigned int tls_case_rea_calls(unsigned int index) {
    return 1u + ((index / (unsigned int)TLS_CASE_KINDS) / (TLS_CASE_REA_PATS * TLS_CASE_REA_SEEDS))
               % TLS_CASE_REA_CALLS;
}
static unsigned int tls_case_rea_old(unsigned int index) {
    return TLS_CASE_FLD_BLK + tls_case_rea_arg[tls_case_rea_pattern(index)][0];
}
static unsigned int tls_case_rea_size(unsigned int index) {
    return tls_case_rea_arg[tls_case_rea_pattern(index)][1];
}
static unsigned int tls_case_rea_recseed(unsigned int index) {
    return tls_case_rea_seed[tls_case_rea_sd(index)];
}

static unsigned int tls_case_fld_row(unsigned int index) {
    return (index / (unsigned int)TLS_CASE_KINDS) % 8u;
}
/* THE INIT'S OWN DIGEST - a function of the TWELVE scalar stores, the TWO zeroed arrays and +0x1b0,
 * IN RETAIL ORDER, so a third implementation can recompute it from the instruction stream alone. The
 * five `field_initContext` outputs at +0x138..+0x1b0 are OUTSIDE it (they are the callee's subject,
 * the ROOT's `rd=` rule), and so are the free lists the tail appends to - `rc=` carries those. What
 * this field CAN falsify is the two `bdnz` loops' EXTENT: a loop that ran one iteration short leaves
 * the array's last words as the case's poison and `ri=` moves. */
static unsigned int tls_case_fld_initdigest(unsigned int (*read)(unsigned int addr)) {
    static const unsigned short sc1[10] = { 0x000u, 0x004u, 0x038u, 0x03Cu, 0x040u,
                                            0x044u, 0x050u, 0x054u, 0x048u, 0x04Cu };
    static const unsigned short sc2[8]  = { 0x0C8u, 0x0CCu, 0x0D0u, 0x0D4u,
                                            0x0E0u, 0x0E4u, 0x0D8u, 0x0DCu };
    unsigned int h = 2166136261u, i;
    for (i = 0; i < 10u; ++i) { h ^= read(TLS_CASE_FLD_REC + sc1[i]); h *= 16777619u; }
    for (i = 0; i < 28u; ++i) { h ^= read(TLS_CASE_FLD_REC + 0x058u + 4u * i); h *= 16777619u; }
    for (i = 0; i < 8u; ++i)  { h ^= read(TLS_CASE_FLD_REC + sc2[i]); h *= 16777619u; }
    for (i = 0; i < 20u; ++i) { h ^= read(TLS_CASE_FLD_REC + 0x0E8u + 4u * i); h *= 16777619u; }
    h ^= read(TLS_CASE_FLD_REC + 0x1B0u); h *= 16777619u;
    return h;
}

static unsigned int tls_case_fld_calls(unsigned int index) {
    return 1u + ((index / (unsigned int)TLS_CASE_KINDS) / 8u) % 4u;
}

/* =============================================================================================
 * 5c.46 AP-GK (BATCH 35): `msl_releaseRefCount` - THE BLOCKS, THE TWO AXES AND THE PAYLOAD.
 *
 * 30 instructions, retail 0x806952C4, and its whole observable is TWO COUNTERS AND TWO DISPATCHES.
 * The object carries a vtable pointer at +0, a SECONDARY count at +4 and a PRIMARY count at +8; the
 * body decrements +4 and, only if it reached ZERO, dispatches vtable slot 4 (`*(*(self)+0x10)`) with
 * the object; then decrements +8 and, only if THAT reached zero, dispatches slot 2
 * (`*(*(self)+8)`) with `(self, 1)`.
 *
 * THE THREE ROW BITS AND THE COUNT AXIS DRIVE FOUR INDEPENDENT THINGS:
 *   bit 0  the PRIMARY count (+8) is 1 -> it reaches zero and the SECOND dispatch is armed
 *   bit 1  the SLOT-4 word is the case's function address rather than 0
 *   bit 2  the SLOT-2 word is the case's function address rather than 0
 *   count  the SECONDARY count's (+4) initial value, 1..4 -> only 1 makes it reach zero
 * **THE TWO SLOT WORDS ARE TARGETS, NOT GATES, AND THE MEASUREMENT SAID SO**: neither site tests
 * 12 for zero - the only zero test in the body is cmpwi r31, 0 at 0x80695308 and it is on the
 * ARGUMENT, not on the vtable word - so a zero slot still DISPATCHES, and the recording stub records
 * a call to address 0 (d0=00000000). The bits are still driven (0 vs 0x80500200 changes the
 * recorded target), but a re-derivation that called them gates would be wrong.
 * **The two guards are therefore driven APART**: `bit 0` never stands for both counters, and the
 * `count` axis is the secondary one (trap (UUUU): two guards from one bit is a case hole).
 *
 * **THE `cmpwi r31, 0` AT 0x80695308 IS DEAD AND IS STATED SO**: r31 is the argument and is never
 * written, so it is zero only for a null `this` - and the `stw r0, 4(r3)` above would already have
 * faulted. Transcribed, cited, NOT DRIVEN (trap (MMM)).
 * ============================================================================================= */
#define TLS_CASE_MSL_OBJ   (TLS_CASE_SCRATCH + 0x45000u)  /* 0x20: +0 vtable, +4 secondary, +8 primary */
#define TLS_CASE_MSL_VT    (TLS_CASE_SCRATCH + 0x45100u)  /* 0x20: +8 slot 2, +0x10 slot 4            */
#define TLS_CASE_MSL_R1    0x81806000u                    /* the modelled r1 base                     */
#define TLS_CASE_MSL_SLOT4 0x80500200u                    /* the case's vtable slot 4                 */
#define TLS_CASE_MSL_SLOT2 0x80500210u                    /* and slot 2                               */

static unsigned int tls_case_msl_row(unsigned int index) {
    return (index / (unsigned int)TLS_CASE_KINDS) % 8u;
}
static unsigned int tls_case_msl_bit(unsigned int index, unsigned int k) {
    return (tls_case_msl_row(index) >> k) & 1u;
}
static unsigned int tls_case_msl_cnt(unsigned int index) {
    return 1u + ((index / (unsigned int)TLS_CASE_KINDS) / 8u) % 4u;
}


/* =============================================================================================
 * 5c.46 AP-GL: `LCDisable` - THE BLOCK AND THE LATTICE.
 *
 * The body has NO input the case can vary (it takes no argument, reads no record): its whole state is
 * the PLATFORM's - the HID2 register and the locked cache's 512 valid bits. So the lattice is over the
 * INPUT STATE the case seeds, not over a branch:
 *   bit 0  HID2's OTHER bits: 0, or 0x0F0F0000. **HID2's LCE bit is set on EVERY row**, because
 *          clearing a bit that is already clear is INVISIBLE - the first version of this lattice had
 *          LCE as a bit and hid2= read 0 on every row, i.e. the axis was a no-op. With LCE always
 *          seeded, a body that fails to clear it reads 0x10000000 (bit 0 = 0) and a body that clears
 *          the WRONG mask leaves something other than 0x00000000 / 0x0F0F0000.
 * The payload is the THREE words the drivers publish into the block - HID2, the valid count and the
 * `dcbi` count - so a body that walked 511 blocks or cleared the wrong mask bit differs.
 * ============================================================================================= */
#define TLS_CASE_LC_BLOCKS   512u
#define TLS_CASE_LC_ST       (TLS_CASE_SCRATCH + 0x46000u)  /* 3 words: hid2, valid count, dcbi count */
#define TLS_CASE_LC_OTHER    0x0F0F0000u                    /* bit 0 = 0 or these, on top of LCE      */

static unsigned int tls_case_lc_bit(unsigned int index, unsigned int k) {
    return ((unsigned int)(index / (unsigned int)TLS_CASE_KINDS) >> k) & 1u;
}
static unsigned int tls_case_lc_slots(unsigned int index) {
    return (((index / (unsigned int)TLS_CASE_KINDS) / 8u) % 4u) * 128u;
}


/* =============================================================================================
 * 5c.46 AP-GM: `runtime_clampDouble` - THE BLOCK AND THE LATTICE.
 *
 * The body is `u32 f(f64)` and its ONE input is the double in f1, so the lattice's first axis is
 * the INPUT PATTERN - sixteen bit patterns, each chosen for the branch it drives:
 *
 *   idx   bits                value                 what it is FOR
 *    0  0000000000000000   +0.0                    the lower guard's EQUAL case (LT clear)
 *    1  8000000000000000   -0.0                    `fcmpu` says -0 == +0, so it must NOT take the
 *                                                  negative arm and must return 0 by the INTEGER path
 *    2  0000000000000001   +5e-324                 the smallest subnormal: `fctiwz` -> 0
 *    3  3FF8000000000000   +1.5                    TRUNCATION toward zero (not rounding)
 *    4  BFF8000000000000   -1.5                    the NEGATIVE arm (`blt cr0`)
 *    5  405EF00000000000   +123.75                 an ordinary in-range value
 *    6  41DFFFFFFFE00000   +2147483647.5           2^31 - 0.5: still the ONE-instruction path,
 *                                                  and it must return 0x7FFFFFFF, not 0x80000000
 *    7  41E0000000000000   +2147483648.0          EXACTLY 2^31: fsub -> 0, addis -> 0x80000000
 *    8  41E0000000100000   +2147483648.5          the same path with a fraction to truncate
 *    9  41EFFFFFFFE00000   +4294967295.0          2^32 - 1: the largest value that still converts
 *   10  41F0000000000000   +4294967296.0          EXACTLY 2^32: `bge` vs `bgt` differs HERE only
 *   11  BFF0000000000000   -1.0                    the negative arm again
 *   12  FE37E43C8800759C   -1e300                  the negative arm with a huge magnitude
 *   13  7FF0000000000000   +inf                    the clamp
 *   14  FFF0000000000000   -inf                    the negative arm, not the clamp
 *   15  7FF8000000000001   qNaN (payload 1)        **THE ONE ROW THAT SEPARATES `!LT` FROM `>=`**:
 *                                                  `fcmpu` leaves LT clear for UNORDERED, so the
 *                                                  retail's `bge cr6` (bc 4,24 - "LT clear") is
 *                                                  TAKEN and the answer is 0xFFFFFFFF. A body that
 *                                                  writes `if (f1 >= 4294967296.0)` falls through
 *                                                  instead, runs `fsub` on a NaN, and returns 0.
 *
 * The SECOND axis is the FRAME POISON (0xA5A5A5A5 or 0x5A5A5A5A), because the body's `stfd` writes
 * into its own frame and the poison is the only other thing it could destroy: the report's `fl=`
 * and `fo=` are the words BELOW r1 and ABOVE r1+0x0F, so a store that ran past either end of the
 * 16-byte frame is a compared difference. It is not an input; it is the case's witness.
 *
 * `cv=` IS THE WORD THE GUEST'S OWN `lwz` READS: 12(r1), i.e. the low half of `fctiwz`'s result,
 * BEFORE the `addis`. It is the field that separates "the fsub/addis path ran" from "it did not"
 * on the rows at and above 2^31, independently of the return value.
 *
 * The high half at 8(r1) is NOT compared and is NOT written by the port: the ISA leaves it
 * undefined, and requiring two implementations to agree about an undefined word would be inventing
 * a hardware fact (see the transcription's own header).
 * ============================================================================================= */
#define TLS_CASE_CLAMP_X     (TLS_CASE_SCRATCH + 0x47000u)   /* 8 B: the input f64            */
#define TLS_CASE_CLAMP_R1    0x81806100u                     /* = TLS_GUEST_CODE_FRAME + 0x7100 */
#define TLS_CASE_CLAMP_Z0    0xA5A5A5A5u                     /* frame poison, second axis 0    */
#define TLS_CASE_CLAMP_Z1    0x5A5A5A5Au                     /* frame poison, second axis 1    */
#define TLS_CASE_CLAMP_PATS  16u

static const unsigned int tls_case_clamp_pat[TLS_CASE_CLAMP_PATS][2] = {
    { 0x00000000u, 0x00000000u },   /* +0.0                                  */
    { 0x80000000u, 0x00000000u },   /* -0.0                                  */
    { 0x00000000u, 0x00000001u },   /* +5e-324, the smallest subnormal       */
    { 0x3FF80000u, 0x00000000u },   /* +1.5                                  */
    { 0xBFF80000u, 0x00000000u },   /* -1.5                                  */
    { 0x405EF000u, 0x00000000u },   /* +123.75                               */
    { 0x41DFFFFFu, 0xFFE00000u },   /* +2147483647.5  = 2^31 - 0.5           */
    { 0x41E00000u, 0x00000000u },   /* +2147483648.0  = 2^31 exactly         */
    { 0x41E00000u, 0x00100000u },   /* +2147483648.5  = 2^31 + 0.5           */
    { 0x41EFFFFFu, 0xFFE00000u },   /* +4294967295.0  = 2^32 - 1             */
    { 0x41F00000u, 0x00000000u },   /* +4294967296.0  = 2^32 exactly         */
    { 0xBFF00000u, 0x00000000u },   /* -1.0                                  */
    { 0xFE37E43Cu, 0x8800759Cu },   /* -1e300                                */
    { 0x7FF00000u, 0x00000000u },   /* +inf                                  */
    { 0xFFF00000u, 0x00000000u },   /* -inf                                  */
    { 0x7FF80000u, 0x00000001u },   /* qNaN, payload 1 - the `!LT` row       */
};

static unsigned int tls_case_clamp_row(unsigned int index) {
    return (index / (unsigned int)TLS_CASE_KINDS) % TLS_CASE_CLAMP_PATS;
}
static unsigned int tls_case_clamp_pz(unsigned int index) {
    return ((index / (unsigned int)TLS_CASE_KINDS) / TLS_CASE_CLAMP_PATS) % 2u;
}
static unsigned int tls_case_clamp_poison(unsigned int index) {
    return tls_case_clamp_pz(index) ? TLS_CASE_CLAMP_Z1 : TLS_CASE_CLAMP_Z0;
}


/* =============================================================================================
 * 5c.46 AP-GN: `fn_80615400` - THE BLOCK AND THE LATTICE.
 *
 * The body is `void f(u32)` that reads `__GXData`, takes the word at `+0x23C`, replaces bits 7..8
 * with bits 14..15 of the argument, and stores it back. So the case owns THREE things:
 *
 *   (1) THE POINTER WORD `__GXData` at the image's own `.sda21` address 0x80888718. It is placed
 *       by the data layer already, and the case points it at ITS OWN object - which is what makes
 *       the body's `stw` land in case memory instead of the image's `.bss`.
 *   (2) THE SEED WORD at `+0x23C` - the SECOND axis, `0x00000000` or `0xA5A5A5A5`. Both are needed:
 *       with `0x00000000` the insert of 0 and the insert of 3 are the only two readings, while with
 *       `0xA5A5A5A5` the field's bits are ALREADY SET, so a body that ORs instead of inserting
 *       (leaving 0xA5A5A5A5 where the correct one clears to 0xA5A5A425) is a differing word - and
 *       every other bit of the word is set too, so a body that CLOBBERS the word instead of
 *       preserving it cannot hide.
 *   (3) THE ARGUMENT, eight patterns chosen so that each of the wrong readings is visible. The
 *       field is the argument's bits 0..1 (`rotl(r3,7)`'s bits 7..8), so:
 *
 *        idx  argument    field  what the pattern is FOR
 *         0  00000000    0      the clearing case
 *         1  00000001    1      the field's LOW bit  -> word bit 7 (0x80)
 *         2  00000002    2      the field's HIGH bit -> word bit 8 (0x100)
 *         3  00000003    3      both -> 0x180, which restores the 0xA5 seed exactly
 *         4  00004000    0      **an MSB-numbered fold of `rlwimi` reads THIS bit as the field**
 *                               (AP-GN's own first version did: `(r3 >> 14) & 3`)
 *         5  0000C000    0      ... and 3 here, so that reading cannot hide
 *         6  00010000    0      `(r3 >> 16) & 3` reads this one instead
 *         7  FFFFFFFF    3      everything set: only bits 7..8 of the word may change
 *
 *       and the fourth wrong reading, `((r3 & 3) << 9)` (right source bits, wrong destination),
 *       differs on patterns 1..3 and 7.
 *  With 8 patterns x 2 seeds and 35 ordinals, patterns 0..2 get a third row - the same
 *  non-uniform multiplicity AP-GM's (NNNNN) records.
 * ============================================================================================= */
#define TLS_CASE_GX_OBJ    (TLS_CASE_SCRATCH + 0x48000u)   /* the fake __GXData object      */
#define TLS_CASE_GX_OFF    0x23Cu                          /* the word the body rewrites     */
#define TLS_CASE_GX_PTR    0x80888718u                     /* `__GXData` itself (.sda21)     */
#define TLS_CASE_GX_PATS   8u
#define TLS_CASE_GX_S0     0x00000000u                     /* seed axis: the field clear     */
#define TLS_CASE_GX_S1     0xA5A5A5A5u                     /* seed axis: the field SET       */

static const unsigned int tls_case_gx_pat[TLS_CASE_GX_PATS] = {
    0x00000000u,   /* nothing                                         */
    0x00000001u,   /* r3 bit 0 -> the field's LOW bit (word bit 7)     */
    0x00000002u,   /* r3 bit 1 -> the field's HIGH bit (word bit 8)    */
    0x00000003u,   /* both -> 0x180                                    */
    0x00004000u,   /* r3 bit 14 - an MSB-numbered fold reads THIS one  */
    0x0000C000u,   /* r3 bits 14,15                                    */
    0x00010000u,   /* r3 bit 16 - a `>> 16` reading reads this one     */
    0xFFFFFFFFu,   /* everything                                       */
};

static unsigned int tls_case_gx_row(unsigned int index) {
    return (index / (unsigned int)TLS_CASE_KINDS) % TLS_CASE_GX_PATS;
}
static unsigned int tls_case_gx_value(unsigned int index) {
    return tls_case_gx_pat[tls_case_gx_row(index)];
}
static unsigned int tls_case_gx_pz(unsigned int index) {
    return ((index / (unsigned int)TLS_CASE_KINDS) / TLS_CASE_GX_PATS) % 2u;
}
static unsigned int tls_case_gx_seed(unsigned int index) {
    return tls_case_gx_pz(index) ? TLS_CASE_GX_S1 : TLS_CASE_GX_S0;
}


/* =============================================================================================
 * 5c.46 AP-GO: `fn_800BDB40` - THE BLOCK AND THE LATTICE.
 *
 * The body writes ONE field and may overwrite it with a global's word. Three things the case owns:
 *
 *   (1) THE OBJECT at `TLS_CASE_GOM_OBJ`, with the field at `+0x2FC` and a poisoned neighbour at
 *       `+0x300` (the store is 4 bytes, so the neighbour must survive).
 *   (2) THE GLOBAL `lbl_8087EFB8` - a real image address, already placed - planted with the
 *       lattice's `g=` value. It is the DEFAULT the body reads when the argument is 0.
 *   (3) **THE ALIASING AXIS**, and it is the batch's point: on the `al = 1` rows the object pointer
 *       is `0x8087EFB8 - 0x2FC`, so `self+0x2FC` IS the global. The retail stores the argument
 *       FIRST and reads the default AFTER, so on those rows with `v = 0` the first store ZEROES the
 *       global and the answer is 0 - while a body that read the default first would answer `g=`.
 *       **An ordering that no ordinary object can see becomes a compared word.**
 *
 * The other two axes are the ARGUMENT (0, 1, 0xFFFFFFFF, 0x7FFFFFFF) and the GLOBAL (`0x11111111`
 * or `0x22222222`): 4 x 2 x 2 = 16 cells, and 34 ordinals over 16 cells is 2 each plus two extra,
 * so cells (v=0,g=0,al=0) and (v=1,g=0,al=0) get a third row.
 * ============================================================================================= */
#define TLS_CASE_GOM_OBJ    (TLS_CASE_SCRATCH + 0x49000u)  /* the object the setter writes       */
#define TLS_CASE_GOM_OFF    0x2FCu                         /* the field                           */
#define TLS_CASE_GOM_PTR    0x8087EFB8u                    /* `lbl_8087EFB8`, the DEFAULT global  */
#define TLS_CASE_GOM_ALIAS  (TLS_CASE_GOM_PTR - TLS_CASE_GOM_OFF)  /* self whose field IS the global */
#define TLS_CASE_GOM_G0     0x11111111u
#define TLS_CASE_GOM_G1     0x22222222u

static const unsigned int tls_case_gom_v[4] = {
    0x00000000u, 0x00000001u, 0xFFFFFFFFu, 0x7FFFFFFFu,
};

static unsigned int tls_case_gom_row(unsigned int index) {
    return (index / (unsigned int)TLS_CASE_KINDS) % 4u;
}
static unsigned int tls_case_gom_value(unsigned int index) {
    return tls_case_gom_v[tls_case_gom_row(index)];
}
static unsigned int tls_case_gom_g(unsigned int index) {
    return ((index / (unsigned int)TLS_CASE_KINDS) / 4u) % 2u;
}
static unsigned int tls_case_gom_global(unsigned int index) {
    return tls_case_gom_g(index) ? TLS_CASE_GOM_G1 : TLS_CASE_GOM_G0;
}
static unsigned int tls_case_gom_al(unsigned int index) {
    return ((index / (unsigned int)TLS_CASE_KINDS) / 8u) % 2u;
}
static unsigned int tls_case_gom_self(unsigned int index) {
    return tls_case_gom_al(index) ? TLS_CASE_GOM_ALIAS : TLS_CASE_GOM_OBJ;
}


/* =============================================================================================
 * 5c.46 AP-GP: `fn_80607120` - THE BLOCK AND THE LATTICE.
 *
 * THE BODY HAS TWO OBSERVABLE DESTINATIONS AND THEY DIVIDE THE WORK:
 *
 *   the LATCH  `lbl_8087FEA4`  after the call it ALWAYS equals r3 - on the taken path because the
 *                              body stored it, on the equal path because it was already equal. So
 *                              `l=` can only witness a DROPPED STORE; it is structurally blind to
 *                              the guard, and the case prints `ls=` (the seed) beside it so that the
 *                              blind half is visible as a printed input rather than an assumption.
 *   the PENDING word `lbl_8087FE98`  THIS is the guard's witness, and the OR's: `f=` is `fs` on the
 *                              equal rows and `fs | 0x10` on the others - except where `fs` already
 *                              has 0x10 set, where the OR is idempotent.
 *
 * THREE AXES, all from the field's OWN other writers (trap (WWWWW)) rather than from a bit table:
 *
 *   `v`    the argument. 0x00000000 and 0xFFFFFFFF are the compare's edge values; **0x00000010 is the
 *          OR MASK ITSELF as a mode value**, which is what makes `pending |= v` ("raise the bit the
 *          caller asked for") agree with the retail on those rows and nowhere else - a coincidence
 *          row that is DESIGNED, not stumbled on.
 *   `hit`  whether the seeded latch ALREADY equals `v` (0/1). On `hit = 1` the retail touches
 *          nothing at all - and `pending |= v` is invisible there anyway (see `v = 0x10`).
 *   `fs`   the pending word's seed, taken from its siblings: 0x00000000 (nothing queued),
 *          0x00000010 (THIS request already queued - the OR is idempotent, so an ordinary `f == fs`
 *          invariant must be allowed to hold on a non-`hit` row: AP-GO's (UUUUU) again, and here the
 *          coincidence is deliberately planted), 0x00000086 (0x80|0x04|0x02: three requests another
 *          function queued - the REALISTIC row, and the one a `stw 0x10` destroys) and 0xFFFFFFEF
 *          (every bit but 0x10: the maximal-clobber witness, and the proof the OR is a full-width
 *          word operation rather than a byte one).
 *
 * 4 x 2 x 4 = 32 cells over 33 ordinals (2 048 / 61 = 33), so every cell is reached once and
 * `(v=0, hit=0, fs=0)` gets the extra row.
 * ============================================================================================= */
#define TLS_CASE_VM_FLAG    0x8087FE98u   /* the PENDING-BIT word (placed since AP-EX)          */
#define TLS_CASE_VM_LATCH   0x8087FEA4u   /* the LATCH - this batch's one data move            */
#define TLS_CASE_VM_P0      (TLS_CASE_VM_FLAG + 0x04u)   /* 0x8087FE9C, between the two words  */
#define TLS_CASE_VM_P1      (TLS_CASE_VM_FLAG + 0x08u)   /* 0x8087FEA0, between the two words  */
#define TLS_CASE_VM_PN      (TLS_CASE_VM_LATCH + 0x04u)  /* 0x8087FEA8, just past the latch    */
#define TLS_CASE_VM_Q0      0xFACE0000u                   /* the poison at P0                   */
#define TLS_CASE_VM_Q1      0xFACE0001u                   /* ... at P1                          */
#define TLS_CASE_VM_QN      0xFACE0002u                   /* ... at PN                          */
#define TLS_CASE_VM_OTHER   0x12345678u                   /* the latch seed when hit = 0        */
#define TLS_CASE_VM_OR      0x00000010u                   /* the `ori` immediate, re-derived by a15 */

static const unsigned int tls_case_vm_v[4] = {
    0x00000000u,  /* zero - the compare's low edge                               */
    0x00000010u,  /* THE OR MASK AS A MODE: `pending |= v` agrees here and only here */
    0x7FFFFFFFu,  /* the signed maximum - the compare is `cmpw`, signed, but EQ is not */
    0xFFFFFFFFu,  /* all ones                                                   */
};

static const unsigned int tls_case_vm_fs[4] = {
    0x00000000u,  /* nothing queued                                   */
    0x00000010u,  /* THIS request already queued - the OR is idempotent */
    0x00000086u,  /* 0x80 | 0x04 | 0x02: three siblings queued        */
    0xFFFFFFEFu,  /* every bit but 0x10                               */
};

static unsigned int tls_case_vm_row(unsigned int index) {
    return (index / (unsigned int)TLS_CASE_KINDS) % 4u;
}
static unsigned int tls_case_vm_value(unsigned int index) {
    return tls_case_vm_v[tls_case_vm_row(index)];
}
static unsigned int tls_case_vm_hit(unsigned int index) {
    return ((index / (unsigned int)TLS_CASE_KINDS) / 4u) % 2u;
}
static unsigned int tls_case_vm_fsel(unsigned int index) {
    return ((index / (unsigned int)TLS_CASE_KINDS) / 8u) % 4u;
}
static unsigned int tls_case_vm_flag(unsigned int index) {
    return tls_case_vm_fs[tls_case_vm_fsel(index)];
}
static unsigned int tls_case_vm_latch(unsigned int index) {
    return tls_case_vm_hit(index) ? tls_case_vm_value(index) : TLS_CASE_VM_OTHER;
}
/* **THE TWO DERIVED ANSWERS ARE DELIBERATELY NOT FUNCTIONS HERE.** `f = hit ? fs : (fs | 0x10)` and
 * `l = v` are each written a SECOND and a THIRD time - by `build/a6_shape.py`'s expected-value pass,
 * by `build/a15_third.py`'s independent model and by `code_test.c`'s `test_vi_pending_bits` - from
 * three different sources. Putting the expression in this header as well would make the case
 * generator a fourth opinion and the only one whose derivation anybody reads: a case compared with
 * itself (trap (VVV)). */


/* =============================================================================================
 * 5c.46 AP-GQ: `fn_806163C0` - THE OBJECT AND THE LATTICE.
 *
 * A GETTER WRITES NOTHING, so its compared word is the RETURN and the case's job is to make the
 * INPUT space cover every way the five instructions can be got wrong. Two axes, and BOTH are
 * observable - which is the bar an axis has to clear:
 *
 *   `row`  the word at `obj + 8`. Six values, each chosen for one specific wrong reading:
 *            0x00000000  the field is 0, so the answer is 1 - the LOWEST result
 *            0x00000001  the field is 1, so the answer is 2 - no carry, no masking to hide behind
 *            0x000003FF  the field is ALL TEN BITS, so `+1` CARRIES into bit 10 and the answer is
 *                        0x400. **This is the only row on which a final mask of `0x3FF` differs
 *                        from `0xFFFF`** - i.e. the only row that can tell a ten-bit clamp from the
 *                        retail's sixteen-bit one.
 *            0x000FFC00  the SISTER's ten-bit field, all ones, and the tested field ZERO. The answer
 *                        must be 1: a body that used `0x000FFC00`'s mask, or `>> 10`, or `0x7FF`,
 *                        answers something else. Byte-swapped this word reads 0x00FC0F00, whose
 *                        field is 0x300, so this row also witnesses the byte order.
 *            0x3FF00000  bits 20..29 - above BOTH fields
 *            0xFFFFFFFF  everything, so the field is 0x3FF and the answer is 0x400 again
 *   `sel`  WHICH OF TWO OBJECTS is passed. The other object's word is `w ^ 0x000003FF`, i.e. its
 *          field is the BITWISE COMPLEMENT of the tested one, so the two answers differ on EVERY
 *          row: a body that ignored its argument (a hardcoded address, a `.sda21` global) cannot
 *          pass a single cell. `g=` prints the other word so nothing is hidden.
 *
 * 6 x 2 = 12 cells over 33 ordinals (2 048 / 62), so cells `(3,1)`, `(4,1)` and `(5,1)` get two rows
 * and the other nine get three. **There is no poison axis and no neighbour field**, because the body
 * stores nothing and reads exactly one word: a second "survives" field would be an axis nothing
 * depends on, which is worse than no axis at all.
 * ============================================================================================= */
#define TLS_CASE_TX_OBJ     (TLS_CASE_SCRATCH + 0x4A000u)  /* the object `sel = 0` passes  */
#define TLS_CASE_TX_OBJ2    (TLS_CASE_SCRATCH + 0x4A100u)  /* ... and `sel = 1`            */
#define TLS_CASE_TX_OFF     0x8u                           /* the word both bodies read    */
#define TLS_CASE_TX_N0      0x00000123u                    /* obj+4  - a different field   */
#define TLS_CASE_TX_N1      0x00000456u                    /* obj+0xC - a different field  */
#define TLS_CASE_TX_NEG     0xBAD00000u                    /* obj+0  - outside every field */
#define TLS_CASE_TX_SPLIT   0x000003FFu                    /* ten bits: `w ^ SPLIT` complements the field */
#define TLS_CASE_TX_MASK    0x000003FFu                    /* the ten-bit field           */
#define TLS_CASE_TX_CMASK   0x0000FFFFu                    /* the final sixteen-bit clamp */

static const unsigned int tls_case_tx_w[6] = {
    0x00000000u,  /* field 0        -> answer 1                     */
    0x00000001u,  /* field 1        -> answer 2                     */
    0x000003FFu,  /* field ALL ONES -> answer 0x400 (THE CARRY ROW) */
    0x000FFC00u,  /* the SISTER's field, all ones -> answer 1       */
    0x3FF00000u,  /* bits above both fields       -> answer 1       */
    0xFFFFFFFFu,  /* everything                   -> answer 0x400    */
};

static unsigned int tls_case_tx_row(unsigned int index) {
    return (index / (unsigned int)TLS_CASE_KINDS) % 6u;
}
static unsigned int tls_case_tx_sel(unsigned int index) {
    return ((index / (unsigned int)TLS_CASE_KINDS) / 6u) % 2u;
}
/* the word the PASSED object holds, the word the OTHER one holds, and which object that is */
static unsigned int tls_case_tx_f(unsigned int index) {
    unsigned int w = tls_case_tx_w[tls_case_tx_row(index)];
    return tls_case_tx_sel(index) ? (w ^ TLS_CASE_TX_SPLIT) : w;
}
static unsigned int tls_case_tx_g(unsigned int index) {
    unsigned int w = tls_case_tx_w[tls_case_tx_row(index)];
    return tls_case_tx_sel(index) ? w : (w ^ TLS_CASE_TX_SPLIT);
}
static unsigned int tls_case_tx_obj(unsigned int index) {
    return tls_case_tx_sel(index) ? TLS_CASE_TX_OBJ2 : TLS_CASE_TX_OBJ;
}
static unsigned int tls_case_tx_other(unsigned int index) {
    return tls_case_tx_sel(index) ? TLS_CASE_TX_OBJ : TLS_CASE_TX_OBJ2;
}


/* =============================================================================================
 * 5c.46 AP-GR: `fn_806163E0` - THE SECOND HALF OF THE SAME WORD.
 *
 * The lattice is kind 61's with the FIELD MOVED: `row` sweeps the word at `obj + 8` and `sel` picks
 * which of two objects is passed, the other's word being `w ^ 0x000FFC00` - the complement of BITS
 * 10..19 this time, not of bits 0..9. The six rows are the mirror of kind 61's, and each is there for
 * one wrong reading of THIS body:
 *
 *     0x00000000  the field is 0                          -> 1
 *     0x00000400  bit 10, the field's LOWEST bit          -> 2   (a body that shifted the wrong way
 *                                                                  by 10 lands here too - see below)
 *     0x000FFC00  the field ALL ONES                      -> 0x400  THE CARRY ROW, and the only row on
 *                                                                  which a ten-bit final clamp differs
 *     0x000003FF  the SISTER's field all ones, this 0     -> 1    (a no-rotate body answers 0x400)
 *     0x3FF00000  bits 20..29, above the field            -> 1
 *     0xFFFFFFFF  everything                              -> 0x400
 *
 * **THE ROTATE'S DIRECTION IS THE ROW-MAKER.** `rlwinm r3,r0,22,22,31` is a LEFT rotate by 22, i.e. a
 * RIGHT shift by 10. A hand that writes `w << 10` instead keeps bits 0..9 (rotated up into 22..31) and
 * masks them away, so on rows where the low ten bits are zero it reads the same field this body reads
 * and gives the SAME answer - which is why the table carries `0x00000400` (low bits zero, field 1,
 * answer 2) and `0x000003FF` (low bits one, field 0, answer 1) side by side: the two rows disagree
 * about which half is the answer, so a direction flip cannot hide.
 *
 * The same 12 cells over the same 33 ordinals, and the same two neighbours per object, because the two
 * bodies take the same object and differ only in the instruction in the middle.
 * ============================================================================================= */
#define TLS_CASE_TX2_OBJ    (TLS_CASE_SCRATCH + 0x4B000u)  /* the object `sel = 0` passes  */
#define TLS_CASE_TX2_OBJ2   (TLS_CASE_SCRATCH + 0x4B100u)  /* ... and `sel = 1`            */
#define TLS_CASE_TX2_SPLIT  0x000FFC00u                    /* bits 10..19: `w ^ SPLIT` complements the field */

static const unsigned int tls_case_tx2_w[6] = {
    0x00000000u,  /* field 0        -> 1                     */
    0x00000400u,  /* field 1        -> 2                     */
    0x000FFC00u,  /* field ALL ONES -> 0x400 (THE CARRY ROW) */
    0x000003FFu,  /* the SISTER's field, all ones -> 1       */
    0x3FF00000u,  /* bits above the field         -> 1       */
    0xFFFFFFFFu,  /* everything                   -> 0x400     */
};

static unsigned int tls_case_tx2_row(unsigned int index) {
    return (index / (unsigned int)TLS_CASE_KINDS) % 6u;
}
static unsigned int tls_case_tx2_sel(unsigned int index) {
    return ((index / (unsigned int)TLS_CASE_KINDS) / 6u) % 2u;
}
static unsigned int tls_case_tx2_f(unsigned int index) {
    unsigned int w = tls_case_tx2_w[tls_case_tx2_row(index)];
    return tls_case_tx2_sel(index) ? (w ^ TLS_CASE_TX2_SPLIT) : w;
}
static unsigned int tls_case_tx2_g(unsigned int index) {
    unsigned int w = tls_case_tx2_w[tls_case_tx2_row(index)];
    return tls_case_tx2_sel(index) ? w : (w ^ TLS_CASE_TX2_SPLIT);
}
static unsigned int tls_case_tx2_obj(unsigned int index) {
    return tls_case_tx2_sel(index) ? TLS_CASE_TX2_OBJ2 : TLS_CASE_TX2_OBJ;
}
static unsigned int tls_case_tx2_other(unsigned int index) {
    return tls_case_tx2_sel(index) ? TLS_CASE_TX2_OBJ : TLS_CASE_TX2_OBJ2;
}


/* =============================================================================================
 * 5c.46 AP-GS: `atn_LoadHandle_getStatus` - THE HANDLE, THE PAYLOAD, AND THE BYTE AT +4.
 *
 * THREE AXES, and each of the three exists because a different error is otherwise invisible:
 *
 *   `st`   the STATUS BYTE. **It must be planted as `st << 24`**, because `lbz r3,4(r3)` takes the
 *          MOST SIGNIFICANT byte of the word at payload+4 - storing the small word would put the byte
 *          at +7 and the body would read 0 (AP-FF's trap (d) reaching the case generator). The table
 *          carries 0x00 for one reason only: **the null arm and the byte arm return the SAME 0 when
 *          the byte is 0** (trap (BBBBBB)).
 *   `lo`   the word's LOW 24 BITS - 0x000000 tells nothing, and 0x123456 (bytes 0x12 0x34 0x56 at
 *          +5/+6/+7) is the width witness: a body that loaded a WORD answers `(st << 24) | lo`, which
 *          is why the `st = 0, lo = 0x123456` cell is the one that makes a widened load visible on a
 *          row where the guard cannot be.
 *   `nul`  whether the handle's payload POINTER is null. On those rows the answer is 0 whatever the
 *          payload holds - and the payload is still PLANTED, so the case shows that the body never
 *          looked at it.
 *
 * 4 x 2 x 2 = 16 cells over 32 ordinals (`TLS_CASE_KINDS` is 64, so 2 048 / 64 = 32 exactly), each
 * cell exactly twice.
 * ============================================================================================= */
#define TLS_CASE_LHS_PAY    (TLS_CASE_SCRATCH + 0x4C000u)  /* the payload: byte 4 is the status */
#define TLS_CASE_LHS_H      (TLS_CASE_SCRATCH + 0x4C100u)  /* the handle: +4 is the payload ptr */
#define TLS_CASE_LHS_OFF    0x4u                           /* BOTH displacements - see (CCCCCC)  */
#define TLS_CASE_LHS_LO0    0x00000000u                    /* the word's low 24 bits: nothing    */
#define TLS_CASE_LHS_LO1    0x00123456u                    /* ... and 0x12/0x34/0x56 at +5/6/7   */
#define TLS_CASE_LHS_OTHER  0x0000BEEFu                    /* what the handle's +8 word holds    */

static const unsigned int tls_case_lhs_st[4] = {
    0x00000000u,  /* THE COINCIDENCE ROW: the byte arm and the null arm BOTH answer 0 */
    0x00000001u,  /* the smallest non-zero byte                                  */
    0x0000007Fu,  /* inside ASCII                                               */
    0x000000FFu,  /* the largest byte - the one a signed `lbz` would sign-extend */
};

static unsigned int tls_case_lhs_row(unsigned int index) {
    return (index / (unsigned int)TLS_CASE_KINDS) % 4u;
}
static unsigned int tls_case_lhs_byte(unsigned int index) {
    return tls_case_lhs_st[tls_case_lhs_row(index)];
}
static unsigned int tls_case_lhs_lo(unsigned int index) {
    return ((index / (unsigned int)TLS_CASE_KINDS) / 4u) % 2u ? TLS_CASE_LHS_LO1
                                                             : TLS_CASE_LHS_LO0;
}
static unsigned int tls_case_lhs_nul(unsigned int index) {
    return ((index / (unsigned int)TLS_CASE_KINDS) / 8u) % 2u;
}
/* THE WORD AT payload+4, big-endian: the status byte is its MOST SIGNIFICANT byte */
static unsigned int tls_case_lhs_word(unsigned int index) {
    return (tls_case_lhs_byte(index) << 24) | tls_case_lhs_lo(index);
}
/* the payload pointer the handle holds - 0 on the `nul` rows */
static unsigned int tls_case_lhs_ptr(unsigned int index) {
    return tls_case_lhs_nul(index) ? 0u : TLS_CASE_LHS_PAY;
}
/* the byte at handle+4: the TOP byte of the pointer, i.e. what a body that dropped the SECOND
 * dereference would return. 0x81 for the scratch payload, 0x00 on the null rows - and it is printed
 * so that check is a compared field and not a remark (trap (CCCCCC)). */
static unsigned int tls_case_lhs_hb(unsigned int index) {
    return (tls_case_lhs_ptr(index) >> 24) & 0xFFu;
}


/* =============================================================================================
 * 5c.46 AP-GT: `fn_80477FA4` - ONE OF FOUR ADJACENT 28-BYTE BODIES, AND THE WINDOW THEY READ.
 *
 * The four bodies at `0x80477FA4`, `0x80477FC0`, `0x80477FDC` and `0x80477FF8` are `0x1C` apart and
 * their streams differ in ONE immediate:
 *
 *     fn_80477FDC  payload +  96
 *     fn_80477FA4  payload + 100     <-- this kind's body
 *     fn_80477FF8  payload + 104
 *     fn_80477FC0  payload + 108
 *
 * so between them they read a **4-BYTE-STRIDE WINDOW at payload+96..+111**, and the ADDRESS order is
 * not the offset order. **The displacement is the only thing a transcription of this body can get
 * wrong**, and the three ways to get it wrong are the other three bodies - so the case's job is to make
 * `+96`, `+104` and `+108` DISAGREE with `+100` while the answer stays checkable.
 *
 * TWO AXES AND THE NULL ROW:
 *
 *   `val`  the word at payload+100 - 0x00000000, 0x00000001, 0x7FFFFFFF, 0xFFFFFFFF
 *   `nb`   the three NEIGHBOUR offsets (+96, +104, +108). At `nb = 0` they hold three DISTINCT
 *          non-zero words (0x11111111 / 0x22222222 / 0x33333333), so a wrong displacement answers a
 *          value no row's `v` can produce. At `nb = 1` they are all ZERO - and then a wrong
 *          displacement answers **0, which is exactly the NULL ARM's answer**, so this axis is the
 *          (BBBBBB) coincidence in a new place: on those rows a wrong offset is indistinguishable from
 *          a null payload unless `val` itself is non-zero. Both halves are needed.
 *   `nul`  whether the handle's payload pointer is null. The payload is planted anyway, so the case
 *          shows the body never looked at it.
 *
 * 4 x 2 x 2 = 16 cells over 31 ordinals (`TLS_CASE_KINDS` is 65, so `2 048 / 65 = 31`), one cell
 * getting a single row and the other fifteen two.
 * ============================================================================================= */
#define TLS_CASE_CAM_PAY    (TLS_CASE_SCRATCH + 0x4D000u)  /* the payload: the window starts at +96 */
#define TLS_CASE_CAM_H      (TLS_CASE_SCRATCH + 0x4D100u)  /* the handle: +4 is the payload pointer */
#define TLS_CASE_CAM_OFF    100u                           /* THIS body's displacement              */
#define TLS_CASE_CAM_N0     0x11111111u                    /* payload + 96  - fn_80477FDC's field   */
#define TLS_CASE_CAM_N1     0x22222222u                    /* payload + 104 - fn_80477FF8's field   */
#define TLS_CASE_CAM_N2     0x33333333u                    /* payload + 108 - fn_80477FC0's field   */

static const unsigned int tls_case_cam_v[4] = {
    0x00000000u, 0x00000001u, 0x7FFFFFFFu, 0xFFFFFFFFu,
};

static unsigned int tls_case_cam_row(unsigned int index) {
    return (index / (unsigned int)TLS_CASE_KINDS) % 4u;
}
static unsigned int tls_case_cam_val(unsigned int index) {
    return tls_case_cam_v[tls_case_cam_row(index)];
}
static unsigned int tls_case_cam_nb(unsigned int index) {
    return ((index / (unsigned int)TLS_CASE_KINDS) / 4u) % 2u;
}
static unsigned int tls_case_cam_nul(unsigned int index) {
    return ((index / (unsigned int)TLS_CASE_KINDS) / 8u) % 2u;
}
static unsigned int tls_case_cam_ptr(unsigned int index) {
    return tls_case_cam_nul(index) ? 0u : TLS_CASE_CAM_PAY;
}
/* the three neighbour words: the SAME value on the `nb = 1` rows, so they cannot separate anything */
static unsigned int tls_case_cam_neighbour(unsigned int index, unsigned int k) {
    if (tls_case_cam_nb(index))
        return 0u;
    return k == 0u ? TLS_CASE_CAM_N0 : (k == 1u ? TLS_CASE_CAM_N1 : TLS_CASE_CAM_N2);
}

/* =============================================================================================
 * 5c.46 AP-GU: THE SAME WINDOW, A DIFFERENT ONE OF ITS FOUR WORDS.
 *
 * The family's four bodies read `payload+96`, `+100`, `+104` and `+108`, so **the same case block can
 * drive any of them**: `tls_case_cam2_at(index, off)` says what to plant at a given offset when the
 * body under test reads `+108` - the `v` axis goes to `+108` and the three neighbours to the other
 * three. The REPORT is then literally kind 64's, with `v=` naming the word the body must return and
 * `n0=`/`n1=`/`n2=` the three it must not.
 *
 * **THAT IS NOT A SHARED KIND.** The two kinds have their own cells and their own answers; what is
 * shared is the BLOCK, because the four fields are 4 bytes apart in one object. AP-GS's refusal of "one
 * kind for all four bodies" stands: a single kind cannot compare four different answers.
 * ============================================================================================= */
static unsigned int tls_case_cam2_at(unsigned int index, unsigned int off) {
    switch (off) {
    case 108u: return tls_case_cam_val(index);          /* THIS body's field */
    case 96u:  return tls_case_cam_neighbour(index, 0u);
    case 100u: return tls_case_cam_neighbour(index, 1u);
    default:   return tls_case_cam_neighbour(index, 2u);   /* 104 */
    }
}

/* AP-GV: THE SAME WINDOW, PARAMETERISED BY WHICH BODY IS UNDER TEST. `body` is the displacement the
 * body reads; `off` is the offset being planted. The body's own offset gets the `v` axis and the other
 * three get `n0`/`n1`/`n2` IN ASCENDING OFFSET ORDER, so `report` can print them in one fixed order no
 * matter which member the kind drives. The two helpers kinds 64 and 65 already use are left alone:
 * rewriting a landed kind to share a newer helper is churn, not proof. */
static unsigned int tls_case_cam_win(unsigned int index, unsigned int body, unsigned int off) {
    static const unsigned int W[4] = { 96u, 100u, 104u, 108u };
    unsigned int j, nb = 0u;
    if (off == body)
        return tls_case_cam_val(index);
    for (j = 0; j < 4u; ++j)
        if (W[j] != body && W[j] < off) ++nb;
    return tls_case_cam_neighbour(index, nb);
}


/* =============================================================================================
 * 5c.46 AP-GW (BATCH 47): `fn_80615700` - SIX CONSECUTIVE FLOAT STORES INTO ONE 24-BYTE WINDOW.
 *
 * The body is `stfs f1,16(r3)` .. `stfs f6,36(r3)` and a `blr`: six 4-byte stores at `obj+0x10`,
 * `+0x14`, `+0x18`, `+0x1C`, `+0x20`, `+0x24`, in that order, and NOTHING ELSE - no load, no branch,
 * no callee, no return value (r3 comes back unread). **So the answer is SIX WORDS**, which is a new
 * shape for the layer: the compared fields are the six words the body wrote, the word BELOW the
 * window (`lo=`) and the word ABOVE it (`hi=`), and the six `a=..f=` fields are the ARGUMENTS the
 * two drivers passed - printed so a third reading can recompute every stored word without sharing
 * this table.
 *
 * TWO AXES AND THE ANSWER CENSUS:
 *
 *   `row`  WHICH SIX VALUES. Five cells, and each one is a different class of blindness:
 *          0  DISTINCT ordinary floats - every transposition and every byte-order error is visible.
 *          1  SPECIALS - +0.0, -0.0, +INF, -INF, a qNaN WITH A PAYLOAD, and the smallest denormal.
 *             This is the cell that separates `stfs`'s BIT COPY from any arithmetic: -0.0 must stay
 *             0x80000000, and a body that touched the FPU answers `0x00000000` for it (x86's
 *             `-0.0 + 0.0`). **It is also the only NaN the case may carry** - see (FFFFFF): the
 *             oracle's FPR is a C `double`, so a SIGNALLING NaN is quieted by ITS OWN conversion
 *             and planting one would compare the model with the body.
 *          2  PAIRS EQUAL - a==b, c==d, e==f. A swap INSIDE a pair is invisible here; the census
 *             counts those rows, because they are the only rows that cannot witness (2).
 *          3  TRIPLES EQUAL - (a,b,c) == (d,e,f). A swap of the two TRIPLES is invisible here, and
 *             that is the single likeliest transcription error in a body whose six arguments are
 *             two triples.
 *          4  ALL SIX ZERO - the row on which EVERY value-level error coincides (a transposition, a
 *             permutation, a host-endian store), and, at `sd = 1`, the row on which a DROPPED store
 *             is invisible too. It is in the table for that reason and not for coverage.
 *   `sd`   WHAT THE SIX SLOTS HOLD BEFORE THE CALL - the seed, and therefore the witness for a
 *          dropped or misplaced store. `sd = 0`: 0x5A5A5A5A in all six slots and 0xA5A5A5A5 /
 *          0x3C3C3C3C in the two boundary words (no argument equals either, so a store that never
 *          happened is ALWAYS a differing word). `sd = 1`: ZERO everywhere - the coincidence row,
 *          where a dropped store of a 0x00000000 argument leaves the very same word behind.
 *
 * 5 x 2 = 10 cells over the ordinals kind 68 gets (`2 048 / 69 = 29`), i.e. 3 rows per cell except
 * the last, which gets 2. Nothing is hand-counted: both formulas divide by `TLS_CASE_KINDS`.
 * ============================================================================================= */
#define TLS_CASE_GXL_OBJ    (TLS_CASE_SCRATCH + 0x4E000u)  /* +0x10..+0x27 is the window        */
#define TLS_CASE_GXL_LO     (TLS_CASE_GXL_OBJ + 0x0Cu)     /* the word BELOW the window         */
#define TLS_CASE_GXL_HI     (TLS_CASE_GXL_OBJ + 0x28u)     /* the word ABOVE the window         */
#define TLS_CASE_GXL_OFF    0x10u                          /* the window's first displacement   */
#define TLS_CASE_GXL_SEED   0x5A5A5A5Au                   /* the six slots' seed, `sd = 0`     */
#define TLS_CASE_GXL_LOSEED 0xA5A5A5A5u                   /* the `lo` word's seed, `sd = 0`    */
#define TLS_CASE_GXL_HISEED 0x3C3C3C3Cu                   /* the `hi` word's seed, `sd = 0`    */

static const unsigned int tls_case_gxl_arg[5][6] = {
    /* 0: six DISTINCT ordinary floats. 20.0 / 50.0 / 0.2 / 100.0 / -0.5 / 10.0 */
    { 0x41A00000u, 0x42480000u, 0x3D4CCCCDu, 0x42C80000u, 0xBF000000u, 0x41200000u },
    /* 1: SIX DIFFERENT SPECIALS - +0.0, -0.0, +INF, -INF, qNaN payload 1, the smallest denormal */
    { 0x00000000u, 0x80000000u, 0x7F800000u, 0xFF800000u, 0x7FC00001u, 0x01010101u },
    /* 2: PAIRS EQUAL - a==b (2.0), c==d (3.0), e==f (-4.0) */
    { 0x40000000u, 0x40000000u, 0x40400000u, 0x40400000u, 0xC0800000u, 0xC0800000u },
    /* 3: TRIPLES EQUAL - (a,b,c) == (d,e,f) == (1.0, 2.0, 3.0) */
    { 0x3F800000u, 0x40000000u, 0x40400000u, 0x3F800000u, 0x40000000u, 0x40400000u },
    /* 4: ALL SIX ZERO - every value-level error coincides here */
    { 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u },
};

static unsigned int tls_case_gxl_row(unsigned int index) {
    return (index / (unsigned int)TLS_CASE_KINDS) % 5u;
}
static unsigned int tls_case_gxl_sd(unsigned int index) {
    return ((index / (unsigned int)TLS_CASE_KINDS) / 5u) % 2u;
}
/* the k-th of the six ARGUMENTS (k = 0..5), i.e. the word `f(k+1)` receives */
static unsigned int tls_case_gxl_word(unsigned int index, unsigned int k) {
    return tls_case_gxl_arg[tls_case_gxl_row(index)][k < 6u ? k : 5u];
}
/* what the case plants in the six slots BEFORE the call - the dropped-store witness */
static unsigned int tls_case_gxl_seed(unsigned int index) {
    return tls_case_gxl_sd(index) ? 0u : TLS_CASE_GXL_SEED;
}
/* ... and in the two boundary words, which the six 4-byte stores must not reach */
static unsigned int tls_case_gxl_lo_seed(unsigned int index) {
    return tls_case_gxl_sd(index) ? 0u : TLS_CASE_GXL_LOSEED;
}
static unsigned int tls_case_gxl_hi_seed(unsigned int index) {
    return tls_case_gxl_sd(index) ? 0u : TLS_CASE_GXL_HISEED;
}


/* =============================================================================================
 * 5c.46 AP-GX (BATCH 48): `fn_80478198` - TWO LEVELS, TWO DISPLACEMENTS, AND TWO DECOYS.
 *
 * The body pushes TWICE: `handle+4` -> payload, `payload+0x54` -> a pointer, `that+0x2C` -> the
 * answer. **The first displacement is LARGER than the second**, so the pair cannot be guessed from
 * an "ascending with depth" rule - and the only errors this body can have are about which number
 * goes at which level:
 *
 *   (1) the SECOND load at `+0x54` (the same displacement as the first) -> answers the word at
 *       `inner+0x54`, which is the case's `d=` decoy;
 *   (2) the two displacements SWAPPED -> reads `payload+0x2C` and then `that+0x54`;
 *   (3) the second DEREFERENCE dropped -> returns the pointer at `payload+0x54`.
 *
 * The first two are why the case plants a VALID GUEST POINTER at `payload+0x2C` (the `INNER2`
 * object): a decoy of 0x11111111 would make the swap DEREFERENCE AN UNMAPPED ADDRESS and fault the
 * probe, so the mutation would be unmeasurable rather than wrong - the refusal AP-GU recorded for a
 * dropped guard, arriving here through the case instead of the mutation.
 *
 * THREE AXES:
 *   `v`    the answer word at `INNER+0x2C`: 0x00000000, 0x00000001, 0x7FFFFFFF, 0xFFFFFFFF.
 *   `dec`  the decoy at `INNER+0x54` (what the same-displacement-twice body answers): 0x11111111 on
 *          the `dec = 0` half, ZERO on the `dec = 1` half - and ZERO is the coincidence, because a
 *          `v = 0` row then makes the two answers the same word.
 *   `nul`  whether the HANDLE's payload pointer is null (the guard), which is the only branch.
 *
 * 4 x 2 x 2 = 16 cells over the 29 ordinals kind 69 gets (`2 048 / 70`), all of them from the
 * constant: nothing here is hand-counted.
 * ============================================================================================= */
#define TLS_CASE_CPTR_H   (TLS_CASE_SCRATCH + 0x4F000u)  /* the handle: +4 is the payload pointer  */
#define TLS_CASE_CPTR_P   (TLS_CASE_SCRATCH + 0x4F100u)  /* the payload: +0x54 = INNER, +0x2C = I2 */
#define TLS_CASE_CPTR_I   (TLS_CASE_SCRATCH + 0x4F200u)  /* INNER:   +0x2C is the ANSWER, +0x54 dec */
#define TLS_CASE_CPTR_I2  (TLS_CASE_SCRATCH + 0x4F300u)  /* INNER2:  what a SWAPPED pair reaches   */
#define TLS_CASE_CPTR_D1  0x11111111u                    /* INNER  + 0x54 - the same-displacement decoy */
#define TLS_CASE_CPTR_D2  0x22222222u                    /* INNER2 + 0x54 - what a SWAPPED pair answers */
#define TLS_CASE_CPTR_D3  0x33333333u                    /* INNER2 + 0x2C - both displacements at +0x2C */
#define TLS_CASE_CPTR_D4  0x44444444u                    /* INNER  + 0x28 - the extent word below      */

static const unsigned int tls_case_cptr_vtab[4] = {
    0x00000000u, 0x00000001u, 0x7FFFFFFFu, 0xFFFFFFFFu,
};

static unsigned int tls_case_cptr_row(unsigned int index) {
    return (index / (unsigned int)TLS_CASE_KINDS) % 4u;
}
static unsigned int tls_case_cptr_dec(unsigned int index) {
    return ((index / (unsigned int)TLS_CASE_KINDS) / 4u) % 2u;
}
static unsigned int tls_case_cptr_nul(unsigned int index) {
    return ((index / (unsigned int)TLS_CASE_KINDS) / 8u) % 2u;
}
static unsigned int tls_case_cptr_v(unsigned int index) {
    return tls_case_cptr_vtab[tls_case_cptr_row(index)];
}
static unsigned int tls_case_cptr_payload(unsigned int index) {
    return tls_case_cptr_nul(index) ? 0u : TLS_CASE_CPTR_P;
}
/* the decoy at INNER+0x54: the word a body that read +0x54 at BOTH levels would answer */
static unsigned int tls_case_cptr_decoy(unsigned int index) {
    return tls_case_cptr_dec(index) ? 0u : TLS_CASE_CPTR_D1;
}


/* =============================================================================================
 * 5c.46 AP-GY: `GXInitLightDistAttn` (retail 0x80615D20) - THE BLOCK AND THE LATTICE.
 *
 * The body rewrites TWO words of the GX state block and returns nothing:
 *
 *     r4 = *(u32 *)0x80888718 ;                    // `lwz r4, __GXData` - the .sda21 pointer
 *     *(u32 *)(r4 + 0x254) = (w & ~0x70) | ((sel & 7) << 4) ;   // `rlwimi r0,r3,4,25,27`
 *     *(u32 *)(r4 + 0x5FC) |= 0x01000000 ;         // `oris r0, r0, 0x100`
 *     *(u32 *)(r4 + 0x5FC) |= 0x00000004 ;         // `ori  r0, r0, 0x4`
 *
 * **THE FIELD IS THE ARGUMENT'S LOW THREE BITS**, and getting that wrong is the batch: PPC bit
 * numbers are MSB-first, so the mask 25..27 is value mask 0x70, and a LEFT rotate by 4 fills value
 * bits 6,5,4 from value bits 2,1,0. The two readings that caught the first version's
 * `(sel & 0x700) >> 4` are the oracle's `rotl32(sel,4) & 0x70` and the retail's own callers
 * (`build/a24_callers_r3.py`: 67 of 67 literals are 0 or 1, none outside 0..7).
 *
 * So the case owns THREE things:
 *
 *   (1) THE POINTER WORD `__GXData` at the image's own `.sda21` address 0x80888718, pointed at the
 *       case's block - the same handoff AP-GN's kind 58 makes, and the reason the body's two `stw`
 *       land in case memory instead of the image's `.bss`.
 *   (2) TWO SEED WORDS, one per field, and each seed axis is load-bearing in a DIFFERENT way:
 *         `s1 = 0x00000000` - an insert and an OR agree here on EVERY pattern, so this half is the
 *             coincidence of the insert/OR pair (the census counts exactly those rows);
 *         `s1 = 0xA5A5A5A5` - the field is ALREADY SET (bits 25..27 = 0x20) and every other bit is
 *             set too, so an OR that fails to clear, or a body that CLOBBERS the word, cannot hide;
 *         `s2 = 0x00000000` - the second field's coincidence: `0 | 0x01000004` is also what a body
 *             that ASSIGNED the constant would write;
 *         `s2 = 0xA5A5A5A5` - **and this one holds BOTH bits already**, so the correct answer is the
 *             seed unchanged and every OR-only error is invisible here - which is why the `s2` axis
 *             has two coincidences in it, each of them the blind half of a DIFFERENT mutation.
 *   (3) THE ARGUMENT, seven patterns chosen so that the two wrong folds of the rotate are separated
 *       on the same NUMBER of patterns but on DIFFERENT ones, and so that each of the field's three
 *       bits is exercised ALONE:
 *
 *        idx  argument    Fc  P   M   what the pattern is FOR
 *         0  00000000      0   0   0  the coincidence: every reading answers 0
 *         1  00000001      1   0   0  the field's LOW bit alone    (word bit 4, 0x10)
 *         2  00000002      2   0   0  the field's MIDDLE bit alone (0x20)
 *         3  00000004      4   0   0  the field's HIGH bit alone   (0x40)
 *         4  00000007      7   0   0  all three - the widest field, and the AP-GN seed restore when
 *                                   `s1 = 0xA5A5A5A5`
 *         5  00000100      0   1   0  **the "PPC 21..23" reading (the brief's) answers 1 here**
 *         6  00000010      0   0   1  **the mask's bits taken from the argument unmoved answers 1**
 *
 *       where `Fc = arg & 7` is the CORRECT source field, `P = (arg >> 8) & 7` is the fold this
 *       batch's brief carried (the argument's value bits 8..10 = PPC bits 21..23), and
 *       `M = (arg >> 4) & 7` is "the mask's numbers used as source positions" (PPC 25..27).
 *       Pattern 4 with `s1 = 0xA5A5A5A5` is the insert's own coincidence: the field it writes is
 *       exactly the field that was there, so the correct answer is the seed unchanged - and the OR
 *       mutation is blind on it, which is why it is a named cell.
 *
 * 7 x 2 x 2 = 28 cells, which is EXACTLY the ordinal count kind 70 gets once `TLS_CASE_KINDS` is 71
 * (`2 048 / 71` leaves 28 for every kind from 18 up), all of them from the constant: nothing here is
 * hand-counted.
 * ============================================================================================= */
#define TLS_CASE_GXD_OBJ   (TLS_CASE_SCRATCH + 0x50000u)  /* the fake __GXData block, 0x608 used */
#define TLS_CASE_GXD_PTR   0x80888718u                    /* `__GXData` itself (.sda21), as AP-GN */
#define TLS_CASE_GXD_OFF1  0x254u                         /* the inserted field's word           */
#define TLS_CASE_GXD_OFF2  0x5FCu                         /* the OR'd bits' word                 */
#define TLS_CASE_GXD_S1_1  0xA5A5A5A5u                    /* seed 1: field SET, every other bit SET */
#define TLS_CASE_GXD_S2_1  0xA5A5A5A5u                    /* seed 2: BOTH OR'd bits ALREADY SET  */
#define TLS_CASE_GXD_OR    0x01000004u                    /* the two constants, as one word      */
#define TLS_CASE_GXD_PATS  7u
#define TLS_CASE_GXD_POIS1 0xB1B10000u                    /* the poison around +0x254            */
#define TLS_CASE_GXD_POIS2 0xB2B20000u                    /* the poison around +0x5FC            */

static const unsigned int tls_case_gxd_pat[TLS_CASE_GXD_PATS] = {
    0x00000000u,   /* everything zero - the coincidence                      */
    0x00000001u,   /* the field's LOW bit    (word bit 4, 0x10)              */
    0x00000002u,   /* the field's MIDDLE bit (0x20)                          */
    0x00000004u,   /* the field's HIGH bit   (0x40)                          */
    0x00000007u,   /* all three                                              */
    0x00000100u,   /* the "PPC 21..23" fold reads THIS as the field          */
    0x00000010u,   /* the mask's bits read from the argument read THIS       */
};

static unsigned int tls_case_gxd_row(unsigned int index) {
    return (index / (unsigned int)TLS_CASE_KINDS) % TLS_CASE_GXD_PATS;
}
static unsigned int tls_case_gxd_arg(unsigned int index) {
    return tls_case_gxd_pat[tls_case_gxd_row(index)];
}
static unsigned int tls_case_gxd_s1sel(unsigned int index) {
    return ((index / (unsigned int)TLS_CASE_KINDS) / TLS_CASE_GXD_PATS) % 2u;
}
static unsigned int tls_case_gxd_s2sel(unsigned int index) {
    return ((index / (unsigned int)TLS_CASE_KINDS) / (TLS_CASE_GXD_PATS * 2u)) % 2u;
}
static unsigned int tls_case_gxd_s1(unsigned int index) {
    return tls_case_gxd_s1sel(index) ? TLS_CASE_GXD_S1_1 : 0u;
}
static unsigned int tls_case_gxd_s2(unsigned int index) {
    return tls_case_gxd_s2sel(index) ? TLS_CASE_GXD_S2_1 : 0u;
}
/* The three readings of the 3-bit field, as VALUES 0..7. `tls_case_gxd_fc` is the retail's; the
 * other two exist so the census and the mutation suite can name a wrong fold instead of describing it
 * twice with different words. */
static unsigned int tls_case_gxd_fc(unsigned int arg) { return arg & 7u; }            /* CORRECT     */
static unsigned int tls_case_gxd_fp(unsigned int arg) { return (arg >> 8) & 7u; }    /* PPC 21..23  */
static unsigned int tls_case_gxd_fm(unsigned int arg) { return (arg >> 4) & 7u; }    /* PPC 25..27  */

/* =============================================================================================
 * 5c.46 AP-GZ: `fn_806159A0` (retail 0x806159A0) - THE BLOCK AND THE LATTICE.
 *
 * The body stores `-f1`, `-f2`, `-f3` at `obj+0x34`, `+0x38`, `+0x3C`. `fneg` is a SIGN-BIT
 * operation, and `build/a25_neg.c` MEASURED that this host's `-a` is the same operation for every
 * input shape (including an sNaN), while `0.0f - a` is NOT: it answers +0.0 for +0.0 and leaves a
 * qNaN's sign alone. So the case owns:
 *
 *   (1) THE OBJECT at `TLS_CASE_GXN_OBJ`, with the 12-byte window at `+0x34..+0x3F`, EIGHT poison
 *       words below it (`+0x14..+0x30`) and EIGHT above (`+0x40..+0x5C`) - so the report's `lo=`
 *       (`+0x30`) and `hi=` (`+0x40`) are the store extent on BOTH sides, and a widened or moved
 *       store is a differing word rather than an assumption.
 *   (2) THE SEED AXIS, and it is this kind's sharpest idea: `sd = 0` plants **`0x80000000`**, which
 *       is `-0.0f` - **a word that IS the correct answer for an argument of `+0.0`**. So the
 *       all-zero pattern with `sd = 0` is the one row on which a DROPPED store is invisible, and the
 *       census names it. `sd = 1` plants ZERO, the ordinary coincidence.
 *   (3) THE ARGUMENT PATTERNS, five of them, and the specials cell is ordered so that ONE row
 *       separates BOTH wrong arithmetic readings: `+0.0` in slot 0 (where `fneg` gives `0x80000000`
 *       and `0 - a` gives `0x00000000`) and `-0.0` in slot 2 (where `fabs` and `fneg` agree, and
 *       nowhere else does).
 *
 *        idx  a           b           c           what the pattern is FOR
 *         0  1.0         2.0         3.0          three DISTINCT ordinary floats
 *         1  +0.0        qNaN(1)     -0.0         the specials: the two readings above, separated
 *         2  1.0         1.0         2.0          a == b (the FIRST-TWO swap is blind here)
 *         3  3.14159...  3.14159...  3.14159...   all three equal (every permutation is blind)
 *         4  +0.0        +0.0        +0.0         all zero - and with `sd = 0` the seed IS the answer
 *
 * **AN sNaN IS NOT IN THE TABLE**, and the reason is the INSTRUMENT rather than the body: the port's
 * `-a` would flip it correctly (MEASURED, `0x7F800001` -> `0xFF800001`), but the ORACLE's model puts
 * the argument through a double and back, and that conversion quietens it (`0x7FC00001`, MEASURED in
 * the same run) - so an sNaN row would compare the model's conversion with the body's store. That is
 * AP-GW's (FFFFFF), re-measured for a body that COMPUTES rather than copies.
 *
 * 5 x 2 = 10 cells over the ordinals kind 71 gets (`2 048 / 72 = 28`), so cells are visited 2 or 3
 * times. Nothing is hand-counted: both formulas divide by `TLS_CASE_KINDS`.
 * ============================================================================================= */
#define TLS_CASE_GXN_OBJ    (TLS_CASE_SCRATCH + 0x51000u)  /* +0x34..+0x3F is the window        */
#define TLS_CASE_GXN_OFF    0x34u                          /* the window's first displacement   */
#define TLS_CASE_GXN_LO     (TLS_CASE_GXN_OBJ + 0x30u)     /* the word BELOW the window         */
#define TLS_CASE_GXN_HI     (TLS_CASE_GXN_OBJ + 0x40u)     /* the word ABOVE the window         */
#define TLS_CASE_GXN_POIS1  0xC3C30000u                    /* the poison below (8 words)        */
#define TLS_CASE_GXN_POIS2  0x3D3D0000u                    /* the poison above (8 words)        */
#define TLS_CASE_GXN_SEED   0x80000000u                    /* `sd = 0`: -0.0f, WHICH IS AN ANSWER */
#define TLS_CASE_GXN_PATS   5u

static const unsigned int tls_case_gxn_arg[5][3] = {
    /* 0: three DISTINCT ordinary floats - 1.0, 2.0, 3.0 */
    { 0x3F800000u, 0x40000000u, 0x40400000u },
    /* 1: THE SPECIALS - +0.0 (fneg vs `0 - a`), a qNaN with payload 1, -0.0 (fabs vs fneg) */
    { 0x00000000u, 0x7FC00001u, 0x80000000u },
    /* 2: a == b - the FIRST-TWO swap is blind here, and only here */
    { 0x3F800000u, 0x3F800000u, 0x40000000u },
    /* 3: all three equal - every permutation is blind */
    { 0x40490FDBu, 0x40490FDBu, 0x40490FDBu },
    /* 4: all three +0.0 - with sd = 0 the seed is the answer, so a DROPPED store hides here */
    { 0x00000000u, 0x00000000u, 0x00000000u },
};

static unsigned int tls_case_gxn_row(unsigned int index) {
    return (index / (unsigned int)TLS_CASE_KINDS) % TLS_CASE_GXN_PATS;
}
static unsigned int tls_case_gxn_sd(unsigned int index) {
    return ((index / (unsigned int)TLS_CASE_KINDS) / TLS_CASE_GXN_PATS) % 2u;
}
/* the k-th of the three ARGUMENTS (k = 0..2), i.e. the word `f(k+1)` receives */
static unsigned int tls_case_gxn_word(unsigned int index, unsigned int k) {
    return tls_case_gxn_arg[tls_case_gxn_row(index)][k < 3u ? k : 2u];
}
/* what the case plants in the three slots BEFORE the call - `sd = 0` plants -0.0f, an ANSWER */
static unsigned int tls_case_gxn_seed(unsigned int index) {
    return tls_case_gxn_sd(index) ? 0u : TLS_CASE_GXN_SEED;
}
/* the two boundary words, which the three 4-byte stores must not reach */
static unsigned int tls_case_gxn_lo_seed(unsigned int index) {
    return tls_case_gxn_sd(index) ? 0u : (TLS_CASE_GXN_POIS1 | 7u);
}
static unsigned int tls_case_gxn_hi_seed(unsigned int index) {
    return tls_case_gxn_sd(index) ? 0u : TLS_CASE_GXN_POIS2;
}

/* =============================================================================================
 * 5c.46 AP-HA: `GXSetCurrentMtx` (retail 0x80618400) - THE BLOCK AND THE LATTICE.
 *
 * The body inserts the argument's LOW SIX BITS into `__GXData+0x80` (`rlwimi r0,r3,0,26,31`: mask
 * PPC 26..31 = 0x3F and SH = 0, so `rotr(mask, 0) == mask`) and then ORs `0x04000000` into
 * `__GXData+0x5FC` (`oris r0,r0,0x400`). Both fields are at the SAME displacements as AP-GY's body's
 * two fields, which is why the case can reuse that block's shape - and why the two kinds can be told
 * apart by their words alone: the masks are 6-bit vs 3-bit and the constants are bit 26 vs bits 24/2.
 *
 * So the case owns THREE things:
 *
 *   (1) THE POINTER WORD `__GXData` at the image's own `.sda21` address 0x80888718, pointed at the
 *       case's block - the same handoff AP-GN's kind 58, AP-GY's kind 70 and AP-GZ's kind 71 make.
 *   (2) TWO SEED WORDS, one per field, and each seed axis is the blind half of a DIFFERENT mutation:
 *         `s1 = 0x00000000` - an insert and an OR are the SAME function on this half (with nothing in
 *             the word there is nothing for the OR to fail to clear);
 *         `s1 = 0xA5A5A5A0` - every bit OUTSIDE the six-bit field is set and the field itself is
 *             **EXACTLY 0x20, i.e. pattern 5's bit**, so `(pattern 5, s1 = this)` is the insert's
 *             NO-OP cell: the word is written back to what it already held, which is a named
 *             coincidence (the same design AP-GY's lattice has) and NOT an oversight. Off pattern 5
 *             this seed witnesses both the CLEARING (bits 0..5 that the argument does not set are
 *             cleared) and the PRESERVATION (every bit above 5 survives) at once;
 *         `s2 = 0x00000000` - the second field's coincidence: `0 | 0x04000000` is also what an
 *             ASSIGNMENT writes;
 *         `s2 = 0xA5A5A5A5` - **it holds BOTH candidate bits already** (bit 26 for `oris 0x400`, bit
 *             10 for a mis-shifted `ori 0x400`), so the correct answer is the seed unchanged and a
 *             dropped 16-bit shift is invisible there - the same coincidence AP-GY's `s2` axis has,
 *             one constant apart.
 *   (3) THE ARGUMENT, seven patterns. **THE RETAIL NEVER PASSES A NONZERO FIELD** - all 35 `bl` sites
 *       pass `li r3, 0` - so the lattice is the ONLY place the six-bit field is ever exercised, and it
 *       must carry each bit ALONE (or the field is indistinguishable from a constant 0):
 *
 *        idx  argument   what the pattern is FOR
 *         0  00000001     field bit 0 alone
 *         1  00000002     field bit 1 alone
 *         2  00000004     field bit 2 alone
 *         3  00000008     field bit 3 alone
 *         4  00000010     field bit 4 alone
 *         5  00000020     field bit 5 alone - the TOP of the six-bit field
 *         6  00000040     ONE BIT ABOVE THE FIELD: the mask's EXTENT witness
 *
 *       Pattern 6 is the batch's SH = 0 answer to (HHHHHH): the two wrong FOLDS that AP-GY had to
 *       measure are the identity here (both subtract SH from the destination's bit numbers, and SH is
 *       0), so the only field error left with an observable is WIDTH - a five-bit mask loses bit 5 of
 *       the seed (witnessed by pattern 5), a seven-bit mask reaches bit 6 (witnessed by pattern 6,
 *       where the correct answer keeps the seed's bit 6 and writes nothing).
 *
 * 7 x 2 x 2 = 28 cells, which is EXACTLY the ordinal count kind 72 gets once `TLS_CASE_KINDS` is 73
 * (`2 048 / 73` leaves 28 for every kind from 4 up), all of them from the constant.
 * ============================================================================================= */
#define TLS_CASE_GXC_OBJ   (TLS_CASE_SCRATCH + 0x52000u)  /* the fake __GXData block, 0x608 used */
#define TLS_CASE_GXC_PTR   0x80888718u                    /* `__GXData` itself (.sda21), as AP-GN */
#define TLS_CASE_GXC_OFF1  0x80u                          /* the 6-bit field's word             */
#define TLS_CASE_GXC_OFF2  0x5FCu                         /* the OR'd bit's word                */
#define TLS_CASE_GXC_S1_1  0xA5A5A5A0u                    /* seed 1: every bit but the field set, and
                                                           * the field is EXACTLY 0x20 = pattern 5, so
                                                           * that cell is the insert's NO-OP          */
#define TLS_CASE_GXC_S2_1  0xA5A5A5A5u                    /* seed 2: BOTH candidate bits ALREADY SET */
#define TLS_CASE_GXC_OR    0x04000000u                    /* `oris 0x400` = value bit 26         */
#define TLS_CASE_GXC_MASK  0x0000003Fu                    /* PPC 26..31, the six-bit field       */
#define TLS_CASE_GXC_PATS  7u
#define TLS_CASE_GXC_POIS1 0xC1C10000u                    /* the poison run around +0x80         */
#define TLS_CASE_GXC_POIS2 0xC2C20000u                    /* the poison run around +0x5FC        */

static const unsigned int tls_case_gxc_pat[TLS_CASE_GXC_PATS] = {
    0x00000001u,   /* field bit 0 alone                                     */
    0x00000002u,   /* field bit 1 alone                                     */
    0x00000004u,   /* field bit 2 alone                                     */
    0x00000008u,   /* field bit 3 alone                                     */
    0x00000010u,   /* field bit 4 alone                                     */
    0x00000020u,   /* field bit 5 alone - the TOP of the field              */
    0x00000040u,   /* ONE BIT ABOVE the field: the mask's EXTENT witness     */
};

static unsigned int tls_case_gxc_row(unsigned int index) {
    return (index / (unsigned int)TLS_CASE_KINDS) % TLS_CASE_GXC_PATS;
}
static unsigned int tls_case_gxc_arg(unsigned int index) {
    return tls_case_gxc_pat[tls_case_gxc_row(index)];
}
static unsigned int tls_case_gxc_s1sel(unsigned int index) {
    return ((index / (unsigned int)TLS_CASE_KINDS) / TLS_CASE_GXC_PATS) % 2u;
}
static unsigned int tls_case_gxc_s2sel(unsigned int index) {
    return ((index / (unsigned int)TLS_CASE_KINDS) / (TLS_CASE_GXC_PATS * 2u)) % 2u;
}
static unsigned int tls_case_gxc_s1(unsigned int index) {
    return tls_case_gxc_s1sel(index) ? TLS_CASE_GXC_S1_1 : 0u;
}
static unsigned int tls_case_gxc_s2(unsigned int index) {
    return tls_case_gxc_s2sel(index) ? TLS_CASE_GXC_S2_1 : 0u;
}

/* =============================================================================================
 * 5c.46 AP-HB (BATCH 52): kind 73 - `GXSetTexCoordScaleManually` (retail **0x80617200**, 32 B,
 * 8 instructions, `src/GXTexture.c:1088`).
 *
 * THE BODY: `lwz r4, __GXData` / `lwz r0, 0x254(r4)` / `rlwimi r0, r3, 16, 13, 15` / `stw` /
 * `lwz r0, 0x5fc(r4)` / **`ori r0, r0, 0x6`** (ONE `ori`, NO `oris`) / `stw` / `blr`, i.e.
 *
 *     w(+0x254) = (w & ~0x00070000) | ((arg & 0x7) << 16)
 *     w(+0x5FC) = w | 0x00000006
 *
 * THE DERIVATION, and it is the same one AP-GY's and AP-HA's batches established: the mask's numbers
 * are PPC (MSB-first), so `13..15` is value bits 18..16 = **0x00070000**; the SOURCE mask is that
 * mask ROTATED BACK by SH = 16, `rotr32(0x70000, 16)` = **0x00000007**; and the shift derived from
 * the two masks' lowest set bits is **16**. `build/a27_third.py` re-derives all three from the retail
 * text and asserts them.
 *
 * **(HHHHHH) AT SH = 16: TWO DERIVED REFUSALS, NOT TWO MEASUREMENTS.** Both of AP-GY's wrong folds
 * are built by moving the destination's bit numbers by SH. Here 2*SH = 32 = 0 (mod 32), so
 * `13..15 + 16` and `13..15 - 16` are BOTH `29..31` - the subtraction fold IS the correct function -
 * and `rotl(x, 16) == rotr(x, 16)` for every word, so reversing the rotation is also the correct
 * function. A mutation for either is a difference with NO OBSERVABLE; the census ASSERTS both are
 * blind on 27 of 27 rows and the mutation suite REFUSES them with a derived prediction of 0.
 *
 * **WHAT IS LIVE IS THE ROTATE OMITTED** - `(arg & 0x00070000)` where the body computes
 * `(arg & 0x7) << 16`. It is blind only on `0x00000000` and `0x00000008`, MEASURED (6 of 27 rows),
 * which is exactly the handover's "differs on 7 of the 9 patterns".
 *
 * THE NINE ARGUMENT PATTERNS, and what each is FOR:
 *
 *        idx  argument    what the pattern is FOR
 *         0  00000000    the all-zero cell: the insert writes 0, and BOTH blind mutations need it
 *         1  00000001    source bit 0 alone -> destination bit 16
 *         2  00000002    source bit 1 alone -> destination bit 17, and against seed 1 (whose field
 *                        IS 0x00020000) this is THE INSERT'S NO-OP CELL
 *         3  00000004    source bit 2 alone -> destination bit 18, the TOP of the field
 *         4  00000007    all three source bits: the widest insert this body can perform
 *         5  00000008    ONE BIT ABOVE THE FIELD: writes nothing, and it is the SECOND row on which
 *                        the omitted rotate is invisible (0x8 & 0x70000 == 0)
 *         6  00010000    the MASK'S OWN POSITION one bit LOW: an omitted rotate would write it
 *         7  00070000    the MASK'S OWN VALUE: the omitted rotate's loudest witness (0x70000)
 *         8  00060000    two bits of the mask, one CLEAR - separates "the mask's bits as the source"
 *                        from "the argument's low bits, shifted"
 *
 * THE THREE SEED PAIRS, each carrying a NAMED COINCIDENCE that is the blind half of a DIFFERENT
 * mutation (the AP-GY/AP-HA idiom, one kind later):
 *
 *        seed 0  s1 = 00000000  s2 = 00000000   the plain cell: the field clear, the second word clear
 *        seed 1  s1 = 00020000  s2 = 00060006   s1's field is pattern 2's answer, so pattern 2 leaves
 *                                               the word UNCHANGED (the insert's no-op cell); and
 *                                               s2 ALREADY HOLDS BOTH `ori` bits, so `oris 0x6`
 *                                               instead of `ori 0x6` is invisible on this whole column
 *        seed 2  s1 = A5A5A5A0  s2 = A5A5A5A5   every bit but the field set, and s2's bits 0,1,2 all
 *                                               set - which is the row where the SIBLING body's
 *                                               `ori r3,r3,0x3` (fn_80617130, the very next function
 *                                               in the retail, on the SAME +0x5FC word) agrees with
 *                                               `ori 0x6` and cannot be told from it
 *
 * 9 x 3 = 27 cells, which is EXACTLY the ordinal count kind 73 gets once `TLS_CASE_KINDS` is 74
 * (`2 048 = 74*27 + 50`, so every kind from 50 up gets 27), all of them from the constant.
 * ============================================================================================= */
#define TLS_CASE_GTX_OBJ   (TLS_CASE_SCRATCH + 0x53000u)  /* the fake __GXData block, 0x608 used */
#define TLS_CASE_GTX_PTR   0x80888718u                    /* `__GXData` itself (.sda21), as AP-GN */
#define TLS_CASE_GTX_OFF1  0x254u                         /* the 3-bit field's word              */
#define TLS_CASE_GTX_OFF2  0x5FCu                         /* the `ori`'d bits' word              */
#define TLS_CASE_GTX_MASK  0x00070000u                    /* PPC 13..15, the three-bit field     */
#define TLS_CASE_GTX_SRC   0x00000007u                    /* rotr(0x70000, 16): the source mask  */
#define TLS_CASE_GTX_OR    0x00000006u                    /* ONE `ori` - 0x6, bits 1 and 2       */
#define TLS_CASE_GTX_PATS  9u
#define TLS_CASE_GTX_SEEDS 3u
#define TLS_CASE_GTX_S1_1  0x00020000u                    /* seed 1's s1: pattern 2's own field,
                                                           * so that cell is the insert's no-op  */
#define TLS_CASE_GTX_S2_1  0x00060006u                    /* seed 1's s2: BOTH `ori` bits already
                                                           * set, and a `oris 0x6` would be too  */
#define TLS_CASE_GTX_S1_2  0xA5A5A5A0u                    /* seed 2's s1: every other bit set    */
#define TLS_CASE_GTX_S2_2  0xA5A5A5A5u                    /* seed 2's s2: bits 0,1,2 all set, the
                                                           * sibling `ori 0x3`'s blind half      */
#define TLS_CASE_GTX_POIS1 0xB3B30000u                    /* the poison run around +0x254        */
#define TLS_CASE_GTX_POIS2 0xB4B40000u                    /* the poison run around +0x5FC        */

static const unsigned int tls_case_gtx_pat[TLS_CASE_GTX_PATS] = {
    0x00000000u,   /* the all-zero cell                                             */
    0x00000001u,   /* source bit 0 alone -> destination bit 16                      */
    0x00000002u,   /* source bit 1 alone -> destination bit 17 (seed 1's no-op)      */
    0x00000004u,   /* source bit 2 alone -> destination bit 18, the field's top       */
    0x00000007u,   /* all three source bits: the widest insert                       */
    0x00000008u,   /* ONE BIT ABOVE the field: writes nothing                        */
    0x00010000u,   /* the mask's position ONE BIT LOW                                */
    0x00070000u,   /* the mask's OWN VALUE: the omitted rotate's loudest witness      */
    0x00060000u,   /* two mask bits, one clear                                       */
};

static unsigned int tls_case_gtx_row(unsigned int index) {
    return (index / (unsigned int)TLS_CASE_KINDS) % TLS_CASE_GTX_PATS;
}
static unsigned int tls_case_gtx_arg(unsigned int index) {
    return tls_case_gtx_pat[tls_case_gtx_row(index)];
}
static unsigned int tls_case_gtx_seed(unsigned int index) {
    return ((index / (unsigned int)TLS_CASE_KINDS) / TLS_CASE_GTX_PATS) % TLS_CASE_GTX_SEEDS;
}
static unsigned int tls_case_gtx_s1(unsigned int index) {
    unsigned int s = tls_case_gtx_seed(index);
    return s == 1u ? TLS_CASE_GTX_S1_1 : (s == 2u ? TLS_CASE_GTX_S1_2 : 0u);
}
static unsigned int tls_case_gtx_s2(unsigned int index) {
    unsigned int s = tls_case_gtx_seed(index);
    return s == 1u ? TLS_CASE_GTX_S2_1 : (s == 2u ? TLS_CASE_GTX_S2_2 : 0u);
}

/* Write the operands of case `index` into guest memory through `store`. */static void tls_case_write(unsigned int index, void (*store)(unsigned int addr, unsigned int bits)) {
    unsigned int w[TLS_CASE_WORDS];
    int fn = tls_case_function(index);
    int i;
    tls_case_words(index, w);
    if (fn == TLS_CASE_MEMREALLOC) {
        /* AP-HD: `mem_realloc`. THIS ARM SITS FIRST, ABOVE EVERY RANGE ARM - and above AP-HB's arm,
         * which held that position - for the thirty-fifth time (traps (VV)/(TT)).
         *
         * IT SEEDS THE RECORD AT ITS OWN IMAGE ADDRESS. The body's one absolute base is
         * `lbl_807C709C`, formed as `lis`/`addi` IMMEDIATES - there is no pointer word to plant, so
         * unlike the `__GXData` kinds this arm must write the real record and the two drivers must
         * both read it back from there. That is exactly what AP-GJ's kinds 43/44 do with the same
         * block, which is why the constants are REUSED rather than invented.
         *
         * IT SEEDS THE FLAG TO **0**, so the first call runs the whole initialisation and sets it to
         * 1: the `c` axis is then a real measurement of the lazy guard rather than a planted flag.
         * A post-init record would be a THIRD COPY of the init's semantics (trap (VVV)).
         *
         * IT POISONS the 12-byte CHAIN NODE just below the record (`lbl_807C7090`), the eight
         * argument blocks and the body's own 0x20-byte frame, so `head=`, the `blk` words and the
         * prologue stores are survivors rather than assumptions. */
        unsigned int j;
        tls_case_calls_reset();
        tls_mn_reset();
        for (j = 0; j < (unsigned int)TLS_CASE_FLD_RECW * 4u; j += 4u)
            store(TLS_CASE_FLD_REC + j, tls_case_rea_recseed(index));
        for (j = 0; j < (unsigned int)TLS_CASE_FLD_BLKSZ * 8u; j += 4u)
            store(TLS_CASE_FLD_BLK + j, 0xA5A5A5A5u);
        for (j = 0; j < 0x0Cu; j += 4u)
            store(TLS_CASE_FLD_CHAIN + j, 0xA5A5A5A5u);
        /* 0x40 bytes, NOT 0x20: the body's frame is `stwu r1, -0x20` and its LAST store is
         * `stw r0, 36(r1)` - r1+0x24 = base+0x04. Poisoning only 0x20 bytes leaves that word
         * outside the run, and then `fw=` reads 0 whether the store happened or not - MEASURED: the
         * movement mutation was invisible on all 27 rows until this became 0x40. */
        for (j = 0; j < 0x40u; j += 4u)
            store(TLS_CASE_FLD_R1_REAL - 0x20u + j, 0xA5A5A5A5u);
        store(TLS_CASE_FLD_FLAG, 0u);
        return;
    }
    if (fn == TLS_CASE_GTXSCALE) {
        /* AP-HB: `GXSetTexCoordScaleManually`. THIS ARM SITS FIRST, ABOVE EVERY RANGE ARM - and above
         * AP-HA's arm, which held that position - for the thirty-fourth time (traps (VV)/(TT)).
         *
         * IT PLANTS THE POINTER WORD AT THE IMAGE'S OWN ADDRESS, because the body's FIRST
         * instruction is `lwz r4, __GXData` and the image's `.bss` holds zero there: without it the
         * body would dereference guest address 0.
         *
         * IT POISONS EIGHT WORDS AROUND EACH FIELD and then seeds the field itself, so the report's
         * `l1=`/`h1=`/`l2=`/`h2=` are poison survivors: a `stw` that moved or widened is a differing
         * word rather than an assumption (trap (WWWW)). The runs start at `+0x240` and `+0x5E8` - the
         * same starts AP-GY's arm uses, so the boundary INDICES are 4 and 6 in both - but the poison
         * CONSTANTS are this kind's own (0xB3B3/0xB4B4), so kind 70 and kind 73 cannot be confused
         * for one another by their extent words. The two runs cannot collide (`+0x254` and `+0x5FC`
         * are 0x3A8 apart) and the block is 0x608 bytes of `TLS_CASE_GTX_OBJ`, which is above
         * AP-HA's last block (`+0x52000`). */
        unsigned int j;
        for (j = 0; j < 8u; ++j)
            store(TLS_CASE_GTX_OBJ + 0x240u + 4u * j, TLS_CASE_GTX_POIS1 | j);
        store(TLS_CASE_GTX_OBJ + TLS_CASE_GTX_OFF1, tls_case_gtx_s1(index));
        for (j = 0; j < 8u; ++j)
            store(TLS_CASE_GTX_OBJ + 0x5E8u + 4u * j, TLS_CASE_GTX_POIS2 | j);
        store(TLS_CASE_GTX_OBJ + TLS_CASE_GTX_OFF2, tls_case_gtx_s2(index));
        store(TLS_CASE_GTX_PTR, TLS_CASE_GTX_OBJ);
        return;
    }
    if (fn == TLS_CASE_GXCURMTX) {
        /* AP-HA: `GXSetCurrentMtx`. THIS ARM SITS FIRST, ABOVE EVERY RANGE ARM - and above AP-GZ's
         * arm, which held that position - for the thirty-third time (traps (VV)/(TT)).
         *
         * IT PLANTS THE POINTER WORD AT THE IMAGE'S OWN ADDRESS, because the body's FIRST
         * instruction is `lwz r4, __GXData` and the image's `.bss` holds zero there: without it the
         * body would dereference guest address 0.
         *
         * IT POISONS EIGHT WORDS AROUND EACH FIELD and then seeds the field itself, so the report's
         * `l1=`/`h1=`/`l2=`/`h2=` are poison survivors: a `stw` that moved or widened is a differing
         * word rather than an assumption (trap (WWWW)). The first run starts at `+0x68`, so the
         * field's own word (`+0x80`) and BOTH of its neighbours (`+0x7C`, `+0x84`) are inside it and
         * the seed is written LAST - the same shape AP-GY's `+0x240` run has around `+0x254`. The two
         * runs cannot collide (`+0x80` and `+0x5FC` are 0x57C apart) and the block is 0x608 bytes of
         * `TLS_CASE_GXC_OBJ`, which is above AP-GZ's last block (`+0x51000`). */
        for (i = 0; i < 8; ++i)
            store(TLS_CASE_GXC_OBJ + 0x68u + 4u * i, TLS_CASE_GXC_POIS1 | i);
        store(TLS_CASE_GXC_OBJ + TLS_CASE_GXC_OFF1, tls_case_gxc_s1(index));
        for (i = 0; i < 8; ++i)
            store(TLS_CASE_GXC_OBJ + 0x5E8u + 4u * i, TLS_CASE_GXC_POIS2 | i);
        store(TLS_CASE_GXC_OBJ + TLS_CASE_GXC_OFF2, tls_case_gxc_s2(index));
        store(TLS_CASE_GXC_PTR, TLS_CASE_GXC_OBJ);
        return;
    }
    if (fn == TLS_CASE_GXNEG) {
        /* AP-GZ: `fn_806159A0`. THIS ARM SITS FIRST, ABOVE EVERY RANGE ARM, for the thirty-second
         * time (traps (VV)/(TT)).
         *
         * IT POISONS EIGHT WORDS BELOW THE WINDOW AND EIGHT ABOVE, then seeds the three slots from
         * `tls_case_gxn_seed`, so `lo=`/`hi=` are poison survivors and a `stfs` that moved or
         * widened is a differing word (trap (WWWW)). `sd = 0` seeds `0x80000000` - `-0.0f`, which IS
         * the answer for a `+0.0` argument - and that is deliberate: it is the only word that makes a
         * DROPPED store invisible, and the census prints that row. */
        unsigned int i;
        for (i = 0; i < 8u; ++i)
            store(TLS_CASE_GXN_OBJ + 0x14u + 4u * i, TLS_CASE_GXN_POIS1 | i);
        for (i = 0; i < 8u; ++i)
            store(TLS_CASE_GXN_OBJ + 0x40u + 4u * i, TLS_CASE_GXN_POIS2 | i);
        for (i = 0; i < 3u; ++i)
            store(TLS_CASE_GXN_OBJ + TLS_CASE_GXN_OFF + 4u * i, tls_case_gxn_seed(index));
        return;
    }
    if (fn == TLS_CASE_GXLDIST) {
        /* AP-GY: `GXInitLightDistAttn`. THIS ARM SITS FIRST, ABOVE EVERY RANGE ARM, for the
         * thirty-first time (traps (VV)/(TT)).
         *
         * IT PLANTS THE POINTER WORD AT THE IMAGE'S OWN ADDRESS, because the body's FIRST
         * instruction is `lwz r4, __GXData`: the image's `.bss` holds zero there, so without this
         * the body would dereference guest address 0 and fault. Both drivers then read the two
         * words the body rewrote out of CASE memory.
         *
         * IT POISONS EIGHT WORDS AROUND EACH FIELD and then seeds the field itself, so the report's
         * `l1=`/`h1=`/`l2=`/`h2=` are poison survivors: a `stw` that moved or widened is a differing
         * word rather than an assumption (trap (WWWW)). The two windows cannot collide (`+0x254`
         * and `+0x5FC` are 0x3A8 apart and each window is 8 words), and the block is 0x608 bytes of
         * `TLS_CASE_GXD_OBJ`, which is above AP-GX's last block (`+0x4F300`). */
        unsigned int i;
        for (i = 0; i < 8u; ++i)
            store(TLS_CASE_GXD_OBJ + 0x240u + 4u * i, TLS_CASE_GXD_POIS1 | i);
        store(TLS_CASE_GXD_OBJ + TLS_CASE_GXD_OFF1, tls_case_gxd_s1(index));
        for (i = 0; i < 8u; ++i)
            store(TLS_CASE_GXD_OBJ + 0x5E8u + 4u * i, TLS_CASE_GXD_POIS2 | i);
        store(TLS_CASE_GXD_OBJ + TLS_CASE_GXD_OFF2, tls_case_gxd_s2(index));
        store(TLS_CASE_GXD_PTR, TLS_CASE_GXD_OBJ);
        return;
    }
    if (fn == TLS_CASE_CAMPTR) {
        /* AP-GX: `fn_80478198`. THIS ARM SITS FIRST, ABOVE EVERY RANGE ARM, for the thirtieth time
         * (traps (VV)/(TT)).
         *
         * FOUR OBJECTS, and each one is a witness:
         *   `H`   the handle: `+4` is the payload pointer, `+8` is a word the body never reads;
         *   `P`   the payload: `+0x54` is INNER (the level-1 field) and **`+0x2C` is a VALID
         *         POINTER to INNER2** - the swap witness, and it must be mapped or the swap
         *         mutation would fault instead of measuring (see the block comment);
         *   `I`   INNER: `+0x2C` is the ANSWER and `+0x54` is the `d=` decoy;
         *   `I2`  INNER2: `+0x54` is D2 (what the swap answers) and `+0x2C` is D3 (what both
         *         displacements read as +0x2C answers).
         * The two extent words (`INNER+0x28`, `INNER+0x30`) are poisoned and printed nowhere: they
         * are the 4-byte-store proof for the reads' neighbours, and the test states them.
         *
         * THE WHOLE BLOCK IS ZEROED FIRST, so every word the case does not name is 0 - a wrong
         * displacement then reads a 0 the case can account for rather than the previous case. */
        u32 k;
        for (k = 0; k < 0x40u; ++k) {
            store(TLS_CASE_CPTR_H + 4u * k, 0x00000000u);
            store(TLS_CASE_CPTR_P + 4u * k, 0x00000000u);
            store(TLS_CASE_CPTR_I + 4u * k, 0x00000000u);
            store(TLS_CASE_CPTR_I2 + 4u * k, 0x00000000u);
        }
        store(TLS_CASE_CPTR_H + 0x0u, 0x00000000u);
        store(TLS_CASE_CPTR_H + 0x4u, tls_case_cptr_payload(index));
        store(TLS_CASE_CPTR_H + 0x8u, 0x0000BEEFu);
        store(TLS_CASE_CPTR_P + 0x54u, TLS_CASE_CPTR_I);
        store(TLS_CASE_CPTR_P + 0x2Cu, TLS_CASE_CPTR_I2);
        store(TLS_CASE_CPTR_P + 0x50u, TLS_CASE_CPTR_D4);
        store(TLS_CASE_CPTR_P + 0x58u, 0x55555555u);
        store(TLS_CASE_CPTR_I + 0x2Cu, tls_case_cptr_v(index));
        store(TLS_CASE_CPTR_I + 0x54u, tls_case_cptr_decoy(index));
        store(TLS_CASE_CPTR_I + 0x28u, 0x66666666u);
        store(TLS_CASE_CPTR_I + 0x30u, 0x77777777u);
        store(TLS_CASE_CPTR_I2 + 0x54u, TLS_CASE_CPTR_D2);
        store(TLS_CASE_CPTR_I2 + 0x2Cu, TLS_CASE_CPTR_D3);
        store(TLS_CASE_CPTR_I2 + 0x28u, 0x88888888u);
        return;
    }
    if (fn == TLS_CASE_LIGHTATTN) {
        /* AP-GW: `fn_80615700`. THIS ARM SITS FIRST, ABOVE EVERY RANGE ARM, for the twenty-ninth
         * time (traps (VV)/(TT)).
         *
         * IT POISONS THE WHOLE OBJECT AND THEN THE TWO BOUNDARY WORDS, and everything it plants is
         * a witness for a different error:
         *   +0x00/+0x04/+0x08 and +0x2C   the rest of the object and a word past `hi`: the body
         *                                 reads none of them and writes none of them, so a widened
         *                                 store or a wrong base shows as a differing poison;
         *   +0x0C (`lo`) and +0x28 (`hi`) the immediate neighbours of the six stores: the EXTENT
         *                                 proof, and on `sd = 1` they are ZERO, which is also the
         *                                 value a `+0x0C` misplacement writes when the argument is
         *                                 +0.0 (trap (BBBBBB) in a new place);
         *   +0x10..+0x24                  the six slots: `sd = 0` puts 0x5A5A5A5A in all six, a
         *                                 word no argument of any cell can produce, so a store that
         *                                 never happened is visible on EVERY row of that half.
         *
         * THE ARGUMENTS ARE NOT PLANTED ANYWHERE - they travel as `f32` INTO the call (the probe
         * and the oracle both build them from `tls_case_gxl_word`), so a body that read the object
         * instead of its arguments would answer the SEED, and the report's `a=..f=` would not
         * describe the answer at all. */
        u32 k;
        for (k = 0; k < 6u; ++k)
            store(TLS_CASE_GXL_OBJ + TLS_CASE_GXL_OFF + 4u * k, tls_case_gxl_seed(index));
        store(TLS_CASE_GXL_LO, tls_case_gxl_lo_seed(index));
        store(TLS_CASE_GXL_HI, tls_case_gxl_hi_seed(index));
        store(TLS_CASE_GXL_OBJ + 0x0u, 0x11112222u);
        store(TLS_CASE_GXL_OBJ + 0x4u, 0x33334444u);
        store(TLS_CASE_GXL_OBJ + 0x8u, 0x55556666u);
        store(TLS_CASE_GXL_OBJ + 0x2Cu, 0x77778888u);
        return;
    }
    if (fn == TLS_CASE_CAMFIELD3 || fn == TLS_CASE_CAMFIELD4) {
        /* AP-GV: `fn_80477FDC` (+96) and `fn_80477FF8` (+104). THIS ARM SITS FIRST, ABOVE EVERY RANGE
         * ARM, for the twenty-eighth time (traps (VV)/(TT)).
         *
         * ONE ARM FOR BOTH, because the only difference is WHICH offset is the body's own - the
         * parameterised `tls_case_cam_win` does the mapping and the two kinds share the block. */
        u32 k, body = (fn == TLS_CASE_CAMFIELD3) ? 96u : 104u;
        for (k = 0; k < 0x80u; ++k)
            store(TLS_CASE_CAM_PAY + 4u * k, 0x00000000u);
        store(TLS_CASE_CAM_PAY + 96u, tls_case_cam_win(index, body, 96u));
        store(TLS_CASE_CAM_PAY + 100u, tls_case_cam_win(index, body, 100u));
        store(TLS_CASE_CAM_PAY + 104u, tls_case_cam_win(index, body, 104u));
        store(TLS_CASE_CAM_PAY + 108u, tls_case_cam_win(index, body, 108u));
        store(TLS_CASE_CAM_H + 0x0u, 0x00000000u);
        store(TLS_CASE_CAM_H + 0x4u, tls_case_cam_ptr(index));
        store(TLS_CASE_CAM_H + 0x8u, 0x0000BEEFu);
        return;
    }
    if (fn == TLS_CASE_CAMFIELD2) {
        /* AP-GU: `fn_80477FC0`. THIS ARM SITS FIRST, ABOVE EVERY RANGE ARM, for the twenty-seventh
         * time (traps (VV)/(TT)).
         *
         * THE SAME BLOCK AS KIND 64'S ARM, with the `v` axis moved to `+108`. It zeroes the payload
         * first so every word outside the window is 0, then plants the four window words through
         * `tls_case_cam2_at`, so the body under test finds its own field at `+108` and the other three
         * bodies' fields at `+96`/`+100`/`+104`. */
        u32 k;
        for (k = 0; k < 0x80u; ++k)
            store(TLS_CASE_CAM_PAY + 4u * k, 0x00000000u);
        store(TLS_CASE_CAM_PAY + 96u, tls_case_cam2_at(index, 96u));
        store(TLS_CASE_CAM_PAY + 100u, tls_case_cam2_at(index, 100u));
        store(TLS_CASE_CAM_PAY + 104u, tls_case_cam2_at(index, 104u));
        store(TLS_CASE_CAM_PAY + 108u, tls_case_cam2_at(index, 108u));
        store(TLS_CASE_CAM_H + 0x0u, 0x00000000u);
        store(TLS_CASE_CAM_H + 0x4u, tls_case_cam_ptr(index));
        store(TLS_CASE_CAM_H + 0x8u, 0x0000BEEFu);
        return;
    }
    if (fn == TLS_CASE_CAMFIELD) {
        /* AP-GT: `fn_80477FA4`. THIS ARM SITS FIRST, ABOVE EVERY RANGE ARM, for the twenty-sixth
         * time (traps (VV)/(TT)).
         *
         * IT PLANTS THE WHOLE FOUR-WORD WINDOW, because the displacement is the only thing this body
         * can have wrong and the three wrong displacements are the three SIBLING bodies. The block is
         * zeroed first so that every word outside the window is 0 - the payload+8 and +4 words are
         * NOT part of the window and are deliberately left distinct from all four, so a reader can see
         * that the body reads exactly one word. */
        u32 k;
        for (k = 0; k < 0x80u; ++k)
            store(TLS_CASE_CAM_PAY + 4u * k, 0x00000000u);
        store(TLS_CASE_CAM_PAY + 96u, tls_case_cam_neighbour(index, 0u));
        store(TLS_CASE_CAM_PAY + TLS_CASE_CAM_OFF, tls_case_cam_val(index));
        store(TLS_CASE_CAM_PAY + 104u, tls_case_cam_neighbour(index, 1u));
        store(TLS_CASE_CAM_PAY + 108u, tls_case_cam_neighbour(index, 2u));
        store(TLS_CASE_CAM_H + 0x0u, 0x00000000u);
        store(TLS_CASE_CAM_H + 0x4u, tls_case_cam_ptr(index));
        store(TLS_CASE_CAM_H + 0x8u, 0x0000BEEFu);
        return;
    }
    if (fn == TLS_CASE_LHSTATUS) {
        /* AP-GS: `atn_LoadHandle_getStatus`. THIS ARM SITS FIRST, ABOVE EVERY RANGE ARM, for the
         * twenty-fifth time (traps (VV)/(TT)).
         *
         * THE WORD AT payload+4 IS `st << 24 | lo`, and that shift is the arm's whole difficulty:
         * `lbz r3,4(r3)` takes the MOST SIGNIFICANT byte, so a case that stored `st` as a WORD would
         * put the status at +7 and the body would read 0 on every row - and the comparison would still
         * read `differing: 0`, because the port and the oracle would be reading the same wrong byte.
         * This is AP-FF's trap (d) at the case generator.
         *
         * THE PAYLOAD IS PLANTED EVEN ON THE `nul` ROWS, so the case shows that the body never looked
         * at it: the answer is 0 there because the pointer is 0, not because the payload is empty. */
        store(TLS_CASE_LHS_PAY + 0x0u, 0x00000000u);
        store(TLS_CASE_LHS_PAY + TLS_CASE_LHS_OFF, tls_case_lhs_word(index));
        store(TLS_CASE_LHS_PAY + 0x8u, 0xFFFFFFFFu);
        store(TLS_CASE_LHS_H + 0x0u, 0x00000000u);
        store(TLS_CASE_LHS_H + TLS_CASE_LHS_OFF, tls_case_lhs_ptr(index));
        store(TLS_CASE_LHS_H + 0x8u, TLS_CASE_LHS_OTHER);
        return;
    }
    if (fn == TLS_CASE_TEXEXT2) {
        /* AP-GR: `fn_806163E0`. THIS ARM SITS FIRST, ABOVE EVERY RANGE ARM, for the twenty-fourth
         * time (traps (VV)/(TT)).
         *
         * Kind 61's arm with a DIFFERENT SPLIT: the other object's word is `w ^ 0x000FFC00`, the
         * complement of BITS 10..19, so `sel` stays observable for THIS body. Using kind 61's split
         * here would complement the wrong ten bits, and a body that read the wrong half of the word
         * would still answer the same on the rows whose two halves agree - which is the whole reason
         * the two kinds do not share a case. */
        store(tls_case_tx2_obj(index) + 0x0u, TLS_CASE_TX_NEG);
        store(tls_case_tx2_obj(index) + 0x4u, TLS_CASE_TX_N0);
        store(tls_case_tx2_obj(index) + TLS_CASE_TX_OFF, tls_case_tx2_f(index));
        store(tls_case_tx2_obj(index) + 0xCu, TLS_CASE_TX_N1);
        store(tls_case_tx2_other(index) + 0x0u, TLS_CASE_TX_NEG);
        store(tls_case_tx2_other(index) + 0x4u, TLS_CASE_TX_N0);
        store(tls_case_tx2_other(index) + TLS_CASE_TX_OFF, tls_case_tx2_g(index));
        store(tls_case_tx2_other(index) + 0xCu, TLS_CASE_TX_N1);
        return;
    }
    if (fn == TLS_CASE_TEXEXT) {
        /* AP-GQ: `fn_806163C0`. THIS ARM SITS FIRST, ABOVE EVERY RANGE ARM, for the twenty-third
         * time (traps (VV)/(TT)).
         *
         * TWO OBJECTS, and the whole point is that only ONE of them is passed:
         *   `TLS_CASE_TX_OBJ`  holds `f=` at +8
         *   `TLS_CASE_TX_OBJ2` holds `g=` at +8, which is `f ^ 0x3FF` - the tested field's BITWISE
         *                      COMPLEMENT - so the two objects give DIFFERENT answers on every row.
         * Both get the same three neighbours (+0, +4, +0xC), so an offset error reads a neighbour
         * rather than something the case never wrote.
         *
         * `TLS_CASE_TX_N1` AT `obj+0xC` IS BOTH A NEIGHBOUR AND A REAL TRAP: the sister body
         * `fn_806163E0` reads the SAME word at +8, so a `+0xC` mis-derivation is the most likely
         * offset error there is, and 0x456's ten-bit field (0x56) answers 0x57 - a value no row
         * produces.
         *
         * **THE TWO WORDS ARE PLANTED ACCORDING TO `sel`, NOT ACCORDING TO THE OBJECT.** The PASSED
         * object always gets `f=` and the other always gets `g=`; `sel` therefore decides which of the
         * two words the body sees, and `f=`/`g=` are the words at +8 of the passed and unpassed
         * objects respectively - the first version planted them the other way round and the report's
         * `f=` named the word of the object that was NOT passed, which the answer census in
         * `build/a6_shape.py` caught on 15 of the 33 rows. */
        store(tls_case_tx_obj(index) + 0x0u, TLS_CASE_TX_NEG);
        store(tls_case_tx_obj(index) + 0x4u, TLS_CASE_TX_N0);
        store(tls_case_tx_obj(index) + TLS_CASE_TX_OFF, tls_case_tx_f(index));
        store(tls_case_tx_obj(index) + 0xCu, TLS_CASE_TX_N1);
        store(tls_case_tx_other(index) + 0x0u, TLS_CASE_TX_NEG);
        store(tls_case_tx_other(index) + 0x4u, TLS_CASE_TX_N0);
        store(tls_case_tx_other(index) + TLS_CASE_TX_OFF, tls_case_tx_g(index));
        store(tls_case_tx_other(index) + 0xCu, TLS_CASE_TX_N1);
        return;
    }
    if (fn == TLS_CASE_VIDMODE) {
        /* AP-GP: `fn_80607120`. THIS ARM SITS FIRST, ABOVE EVERY RANGE ARM, for the twenty-second
         * time (traps (VV)/(TT)).
         *
         * THREE THINGS:
         *   (1) IT PLANTS BOTH REAL WORDS - the pending-bit word at the image's own 0x8087FE98 and
         *       the latch at the image's own 0x8087FEA4 - so the body reads case memory through its
         *       own `.sda21` displacements and a wrong DEFSYM placement is a differing line
         *       (`test_vi_pending_bits` asserts both addresses explicitly, as AP-GO did);
         *   (2) IT POISONS THE THREE WORDS BETWEEN AND AFTER THEM (0x8087FE9C, 0x8087FEA0,
         *       0x8087FEA8). The two destinations are 12 bytes apart, so those three words are BOTH
         *       the store-extent proof (`stw` is 4 bytes and must not widen) and the proof that each
         *       store lands at the address the retail names rather than at its neighbour
         *       (trap (WWWW));
         *   (3) the ORDER matters here in a way it does not for AP-GO: `lbl_8087FEA4` aliases none of
         *       the poisons, so no seeding order can turn a correct body into a wrong one - stated
         *       because a reader who has just read AP-GO's aliasing axis will look for one. */
        store(TLS_CASE_VM_P0, TLS_CASE_VM_Q0);
        store(TLS_CASE_VM_P1, TLS_CASE_VM_Q1);
        store(TLS_CASE_VM_PN, TLS_CASE_VM_QN);
        store(TLS_CASE_VM_FLAG, tls_case_vm_flag(index));
        store(TLS_CASE_VM_LATCH, tls_case_vm_latch(index));
        return;
    }
    if (fn == TLS_CASE_MODELSET) {
        /* AP-GO: `fn_800BDB40`. THIS ARM SITS FIRST, ABOVE EVERY RANGE ARM, for the twenty-first time
         * (traps (VV)/(TT)).
         *
         * THREE THINGS:
         *   (1) IT POISONS EIGHT WORDS AROUND THE FIELD and then the field itself, so the report's
         *       `nb=` is a neighbour that must survive a 4-byte store (trap (WWWW));
         *   (2) IT PLANTS THE DEFAULT GLOBAL at the image's own `lbl_8087EFB8`, which is what the
         *       body reads when the argument is 0 - the case owns that word, not the image;
         *   (3) on the `al = 1` rows the OBJECT POINTER is `0x8087EFB8 - 0x2FC`, so the field the
         *       body writes IS the global. The retail stores the argument BEFORE it reads the
         *       default, so a `v = 0` aliased row zeroes the very word the default comes from. */
        unsigned int i;
        for (i = 0; i < 8u; ++i)
            store(TLS_CASE_GOM_OBJ + TLS_CASE_GOM_OFF - 0x0Cu + 4u * i, 0xBEEF0000u | i);
        store(TLS_CASE_GOM_OBJ + TLS_CASE_GOM_OFF, 0xDEADDEADu);
        store(TLS_CASE_GOM_PTR, tls_case_gom_global(index));
        return;
    }
    if (fn == TLS_CASE_GXGAMMA) {
        /* AP-GN: `fn_80615400`. THIS ARM SITS FIRST, ABOVE EVERY RANGE ARM, for the twentieth time
         * (traps (VV)/(TT)).
         *
         * IT PLANTS THE POINTER WORD AT THE IMAGE'S OWN ADDRESS, because the body's first
         * instruction is `lwz r4, __GXData`: if the case did not, the body would dereference
         * whatever the image's `.bss` holds (zero, from the loader) and the `stw` would fault on a
         * guest address of 0. Both drivers then read the word the body wrote out of CASE memory.
         *
         * IT POISONS EIGHT WORDS AROUND THE TARGET and then seeds the target itself, so the report's
         * `lo=` and `hi=` - the word BELOW and ABOVE +0x23C - are poison survivors: a `stw` that
         * moved or widened is a differing word rather than an assumption (trap (WWWW)). */
        unsigned int i;
        for (i = 0; i < 8u; ++i)
            store(TLS_CASE_GX_OBJ + 0x230u + 4u * i, 0xC0DE0000u | i);
        store(TLS_CASE_GX_OBJ + TLS_CASE_GX_OFF, tls_case_gx_seed(index));
        store(TLS_CASE_GX_PTR, TLS_CASE_GX_OBJ);
        return;
    }
    if (fn == TLS_CASE_CLAMP) {
        /* AP-GM: `runtime_clampDouble`. THIS ARM SITS FIRST, ABOVE EVERY RANGE ARM, for the
         * nineteenth time (traps (VV)/(TT)).
         *
         * TWO THINGS, and the second one is the case's witness rather than an input:
         *   (1) IT WRITES THE INPUT DOUBLE at TLS_CASE_CLAMP_X. Both drivers LOAD f1 from these
         *       same 8 bytes (the probe through `tls_bef64_ld`, the oracle through `mem_read64`),
         *       so the input is shared rather than derived twice.
         *   (2) IT POISONS NINE WORDS: the whole 16-byte frame [r1, r1+0x10) that the body's
         *       `stwu` allocates AND the word on each side of it (r1-0x10 and r1+0x10). The report
         *       reads `fl=` at r1+0x00 and `fo=` at r1+0x10, so a `stfd` that wrote 16 bytes
         *       instead of 8, or at the wrong offset, is a differing word rather than an
         *       assumption (trap (WWWW)).
         */
        unsigned int i;
        for (i = 0; i < 9u; ++i)
            store(TLS_CASE_CLAMP_R1 - 0x10u + 4u * i, tls_case_clamp_poison(index));
        store(TLS_CASE_CLAMP_X + 0x0u, tls_case_clamp_pat[tls_case_clamp_row(index)][0]);
        store(TLS_CASE_CLAMP_X + 0x4u, tls_case_clamp_pat[tls_case_clamp_row(index)][1]);
        return;
    }
    if (fn == TLS_CASE_LCDISABLE) {
        /* AP-GL: `LCDisable`. THIS ARM SITS FIRST, ABOVE EVERY RANGE ARM, for the eighteenth time
         * (traps (VV)/(TT)).
         *
         * THE BODY HAS NO INPUT OF ITS OWN, so the case seeds the PLATFORM's state instead: HID2's
         * LCE bit (bit 0) and the locked cache's valid bits (bit 1 -> 0/128/256/384 slots). The
         * driver does the seeding on the PORT side (it is platform API) and the ORACLE side plants
         * its own model's array - and both then publish the three words into TLS_CASE_LC_ST, which is
         * what the report compares. The block is poisoned here so a driver that forgot to publish
         * reads as POISON rather than as a stale value. */
        unsigned int i;
        tls_case_calls_reset();
        tls_mn_reset();
        for (i = 0; i < 0x10u; i += 4u) store(TLS_CASE_LC_ST + i, 0xA5A5A5A5u);
        return;
    }
    if (fn == TLS_CASE_MSL) {
        /* AP-GK: `msl_releaseRefCount`. THIS ARM SITS FIRST, ABOVE EVERY RANGE ARM, for the
         * seventeenth time (traps (VV)/(TT)).
         *
         * IT POISONS THE OBJECT AND THE VTABLE AND THEN PLANTS FOUR THINGS, one of which is the
         * count axis:
         *   obj+0      the vtable POINTER (TLS_CASE_MSL_VT)
         *   obj+4      the SECONDARY count = 1..4 from the lattice
         *   obj+8      the PRIMARY count   = 1 if bit 0 else 2
         *   vt+8/+0x10 the two SLOT words  = a case function address if the corresponding bit is
         *              set, else 0. **NEITHER IS A GATE**: the body dispatches through them without a
         *              zero test, so a zero slot records a call to address 0
         * and it poisons the modelled frame so the prologue's two stores and the LR slot are
         * compared. */
        unsigned int i;
        tls_case_calls_reset();
        tls_mn_reset();
        for (i = 0; i < 0x20u; i += 4u) store(TLS_CASE_MSL_OBJ + i, 0xA5A5A5A5u);
        for (i = 0; i < 0x20u; i += 4u) store(TLS_CASE_MSL_VT + i, 0xA5A5A5A5u);
        for (i = 0; i < 0x20u; i += 4u) store(TLS_CASE_MSL_R1 - 0x10u + i, 0xA5A5A5A5u);
        store(TLS_CASE_MSL_OBJ + 0x00u, TLS_CASE_MSL_VT);
        store(TLS_CASE_MSL_OBJ + 0x04u, tls_case_msl_cnt(index));
        store(TLS_CASE_MSL_OBJ + 0x08u, tls_case_msl_bit(index, 0u) ? 1u : 2u);
        store(TLS_CASE_MSL_VT + 0x08u, tls_case_msl_bit(index, 2u) ? TLS_CASE_MSL_SLOT2 : 0u);
        store(TLS_CASE_MSL_VT + 0x10u, tls_case_msl_bit(index, 1u) ? TLS_CASE_MSL_SLOT4 : 0u);
        return;
    }
    if (fn == TLS_CASE_FIELD) {
        /* AP-GJ: `mem_free` / `field_initGridPoints`. THIS ARM SITS FIRST, ABOVE EVERY RANGE ARM,
         * for the sixteenth time (traps (VV)/(TT)).
         *
         * FOUR THINGS IT DOES THAT ARE THE CASE AND NOT BOOKKEEPING:
         *   (1) IT POISONS THE WHOLE 0x1D0-BYTE RECORD AT THE IMAGE'S OWN ADDRESS. The body builds it
         *       from nothing, so a poison word the body did not write is a word the init SKIPPED -
         *       which is what makes the two memset loops' EXTENT (7 and 5 iterations, i.e. up to
         *       +0xC8 and +0x138) a compared fact rather than an assumption.
         *   (2) IT POISONS BOTH MODELLED FRAMES, so the prologue's four stores are compared too
         *       (r31/r30 are the DECLARED 0 entry values; the LR is DECLARED 0).
         *   (3) IT PLANTS THE FLAG AS 0, so EVERY case runs the init once and the SECOND and later
         *       calls are the ones that exercise the guard.
         *   (4) THE CHAIN NODE at 0x807C7090 is NOT planted: both sides' chain heads advance in the
         *       same step because they see the same sequence of inits, and the node is outside every
         *       compared region. (It IS planted once here so a stale image word cannot leak in.)
         * The CALL SEQUENCE belongs to the driver (it must call two different C functions), so this
         * arm only prepares memory: `tls_case_fld_calls()`/`_row()` are what the driver reads. */
        unsigned int i;
        tls_case_calls_reset();
        tls_mn_reset();
        for (i = 0; i < 0x1D0u; i += 4u) store(TLS_CASE_FLD_REC + i, 0xA5A5A5A5u);
        for (i = 0; i < (unsigned int)TLS_CASE_FLD_BLKSZ * 8u; i += 4u)
            store(TLS_CASE_FLD_BLK + i, 0xA5A5A5A5u);
        for (i = 0; i < 0x20u; i += 4u) store(TLS_CASE_FLD_R1_MEM - 0x10u + i, 0xA5A5A5A5u);
        for (i = 0; i < 0x20u; i += 4u) store(TLS_CASE_FLD_R1_GRID - 0x10u + i, 0xA5A5A5A5u);
        store(TLS_CASE_FLD_FLAG, 0u);
        store(0x807C7090u, 0xA5A5A5A5u);
        return;
    }
    if (fn == TLS_CASE_MAIN) {
        /* AP-GI: `guest_main`'s blocks. THIS ARM SITS FIRST, ABOVE EVERY RANGE ARM, for the
         * fifteenth time (traps (VV)/(TT)): ordinal 53 is above every closed interval in this
         * function, so an arm placed lower would run some other kind's seeding, `return`, and leave
         * both sides reading the previous case's operands - and AGREE.
         *
         * FOUR THINGS IT DOES THAT ARE THE CASE AND NOT BOOKKEEPING:
         *   (1) IT POISONS EVERY BLOCK WHOLE, including the 0xa8-byte FRAME at its real modelled
         *       address - so the 18 `stmw` words, the LR slot and the five temps are compared as
         *       "poison or the body's write", which is what makes a 17-register save a differing
         *       line instead of an invisible one.
         *   (2) IT PLANTS THE NINETEEN IMAGE WORDS AT THEIR OWN ADDRESSES. The body reads each with
         *       `lwz rX,-disp(r13)`; both models read the SAME word, so a wrong defsym placement in
         *       either link is a differing line (AP-GG's argument, at fifteen times the width).
         *       **THIS IS A GLOBAL SIDE EFFECT (trap (RRRR))**: the loaded image is written, so
         *       `code_test.c`'s `test_guest_main()` runs FIRST and restores what it plants.
         *   (3) IT GIVES EVERY TASK ENTRY A NON-ZERO OBJECT POINTER. Entry zero would run the
         *       block at 0x80479DBC and then execute `lwz r12, 4(0)` - a wild read the two models
         *       cannot agree on. That block is therefore referenced but never driven (trap (MMM)).
         *   (4) IT DRIVES THE `init_done` BIT WITH A **DIFFERENT** VTABLE. If the case planted the
         *       same two words the body builds, a body that ignored the flag would write identical
         *       values and agree; it plants `VT0FN`/`VT1FN`, so a rebuild shows up twice - in
         *       `v0=`/`v1=` and in the recorded function of the two dispatches. */
        unsigned int i;
        unsigned int tasks = tls_case_mn_tasks(index);
        unsigned int inited = tls_case_mn_bit(index, 0u);
        tls_case_calls_reset();
        tls_mn_reset();
        for (i = 0; i < 0x100u; i += 4u) store(TLS_CASE_MAIN_TR + i, 0xA5A5A5A5u);
        for (i = 0; i < 0x040u; i += 4u) store(TLS_CASE_MAIN_MGR + i, 0xA5A5A5A5u);
        for (i = 0; i < 0x060u; i += 4u) store(TLS_CASE_MAIN_TASKS + i, 0xA5A5A5A5u);
        for (i = 0; i < 0x040u; i += 4u) store(TLS_CASE_MAIN_OBJ + i, 0xA5A5A5A5u);
        for (i = 0; i < 0x010u; i += 4u) store(TLS_CASE_MAIN_VT0 + i, 0xA5A5A5A5u);
        for (i = 0; i < 0x010u; i += 4u) store(TLS_CASE_MAIN_VT1 + i, 0xA5A5A5A5u);
        for (i = 0; i < 0x060u; i += 4u) store(TLS_CASE_MAIN_F0A8 + i, 0xA5A5A5A5u);
        for (i = 0; i < 0x090u; i += 4u) store(TLS_CASE_MAIN_F4E8 + i, 0xA5A5A5A5u);
        for (i = 0; i < 0x1EC0u; i += 4u) store(TLS_CASE_MAIN_F540 + i, 0xA5A5A5A5u);
        for (i = 0; i < 0x100u; i += 4u) store(TLS_CASE_MAIN_BUF + i, 0xA5A5A5A5u);
        for (i = 0; i < 0x040u; i += 4u) store(TLS_CASE_MAIN_ALLOC + i, 0xA5A5A5A5u);
        for (i = 0; i < 0x010u; i += 4u) store(TLS_CASE_MAIN_VTAB + i, 0xA5A5A5A5u);
        for (i = 0; i < 0x010u; i += 4u) store(TLS_CASE_MAIN_PT + i, 0xA5A5A5A5u);
        for (i = 0; i < 0x200u; i += 4u) store(TLS_CASE_MAIN_MISC + i, 0xA5A5A5A5u);
        for (i = 0; i < 0xA8u; i += 4u) store(TLS_CASE_MAIN_FRAME + i, 0xA5A5A5A5u);
        /* the nineteen image words */
        store(0x8087EE90u, TLS_CASE_MAIN_MISC + 0x000u);
        store(0x8087EE94u, TLS_CASE_MAIN_MGR);
        store(0x8087EE98u, TLS_CASE_MAIN_MISC + 0x040u);
        store(0x8087EEB8u, TLS_CASE_MAIN_MISC + 0x080u);
        store(0x8087EEE0u, TLS_CASE_MAIN_MISC + 0x0C0u);
        store(0x8087EF70u, TLS_CASE_MAIN_MISC + 0x100u);
        store(0x8087EFB4u, TLS_CASE_MAIN_PT);
        store(0x8087EFE8u, TLS_CASE_MAIN_MISC + 0x140u);
        store(0x8087F0A8u, TLS_CASE_MAIN_F0A8);
        store(0x8087F4E8u, TLS_CASE_MAIN_F4E8);
        store(0x8087F530u, TLS_CASE_MAIN_MISC + 0x180u);
        store(0x8087F534u, TLS_CASE_MAIN_TR);
        store(0x8087F540u, tls_case_mn_bit(index, 2u) ? TLS_CASE_MAIN_F540 : 0u);
        store(0x8087F9A0u, TLS_CASE_MAIN_MISC + 0x1C0u);
        /* the BYTE flag, written as the high byte of a word so the store callback stays a WORD
         * store; the three low bytes are zeroed and nothing reads them */
        store(0x8087F538u, inited ? 0x01000000u : 0u);
        /* `init_done`: `lbl_807C8A98` holds a FUNCTION POINTER (the body loads its CONTENTS into
         * r12 and calls it), so the case plants a call target, not a table pointer - and its `+4`
         * word is a second slot the body stores but never reads, which is why a body that ignored
         * the flag would overwrite BOTH the word and that slot. */
        store(0x807C8A98u, inited ? TLS_CASE_MAIN_VT0FN : 0u);
        store(0x807C8A9Cu, 0xA5A5A5A5u);
        /* the vtables the two frame-writing callees hand back, and the object behind each entry */
        store(TLS_CASE_MAIN_VT0 + 0x0u, TLS_CASE_MAIN_VT0FN);
        store(TLS_CASE_MAIN_VT1 + 0x0u, TLS_CASE_MAIN_VT1FN);
        for (i = 0; i < 4u; ++i)
            store(TLS_CASE_MAIN_TASKS + 0x14u * i, TLS_CASE_MAIN_OBJ + 0x10u * (i & 1u));
        store(TLS_CASE_MAIN_OBJ + 0x04u, TLS_CASE_MAIN_VT0FN);
        store(TLS_CASE_MAIN_OBJ + 0x14u, TLS_CASE_MAIN_VT1FN);
        store(TLS_CASE_MAIN_MGR + 0x00u, tasks);
        store(TLS_CASE_MAIN_MGR + 0x08u, TLS_CASE_MAIN_TASKS);
        /* the struct whose fields are the body's branch inputs and logged arguments */
        store(TLS_CASE_MAIN_F0A8 + 0x08u, tls_case_mn_bit(index, 3u) ? (0x08000000u | index) : 0u);
        store(TLS_CASE_MAIN_F0A8 + 0x10u, 0x10000000u ^ index);
        store(TLS_CASE_MAIN_F0A8 + 0x14u, 0x14000000u + index);
        store(TLS_CASE_MAIN_F0A8 + 0x30u, tls_case_mn_bit(index, 4u) ? 30u : 31u);
        store(TLS_CASE_MAIN_F0A8 + 0x4Cu, 0x4C000000u + index);
        store(TLS_CASE_MAIN_F4E8 + 0x84u, tls_case_mn_bit(index, 1u) ? 1u : 0u);
        return;
    }
    if (fn == TLS_CASE_HUDPROJ) {
        /* AP-GG: `atn_HUD_projectWorldPoints`'s nine blocks (the layout is in the block comment at
         * `TLS_CASE_HP_SELF`). THIS ARM SITS FIRST, ABOVE EVERY RANGE ARM, for the fourteenth time
         * (traps (VV)/(TT)): ordinal 52 is above every closed interval in this function, so an arm
         * placed lower would run some other kind's seeding, `return`, and leave both sides reading
         * the previous case's operands - and AGREE.
         *
         * THREE THINGS IT DOES THAT ARE THE CASE AND NOT BOOKKEEPING:
         *   (1) IT CALLS `tls_case_md_seed` WITH `TLS_CASE_HP_OBJ` AS THE ROOT'S `self`, because the
         *       body dispatches the ROOT with `mr r3, r31`. The ROOT's own eleven blocks and its five
         *       recorders come from that one shared function, so kinds 50 and 52 cannot drift.
         *   (2) IT POISONS `HP_GLOB` WHOLE and seeds `HP_DST` from a DIFFERENT STREAM from `HP_SRC`
         *       and from the frame matrix: the loop writes `dst[i]` into the global BEFORE it
         *       concatenates, so "the global holds the ORIGINAL and the destination the PRODUCT" is
         *       a property of the INSTRUCTION ORDER and it is visible only because the two blocks
         *       start different.
         *   (3) IT SEEDS THE LOCKON TAIL so that the branch is not a silent no-op: one target, an
         *       entry with `+4 == 0` (no free) and `+8` a REAL record (no `mem_alloc`), so the only
         *       things the tail writes are the record's five floats and `entry->[4]` - both printed.
         *
         * **THE TAIL'S TWO CONJUNCTS ARE DRIVEN APART, AND THAT IS A MEASURED FIX.** The first version
         * set `self->0x7c` from the SAME bit as the equality (`obj == self->0x4 + 0x10`), so a
         * mutation that DROPPED the equality changed nothing at all - the second conjunct was false
         * on exactly the rows where the first was (trap (DDDD) in a new field: one bit driving two
         * conditions cannot say which one was read). MEASURED: that mutation read **0 differing**.
         * Now `self->0x7c` is NON-ZERO on every row except the last, whose equality is TRUE - so the
         * three reachable combinations are (equality true, target set) on rows 1 and 4, (equality
         * true, target ZERO) on row 7, and (equality false, target set) on rows 0/2/3/5/6. The
         * fourth, (false, zero), is implied and is not driven: it is the one cell where both guards
         * agree, and a case cannot separate guards that both say no.
         *
         * **AND THE LOCKON COUNT IS ONE ON EVERY ROW, WHICH TOOK TWO MEASUREMENTS.** The first
         * version of the fix above still read 0 differing, because `obj->0x104` - the number of
         * targets the lockon body walks - was ALSO driven from bit 3: on the rows where the equality
         * is false the count was 0, so a body that wrongly entered the tail looped zero times and
         * wrote nothing. Two different ties to one bit, found by the SAME mutation, one after the
         * other - trap (DDDD) twice in one field. With the count always 1, a wrong entry into the
         * tail writes the record and `entry->[4]` and is therefore a differing `la=`/`lt=`.
         *
         * `self->0x2f8`'s comparison is driven to a value that is NOT 4 (3) on the rows where bit 1
         * is clear, so a body that dropped that conjunct takes the arm and differs. */
        unsigned int cnt = tls_case_hp_count(index);
        unsigned int k, wm[TLS_CASE_WORDS], mt[12];
        /* `self` */
        for (i = 0; i < 0x100 / 4; ++i) store(TLS_CASE_HP_SELF + 4u * (unsigned int)i, 0xA5A5A5A5u);
        tls_case_hp_mtx(index, 1u, mt);
        for (i = 0; i < 12; ++i) store(TLS_CASE_HP_SELF + 0x30u + 4u * (unsigned int)i, mt[i]);
        tls_case_words(index * 31u + 1u, wm);          /* the three FLOAT fields' stream */
        store(TLS_CASE_HP_SELF + 0x04u,
              tls_case_hp_bit(index, 3u) ? (TLS_CASE_HP_OBJ - 0x10u) : 0u);   /* the tail's equality */
        store(TLS_CASE_HP_SELF + 0x6Cu, tls_case_hp_bit(index, 0u) ? 0x00000400u : 0u);
        /* THE THREE FLOAT FIELDS ARE MASKED TO FINITE VALUES, AND THAT IS A DERIVED-NOT-DRIVEN CELL
         * (trap (MMM), and trap (AAAA) in a new place).
         *
         * THE ALPHA AND THE VEC2 CROSS AN ARGUMENT REGISTER, and the two sides do not agree on what
         * an `lfs` of a NaN does: the oracle honours cpu.c's f32 -> f64 -> f32 round trip, which
         * QUIETS a signalling NaN (7F800001 becomes 7FC00000), while the port's `tls_bef32_ld` /
         * `tls_bef32_st` pair is BIT-PRESERVING - this layer's rule that a guest float is its
         * big-endian BYTES and not a C `float`. MEASURED on the first run: ONE case of 2 048 differed
         * and it differed ONLY in `la=`, the record's alpha word, 7F800001 against 7FC00000. Neither
         * model is wrong in isolation; the LOAD/STORE round trip of a NaN is simply not something
         * these two implementations specify the same way, and nothing in the body branches on it.
         *
         * So the case drives every float field as a FINITE number (`& 0x7F7FFFFF` clears the
         * exponent's top bit: no infinity, no NaN), and the cell that a NaN would exercise is DERIVED
         * and NOT DRIVEN - stated here rather than hidden by a mask whose reason nobody wrote down.
         *
         * THE FOUR MATRICES THIS BODY CONCATENATES ARE SMALL INTEGERS (`tls_case_hp_mtx`), which is
         * a separate decision with its own reason: `build/a7_third.py` recomputes this kind's whole
         * line, and it cannot reproduce cpu.c's `force_25_bit` + `correct_single_fma_tie` chain. With
         * integer operands every product and partial sum is exact, so the affine product is the same
         * bits under any association - and the third reading becomes a check on the BODY (which
         * operand pair, which arm, which order) instead of on the FPU. `PSMTXConcat`'s own arithmetic
         * stays covered bit-exactly by kinds 28/30 with random data. The ROOT's matrix
         * (`HP_GBL+0x15c`) is NOT restricted: this body only passes it on, and its effect lands in
         * `rd=`, which the third reading does not recompute (see `build/a7_third.py`). */
        store(TLS_CASE_HP_SELF + 0x70u, wm[12] & 0x7F7FFFFFu);  /* the alpha (`lfs f1, 112(r30)`) */
        store(TLS_CASE_HP_SELF + 0x74u, wm[13] & 0x7F7FFFFFu);  /* vec2[0] (`psq_l f1, 116(r30)`) */
        store(TLS_CASE_HP_SELF + 0x78u, wm[14] & 0x7F7FFFFFu);  /* vec2[1]                        */
        store(TLS_CASE_HP_SELF + 0x7Cu,
              (tls_case_hp_row(index) == TLS_CASE_HP_ROWS - 1u) ? 0u : TLS_CASE_HP_TARGET);
        store(TLS_CASE_HP_SELF + 0x80u, tls_case_hp_bit(index, 2u) ? TLS_CASE_HP_SRC : 0u);
        /* the destination: three matrices of their OWN stream, poisoned beyond them */
        for (i = 0; i < (int)TLS_CASE_HP_WORDS; ++i)
            store(TLS_CASE_HP_DST + 4u * (unsigned int)i, 0xA5A5A5A5u);
        for (k = 0; k < 3u; ++k) {
            tls_case_hp_mtx(index, 2u + k, mt);
            for (i = 0; i < 12; ++i) store(TLS_CASE_HP_DST + 0x30u * k + 4u * (unsigned int)i, mt[i]);
        }
        /* the alternate source: the same shape, a different stream again */
        for (i = 0; i < (int)TLS_CASE_HP_WORDS; ++i)
            store(TLS_CASE_HP_SRC + 4u * (unsigned int)i, 0xA5A5A5A5u);
        for (k = 0; k < 3u; ++k) {
            tls_case_hp_mtx(index, 5u + k, mt);
            for (i = 0; i < 12; ++i) store(TLS_CASE_HP_SRC + 0x30u * k + 4u * (unsigned int)i, mt[i]);
        }
        /* the GLOBAL array is an OUTPUT, so it is poisoned whole */
        for (i = 0; i < (int)TLS_CASE_HP_WORDS; ++i)
            store(TLS_CASE_HP_GLOB + 4u * (unsigned int)i, 0xA5A5A5A5u);
        /* the two pointer words' targets */
        for (i = 0; i < 0x340 / 4; ++i)
            store(TLS_CASE_HP_GBL + 4u * (unsigned int)i, 0xA5A5A5A5u);
        store(TLS_CASE_HP_GBL + 0x2F8u, tls_case_hp_bit(index, 1u) ? 4u : 3u);
        store(TLS_CASE_HP_GBL + 0x2FCu, TLS_CASE_HP_DIR);
        tls_case_words(index * 47u + 11u, wm);
        for (i = 0; i < 12; ++i) store(TLS_CASE_HP_GBL + 0x15Cu + 4u * (unsigned int)i, wm[i]);
        for (i = 0; i < 0x200 / 4; ++i)
            store(TLS_CASE_HP_DIR + 4u * (unsigned int)i, 0xA5A5A5A5u);
        tls_case_hp_mtx(index, 8u, mt);
        for (i = 0; i < 12; ++i) store(TLS_CASE_HP_DIR + 0x124u + 4u * (unsigned int)i, mt[i]);
        /* the lockon tail's one target: an entry that needs no allocation and takes no free path */
        store(TLS_CASE_HP_LIDX, 0u);
        store(TLS_CASE_HP_LPTR, TLS_CASE_HP_LHDR);
        for (i = 0; i < 0x20 / 4; ++i) store(TLS_CASE_HP_LHDR + 4u * (unsigned int)i, 0u);
        store(TLS_CASE_HP_LHDR + 0x0Cu, TLS_CASE_HP_ENT);
        store(TLS_CASE_HP_ENT + 0x04u, 0u);                  /* entry->[4]: the free's guard */
        store(TLS_CASE_HP_ENT + 0x08u, TLS_CASE_HP_LREC);    /* entry->[8]: a REAL record    */
        store(TLS_CASE_HP_ENT + 0x10u, 0u);                  /* the byte at +0x11 stays 0    */
        for (i = 0; i < 0x14 / 4; ++i)
            store(TLS_CASE_HP_LREC + 4u * (unsigned int)i, 0xA5A5A5A5u);
        /* THE HUD OBJECT, WHICH IS ALSO THE ROOT'S `self` */
        for (i = 0; i < 0x220 / 4; ++i)
            store(TLS_CASE_HP_OBJ + 4u * (unsigned int)i, 0xA5A5A5A5u);
        store(TLS_CASE_HP_OBJ + 0x38u, cnt);                     /* the loop's count            */
        store(TLS_CASE_HP_OBJ + 0x3Cu, TLS_CASE_HP_DST);         /* the destination array       */
        store(TLS_CASE_HP_OBJ + 0x50u, 0u);                      /* so the ROOT reads +0x178    */
        store(TLS_CASE_HP_OBJ + 0x178u, TLS_CASE_MD_IDX);        /* the ROOT's third argument   */
        store(TLS_CASE_HP_OBJ + 0x104u, 1u);   /* the lockon's target COUNT: one, ALWAYS - see below */
        store(TLS_CASE_HP_OBJ + 0x108u, TLS_CASE_HP_LPTR);
        store(TLS_CASE_HP_OBJ + 0x130u, TLS_CASE_HP_LIDX);
        /* THE TWO POINTER WORDS, AT THEIR OWN `.bss` ADDRESSES (0x8087EFB4 / 0x8087EF40, inside the
         * image's bss which runs 0x807C66C0..0x808893B0). The body loads a POINTER out of each, so
         * the case has to plant them where the body looks - exactly as AP-FG's kind 21 plants the
         * field-context singleton at ITS retail address, and for the same reason: the address is part
         * of the body's specification, not an argument.
         *
         * TRAP (RRRR) IS WHY THIS IS STATED RATHER THAN ASSUMED: a case that seeds a FIXED IMAGE
         * ADDRESS is a global side effect for the whole process. These two words are read by NO
         * other body in this layer (they are this body's only globals), so nothing can be ordered
         * wrongly around them - and the tracked test asserts BOTH the planted values and that
         * nothing else in the image moved. */
        store(0x8087EFB4u, TLS_CASE_HP_GBL);
        store(0x8087EF40u, TLS_CASE_HP_GLOB);
        tls_case_md_seed(index, store, TLS_CASE_HP_OBJ);
        return;
    }
    if (fn == TLS_CASE_INITUSER) {
        /* AP-GE: THE ENTRY CHAIN's table walk - and this arm sits FIRST for the reason thirteen
         * batches have now had to write down (traps (VV) and (TT)): the range arm below is closed
         * over 13..26, so a kind above it that is NOT handled here falls through to the generic
         * arm, prints a bare three-field line, and AGREES with the other side.
         *
         * It seeds the DOL's own `.ctors` at its own address, and it POISONS THE THREE FRAME WORDS
         * the two bodies are supposed to write. That poison is what makes "the stwu/save/restore
         * happened" a compared field: the values are the RETAIL's return addresses, the same on
         * every case, so without the poison a body that never stored would read the PREVIOUS
         * case's store and agree with itself.
         *
         * THE FRAME ADDRESS IS SHARED BY BOTH MODELS FOR THIS KIND, and only this kind, because the
         * frame word IS the payload. Trap (CCCC) forbids two models sharing a frame that ALIAS each
         * other; these two never coexist in one address space (the oracle keeps MEM1 in `s_ram`, the
         * probe maps it), and the check that they agree is the `2048 / differing: 0` run itself. */
        for (i = 0; i < (int)TLS_CASE_INIT_CTORMAX; ++i)
            store(TLS_CASE_INIT_CTORS + 4u * (unsigned int)i,
                  tls_case_init_slot(index, (unsigned int)i));
        tls_case_calls_reset();
        store(TLS_CASE_INIT_FRAME + 0x04u, 0xA5A5A5A5u);   /* __init_user's LR slot  */
        store(TLS_CASE_INIT_FRAME - 0x0cu, 0xA5A5A5A5u);   /* __init_cpp's LR slot   */
        store(TLS_CASE_INIT_FRAME - 0x14u, 0xA5A5A5A5u);   /* __init_cpp's r31 slot  */
        return;
    }
    if (fn == TLS_CASE_DEPTHGET) {
        /* AP-FK: the depth-sort container and the object its three accessors read. The KEY is
         * planted so that `(word & 0xFFFFFF) << 5` reproduces it exactly, with a junk top byte to
         * prove the mask; the FLAG is the LOW byte of a big-endian word at +0x1c, i.e. the byte at
         * +0x1f - AP-FG's trap (KK) read backwards, and the reason a `store(+0x1f, 1)` would be a
         * different case. The table's non-matching entries are the key XOR 1, so a hit can never be
         * an accident of two equal words. */
        unsigned int n, cls, flag, arg, key, k;
        int hit;
        tls_case_depth_params(index, &n, &hit, &cls, &flag, &arg, &key);
        for (i = 0; i < (int)(0x1B0u / 4u); ++i)
            store(TLS_CASE_DEPTH + 4u * (unsigned int)i, 0xA5A5A5A5u);
        store(TLS_CASE_DEPTH + 0x8u, n);
        for (k = 0; k < n; ++k)
            store(TLS_CASE_DEPTH + TLS_CASE_DEPTH_KEYOFF + 4u * k,
                  (hit >= 0 && k == (unsigned int)hit) ? key : (key ^ 1u));
        store(TLS_CASE_DEPTH_OBJ + 0x0cu, (key >> 5) | 0xAB000000u);
        store(TLS_CASE_DEPTH_OBJ + 0x14u, cls);
        store(TLS_CASE_DEPTH_OBJ + 0x1cu, flag & 1u);   /* byte at +0x1f */
        return;
    }
    if (fn == TLS_CASE_MTXCONCAT || fn == TLS_CASE_MCOPY || fn == TLS_CASE_MCONCAT) {
        /* AP-FL: two twelve-word operands and two poisoned destinations. The poison is what makes
         * a store the port OMITS a differing word instead of a leftover from the previous case
         * (AP-FB's digest rule): all twelve words of a Mtx are written by every one of these
         * bodies, so any surviving 0xA5A5A5A5 ^ word is a missing store with a visible position.
         *
         * THIS ARM MUST COME BEFORE `if (fn >= TLS_CASE_DTOR)` BELOW, and it did not on the first
         * run: ordinals 28-30 are >= DTOR, so the closure's seeding ran instead, the operands were
         * never written, and BOTH SIDES read the previous case's leftovers - 66 cases per kind,
         * `differing: 0`, and the MCOPY lines were twelve ZEROS because the stale block happened to
         * be zero. The comparison cannot see this class; READING THE EMITTED LINE is the
         * instrument (AP-FF trap (c), AP-FK trap (b), and now this one, in the WRITE arm rather
         * than the report arm). */
        unsigned int wb[TLS_CASE_WORDS];
        tls_case_matrix_b(index, wb);
        for (i = 0; i < 12; ++i) store(TLS_CASE_M + 4u * (unsigned int)i, w[i]);
        for (i = 0; i < 12; ++i) store(TLS_CASE_M2 + 4u * (unsigned int)i, wb[i]);
        for (i = 0; i < 12; ++i)
            store(TLS_CASE_MTX + 4u * (unsigned int)i, 0xA5A5A5A5u ^ w[i]);
        for (i = 0; i < 12; ++i)
            store(TLS_CASE_MTX2 + 4u * (unsigned int)i, 0xA5A5A5A5u ^ wb[i]);
        return;
    }
    if (fn == TLS_CASE_FOCUSMV) {
        /* AP-FM: three source matrices per array, one parent, and a 36-word POISONED destination.
         *
         * THIS ARM MUST SIT ABOVE `if (fn >= TLS_CASE_DTOR)` BELOW, and the reason is the measured
         * one from the arm above: ordinal 31 IS >= DTOR, so an arm placed below the range runs the
         * closure's seeding and `return`s with the operands never written - and then both sides
         * read the previous case's leftovers and AGREE. The poison is what makes a matrix the body
         * does not write (count 0, or the matrices past the count) a differing word rather than a
         * stale one, and there are two ways to leave one unwritten. */
        unsigned int wf[TLS_CASE_WORDS];
        int k;
        for (k = 0; k < (int)TLS_CASE_FOCUS_MTXS; ++k) {
            unsigned int off = 0x30u * (unsigned int)k;
            tls_case_focus_matrix(index, (unsigned int)k, 0u, wf);
            for (i = 0; i < 12; ++i) store(TLS_CASE_FOCUS_A + off + 4u * (unsigned int)i, wf[i]);
            tls_case_focus_matrix(index, (unsigned int)k, 1u, wf);
            for (i = 0; i < 12; ++i) store(TLS_CASE_FOCUS_B + off + 4u * (unsigned int)i, wf[i]);
        }
        tls_case_focus_parent(index, wf);
        for (i = 0; i < 12; ++i) store(TLS_CASE_FOCUS_P + 4u * (unsigned int)i, wf[i]);
        for (i = 0; i < (int)TLS_CASE_FOCUS_WORDS; ++i)
            store(TLS_CASE_FOCUS_OUT + 4u * (unsigned int)i, 0xA5A5A5A5u);
        return;
    }
    if (fn == TLS_CASE_FOCUSIDX) {
        /* AP-FO: four A matrices, four B matrices (the index addresses these), one parent, the four
         * index words, and the same 36-word poisoned destination as its sibling. */
        unsigned int wf[TLS_CASE_WORDS];
        int k;
        for (k = 0; k < 4; ++k) {
            unsigned int off = 0x30u * (unsigned int)k;
            tls_case_focusidx_words(index, (unsigned int)k, wf);
            for (i = 0; i < 12; ++i) store(TLS_CASE_FOCUS_A + off + 4u * (unsigned int)i, wf[i]);
            tls_case_focusidx_words(index, 4u + (unsigned int)k, wf);
            for (i = 0; i < 12; ++i) store(TLS_CASE_FOCUS_B + off + 4u * (unsigned int)i, wf[i]);
            store(TLS_CASE_FOCUS_IDX + 4u * (unsigned int)k, tls_case_focus_index(index, (unsigned int)k));
        }
        tls_case_focusidx_words(index, 8u, wf);
        for (i = 0; i < 12; ++i) store(TLS_CASE_FOCUS_P + 4u * (unsigned int)i, wf[i]);
        for (i = 0; i < (int)TLS_CASE_FOCUS_WORDS; ++i)
            store(TLS_CASE_FOCUS_OUT + 4u * (unsigned int)i, 0xA5A5A5A5u);
        return;
    }
    if (fn == TLS_CASE_ALLOC) {
        /* AP-FN: the context, seven vtables, their seven method addresses and the four case inputs.
         *
         * THE MUTEX POINTER (+0x1b0) IS ZERO IN EVERY COMPARISON CASE. `OSLockMutex`/`OSUnlockMutex`
         * are `bl`s, not recorded calls, so a case that took the mutex path would ask the PORT to
         * mutate a guest mutex through the platform's transcription while the ORACLE records an
         * event - a difference the line would show as a difference of the body. The mutex PATH is
         * proved separately by `code_test.c`'s `test_allocator`, which drives the platform's own
         * mutex and checks that it came back balanced (AP-FD's town precedent, same reason). */
        static const unsigned int off[7] = { 0x38u, 0xc8u, 0x138u, 0x150u, 0x168u, 0x180u, 0x198u };
        unsigned int guards = tls_case_alloc_guards(index);
        unsigned int k;
        tls_case_calls_reset();
        s_alloc_ans = tls_case_alloc_answers(index);
        for (i = 0; i < (int)(0x200u / 4u); ++i)
            store(TLS_CASE_ALLOC_OBJ + 4u * (unsigned int)i, 0u);
        store(TLS_CASE_ALLOC_OBJ + 0x0u, tls_case_alloc_mode(index));
        for (k = 0; k < TLS_CASE_ALLOC_N; ++k) {
            store(TLS_CASE_ALLOC_OBJ + off[k], TLS_CASE_ALLOC_VT(k));   /* the container's vtable */
            store(TLS_CASE_ALLOC_VT(k) + 0x0u, 0xA11C0000u);            /* its first word        */
            store(TLS_CASE_ALLOC_VT(k) + 0xcu, TLS_CASE_ALLOC_FN(k));   /* +0xc: the method      */
        }
        store(TLS_CASE_ALLOC_OBJ + 0x3cu, guards & 1u);                 /* the 0x38 guard        */
        store(TLS_CASE_ALLOC_OBJ + 0xccu, (guards >> 1) & 1u);          /* the 0xc8 guard        */
        store(TLS_CASE_ALLOC_OBJ + 0x1b0u, 0u);                         /* NO mutex (see above)  */
        return;
    }
    if (fn == TLS_CASE_MEMALLOC) {
        /* AP-FP: `mem_alloc`, the THIRD copy of the singleton's constructor plus the allocator tail.
         *
         * THIS ARM SITS ABOVE `if (fn >= TLS_CASE_DTOR)` FOR THE MEASURED REASON THE MATRIX AND
         * FOCUS ARMS DO: ordinal 34 is >= DTOR, so an arm below that range would run the closure's
         * seeding, `return`, and leave the singleton holding the PREVIOUS case's words - and both
         * sides would agree on those and print `differing: 0` (AP-FF trap (c), AP-FK trap (b),
         * AP-FM trap (VV), three times in this file already).
         *
         * THE CONTEXT IS POISONED ON THE COLD PATH AND PLANTED ON THE WARM ONE, and the asymmetry is
         * the case, not a convenience:
         *   COLD - the constructor is supposed to write 0x00..0x1b3 byte for byte, so a surviving
         *          poison word is a store the body omitted. The only words that legitimately keep
         *          the poison are +0x1b4..+0x1cb (the mutex BODY), which nothing reads while the
         *          mutex POINTER at +0x1b0 is 0 - and the case keeps it 0, because `OSLockMutex` is a
         *          platform transcription on the port's side and a recorded event on the model's.
         *   WARM  - the constructor must not run at all, so the seven region pointers have to be
         *          VALID before the allocator dereferences them (a poison there is a wild read), and
         *          the two guard words, the mode word and the answering set are the case's inputs.
         *
         * The three vtables and the two item tables are planted on BOTH paths, from the SAME values
         * the DTOR arm uses - the item entries stay small because their sums are byte counts the
         * stub's 0x2000-byte slices must hold, and slot +0xc of the field-context vtable is the
         * allocation stub, which is the one method that always ANSWERS. */
        static const unsigned int voff[7] = { 0x38u, 0xc8u, 0x138u, 0x150u, 0x168u, 0x180u, 0x198u };
        unsigned int hot = (tls_case_ma_cold(index) == 0u) ? 1u : 0u;
        unsigned int guards = tls_case_ma_guards(index);
        unsigned int k;

        tls_case_calls_reset();
        s_alloc_ans = tls_case_ma_answers(index);

        for (i = 0; i < 8; ++i) {
            unsigned int x = 1u + (w[i] & 3u);
            unsigned int y = 1u + ((w[i] >> 8) & 1u);
            store(TLS_G_LBL_80732048 + 8u * (unsigned int)i, x);
            store(TLS_G_LBL_80732048 + 8u * (unsigned int)i + 4u, y);
        }
        for (i = 0; i < 6; ++i) {
            unsigned int x = 1u + (w[i] & 3u);
            unsigned int y = 1u + ((w[i] >> 8) & 1u);
            store(TLS_G_LBL_80732088 + 8u * (unsigned int)i, x);
            store(TLS_G_LBL_80732088 + 8u * (unsigned int)i + 4u, y);
        }
        for (i = 0; i < 8; ++i)
            store(TLS_G_LBL_807785D8 + 4u * (unsigned int)i,
                  (i == 3) ? TLS_CASE_CAC_ALLOC : (0x80084E00u + 4u * (unsigned int)i));
        for (i = 0; i < 8; ++i)
            store(0x80778598u + 4u * (unsigned int)i, 0x80082A00u + 4u * (unsigned int)i);
        for (i = 0; i < 8; ++i)
            store(0x80778560u + 4u * (unsigned int)i, 0x80082B00u + 4u * (unsigned int)i);

        for (i = 0; i < (int)TLS_G_CTX_SIZE / 4; ++i)
            store(TLS_G_LBL_807C709C + 4u * (unsigned int)i, hot ? 0u : 0xA5A5A5A5u);
        if (hot) {
            for (k = 0; k < TLS_CASE_ALLOC_N; ++k) {
                store(TLS_G_LBL_807C709C + voff[k], TLS_CASE_ALLOC_VT(k));
                store(TLS_CASE_ALLOC_VT(k) + 0x0u, 0xA11C0000u);
                store(TLS_CASE_ALLOC_VT(k) + 0xcu, TLS_CASE_ALLOC_FN(k));
            }
            store(TLS_G_LBL_807C709C + 0x0u, tls_case_ma_mode(index));
            store(TLS_G_LBL_807C709C + 0x3cu, guards & 1u);
            store(TLS_G_LBL_807C709C + 0xccu, (guards >> 1) & 1u);
        }
        store(TLS_G_LBL_807C709C + 0x1b0u, 0u);                         /* NO mutex, either path */
        store(TLS_G_LBL_8087EF08, hot ? 0x01000000u : 0u);              /* the flag BYTE at +0   */
        /* the destructor-chain node, poisoned either way: the cold path's three stores are then
         * visible in the line, and the WARM path's silence about it is visible too */
        store(TLS_G_LBL_807C7090, 0xA5A5A5A5u);
        store(TLS_G_LBL_807C7090 + 4u, 0xA5A5A5A5u);
        store(TLS_G_LBL_807C7090 + 8u, 0xA5A5A5A5u);
        /* the two sub-allocation buffers the slicer memsets into */
        for (i = 0; i < 0x100; ++i)
            store(TLS_CASE_DUNGEON_MEM + 4u * (unsigned int)i, 0xA5A5A5A5u);
        return;
    }
    if (fn == TLS_CASE_MEMTEX) {
        /* AP-FQ: the lockon target-texture update.
         *
         * THE SINGLETON IS COLD AND ZEROED, so the case's FIRST `mem_alloc` builds the field context
         * and the constructor's two slicer calls become part of the log - which is deterministic and
         * self-contained: every case starts from the same state, whatever the case before it left.
         *
         * THE RECORD BLOCKS ARE POISONED, because `mem_alloc` hands out slices 2, 3 and 4 (the
         * constructor takes 0 and 1), and each record's five floats are written by the body. A store
         * the port omits therefore leaves a poison word in a place the line PRINTS (the `r` fields
         * read THROUGH `entry[8]`, so which slice a record got does not have to be predicted here).
         *
         * THE THREE ENTRIES ARE POISONED TOO, and that is what makes the TEST-FIRST loop and the
         * skip path visible: an entry the body never reaches keeps its 0xA5 pattern.
         *
         * THE MUTEX STAYS ZERO (`+0x1b0`), so `mem_alloc`'s allocator takes no lock - the same rule
         * kinds 25/26/32/34 follow. */
        unsigned int count = tls_case_mt_count(index);
        unsigned int k, j, x, y;
        tls_case_calls_reset();
        s_alloc_ans = 0u;

        for (i = 0; i < (int)TLS_G_CTX_SIZE / 4; ++i)
            store(TLS_G_LBL_807C709C + 4u * (unsigned int)i, 0u);
        store(TLS_G_LBL_807C709C + 0x1b0u, 0u);
        store(TLS_G_LBL_8087EF08, 0u);
        store(TLS_G_LBL_807C7090, 0xA5A5A5A5u);
        store(TLS_G_LBL_807C7090 + 4u, 0xA5A5A5A5u);
        store(TLS_G_LBL_807C7090 + 8u, 0xA5A5A5A5u);

        for (i = 0; i < 8; ++i) {
            x = 1u + (w[i] & 3u);
            y = 1u + ((w[i] >> 8) & 1u);
            store(TLS_G_LBL_80732048 + 8u * (unsigned int)i, x);
            store(TLS_G_LBL_80732048 + 8u * (unsigned int)i + 4u, y);
        }
        for (i = 0; i < 6; ++i) {
            x = 1u + (w[i] & 3u);
            y = 1u + ((w[i] >> 8) & 1u);
            store(TLS_G_LBL_80732088 + 8u * (unsigned int)i, x);
            store(TLS_G_LBL_80732088 + 8u * (unsigned int)i + 4u, y);
        }
        for (i = 0; i < 8; ++i)
            store(TLS_G_LBL_807785D8 + 4u * (unsigned int)i,
                  (i == 3) ? TLS_CASE_CAC_ALLOC : (0x80084E00u + 4u * (unsigned int)i));
        for (i = 0; i < 8; ++i)
            store(0x80778598u + 4u * (unsigned int)i, 0x80082A00u + 4u * (unsigned int)i);
        for (i = 0; i < 8; ++i)
            store(0x80778560u + 4u * (unsigned int)i, 0x80082B00u + 4u * (unsigned int)i);

        for (k = 0; k < 4u; ++k)                       /* slices 2..5: where the records land */
            for (j = 0; j < 0x40u; ++j)
                store(TLS_CASE_DUNGEON_MEM + k * TLS_CASE_DUNGEON_MEMSZ + 4u * j, 0xA5A5A5A5u);
        for (j = 0; j < 0x100u; ++j)
            store(TLS_CASE_MT_PRE + 4u * j, 0xA5A5A5A5u);
        for (j = 0; j < 0x40u; ++j)
            store(TLS_CASE_MT_OLD + 4u * j, 0xA5A5A5A5u);

        for (i = 0; i < (int)(0x140u / 4u); ++i)
            store(TLS_CASE_MT_SELF + 4u * (unsigned int)i, 0u);
        store(TLS_CASE_MT_SELF + 0x104u, count);
        store(TLS_CASE_MT_SELF + 0x108u, TLS_CASE_MT_PTRS);
        store(TLS_CASE_MT_SELF + 0x130u, TLS_CASE_MT_IDX);
        for (k = 0; k < TLS_CASE_MT_ENTS; ++k) {
            unsigned int cls = tls_case_mt_class(index, k);
            unsigned int ent = TLS_CASE_MT_ENT + k * TLS_CASE_MT_ENTSTRIDE;
            store(TLS_CASE_MT_IDX + 4u * k,
                  ((cls & 3u) == 0u) ? 0xFFFFFFFFu : ((cls & 3u) - 1u));   /* idx: -1, 0, 1, 2 */
            store(TLS_CASE_MT_PTRS + 4u * k, TLS_CASE_MT_OBJ + k * 0x20u);
            store(TLS_CASE_MT_OBJ + k * 0x20u + 0xcu, ent);      /* the +0xc BASE the body adds to */
            for (i = 0; i < 6; ++i)
                store(ent + 4u * (unsigned int)i, 0xA5A5A5A5u);
            store(ent + 0x08u, (cls & 0x04u) ? (TLS_CASE_MT_PRE + k * 0x20u) : 0u);
            /* THE BYTE AT +0x11 IS THE SECOND BYTE OF THE BIG-ENDIAN WORD AT +0x10 - bits 16..23 -
             * NOT ITS LOW BYTE. Storing 0x00000001 here would put the flag at +0x13 and the body's
             * `lbz r0, 17(r24)` would read 0 for ever: the free path would never run, and the
             * comparison would still read `differing: 0` over a path that never executed (AP-FG trap
             * (KK), and this batch's FIRST version of this arm did exactly that - 35 of the 56 cases
             * logged zero calls, which is what the shape count said). */
            store(ent + 0x10u, (cls & 0x08u) ? 0x00010000u : 0u);   /* the BYTE at +0x11 */
            store(ent + 0x04u, (((cls & 0x08u) != 0u) && ((cls & 0x10u) == 0u)) ? TLS_CASE_MT_OLD
                                                                              : 0u);
        }
        store(TLS_CASE_MT_VEC, w[0]);
        store(TLS_CASE_MT_VEC + 4u, w[1]);
        return;
    }
    if (fn == TLS_CASE_BLEND2 || fn == TLS_CASE_BLEND3) {
        /* AP-FR: the two matrix-blend loops.
         *
         * THIS ARM SITS ABOVE `if (fn >= TLS_CASE_DTOR)` FOR THE FOURTH TIME (AP-MF's matrix arms,
         * AP-FP's, AP-FQ's, and now this): ordinals 36 and 37 are >= DTOR, so an arm placed below
         * the range would run the closure's seeding, `return`, and leave BOTH SIDES reading the
         * previous case's records - and agreeing.
         *
         * THE RECORD IS BUILT WITH THE BODY'S OWN STRIDE (0x14 for the two-term blend, 0x1c for the
         * three-term one), not a comfortable 0x20: the stride is part of the body, and a case built
         * on a wider layout would read the second record from the wrong place for a body that got
         * the `addi` wrong - which is exactly the kind of thing that has to be a DIFF.
         *
         * The four source matrices are written whole; the destination's three matrices are poisoned
         * with a per-word pattern so a matrix the body does not write is a differing word, and so
         * is a matrix written twice. */
        unsigned int ws[TLS_CASE_WORDS];
        unsigned int ia, ib, ic;
        unsigned int count = tls_case_bl_count(index);
        unsigned int stride = (fn == TLS_CASE_BLEND2) ? 0x14u : 0x1cu;
        int k;

        for (k = 0; k < 4; ++k) {
            unsigned int off = 0x30u * (unsigned int)k;
            tls_case_bl_src(index, (unsigned int)k, ws);
            for (i = 0; i < 12; ++i) store(TLS_CASE_BLEND_SRC + off + 4u * (unsigned int)i, ws[i]);
        }
        tls_case_bl_idx(index, &ia, &ib, &ic);
        for (k = 0; k < (int)count; ++k) {           /* only the RECORDS the loop reaches */
            unsigned int rec = TLS_CASE_BLEND_REC + stride * (unsigned int)k;
            unsigned int kk = (unsigned int)k;
            for (i = 0; i < 8; ++i) store(rec + 4u * (unsigned int)i, 0xA5A5A5A5u);
            store(rec + 0x04u, (ia + kk) & 3u);      /* index A: a WORD, scaled by 0x30 in the body */
            store(rec + 0x08u, tls_case_bl_weight(index, 0u + kk));
            store(rec + 0x0cu, (ib + kk) & 3u);
            store(rec + 0x10u, tls_case_bl_weight(index, 1u + kk));
            if (fn == TLS_CASE_BLEND3) {
                store(rec + 0x14u, (ic + kk) & 3u);
                store(rec + 0x18u, tls_case_bl_weight(index, 2u + kk));
            }
        }
        /* the record PAST the count keeps a recognisable pattern, so a loop that runs once too far
         * reads garbage AND writes an extra matrix - two differing fields instead of one */
        for (i = 0; i < 0x10; ++i)
            store(TLS_CASE_BLEND_REC + stride * (unsigned int)count + 4u * (unsigned int)i,
                  0x5A5A5A5Au);
        for (i = 0; i < (int)TLS_CASE_BLEND_WORDS; ++i)
            store(TLS_CASE_BLEND_OUT + 4u * (unsigned int)i, 0xA5A5A5A5u);
        return;
    }
    if (fn == TLS_CASE_DCZERO) {
        /* AP-FR: the poisoned block, then nothing else - the case is the two arguments, and the
         * block has to be poisoned BEFORE the call so that "the body zeroed the right blocks" is a
         * comparison and not a coincidence with whatever was there. */
        for (i = 0; i < (int)(TLS_CASE_DCZ_BYTES / 4u); ++i)
            store(TLS_CASE_DCZ + 4u * (unsigned int)i, 0xA5A5A5A5u ^ w[i & 15u]);
        return;
    }
    if (fn == TLS_CASE_EVMGR) {
        /* AP-FR: the getter. `self->[4]` is either 0 or the address of a real block - NEVER a
         * poisoned pointer: a wild read is a fault in the harness, not a case (AP-FN trap (RR)).
         * The block carries a generated word at +0x6c and a DIFFERENT one at +0x68, so "the offset
         * is 0x6c" is a compared difference rather than an assumption. */
        unsigned int tgt = TLS_CASE_EVMGR_TGT;
        for (i = 0; i < 0x80u / 4u; ++i) store(tgt + 4u * (unsigned int)i, 0x5A5A5A5Au);
        store(tgt + 0x68u, tls_case_ev_word68(index));
        store(tgt + 0x6cu, tls_case_ev_word(index));
        store(TLS_CASE_EVMGR_SELF + 0x00u, 0xE7E70000u);
        store(TLS_CASE_EVMGR_SELF + 0x04u,
              tls_case_ev_null(index) ? 0u : tgt);               /* the one slot the body loads */
        store(TLS_CASE_EVMGR_SELF + 0x08u, tls_case_ev_word(index) ^ 0xFFFFFFFFu);
        return;
    }
    if (fn == TLS_CASE_RADARMV || fn == TLS_CASE_RADARB) {
        /* AP-FS: the two radar loops reuse the AP-FM/AP-FO operand blocks - four source matrices in
         * each of A and B, one parent, four index words, and the same 36-word POISONED destination.
         *
         * THIS ARM SITS ABOVE `if (fn >= TLS_CASE_DTOR)` FOR THE FIFTH TIME: ordinals 40 and 41 are
         * >= DTOR, so an arm below the range would run the closure's seeding, `return`, and leave
         * both sides reading the previous case's operands - and agreeing.
         *
         * The poison is what makes a body that writes one matrix too many (or too few) a differing
         * word: count 0 must leave all 36 words at 0xA5A5A5A5. */
        unsigned int wf[TLS_CASE_WORDS];
        int k;
        for (k = 0; k < 4; ++k) {
            unsigned int off = 0x30u * (unsigned int)k;
            tls_case_focusidx_words(index, (unsigned int)k, wf);
            for (i = 0; i < 12; ++i) store(TLS_CASE_FOCUS_A + off + 4u * (unsigned int)i, wf[i]);
            tls_case_focusidx_words(index, 4u + (unsigned int)k, wf);
            for (i = 0; i < 12; ++i) store(TLS_CASE_FOCUS_B + off + 4u * (unsigned int)i, wf[i]);
            store(TLS_CASE_FOCUS_IDX + 4u * (unsigned int)k, tls_case_rd_index(index, (unsigned int)k));
        }
        tls_case_focusidx_words(index, 8u, wf);
        for (i = 0; i < 12; ++i) store(TLS_CASE_FOCUS_P + 4u * (unsigned int)i, wf[i]);
        for (i = 0; i < (int)TLS_CASE_FOCUS_WORDS; ++i)
            store(TLS_CASE_FOCUS_OUT + 4u * (unsigned int)i, 0xA5A5A5A5u);
        return;
    }
    if (fn == TLS_CASE_DMAWAIT) {
        /* AP-FS: this body's subject is HID2, and the DRIVER seeds it (the case cannot: `store`
         * writes guest memory, and HID2 is a modelled SPR). The three words here are the published
         * model state, zeroed first so a driver that forgot to publish is a differing line. */
        store(TLS_CASE_MODEL + 0x0u, 0u);
        store(TLS_CASE_MODEL + 0x4u, 0u);
        store(TLS_CASE_MODEL + 0x8u, 0u);
        return;
    }
    if (fn == TLS_CASE_ARBLEND) {
        /* AP-FT: the accumulating radar leaf. The record array is the SAME 0x14-stride layout AP-FR's
         * two blend loops use (`+4` index, `+8` weight, `+0xc` index, `+0x10` weight) - the retail
         * really does share it across the three bodies - and the source is ONE four-matrix array,
         * because both indices address the same base. The destination is the same 36-word poisoned
         * block, so count 0 must leave all of it at 0xA5A5A5A5.
         *
         * THIS ARM SITS ABOVE `if (fn >= TLS_CASE_DTOR)` FOR THE SIXTH TIME: ordinal 43 is >= DTOR,
         * so an arm below the range would run the closure's seeding, `return`, and leave both sides
         * reading the previous case's operands - and agreeing. */
        unsigned int wf[TLS_CASE_WORDS];
        unsigned int count = tls_case_ar_count(index);
        int k;
        for (k = 0; k < 4; ++k) {
            unsigned int off = 0x30u * (unsigned int)k;
            tls_case_focusidx_words(index, 4u + (unsigned int)k, wf);
            for (i = 0; i < 12; ++i) store(TLS_CASE_FOCUS_B + off + 4u * (unsigned int)i, wf[i]);
        }
        for (k = 0; k < (int)count; ++k) {
            unsigned int rec = TLS_CASE_BLEND_REC + 0x14u * (unsigned int)k;
            for (i = 0; i < 5; ++i) store(rec + 4u * (unsigned int)i, 0xA5A5A5A5u);
            store(rec + 0x04u, tls_case_ar_index(index, 0u));      /* idx1 -> src + idx*0x30 */
            store(rec + 0x08u, tls_case_bl_weight(index, 0u));     /* w1                     */
            store(rec + 0x0cu, tls_case_ar_index(index, 1u));      /* idx2                   */
            store(rec + 0x10u, tls_case_bl_weight(index, 1u));     /* w2                     */
        }
        for (i = 0; i < (int)TLS_CASE_FOCUS_WORDS; ++i)
            store(TLS_CASE_FOCUS_OUT + 4u * (unsigned int)i, 0xA5A5A5A5u);
        return;
    }
    if (fn == TLS_CASE_ARBLEND3) {
        /* AP-FU: the three-term leaf. The SAME four-matrix source block, the SAME 0x1c/0x14-style
         * record array (this body's stride is 0x1c and its fields are +4/+8, +0xc/+0x10, +0x14/+0x18,
         * i.e. AP-FR's record with the third pair the wider stride exists for), and the SAME 36-word
         * poisoned destination - but the destination is reached through a POINTER WORD, which the
         * case must seed and which is compared on its own (`pp=` in the report).
         *
         * ALL THREE RECORDS ARE WRITTEN even when `count` is smaller, because a record the body must
         * not read is a memory the case should not leave stale: a body that read one record too many
         * then writes a real blend into a matrix the compared region shows, instead of reading
         * whatever the previous case left there.
         *
         * THIS ARM SITS ABOVE `if (fn >= TLS_CASE_DTOR)` FOR THE SEVENTH TIME: ordinal 44 is >= DTOR,
         * so an arm below the range would run the closure's seeding, `return`, and leave both sides
         * reading the previous case's operands - and agreeing. */
        unsigned int wf[TLS_CASE_WORDS];
        int k;
        for (k = 0; k < 4; ++k) {
            unsigned int off = 0x30u * (unsigned int)k;
            tls_case_focusidx_words(index, 4u + (unsigned int)k, wf);
            for (i = 0; i < 12; ++i) store(TLS_CASE_FOCUS_B + off + 4u * (unsigned int)i, wf[i]);
        }
        for (k = 0; k < 3; ++k) {
            unsigned int rec = TLS_CASE_BLEND_REC + 0x1cu * (unsigned int)k;
            for (i = 0; i < 7; ++i) store(rec + 4u * (unsigned int)i, 0xA5A5A5A5u);
            store(rec + 0x04u, tls_case_ac_index(index, 0u));      /* idxA -> src + idx*0x30 */
            store(rec + 0x08u, tls_case_bl_weight(index, 0u));     /* wA                     */
            store(rec + 0x0cu, tls_case_ac_index(index, 1u));      /* idxB                   */
            store(rec + 0x10u, tls_case_bl_weight(index, 1u));     /* wB                     */
            store(rec + 0x14u, tls_case_ac_index(index, 2u));      /* idxC                   */
            store(rec + 0x18u, tls_case_bl_weight(index, 2u));     /* wC                     */
        }
        store(TLS_CASE_AC_PP, TLS_CASE_FOCUS_OUT);                 /* the pointer the body advances */
        for (i = 0; i < (int)TLS_CASE_FOCUS_WORDS; ++i)
            store(TLS_CASE_FOCUS_OUT + 4u * (unsigned int)i, 0xA5A5A5A5u);
        return;
    }
    if (fn == TLS_CASE_ARBLEND4) {
        /* AP-FX: the FOUR-term leaf. The same four-matrix source block and the same 36-word poisoned
         * destination as AP-FU's three-term kind, the same pointer word (`TLS_CASE_AC_PP`, seeded
         * here so a kind-49 case never inherits a kind-44 case's value) - and a RECORD ARRAY OF ITS
         * OWN, at stride 0x24 with FOUR index/weight pairs at +0x04/+0x08, +0x0c/+0x10,
         * +0x14/+0x18 and +0x1c/+0x20.
         *
         * THE STRIDE IS WHY THE BLOCK IS NEW: three 0x24 records are 0x6C bytes and AP-FR's
         * `TLS_CASE_BLEND_REC` is 0x60 before the next block starts, so reusing it would write into
         * `TLS_CASE_BLEND_SRC` and the source matrices would be the case's own record data.
         *
         * ALL THREE RECORDS ARE WRITTEN even when `count` is smaller, for AP-FU's reason: a record
         * the body must not read is a memory the case should not leave stale, so a body that read
         * one record too many writes a real blend into a matrix the compared region shows.
         *
         * THIS ARM SITS ABOVE `if (fn >= TLS_CASE_DTOR)` FOR THE TENTH TIME: ordinal 49 is >= DTOR,
         * so an arm below the range would run the closure's seeding, `return`, and leave both sides
         * reading the previous case's operands - and agreeing. */
        unsigned int wf[TLS_CASE_WORDS];
        int r, k;
        for (k = 0; k < 4; ++k) {
            unsigned int off = 0x30u * (unsigned int)k;
            tls_case_focusidx_words(index, 4u + (unsigned int)k, wf);
            for (i = 0; i < 12; ++i) store(TLS_CASE_FOCUS_B + off + 4u * (unsigned int)i, wf[i]);
        }
        for (r = 0; r < (int)TLS_CASE_A4_WORDS; ++r)
            store(TLS_CASE_A4_REC + 4u * (unsigned int)r, tls_case_a4_word(index, (unsigned int)r));
        store(TLS_CASE_AC_PP, TLS_CASE_FOCUS_OUT);                 /* the pointer the body advances */
        for (i = 0; i < (int)TLS_CASE_FOCUS_WORDS; ++i)
            store(TLS_CASE_FOCUS_OUT + 4u * (unsigned int)i, 0xA5A5A5A5u);
        return;
    }
    if (fn == TLS_CASE_MODELMTX) {
        /* AP-FY: THE ROOT. Six planted blocks, and every one of them is read by a different branch:
         *
         *   `MD_SELF`  the model object - +0x58 the destination POINTER WORD (the case seeds it and
         *              the report prints it), +0x5c poisoned because the body writes it, +0x20c the
         *              flag word, and the TWO sub-contexts (`+0x164` and `+0x1c4`) each with their
         *              `+4` (fn_80476130's input) and `+8` (the sub-block pointer) planted.
         *   `MD_CTX`   `fn_8008D784`'s answer: only `+0x48` is read (the sub-context index), and it
         *              is 0 so the default path lands on `self+0x164`.
         *   `MD_SUB`   `*(r30+8)`: `+0x38` -> MD_DEF and `+0x44` -> the focus call's count, and
         *              `+0x6c` -> MD_R5 for `fn_80476130`.
         *   `MD_DEF`   the two loops' and the pipeline's counts and pointers. **THE TWO HALVES GET
         *              DIFFERENT FIELDS**: in the `r25 == 1` half `+0x20`/`+0x28` are the focus
         *              pipeline's CURSORS and `+0x30` is the fourth body's RECORD pointer, while in
         *              the `r25 == 0` half all three are RECORD pointers - so `+0x1c` carries
         *              `fn_8009A0F8`'s count in one half and `fn_800909B0`'s in the other.
         *   `MD_REC14/1C/24`  three record blocks, one per pipeline body's STRIDE (0x14 / 0x1c /
         *              0x24 bytes), because one block cannot serve all three.
         *   `MD_DST`   the destination, POISONED whole. Twelve matrices is the worst case:
         *              `fn_8009A504` writes `count` of them, the copy loop `count` more, and the
         *              pipeline's last three bodies `count` each.
         *
         * THE LOCKED CACHE IS SEEDED with AP-FW's stride-7 pattern, because the `r25 == 1` half's
         * `fn_8009A2C0` reads its records from `0xE0001800` and `fn_8009A0F8` is given count 0 -
         * one locked-cache buffer can hold one stride's pattern, not two.
         *
         * THIS ARM SITS ABOVE `if (fn >= TLS_CASE_DTOR)` FOR THE ELEVENTH TIME.
         *
         * AP-GG: THE ELEVEN BLOCKS MOVED INTO `tls_case_md_seed` ABOVE, because this batch gave the
         * ROOT a SECOND caller (kind 52's `atn_HUD_projectWorldPoints` hands its object to the ROOT
         * as the ROOT's own `self`). What is left here is what belongs to THIS kind: the poison of
         * its own `self` block. `self+0x58`/`+0x20c`/`+0x164`/`+0x1c4` are the helper's, and the
         * `wf`/`cnt`/`armed`/`huge` locals went with the code. */
        for (i = 0; i < 0x220 / 4; ++i) store(TLS_CASE_MD_SELF + 4u * (unsigned int)i, 0xA5A5A5A5u);
        tls_case_md_seed(index, store, TLS_CASE_MD_SELF);
        return;
    }
    if (fn == TLS_CASE_LCDMAOUT || fn == TLS_CASE_LCDMAIN) {
        /* AP-FV: the two DMA programmers take three arguments and write two words; AP-GC added the
         * transfer, so the case now OWNS the two memory blocks the run moves bytes between and
         * seeds them WHOLE, with two independent patterns - what the copy leaves untouched is what
         * proves the LENGTH, and which pattern ends up on the other side is what proves the
         * DIRECTION (docs §36.3).
         *
         * THIS ARM SITS ABOVE `if (fn >= TLS_CASE_DTOR)` FOR THE EIGHTH TIME: ordinals 45 and 46 are
         * >= DTOR, so an arm below the range would run the closure's seeding, `return`, and leave
         * both sides reading the previous case's operands - and agreeing.
         *
         * The six published words are POISONED here so a driver that forgot to publish them is a
         * differing line rather than a stale match. */
        unsigned int i;
        for (i = 0; i < TLS_CASE_LCDMA_BYTES / 4u; ++i) {
            store(TLS_CASE_LCDMA_RAM + 4u * i, tls_case_lcdma_word(0u, i));
            store(TLS_CASE_LCDMA_LC  + 4u * i, tls_case_lcdma_word(1u, i));
        }
        for (i = 0; i < 6u; ++i)
            store(TLS_CASE_DMA_ST + 4u * i, 0xFFFFFFFFu);
        return;
    }
    if (fn == TLS_CASE_FPA || fn == TLS_CASE_FPB) {
        /* AP-FW: the focus pipeline, re-cased by AP-GC so the records ARRIVE BY DMA. The source
         * matrix array is the same four-matrix block AP-FR/AP-FT use, and the destination is a
         * 0x800-byte poisoned block because the body writes up to 40 matrices and the digest covers
         * what it must not have written.
         *
         * THE RECORD ARRAY IS SEEDED IN MAIN MEMORY AND THE LOCKED-CACHE BUFFERS ARE POISONED:
         * before AP-GC the case planted the arrays straight into the locked cache because nothing
         * moved them. A correct transfer puts exactly those bytes back, so every compared value is
         * unchanged - and a transfer that does NOT happen now shows up as poison.
         *
         * THIS ARM SITS ABOVE `if (fn >= TLS_CASE_DTOR)` FOR THE NINTH TIME: ordinals 47/48 are
         * >= DTOR, so an arm below the range would run the closure's seeding, `return`, and leave
         * both sides reading the previous case's operands - and agreeing. */
        unsigned int wf[TLS_CASE_WORDS];
        unsigned int stride = tls_case_fp_stride((unsigned int)fn);
        unsigned int sec, r, k, b;
        int j;
        for (sec = 0; sec < 2u; ++sec)
            for (r = 0; r < TLS_CASE_FP_MAXREC; ++r)
                for (k = 0; k < stride; ++k)
                    store(TLS_CASE_FP_REC + 4u * (sec * 32u * stride + r * stride + k),
                          tls_case_fp_word(index, (unsigned int)fn, r, k));
        /* THE LOCKED CACHE IS SEEDED WITH A VALID-BUT-DIFFERENT RECORD PATTERN, NOT POISON, AND
         * THAT IS LOAD-BEARING. The blend scales a record's INDEX word by 0x30 with NO bound check
         * (`lwz r7, 4(r3) ; mulli`), so a statement that failed to arrive leaves an index that is a
         * WILD READ: the harness CRASHES instead of printing a differing line. That is trap (RR)
         * and AP-FX's (BBBB) in a new place - "seeding the whole block turns a crash into a
         * differing word". MEASURED: with 0xA5A5A5A5 here, three of the five mutations in
         * `build/a5_mutations.py` were read as a crash rather than as a differing line.
         *
         * EACH OF THE THREE BUFFERS IS SEEDED ON ITS OWN RECORD GRID, because the body reads from
         * `base[i] + (cursor & 31) * stride` and the second buffer is NOT on the first's grid:
         * 0x1BA0 - 0x1800 = 0x3A0 is 4 mod 28, so one continuous pattern would put a WEIGHT where
         * the body reads an index and the crash would come back (measured - the first version of
         * this seed did exactly that). */
        for (b = 0; b < 3u; ++b) {
            unsigned int recbase = TLS_CASE_LCREC + ((b == 0u) ? 0u : ((b == 1u) ? 0x2A0u : 0x3A0u));
            for (r = 0; r < TLS_CASE_FP_MAXREC; ++r)
                for (k = 0; k < stride; ++k)
                    store(recbase + 4u * (r * stride + k),
                          tls_case_fp_word(index + 1u, (unsigned int)fn, r, k));
        }
        for (j = 0; j < 4; ++j) {
            unsigned int off = 0x30u * (unsigned int)j;
            tls_case_focusidx_words(index, 4u + (unsigned int)j, wf);
            for (i = 0; i < 12; ++i) store(TLS_CASE_FOCUS_B + off + 4u * (unsigned int)i, wf[i]);
        }
        for (i = 0; i < (int)TLS_CASE_FP_DSTWORDS; ++i)
            store(TLS_CASE_FP_DST + 4u * (unsigned int)i, 0xA5A5A5A5u);
        store(TLS_CASE_FP_PP, TLS_CASE_FP_DST);        /* A2C0 dereferences it; A0F8 ignores it */
        return;
    }
    if (fn >= TLS_CASE_DTOR) {
        /* ---- AP-FG: the destructor's closure ------------------------------------------------
         * Plant everything the five bodies read, so neither side depends on the image except where
         * the test says so:
         *   the two 8-byte-entry tables the two sub-containers' sizes are summed from,
         *   the three vtables `field_initContext`/`fn_80082970` store addresses of (with slot +0xc
         *   of the field-context vtable pointing at the allocation stub),
         *   the one-shot flag byte, and the scratch block/buffers.
         * The table entries are kept SMALL (x in 1..4, y in 1..3) because the sum is a byte count
         * the stub buffer has to hold: 8 * (3*(4*32+4)) = 3 264 bytes worst case. */
        unsigned int m = index / (unsigned int)TLS_CASE_KINDS;
        for (i = 0; i < 8; ++i) {
            unsigned int x = 1u + (w[i] & 3u);
            unsigned int y = 1u + ((w[i] >> 8) & 1u);
            store(TLS_G_LBL_80732048 + 8u * (unsigned int)i, x);
            store(TLS_G_LBL_80732048 + 8u * (unsigned int)i + 4u, y);
        }
        for (i = 0; i < 6; ++i) {
            unsigned int x = 1u + (w[i] & 3u);
            unsigned int y = 1u + ((w[i] >> 8) & 1u);
            store(TLS_G_LBL_80732088 + 8u * (unsigned int)i, x);
            store(TLS_G_LBL_80732088 + 8u * (unsigned int)i + 4u, y);
        }
        /* the field-context vtable (stored at ctx+0x138/+0x150 by field_initContext) */
        for (i = 0; i < 8; ++i)
            store(TLS_G_LBL_807785D8 + 4u * (unsigned int)i,
                  (i == 3) ? TLS_CASE_CAC_ALLOC : (0x80084E00u + 4u * (unsigned int)i));
        /* the two sub-containers' vtables at ctx+0x38 and ctx+0xc8 */
        for (i = 0; i < 8; ++i)
            store(0x80778598u + 4u * (unsigned int)i, 0x80082A00u + 4u * (unsigned int)i);
        for (i = 0; i < 8; ++i)
            store(0x80778560u + 4u * (unsigned int)i, 0x80082B00u + 4u * (unsigned int)i);
        /* the one-shot flag: cold on odd ordinals, so the constructor path runs half the time.
         * The body tests the BYTE at the address (`lbz`), and `store` writes big-endian WORDS, so
         * the byte lives in the word's TOP byte - writing 0x00000001 here would put it at +3 and
         * the body would read 0. (Measured: that is exactly what the first run of this batch
         * showed, as `flag=01` on the reference and `flag=00` on the port.) */
        store(TLS_G_LBL_8087EF08, (m & 1u) ? 0x00000000u : 0x01000000u);
        /* the destructor-chain node the port's transcription writes three guest words into */
        store(TLS_G_LBL_807C7090, 0xA5A5A5A5u);
        store(TLS_G_LBL_807C7090 + 4u, 0xA5A5A5A5u);
        store(TLS_G_LBL_807C7090 + 8u, 0xA5A5A5A5u);
        /* the block kind 21 describes, and kind 20's sub-container metadata */
        for (i = 0; i < 0x1cc / 4; ++i) store(TLS_CASE_DUNGEON + 4u * (unsigned int)i, 0u);
        store(TLS_CASE_DUNGEON + 0x138u, TLS_G_LBL_807785D8);
        store(TLS_CASE_DUNGEON + 0x150u, TLS_G_LBL_807785D8);
        store(TLS_CASE_DUNGEON + 0x40u, TLS_G_LBL_80732048);
        store(TLS_CASE_DUNGEON + 0x44u, 8u);
        store(TLS_CASE_DUNGEON + 0xd0u, TLS_G_LBL_80732088);
        store(TLS_CASE_DUNGEON + 0xd4u, 6u);
        /* THE SINGLETON ITSELF, because the DTOR kind's WARM path hands it straight to
         * `town_updateInteractionPoints`, which dereferences all seven of its sub-container
         * pointers. A zero there is a dereference of address 0x18 - measured, and it is what the
         * first run of this batch did. So the context is zeroed and its seven region pointers are
         * planted, in town's own (non-ascending) order. */
        for (i = 0; i < (int)TLS_G_CTX_SIZE / 4; ++i)
            store(TLS_G_LBL_807C709C + 4u * (unsigned int)i, 0u);
        for (i = 0; i < 7; ++i)
            store(TLS_G_LBL_807C709C + tls_case_region_off[i],
                  (i % 3 == 0) ? TLS_G_LBL_80778598
                               : ((i % 3 == 1) ? TLS_G_LBL_80778560 : TLS_G_LBL_807785D8));
        store(TLS_G_LBL_807C709C + 0x1b0u, 0u);      /* no mutex on the comparison path */
        for (i = 0; i < 5; ++i) store(TLS_CASE_DUNGEON_BLK + 4u * (unsigned int)i, 0xA5A5A5A5u);
        /* POISON the two sub-allocation buffers, so an allocator write the port omits is a differing
         * word rather than a leftover from the previous case (AP-FB's digest rule). */
        for (i = 0; i < 0x100; ++i)
            store(TLS_CASE_DUNGEON_MEM + 4u * (unsigned int)i, 0xA5A5A5A5u);
        /* kind 22 takes the cache header's INITIALISATION path on even ordinals */
        store(0x807C80B0u + 4u, (m & 1u) ? 0x1000u : 0u);
        /* AP-FH: the free-list tail `fn_8022ADB8` walks. `payload + 0x1c0` is the FIRST link: 0 ends
         * the walk in one step, and a node whose own `+8` is 0 ends it in two. Both are planted,
         * alternating by ordinal, and the words around them are ZERO rather than poisoned because the
         * walk reads through them - a walk that read the wrong offset would run into the poison and
         * fault, which is a loud failure rather than a silent pass. */
        for (i = 0; i < 0x1d0 / 4; ++i) store(TLS_CASE_DUNGEON_CHAIN + 4u * (unsigned int)i, 0u);
        for (i = 0; i < 4; ++i) store(TLS_CASE_DUNGEON_NODE2 + 4u * (unsigned int)i, 0u);
        store(TLS_CASE_DUNGEON_CHAIN + 0x1c0u, (m & 1u) ? TLS_CASE_DUNGEON_NODE2 : 0u);
        /* AP-FH: the arena payloads `dungeon_destroyContext` releases through `fn_80084E78` - the
         * singleton's five field contexts, at each one's `+0x14`. Half of them point at the chain and
         * half are null, so both branches of the release are covered in one case. */
        if (fn == TLS_CASE_DESTROY || fn == TLS_CASE_RELEASE) {
            static const unsigned int foff[5] = { 0x138u, 0x150u, 0x168u, 0x180u, 0x198u };
            for (i = 0; i < 5; ++i)
                store(TLS_G_LBL_807C709C + foff[i] + 0x14u,
                      ((m >> (unsigned int)i) & 1u) ? TLS_CASE_DUNGEON_CHAIN : 0u);
            /* RELEASE runs on the zeroed scratch context, so its own `+0x14` must be a valid chain
             * or null - it is the payload `fn_80084E78` walks. */
            store(TLS_CASE_DUNGEON + 0x14u,
                  ((m >> 5) & 1u) ? TLS_CASE_DUNGEON_CHAIN : 0u);
        }
        /* AP-FJ: the locked-cache enable. The scratchpad is POISONED across its whole 64 KiB,
         * because the body zeroes only its first 16 KiB (512 x 32 B) - a body that zeroed the whole
         * region, or that wrote at the wrong base, is a differing word and a differing digest. The
         * MODEL state (HID2/MSR/tags) is not memory and is seeded by each arm below, from the
         * shared `tls_case_lc_*` functions. */
        if (fn == TLS_CASE_LCENABLE) {
            for (i = 0; i < (int)(TLS_CASE_LOCKED_SIZE / 4u); ++i)
                store(TLS_CASE_LOCKED + 4u * (unsigned int)i, 0xA5A5A5A5u);
        }
        tls_case_calls_reset();
        return;
    }
    if (fn == TLS_CASE_MTXMULTVEC) {
        for (i = 0; i < 12; ++i) store(TLS_CASE_M + 4u * (unsigned int)i, w[i]);
        for (i = 0; i < 3; ++i) store(TLS_CASE_SRC + 4u * (unsigned int)i, w[12 + i]);
    } else if (fn == TLS_CASE_MTXQUAT) {
        for (i = 0; i < 4; ++i) store(TLS_CASE_Q + 4u * (unsigned int)i, w[i]);
    } else if (fn == TLS_CASE_GAUGE_INIT) {
        /* the object is OUTPUT only: poison it so a store the port omits is a differing word */
        for (i = 0; i < 12; ++i)
            store(TLS_CASE_OBJ + 4u * (unsigned int)i, 0xA5A5A5A5u ^ w[i]);
    } else if (fn == TLS_CASE_VTXHOOK) {
        store(TLS_G_LBL_807CA2D8, 0x5A5A5A5Au);          /* the OLD hook, which the call replaces */
    } else if (fn == TLS_CASE_NETSDK) {
        store(TLS_G_LBL_807C2710 + 0x68u, w[0]);
        store(TLS_G_LBL_807C2710 + 0x6cu, w[1]);
        for (i = 0; i < 4; ++i) store(TLS_CASE_OBJ + 4u * (unsigned int)i, 0xA5A5A5A5u);
    } else if (fn == TLS_CASE_AUDIO_F || fn == TLS_CASE_AUDIO_U) {
        /* half the cases take the ZERO branch, half the payload branch; the payload carries w[1]'s
         * pattern, which on every 8th case is one of the specials (so the lfs path sees NaN/inf) */
        store(TLS_G_LBL_807C9AA0 + 0xa0u, (index & 1u) ? 0u : (w[0] | 1u));
        store(TLS_G_LBL_807C9AA0 + 0x4cu, w[1]);
        store(TLS_G_LBL_807C9AA0 + 0x50u, w[2]);
    } else if (fn == TLS_CASE_LH_CTOR) {
        for (i = 0; i < 2; ++i) store(TLS_CASE_OBJ + 4u * (unsigned int)i, 0xA5A5A5A5u);
    } else if (fn == TLS_CASE_LH_GETDATA) {
        store(TLS_CASE_OBJ + 0x0u, w[4]);
        store(TLS_CASE_OBJ + 0x4u, (index & 2u) ? 0u : TLS_CASE_OBJ2);
        store(TLS_CASE_OBJ2 + 0x48u, w[3]);
    } else if (fn == TLS_CASE_TOWN) {
        /* AP-FD: the container's seven sub-containers. `+0x1b0` is the mutex pointer and is ZERO in
         * every comparison case, so `OSLockMutex`/`OSUnlockMutex` are never called here: they are
         * transcriptions of bodies that already have their own 91 platform vectors, and the mutex
         * PATH is covered by `port/code/code_test.c`'s own check instead (see that file). */
        tls_case_calls_reset();
        store(TLS_CASE_TOWN_OBJ + 0x1b0u, 0u);
        for (i = 0; i < 7; ++i) {
            s_town_lo[i] = 0x100u * (unsigned int)(i + 1);
            s_town_hi[i] = s_town_lo[i] + 0x40u;
            store(TLS_CASE_TOWN_OBJ + tls_case_region_off[i], TLS_CASE_TOWN_VT((unsigned int)i));
            store(TLS_CASE_TOWN_VT((unsigned int)i) + 0x10u, TLS_CASE_FN_INS((unsigned int)i));
            store(TLS_CASE_TOWN_VT((unsigned int)i) + 0x14u, TLS_CASE_FN_HI((unsigned int)i));
            store(TLS_CASE_TOWN_VT((unsigned int)i) + 0x18u, TLS_CASE_FN_LO((unsigned int)i));
        }
    } else if (fn == TLS_CASE_FIELD_INIT) {
        /* OUTPUT only: poison the six words the body writes, so a store it omits is a differing
         * word. The seventh word is left alone on purpose - the body must not touch it. */
        for (i = 0; i < 6; ++i)
            store(TLS_CASE_OBJ + 4u * (unsigned int)i, 0xA5A5A5A5u ^ w[i]);
        store(TLS_CASE_OBJ + 6u * 4u, 0x5A5A5A5Au);
    } else if (fn == TLS_CASE_LH_NAME) {
        /* half the cases have no payload, half point at one: the return is then payload + 6 */
        store(TLS_CASE_OBJ + 0x4u,
              (((index / (unsigned int)TLS_CASE_KINDS) & 1u) != 0u) ? 0u : TLS_CASE_LH_PAYLOAD);
        store(TLS_CASE_OBJ + 0x0u, 0xA5A5A5A5u);
    } else if (fn == TLS_CASE_SHOCK_FREE) {
        unsigned int refs = (index / (unsigned int)TLS_CASE_KINDS) % 3u;
        /* the manager pointer the refcount's zero path writes through */
        store(0x8087F518u, TLS_CASE_LH_MGR);
        store(TLS_CASE_LH_MGR + TLS_CASE_LH_FLAG, 0u);
        store(TLS_CASE_LH_PAYLOAD + 0x4cu, refs);
        store(TLS_CASE_LH_PAYLOAD + 0x0u, 0xA5A5A5A5u);
        /* one case in three has NO payload, so the free path is a no-op */
        store(TLS_CASE_OBJ + 0x4u, ((index / (unsigned int)TLS_CASE_KINDS) % 6u < 3u)
                                    ? TLS_CASE_LH_PAYLOAD : 0u);
    } else if (fn == TLS_CASE_STRCRC) {
        unsigned char buf[TLS_CASE_STR_MAX + 1];
        unsigned int len = tls_case_string(index, buf);
        tls_case_store_string(TLS_CASE_STR, buf, len, store);
    } else if (fn == TLS_CASE_BONEINDEX) {
        unsigned char buf[TLS_CASE_STR_MAX + 1];
        unsigned int len = tls_case_string(index, buf);
        unsigned int m = index / (unsigned int)TLS_CASE_KINDS;
        unsigned int b = m % 8u;
        unsigned int slot = tls_case_bone_slot(index);
        unsigned int crc = tls_case_crc(buf);
        unsigned int count, hit, k;

        tls_case_store_string(TLS_CASE_STR, buf, len, store);
        /* slot 0..3; +0x16C holds the bone-list pointer, and b == 0 makes it NULL */
        store(TLS_CASE_BONE_MODEL + slot * 0x18u + 0x16cu,
              (b == 0u) ? 0u : TLS_CASE_BONE_LIST);
        store(TLS_CASE_BONE_LIST + 0x48u, TLS_CASE_BONE_PTRS);
        store(TLS_CASE_BONE_LIST + 0x44u, 0u);
        if (b >= 2u) {                              /* b == 0: no list ; b == 1: count 0 */
            count = 1u + (b % 3u);
            hit = b % (count + 1u);                 /* == count means NO element matches */
            store(TLS_CASE_BONE_LIST + 0x44u, count);
            for (k = 0; k < count; ++k) {
                store(TLS_CASE_BONE_PTRS + 4u * k, TLS_CASE_BONE_ELEM + 0x18u * k);
                store(TLS_CASE_BONE_ELEM + 0x18u * k + 0x14u,
                      (k == hit) ? crc : (crc ^ (0x10000u + k)));
            }
        }
    } else {
        for (i = 0; i < 3; ++i) store(TLS_CASE_A + 4u * (unsigned int)i, w[i]);
        for (i = 0; i < 3; ++i) store(TLS_CASE_B + 4u * (unsigned int)i, w[3 + i]);
    }
}

static unsigned int tls_case_bits_of_f32(float v) {
    unsigned int bits;
    __builtin_memcpy(&bits, &v, 4);
    return bits;
}

/* Print one case's output. The format is the comparison key, so it must be identical on both
 * sides: `index kind return-bits [word ...]`, where the words are the fixed output region of that
 * function - the destination for the two matrix bodies, the written object for the initialisers,
 * and the published global for the setter. */
static void tls_case_report(unsigned int index, unsigned int (*read)(unsigned int addr),
                            unsigned int ret_bits) {
    char line[640];
    unsigned int addr = 0u;
    int fn = tls_case_function(index);
    int n = 0, count = 0, i;

    n += __builtin_sprintf(line + n, "%04u %02d %08X", index, fn, ret_bits);
    if (fn == TLS_CASE_MEMREALLOC) {
        /* AP-HD: `mem_realloc`'s payload - TEN fields, INPUTS FIRST and ANSWERS LAST so a reader can
         * check the derivation left to right and a third reading can recompute the answers from the
         * printed inputs alone:
         *
         *   `sd=`   the record's seed BEFORE the call (0xA5A5A5A5, 0, or 0xFFFFFFFF).
         *   `old=`  the FIRST argument - a poisoned 0x40-byte block.
         *   `sz=`   the SECOND argument, **the word this body exists to place**: it is the fourth
         *           argument of the tail call, where `mem_free` passes a constant 0.
         *   `c=`    how many times the drivers called the body (1..3) - the LAZY GUARD's axis.
         *   `fl=`   the flag byte AFTER the calls, as a BYTE (`>> 24` of the big-endian word): 1 on
         *           every row, because call 1 always runs the initialisation and sets it. A row that
         *           read 0 would mean the flag store moved. **The first version printed the whole
         *           WORD (`16777216`, i.e. 0x01000000) - correct but unreadable, and a reader could
         *           not tell 1 from 0x1000000 at a glance.**
         *   `w4=`   the record's `+4` word - the value the tail loads with `lwz r5, 4(r3)` and hands
         *           to the callee as its THIRD argument. After an initialisation it is 0x20, WHICH IS
         *           WHY THE `sd` AXIS CANNOT REACH THAT ARGUMENT: whatever the case seeded there, the
         *           initialisation overwrites it before the tail reads it. The seed's effect on the
         *           tail therefore travels through the OTHER words - the free lists - and that is
         *           what `dg=` measures.
         *   `w1B0=` the record's `+0x1B0` word: the last of the init's scattered stores.
         *   `head=` the chain node's first word (`lbl_807C7090`): what
         *           `__register_global_object` wrote on the first call. It is CONSTANT across this
         *           kind's rows, because kinds 43/44 registered the same chain node long before, so
         *           it witnesses THAT the store happened and not what it depended on.
         *   `ri=`   a digest over the words THE INITIALISATION OWNS - the twelve scattered stores,
         *           both zeroed arrays and `+0x1B0`, in retail order - **read AFTER the call**, so it
         *           witnesses the init's stores AND whatever the tail subsequently did to those same
         *           words. (The first draft of this comment claimed it separated the two; it cannot,
         *           because the drivers can only read after the call. Both are in `dg=` as well; `ri=`
         *           is the narrower window, which is what makes a store that MOVED distinguishable
         *           from one that merely changed a word the tail also touches.)
         *   `dg=`   a digest over ALL 116 words of the record, so a store that moved, widened or
         *           vanished is a differing word rather than an assumption.
         *   `fw=`   the body's own FRAME word at `r1+0x24` - where `stw r0, 36(r1)` puts the saved
         *           LINK REGISTER, and the modelled LR is 0. The case poisoned the frame with
         *           0xA5A5A5A5, so this field is 0 exactly when that store happened and
         *           0xA5A5A5A5 exactly when it did not: **without it a prologue store that moved or
         *           vanished is invisible**, and the first draft of this arm did not print it.
         *   `lg=`   the digest of the RECORDED DISPATCHES, and **this is the field that makes the
         *           body's one semantic instruction observable at all**. `fn_800832AC` forwards its
         *           four arguments - `(self+off, request, arg3, KIND)` - through a `bctrl` to a
         *           vtable slot, so the SIZE this body places in r6 appears as the callee's own
         *           argument register. MEASURED: with `dg=` alone, replacing `or r6, r30, r30` with
         *           `li r6, 0` (i.e. `mem_free`) was invisible on **all 27 rows**, because the
         *           recorded stub answers 0 whatever it is handed and the RECORD does not depend on
         *           the argument. The log is the observable, and `n=`/`lost=` say how many dispatches
         *           were recorded.
         *
         * The return word (field 2 above) is the CALLEE's `r3` - the one value this body returns -
         * so it is compared, not fabricated. */
        n += __builtin_sprintf(line + n,
                               " sd=%08X old=%08X sz=%08X c=%u fl=%02X"
                               " w4=%08X w1B0=%08X head=%08X ri=%08X dg=%08X fw=%08X"
                               " n=%u lost=%u lg=%08X",
                               tls_case_rea_recseed(index),
                               tls_case_rea_old(index), tls_case_rea_size(index),
                               tls_case_rea_calls(index),
                               (read(TLS_CASE_FLD_FLAG) >> 24) & 0xFFu,
                               read(TLS_CASE_FLD_REC + 0x04u),
                               read(TLS_CASE_FLD_REC + 0x1B0u),
                               read(TLS_CASE_FLD_CHAIN),
                               tls_case_fld_initdigest(read),
                               tls_case_digest(TLS_CASE_FLD_REC, TLS_CASE_FLD_RECW, read),
                               read(TLS_CASE_FLD_R1_REAL - 0x20u + 0x24u),
                               s_mn_n, s_mn_lost, tls_mn_digest());
        __builtin_printf("%s\n", line);
        return;
    }
    if (fn == TLS_CASE_GTXSCALE) {
        /* AP-HB: `GXSetTexCoordScaleManually`'s payload - NINE fields, INPUTS FIRST and ANSWERS
         * LAST so a reader can check the derivation left to right and a third reading can
         * recompute both answers from the printed inputs alone:
         *
         *   `arg=`  THE ARGUMENT WORD, and also the pattern's NAME: the nine patterns are pairwise
         *           distinct, so a separate `pat=` label would be a second statement of the same
         *           fact (kind 72 makes the same argument one kind earlier). A label that could
         *           disagree with the word it labels is a field that can be wrong.
         *   `s1=`   the seed word at `+0x254` BEFORE the call (one of 0, 0x00020000, 0xA5A5A5A0).
         *   `s2=`   the seed word at `+0x5FC` BEFORE the call (0, 0x00060006 or 0xA5A5A5A5).
         *   `w1=`   the word at `+0x254` AFTER the call: **the argument's low three bits at value
         *           bits 16..18, and every other bit of `s1` preserved**. A two-bit mask, a mask one
         *           bit high, an omitted rotate, an OR and a clobbered word are five different values
         *           here - and the omitted rotate is the one this body exists to measure.
         *   `w2=`   the word at `+0x5FC` AFTER the call: `s2 | 0x00000006`. An assignment, an
         *           `oris 0x6` (bits 17 and 18), or the SIBLING body's `ori 0x3` are three different
         *           functions, each with its own blind column in the seed axis.
         *   `l1=`/`h1=`  the words at `+0x250` and `+0x258`, and
         *   `l2=`/`h2=`  the words at `+0x5F8` and `+0x600`: the EXTENT proof at BOTH displacements.
         *
         * The return word (field 2 above) is 0 on every row: r3 is an INPUT here, so printing a
         * fabricated return would be a claim about a register nobody writes. THE POINTER WORD IS NOT
         * PRINTED - the case wrote it, so printing it would compare the case with itself (trap
         * (VVV)); what it is FOR is that a wrong read of `__GXData` lands the two stores elsewhere,
         * and then `w1=`/`w2=` are the poison instead of the answers. */
        n += __builtin_sprintf(line + n,
                               " arg=%08X s1=%08X s2=%08X"
                               " w1=%08X w2=%08X l1=%08X h1=%08X l2=%08X h2=%08X",
                               tls_case_gtx_arg(index),
                               tls_case_gtx_s1(index), tls_case_gtx_s2(index),
                               read(TLS_CASE_GTX_OBJ + TLS_CASE_GTX_OFF1),
                               read(TLS_CASE_GTX_OBJ + TLS_CASE_GTX_OFF2),
                               read(TLS_CASE_GTX_OBJ + TLS_CASE_GTX_OFF1 - 0x04u),
                               read(TLS_CASE_GTX_OBJ + TLS_CASE_GTX_OFF1 + 0x04u),
                               read(TLS_CASE_GTX_OBJ + TLS_CASE_GTX_OFF2 - 0x04u),
                               read(TLS_CASE_GTX_OBJ + TLS_CASE_GTX_OFF2 + 0x04u));
        __builtin_printf("%s\n", line);
        return;
    }
    if (fn == TLS_CASE_GXCURMTX) {
        /* AP-HA: `GXSetCurrentMtx`'s payload - EIGHT fields, INPUTS FIRST and ANSWERS LAST:
         *
         *   `arg=`  THE ARGUMENT WORD. It is also the pattern's NAME: the seven patterns are
         *           pairwise distinct, so a separate `pat=` label would be a second statement of the
         *           same fact (kind 70 prints one because its `p`/`m` folds make the argument ambiguous
         *           to a reader - here the word IS the label, and a label that could disagree with the
         *           word it labels is a field that can be wrong).
         *   `s1=`   the seed word at `+0x80` BEFORE the call (0 or 0xA5A5A5A0 - the second of which
         *           has the field exactly 0x20, so pattern 5 writes it back unchanged).
         *   `s2=`   the seed word at `+0x5FC` BEFORE the call (0 or 0xA5A5A5A5).
         *   `w1=`   the word at `+0x80` AFTER the call: **the argument's low six bits in PPC 26..31
         *           and every other bit of `s1` preserved**. A narrow mask, a wide mask, a mask one
         *           bit high, an OR and a clobbered word are five different values here.
         *   `w2=`   the word at `+0x5FC` AFTER the call: `s2 | 0x04000000`. An assignment, or an
         *           `ori 0x400` whose 16-bit shift was dropped (bit 10), is a different word.
         *   `l1=`/`h1=`  the words at `+0x7C` and `+0x84`, and
         *   `l2=`/`h2=`  the words at `+0x5F8` and `+0x600`: the EXTENT proof at BOTH displacements.
         *
         * The return word (field 2 above) is 0 on every row: r3 is an INPUT here, so printing a
         * fabricated return would be a claim about a register nobody writes. THE POINTER WORD IS NOT
         * PRINTED - the case wrote it, so printing it would compare the case with itself (trap (VVV));
         * what it is FOR is that a wrong read of `__GXData` lands the two stores elsewhere, and then
         * `w1=`/`w2=` are the poison instead of the answers. */
        n += __builtin_sprintf(line + n,
                               " arg=%08X s1=%08X s2=%08X"
                               " w1=%08X w2=%08X l1=%08X h1=%08X l2=%08X h2=%08X",
                               tls_case_gxc_arg(index),
                               tls_case_gxc_s1(index), tls_case_gxc_s2(index),
                               read(TLS_CASE_GXC_OBJ + TLS_CASE_GXC_OFF1),
                               read(TLS_CASE_GXC_OBJ + TLS_CASE_GXC_OFF2),
                               read(TLS_CASE_GXC_OBJ + TLS_CASE_GXC_OFF1 - 0x04u),
                               read(TLS_CASE_GXC_OBJ + TLS_CASE_GXC_OFF1 + 0x04u),
                               read(TLS_CASE_GXC_OBJ + TLS_CASE_GXC_OFF2 - 0x04u),
                               read(TLS_CASE_GXC_OBJ + TLS_CASE_GXC_OFF2 + 0x04u));
        __builtin_printf("%s\n", line);
        return;
    }
    if (fn == TLS_CASE_GXNEG) {
        /* AP-GZ: `fn_806159A0`'s payload - NINE fields, inputs first and answers last:
         *
         *   `sd=`  which seed half the case planted (0 = `0x80000000`, i.e. `-0.0f` and AN ANSWER for
         *          a `+0.0` argument; 1 = ZERO).
         *   `a=`/`b=`/`c=`  THE THREE ARGUMENTS as the bits the two drivers passed into `f1..f3`.
         *          They are NOT read back from the object: on a row where the body did nothing they
         *          still print, which is the separation wanted.
         *   `w0=`/`w1=`/`w2=`  the words at `obj+0x34`, `+0x38`, `+0x3C` AFTER the call - the
         *          answers. `w0` must be `a ^ 0x80000000` (the SIGN-BIT FLIP, which is what `fneg`
         *          is), so a dropped sign, an arithmetic `0 - a`, a permutation of the three stores
         *          and a wrong displacement are four different values.
         *   `lo=`/`hi=`  the words at `+0x30` and `+0x40`, i.e. just below and just above the
         *          window: the EXTENT proof. Three 4-byte stores and nothing else.
         *
         * The return word (field 2 above) is 0 on every row: the body returns nothing and both
         * drivers set it to 0. */
        n += __builtin_sprintf(line + n,
                               " sd=%u a=%08X b=%08X c=%08X"
                               " w0=%08X w1=%08X w2=%08X lo=%08X hi=%08X",
                               tls_case_gxn_sd(index),
                               tls_case_gxn_word(index, 0u), tls_case_gxn_word(index, 1u),
                               tls_case_gxn_word(index, 2u),
                               read(TLS_CASE_GXN_OBJ + TLS_CASE_GXN_OFF),
                               read(TLS_CASE_GXN_OBJ + TLS_CASE_GXN_OFF + 0x04u),
                               read(TLS_CASE_GXN_OBJ + TLS_CASE_GXN_OFF + 0x08u),
                               read(TLS_CASE_GXN_LO), read(TLS_CASE_GXN_HI));
        __builtin_printf("%s\n", line);
        return;
    }
    if (fn == TLS_CASE_GXLDIST) {
        /* AP-GY: `GXInitLightDistAttn`'s payload - TEN fields, INPUTS FIRST and ANSWERS LAST so a
         * reader can check the derivation left to right and a third reading can recompute both
         * answers from the printed inputs alone:
         *
         *   `pat=`  which of the seven arguments the case chose (a label, for the census).
         *   `arg=`  THE ARGUMENT WORD itself. It exists so nothing has to consult the pattern table
         *           to know what the body was handed - the same reason kind 58 prints `arg=` and
         *           kind 60 prints `v=`.
         *   `s1=`   the seed word planted at `+0x254` BEFORE the call (0 or 0xA5A5A5A5).
         *   `s2=`   the seed word planted at `+0x5FC` BEFORE the call (0 or 0xA5A5A5A5).
         *   `w1=`   the word at `+0x254` AFTER the call: bits 25..27 must be the argument's bits
         *           21..23 and EVERY OTHER BIT must be `s1`. One field, wrong source bits, wrong
         *           destination bits and a clobbered word are four different values here.
         *   `w2=`   the word at `+0x5FC` AFTER the call: `s2 | 0x01000004`. An assignment instead of
         *           an OR, or an `oris` whose implicit 16-bit shift was dropped, is a different word.
         *   `l1=`/`h1=`  the poison words at `+0x250` and `+0x258`, and
         *   `l2=`/`h2=`  the poison words at `+0x5F8` and `+0x600`: the EXTENT proof at BOTH
         *           displacements - two 4-byte stores and nothing else.
         *
         * The return word (field 2 above) is 0 on every row because the body returns nothing and
         * both drivers set it to 0: r3 is an INPUT here, and printing a fabricated return would be a
         * claim about a register nobody writes.
         *
         * THE POINTER WORD IS NOT PRINTED: the case wrote it, so printing it would compare the case
         * with itself (trap (VVV)). What it is FOR is that a wrong read of `__GXData` lands the two
         * stores elsewhere, and then `w1=`/`w2=` are the poison instead of the answers. */
        n += __builtin_sprintf(line + n,
                               " pat=%u arg=%08X s1=%08X s2=%08X"
                               " w1=%08X w2=%08X l1=%08X h1=%08X l2=%08X h2=%08X",
                               tls_case_gxd_row(index), tls_case_gxd_arg(index),
                               tls_case_gxd_s1(index), tls_case_gxd_s2(index),
                               read(TLS_CASE_GXD_OBJ + TLS_CASE_GXD_OFF1),
                               read(TLS_CASE_GXD_OBJ + TLS_CASE_GXD_OFF2),
                               read(TLS_CASE_GXD_OBJ + TLS_CASE_GXD_OFF1 - 0x04u),
                               read(TLS_CASE_GXD_OBJ + TLS_CASE_GXD_OFF1 + 0x04u),
                               read(TLS_CASE_GXD_OBJ + TLS_CASE_GXD_OFF2 - 0x04u),
                               read(TLS_CASE_GXD_OBJ + TLS_CASE_GXD_OFF2 + 0x04u));
        __builtin_printf("%s\n", line);
        return;
    }
    if (fn == TLS_CASE_CAMPTR) {
        /* AP-GX: `fn_80478198`'s payload. The answer is the return word (field 2), so only the three
         * inputs that decide it are printed:
         *
         *   `v=`    the word at INNER+0x2C - what the body must return when the payload is non-null.
         *   `d=`    the word at INNER+0x54 - what a body that read +0x54 at BOTH levels answers. It
         *           is ZERO on half the rows, on which a `v= 0` row makes the two answers coincide.
         *   `nul=`  whether the HANDLE's payload pointer is null (the only branch in the body).
         *
         * The two decoys at payload+0x2C (INNER2) and INNER2+0x54/+0x2C (D2/D3) are NOT printed:
         * they are the case's own words, and printing them would compare the case with itself
         * (trap (VVV)). What they are FOR is that a swapped pair, or a +0x2C-at-both-levels body,
         * answers one of them - a value no `v` can produce. */
        n += __builtin_sprintf(line + n, " v=%08X d=%08X nul=%u",
                               tls_case_cptr_v(index), tls_case_cptr_decoy(index),
                               tls_case_cptr_nul(index));
        __builtin_printf("%s\n", line);
        return;
    }
    if (fn == TLS_CASE_LIGHTATTN) {
        /* AP-GW: `fn_80615700`'s payload - FIFTEEN fields, and the ORDER is the point: the eight
         * INPUTS come first and the eight ANSWERS last, so a reader can check the derivation left to
         * right and a third reading can recompute the answers from the printed inputs alone.
         *
         *   `sd=`  which seed half the case planted (0 = 0x5A5A5A5A in the six slots and the two
         *          boundary poisons, 1 = ZERO everywhere). It is the only input the six stored words
         *          depend on besides the arguments, and it is what a dropped-store check needs.
         *   `a=`..`f=`  THE SIX ARGUMENTS, as the bits the two drivers passed into `f1..f6`. They
         *          are NOT read back from the object: on a row where the body did nothing they would
         *          still print the arguments, which is exactly the separation wanted.
         *   `w0=`..`w5=`  the six words at obj+0x10, +0x14, +0x18, +0x1C, +0x20, +0x24 AFTER the
         *          call - the answer. `w0` must be `a`, `w1` must be `b`, and so on: a single
         *          transposition, a wrong displacement or a host-endian store is one of these eight
         *          fields differing.
         *   `lo=`/`hi=`  the words at obj+0x0C and obj+0x28, i.e. just below and just above the
         *          window. They are the EXTENT proof: six 4-byte stores and nothing else.
         *
         * The return word (field 2 above) is 0 on every row because the body returns nothing and
         * both drivers set it to 0 - the retail leaves r3 unread, so there is no return to compare
         * and printing a fabricated one would be a claim about a register nobody reads. */
        n += __builtin_sprintf(line + n,
                               " sd=%u a=%08X b=%08X c=%08X d=%08X e=%08X f=%08X"
                               " w0=%08X w1=%08X w2=%08X w3=%08X w4=%08X w5=%08X"
                               " lo=%08X hi=%08X",
                               tls_case_gxl_sd(index),
                               tls_case_gxl_word(index, 0u), tls_case_gxl_word(index, 1u),
                               tls_case_gxl_word(index, 2u), tls_case_gxl_word(index, 3u),
                               tls_case_gxl_word(index, 4u), tls_case_gxl_word(index, 5u),
                               read(TLS_CASE_GXL_OBJ + 0x10u), read(TLS_CASE_GXL_OBJ + 0x14u),
                               read(TLS_CASE_GXL_OBJ + 0x18u), read(TLS_CASE_GXL_OBJ + 0x1Cu),
                               read(TLS_CASE_GXL_OBJ + 0x20u), read(TLS_CASE_GXL_OBJ + 0x24u),
                               read(TLS_CASE_GXL_LO), read(TLS_CASE_GXL_HI));
        __builtin_printf("%s\n", line);
        return;
    }
    if (fn == TLS_CASE_CAMFIELD3 || fn == TLS_CASE_CAMFIELD4) {
        /* AP-GV: the SAME five fields for both kinds, with `v=` on the body's own offset (+96 or +104)
         * and `n0=`/`n1=`/`n2=` on the other three in ASCENDING OFFSET ORDER - which for kind 66 is
         * 100/104/108 and for kind 67 is 96/100/108. Stated because the reading of `n0=` therefore
         * depends on the KIND, and a third reading that assumed one ordering for both would be wrong. */
        u32 body = (fn == TLS_CASE_CAMFIELD3) ? 96u : 104u;
        n += __builtin_sprintf(line + n, " v=%08X n0=%08X n1=%08X n2=%08X nul=%u",
                               tls_case_cam_win(index, body, body),
                               tls_case_cam_win(index, body, body == 96u ? 100u : 96u),
                               tls_case_cam_win(index, body, body == 96u ? 104u : 100u),
                               tls_case_cam_win(index, body, 108u),
                               tls_case_cam_nul(index));
        __builtin_printf("%s\n", line);
        return;
    }
    if (fn == TLS_CASE_CAMFIELD2) {
        /* AP-GU: `fn_80477FC0`'s payload - kind 64's five fields with `v=` on the `+108` word and the
         * three neighbours on `+96`/`+100`/`+104`, i.e. THE SAME MEANING: `v=` is the word the body
         * must return and `n0=`/`n1=`/`n2=` are the three it must not. A third reading can therefore
         * be parameterised by the body's displacement alone, which `build/a20_third.py` does. */
        n += __builtin_sprintf(line + n, " v=%08X n0=%08X n1=%08X n2=%08X nul=%u",
                               tls_case_cam2_at(index, 108u),
                               tls_case_cam2_at(index, 96u),
                               tls_case_cam2_at(index, 100u),
                               tls_case_cam2_at(index, 104u),
                               tls_case_cam_nul(index));
        __builtin_printf("%s\n", line);
        return;
    }
    if (fn == TLS_CASE_CAMFIELD) {
        /* AP-GT: `fn_80477FA4`'s payload. The answer is the return word, so the report prints the
         * FIVE inputs the answer depends on - and `n0=`/`n1=`/`n2=` are the three SIBLING offsets,
         * printed because that is what a wrong displacement returns:
         *
         *   `v=`    the word at payload+100 - the one the body must return.
         *   `n0=`   payload+96  (fn_80477FDC's field)
         *   `n1=`   payload+104 (fn_80477FF8's field)
         *   `n2=`   payload+108 (fn_80477FC0's field)
         *   `nul=`  whether the handle's payload pointer is null.
         *
         * On the `nb = 1` rows all three neighbours are 0, which is also what the NULL arm answers -
         * so `v=` is the only field that can separate a wrong displacement from a null payload there
         * (trap (BBBBBB)). */
        n += __builtin_sprintf(line + n, " v=%08X n0=%08X n1=%08X n2=%08X nul=%u",
                               tls_case_cam_val(index),
                               tls_case_cam_neighbour(index, 0u),
                               tls_case_cam_neighbour(index, 1u),
                               tls_case_cam_neighbour(index, 2u),
                               tls_case_cam_nul(index));
        __builtin_printf("%s\n", line);
        return;
    }
    if (fn == TLS_CASE_LHSTATUS) {
        /* AP-GS: `atn_LoadHandle_getStatus`'s payload. The answer is the return word (field 2), so
         * only the INPUTS are printed - and there are four of them because each is needed by one of
         * the three errors this body can have:
         *
         *   `st=`  the status byte the case planted (at payload+4, i.e. the word's MSB).
         *   `lo=`  the word's low 24 bits: non-zero makes a WIDENED load visible, on the very rows
         *          where the byte is 0 and the guard cannot be seen.
         *   `nul=` whether the handle's payload pointer is null.
         *   `pw=`  the word at payload+4 as planted, i.e. `(st << 24) | lo` - printed so the third
         *          reading can check the PLANTING as well as the answer.
         *   `hb=`  the byte at handle+4, i.e. the payload pointer's top byte. That is exactly what a
         *          body which dropped the second dereference would return, so printing it turns
         *          (CCCCCC) into a compared field. */
        n += __builtin_sprintf(line + n, " st=%02X lo=%06X nul=%u pw=%08X hb=%02X",
                               tls_case_lhs_byte(index), tls_case_lhs_lo(index),
                               tls_case_lhs_nul(index), tls_case_lhs_word(index),
                               tls_case_lhs_hb(index));
        __builtin_printf("%s\n", line);
        return;
    }
    if (fn == TLS_CASE_TEXEXT2) {
        /* AP-GR: `fn_806163E0`'s payload - THE SAME THREE FIELDS AS KIND 61, because the two bodies
         * take the same object and a getter's answer is its return word. `f=` needs no gloss: its
         * complement is bits 10..19 here, and `((f >> 10) & 0x3FF) + 1` is the answer. */
        n += __builtin_sprintf(line + n, " f=%08X g=%08X sel=%u",
                               tls_case_tx2_f(index), tls_case_tx2_g(index),
                               tls_case_tx2_sel(index));
        __builtin_printf("%s\n", line);
        return;
    }
    if (fn == TLS_CASE_TEXEXT) {
        /* AP-GQ: `fn_806163C0`'s payload. **A GETTER'S ANSWER IS THE RETURN WORD** (field 2 above),
         * because the body writes no memory at all - so the report only prints the INPUTS, and every
         * one of them is needed to recompute the answer without sharing the case's table:
         *
         *   `f=`   the word at `obj + 8` of the object that was PASSED.
         *   `g=`   the word at `obj + 8` of the object that was NOT passed. It is `f ^ 0x3FF`, so a
         *          body that ignored its argument (a hardcoded address, a global) would answer from
         *          the wrong one and differ on EVERY cell - printing it is what makes that check
         *          possible without the third reading knowing which object `sel` names.
         *   `sel=` the case's own axis label.
         *
         * The return word is printed FIRST (field 2) and again nowhere: three labels and the answer is
         * four fields, so this kind is NOT a bare kind. */
        n += __builtin_sprintf(line + n, " f=%08X g=%08X sel=%u",
                               tls_case_tx_f(index), tls_case_tx_g(index),
                               tls_case_tx_sel(index));
        __builtin_printf("%s\n", line);
        return;
    }
    if (fn == TLS_CASE_VIDMODE) {
        /* AP-GP: `fn_80607120`'s payload. The body returns r3 UNCHANGED, so the return word (field 2)
         * is the argument itself and is compared for free - a body that used r3 as a temp for the
         * pending word would show there before any memory field moved.
         *
         *   `fs=`  the PENDING-BIT seed the case planted (an input, printed so the third reading can
         *          work from the printed case instead of sharing the fs table).
         *   `f=`   the pending word AFTER the call: `fs` on the equal rows, `fs | 0x10` on the others
         *          - and `fs` on a non-equal row whose seed already had 0x10. THE GUARD AND THE OR
         *          BOTH ONLY SHOW HERE.
         *   `l=`   the LATCH after the call. Structurally it is ALWAYS `v` (see the block comment):
         *          it can witness a dropped store and nothing else, which is why `ls=` is printed.
         *   `ls=`  the LATCH seed (an input) - `v` on the `hit` rows, 0x12345678 on the others.
         *   `m0=`/`m1=`/`nb=`  the three poisoned words at 0x8087FE9C, 0x8087FEA0 and 0x8087FEA8:
         *          the two destinations are 12 bytes apart, so these are simultaneously the
         *          store-extent proof and the address proof.
         * `v=`/`hit=` are the case's own labels (the argument, and whether the latch already equalled
         * it). THE KEY IS THE ORDER: the inputs come first and `f=`/`l=` last, so a reader can check
         * the derivation left to right without holding the lattice in mind. */
        n += __builtin_sprintf(line + n,
                               " v=%08X hit=%u fs=%08X ls=%08X f=%08X l=%08X"
                               " m0=%08X m1=%08X nb=%08X",
                               tls_case_vm_value(index), tls_case_vm_hit(index),
                               tls_case_vm_flag(index), tls_case_vm_latch(index),
                               read(TLS_CASE_VM_FLAG), read(TLS_CASE_VM_LATCH),
                               read(TLS_CASE_VM_P0), read(TLS_CASE_VM_P1),
                               read(TLS_CASE_VM_PN));
        __builtin_printf("%s\n", line);
        return;
    }
    if (fn == TLS_CASE_MODELSET) {
        /* AP-GO: `fn_800BDB40`'s payload. The body returns nothing and writes one word, so:
         *
         *   `w=`   the field AFTER the call - read through `tls_case_gom_self()`, which is the
         *          ALIASED address on half the rows, so this field and `gr=` are the same word there.
         *   `gr=`  the DEFAULT GLOBAL after the call. On the aliased `v = 0` rows this is where the
         *          body's STORE-BEFORE-TEST ordering shows: the first store zeroes it, the default
         *          then reads 0, and a body that read the default FIRST would answer `g=`.
         *   `nb=`  the poisoned neighbour at `+0x300`: the store is 4 bytes and must not reach it.
         * `v=`/`g=`/`al=` are the case's own labels (the argument, the planted default, aliasing). */
        n += __builtin_sprintf(line + n, " v=%08X g=%08X al=%u w=%08X nb=%08X gr=%08X",
                               tls_case_gom_value(index), tls_case_gom_global(index),
                               tls_case_gom_al(index),
                               read(tls_case_gom_self(index) + TLS_CASE_GOM_OFF),
                               read(TLS_CASE_GOM_OBJ + TLS_CASE_GOM_OFF + 0x04u),
                               read(TLS_CASE_GOM_PTR));
        __builtin_printf("%s\n", line);
        return;
    }
    if (fn == TLS_CASE_GXGAMMA) {
        /* AP-GN: `fn_80615400`'s payload. The body returns nothing, so the observable is the WORD it
         * leaves behind - and every field is one of the three things it can get wrong:
         *
         *   `w=`   the word at `__GXData+0x23C` after the call. Bits 7..8 are the argument's bits
         *          14..15 and EVERY OTHER BIT IS THE SEED, so a wrong source bit, a wrong
         *          destination bit and a clobbered word are three different values.
         *   `lo=`/`hi=`  the words at +0x238 and +0x240, i.e. just below and above. They are the
         *          case's poison and must SURVIVE: the store is 4 bytes at +0x23C and nothing else.
         * `pat=`/`arg=`/`seed=` are the case's own labels (which pattern, the argument's VALUE, the
         * seed word). `arg=` exists so that the third reading can work from the printed input instead
         * of sharing the pattern table - the same reason kind 57 prints `x=`.
         *
         * THE POINTER WORD IS NOT PRINTED: the case wrote it, so printing it would compare the case
         * with itself (trap (VVV)); what it is FOR is that a wrong read of `__GXData` lands the store
         * elsewhere, and then `w=` is the poison instead of the answer. */
        n += __builtin_sprintf(line + n, " pat=%u arg=%08X seed=%08X w=%08X lo=%08X hi=%08X",
                               tls_case_gx_row(index), tls_case_gx_value(index),
                               tls_case_gx_seed(index),
                               read(TLS_CASE_GX_OBJ + TLS_CASE_GX_OFF),
                               read(TLS_CASE_GX_OBJ + TLS_CASE_GX_OFF - 0x04u),
                               read(TLS_CASE_GX_OBJ + TLS_CASE_GX_OFF + 0x04u));
        __builtin_printf("%s\n", line);
        return;
    }
    if (fn == TLS_CASE_CLAMP) {
        /* AP-GM: `runtime_clampDouble`'s payload. Every compared field is one of the three things
         * this body can get wrong:
         *
         *   `ret` (the third field)  the u32 it returns. The four arms of the body are
         *                            0 / 0xFFFFFFFF / a truncation / a truncation plus 0x80000000,
         *                            and the pattern table drives all four.
         *   `cv=`                    the word the guest's own `lwz r3,12(r1)` reads: the LOW half
         *                            of `fctiwz`'s result, BEFORE the `addis`. It is the field that
         *                            says the `fsub`/`fctiwz` path ran at all on the rows at and
         *                            above 2^31 - the return word alone cannot, because 2^31 + 0
         *                            and (2^31 - 1) + 1 are the same answer by two paths.
         *   `fl=`/`fo=`              the poison words on each SIDE of the 16-byte frame. The body
         *                            allocates [r1, r1+0x10) and `stfd` writes 8 bytes at r1+8, so
         *                            both must survive - which is what makes the store's OFFSET and
         *                            its WIDTH compared facts instead of assumptions.
         * `pat=`/`pz=`/`x=` are the case's own labels (which input, which poison, and the input
         * read back out of memory) - not the body's output.
         *
         * THE HIGH HALF AT r1+8 IS NOT PRINTED: the ISA leaves it UNDEFINED after `fctiwz`, the
         * oracle's model picks 0xFFF80000 there and the port does not write it at all, so comparing
         * it would compare two arbitrary choices (see port/code/runtime.c's header). */
        n += __builtin_sprintf(line + n, " pat=%u pz=%u x=%08X%08X cv=%08X fl=%08X fo=%08X",
                               tls_case_clamp_row(index), tls_case_clamp_pz(index),
                               read(TLS_CASE_CLAMP_X + 0x0u), read(TLS_CASE_CLAMP_X + 0x4u),
                               read(TLS_CASE_CLAMP_R1 - 0x04u),
                               read(TLS_CASE_CLAMP_R1 - 0x10u),
                               read(TLS_CASE_CLAMP_R1 + 0x00u));
        __builtin_printf("%s\n", line);
        return;
    }
    if (fn == TLS_CASE_LCDISABLE) {
        /* AP-GL: `LCDisable`'s payload - the THREE words the drivers publish, and nothing else,
         * because the body has no return value and no memory of its own:
         *
         *   `hid2=`  HID2 after the call. The body clears exactly ONE bit of it (MSB bit 3 =
         *            0x10000000) because `rlwinm r4,r4,0,4,2` WRAPS - a re-derivation that reads it
         *            as "clear bits 2..4" clears three and this field names it.
         *   `nv=`    how many of the 512 locked-cache slots are STILL VALID. The body invalidates all
         *            of them, so this is 0 - and a body that stopped at 511 leaves 1.
         *   `dc=`    how many `dcbi`s ran: **512**, the loop's count. 512 and 511 are indistinguishable
         *            in `nv=` (both leave the array empty), which is why the count is published.
         * `row=`/`slots=` are the case's own labels: the HID2 bit and the seeded valid count. */
        n += __builtin_sprintf(line + n, " lce=%u slots=%u hid2=%08X nv=%08X dc=%08X",
                               tls_case_lc_bit(index, 0u), tls_case_lc_slots(index),
                               read(TLS_CASE_LC_ST + 0x0u), read(TLS_CASE_LC_ST + 0x4u),
                               read(TLS_CASE_LC_ST + 0x8u));
        __builtin_printf("%s\n", line);
        return;
    }
    if (fn == TLS_CASE_MSL) {
        /* AP-GK: `msl_releaseRefCount`'s payload, and every field is one of the three things this
         * body can get wrong:
         *
         *   `row=`/`cnt=`  the labels the case planted (shared, readable, not compared).
         *   `n=`/`lost=`   how many DISPATCHES the body made - 0, 1 or 2 - and whether the log
         *                  overflowed. **THIS IS THE STRUCTURAL OBSERVABLE**: the body's whole job
         *                  is deciding WHICH of the two vtable dispatches to make, so a body that
         *                  dispatched on the wrong counter leaves `n=` at 0 or 2.
         *   `lg=`          a digest over the two recorded (function, r3..r7) entries plus the count,
         *                  so the SLOT each dispatch read (4 at +0x10, 2 at +8) is compared and not
         *                  merely counted - the two slots hold DIFFERENT case addresses.
         *   `c4=`/`c8=`    the two counter words after the call. They are `0` only when the counter
         *                  reached zero, so they say WHICH guard fired without an inference.
         *   `d0=`/`d1=`    the first two recorded call TARGETS raw, so a wrong slot is readable.
         * The case's own seeds (the vtable pointer and the two slot words) are NOT printed: the case
         * wrote them, so printing them would compare the case with itself (trap (VVV)). */
        n += __builtin_sprintf(line + n, " row=%u cnt=%u n=%u lost=%u lg=%08X",
                               tls_case_msl_row(index), tls_case_msl_cnt(index),
                               s_mn_n, s_mn_lost, tls_mn_digest());
        n += __builtin_sprintf(line + n, " c4=%08X c8=%08X d0=%08X d1=%08X",
                               read(TLS_CASE_MSL_OBJ + 0x04u), read(TLS_CASE_MSL_OBJ + 0x08u),
                               s_mn_fn[0], s_mn_fn[1]);
        __builtin_printf("%s\n", line);
        return;
    }
    if (fn == TLS_CASE_FIELD) {
        /* AP-GJ: `mem_free` / `field_initGridPoints`. Every compared field is one of the three things
         * this body can get wrong:
         *
         *   `row=`/`calls=`  the LABELS the driver used (shared by the generator, readable and not
         *                    compared).
         *   `n=`/`lost=`     how many GUEST CALLS the free path made through the indirect dispatcher
         *                    (`fn_800832AC` is a real body on both sides, so its `bctrl` sites reach
         *                    the shared recording stub), and whether the 96-slot log overflowed.
         *   `lg=`            a digest over that log - the STRUCTURAL observable: the free's dispatch
         *                    ORDER and its arguments, which is the only thing a body whose result is
         *                    "the record's lists" can be wrong about without the digest showing it.
         *   `fl=`            the byte flag as a word: 0 unless the body's `stb` ran.
         *   `rc=`            a digest of the whole 0x1D0-byte RECORD, which the case poisoned - so
         *                    this is "the init wrote exactly these words and the frees appended
         *                    exactly these nodes", and the arrays' EXTENTS are part of it.
         *   `t0=`/`c0=`      two record words raw: +4 is the 32-byte size the init stores and the
         *                    tail READS, +0x38 is the first sub-container's vtable.
         * **`calls=` IS THE AXIS THAT DRIVES THE LAZY GUARD**: with 1 the record is built and one
         * pointer freed; with 2..4 the later calls find the flag SET and only free, so the free list
         * holds the nodes in order. A model that re-initialised would zero the list between frees
         * and `rc=` would differ. */
        n += __builtin_sprintf(line + n, " row=%u calls=%u n=%u lost=%u lg=%08X",
                               tls_case_fld_row(index), tls_case_fld_calls(index),
                               s_mn_n, s_mn_lost, tls_mn_digest());
        n += __builtin_sprintf(line + n, " fl=%08X ri=%08X rc=%08X t0=%08X c0=%08X",
                               read(TLS_CASE_FLD_FLAG),
                               tls_case_fld_initdigest(read),
                               tls_case_digest(TLS_CASE_FLD_REC, TLS_CASE_FLD_RECW, read),
                               read(TLS_CASE_FLD_REC + 0x04u),
                               read(TLS_CASE_FLD_REC + 0x38u));
        __builtin_printf("%s\n", line);
        return;
    }
    if (fn == TLS_CASE_MAIN) {
        /* AP-GI: `guest_main`'s payload, and every field is one of the four things this body can get
         * wrong:
         *
         *   `row=`/`tk=`  LABELS (shared by the generator, so they are readable and not compared).
         *   `it=`         the harness's iteration count - the ONE statement in either model with no
         *                 retail word (see `port/code/main.c`). Printed so the bound is visible.
         *   `n=`/`lost=`  how many calls the body made and whether the 96-slot log overflowed. A
         *                 case makes at most 91, so `lost=` is 0 unless a model calls MORE than the
         *                 retail - which is the failure mode a count catches.
         *   `lg=`         a digest over the WHOLE log: every slot's six fields, the count and the
         *                 overflow. **THIS IS THE BODY'S PRIMARY OBSERVABLE** - the order of the 29
         *                 callees and every argument register. A partly printed log would agree on
         *                 its tail (AP-FF trap (c)), which is why it is a digest.
         *   `fw=`         a digest of the 0xa8-byte FRAME: the saved SP, the 18 `stmw` words, the
         *                 LR slot and the five temps. The case POISONED it, so this is "the body
         *                 wrote exactly these words" rather than "these words were already there".
         *   `sp=`/`lr=`   the two words the prologue writes (`MAIN_R1_IN` and `MAIN_LR`), printed
         *                 raw so a re-derivation can check them by hand.
         *   `tw=`         a digest of the 0x60-byte clock struct - six 64-bit deltas plus their
         *                 stores, which is where the `subfc`/`subfe` arithmetic is compared.
         *   `v0=`/`v1=`   the two words at `lbl_807C8A98`: the body's own build, or the case's
         *                 planted vtable when `init_done` says the flag was already set.
         *   `fl=`         that byte flag as a word, so the `stb` is observed.
         *   `ft=`         the one float store, as BITS (a guest float is its big-endian bytes). */
        n += __builtin_sprintf(line + n, " row=%u tk=%u it=2 n=%u lost=%u lg=%08X",
                               tls_case_mn_row(index), tls_case_mn_tasks(index),
                               s_mn_n, s_mn_lost, tls_mn_digest());
        n += __builtin_sprintf(line + n, " fw=%08X sp=%08X lr=%08X",
                               tls_case_digest(TLS_CASE_MAIN_FRAME, TLS_CASE_MAIN_FRAME_W, read),
                               read(TLS_CASE_MAIN_FRAME),
                               read(TLS_CASE_MAIN_FRAME + 0xA4u));
        n += __builtin_sprintf(line + n, " tw=%08X", tls_case_digest(TLS_CASE_MAIN_TR, 24u, read));
        n += __builtin_sprintf(line + n, " v0=%08X v1=%08X fl=%08X ft=%08X",
                               read(0x807C8A98u), read(0x807C8A98u + 0x4u), read(0x8087F538u),
                               read(TLS_CASE_MAIN_F540 + 0x1EB4u));
        __builtin_printf("%s\n", line);
        return;
    }
    if (fn == TLS_CASE_HUDPROJ) {
        /* AP-GG: the HUD body's payload, and every field is one of the four things this body can get
         * wrong:
         *
         *   `cnt=`  the loop count (a LABEL: the generator is shared, so it is the same number on
         *           both sides and printing it makes the line readable, not compared).
         *   `g0=`/`gl=`/`dg=`  THE GLOBAL ARRAY - the first word, the last word the loop could have
         *           written (or the poison past the end when `cnt == 0`) and a digest of all 64 words.
         *           **IT HOLDS THE ORIGINAL `dst[i]`**, because the copy is ABOVE the branch: a body
         *           that concatenated first and copied after would put the PRODUCT here and the
         *           `dg=`/`dd=` pair would separate the two blocks. This is the report's only
         *           ORDER observable.
         *   `d0=`/`dd=`  the destination array (the product, or the alternate source, or poison).
         *   `nr=`   how many of the ROOT's five recorders ran - the STRUCTURAL observable, exactly as
         *           AP-FY's kind 50 uses it: the ROOT's call structure is a count, and a body that
         *           never reached step 4 leaves it 0.
         *   `w5c=`  the word the ROOT writes into its own `self` (`obj+0x5c`), which is 0 on the
         *           ordinary path and -1 on the `-1` path - so "the ROOT ran and took THIS path" is a
         *           compared field and not an inference.
         *   `rd=`   a digest of the ROOT's 0x3c0-byte destination (`TLS_CASE_MD_DST`), so the whole
         *           pipeline's output is compared through THIS kind as well.
         *   `la=`/`lt=`  the lockon tail's two writes: the first float of the record it wrote the
         *           alpha into, and the target it stored into `entry->[4]`. They hold the poison and
         *           0 on the rows where the tail does not run - which is what makes a body that
         *           called it when it should not a differing line rather than an invisible one.
         *
         * THE CASE'S OWN SEEDS ARE NOT PRINTED (`HP_SRC`, `HP_GBL`, `HP_DIR`, the entry fields): the
         * case wrote them, so printing them would compare the case with itself (trap (VVV)). */
        unsigned int hp_cnt = tls_case_hp_count(index);
        unsigned int hp_last = (hp_cnt == 0u) ? (TLS_CASE_HP_WORDS - 1u)
                                              : (hp_cnt * 12u - 1u);
        n += __builtin_sprintf(line + n, " cnt=%u g0=%08X gl=%08X", hp_cnt,
                               read(TLS_CASE_HP_GLOB + 0x00u),
                               read(TLS_CASE_HP_GLOB + 4u * hp_last));
        n += __builtin_sprintf(line + n, " dg=%08X",
                               tls_case_digest(TLS_CASE_HP_GLOB, TLS_CASE_HP_WORDS, read));
        n += __builtin_sprintf(line + n, " d0=%08X dd=%08X",
                               read(TLS_CASE_HP_DST + 0x00u),
                               tls_case_digest(TLS_CASE_HP_DST, TLS_CASE_HP_WORDS, read));
        n += __builtin_sprintf(line + n, " nr=%u w5c=%08X rd=%08X", s_md_nrec,
                               read(TLS_CASE_HP_OBJ + 0x5cu),
                               tls_case_digest(TLS_CASE_MD_DST, TLS_CASE_MD_DSTW, read));
        n += __builtin_sprintf(line + n, " la=%08X lt=%08X",
                               read(TLS_CASE_HP_LREC + 0x00u),
                               read(TLS_CASE_HP_ENT + 0x04u));
        __builtin_printf("%s\n", line);
        return;
    }
    if (fn == TLS_CASE_INITUSER) {
        /* AP-GE: the table walk. THE PAYLOAD IS
         *   n=/lost=  how many calls the body made and whether the log overflowed (it cannot here:
         *             16 slots, at most 4 calls - printing them makes an overflow a differing field
         *             rather than an invisible truncation, AP-FF trap (c)).
         *   lr=       the word `__init_user` stored at its own r1+0x14 and read back: the RETAIL
         *             return address 0x800041A8 if the frame was built, the 0xA5A5A5A5 poison if it
         *             was not. This is `__init_user`'s ONLY own write.
         *   clr=/r31= the same for `__init_cpp`'s two saves (0x805F88D0 and 0).
         *   lg=       a digest over the WHOLE call log - every slot's six fields, the count and the
         *             overflow counter - so a body that called the right NUMBER of entries in the
         *             wrong ORDER, or called the terminator/poison, differs here even though the log
         *             has the same length. The log itself is not printed: six registers per call and
         *             four calls does not fit a line, and a partly printed log agrees on its tail.
         * The `.ctors` words are NOT printed: the case wrote them, so printing them would compare
         * the case with itself (trap (VVV)). */
        n += __builtin_sprintf(line + n, " n=%u lost=%u lr=%08X clr=%08X r31=%08X",
                               s_call_n, s_call_lost,
                               read(TLS_CASE_INIT_FRAME + 0x04u),
                               read(TLS_CASE_INIT_FRAME - 0x0cu),
                               read(TLS_CASE_INIT_FRAME - 0x14u));
        n += __builtin_sprintf(line + n, " lg=%08X", tls_case_log_digest());
        __builtin_printf("%s\n", line);
        return;
    }
    if (fn == TLS_CASE_TOWN) {
        /* AP-FD: this body writes nothing, so the compared payload is the CALL LOG - always the
         * full 16 slots (the tail is zeroed by `tls_case_calls_reset`) so the line length is
         * constant and a diff is a position, not a shift. */
        unsigned int k;
        n += __builtin_sprintf(line + n, " n=%u lost=%u", s_call_n, s_call_lost);
        for (k = 0; k < (unsigned int)TLS_CASE_TOWN_MAXCALL; ++k)
            n += __builtin_sprintf(line + n, " %08X/%08X/%08X",
                                   s_call_fn[k], s_call_r3[k], s_call_r4[k]);
        __builtin_printf("%s\n", line);
        return;
    }
    if (fn == TLS_CASE_SHOCK_FREE) {
        /* AP-FF: the free path's THREE observables live at unrelated addresses - the handle's own
         * pointer (obj+4), the payload's reference count (+0x4c) and the manager's flag (+0x3edc) -
         * so this kind prints them explicitly. A generic (base, count) region cannot say it, and the
         * first version silently printed obj+0/+4/+8, i.e. one meaningful word and two stale. */
        n += __builtin_sprintf(line + n, " %08X %08X %08X",
                               read(TLS_CASE_OBJ + 0x4u),
                               read(TLS_CASE_LH_PAYLOAD + 0x4cu),
                               read(TLS_CASE_LH_MGR + TLS_CASE_LH_FLAG));
        __builtin_printf("%s\n", line);
        return;
    }
    if (fn == TLS_CASE_ALLOC) {
        /* AP-FN: this body writes NOTHING, so the payload is the DISPATCH LOG - which container, with
         * which five arguments, in which order - plus the value it returned. Five slots, always
         * printed (the tail is zeroed by `tls_case_calls_reset`), so a diff is a position and not a
         * shift. The five arguments matter here in a way the town log's three did not: the callee is
         * handed `(self+off, request, arg3, kind, &lbl_807320F4)`, and a body that passed the wrong
         * SIZE or swapped r5/r6 would keep the same dispatch ORDER and still be wrong. */
        unsigned int k;
        n += __builtin_sprintf(line + n, " n=%u lost=%u", s_call_n, s_call_lost);
        for (k = 0; k < TLS_CASE_ALLOC_MAXCALL; ++k)
            n += __builtin_sprintf(line + n, " %08X/%08X/%08X/%08X/%08X/%08X",
                                   s_call_fn[k], s_call_r3[k], s_call_r4[k], s_call_r5[k],
                                   s_call_r6[k], s_call_r7[k]);
        __builtin_printf("%s\n", line);
        return;
    }
    if (fn == TLS_CASE_MEMALLOC) {
        /* AP-FP: an EXACT-equality arm, not a range, and it is placed before the closure's interval
         * on purpose - `TLS_CASE_MEMALLOC` is 34 and every ordinal-range arm in this function ends
         * at 26, so a range arm could not reach it and the generic table could not describe it: the
         * payload is a mix of named words, a digest, a return and an eight-slot LOG.
         *
         * THE TWO WORDS THE BRIEF ASKED FOR ARE PRINTED, because they are the whole finding:
         *   `g3c`/`gcc` are ctx+0x3c and ctx+0xcc, the two words `fn_800832AC` tests as guards -
         *   and after a constructor run they hold the two BLOCK POINTERS `fn_80082CAC` carved
         *   (0x81709000 / 0x8170A000, i.e. two 0x2000-byte slices of the stub's buffer), which is
         *   why a cold case walks five containers instead of three. A case that planted them to 0
         *   and then ran the constructor shows the constructor's values, not the planted ones - the
         *   line is where that is visible instead of inferred.
         * `m` is the mode word at ctx+0, `ret` (the third field of every line) is the allocator's
         * answer, and `dig` covers the 0x1cc bytes so a single wrong store fails without the log
         * having to be read. */
        unsigned int k;
        n += __builtin_sprintf(line + n, " fl=%02X m=%08X g3c=%08X gcc=%08X",
                               (read(TLS_G_LBL_8087EF08) >> 24) & 0xFFu,
                               read(TLS_G_LBL_807C709C + 0x0u),
                               read(TLS_G_LBL_807C709C + 0x3cu),
                               read(TLS_G_LBL_807C709C + 0xccu));
        n += __builtin_sprintf(line + n, " chain=%08X/%08X/%08X",
                               read(TLS_G_LBL_807C7090), read(TLS_G_LBL_807C7090 + 0x4u),
                               read(TLS_G_LBL_807C7090 + 0x8u));
        n += __builtin_sprintf(line + n, " dig=%08X n=%u lost=%u",
                               tls_case_digest(TLS_G_LBL_807C709C, TLS_G_CTX_SIZE / 4u, read),
                               s_call_n, s_call_lost);
        for (k = 0; k < (unsigned int)TLS_CASE_MEMALLOC_MAXCALL; ++k)
            n += __builtin_sprintf(line + n, " %08X/%08X/%08X/%08X/%08X",
                                   s_call_fn[k], s_call_r3[k], s_call_r4[k], s_call_r5[k],
                                   s_call_r6[k]);
        __builtin_printf("%s\n", line);
        return;
    }
    if (fn == TLS_CASE_MEMTEX) {
        /* AP-FQ: three 0x18-byte entries, the three records they point at, and the WHOLE log as a
         * digest.
         *
         * The `e` fields are `entry[4] / entry[8] / entry[0x11]` - the target pointer the body always
         * stores, the record pointer it may allocate, and the BYTE the free clears (the second byte
         * of the big-endian word at +0x10, i.e. bits 16..23 - AP-FG trap (KK) read as a byte inside
         * a word). The `r` fields read THROUGH `entry[8]`, which is the only way to compare a record
         * whose ADDRESS is decided by the allocator: `r=none` when the pointer is 0.
         *
         * THE LOG IS A DIGEST, not a list: this kind's log reaches 14 events (2 slicer + 3 x 3
         * allocator + 3 frees), which does not fit a line, and a PARTLY printed log would let a
         * difference in the tail agree on both sides (AP-FF trap (c)). Every slot's six fields, the
         * count and the overflow counter are hashed, so `n=` and `lost=` are printed beside it and a
         * differing `lg=` is a differing log. */
        unsigned int k;
        n += __builtin_sprintf(line + n, " cnt=%u", read(TLS_CASE_MT_SELF + 0x104u));
        for (k = 0; k < TLS_CASE_MT_ENTS; ++k) {
            u32 ent = TLS_CASE_MT_ENT + k * TLS_CASE_MT_ENTSTRIDE;
            n += __builtin_sprintf(line + n, " e%u=%08X/%08X/%02X", k,
                                   read(ent + 0x4u), read(ent + 0x8u),
                                   (read(ent + 0x10u) >> 16) & 0xFFu);
        }
        for (k = 0; k < TLS_CASE_MT_ENTS; ++k) {
            u32 rec = read(TLS_CASE_MT_ENT + k * TLS_CASE_MT_ENTSTRIDE + 0x8u);
            if (rec != 0u)
                n += __builtin_sprintf(line + n, " r%u=%08X/%08X/%08X/%08X/%08X", k,
                                       read(rec), read(rec + 0x4u), read(rec + 0x8u),
                                       read(rec + 0xcu), read(rec + 0x10u));
            else
                n += __builtin_sprintf(line + n, " r%u=none", k);
        }
        n += __builtin_sprintf(line + n, " n=%u lost=%u lg=%08X",
                               s_call_n, s_call_lost, tls_case_log_digest());
        __builtin_printf("%s\n", line);
        return;
    }
    if (fn == TLS_CASE_DCZERO) {
        /* AP-FR: `DCZeroRange` writes ZEROES into 32-byte blocks, so the payload cannot be "the
         * words the body wrote" - the interesting words are the ones it must NOT have written and
         * the ones on either side of a block boundary. The line prints six words at the addresses
         * that decide the cases (the offset-0 block, the offset-31 block, the second and third
         * blocks, the last block the longest range reaches, and the first word PAST every range)
         * plus a digest of the whole block, so a wrong block count and a wrong alignment are both
         * visible and neither is a call log.
         *
         * A DIGEST IS WEAKER THAN A WINDOW for diagnosis and it is used here because the block is
         * 96 words and a fixture row holds 16 - the same trade AP-FJ's locked-cache kind makes. */
        n += __builtin_sprintf(line + n, " b0=%08X e0=%08X b1=%08X b2=%08X b8=%08X past=%08X",
                               read(TLS_CASE_DCZ + 0x00u), read(TLS_CASE_DCZ + 0x1cu),
                               read(TLS_CASE_DCZ + 0x20u), read(TLS_CASE_DCZ + 0x40u),
                               read(TLS_CASE_DCZ + 0x100u), read(TLS_CASE_DCZ + 0x140u));
        n += __builtin_sprintf(line + n, " dig=%08X",
                               tls_case_digest(TLS_CASE_DCZ, TLS_CASE_DCZ_BYTES / 4u, read));
        __builtin_printf("%s\n", line);
        return;
    }
    if (fn == TLS_CASE_DMAWAIT) {
        /* AP-FS: the DMA queue spin's subject is a MODELLED REGISTER, so the payload is the published
         * model state (§17.4's rule): the HID2 the driver seeded, the HID2 the body left behind, and
         * the `len` it was given. `after == before` is the whole body's effect on the register - it
         * reads HID2 and writes nothing - and `len` is printed so the terminating cell is readable. */
        n += __builtin_sprintf(line + n, " hid2=%08X after=%08X len=%08X ql=%u",
                               read(TLS_CASE_MODEL + 0x0u), read(TLS_CASE_MODEL + 0x4u),
                               read(TLS_CASE_MODEL + 0x8u),
                               (read(TLS_CASE_MODEL + 0x4u) >> 24) & 0x0Fu);
        __builtin_printf("%s\n", line);
        return;
    }
    if (fn == TLS_CASE_ARBLEND3 || fn == TLS_CASE_ARBLEND4) {
        /* AP-FU: THIRTY-SIX words plus the caller's POINTER WORD, which is the one thing this kind
         * has that its three siblings do not: the body does not advance an argument through the
         * loop, it advances the word its argument POINTS AT (`stw r0, 0(r3)` at 0x8009103C). A body
         * that forgot that store would leave `pp` at 0x8170E000 while every one of the thirty-six
         * floats agreed - so `pp` is printed FIRST, where a diff is the first field after the
         * return, and it is 0x8170E000 + count*0x30 on both sides by construction.
         *
         * AP-FX: the FOUR-term kind shares this arm because its payload is the same shape and the
         * same two blocks - `pp` and the 36-word destination. What differs between the kinds is the
         * RECORD the body read (stride 0x1c vs 0x24, three index/weight pairs vs four), and that is
         * the case's, not the report's: printing it would be comparing the case with itself.
         *
         * 37 words does not fit a fixture row (`fixture.bits[16]`), so both kinds are on the
         * emitter's skip list and their bit-exact proof is `code_test.c`'s
         * `test_radar_accumulate3()` / `test_compass_accumulate4()`, which compute the blends and the
         * advanced pointer from the operands. */
        unsigned int k;
        n += __builtin_sprintf(line + n, " pp=%08X", read(TLS_CASE_AC_PP));
        for (k = 0; k < TLS_CASE_FOCUS_WORDS; ++k)
            n += __builtin_sprintf(line + n, " %08X", read(TLS_CASE_FOCUS_OUT + 4u * k));
        __builtin_printf("%s\n", line);
        return;
    }
    if (fn == TLS_CASE_MODELMTX) {
        /* AP-FY: THE ROOT's payload. `w5c=` is the ONE word the body writes into `self` (the
         * sub-context index, or -1 on the third path); `p58=` is the destination POINTER WORD the
         * case planted, printed because trap (QQQ) says a destination that is a pointer word is part
         * of the output; `m60=` is the first word of the matrix the body copies into `self+0x60`;
         * `nr=` is how many of the five borrowed callees it called (the tree's own copies do not
         * count, so this is a HARNESS observable and it is compared by the two harnesses, which is
         * exactly the call structure); and `dig=` covers the whole 0x3c0-byte destination, so a
         * body that wrote one matrix too few or too many differs even outside `d0=`. */
        n += __builtin_sprintf(line + n, " w5c=%08X p58=%08X m60=%08X nr=%u d0=%08X dl=%08X",
                               read(TLS_CASE_MD_SELF + 0x5cu), read(TLS_CASE_MD_SELF + 0x58u),
                               read(TLS_CASE_MD_SELF + 0x60u), s_md_nrec,
                               read(TLS_CASE_MD_DST + 0x00u),
                               read(TLS_CASE_MD_DST + (TLS_CASE_MD_DSTW - 1u) * 4u));
        n += __builtin_sprintf(line + n, " dig=%08X",
                               tls_case_digest(TLS_CASE_MD_DST, TLS_CASE_MD_DSTW, read));
        __builtin_printf("%s\n", line);
        return;
    }
    if (fn == TLS_CASE_LCDMAOUT || fn == TLS_CASE_LCDMAIN) {
        /* AP-FV: the payload starts with the PUBLISHED MODEL STATE - the two SPR words - and AP-GC
         * added the DECODE the driver published beside them (`nb=` the block count, `lc=`/`rm=` the
         * two addresses, `xt=` the number of transfers this case ran) plus a digest of EACH of the
         * two memory blocks. The line therefore shows the whole of what the body plus the engine
         * did, and nothing on it is re-derived here: an expression copied into the report is a third
         * copy of the semantics (trap (VVV)), so `nb=`/`lc=`/`rm=` come out of guest words the
         * DRIVER wrote from ITS OWN model's decode. */
        n += __builtin_sprintf(line + n, " u=%08X l=%08X nb=%u lc=%08X rm=%08X xt=%u",
                               read(TLS_CASE_DMA_ST + 0x00u), read(TLS_CASE_DMA_ST + 0x04u),
                               read(TLS_CASE_DMA_ST + 0x08u), read(TLS_CASE_DMA_ST + 0x0Cu),
                               read(TLS_CASE_DMA_ST + 0x10u), read(TLS_CASE_DMA_ST + 0x14u));
        n += __builtin_sprintf(line + n, " dc=%08X dr=%08X",
                               tls_case_digest(TLS_CASE_LCDMA_LC, TLS_CASE_LCDMA_BYTES / 4u, read),
                               tls_case_digest(TLS_CASE_LCDMA_RAM, TLS_CASE_LCDMA_BYTES / 4u, read));
        __builtin_printf("%s\n", line);
        return;
    }
    if (fn == TLS_CASE_FPA || fn == TLS_CASE_FPB) {
        /* AP-FW: the focus pipeline. The payload is
         *   `cnt=`  the caller's count (from the generator, which is shared - the same value both
         *           sides were driven with, so it is a LABEL and not a comparison)
         *   `d0=`   the first matrix's word 0 and the second matrix's word 0 (the first record's two
         *           blends - small integers in the tracked test, so a rounding difference cannot hide)
         *   `dl=`   the LAST word the body could have written, or the poison when count == 0
         *   `dig=`  a digest over the WHOLE 0x800-byte destination block, so a body that wrote one
         *           matrix too few or too many differs even outside d0/dl
         *   `pp=`   (A2C0 only) the pointer word the body advanced
         * The record array itself is NOT printed: it lives in the locked cache and the CASE wrote
         * it, so printing it would be comparing the case with itself. */
        unsigned int cnt = tls_case_fp_count(index);
        unsigned int last = (cnt == 0u) ? (TLS_CASE_FP_DST + (TLS_CASE_FP_DSTWORDS - 1u) * 4u)
                                        : (TLS_CASE_FP_DST + (cnt * 12u - 1u) * 4u);
        n += __builtin_sprintf(line + n, " cnt=%u d0=%08X/%08X dl=%08X", cnt,
                               read(TLS_CASE_FP_DST + 0x00u), read(TLS_CASE_FP_DST + 0x30u),
                               read(last));
        n += __builtin_sprintf(line + n, " dig=%08X",
                               tls_case_digest(TLS_CASE_FP_DST, TLS_CASE_FP_DSTWORDS, read));
        if (fn == TLS_CASE_FPB)
            n += __builtin_sprintf(line + n, " pp=%08X", read(TLS_CASE_FP_PP));
        __builtin_printf("%s\n", line);
        return;
    }
    /* AP-FK: `TLS_CASE_DEPTHGET` is a contiguous word list (the return field plus the fifteen-word
     * slot window), so it is NOT part of this branch even though its ordinal is above DTOR - it
     * falls through to the generic arm below, where `kind_region_base`/`count` describe it. The
     * first attempt at this kind had no such exclusion and printed TEXALLOC's `cache=`/`pay=` line
     * for it; both sides agreed, so `differing: 0` did not notice (AP-FF trap (c)'s shape: a report
     * arm that cannot describe the kind).
     *
     * AP-FL: THE BOUND IS NOW A CLOSED INTERVAL ON THIS ARM'S OWN KINDS (`DTOR .. TEXALLOC`), not
     * `>= DTOR minus a list of exceptions`. The open form is AP-FK trap (b) exactly: every kind
     * added ABOVE DTOR inherits this arm's last `else`, prints TEXALLOC's words, and AGREES on both
     * sides. The three AP-FL kinds are above the interval by construction, so they can only reach
     * the generic arm - and a kind that reaches neither is a compile-time hole, because the generic
     * arm's table below is the only place a region can come from.
     *
     * AP-FN (MEASURED - AP-FL'S INTERVAL WAS ONE KIND TOO NARROW): the interval was written
     * `.. TLS_CASE_TEXALLOC` (22), but this block HANDLES `TLS_CASE_MEMGET` (25) and
     * `TLS_CASE_LCENABLE` (26) - so both fell OUT of the arm that describes them and printed
     * `%04u %02d %08X` with no payload at all, i.e. `0032 25 00000000`, for every case since AP-FJ.
     * Both sides printed the same three fields, so `differing: 0` never noticed: THE TWO
     * CONSTRUCTOR TRANSCRIPTIONS' 0x1cc-BYTE OUTPUTS WERE NOT COMPARED BY THE 2 048-CASE RUN AT
     * ALL. The bound is now the last kind the block actually handles (`TLS_CASE_LCENABLE`), and the
     * interval's END is a named constant so the next kind added to the block moves it. Closing a
     * range is only a fix if it is closed over the arm's OWN kinds. */
    if (fn >= TLS_CASE_DTOR && fn <= TLS_CASE_LCENABLE) {
        /* AP-FG: the closure's five kinds. Each prints the words a person needs to diagnose a
         * differing digest, plus `n`/`lost` for the guest-call log - and NOT the log itself, whose
         * 5 registers per entry would not fit a line. `lbl_807C709C` is 0x1cc bytes = 115 words. */
        unsigned int k;
        if (fn == TLS_CASE_MEMGET) {
            /* AP-FJ: the singleton constructor's SECOND COPY (retail 0x80084C24). The compared
             * payload is the context it builds - a digest over 0x1cc bytes - plus the one-shot
             * flag, the destructor-chain node it registers, and the dispatch log. */
            n += __builtin_sprintf(line + n, " fl=%02X chain=%08X/%08X/%08X",
                                   (read(TLS_G_LBL_8087EF08) >> 24) & 0xFFu,
                                   read(TLS_G_LBL_807C7090),
                                   read(TLS_G_LBL_807C7090 + 0x4u),
                                   read(TLS_G_LBL_807C7090 + 0x8u));
            n += __builtin_sprintf(line + n, " c4=%08X c40=%08X c1b0=%08X",
                                   read(TLS_G_LBL_807C709C + 0x4u),
                                   read(TLS_G_LBL_807C709C + 0x40u),
                                   read(TLS_G_LBL_807C709C + 0x1b0u));
            n += __builtin_sprintf(line + n, " dig=%08X",
                                   tls_case_digest(TLS_G_LBL_807C709C, TLS_G_CTX_SIZE / 4u, read));
        } else if (fn == TLS_CASE_LCENABLE) {
            /* AP-FJ: this body's observable is MODEL state plus the scratchpad it zeroes. The four
             * model words are written by each arm below (HID2, MSR, the valid count, the tag
             * digest); the four memory words are the region's first two, one PAST what the body
             * zeroes, and a digest of the 16 KiB it must have cleared. */
            n += __builtin_sprintf(line + n, " msr=%08X hid2=%08X lcv=%u lct=%08X",
                                   read(TLS_CASE_MODEL + 0x0u), read(TLS_CASE_MODEL + 0x4u),
                                   read(TLS_CASE_MODEL + 0x8u), read(TLS_CASE_MODEL + 0xcu));
            n += __builtin_sprintf(line + n, " lc0=%08X lc1=%08X lcpast=%08X dig=%08X",
                                   read(TLS_CASE_LOCKED), read(TLS_CASE_LOCKED + 0x4u),
                                   read(TLS_CASE_LOCKED + 0x4000u),
                                   tls_case_digest(TLS_CASE_LOCKED, 0x4000u / 4u, read));
        } else if (fn == TLS_CASE_DTOR) {
            n += __builtin_sprintf(line + n, " flag=%02X c3c=%08X ccc=%08X c1b0=%08X",
                                   (read(TLS_G_LBL_8087EF08) >> 24) & 0xFFu,
                                   read(TLS_G_LBL_807C709C + 0x3cu),
                                   read(TLS_G_LBL_807C709C + 0xccu),
                                   read(TLS_G_LBL_807C709C + 0x1b0u));
            n += __builtin_sprintf(line + n, " chain=%08X/%08X/%08X",
                                   read(TLS_G_LBL_807C7090),
                                   read(TLS_G_LBL_807C7090 + 0x4u),
                                   read(TLS_G_LBL_807C7090 + 0x8u));
            n += __builtin_sprintf(line + n, " dig=%08X",
                                   tls_case_digest(TLS_G_LBL_807C709C, TLS_G_CTX_SIZE / 4u, read));
        } else if (fn == TLS_CASE_DESTROY) {
            /* AP-FH: the release path's five arena payloads, the flag, and a digest of the singleton
             * (which `fn_80084E78` rewrites: it puts `&lbl_807785D8` back at each block's +0). */
            n += __builtin_sprintf(line + n, " fl=%02X c14c=%08X c164=%08X c17c=%08X c194=%08X c1ac=%08X",
                                   (read(TLS_G_LBL_8087EF08) >> 24) & 0xFFu,
                                   read(TLS_G_LBL_807C709C + 0x14cu),
                                   read(TLS_G_LBL_807C709C + 0x164u),
                                   read(TLS_G_LBL_807C709C + 0x17cu),
                                   read(TLS_G_LBL_807C709C + 0x194u),
                                   read(TLS_G_LBL_807C709C + 0x1acu));
            n += __builtin_sprintf(line + n, " dig=%08X",
                                   tls_case_digest(TLS_G_LBL_807C709C, TLS_G_CTX_SIZE / 4u, read));
        } else if (fn == TLS_CASE_RELEASE) {
            n += __builtin_sprintf(line + n, " b0=%08X b14=%08X",
                                   read(TLS_CASE_DUNGEON), read(TLS_CASE_DUNGEON + 0x14u));
            n += __builtin_sprintf(line + n, " dig=%08X",
                                   tls_case_digest(TLS_G_LBL_807C709C, TLS_G_CTX_SIZE / 4u, read));
        } else if (fn == TLS_CASE_CTXINIT || fn == TLS_CASE_ARENAS) {
            static const unsigned int off[5] = { 0x138u, 0x150u, 0x168u, 0x180u, 0x198u };
            unsigned int base = (fn == TLS_CASE_CTXINIT) ? TLS_G_LBL_807C709C : TLS_CASE_DUNGEON;
            for (k = 0; k < 5u; ++k)
                n += __builtin_sprintf(line + n, " %08X/%08X/%08X",
                                       read(base + off[k] + 0x4u), read(base + off[k] + 0x8u),
                                       read(base + off[k] + 0x14u));
            n += __builtin_sprintf(line + n, " dig=%08X", tls_case_digest(base, TLS_G_CTX_SIZE / 4u, read));
        } else if (fn == TLS_CASE_ARENABLOCK) {
            unsigned int m = index / (unsigned int)TLS_CASE_KINDS;
            unsigned int lo = TLS_CASE_DUNGEON_MEM + (m % 8u);
            n += __builtin_sprintf(line + n, " blk=%08X/%08X/%08X",
                                   read(TLS_CASE_DUNGEON_BLK + 0x4u),
                                   read(TLS_CASE_DUNGEON_BLK + 0x8u),
                                   read(TLS_CASE_DUNGEON_BLK + 0x14u));
            n += __builtin_sprintf(line + n, " dig=%08X", tls_case_digest(lo, 0x40u, read));
        } else {
            /* TEXALLOC: the return IS the payload address, so the report reads THROUGH it - the
             * one place in this file where the compared words are addressed by a compared value. */
            n += __builtin_sprintf(line + n, " cache=%08X/%08X/%08X/%08X/%08X/%08X",
                                   read(0x807C80B0u), read(0x807C80B4u), read(0x807C80B8u),
                                   read(0x807C80BCu), read(0x807C80C0u), read(0x807C80C4u));
            if (ret_bits != 0u) {
                n += __builtin_sprintf(line + n, " pay=%08X/%08X/%08X/%08X/%08X",
                                       read(ret_bits), read(ret_bits + 0xcu), read(ret_bits + 0x18u),
                                       read(ret_bits + 0x1cu), read(ret_bits + 0x1c4u));
                n += __builtin_sprintf(line + n, " dig=%08X",
                                       tls_case_digest(ret_bits, 0x1c8u / 4u, read));
            }
        }
        n += __builtin_sprintf(line + n, " n=%u lost=%u", s_call_n, s_call_lost);
        __builtin_printf("%s\n", line);
        return;
    }
    if (fn == TLS_CASE_MTXMULTVEC)      { addr = TLS_CASE_DST;         count = 3;  }
    else if (fn == TLS_CASE_MTXQUAT)    { addr = TLS_CASE_MTX;         count = 12; }
    else if (fn == TLS_CASE_GAUGE_INIT) { addr = TLS_CASE_OBJ;         count = 11; }
    else if (fn == TLS_CASE_VTXHOOK)    { addr = TLS_G_LBL_807CA2D8;   count = 1;  }
    else if (fn == TLS_CASE_NETSDK)     { addr = TLS_CASE_OBJ;         count = 1;  }
    else if (fn == TLS_CASE_LH_CTOR)    { addr = TLS_CASE_OBJ;         count = 2;  }
    else if (fn == TLS_CASE_FIELD_INIT) { addr = TLS_CASE_OBJ;         count = 7;  }
    else if (fn == TLS_CASE_LH_NAME)    { addr = TLS_CASE_OBJ;         count = 0;  }
    /* AP-FK: the slot window, ALWAYS the full fifteen words - the body writes ONE of them and may
     * write it BEFORE the table (the modulus is signed), and a line of constant length makes a diff
     * a position rather than a shift. */
    else if (fn == TLS_CASE_DEPTHGET)   { addr = TLS_CASE_DEPTH + TLS_CASE_DEPTH_WINOFF;
                                          count = (int)TLS_CASE_DEPTH_KEYS;           }
    /* AP-FL: the head's closure's three matrix leaves. All twelve words of a Mtx are written by
     * every one of them, so the whole matrix is the compared region. */
    else if (fn == TLS_CASE_MTXCONCAT)  { addr = TLS_CASE_MTX;         count = 12; }
    else if (fn == TLS_CASE_MCOPY)      { addr = TLS_CASE_MTX2;        count = 12; }
    else if (fn == TLS_CASE_MCONCAT)    { addr = TLS_CASE_MTX;         count = 12; }
    /* AP-FM: the walker's destination is THREE matrices, not one, because the body writes exactly
     * `count` of them (0..3) and the count is part of what is being proven. That makes the line 36
     * words - more than a fixture row holds (`fixture.bits[16]`, one of them the return) - so this
     * kind is on the fixture emitter's skip list and its bit-exact proof is
     * `code_test.c`'s `test_focus_matrices()`, which computes the product from the operands.
     * The unreached matrices are NOT omitted from the line: they stay poisoned on both sides, which
     * is what makes "one matrix too few" and "one matrix too many" differing words. */
    else if (fn == TLS_CASE_FOCUSMV)    { addr = TLS_CASE_FOCUS_OUT;
                                          count = (int)TLS_CASE_FOCUS_WORDS; }
    /* AP-FO: the indexed sibling prints the same 36-word array - three matrices, the unreached ones
     * still poisoned - so a wrong INDEX is a differing word in a known position. */
    else if (fn == TLS_CASE_FOCUSIDX)   { addr = TLS_CASE_FOCUS_OUT;
                                          count = (int)TLS_CASE_FOCUS_WORDS; }
    /* AP-FR: the two blend loops write `count` (1..3) matrices of three, and the poison on the ones
     * they do not reach is the point - so the region is all three matrices, exactly as AP-FM's
     * walker's is. 36 words is more than a fixture row holds, which is why both kinds are on the
     * emitter's skip list and their bit-exact proof is `code_test.c`'s `test_matrix_blend()`. */
    else if (fn == TLS_CASE_BLEND2)     { addr = TLS_CASE_BLEND_OUT;
                                          count = (int)TLS_CASE_BLEND_WORDS; }
    else if (fn == TLS_CASE_BLEND3)     { addr = TLS_CASE_BLEND_OUT;
                                          count = (int)TLS_CASE_BLEND_WORDS; }
    /* AP-FS: the radar loops write `count` (0..3) matrices into the same three-matrix region, and
     * count 0 must leave all 36 words poisoned - so the region is all three, as AP-FM/AP-FR's are.
     * 36 words is more than a fixture row holds, which is why both are on the emitter's skip list. */
    else if (fn == TLS_CASE_RADARMV)    { addr = TLS_CASE_FOCUS_OUT;
                                          count = (int)TLS_CASE_FOCUS_WORDS; }
    else if (fn == TLS_CASE_RADARB)     { addr = TLS_CASE_FOCUS_OUT;
                                          count = (int)TLS_CASE_FOCUS_WORDS; }
    /* AP-FT: the accumulating leaf writes `count` (0..3) matrices into the same region, and count 0
     * must leave all 36 words poisoned - so the region is all three, as every sibling's is. */
    else if (fn == TLS_CASE_ARBLEND)    { addr = TLS_CASE_FOCUS_OUT;
                                          count = (int)TLS_CASE_FOCUS_WORDS; }

    for (i = 0; i < count; ++i)
        n += __builtin_sprintf(line + n, " %08X", read(addr + 4u * (unsigned int)i));
    __builtin_printf("%s\n", line);
}

#endif /* TLS_CODE_CASES_H */
