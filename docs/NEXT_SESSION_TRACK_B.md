# TRACK B — NEXT SESSION (paste as the first message of the session)

> The banners below are the newest ones (AP-FQ … AP-FI); anything older (AP-FH and before) is in this
> file's history: `git log --oneline -- docs/NEXT_SESSION_TRACK_B.md`. The per-section record —
> decisions, proofs, refusals and every trap — is `DEEPSEEK_HARNESS_HANDOVER.md` §5c.46 **AT THE END
> OF THAT FILE**. **ITS FRONT PAGE IS STALE**: `NEXT SESSION — START HERE` still leads with **AP-EY**,
> nineteen banners behind the newest (**AP-FQ**). Read the §5c.46 block from the END, newest last, or
> read this file.

> **§5c.46 AP-FQ (BATCH 15, NEWEST): THE LAST LEAF BUT ONE LANDS — `atn_Lockon_updateTargetTextures` (628 B, 0.282 %), 157 instructions, retail **0x800954DC** (the slot between `fn_80095300`+0x1DC and `fn_80095750`, and 0x274 == 628 matches the instruction count), the last leaf of the head's closure that is not `atn_Model_updateMatrices`. The body: for each of `self->[0x104]` targets it resolves ONE 0x18-byte entry (`idx = a[k]` SIGNED, `<= -1` SKIPS; `entry = *(u32*)(b[k] + 0xc) + idx * 0x18`), allocates the entry's `+8` **0x14-byte record** with `mem_alloc(0x14, 6)` at **FOUR separate sites** (one before each store, each re-reading `+8`), writes `+0`/`+4` = the f32 argument and `+0xc`/`+0x10` = the two `r5` floats (leaving `+8` at the `.sdata2` constant), then frees through `atn_LH_Texture_destructAndFree(entry[4], 1)` when **`+0x11 != 0 && +4 != 0`**, and ALWAYS stores the target into `+4` below the branch. `228 = RESOLVED 62 + still-missing 166`, `READY 158 / BLOCKED 3`, **link 166 distinct** (the five new data symbols are placed, so `NEWLY undefined: 0`; the FIRST link read `NEWLY undefined (5)`), vectors **91 + 49 + 438**, units **5/5 + 17/17**, proto **40 = 40 + 0**, `24 = 18 + 6 refused`, data layer **609 = 382 + 224 + 3** (`NEWLY undefined (5)`: `lbl_80880B88..B98`, fixed point **`6D73C09F…`**), `990/990`, **2048 / 0 over 36 kinds**, and the closure prices move **`atn_Lockon_updateTargetTextures` 1 / 628 B → 0 bodies** and **`atn_HUD_projectWorldPoints` 15 / 7 204 → 14 / 6 576 B**, so the head's remaining weight is `atn_Model_updateMatrices` (1 036 B, **13 bodies / 6 100 B**). **THREE TRAPS.** (GGG) **A CASE ARM THAT WRITES A FIELD AT THE WRONG OFFSET IS INVISIBLE TO THE COMPARISON**: this batch's first version armed the free with `store(entry+0x10, 0x01000000)`, which puts the flag at **+0x10**, not +0x11 — so `lbz r0, 17(r24)` read 0 for every case, the free NEVER RAN, and `differing: 0` was true and worthless (AP-FG trap (KK) in a new arm). The instrument was **COUNTING THE SHAPES**: `n=0` on 35 of 56 cases where the lattice predicts 18; after the fix `n=0: 31, 1: 2, 2: 1, 3: 1, 5: 4, 6: 7, 8: 3, 9: 3, 10: 1, 11: 2, 14: 1`. (HHH) **A BORROWED BODY WITH SIDE EFFECTS CAN ONLY BE COMPARED AT ITS BOUNDARY**: `atn_LH_Texture_destructAndFree` is `T` in `build/port_be/game_depth.o`, so the real port links the tree's copy and the harnesses link a `code_cases.h` transcription that RECORDS and returns `this` — the case set therefore never frees a pointer whose target the rest of the case reads. (III) **A DIMENSION THAT SWITCHES EVERYTHING OFF MUST NOT BE AN AXIS**: the null-target early return is ONE case (m = 55), not half the lattice, or every row would run with no target. Also: this kind's call log reaches **fourteen** events, so the line prints a **whole-log digest** (`lg=`) rather than a prefix. **No runner byte moved, so no gate is owed.** Detail: `docs/PHASE1_CODE_LAYER.md` §24.
> **§5c.46 AP-FP (BATCH 14, previous): THE THIRD COPY OF THE CONSTRUCTOR LANDS, AND THE 5-vs-3 IS ANSWERED — `mem_alloc` (440 B, 0.004 %), 110 instructions, retail **0x80084320** (an address in NO symbol table: the slot between `fn_80084110`+0x210 and `mem_free`, and its size matches the `asm` block's instruction count). It is `mem_getAllocSize`'s body with a different tail — the retail carries the field-context singleton's constructor **THREE** times — and it is the only copy that RETURNS anything: the epilogue does not touch `r3`, so `mem_alloc` returns `fn_800832AC`'s answer. `228 = RESOLVED 62 + still-missing 166`, `READY 158 / BLOCKED 3`, link 166, vectors **91 + 49 + 415**, units 5/5 + 16/16, proto **39 = 39 + 0**, `24 = 18 + 6 refused`, data layer **604 = 377 + 224 + 3** (`3FEC3EE3…`, **NO new symbol**), `990/990`, **`NEWLY undefined: 0`**, **2048 / 0 over 35 kinds**; closure prices **`atn_HUD_projectWorldPoints` 16 / 7 644 → 15 / 7 204 B** and **`atn_Lockon_updateTargetTextures` 2 / 1 068 → 1 / 628 B** — the next body is ONE body. **THE ANSWER (23.1): THE ALLOCATOR'S TWO "GUARDS" ARE NOT FLAGS, THEY ARE THE TWO BLOCKS THE SLICER CARVED.** `fn_80082CAC` — which the CONSTRUCTOR calls — stores its two sub-allocation results at `ctx+0x3c` (retail `bctrl` @0x80082F80, `stw r3, 60(r30)` @0x80082F84) and `ctx+0xcc` (`bctrl` @0x800831E8, `stw r3, 204(r30)` @0x800831EC), and `fn_800832AC` re-reads **exactly those two words** at 0x800833A0 / 0x800833EC. So a constructor run GUARANTEES both small containers are tried: a cold ordinary-class case with `request <= 0x40` makes **FIVE** recorded dispatches (2 slicer + 3 allocator), and **five is the retail's** — the recorded "oracle's 3" was the side that was wrong. The shape census says so without a digest: `n=1: 4, n=2: 11, n=3: 15, n=4: 6, n=5: 22` over 58 cases. **THREE TRAPS.** (DDD) **A CONDITIONAL BRANCH'S CONDITION IS THE LAST INSTRUCTION THAT SET CR0, NOT THE LAST ARITHMETIC ONE**: both zero-fill loops are `cmplw` / `bc 4,0` / `addi` / **`subf` with `Rc=0`** (word `7C090050`) / `rlwinm` / `mtctr` / `bc 4,0` — the second branch RE-TESTS the `cmplw`'s CR0 and is NOT taken, so the loops run; a reading that computed the guard from the arithmetic would drop both zero-fills in all THREE copies and they would still agree with each other, because the digest cannot see it. The instrument is the Rc bit in the raw word (`build/guest_image.mem1`), the third reading — neither the `asm` block's two `bge`s nor `port_retail.py`'s two `bc 4,0`s shows it. (EEE) **A MODEL THAT READS AN ARGUMENT REGISTER AFTER A CALL IS READING THE CALLEE'S SCRATCH**: this batch's first run disagreed on 18 of 58 cases with an IDENTICAL digest because `o_mem_alloc` read the request from `c->gpr[29]` after `fn_80084EE8`→`fn_8022AB18` had written `c->gpr[29] = size` — the retail's r29 is CALLEE-SAVED, so the model keeps it in a C local (the PORT's local was right all along). (FFF) **TWO KINDS OF THING IN ONE FIELD**: `ctx+0x3c` is a case-input flag (`g3c=00000001`) on the warm path and a block POINTER (`g3c=81709000`) on the cold one, so the line prints both and the case that produced it. **No runner byte moved, so no gate is owed.** Detail: `docs/PHASE1_CODE_LAYER.md` §23.
> **§5c.46 AP-FO (BATCH 13, previous): THE INDEXED SIBLING LANDS — `fn_8009A504` (128 B, 0.059 %), 32 instructions, one load and one multiply away from its neighbour: **`out[i] = parent * (B[idx[i]] * A[i])`**, six slots (`out`, `A`, **B indexed and FIXED**, `idx` advancing by **4**, `count`, parent), the index a WORD scaled by a SIGNED `mulli ..., 0x30` with **no bounds check** (a negative index WRAPS; driven 0..3 and the wrap named, not driven). `228 = RESOLVED 62 + still-missing 166`, `READY 158 / BLOCKED 3`, link 166, vectors **91 + 49 + 390**, units 5/5 + 16/16, proto **38 = 38 + 0**, `24 = 18 + 6 refused`, data layer **604 = 377 + 224 + 3** (`3FEC3EE3…`, unchanged), `990/990`, **`NEWLY undefined: 0`**, **2048 / 0 over 34 kinds**; both readings agree MECHANICALLY (`build/asm_diff.py`: **32 of 32, DIFFERENCES: 0**) after the tool's own callee table gained `PSMTXConcat`. **TWO TRAPS.** (1) **THE INDIRECTION IS THE BODY, SO AN ASCENDING INDEX WOULD HIDE IT**: with {0,1,2} in order `B[idx[i]]` IS `B[i]` and a port that ignored `r31` would produce the same twelve words — the case set draws a PERMUTATION (`{0,1,2,3}`, `{2,0,3,1}`, `{3,2,1,0}`, `{1,3,0,2}`) and the test states both halves (`out[0]` IS `parent*(B[2]*A[0])` and is NOT `parent*(B[0]*A[0])`). (2) **A LINE-CONFINED CENSUS CANNOT SEE A TWO-LINE SIGNATURE** (CCC): `port_chain.py fn_8009A504` read **"1 body to write"** while the definition sat in `focus.c`, because `implemented()` is line-confined on purpose (so a match cannot run out of a multi-line `#define`) and a wrapped parameter list is invisible to it — the fix is the PORT'S ONE-LINE STYLE, now written into the body's comment; **re-run `port_chain.py` on a new body IMMEDIATELY, before pricing it**. **No runner byte moved, so no gate is owed.** Detail: `docs/PHASE1_CODE_LAYER.md` §22.
> **§5c.46 AP-FN (BATCH 12, previous): THE FIELD CONTEXT'S ALLOCATOR LANDS — `fn_800832AC` (872 B, 0.026 %), the body `mem_alloc` dispatches into, is 218 instructions whose TWO READINGS were compared by a PROGRAM for the first time: `build/asm_diff.py` canonicalises the `asm` block against `port_retail.py` (decimal numbers, `mr`→`or`, `subi`→`addi -imm`, `beq`/`bne`/`bgt`/`ble`→`bc BO,BI,<absolute target>` from the label's own offset, `bl <name>`→address) and prints **218 of 218 equal, DIFFERENCES: 0**. `228 = RESOLVED 62 + still-missing 166`, `READY 158 / BLOCKED 3` (share 0.488 %, unchanged), link 166, vectors **91 + 49 + 386**, units 5/5 + 16/16, proto **37 = 37 + 0**, `24 = 18 + 6 refused`, data layer **604 = 377 + 224 + 3** (`3FEC3EE3…`, NO new symbol), `990/990`, **`NEWLY undefined: 0`**, **2048 / 0 over 33 kinds** — and the closure prices move: **`mem_alloc` 2 bodies / 1 312 B → 1 / 440 B**, **`atn_Lockon_updateTargetTextures` 3 / 1 940 → 2 / 1 068**, so **`mem_alloc` (440 B) is the ONLY body left in front of the head's closure's ROOT**. The body: kind `0xd`→`+0x168` alone, `0xe`→`+0x180`, `0x9`→`+0x198`; otherwise the MODE WORD picks the order — **mode 0: `+0x38`, `+0xc8`, `+0x138`, `+0x150`, `+0x168`; mode 1: `+0xc8`, `+0x150`, `+0x168`; neither: `+0x150`, `+0x168`** — so the order is NOT the offset order and the two modes differ (an ascending loop is wrong in three of six combinations); the mode word is loaded ONCE at `0x80083340` and compared twice (`cmpwi r3,0` then `cmpwi r3,1`) while the `0x800834C4` arm RELOADS it; and **both boundaries are `cmplwi`, i.e. UNSIGNED**, so `request = 0xFFFFFFF0` skips both small containers. **TRAP: A CASE GENERATOR BUILT FROM INDEPENDENT-LOOKING MODULO AXES IS A LATTICE** — the first set used class `m % 6` and mode `(m / 2) % 3`, both period 6 in `m`, so (mode 0, ordinary class) — the only pair that walks five containers — NEVER OCCURRED, and `differing: 0` read clean while all 62 cases made 1–2 dispatches (`n=1: 46, n=2: 16, n=3/4/5: 0`); the fix is an explicit lattice over the ordinal and the distribution is now **n=1: 18, n=2: 12, n=3: 19, n=4: 6, n=5: 7**. The instrument is COUNTING THE SHAPES of the emitted lines. **No runner byte moved, so no gate is owed.** Detail: `docs/PHASE1_CODE_LAYER.md` §21.
> **§5c.46 AP-FM (BATCH 11, previous): THE ARRAY WALKER LANDS — `fn_8009A490` (116 B, **0.480 %**) is the best bytes-per-share body left in the project (3.7x the root's ratio) and the SECOND leaf of the head's closure chosen by the CLOSURE PRICER rather than by the share ranking. `228 = RESOLVED 62 + still-missing 166`, **`READY 158 / BLOCKED 3`** (share 0.488 %, unchanged), link 166, vectors **91 + 49 + 371**, units **5/5 + 16/16**, proto **36 = 36 + 0**, `24 call sites = 18 compatible + 6 refused`, data layer **604 = 377 + 224 + 3** (`3FEC3EE3…`, NO new symbol), `990/990`, **`NEWLY undefined: 0`**, **2048 cases / 0 differing over 32 kinds** — and **the closure price moves 19 bodies / 8 760 B → 18 / 8 644 B** while NO link line moves, because the body is called only from `asm` bodies. **`out[i] = parent * (B[i] * A[i])`, and the FIRST `bl PSMTXConcat` is `(r3, r4, r5) = (r30, r31, r27)` — THE SECOND SOURCE IS THE FIRST MATRIX** — with the parent multiplying on the LEFT from ONE matrix that does NOT advance; the single caller passes **`lis r3, 0xe000`** (the locked L1 scratchpad) and **`r6` = an AREA ID as the count**. **THE LOOP IS TEST-FIRST** (`b` past the body to `cmpwi r28, 0`), so count 0 writes nothing while a do-while writes one matrix too many — which is why the compared window is **THREE matrices / 36 words with the whole array poisoned**, and why the kind is on the fixture emitter's **SKIP list** (36 words > a row's 15; `test_focus_matrices()` carries the bit-exact proof and states the two wrong readings as different numbers: source-swapped reads (124,188,336), right-side parent reads (211,422,633), the body reads **(122,189,333)**). **THE COUNT IS NOT CLAMPED** (`cmpwi`/`bne` on `0xFF……` walks ~2^32 matrices), so it is driven 0..3 and deliberately NOT negative. **No runner byte moved, so no gate is owed.** Traps: (a) **A NEW TEST'S FIRST FAILURE IS MORE OFTEN THE TEST — TWICE IN ONE BATCH**: the expectation composed `ref_mtx_concat(A,B)` while the body is `B*A`, and `focus_poisoned()` counted the words that were **NOT** poison so all four of its checks answered the opposite question — the tell was READING THE VALUES (the triple right, `words_differ` wrong); (b) **THE THIRD OPEN ORDINAL RANGE WAS THE ORACLE'S DRIVER** (`fn >= TLS_CASE_DESTROY` → the CLOSED pair `DESTROY`/`RELEASE`, and its final `else`, which used to run `PSVECMag` for any kind without an arm, now prints `ORACLE: no arm for kind N` and exits 2 — all three ordinal ranges in the harness are now closed); (c) a `bc 4, 2` inside a body is **`bne`** (the sense bit is `BO` bit 3). Detail: `docs/PHASE1_CODE_LAYER.md` §20.
> **§5c.46 AP-FL (BATCH 10, previous): THE HEAD'S CLOSURE'S THREE LEAVES LAND — `PSMTXConcat` (204 B, **0.729 %**), `atn_Matrix_copy` (52 B, **0.143 %**) and `atn_Matrix_concat` (16 B, **0.086 %**): 272 PPC bytes worth **0.958 %** of the timeline, which is **1.96x THE WHOLE REMAINING QUEUE (0.488 %)** — and **the identity does not move, because none of the three is in the 166**: the closure price does, **22 bodies / 9 032 B → 19 / 8 760 B**. Numbers: **`228 = RESOLVED 62 + still-missing 166`**, **`READY 158 / BLOCKED 3`** (share 0.488 %, unchanged), vectors **91 + 49 + 361**, units **5/5 + 15/15**, proto **35 = 35 + 0**, **`24 call sites = 18 compatible + 6 refused`**, data layer **`604 = 377 + 224 + 3`** (`3FEC3EE3…`, ONE new symbol), `990/990`, **`NEWLY undefined: 0`**, **2048 cases / 0 differing over 31 kinds**. **`atn_Matrix_concat` IS FOUR INSTRUCTIONS AND THREE OF THEM PERMUTE THE ARGUMENTS** (`or r0,r3,r3 ; or r3,r5,r5 ; or r5,r0,r0 ; b PSMTXConcat`), so `atn_Matrix_concat(ab, b, a)` IS `PSMTXConcat(a, b, ab)` — a "natural" ordering compiles, links, runs and is wrong on all twelve words; the tree declares both matrix bodies `(void)`, so the slots came from the instruction stream PLUS a caller (`src/game_compass.c` reads the result back out of the FIRST slot). **`lbl_8087E7B8` IS A PAIR**: `lis r6,-32632` is **0x8088** (the immediate is negative), the address is 0x8087E7B8 and the two image words are **{0.0, 1.0}** — the three `ps_madds1 fN, f31, ...` steps broadcast its ODD element, so a `tls_bc(1.0f)` re-derivation corrupts three of the twelve output words. **No runner byte moved, so no gate is owed.** Traps: (a) **THE SEEDING ARM SAT BELOW AN ORDINAL-RANGE ARM AND `differing: 0` DID NOT NOTICE** (`if (fn >= TLS_CASE_DTOR)` swallowed kinds 28-30: the operands were never written, both sides read the previous case's leftovers, MCOPY printed twelve ZEROS on both sides — the instrument that caught it was READING THE EMITTED LINE; the REPORT arm's open range and the ORACLE's driver had the same shape and are now both closed); (b) **A CENSUS READ A COMMENT AS A CALL SITE** (`call PSMTX.c:14 /* Function 3: PSMTXConcat (PSMTXConcat) */ -> REFUSED: the unit has no visible prototype`; `port_code_proto.py` now blanks comments while preserving newlines); (c) **A NEW TEST'S FIRST FAILURE IS MORE OFTEN THE TEST THAN THE BODY** (the translation column was asserted at word offset 7 instead of 11 — AP-FK §18.3, second batch running). Detail: `docs/PHASE1_CODE_LAYER.md` §19.

> **§5c.46 AP-FK (BATCH 9, previous): THE RE-PRICED BODY LANDS — `fn_800D6898` (272 B, **0.290 %**) is ONE transliteration with THREE BORROWED accessors (the tree's own C bodies in `src/GXTexture.c`, `T` in `build/port_be/GXTexture.o`), so the four-session-old "REFUSED — its callees are `asm`" was false and is now paid: **`228 = RESOLVED 62 + still-missing 166`**, **`READY 158 / BLOCKED 3`**, share **0.778 % → 0.488 %**, vectors **91 + 49 + 345**, units **5/5 + 14/14**, proto **32 = 32 + 0**, **`24 call sites = 18 compatible + 6 refused`**, data layer **`603 = 376 + 224 + 3`** (`449C4E26…`, unchanged), `990/990`, **`NEWLY undefined: 0`**. **THE PROPERTY NOTHING HAD NOTICED: `arg % n` IS SIGNED** (`divw`/`mullw`/`subf`), so a negative argument writes the key at `self+0x188` — four bytes BEFORE the table — and returns `self-4`, a pointer BEFORE the container; **measured** (compared case 55), and it is why the compared window is **fifteen words** (`+0x170..+0x1A8`, slots -7..+7), not the eight table entries — fifteen is also the most a fixture row can hold (`fixture.bits[16]`, one of them the return). **`cmplwi` IS UNSIGNED**: a class BELOW 8 gives `0xFFFFFFF8 > 2`, so classes 0..7 do NOT take the early return; only 8/9/10 return 0. **The ORACLE re-reads the three borrowed words itself**, so the 2 048-case run proves the TREE's accessors too — the only place in the layer where the second reading covers a TREE body. **No runner byte moved, so no gate is owed.** Traps: (a) **A MODULUS ON A SIGNED NEGATIVE DIVIDEND LANDS OUTSIDE ITS TABLE**; (b) **AN ORDINAL-RANGE REPORT ARM CATCHES EVERY NEW KIND ABOVE ITS BOUND** (kind 27 first printed TEXALLOC's line and BOTH SIDES AGREED — `differing: 0` did not notice; AP-FF trap (c) again); (c) **A DECOMPILED C CALLER CAN LOSE ITS ARGUMENTS** (`void fn_800D6A80(void) { fn_800D6898(); }` — two real C call sites in a COMPILED unit for a 3-parameter body); (d) **A FIXTURE ROW HOLDS SIXTEEN WORDS**. Detail: `docs/PHASE1_CODE_LAYER.md` §18.

> **§5c.46 AP-FJ (BATCH 8): THE BOOT PATH'S LAYER 3 CLOSES AND THE QUEUE'S HEAD BY SHARE LANDS — `fn_805ED2C0` (204 B, **0.513 %**, REFUSED since AP-FB) and `mem_getAllocSize` (420 B, the last entry-path symbol), **624 PPC bytes**, `228 = RESOLVED 61 + still-missing 167` (`189 = 22 + 167`), **`READY 159 / BLOCKED 3`**, vectors **91 + 49 + 327**, units **5/5 + 13/13**, `990/990`, proto **31 = 31 + 0**, **`22 call sites = 18 compatible + 4 refused`**, **`NEWLY undefined: 0`**, data layer **603 = 376 + 224 + 3** (unchanged, `449C4E26…`). **`port_boot_order.py` now prints NO layer line at all: "of the missing: 0 are on the entry path".** **THE HEAD WAS ONE REAL INSTRUCTION REPEATED 512 TIMES**: the runner renders `dcbt` as nothing, `dcbst`/`mtdbat3l`/`mtdbat3u` through the instruction FALLBACK (`pc += 4`, no state), and **`dcbz_l` as `ppc_dcbz_l(ctx, ea, cia)` — the real model** — so `tls_platform_lc_dcbz_l()` is cpu.c:1027 transcribed (512 tags, `HID2[DCHERR]`, the machine-check condition, the eager 32-byte zero), the scratchpad is **mapped at 0xE0000000 + 64 KiB** (`tls_boot_map_regions`, mirroring the runner's `g_locked_cache`), and **the machine check is a NAMED FATAL** (the retail path cannot reach it: `fn_805ED390` disables interrupts first; `test_locked_cache()` proves it FIRES with setjmp/longjmp). **THE OTHER BODY'S NAME LIES**: retail **0x80084C24** is the field-context singleton's constructor — `fn_80082970`'s code written out INLINE, then `__register_global_object`, the flag and the dispatch (`port_retail --follow`: `bl 0x80084E50` x5 = `field_initContext`, `0x80082CAC`, `0x80695420`, `0x80083AD4`) — so the retail carries the constructor TWICE and **the test compares both copies' 0x1cc bytes**; its one-slot prototype is the TREE's own call (`game_battle.c:230`), against **174 inert `(void)` declarations**. **No runner byte moved, so no gate is owed.** **AND A FOUR-SESSION-OLD REFUSAL WAS FALSE**: `fn_800D6898` (0.290 %, the #2 body) was refused as "its three callees are not native-callable — they are inside `src`'s `asm` blocks", but all three (`fn_806163B0`/`fn_80616400`/`fn_80616430`) are **C bodies in `src/GXTexture.c` and are `T` in `build/port_be/GXTexture.o`** (the retail's sizes agree: 12/8/12 B) — so its closure is **1 body / 272 PPC bytes** with three BORROWED callees, and it is now the cheapest remaining body of weight (§17.7). Traps: (a) **A DECOMPILED NAME CAN LIE ABOUT THE BODY**; (b) **THE REFERENCE MODELS HALF AN INSTRUCTION SET**; (c) **A `*/` INSIDE A COMMENT'S PROSE ENDS THE COMMENT**; (d) **A POISONED POINTER FIELD IS A HANG, NOT A FAILURE** (`OSLockMutex(0xA5A5A5A5)` slept for ever; found with gdb attach); (e) the fixture table re-pointed on the kind count (AP-FB (a), seventh time). Detail: `docs/PHASE1_CODE_LAYER.md` §17.

> **§5c.46 AP-FI (BATCH 7, previous): THE HID0 TRIO LANDS — AND IT IS A DECISION, not a transliteration: `DCEnable` (20 B), `ICEnable` (20 B), `ICFlashInvalidate` (16 B), **56 PPC bytes**, and **THE FIRST BATCH WHOSE REFERENCE IS A NO-OP**.** `228 = RESOLVED 59 + still-missing 169`, **`READY 161 / BLOCKED 3`**, **`20 call sites = 16 compatible + 4 refused`**. **THE MEASUREMENT THAT MADE IT A DECISION**: `chunk_0378`'s `label_805ED140` renders `mfhid0` as `ppc_fallback_instruction(...); return;` — so the reference's `DCEnable` is `fence(); return;` and never executes the `ori r3, r3, 0x4000` either: **the reference is a model of the disassembler giving up twice.** The port takes the HARDWARE's side (HID0 is a real modelled register written by a real `PPCMthid0`) and these three get **NO case kind** — **AGREEMENT IS THE DEFECT** — so `differing: 0` staying unchanged is the confirmation. Proof: `test_hid0_trio()`, nine checks (each bit, the read-modify-write, idempotence). Traps: **a reference that no-ops is not a model**; **a zero-argument prototype accepts a zero-argument call with no declaration at all**; **a layer must count its own dependencies separately from the census's** (it supplied `PPCMthid0`/`PPCSync`/`PPCIsync`, which the census never contained).




You are **Track B** (native PC port) for *Project The Maybe(Not) Last Story*. Workspace
`G:\Program\Project The Maybe(Not) Last Story`, branch `track-b`. The destination is a native x86-64
build from decompiled C, not a faster static-recompilation runner.

First: read `docs/PHASE1_CODE_LAYER.md` in full — §1–§8 are AP-FA, §9 AP-FB, §10 AP-FC, §11 AP-FD,
§12 AP-FE, §13 AP-FF, §14 AP-FG, §15 AP-FH, §16 AP-FI, §17 AP-FJ (the boot path's layer 3 closes,
the head by share lands, one body's name lies about it), §18 AP-FK (the re-priced body lands: a
signed modulus that writes before its own table), §19 AP-FL (the head's closure's three leaves:
272 bytes worth 1.96x the whole remaining queue, an argument rotation that is the body, and a
comparison that agreed with itself over stale memory), §20 AP-FM (the array walker: 116 B for
0.480 %, two `bl PSMTXConcat` per iteration, a test-first loop whose count is UNCLAMPED, and TWO of
the batch's own new instruments wrong before the body was), §21 AP-FN (the allocator: 872 B, a
mechanical two-readings check, and a case set that never reached an arm), §22 AP-FO (the indexed
sibling, and a census that cannot see a signature on two lines), §23 AP-FP (the third copy of the
constructor: `mem_alloc`, the 5-vs-3 answered, a `bc` whose CR0 a `subf` with Rc=0 never set, and a
model that read an argument register after a call) and **§24 AP-FQ (the last leaf but one: a lazy
0x14-byte record allocated at four sites, a two-guard free through a BORROWED tree body, a test-first
loop, a whole-log digest, and a case arm that armed a byte at the wrong offset for one run)** — then
`docs/PHASE1_PLATFORM_MODEL.md` §1–§8
and §12, then `DEEPSEEK_HARNESS_HANDOVER.md` §5c.46 **AP-FQ**, AP-FP, AP-FO, AP-FN, AP-FM, AP-FL, AP-FK,
AP-FJ, AP-FI, AP-FH, AP-FG, AP-FF, AP-FE, AP-FD, AP-FC, AP-FB, AP-FA, AP-EZ (2/2), AP-EZ (1/2), AP-EY,
AP-EX and AP-EW.

## The one-sentence state

**The runner is untouched and the accepted state is still 2 259 rows** — gate PASS attempt 1
(`logs_ap/gate_b101_penult_ship.log`) at popup `A81F3E35…`, content `54CB46BD…`, handover 1 680, save
1 348 992 / 29 344 B, charge **45 240 597 = ledger** (220 301 745 probes, 2 259 pcs), `[NativeMem]`
**4 631 307 124 / 0 differing / 0 non-RAM**, `[NativePiece]` **207 324 801 calls 0/0/0/0** with the
armed YES line, `[NativeFifo]` **27 655 053 streams / 1 259 363 038 B / 0 differing / 0 skew**,
`[NativeCheck]` 0, no leak, frame block total **37 884 706 with 0 of 118 sampled frames differing**,
binary **`A305A6E7…`** (`logs_ap/exe_batch72.sha256`), manifests **`21DD1C9A…`** on both copies.

**And Phase 1 has moved FOURTEEN batches since AP-FC without touching it**: the code layer is now
**`228 = RESOLVED 62 + still-missing 166`** (`189 = 25 implemented + 166`), **`READY 158 / BLOCKED 3`**,
**91 + 49 + 438** vectors, **5/5 + 17/17** units, `990/990`, **0 incompatibles**, `NEWLY undefined (5)`
explained (the five `.sdata2` floats, placed by name).
**THE BOOT PATH HAS NO MISSING SYMBOL LEFT** — `port_boot_order.py` prints no layer line at all and
"of the missing: 0 are on the entry path" — and **the live share left in the 158 READY bodies is
0.488 %**, of which **0.342 % is one 14-body closure** (`atn_HUD_projectWorldPoints`, whose remaining
leaves are worth **~2.22 %**). **The last FOUR batches proved the ranking's universe is the wrong one**:
four bodies that `port_code_price.py` cannot see (called only from `asm` bodies, so absent from the
link's undefined set) are worth **1.438 %** — nearly three times the queue the price list ranks.

## State you inherit (verify, do not trust)

| item | value |
|---|---|
| runner | **2 259** enabled manifest rows (**335** commented: 113 `UNPROVEN`, 210 `HELD`), `port_split_bl.py --check-rows` **0 of 2 259**, reconcile clean (**2 887** rows defined), binary **`A305A6E731EE612E204EC48E9D67F31D88AA8E9A393D3F23E28CFA97C63648B6`**, manifests **`21DD1C9AED54B2BB80532B96C5DB04D10C74D308BF71C2A3C1B9F00D8BC515C7`** on both, 537 `port/native/fn_*.c` body files |
| gate | **PASS attempt 1**, `logs_ap/gate_b101_penult_ship.log` — **still describes the tree**, because AP-EY … AP-FQ rebuilt nothing the runner links |
| Phase 1 layer | `python tools/port_platform.py` → `platform layer: 5/5` · **`code layer: 17/17`** · **`91 passed, 0 failed`** · **`49 passed, 0 failed`** · **`438 passed, 0 failed`** · `link: 166 distinct` · `CALLED 165 = A 161 + B 1 + C 2 + D 1` · `REFERENCE-ONLY (DATA) 0` · `absent 1` · **`228 = RESOLVED 62 + still-missing 166`** · **`NEWLY undefined: 0`** — because the five `.sdata2` floats are in all three DEFSYMS copies; the FIRST link after the body landed read `NEWLY undefined (5)`, which is the measurement that named them (and the run before the harness lists were updated read `171 distinct` for the same reason) |
| code layer | `port/code/`: `tls_ppc_fp.c`, `vec.c`, `mtx.c` (3 bodies: `PSMTXMultVec`, `PSMTXQuat`, **`PSMTXConcat`**), `gauge.c`, `gx_vertex_cache.c`, `net_sdk_025.c`, `audio_mix.c`, `cocoon_shockwave.c` (5 bodies), `town.c`, `strings.c`, `dungeon.c` (the closure's 8 bodies + `mem_getAllocSize` + **`mem_alloc`**, the THIRD copy of the constructor), **`lockon.c`** (`atn_Lockon_updateTargetTextures` + the borrowed free's extern), `cache.c` (the HID0 trio + `fn_805ED2C0`), `depth.c` (`fn_800D6898` + the three BORROWED accessors), **`minimap.c`** (`atn_Matrix_copy`, `atn_Matrix_concat` — the tail call into `PSMTXConcat`), `tls_guest_call.c`, `code_test.c` (**438 checks**, incl. `test_matrix_leaves`, `test_focus_matrices`, `test_focus_index`, `test_allocator`, `test_mem_alloc` and `test_target_textures`), `code_cases.h` (**36 kinds**), **`focus.c`** (`fn_8009A490` the array walker over `PSMTXConcat`, and `fn_8009A504` its INDEXED sibling), and `town.c` now also holds **`fn_800832AC`** (the field context allocator, AP-FN), `oracle_ref.c`, `code_probe.c`. Headers: `tls_ps.h`, `tls_guest_call.h` (five-register shape), `tls_guest_api.h` (the ONE prototype table — **40 prototypes + 24 extern data symbols**; a trailing comment after a `;` makes a prototype invisible to the census, so keep declarations bare), `tls_platform.h` (part 6: the locked L1 scratchpad) |
| the proof | `python tools/port_code_check.py` → `cases compared: 2048 ; differing: 0` (**36 kinds**) · `frsqrte`: of 4 096 sampled positive inputs the project's estimate model and an exact 1/sqrt differ in the ESTIMATE for 1 794 and after the caller's Newton step for 177 |
| the prototypes | `python tools/port_code_proto.py` → **40 implemented = 40 defined + 0** · call sites **24 = compatible 18 + refused 6 + unclassified 0** · **0 incompatibles** · **0 header promises** · 1 RETURN-TYPE (`game_map.c:37`'s `extern void *atn_LoadHandle_getData(const void *)`). The 6 refusals are argument-less decompiled call sites: `game_stage_bgm.c:207`, `game_quest_reward.c:108`, `game_drv_gx_tex_cache.c:177`, `game_net_sdk_025.c:173`, `game_depth.c:211` and `:218`. **The three AP-FL bodies, AP-FM's `fn_8009A490`, AP-FP's `mem_alloc` and AP-FQ's `atn_Lockon_updateTargetTextures` have NO call site at all** (they are called only from `asm` bodies) — the last reads **3 `(void)` declarations, 0 compatible, 0 INCOMPATIBLE**, and `mem_alloc` reads **285** — and the scanner is COMMENT-BLIND, because `src/PSMTX.c:14`'s doc-comment was read as a call site for one run |
| data layer | `python tools/port_defsym.py --from build/link_undefined.txt --from build/link_undefined_platform.txt --from port/defsym_extra.txt --out build/guest_data.ld --rsp build/defsym_args.rsp --map build/symbols.map` → **`census 609 = placed 382 + CODE 224 + unresolved 3`**, **373 from the name (361 `lbl_*` + 12 `<name>_<ADDR>`) + 9 from the map**, **12 suffix cross-checks: 12 agree / 0 conflict**, all 382 in MEM1, fixed point **`6D73C09F…`** (moved by AP-FQ's FIVE new symbols; two consecutive runs byte-identical). **`port/defsym_extra.txt` is TRACKED and must stay complete**: the fixed point lives in `build/` (gitignored), and rebuilding from the link lists alone LOSES every symbol the port introduced while the total stays the same (AP-FG trap (b)) |
| the queue as a graph | `python tools/port_boot_order.py` → **166 missing**, **READY 158 (0.488 %) / BLOCKED 3 (0.000 %)**, **NO layer line: `of the missing: 0 are on the entry path`**, and the fan-in is still **`fn_80716420`** (`fn_80716750`, `fn_80716840`, `fn_80716950`). 5 unresolved: `IOS_Close`, `IOS_Ioctl`, `WinMain`, `dvd_prepareDriveReset`, `net_listRemoveNode` |
| the closure pricer | `python tools/port_chain.py <symbol>` → the transitive closure from the `asm` bodies, with the symbols it CANNOT price printed separately; it follows `bl`, tail `b` **and `<name>@ha`/`@l` ADDRESS-TAKEN edges**. **`mem_getAllocSize`, `fn_805ED2C0`, `fn_800D6898`, `fn_8009A490`, `fn_8009A504`, `mem_alloc` and now `atn_Lockon_updateTargetTextures` all read 0 bodies to write**; **`atn_HUD_projectWorldPoints` now reads 14 bodies / 6 576 B** and **`atn_Model_updateMatrices` 13 bodies / 6 100 B** — the head's remaining weight in one leaf's closure — with `PSMTXConcat`, `atn_Matrix_copy`, `atn_Matrix_concat`, `fn_8009A490`, `fn_8009A504`, `fn_800832AC`, `mem_alloc` and `atn_Lockon_updateTargetTextures` listed as reached-and-native. **This is the tool the last FOUR batches were chosen by** — its universe is the `asm` bodies, not the link |
| the retail reader | `python tools/port_retail.py <addr> <bytes> [--follow]` → a function's retail instruction stream with its `bl`/`b` targets named. **This is the SECOND READING the method requires**; AP-FJ's whole §17.1 came out of it in one command |
| address provenance | `python tools/port_bytes.py` → the address of a symbol derived by MATCHING BYTES; **14 of the ELF-derived addresses are UNVERIFIED** (`port_boot_order` prints the WARNING). 4 RETARGETs are recorded: `atn_Model_findBoneIndex` 0x80092814, `bloom_processPasses` 0x800D3FA4, `atn_LoadHandle_getName` 0x80473F18, `shockwave_freeEmitter` 0x80473F88. **`build/symbols.map` has NO `PSMTX*`/`atn_Matrix_*` entry at all** — AP-FL located its three bodies from the instruction stream (`b 0x805F89F0` at 0x8008CD5C is `atn_Matrix_concat`) |
| code layer, priced | `python tools/port_code_price.py` → **166 = 161 with a chunk label + 5 with NEITHER**, total measured share **0.488 %**, of which **0** is left in a runner port body. Top: `atn_HUD_projectWorldPoints` **0.342 %/476 B**, `fn_80209960` 0.026 %/2 560 B, `fn_802150F0` 0.015 %/4 944 B. **This list is the LINK's undefined set, so it CANNOT see a body called only from `asm` — which is where AP-FL's 0.958 % came from** |
| cheapest closures | `bloom_processPasses` 2/1 460 · `fn_8022A930` 7/5 696 · `fn_80209960` 7/5 696 · **`atn_HUD_projectWorldPoints` 14 bodies / 6 576 B + 15 outside `src`** (its remaining leaves are the share: **`atn_Model_updateMatrices` 0.784 % — 1 036 B in a 13-body / 6 100 B closure** — then the `game_focus.c` tier, `DCZeroRange` 44 B (a `dcbz`: check the chunk first, the HID0 pattern) and the four `game_radar.c` bodies, which are worth **0.000 %**) · `dialog_renderWindow` **460 bodies** · `quest_updateFlow` **493 bodies**. **No cheap single body of WEIGHT is left IN THE 166 — every one is worth under 0.026 %; the weight is in the closure** |
| image | `orig/main.dol` is the load source (retail, 8 178 976 B, entry 0x80004050, 10 sections, bss 0x807C66C0 + 0xC2CF0 = 0x808893B0). `build/SLSEXJ/main.elf` is the decomp's REBUILD and is **NOT the load source and NOT an address table** |
| derived boot values | `_stack_end` 0x808893B0, `_stack_addr` 0x808993B0, `_db_stack_addr` 0x8089B3B0, `__ArenaLo` 0x8089B3C0, `__ArenaHi` 0x81700000, `_SDA_BASE_` 0x808856C0 (r13), `_SDA2_BASE_` 0x808885A0 (r2) |
| the locked scratchpad | **0xE0000000 + 64 KiB, mapped** by `tls_boot_map_regions` (mirrors the runner's `g_locked_cache`); 512 tags of 32 B = the 16 KiB `fn_805ED2C0` zeroes; `tls_platform_lc_dcbz_l` is cpu.c's `ppc_dcbz_l`, and **a machine check there is a NAMED FATAL** |
| endianness | `port_endian.py --scan` → `1051 + 10 + 79 == 1140` (pass 1), `51 + 13 + 10 == 74` (pass 2), `296 = 193 + 103 + 0` (pass 3); `port_build.py --be --endian-scan` → **990/990, 8 excluded** |
| excluded units (8) | `memcpy.c`, `memset.c`, `msl_c.c`, `msl_cpp.c`, `OSError.c`, `__init_hardware.c`, `OSAlarm.c`, `OSContext.c` |
| held rows | all 335 measured on this tree, 0 of 319 dispatch (AP-EW, two gates, ledger bit-identical). `hold_cause.py`'s buckets are SCREENING HINTS, not causes — do not re-test the class |
| row board | **content-blocked**: `partial_gap.py` reads 0 appendable rows on all 165 remaining partial functions. The lever is targeted input or a save-state |
| dispatch-weighted progress | `port_progress.py --coverage`: every piece **29.11 %** (60.03 % without the idle loop), some piece **40.34 %** (83.20 %) — unchanged by every Phase 1 session, because Phase 1 is not the runner |

## Do first — one control run, and believe it before anything else

```powershell
pwsh -NoProfile -File logs_ap\perf\cadence_run.ps1 -Tag base_next56 -Frames 900
```

`TLS_*` is scrubbed by the script; take `logs_ap/HOST.lock`, delete it after, ONE `tls_runner` at a
time (`Get-Process` first). **Accepted reference**: frame 180 AND frame 300 both read **321 000 blks**,
frame 300 CPU low-teens / high-teens ms, shadow **0 page(s) differ**, exit 0, ~30–35 s. **Eleven
consecutive controls have read exactly that** (`base_next45` … `base_next54`); the newest,
AP-FP's `base_next54`, read **321 000 at both frames**, CPU 14.79 / 29.79 ms, Gfx 0.34 / 18.73 ms,
shadow **0 page(s) differ**, exit 0, 36.9 s, `[AuroraPublish]` 500 frame(s) / 233 draw(s) /
failures 0 — IN BAND, and the tag below is the next free one. (AP-FQ moved no runner byte and
therefore ran no control of its own.) **A slow host
is NOT a defect: the block counts and the shadow are the readings that do not move.** A 900-frame run
cannot read the handover or vtx2100: **READ THE FRAME ROWS**, not the RENDER/STALL tag.

## Then verify the inherit, and stop if any disagrees

```powershell
git log --oneline -4                         # HEAD is THIS BRIEF'S own commit; the three lines under it are befbfc69 (AP-FQ, the lockon batch), 6966412a (the previous brief) and 7a18022a (AP-FP, the mem_alloc batch). If those three are not your top three, STOP and re-read this file.
python tools/port_split_bl.py --check-rows   # 0 of 2259
python tools/port_reconcile_rows.py          # clean (2887 rows defined)
Get-FileHash port\native\manifest.tsv, build\manifest_full.tsv   # 21DD1C9A… on both
Get-FileHash build\recomp\tls_runner.exe     # A305A6E7… = logs_ap\exe_batch72.sha256
python tools/port_endian.py --scan           # 1140 / 74 / 296 and THREE identities that add up
python tools/port_image.py                   # the retail DOL census, the stack derivation, the SDA pair
python tools/port_platform.py                # 5/5 + 17/17, 91 + 49 + 438, link 171 distinct, identity 228 = 62 + 166
python tools/port_code_check.py              # cases compared: 2048 ; differing: 0  (36 kinds)
python tools/port_code_proto.py              # 40 = 40 + 0 ; call sites 24 = 18 + 6 refused ; 0 incompatibles
python tools/port_chain.py atn_HUD_projectWorldPoints   # 14 bodies / 6 576 B (was 15 / 7 204)
python tools/port_chain.py atn_Model_updateMatrices     # 13 bodies / 6 100 B — THE NEXT BODY's closure
python tools/port_chain.py atn_Lockon_updateTargetTextures   # 0 bodies to write
python tools/port_chain.py mem_alloc         # 0 bodies to write
python tools/port_chain.py fn_800D6898       # 0 bodies to write (three BORROWED callees)
python tools/port_chain.py mem_getAllocSize  # 0 bodies to write
python tools/port_chain.py fn_805ED2C0       # 0 bodies to write
python tools/port_boot_order.py              # 158 READY / 3 BLOCKED ; NO layer line ; 0 on the entry path
python tools/port_code_price.py              # the ranked 166
python tools/port_build.py --src port/generated/c_only_be --out build\port_be --be --endian-scan   # 990/990, 8 excluded
```

`tools/invariant.ps1` arms nothing by itself — `gate_once.ps1` sets
`TLS_NATIVE_CHARGE=1;TLS_NATIVE_CHECK=1;TLS_NATIVE_SELFTEST=1;TLS_NATIVE_LEDGER=1;TLS_NATIVE_REGS=1`.
A bare invocation measures a different timeline that fails 3/3 plausibly. **No gate is owed for Phase
1 work** — it is a compile pass rate and a census identity, not a picture. Any ROW batch still owes
the full gate, and the next free exe_batch number is **73**.

## Next work, in order

**0. THE ENTRY PATH IS EMPTY, THE 166 ARE NOT WORTH A BATCH, AND THE WEIGHT IS ONE 14-BODY CLOSURE
WORTH ~2.22 % — OF WHICH THE LAST FOUR BATCHES TOOK 2.680 %.** `port_boot_order.py` reads **158 READY / 3
BLOCKED**, share **0.488 %**, and **not one missing symbol is on the entry path**. Every cheap body of
weight IN THE 166 is PAID (the HID0 trio, the locked-cache head `fn_805ED2C0`, `mem_getAllocSize`,
`fn_800D6898`, the head's three matrix leaves, `fn_8009A490`, `fn_8009A504`, `mem_alloc` and now
`atn_Lockon_updateTargetTextures`); **every single body left in
`port_code_price.py` is worth under 0.026 %**, so the ranking is no longer where the work is — and the
four batches that proved it were chosen by `port_chain.py`, whose universe is the `asm` bodies rather
than the link's undefined set.

| body | share | PPC bytes | bodies in its closure | status |
|---|---|---|---|---|
| `atn_HUD_projectWorldPoints` | **0.342 %** | 476 | **14 / 6 576 B + 15 outside `src`** | **THE HEAD** — 70 % of the missing set's share, and its remaining LEAVES are worth **~2.22 %** (§2) |
| `fn_80209960` | 0.026 % | 2 560 | 7 / 5 696 B | ready |
| `fn_802150F0` | 0.015 % | 4 944 | 6 | ready |
| `quest_updateFlow` | 0.015 % | 9 892 | 493 bodies | do not start |
| `fn_8022A930` | 0.006 % | 488 | 7 / 5 696 B | ready |

**0b. THE 29 ``lbl_*`` DATA SYMBOLS AND `port/defsym_extra.txt`.** The tracked list is what makes the
data layer a fixed point; the census is **609 = 382 + 224 + 3** and two consecutive runs are
byte-identical at `6D73C09F…`. Rebuilding from the link lists alone loses every symbol the port
introduced while the TOTAL stays the same (AP-FG trap (b)). AP-FQ moved it by FIVE at once (the five
`.sdata2` floats), the largest single move since AP-FG's twelve. **The list is one of THREE copies**
(`port/defsym_extra.txt` is the tracked authority; `port_platform.py` and `port_code_check.py` each
carry the harness's) — and the CODE TEST's link is the only thing that keeps them honest.

**0c. THE DECISIONS ALREADY TAKEN, so they are not re-taken:** the ARENA MODEL is a boot parameter
published by `tls_boot_apply_arena()` and the getters are the TREE's own `src/OSArena.c` bodies
(§14.1); `abort` is a named fatal (§14.2); `__register_global_object` is transcribed with 4-byte guest
pointers (§14.5); the closure is CLOSED (§15); the HID0 trio takes the HARDWARE's side with NO case
kind (§16.2); **the locked cache is MAPPED at 0xE0000000 and its machine check is a NAMED FATAL
(§17.3)**; **`mem_getAllocSize`'s name is the tree's and its body is the singleton constructor —
do not "fix" the name (§17.1)**.

**1. THE MECHANISM IS PROVEN END TO END TEN TIMES — REPEAT IT, AND DO NOT RE-DERIVE IT.** Eight
steps, all on disk:

1. read the function's `asm` block in `src/<unit>.c` — **that is the specification, INCLUDING its
   asymmetry** (a `ps_sum0` reads its own destination's odd half; `fres` writes both halves while
   `frsqrte` writes only the even one; a `lis`/`addi` pair is NOT one immediate; **a MWCC macro like
   `clrlslwi` is NOT an instruction**);
2. read its retail rendering — **`python tools/port_retail.py <addr> <bytes> --follow`**, one
   command, which names the `bl`/`b` targets against `build/symbols.map`. **THE RENDERING IS ALSO HOW
   YOU LEARN WHAT THE RUNNER MODELS**: AP-FJ's head was refused for four sessions until the chunk
   showed `dcbz_l` -> `ppc_dcbz_l` and `dcbst` -> the fallback (trap (PP));
3. transliterate into `port/code/<unit>.c`, one C statement per instruction, in program order, with
   `tls_ps` / `tls_f*` / `tls_be32_ld/st`; a guest indirect call is `tls_guest_call(addr, r3, r4)` and
   an unbound address is a named halt. **A SYMBOL WHOSE ADDRESS THE PORT OWNS COLLAPSES ITS
   `lis`/`addi` PAIR** — `&lbl_X`, never `@ha`+`@l`;
4. add its prototype to `port/include/tls_guest_api.h` (**bare declaration, no trailing comment**) and
   any `lbl_<ADDR>` it reads as an `extern`; if the tree has a call site, **the tree's arity and types
   win** (`port_code_proto.py` will tell you — it caught `u32 id` where `game_depth.c:163` passes a
   pointer, and it read 174 inert declarations and ONE real call for `mem_getAllocSize`). **IF A
   CALLEE IS BORROWED FROM THE TREE** (a C body already `T` in `build/port_be/*.o`): declare it in the
   body's own unit with an `extern` (NOT in the prototype table, or the census demands a definition
   the port must not supply) and add a transcription to `port/platform/test_guest_stubs.c` - the
   harnesses have no 990 objects, the PORT links the tree's own;
5. add its kind to `port/code/code_cases.h`, its body to `port/code/oracle_ref.c` (instruction by
   instruction with explicit register numbers) and the driver arm to `port/code/code_probe.c` and
   `port/code/code_test.c`; **a case's sub-index is `index / TLS_CASE_KINDS`, never `index & 1`**, and
   a kind whose output is not a contiguous word list needs its own report arm AND must be on the
   emitter's skip list. **A kind whose subject is MODEL STATE publishes it into guest words** (§17.4);
6. `python tools/port_code_check.py` — it MUST print `differing: 0`;
7. re-emit the fixture table (`--emit-fixtures`) — **a fixture table is only valid for the case
   generator that produced it**, and the emitter is idempotent so re-running it is safe;
8. `python tools/port_platform.py` — the identity must add up and `NEWLY undefined` must be explained
   (a new `lbl_*` is the data layer's and it places it by name; if the data layer already had it, say
   so), then `port_code_proto.py` must read 0 incompatibles, then `port_build.py --be` must read
   990/990.

**2. `atn_HUD_projectWorldPoints` IS A 14-BODY CLOSURE WORTH ~2.22 %, AND THE LAST FOUR BATCHES TOOK
EIGHT OF ITS LEAVES (0.958 % + 0.480 % + 0.059 % + 0.282 % + the 440-byte body in front of the root). Take the
rest in share order.** `port_chain.py
atn_HUD_projectWorldPoints` reads **14 bodies / 6 576 PPC B + 15 symbols outside** `src`'s asm bodies.
The three that landed first (`PSMTXConcat` 0.729 %, `atn_Matrix_copy` 0.143 %, `atn_Matrix_concat`
0.086 %) were worth **more than the whole remaining 166-symbol queue**, which is the measurement that
should decide the next batch too: **the price list's universe is the LINK's undefined set, and a body
called only from `asm` is not in it.**
The root is worth 0.342 %, but the closure's leaves are worth far more than the root, and the ranking
cannot see that (AP-FE's lesson, again):

| leaf of the closure | PPC bytes | its own share | note |
|---|---|---|---|
| `atn_Model_updateMatrices` | 1 036 | **0.784 %** | `game_compass.c`, d1 — **THE BIGGEST LEAF LEFT, AND THE ONLY ONE OF WEIGHT**, and the one whose own closure must be priced first (**13 bodies / 6 100 B**) |
| ✓ `fn_8009A490` | 116 | **0.480 %** | **LANDED (AP-FM)** — `game_focus.c`: the array walker, `out[i] = parent * (B[i] * A[i])`, 3.7x the head's bytes-per-share |
| ✓ `atn_Lockon_updateTargetTextures` | 628 | 0.282 % | **LANDED (AP-FQ)** — `game_lockon.c`, d1: the lazy 0x14-byte record, the two-guard free, the test-first loop |
| ✓ `PSMTXConcat` | 204 | 0.729 % | **LANDED (AP-FL)** — `PSMTX.c` |
| ✓ `atn_Matrix_copy` | 52 | 0.143 % | **LANDED (AP-FL)** — `game_minimap.c` |
| ✓ `atn_Matrix_concat` | 16 | 0.086 % | **LANDED (AP-FL)** — the tail `b PSMTXConcat` with the arguments ROTATED |
| `fn_80099F74` | 164 | 0.086 % | `game_focus.c`, d2 — part of `atn_Model_updateMatrices`'s closure |
| `fn_80476130` | 28 | 0.060 % | `game_event_cutscene_mgr.c`, d2 — ditto |
| ✓ `fn_8009A504` | 128 | 0.059 % | **LANDED (AP-FO)** — `game_focus.c`, d2 |
| `DCZeroRange` | 44 | 0.058 % | `OSCache.c`, d1 — **`dcbz`, whose model the runner may not have: check the chunk before deciding (the HID0 pattern)** |
| ... 11 more (the radar/focus tier, worth 0.000 %) | | | all of them are inside `atn_Model_updateMatrices`'s closure |

**2b. THE NEXT BODY IS THE LAST ONE OF WEIGHT — `atn_Model_updateMatrices`, AND IT IS A CLOSURE, NOT A
BODY.** `port_chain.py atn_Model_updateMatrices` now reads **13 bodies / 6 100 B**:

| leaf of THAT closure | PPC bytes | its own share | what it needs |
|---|---|---|---|
| ✓ `atn_Model_updateMatrices` | 1 036 | **0.784 %** | `game_compass.c`, d0 — the root |
| `fn_800910D4` | 1 456 | 0.002 % | `game_compass.c`, d1 |
| `fn_80090C58` | 1 148 | 0.000 % | `game_radar.c`, d1 |
| `fn_800909B0` | 680 | 0.000 % | `game_radar.c`, d1 |
| `fn_8009A0F8` | 456 | 0.014 % | `game_focus.c`, d1 |
| `fn_8009A2C0` | 464 | 0.005 % | `game_focus.c`, d1 |
| `fn_80090834` | 200 | 0.000 % | `game_radar.c`, d1 |
| `fn_800908FC` | 180 | 0.000 % | `game_radar.c`, d1 |
| `fn_80099F74` | 164 | 0.086 % | `game_focus.c`, d2 |
| `fn_8009A018` | 224 | 0.016 % | `game_focus.c`, d2 |
| `fn_80476130` | 28 | 0.060 % | `game_event_cutscene_mgr.c`, d1 |
| `DCZeroRange` | 44 | 0.058 % | `OSCache.c`, d1 — **a `dcbz`: READ THE CHUNK FIRST (the HID0 / `fn_805ED2C0` pattern)** |
| `fn_805ED5A0` | 20 | 0.004 % | `OSCache.c`, d2 |

**`DCZeroRange` IS ALREADY PRICED AND IT IS NOT THE HID0 PATTERN - the chunk models `dcbz` for real.**
`build/recomp/generated/chunks/chunk_0378_text1_805EC1C0.c`'s `label_805ED23C` renders

```c
// 805ED23C: dcbz    0, r3
u32 ea = ctx->gpr[3]; ea &= ~31u;
for (u32 i = 0; i < 32; i += 4) mem_write32(ctx, ea + i, 0);
```

i.e. the 32-byte aligned zeroing at the guest address, not a fallback. So `DCZeroRange` (retail
0x805ED220, 11 instructions) is a straight transliteration and the two readings agree on the shape:

```
cmplwi r4, 0 ; bclr 4,1        if nBytes == 0 return
clrlwi r5, addr, 27            r5 = addr & 31          (the offset INSIDE the 32-byte block)
add    r4, r4, r5
addi   r4, r4, 31
rlwinm r4, r4, 27, 5, 31       >>= 5                   (the block COUNT, rounding the first block in)
mtctr  r4
loop: dcbz 0, addr ; addi addr, addr, 32 ; bdnz loop
```

**`dcbz` ALIGNS DOWN** (`ea &= ~31`), so a call with an unaligned `addr` zeroes the block that CONTAINS
it - which is why the count adds `addr & 31` before rounding up, and a case set must drive unaligned
pointers or the two halves of that idiom are indistinguishable. The `dcbz` model needs MEM1 mapped (it
writes through `mem_write32`), so a case's target must be inside a mapped region: this is a
**TRAP-(PP) DECISION ALREADY TAKEN** - the reference handles it, so no decision is owed at all.

plus **10 symbols outside `src`'s asm bodies**: `_savegpr_22`/`_restgpr_22` and `_savegpr_24`/
`_restgpr_24` are the 990 tree's own, and `area_getAreaId`, `fn_8008D784`, `fn_8008E2D4`, `fn_8008EECC`,
`fn_805ED460`, `sys_getMainManager` are the ones to PRICE (some are already `T` in the tree - check
`nm build/port_be/*.o` before pricing any of them). **Two or three sessions is the honest estimate**,
and it already has `fn_8009A490`, `fn_8009A504`, `atn_Matrix_*` and `PSMTXConcat` native. Its 1 036-byte
root is **0.784 %, i.e. 1.6x the whole remaining 166-symbol queue**.

**THE `mem_alloc` OPEN QUESTION IS ANSWERED, AND IT WAS TWO DEFECTS WEARING ONE SYMPTOM (AP-FP §23).**
The notes recorded "5 recorded calls against the oracle's 3 ... while the post-call digest was
IDENTICAL" and could not say which side was right. **The retail's number is FIVE**, and the mechanism is
that `fn_80082CAC` — the arena slicer the constructor calls — stores its two sub-allocation results at
`ctx+0x3c` and `ctx+0xcc` (retail `bctrl` @0x80082F80 / `stw r3, 60(r30)` @0x80082F84 and
`bctrl` @0x800831E8 / `stw r3, 204(r30)` @0x800831EC), which are EXACTLY the two words `fn_800832AC`
tests as "guards" (0x800833A0 / 0x800833EC). **They are block POINTERS, not flags**, so a constructor
run always tries the `+0x38` and `+0xc8` containers. Separately, this batch's FIRST run reproduced an
18-of-58 5-vs-3-shaped disagreement whose cause was the MODEL, not the body: `o_mem_alloc` read the
request out of `c->gpr[29]` after `fn_80084EE8`→`fn_8022AB18` had written `c->gpr[29] = size`; the
retail's r29 is callee-saved, so the model must keep it in a C local (AP-FH trap (a), applied to an
ARGUMENT register). Both defects produce a differing call log with an IDENTICAL digest, which is why
the digest alone could never have settled it.

**AP-FN landed the allocator, AP-FP the third constructor copy, AP-FQ the lockon update, so the chain
now reads `atn_Model_updateMatrices` (1 036 B, 13 bodies) → the root.** `mem_alloc` is the THIRD copy of the
singleton constructor in this retail (`fn_80082970` out of line, `mem_getAllocSize` inlined + the town
dispatch, and this one inlined + the allocator dispatch) — the port keeps all three as separate
transliterations, and `test_mem_alloc()` (AP-FP) is the instrument that compares ALL THREE.
`atn_HUD_projectWorldPoints` itself (476 B, 0.342 %) is still the LAST of its own closure, because it
is the root and needs the rest.

The 15 symbols outside `src`'s asm bodies are the work to check FIRST (`_savegpr_*`/`_restgpr_*` are
the 990 tree's own; `area_getAreaId`, `sys_getMainManager`, `atn_LH_Texture_destructAndFree`,
`fn_8008D784`, `fn_8008E2D4`, `fn_805ED460`, `abort` are the ones to price — note `fn_8008E2D4`,
which earlier briefs printed as `fn_8008E2CC`: the chain tool's spelling is the one the link uses).
**`atn_LH_Texture_destructAndFree` is PAID (AP-FQ): it is `T` in `build/port_be/game_depth.o`, and the
harnesses link a recording transcription in `code_cases.h`.**

**3. THE LONG TAIL AFTER IT IS NOT WORTH A BATCH: 158 READY BODIES, 0.146 % BETWEEN THEM.** The tier
below the head is `fn_80209960` 0.026 %, `fn_802150F0` 0.015 %, `quest_updateFlow` 0.015 % (493
bodies), `event_processScriptAction` 0.012 %, and 154 more under 0.012 %. **A leaf batch here buys
almost nothing** (AP-FB measured a seven-leaf batch at 0.007 %), so after the head the timeline work
is over and the honest next item is **item (d)** — the boot — unless a re-price finds another false
refusal (AP-FJ found two in one session, both `port_chain.py` lines that named C bodies as `asm`).

**4. ITEM (d): NOTHING IN THE LINK BLOCKS THE BOOT ANY MORE — `main`, `WinMain`, the GX FIFO hook, the
first frame, and a RUNTIME reachability instrument** (a static one cannot do it: BFS from the entry
reaches 198 functions before threads and dispatch tables become pointers — and that same walk now
reaches **all** of the code layer's bodies). Everything a boot needs is in place:
`tls_boot_map_regions()` (MEM1, MEM2 **and the locked scratchpad**) / `tls_boot_load()` /
`tls_boot_write_bootinfo()`, the stack AND SDA pairs, `tls_platform_set_time(TLS_TIME_VIRTUAL,
60 000 000)`, `tls_platform_set_halt()`, twenty-eight callable bodies, and **`tls_guest_call`'s binding
table (five registers wide)** — the dispatcher a boot needs to follow a function pointer. The
interface that sees ALL of the guest's GIO is `gx_pipeline_feed_byte`/`feed_bytes`. **This is now the
frontier: the link is 166 independent bodies and nothing else, so the next "big" thing is a boot that
runs.**

**5. DO NOT RE-OPEN**: the FP-guard class (AP-EP), the lazy-CR0 class (AP-ET), the appendable tail
(AP-EV), the hold class (AP-EW), the endianness retrofit (AP-EY), the platform model (AP-EZ), the
three code-layer decisions (AP-FA), the five FP functions' arithmetic, the seven AP-FB bodies, AP-FD's
seven-region dispatch, AP-FE's hash, AP-FF's trio, AP-FG's closure, AP-FH's three, AP-FI's HID0 trio,
AP-FJ's two bodies, its mapped scratchpad and its named machine check, AP-FK's `fn_800D6898` and its
fifteen-word window, **AP-FL's three matrix leaves, the `or`-rotation of `atn_Matrix_concat`, the
{0.0, 1.0} pair and the now-CLOSED `DTOR..TEXALLOC` report bound**, **AP-FM's `fn_8009A490`, the
`B before A` slot order, the parent that does NOT advance, the 36-word compared window and the
now-closed `DESTROY`/`RELEASE` driver range**, **AP-FN's `fn_800832AC`, its container ORDER (mode 0
against mode 1) and its two UNSIGNED boundaries**, **AP-FO's `fn_8009A504` and its PERMUTED index (an ascending index makes it its sibling)**, **AP-FP's `mem_alloc`, its `ctx[4]` arg3 slot, its
UNCONDITIONAL return of the allocator's answer, and the fact that `ctx+0x3c`/`ctx+0xcc` are the slicer's
two BLOCK POINTERS rather than flags (so a cold case's five dispatches are correct and must not be
"reduced" to three by zeroing them)**, **AP-FQ's `atn_Lockon_updateTargetTextures`, the four
`mem_alloc(0x14, 6)` sites, the two-guard free and the ALWAYS-store of the target below the branch,
the five `.sdata2` floats {1.0, 1.0, 0.0, 0.0, 0.0}, the test-first loop's count and the 0x18 stride**. `fn_8009A490`'s count is UNCLAMPED and that is the
body: do not "fix" it with a guard — a negative count walks 2^32 matrices in the retail too. Nor may
`fn_800832AC`'s walk be "simplified" into an ascending loop over the offsets, and `cmplwi` is not a
signed compare: `request = 0xFFFFFFF0` is LARGER than both boundaries.
`0x8005B734` stays HELD AS
UNPROVEN (it needs a frame-slot instrument, not another bisect).

## Tools you will use

**Phase 1 (the work)**: `python tools/port_platform.py` (compile 5/5 + N/N → the three vector sets →
link → identity, with `NEWLY undefined` as its own line) · `python tools/port_code_check.py` (the
2 048-case bit-for-bit comparison; **`--write-fixtures` rewrites `s_fixture[]` IN PLACE and is
idempotent — use it instead of pasting**; `--emit-fixtures` only prints) ·
`python tools/port_code_proto.py` (the prototype census: implemented = defined, call sites =
compatible + refused, incompatibles must be 0) · **`python tools/port_chain.py <symbol>`** (price a
dependency closure from the `asm` bodies, and print what it cannot price) · **`python
tools/port_retail.py <addr> <bytes>`** (the retail instruction stream with its call targets named —
and the runner's own model of each instruction, see trap (PP)) · `python tools/port_boot_order.py`
(the queue as a graph: READY / BLOCKED / boot layers) · `python tools/port_bytes.py` (a retail address
derived by MATCHING BYTES; `--write build/retail_addr.tsv`) · `python tools/port_image.py` (the retail
DOL census, the stack and SDA derivations, the flat `.mem1`/`.mem2`) · `python tools/port_code_price.py`
(the ranked 166) · `python tools/port_defsym.py --from … --from … --map build/symbols.map --rsp
build/defsym_args.rsp` (a FIXED POINT) · `python tools/port_symusage.py` (the ONE CALLED-vs-referenced
classifier) · `python tools/port_endian.py --scan | --out port/generated/c_only_be` ·
`python tools/port_build.py --src port/generated/c_only_be --out build\port_be --be --endian-scan` ·
`tools/DolRecomp/src/cpu/` (cpu.c = the model of record: the estimate tables at 1128/1139, the walkers
at 1162/1198, `force_25_bit` 1392, the fma tie 1413, `extend_f32_bits` 810, **`ppc_dcbz_l` 1027**, the
`ps_*` ops 1789-1897) · `recomp/replacements.c` (the instruction fallback: `dcbst`/`dcbz_l`/`mtdbat3`
are all decided here) · `port/generated/asm_inventory.tsv` (15 499 asm functions ranked by measured
share) · `build/symbols.map` (39 941 symbols **with sizes**, `addr size name` — THREE fields) ·
**`build/guest_image.mem1`** (MEM1 flat: guest address 0x80000000 + N is file offset N — **the THIRD
reading**, and the only one that shows a field a mnemonic hides: OPCD/BO/BI/BD/Rc decoded by hand,
which is how AP-FP settled a `bc` whose CR0 a `subf` with Rc=0 never set) ·
`recomp/host_runner.c`'s `init_wii_low_memory`.

**Row/runner (only if you take rows)**: `tools/gate_once.ps1 -Log <log>` ·
`docs/apdz_tools/ledger_diff.py <old>.a1 <new>.a1 --frames` · `tools/native_regs.ps1 -Frames 900
-ExtraEnv "TLS_NATIVE_LEAFREGS=1"` · `port_split_bl.py --check-rows` · `port_reconcile_rows.py` ·
`port_row_evidence.py` · `hold_undispatched_rows.py` · `reemit_row_check.py` ·
`port_progress.py --coverage` · `price_fns.py` / `port_emit_batch.py --write` / `partial_gap.py` /
`hold_retest.py` / `hold_cause.py`.

## Traps (all measured; (A)–(E), (AA)–(HH), (II)–(NN) and (OO)–(UU) are the code layer's)

**(A) A FIXTURE TABLE IS ONLY VALID FOR THE CASE GENERATOR THAT PRODUCED IT** — and a fixture that
omits a field the format prints cannot fail there. Re-emit; never hand-edit.
**(B) AN ADDRESS THAT IS NOT IN THE SYMBOL'S NAME IS NOT CROSS-CHECKED, AND THE REBUILD'S SYMTAB IS
NOT AN ADDRESS TABLE.** Four measured RETARGETs. Resolve by name (`<name>_<ADDR>`), then
`symbols.map`, then the ELF marked UNVERIFIED; for a call target, the decomp source's own call ORDER
against the retail `bl` order is a fifth derivation that needs no bytes.
**(C) A `lis`/`addi` PAIR IS NOT ONE IMMEDIATE** — and in the port, where the symbol IS the address,
the pair collapses to `&lbl_X`. Do not add the halves twice.
**(D) A ZERO-ARGUMENT FUNCTION MAKES A `(void)` DECLARATION CORRECT** — classify by SLOT COUNT.
**(E) `extern T *f(...)` AND `x; y;` ARE LEGAL C THAT A LINE-ORIENTED CENSUS MISSES.**
**(AA) A BFS KEYED BY ADDRESS FOLLOWS NOTHING** — fold edges onto the function that contains them.
**(BB) A BIG-ENDIAN ELF READ LITTLE-ENDIAN GIVES A PLAUSIBLE NUMBER** — check `EI_DATA`.
**(CC) `build/symbols.map` IS `addr size name` — THREE FIELDS.**
**(DD) A MISSING-BLOCK BUCKET THAT NAMES ONE BLOCKER IS ONLY AS GOOD AS THAT BLOCKER'S PRESENCE IN
THE LINK.** A callee only an `asm` body calls is invisible to a link-based graph.
**(EE) A RANKING CANNOT SEE A DEPENDENCY.** Price a candidate's CLOSURE before choosing.
**(FF) A HOST LIBC FUNCTION ON A GUEST POINTER ONLY WORKS WHERE MEM1 IS MAPPED.**
**(GG) A GENERIC `(base, count)` OUTPUT REGION CANNOT DESCRIBE A KIND WHOSE OBSERVABLES ARE
SCATTERED** — it will print stale words that agree on both sides and PASS.
**(HH) A FIXED KIND MAKES `index & 1` A CONSTANT** — a case's sub-index is `index / TLS_CASE_KINDS`.
**(II) THE `bc` SENSE BIT IS `0x08`, NOT THE LOW BIT** — settle it with the emitter's own source.
**(JJ) A FIXED POINT THAT LIVES IN A GITIGNORED ARTIFACT HAS A SIZE, NOT AN IDENTITY.**
**(KK) A BYTE IS NOT A WORD'S LOW BYTE.**
**(LL) A DEGENERATE-BUT-VALID SIZE CAN MAKE A SENTINEL OVERWRITE ITS OWN HEADER.**
**(MM) AN ADDRESS-TAKEN CALLEE IS INVISIBLE TO A CALL-BASED CLOSURE.**
**(NN) A HOLE FIXED IN ONE COPY OF A REGEX IS STILL A HOLE IN THE OTHER.**
**(OO) A DECOMPILED NAME CAN LIE ABOUT THE BODY, AND THE BODY IS THE SPECIFICATION.** Retail
0x80084C24 is called `mem_getAllocSize`, is declared `(void)` in 174 units, and is the field-context
singleton's constructor. The instruments are `port_retail.py --follow` and the tree's one real call
site (`game_battle.c:230`) — not the name.
**(PP) THE REFERENCE MODELS HALF AN INSTRUCTION SET, SO "THE REFERENCE HANDLES IT" IS A CLAIM PER
INSTRUCTION.** In `fn_805ED2C0`: `dcbt` emits nothing, `dcbst`/`mtdbat3l`/`mtdbat3u` are the
instruction FALLBACK (`pc += 4`), and `dcbz_l` is the real model. Read the chunk before pricing.
**(QQ) A `*/` INSIDE A COMMENT'S PROSE ENDS THE COMMENT.** `mem_read*/mem_write*` in a block comment
broke the build 40 lines later.
**(RR) A POISONED POINTER FIELD IS A HANG, NOT A FAILURE.** A warm-path test that wrote 0xA5 over a
field context made the body skip its rebuild and `OSLockMutex(0xA5A5A5A5)` slept for ever. Poison
belongs in the words a body WRITES; a hang is worse than a fail, and `gdb` attach +
`thread apply all bt` is how it is found.
**(SS) A MODULUS ON A SIGNED NEGATIVE DIVIDEND LANDS OUTSIDE ITS TABLE.** `divw`/`mullw`/`subf` is
C's `%` on a signed dividend, so `arg % n` is in `(-n, n)`: `fn_800D6898` writes its key at
`self+0x18C+4*(arg%n)` and can therefore write BEFORE the table and return a pointer BEFORE the
container (measured: `self-4`). Size a compared window to the SLOT RANGE, not to the table.
**(TT) AN ORDINAL-RANGE REPORT ARM CATCHES EVERY NEW KIND ABOVE ITS BOUND.** `tls_case_report`'s
`fn >= TLS_CASE_DTOR` branch ends in a TEXALLOC `else`, so a new kind above DTOR prints another kind's
line — **and both sides agree, so `differing: 0` does not notice**. Read the emitted line for every new
kind; the comparison cannot see this class (AP-FF trap (c)'s shape).
**(UU) A DECOMPILED C CALLER CAN LOSE ITS ARGUMENTS.** `port_code_proto.py` finds two real C call
sites in a COMPILED unit - `game_depth.c:211 void fn_800D6A80(void) { fn_800D6898(); }` and its twin -
calling a three-parameter body with zero arguments. They are bucketed REFUSED (the arguments are
absent from the source), and they are the mirror of `mem_getAllocSize`'s 174 inert declarations: there
the DECLARATION lied, here the CALL does.
**(VV) AN ORDINAL-RANGE ARM CATCHES A NEW KIND IN THE WRITE ARM TOO, AND `differing: 0` CANNOT SEE
IT.** `tls_case_write`'s `if (fn >= TLS_CASE_DTOR)` swallowed kinds 28-30: the operands were never
written, **both sides read the previous case's leftovers**, the MCOPY lines printed twelve ZEROS on
both sides, and the comparison agreed. The seeding arm must sit ABOVE every range arm; the report
arm's bound is now the CLOSED interval `DTOR..TEXALLOC`, so a new kind cannot inherit its `else` by
existing; and the ORACLE's driver had the same shape (its `fn >= TLS_CASE_DESTROY` was the last
branch). **The instrument is READING THE EMITTED LINE for every new kind** — AP-FF (c), AP-FK (b), and
now this, the third occurrence.
**(WW) A CENSUS CAN READ A COMMENT AS A CALL SITE.** `port_code_proto.py` read
`/* Function 3: PSMTXConcat (PSMTXConcat) */` at `src/PSMTX.c:14` as a call site and refused it for
"the unit has no visible prototype" — a verdict about PROSE, because the file's real declaration is
`asm void ...` and `asm` is not a type. Comments are now blanked while the newline structure is
preserved, so every `file:line` a verdict quotes still points where a reader would look. That is
`port_chain.py`'s AP-FD trap (g) in the other direction: there the hole HID a definition, here it
INVENTED a call site.
**(XX) A NEW TEST'S FIRST FAILURE IS MORE OFTEN THE TEST THAN THE BODY.** Twice in two batches:
AP-FK's `cmplwi` assertion expected `+0x0C` where the flag made it `+0x8C`, and AP-FL's
translation-column check asserted 33.0 at word offset 7 instead of 11. Compute the expectation BY HAND
FROM THE OPERANDS, never from the implementation.
**(YY) A NEW TEST'S FIRST FAILURE IS MORE OFTEN THE TEST — THIRD AND FOURTH OCCURRENCES, AND BOTH IN
ONE BATCH.** (i) AP-FM's expectation composed `ref_mtx_concat(as[k], bs[k])` — **A * B** — where the
body computes **B * A**, i.e. the very register-order question the body was landed for, and six checks
failed while the body was right. (ii) `focus_poisoned()` counted the words that were **NOT** poison,
inverting all four of its checks. **The tell, both times, was reading the VALUES rather than the
verdict**: the body's own translation triple `(122, 189, 333)` matched the hand computation while
`words_differ` said "differs", and a printed count of 36 sat next to a FULLY WRITTEN array. A predicate
that answers the other question is a new sub-shape of (XX), and it is one line of instrument.
**(ZZ) THE THIRD OPEN ORDINAL RANGE WAS THE ORACLE'S DRIVER, NOT ANOTHER ARM.** `oracle_ref.c`'s
`else if (fn >= TLS_CASE_DESTROY)` would have run `fn_80084E78` for a kind added above it, and its
final `else` ran `PSVECMag` for ANY kind without an arm — so a kind whose probe arm was also missing
could agree `ret == 0` on both sides. It is now the CLOSED pair (`DESTROY`, `RELEASE`), and the final
`else` prints `ORACLE: no arm for kind N` and exits 2. **All three ordinal ranges in the harness are
now closed**: the write arm by ORDERING (AP-FL), the report arm by a CLOSED INTERVAL (AP-FL), the
driver by a PAIR plus a loud default (AP-FM). Every new kind must still be read in the EMITTED LINE —
closing a range makes a wrong arm FAIL rather than agree; it does not make it right.
**(CCC) A LINE-CONFINED CENSUS CANNOT SEE A TWO-LINE SIGNATURE, AND THE HOLE MOVES INTO YOUR STYLE.**
`port_chain.py`'s `implemented()` is line-confined ON PURPOSE (`[^;{}\n]*` parameters, `[ \t]*\{`) so a
match cannot run out of a multi-line `#define` — its own comment records that earlier defect — and a
definition whose parameter list WRAPS is therefore invisible to it: AP-FO's `fn_8009A504` read "1 body
to write" with the definition in the file, and the next session would have priced it twice. The fix is
the PORT'S STYLE (one line, brace on the same line), and the rule is: **re-run `port_chain.py` on a new
body IMMEDIATELY, before pricing it.** AP-FA trap (e) in a different tool.
**(BBB) A CLOSED RANGE MUST BE CLOSED OVER THE KINDS THE BLOCK HANDLES, NOT OVER THE LAST ONE THE
AUTHOR REMEMBERED.** AP-FL closed `tls_case_report`'s interval at `TEXALLOC` (22) while the block
itself handles `MEMGET` (25) and `LCENABLE` (26) — so **both kinds printed `index kind ret` and NOTHING
ELSE for two batches**, and `differing: 0` stayed clean because the port and the oracle printed the
same three fields. The two constructor transcriptions' 0x1cc-byte outputs, the flag, the chain node, the
locked-cache tags and both digests were NOT compared by the 2 048-case run at all. Found by READING a
line that had no payload in it while pricing the next body; fixed to `DTOR .. LCENABLE` and the payload
lines reappeared WITH `differing: 0` still holding. **Closing a range removes one hole and can create
another; enumerate what the arm contains.**
**(AAA) A CASE GENERATOR BUILT FROM INDEPENDENT-LOOKING MODULO AXES IS A LATTICE, AND TWO PERIODS
THAT SHARE A FACTOR COLLAPSE IT.** AP-FN's first allocator cases used class `m % 6` and mode
`(m / 2) % 3` — both period 6 in `m` — so (mode 0, ordinary class), the ONLY pair that walks all five
containers, never occurred, and `differing: 0` read clean while every one of the 62 cases made one or
two dispatches. **The instrument is COUNTING THE SHAPES of the emitted lines** (`n=1: 46, n=2: 16,
n=3/4/5: 0` was the tell), not reading the comparison's verdict. Fix: an explicit lattice over the
ordinal, and then `n=1: 18, n=2: 12, n=3: 19, n=4: 6, n=5: 7`. This is (XX)'s family — a case
set that cannot reach an arm makes `differing: 0` true and worthless.
**Carried and still true**: every instrument clean is not attribution-neutral (the frame block total
per sampled frame is the cheap apex instrument, and it is not sufficient either); a charge delta may
be pure attribution; never bisect with a hand-rolled replica of the gate; a 900-frame non-dispatch
over-counts ~5×; a manifest comment is not a row; a hold changes the manifest, so finalize holds
BEFORE the gate; a pc row whose body is `return cpu->lr` is a four-column row and dispatches; an
indexed `psq` form is not an update form; a row runs only where the guest landed on a BLOCK BOUNDARY
and an unmigrated predecessor chains in-block; a "REFUSED" header note is a standing defect — re-price
it; `--blocks 0` = UNLIMITED; the handover must be 1 680; **if `git status` shows files you did not
edit, stop**. A SYMBOL MAP ANSWERS "WHERE IS IT" FOR CODE TOO. A TRANSFORM'S CENSUS IS A REGEX, AND A
REGEX WITH A HOLE IS A SILENT MISS. A PROTOTYPE IS NOT A CALL, AND AN IMPLICIT DECLARATION CHANGES THE
CODEGEN WHILE THE TREE STILL COMPILES 990/990. A GUEST POINTER IS 4 BYTES. A GUEST FLOAT IS
BIG-ENDIAN BYTES, NOT A C `float`. A DECOMPILED ASM BODY IS THE SPECIFICATION, INCLUDING ITS
ASYMMETRY. **A MACRO IN THE DECOMP'S ASM IS NOT AN INSTRUCTION.**
**(DDD) A CONDITIONAL BRANCH'S CONDITION IS THE LAST INSTRUCTION THAT SET CR0, NOT THE LAST ARITHMETIC
ONE.** `mem_alloc`'s two zero-fill loops are `cmplw` / `bc 4,0` / `addi` / **`subf` with `Rc=0`** /
`rlwinm` / `mtctr` / `bc 4,0`: the second branch RE-TESTS the `cmplw`'s CR0 and is NOT taken, so the
loops run. A transcription that read it as "skip if `(hi + 15 - lo) >= 0`" would drop both zero-fills
in `mem_alloc`, in `mem_getAllocSize` AND in `fn_80082970`'s model, and all three would still agree on
a different tree - the digest cannot see it. **The `asm` block's two `bge`s and `port_retail.py`'s two
`bc 4,0`s both show the branch and NEITHER shows the Rc bit**; the third reading is the raw word out of
`build/guest_image.mem1` (`7C090050` at 0x800843AC: XO=40, Rc=0).
**(EEE) A MODEL THAT READS AN ARGUMENT REGISTER AFTER A CALL IS READING THE CALLEE'S SCRATCH.** AP-FP's
first run disagreed on 18 of 58 cases with an IDENTICAL digest, `fl`, `m`, `g3c`, `gcc` and `ret`,
because `o_mem_alloc` read the request from `c->gpr[29]` after `fn_80084EE8`->`fn_8022AB18` had written
`c->gpr[29] = size`. The retail's r29/r30 are CALLEE-SAVED, so the model keeps them in C locals and
puts them back after the calls - AP-FH trap (a), applied to an ARGUMENT register. `o_mem_getAllocSize`
does the same with `c->gpr[30]` and passes only because nothing on its path writes r30.
**(FFF) TWO KINDS OF THING IN ONE FIELD.** `ctx+0x3c` is a case-input FLAG on the warm path
(`g3c=00000001`) and a block POINTER on the cold one (`g3c=81709000`) - because `fn_80082CAC` stores
its two sub-allocation results there and `fn_800832AC` tests them as guards. A compared region that
prints the field without saying which case produced it would agree on both meanings.
**(GGG) A CASE ARM THAT WRITES A FIELD AT THE WRONG OFFSET IS INVISIBLE TO THE COMPARISON.** AP-FQ armed
`atn_Lockon_updateTargetTextures`'s free with `store(entry+0x10, 0x01000000)` - "1 in the word at
+0x10" - which puts the BYTE at +0x10, not +0x11, so `lbz r0, 17(r24)` read 0 for every case, **the
free path never ran**, and `differing: 0` was true and worthless (AP-FG trap (KK) in a new arm; the
third member of the family after AP-FF (c) and AP-FN (AAA)). **The instrument is COUNTING THE SHAPES of
the emitted lines** - `n=0` on 35 of 56 cases where the lattice predicts 18 - **and then reading one
line per shape.** A case set that cannot reach an arm makes the comparison's verdict worthless, not
wrong.
**(HHH) A BORROWED BODY WITH SIDE EFFECTS CAN ONLY BE COMPARED AT ITS BOUNDARY.** Record the call,
return what the retail returns, and do not let the case depend on what the callee would have done -
`atn_LH_Texture_destructAndFree`'s own closure is the tree's business, and pretending to model it would
be a second implementation with no second reading.
**(III) A DIMENSION THAT SWITCHES EVERYTHING OFF MUST NOT BE AN AXIS.** AP-FQ's null TARGET makes the
body return before the loop, so a 50/50 split would have made half the lattice dead and collapsed the
other fifty-six cells to two behaviours. It is ONE case (m = 55), and the tracked test asserts the
EMPTY LOG a second time.

## Definition of done for the session

One of: **the rest of the head's closure worked** — that is now ONE leaf and it is a closure:
`atn_Model_updateMatrices` (1 036 B, **0.784 %**, **13 bodies / 6 100 B**, the last body of weight in
the project) — with the identity re-measured and the closure price re-read
(`port_chain.py atn_HUD_projectWorldPoints`: 14 bodies / 6 576 B today, and it reads **0 bodies** once
`atn_Model_updateMatrices`'s closure is paid, which is when the ROOT itself — 476 B — becomes writable);
`main`/`WinMain` written
and measured against the 166; a runtime reachability instrument that follows `tls_guest_call`'s
bindings and reports what a boot actually dispatches; targeted content that dispatches
previously-unreached rows with proof; or a new measured mechanism. **Re-pricing a REFUSED note is also
a valid session** - AP-FJ found two false ones in one session (`fn_805ED2C0` was a decision,
`fn_800D6898` was a mis-read `port_chain.py` line) and each was worth more than a leaf batch, and
AP-FL's batch is the same lesson from the other side: **the price list's universe is the LINK's, and a
body called only from `asm` is worth what the closure pricer says, not what the ranking says.**

For a Phase 1 change the proof is the compile pass rate and the census identity, not a picture — and
it must state **what it refused, what it did not place, and what it introduced and supplied itself**
(AP-FA's shape: AP-FB supplied seven data symbols, AP-FC could not verify 18 addresses, AP-FD supplied
one data symbol and the guest-call mechanism, AP-FE supplied one data symbol, AP-FF supplied nothing,
AP-FG supplied TWELVE and rebuilt the fixed point from a tracked list, AP-FH supplied NOTHING and
moved no identity line, AP-FI supplied three intrinsics the census never contained, AP-FJ supplied
the locked-cache model, the two hint calls, the DBAT3 pair, the 0xE0000000 mapping and the oracle's
external-memory hook and NO data symbols, AP-FK supplied `port/code/depth.c`, the three
harness-only accessor transcriptions and a fifteen-word compared window, and NO data symbols,
**AP-FL supplied `port/code/minimap.c`, `PSMTXConcat` in `mtx.c`, ONE data symbol (`lbl_8087E7B8`,
the {0.0, 1.0} pair), the `--write-fixtures` mechanism and the comment-blind prototype census — and it
moved the CENSUS while moving NO link line, because its three bodies are not in the 166**,
**AP-FM supplied `port/code/focus.c` (one body, 116 B), ONE prototype, the 32nd kind, a 36-word
compared window that a fixture row cannot hold (so the emitter's skip list gained its third reason), a
third-reading test, and NO data symbols — and it too moved the CENSUS (`port_code_proto` 35 → 36, the
vectors 361 → 371) while moving NO link line, and it CLOSED the third and last ordinal range in the
harness**, **AP-FN supplied `fn_800832AC` in `port/code/town.c`, ONE prototype, the 33rd kind, a
62-case LATTICE and `build/asm_diff.py` (an INSTRUMENT: the two readings compared by a program rather
than an eye), and NO data symbols — and it too moved the census (`port_code_proto` 36 → 37, the
vectors 371 → 386) while moving NO link line**, **AP-FO supplied `fn_8009A504` in `focus.c` (one body,
128 B), ONE prototype, the 34th kind, a 58-case PERMUTATION and `port_chain.py`'s new one-line rule,
and NO data symbols - census 37 → 38, vectors 386 → 390, NO link line**, **AP-FP supplied `mem_alloc`
in `port/code/dungeon.c` (the THIRD constructor copy, 440 B), ONE prototype, the 35th kind, a 58-case
LATTICE with an eight-slot call log, `code_test.c`'s `test_mem_alloc()` (25 checks, among them a
THREE-way copy comparison), the emitter's skip-list entry for the kind, and its own model fix (the
callee-saved argument registers) - and NO data symbols; census 38 → 39, vectors 390 → 415, and NO link
line, because `mem_alloc` is called only from `asm` bodies and is therefore not in the 166**,
**AP-FQ supplied `port/code/lockon.c` (one body, 628 B), ONE prototype, the 36th kind, a 56-case
{count x 14-row class table} LATTICE, a whole-log DIGEST (`tls_case_log_digest`) because the log
reaches fourteen events, `code_cases.h`'s transcription of the BORROWED `atn_LH_Texture_destructAndFree`
(record + return, for the two harnesses only), `code_test.c`'s `test_target_textures()` (23 checks,
including the byte-at-+0x11 trap as an assertion) and **FIVE data symbols** (the `.sdata2` floats
`lbl_80880B88..B98`, added to all three defsym copies and to the tracked list) — census 39 → 40,
vectors 415 → 438, data layer 604 → **609**, and NO code link line: the 171st link symbol is a DATA
symbol, so the identity stays `228 = 62 + 166`**).
`python tools/port_platform.py` must read **5/5 AND N/N** units compiling, **N passed 0 failed on ALL
THREE test sets**, the link's distinct count with its provenance split, and **baseline = RESOLVED +
still-missing** with `NEWLY undefined` as its own line; `port_code_check.py` must read `differing: 0`;
`port_code_proto.py` must read **0 incompatibles**; and `python tools/port_build.py --be` must still
read **990/990, 8 excluded**. No gate is owed as long as no runner byte moves — if one does, the full
batch rules apply: gate PASS with `--check-rows` clean under the five `TLS_NATIVE_*` vars, zero
`[NativeCheck]` of every kind, no `[NativeLeak]`, `[NativeMem] … 0 differing` and 0 non-RAM,
`[NativeFifo]` with a non-zero stream(s) compared and differing 0, charge = ledger with any delta
explained line by line, the references as recorded in `tools/invariant.ps1`, a binary hash in
`logs_ap/exe_batch73.sha256`, reconcile clean, no undispatched enabled row, an armed register check
that did not grow, and a control run first with nothing else running.

**Naming**: the section tags are a namespace — `AP-EE … AP-FQ` are used; **`AP-FR` is free**. A second
batch of the same mechanism shares the tag with `(BATCH 1)` / `(BATCH 2)`.
