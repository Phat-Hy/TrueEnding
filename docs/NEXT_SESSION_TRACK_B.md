# TRACK B — NEXT SESSION (paste as the first message of the session)

> ## START HERE (the state, in six lines)
>
> 1. **The runner is untouched.** Binary `A305A6E7…`, manifests `21DD1C9A…` on both copies, `0 of
>    2 259` rows, reconcile 2 887. **No gate is owed** while no `recomp/` or `port/native/` byte moves —
>    and the last nineteen batches (AP-GJ … AP-HB) moved none, and no control run was made.
> 2. **The code layer reads `229 = RESOLVED 65 + still-missing 164`** on the tracked baseline, the LINK
>    reads **181 distinct / `CALLED 180 = A176 + B1 + C2 + D1`**, `NEWLY undefined 17`, and the native
>    build links **180 stubs**, `--run` exit 0, `--entry` HALTing at `__init_cpp_exceptions` by name.
> 3. **35 units, `91 + 49 + 869` vectors, `2048 / differing 0` over 75 kinds, `989/989` with 9 excluded,
>    `79 = 79 + 0` protos, data UNMOVED** (AP-HD's body touches 8 distinct data addresses, ALL placed —
>    `port_body_price` reads 0 data placements needed, so no `defsym` line was added). The `642` figure
>    was REPRODUCED at AP-HB with its argv beside it in §61.5, so it is quotable again. Verify, do not
>    trust (the command list is below and every number is printed by one of them).
> 4. **Phase 1's timeline is DONE**: `atn_HUD_projectWorldPoints`, `atn_Model_updateMatrices` and the
>    game's own `main` are landed, and TWENTY-TWO bodies have landed since — `mem_free` +
>    `field_initGridPoints` (107 instructions each, AP-GJ), `msl_releaseRefCount` (30, AP-GK),
>    `LCDisable` (10, AP-GL), `runtime_clampDouble` (23, AP-GM), `fn_80615400` (5, AP-GN),
>    `fn_800BDB40` (6, AP-GO), `fn_80607120` (8, AP-GP), `fn_806163C0` (5, AP-GQ), `fn_806163E0` (5,
>    AP-GR), `atn_LoadHandle_getStatus` (7, AP-GS), `fn_80477FA4` (7, AP-GT), `fn_80477FC0` (7, AP-GU),
>    `fn_80477FDC` + `fn_80477FF8` (7 each, AP-GV), `fn_80615700` (7, AP-GW), `fn_80478198` (8, AP-GX),
>    `GXInitLightDistAttn` (9, AP-GY), `fn_806159A0` (7, AP-GZ), `GXSetCurrentMtx` (8, AP-HA),
>    `GXSetTexCoordScaleManually` (8, AP-HB) and **`mem_realloc` (110, AP-HD — the batch that found
>    its own case COULD NOT SEE the body's one distinguishing instruction and added the DISPATCH LOG
>    to fix it)**.
>    **`atn_Model_updateAnimation` is UNBLOCKED and is still the job; its CLOSURE is now 166 bodies /
>    74 248 PPC bytes.**
> 5. **It is a MULTI-SESSION body and you should NOT land it in one**: 4 392 B ≈ 1 098 instructions,
>    69 `bl`s to 25 targets (12 native, 0 in the gap, 13 NEITHER), 9 indirect sites, **11 unplaced
>    data words**. Take ONE slice per session and prove it the layer's way (transliteration + oracle +
>    case + third reading + mutations + §-record + banner).
> 5b. **THE NEXT SLICE IS `GXSetViewport` (retail 0x80618570) — THE CHEAPEST BODY LEFT ON THE CLOSURE,
>     AND IT IS THREE ALREADY-MASTERED SHAPES IN ONE 44-BYTE BODY.** Priced this session:
>     **44 B (`size:0x2C`) / 11 instructions**, `src/GXTev.c:1198` has the tree's own `asm` body (so
>     `asm_diff` runs), **0 call sites to anything** — no callee, no indirect site, ONE branch at the
>     end (`blr`):
>
>     ```
>     0x80618570  lwz   r3, 376(r2)     ; __GXData (.sda21)
>     0x80618574  stfs  f1, 1348(r3)    ; +0x544
>     0x80618578  stfs  f2, 1352(r3)    ; +0x548
>     0x8061857C  stfs  f3, 1356(r3)    ; +0x54C
>     0x80618580  stfs  f4, 1360(r3)    ; +0x550
>     0x80618584  stfs  f5, 1364(r3)    ; +0x554
>     0x80618588  stfs  f6, 1368(r3)    ; +0x558
>     0x8061858C  lwz   r0, 1532(r3)    ; +0x5FC
>     0x80618590  oris  r0, r0, 0x1000
>     0x80618594  stw   r0, 1532(r3)
>     0x80618598  blr
>     ```
>
>     **SIX CONSECUTIVE `stfs` WITH NO RETURN IS AP-GW's KIND 68 EXACTLY** (`fn_80615700`, six `stfs`
>     into `obj+0x10..+0x24`, whose case, census, third reading and mutations are landed and reusable);
>     **the `lwz r4, __GXData` + `lwz/stw 1532` + `oris` IS AP-GY's KIND 70 AND AP-HA's KIND 72**; and
>     the only NEW thing is that the six floats land at a HIGH displacement (+0x544) of a POINTER the
>     body loads, so the case needs `__GXData` planted (AP-EX, already done by four kinds) AND a
>     0x18-byte float window whose neighbours are poisoned. **1 data reference, placed** — so nothing
>     is placed and no `defsym` is added. It belongs in **`port/code/gx_tev.c`** (which already holds
>     `GXSetCurrentMtx`), so **units stay 35**.
>
>     **THE NAME IS SUPPORTED BY THE OPERAND COUNT, WHICH IS THE FIRST TIME IN FOUR BATCHES**:
>     `GXSetViewport(fx, fy, fw, fh, nearz, farz)` takes **SIX floats**, and this body reads
>     **f1..f6** and no GPR beyond r3 — the SDK reading and the code AGREE, so there is no (GGGGGG)
>     decision to argue. **The 9 `bl` sites confirm the mechanism**: they load `f1..f6` before the call
>     (`build/a24_callers.py 0x80618570` prints `lfs f6, 34004(r2)` among the words before the second
>     site), and `build/a24_callers_r3.py` is not the relevant census here — the FLOAT census is.
>
>     **(KKKKKK) AND THIS ONE IS *NOT* FREE — MEASURED, NOT ASSUMED** (`build/a27_forward.py`):
>     `KINDS` 75 -> 76 turns `2 048 = 75*27 + 23` into **`76*26 + 72`**, so kinds **0..71 keep 27
>     rows** and kinds **72..75 get 26**. That takes a cell from **kind 72** (which has 28 cells and
>     already visits 27), **kind 73** (27 cells) and **kind 74** (27 cells) — three landed lattices,
>     each losing ONE cell, so all three must have their blindness sets re-derived **and re-checked
>     for a COLLISION** (the measurement that decided AP-HB's bill). **The apparatus adapts by
>     itself** — the census derives every denominator from `kind + KINDS*m < CASES`, and both third
>     readings and both mutation suites derive their counts (`reachable_cells`) — so the bill is a
>     RE-RUN plus the collision check rather than an edit. **It must still be MEASURED and SAID**, and
>     the new kind should be designed to 26 cells from the start (e.g. 13 patterns x 2 seeds, or
>     9 x 3 minus one) so it loses nothing itself.
>     After it, the next cheapest are `GXSetArray` (64 B / 16 instructions / 0 callees),
>     `GXDrawDone` (72 B / 18 / **1 NEITHER callee**), `GXSetTevIndirect` (88 B / 22 / 0 callees) and
>     `GXFlush` (92 B / 23 / **2 NEITHER callees**).
> 6. **The traps that will bite you first**: (OOOOOO) **A BODY WHOSE SEMANTICS END IN A NATIVE CALL
>    MAY NOT PUT ITS ONE DECISIVE ARGUMENT IN THE RECORD AT ALL — compare the DISPATCH LOG.** AP-HD's
>    `mem_realloc` differs from `mem_free` by ONE instruction (the tail's fourth argument), and the
>    record was **identical on all 27 lattice rows** whether that argument was the SIZE or the
>    sibling's constant, because the callee receives it through a `bctrl` and the harness's stub
>    answers 0 regardless. `differing: 0` said nothing. The fix was the observable the layer already
>    had — `code_cases.h`'s recorder and `tls_mn_digest`, printed as `lg=` — after which the mutation
>    differed on 18 of 27 rows. **A case that agrees with itself on an instruction it cannot see is
>    the same defect as a bare kind, one level deeper**; (PPPPPP) **A POST-CALL ASSERTION CANNOT PROVE A
>    STORE'S EXTENT IF A CALLEE RE-WRITES THE WORD** — AP-HD's test first asserted that both zeroing
>    loops left their LAST word at zero and FAILED, because those words are free-list slots the tail
>    appends to; the extent is proved by a MUTATION (blind exactly on the seed-0 rows) instead. **A
>    poison run must reach the LAST store's word** — the same batch's frame poison was 0x20 while the
>    body's last prologue store is at `r1+0x24`, so the movement mutation was invisible until the run
>    became 0x40; (LLLLLL) **A TOOL'S OUTPUT IS NOT A SET AND NOT AN
>    ORDER** — `tools/port_retail.py` printed a 110-instruction body as **120 lines, out of address
>    order**, and the ten repeats were the two loop bodies rendered twice; the (address, text) pair
>    must be de-duplicated, the stream sorted by address, and the REMOVED COUNT printed. **And the
>    workaround was already in three scratch scripts — a workaround copied three times is a defect
>    report nobody filed**; (MMMMMM) **`@ha` IS THE ADJUSTED HALF — `(addr + 0x8000) >> 16` — AND `@l`
>    IS SIGN-EXTENDED**, because `addi` sign-extends the low half, which is WHY the high half rounds
>    up. `addr >> 16` is **0x8000 too low** whenever bit 15 of the low half is set, and that was 18
>    phantom `asm_diff` differences on a correct body; (NNNNNN) **A DATA REFERENCE IS ALSO A
>    `lis` + `addi` PAIR** — a price tool that matches only `.sda21` priced a body touching **eight**
>    globals as **one**, and two comments in the tree already said so while the tool stayed wrong;
>    (KKKKKK) **A NEW KIND IS NEVER FREE — `TLS_CASE_KINDS`
>    DIVIDES THE ROW COUNT, so adding one can invalidate a LANDED lattice.** It did, at AP-HB:
>    kinds 73 → 74 took kinds 70 and 72 from 28 rows to 27, and both are exactly-28-cell designs —
>    MEASURED, each missed ONE cell (kind 70 `(pattern 6, s1 = 0xA5A5A5A5, s2 = 0xA5A5A5A5)`, kind 72
>    `(pattern 6, s1 = 0xA5A5A5A0, s2 = 0xA5A5A5A5)`) — **and AP-HB PAID BILL (a), because the
>    measurement that decides it is whether a lost cell CREATES A COLLISION, and none did.** The
>    census itself was nearly free (its denominators are formula-derived); **the hardcoded numbers
>    lived in the THIRD READINGS**, which is the opposite of where the brief of that session looked.
>    **KINDS 75 (the next batch) loses no cell at all; KINDS 76 loses a second one for kinds 72 and
>    73.** The batch that adds a kind must SAY which bill it paid; (JJJJJJ) **A BLINDNESS COLLISION
>    IS A DEFECT IN THE LATTICE, NOT IN THE CHECK — fix the lattice.** AP-HA's kind-72 census printed
>    `CANNOT TELL drop1 FROM high: the same 2-row blindness set`, because "the field was written
>    elsewhere" and "nothing was written" leave the same word where the seed's field AND the argument's
>    field are both zero. The fix changed a SEED (`s1 -> 0xA5A5A5A0`, whose field is exactly one of the
>    patterns, which also created a named no-op cell) so the two sets sit on different rows — deleting
>    or weakening the check would have hidden the defect instead. **And its mirror: a mutation that is
>    blind on EVERY row is not a proof of blindness, it is a difference with NO OBSERVABLE** — the two
>    AP-GY folds are exactly that at SH = 0 (they ARE `arg & 0x3F`), and **again at SH = 16** (the
>    subtraction fold is the same fold because `2*SH = 0 mod 32`, and `rotl(x,16) == rotr(x,16)` for
>    every word), so both are REFUSED with a derived prediction of 0 and the census ASSERTS 27 of 27
>    rather than measuring two functions; (IIIIII) **a
>    body whose answer is a COMPUTED float is a
>    question about the HOST EXPRESSION** — `fneg` is a SIGN-BIT flip, and whether `-a` IS that flip is
>    a property of the compiler, so MEASURE it: AP-GZ's `build/a25_neg.c` printed `-a` and `0.0f - a`
>    for eight inputs and they differ on `+0.0` (`80000000` vs `00000000`) and on a qNaN's sign
>    (`FFC00001` vs `7FC00001`), and `0 - a` QUIETENS an sNaN — which is both why the specials cell is
>    ordered `(+0.0, qNaN, -0.0)` and why **an sNaN is never an admissible cell** (the oracle's `f64`
>    round trip quietens it). **And a blindness set that is EMPTY is a CLAIM, not a lattice defect**:
>    the sign error is invisible on 0 of 28 rows because `arg ^ 0x80000000 != arg` for every word, so
>    the census ASSERTS the zero and the third reading asserts 28 of 28 — printing it without
>    asserting it is the shape AP-GQ warned about; (HHHHHH) **A FOLD DERIVED FROM A MNEMONIC'S BIT
>    NUMBERS MUST BE CHECKED AGAINST THE CALL SITES** — `rlwimi`'s mask is **MSB-first**, so `25..27`
>    is value mask `0x70`, and a **left** rotate by `SH` maps source bit `n` to `n-SH`: the source is
>    `29..31` and the numbers **ADD** `SH`, they do not subtract it. AP-GX's record, AP-GY's own brief
>    and the first version of AP-GY's port all wrote the subtraction, which is a DIFFERENT FUNCTION;
>    the ORACLE printed 20 differing rows of 28, and the retail's 67 literal call sites (all `0` or
>    `1`) settle it independently. **A wrong fold compiles, runs, and answers on every row** — and **at
>    SH = 0 it is not wrong AT ALL**: AP-HA measured both subtraction-family folds equal to the correct
>    function (`arg & 0x3F`) on all 28 rows, so the trap has a floor, and the honest instrument REFUSES
>    them with a prediction of 0 instead of reporting a measured number ((JJJJJJ)); (GGGGGG)
>    **a name from one table is not the other table's name, and the CALL SITES are the evidence** —
>    `config/symbols.txt` calls `0x80615D20` `GXInitLightDistAttn` while `build/symbols.map` calls it
>    `fn_80615D20`, and the retail's callers pass `li r3, 1` with nothing in f1..f3 (71 sites), which
>    the 4-argument SDK API of that name cannot accept. **AP-GY DECIDED IT IN WRITING**: the symbol
>    stays `GXInitLightDistAttn` (the tree's vocabulary, as `runtime_clampDouble`), and the record
>    states the mechanism — a 3-bit insert at `+0x254` plus a 2-bit OR at `+0x5FC` — with the SDK
>    reading recorded as unsupported (§58.2); (FFFFFF)
>    **the ORACLE is also an input DOMAIN** — AP-GW
>    could not plant a signalling NaN because the oracle's FPR is a C `double`: its own d2s
>    conversion quietens `0x7F800001` to `0x7FC00001` (MEASURED), so the row would compare the
>    MODEL with the body; (EEEEEE) **a CHECK that runs after the verdict does not vote** - AP-GU’s kind-65 census block was inserted after `print(’SHAPE CENSUS’)` and the run printed PASS *before* the check it summarised; the tell was the ORDER OF THE OUTPUT, not any number, so after appending a kind’s block READ THE ORDER; (DDDDDD) **a FAMILY of equal-size neighbours supplies the mutants and the offsets, and its ADDRESS order is not its FIELD order** - AP-GT’s four 28-byte bodies read payload+100/108/96/104, so a displacement derived from POSITION is wrong for at least one; (BBBBBB) **a null check and a byte load can return the SAME 0**, so the row that fixes one error breaks the other, and (CCCCCC) **the same displacement at two dereference levels** - `lwz r3,4(r3)` then `lbz r3,4(r3)` - where only the register's value separates the two loads; AP-GS is both, and (AAAAAA) fired TWICE in it (a whole line shared by two bodies, and anchors going stale when the body gained its citations); (ZZZZZ) **a body's SIZE is the config's `size:` field, not how far a dump was asked to read** - AP-GQ published 28 B for a 20 B body from a `port_retail.py ... 28`, and (AAAAAA) **when two bodies share a statement sequence a text-keyed mutation must be keyed on the CITATION**, or the anchor matches twice and the mutation is silently skipped; AP-GR is both; (XXXXX) **a mutation that reads 0 because the statement is DEAD is not a blind case — the distinction is a RANGE PROOF**, and (YYYYY) **the instrument expands a mnemonic by its definition while a person reads it by its name** (`clrlwi r,rs,22` KEEPS ten bits); AP-GQ is both; (VVVVV) **the rows an invariant must EXCUSE are the rows a
>    mutation cannot see — one predicate, written once** (AP-GP: `(f == fs) == (hit or (fs & 0x10))`
>    is both the census invariant and the blindness set of "store instead of OR"); (WWWWW) **a flag
>    word is a QUEUE until a consumer proves otherwise — take the case's seeds from the field's OTHER
>    WRITERS**, not from its bit pattern; (RRRRR) **a rotate's direction flips when you number bits
>    from the MSB** — the only thing that caught AP-GN's fold was the ORACLE's mechanical `rotl & mask`;
>    (TTTTT) **a mutation that does not move the statement it names reads 0, and 0 is NOT evidence the
>    case is blind** — only a derived prediction tells the two causes apart; (SSSSS) **a line is not a
>    case** — the harness counts CASES pairwise, the third reading counts LINES across both files;
>    (MMMMM) `asm_diff` hardcodes cr0's LT AND has no `beqlr`/`bnelr` entry, so its "differences" on a
>    single-instruction branch are the instrument's; (OOOOO) the instruments split in two —
>    price/chain/third-reading read the RETAIL text, link/boot-order/defsym read the TRANSFORMED tree;
>    plus (PPPPP) the EMITTED fixture table is a function of `TLS_CASE_KINDS` — re-emit with
>    `--write-fixtures`, (JJJJJ) `asm_diff` compares TEXT, (IIIII/GGGGG) a case index is a function of
>    `TLS_CASE_KINDS` — write the EXPRESSION, and (UUU) `differing: 0` is evidence about the PAIR, so
>    the THIRD reading is what catches a shared misreading.
>
> **First five commands, in this order** (the rest of the verify list is at "Then verify the inherit"):
> `python tools/port_platform.py`, `python tools/port_code_check.py`, `python build/a6_shape.py
> build/code_check/probe.out`, `python tools/port_code_proto.py`, `python tools/port_native_link.py
> --run`. If any disagrees with lines 2–3 above, **stop and re-derive before writing code**.
> **NOTE**: `build/` is GITIGNORED, so the batch instruments (`build/a6_shape.py`, `a9`…`a27_third.py`
> / `a*_mutations.py`, and `a27_bill.py` / `a27_forward.py` which MEASURE the `TLS_CASE_KINDS` bill
> rather than proving a body) exist only in the working tree; if they are gone,
> `docs/PHASE1_CODE_LAYER.md` §46–§61 describe exactly what each computes, and all of them are
> re-derivable in an hour.
>
> Then, after the five: `python build/asm_diff.py <src file> <asm-name> <retail> <addr>`,
> `python tools/cite_diff.py <port file> <addr> <lo> <hi>`, `python tools/port_chain.py
> atn_Model_updateAnimation`, `python tools/port_boot_order.py`, `python tools/port_code_price.py`,
> `python tools/port_build.py --be`, `python tools/port_host_names.py`, and whichever
> `build/a27_third.py` / `build/a27_mutations.py` the slice needs.

> The banner below is the newest one (**AP-HD**); anything older is in this file's history:
> `git log --oneline -- docs/NEXT_SESSION_TRACK_B.md`. The per-section record — decisions, proofs,
> refusals and every trap — is **`docs/PHASE1_CODE_LAYER.md` §63 (AP-HD)**, then §62 (AP-HC), §61 (AP-HB), §60 (AP-HA), §59 (AP-GZ), §58 (AP-GY), §57 (AP-GX), §56 (AP-GW), §55 (AP-GV), §54 (AP-GU), §53 (AP-GT), §52 (AP-GS), §51 (AP-GR), §50 (AP-GQ), §49 (AP-GP), §48 (AP-GO), §47
> (AP-GN), §46 (AP-GM), §45 (AP-GL), §44 (AP-GK), §43 (AP-GJ), §42 (AP-GI), §41 (AP-GH), §40 (AP-GG),
> §39 (AP-GF), §38 (AP-GE), §37 (AP-GD), §36 (AP-GC), §35 (AP-GB), §34 (AP-GA), §33 (AP-FZ), §32
> (AP-FY), §31 (AP-FX), §30 (AP-FW), §29 (AP-FV), §28 (AP-FU), §27 (AP-FT), §26 (AP-FS), §25 (AP-FR),
> §24 (AP-FQ), §23 (AP-FP) and the earlier §1–§22.
> The platform layer's own record is **`docs/PHASE1_PLATFORM_MODEL.md` §13 (AP-GC)** — the DMA engine,
> plus AP-GI's `tls_platform_set_virtual_time_step` and AP-GL's `tls_platform_lc_dcbi` /
> `tls_platform_lc_seed_valid` in `port/platform/tls_platform.h`.
> **`DEEPSEEK_HARNESS_HANDOVER.md` §5c.46 has banners up to AP-HD at the END of that file** — read
> them from the END, newest last, or read this file.


> **§5c.46 AP-HD (BATCH 54, NEWEST): `mem_realloc` IS ITS SIBLING WITH ONE INSTRUCTION CHANGED - and
> the case could not see that instruction until it learned to compare the DISPATCH.**
> `mem_realloc` (retail **0x800846FC**, `config/symbols.txt:1567` `size:0x1B8` = **440 B**, **110
> instructions**, `src/game_field.c:479`), the **third body in `port/code/field.c`** - units stay
> **35**. ONE branch, NO indirect site, **8 `bl` sites to 4 distinct targets ALL ALREADY NATIVE**,
> **8 distinct data addresses with 0 placements** - so no `defsym` line. `asm_diff` **110 = 110 / 440
> bytes, DIFFERENCES 2**, both the `.sda21` spelling (`lbl_8087EF08` vs `-26552(r13)`), which appears
> twice because the body READS and WRITES that byte; `cite_diff` **110 in range, 0 uncited**.
> **IT IS THE SIBLING'S BODY, MEASURED**: a multiset difference of the two retail streams leaves **19
> instructions only here and 16 only there** - the 0x10-wider frame, one more saved register, the two
> argument moves, and **`or r6, r30, r30` where `mem_free` writes `li r6, 0`**. That one instruction is
> the whole semantic difference, so the sibling-carryover mutation is not a guess: it is the body
> already in this file one function up. `build/a29_third.py` disassembles BOTH and requires exactly
> that (its first version said 19/17 and FAILED - the honest count is 19 and 16).
> **(OOOOOO) THE LATTICE COULD NOT SEE THE ONE INSTRUCTION THAT MATTERS.** The 3x3x3 lattice read
> `differing: 0` at once, and then `r6 = 0` (i.e. `mem_free`) measured as **invisible on all 27 rows** -
> the record does not depend on that argument at all, because the callee receives it through a `bctrl`
> and the harness's stub answers 0 regardless. **The fix was the observable the layer already had**:
> `alloc_dispatch` passes the KIND as the callee's own `r6`, and `code_cases.h` already carries the
> recorder kinds 43/44 print as `lg=`, so kind 74 now prints **`n= lost= lg=`** - after which the
> sibling carryover differs on **18 of 27** rows, exactly those whose size is not already 0 (pattern 0's
> size IS 0: the lattice's named coincidence, and the cell that turns the blindness into a derivation).
> **(PPPPPP) TWO MORE DEFECTS FELL OUT OF THE SAME RUN**: the frame poison covered 0x20 bytes while the
> body's LAST prologue store is at `r1+0x24`, so the saved-LR movement was invisible (the run is now
> 0x40 and `fw=` is a compared field); and `test_mem_realloc` first asserted that both zeroing loops
> left their LAST word at zero and FAILED, because those words are free-list slots the TAIL re-writes -
> a loop's extent cannot be asserted after the call, so it is proved by the `short1` MUTATION instead.
> **THE RANGE PROOF IS ONE STATEMENT IN TWO DIRECTIONS**: the first loop one iteration SHORT is blind on
> the nine seed-0 rows; one iteration LONG is blind on **all 27**, because the extra iteration writes
> `+0xC8..+0xD4` and the eight-store block that FOLLOWS the loop re-writes those words - **REFUSED as a
> difference with no observable**, and a single-direction test would have called the loop correct. **AND
> ONE MUTATION WAS DROPPED FOR (JJJJJJ)**: the SECOND loop's `short` variant is blind on exactly M3's
> nine rows, so the SET moved rather than the check. **FOUR MUTATIONS DIFFER ON 18 / 27 / 18 / 27, all
> AGREE with a DERIVED prediction, control 0.** **THIRD READING 54 compared / 0 mismatched, 27 of 27
> cells, 27 DISTINCT digests**, deriving both loop counts (7 and 5) from the operands and all 19
> scattered stores' source registers from the stream - **and SAYING what it cannot recompute** (`ri=`,
> `dg=`, `lg=`, which depend on three native callees): not a gap a cleverer reading closes, but one the
> case plus the mutation suite closes, and any one instrument alone is weaker than the record says.
> **WHAT MOVED**: checks 858 -> **869**, `port_code_check` **2048 / 0 over 75 kinds**, census PASS (27
> of 27), proto **79 = 79 + 0**, closure **167 -> 166** bodies and **74 688 -> 74 248** PPC bytes (-440,
> the body's own size, exactly as priced), fixture table re-emitted. **(KKKKKK) WAS FREE AND WAS
> MEASURED FIRST**: `KINDS` 75 leaves kinds 70/72/73 at 27 rows, so NO cell is lost, and it cost nothing
> because AP-HB paid bill (a) permanently (`reachable_cells`). **`KINDS` 76 is where a SECOND cell
> goes.** **UNMOVED AND SAID SO**: units 35, the link (**181 / CALLED 180 / RESOLVED 65 / NEWLY 17**),
> READY 165 / BLOCKED 15 ((OOOOO) a SEVENTEENTH time), 989/989, host names PASS, 180 native stubs exit
> 0, `--entry`'s halt, `port_code_price` 181 = 180 + 1, and the data layer (0 placements, no `defsym`).
> **PLACED**: nothing. **No runner byte moved** (binary `A305A6E7...`, manifests `21DD1C9A...` on both
> copies, `0 of 2 259`, reconcile 2 887), so **no gate is owed**; control not run, the unused tag is
> `base_next74`. Detail: `docs/PHASE1_CODE_LAYER.md` §63.
> **§5c.46 AP-HC (BATCH 53): AN INSTRUMENT BATCH — THREE TOOLS WERE LYING ABOUT THE NEXT
> BODY, and all three were found by trying to diff `mem_realloc`.** No body landed; nothing in the
> code layer could move. `tools/port_retail.py` printed **120 instructions for a 110-instruction
> body**, out of address order, with **ten repeats** (the two `bdnz` loop bodies, each rendered twice
> by the chunk) — and the workaround was already sitting in **three scratch scripts** that each
> de-duplicated by hand. Fixed: de-duplicate on the (address, text) pair, sort by address, and PRINT
> the removed count. `build/asm_diff.py` then reported **18 differences on a correct body**, every one
> the instrument's: **`@ha` is the ADJUSTED half `(addr + 0x8000) >> 16`** so `addr >> 16` is 0x8000
> too low whenever the low half's bit 15 is set; **`@l` is SIGN-EXTENDED** (`addi r5, r5, 0x8598` is
> `-31336`, because `addi` sign-extends and that is WHY `@ha` rounds); a symbolic `name@l` in a
> load/store displacement was not canonicalised at all; and `bl field_initContext` was unresolvable
> because the decomp's names live in **`config/symbols.txt`**, not `symbols.map`. Fixed with one
> table and two recursions. `tools/port_body_price.py` read **2 sites / 1 distinct address** for a
> body that addresses **EIGHT** globals, because it saw only `.sda21` and every other one arrives as
> `lis`+`addi`; fixed with the ISA arithmetic (no symbol table needed) and printed BESIDE the old
> line, never replacing a number the record quotes. **REGRESSION-CHECKED AND UNCHANGED**: the six most
> recently landed bodies all read exactly as recorded (8/1, 5/0, 5/0, 8/1, 9/1, 7/0) — the repair is a
> strict no-op on everything already proved. **AND `mem_realloc` IS NOW DIFFABLE AND PRICED**: 110 =
> 110 / 440 bytes / **DIFFERENCES 2**, both the known `.sda21` spelling; 8 `bl` / 4 distinct targets
> all native; **8 distinct data addresses, 0 placements needed** (the 8th "unplaced" symbol is
> `dungeon_destroyContext`'s CODE address, taken as a value). **Its case machinery already exists**:
> the body's absolute base `lbl_807C709C` IS `TLS_CASE_FLD_REC`, seated/poisoned/restored by AP-GJ's
> kinds 43/44 over 116 words. **Three traps**: (LLLLLL) a tool's output is not a SET and not an ORDER
> — *a workaround copied into three scratch scripts is a defect report nobody filed*; (MMMMMM) `@ha`
> is the ADJUSTED half and `@l` is SIGN-EXTENDED; (NNNNNN) a data reference is also a `lis`+`addi`
> pair — **and two comments in the tree already said so while the tool stayed wrong**. **UNMOVED AND
> SAID SO**: every code-layer number (35/35, 91 + 49 + 858, 181 / CALLED 180, 2048 / differing 0 over
> 74 kinds, census PASS, 78 = 78 + 0, closure 167 / 74 688, 989/989, host names, 180 stubs exit 0,
> 165/15, 181 = 180 + 1, data layer 642 = 397 + 242 + 3). **REFUSED**: changing `canon_num`'s numerics
> globally (a real `-4(r1)` must stay negative), replacing the old data-reference line, and reporting
> interior offsets as addresses. **PLACED**: nothing. **No runner byte moved** (binary `A305A6E7...`,
> manifests `21DD1C9A...` on both copies, `0 of 2 259`, reconcile 2 887), so **no gate is owed**;
> control not run, the unused tag is `base_next74`. Detail: `docs/PHASE1_CODE_LAYER.md` §62.
> **§5c.46 AP-HB (BATCH 52): A THREE-BIT INSERT AT SH = 16 - the same instruction shape as
> AP-GY at the OTHER degenerate shift, and the batch that PAID (KKKKKK) instead of discovering it.**
> `GXSetTexCoordScaleManually` (retail **0x80617200**, `config/symbols.txt:14333` `size:0x20` = **32 B**,
> **8 instructions**, `src/GXTexture.c:1088`), the **third body in `port/code/gx_texture.c`** - units
> stay **35**: `lwz r4, __GXData` / `lwz r0, 596(r4)` / `rlwimi r0, r3, 16, 13, 15` / `stw` /
> `lwz r0, 1532(r4)` / **`ori r0, r0, 0x0006`** (ONE `ori`, NO `oris` - bits 1 and 2) / `stw` / `blr`.
> ONE data reference (`__GXData`, placed since AP-EX): `port_body_price` 32 B / 8 / 0 / 0 / 1, so
> nothing was placed and no `defsym` was added. `asm_diff` **8 = 8 / 32 bytes, DIFFERENCES 1** (the
> `.sda21` SPELLING); `cite_diff` **8 in range, 18 cited, 0 uncited**.
> **THE DERIVATION**: MB..ME `13..15` -> destination **`0x00070000`**; SOURCE mask = that mask rotated
> BACK by SH = **`rotr32(0x70000,16)` = `0x00000007`**; shift **16**. So
> `w(+0x254) = (w & ~0x70000) | ((arg & 7) << 16)` and `w(+0x5FC) = w | 0x6`. **`2*SH = 0 (mod 32)`
> only for `SH` in `{0, 16}`** - the family now covers every shift at which something degenerates.
> **(HHHHHH) THE ANSWER IS TWO DERIVED REFUSALS**: `13..15 + 16` and `13..15 - 16` are BOTH `29..31`,
> and `rotl(x,16) == rotr(x,16)` for every word - `build/a27_third.py` checks the second EXHAUSTIVELY
> over the 32 source bit positions (a proof, not a sample: a rotate is a bit permutation) and the
> census ASSERTS **27 of 27** blindness for both and FAILS if either separates a row. **WHAT IS LIVE
> IS THE ROTATE OMITTED** - the mask's own bits taken as the SOURCE field: differs on **7 of the 9
> patterns**, blind only on `0x00000000` and `0x00000008`, MEASURED **6 of 27 rows**. `ori` is pinned
> against `oris 0x6` AND against the SIBLING `fn_80617130`'s `ori r3, r3, 0x3` on the SAME `+0x5FC`
> word (`src/GXTexture.c:1082`).
> **(KKKKKK) PAID, AND THE BILL WAS (a)** - measured before a byte was written: `KINDS` 73 -> 74 turns
> `2 048 = 73*28 + 4` into `74*27 + 50`, so kinds **0..3 go 29 -> 28** and kinds **50..73 go 28 -> 27**.
> Kind **70** misses `(pattern 6, s1 = 0xA5A5A5A5, s2 = 0xA5A5A5A5)` and kind **72** misses
> `(pattern 6, s1 = 0xA5A5A5A0, s2 = 0xA5A5A5A5)` - **exactly the cell predicted** - and **NEITHER
> LATTICE GAINED A COLLISION** (the measurement that decides the bill). So `build/a24_third.py` and
> `build/a26_third.py` now assert `reachable_cells(kinds, npat)` instead of `npat*4`: **the assertion
> is not weakened, it is made a function of the case table.** `CASES` did NOT move. **And the hardcoded
> numbers were in the THIRD READINGS, not in the census** - `a6_shape.py` already derives every
> expectation from `kind + KINDS*m < CASES`, so it adapted with no edit.
> **THE LATTICE IS 9 PATTERNS x 3 SEED PAIRS = 27 CELLS, designed at 27**, so it loses nothing: the
> seed pairs carry `s1 = 0x00020000` (its field IS pattern 2's answer - the INSERT'S NO-OP) and
> `s2 = 0x00060006` (both `ori` bits set, where `oris 0x6` is invisible) and `s2 = 0xA5A5A5A5` (where
> the sibling's `ori 0x3` cannot be told from `ori 0x6`). **BLINDNESS 6 / 16 / 10 / 12 / 18 / 9 / 9 / 6
> of 27, EVERY SET DISTINCT** - `oris`, `sib` and `ovr` are all blind on 9 rows and on DIFFERENT rows.
> **EIGHT MUTATIONS 21 / 11 / 17 / 15 / 18 / 18 / 18 / 21, all AGREE**, control 0, two refusals 0 of 27.
> **THIRD READING 54 compared / 0 mismatched, 27 of 27 cells.** `test_gx_tex_scale` (16 checks) makes
> THE ROTATE the test's subject (`1 -> 0x10000` beside `0x10000 -> 0` and `0x70000 -> 0`).
> **WHAT MOVED**: checks 842 -> **858**, `port_code_check` **2048 / 0 over 74 kinds**, census PASS (27
> of 27), proto **78 = 78 + 0**, closure **168 -> 167** bodies and **74 720 -> 74 688** PPC bytes (-32,
> exactly as priced), fixture table re-emitted (84 rows before and after - kind 73 is skipped - but
> every INDEX moved). **UNMOVED AND SAID SO**: **units 35**, the link (**181 / CALLED 180 / RESOLVED
> 65 / NEWLY 17**), READY 165 / BLOCKED 15 ((OOOOO) a SIXTEENTH time), 989/989, host names PASS, 180
> native stubs exit 0, `port_code_price` 181 = 180 + 1, the data layer (no `defsym` added).
> **REFUSED**: the two folds as mutations, a fixture row for kind 73, **bill (b)**, and a "generic fold
> template" mutation whose expression shifts a 32-bit word by 32 and collapses to a constant zero (it
> models no function a person would write). **PLACED**: nothing. **NOT PLACED**: the 11 data words of
> `atn_Model_updateAnimation` (unchanged). **AND ONE CORRECTION**: AP-HA's banner in `gx_tev.c` said
> 0x80617200 was "defined nowhere in the tree" - FALSE, `src/GXTexture.c:1088` has the `asm` block and
> `asm_diff` reads 8 = 8 on it; the truncated search is now recorded there, because **a truncated
> search is not evidence of absence**. **No runner byte moved** (binary `A305A6E7...`, manifests
> `21DD1C9A...` on both copies, `0 of 2 259`, reconcile 2 887), so **no gate is owed**; control not
> run, the unused tag is `base_next74`. Detail: `docs/PHASE1_CODE_LAYER.md` §61.
> **§5c.46 AP-HA (BATCH 51): A SIX-BIT INSERT AT SH = 0 - the batch where the two wrong folds
> are the CORRECT function, and where a lattice collision was fixed by changing the LATTICE.**
> `GXSetCurrentMtx` (retail **0x80618400**, `config/symbols.txt:14374` `size:0x20` = **32 B**, **8
> instructions**, `src/GXTev.c:1089`), the **first body in a NEW unit, `port/code/gx_tev.c`** (the 35th):
> `lwz r4, __GXData` / `lwz r0, 128(r4)` / `rlwimi r0, r3, 0, 26, 31` / `stw` / `lwz r0, 1532(r4)` /
> `oris r0, r0, 0x0400` / `stw` / `blr`, i.e. a **6-bit** insert at `__GXData+0x80` from the argument's
> LOW SIX BITS and value bit 26 OR'd into `__GXData+0x5FC`. NO frame, NO callee, NO branch, NO indirect
> site, ONE data reference (`__GXData`, placed since AP-EX) - `port_body_price` = **32 B / 8 / 0 / 0 / 1**
> (1 site, 1 distinct, 0 not placed), so nothing was placed and no `defsym` was added. `asm_diff` **8 = 8
> / 32 bytes, DIFFERENCES 1** and the one is the `.sda21` SPELLING (`__GXData` vs `376(r2)`); `cite_diff`
> **8 in range, 0 uncited**.
> **(GGGGGG) THE SLICE WAS DECIDED BY THE OPERAND COUNT, AND THE SAME TEST DEFERS THE SIBLING.** Both
> candidates were 32 B / 8 / 0 callees / 1 placed word, and **both have an `asm` body in the tree** (A:
> `src/GXTev.c:1089`; B: `src/GXTexture.c:1088` — the first draft of §60.1 claimed B had none, from a
> truncated search, and the correction is kept in the record). What decides it is the call sites: A is
> **35 sites, 35 of 35 `li r3, 0`, 0 loading f1..f3** and `GXSetCurrentMtx(u32 id)` takes ONE integer
> with a six-bit matrix index, so **the SDK reading is SUPPORTED** (unlike AP-GY); B is 45 sites, 43
> literal, **0 float loads, no r4/r5/r6 read** while
> `GXSetTexCoordScaleManually(coord, enable, ss, ts)` needs FOUR. **A landed; B is DEFERRED with its
> price, its call-site census and its unresolved name in §60.1** - not refused.
> **(HHHHHH) AT THE BOUNDARY WHERE THE DERIVATION DEGENERATES, AND THE ANSWER IS A REFUSAL STATED THREE
> WAYS.** `build/a26_third.py` derives the destination mask from MB/ME (`26..31` -> `0x3F`), the SOURCE
> mask by rotating it back by SH, and the shift from the two masks' lowest set bits: **`rotr(0x3F, 0) ==
> 0x3F`, shift 0**. Both AP-GY folds are written by moving the destination's bit numbers by SH, so **at
> SH = 0 they ARE the correct function**: the third reading ASSERTS the identity and measures 0 of 56
> lines, the census ASSERTS 28 of 28 blind (the reverse of AP-GZ's "cannot hide" - here they cannot be
> SEEN), and the mutation suite refuses them with a derived prediction of 0 of 28. What remains wrong at
> SH = 0 is the mask's EXTENT, so the width is witnessed from BOTH sides: 5-bit differs on **14 of 28**,
> 7-bit on **4 of 28**.
> **THE LATTICE IS 7 PATTERNS x 2 SEEDS x 2 SEEDS = 28 CELLS, exactly kind 72's ordinal count**, and the
> pattern axis is a REQUIRED witness: **all 35 call sites pass `li r3, 0`**, so the game never varies the
> field and the lattice is the only place it is non-zero - six single bits, plus `0x40` one place ABOVE
> the field. **AND THE CENSUS CAUGHT A REAL DESIGN DEFECT**: with the house seed `0xA5A5A5A5` it printed
> `CANNOT TELL drop1 FROM high: the same 2-row blindness set`; the fix was to the LATTICE (`s1`'s second
> value became **`0xA5A5A5A0`**, whose field is exactly `0x20` = pattern 5, so that cell is the insert's
> NO-OP coincidence), not to the check. **BLINDNESS 14 / 4 / 16 / 14 / 14 / 4; SIX MUTATIONS 14 / 24 /
> 12 / 14 / 14 / 24, all AGREE** with a DERIVED prediction, control 0. **THIRD READING 56 compared / 0
> mismatched, 28 of 28 cells.** `test_gx_current_mtx` (15 checks). **WHAT MOVED**: units 34 -> **35** (a
> NEW unit), checks 827 -> **842**, `port_code_check` **2048 / 0 over 73 kinds**, census PASS (28 of 28),
> proto **77 = 77 + 0**, closure **169 -> 168** bodies and **74 752 -> 74 720** PPC bytes (-32), native
> source list 38 -> 39. **(IIIII)**: `TLS_CASE_KINDS` 72 -> 73 moved the 29-row boundary from kinds 0..31
> to kinds **0..3** (`2 048 = 73*28 + 4`), and kinds 70/71 keep 28 rows. **UNMOVED AND SAID SO**: the link
> (**181 / CALLED 180 / RESOLVED 65 / NEWLY 17**), READY 165 / BLOCKED 15 ((OOOOO) a FIFTEENTH time),
> 989/989, host names PASS, 180 native stubs exit 0, `--entry`'s halt, `port_code_price` 181 = 180 + 1,
> and the data layer (no `defsym` added). **REFUSED**: the two folds as mutations (60.2), a fixture row
> for kind 72, a second body, a name change, and rewriting kinds 70/71 to share the new seed. **PLACED**:
> nothing. **NOT PLACED**: the 11 data words of `atn_Model_updateAnimation`, and the sibling body at
> 0x80617200 (deferred). **No runner byte moved** (binary `A305A6E7...`, manifests `21DD1C9A...` on both
> copies re-hashed, `0 of 2 259`, reconcile 2 887), so **no gate is owed**; control not run, the unused
> tag is `base_next74`. Detail: `docs/PHASE1_CODE_LAYER.md` §60.
> **§5c.46 AP-GZ (BATCH 50): THREE NEGATED FLOATS - the first body whose answer is a COMPUTED
> float, and the batch that MEASURED what `-a` means on this host.** `fn_806159A0` (retail
> **0x806159A0**, `size:0x1C` = **28 B**, **7 instructions**, `src/GXLight.c:260`), the **third body in
> `port/code/gx_light.c`**: `fneg f4, f1` / `fneg f1, f2` / `fneg f0, f3` / `stfs f4, 52(r3)` / `stfs
> f1, 56(r3)` / `stfs f0, 60(r3)` / `blr`, i.e. `obj+0x34 = -f1`, `+0x38 = -f2`, `+0x3C = -f3`. NO
> frame, NO callee, NO branch, NO load, NO indirect site, **NO data reference** (28 B / 7 / 0 / 0 / 0, so
> nothing was placed). `asm_diff` **7 = 7 / 28 bytes, DIFFERENCES 0** (a TRUE zero - no `.sda21` word
> in it, so AP-GY's spelling difference does not arise); `cite_diff` **7 in range, 0 uncited**.
> **(IIIIII) A COMPUTED FLOAT'S ANSWER IS A PROPERTY OF THE HOST EXPRESSION - AND AN EMPTY BLINDNESS
> SET IS A CLAIM.** `build/a25_neg.c` printed `-a` and `0.0f - a` for eight inputs BEFORE the case was
> written: `-a` is the sign flip for all of them (`+0.0` -> `80000000`, `-0.0` -> `00000000`, a qNaN
> payload 1 -> `FFC00001` with the payload kept, the smallest denormal, AND an sNaN -> `FF800001` still
> signalling), while `0.0f - a` answers `00000000` for `+0.0`, leaves a qNaN's sign alone and QUIETENS
> the sNaN - so the specials pattern is `(+0.0, qNaN(1), -0.0)` in that order, and **an sNaN is still
> not an admissible cell** (the oracle's `f64` round trip quietens it: (FFFFFF) re-measured). The sign
> error is invisible on **0 of 28 rows** (`arg ^ 0x80000000 != arg`, always), so the census ASSERTS the
> zero and the third reading asserts 28 of 28. **THE REGISTER SHUFFLE IS SCHEDULING**: the dataflow
> (`+0x34<-f1, +0x38<-f2, +0x3C<-f3`) is derived by `build/a25_third.py` from the registers, not from
> the instruction order, and asserted ascending. **THE LATTICE IS 5 PATTERNS x 2 SEEDS = 10 CELLS over
> the 28 ordinals kind 71 gets**, and the seed is the design point: `sd = 0` plants `0x80000000`, which
> IS the answer for a `+0.0` argument, so the all-zero row is the only one where a DROPPED store hides.
> **BLINDNESS 0 / 17 / 16 / 3 / 10 / 6; MUTATIONS 28 / 11 / 12 / 25 / 18 / 22, all AGREE** (M1 the
> negation dropped, M2 `0.0f - a`, M3 first two swapped, M4 second store dropped, M5 last two swapped,
> M6 the third store's magnitude). **THIRD READING 56 compared / 0 mismatched, 10 of 10 cells.**
> `test_gx_light_neg` (10 checks). **WHAT MOVED**: checks 817 -> **827**, `port_code_check` **2048 / 0
> over 72 kinds**, census PASS, proto **76 = 76 + 0**, closure **170 -> 169** bodies and **74 780 -> 74
> 752** PPC bytes (-28). **(IIIII)**: `TLS_CASE_KINDS` 71 -> 72 moved the 29-row boundary from kind 60
> to kind 32 - **MEASURED: kinds 0..31 carry 29 rows, 40 kinds carry 28** - while kind 70's six lines
> are UNCHANGED (a kind's census only moves when the boundary crosses it). **UNMOVED AND SAID SO**:
> units (**34**), the link (**181 / CALLED 180 / RESOLVED 65 / NEWLY 17**), READY 165 / BLOCKED 15
> ((OOOOO) a FOURTEENTH time), 989/989, host names PASS, 180 native stubs exit 0, `--entry`'s halt,
> `port_code_price` 181 = 180 + 1, and the data layer (0 data references). **REFUSED**: an sNaN cell, a
> "negation applied twice" mutation (the identity), a mutation for the `f4`/`f1`/`f0` REGISTER NAMES (a
> no-op), a fixture row for kind 71, a second body. **PLACED**: nothing. **No runner byte moved**
> (binary `A305A6E7...`, manifests `21DD1C9A...`, `0 of 2 259`, reconcile 2 887), so **no gate is
> owed**; control not run, the unused tag is `base_next74`. Detail: `docs/PHASE1_CODE_LAYER.md` §59.
> **§5c.46 AP-GY (BATCH 49): TWO GX STATE FIELDS IN ONE BODY - AND THIS BRIEF'S OWN FORMULA WAS
> THE TRAP.** `GXInitLightDistAttn` (retail **0x80615D20**, `size:0x24` = **36 B**, **9 instructions**,
> `src/GXLight.c:519`), the **second body in `port/code/gx_light.c`**: `lwz r4, __GXData` / `lwz r0,
> 596(r4)` / `rlwimi r0,r3,4,25,27` / `stw` / `lwz r0, 1532(r4)` / `oris 0x0100` / `ori 0x4` / `stw` /
> `blr`. NO frame, NO callee, NO branch, NO indirect site, **ONE** data reference (`__GXData`, placed
> since AP-EX). `asm_diff` **9 = 9 / 36 bytes with ONE difference**, and the one is a SPELLING
> (`__GXData` vs `376(r2)`, the same line AP-GN's landed body shows today); `cite_diff` **9 in range /
> 0 uncited**.
> **(HHHHHH) THE NEWEST TRAP, AND IT IS THE BRIEF'S OWN ERROR.** `rlwimi`'s mask is MSB-first, so
> `25..27` is value mask `0x70`, and a LEFT rotate by 4 fills value bits 6,5,4 from value bits 2,1,0 —
> **the source is the argument's LOW THREE BITS**, and the numbers ADD `SH` (destination `25..27` comes
> from source `29..31`), they do not subtract it. The brief (and AP-GX's commit message) wrote
> `(w & ~0x70) | ((r3 & 0x700) >> 4)` — a DIFFERENT FUNCTION — and the port's first version carried it;
> `port_code_check` printed differing rows and **M1 of the mutation suite IS that version: 20 of 28
> rows**. Three instruments agree with the definition: the ORACLE (`o_rotl32(sel,4) & 0x70`), the
> EMITTER (`tools/port_emit_pieces.py:1299`), and the retail's own callers — **71 `bl` sites, 67 with a
> literal, `li r3, 0` x24 and `li r3, 1` x43, NONE outside 0..7** (`build/a24_callers.py`,
> `build/a24_callers_r3.py`), where a field fed value bits 8..10 would need `0x100`/`0x200`/`0x400` at
> every site and could not tell 0 from 1. **(GGGGGG) DECIDED IN WRITING**: the two tables disagree only
> about the NAME, the body has **no FPR access at all** and **0 of 71** call sites load f1..f3, so the
> symbol stays `GXInitLightDistAttn` (the tree's vocabulary, as `runtime_clampDouble`) with the
> mechanism stated as the code does it; `port_code_proto` reads **24 `(void)` declarations, all INERT**.
> **THE LATTICE IS 7 ARGUMENT PATTERNS x 2 SEEDS AT `+0x254` x 2 SEEDS AT `+0x5FC` = 28 CELLS, exactly
> the 28 ordinals kind 70 gets**: each field bit alone, plus one pattern per wrong fold, plus the
> all-three word; both seed axes carry a NAMED coincidence (the field restored exactly, and the second
> word that already holds both OR'd bits), and each is the blind half of a DIFFERENT mutation.
> **SIX BLINDNESS SETS: 8 / 8 / 6 / 18 / 14 / 14 of 28; SIX MUTATIONS: 20 / 20 / 22 / 10 / 14 / 14, all
> AGREE** — complements stated by two instruments that share no code — and the census ASSERTS the two
> wrong folds miss DIFFERENT rows (`{0,6,7,13,14,20,21,27}` vs `{0,5,7,12,14,19,21,26}`).
> **THIRD READING `build/a24_third.py`: 56 compared / 0 mismatched, 28 of 28 cells**, which derives the
> DESTINATION mask from MB/ME, the **SOURCE mask by rotating it BACK by SH**, the shift from the two
> masks' lowest set bits, then asserts the source mask is `0x7` — the finding in executable form — and
> re-derives every compared word from the printed inputs. Kind 70's line is `pat= arg= s1= s2= w1= w2=
> l1= h1= l2= h2=` (ten fields, inputs first, the store EXTENT at BOTH displacements);
> `test_gx_light_dist` (15 checks) states the finding with exact words: `0x00000004` writes `0x40` and
> `0x00000100` writes **NOTHING** where the brief's fold would answer `0x10`. **WHAT MOVED**: checks 802
> -> **817**, `port_code_check` **2048 / 0 over 71 kinds**, census PASS (28 of 28 cells), proto **75 = 75
> + 0**, closure **171 -> 170** bodies and **74 816 -> 74 780** PPC bytes (-36). **(IIIII) AGAIN**:
> `TLS_CASE_KINDS` 70 -> 71 moved every kind's ordinal count 29 -> 28 with no hand edit, and the fixture
> table was re-emitted (**kind 70 is SKIPPED and says so**). **UNMOVED AND SAID SO**: units (**34**), the
> link (**181 / CALLED 180 / RESOLVED 65 / NEWLY 17** — the symbol was never in it), READY 165 /
> BLOCKED 15 ((OOOOO) a THIRTEENTH time), 989/989, host names PASS, 180 native stubs exit 0,
> `--entry`'s halt, `port_code_price` 181 = 180 + 1, and the data layer (1 site / 1 distinct / 0 not
> placed; **no `defsym` line added**). **REFUSED**: a `<<`-versus-`rotl` mutation (**for SH=4 and mask
> 0x70 they are the same function** — no observable), a store-ORDER mutation (no observable), a fixture
> row for kind 70, a second body in the batch, and a name CHANGE (the name is decided, not changed).
> **PLACED**: nothing. **No runner byte moved** (binary `A305A6E7...`, manifests `21DD1C9A...`, `0 of
> 2 259`, reconcile 2 887), so **no gate is owed**; control not run, the unused tag is `base_next74`.
> Detail: `docs/PHASE1_CODE_LAYER.md` §58.
> **§5c.46 AP-GX (BATCH 48): TWO LEVELS AT TWO DIFFERENT DISPLACEMENTS - and the ORDER is the
> trap.** `fn_80478198` (retail **0x80478198**, `size:0x20` = **32 B**, **8 instructions**,
> `src/game_event_cutscene_cam.c:846`), the **fifth body in `port/code/event_cutscene_cam.c`**:
> `lwz r3, 4(r3)` / `cmpwi r3, 0` / `beq` / **`lwz r3, 84(r3)`** / **`lwz r3, 44(r3)`** / `blr`, with
> `li r3, 0` on the null arm. **The second load's BASE is the first load's RESULT**, so the word at
> `payload+0x54` is a pointer and the answer is that object's `+0x2C` word. `asm_diff` **8 = 8 / 32
> bytes, DIFFERENCES 0**; `cite_diff` **8 in range, 0 uncited**. **THE FIRST DISPLACEMENT IS THE LARGER
> ONE** (0x54 at level 1, 0x2C at level 2), so a reader who assumes the payload's field is the small one
> derives the pair backwards - and the body's four errors are the four ways to get the pair wrong:
> `+0x54` at BOTH levels (answers the `d=` decoy), the pair SWAPPED (answers the INNER2 object), the
> second dereference DROPPED (answers the INNER pointer), and the guard ALWAYS TAKEN (answers 0).
> **THE BLINDNESS SETS: 15 / 13 / 13 / 17 of 29 rows**, and the mutation suite prints their
> COMPLEMENTS - **14 / 16 / 16 / 12** - with M5 (the handle field read at +0) sharing the guard's set
> because a 0 payload word fires the same guard. **THE SWAP DECOY MUST BE A VALID GUEST POINTER**:
> `payload+0x2C` holds the address of a second case object (`INNER2`), because the swap mutation
> DEREFERENCES it - a decoy of 0x11111111 would fault the probe and the mutation would be a harness
> failure rather than a measurement (AP-GU's refusal, arriving through the CASE). **SIX MUTATIONS: 14 /
> 16 / 16 / 12 / 12 / 16**, all agreeing with a DERIVED prediction. **THIRD READING
> `build/a23_third.py`: 58 compared / 0 mismatched, 16 of 16 cells**, deriving both displacements AND
> asserting D1 > D2 from the retail text. **(AAAAAA) APPLIED**: the unit now holds FIVE bodies, three
> of which share their first three instructions, so every anchor is the whole cited block
> `@0x80478198..@0x804781B4` - and the `count != 1` guard did NOT fire. **WHAT MOVED**: checks 793 ->
> **802** (+9), `port_code_check` **2048 / 0 over 70 kinds**, census PASS (16 of 16 cells), proto **74 =
> 74 + 0**, closure **172 -> 171** bodies and **74 848 -> 74 816** PPC bytes (-32). **(GGGGGG) A NEW
> TRAP, AND IT DECIDES THE NEXT SLICE: a name from one table is not the other table's name, and the
> CALL SITES are the evidence.** `config/symbols.txt:14297` calls `0x80615D20` `GXInitLightDistAttn`
> while `build/symbols.map` calls it `fn_80615D20`; the retail's `bl` at `0x805D8638` reaches it with
> `li r3, 0x1` immediately before, and **71 `bl` sites** pass a small integer with nothing in f1..f3 -
> while the SDK API of that name takes a light-object pointer and two floats. The body is a TWO-FIELD GX
> STATE SETTER (`rlwimi` on `__GXData+0x254`, `oris`/`ori` on `+0x5FC`); **the address is not in doubt,
> the NAME is**, and the batch that lands it must say which name it uses and why. **UNMOVED AND SAID
> SO**: units (**34** - a fifth body in an existing one), the link (**181 / CALLED 180 / RESOLVED 65 /
> NEWLY 17**), the data layer (**642**), READY 165 / BLOCKED 15 ((OOOOO) a TWELFTH time), 989/989, host
> names PASS, 180 native stubs exit 0, `--entry`'s halt, `port_code_price` 181 = 180 + 1. **REFUSED**: a
> non-pointer swap decoy, a `+0x54`-twice test without the decoy, a name change. **PLACED**: nothing.
> **No runner byte moved** (binary `A305A6E7...`, manifests `21DD1C9A...`, `0 of 2 259`, reconcile
> 2 887), so **no gate is owed**; control not run, the unused tag is `base_next74`. Detail:
> `docs/PHASE1_CODE_LAYER.md` §57.
> **§5c.46 AP-GW (BATCH 47): SIX STORES AND NO RETURN - the first kind whose answer is SIX
> WORDS, and the first body whose observable is a store EXTENT.** `fn_80615700` (retail **0x80615700**,
> `size:0x1C` = **28 B**, **7 instructions**, `src/GXLight.c:60`), now **`port/code/gx_light.c`** - a
> **NEW unit**, the 34th: six consecutive `stfs` into `obj+0x10`, `+0x14`, `+0x18`, `+0x1C`, `+0x20`,
> `+0x24` and a `blr`. **NO frame, NO callee, NO branch, NO load, NO indirect site, NO data reference** -
> 28 bytes and one field window, the cheapest slice left on the chain now that the `payload+96..+111`
> family is closed. The object is in `r3` and the six floats are `f1..f6`, so the canonical signature is
> `(void *obj, f32 a..f)` and the tree's `(void)` declarations in THREE units are inert: a FIFTH
> invertible `(void)` body, and it has **no call site anywhere outside an `asm` block**. `asm_diff` **7 =
> 7 / 28 bytes, DIFFERENCES 0**; `cite_diff` **7 cited / 0 uncited**.
> **THE ANSWER IS SIX WORDS**, a new shape for the layer: the report arm prints **fifteen fields** -
> `sd=`, the six arguments `a=..f=`, the six stored words `w0=..w5=` and the two boundary words
> `lo=`/`hi=` - inputs first, answers last. **THE TWO BOUNDARY WORDS ARE NOT DECORATION**: `stfs` is a
> four-byte store, so `obj+0x0C` and `obj+0x28` are simultaneously the store's EXTENT proof and its
> address proof, and `test_gx_light_attn` states it with an all-ones last argument (`+0x24` becomes
> `0xFFFFFFFF`, `+0x28` keeps its poison).
> **(FFFFFF) A NEW TRAP, AND IT IS ABOUT THE INSTRUMENT: the ORACLE is also an input domain.** `cpu.h`
> models the FPR file as `f64 fpr[32]` and every `stfs` model spells the store
> `bits_of_f32((f32)c->fpr[n])`, which is EXACT for `+0.0`, `-0.0`, `+INF`, `-INF`, a qNaN with a payload
> and the smallest denormal (all MEASURED) and **NOT exact for a SIGNALLING NaN** - x86's d2s
> conversion quietens it (`0x7F800001` -> `0x7FC00001`, measured before the case was written). **So an
> sNaN cannot be a case input**: the port copies bits, the model converts, and the row would compare
> THE MODEL'S CONVERSION with the body's store. The specials cell carries a **qNaN with payload 1** and
> the **smallest denormal** instead, and the trap applies to every future kind whose input is a float.
> **THE LATTICE IS FIVE ARGUMENT PATTERNS x TWO SEEDS = 10 CELLS over the 29 ordinals kind 68 gets**
> (`2 048 / 69`): `distinct` (blind to nothing), `specials` (the -0.0 separates bit-copy from
> arithmetic), `pairs equal`, `triples equal`, `all six zero` - each exists to be blind to ONE class of
> error - and the seed half is what witnesses a DROPPED store (`sd = 0` puts `0x5A5A5A5A` in all six
> slots, a word no argument produces; `sd = 1` puts ZERO everywhere, the coincidence row).
> **SIX MUTATIONS: 18 / 18 / 24 / 24 / 27 / 24**, every one agreeing with a DERIVED prediction: M1 the two
> TRIPLES swapped, M2 a0/a1 swapped, M3 the store's BYTE ORDER (a host `*(f32 *)` store), M4 the FIRST
> store dropped, M5 the LAST store dropped, M6 the first store at `+0x0C` (the EXTENT).
> **THE BLINDNESS SETS ARE ONE PREDICATE STATED TWICE** (VVVVV applied, not quoted): the census derives
> **5 / 5 / 11 / 11 / 5 / 2** blind rows from a restatement of the table, and the mutation suite derives
> the complements **24 / 24 / 18 / 18 / 24 / 27** as its predictions - two instruments that share no code.
> **THIRD READING `build/a22_third.py`: 58 compared / 0 mismatched, 10 of 10 cells**, which PARSES the
> retail stream and derives BOTH the six displacements AND the `f1..f6` mapping from it, then re-derives
> every word from the printed inputs; sensitivities **18 / 18 / 24 / 24 / 27 / 24 of 29 rows**, and the
> measured line counts are exactly twice the derived ones (both files).
> **WHAT MOVED**: units 33 -> **34**, checks 784 -> **793** (+9), `port_code_check` **2048 / 0 over 69
> kinds**, census PASS (10 of 10 cells), proto **73 = 73 + 0**, closure **173 -> 172** bodies and **74 876
> -> 74 848** PPC bytes (-28). **(IIIII) AGAIN, AND IT MOVED EVERY OLD KIND'S CENSUS**: `TLS_CASE_KINDS`
> 68 -> 69 moved every kind's ordinal count 30 -> 29 with NO hand edit (kinds 63..67 now print
> `{0: 17, ...}` where AP-GV printed `{0: 18, ...}`), and the fixture table was re-emitted with
> `--write-fixtures` because every fixture INDEX moved (PPPPP).
> **UNMOVED AND SAID SO**: the link (**181 / CALLED 180 / RESOLVED 65 / NEWLY 17**), the data layer
> (**642** - this body has no data reference at all), READY 165 / BLOCKED 15 ((OOOOO) an ELEVENTH time),
> 989/989, host names PASS, 180 native stubs exit 0, `--entry`'s halt, `port_code_price` 181 = 180 + 1.
> **REFUSED**: an sNaN cell (56.2), a name (the symbol map gives none: the six offsets match the GX
> light object's `a0,a1,a2,k0,k1,k2` slots and the neighbours carry SDK names, but that is an
> observation about the layout, not a name), a fixture row for kind 68 (fifteen named fields over a
> 24-byte window cannot fit `fixture.bits[16]`), and a second body in the same unit.
> **PLACED**: nothing. **No runner byte moved** (binary `A305A6E7...`, manifests `21DD1C9A...`, `0 of
> 2 259`, reconcile 2 887), so **no gate is owed**; control not run, the unused tag is `base_next74`.
> Detail: `docs/PHASE1_CODE_LAYER.md` §56.
> **§5c.46 AP-GV (BATCH 46): THE FAMILY CLOSES - two bodies in one batch, and four landed bodies
> answering four different words.** `fn_80477FDC` (retail **0x80477FDC**, 28 B, 7 instructions,
> `lwz r3, 96(r3)`) and `fn_80477FF8` (retail **0x80477FF8**, 28 B, 7 instructions, `lwz r3, 104(r3)`),
> both in `port/code/event_cutscene_cam.c`. **All four members of the `payload+96..+111` window are now
> native**, and this is the first batch in the layer to land TWO bodies as a pair. `asm_diff` **7 = 7 / 28
> bytes, DIFFERENCES 0 on EACH**; `cite_diff` **7 cited / 0 uncited on EACH**. **THE ADDRESS ORDER IS NOW
> PROVEN AT BOTH ENDS**: in address order the four read `+100`, `+108`, `+96`, `+104` - `fn_80477FDC` is
> the **lowest address reading the lowest offset** (the only member for which address and field order
> agree) and `fn_80477FC0` is the **highest address reading the second-highest offset**. A family laid
> out in field order would read 96/100/104/108; this one misses at both ends, which is why (DDDDDD) is a
> property of the RECORD and not a curiosity about one body: **the displacements are facts about the code
> and cannot be inferred from the layout.** `build/a21_third.py` parses all four streams, asserts the
> window and the non-monotone order, and derives each kind's displacement from its own text. **THE PAIR
> CLAIM IS NOW TESTABLE**: `test_cam_field_window_family` plants ONE object with four distinct words
> (`0xAAAA0001` / `0xBBBB0002` / `0xCCCC0003` / `0xDDDD0004`) and drives **all four landed bodies** -
> `fn_80477FDC` -> 0xAAAA0001 (+96), `fn_80477FA4` -> 0xBBBB0002 (+100), `fn_80477FF8` -> 0xCCCC0003
> (+104), `fn_80477FC0` -> 0xDDDD0004 (+108) - **four functions, one window, four different answers**,
> with a fifth check asserting they are PAIRWISE DISTINCT, which makes "the family is four functions and
> not one compiled four times" a measured statement; the test also carries the null row and the zero row.
> **TWELVE MUTATIONS (six per body): 14 / 14 / 14 / 12 / 12 / 16 on EACH**, every one agreeing with a
> COMPUTED prediction - M1/M2/M3 the three sibling displacements (so the two kinds cross-check each
> other's failure modes), M4 the guard always taken, M5 the handle read at `+0`, M6 the payload POINTER
> returned. **THIRD READING 60 compared each, 0 mismatched, 16 of 16 cells each**, sensitivity **28 / 28 /
> 28 / 24** each. **(EEEEEE) WAS APPLIED, NOT RE-DISCOVERED**: the kinds 66/67 census block was written
> ABOVE `print('SHAPE CENSUS: ...')` from the start and the output order confirms it. **WHAT MOVED**:
> checks 776 -> **784**, `port_code_check` **2048 / 0 over 68 kinds**, census PASS (16 of 16 cells for
> each of kinds 66 and 67, 14 separating rows of 30 for both), proto **72 = 72 + 0**, closure **175 ->
> 173** bodies and **74 932 -> 74 876** PPC bytes. **UNMOVED AND SAID SO**: units (**33**), the link
> (**181 / CALLED 180 / NEWLY 17**), the data layer (**642**), READY 165 / BLOCKED 15 ((OOOOO) a TENTH
> time), 989/989, host names PASS, 180 native stubs exit 0, `--entry`'s halt, `port_code_price` 181 =
> 180 + 1. **REFUSED**: a THIRTEENTH kind driving all four bodies at once (the report compares ONE return
> word, so that claim belongs in the test - and it makes it), rewriting the LANDED kinds 64/65 to use the
> new parameterised helper (churn is not proof), and a name. **PLACED**: nothing. **No runner byte moved**
> (binary `A305A6E7...`, manifests `21DD1C9A...`, `0 of 2 259`, reconcile 2 887), so **no gate is owed**;
> control not run, the unused tag is `base_next74`. Detail: `docs/PHASE1_CODE_LAYER.md` §55.
> **§5c.46 AP-GU (BATCH 45): THE FAMILY'S SECOND BODY - one immediate, and the case BLOCK is
> shared while the KINDS are not.** `fn_80477FC0`, retail **0x80477FC0**, `size:0x1C` = **28 B**, 7
> instructions, in `port/code/event_cutscene_cam.c` beside AP-GT's body: the same handle head,
> `lwz r3, 108(r3)` where its sibling has `100`. `asm_diff` **7 = 7 / 28 bytes, DIFFERENCES 0**;
> `cite_diff` **7 cited / 0 uncited** (14 distinct in the file). **THE CASE BLOCK IS SHARED AND THE KINDS
> ARE NOT** - the four bodies read four words 4 bytes apart in ONE object, so `tls_case_cam2_at(index,
> off)` says what to plant at a given offset and kind 65 puts the `v` axis at `+108` where kind 64 puts it
> at `+100`; the report is kind 64's five fields with `v=` naming the word the body must return. **That is
> NOT the shared kind AP-GS refused**: the refusal was one KIND comparing four answers in one line, while
> here each body keeps its own kind, cells, answer and rule - the OBJECT and the PRINTING are what is
> shared. **(EEEEEE) A CHECK THAT RUNS AFTER THE VERDICT DOES NOT VOTE.** The kind-65 census block was
> first inserted **after** `print('SHAPE CENSUS: ...')`, and the run printed `SHAPE CENSUS: PASS` and THEN
> `kind 65 (v, nb, nul) cell census: 16 of 16`. Nothing was wrong with the numbers and the run was green -
> what was wrong is that a kind-65 FAILURE would have been printed after `return 0 if ok else 1` had
> already decided. **The tell was the ORDER OF THE OUTPUT, not any number**, and the fix was to move the
> block above the print; the layer's habit of appending a new kind's block at the END of a function is
> exactly the shape that breaks it - **after every such insertion, read the output order, not only the
> verdict**. **(DDDDDD) AGAIN, WITH A SHARPER EDGE: the most dangerous wrong value in a family is the
> SIBLING THAT WAS JUST LANDED.** M2 is `+100` - the body AP-GT landed one batch earlier - because a
> transcription does not usually INVENT a number, it carries the one already in the author's head. It
> measures **14 of 31**, and `test_cam_field_window_hi`'s PAIR check makes it visible in the code layer:
> **one planted window, both landed bodies, two different answers - 0x22222222 at `+100` and 0x44444444 at
> `+108`.** **SIX MUTATIONS: 14 / 14 / 14 / 12 / 12 / 16**, every one agreeing with a COMPUTED prediction.
> **THIRD READING 62 compared / 0 mismatched, 16 of 16 cells**, deriving THIS body's displacement from its
> own text and the family's other three from theirs; sensitivity **28 / 28 / 28 / 24 of 62**. **WHAT
> MOVED**: checks 768 -> **776**, `port_code_check` **2048 / 0 over 66 kinds**, census PASS (16 of 16
> cells, 14 separating rows of 31), proto **70 = 70 + 0**, closure **176 -> 175** bodies and **74 960 ->
> 74 932** PPC bytes. **UNMOVED AND SAID SO**: units (**33**), the link (**181 / CALLED 180 / NEWLY 17**),
> the data layer (**642**), READY 165 / BLOCKED 15 ((OOOOO) a NINTH time), 989/989, host names PASS, 180
> native stubs exit 0, `--entry`'s halt, `port_code_price` 181 = 180 + 1. **REFUSED**: one kind for the
> family, a mutation for the guard DROPPED, and a name. **PLACED**: nothing. **No runner byte moved**
> (binary `A305A6E7...`, manifests `21DD1C9A...`, `0 of 2 259`, reconcile 2 887), so **no gate is owed**;
> control not run, the unused tag is `base_next74`. Detail: `docs/PHASE1_CODE_LAYER.md` §54.
> **§5c.46 AP-GT (BATCH 44): A FAMILY OF FOUR EQUAL-SIZE NEIGHBOURS - the offsets are the only
> difference, and the ADDRESS order is not the FIELD order.** `fn_80477FA4`, retail **0x80477FA4**,
> `size:0x1C` = **28 B**, 7 instructions, `src/game_event_cutscene_cam.c:666`, now
> **`port/code/event_cutscene_cam.c`** (a NEW unit): `lwz r3,4(r3)` / `cmpwi r3,0` / `beq` /
> **`lwz r3,100(r3)`** / `blr`, with `li r3,0` on the null arm - `handle->payload ? payload[25] : 0`. No
> frame, no callee, no data. `asm_diff` **7 = 7 / 28 bytes, DIFFERENCES 0**; `cite_diff` **7 cited / 0
> uncited**. **(DDDDDD) A FAMILY OF EQUAL-SIZE NEIGHBOURS SUPPLIES THE MUTANTS AND THE OFFSETS - AND ITS
> ADDRESS ORDER IS NOT ITS FIELD ORDER**: the four bodies at `0x80477FA4`, `0x80477FC0`, `0x80477FDC` and
> `0x80477FF8` are **exactly `0x1C` apart** and their streams are IDENTICAL except for the immediate on
> the fourth - **`+100`, `+108`, `+96`, `+104`**, a 4-byte stride (96/100/104/108) in an ADDRESS order
> that is **neither ascending nor cyclic**. A reader who takes a body's position in the unit as its field
> index derives the wrong displacement for at least one of the four, and no rule of thumb fixes it: **the
> displacement is what the retail prints and nothing else.** `build/a19_third.py` parses all four streams
> and asserts the stride AND the non-monotone order before it compares a line. **And the family hands the
> mutation suite its mutants**: three of the six (M1/M2/M3) are not inventions, they are the three sibling
> bodies' instructions VERBATIM - if a transcription carried the wrong displacement it would BE one of the
> other three functions. **One concentration is stated rather than hidden**: M4 (guard always taken) and M5
> (the handle read at `+0`, whose word the case plants as 0) **both measure 12**, because both answer 0 on
> every row. **(BBBBBB) A THIRD TIME, IN A THIRD PLACE: a wrong displacement answers the NULL ARM's 0.**
> The `nb` axis plants either three DISTINCT non-zero words at `+96`/`+104`/`+108` or **three ZEROS**, and
> at `nb = 1` a sibling's displacement answers 0 - exactly the null arm's answer - so the only witness
> there is `v` itself; same shape as AP-GQ (idempotent OR) and AP-GS (byte arm vs null arm), and the
> census states it in the harness's currency: **`kind 64 rows on which a WRONG DISPLACEMENT is visible: 14
> of 31 - the other 17 are null rows and zero-word rows`**, exactly the 14 that M1/M2/M3 measure. **SIX
> MUTATIONS: 14 / 14 / 14 / 12 / 12 / 16**, every one agreeing with a COMPUTED prediction (M1/M2/M3 the
> displacement as `+96`/`+104`/`+108`; M4 the guard always taken; M5 the handle read at `+0`; M6 the field
> load dropped so the payload POINTER is returned = 16, every non-null row). **THIRD READING 62 compared /
> 0 mismatched, 16 of 16 cells**, sensitivity **28 / 28 / 28 / 24 of 62** = 14/14/14/12 halved into cases.
> **And `TLS_CASE_KINDS` 64 -> 65 moved every kind's ordinal count from 32 to 31 with NO hand edit** -
> kind 63's census duly shifted (`20 of 32` -> `19 of 31`) because every formula and every `a1x` tool reads
> the constant; (IIIII) collected a SECOND time in two batches. **WHAT MOVED**: units 32 -> **33** (a NEW
> unit), checks 761 -> **768**, `port_code_check` **2048 / 0 over 65 kinds**, census PASS (16 of 16 cells),
> proto **69 = 69 + 0**, closure **177 -> 176** bodies and **74 988 -> 74 960** PPC bytes. **UNMOVED AND
> SAID SO**: the link (**181 / CALLED 180 / NEWLY 17**), the data layer (**642**), READY 165 / BLOCKED 15
> ((OOOOO) an EIGHTH time), 989/989, host names PASS, 180 native stubs exit 0, `--entry`'s halt,
> `port_code_price` 181 = 180 + 1. **REFUSED**: ONE KIND FOR ALL FOUR BODIES (the obvious economy and the
> wrong one - they differ in exactly the field the case compares), a mutation for the guard DROPPED (null
> dereference faults the probe), and a name. **PLACED**: nothing. **No runner byte moved** (binary
> `A305A6E7...`, manifests `21DD1C9A...`, `0 of 2 259`, reconcile 2 887), so **no gate is owed**; control
> not run, the unused tag is `base_next74`. Detail: `docs/PHASE1_CODE_LAYER.md` §53.
> **§5c.46 AP-GS (BATCH 43): A CITATION SHIFT IN THE LoadHandle FAMILY - ONE statement changes,
> and it changes TWICE.** `atn_LoadHandle_getStatus`, retail **0x80473EFC**, `size:0x1C` = **28 B**, 7
> instructions, `src/game_boss_cocoon_shockwave.c:413`, now in **`port/code/cocoon_shockwave.c`** beside
> the three members AP-FB/AP-FF landed: `lwz r3,4(r3)` / `cmpwi r3,0` / `beq` / **`lbz r3,4(r3)`** /
> `blr`, with `li r3,0` on the null arm. No frame, no callee, no data. `asm_diff` **7 = 7 / 28 bytes,
> DIFFERENCES 0**; `cite_diff` **7 cited / 0 uncited** - **after a first run of 0 cited / 7 UNCITED**.
> **THE SIBLING IS TWENTY-EIGHT BYTES ABOVE (0x80473F18, `atn_LoadHandle_getName`) AND THE TWO SHARE
> THEIR FIRST FOUR INSTRUCTIONS**: exactly ONE statement differs and it differs in TWO ways at once -
> `addi r3,r3,6` (a POINTER six bytes in) becomes `lbz r3,4(r3)` (a BYTE four bytes in), so the offset
> AND the width change together. **(CCCCCC) THE SAME DISPLACEMENT AT TWO DEREFERENCE LEVELS**:
> `lwz r3,4(r3)` and `lbz r3,4(r3)` are the same offset with a different register VALUE, and a
> transcription that dropped the second dereference reads byte 4 of the HANDLE - the payload pointer's
> TOP byte, `0x81`, non-zero and therefore indistinguishable from a plausible status. M2 measures
> **16 of 32** and the case prints that byte as `hb=`, so the trap is a compared field. **And `lbz` TAKES
> THE MOST SIGNIFICANT BYTE**, so a case must plant the status as **`st << 24`**; storing the small word
> puts the byte at `+7` and **the comparison would still read `differing: 0`** because both readings
> would be reading the same wrong byte - AP-FF's trap (d) reaching the case generator, which is why
> `pw=` is printed and both the census and the third reading check the PLANTING. **(BBBBBB) A NULL CHECK
> AND A BYTE LOAD CAN RETURN THE SAME 0, and the row that fixes one error breaks the other**: the null
> arm returns 0 and the byte arm returns 0 whenever the status is 0, so the guard is untestable there,
> while a WIDENED load is invisible whenever the low 24 bits are 0 - the two errors need different rows,
> and the `(byte 0, low 0)` row is in the table anyway because it is the only one on which NOTHING is
> observable. The census now prints the two sets separately: **`20 of 32 rows answer 0 - 16 NULL rows,
> where the GUARD is what makes the answer 0, and 4 non-null rows whose byte is 0, where an
> unconditional "return 0" is invisible`**; the first version called all twenty a coincidence and
> mis-described the sixteen. **(AAAAAA) FIRED TWICE IN THIS BATCH, IN TWO SHAPES**: a whole LINE shared
> by two bodies (the guard line `if (r3 == 0u)` is identical in `getName`, so M3's anchor matched twice
> and the run printed SKIPPED - the fix is a two-line anchor) and **the anchor going STALE when the body
> gained its citations** (`cite_diff` read 0 cited / 7 uncited, adding the `@0x` addresses changed three
> of the six anchors, and the next run skipped ALL SIX). **An anchor is part of the transcription**, and
> the `count(old) != 1` guard turned both into a printed SKIPPED rather than a silently unmeasured
> mutation - it fired twice in one batch and each time the alternative was a suite printing `6 of 6`
> without measuring six of anything. **AND ONE INSTRUMENT CAUGHT WHAT THE OTHER FOUR COULD NOT**:
> `cite_diff` read 0 cited / 7 uncited while `asm_diff`, the 2 048-case comparison, the census and the
> third reading were all green - (OOOOO) INSIDE a single body: the instruments partition the evidence.
> **SIX MUTATIONS: 14 / 16 / 12 / 14 / 14 / 12**, every one agreeing with a COMPUTED prediction (M1 the
> load widened to `lwz` = 14; M2 the second dereference dropped = 16, every non-null row; M3 the guard
> always taken = 12, invisible on the `st = 0` rows; M4 the payload displacement as `+6`, the sibling's
> offset, = 14; M5 as `+5` = 14; M6 the handle displacement as `+0` = 12). **THIRD READING 64 compared /
> 0 mismatched, 16 of 16 cells**, deriving both displacements and the `lbz` width from the text and
> comparing the sibling; sensitivity **28 / 32 / 24 / 28 / 28 of 64**, the first three being M1, M2 and
> M3 halved into cases. **WHAT MOVED**: checks 751 -> **761**, `port_code_check` **2048 / 0 over 64
> kinds**, census PASS (16 of 16 cells, answer census {0:20, 1:4, 0x7F:4, 0xFF:4}), proto **68 = 68 + 0**
> with **9 inert** `(void)` declarations and **RETURN-TYPE 0**, closure **178 -> 177** bodies and
> **75 016 -> 74 988** PPC bytes (this body IS on the chain, unlike AP-GR's). **UNMOVED AND SAID SO**:
> units (**32**), the link (**181 / CALLED 180 / NEWLY 17**), the data layer (**642**), READY 165 /
> BLOCKED 15 ((OOOOO) a SEVENTH time), 989/989, host names PASS, 180 native stubs exit 0, `--entry`'s
> halt, `port_code_price` 181 = 180 + 1. **REFUSED**: a mutation for the guard DROPPED (it dereferences a
> null guest pointer and faults the probe), a shared kind with `getName`, and a name of our own (the map
> ALREADY carries `atn_LoadHandle_getStatus` - the first batch in three where the name did not have to be
> derived). **PLACED**: nothing. **No runner byte moved** (binary `A305A6E7...`, manifests
> `21DD1C9A...`, `0 of 2 259`, reconcile 2 887), so **no gate is owed**; control not run, the unused tag
> is `base_next74`. Detail: `docs/PHASE1_CODE_LAYER.md` §52.
> **§5c.46 AP-GR (BATCH 42): THE PAIR, COMPLETE - and a size I got wrong, and two siblings that
> break a text-keyed mutation.** `fn_806163E0`, retail **0x806163E0**, `size:0x14` = **20 B**, 5
> instructions, `src/GXTexture.c:84`, now in **`port/code/gx_texture.c`** beside its sister: `lwz r0,8(r3)`
> / `extrwi r3,r0,10,12` / `addi r0,r3,1` / `rlwinm r3,r0,0,16,31` / `blr` -
> `((*(u32 *)(obj + 8) >> 10) & 0x3FF) + 1`. NO frame, NO callee, NO branch, NO data reference, so the
> data layer stays **642 = 397+242+3**. `asm_diff` **5 = 5 / 20 bytes, DIFFERENCES 0**; `cite_diff` 5
> cited / 0 uncited. **(ZZZZZ) THE SIZE OF A BODY IS NOT THE LENGTH OF A DUMP**: AP-GQ's record called
> this body **28 B** in three documents; it is **20 B** (`size:0x14`, `[0x806163E0, 0x806163F4)`, and the
> two `.long 0` words after it are PADDING). The error came from `port_retail.py 0x806163E0 28` - **a size
> I chose, not one the tool measured** - and a dump is a WINDOW. **(AAAAAA) WHEN TWO BODIES SHARE A
> STATEMENT SEQUENCE, A TEXT-KEYED MUTATION MUST BE KEYED ON THE CITATION**: three of the two bodies'
> statements have the SAME text, so an anchor on `r3 = r0 & 0x0000FFFFu;` matches twice and the mutation
> script's `count(old) != 1` guard prints SKIPPED - **the mutation is silently never measured**. Every
> anchor carries its `@0x806163Ex` citation, unique because a body's words are at distinct addresses:
> **the citation is the only per-body identifier a transcription has.** **THE PAIR IS NOW A PROPERTY OF
> TWO LANDED BODIES, AND THIS BATCH WAS CHOSEN BY THE PARTITION, NOT BY THE CHAIN**: `port_chain.py`
> reads **178 bodies / 75 016 PPC bytes BEFORE AND AFTER**, because this body is not a callee of
> `atn_Model_updateAnimation` at all - it is the SIBLING of a callee (eighteen `asm` call sites
> elsewhere). `build/a17_third.py` re-derives both masks from the two retail texts and re-asserts the
> partition (`this body 10..19, its sister 0..9`). **The cost is measured**: the census prints `kind 62
> rows on which BOTH ten-bit fields give the same answer: 13 of 32` - a wrong-half body is invisible
> there, so 19 of 32 ordinals separate the pair. **And `TLS_CASE_KINDS` 62 -> 63 moved every kind's
> ordinal count from 33 to 32 and NOTHING needed a hand edit**, because the formulas and both `a1x` tools
> read the constant - (IIIII) paid for once and collected here. **SIX MUTATIONS: 21 / 24 / 32 / 13 / 0 /
> 29**, every one agreeing with a COMPUTED prediction: M1 `rlwinm`'s SH taken as a SHIFT (`w >> 22`) =
> 21 - **the rotation trap**, since SH = 22 is a ROTATE amount; M2 the mask read the other way round =
> 24; M3 the `addi` dropped = 32; M4 the final clamp at ten bits = 13 = the carry rows; **M5 the clamp
> DELETED = 0**, the DEAD instruction, now proven **PER BODY** (the sister's proof does not carry over);
> M6 the load moved to `+0xC` = 29. **THIRD READING 64 compared / 0 mismatched, 12 of 12 cells**,
> sensitivity **42 / 48 / 26 / 64 / 64 of 64** - the first, second and third are M1, M2 and M4 halved
> into cases. **ONE INSTRUMENT DEFECT CAUGHT HERE**: the first "direction" sensitivity modelled
> `answer(fw, sh=10)`, a ROTATE by 10 - a DIFFERENT wrong body from the shift a hand writes. A model of a
> mnemonic can mis-model the mnemonic it is checking, which is (YYYYY) inside the instrument. **WHAT
> MOVED**: checks 740 -> **751**, `port_code_check` **2048 / 0 over 63 kinds**, census PASS with kind
> 62's 12 of 12 cells and its new pair-coincidence line, proto **67 = 67 + 0** with **9 inert** `(void)`
> declarations and **RETURN-TYPE 0**. **UNMOVED AND SAID SO**: units (**32** - a body in an existing
> unit), the closure (**178 / 75 016**), the link (**181 / CALLED 180 / NEWLY 17**), the data layer
> (**642**), READY 165 / BLOCKED 15 ((OOOOO) a SIXTH time), 989/989, host names PASS, 180 native stubs
> exit 0, `--entry`'s halt, `port_code_price` 181 = 180 + 1. **REFUSED**: one kind for both bodies (they
> have different splits and the census prints the 13 rows a shared kind could not separate), a name for
> either body, a poison axis, a mutation for `extrwi`/`clrlwi` themselves. **PLACED**: nothing. **No
> runner byte moved** (binary `A305A6E7...`, manifests `21DD1C9A...`, `0 of 2 259`, reconcile 2 887), so
> **no gate is owed**; control not run, the unused tag is `base_next74`. Detail:
> `docs/PHASE1_CODE_LAYER.md` §51.
> **§5c.46 AP-GQ (BATCH 41): A TWENTY-BYTE GETTER, THE PAIR IT IS HALF OF, AND AN INSTRUCTION
> THAT IS PROVABLY DEAD.** `fn_806163C0`, retail **0x806163C0**, `size:0x14` = 20 B, 5 instructions,
> `src/GXTexture.c:74`, now **`port/code/gx_texture.c`**: `lwz r0,8(r3)` / `rlwinm r3,r0,0,22,31` /
> `addi r0,r3,1` / `rlwinm r3,r0,0,16,31` / `blr` - `((*(u32 *)(obj + 8) & 0x3FF) + 1) & 0xFFFF`. NO
> frame, NO callee, NO branch, **NO data reference at all**, so unlike every batch since AP-GM there is
> NOTHING TO PLACE and the data layer stays **642 = 397+242+3**. **`asm_diff` reads `DIFFERENCES: 0`** -
> a ZERO it shares with `__init_user` (AP-GE) and AP-FY's 259-instruction root, but here it comes from the instrument EXPANDING a mnemonic by its definition; `cite_diff` 5 cited / 0 uncited. **THE PAIR IS THE IDENTITY
> AND NEITHER BODY CAN SHOW IT ALONE**: the sister `fn_806163E0` (retail 0x806163E0, 28 B) is the same
> five instructions with `rlwinm r3,r0,22,22,31`, i.e. `((w >> 10) & 0x3FF) + 1` - so the word at `+8`
> holds **two TEN-BIT fields, each returned as field + 1**, and `build/a16_third.py` reads BOTH retail
> streams, builds both masks from MB/ME bit by bit, maps each destination bit back through the rotate
> (`ROL(x,SH)`'s bit `i` is `x`'s bit `i - SH` - a MINUS, and the first version had a plus and reported
> the pair as OVERLAPPING) and prints the partition: **source bits 0..9 and 10..19, disjoint; the
> DESTINATION masks are the same 0x3FF and the two rotl amounts (0 and 22) are what separates them.**
> **(XXXXX) A MUTATION THAT READS 0 BECAUSE THE STATEMENT IS DEAD IS NOT A BLIND CASE - THE DISTINCTION
> IS A RANGE PROOF**: `x & 0x3FF` is in [0,0x3FF], so `+1` is in [1,0x400] and the final `& 0xFFFF` can
> never clear a bit - **M4 deletes it and reads differing 0, and the 0 is CORRECT**, proven exhaustively
> over all **1 024** reachable values in three places (`test_texture_extent`, `a16_third.range_proof`,
> `a16_mutations`). **And the same instruction at TEN bits is decisive**: M3 measures **13 of 33**, which
> is exactly the census's carry rows (13 of 33) and the third reading's ten-bit sensitivity (26 of 66).
> **(YYYYY) THE INSTRUMENT EXPANDS A MNEMONIC BY ITS DEFINITION WHILE A PERSON READS IT BY ITS NAME**:
> `clrlwi r3, r0, 22` = `rlwinm r3, r0, 0, 22, 31` KEEPS ten bits because the immediate counts the bits
> CLEARED at the MSB end; read the other way it is `0xFFFFFC00`, the exact complement, and M1 measures
> **24 of 33**. `asm_diff` is immune because it expands `clrlwi`/`extrwi` by their ISA rules - which is
> why the batch with ZERO disassembly differences is also the one whose mnemonic carries a direction.
> **A GETTER'S COMPARED WORD IS THE RETURN**, so the payload is `f= g= sel=` plus the return, and the
> second axis had to be made OBSERVABLE (`sel` picks which of two objects is passed; the other's word is
> `f ^ 0x3FF`, the field's complement, so the two answer differently on every row). **The first version
> planted the words by OBJECT rather than by `sel`, so `f=` named the wrong object's word on the
> `sel = 1` rows - and the comparison read `differing: 0` BOTH BEFORE AND AFTER**, because both sides got
> the same pointer; the **answer census** in `a6_shape.py` caught it on **15 of 33 rows** by recomputing
> the answer from the PRINTED word. **SIX MUTATIONS: 24 / 33 / 13 / 0 / 19 / 33**, every one agreeing
> with a COMPUTED prediction; **THIRD READING 66 compared / 0 mismatched, 12 of 12 cells**, sensitivity
> **48 / 26 / 38 / 66 / 66 of 66**. **WHAT MOVED**: units 31 -> **32**, checks 728 -> **740**,
> `port_code_check` **2048 / 0 over 62 kinds**, census PASS (12 of 12 cells, answer census {1:14, 2:3,
> 0x3FF:3, 0x400:13}), proto **66 = 66 + 0** with **10 inert** `(void)` declarations and **RETURN-TYPE
> 0**, closure **179 -> 178** bodies and **75 036 -> 75 016** PPC bytes. **UNMOVED AND SAID SO**: the link
> (**181 / CALLED 180 / RESOLVED 65 / NEWLY 17**), the data layer (**642**), READY 165 / BLOCKED 15
> ((OOOOO) a FIFTH time - all eighteen call sites are inside `asm` blocks), 989/989, host names PASS, 180
> native stubs exit 0, `--entry`'s halt, `port_code_price` 181 = 180 + 1. **REFUSED**: a name for either
> body, a kind for the sister, a poison axis, a `clrlwi` mutation. **PLACED**: nothing. **No runner byte
> moved** (binary `A305A6E7...`, manifests `21DD1C9A...`, `0 of 2 259`, reconcile 2 887), so **no gate is
> owed**; control not run, the unused tag is `base_next74`. Detail: `docs/PHASE1_CODE_LAYER.md` §50.

> **§5c.46 AP-GP (BATCH 40): THE PENDING-BIT QUEUE, FROM THE OTHER SIDE - a 32-byte
> change-detecting enqueue lands, the data census moves 641 -> 642, and the CONSUMER that says what its
> bit means is in the tree.** `fn_80607120`, retail **0x80607120**, `size:0x20` = 32 B, 8 instructions,
> `src/vi.c:3126`, now **`port/code/vi.c`**: `lwz r0,-22556(r13)` / `cmpw r0,r3` / `beqlr` /
> `lwz r0,-22568(r13)` / `stw r3,-22556(r13)` / `ori r0,r0,0x0010` / `stw r0,-22568(r13)` / `blr`.
> Change-detect on the latch **`lbl_8087FEA4`**, then OR 0x10 into the pending-bit word
> **`lbl_8087FE98`**; if the mode is unchanged the body reads and writes NOTHING. `asm_diff` **8 = 8 / 32
> bytes, 5 differences and ALL FIVE ARE THE INSTRUMENT'S** (four `.sda21` symbol-vs-displacement
> spellings plus `beqlr` for the `bclr 12,2` its BRANCH table has no entry for); `cite_diff` **8 cited /
> 0 uncited**. **THE PAYLOAD `v= hit= fs= ls= f= l= m0= m1= nb=`**: `l=` is structurally `v` on EVERY
> row, so the latch can only witness a DROPPED STORE and the guard's only witness is `f=` - and the
> three poisons at `0x8087FE9C`/`0x8087FEA0`/`0x8087FEA8` prove both the store extent and the defsym
> placement. **(VVVVV) THE ROWS AN INVARIANT MUST EXCUSE ARE THE ROWS A MUTATION CANNOT SEE - ONE
> PREDICATE, WRITTEN ONCE**: `(f == fs) == (hit == 1 or (fs & 0x10) != 0)` is both the census invariant
> and the blindness set of "store 0x10 instead of OR", and the census now PRINTS both numbers
> (OR-vs-STORE discriminating rows 13 of 33; guard-dropped 12 of 33). **(WWWWW) A FLAG WORD IS A QUEUE
> UNTIL A CONSUMER PROVES OTHERWISE**: the first seed set `{0, 0x10}` distinguished an OR from a STORE
> on NO row; reading the field's other writers - `fn_80607230` ORs 0x80, `fn_80607290` ORs 0x02/0x04/0x40
> - found that **`VIConfigure` DRAINS the word highest-bit-first** (`cntlzw`/`subfic 0x1f`/`slw`/`andc`,
> eight arms) and that **the 0x10 arm calls `fn_80607100`, the body that READS `lbl_8087FEA4`** and
> strides a 0x22 table by it. **The two words are a MESSAGE PAIR** - bit = "the mode changed", word =
> "to this" - which is why `ori` and not `stw`, and why the realistic seed is **`0x00000086`**
> (`0x80|0x04|0x02`) which must come out `0x00000096`. **SIX MUTATIONS: 8 / 17 / 10 / 12 / 17 / 17**,
> every one agreeing with a **COMPUTED** prediction (the mutation script simulates the lattice, it does
> not restate the numbers); **THIRD READING 66 compared / 0 mismatched, 32 of 32 cells**, and it parses
> the retail text itself, re-derives `_SDA_BASE_` from `orig/main.dol` and resolves both displacements
> through `build/symbols.map` - sensitivity **16 / 24 / 20 of 66**, i.e. exactly 8 / 12 / 10 cases.
> **WHAT MOVED**: units 30 -> **31**, checks 715 -> **728**, `port_code_check` **2048 / 0 over 61
> kinds**, census PASS (32 of 32 cells), proto **65 = 65 + 0** with **2 inert** `(void)` declarations and
> **RETURN-TYPE 0**, data layer **641 = 396+242+3 -> 642 = 397+242+3**, `port_body_price` **1 -> 0
> unplaced** on this body, closure **180 -> 179** bodies and **75 068 -> 75 036** PPC bytes. **THE LINK
> MOVED AND MOVED BACK**: the first link after `vi.c` read **182 distinct / NEWLY 18** naming
> `lbl_8087FEA4` - the batch's own symbol, introduced by its own reader - and after placement it reads
> **181 / CALLED 180 / NEWLY 17**, UNMOVED from the handover. **PLACED**: `lbl_8087FEA4` (the one data
> move; `lbl_8087FE98` has been in the layer since AP-EX and is only NAMED now). **REFUSED**: a name for
> the body, a `cmpw`/`cmplw` mutation (no observable - only BI 2 is consumed), and a case that leaves the
> real image words planted (the test saves and restores all FIVE it touches). **No runner byte moved**
> (binary `A305A6E7...`, manifests `21DD1C9A...`, `0 of 2 259`, reconcile 2 887), so **no gate is
> owed**; control not run, the unused tag is `base_next74`. Detail: `docs/PHASE1_CODE_LAYER.md` §49.

> **§5c.46 AP-GO (BATCH 39): A 24-BYTE SETTER WITH A GLOBAL DEFAULT - and the
> STORE-BEFORE-TEST ordering that no ordinary object can see.** `fn_800BDB40`, retail **0x800BDB40**,
> `size:0x18` = 24 B, `src/game_model.c:217`, now **`port/code/game_model.c`**: `cmpwi r4,0` /
> `stw r4,0x2FC(r3)` / `bnelr` / `lwz r0,lbl_8087EFB8` / `stw r0,0x2FC(r3)` / `blr`. **THE FIELD IS
> WRITTEN BEFORE THE TEST** and `cmpwi` reads the REGISTER, so `store; if (v) return; load; store` and
> `field = v ? v : global` write the SAME word on every object the game passes - they differ on exactly
> one input class, **an object whose field ALIASES the global** (`self = 0x8087EFB8 - 0x2FC`), where the
> first store ZEROES the word the default then reads. **The case carries that aliasing as a THIRD
> AXIS.** **(TTTTT) A MUTATION THAT DOES NOT MOVE THE STATEMENT IT NAMES READS 0, AND `0` IS NOT
> EVIDENCE THE CASE IS BLIND**: M1 first moved the `lwz` above the `bnelr` instead of above the `stw` -
> a no-op - and read differing 0 against a derived prediction of 4; moved above the `stw` it reads 4.
> **(UUUUU) A CENSUS INVARIANT BETWEEN TWO COMPARED FIELDS MUST ACCOUNT FOR THE PATHS WHERE THEY
> COINCIDE**: "`w=` and `gr=` agree IFF aliased" failed on 5 rows because an ordinary `v = 0` row writes
> the field FROM the global; the corrected form is `(w == gr) == (al == 1 or v == 0)`. **SIX MUTATIONS:
> 4 / 5 / 18 / 5 / 34 / 34**; **THIRD READING 68 compared / 0 mismatched, 16 of 16 cells, sensitivity
> 8 of 68**. **WHAT MOVED**: units 29 -> **30**, checks 703 -> **715**, `port_code_check` **2048 / 0
> over 60 kinds**, census PASS, proto **64 = 64 + 0** with **4 inert** `(void)` declarations, closure
> **181 -> 180**; `port_defsym` **641 (UNCHANGED)**, `port_build --be` **989/989 with 9 excluded**,
> host names PASS, native link **180 stubs** exit 0, `--entry` still HALTS at
> `__init_cpp_exceptions`. **This is (OOOOO) a THIRD time**: of the four cheap leaves the chain has
> named, the two that have landed are bodies the tree-based tools cannot see. **PLACED**: nothing new.
> **No runner byte moved** (binary `A305A6E7...`, manifests `21DD1C9A...`, `0 of 2 259`, reconcile
> 2 887), so **no gate is owed**; control not run, the unused tag is `base_next74`. Detail:
> `docs/PHASE1_CODE_LAYER.md` §48.

> **§5c.46 AP-GN (BATCH 38): THE SMALLEST BODY IN THE LAYER LANDS - 20 B, 5 instructions -
> and BOTH readings of `rlwimi` were wrong in the same place, which is why the second one is
> mechanical.** `fn_80615400`, retail **0x80615400**, `size:0x14` = 20 B, `src/GXFrameBuf.c:572`, now
> **`port/code/gx_framebuf.c`**: no frame, no callee, no branch, ONE data address (`__GXData`, the
> `.sda21` pointer at 0x80888718). It is a **TWO-BIT FIELD INSERT** into the GX driver's state block:
> `lwz r4, __GXData` / `lwz r0, 0x23C(r4)` / `rlwimi r0, r3, 7, 23, 24` / `stw r0, 0x23C(r4)` - no
> FIFO, no TEV, no shader (AGENTS.md's renderer rule is about `recomp/gfx_d3d11.c`). `asm_diff` **5 = 5
> / 20 bytes, 1 difference** (the `src` names the symbol, the retail prints `376(r2)`) and `cite_diff`
> **5 cited / 0 uncited**. **THE FIELD IS THE ARGUMENT'S BITS 0..1 AT THE WORD'S BITS 7..8**:
> `word = (word & ~0x180) | ((r3 & 3) << 7)`. **AND THE RETAIL CANNOT SEE ITS OWN FIELD**: four of the
> five call sites pass `li r3, 0` and the fifth passes a loaded word whose low bits nothing constrains -
> so the lattice is the only evidence there is. **(RRRRR) A ROTATE'S DIRECTION FLIPS WHEN YOU NUMBER
> BITS FROM THE MSB**: the first version wrote `(((gamma >> 14) & 3) << 7)` from an MSB-numbered
> derivation ("destination MSB 23 takes source MSB 16"), but a LEFT rotate moves a source LSB bit `i` to
> LSB `i+7`, so destination MSB `k` takes source MSB `k+SH` - and the answer is the plain
> `(r3 & 3) << 7`. **Nothing caught it except the ORACLE**, which renders the instruction mechanically
> (`(r0 & ~0x180) | (o_rotl32(r3,7) & 0x180)`): `asm_diff` read 5 = 5 with one cosmetic difference and
> `cite_diff` 5/0, and the comparison read **17 differing lines** only because the two readings disagree
> about the ALGEBRA. **(SSSSS) A LINE IS NOT A CASE**: the first mutation predictions were
> 42/34/34/24/68/42 and every measurement was EXACTLY HALF (21/17/17/12/34/21) - the harness counts
> CASES pairwise, the third reading counts LINES across both files. **AND THE BATCH IS INVISIBLE TO THE
> TREE-BASED TOOLS** (AP-GM's (OOOOO), second instance): no link number (181), no boot-order number
> (165/15), no data-layer number (641) moves - only `port_chain`'s closure, **182 -> 181**. **SIX
> MUTATIONS: 21 / 17 / 17 / 12 / 34 / 21**; **THIRD READING 68 compared / 0 mismatched**, and it
> DERIVES THE MASK FROM MB/ME (walked bit by bit, asserted `= 0x180`) - sensitivity: the MSB fold is
> wrong on 42 of 68 lines. **WHAT MOVED**: units 28 -> **29**, checks 690 -> **703**, `port_code_check`
> **2048 / 0 over 59 kinds**, census PASS (8 of 8 patterns, 16 of 16 cells, plus the `(w ^ seed) &
> ~0x180 == 0` invariant), proto **63 = 63 + 0** with **5 inert** `(void)` declarations, closure
> **182 -> 181**; `port_defsym` **641 (UNCHANGED)**, `port_build --be` **989/989 with 9 excluded**, host
> names PASS, native link **180 stubs** exit 0, `--entry` still HALTS at `__init_cpp_exceptions`.
> **PLACED**: nothing new (`__GXData` has been placed since AP-EX and is only NAMED now). **No runner
> byte moved** (binary `A305A6E7...`, manifests `21DD1C9A...`, `0 of 2 259`, reconcile 2 887), so **no
> gate is owed**; control not run, the unused tag is `base_next74`. Detail: `docs/PHASE1_CODE_LAYER.md`
> §47.

> **§5c.46 AP-GM (BATCH 37): MSL's SATURATING DOUBLE -> u32 CAST LANDS - 92 B, 23
> instructions, and the body `port_body_price.py` read `0 data references` for reads THREE DOUBLES
> through a `lis`/`addi` pair.** `runtime_clampDouble`, retail **0x80695D84**, `size:0x5C` = 92 B,
> `src/runtime.c:844`, now **`port/code/runtime.c`**: no callees, no indirect dispatch, one data
> address - the cheapest slice `port_chain.py` names on `atn_Model_updateAnimation`'s chain (measured,
> not assumed: `mem_realloc` 440 B, `fn_8007A4CC` 100 B with a callee, `fn_80071D80` 132 B with five).
> `asm_diff` **23 = 23 / 92 bytes with 5 differences** and `cite_diff` **23 cited / 0 uncited**. **IT IS
> `__cvt_fp2unsigned`, NOT A CLAMP** (`src/OSContext.c:10` names it): `f1 < 0 -> 0`,
> `!(f1 < 2^32) -> 0xFFFFFFFF`, else a truncated convert with `+0x80000000` above 2^31. **THE THREE
> CONSTANTS ARE `{0.0, 2^32, 2^31}` IN THAT ORDER** - the two big ones REVERSED from the natural order,
> so the "natural order" reading clamps at 2^31 and never runs the `fsub`/`addis` path (M1 = 6 lines) -
> and **THE `bge` IS `LT == 0`, SO IT IS TAKEN FOR NaN TOO**: the guard is `!(x < 2^32)`, not `>=`
> (M2 = 2 lines, and the qNaN row is the only thing that sees it). **`stfd` writes 8 bytes and `lwz`
> reads the second**: the high half is UNDEFINED by the ISA, so the port writes only the integer and the
> payload compares only what the guest reads (`cv=`) plus the poison on each side of the frame
> (`fl=`/`fo=`). **(MMMMM) `asm_diff` CANNOT SEE WHICH CONDITION REGISTER A BRANCH TESTS** - its table
> hardcodes cr0's LT, so `bge cr6` prints `bc 4,0`, and this body is three-quarters branches on cr6/cr7:
> all five "differences" are the instrument's. **(NNNNN)** a mutation's count is a SUM over affected
> patterns of each pattern's MULTIPLICITY (35 ordinals over 16 patterns is not uniform: 0,1,2 occur
> three times), so the first predictions read 4/18 against a measured 6/21. **(OOOOO)** the instruments
> split in two - price/chain/third reading read the RETAIL text, link/boot-order/defsym read the
> TRANSFORMED tree - so this body moves NO link number (181) and NO boot-order number (165/15), and a
> body can be landable AND invisible to half the toolset. **(QQQQQ) THE PRICE TOOL'S "UNPLACED" COLUMN
> WAS DELTAED AGAINST THE WRONG LIST** (`re.match(r'--defsym...')` never matched the `-Wl,--defsym,`
> lines it was reading): the chain reads **11 unplaced, not 15**. **(PPPPP)** the EMITTED fixture table
> is a function of `TLS_CASE_KINDS` too - 41 checks failed naming other kinds until `--write-fixtures`
> re-emitted it. **SIX MUTATIONS: 6 / 2 / 4 / 6 / 6 / 21**; **THIRD READING 70 compared / 0 mismatched**
> with a sensitivity line (12 of 70). **WHAT MOVED**: units 27 -> **28**, checks 675 -> **690**,
> `port_code_check` **2048 / 0 over 58 kinds**, census PASS (16 of 16 patterns, 32 of 32 cells), proto
> **62 = 62 + 0** with **55 inert** `(void)` declarations for this symbol, data layer
> **641 = 396+242+3**, price on the chain **11 -> 12 native / 14 -> 13 NEITHER**, closure **183 -> 182**;
> `port_build --be` **989/989 with 9 excluded (UNCHANGED)**, host names PASS, native link **180 stubs**
> exit 0, `--entry` still HALTS at `__init_cpp_exceptions`. **PLACED**: `lbl_807667C0` (the one data
> move). **No runner byte moved** (binary `A305A6E7...`, manifests `21DD1C9A...`, `0 of 2 259`,
> reconcile 2 887), so **no gate is owed**; control `base_next70`. Detail:
> `docs/PHASE1_CODE_LAYER.md` §46.

> **§5c.46 AP-GL (BATCH 36): `LCDisable` LANDS - TEN INSTRUCTIONS - AND THE THIRD READING
> CAUGHT AN ADDRESS THE DISASSEMBLY DIFF COULD NOT SEE.** `LCDisable`, retail **0x805ED3D0**, 40 B,
> **10 instructions**, `src/OSCache.c:207`, now **`port/code/lcdisable.c`**: no callees, no indirect
> dispatch, no frame, no data - the smallest body this layer has landed. 512 `dcbi`s over the whole
> locked cache, then ONE HID2 bit cleared (`rlwinm r4,r4,0,4,2` WRAPS: only 0x10000000 goes). The
> platform gained `tls_platform_lc_dcbi` (invalidates a block in AP-GC's tag array and COUNTS) and a
> seeding primitive, so the DMA engine and this body share the same 512 slots. **(JJJJJ) THE FIRST
> VERSION WROTE `r3 = 0xFFFFE000` FOR `lis r3, -8192` AND IT IS WRONG**: `lis` puts the signed 16-bit
> immediate in the HIGH half, so it is exactly **0xE0000000** - and **`asm_diff` read 10 = 10 with 2
> differences and neither was this**, because the operand TEXT is `-8192` either way. **The third
> reading found it** (`nv=00000080` on 16 lines). **(KKKKK)** a "clearable bit" axis must be set on
> EVERY row or the clear is invisible (the first lattice read `hid2=0` on every line); **(LLLLL)** an
> ordinal census is PER KIND (57 kinds give kind 52 thirty-six ordinals and kind 53 thirty-five).
> **FOUR MUTATIONS: 35 / 17 / 24 / 35.** **WHAT MOVED**: units 26 -> **27**, checks 667 -> **675**,
> proto **61 = 61 + 0**, code_check **2048 / 0 over 57 kinds**, census PASS, defsym **640** and build
> **989/989** UNCHANGED, native link **180 stubs** exit 0, `--entry` HALT unchanged. **THE LINK'S GAP
> DOES NOT MOVE (181) AND THAT IS STATED**: no linked body calls `LCDisable` yet - it is on
> `atn_Model_updateAnimation`'s chain, and that body is the next work (1 100 instructions, 25 callees,
> 9 indirect sites, 15 data words: a MULTI-SESSION body, and the brief's item 2 says how to split it).
> **No runner byte moved** (binary `A305A6E7...`, manifests `21DD1C9A...`, `0 of 2 259`, reconcile
> 2 887), so **no gate is owed**; control `base_next70`. Detail: `docs/PHASE1_CODE_LAYER.md` §45.
> **§5c.46 AP-GK (BATCH 35): MSL's REFERENCE-COUNT RELEASE LANDS - 30 INSTRUCTIONS, TWO
> COUNTERS, TWO DISPATCHES, AND THE CASE SET CORRECTED THE READING.** `msl_releaseRefCount`, retail
> **0x806952C4**, 120 B, **30 instructions**, now **`port/code/msl_cpp.c`** - the last blocker
> `port_boot_order.py` named on `atn_Model_updateAnimation`'s chain, and the smallest body this layer
> has landed. `asm_diff` **30 = 30 / 120 bytes with 2 differences** (`subic.` vs `addic.`) and
> `cite_diff` **30 cited / 0 uncited**. **THE +8 DECREMENT IS INSIDE THE +4 ARM**, so a case whose
> secondary count does not reach zero leaves the primary UNTOUCHED - mutation M2 moves exactly the 12
> `cnt = 1` lines. **AND THE CASE CORRECTED THE READING**: the two VTABLE SLOT WORDS are TARGETS, not
> gates - neither site tests `r12` for zero (the only zero test is `cmpwi r31,0`, on the argument, and
> it is dead), so a zero slot still dispatches and records a call to address 0. **THE THIRD READING IS
> COMPLETE**: `build/a10_third.py` recomputes `c4= c8= n= d0= d1= lg=` from the lattice - **72
> compared, 0 mismatched**. **SIX MUTATIONS: 36 / 12 / 8 / 4 / 6 / 12** (M3 moves only 8 because on
> four rows the two slot words are EQUAL, so a wrong-slot read is invisible - a case-set property,
> stated). **WHAT MOVED**: link **182 -> 181 distinct**, `CALLED 180 = A176+B1+C2+D1`,
> `NEWLY undefined 17`; data layer **640 = 395+242+3**; units 25 -> **26**, checks 655 -> **667**;
> proto **60 = 60 + 0**; BLOCKED **16 -> 15**, 18 on the entry path; native link **180 stubs**, exit 0,
> `--entry` still HALTS at `__init_cpp_exceptions`; build **989/989 with 9 excluded**. **AND THE STALE
> CASE INDEX BIT A THIRD TIME** (trap (IIIII)): `test_guest_main`'s literals `53 + 54*m` selected OTHER
> KINDS when the count moved to 55/56 and seven checks failed naming the clock and the fog arm; they
> are now `KIND53_M(m)`. **No runner byte moved** (binary `A305A6E7...`, manifests `21DD1C9A...`, `0 of
> 2 259`, reconcile 2 887), so **no gate is owed**; control `base_next70`. Detail:
> `docs/PHASE1_CODE_LAYER.md` §44.
> **§5c.46 AP-GJ (BATCH 34): THE ALLOCATOR PAIR LANDS - `mem_free` AND `field_initGridPoints`
> ARE THE SAME 107 INSTRUCTIONS AT A 0x5A0 OFFSET.** Two bodies, 428 B each (`size:0x1AC`, **107
> instructions**), retail **0x800844D8** and **0x80084A78**, in a new unit **`port/code/field.c`** -
> the two names `port_boot_order.py` listed as blocking `atn_Model_updateAnimation` (0.292 %, the
> largest single item left), and the cheapest mechanism left in `main`'s queue: four callees ALL
> already native, ZERO indirect dispatch, no `stmw`, one data address and it is already placed. **THE
> DUPLICATE WAS MEASURED FIRST**: the retail streams differ in 9 operand strings, every one a branch
> target exactly +0x5A0 away, and the `asm` blocks differ in 12 lines, every one a LABEL NAME -
> `asm_diff` **107 = 107 on EACH** (18 printed differences on each, all name-vs-encoding) and
> `cite_diff` **107 of 107 on EACH**; the second transcription is generated by shifting the citations,
> and the evidence is the two SEPARATE audits. **THE LAZY GUARD NEEDS TWO CALLS**: the init is
> idempotent on everything the case can compare except the free lists, so the case calls it **1..4
> times** (the second axis) and ALTERNATES the two bodies (`calls=1` vs `calls=2` differ on the same
> row: `C4F48652` vs `76E6162E`). **THE PAYLOAD IS `row= calls= n= lost= lg= ri= rc= t0= c0=`**;
> `build/a9_third.py` recomputes what the INIT owns and the free cannot reach (`fl=`, `t0=` = 32,
> `c0=` = 0x80778598) - **74 compared, 0 mismatched** - and REFUSES `ri=`/`rc=` because the init
> writes the arrays the free appends into (a third implementation of AP-FN's `fn_800832AC`, kind 50's
> `rd=` refusal). **SIX MUTATIONS: 37 / 37 / 37 / 37 / 37, and M6 a CRASH** - dropping the `+0x1B0`
> store makes the free dereference the case's poison, so **that word is an INPUT of the tail, not an
> output of the init** (trap (EEEEE)). **WHAT MOVED, ALL MEASURED**: link **184 -> 182 distinct**,
> `CALLED 181 = A176 + B1 + C3 + D1`, `NEWLY undefined 17 -> 18`; data layer **643 = 395+245+3 ->
> 641 = 395+243+3**; units 24 -> **25**, checks 638 -> **655**; `port_boot_order.py` **READY 165 /
> BLOCKED 16**, share 0.526 %; `port_code_price.py` **182 = 181 + WinMain**; `port_native_link.py
> --run` **181 stubs**, exit 0, `--entry` still HALTS at `__init_cpp_exceptions`; `port_build.py --be`
> **989/989 with 9 excluded, UNCHANGED**; `port_host_names.py --check` PASS; `port_code_proto.py`
> **59 = 59 + 0**. **AND A STALE CASE INDEX NAMED THE WRONG BODY**: `test_guest_main` drives kind 53
> through `53 + 54*m`, and with `TLS_CASE_KINDS` 55 those select KINDS 53/52/51/50/45 - SEVEN checks
> failed with messages about the clock and the fog arm (trap (GGGGG)). **REFUSED**: a third
> implementation of the record digest, a case-planted POST-INIT record, two kinds for two copies of one
> body, and a per-unit `__register_global_object` (there is now ONE shared
> `tls_register_global_object`, promoted out of `dungeon.c`'s `static`). **PLACED**: nothing new - all
> seven of the body's data symbols were already placed by AP-FG. **No runner byte moved** (binary
> `A305A6E7...`, manifests `21DD1C9A...`, `0 of 2 259`, reconcile 2 887), so **no gate is owed**; the
> control is `base_next70` (321 000 blks at frames 180 AND 300, shadow 0 page(s) differ, exit 0,
> 31.0 s). Detail: `docs/PHASE1_CODE_LAYER.md` §43.
> **§5c.46 AP-GI (BATCH 33): THE GAME'S `main` LANDS - and the two instruments that could not
> see its callees had the same hole.** `main` (retail **0x80479A18**, `size:0x488` = 1 160 B, **290
> instructions**, `src/game_event_cutscene_actor.c:463`) is WRITTEN, COMPARED, AUDITED, EMITTED BY A
> THIRD IMPLEMENTATION and MEASURED BY NINE MUTATIONS, in **`port/code/main.c`** - one statement per
> retail word with its `@0x` citation. **`asm_diff` 290 = 290 with all 65 printed differences
> NAME-vs-ENCODING; `cite_diff` 290 cited / 0 uncited.** The one statement with no retail word is the
> LOOP BOUND (`main` is `for (;;)`: no epilogue, no `lmw`, no `blr`, both back-edges to 0x80479A84), so
> both models run **two** iterations and stop at the back-edge — which also drives each lazy-init arm
> both ways for free. **The `stmw` saves the ENTRY registers** (all 18 of r14..r31 are `__start`'s at
> 0x80479A24, and r14/r15 are its two boot arguments), so both models DECLARE them 0 and the case
> POISONS the 0xa8-byte frame, which keeps the SAVE a compared field; the LR slot is
> **0x800041B4** (`bl main` at 0x800041B0). **The case is a 96-slot CALL LOG** (`it= n= lost= lg= fw=
> sp= lr= tw= v0= v1= fl= ft=`), five bits over eight rows with the task count as the second axis
> (`row = m % 8`, `tasks = (m / 8) % 4`, 2 048/54 = **37 ordinals**, census 13/8/8/8, **32 of 32
> cells**), and `init_done` is driven with a DIFFERENT value on purpose or a body that ignored the flag
> would write identical words and agree. **THE CLOCK IS NOW AN INPUT**:
> `tls_platform_set_virtual_time_step` (base 0x00000010FFFFFF00, step 0x40000000, chosen so a carry
> happens INSIDE one iteration) makes the three `subfc`/`subfe` pairs observable; step 0 is
> bit-for-bit the old behaviour. **AND THE TWO INSTRUMENTS THAT COULD NOT SEE ITS CALLEES HAD THE SAME
> HOLE**: `main` is an `asm` body no compiled unit calls, so the link had never seen its 21 unwritten
> callees (AP-GH's (PPPP)) — and **`port_defsym.py` placed THIRTEEN OF THEM AS DATA**
> (`PROVIDE(fn_800A5554 = 0x800A5554)`) while `port_platform.py`'s split read all 20 as REFERENCE-ONLY
> (DATA), because both classify from the tree with every `asm` body REMOVED and replaced by a comment.
> **Trap (YYYY).** The fix is one rule in one place — the `bl`/`b`/`bla` target set built once from the
> retail text, `port_symusage.Usage.set_asm_text`, passed by both tools. **AND THE PREDICTION WAS 185;
> THE MEASUREMENT IS 184**: `strcpy` is a CRT name that the price tool read NEITHER because nothing
> referenced it yet, so "NEITHER" is a statement about the CURRENT binary and over-predicts by one per
> host name. **WHAT MOVED, ALL MEASURED**: the link's gap **164 -> 184 distinct** (+20),
> `CALLED 183 = A178 + B1 + C3 + D1`, `REFERENCE-ONLY (DATA) 0`, `absent 1`; the baseline is UNTOUCHED
> at `229 = RESOLVED 65 + still-missing 164` and **`NEWLY undefined (20)` is its own line naming all
> twenty — the first time it has not been 0**; the data layer `611 = 383 + 225 + 3` -> **`643 = 395 +
> 245 + 3`**; units 23 -> **24**, checks 611 -> **638**; `port_code_price.py` **184 = 183 + `WinMain`,
> share 0.146 % -> 0.541 %** (26 checked / 0 FAILED); `port_boot_order.py` **184 missing, READY 164 /
> BLOCKED 19, and 21 OF THE MISSING ARE NOW ON THE ENTRY PATH (was 1)**; `port_native_link.py` pass 1
> **184 distinct, LINKED, 180 stubs, `--run` exit 0**, `--entry` still HALTS at
> `__init_cpp_exceptions`, and **`--run --call guest_main` RUNS THE GAME'S OWN `main`** and halts at
> `taskManager_initSystem (not native yet)`; `port_build.py --be` **989/989 with 9 excluded**;
> `port_host_names.py --check` PASS; `port_code_proto.py` **61 = 61 + 0**. **A THIRD IMPLEMENTATION OF
> EVERY FIELD** (`build/a8_third.py`, reading neither C file and both outputs) reads **74 compared, 0
> mismatched**, and **NINE MUTATIONS** read **37 / 37 / 37 / 24 / 37 / 37 / 37 / 24 / 12** — with M3's
> prediction wrong (13 vs 37) and **M4 reading 0 FIRST because it patched one of the TWO arms that
> write the same global byte (trap (QQQQ)), then 24, while the prose arithmetic for that 24 was wrong
> twice (rows 0..4 occur FIVE times, not four)**. **THE ONE BLOCK THE CASE CANNOT DRIVE**: a zero task
> entry reaches the init block at 0x80479DBC and then executes `lwz r12, 4(0)` — a wild read the two
> models cannot agree on — so its seven callees are REFERENCED and never EXECUTED (trap (MMM)).
> **No runner byte moved** (binary `A305A6E7...`, manifests `21DD1C9A...`, `0 of 2 259`, reconcile
> 2 887), so **no gate is owed**; the control is `base_next70` (321 000 blks at frames 180 AND 300,
> shadow 0 page(s) differ, exit 0, 31.0 s). Detail: `docs/PHASE1_CODE_LAYER.md` §42.


> **§5c.46 AP-GH (BATCH 32, NEWEST): THE PRICE OF `main` HAS BEEN WRONG IN EVERY BRIEF SINCE AP-GB, AND
> WHAT IT COSTS IS NOT ITS SIZE.** `main` is **0x80479A18, `size:0x488` = 1 160 B, 290 instructions** -
> and AP-FX's `fn_800910D4` is **1 456 B / 364 instructions**, so `main` is **74 instructions and
> 296 bytes SMALLER than a body that already landed**. "2.4x the largest body this layer has landed" is
> FALSE and had discouraged it for three sessions. **NEW INSTRUMENT**: `tools/port_body_price.py` prices
> a body's MECHANISM (direct `bl` targets split native / in-the-link-gap / NEITHER, `bctrl` indirect
> dispatch sites, the `stmw` frame width, and every .sdata/.sda21 address split placed / unplaced),
> CALIBRATED on three landed bodies first - `atn_HUD_projectWorldPoints` 119 insns / 5 targets / 0 gap /
> 0 indirect / 0 GPR / 0 unplaced, `fn_800910D4` 364 / 0 / 0 / 0 / 0 / 0,
> `atn_Lockon_updateTargetTextures` 157 / 4 / 0 / 0 / 0 / 0. **`main`'s reading**: **34 `bl` sites to 29
> distinct targets, only 8 already native, ZERO in the link's gap, 21 NEITHER**; **5 `bctrl` sites**
> (0x80479AC0, B38, B7C, BF4, E70); **`stmw r14` - 18 GPRs saved**, where every landed body saves 0; and
> **37 data sites / 15 distinct addresses / 14 UNPLACED** (0x8087EE90, EE94, EE98, EEB8, EEE0, EF70,
> EFE8, F0A8, F4E8, F530, F534, F538, F540, F9A0 - the fifteenth is `lbl_8087EFB4`, placed by AP-GG).
> **AND ZERO OF ITS 29 TARGETS IS IN THE GAP, WHICH IS TRAP (PPPP) AGAIN**: `main` is an `asm` body no
> compiled unit calls, so the link has never seen its 21 unwritten callees, and writing it PULLS THEM
> IN - the derived prediction is **`164 -> 185 distinct`** on the first link after it lands. The 3 823-body
> closure is `port_chain.py`'s, not the linker's: **a body can be worth 3 823 bodies to the crawl and zero
> to the link until it is written.** **THE INSTRUMENT HAD TWO DEFECTS AND ONE WRONG WORD FOUND BOTH**
> (`strlen` reading NEITHER): `nm` is NOT on PATH, so the call's `OSError` became an EMPTY SET and every
> callee of every body read NEITHER in a table that still looked like evidence - **trap (XXXX): a tool
> whose input set can be empty must REFUSE, not report** (it now uses `tools/w64devkit/bin/nm.exe` and
> refuses if the binary, the tool or the symbol list is missing); and the ALIAS RULE one level down
> again (**trap (IIII)**) - `bl 0x80091684` is `fn_80091684` in `symbols.map` and
> **`atn_Model_updateMatrices`** in `config/symbols.txt`, and resolving by ONE name made every landed
> body read 0 already-native. **This batch REFUSED to write `main`**: with the price in hand it is one
> 290-instruction body plus 21 callees to place or stub, 5 indirect sites to case, an 18-register frame
> and 14 data symbols - a batch of its own WITH A STARTING POINT, which is exactly what AP-GF gave the
> HUD body and that body then landed in one session. **No runner byte moved** (binary `A305A6E7...`,
> manifests `21DD1C9A...`, `0 of 2 259`, reconcile 2 887, 5/5 + 23/23, 91 + 49 + 611, link 164,
> `229 = 65 + 164`, `NEWLY undefined: 0`), so **no gate is owed**. Detail: `docs/PHASE1_CODE_LAYER.md`
> §41.

> **§5c.46 AP-GG (BATCH 31): THE LAST BODY OF THE PHASE 1 TIMELINE IS WRITTEN AND
> MEASURED - and the two things its case could not see were both its own.** `atn_HUD_projectWorldPoints`
> (476 B, 119 instructions, retail **0x8009F4AC**, `src/game_hud.c:1412`) is LANDED, in a new unit
> `port/code/hud.c`, one statement per retail word, **119 of 119 instructions cited** (`cite_diff`) and
> **119 = 119 with the five printed "differences" all NAME-vs-ENCODING** (`asm_diff` - the same reading
> AP-GF recorded). Its THREE callees are all landed and none borrowed (`PSMTXConcat` AP-FL, **the ROOT**
> AP-FY - and this is the ONLY body in the tree that dispatches it - and `atn_Lockon_updateTargetTextures`
> AP-FQ), so kind 52 runs the real pipeline behind one dispatch. **THE ENTRY IS A `b`, NOT A `bl`**:
> `hud_projectWorldPoints` is `config/symbols.txt` 0x8009F444, **`size:0x4`**, and its whole body is
> `b 0x8009F4AC` - a TAIL BRANCH, so no `bl` names the body anywhere in the image (which is why
> `port_boot_order.py` has always listed it as "never called") and its saved LR is its caller's
> caller's - both models declare 0. **AND THE DECOMPILED CALLER LOST BOTH ARGUMENTS**:
> `src/game_hud.c:1375` renders it as `atn_HUD_projectWorldPoints();` with none, and its ADDRESS is
> taken into a table at `src/game_hud.c:874-876`, so it is NOT dead - a native build that reached that
> entry would call the body with whatever is in rcx/rdx. Recorded as a known hazard, priced against
> that table entry, NOT guarded (a guard is a statement with no retail word). **THE CASE**: kind 52,
> `TLS_CASE_KINDS` 52 -> 53, an EIGHT-ROW lattice over the body's own branch bits
> (`self->0x6c & 0x400`, `*(lbl_8087EFB4+0x2f8) == 4`, `self->0x80 != 0`, the lockon tail) with
> `count = (m/8) % 4`; 2 048/53 gives **38 ordinals**, and the census is the formula's -
> `cnt= 14/8/8/8`, **32 of 32 (row, count) cells reached**. The two halves of the `&&` are driven APART
> (rows 2 and 3), so dropping EITHER conjunct is 3 differing lines. Nine planted blocks at
> 0x22000..0x23713, clear of the ROOT's frame (0x817FF000) and the body's own (0x81801F40) - trap
> (CCCC), and this body CALLS both. **THE ROOT'S SEEDING IS NOW ONE FUNCTION**
> (`tls_case_md_seed`, the `self` block a parameter) because kind 52 hands the ROOT **its own object**
> as the ROOT's `self` - trap (VVV) applied before the fact, and the ROOT's ten rows (the `-1` path
> included, so `nr=` reads 3 or 5) are still walked. **THE FIRST DIFFERING CASE WAS ONE FIELD OF ONE
> LINE**: `la=7FC00000` vs `7F800001`, a NaN through a float ARGUMENT register - the oracle honours
> cpu.c's f32->f64->f32 round trip (which QUIETS it), the port's `tls_bef32_ld`/`st` pair is
> BIT-PRESERVING per this layer's bytes-not-`float` rule (**trap (TTTT)**: trap (AAAA) one level out);
> the alpha and vec2 are now seeded FINITE and that cell is DERIVED, NOT DRIVEN. **THE THIRD READING
> FOUND ITS OWN OPERAND RANGE (trap (VVVV))**: `build/a7_third.py` recomputes kind 52's whole line from
> the lattice (both concatenations, the loop, both digests, `nr=`/`w5c=`, `la=`/`lt=`) and reads
> NEITHER C file; its first run read **37 of 38**, one `dd=`, because `-256..255` is exact for ONE
> product but this body concatenates TWICE and the composed chain reaches 1.5e8, past f32's 2^24 -
> index 688 is the only one of the 38 where the rounding shows. `-16..15` bounds the chain at 38 416
> and it reads **76 compared, 0 mismatched**. **EIGHT MUTATIONS**: 24 / 15 / 3 / 3 / 35 / 9 / 24 / **0**
> - and **M7 READ 0 TWICE BEFORE IT READ 24, BOTH TIMES A CASE HOLE (trap (UUUU))**: `self->0x7c` shared
> bit 3 with the equality, and after that was fixed `obj->0x104` (the lockon's target COUNT) was STILL
> driven from bit 3, so a wrong entry looped zero times. One bit, two guards, two rounds - and the
> instrument that found it is a MUTATION, because `differing: 0` was true before and after. **M8's 0 is
> CORRECT (trap (QQQQ))**: the caller's `self->0x7c != 0` guard is REDUNDANT because
> `atn_Lockon_updateTargetTextures`'s own first instruction returns on a zero target - an EQUIVALENT
> PROGRAM. Two of the mutations were the MUTATION's fault first (M6's first version crashed - (BBBB);
> M2 reads 15 not 18 because three of eighteen pairs commute). **THE TRACKED TEST** adds 17 checks and
> ITS first failure was its own assumption (trap (XX), the sixteenth). **WHAT MOVED, ALL MEASURED**:
> the link's gap **165 -> 164 distinct** (its first move in twelve batches), `CALLED 163 = A159+B1+C2+D1`,
> identity **`229 = RESOLVED 65 + still-missing 164`**; data layer **`611 = 383 + 225 + 3`** with
> `NEWLY undefined (1): lbl_8087EF40` explained and then placed; units 22 -> **23**, checks 594 ->
> **611**; `port_code_price.py` **164 = 163 + WinMain, share 0.488 % -> 0.146 %** (provenance config
> 18 -> 17, `--check-addresses` 20 -> **19 checked, 0 FAILED**); `READY 152 -> 151 / BLOCKED 12`;
> native link pass 1 **163 distinct**, LINKED, `--run` exit 0, `--entry` still HALTS at
> `__init_cpp_exceptions`. `port_chain.py` reads **0 bodies** for it and for the ROOT. **No runner byte
> moved** - binary still `A305A6E7...`, manifests still `21DD1C9A...`, `0 of 2 259`, reconcile 2 887 -
> so **no gate is owed**; the control is `base_next69` (321 000 blks at frames 180 AND 300, shadow 0
> page(s) differ, exit 0, 34.6 s). Detail: `docs/PHASE1_CODE_LAYER.md` §40.

> **§5c.46 AP-GF (BATCH 30): THE LAST BODY OF PHASE 1 HAD THE WRONG ADDRESS IN THE TOOL THAT
> RESOLVES IT, AND THE CROSS-CHECK THAT WAS SUPPOSED TO CATCH IT DID NOT EXIST — AND COULD NOT HAVE
> FAILED IF IT HAD.** The next item was `atn_HUD_projectWorldPoints` (476 B, "0.342 %"). Reading its
> retail stream found three things before finding the body. **(1) THE ADDRESS**: the ELF rebuild
> (`build/SLSEXJ/main.elf`, which `port_code_price.py` used because `symbols.map` names most functions
> `fn_<addr>`) puts it at **0x8009DE28**, which is a DIFFERENT function (`lwz r3,-26592(r13)`, then a
> call to 0x800512C0). The **decomp's own linker config** (`config/symbols.txt:1824`) says
> **0x8009F4AC, size 0x1DC**; the runner's coverage census (`logs_ap/coverage.tsv:28`) says
> `0x8009F4AC … 476`; and a `port_retail.py` + `build/asm_diff.py` pass at that address reads **119 of
> 119 instructions**, with the five printed "differences" all being NAME-vs-ENCODING (`lbl_8087EFB4`
> vs `-26380(r13)`, `bl atn_Model_updateMatrices` vs `bl 2148079236`). **(2) THE CHECK**: the tool's
> docstring promised `--check-addresses` and **the flag was never written**, and the test it described
> — "a `label_<addr>:` exists in a retail chunk" — is true of EVERY instruction in `.text`, so it would
> have passed at 0x8009DE28. **Trap (SSSS): an address corroborated by "something exists there" is not
> corroborated.** The test that can fail is about the body's EXTENT: the word at `addr + size - 4` is
> `blr` (0x4E800020) — true at 0x8009F4AC (`0x4E800020`) and false at 0x8009DE28 (`0x5407063E`). **(3)
> THE SECOND ELF NAME WAS ALSO WRONG**: `PlayRecordCallback_805F7050` resolved through the ELF to
> **0x805F09A0**, while `config/symbols.txt:13820` has `PlayRecordCallback = .text:0x805F7050;
> size:0x4B4` — the address in its own NAME. **THE FIX**: `port_code_price.py` resolves
> `fn_<ADDR>` → `symbols.map` → **`config/symbols.txt`** → `<base>_<ADDR>` by its BASE (trap (IIII),
> only when the base's address agrees with the suffix) → the ELF as a COUNTED FALLBACK; it prints the
> address column, and `--check-addresses` is implemented for real (chunk label + `blr` + config size ==
> census bytes). Measured: **`address provenance: config 18, config-base 1, map 1, name 144, none 1` -
> ZERO from the ELF**, and **20 checked, 0 FAILED**. `tools/port_bytes.py` gains the same source:
> **`name 145 / map 1 / config 17 / ELF 0`**, so the "**14 UNVERIFIED ELF addresses**" the briefs have
> quoted since AP-EY is **zero**, and its one RETARGET (`bloom_processPasses`) flips to AGREE.
> **AND THE (IIII) HOLE WAS ONE LEVEL DOWN AGAIN**: the census is keyed by the `asm` block's own name,
> so `PlayRecordCallback_805F7050` had NO census row — its size read 0, and the "450 B" these briefs
> record for it is the census's LINE column; the config says **1 204 B**, which is what the tool prints
> now. **AND THE SHARES ARE FIVE DAYS STALE**: `asm_inventory.tsv` (11-03) is a snapshot of
> `coverage.tsv` (11-08); **4 of the 165 names disagree by more than 0.0005 %**, and the largest is
> exactly this body — **inventory 0.3420 % / 480 356 samples vs census 0.357 % / 501 865**. The tool now
> prints that with the divergences and does NOT re-rank silently, so the remaining Phase-1 set is
> **0.503 %** by the census of record. **WHAT THIS BATCH DID NOT DO, AND WHY IT IS MEASURED RATHER THAN
> MODEST**: the body calls THREE LANDED bodies (`PSMTXConcat`, `atn_Model_updateMatrices` — the ROOT,
> with its 0x3c0-byte destination — and `atn_Lockon_updateTargetTextures`), so its case must seed the
> ROOT's own blocks or the harness dies exactly as AP-GC's did on a zero cursor: that is a batch of its
> own, and it can now start from an address checked three ways. **`main` (0x80479A18, 318 asm lines,
> closure 3 823 bodies) is still what item 0c owes, and it is 2-3 batches.** **AND THE QUEUE GRAPH WAS
> BUILT ON THOSE ADDRESSES, SO IT MOVES TOO**: `port_boot_order.py` now reads **READY 151 / BLOCKED 12**
> (was **157 / 3**), **1 of the missing is ON the entry path** (was 0 — and it is
> `dungeon_initGlobalContext` at layer 3, NOT this body), and **96 of 164 are called somewhere in the
> retail text** (was 82 of 160). The poisoned artifact was `build/retail_addr.tsv`, which carried
> `8009DE28 01DC atn_HUD_projectWorldPoints elf NOT-FOUND` — **the derivation had already recorded that
> it could not verify that address, and the consumer preferred it over everything**; a `NOT-FOUND` row
> is a hint now, not an override. **No runner byte moved** —
> this batch is FOUR TOOLS AND A RECORD (`port_code_price.py`, `port_bytes.py`, this file, §39) — so
> **no gate is owed** (binary `A305A6E7…`, manifests `21DD1C9A…`, `0 of 2 259`, reconcile 2 887,
> `port_platform.py` untouched at 5/5 + 22/22, 91 + 49 + 594, link 165, `229 = 64 + 165`,
> `NEWLY undefined: 0`). Detail: `docs/PHASE1_CODE_LAYER.md` §39.

> **§5c.46 AP-GE (BATCH 29): THE ENTRY CHAIN RUNS — AND IT RUNS INTO 101 CONSTRUCTORS THAT NO
> CALL-BASED INSTRUMENT IN THIS PROJECT CAN SEE.** Item 0c is PAID, though not as the brief wrote it:
> its first sub-batch was "`__init_user` + `InitMetroTRK_BBA` (180 B)", and **the 180 B is two bodies
> that are nothing alike**. `port_chain.py InitMetroTRK_BBA` prices it at **133 bodies** (the whole
> MetroTRK debugger + five `wpad_core.c` functions) AND the retail does not even enter it: `__start`
> decodes as `bl __get_debug_bba ; cmplwi r3,1 ; bc 4,2 (bne)` **skipping** `bl InitMetroTRK_BBA` at
> 0x800041A0, and the flag that gate reads (`lbz r3,-23088(r13)`, one SDA byte) is set by
> `__set_debug_bba`, which `__start` calls **only when the boot-type word is 4**
> (0x800040D0–0x800040DC). So it is REFUSED BY MEASUREMENT and joins `OSInit` (no body on disk) as a
> named later batch. `main` is 1 160 B with a **3 823-body** closure — a session of its own. **What is
> left is the only piece that is bounded**: `__init_user` (32 B) + its `static __init_cpp` (72 B), one
> excluded unit, closure **1 body**.
> **AND THE PAIR IS NOT A CALL GRAPH — IT IS A TABLE WALK.** `__init_cpp` computes `_ctors` from a
> `lis`/`addi` pair (`0x8073` then `-11616`) = **0x8072D2A0**, which is **data2 of `orig/main.dol`**
> (416 B, 104 words, file offset 0x7293A0 — `text1` ENDS there), and calls every non-zero word.
> MEASURED off the image: **101 non-zero function pointers**, first `__init_cpp_exceptions`
> (0x80696578), first NULL at **0x8072D434** (word 101). **NOT ONE OF THE 101 IS IN THE LINK'S
> 165-NAME GAP, THE PRICE LIST OR ANY CLOSURE** — 13 are defined in `build/native.exe` because the tree
> compiled them, and **88 are INVISIBLE**: a body reached through a table of POINTERS is not reached by
> a `bl` anywhere in 7.2 MB of text (**trap (PPPP)** — trap (MM) one level further out: the address is
> not taken by code, it is STORED in a data section). `port_entry_chain.py` now prints that census,
> `build/ctors_probe.py` derived it, and `port/code/code_test.c`'s `test_init_user()` re-measures it off
> the LOADED IMAGE — **and it had to be moved BEFORE `test_fixture()`, because kind 51's case writes
> the image's own `.ctors` and the first run read the previous case's table (5 checks failed; trap
> (RRRR): a case that seeds a FIXED IMAGE ADDRESS is a global side effect)**.
> **THE NATIVE BUILD NOW WALKS THE GUEST'S OWN START-UP**: `python tools/port_native_link.py --entry`
> prints `.ctors 0x8072D2A0: 101 constructor(s) ... first __init_cpp_exceptions` and then **`HALT:
> guest call to __init_cpp_exceptions (0x80696578): a .ctors entry, so a body reachable only through
> the table - no body in this build`** — `--call` now installs a NAME-RESOLVING resolver built from
> the image's own table, so the first body the guest reaches is a symbol and not an address.
> **THE CASE SET** is kind 51 (`TLS_CASE_KINDS` 51 → 52) over the two things a table walk can get
> wrong: `n = m % 5` entries CALLED (**0 is the driven cell that separates `test-first` from
> `do-while`**) and `mid = (m / 5) % 2`, a **zero planted at slot 1 with entries below it** (a
> counter-driven walk calls them all); the word one past the terminator is 0xDEADBEEF. The payload is
> `n= lost= lr= clr= r31= lg=` — two log fields, **the three FRAME words the bodies write**, and an
> FNV digest over all 16 log slots; the frame words are poisoned by the case, and **this is the first
> kind whose two models must agree on the FRAME ADDRESS** (0x81801000): trap (CCCC) forbids a shared
> frame only because two models in one address space alias each other, and these never coexist.
> Measured: **`2048 / differing: 0` over 52 kinds**; the shape census (`build/a6_shape.py`) reads 52
> kinds at 39/40, **no unexpected bare-payload kind**, and kind 51's call census **8 / 19 / 4 / 4 / 4**
> against the formula's cells **4×9 + 3**; a **THIRD implementation** (`build/a6_third.py`) recomputes
> every field of all 39 lines from the two axes — **78 lines, 0 mismatched**; **FIVE MUTATIONS**
> (`build/a6_mutations.py`) read **8 / 27 / 39 / 39 / 39** — and **the first mutation read 0 differing
> CORRECTLY (trap (QQQQ))**: "advance before the call" is an EQUIVALENT program (`r12` already holds
> the target), so the observable form of that error is the STRIDE, which is what M2 breaks, and
> `build/a6_stride_third.py` derives that 27 from the table formula cell by cell. **THE CROSS-CHECKS**:
> `build/asm_diff.py` on `__init_user` **8 instructions, DIFFERENCES 0**; `tools/cite_diff.py` **26 of
> 26 instructions cited, 0 uncited** (its first run read 25 — a comment abbreviated `mtctr`/`bctrl`
> into one range: trap (SSS)/(VVV) again). **The data layer moved by ONE — `609 = 381 + 225 + 3` →
> `610 = 382 + 225 + 3`** (`_ctors`, from the MAP bucket 9 → 10; the first non-`lbl_` data symbol since
> AP-GA removed one), and `NEWLY undefined (1): _ctors` is exactly the mechanism working. Everything
> else is put: 91 + 49 + **594** passed, link **165 distinct**, CALLED **164 = A160+B1+C2+D1**, identity
> **229 = 64 + 165**, **0 incompatibles**, **56 = 56 + 0**, **989/989 with 9 excluded**,
> `port_host_names.py --check` **PASS**, native link **164 distinct, LINKED, `--run` exit 0**. **No
> runner byte moved**, so **no gate is owed** (binary `A305A6E7…`, manifests `21DD1C9A…`, `0 of 2 259`,
> reconcile 2 887). Detail: `docs/PHASE1_CODE_LAYER.md` §38.

> **§5c.46 AP-GD (BATCH 28): THE HOST-NAME RULE, AND TRAP (GGGG) WAS 7/8 WRONG ABOUT ITS OWN
> ATTRIBUTION.** Item 0b is PAID. `nm` over the **989** tree objects names **2 870 external symbols and
> exactly ONE of the eight is among them: `exit`** (`build/port_be/init_user.o`). The other seven live
> in `memcpy.c`, `memset.c` and `msl_c.c`, which are **EXCLUDED units** - so the tree CANNOT define
> them and those calls bind to the MinGW CRT. **`nm` on the LINKED BINARY contains BOTH the tree and
> the CRT, and AP-GA attributed every `T` to the tree**; the eight-name list was a reading of
> `build/native.exe`, not of the tree. **THE SEVEN ARE PROTECTED BY ONE TEXT FILE**
> (`port/exclude.txt`) and not by any code discipline, so `tools/port_host_names.py` now asserts that
> the four protecting units are still listed. **AND THE EIGHTH WAS WORSE THAN RECORDED**:
> `init_user.c` exports exactly one symbol (`exit` - `__init_user` is an `asm` body this pipeline
> REMOVES and `__init_cpp` is static) and **no tree object has an undefined reference to it**, so the
> guest's `exit` was DEAD CODE whose only effect was to **SHADOW the CRT's `exit`**: `init_user.o` is
> linked explicitly and `libmingw32.a` is an ARCHIVE, so the CRT member is never pulled and the CRT's
> own `__tmainCRTStartup` -> `exit` call ran GUEST code. **AP-GA removed the PORT's call; it could not
> remove the CRT's**, which is why its SIGSEGV was one `return` away. **THE FIX IS THE EXCLUSION**:
> `init_user.c` is now in `port/exclude.txt`, so the CRT gets its own `exit` back and the hazard is
> GONE rather than managed - `build/native.exe`'s `exit` moved from `0x140011310` (the guest's own
> object) to `0x140002ae88` (the CRT's), and `build/host_exit_probe.c` - a program that returns from
> `main` with `_dtors` at 0 - went from **exit code 0xC0000005** to **exit code 0**. **THE COST IS
> ZERO, MEASURED**: `exit` was DEFINED and never referenced, so the link's gap does not move - **165
> distinct, `CALLED 164 = A160+B1+C2+D1`, identity `229 = 64 + 165`, `NEWLY undefined: 0`**, 2 048 / 0
> over 51 kinds, data layer `609 = 381 + 225 + 3`, proto `55 = 55 + 0` with `28 = 18 + 10`, native link
> 164 + LINKED + exit 0, endian `1140 / 74 / 296` - **all unchanged**; the build census moves
> **990/8 -> 989/9**. **AND THE BATCH FOUND A TRAP IN ITS OWN INSTRUMENT (trap (NNNN))** :
> `port_build.py` never cleaned its output directory and every consumer GLOBS it, so the first run read
> `989/989, 9 excluded` while the native link STILL had the guest's `exit` - a census that moves while
> the link does not is the worst kind of green; the build now PRUNES stale objects and prints them.
> **The rule is three checks** (R1: host infrastructure must not reference a tree-defined name the port
> does not define - measured 56 host references, **0** served by the tree; R2: the protecting units are
> still excluded; R3: no guest body shadows the CRT's `exit` and both host exit paths end through
> `ExitProcess`) - and `python tools/port_host_names.py --check` reads **PASS**. **No runner byte moved**
> (binary `A305A6E7…`, manifests `21DD1C9A…`, `0 of 2 259`, reconcile 2 887), so **no gate is
> owed**. Detail: `docs/PHASE1_CODE_LAYER.md` §37.
> **§5c.46 AP-GC (BATCH 27): THE LOCKED-CACHE DMA ENGINE IS MODELLED — AND MODELLING IT
> CORRECTED BOTH BODIES' DIRECTION.** Item 0a is PAID. `tls_platform_set_dma_l` now runs
> `tls_platform_lc_dma` SYNCHRONOUSLY (the transfer's home the brief named), so bytes move for the
> first time in this layer's life. **AND THE TWO DIRECTION LABELS WERE INVERTED**: `DMA_U` is the
> MAIN-MEMORY physical address (the 27-bit mask IS physical space) and `DMA_L` is the LOCKED CACHE,
> so **`fn_805ED400` is a LOAD (main memory -> LC, nibble 0x12) and `fn_805ED430` a STORE (0x02)** -
> the opposite of what `tls_platform.h`, `cache.c`, `tls_guest_api.h`, the kind enum and §29.1 all
> said. Three readings settle it and NONE of them is the pair: the argument order at the call sites
> (`lis r3,0xE000; addi r3,r3,0x1800` FIRST, the RAM cursor SECOND, retail 0x8009A184/0x8009A190 and
> 0x8009A410/0x8009A41C — and the body masks its SECOND argument), the mask's WIDTH (27 bits is the
> console's physical space; a 64 KiB cache offset needs 16), and the pipeline's dataflow. **Seven
> batches of `differing: 0` were agreement about nine words, not about which pointer was which**
> (**trap (KKKK)**, and **(LLLL)**: a model that moves no bytes cannot be WRONG about memory, so
> `differing: 0` was true about an inverted direction). **THE TRIGGER IS FORCED, NOT CHOSEN**: `DMA_U`
> carries five of the count's seven bits and the enable is `DMA_L` bit 1, so nothing can start until L
> is written. Three consequences: the queue DRAINS (`HID2[DMAQL]` cleared - `fn_805ED5A0` cannot spin
> after a transfer any more), the LC TAGS ARE NOT TOUCHED (they describe what is LOCKED; a DMA
> overwrites bytes), and a run outside the scratchpad or into uncommitted memory is a NAMED FATAL.
> **THE CASE SET CHANGED, EXACTLY AS THE BRIEF PREDICTED**: kinds 45/46 own two 0x1200-byte blocks
> (`TLS_CASE_LCDMA_RAM` 0x81730000 and `TLS_CASE_LCDMA_LC` 0xE0004000), seeded WHOLE with two
> independent patterns, because the untouched tail proves the LENGTH and the crossing pattern proves
> the DIRECTION (the emitted lines show it: kind 45's `dr=` is constant `21479F45` on all 40 lines and
> kind 46's `dc=` is constant `B1D5CBC5`); the old byte-alignment axis became a **32-byte block index**
> (the low five bits of `DMAL` are FIELDS, so the old axis drove address-into-control corruption); and
> the published state went from two words to six (`u= l= nb= lc= rm= xt=`) plus both digests, each
> written by the DRIVER from its own decode. **`build/a5_third.py` recomputes all 80 lines from the
> operands and the retail masks with 0 mismatches** (its first run read 48, all the INSTRUMENT), and
> **`build/a5_mutations.py` measures the case set: 20 / 157 / (crash) / 74 / 157 differing.** **THE
> FIRST SEED MADE THREE OF THE FIVE A CRASH** - a poison index word is a wild read for a blend that
> scales it by 0x30 with no bound check - so the locked cache is now seeded with a VALID-BUT-DIFFERENT
> record pattern PER BUFFER (**trap (MMMM)**; 0x1BA0 is 4 mod 28 off 0x1800, and one continuous
> pattern brings the crash back). **THE FOCUS KINDS NOW RUN ON THE ENGINE**, which forced three
> changes: the ROOT's cursors `def->0x20`/`->0x28` were **0** on the non-huge half (AP-FY) and a cursor
> of 0 is a DMA of the IMAGE's first bytes — **the harness died with an access violation after 762
> cases, located by backtrace** (`psq_load_value` <- `fn_8009A018` <- `fn_8009A2C0`) — so both
> definition blocks now point at the seeded record arrays; **`fn_805ED460` moved** from
> `port/platform/test_guest_stubs.c` to `port/code/focus_dma.c` so it can call the landed
> `fn_805ED400` (trap (YYY) satisfied by the MOVE), **and it is EXCLUDED from the native link because
> the tree already has that body** (`multiple definition of 'fn_805ED460'; OSCache.o first defined
> here` — a GOOD failure, and the tree's own caller reaches the port's native, so the native build
> goes through the guest's real code); and the records are seeded in main memory with the pattern
> written TWICE so a correct transfer reproduces what AP-FW planted and **every compared value of
> both kinds is unchanged**. Measured: `5/5 + 21/21` units (`focus_dma.c` is new), `91 + 49 + 578
> passed 0 failed`, link **165 distinct**, `CALLED 164 = A160 + B1 + C2 + D1`, identity
> **`229 = 64 + 165`**, **`NEWLY undefined: 0`**, **2048 / 0 over 51 kinds**, proto `55 = 55 + 0` with
> `28 = 18 + 10`, **990/990**, native link **164 distinct, LINKED, `--run` exit 0**. **No runner byte
> moved**, so **no gate is owed** (binary still `A305A6E7…`, manifests `21DD1C9A…`, `0 of 2 259`,
> reconcile 2 887). Detail: `docs/PHASE1_CODE_LAYER.md` §36, `docs/PHASE1_PLATFORM_MODEL.md` §13.

> **§5c.46 AP-GB (BATCH 26): THE ENTRY CHAIN IS PRICED, AND "START THE GUEST" IS 11 BODIES /
> 3 496 B - ALL OF THEM INVISIBLE TO EVERY LINK-BASED TOOL.** 	ools/port_entry_chain.py walks the
> RETAIL stream from the boot vector (0x80004050), follows every `bl`, and prices each body by
> provenance and link state. Depth 1: **11 bodies**, of which **3 are asm with the specification on
> disk** (`main` 0x80479A18 **1 160 B / 318 asm lines at `src/game_event_cutscene_actor.c:463`**,
> `InitMetroTRK_BBA` 148 B, `__init_user` 32 B), **4 are the platform's own init/cache bring-up**
> (`__init_registers`/`__init_data`/`__init_hardware`/`__flush_cache` - declared, not
> transliterated), and **`OSInit` (1 368 B) has no body on disk at all** and is REFUSED in writing as a
> later batch. **0 of the 11 is in the 164/165**: the entry is entered by hardware, not by a call, so
> the link cannot report it, the price list cannot rank it and `port_chain.py` cannot climb it
> (**trap (JJJJ)**). **THE DECISION (item 0c) IS TAKEN: answer (a), and it is bounded** - the first
> sub-batch is `__init_user` + `InitMetroTRK_BBA` (180 B) because a start point needs the chain
> AROUND `main`; then `main` itself, 2.4x the largest body this layer has landed. (b) stays as the
> `--call` instrument; (c) is refused as the destination. **No port/ file, no data symbol, no runner
> byte moved** - the data layer is still `609 = 381 + 225 + 3` and the identity `229 = 64 + 165`.
> The instrument's own four defects are section 35.1 (three name-shaped, one about cost: 283 s -> a
> cached walk).
>
> **§5c.46 AP-GA (BATCH 25):" THE FIRST NATIVE EXECUTABLE BOOTS — AND THE WALL AP-FZ NAMED WAS
> NOT A CODE MODEL.** `python tools/port_native_link.py --run` now **links and runs**: pass 1 reads
> **164 distinct undefined with NO `relocation truncated to fit` line**, pass 2 stubs them, and `--run`
> executes the boot sequence the platform layer owns and prints it — exit 0, entry `0x80004050`,
> 10 sections, static end `0x808893B0`, arena `0x8089B3C0..0x81700000`, SDA `0x808856C0`/`0x808885A0`,
> timebase 60 750 000 Hz. **That is the first native execution in the project.**
>
> **THE FLAGS THE BRIEF SENT THIS SESSION AFTER WERE MEASURED AND ARE NOT THE FIX** (four reference
> forms x five flag sets, `objdump -r` plus a link-and-run probe): a DATA symbol placed by `--defsym`
> **links fine and its value is right** (PE routes it through `.rdata$.refptr.<sym>` with a 64-bit
> `ADDR64`; measured `data addr = 000000008045a2c0`), and only a **FUNCTION** reference is a REL32 that
> cannot reach `0x8xxxxxxx`. `-mno-direct-extern-access`, `-fno-pic -no-pie` and `-fno-plt` change
> **nothing**; `-mcmodel=large` **does** make it link — by emitting `call *refptr(%rip)` whose 64-bit
> slot holds the guest address, i.e. **it links and jumps into PowerPC**, so it is REFUSED (**trap
> (HHHH)**). **`(FFFF)` IS CORRECTED: true for function symbols, FALSE for data symbols.**
>
> **THE REAL BLOCKER WAS ONE SYMBOL AND IT WAS A CLASSIFIER HOLE.** The tree RENAMES guest symbols with
> `#define <plain> <mangled>` (15 lines, all in `OSReset.c`); `port_symusage.py` matched only the
> MANGLED name, so **`PlayRecordCallback_805F7050` — a FUNCTION with 450 PPC bytes / 1 204 asm
> instructions in `src/OSReset.c` — was classified ABSENT and PLACED AS DATA at 0x805F7050**, and that
> placement is what truncated `OSReset.o`'s call. Fixed with an alias table + `base_name()` (**trap
> (IIII)**, and the same hole was one level down, in `port_platform.py`'s provenance bucket, where the
> body sat in "NO body anywhere"). What moved, all measured: data layer **609 = 381 + 225 + 3** (was
> `382 + 224 + 3`; ONE line left `build/defsym_args.rsp`), price list **165 = 160 + 5** (share
> 0.488 % unchanged), `READY 157 / BLOCKED 3` (was 156), identity **229 = RESOLVED 64 + 165** (was
> 228 = 64 + 164, **re-derived by UNION and printed, not edited**), `NEWLY undefined: 0`.
> **The 165 is 164 REAL BODIES + ONE CRT ARTIFACT**: the census link is a `--noinhibit-exec` probe with
> no `main`, so ld falls back to `WinMainCRTStartup` and `crtexewin.c` names `WinMain`; the native link
> defines `main`, so its pass 1 reads 164.
>
> **AND THE SECOND FINDING IS BIGGER THAN THE LINK (trap (GGGG)): THE TREE DEFINES THE HOST RUNTIME'S
> OWN NAMES** — `exit`, `abort`, `malloc`, `free`, `memcpy`, `memset`, `puts`, `strlen` are all defined
> by the 990 tree in the image, so the CRT's `exit()` runs the **GUEST's** `exit`
> (`src/init_user.c:28`), which walks the guest `_dtors` chain at `0x8072D440`. Measured: the first
> native program **booted, returned from `main`, and crashed in `exit` on `call *%rax`** — the boot
> sequence had succeeded and the crash was the exit path. The platform's default halt and the generated
> `main` now end through **`ExitProcess`**, which no guest unit can define. **The other seven are
> UNPAID.**
>
> **THE GUEST NOW STARTS AT A NAMED BODY**: `--call <symbol>` binds through an assembler alias
> (`.set`, no C declaration, so no conflicting-type trap). **`--call OSGetMEM1ArenaLo` → `0x8089B3C0`**
> (the arena the boot harness published into MEM1 one line earlier — a closed loop through the guest's
> own compiled C), and **`--call fn_8061BB70` → `[TLS PLATFORM] HALT: IOS_Close (not native yet)`,
> exit 4** — **the first stub the guest actually reaches, named at run time**, i.e. the brief's item 2
> (b) instrument working. **What is still missing is the ENTRY CHAIN**: `0x80004050` and the `__start`
> scaffold are `asm` with no C body anywhere in the tree.
>
> **Three of the probe's own defects were found by running it** (`g_native_stub_hits` defined twice →
> the link failed on the PROBE; the diagnostic filter matched only `error`/`truncated` so that failure
> printed "1 error line(s)" with the message invisible; `--run` dropped stderr, i.e. the halt line that
> NAMES the stub). **No runner byte moved** — manifests still `21DD1C9A…`, binary still `A305A6E7…`,
> `0 of 2 259` rows, reconcile 2 887, 2 048 / 0 over 51 kinds, `990/990` — so **no gate is owed**; the
> control is `base_next64` (321 000 blks at frames 180 AND 300, shadow 0 differ, exit 0). Detail: §34.

