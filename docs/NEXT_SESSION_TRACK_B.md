# TRACK B — NEXT SESSION (paste as the first message of the session)

> The banner below is the newest one (AP-FR); anything older is in this file's history:
> `git log --oneline -- docs/NEXT_SESSION_TRACK_B.md`. The per-section record — decisions, proofs,
> refusals and every trap — is **`docs/PHASE1_CODE_LAYER.md` §25 (AP-FR)**, §24 (AP-FQ), §23 (AP-FP),
> and the earlier §1–§22. **`DEEPSEEK_HARNESS_HANDOVER.md` §5c.46 has banners up to AP-FR at the END
> of that file — but AP-FP (BATCH 14) and AP-FQ (BATCH 15) have NO banner there at all**, because
> those two sessions recorded themselves only in `docs/PHASE1_CODE_LAYER.md` §23/§24; the AP-FR
> banner says so at its head. Its front page is stale by many batches. **Read the §5c.46 blocks from
> the END, newest last, or read this file.**

> **§5c.46 AP-FR (BATCH 16, NEWEST): THE LAST FOUR LEAVES OF THE CLOSURE LAND — `fn_80099F74` (164 B, 0.086 %), `fn_8009A018` (224 B, 0.016 %), `DCZeroRange` (44 B, 0.058 %) and `fn_80476130` (28 B, 0.060 %), 460 PPC bytes between them, and `atn_Model_updateMatrices`'s closure moves 13 bodies / 6 100 B → 9 / 5 640 B while `atn_HUD_projectWorldPoints` moves 14 / 6 576 → 10 / 6 116.** The two `game_focus.c` bodies are the matrix-BLEND loops (`out = A*wA + B*wB`, and the same with a THIRD term), twelve paired-single instructions per matrix around one 0x14 / 0x1c RECORD, six `psq_lux`/`psq_lu` loads and six `psq_stu` stores per output, every index a WORD scaled by a SIGNED `mulli …, 0x30` with no bounds check; `DCZeroRange` is the `dcbz` range zeroer (11 instructions); `fn_80476130` is `self->[4] ? self->[4]->[0x6c] : 0`. `228 = RESOLVED 62 + still-missing 166`, `READY 158 / BLOCKED 3` (share **0.488 %, unchanged**), link 166 distinct, vectors **91 + 49 + 471**, units **5/5 + 18/18**, proto **44 = 44 + 0** with `24 call sites = 18 compatible + 6 refused`, data layer **609 = 382 + 224 + 3** (`6D73C09F…`, **NO new symbol**), `990/990`, **`NEWLY undefined: 0`**, **2048 cases / 0 differing over 40 kinds**. **The LINK and the IDENTITY do not move**, because none of the four is in the 166 — every one is called only from `asm` bodies — and that is the fifth batch in a row whose work the share ranking cannot see. **THREE TRAPS.** (JJJ) **A DO-WHILE LOOP MAKES COUNT 0 A HANG, NOT A NO-OP — AND ITS TEST-FIRST SIBLING IS THREE FUNCTIONS AWAY**: both blends are `mtctr r6` + `bc 16, 0` (`bdnz`), which decrements 0 to 0xFFFFFFFF and walks **2^32 matrices**, while `fn_8009A490` — whose case set AP-FM built on "count 0 writes NOTHING" — is `b` past the body to `cmpwi`. A generator copied from the sibling hangs the harness on its first run (a hang, not a failure: AP-FN trap (RR)); the generator drives 1..3 and `test_matrix_blend` NAMES the 2^32 walk without driving it. `DCZeroRange` repeats the shape — its `blelr` is the only thing keeping a zero block count out of the loop, and `(nBytes + (addr & 31) + 31) >> 5` can be 0 with `nBytes != 0` when the sum wraps. (LLL) **A SHAPE CENSUS CAN BE CHECKED AGAINST ITS FORMULA, NOT ONLY COUNTED**: AP-FN and AP-FQ found their defects by counting shapes; this batch PREDICTED the count first — `DCZeroRange`'s 6-length x 8-offset lattice over 51 ordinals gives **9 / 13 / 21 / 1 / 7** zeroed named words and the run printed 9 / 13 / 21 / 1 / 7, the `9` being the early returns and the `1` the single cell (len 0x100, off 0) where `(256 + 31) >> 5 = 8` blocks stop at 0xFF and the NINTH IS NOT REACHED — and the blends returned **17 / 17 / 17** for counts 1 / 2 / 3, the mixed-radix lattice exactly. **A census with the right number of buckets says the set does not reach zero; a census that matches its formula says the set reaches the arm it names.** (KKK) **`ps_muls0` IS INDISTINGUISHABLE FROM `ps_muls1` WHEN THE OPERAND CAME FROM `lfs`**, because `lfs` writes BOTH halves (`fpr[d]` AND `ps1[d]` in the chunk's own rendering) — a property of the retail, stated so it is not "corrected" into an untestable change. **And the batch's first two failures were BOTH its own test** (trap (XX), 5th and 6th occurrences): one expectation used `b[1] + c[1]` where the body computes `b[0] + c[0]`, and the other exposed a REAL hole — `c` had been planted at two source slots, so `idxC = 2` and `idxC = 3` returned the same number and the check could not fail for the reason it named (fixed with a FOURTH distinct matrix, 65 against 45). Also: `dcbz` has **no model in `cpu.c`**, so the second reading is the CHUNK'S OWN INLINE RENDERING (`ea &= ~31` then eight `mem_write32`) — the AP-FJ situation with the sign flipped; `port/code/event_mgr.c` is a NEW unit that needed no list edited; and `TLS_CASE_KINDS` 36 → 40 re-pointed every fixture row at another kind (26 checks failed, AP-FB trap (a) reproduced) so `--write-fixtures` re-emitted the table, 20 kinds covered → **21**. **No runner byte moved, so no gate is owed.** Detail: `docs/PHASE1_CODE_LAYER.md` §25.

> **Older banners (AP-FQ … AP-FA) are in `git log --oneline -- docs/NEXT_SESSION_TRACK_B.md`**, and
> their per-section records are `docs/PHASE1_CODE_LAYER.md` §24 (AP-FQ: the lockon target-texture
> update, 628 B), §23 (AP-FP: `mem_alloc`, the third constructor copy, the 5-vs-3 answered), §22
> (AP-FO), §21 (AP-FN), §20 (AP-FM), §19 (AP-FL) and so on. That history is the record of every
> decision, refusal and trap; this file carries the current state and the traps that still bite.

You are **Track B** (native PC port) for *Project The Maybe(Not) Last Story*. Workspace
`G:\Program\Project The Maybe(Not) Last Story`, branch `track-b`. The destination is a native x86-64
build from decompiled C, not a faster static-recompilation runner.

First: read `docs/PHASE1_CODE_LAYER.md` in full — §1–§8 are AP-FA, §9 AP-FB, §10 AP-FC, §11 AP-FD,
§12 AP-FE, §13 AP-FF, §14 AP-FG, §15 AP-FH, §16 AP-FI, §17 AP-FJ (the boot path's layer 3 closes,
the head by share lands, one body's name lies about it), §18 AP-FK (the re-priced body lands: a
signed modulus that writes before its own table), §19 AP-FL (the head's closure's three leaves:
272 bytes worth 1.96x the whole remaining queue, an argument rotation that is the body, and a
comparison that agreed with itself over stale memory), §20 AP-FM (the array walker: 116 B for
0.480 %, a test-first loop whose count is UNCLAMPED, and TWO of the batch's own new instruments wrong
before the body was), §21 AP-FN (the allocator: 872 B, a mechanical two-readings check, and a case
set that never reached an arm), §22 AP-FO (the indexed sibling, and a census that cannot see a
signature on two lines), §23 AP-FP (the third copy of the constructor: `mem_alloc`, the 5-vs-3
answered, a `bc` whose CR0 a `subf` with Rc=0 never set, and a model that read an argument register
after a call), §24 AP-FQ (the last leaf but one: a lazy 0x14-byte record allocated at four sites, a
two-guard free through a BORROWED tree body, a test-first loop, a whole-log digest, and a case arm
that armed a byte at the wrong offset for one run) and **§25 AP-FR (the last four leaves: two
DO-WHILE blend loops whose count 0 is a 2^32-iteration hang, a `dcbz` whose reference is the chunk's
own inline rendering, a shape census predicted from its formula and matched, and two failures that
were both the test)** — then `docs/PHASE1_PLATFORM_MODEL.md` §1–§8 and §12, then
`DEEPSEEK_HARNESS_HANDOVER.md` §5c.46 **AP-FR** (and AP-FO, which is where its banner chain
resumes; AP-FP and AP-FQ have no banner there — see the note at the top of this file).

## The one-sentence state

**The runner is untouched and the accepted state is still 2 259 rows** — gate PASS attempt 1
(`logs_ap/gate_b101_penult_ship.log`) at popup `A81F3E35…`, content `54CB46BD…`, handover 1 680, save
1 348 992 / 29 344 B, charge **45 240 597 = ledger** (220 301 745 probes, 2 259 pcs), `[NativeMem]`
**4 631 307 124 / 0 differing / 0 non-RAM**, `[NativePiece]` **207 324 801 calls 0/0/0/0** with the
armed YES line, `[NativeFifo]` **27 655 053 streams / 1 259 363 038 B / 0 differing / 0 skew**,
`[NativeCheck]` 0, no leak, frame block total **37 884 706 with 0 of 118 sampled frames differing**,
binary **`A305A6E7…`** (`logs_ap/exe_batch72.sha256`), manifests **`21DD1C9A…`** on both copies.

**And Phase 1 has moved FIFTEEN batches since AP-FC without touching it**: the code layer is now
**`228 = RESOLVED 62 + still-missing 166`** (`189 = 25 implemented + 166`), **`READY 158 / BLOCKED 3`**,
**91 + 49 + 471** vectors, **5/5 + 18/18** units, `990/990`, **0 incompatibles**, `NEWLY undefined: 0`.
**THE BOOT PATH HAS NO MISSING SYMBOL LEFT** — `port_boot_order.py` prints no layer line at all and
"of the missing: 0 are on the entry path" — and **the live share left in the 158 READY bodies is
0.488 %**, of which **0.342 % is one closure** (`atn_HUD_projectWorldPoints`, **now 10 bodies /
6 116 B**, whose remaining leaves were worth **~2.22 %**). **Five consecutive batches have now proved
the ranking's universe is the wrong one**: nine bodies that `port_code_price.py` cannot see (called
only from `asm` bodies, so absent from the link's undefined set) have been worth **1.999 %** — four
times the queue the price list ranks.

## State you inherit (verify, do not trust)

| item | value |
|---|---|
| runner | **2 259** enabled manifest rows (**335** commented: 113 `UNPROVEN`, 210 `HELD`), `port_split_bl.py --check-rows` **0 of 2 259**, reconcile clean (**2 887** rows defined), binary **`A305A6E731EE612E204EC48E9D67F31D88AA8E9A393D3F23E28CFA97C63648B6`**, manifests **`21DD1C9AED54B2BB80532B96C5DB04D10C74D308BF71C2A3C1B9F00D8BC515C7`** on both, 537 `port/native/fn_*.c` body files |
| gate | **PASS attempt 1**, `logs_ap/gate_b101_penult_ship.log` — **still describes the tree**, because AP-EY … AP-FR rebuilt nothing the runner links |
| Phase 1 layer | `python tools/port_platform.py` → `platform layer: 5/5` · **`code layer: 18/18`** · **`91 passed, 0 failed`** · **`49 passed, 0 failed`** · **`471 passed, 0 failed`** · `link: 166 distinct` · `CALLED 165 = A 161 + B 1 + C 2 + D 1` · `REFERENCE-ONLY (DATA) 0` · `absent 1` · **`228 = RESOLVED 62 + still-missing 166`** · **`NEWLY undefined: 0`** |
| code layer | `port/code/`: `tls_ppc_fp.c`, `vec.c`, `mtx.c` (3 bodies incl. `PSMTXConcat`), `gauge.c`, `gx_vertex_cache.c`, `net_sdk_025.c`, `audio_mix.c`, `cocoon_shockwave.c`, `town.c` (+`fn_800832AC`), `strings.c`, `dungeon.c` (8 bodies + `mem_getAllocSize` + `mem_alloc`), `lockon.c`, `cache.c` (the HID0 trio, `fn_805ED2C0` and **`DCZeroRange`**), `depth.c`, `minimap.c`, **`focus.c`** (4 bodies: `fn_8009A490`, `fn_8009A504`, **`fn_80099F74`**, **`fn_8009A018`**), **`event_mgr.c` (NEW: `fn_80476130`)**, `tls_guest_call.c`, `code_test.c` (**471 checks**), `code_cases.h` (**40 kinds**), `oracle_ref.c`, `code_probe.c`. Headers: `tls_ps.h`, `tls_guest_call.h`, `tls_guest_api.h` (**44 prototypes + 24 extern data symbols**; a trailing comment after a `;` makes a prototype invisible to the census, so keep declarations bare), `tls_platform.h` (part 6: the locked L1 scratchpad) |
| the proof | `python tools/port_code_check.py` → `cases compared: 2048 ; differing: 0` (**40 kinds**) · `frsqrte`: of 4 096 sampled positive inputs the project's estimate model and an exact 1/sqrt differ in the ESTIMATE for 1 794 and after the caller's Newton step for 177 |
| the prototypes | `python tools/port_code_proto.py` → **44 implemented = 44 defined + 0** · call sites **24 = compatible 18 + refused 6 + unclassified 0** · **0 incompatibles** · **0 header promises** · 1 RETURN-TYPE (`game_map.c:37`). The 6 refusals are argument-less decompiled call sites: `game_stage_bgm.c:207`, `game_quest_reward.c:108`, `game_drv_gx_tex_cache.c:177`, `game_net_sdk_025.c:173`, `game_depth.c:211` and `:218`. **The AP-FL/AP-FM/AP-FN/AP-FP/AP-FQ/AP-FR bodies have NO call site at all** (they are called only from `asm` bodies): the four new ones read **1, 1, 3 and 4 `(void)` declarations** respectively, 0 compatible, 0 INCOMPATIBLE — and the scanner is COMMENT-BLIND |
| data layer | `python tools/port_defsym.py --from build/link_undefined.txt --from build/link_undefined_platform.txt --from port/defsym_extra.txt --out build/guest_data.ld --rsp build/defsym_args.rsp --map build/symbols.map` → **census 609 = placed 382 + CODE 224 + unresolved 3**, **373 from the name + 9 from the map**, **12 suffix cross-checks: 12 agree / 0 conflict**, all 382 in MEM1, fixed point **`6D73C09F…`** (UNCHANGED by AP-FR — the four bodies read no global). **`port/defsym_extra.txt` is TRACKED and must stay complete**: the fixed point lives in `build/` (gitignored), and rebuilding from the link lists alone LOSES every symbol the port introduced while the total stays the same (AP-FG trap (b)) |
| the queue as a graph | `python tools/port_boot_order.py` → **166 missing**, **READY 158 (0.488 %) / BLOCKED 3 (0.000 %)**, **NO layer line: `of the missing: 0 are on the entry path`**, fan-in still **`fn_80716420`**. 5 unresolved: `IOS_Close`, `IOS_Ioctl`, `WinMain`, `dvd_prepareDriveReset`, `net_listRemoveNode` |
| the closure pricer | `python tools/port_chain.py <symbol>` → the transitive closure from the `asm` bodies. **`atn_HUD_projectWorldPoints` reads 10 bodies / 6 116 B** and **`atn_Model_updateMatrices` 9 bodies / 5 640 B** — with `DCZeroRange`, `PSMTXConcat`, `atn_Matrix_copy`, `atn_Matrix_concat`, `fn_80099F74`, `fn_8009A018`, `fn_8009A490`, `fn_8009A504` and `fn_80476130` listed as reached-and-native. **This is the tool the last FIVE batches were chosen by** — its universe is the `asm` bodies, not the link |
| the retail reader | `python tools/port_retail.py <addr> <bytes> [--follow]` → a function's retail instruction stream with its `bl`/`b` targets named. **This is the SECOND READING the method requires** |
| address provenance | `python tools/port_bytes.py` → the address of a symbol derived by MATCHING BYTES; **14 of the ELF-derived addresses are UNVERIFIED** (`port_boot_order` prints the WARNING). 4 RETARGETs recorded. **`build/symbols.map` has NO `PSMTX*`/`atn_Matrix_*`/`DCZeroRange`-family entry beyond the name itself** — AP-FL located its three bodies from the instruction stream |
| code layer, priced | `python tools/port_code_price.py` → **166 = 161 with a chunk label + 5 with NEITHER**, total measured share **0.488 %**, of which **0** is left in a runner port body. Top: `atn_HUD_projectWorldPoints` **0.342 %/476 B**, `fn_80209960` 0.026 %/2 560 B, `fn_802150F0` 0.015 %/4 944 B. **This list is the LINK's undefined set, so it CANNOT see a body called only from `asm` — which is where FIVE batches of work came from** |
| cheapest closures | `bloom_processPasses` 2/1 460 · `fn_8022A930` 7/5 696 · `fn_80209960` 7/5 696 · **`atn_HUD_projectWorldPoints` 10 bodies / 6 116 B** (its remaining leaves are the share: **`atn_Model_updateMatrices` 0.784 % — 1 036 B in a 9-body / 5 640 B closure**) · `dialog_renderWindow` **460 bodies** · `quest_updateFlow` **493 bodies** |
| image | `orig/main.dol` is the load source (retail, 8 178 976 B, entry 0x80004050, 10 sections, bss 0x807C66C0 + 0xC2CF0 = 0x808893B0). `build/SLSEXJ/main.elf` is the decomp's REBUILD and is **NOT the load source and NOT an address table** |
| derived boot values | `_stack_end` 0x808893B0, `_stack_addr` 0x808993B0, `_db_stack_addr` 0x8089B3B0, `__ArenaLo` 0x8089B3C0, `__ArenaHi` 0x81700000, `_SDA_BASE_` 0x808856C0 (r13), `_SDA2_BASE_` 0x808885A0 (r2) |
| the locked scratchpad | **0xE0000000 + 64 KiB, mapped**; 512 tags of 32 B = the 16 KiB `fn_805ED2C0` zeroes; `tls_platform_lc_dcbz_l` is cpu.c's `ppc_dcbz_l`, and **a machine check there is a NAMED FATAL**. `dcbz` (NOT `_l`) has **no cpu.c model at all** — the reference is the chunk's inline rendering (AP-FR §25.5) |
| endianness | `port_endian.py --scan` → `1051 + 10 + 79 == 1140` (pass 1), `51 + 13 + 10 == 74` (pass 2), `296 = 193 + 103 + 0` (pass 3); `port_build.py --be --endian-scan` → **990/990, 8 excluded** |
| excluded units (8) | `memcpy.c`, `memset.c`, `msl_c.c`, `msl_cpp.c`, `OSError.c`, `__init_hardware.c`, `OSAlarm.c`, `OSContext.c` |
| held rows | all 335 measured on this tree, 0 of 319 dispatch (AP-EW, two gates, ledger bit-identical). `hold_cause.py`'s buckets are SCREENING HINTS, not causes |
| row board | **content-blocked**: `partial_gap.py` reads 0 appendable rows on all 165 remaining partial functions. The lever is targeted input or a save-state |
| dispatch-weighted progress | `port_progress.py --coverage`: every piece **29.11 %** (60.03 % without the idle loop), some piece **40.34 %** (83.20 %) — unchanged by every Phase 1 session, because Phase 1 is not the runner |

## Do first — one control run, and believe it before anything else

```powershell
pwsh -NoProfile -File logs_ap\perf\cadence_run.ps1 -Tag base_next57 -Frames 900
```

`TLS_*` is scrubbed by the script; take `logs_ap/HOST.lock`, delete it after, ONE `tls_runner` at a
time (`Get-Process` first). **Accepted reference**: frame 180 AND frame 300 both read **321 000 blks**,
frame 300 CPU low-teens / high-teens ms, shadow **0 page(s) differ**, exit 0, ~30–35 s. **Every
control in this series has read exactly that** (`base_next45` … `base_next54`, then AP-FR's
`base_next56`; `base_next55` was never used): AP-FR's own read **321 000 at both frames**, CPU
15.13 / 24.85 ms, Gfx 0.27 / 16.03 ms,
shadow **0 page(s) differ**, exit 0, 33.6 s, `[AuroraPublish]` 500 frame(s) / 233 draw(s) /
16 copy cmd(s) / failures 0, `[AuroraDirty]` 716 frames / 654 079 pages — IN BAND, and the tag below
is the next free one. **A slow host is NOT a defect: the block counts and the shadow are the readings
that do not move.** A 900-frame run cannot read the handover or vtx2100: **READ THE FRAME ROWS**, not
the RENDER/STALL tag.

## Then verify the inherit, and stop if any disagrees

```powershell
git log --oneline -4                         # HEAD is THIS BRIEF'S own commit; the three lines under it are the AP-FR batch (the four leaves), ab472950 (the previous brief) and befbfc69 (AP-FQ, the lockon batch). If those three are not your top three, STOP and re-read this file.
python tools/port_split_bl.py --check-rows   # 0 of 2259
python tools/port_reconcile_rows.py          # clean (2887 rows defined)
Get-FileHash port\native\manifest.tsv, build\manifest_full.tsv   # 21DD1C9A… on both
Get-FileHash build\recomp\tls_runner.exe     # A305A6E7… = logs_ap\exe_batch72.sha256
python tools/port_endian.py --scan           # 1140 / 74 / 296 and THREE identities that add up
python tools/port_image.py                   # the retail DOL census, the stack derivation, the SDA pair
python tools/port_platform.py                # 5/5 + 18/18, 91 + 49 + 471, link 166 distinct, identity 228 = 62 + 166
python tools/port_code_check.py              # cases compared: 2048 ; differing: 0  (40 kinds)
python tools/port_code_proto.py              # 44 = 44 + 0 ; call sites 24 = 18 + 6 refused ; 0 incompatibles
python tools/port_chain.py atn_HUD_projectWorldPoints   # 10 bodies / 6 116 B (was 14 / 6 576)
python tools/port_chain.py atn_Model_updateMatrices     # 9 bodies / 5 640 B — THE NEXT BODY's closure
python tools/port_chain.py fn_80099F74       # 0 bodies to write
python tools/port_chain.py fn_8009A018       # 0 bodies to write
python tools/port_chain.py DCZeroRange       # 0 bodies to write
python tools/port_chain.py fn_80476130       # 0 bodies to write
python tools/port_chain.py atn_Lockon_updateTargetTextures   # 0 bodies to write
python tools/port_chain.py mem_alloc         # 0 bodies to write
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

**0. THE ENTRY PATH IS EMPTY, THE 166 ARE NOT WORTH A BATCH, AND THE WEIGHT IS ONE CLOSURE WORTH
~2.22 % — OF WHICH THE LAST FIVE BATCHES TOOK 2.003 %.** `port_boot_order.py` reads **158 READY / 3
BLOCKED**, share **0.488 %**, and **not one missing symbol is on the entry path**. Every cheap body of
weight IN THE 166 is PAID; **every single body left in `port_code_price.py` is worth under 0.026 %**,
so the ranking is no longer where the work is — and the five batches that proved it were chosen by
`port_chain.py`, whose universe is the `asm` bodies rather than the link's undefined set.

**1. THE MECHANISM IS PROVEN END TO END ELEVEN TIMES — REPEAT IT, AND DO NOT RE-DERIVE IT.** Eight
steps, all on disk:

1. read the function's `asm` block in `src/<unit>.c` — **that is the specification, INCLUDING its
   asymmetry** (a `ps_sum0` reads its own destination's odd half; `fres` writes both halves while
   `frsqrte` writes only the even one; a `lis`/`addi` pair is NOT one immediate; **a MWCC macro like
   `clrlslwi` is NOT an instruction**; a `bclr 4,1` IS `blelr`; a `bc 16,0` IS `bdnz`);
2. read its retail rendering — **`python tools/port_retail.py <addr> <bytes> --follow`**, one
   command, which names the `bl`/`b` targets against `build/symbols.map`. **THE RENDERING IS ALSO HOW
   YOU LEARN WHAT THE RUNNER MODELS**: AP-FJ's head was refused for four sessions until the chunk
   showed `dcbz_l` -> `ppc_dcbz_l` and `dcbst` -> the fallback (trap (PP)); AP-FR's `dcbz` had NO
   model at all and the chunk's inline rendering became the reference;
3. transliterate into `port/code/<unit>.c`, one C statement per instruction, in program order, with
   `tls_ps` / `tls_f*` / `tls_be32_ld/st`; a guest indirect call is `tls_guest_call(addr, r3, r4)` and
   an unbound address is a named halt. **A SYMBOL WHOSE ADDRESS THE PORT OWNS COLLAPSES ITS
   `lis`/`addi` PAIR** — `&lbl_X`, never `@ha`+`@l`;
4. add its prototype to `port/include/tls_guest_api.h` (**bare declaration, no trailing comment**) and
   any `lbl_<ADDR>` it reads as an `extern`; if the tree has a call site, **the tree's arity and types
   win**. **IF A CALLEE IS BORROWED FROM THE TREE** (a C body already `T` in `build/port_be/*.o`):
   declare it in the body's own unit with an `extern` and add a transcription to
   `port/platform/test_guest_stubs.c`;
5. add its kind to `port/code/code_cases.h`, its body to `port/code/oracle_ref.c` (instruction by
   instruction with explicit register numbers) and the driver arm to `port/code/code_probe.c` and
   `port/code/code_test.c`; **a case's sub-index is `index / TLS_CASE_KINDS`, never `index & 1`**, and
   a kind whose output is not a contiguous word list needs its own report arm AND must be on the
   emitter's skip list. **A kind whose subject is MODEL STATE publishes it into guest words** (§17.4);
6. `python tools/port_code_check.py` — it MUST print `differing: 0`, **and then COUNT THE SHAPES of
   the emitted lines and match them to what the generator's formula predicts** (trap (LLL));
7. re-emit the fixture table (`--write-fixtures`) — **a fixture table is only valid for the case
   generator that produced it**, and the emitter is idempotent so re-running it is safe;
8. `python tools/port_platform.py` — the identity must add up and `NEWLY undefined` must be explained,
   then `port_code_proto.py` must read 0 incompatibles, then `port_build.py --be` must read 990/990.

**2. `atn_Model_updateMatrices` IS NOW THE WHOLE OF THE REMAINING WORK IN THIS BRANCH — its closure
is 9 bodies / 5 640 B and the root alone is 1 036 B / 0.784 % (1.6x the entire 166).** The eight
remaining leaves, in share order:

| leaf of THAT closure | PPC bytes | its own share | what it needs |
|---|---|---|---|
| `fn_8009A0F8` | 456 | **0.014 %** | `game_focus.c`, d1 — the caller of BOTH blend loops (its tail is where their slots came from); needs `fn_805ED460` and `area_getAreaId` priced |
| `fn_8009A2C0` | 464 | 0.005 % | `game_focus.c`, d1 — the same shape with a 0x20-record stride |
| `fn_800910D4` | 1 456 | 0.002 % | `game_compass.c`, d1 |
| `fn_80090C58` | 1 148 | 0.000 % | `game_radar.c`, d1 |
| `fn_800909B0` | 680 | 0.000 % | `game_radar.c`, d1 |
| `fn_80090834` | 200 | 0.000 % | `game_radar.c`, d1 |
| `fn_800908FC` | 180 | 0.000 % | `game_radar.c`, d1 |
| `fn_805ED5A0` | 20 | 0.004 % | `OSCache.c`, d2 — **a HID2 SPIN: `mfspr r4, HID2` / `extrwi r4, r4, 4, 4` / `cmpw r4, len` / `bgt`**. With DMAQL 0 and `len >= 0` it exits at once; a `len` with the top bit set is `-1` SIGNED and **never exits**. Read AP-FR §25.2's trap (JJJ) before writing its case set |

Also **10 symbols outside `src`'s asm bodies** for that closure: `_savegpr_22`/`_restgpr_22` and
`_savegpr_24`/`_restgpr_24` are the 990 tree's own; `area_getAreaId`, `fn_8008D784`, `fn_8008E2D4`,
`fn_8008EECC`, `fn_805ED460`, `sys_getMainManager` are the ones to PRICE — **check `nm
build/port_be/*.o` before pricing any of them**, because several are already `T` (AP-FR's four bodies
needed no platform work at all). **One or two sessions is the honest estimate.**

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
`tls_boot_map_regions()` / `tls_boot_load()` / `tls_boot_write_bootinfo()`, the stack AND SDA pairs,
`tls_platform_set_time(TLS_TIME_VIRTUAL, 60 000 000)`, `tls_platform_set_halt()`, forty-four callable
bodies, and **`tls_guest_call`'s binding table (five registers wide)**. The interface that sees ALL of
the guest's GIO is `gx_pipeline_feed_byte`/`feed_bytes`. **This is the frontier.**

**5. DO NOT RE-OPEN**: the FP-guard class (AP-EP), the lazy-CR0 class (AP-ET), the appendable tail
(AP-EV), the hold class (AP-EW), the endianness retrofit (AP-EY), the platform model (AP-EZ), the
three code-layer decisions (AP-FA), the five FP functions' arithmetic, the seven AP-FB bodies, AP-FD's
seven-region dispatch, AP-FE's hash, AP-FF's trio, AP-FG's closure, AP-FH's three, AP-FI's HID0 trio,
AP-FJ's two bodies and its mapped scratchpad, AP-FK's `fn_800D6898` and its fifteen-word window,
AP-FL's three matrix leaves and the `or`-rotation of `atn_Matrix_concat`, AP-FM's `fn_8009A490` (the
test-first loop and the parent that does not advance), AP-FN's `fn_800832AC` (container ORDER; `cmplwi`
is UNSIGNED), AP-FO's `fn_8009A504` (the PERMUTED index), AP-FP's `mem_alloc` (the 5-vs-3 answer: the
allocator's two "guards" are the slicer's two BLOCK POINTERS and a cold case's five dispatches are
correct), AP-FQ's `atn_Lockon_updateTargetTextures` (the four `mem_alloc(0x14, 6)` sites, the
two-guard free, the ALWAYS-store below the branch, the five `.sdata2` floats {1.0, 1.0, 0.0, 0.0,
0.0}), and **AP-FR's four leaves, their DO-WHILE counts (drive 1..3 and NEVER 0), `DCZeroRange`'s
align-DOWN block count whose sum can wrap to zero blocks, the two mixed-radix lattices, and the fact
that `ps_muls0`/`ps_muls1` are one instruction behind an `lfs` operand**.
`0x8005B734` stays HELD AS UNPROVEN (it needs a frame-slot instrument, not another bisect).

## Tools you will use

**Phase 1 (the work)**: `python tools/port_platform.py` (compile 5/5 + N/N → the three vector sets →
link → identity, with `NEWLY undefined` as its own line) · `python tools/port_code_check.py` (the
2 048-case bit-for-bit comparison; **`--write-fixtures` rewrites `s_fixture[]` IN PLACE and is
idempotent — use it instead of pasting**; `--emit-fixtures` only prints) ·
`python tools/port_code_proto.py` (the prototype census) · **`python tools/port_chain.py <symbol>`**
(price a dependency closure from the `asm` bodies, and print what it cannot price) · **`python
tools/port_retail.py <addr> <bytes>`** (the retail instruction stream with its call targets named)
· `python tools/port_boot_order.py` · `python tools/port_bytes.py` · `python tools/port_image.py` ·
`python tools/port_code_price.py` · `python tools/port_defsym.py --from … --from … --map
build/symbols.map --rsp build/defsym_args.rsp` (a FIXED POINT) · `python tools/port_symusage.py` ·
`python tools/port_endian.py --scan | --out port/generated/c_only_be` ·
`python tools/port_build.py --src port/generated/c_only_be --out build\port_be --be --endian-scan` ·
`tools/DolRecomp/src/cpu/` (cpu.c = the model of record: the estimate tables at 1128/1139, the
walkers at 1162/1198, `force_25_bit` 1392, the fma tie 1413, `extend_f32_bits` 810, **`ppc_dcbz_l`
1027**, the `ps_*` ops 1789-1897 — and **NO `ppc_dcbz`**) · `recomp/replacements.c` (the instruction
fallback) · `port/generated/asm_inventory.tsv` (15 499 asm functions by measured share) ·
`build/symbols.map` (**39 941 symbols with sizes, `addr size name` — THREE fields**) ·
**`build/guest_image.mem1`** (MEM1 flat: guest address 0x80000000 + N is file offset N — **the THIRD
reading**) · `recomp/host_runner.c`'s `init_wii_low_memory` · **`build/asm_diff.py`** (canonicalises
an `asm` block against `port_retail.py` and compares them MECHANICALLY — AP-FN's instrument).

**Row/runner (only if you take rows)**: `tools/gate_once.ps1 -Log <log>` ·
`docs/apdz_tools/ledger_diff.py <old>.a1 <new>.a1 --frames` · `tools/native_regs.ps1 -Frames 900
-ExtraEnv "TLS_NATIVE_LEAFREGS=1"` · `port_split_bl.py --check-rows` · `port_reconcile_rows.py` ·
`port_row_evidence.py` · `hold_undispatched_rows.py` · `reemit_row_check.py` ·
`port_progress.py --coverage` · `price_fns.py` / `port_emit_batch.py --write` / `partial_gap.py` /
`hold_retest.py` / `hold_cause.py`.

## Traps (all measured; (A)–(E), (AA)–(LLL) are the code layer's)

**(A) A FIXTURE TABLE IS ONLY VALID FOR THE CASE GENERATOR THAT PRODUCED IT** — and a fixture that
omits a field the format prints cannot fail there. Re-emit; never hand-edit. **AP-FR measured the
cheapest form of this**: changing `TLS_CASE_KINDS` 36 → 40 re-pointed 26 rows at other functions and
they failed in the same second.
**(B) AN ADDRESS THAT IS NOT IN THE SYMBOL'S NAME IS NOT CROSS-CHECKED, AND THE REBUILD'S SYMTAB IS
NOT AN ADDRESS TABLE.** Four measured RETARGETs.
**(C) A `lis`/`addi` PAIR IS NOT ONE IMMEDIATE** — in the port, where the symbol IS the address, the
pair collapses to `&lbl_X`.
**(D) A ZERO-ARGUMENT FUNCTION MAKES A `(void)` DECLARATION CORRECT** — classify by SLOT COUNT.
**(E) `extern T *f(...)` AND `x; y;` ARE LEGAL C THAT A LINE-ORIENTED CENSUS MISSES.**
**(AA) A BFS KEYED BY ADDRESS FOLLOWS NOTHING** — fold edges onto the function that contains them.
**(BB) A BIG-ENDIAN ELF READ LITTLE-ENDIAN GIVES A PLAUSIBLE NUMBER** — check `EI_DATA`.
**(CC) `build/symbols.map` IS `addr size name` — THREE FIELDS.**
**(DD) A MISSING-BLOCK BUCKET THAT NAMES ONE BLOCKER IS ONLY AS GOOD AS THAT BLOCKER'S PRESENCE IN
THE LINK.**
**(EE) A RANKING CANNOT SEE A DEPENDENCY.** Price a candidate's CLOSURE before choosing.
**(FF) A HOST LIBC FUNCTION ON A GUEST POINTER ONLY WORKS WHERE MEM1 IS MAPPED.**
**(GG) A GENERIC `(base, count)` OUTPUT REGION CANNOT DESCRIBE A KIND WHOSE OBSERVABLES ARE
SCATTERED** — it will print stale words that agree on both sides and PASS.
**(HH) A FIXED KIND MAKES `index & 1` A CONSTANT** — a case's sub-index is `index / TLS_CASE_KINDS`.
**(II) THE `bc` SENSE BIT IS `0x08`, NOT THE LOW BIT** — settle it with the emitter's own source. A
rendering of `bc 12, 2` is `beq`, `bc 4, 2` is `bne`, `bc 4, 1` is `ble`, `bc 16, 0` is `bdnz`.
**(JJ) A FIXED POINT THAT LIVES IN A GITIGNORED ARTIFACT HAS A SIZE, NOT AN IDENTITY.**
**(KK) A BYTE IS NOT A WORD'S LOW BYTE.**
**(LL) A DEGENERATE-BUT-VALID SIZE CAN MAKE A SENTINEL OVERWRITE ITS OWN HEADER.**
**(MM) AN ADDRESS-TAKEN CALLEE IS INVISIBLE TO A CALL-BASED CLOSURE.**
**(NN) A HOLE FIXED IN ONE COPY OF A REGEX IS STILL A HOLE IN THE OTHER.**
**(OO) A DECOMPILED NAME CAN LIE ABOUT THE BODY, AND THE BODY IS THE SPECIFICATION.**
**(PP) THE REFERENCE MODELS HALF AN INSTRUCTION SET, SO "THE REFERENCE HANDLES IT" IS A CLAIM PER
INSTRUCTION.** In `fn_805ED2C0`: `dcbt` emits nothing, `dcbst`/`mtdbat3l`/`mtdbat3u` are the
instruction FALLBACK, `dcbz_l` is the real model. And **`dcbz` has no model at all** — the chunk
inlines `ea &= ~31` + eight `mem_write32` (AP-FR §25.5). Read the chunk before pricing.
**(QQ) A `*/` INSIDE A COMMENT'S PROSE ENDS THE COMMENT.**
**(RR) A POISONED POINTER FIELD IS A HANG, NOT A FAILURE.** AP-FR's `fn_80476130` case therefore
drives `self->[4]` as either 0 or a REAL block, never as poison.
**(SS) A MODULUS ON A SIGNED NEGATIVE DIVIDEND LANDS OUTSIDE ITS TABLE.**
**(TT) AN ORDINAL-RANGE REPORT ARM CATCHES EVERY NEW KIND ABOVE ITS BOUND** — and both sides agree,
so `differing: 0` does not notice. Read the emitted line for every new kind.
**(UU) A DECOMPILED C CALLER CAN LOSE ITS ARGUMENTS.**
**(VV) AN ORDINAL-RANGE ARM CATCHES A NEW KIND IN THE WRITE ARM TOO, AND `differing: 0` CANNOT SEE
IT.** The seeding arm must sit ABOVE every range arm — **AP-FR's four write arms are the fourth
batch in a row to have to say so**.
**(WW) A CENSUS CAN READ A COMMENT AS A CALL SITE.**
**(XX) A NEW TEST'S FIRST FAILURE IS MORE OFTEN THE TEST THAN THE BODY** — now SIX occurrences;
AP-FR's two were both the test, and one of them (planting the same matrix at two source slots) made a
check incapable of failing for the reason it named. Compute the expectation BY HAND FROM THE
OPERANDS and READ THE VALUES, not the verdict.
**(YY) A PREDICATE THAT ANSWERS THE OTHER QUESTION IS A NEW SUB-SHAPE OF (XX).**
**(ZZ) THE THIRD OPEN ORDINAL RANGE WAS THE ORACLE'S DRIVER.** All three ordinal ranges in the harness
are now CLOSED: the write arm by ORDERING, the report arm by a CLOSED INTERVAL, the driver by a PAIR
plus a loud default.
**(AAA) A CASE GENERATOR BUILT FROM INDEPENDENT-LOOKING MODULO AXES IS A LATTICE, AND TWO PERIODS THAT
SHARE A FACTOR COLLAPSE IT.** (AP-FN: `class = m % 6` with `mode = (m / 2) % 3`.) **The rule AP-FR
used instead: a MIXED RADIX must divide by the PREVIOUS AXIS'S MODULUS** — `count = m % 3,
tuple = (m / 3) % 12` covers all 36 cells exactly once, and the measurement (17 / 17 / 17) says so.
**(BBB) A CLOSED RANGE MUST BE CLOSED OVER THE KINDS THE BLOCK HANDLES, NOT OVER THE LAST ONE THE
AUTHOR REMEMBERED.**
**(CCC) A LINE-CONFINED CENSUS CANNOT SEE A TWO-LINE SIGNATURE, AND THE HOLE MOVES INTO YOUR STYLE.**
**(DDD) A CONDITIONAL BRANCH'S CONDITION IS THE LAST INSTRUCTION THAT SET CR0, NOT THE LAST ARITHMETIC
ONE.**
**(EEE) A MODEL THAT READS AN ARGUMENT REGISTER AFTER A CALL IS READING THE CALLEE'S SCRATCH.**
**(FFF) TWO KINDS OF THING IN ONE FIELD.**
**(GGG) A CASE ARM THAT WRITES A FIELD AT THE WRONG OFFSET IS INVISIBLE TO THE COMPARISON.**
**(HHH) A BORROWED BODY WITH SIDE EFFECTS CAN ONLY BE COMPARED AT ITS BOUNDARY.**
**(III) A DIMENSION THAT SWITCHES EVERYTHING OFF MUST NOT BE AN AXIS.**
**(JJJ) A DO-WHILE LOOP MAKES COUNT 0 A HANG, NOT A NO-OP — AND ITS TEST-FIRST SIBLING IS OFTEN ONE
FUNCTION AWAY.** `mtctr` + `bdnz` decrements 0 to 0xFFFFFFFF and walks 2^32 times; `b` past the body +
`cmpwi` walks zero times. AP-FR's two blend loops are do-whiles while `fn_8009A490`, in the same
file, is test-first — the same generator cannot serve both, and a hang is worse than a failure
((RR)). Drive 1..n, and NAME the 0 case without driving it.
**(KKK) `ps_muls0` IS INDISTINGUISHABLE FROM `ps_muls1` WHEN THE OPERAND WAS LOADED BY `lfs`, AND THAT
IS NOT A HOLE.** `lfs` writes BOTH register halves, so the broadcast half cannot matter.
**(LLL) A SHAPE CENSUS CAN BE CHECKED AGAINST ITS FORMULA, NOT ONLY COUNTED.** Counting found AP-FN's
lattice defect and AP-FQ's byte-at-the-wrong-offset; AP-FR PREDICTED the distribution from
`(nBytes + off + 31) >> 5` over its lattice and matched **9 / 13 / 21 / 1 / 7** exactly, including
the single cell where the ninth block is not reached. A census with the right number of buckets says
the set does not reach zero; a census that matches its formula says the set reaches the arm it names.

**Carried and still true**: every instrument clean is not attribution-neutral; a charge delta may be
pure attribution; never bisect with a hand-rolled replica of the gate; a 900-frame non-dispatch
over-counts ~5×; a manifest comment is not a row; a hold changes the manifest, so finalize holds
BEFORE the gate; a pc row whose body is `return cpu->lr` is a four-column row and dispatches; an
indexed `psq` form is not an update form (**AP-FR: `psq_lux` is BOTH**); a row runs only where the
guest landed on a BLOCK BOUNDARY and an unmigrated predecessor chains in-block; a "REFUSED" header
note is a standing defect — re-price it; `--blocks 0` = UNLIMITED; the handover must be 1 680; **if
`git status` shows files you did not edit, stop**. A SYMBOL MAP ANSWERS "WHERE IS IT" FOR CODE TOO. A
TRANSFORM'S CENSUS IS A REGEX, AND A REGEX WITH A HOLE IS A SILENT MISS. A PROTOTYPE IS NOT A CALL,
AND AN IMPLICIT DECLARATION CHANGES THE CODEGEN WHILE THE TREE STILL COMPILES 990/990. A GUEST
POINTER IS 4 BYTES. A GUEST FLOAT IS BIG-ENDIAN BYTES, NOT A C `float`. A DECOMPILED ASM BODY IS THE
SPECIFICATION, INCLUDING ITS ASYMMETRY. **A MACRO IN THE DECOMP'S ASM IS NOT AN INSTRUCTION.**

## Definition of done for the session

One of: **`atn_Model_updateMatrices` worked** — the last body of weight in the project, 1 036 B,
**0.784 %**, and its closure is now **9 bodies / 5 640 B** — with the identity re-measured and the
closure price re-read (`port_chain.py atn_HUD_projectWorldPoints`: **10 bodies / 6 116 B** today, and
it reads **0 bodies** once this closure is paid, which is when the ROOT itself — 476 B — becomes
writable); `main`/`WinMain` written and measured against the 166; a runtime reachability instrument
that follows `tls_guest_call`'s bindings and reports what a boot actually dispatches; targeted
content that dispatches previously-unreached rows with proof; or a new measured mechanism.
**Re-pricing a REFUSED note is also a valid session** — AP-FJ found two false ones in one session and
each was worth more than a leaf batch.

For a Phase 1 change the proof is the compile pass rate and the census identity, not a picture — and
it must state **what it refused, what it did not place, and what it introduced and supplied itself**.
AP-FR's answer: refused driving count 0 on either blend loop or a wrapped block count, and refused to
poison `fn_80476130`'s `self->[4]`; placed nothing; introduced four bodies (`focus.c`, `cache.c`, the
new `event_mgr.c`), four prototypes, kinds 36–39, two mixed-radix lattices, three tests (26 checks),
the emitter's skip-list entries and **three traps (JJJ)/(KKK)/(LLL)** — and **NO data symbol**, so the
fixed point stayed at `6D73C09F… / 609`.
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

**Naming**: the section tags are a namespace — `AP-EE … AP-FR` are used; **`AP-FS` is free**. A second
batch of the same mechanism shares the tag with `(BATCH 1)` / `(BATCH 2)`.