> **§5c.46 AP-FZ (BATCH 24): THE FIRST NATIVE LINK ATTEMPT — AND THE ANSWER IS A LADDER, NOT A
> BODY COUNT. `tools/port_native_link.py` (two-pass: pass 1 ASKS THE LINKER for the gap, pass 2 stubs
> every gap symbol so a stub RECORDS and HALTS rather than returning a value the guest could mistake
> for an answer) links the 990 transformed units + `port/code` + `port/platform` + a generated `main`
> through a RESPONSE FILE (990 objects plus stubs is past the command line).**
> `548 distinct undefined` for the tree alone (605 reference lines) → **`166`** when the DATA layer
> `port_defsym.py` has been deriving all along is fed in (`build/defsym_args.rsp`, 382 `--defsym
> name=0xADDR` options — **they had never been passed to a LINK**, because the three harnesses link
> only the port) plus `_stack_end`/`_stack_addr` → **`164` distinct … AND THEY ARE EXACTLY THE SET
> `port_code_price.py` RANKS.** An independent instrument — the linker — names the same 164 bodies
> the whole crawl has been about, which is the strongest confirmation the price list has ever had and
> means **the crawl and the executable are the same gap: you do not have to finish transliterating to
> get a program, you have to stub 164 and solve ONE THING BELOW THEM.**
>
> **AND THAT ONE THING IS NOT A BODY: `--defsym` puts a guest address in the ABS section and x86-64
> code taking its ADDRESS emits `IMAGE_REL_AMD64_REL32`, which cannot reach `0x8xxxxxxx`** →
> `relocation truncated to fit: … PlayRecordCallback_805F7050` in `OSReset.o`, and `-mcmodel=large`
> alone does not change it. **THE GUEST DATA LAYER CANNOT BE LINKER-FIXED** — the platform maps MEM1
> AT its guest address, so the VALUES are right, but every reference needs a 64-bit ABSOLUTE
> relocation. **Trap (FFFF).** **THE NEXT SESSION'S FIRST TWO HOURS ARE FLAGS, NOT BODIES**
> (`-mno-direct-extern-access`, `-fno-pic`/`-no-pie`, section placement, MSVC
> `/LARGEADDRESSAWARE`-equivalents), and each experiment is a full relink of 990 objects.
>
> **REFUSED: GUESSING AN ENTRY POINT.** The retail entry `0x80004050` and the whole `__start` scaffold
> above `WinMain` are `asm` bodies, and **`WinMain` has no C body anywhere in the tree** (it is one of
> the five `unresolved`). So a native `main` can run map → load → bootinfo → arena and **must STOP**,
> and the probe says so in its own output instead of pretending. **What "start the guest" means at
> that boundary is the real item-(d) design question** — and it is the same question as whether the
> 164 get transliterated or get a translator behind `tls_guest_call`. Detail: §33.
>
> **Nothing else moved**: no `port/` file changed, **NO data symbol** (data layer stays
> `609 = 382 + 224 + 3`), no runner byte, so `port_platform.py`'s identity `228 = 64 + 164`, the
> `2048 / 0 over 51 kinds` comparison and the `990/990` build are all UNTOUCHED by this batch.
>
> **§5c.46 AP-FY (BATCH 23): THE ROOT LANDS AND THE LAST CLOSURE COLLAPSES TO ONE BODY —
> `atn_Model_updateMatrices` (1 036 B, 259 instructions, retail 0x80091684, `src/game_compass.c:437`)
> — its own closure 1 body / 1 036 B → **0 bodies**, and `atn_HUD_projectWorldPoints`'s
> 2 bodies / 1 512 B → **1 / 476 B — ITSELF**, i.e. the ONLY body left in the Phase 1 timeline.**
> `228 = RESOLVED 64 + still-missing 164`, `READY 156 / BLOCKED 3` (share 0.488 %), link 164
> distinct, vectors **91 + 49 + 566**, units 5/5 + 20/20, proto **55 = 55 + 0** with `28 call sites =
> 18 compatible + 10 refused`, data layer **609 = 382 + 224 + 3** (**NO new symbol**), `990/990`,
> **`NEWLY undefined: 0`**, **2048 cases / 0 differing over 51 kinds**. **THE TWO READINGS AGREE
> MECHANICALLY: `build/asm_diff.py` reads 259 = 259 / DIFFERENCES 0** (and 364 = 364 / 0 on AP-FX's
> body) — after THREE FIXES TO THE INSTRUMENT: callee names resolved from `build/symbols.map` plus
> the four DECOMP names the map does not carry, five MWCC macro expansions (`extlwi`/`extrwi`/
> `clrlwi`/`srwi`/`slwi` are all `rlwinm`), and the `lis` halfword's sign. **THE REFUSAL THAT
> EXPIRED**: the root hands `r1+0xa0`/`+0x70`/`+0x40`/`+0x10` to `atn_Matrix_concat` and `r1+0x8` to
> `fn_8009A0F8`/`A2C0`/`910D4`, so the frame is MODELLED — `tls_platform.h` **part 7**,
> `TLS_GUEST_CODE_FRAME = 0x817FF000` (**trap (EEEE)**). **THE ORACLE'S FRAME ALIASED ITS CALLEES'**:
> `r1 = 0x81000000` collided with `o_fn_80090C58`/`o_fn_800910D4`'s temp at `r1+0x08`, and 18 of
> 2 048 differed with EVERY ONE AT `count >= 1` — the shape named the callee (**trap (CCCC)**: a
> modelled frame is a GLOBAL guest address, and two models that share one ALIAS each other). **THE
> MUTATIONS FOUND TWO CASE-SET HOLES**: `r30 = r4 + 0x164 → 0x1c4` read **0 differing** because both
> sub-context words pointed at the SAME block (**trap (DDDD)**) — the `-1` path now has its own block
> with a different loop count and the same mutation reads **24**; and the tracked test's first
> version left `self+0x164+4` POISONED (the pointer `fn_80476130` dereferences) so the suite CRASHED
> (**trap (RR)**), plus two hand-computed expectations were wrong (`out[4]` is the rotation's -1, the
> translation is `out[7]`) — **trap (XX)** ninth/tenth. `r25` is a FIVE-INSTRUCTION UNSIGNED RANGE
> TEST on `area_getAreaId()*0x30` that picks the two halves, and because the area id IS the `r25==0`
> half's non-indexed count, the `huge + idx-NULL` cell is a 0x08000000-iteration hang and is REFUSED
> (**trap (MMM)**). `nr=` — the count of the five RECORDERS the body called — is a compared
> STRUCTURAL observable with a predicted census 16/8/12/4. Detail: §32.
>
> **§5c.46 AP-FX (BATCH 22): THE FOUR-TERM LEAF LANDS — `fn_800910D4` (1 456 B, 364
> instructions, 289 in the loop body) — `atn_Model_updateMatrices`'s closure 2 bodies / 2 492 B →
> **1 / 1 036 B: THE ROOT ALONE**, and `atn_HUD_projectWorldPoints` 3 / 2 968 B → **2 / 1 512 B**.**
> `228 = RESOLVED 64 + still-missing 164`, `READY 156 / BLOCKED 3` (share 0.488 %), link 164
> distinct, vectors **91 + 49 + 551**, units **5/5 + 20/20** (`port/code/compass.c` is a NEW unit),
> proto **54 = 54 + 0** with `28 call sites = 18 compatible + 10 refused`, data layer **609 = 382 +
> 224 + 3** (**NO new symbol**), `990/990`, **`NEWLY undefined: 0`**, **2048 cases / 0 differing over
> 50 kinds**. `fn_800910D4(pp, src, rec, count)` is `fn_80090C58` ONE TERM WIDER on a **0x24** record:
> `A/B/C/D = src[rec[+4/+0xc/+0x14/+0x1c]]` with weights at `+8/+0x10/+0x18/+0x20`, A OVERWRITES
> (stack temp + six `psq_st` pairs), B/C/D accumulate in order, and `*(u32*)r3` advances by 0x30 per
> record (trap (QQQ) again). **THE PROSE NAMES NO TERM** — what fixes the count at FOUR is `addi r5,
> r5, 36` at 0x80091590, and MWCC FUSED the four `fadds` regions so five registers carry two meanings
> each. **THE CITATION INSTRUMENT AT FULL STRENGTH: 289 of 289 loop-body instructions cited, 0
> uncited** (`tools/cite_diff.py`) — its first run read 5 and they were the `psq_l` loads a comment
> had ABBREVIATED into a range, which a regex sees as one citation. Case set: kind 49, `count = m % 4`
> over **40 ordinals** and a QUADRUPLE index table at `(m / 4) % 10`; census predicted and matched
> (**10 / 10 / 10 / 10**, 4 per tuple, `pp = 0x8170E000 + count*0x30` 0 violations, 31 distinct
> payloads = 30 non-zero + the shared count-0 one); **the whole 0x100-byte record block is seeded**,
> and the record's row depends on the RECORD. **A THIRD IMPLEMENTATION (`build/a4_third.py`)
> recomputed all 40 lines / 1 480 words from the operands with 0 mismatches** — its first run read
> 11, all NaN-vs-NaN sign flips, because `cpu.c` substitutes the POSITIVE canonical NaN where x86's
> default is negative (**trap (AAAA)**). **FOUR MUTATIONS MEASURED**: D-term-reads-C-pair 28, dropped
> pointer store 30, dropped C `fadds` 30, one iteration too many 30 — all kind 49 / counts 1-3 — and
> the STRIDE mutation `0x24 → 0x1c` **FAILS the probe run with no differing line**, because a record
> that alternates an INDEX word and a FLOAT word cannot be made safe under a misaligned read (**trap
> (BBBB)**). **AND THE SECOND FINDING: `ble` IS NOT `== 0`** — the new guard is `(s32)count <= 0`
> because the retail is `bc 4,1`; a census found `fn_800909B0` (AP-FT) and `fn_80090C58` (AP-FU)
> both spelling a `ble` as `== 0` while AP-FW's two spell a `bc 12,2` (**`beq`**) and are right, and
> the two bodies' own COMMENTS already said `ble` (**trap (VVV)**: a copied expression drifted from
> the code). Corrected in four places; nothing drivable sees it because the separating cell is a HANG
> (**trap (ZZZ)**). Detail: §31.
>
> **§5c.46 AP-FW (BATCH 21): THE FOCUS PIPELINE LANDS — `fn_8009A0F8` (456 B, 114
> instructions) and `fn_8009A2C0` (464 B, 116) — `atn_Model_updateMatrices`'s closure 4 bodies /
> 3 412 B → **2 / 2 492 B**.** `228 = RESOLVED 64 + still-missing 164`, `READY 156 / BLOCKED 3`
> (share 0.488 %), link 164 distinct, vectors **91 + 49 + 532**, units **5/5 + 19/19**, proto
> **53 = 53 + 0** with `28 call sites = 18 compatible + 10 refused`, data layer **609 = 382 + 224 + 3**
> (**NO new symbol**), `990/990`, **`NEWLY undefined: 0`**, **2048 cases / 0 differing over 49 kinds**.
> Each body slices the caller's records into runs of at most 32, DMAs a run into one of two
> locked-cache buffers (`0xE0001800` and `0xE0001AA0` / `0xE0001BA0`), blends the run the PREVIOUS
> iteration fetched while the next is queued, and waits on the queue once per iteration. **FOUR WORDS
> SEPARATE THEM**: the record stride (0x14 / 0x1c), the second buffer, the blend (`fn_80099F74` two
> terms / `fn_8009A018` three) and the destination (`r3` IS the array / `r3` is the ADDRESS of a
> POINTER WORD — trap (QQQ) again, and its pointer is read AFTER the queue wait). **`rec = base[i] +
> (cursor & 31) * STRIDE` IS NOT A BYTE OFFSET** while the DMA's source is the same word rounded
> DOWN, and **every comparison is SIGNED**. **THE ORACLE REUSED `r5`** — the register the retail keeps
> the DMA's byte count in — so the pipeline's `if` block overwrote the record pointer: **20 of 4 096
> cases differed and every one had `count` 33 or 40**, the only counts that execute that branch.
> **Trap (XXX): a model's register allocation is part of the model, and a branch-dependent bug gives a
> differing set with the BRANCH's shape.** The case's count table `{0,1,2,3,31,32,33,40}` is what makes
> 33 and 40 reach the SECOND buffer and the `(i+1)&1` fold; census predicted and matched
> (**6/5/5/5/5/5/5/5** and **24/17**), `pp = 0x81720000 + count*0x30` on all 82 lines, and **36
> distinct digests over 41 lines = 35 non-zero counts + the one all-poison digest the six count-0
> lines share**. The records are SEEDED INTO THE LOCKED CACHE (no DMA is modelled) with a pattern
> whose period is the stride in words. The borrowed `fn_805ED460`'s harness copy must NOT call the code
> layer — `platform_test`/`boot_test` link `port/platform` only and the first version failed to LINK
> (**trap (YYY)**). Detail: §30.
>
> **§5c.46 AP-FV (BATCH 20): THE TWO LOCKED-CACHE DMA PROGRAMMERS — `fn_805ED400` / `fn_805ED430`
> (36 PPC bytes and 9 instructions each) — and the LINK MOVES for the first time in nine batches:
> 166 distinct → 164, `228 = RESOLVED 64 + still-missing 164`, READY 158 → 156.** They are the callees
> of the COMPILED `fn_805ED460`/`fn_805ED500`, i.e. the last gate in front of the focus pair. Their
> whole observable is the `DMA_U`/`DMA_L` pair. **The batch had to ARBITRATE the `rlwinm` convention
> first** — the mask counts MB..ME FROM THE MSB and the rotate is a left rotate, arbitrated by the LC
> enable (`oris r4,r4,0x100F` → `0x10000000`) and the LC disable (`rlwinm r4,r4,0,4,2` → `&
> 0xEFFFFFFF`) — **and that showed `fn_805ED5A0` read the WRONG FOUR BITS (`>> 8` where the
> instruction is `>> 24`), which `differing: 0` could not see because BOTH sides shared the
> misreading** (**trap (UUU)**: a pair cannot catch a shared misreading; only a third reading of the
> instruction can). Corrected in four places including the report's `ql=` field (**an expression copied
> into the report is a third copy — (VVV)**) and the case seed, whose `q` axis was DEAD and now reads
> 0..15 with the predicted census. Detail: §29.
>
> **§5c.46 AP-FU (BATCH 19): THE LAST RADAR LEAF — `fn_80090C58` (1 148 B, 287 instructions) —
> closure 5 / 4 560 → 4 / 3 412.** The destination is not an argument but a POINTER WORD the body
> reloads three times per record and stores back advanced by `0x30`; the oracle is ONE LINE PER
> INSTRUCTION into `c->fpr[]` because the body has three assignment regions in one iteration (the
> answer to AP-FT's (OOO)/(PPP) is a model of the REGISTER FILE); and the batch added a MEASURED
> instrument — **a transcription can be audited by diffing its own `@0x` citations against
> `port_retail.py`**, and deleting one line from a copy makes it NAME the missing instruction
> (**trap (SSS)**: it catches OMISSIONS, which reading does not). Detail: §28.
>
> **Older banners (AP-FT … AP-FA) are in `git log --oneline -- docs/NEXT_SESSION_TRACK_B.md`**, and
> their per-section records are `docs/PHASE1_CODE_LAYER.md` §27 (AP-FT), §26 (AP-FS), §25 (AP-FR),
> §24 (AP-FQ), §23 (AP-FP) and so on. That history is the record of every decision, refusal and trap;
> this file carries the current state and the traps that still bite.

You are **Track B** (native PC port) for *Project The Maybe(Not) Last Story*. Workspace
`G:\Program\Project The Maybe(Not) Last Story`, branch `track-b`. The destination is a native x86-64
build from decompiled C, not a faster static-recompilation runner.

First: read `docs/PHASE1_CODE_LAYER.md` in full — §1–§8 are AP-FA, §9 AP-FB … §22 AP-FO, §23 AP-FP,
§24 AP-FQ, §25 AP-FR, §26 AP-FS, §27 AP-FT, **§28 AP-FU (the destination that is a POINTER WORD and
the address-citation instrument)**, **§29 AP-FV (the two DMA programmers, the `rlwinm` convention and
the `fn_805ED5A0` correction)**, **§30 AP-FW (the focus pipeline, and the oracle defect the SHAPE of
the differing set named)**, **§31 AP-FX (the four-term leaf, the citation audit at 289 of 289, the
third implementation, and `ble`-as-`== 0` corrected in two bodies)**, **§32 AP-FY (THE ROOT, the
MODELLED STACK FRAME, and the two case-set holes the mutations found)** and **§33 AP-FZ (the first
native link attempt: 548 → 166 → 164, and the RELOCATION wall)** — then
`docs/PHASE1_PLATFORM_MODEL.md` §1–§8 and §12, then
`DEEPSEEK_HARNESS_HANDOVER.md` §5c.46 **AP-FY**, **AP-FX**, **AP-FW**, **AP-FV** and **AP-FU**
(AP-FO, AP-FP, AP-FQ and AP-FZ have no banner there — see the note at the top of this file).

## The one-sentence state

**The runner is untouched and the accepted state is still 2 259 rows** — gate PASS attempt 1
(`logs_ap/gate_b101_penult_ship.log`) at popup `A81F3E35…`, content `54CB46BD…`, handover 1 680, save
1 348 992 / 29 344 B, charge **45 240 597 = ledger** (220 301 745 probes, 2 259 pcs), `[NativeMem]`
**4 631 307 124 / 0 differing / 0 non-RAM**, `[NativePiece]` **207 324 801 calls 0/0/0/0** with the
armed YES line, `[NativeFifo]` **27 655 053 streams / 1 259 363 038 B / 0 differing / 0 skew**,
`[NativeCheck]` 0, no leak, frame block total **37 884 706 with 0 of 118 sampled frames differing**,
binary **`A305A6E7…`** (`logs_ap/exe_batch72.sha256`), manifests **`21DD1C9A…`** on both copies.

**And Phase 1 has moved SIXTY-THREE batches since AP-FC without touching it.** **THE AUTHORITATIVE
NUMBERS ARE THE SIX LINES AT THE TOP OF THIS FILE AND THE BANNER ABOVE; the paragraphs and tables in
this section are HISTORICAL — each was written at its own batch and quotes that batch's counts.** As
of **AP-HB**: the code layer is **`229 = RESOLVED 65 + still-missing 164`** on the TRACKED baseline —
**164 real bodies plus the CRT's `WinMain` fallback** — while the LINK itself reads **181 distinct**
(`NEWLY undefined 17`, all named); **`READY 165 / BLOCKED 15`**, **91 + 49 + 858** vectors, **5/5 +
35/35** units, **989/989** (9 excluded), **0 incompatibles**, **78 = 78 + 0** protos, **`2048 /
differing 0`** over **74 kinds**.
**AND SINCE AP-GA THE NATIVE BUILD EXISTS AND RUNS**: `port_native_link.py --run` links 989 objects +
the port + **180** halt-on-reach stubs and executes the platform's boot sequence, exit 0.
**AND SINCE AP-GC THAT BUILD'S FIRST REAL MEMORY SIDE EFFECT IS LIVE** (the locked-cache DMA), **since
AP-GL the body that EMPTIES that cache is native too** (`LCDisable`), **since AP-GE it runs the GUEST'S
OWN START-UP** (`--entry` walks the DOL's 101 constructors and halts at `__init_cpp_exceptions` BY
NAME), **since AP-GI it runs the GAME'S OWN `main`** (halting at `taskManager_initSystem (not native
yet)`), and **since AP-GF those tools resolve the DECOMP's names correctly** — the decomp's own linker
config, not the rebuild's ELF, is the address table.
**`atn_HUD_projectWorldPoints` and `atn_Model_updateMatrices` both read 0 bodies, `main` is LANDED, and
TWENTY-ONE bodies have followed it** — the last being **`GXSetTexCoordScaleManually` (8 instructions,
AP-HB)**, the third body in `port/code/gx_texture.c` and the batch that PAID (KKKKKK). Phase 1's
timeline is DONE and **`atn_Model_updateAnimation` (4 392 B, 0.292 %) is UNBLOCKED, off the BLOCKED
list, and is still the job** — as a multi-session body, one slice at a time; its closure is now
**167 bodies / 74 688 PPC bytes**. **The next SLICE is `mem_realloc`** (440 B / 110 instructions, all
four of its callees already native) — §5b, priced and with its `TLS_CASE_KINDS` bill measured.

## State you inherit (verify, do not trust)

| item | value |
|---|---|
| runner | **2 259** enabled manifest rows (**335** commented: 113 `UNPROVEN`, 210 `HELD`), `port_split_bl.py --check-rows` **0 of 2 259**, reconcile clean (**2 887** rows defined), binary **`A305A6E731EE612E204EC48E9D67F31D88AA8E9A393D3F23E28CFA97C63648B6`**, manifests **`21DD1C9AED54B2BB80532B96C5DB04D10C74D308BF71C2A3C1B9F00D8BC515C7`** on both, 537 `port/native/fn_*.c` body files |
| gate | **PASS attempt 1**, `logs_ap/gate_b101_penult_ship.log` — **still describes the tree**, because AP-EY … AP-FZ rebuilt nothing the runner links |
| Phase 1 layer | `python tools/port_platform.py` → `platform layer: 5/5` · **`code layer: 34/34`** · **`91 passed, 0 failed`** · **`49 passed, 0 failed`** · **`802 passed, 0 failed`** · `link: 181 distinct` · `CALLED 180 = A 176 + B 1 + C 2 + D 1` · `REFERENCE-ONLY (DATA) 0` · `absent 1` (`WinMain`) · **`229 = RESOLVED 65 + still-missing 164`** · **`NEWLY undefined: 17`** (AP-GI brought 20 in, AP-GJ landed two of them, AP-GK one more and AP-GP's `lbl_8087FEA4` went out again the moment it was placed - so the line is the mechanism working in both directions) (AP-GA re-derived the baseline, and made it TRACKED: `port/link_baseline_ga.txt`, 229 names - the 228 lived in a gitignored artifact and was captured while the data layer still placed a FUNCTION). AP-GC added the 21st unit (`focus_dma.c`) and 12 checks; **AP-GE added the 22nd (`port/code/init_user.c`) and 16**; AP-GL the 27th (`lcdisable.c`) with 8, AP-GM the 28th (`runtime.c`) with 12, AP-GN the 29th (`gx_framebuf.c`) with 10, AP-GO the 30th (`game_model.c`) with 9, **AP-GP the 31st (`vi.c`) with 13, AP-GQ the 32nd (`gx_texture.c`) with 12, and AP-GR a SECOND body in the same unit with 11, AP-GS a FOURTH body in `cocoon_shockwave.c` with 10, **AP-GT the 33rd (`event_cutscene_cam.c`) with 7, AP-GU a SECOND body in the same unit with 8, **AP-GV two more bodies in the same unit with 8, AP-GW the 34th (`gx_light.c`) with 9, AP-GX a FIFTH body in `event_cutscene_cam.c` with 9** |
| native link | `python tools/port_native_link.py [--run] [--call <symbol>] [--entry]` → **pass 1 asks the LINKER for the gap (181 distinct, NO truncated line)**, **pass 2 stubs every gap symbol and LINKS**, and `--run` **executes the platform's boot sequence and prints it**: exit 0, entry 0x80004050, 10 sections, static end 0x808893B0, arena 0x8089B3C0..0x81700000, SDA 0x808856C0/0x808885A0, timebase 60750000 Hz, 163 stubs / 0 reached. **`--call` starts the guest at a named body** (`OSGetMEM1ArenaLo` → 0x8089B3C0; `fn_8061BB70` → `HALT: IOS_Close (not native yet)`). **THE FIRST NATIVE EXECUTION (AP-GA).** The old 548 → 166 → 164 ladder is history; the wall was ONE function placed as data, not a code model, and AP-FZ's (FFFF) is corrected (true for function symbols, false for data). **AP-GC: the build's first REAL memory side effect is live** (the DMA engine), and `port/code/focus_dma.c` is on the skip list because the tree's `OSCache.o` already defines `fn_805ED460` - linking both is `multiple definition` (measured). **AP-GE: `--entry` runs the retail's own start-up order as far as it exists** — platform boot → `__init_user` → `__init_cpp` → the DOL's `.ctors` (101 constructors, printed) → **`HALT: guest call to __init_cpp_exceptions (0x80696578)`**, named by a resolver built from the image's own table |
| code layer | `port/code/`: `tls_ppc_fp.c`, `vec.c`, `mtx.c` (3 bodies incl. `PSMTXConcat`), `gauge.c`, `gx_vertex_cache.c`, `net_sdk_025.c`, `audio_mix.c`, `cocoon_shockwave.c`, `town.c`, `strings.c`, `dungeon.c` (8 bodies + `mem_getAllocSize` + `mem_alloc`), `lockon.c`, `cache.c` (the HID0 trio, `fn_805ED2C0`, `DCZeroRange`, `fn_805ED5A0`, **`fn_805ED400` = LOAD, `fn_805ED430` = STORE** - AP-GC corrected both directions), `depth.c`, `minimap.c`, **`focus.c` (6 bodies: `fn_8009A490`, `fn_8009A504`, `fn_80099F74`, `fn_8009A018`, `fn_8009A0F8`, `fn_8009A2C0`)**, `event_mgr.c`, `radar.c` (4 bodies), **`compass.c` (`fn_800910D4`)**, `tls_guest_call.c`, **`focus_dma.c` (AP-GC: the harnesses' transcription of the tree's COMPILED `fn_805ED460`, excluded from the native link)**, **`init_user.c` (AP-GE: `__init_user` + its `static __init_cpp` — the ENTRY CHAIN; it does NOT define `exit`, which is why `init_user.c` stays excluded)**, `code_test.c` (**802 checks**), `code_cases.h` (**70 kinds**), `oracle_ref.c`, `code_probe.c`, **`runtime.c` (AP-GM: `runtime_clampDouble`, MSL's `__cvt_fp2unsigned`)**, **`gx_framebuf.c` (AP-GN: `fn_80615400`, 20 B - the smallest body)**, **`game_model.c` (AP-GO: `fn_800BDB40`, the setter with a global default)** and **`vi.c` (AP-GP: `fn_80607120`, the change-detecting enqueue)** and **`gx_texture.c` (AP-GQ: `fn_806163C0`, the texture-extent getter)** and **`gx_light.c` (AP-GW:
`fn_80615700`, SIX `stfs` and no return - the first body whose observable is a store EXTENT)**. Headers: `tls_ps.h`, `tls_guest_call.h`, `tls_guest_api.h` (**one prototype per landed body plus the data externs**; a trailing comment after a `;` makes a prototype invisible to the census, so keep declarations bare), `tls_platform.h` (part 6: the locked scratchpad, `tls_platform_dma_u/l`, and AP-GC's decode + `tls_platform_lc_dma` engine + transfer counter) |
| the host names | `python tools/port_host_names.py [--check]` -> **CHECK: PASS**: 2 870 tree-defined external names, 56 host-infrastructure references, **0** of them served by the tree; only **`exit`** of AP-GA's eight is tree-defined, and it no longer is - `build/native.exe`'s `exit` is the **CRT's** again (`0x140002ae88`), proven behaviourally by `build/host_exit_probe.c` (a `main` that returns: **0xC0000005** before, **0** after) |
| the proof | `python tools/port_code_check.py` → `cases compared: 2048 ; differing: 0` (**70 kinds**) · **`python build/a6_shape.py <out>`** → the shape census (70 kinds at 29/30, the bare-payload kind set, and every kind's cell census against ITS formula) · **`python build/a6_third.py`** → a third implementation of kind 51's every field, 76 lines / 0 mismatched (38 ordinals x 2 files) · **`python build/a12_third.py`** → kind 57's every field, **70 compared / 0 mismatched**, with its own SENSITIVITY line (the swapped-constants reading is wrong on 12 of 70) · **`python build/a6_mutations.py`** → 8 / 26 / 38 / 38 / 38 differing · **`python build/a12_mutations.py`** → **6 / 2 / 4 / 6 / 6 / 21** differing · **`python build/a13_third.py`** → kind 58 with the field mask DERIVED from MB/ME, **68 compared / 0 mismatched** (sensitivity: the MSB fold is wrong on 42 of 68) · **`python build/a13_mutations.py`** → **21 / 17 / 17 / 12 / 34 / 21** differing (CASES, not lines - §47.2) · **`python build/a14_third.py`** → kind 59, **68 compared / 0 mismatched**, 16 of 16 cells (sensitivity 8 of 68) · **`python build/a14_mutations.py`** → **4 / 5 / 18 / 5 / 34 / 34** differing · **`python build/a15_third.py`** → kind 60, **66 compared / 0 mismatched**, 32 of 32 cells, and it PARSES THE RETAIL TEXT ITSELF (displacements, `ori` mask, BO/BI) and re-derives `_SDA_BASE_` from `orig/main.dol`; sensitivity **16 / 24 / 20 of 66** = exactly 8 / 12 / 10 cases · **`python build/a15_mutations.py`** → **8 / 17 / 10 / 12 / 17 / 17** differing, every one agreeing with a COMPUTED prediction (it simulates the lattice; it does not restate the numbers) · **`python build/a16_third.py`** → kind 61, **66 compared / 0 mismatched**, 12 of 12 cells, and it reads BOTH retail streams (`fn_806163C0` AND its sister `fn_806163E0`), derives both masks from MB/ME, PROVES the source-bit partition and PROVES the final clamp is the identity over all 1 024 reachable values; sensitivity **48 / 26 / 38 / 66 / 66 of 66** · **`python build/a16_mutations.py`** → **24 / 33 / 13 / 0 / 19 / 33**, the 0 being the DEAD instruction, every one agreeing with a COMPUTED prediction · **`python build/a17_third.py`** → kind 62, **64 compared / 0 mismatched**, 12 of 12 cells, re-deriving both masks and re-proving the partition and this body's dead clamp; sensitivity **42 / 48 / 26 / 64 / 64 of 64** · **`python build/a17_mutations.py`** → **21 / 24 / 32 / 13 / 0 / 29**, the 0 being the DEAD instruction again, every one agreeing with a COMPUTED prediction · **`python build/a18_third.py`** → kind 63, **64 compared / 0 mismatched**, 16 of 16 cells, deriving both displacements and the `lbz` width from the text and comparing the SIBLING; sensitivity **28 / 32 / 24 / 28 / 28 of 64** · **`python build/a18_mutations.py`** → **14 / 16 / 12 / 14 / 14 / 12**, every one agreeing with a COMPUTED prediction · **`python build/a19_third.py`** → kind 64, **62 compared / 0 mismatched**, 16 of 16 cells, parsing ALL FOUR bodies and asserting the 4-byte stride and the non-monotone address order; sensitivity **28 / 28 / 28 / 24 of 62** · **`python build/a19_mutations.py`** → **14 / 14 / 14 / 12 / 12 / 16**, M1–M3 being the three SIBLING bodies verbatim · **`python build/a20_third.py`** → kind 65, **62 compared / 0 mismatched**, 16 of 16 cells, deriving THIS body’s displacement from its own text; sensitivity **28 / 28 / 28 / 24 of 62** · **`python build/a20_mutations.py`** → **14 / 14 / 14 / 12 / 12 / 16**, M2 being the sibling AP-GT landed one batch earlier · **`python build/a21_third.py`** → kinds 66 and 67, **60 compared each / 0 mismatched**, 16 of 16 cells each, parsing ALL FOUR streams and deriving each kind’s displacement from its own text; sensitivity 28 / 28 / 28 / 24 each · **`python build/a21_mutations.py`** → **TWELVE mutations, 14 / 14 / 14 / 12 / 12 / 16 on EACH**, every one agreeing with a COMPUTED prediction · `frsqrte`: of 4 096 sampled positive inputs the project's estimate model and an exact 1/sqrt differ in the ESTIMATE for 1 794 and after the caller's Newton step for 177 |
| the prototypes | `python tools/port_code_proto.py` → **74 implemented = 74 defined + 0** · call sites **29 = compatible 18 + refused 11 + unclassified 0** · **0 incompatibles** · **0 header promises** · 1 RETURN-TYPE (`game_map.c:37`). The 6 argument-less refusals are `game_stage_bgm.c:207`, `game_quest_reward.c:108`, `game_drv_gx_tex_cache.c:177`, `game_net_sdk_025.c:173`, `game_depth.c:211`, `:218`; the 4 new ones are `fn_805ED400`/`fn_805ED430` at `OSCache.c:55/58/72/75` — **"the unit has no visible prototype"**, which is a SCANNER limitation, not a type conflict (`include/revolution/os/OSCache.h:24` declares them and the tree compiles). **The AP-FL…AP-GP bodies have NO call site at all** (called only from `asm` bodies, or by nothing at all: `__init_user` is called by `__start`, which has no body) — and the scanner is COMMENT-BLIND. **AP-GP's `fn_80607120` is the first body whose HEADER prototype differs from the tree's RETURN type** (`u32` against two `extern void` declarations) and it still reads `RETURN-TYPE 0`: both tree declarations are INERT, so the difference lands in the inert bucket - which is the measurement that says "an inert declaration cannot break a link" rather than an assumption |
| data layer | `python tools/port_defsym.py --from build/link_undefined.txt --from build/link_undefined_platform.txt --from port/defsym_extra.txt --map build/symbols.map --rsp build/defsym_args.rsp` → **census 642 = placed 397 + CODE 242 + unresolved 3** (AP-GA moved ONE symbol, `PlayRecordCallback_805F7050`, from DATA to CODE; **AP-GE placed ONE, `_ctors`**, MAP bucket 9 → 10; **AP-GP placed ONE, `lbl_8087FEA4`** - the latch of `fn_80607120`, which is in NEITHER link's undefined list because its only two readers are removed `asm` blocks, so `port/defsym_extra.txt` is the only authority that can hold it), **387 from the name (376 `lbl_*` + 11 `<name>_<ADDR>`) + 10 from the map**, **11 suffix cross-checks: 11 agree / 0 conflict**, all 397 in MEM1, 397 lines in the rsp. The `6D73C09F…` value the earlier briefs quoted is **NOT reproducible by any tool in the tree** — treat the CENSUS as the fixed point. **`port/defsym_extra.txt` is TRACKED and must stay complete** (AP-FG trap (b)) |
| the queue as a graph | `python tools/port_boot_order.py` → **181 missing** (180 bodies + the CRT's `WinMain` fallback), **READY 165 / BLOCKED 15** (AP-GF: it was **157 / 3** while three addresses pointed at other functions — the graph is built BY ADDRESS, so it inherits every address error), **`of the missing: 21 are on the entry path`** (AP-GI: `main` is ON it and its 20 callees are in the gap), **deepest `dungeon_initGlobalContext` at layer 3**, **100 of 184 are CALLED somewhere in the retail text**, addresses resolved **config 26 / map 1 / name 156**. The `.tsv` it used to prefer is now a HINT unless its verdict is a real derivation (**`NOT-FOUND` is not a correction**). Fan-in still **`fn_80716420`**. 5 unresolved: `IOS_Close`, `IOS_Ioctl`, `WinMain`, `dvd_prepareDriveReset`, `net_listRemoveNode` |
| the closure pricer | `python tools/port_chain.py <symbol>` → the transitive closure from the `asm` bodies. **`atn_HUD_projectWorldPoints` reads 0 bodies (AP-GG landed it), `atn_Model_updateMatrices` 0** and **`atn_Model_updateMatrices` 0 bodies**, with `DCZeroRange`, `PSMTXConcat`, `atn_Matrix_copy`, `atn_Matrix_concat`, `fn_80099F74`, `fn_8009A018`, `fn_8009A0F8`, `fn_8009A2C0`, `fn_8009A490`, `fn_8009A504`, `fn_80476130`, `fn_80090834`, `fn_800908FC`, `fn_800909B0`, `fn_80090C58`, `fn_800910D4`, `fn_805ED460` and `fn_805ED5A0` reached-and-native. **This is the tool the last FIFTEEN batches were chosen by.** It prices `asm` bodies only: a COMPILED callee is listed under "OUTSIDE src/'s asm bodies" and is **not** priced. **AP-GX: `atn_Model_updateAnimation`'s closure reads `171 body/bodies to write`, `74 816` PPC bytes (180 / 75 068 when `main` landed; 173 / 74 876 after AP-GV; every batch since takes exactly its own bytes out - AP-GW took 28 and AP-GX 32)** - and the reached-and-already-native list now carries `fn_80615700` beside `fn_80615400`, `fn_80607120`, `fn_800BDB40`, `LCDisable`, `runtime_clampDouble`, `msl_releaseRefCount` and the rest** |
| the retail reader | `python tools/port_retail.py <addr> <bytes> [--follow]` → a function's retail instruction stream with its `bl`/`b` targets named. **This is the SECOND READING the method requires** |
| the entry chain (AP-GE) | `python tools/port_entry_chain.py` → **11 bodies / 3 496 B** from the boot vector, `__init_user` now reading **native** instead of INVISIBLE, and a second section for **the `.ctors` table: DOL data2 0x8072D2A0, 101 non-zero words, first NULL 0x8072D434, first body `__init_cpp_exceptions` (0x80696578), 13 `native` / 88 `INVISIBLE`**. The 101 are reachable through NO `bl` in the image, so this section is the only static instrument that sees them (trap (PPPP)). `build/ctors_probe.py` derives the same census from `build/guest_image.mem1`; `code_test.c`'s `test_init_user()` re-measures it off the LOADED image; `port_native_link.py --entry` reaches the first one at RUN TIME |
| address provenance | `python tools/port_bytes.py` → **`name 156 / map 1 / config 26 / ELF 0`** (AP-GF: the DECOMP'S OWN LINKER CONFIG `config/symbols.txt` is now a source, and it settles the addresses the rebuild ELF got wrong - the "14 UNVERIFIED ELF addresses" these briefs quoted since AP-EY is **zero**). `port_boot_order` no longer prints its WARNING. **`build/symbols.map` has NO `PSMTX*`/`atn_Matrix_*` entry at all** — AP-FL located its three bodies from the instruction stream |
| code layer, priced | `python tools/port_code_price.py [--check-addresses]` → **181 = 180 with a chunk label + 1 with NEITHER (WinMain)**, total measured share **0.526 %** (the tracked inventory snapshot) or **0.503 %** (the newer `logs_ap/coverage.tsv` - **the tool prints the divergence**), of which **0** is left in a runner port body. The table now prints each symbol's ADDRESS, resolved `fn_<ADDR>` → `symbols.map` → **`config/symbols.txt`** → `config-base` → the ELF as a counted fallback (**0 names now**). Top: `fn_80209960` 0.026 %/2 560 B and `fn_802150F0` 0.015 %/4 944 B (AP-GG REMOVED the 476-byte head, so **everything left is under 0.026 %**). **`--check-addresses` reads 26 checked / 0 FAILED**, and it tests the body's EXTENT (`blr` at `addr+size-4`), not merely that something exists there (trap (SSSS)). **This list is the LINK's undefined set, so it CANNOT see a body called only from `asm`** |
| cheapest closures | `bloom_processPasses` 2/1 460 · `fn_8022A930` 7/5 696 · `fn_80209960` 7/5 696 · **`atn_HUD_projectWorldPoints` 0 bodies - LANDED** · `dialog_renderWindow` **460 bodies** · `quest_updateFlow` **493 bodies** |
| image | `orig/main.dol` is the load source (retail, 8 178 976 B, entry 0x80004050, 10 sections, bss 0x807C66C0 + 0xC2CF0 = 0x808893B0). `build/SLSEXJ/main.elf` is the decomp's REBUILD and is **NOT the load source and NOT an address table** |
| derived boot values | `_stack_end` 0x808893B0, `_stack_addr` 0x808993B0, `_db_stack_addr` 0x8089B3B0, `__ArenaLo` 0x8089B3C0, `__ArenaHi` 0x81700000, `_SDA_BASE_` 0x808856C0 (r13), `_SDA2_BASE_` 0x808885A0 (r2) |
| the locked scratchpad | **0xE0000000 + 64 KiB, mapped**; 512 tags of 32 B; `tls_platform_lc_dcbz_l` is cpu.c's `ppc_dcbz_l`; a machine check there is a NAMED FATAL. `dcbz` (NOT `_l`) has **no cpu.c model** — the reference is the chunk's inline rendering (§25.5). **HID2's queue field is bits 24..27 = `(HID2 >> 24) & 0xF`** (AP-FV corrected this; it was 8..11 for two batches) - **and AP-GC's engine DRAINS it on every transfer** |
| the DMA engine (AP-GC) | `tls_platform_set_dma_l` decodes `DMA_U`/`DMA_L` and runs `tls_platform_lc_dma(lc, mem, blocks, load)` SYNCHRONOUSLY: `DMA_U` = the main-memory PHYSICAL address (27 bits) + count bits 2..6, `DMA_L` = the LOCKED CACHE + count bits 0..1 + enable (bit 1) + direction (bit 4, 1 = LOAD), `blocks` 7 bits with **0 = 128**, 32 bytes per block. `fn_805ED400` LOADS and `fn_805ED430` STORES - **the opposite of what every file said until AP-GC.** The tags are NOT touched by a transfer; a run outside the scratchpad or into uncommitted memory is a NAMED FATAL; `tls_platform_dma_transfers()` is the counter the case publishes as `xt=`. Detail: `docs/PHASE1_PLATFORM_MODEL.md` §13 |
| endianness | `port_endian.py --scan` → `1051 + 10 + 79 == 1140` (pass 1), `51 + 13 + 10 == 74` (pass 2), `296 = 193 + 103 + 0` (pass 3); `port_build.py --be --endian-scan` → **989/989, 9 excluded**, and the build PRUNES stale objects (AP-GD, trap (NNNN): it never cleaned its output directory while every consumer globs it) |
| excluded units (9) | `memcpy.c`, `memset.c`, `msl_c.c`, `msl_cpp.c`, `OSError.c`, `__init_hardware.c`, `OSAlarm.c`, `OSContext.c`, **`init_user.c`** (AP-GD: it exports only `exit`, which nothing in the tree calls and which SHADOWED the CRT's - `tools/port_host_names.py` asserts all four protecting units are still listed) |
| held rows | all 335 measured on this tree, 0 of 319 dispatch (AP-EW, two gates, ledger bit-identical). `hold_cause.py`'s buckets are SCREENING HINTS, not causes |
| row board | **content-blocked**: `partial_gap.py` reads 0 appendable rows on all 165 remaining partial functions. The lever is targeted input or a save-state |
| dispatch-weighted progress | `port_progress.py --coverage`: every piece **29.11 %** (60.03 % without the idle loop), some piece **40.34 %** (83.20 %) — unchanged by every Phase 1 session, because Phase 1 is not the runner |

## Do first — one control run, and believe it before anything else

```powershell
pwsh -NoProfile -File logs_ap\perf\cadence_run.ps1 -Tag base_next74 -Frames 900
```

`TLS_*` is scrubbed by the script; take `logs_ap/HOST.lock`, delete it after, ONE `tls_runner` at a
time (`Get-Process` first). **Accepted reference**: frame 180 AND frame 300 both read **321 000 blks**,
frame 300 CPU low-teens / high-teens ms, shadow **0 page(s) differ**, exit 0, ~30–35 s. **Every
control in this series has read exactly that** (`base_next45` … `base_next54`, `base_next56`,
`base_next59`, `base_next61`, `base_next64`, `base_next65`, `base_next66`, `base_next67`, `base_next68`; `base_next57`/`base_next58`/`base_next60`/`base_next62`/`base_next63` were
left unused by sessions that moved no runner byte): the newest read **321 000 at both frames**, shadow
**0 page(s) differ**, exit 0, ~37 s, `[AuroraPublish]` 500 frame(s) / 233 draw(s) / 16 copy cmd(s) / failures 0. **A slow host is
NOT a defect: the block counts and the shadow are the readings that do not move.** A 900-frame run
cannot read the handover or vtx2100: **READ THE FRAME ROWS**, not the RENDER/STALL tag.

## Then verify the inherit, and stop if any disagrees

```powershell
git log --oneline -4                         # HEAD is the AP-GV batch (BATCH 46), which CARRIES this brief; under it are AP-GU (45), AP-GT (44) and AP-GS (43). If the newest commit is not AP-GV, STOP and re-read this file - the batch numbers move every session and this line is the one that goes stale first.
python tools/port_split_bl.py --check-rows   # 0 of 2259
python tools/port_reconcile_rows.py          # clean (2887 rows defined)
Get-FileHash port\native\manifest.tsv, build\manifest_full.tsv   # 21DD1C9A… on both
Get-FileHash build\recomp\tls_runner.exe     # A305A6E7… = logs_ap\exe_batch72.sha256
python tools/port_endian.py --scan           # 1140 / 74 / 296 and THREE identities that add up
python tools/port_image.py                   # the retail DOL census, the stack derivation, the SDA pair
python tools/port_platform.py                # 5/5 + 34/34, 91 + 49 + 802, link 181 distinct, CALLED 180 = A176+B1+C2+D1, identity 229 = 65 + 164, NEWLY undefined: 17 (all named)
python tools/port_code_check.py              # cases compared: 2048 ; differing: 0  (70 kinds)
python build/a6_shape.py build/code_check/probe.out   # SHAPE CENSUS: PASS (70 kinds, per-kind 29/30 ; every kind's census checked against ITS formula)
python build/a12_third.py                    # THIRD READING (kind 57): 70 compared, 0 mismatched ; sensitivity 12 of 70
#  NOTE: every a1x/a2x reading and mutation count BELOW was measured at the TLS_CASE_KINDS of ITS batch,
#  and the ordinal count is a function of that constant (trap (IIIII)) - so a reading re-run today reads a
#  DIFFERENT number of cases while still being 0-mismatched. That is expected, not a regression.
python build/a12_mutations.py                # 6 / 2 / 4 / 6 / 6 / 21 differing
python build/a13_third.py                    # THIRD READING (kind 58): 68 compared, 0 mismatched ; the mask DERIVED from MB/ME
python build/a13_mutations.py                # 21 / 17 / 17 / 12 / 34 / 21 differing (CASES, not lines)
python build/a14_third.py                    # THIRD READING (kind 59): 68 compared, 0 mismatched, 16 of 16 cells
python build/a14_mutations.py                # 4 / 5 / 18 / 5 / 34 / 34 differing
python build/a15_third.py                    # THIRD READING (kind 60): 66 compared, 0 mismatched, 32 of 32 cells ; it PARSES the retail text and re-derives _SDA_BASE_ from orig/main.dol ; sensitivity 16 / 24 / 20 of 66
python build/a15_mutations.py                # 8 / 17 / 10 / 12 / 17 / 17 differing, EVERY ONE agreeing with a COMPUTED prediction
python build/a16_third.py                   # THIRD READING (kind 61): 66 compared, 0 mismatched, 12 of 12 cells ; reads BOTH retail streams, PROVES the source-bit partition and the DEAD clamp ; sensitivity 48 / 26 / 38 / 66 / 66 of 66
python build/a16_mutations.py               # 24 / 33 / 13 / 0 / 19 / 33 differing - the 0 is the DEAD instruction, every one agreeing with a COMPUTED prediction
python build/a17_third.py                  # THIRD READING (kind 62): 64 compared, 0 mismatched, 12 of 12 cells ; re-derives both masks and re-proves the partition ; sensitivity 42 / 48 / 26 / 64 / 64 of 64
python build/a17_mutations.py              # 21 / 24 / 32 / 13 / 0 / 29 differing - the 0 is the DEAD instruction again, every one agreeing with a COMPUTED prediction
python build/a18_third.py                  # THIRD READING (kind 63): 64 compared, 0 mismatched, 16 of 16 cells ; derives both displacements and the `lbz` width ; sensitivity 28 / 32 / 24 / 28 / 28 of 64
python build/a18_mutations.py              # 14 / 16 / 12 / 14 / 14 / 12 differing, every one agreeing with a COMPUTED prediction
python build/a19_third.py                  # THIRD READING (kind 64): 62 compared, 0 mismatched, 16 of 16 cells ; parses ALL FOUR bodies ; sensitivity 28 / 28 / 28 / 24 of 62
python build/a19_mutations.py              # 14 / 14 / 14 / 12 / 12 / 16 differing, M1-M3 the three SIBLING bodies verbatim
python build/a20_third.py                  # THIRD READING (kind 65): 62 compared, 0 mismatched, 16 of 16 cells ; derives THIS body’s +108 from its own text ; sensitivity 28 / 28 / 28 / 24 of 62
python build/a20_mutations.py              # 14 / 14 / 14 / 12 / 12 / 16 differing, M2 being the sibling AP-GT landed one batch earlier
python build/a21_third.py                  # THIRD READING (kinds 66, 67): 60 compared each, 0 mismatched, 16 of 16 cells each ; parses ALL FOUR streams ; sensitivity 28 / 28 / 28 / 24 each
python build/a21_mutations.py              # TWELVE mutations, 14 / 14 / 14 / 12 / 12 / 16 on EACH, every one agreeing with a COMPUTED prediction
python build/a6_third.py                     # THIRD READING: 74 compared, 0 mismatched
python build/a6_mutations.py                 # 8 / 26 / 37 / 37 / 37 differing (the case set's POWER)
python build/a6_stride_third.py              # predicted 26 of 37 — the measurement, DERIVED
python build/a7_third.py                     # THIRD READING (kind 52): 76 compared, 0 mismatched
python build/a7_mutations.py                 # 24 / 15 / 3 / 3 / 35 / 9 / 24 / 0 differing
python build/a8_third.py                     # THIRD READING (kind 53, guest_main): 74 compared, 0 mismatched
python build/a8_mutations.py                 # 37 / 37 / 37 / 24 / 37 / 37 / 37 / 24 / 12 differing
python build/a9_third.py                     # THIRD READING (kind 54, the INIT): 74 compared, 0 mismatched
python build/a9_mutations.py                 # 37 / 37 / 37 / 37 / 37 differing, and M6 a CRASH
python build/a10_third.py                    # THIRD READING (kind 55): 72 compared, 0 mismatched
python build/a10_mutations.py                # 36 / 12 / 8 / 4 / 6 / 12 differing
python build/a11_third.py                    # THIRD READING (kind 56): 70 compared, 0 mismatched
python build/a11_mutations.py                # 35 / 17 / 24 / 35 differing
python build/asm_diff.py src/game_event_cutscene_actor.c main build/retail_main.txt 0x80479A18   # 290 = 290 ; DIFFERENCES 65, ALL name-vs-encoding
python tools/cite_diff.py port/code/main.c 0x80479A18 0x80479A18 0x80479E9C                       # 290 cited ; UNCITED 0
python tools/cite_diff.py port/code/field.c 0x800844D8 0x800844D8 0x80084680                       # 107 cited ; UNCITED 0
python tools/cite_diff.py port/code/field.c 0x80084A78 0x80084A78 0x80084C20                       # 107 cited ; UNCITED 0
python tools/cite_diff.py port/code/msl_cpp.c 0x806952C4 0x806952C4 0x80695338                     # 30 cited ; UNCITED 0
python build/asm_diff.py src/msl_cpp.c msl_releaseRefCount build/retail_msl_sorted.txt 0x806952C4     # 30 = 30, 2 name-vs-encoding
python tools/cite_diff.py port/code/lcdisable.c 0x805ED3D0 0x805ED3D0 0x805ED3F4                   # 10 cited ; UNCITED 0
python build/asm_diff.py src/OSCache.c LCDisable build/retail_lcdisable_sorted.txt 0x805ED3D0        # 10 = 10, 2 name-vs-encoding
python build/asm_diff.py src/game_field.c mem_free build/retail_mem_free_sorted.txt 0x800844D8       # 107 = 107, 18 name-vs-encoding
python build/asm_diff.py src/game_field.c field_initGridPoints build/retail_field_initGridPoints_sorted.txt 0x80084A78   # 107 = 107
python build/asm_diff.py src/vi.c fn_80607120 build/vi_retail.txt 0x80607120                    # 8 = 8 ; DIFFERENCES 5, ALL the instrument's (4 x .sda21 spelling + `beqlr` vs `bclr 12,2`)
python tools/cite_diff.py port/code/vi.c 0x80607120 0x80607120 0x8060713C                        # 8 cited ; UNCITED 0
python tools/port_code_proto.py              # 74 = 74 + 0 ; call sites 29 = 18 + 11 refused ; 0 incompatibles ; 1 RETURN-TYPE (game_map.c:37)
python tools/port_chain.py atn_HUD_projectWorldPoints   # 0 bodies — LANDED (AP-GG)
python tools/port_chain.py atn_Model_updateMatrices     # 0 bodies to write
python tools/port_chain.py main                         # 3 823 bodies — the CRAWL's number, not the link's
python tools/port_chain.py InitMetroTRK_BBA             # 133 bodies — REFUSED as an entry-chain batch
python tools/port_boot_order.py              # 184 missing (183 + the CRT's WinMain), READY 165 / BLOCKED 15 ; 21 ON the entry path (main's callees) ; 100 of 184 called somewhere
python tools/port_entry_chain.py             # 11 bodies ; __init_user native ; .ctors 101 / 13 native / 88 INVISIBLE
python tools/port_code_price.py              # the ranked 184 (183 bodies + WinMain), each with its ADDRESS
python tools/port_code_price.py --check-addresses   # 26 checked / 0 FAILED - `blr` at addr+size-4, not just "a label exists"
python tools/port_bytes.py                   # name 156 / map 1 / config 26 / ELF 0
python tools/port_build.py --src port/generated/c_only_be --out build\port_be --be --endian-scan   # 989/989, 9 excluded
python tools/port_host_names.py --check    # PASS: no host-infrastructure reference is served by a tree body,
                                             # the four protecting units are still EXCLUDED, no guest body
                                             # shadows the CRT's exit, both host exit paths use ExitProcess
python tools/port_native_link.py --run       # pass 1: 181 distinct, NO truncated line ; LINKED (180 stubs) ; the boot report, exit 0
python tools/port_native_link.py --run --call OSGetMEM1ArenaLo   # guest call -> 0x8089B3C0
python tools/port_native_link.py --run --call fn_8061BB70        # HALT: IOS_Close (not native yet), exit 4
python tools/port_native_link.py --entry     # .ctors 101 constructor(s) ; HALT at __init_cpp_exceptions (0x80696578)
python tools/port_native_link.py --run --call guest_main   # RUNS THE GAME'S OWN main ; HALT at taskManager_initSystem (not native yet)
```

`tools/invariant.ps1` arms nothing by itself — `gate_once.ps1` sets
`TLS_NATIVE_CHARGE=1;TLS_NATIVE_CHECK=1;TLS_NATIVE_SELFTEST=1;TLS_NATIVE_LEDGER=1;TLS_NATIVE_REGS=1`.
A bare invocation measures a different timeline that fails 3/3 plausibly. **No gate is owed for Phase
1 work** — it is a compile pass rate and a census identity, not a picture. Any ROW batch still owes
the full gate, and the next free exe_batch number is **73** (AP-GC moved no runner byte either).

## Next work, in order

**0. WHAT THIS BRIEF INHERITS IS A CHANGED SHAPE: PHASE 1'S TIMELINE IS STILL DONE, THE ENTRY CHAIN'S
LAST BODY IS WRITTEN, AND WHAT IS NOW ON THE TABLE IS ITS 20 CALLEES.** AP-GI landed `main`
(`guest_main`, `port/code/main.c`), so the code layer's gap is **181 distinct** and **17 of the missing
are ON THE ENTRY PATH** (was 1) - `main` is on it and its callees are in the gap, which is the first
time the entry path has had more than one body in front of it. The order below is what that implies.

**1. `atn_Model_updateAnimation` — UNBLOCKED, AND TO BE TAKEN ONE SLICE AT A TIME.** All of its named
blockers are now native: `mem_free` + `field_initGridPoints` (AP-GJ, 107 instructions each),
`msl_releaseRefCount` (AP-GK, 30), `LCDisable` (AP-GL, 10), and AP-GM/AP-GN/AP-GO/AP-GP/AP-GQ then
MEASURED the chain and took five of its leaves (plus AP-GR, which the closure never named, and AP-GS, which is on it): `runtime_clampDouble` (23, MSL's `__cvt_fp2unsigned`),
`fn_80615400` (5, the smallest body in the layer), `fn_800BDB40` (6, a setter with a global default),
`fn_80607120` (8, the change-detecting enqueue, and the batch that found the CONSUMER of the flag word
it sets), `fn_806163C0` (5, the texture-extent getter whose `asm_diff` reads ZERO differences and
whose last instruction is provably DEAD) and `fn_806163E0` (5, the SISTER, which completes the pair and
was chosen by the PARTITION rather than by the closure). The body itself is **0x800BDBC8, 4 392 B ≈ 1 098 instructions,
0.292 % — the largest single item left** — with **69 `bl` sites to 25 targets (12 now native, 0 in the
gap, 13 NEITHER), 9 INDIRECT dispatch sites and 11 UNPLACED data words** (AP-GM fixed the price tool;
the brief said 15 for four batches). **Its CLOSURE is now 172 bodies / 74 848 PPC bytes.** A multi-session body by every
measure, so item 2's rule applies — take the cheapest SLICE, not the body.

**AND THE CHAIN HAS NO LEAF LEFT UNDER 40 BYTES, measured with the corrected tool** — the pattern that
has now paid SIXTEEN times (LCDisable 40 B, msl 120 B, `runtime_clampDouble` 92 B, `fn_80615400` 20 B,
`fn_800BDB40` 24 B, `fn_80607120` 32 B, `fn_806163C0` 20 B, `fn_806163E0` 20 B,
`atn_LoadHandle_getStatus` 28 B, `fn_80477FA4`/`FC0`/`FDC`/`FF8` 28 B each, `fn_80615700` 28 B,
`fn_80478198` 32 B). What is left at the
bottom of the chain, priced by
`port_body_price.py`, all with **0 callees, 0 indirect sites and 0 data references**:

| callee | bytes / insns | `bl` sites | indir | data (unplaced) | note |
|---|---|---|---|---|---|
| ~~`fn_806163E0`~~ | 20 B / 5 | 0 | 0 | 0 | **LANDED - AP-GR** (§51): the sister, so the pair of ten-bit extents is COMPLETE. **Not on the chain** - this slice was chosen by a PARTITION, not by the closure |
| ~~`atn_LoadHandle_getStatus`~~ | 28 B / 7 | 0 | 0 | 0 | **LANDED - AP-GS** (§52): the LoadHandle family’s fourth member, a CITATION SHIFT from `getName` with ONE statement changed twice (offset and width) |
| ~~`fn_80615700`~~ | 28 B / 7 | 0 | 0 | 0 | **LANDED - AP-GW** (§56): SIX consecutive `stfs` and no return - the first kind whose answer is SIX WORDS and the first body whose observable is a store EXTENT. **`fn_806159A0` (28 B) is still open** |
| ~~`fn_80477FA4`~~ | 28 B / 7 | 0 | 0 | 0 | **LANDED - AP-GT** (§53): the first of FOUR ADJACENT 28-byte bodies (+96/+100/+104/+108, a 4-byte-stride window whose address order is not its field order) |
| ~~`fn_80477FC0`~~ | 28 B / 7 | 0 | 0 | 0 | **LANDED - AP-GU** (§54): the family’s +108 member, and the batch that established SHARED BLOCK / SEPARATE KINDS |
| ~~`fn_80477FDC`~~ / ~~`fn_80477FF8`~~ | 28 B / 7 | 0 | 0 | 0 | **LANDED - AP-GV** (§55): the family’s +96 and +104 members, landed as a PAIR. **ALL FOUR MEMBERS OF THE WINDOW ARE NOW NATIVE** |
| **the next slice is `GXInitLightDistAttn`** | **36 B / 9** | **0** | **0** | 0 / **0** | `GXLight.c`, 0x80615D20. **IT COMES WITH A NAME DECISION, and (GGGGGG) is why**: `config/symbols.txt` calls this address `GXInitLightDistAttn` while `build/symbols.map` calls it `fn_80615D20`, and the retail's own 71 call sites pass a SMALL INTEGER in r3 (`li r3, 0x1`) with nothing in f1..f3 - which the SDK's 4-argument light API cannot accept. The body is a TWO-FIELD GX STATE SETTER: `lwz r4,376(r2)` (`__GXData`, placed since AP-EX), `rlwimi r0,r3,4,25,27` into `+0x254`, then `oris 0x0100` / `ori 0x0004` into `+0x5FC` - **the AP-GN shape TWICE in one body**, a rotate whose source bits are r3's 21..23 (not 25..27), and a data word a case must own. The batch must say which name it uses and why (§57.3's view: the tree's vocabulary wins, the SDK reading is recorded as unsupported) |
| `GXSetTexCoordScaleManually`, `GXSetCurrentMtx`, `fn_806159A0` | 32 B | 0 | 0 | 0 | the next tier |
| `mem_realloc` 0x800846FC | 440 B | 8 -> 4 (ALL native) | 0 | 1 / **0** | a THIRD copy of the allocator with a DIFFERENT frame (`stwu -32`, r29/r30/r31, two arguments, tail passes r30 as `fn_800832AC`'s fourth argument) - NOT a citation shift |
| ~~`fn_80615400`~~ | 20 B / 5 | 0 | 0 | 0 | **LANDED - AP-GN** (§47) |
| ~~`fn_800BDB40`~~ | 24 B / 6 | 0 | 0 | 0 | **LANDED - AP-GO** (§48) |
| ~~`fn_80607120`~~ | 32 B / 8 | 0 | 0 | 0 | **LANDED - AP-GP** (§49) |
| ~~`fn_806163C0`~~ | 20 B / 5 | 0 | 0 | 0 | **LANDED - AP-GQ** (§50) |

`python tools/port_body_price.py <symbol>` prices the MECHANISM and
`python tools/port_chain.py <symbol>` the closure. The rest of the `d1` set, priced: `atn_Reticle_updateDraw`
900 B, `fn_8006144C` 628, `fn_8007192C` 464, `fn_800BF0EC` 1 132, `fn_800D5F68` 2 352,
`gx_syncFrameFifo` 612, `seq_stepPlaybackTimer` 364, `fn_8007A4CC` 100 (1 callee, NEITHER) and
`fn_80071D80` 132 (5 callees, 4 NEITHER) - the last two are cheaper than `mem_realloc` but NOT leaves.

**2. THE MEASUREMENT THAT PICKED AP-GM IS THE ONE TO REPEAT, AND ITS TWO CAVEATS ARE NOW WRITTEN
DOWN**: `port_body_price.py` cannot see a `lis`/`addi` data address (`runtime_clampDouble` read
"0 data references" for a body that reads three doubles - §46.3/(OOOOO)) and until AP-GM it was
deltaing its placed set against the wrong list (§46.4/(QQQQQ)). Read the instructions before trusting a
census column, and re-run `--calibrate` after touching the tool.

**3. THE TWO REFUSALS, IN WRITING, STILL UNPAID**: `OSInit` (1 368 B, **no body on disk at all**) and
`InitMetroTRK_BBA` (**133 bodies**, and the retail only calls it when `__get_debug_bba()` returns 1 -
`bc 4,2` at 0x8000419C, flag set only when the boot-type word is 4). Item (c) is refused as the
destination. Re-pricing a refusal is a valid session.

**3. DO NOT START A NEW `asm` BODY WITHOUT PRICING ITS MECHANISM FIRST.** AP-GH built
`tools/port_body_price.py` for exactly this, and AP-GI's experience says why: `main` was 290
instructions (SMALLER than one already landed) and its cost was 20 callees + 5 `bctrl` sites + an
18-register frame + 19 data symbols. The byte count is the least informative number in the file.

**0. ITEM (d) IS DONE AND ITS THIRD HALF IS PAID: THE NATIVE BUILD LINKS, BOOTS, STARTS AT A NAMED
BODY, RUNS THE GUEST'S OWN C-RUNTIME START-UP THROUGH THE DISC'S CONSTRUCTOR TABLE, AND ITS FIRST
REAL MEMORY SIDE EFFECT IS LIVE. WHAT IT OWES NOW, IN THIS ORDER.**

**0a. THE DMA MODEL FOR THE LOCKED CACHE — PAID IN AP-GC (§36 of `PHASE1_CODE_LAYER.md`, §13 of
`PHASE1_PLATFORM_MODEL.md`).** The transfer lives in `tls_platform_set_dma_l` and runs
`tls_platform_lc_dma` SYNCHRONOUSLY; the case set was rebuilt (two 0x1200-byte blocks, two patterns,
both digests, a 32-byte block index); the 2 048-case consequence was measured (`differing: 0`), the
third implementation agrees on all 80 lines, and the mutations read 20 / 157 / (crash) / 74 / 157.
**The measurement also corrected both bodies' DIRECTION** - `fn_805ED400` is a LOAD and
`fn_805ED430` a STORE, and `DMA_U` holds main memory - which five files had backwards. Two follow-ons
are left, both cheap and neither a model: **(i)** the runner's `blocks * 32` stand-in differs from the
seven-bit field for any count above 127, and the retail can never pass one (`fn_805ED460` splits at
128) - it is DERIVED and now DRIVEN by `blocks = 0xFFFFFFFF`; **(ii)** `fn_805ED5A0`'s permanent spin
is now unreachable-after-a-DMA in this layer, which is stated and not papered over.

**0b. THE OTHER SEVEN NAMES ON THE EXIT PATH — PAID IN AP-GD (§37), AND THE TRAP WAS WRONG.**
`nm` over the 989 tree objects names 2 870 external symbols and **exactly one of the eight is among
them: `exit`**; the other seven live in `memcpy.c`, `memset.c` and `msl_c.c`, which are EXCLUDED units,
so those calls bind to the CRT and always did. **The seven are protected by ONE TEXT FILE**
(`port/exclude.txt`) and not by any code discipline, so `tools/port_host_names.py --check` asserts the
four protecting units are still listed (R2), that no host-infrastructure object references a
tree-defined name the port does not define (R1 - measured: 56 host references, 0 served by the tree),
and that no guest body shadows the CRT's `exit` while both host exit paths end through `ExitProcess`
(R3). **And the eighth was worse than recorded**: the guest's `exit` was dead code (no tree object
calls it) whose only effect was to SHADOW the CRT's, so the CRT's own `__tmainCRTStartup` -> `exit`
ran guest code - AP-GA removed the PORT's call but not the CRT's. Adding `init_user.c` to the
exclusion removed the shadow: `native.exe`'s `exit` moved from `0x140011310` to `0x140002ae88`, and a
program that returns from `main` went from **0xC0000005** to **0**. **The cost is zero** - `exit` was
defined and never referenced, so the gap, the identity, the 2 048 cases and the data layer all stay
put; only the build census moves (**990/8 -> 989/9**). **The next model-sized item is 0c.**

**0c. WHAT "START THE GUEST" MEANS — DECIDED IN AP-GB (§35), PAID IN AP-GE (§38), AND ITS FIRST
SUB-BATCH WAS HALF-PRICED.** The decision stands: answer **(a)**, walk the retail's own entry order and
land the bodies it calls. `tools/port_entry_chain.py` prices the chain at **11 bodies / 3 496 B** and
**0 of the 11 is in the 164/165** (the entry is entered by hardware, not by a call — trap (JJJJ)).
AP-GB's order was "`__init_user` + `InitMetroTRK_BBA` (180 B) first, then `main`"; **the 180 B is two
bodies that are nothing alike**, and both numbers are now measured: `port_chain.py InitMetroTRK_BBA`
reads **133 bodies** (the MetroTRK debugger + five `wpad_core.c` functions) AND the retail only enters
it when `__get_debug_bba()` returns 1 (`bl` at 0x800041A0, gated by `bc 4,2` at 0x8000419C, and the flag
is set only when the boot-type word is 4) — so it is **REFUSED BY PRICE**; `port_chain.py main` reads
**3 823 bodies**, i.e. the game. **PAID: `__init_user` + its `static __init_cpp` (104 B, one excluded
unit, closure 1 body), kind 51, the `.ctors` data symbol, and `port_native_link.py --entry`** — the
native build now walks 101 constructors and halts at the first, BY NAME. **WHAT 0c OWES NOW**:
`main` itself (0x80479A18, **1 160 B / 318 asm lines at `src/game_event_cutscene_actor.c:463`**) — the
body is a session of its own and its closure is the game, but the mechanism does not need the closure
(an unbound callee is `tls_guest_call` or a named stub halt, and AP-FY already lent five recorders);
`OSInit` (1 368 B) and `InitMetroTRK_BBA` (133 bodies) are the two REFUSALS, in writing. **(b)** stays
as the `--call` instrument (measured: `--call fn_8061BB70` → `HALT: IOS_Close (not native yet)`);
**(c)** is refused as the DESTINATION.

**0d. PAID IN AP-GG: THE LAST BODY OF THE PHASE 1 TIMELINE IS LANDED.**
`atn_HUD_projectWorldPoints` (**0x8009F4AC**, 476 B, **119 instructions**, `src/game_hud.c:1412`) is
written, compared over **2 048 cases / `differing: 0` on 53 kinds**, audited to **119 of 119 citations**,
emitted by a THIRD implementation from its own eight-row lattice, and measured by **eight mutations** -
all of it in `docs/PHASE1_CODE_LAYER.md` §40. Its closure is **0 bodies** and the ROOT's is **0**.
**AP-GF PRICED IT AT TWO BATCHES AND IT WAS ONE**, because the ROOT's eleven planted blocks were
extracted into ONE shared function (`tls_case_md_seed`) instead of copied: the case set was the batch
and the body was the easy half. **WHAT IS LEFT IS `main`, AND AP-GH (BATCH 32) MEASURED IT**:
**290 instructions - SMALLER than `fn_800910D4`'s 364**, so "2.4x the largest body" was false - with
**21 unwritten callees that are in NO link gap today** (writing it PULLS THEM IN: `164 -> 185` is the
derived prediction), **5 `bctrl` sites**, an **18-register frame** (`stmw r14`) and **14 data
symbols**. `python tools/port_body_price.py main` prints all of it, calibrated against three landed
bodies first. That is one batch WITH A STARTING POINT, not three. The whole remaining price list is **0.146 %** of measured dispatch and every name
in it is **under 0.026 %**: finishing it moves a number that has not moved the thing anyone watches.

**1. THE MECHANISM IS PROVEN END TO END EIGHTEEN TIMES — REPEAT IT, AND DO NOT RE-DERIVE IT.** Eight
steps, all on disk:

1. read the function's `asm` block in `src/<unit>.c` — **that is the specification, INCLUDING its
   asymmetry** (a `ps_sum0` reads its own destination's odd half; `fres` writes both halves while
   `frsqrte` writes only the even one; a `lis`/`addi` pair is NOT one immediate; **a MWCC macro is
   NOT an instruction** — read the RETAIL WORD and decode it: `extrwi rA,rS,nb,sh` IS
   `rlwinm rA,rS,sh+nb,32-nb,31`, **`rlwinm`'s mask counts MB..ME FROM THE MSB** and the rotate is a
   LEFT rotate (trap (TTT)), a `bclr 4,1` IS `blelr`, a `bc 16,0` IS `bdnz`);
2. read its retail rendering — **`python tools/port_retail.py <addr> <bytes> --follow`**, one
   command. **THE RENDERING IS ALSO HOW YOU LEARN WHAT THE RUNNER MODELS** (AP-FJ's `dcbz_l`, AP-FR's
   `dcbz`, AP-FV's `mtdmau`/`mtdmal`): and the chunk C is the project's own rendering of every
   instruction, in `build/recomp/generated/chunks/`;
3. transliterate into `port/code/<unit>.c`, one C statement per instruction, in program order, with
   `tls_ps` / `tls_f*` / `tls_be32_ld/st`; a guest indirect call is `tls_guest_call(addr, r3, r4)` and
   an unbound address is a named halt. **A SYMBOL WHOSE ADDRESS THE PORT OWNS COLLAPSES ITS
   `lis`/`addi` PAIR** — `&lbl_X`, never `@ha`+`@l`;
4. add its prototype to `port/include/tls_guest_api.h` (**bare declaration, no trailing comment**) and
   any `lbl_<ADDR>` it reads as an `extern`; **the TREE's arity and types win** — including `const`
   (AP-FV: a `const void*` prototype was a CONFLICTING DECLARATION). **IF A CALLEE IS BORROWED FROM
   THE TREE**: declare it in the body's own unit with an `extern` and add a transcription to
   `port/platform/test_guest_stubs.c` **that does NOT call the code layer** (trap (YYY));
5. add its kind to `port/code/code_cases.h`, its body to `port/code/oracle_ref.c` (instruction by
   instruction with explicit register numbers) and the driver arm to `port/code/code_probe.c` and
   `port/code/code_test.c`; **a case's sub-index is `index / TLS_CASE_KINDS`, never `index & 1`**, and
   a kind whose output is not a contiguous word list needs its own report arm AND must be on the
   emitter's skip list;
6. `python tools/port_code_check.py` — it MUST print `differing: 0`, **and then COUNT THE SHAPES of
   the emitted lines and match them to what the generator's formula predicts** (traps (LLL)/(MMM)/(WWW)),
   **diff the transcription's own `@0x…` citations against the retail listing** (trap (SSS)) — the only
   instrument that catches an OMISSION — **and if the comparison fails, read WHICH cases differ: a
   branch-dependent bug gives a differing set with the BRANCH's shape** (trap (XXX));
7. re-emit the fixture table (`--write-fixtures`) — **a fixture table is only valid for the case
   generator that produced it** (four batches running now), and the emitter is idempotent;
8. `python tools/port_platform.py` — the identity must add up and `NEWLY undefined` must be explained,
   then `port_code_proto.py` must read 0 incompatibles, then `port_build.py --be` must read 990/990.

**2. `atn_HUD_projectWorldPoints` IS DONE, AND WHAT IT LEAVES BEHIND IS THE TEMPLATE.** The batch that
lands the NEXT body of this shape inherits three things it should REUSE rather than re-derive:
`tls_case_md_seed` (a body with two callers gets ONE seeding function, with the `self` block a
parameter); a third implementation whose OPERAND RANGE is chosen so the arithmetic the instrument
cannot reproduce is EXACT (`build/a7_third.py`, trap (VVVV)); and a mutation harness that can find a
case hole the comparison cannot (`build/a7_mutations.py`, trap (UUUU) - two of its eight read 0 before
the case was fixed). **The instruments that caught the last three defects in this batch were a
MUTATION (twice) and the THIRD READING (once); `differing: 0` caught none of them.**

**3. THE THIRD READING IS STILL THE INSTRUMENT THAT CATCHES THE SHARED MISREADING** (trap (UUU)):
`build/asm_diff.py` (two readings, mechanical), `tools/cite_diff.py` (citations, catches
OMISSIONS), **`build/a5_third.py`** (a third implementation of the DMA kinds: the whole of a case -
the two words, the decode and BOTH digests - recomputed from the operands and the retail masks),
`build/a4_third.py` (a third implementation of a float kind), `tools/port_retail.py` (the retail
rendering) and the renderer's own C in `build/recomp/generated/chunks/`. Use at least two per body.
**AND THE INSTRUMENT ITSELF HAS TO BE MEASURED**: `a5_third.py`'s first run read 48 mismatches and
every one was the instrument (it copied at array index 0 instead of at the block-index axis's
offset), which is trap (XX) - "a new test's first failure is more often the test than the body".

**4. THE DMA MODEL IS PAID (§36.4), AND WHAT IT TAUGHT IS THE PATTERN FOR THE NEXT MODEL.** A
compensation that hides a side effect cannot be checked by `differing: 0` (trap (LLLL)), so the
instruments that DID check it were: a third implementation that recomputes the effect, a mutation
harness that breaks the model on purpose, and a caller that says which operand is which (trap (KKKK)).
**The next model-sized item is 0b**, and it should be attacked the same way - a rule, a measurement of
the exposed call sites, and a case that would fail if the rule were wrong.

**5. DO NOT RE-OPEN**: the FP-guard class (AP-EP), the lazy-CR0 class (AP-ET), the appendable tail
(AP-EV), the hold class (AP-EW), the endianness retrofit (AP-EY), the platform model (AP-EZ), the
three code-layer decisions (AP-FA), the five FP functions' arithmetic, the seven AP-FB bodies, AP-FD's
seven-region dispatch, AP-FE's hash, AP-FF's trio, AP-FG's closure, AP-FH's three, AP-FI's HID0 trio,
AP-FJ's two bodies and its mapped scratchpad, AP-FK's `fn_800D6898`, AP-FL's three matrix leaves,
AP-FM's `fn_8009A490`, AP-FN's `fn_800832AC`, AP-FO's `fn_8009A504`, AP-FP's `mem_alloc`, AP-FQ's
`atn_Lockon_updateTargetTextures`, AP-FR's four leaves and their DO-WHILE counts, AP-FS's radar loops
and `fn_805ED5A0`'s `len >= 15` case set, AP-FT's `fn_800909B0`, **AP-FU's `fn_80090C58` (the
destination is a POINTER WORD)**, **AP-FV's two DMA programmers and the CORRECTED `fn_805ED5A0`
extraction (`>> 24`, arbitrated by the LC enable/disable pair — do not "restore" `>> 8`)** and
**AP-FW's two pipeline bodies (the four words that separate them, and the `(cursor & 31) * stride`
record base)** and **AP-FX's `fn_800910D4` (the four-term 0x24 record, and the `ble`-as-`== 0`
correction it made to `fn_800909B0`/`fn_80090C58` - do not "restore" `count == 0u`)**. and **AP-FY's ROOT `atn_Model_updateMatrices` (the modelled frame,
the `nr=` recorder census, and the five-input range test that picks its two halves - do not "simplify"
`r25` to a comparison on the area id)**, **AP-FZ's native-link probe (the two-pass link)**, and
**AP-GA's resolution of it: the wall was ONE FUNCTION the data layer had placed, so do not "solve" it
with `-mcmodel=large` (it links and jumps into PowerPC - (HHHH)), with a `movabs` thunk section, by
stubbing the data layer, by lowering the guest addresses, or by re-adding
`PlayRecordCallback_805F7050` to the data layer**, and **AP-GC's DMA engine: `DMA_U` IS MAIN MEMORY
and `DMA_L` IS THE LOCKED CACHE, `fn_805ED400` is a LOAD and `fn_805ED430` a STORE, `blocks` is a
SEVEN-bit field with 0 meaning 128, and the trigger is the `DMA_L` write (it carries two of the seven
count bits) - do not "restore" the old direction labels anywhere, do not move the copy into the two
bodies (they are nine retail words each and the engine is the machine's), do not take the count from
`DMA_U` alone, do not let the harnesses read the case's locked-cache seeding while the oracle moves
bytes, and do not put `focus_dma.c` on the native link (the tree's `OSCache.o` already defines
`fn_805ED460` - `multiple definition`, measured)**. Also do not "restore" the platform's `exit(4)`
(the tree defines `exit`, so that call runs the GUEST's exit - (GGGG)), **AP-GE's table walk: `_ctors`
IS the DOL's data2 at 0x8072D2A0, the retail walk TESTS BEFORE IT CALLS and ADVANCES AFTER the call,
the poison word one past the terminator stays, `TLS_CASE_INIT_FRAME` (0x81801000) is the one address both
models must share and that is stated in both files, `port/code/init_user.c` must NOT define `exit`
(AP-GD's exclusion is the whole point of the unit), `init_user.c` must STAY in `port/exclude.txt`, and
`--call`'s name-resolving resolver reads the image's own `.ctors` rather than a list**, **AP-GI's
`main`: the loop bound is TWO ITERATIONS and the models stop at the back-edge (a case that entered
`for (;;)` would never return), the 18 saved GPRs are DECLARED 0 because they are `__start`'s and the
case POISONS the frame so the SAVE is the compared field, the clock's base and step are CASE INPUTS
(`tls_platform_set_virtual_time_step`, step 0 is the old behaviour bit for bit), the zero-task-entry
block at 0x80479DBC is NOT DRIVEN because its only outcome is `lwz r12, 4(0)`, the port's body is
`guest_main` and NOT `main`, the 25 callee prototypes are in `port/code/main.c` and must NOT go back
into `tls_guest_api.h` (the stub generator force-includes it), the four function addresses are MACROS
because a symbol's address is a host address in the two harnesses, the oracle uses LITERAL guest
addresses (never `&lbl_`), and `port_symusage`'s `bl`-target rule is what keeps a function out of the
data layer - do not "simplify" it back to the `name(` regex** - and do not edit
`port/link_baseline_ga.txt` to make an identity read what you want.

## Tools you will use

**Phase 1 (the work)**: `python tools/port_platform.py` · `python tools/port_code_check.py`
(**`--write-fixtures` rewrites `s_fixture[]` IN PLACE and is idempotent**; `--emit-fixtures` only
prints) · `python tools/port_code_proto.py` · **`python tools/port_chain.py <symbol>`** · **`python
tools/port_retail.py <addr> <bytes>`** · **`python tools/port_native_link.py [--run] [--call <symbol>]
[--entry]`**
(AP-FZ built the two-pass probe: ASK THE LINKER for the gap, then stub it; AP-GA made it LINK, BOOT and
`--call` a named guest body, and its `pass 1` line is the acceptance test - 164 distinct with no
`truncated` line; **AP-GE added `--entry`, which runs the retail's start-up order to the first body that
exists and NAMES the first one that does not, and made `--call` install a resolver whose names come from
the image's own `.ctors`**) · **`python tools/port_entry_chain.py`** (AP-GB: the entry chain priced by
provenance and link state; **AP-GE added the `.ctors` section - 101 constructors, 13 native / 88
INVISIBLE**) · **`python build/ctors_probe.py`** (AP-GE: the `.ctors` census off `build/guest_image.mem1`)
· **`python build/a6_shape.py <out>`** (AP-GE: the shape census - per-kind counts, the bare-payload kind
set, and kind 51's cell census) · **`python build/a6_third.py`** (a THIRD implementation of kind 51's whole
line) · **`python build/a6_mutations.py`** / **`python build/a6_stride_third.py`** (AP-GE: five mutations
measured, and the stride mutation's differing set DERIVED from the table formula) · **`python build/asm_diff.py <src.c> <asm-name> <retail.txt> <base>`** (the TWO-READINGS mechanical
`extlwi`/`extrwi`/`clrlwi`/`srwi`/`slwi`) · **`python tools/cite_diff.py <src> <func> <lo> <hi>`**
(the citation audit, §31.2 - it caught nothing this batch and that is the measurement) · **
`build/a4_third.py`** (the pattern for a THIRD implementation of a float kind, §31.3) · **
`python build/a5_third.py [build/probe_ok.out]`** (AP-GC: a THIRD implementation of the DMA kinds -
the two register words, the 7-bit decode, the transfer and BOTH digests, recomputed from the operands
and the retail masks; 0 mismatches on all 80 lines) · **`python tools/port_host_names.py [--check]`** (AP-GD: the three host-name rules - R1 host
infrastructure must not bind to a tree body, R2 the exclusion list still protects the seven, R3 no guest
body shadows the CRT's `exit`; it reads **PASS** and is one line in the verify list) · **
`python build/a5_mutations.py`** (AP-GC: breaks
the DMA model five ways and prints how many lines move - 20 / 157 / (crash) / 74 / 157 - so the case
set's power is MEASURED and not assumed) · `python
tools/port_boot_order.py` · `python
tools/port_bytes.py` · `python tools/port_image.py` · `python tools/port_code_price.py` · `python
tools/port_defsym.py --from … --from … --map build/symbols.map --rsp build/defsym_args.rsp` · `python
tools/port_symusage.py` · `python tools/port_endian.py --scan | --out port/generated/c_only_be` ·
`python tools/port_build.py --src port/generated/c_only_be --out build\port_be --be --endian-scan` ·
`tools/DolRecomp/src/cpu/` (cpu.c = the model of record: the estimate tables at 1128/1139, the walkers
at 1162/1198, `force_25_bit` 1392, the fma tie 1413, `extend_f32_bits` 810, **`ppc_dcbz_l` 1027**,
`psq_check_enabled`, the `ps_*` ops 1789-1897, and **NO `ppc_dcbz`, NO DMA register**) ·
`recomp/replacements.c` (the instruction fallback AND the function-level replacements — read it for
what the runner models) · `port/generated/asm_inventory.tsv` · `build/symbols.map` (**39 941 symbols,
`addr size name` — THREE fields**) · **`build/guest_image.mem1`** (the THIRD reading) ·
`build/recomp/generated/chunks/*.c` (**the renderer's own C for every instruction — the THIRD READING
that found the `rlwinm` and the `>> 24` defects**) · **`build/asm_diff.py`**.

**Row/runner (only if you take rows)**: `tools/gate_once.ps1 -Log <log>` ·
`docs/apdz_tools/ledger_diff.py <old>.a1 <new>.a1 --frames` · `tools/native_regs.ps1 -Frames 900
-ExtraEnv "TLS_NATIVE_LEAFREGS=1"` · `port_split_bl.py --check-rows` · `port_reconcile_rows.py` ·
`port_row_evidence.py` · `hold_undispatched_rows.py` · `reemit_row_check.py` ·
`port_progress.py --coverage` · `price_fns.py` / `port_emit_batch.py --write` / `partial_gap.py` /
`hold_retest.py` / `hold_cause.py`.

## Traps (all measured; (A)–(E), (AA)–(MMMM) are the code layer's)

**(A) A FIXTURE TABLE IS ONLY VALID FOR THE CASE GENERATOR THAT PRODUCED IT** — re-emit; never
hand-edit. Changing `TLS_CASE_KINDS` re-points EVERY row: measured four times (AP-FR, AP-FS, AP-FU,
AP-FW).
**(B) AN ADDRESS THAT IS NOT IN THE SYMBOL'S NAME IS NOT CROSS-CHECKED, AND THE REBUILD'S SYMTAB IS
NOT AN ADDRESS TABLE.** Four measured RETARGETs.
**(C) A `lis`/`addi` PAIR IS NOT ONE IMMEDIATE** — in the port the pair collapses to `&lbl_X`.
**(D) A ZERO-ARGUMENT FUNCTION MAKES A `(void)` DECLARATION CORRECT** — classify by SLOT COUNT.
**(E) `extern T *f(...)` AND `x; y;` ARE LEGAL C THAT A LINE-ORIENTED CENSUS MISSES.**
**(AA) A BFS KEYED BY ADDRESS FOLLOWS NOTHING.**
**(BB) A BIG-ENDIAN ELF READ LITTLE-ENDIAN GIVES A PLAUSIBLE NUMBER** — check `EI_DATA`.
**(CC) `build/symbols.map` IS `addr size name` — THREE FIELDS.**
**(DD) A MISSING-BLOCK BUCKET THAT NAMES ONE BLOCKER IS ONLY AS GOOD AS THAT BLOCKER'S PRESENCE IN
THE LINK.**
**(EE) A RANKING CANNOT SEE A DEPENDENCY.** Price a candidate's CLOSURE before choosing — and price
its CALLEES' closure too.
**(FF) A HOST LIBC FUNCTION ON A GUEST POINTER ONLY WORKS WHERE MEM1 IS MAPPED.**
**(GG) A GENERIC `(base, count)` OUTPUT REGION CANNOT DESCRIBE A KIND WHOSE OBSERVABLES ARE
SCATTERED.**
**(HH) A FIXED KIND MAKES `index & 1` A CONSTANT** — a case's sub-index is `index / TLS_CASE_KINDS`.
**(II) THE `bc` SENSE BIT IS `0x08`, NOT THE LOW BIT.** `bc 12,2` = `beq`, `bc 4,2` = `bne`, `bc 4,1`
= `ble`, `bc 16,0` = `bdnz`, `bclr 4,1` = `blelr`.
**(JJ) A FIXED POINT THAT LIVES IN A GITIGNORED ARTIFACT HAS A SIZE, NOT AN IDENTITY.**
**(KK) A BYTE IS NOT A WORD'S LOW BYTE.**
**(LL) A DEGENERATE-BUT-VALID SIZE CAN MAKE A SENTINEL OVERWRITE ITS OWN HEADER.**
**(MM) AN ADDRESS-TAKEN CALLEE IS INVISIBLE TO A CALL-BASED CLOSURE.**
**(NN) A HOLE FIXED IN ONE COPY OF A REGEX IS STILL A HOLE IN THE OTHER.**
**(OO) A DECOMPILED NAME CAN LIE ABOUT THE BODY, AND THE BODY IS THE SPECIFICATION.**
**(PP) THE REFERENCE MODELS HALF AN INSTRUCTION SET, SO "THE REFERENCE HANDLES IT" IS A CLAIM PER
INSTRUCTION.** `dcbz` has no model at all; **`mtdmau`/`mtdmal` have no model either** and the DMA
registers move NO MEMORY, so a body that reads what a DMA copied reads whatever the case seeded.
**(QQ) A `*/` INSIDE A COMMENT'S PROSE ENDS THE COMMENT.**
**(RR) A POISONED POINTER FIELD IS A HANG, NOT A FAILURE.**
**(SS) A MODULUS ON A SIGNED NEGATIVE DIVIDEND LANDS OUTSIDE ITS TABLE.**
**(TT) AN ORDINAL-RANGE REPORT ARM CATCHES EVERY NEW KIND ABOVE ITS BOUND** — read the emitted line
for every new kind.
**(UU) A DECOMPILED C CALLER CAN LOSE ITS ARGUMENTS.**
**(VV) AN ORDINAL-RANGE ARM CATCHES A NEW KIND IN THE WRITE ARM TOO** — the seeding arm must sit
ABOVE every range arm (nine batches have now had to say so).
**(WW) A CENSUS CAN READ A COMMENT AS A CALL SITE.**
**(XX) A NEW TEST'S FIRST FAILURE IS MORE OFTEN THE TEST THAN THE BODY** — now EIGHT occurrences, and
three of them arrived BEFORE the first run (AP-FS's placeholder, AP-FT's commutativity, AP-FW's two
placeholder expectations). **Compute the expectation BY HAND FROM THE OPERANDS and READ THE VALUES.**
**(YY) A PREDICATE THAT ANSWERS THE OTHER QUESTION IS A NEW SUB-SHAPE OF (XX).**
**(ZZ) THE THIRD OPEN ORDINAL RANGE WAS THE ORACLE'S DRIVER.** All three are now CLOSED.
**(AAA) A CASE GENERATOR BUILT FROM INDEPENDENT-LOOKING MODULO AXES IS A LATTICE, AND TWO PERIODS
THAT SHARE A FACTOR COLLAPSE IT.** The rule: a MIXED RADIX must divide by the PREVIOUS AXIS'S MODULUS.
**(BBB) A CLOSED RANGE MUST BE CLOSED OVER THE KINDS THE BLOCK HANDLES.**
**(CCC) A LINE-CONFINED CENSUS CANNOT SEE A TWO-LINE SIGNATURE, AND THE HOLE MOVES INTO YOUR STYLE.**
**(DDD) A CONDITIONAL BRANCH'S CONDITION IS THE LAST INSTRUCTION THAT SET CR0.**
**(EEE) A MODEL THAT READS AN ARGUMENT REGISTER AFTER A CALL IS READING THE CALLEE'S SCRATCH.**
**(FFF) TWO KINDS OF THING IN ONE FIELD.**
**(GGG) A CASE ARM THAT WRITES A FIELD AT THE WRONG OFFSET IS INVISIBLE TO THE COMPARISON.**
**(HHH) A BORROWED BODY WITH SIDE EFFECTS CAN ONLY BE COMPARED AT ITS BOUNDARY.**
**(III) A DIMENSION THAT SWITCHES EVERYTHING OFF MUST NOT BE AN AXIS.**
**(JJJ) A DO-WHILE LOOP MAKES COUNT 0 A HANG, NOT A NO-OP** — and its test-first sibling is often one
function away.
**(KKK) `ps_muls0` IS INDISTINGUISHABLE FROM `ps_muls1` WHEN THE OPERAND WAS LOADED BY `lfs`.**
**(LLL) A SHAPE CENSUS CAN BE CHECKED AGAINST ITS FORMULA, NOT ONLY COUNTED.**
**(MMM) A CASE SET THAT CANNOT REACH THE DISCRIMINATING BRANCH MUST SAY SO — AND IF THE ONLY WAY TO
REACH IT IS A HANG, IT MUST NOT BE REACHED.**
**(NNN) `extrwi` IS `rlwinm` AND THE TWO READINGS OF ONE INSTRUCTION DO NOT LOOK ALIKE** —
`extrwi rA,rS,nb,sh` = `rlwinm rA,rS,sh+nb,32-nb,31`.
**(OOO) A REGISTER ASSIGNMENT BELONGS TO AN INSTRUCTION SEQUENCE, NOT TO A BODY.**
**(PPP) A SCRATCH REGISTER IS NOT FREE BECAUSE THE RETAIL USED IT AS ONE.**
**(QQQ) A DESTINATION THAT IS A POINTER WORD IS PART OF THE OUTPUT.** `fn_80090C58` and
`fn_8009A2C0` both write through `*(u32*)r3` and store the advanced pointer back; the case must SEED
the word, the report must PRINT it and the test must ASSERT it — and a pointer read AFTER a call must
be read after the call (trap (EEE)'s family).
**(RRR) A MODEL THAT IS A TABLE OF SLOTS CANNOT EXPRESS THREE ASSIGNMENT REGIONS IN ONE ITERATION.**
The answer to (OOO)/(PPP) is not a better table but a model of the REGISTER FILE.
**(SSS) A TRANSCRIPTION THAT CARRIES ITS SOURCE ADDRESSES CAN BE AUDITED BY DIFFING THE ADDRESS SET
AGAINST THE RENDERING — and the diff NAMES the missing instruction.** Measured: deleting one line from
a copy makes it print one more uncited address and name it. **It catches OMISSIONS, which reading does
not.**
**(TTT) AN `rlwinm`'s MASK IS MSB-NUMBERED AND ITS ROTATE IS A LEFT ROTATE — and a field one body
leaves alone cannot arbitrate it, while an enable/disable PAIR can.** `rlwinm rA,rS,SH,MB,ME` is
`((rS << SH) | (rS >> (32-SH))) & mask`, mask = MB..ME counted FROM THE MSB. Arbitrated by the LC
enable (`oris 0x100F` → `0x10000000`) and the LC disable (`rlwinm ...,0,4,2` → `& 0xEFFFFFFF`).
**(UUU) A PAIR OF IMPLEMENTATIONS CANNOT CATCH A SHARED MISREADING.** `differing: 0` is evidence about
the pair, not about the specification — both sides read the same four wrong bits of HID2 for two
batches. The instruments that catch this class are a THIRD READING of the instruction.
**(VVV) AN EXPRESSION COPIED INTO THE REPORT IS A THIRD COPY OF THE SEMANTICS.**
**(WWW) A CASE THAT DOES NOT VARY THE CURSOR CANNOT SEE `(cursor & 31) * stride`** — and a record
pattern whose period is not the stride makes the two table values read the same record, i.e. a dead
axis.
**(XXX) A MODEL'S REGISTER ALLOCATION IS PART OF THE MODEL, AND THE SHAPE OF THE DIFFERING SET NAMES
THE REGISTER.** 20 of 4 096 cases differed and every one had `count` 33 or 40 — the only counts that
execute the branch that clobbered the oracle's record pointer.
**(YYY) A HARNESS STAND-IN MUST NOT DEPEND ON THE CODE LAYER.** `platform_test` and `boot_test` link
`port/platform` only, so a stub that calls `fn_805ED400` fails to LINK there while working in the two
code harnesses.
**(ZZZ) AN EARLY-OUT WRITTEN `== 0` IS NOT THE INSTRUCTION'S `ble`.** `beq` and `ble` are two different
`bc` BO fields and a signed bound is not an unsigned one: `fn_800909B0` and `fn_80090C58` both spelled
a `bc 4,1` as `count == 0u` while AP-FW's pair spells a `bc 12,2` and is right. Nothing drivable sees
the difference (the separating cell is a 2^31-iteration hang and is not driven), and the two bodies'
OWN COMMENTS already said `ble` — an expression copied into a comment is a third copy (VVV) and it had
drifted. **Read the `bc` word, not the decompiled `if`.**
**(AAAA) A THIRD IMPLEMENTATION OF A FLOAT BODY MUST COPY THE MODEL'S NaN POLICY, NOT THE HOST'S.**
`cpu.c`'s `binary_fp` substitutes the POSITIVE canonical NaN for an invalid operation and quietens a
NaN operand keeping its sign; x86's default NaN is negative. A Python transcription that writes
`a * b` disagrees on every `inf * 0` — 11 words over 40 lines, all of them the INSTRUMENT'S error
(AP-FX).
**(BBBB) A RECORD THAT ALTERNATES AN INDEX WORD AND A FLOAT WORD CANNOT BE MADE SAFE UNDER A WRONG
STRIDE** — a misaligned read is a float used as an index, so the detection is a CRASH and not a
differing word. Seed the whole block anyway (that turns "one iteration too many" from a crash into a
differing word) and state that the stride mutation is caught by the harness's exit status.
**(CCCC) A MODELLED FRAME IS A GLOBAL GUEST ADDRESS, AND TWO MODELS THAT SHARE ONE ALIAS EACH
OTHER.** AP-FT/AP-FU/AP-FX all chose `r1 = 0x81000000` and all are leaves. The ROOT calls models that
have frames, and a callee's temp at `r1+0x08` overwrote the caller's destination pointer word: 18 of
2 048 cases, every one with `count >= 1`. Give every model that CALLS another its own frame, and read
the differing set's SHAPE to find which callee.
**(DDDD) A CASE THAT PLANTS THE SAME BLOCK AT TWO DIFFERENT POINTERS CANNOT SEE WHICH ONE WAS
READ.** The root's two sub-context words pointed at one block, so `0x164 -> 0x1c4` was a mutation with
ZERO differing lines. Two blocks with different loop counts turn it into 24. The instrument that
catches this class is a MUTATION, not the comparison: `differing: 0` was true both before and after.
**(EEEE) A BODY THAT PASSES ITS OWN FRAME'S ADDRESSES TO ITS CALLEES NEEDS THE FRAME MODELLED.**
"this layer has no guest stack" was true for 22 batches because every temp was a C local. The root
hands `r1+0xa0` to `atn_Matrix_concat` and `r1+0x8` to three bodies that DEREFERENCE it, so the frame
is `TLS_GUEST_CODE_FRAME` (16 KiB of MEM1 above `__ArenaHi`). A host local truncated to 32 bits is not
a guest address, and the failure would have been a wild write rather than a differing word.
**(FFFF) CORRECTED IN AP-GA - IT IS TRUE FOR A FUNCTION SYMBOL AND FALSE FOR A DATA SYMBOL.** A
`--defsym` guest address lives in the ABS section, and a `--defsym` **data** symbol is reached FINE
from x86-64 code: PE/COFF routes every extern data reference through a `.rdata$.refptr.<sym>` section
whose relocation is a 64-bit `IMAGE_REL_AMD64_ADDR64` (measured: a program linked against
`--defsym,lbl_8045A2C0=0x8045A2C0` prints `data addr = 000000008045a2c0`). What cannot reach
`0x8xxxxxxx` is a **`call`** (REL32) or a `lea` of a **FUNCTION** (`IMAGE_REL_AMD64_REL32`), and that
is why `OSReset.o` calling `PlayRecordCallback_805F7050` truncated. `-mno-direct-extern-access`,
`-fno-pic -no-pie` and `-fno-plt` change NOTHING on this target; `-mcmodel=large` does make it link
(see (HHHH)). **So the wall was never "the guest data layer": it was ONE FUNCTION the data layer had
placed** - measured on AP-FZ's first link (§33) and settled in AP-GA (§34).
**(GGGG) THE DECOMPILED TREE DEFINES THE HOST RUNTIME'S OWN NAMES, SO THE HOST RUNTIME CALLS GUEST
BODIES BY NAME.** *(AP-GD CORRECTED THE ATTRIBUTION: of the eight names this trap lists, **only `exit`
is tree-defined** - the other seven live in `memcpy.c`/`memset.c`/`msl_c.c`, which are EXCLUDED, so they
never could be. The eight-name list was read off `nm` on the LINKED BINARY, which contains both the tree
and the CRT. `exit` is now excluded too, so the trap's instance set is empty - but its LESSON is
exactly right and the seven are still one deleted line away, which is why `port_host_names.py` asserts
the exclusion list.)* `nm --defined-only build/native.exe` lists **eight** of them as defined BY THE TREE:
`exit`, `abort`, `malloc`, `free`, `memcpy`, `memset`, `puts`, `strlen`. Measured: the first native
program booted, returned from `main`, and the CRT called `exit` - which the linker had resolved to the
GUEST's `exit` (`src/init_user.c:28`), walking the guest `_dtors` chain at `0x8072D440` and calling its
first word: SIGSEGV in `exit`, one frame below `__tmainCRTStartup`. **The boot sequence had succeeded
and the crash was the exit path.** The platform's default halt and the generated `main` now end
through `ExitProcess`, which no guest unit can define; `tls_platform_os.c` already avoided the other
three by hand (`tls_memzero`/`tls_memcopy`/`tls_streq`). **The remaining seven are UNPAID.**
**(HHHH) A CODE-MODEL FLAG CAN MAKE A LINK SUCCEED AND THE BINARY WRONG.** `-mcmodel=large` turns a
call to a guest function into `call *0x0(%rip)` through a refptr whose 64-bit slot holds `0x805F7050`,
so the link reads clean and the call executes **PowerPC bytes**. The test is not "does it link": it is
"does the symbol resolve to a NATIVE body". A flag that moves the failure from the linker to the CPU
is worse than the linker error, because the linker error is the last instrument that checks.
**(IIII) A MANGLED NAME IS NOT THE NAME ANY TABLE USES, AND THERE ARE TWO MANGLINGS.** The tree
carries `#define <plain> <mangled>` aliases (15 of them, all in `OSReset.c`) and the decomp carries
`<name>_<ADDR>`; an exact-name lookup against either table reads a CALL as ABSENT and a BODY as
"nowhere". **Measured TWICE IN ONE BATCH, at two levels of the same pipeline**: the CALLED classifier
(`port_symusage.py`, which then PLACED a function as data) and the provenance bucket
(`port_platform.py`, which then called a 1 204-instruction asm body "NO body anywhere"). Any table
keyed by a name needs the alias and the base name - and the base name must be consulted only when the
table actually carries it (`fn_800D6898` must not become `fn`).
**(NNNN) A CENSUS THAT MOVES WHILE THE LINK DOES NOT IS THE WORST KIND OF GREEN.** `port_build.py`
wrote into an output directory it never cleaned, and every consumer GLOBS that directory
(`port_native_link.py` links `build/port_be/*.o`), so a unit that joined `port/exclude.txt` kept its
object and kept DEFINING its symbols. Measured: the build read `989/989, 9 excluded` while the native
link still had the guest's `exit`. **A directory that is a build OUTPUT and a LINK INPUT must be
pruned, and the prune must PRINT** - "the number moved" is not evidence when the artifact did not.
**(OOOO) A SYMBOL THAT IS DEFINED BUT NEVER CALLED IS STILL LOAD-BEARING, BECAUSE IT SHADOWS.** The
guest's `exit` had no callers anywhere in the tree and moved no census at all, and it was the reason a
`return` from `main` ran PowerPC-era C. **When an excluded unit is justified by "the host provides
this", check the reverse too: a tree body sharing a name with the host runtime is not unused, it is an
OVERRIDE.** The instrument is `nm` over the TREE OBJECTS plus the link's own resolution - never `nm` on
the linked binary, which cannot tell you where a symbol came from.
**(KKKK) A FIELD'S ROLE IS NOT IN THE BODY THAT WRITES IT — IT IS IN THE CALLER THAT PASSES IT.**
`fn_805ED400` masks its SECOND argument into `DMA_U`; WHICH pointer that argument is cannot be read off
the nine retail words, and a port and an oracle transcribed from the same nine words therefore agree
about nothing that matters here — and did, for seven batches, about a direction that was INVERTED.
The arbitration was a caller's argument order (retail 0x8009A184/0x8009A190, 0x8009A410/0x8009A41C),
the mask's WIDTH (27 bits is the console's physical space, not a 64 KiB cache offset) and the
consumer's dataflow. **When a symbol's meaning is ambiguous, find a caller before you find a definition.**
**(LLLL) A MODEL THAT MOVES NO BYTES CANNOT BE WRONG ABOUT MEMORY, AND THAT IS WHY IT SURVIVES REVIEW.**
`differing: 0` was TRUE about a transfer that went the wrong way, because neither side moved anything.
**When a compensation is paid, re-read every comment that excused it** — five of them said "the
transfer is not modelled", and one of them (the direction) was the answer.
**(MMMM) AN ENGINE'S CASE MUST SEED BOTH SIDES, AND A POISON INDEX IS A CRASH.** A transfer's length
and direction are only observable if the bytes it did NOT copy hold a known different value, AND the
consumer's index words must stay in range under EVERY failure — so the alternative pattern must be
VALID, DIFFERENT, and planted on each buffer's OWN grid (`0x1BA0` is 4 mod 28 off `0x1800`, so one
continuous pattern puts a weight where an index goes). Measured three ways: with `0xA5A5A5A5` three of
five mutations CRASHED the harness; with one continuous valid pattern one still did; with per-buffer
valid patterns two do, and both are the misaligned-destination class - AP-FX's (BBBB) again.
**(PPPP) A BODY REACHED THROUGH A TABLE OF POINTERS IS INVISIBLE TO EVERY CALL-BASED INSTRUMENT.**
`__init_cpp` walks `_ctors` at 0x8072D2A0 and calls **101 constructors on a real boot**, and **not one
of them appears in the link's gap, the price list or any closure** — 13 happen to be compiled into the
tree and 88 are unknown to every tool, because a `bl` to them does not exist: the address is STORED in a
data section nothing else mentions (trap (MM) one level out: the ADDRESS is data, not a code literal).
The instruments that do see them are the ones that read DATA or RUN: `tools/port_entry_chain.py`'s
`.ctors` section, `build/ctors_probe.py`, `code_test.c`'s `test_init_user()` (off the loaded image) and
`port_native_link.py --entry` (at run time, by name). **When a body's reachability is a count, ask what
the count was read FROM** — a gap list cannot count what no `bl` names.
**(QQQQ) A MUTATION THAT CHANGES NOTHING OBSERVABLE IS AN EQUIVALENT PROGRAM, NOT A HOLE IN THE CASE.**
`advance before the call` in `__init_cpp` read **0 differing** and was CORRECT: `r12` already holds the
target when the `addi` runs, so the calls are identical and only a final `r31` nobody prints moves. The
observable form of that error is the **STRIDE** (4 → 8), which M2 breaks and which reads 27 — and the
number is then CHECKED against the table formula cell by cell (`build/a6_stride_third.py`) rather than
trusted. A 0-differing mutation is evidence about the MUTATION first, the case set second.
**(RRRR) A CASE THAT SEEDS A FIXED IMAGE ADDRESS IS A GLOBAL SIDE EFFECT.** Kind 51's table IS the DOL's
own `.ctors` (the address is part of the body, so this is the faithful case), so the 2 048-case run
WRITES OVER the loaded image's constructor table — and `code_test.c`'s `test_init_user()`, which reads
the disc's census, was placed at the END of the suite and read the last planted table: **5 checks
failed with the previous case's entries still in it.** It now runs FIRST (the AP-FG precedent) and
restores the words it overwrites. **A case whose subject is at a real address is a case the whole
process can feel; order the tests that READ that address BEFORE the ones that steal it.**

**(SSSS) AN ADDRESS CORROBORATED BY "SOMETHING EXISTS THERE" IS NOT CORROBORATED.** The price list's
docstring promised `--check-addresses` and **the flag was never written**; the test it described — "a
`label_<addr>:` exists in a retail chunk" — is satisfied by **every instruction in `.text`**, so it
would have passed at the ELF's 0x8009DE28 (a real instruction, one function away). MEASURED: the ELF
rebuild put `atn_HUD_projectWorldPoints` at 0x8009DE28 and `PlayRecordCallback_805F7050` at
0x805F09A0, while **`config/symbols.txt` — the DECOMP'S OWN LINKER CONFIG — carries both, with sizes,
at 0x8009F4AC and 0x805F7050**, which is also where the runner's coverage census and a 119-of-119
instruction diff put them. **The test that can fail is about the body's EXTENT**: the word at
`addr + size - 4` is `blr`, and the config's size equals the census's byte count. And a docstring is a
claim like any other: `--check-addresses` described an instrument that did not exist.

**(TTTT) A FLOAT THAT CROSSES AN ARGUMENT REGISTER IS NOT A LOAD/STORE ROUND TRIP.** The alpha is
`lfs`'d and passed in f1; cpu.c's model round-trips it through f64 (which QUIETS a signalling NaN) while
`tls_bef32_ld`/`tls_bef32_st` preserves the BITS, per this layer's bytes-not-`float` rule. ONE case of
2 048 differed, in ONE field (`la=`), and the shape named it. A float field that is only passed on is a
derived-not-driven cell until both sides agree on the NaN policy.
**(UUUU) TWO GUARDS DRIVEN FROM ONE BIT IS A CASE HOLE, AND THE FIX IS ONE BIT PER GUARD - MEASURED
TWICE IN ONE FIELD.** `self->0x7c` shared bit 3 with the tail's equality, so dropping the equality read
0 differing; the fix shared nothing and STILL read 0, because `obj->0x104` (the lockon's target count)
was also driven from bit 3, so a wrong entry looped zero times. A guard is observable only if the thing
it guards DIFFERS on the rows where it is false - and only a MUTATION finds this class.
**(VVVV) A THIRD IMPLEMENTATION'S OPERAND RANGE IS PART OF THE INSTRUMENT, AND THE BOUND IS THE
COMPOSED CHAIN.** `-256..255` is exact for one `PSMTXConcat`, but this body concatenates twice, so the
second pass multiplies a product of two integers by a third and reaches 1.5e8, past f32's 2^24. 37 of
38 lines agreed and one `dd=` did not. A third reading is independent of the FPU only if its operands
make the FPU irrelevant.
**(WWWW) THE RETAIL'S ONLY ENTRY TO A BODY CAN BE A `b`, AND THEN NO `bl`-SCAN SEES IT.**
`hud_projectWorldPoints` is `size:0x4` at 0x8009F444 and its body is `b 0x8009F4AC` - a tail branch,
which does NOT write LR, so the body's saved LR is its caller's caller's. The decompiled caller is a C
function that lost BOTH arguments while its own ADDRESS is taken into a table. A body can be reachable,
argument-bearing and invisible to every call-based instrument at once; the tells are the config's
`size:0x4`, the chunk's own `b`, and `port_code_proto.py`'s REFUSED call-site line.
**(XXXX) AN INSTRUMENT THAT DEGRADES TO AN EMPTY SET STILL PRINTS A MEASUREMENT.** `port_body_price.py`
called `nm`, the call failed with `OSError` because `nm` is not on PATH, the exception became an empty
set - and the report then said every callee of every body was "NEITHER", in a table with a header, a
calibration row and columns, i.e. in the SHAPE of evidence. The tell was one absurd word (`strlen`
reading NEITHER). **A tool whose input set can be empty must REFUSE, not report**, and the CALIBRATION
step (three ALREADY-LANDED bodies, whose reading is known) is what turns "these numbers look
plausible" into "these numbers are a measurement".

**(YYYY) A BODY CALLED ONLY FROM AN `asm` BLOCK IS ABSENT FROM A TREE THAT REMOVES `asm` BODIES, SO A
NAME-KEYED CLASSIFIER PLACES IT AS DATA.** `port_split` deletes every `asm` body and leaves one comment
per body (`/* [port_split] asm function X ... removed */`), so `bl fn_800A5554` survives as PROSE and
`fn_800A5554(` never exists - and the fall-through verdict is "place it as data". MEASURED on `main`'s
20 callees: `port_defsym.py` emitted `PROVIDE(fn_800A5554 = 0x800A5554)` for THIRTEEN of them (AP-GA's
wall one level down: a CALL to a `--defsym` absolute address is a REL32 that cannot reach 0x8xxxxxxx)
and `port_platform.py`'s split called all twenty REFERENCE-ONLY (DATA). **Two instruments, one hole,
and the tell is a `PROVIDE(<function> = ...)` line in a linker script.** The fix is one rule in one
place: the `bl`/`b`/`bla` target set built ONCE from the RETAIL text
(`port_symusage.Usage.set_asm_text`), passed by both callers. A `b` counts because a tail branch is an
entry too ((WWWW)).

**(ZZZZ) THE WORD AT A GLOBAL IS THE CALL TARGET, NOT A POINTER TO A TABLE.** `lwz r12, lbl_807C8A98`
loads the WORD at 0x807C8A98 into CTR, so the body CALLS that word. The case's first version planted a
pointer to a table of functions, the recorded dispatch target became the case's SCRATCH ADDRESS, and
the tracked test asserted the table's CONTENTS and failed with the address in its own message. **A
`lwz` then `mtctr` is ONE indirection; `lwz r12, 0(r3)` then `mtctr r12` is two - and the two idioms
are one instruction apart in the same body** (0x80479B18 vs 0x80479AA4).

**(AAAAA) A MUTATION THAT PATCHES ONE OF TWO WRITES TO THE SAME GLOBAL IS AN EQUIVALENT PROGRAM.**
`main` writes the lazy-init flag in BOTH arms; patching the first arm's `stb` read **0 differing** and
that is CORRECT ((QQQQ)) - the second arm still set it. The observable form of "the flag is never set"
patches BOTH, and then it reads 24. A 0-differing mutation is a measurement of the MUTATION first.

**(BBBBB) A PROTOTYPE IN THE LAYER'S API HEADER IS A COMPILE ERROR IN THE NATIVE STUB GENERATOR.**
`port_native_link.py` emits `void <name>(void) { ++hits; halt(name); }` for every name in the gap and
compiles that file with `tls_guest_api.h` FORCE-INCLUDED, so a prototype WITH PARAMETERS there is a
`conflicting types` ERROR: MEASURED, 38 diagnostics on the first link after `main` landed. **The header
is the LAYER'S API - the bodies the port IMPLEMENTS**; a callee that is only REFERENCED is declared
where it is used. (A data `extern` is safe there: the generator defines functions, not objects.)

**(CCCCC) A PREDICTED COUNT MUST BE DERIVED FROM THE OCCURRENCE TABLE, NOT FROM ARITHMETIC IN PROSE.**
The mutation that drops both `stb`s moves the five non-init rows, and the docstring said "5+4+4+4+4 =
21" while the measurement said 24. Rows 0..4 occur FIVE times each (37 = 4x8 + 5) and only rows 5..7
four, so it is 5+5+5+5+4. **The formula is the table, and an arithmetic line typed from memory is a
third copy of it** ((VVV) in a new place).

**(DDDDD) `<string.h>` ON A GUEST BODY IS A CONFLICTING DECLARATION.** The tree's `include/types.h`
(reached through `tls_platform.h`) declares `memset`/`memcpy` with **u32** counts and the CRT's
prototypes are **size_t**, so including <string.h> in a port body is an error before it is a style
question. `extern unsigned long long strlen(const char*);` and `extern char* strcpy(char*, const
char*);` are what bind, in the harnesses and in the native link alike. **AND THE PRICE TOOL'S
"NEITHER" IS A STATEMENT ABOUT THE CURRENT BINARY, NOT ABOUT THE CRT'S ARCHIVE**: `strcpy` read
NEITHER because nothing referenced it yet, so AP-GH's derived `164 -> 185` is `184` measured - one
over-prediction per host name.

**Carried and still true**: every instrument clean is not attribution-neutral; a charge delta may be
pure attribution; never bisect with a hand-rolled replica of the gate; a 900-frame non-dispatch
over-counts ~5×; a manifest comment is not a row; a hold changes the manifest, so finalize holds
BEFORE the gate; a pc row whose body is `return cpu->lr` is a four-column row and dispatches; an
**indexed** `psq` form is not an update form (**`psq_lux` is BOTH**); a row runs only where the guest
landed on a BLOCK BOUNDARY and an unmigrated predecessor chains in-block; a "REFUSED" header note is
a standing defect — re-price it; `--blocks 0` = UNLIMITED; the handover must be 1 680; **if `git
status` shows files you did not edit, stop**. A SYMBOL MAP ANSWERS "WHERE IS IT" FOR CODE TOO. A
TRANSFORM'S CENSUS IS A REGEX, AND A REGEX WITH A HOLE IS A SILENT MISS. A PROTOTYPE IS NOT A CALL.
A GUEST POINTER IS 4 BYTES. A GUEST FLOAT IS BIG-ENDIAN BYTES, NOT A C `float`. A DECOMPILED ASM
BODY IS THE SPECIFICATION, INCLUDING ITS ASYMMETRY. **A MACRO IN THE DECOMP'S ASM IS NOT AN
INSTRUCTION — AND THE RENDERER'S OWN C IS THE ARBITER FOR EVERY ONE OF THEM.**

## Definition of done for the session

One of: **a native executable that boots** — `python tools/port_native_link.py --run` printing the
**The AP-GA session closed the first two of these** (`--run` prints the loaded image and the boot
state, and `--call fn_8061BB70` names the first stub reached at run time). What is left:

One of: **a DMA model for the locked cache** with the transfer's home decided (the platform's `mtdmau`
setter is the honest place) and the 2 048-case consequence for kinds 45/46 measured - item 0a, the
right second half of item (d) — **CLOSED IN AP-GC** (§36), together with a correction nobody ordered:
both bodies' direction labels; **the ENTRY CHAIN decided and, if (a), begun** - what "start the guest"
means, written down before any body is transliterated (item 0c), because the retail entry and `__start`
are `asm` and `WinMain` has no C body anywhere; **the RULE for the seven other runtime names the tree
defines** (`abort`, `malloc`, `free`, `memcpy`, `memset`, `puts`, `strlen`) and the exposed call sites
measured (item 0b, trap (GGGG)) — **CLOSED IN AP-GD** (§37): the rule is three mechanical
checks, the seven are protected by `port/exclude.txt` and that is now ASSERTED, and the one that was
really the tree's (`exit`) is gone from the tree rather than avoided; **`atn_HUD_projectWorldPoints`
written** - 476 B, **0.342 %**,
`src/game_hud.c`, the LAST body of the Phase 1 timeline, closure **1 body / 476 B: itself**; a
`main`/`WinMain` written and measured against the 165; targeted content that dispatches
previously-unreached rows with proof; or a new measured mechanism. **Re-pricing a REFUSED note is also
a valid session.** — **AND IT WAS: AP-GE re-priced item 0c's own first sub-batch and split it**
(`InitMetroTRK_BBA` is 133 bodies and a branch the disc does not take; `__init_user` is 104 B and was
paid), **and found the entry chain's real second half is a TABLE (101 constructors, 88 invisible), not
a call graph.**

For a Phase 1 change the proof is the compile pass rate and the census identity, not a picture — and
it must state **what it refused, what it did not place, and what it introduced and supplied itself**.

**AP-GM'S DoD, FOR THE NEXT ONE TO COPY**: `atn_Model_updateAnimation` sliced, priced and measured — or
**a new measured mechanism** — with `differing: 0`, a THIRD READING that recomputes every compared field
from a different source (AP-GM's reads `orig/main.dol` itself), mutations with predictions DERIVED from
the lattice, a §-record in `docs/PHASE1_CODE_LAYER.md`, a banner in `DEEPSEEK_HARNESS_HANDOVER.md`
§5c.46, and this file re-fronted. **The cheapest named slice is now `fn_80607120`** (32 B, 8
instructions, ZERO callees, one unplaced data word) — **the last leaf under 40 B on the chain**, and
cheaper than `mem_realloc`'s 440 B. **THREE batches have now met this DoD with bodies of 92, 20 and 24
bytes**, and the lessons to carry are: a hand fold of a bitfield instruction is a derivation with a
DIRECTION in it (use the oracle's mechanical `rotl & mask` — AP-GN); a line is not a case when you
predict a mutation's count (AP-GN); a mutation that does not move the statement it names reads 0, so a
prediction is what gives the silence a meaning (AP-GO); and an invariant between two compared fields
must account for the paths where they legitimately coincide (AP-GO).
AP-GA's answer: **refused `-mcmodel=large` as the fix** (it links and jumps into PowerPC - (HHHH)),
refused the generated thunk section for the same reason, refused to edit the 228 baseline in place
(it was re-derived by union and the derivation printed), and refused to guess an entry point
(unchanged: the retail entry and the `__start` scaffold are `asm`, `WinMain` has no C body anywhere);
**REMOVED one symbol from the data layer** (`PlayRecordCallback_805F7050`, DATA -> CODE) and placed
nothing new; introduced the alias/base-name rule in `port_symusage.py` and its use in
`port_platform.py`'s provenance split, the re-derived baseline `port/link_baseline_ga.txt` (229),
`ExitProcess` termination in the platform's default halt, the probe's generated boot report,
`--call <symbol>` with its assembler-alias binding, the merged stdout/stderr, the widened diagnostic
filter, `g_native_stub_hits` as an `extern`, and **three traps (GGGG)/(HHHH)/(IIII) plus the
correction to (FFFF)** - and **moved no runner byte**, so the manifests, the binary hash, the
2 048-case comparison and the 990/990 build are untouched.

AP-FY's answer: refused the `huge area AND idx NULL` cell (in the `r25 == 0` half the area id IS
the non-indexed bodies' count, so it is a 0x08000000-iteration hang) and `fn_8009A0F8`'s count in the
other half (one locked-cache buffer cannot hold two strides' patterns); placed nothing; introduced the
body, ONE prototype, kind 50, **`tls_platform.h` part 7** (the modelled `r1`), eleven case blocks, the
ten-row lattice, **the five recorders**, `o_atn_Model_updateMatrices` and its driver arm, one probe
arm, one report arm, `test_model_update_matrices()` (14 checks), one skip-list entry, **three fixes to
`build/asm_diff.py`**, and **three traps (CCCC)/(DDDD)/(EEEE)** - and **NO data symbol**, so the
data-layer census stayed at `609 = 382 + 224 + 3`.
AP-GC's answer: **refused the runner's `blocks * 32` as the MODEL** (it reads the count out of the
register, so `blocks = 0xFFFFFFFF` transfers 4 GiB - 32; the two `rlwinm`s keep SEVEN bits, and
`fn_805ED460` never passes more than 127 so the retail never reaches the difference), refused the
`mtdmau` setter as the TRIGGER (it carries five of the count's seven bits), refused a third copy of
the register encoding in the platform (the primitive takes DECODED arguments and has exactly two
callers), refused to let the harnesses keep reading the case's locked-cache seeding while the oracle
moved bytes (a silent split), and refused the engine's own two masks as the mutation target (the decode
absorbs them - measured 0 differing, so the mutations aim where the fields are named); **placed no data
symbol** (data layer stays `609 = 381 + 225 + 3`); introduced the engine, its decode, its counter and
eight constants, the `HID2[DMAQL]` drain, `port/code/focus_dma.c` **and its native-link skip entry**,
two case blocks with two patterns, the 32-byte block index, six published words and two digests,
`test_lc_dma` 9 -> 20, the re-seeded focus and root case sets, `build/a5_third.py`,
`build/a5_mutations.py`, and **three traps (KKKK)/(LLLL)/(MMMM)** plus **the correction of AP-FV's
direction labels in five files** - and **moved no runner byte**, so the manifests, the binary hash, the
2 048-case comparison and the 990/990 build are untouched.

AP-GD's answer: **refused the "rename in the platform layer" answer** (a rename cannot reach the
CRT's internal callers - the SHADOW is what has to go), refused a link-time shim (a duplicate
definition is a link error and `--defsym` cannot override an object), refused to call the seven
"handled" because the link is green (the protection is one text file, so it is now asserted), and
refused to count `port/code`'s references as defects (they are the guest's own calls: `dungeon.c`'
s `memset` is the guest calling the guest's); **placed no data symbol** (data layer stays
`609 = 381 + 225 + 3`); introduced `init_user.c` in `port/exclude.txt` with its justification, the
stale-object PRUNE in `tools/port_build.py`, `tools/port_host_names.py` (R1/R2/R3, `--check`),
`build/host_exit_probe.c` (the two-line before/after), and **two traps (NNNN)/(OOOO)** plus **the
correction of trap (GGGG)** - and **moved no runner byte**, so the binary hash, the manifests, the
2 048-case comparison and the identity are untouched (only the BUILD census moved, 990/8 -> 989/9).

AP-GE's answer: **refused item 0c's own first sub-batch as written** - `InitMetroTRK_BBA` is priced at
**133 bodies** and the retail only calls it when `__get_debug_bba()` returns 1 (`bc 4,2` at
0x8000419C), so it is a debugger attachment on a branch the disc does not take, not a start-up path;
refused `main` as this session's body (its closure is **3 823 bodies** - the game - and 1 160 B is a
session of its own); refused to hand the case a pointer to the constructor table (the address is part
of the body: `lis`/`addi` at 0x805F88F0/F4); refused to print the `.ctors` words in the report (the
case wrote them - trap (VVV)); refused to model the saved `r31` from a register the case cannot drive
(both models declare it 0 and say so); and refused to let the two models use different frames for this
kind, with the reason written down in both files; **PLACED ONE data symbol** (`_ctors`, 0x8072D2A0 -
`609 = 381 + 225 + 3` -> **`610 = 382 + 225 + 3`**, the first non-`lbl_` placement since AP-GA removed
one); introduced `port/code/init_user.c` (`__init_user` + `static __init_cpp`, 26 cited instructions),
one prototype + one `extern`, kind 51 with its two axes and its three poisoned frame words,
`TLS_CASE_INIT_FRAME`, `test_init_user()` (16 checks, including the IMAGE's own 101-constructor census),
the `_ctors` defsym in THREE copies of the data-layer list plus `port/defsym_extra.txt`, the `.ctors`
section in `tools/port_entry_chain.py`, `--entry` and the name-resolving resolver in
`tools/port_native_link.py`, `build/ctors_probe.py`, `build/a6_shape.py`, `build/a6_third.py`,
`build/a6_mutations.py`, `build/a6_stride_third.py`, and **three traps (PPPP)/(QQQQ)/(RRRR)** - and
**moved no runner byte**, so the binary hash, the manifests, the 2 048-case comparison and the
989/989 build are untouched.

AP-HB's answer: **refused bill (b)** (moving `CASES` to 2 368 would have moved every kind's row count,
the fixture table and every historical census, and bill (a) was MEASURED to be safe), **refused both of
AP-GY's folds as mutations at SH = 16** (`13..15 +- 16` are both `29..31` and `rotl(x,16) ==
rotr(x,16)` for every word, so they are the correct function - asserted at 27 of 27 instead), refused
a third "generic fold template" mutation whose expression shifts a 32-bit word by 32 and collapses to
the constant zero (it models no function a person would write), refused a fixture row for kind 73 (two
fields 0x3A8 apart) and refused a second body in the batch; **placed nothing** (the body's ONE data
reference, `__GXData`, was placed in AP-EX); introduced `GXSetTexCoordScaleManually` in
`port/code/gx_texture.c` as its THIRD body, kind 73 with its 9 x 3 = 27-cell lattice, its write and
report arms and its `TLS_CASE_SCRATCH+0x53000` block, `o_fn_80617200` and its driver arm,
`test_gx_tex_scale` (16 checks), `build/a27_third.py`, `build/a27_mutations.py`, `build/a27_bill.py`
and `build/a27_forward.py`, the kind-73 blocks in `build/a6_shape.py`, **the `reachable_cells`
derivation in `build/a24_third.py` and `build/a26_third.py`** (bill (a)), the re-emitted fixture table
and the skip-list edit in `tools/port_code_check.py`, the header prototype, **and ONE correction** to
AP-HA's banner in `gx_tev.c` (the truncated search that produced "defined nowhere") - and **moved no
runner byte**, so the binary hash, the manifests, the `2 048 / differing 0` comparison and the 989/989
build are untouched.

`python tools/port_platform.py` must read **5/5 AND N/N** units compiling, **N passed 0 failed on ALL
THREE test sets** (`91` / `49` / `869` today), the link's distinct count with its provenance split, and
**baseline = RESOLVED + still-missing** with `NEWLY undefined` as its own line;
`port_code_check.py` must read `differing: 0`; `port_code_proto.py` must read **0 incompatibles**; and
`python tools/port_build.py --be` must still read **989/989, 9 excluded** (and print its prune), and
`python tools/port_host_names.py --check` must read **PASS**. No gate is owed as long as
no runner byte moves — if one does, the full batch rules apply: gate PASS with `--check-rows` clean
under the five `TLS_NATIVE_*` vars, zero `[NativeCheck]` of every kind, no `[NativeLeak]`,
`[NativeMem] … 0 differing` and 0 non-RAM, `[NativeFifo]` with a non-zero stream(s) compared and
differing 0, charge = ledger with any delta explained line by line, the references as recorded in
`tools/invariant.ps1`, a binary hash in `logs_ap/exe_batch73.sha256`, reconcile clean, no undispatched
enabled row, an armed register check that did not grow, and a control run first with nothing else
running.

**Naming**: the section tags are a namespace — `AP-EE … AP-HD` are used; **`AP-HE` is free**, and the
next trap letter after **(PPPPPP)**. A second
batch of the same mechanism shares the tag with `(BATCH 1)` / `(BATCH 2)`. **The control tag for the
next session is `base_next74`** (still unused — AP-HB moved no runner byte either, so it ran no
control; `base_next70` is AP-GI's and read **321 000 blks at frames 180 AND
300, shadow 0 page(s) differ, exit 0, 31.0 s**, with `[AuroraPublish]` 500 frame(s) / 233 draw(s) / 16
copy cmd(s) / failures 0 — and AP-GI moved no runner byte either, so it is the tag to REUSE if the next
session does not run a control; `base_next69` is AP-GG's, 34.6 s; `base_next68` … `base_next45` all read
the same counts).
