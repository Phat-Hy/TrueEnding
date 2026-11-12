# TRACK B — NEXT SESSION (paste as the first message of the session)

> The banner below is the newest one (AP-FT); anything older is in this file's history:
> `git log --oneline -- docs/NEXT_SESSION_TRACK_B.md`. The per-section record — decisions, proofs,
> refusals and every trap — is **`docs/PHASE1_CODE_LAYER.md` §27 (AP-FT)**, §26 (AP-FS), §25 (AP-FR), §24 (AP-FQ),
> §23 (AP-FP) and the earlier §1–§22. **`DEEPSEEK_HARNESS_HANDOVER.md` §5c.46 has banners up to
> AP-FT at the END of that file — but AP-FP (BATCH 14) and AP-FQ (BATCH 15) have NO banner there at
> all**, because those two sessions recorded themselves only in `docs/PHASE1_CODE_LAYER.md`
> §23/§24; the AP-FR banner says so at its head. Its front page is stale by many batches. **Read the
> §5c.46 blocks from the END, newest last, or read this file.**

> **§5c.46 AP-FT (BATCH 18, NEWEST): THE ACCUMULATING RADAR LEAF LANDS — `fn_800909B0` (680 B, 170 instructions), the layer's FIRST SCALAR body, and `atn_Model_updateMatrices`'s closure moves 6 bodies / 5 240 B → **5 / 4 560 B**.** `228 = RESOLVED 62 + still-missing 166`, `READY 158 / BLOCKED 3` (share **0.488 %**, unchanged), link 166 distinct, vectors **91 + 49 + 493**, units **5/5 + 19/19**, proto **48 = 48 + 0** with `24 call sites = 18 compatible + 6 refused`, data layer **609 = 382 + 224 + 3** (`6D73C09F…`, **NO new symbol**), `990/990`, **`NEWLY undefined: 0`**, **2048 cases / 0 differing over 44 kinds**. The body is `dst = src[rec[+4]*0x30]*rec[+8] + src[rec[+0xc]*0x30]*rec[+0x10]` per 0x14-byte record — twenty-four `lfs`/`fmuls` triples, twelve `stfs`, twelve `lfs`/`fadds`/`stfs`, NO `PSMTXConcat` anywhere — and **the FIRST term OVERWRITES the destination** (through the body's own stack temp and six `psq_st` pairs) while **the SECOND is added to what that wrote**, not to the caller's contents: the tracked test pre-fills the destination with 100 and requires 41, not 141. The loop is GUARDED (`mtctr` + `cmpwi` + `ble`), so **count 0 is SAFE and driven** and the census matches the formula exactly (**12 / 12 / 11 / 11** over 46 ordinals). **TWO TRAPS, BOTH FIRST SEEN ON THE ORACLE SIDE WHILE THE LITERAL PORT WAS RIGHT.** (OOO) **A REGISTER ASSIGNMENT BELONGS TO AN INSTRUCTION SEQUENCE, NOT TO A BODY**: the oracle is table-driven on the (correct) argument that every product is computed before any `fadds` runs, so internal registers are unobservable — **and MWCC REASSIGNS ACROSS THE TWO HALVES OF THE SAME BODY**: slot 9's product is `f27` in the first half (@0x80090A5C) and `f11` in the second (@0x80090B48), while `f27` becomes the WEIGHT register (@0x80090AD8), so a table copied from the first half **destroys the weight** and corrupts every later slot (measured: words 7, 10 and 11 differing). (PPP) **A SCRATCH REGISTER IS NOT FREE BECAUSE THE RETAIL USED IT AS ONE**: the model loaded elements into `f0`, which in the second half IS slot 4's product register (@0x80090B20), so every later iteration overwrote it — fixed with `f20`, a register in neither table. **The pair is not a vote, it is a check, and the expensive side can be the correct one.** And the batch's own test draft had a **commutativity hole** (swapping the index pair AND both weights is an identity — `1*2+13*3` and `13*3+1*2` are the same 41; swapping only the indices gives 29): **a "swapped" case must swap ONE axis.** Detail: `docs/PHASE1_CODE_LAYER.md` §27.
> **§5c.46 AP-FS (BATCH 17, previous): THE RADAR TIER AND THE DMA SPIN LAND — `fn_80090834` (200 B), `fn_800908FC` (180 B) and `fn_805ED5A0` (20 B), 400 PPC bytes, and `atn_Model_updateMatrices`'s closure moved 9 bodies / 5 640 B → 6 / 5 240 B (AP-FT then took it to 5 / 4 560).** `228 = RESOLVED 62 + still-missing 166`, `READY 158 / BLOCKED 3` (share **0.488 %, unchanged**), link 166 distinct, vectors **91 + 49 + 493**, units **5/5 + 19/19**, proto **48 = 48 + 0** with `24 call sites = 18 compatible + 6 refused`, data layer **609 = 382 + 224 + 3** (`6D73C09F…`, **NO new symbol**), `990/990`, **`NEWLY undefined: 0`**, **2048 cases / 0 differing over 44 kinds**. **THE BATCH WAS CHOSEN BY DEPENDENCY, NOT BY SHARE, AND THAT IS THE FINDING**: the two `game_focus.c` callers (`fn_8009A0F8` 0.014 %, `fn_8009A2C0` 0.005 %) rank above every body here, and **both price as `fn_805ED460`, a COMPILED C body whose callee `fn_805ED400` is an ASM body that IS in the 166** (`build/link_undefined.txt:166`) — so taking them first means landing a DMA-register body through a compiled intermediary. These three price as **one-body closures** whose only callee is `PSMTXConcat`, and `fn_805ED5A0` is what both callers need anyway: **after this batch the focus pair's closure is `fn_805ED460` and nothing else.** The two radar loops are the SAME LOOP with one operand different — `dst[i] = parent * (src[idx[i]] * a[i])` (6 slots, source INDEXED) against `dst[i] = parent * (b[i] * a[i])` (5 slots, both advancing) — and **the register order is the specification**: the FIRST `PSMTXConcat` operand is the left factor, and the test states it as a NUMBER (2960 for the right order, 3752 for the swapped one, both small integers so a rounding difference cannot hide). **COUNT 0 IS SAFE HERE AND IS DRIVEN** (`cmplw` ; `blt` is test-first, the opposite of AP-FR's `mtctr` + `bdnz`), and the census says so: **12 / 12 / 12 / 11** over the 47 ordinals. **THREE TRAPS.** (MMM) **A CASE SET THAT CANNOT REACH THE DISCRIMINATING BRANCH MUST SAY SO — AND IF THE ONLY WAY TO REACH IT IS A HANG, IT MUST NOT BE REACHED**: `fn_805ED5A0` spins while HID2's DMA queue length (bits 20..23, `(HID2 >> 8) & 0xF`) is GREATER than `len`, compared SIGNED, and it **re-reads HID2 every iteration while nothing inside it writes HID2**, so `DMAQL > len` is a PERMANENT spin in any model — the retail relies on a DMA engine draining the queue, which no transcription of the guest can do. With `len = DMAQL + k` a correct extraction returns but a WRONG one does not (the seed's top nibble is 0xA = 10, so a body reading the wrong four bits spins whenever `len < 10`) and a spin shows up as a **STALL, not a failure**; so the case set drives `DMAQL` 0..15 against `len` 15..18, where EVERY 4-bit extraction terminates and no future edit can hang the 2 048-case run. **The price is named rather than hidden: this kind CANNOT discriminate which four bits the body reads** — the only branch that could tell them apart is the spin — and what it does prove is that the body TERMINATES on every cell the two callers reach and leaves HID2 alone (`hid2=` beside `after=` and `ql=`). That is AP-FI's lesson ("a reference that no-ops is not a model") from the other side: **a case set that cannot reach the discriminating branch does not get to claim it.** Its census was predicted and matched: 3 cases per queue length, 2 for the last (3 x 15 + 2 = 47). (NNN) **`extrwi` IS `rlwinm` AND THE TWO READINGS OF ONE INSTRUCTION DO NOT LOOK ALIKE**: `extrwi rA,rS,nb,sh` = `rlwinm rA,rS,sh+nb,32-nb,31`, so `extrwi r4,r4,4,4` assembles to `rlwinm r4,r4,8,28,31` — the retail word exactly — and a reader who expects the mnemonic sees a different instruction and may "fix" a body that is already right. And one of the batch's own assertions WAS A PLACEHOLDER (`"= 2 * (13 * 1)... wait, 13 not 1"`) written in the same edit as the function, caught by RE-READING the test before compiling: **trap (XX)'s failure can arrive BEFORE the first run.** `TLS_CASE_KINDS` 40 → 43 re-pointed every fixture row for the second batch running; `--write-fixtures` fixed it (21 kinds covered either way). **No runner byte moved, so no gate is owed.** Detail: `docs/PHASE1_CODE_LAYER.md` §26.

> **Older banners (AP-FR … AP-FA) are in `git log --oneline -- docs/NEXT_SESSION_TRACK_B.md`**, and
> their per-section records are `docs/PHASE1_CODE_LAYER.md` §25 (AP-FR: the four closure leaves with
> two DO-WHILE blend loops, the `dcbz` whose reference is the chunk's own inline rendering, and a
> shape census predicted from its formula), §24 (AP-FQ), §23 (AP-FP: `mem_alloc`, the 5-vs-3
> answered) and so on. That history is the record of every decision, refusal and trap; this file
> carries the current state and the traps that still bite.

You are **Track B** (native PC port) for *Project The Maybe(Not) Last Story*. Workspace
`G:\Program\Project The Maybe(Not) Last Story`, branch `track-b`. The destination is a native x86-64
build from decompiled C, not a faster static-recompilation runner.

First: read `docs/PHASE1_CODE_LAYER.md` in full — §1–§8 are AP-FA, §9 AP-FB … §22 AP-FO, §23 AP-FP
(the third copy of the constructor: `mem_alloc`, the 5-vs-3 answered, a `bc` whose CR0 a `subf` with
Rc=0 never set, and a model that read an argument register after a call), §24 AP-FQ (the lockon
target-texture update: a lazy record at four `mem_alloc` sites, a two-guard free through a BORROWED
tree body, a whole-log digest, and a byte armed at the wrong offset for one run), **§25 AP-FR (the
four closure leaves: two DO-WHILE blend loops whose count 0 is a 2^32-iteration hang, a `dcbz` whose
reference is the chunk's own inline rendering, and a census predicted from its formula and matched)**
and **§26 AP-FS (the radar tier and the DMA spin: a batch chosen by dependency rather than share, a
count 0 that is SAFE and driven, and a kind that cannot be made discriminating without hanging the
harness)** and **§27 AP-FT (the accumulating leaf: the layer's first SCALAR body, a destination the
first term overwrites and a second term added to what that wrote, a guarded count, and two traps both
first seen on the ORACLE side — a register assignment belongs to an instruction sequence, and a scratch
register is not free because the retail used it as one)** — then `docs/PHASE1_PLATFORM_MODEL.md` §1–§8 and §12, then `DEEPSEEK_HARNESS_HANDOVER.md`
§5c.46 **AP-FT**, **AP-FS** and **AP-FR** (AP-FO, AP-FP and AP-FQ have no banner of their own — see the note at
the top of this file).

## The one-sentence state

**The runner is untouched and the accepted state is still 2 259 rows** — gate PASS attempt 1
(`logs_ap/gate_b101_penult_ship.log`) at popup `A81F3E35…`, content `54CB46BD…`, handover 1 680, save
1 348 992 / 29 344 B, charge **45 240 597 = ledger** (220 301 745 probes, 2 259 pcs), `[NativeMem]`
**4 631 307 124 / 0 differing / 0 non-RAM**, `[NativePiece]` **207 324 801 calls 0/0/0/0** with the
armed YES line, `[NativeFifo]` **27 655 053 streams / 1 259 363 038 B / 0 differing / 0 skew**,
`[NativeCheck]` 0, no leak, frame block total **37 884 706 with 0 of 118 sampled frames differing**,
binary **`A305A6E7…`** (`logs_ap/exe_batch72.sha256`), manifests **`21DD1C9A…`** on both copies.

**And Phase 1 has moved SEVENTEEN batches since AP-FC without touching it**: the code layer is now
**`228 = RESOLVED 62 + still-missing 166`** (`189 = 25 implemented + 166`), **`READY 158 / BLOCKED 3`**,
**91 + 49 + 493** vectors, **5/5 + 19/19** units, `990/990`, **0 incompatibles**, `NEWLY undefined: 0`.
**THE BOOT PATH HAS NO MISSING SYMBOL LEFT** — `port_boot_order.py` prints no layer line at all and
"of the missing: 0 are on the entry path" — and **the live share left in the 158 READY bodies is
0.488 %**, of which **0.342 % is one closure** (`atn_HUD_projectWorldPoints`, **10 bodies /
5 716 B**). **Seven consecutive batches have now proved the ranking's universe is the wrong one**:
thirteen bodies that `port_code_price.py` cannot see (called only from `asm` bodies) have been worth
**3.079 %** — five times the queue the price list ranks.

## State you inherit (verify, do not trust)

| item | value |
|---|---|
| runner | **2 259** enabled manifest rows (**335** commented: 113 `UNPROVEN`, 210 `HELD`), `port_split_bl.py --check-rows` **0 of 2 259**, reconcile clean (**2 887** rows defined), binary **`A305A6E731EE612E204EC48E9D67F31D88AA8E9A393D3F23E28CFA97C63648B6`**, manifests **`21DD1C9AED54B2BB80532B96C5DB04D10C74D308BF71C2A3C1B9F00D8BC515C7`** on both, 537 `port/native/fn_*.c` body files |
| gate | **PASS attempt 1**, `logs_ap/gate_b101_penult_ship.log` — **still describes the tree**, because AP-EY … AP-FT rebuilt nothing the runner links |
| Phase 1 layer | `python tools/port_platform.py` → `platform layer: 5/5` · **`code layer: 19/19`** · **`91 passed, 0 failed`** · **`49 passed, 0 failed`** · **`493 passed, 0 failed`** · `link: 166 distinct` · `CALLED 165 = A 161 + B 1 + C 2 + D 1` · `REFERENCE-ONLY (DATA) 0` · `absent 1` · **`228 = RESOLVED 62 + still-missing 166`** · **`NEWLY undefined: 0`** |
| code layer | `port/code/`: `tls_ppc_fp.c`, `vec.c`, `mtx.c` (3 bodies incl. `PSMTXConcat`), `gauge.c`, `gx_vertex_cache.c`, `net_sdk_025.c`, `audio_mix.c`, `cocoon_shockwave.c`, `town.c` (+`fn_800832AC`), `strings.c`, `dungeon.c` (8 bodies + `mem_getAllocSize` + `mem_alloc`), `lockon.c`, `cache.c` (the HID0 trio, `fn_805ED2C0`, `DCZeroRange`, **`fn_805ED5A0`**), `depth.c`, `minimap.c`, `focus.c` (4 bodies), `event_mgr.c` (`fn_80476130`), **`radar.c` (NEW: `fn_80090834`, `fn_800908FC`, `fn_800909B0`)**, `tls_guest_call.c`, `code_test.c` (**493 checks**), `code_cases.h` (**44 kinds**), `oracle_ref.c`, `code_probe.c`. Headers: `tls_ps.h`, `tls_guest_call.h`, `tls_guest_api.h` (**48 prototypes + 24 extern data symbols**; a trailing comment after a `;` makes a prototype invisible to the census, so keep declarations bare), `tls_platform.h` (part 6: the locked L1 scratchpad) |
| the proof | `python tools/port_code_check.py` → `cases compared: 2048 ; differing: 0` (**44 kinds**) · `frsqrte`: of 4 096 sampled positive inputs the project's estimate model and an exact 1/sqrt differ in the ESTIMATE for 1 794 and after the caller's Newton step for 177 |
| the prototypes | `python tools/port_code_proto.py` → **48 implemented = 48 defined + 0** · call sites **24 = compatible 18 + refused 6 + unclassified 0** · **0 incompatibles** · **0 header promises** · 1 RETURN-TYPE (`game_map.c:37`). The 6 refusals are argument-less decompiled call sites: `game_stage_bgm.c:207`, `game_quest_reward.c:108`, `game_drv_gx_tex_cache.c:177`, `game_net_sdk_025.c:173`, `game_depth.c:211` and `:218`. **The AP-FL…AP-FS bodies have NO call site at all** (called only from `asm` bodies); the three new ones read **2 `(void)` declarations each**, 0 compatible, 0 INCOMPATIBLE — and the scanner is COMMENT-BLIND |
| data layer | `python tools/port_defsym.py --from … --from … --from port/defsym_extra.txt --map build/symbols.map --rsp build/defsym_args.rsp` → **census 609 = placed 382 + CODE 224 + unresolved 3**, **373 from the name + 9 from the map**, **12 suffix cross-checks: 12 agree / 0 conflict**, all 382 in MEM1, fixed point **`6D73C09F…`** (UNCHANGED by AP-FR and AP-FS). **`port/defsym_extra.txt` is TRACKED and must stay complete**: the fixed point lives in `build/` (gitignored), and rebuilding from the link lists alone LOSES every symbol the port introduced while the total stays the same (AP-FG trap (b)) |
| the queue as a graph | `python tools/port_boot_order.py` → **166 missing**, **READY 158 (0.488 %) / BLOCKED 3 (0.000 %)**, **NO layer line: `of the missing: 0 are on the entry path`**, fan-in still **`fn_80716420`**. 5 unresolved: `IOS_Close`, `IOS_Ioctl`, `WinMain`, `dvd_prepareDriveReset`, `net_listRemoveNode` |
| the closure pricer | `python tools/port_chain.py <symbol>` → the transitive closure from the `asm` bodies. **`atn_HUD_projectWorldPoints` reads 10 bodies / 5 716 B** and **`atn_Model_updateMatrices` 5 bodies / 4 560 B**, with `DCZeroRange`, `PSMTXConcat`, `atn_Matrix_copy`, `atn_Matrix_concat`, `fn_80099F74`, `fn_8009A018`, `fn_8009A490`, `fn_8009A504`, `fn_80476130`, `fn_80090834`, `fn_800908FC`, `fn_800909B0` and `fn_805ED5A0` reached-and-native. **This is the tool the last SEVEN batches were chosen by** |
| the retail reader | `python tools/port_retail.py <addr> <bytes> [--follow]` → a function's retail instruction stream with its `bl`/`b` targets named. **This is the SECOND READING the method requires** |
| address provenance | `python tools/port_bytes.py`; **14 of the ELF-derived addresses are UNVERIFIED** (`port_boot_order` prints the WARNING). 4 RETARGETs recorded. **`build/symbols.map` has NO `PSMTX*`/`atn_Matrix_*` entry at all** — AP-FL located its three bodies from the instruction stream |
| code layer, priced | `python tools/port_code_price.py` → **166 = 161 with a chunk label + 5 with NEITHER**, total measured share **0.488 %**, of which **0** is left in a runner port body. Top: `atn_HUD_projectWorldPoints` **0.342 %/476 B**, `fn_80209960` 0.026 %/2 560 B, `fn_802150F0` 0.015 %/4 944 B. **This list is the LINK's undefined set, so it CANNOT see a body called only from `asm`** |
| cheapest closures | `bloom_processPasses` 2/1 460 · `fn_8022A930` 7/5 696 · `fn_80209960` 7/5 696 · **`atn_HUD_projectWorldPoints` 10 bodies / 5 716 B** · `dialog_renderWindow` **460 bodies** · `quest_updateFlow` **493 bodies** |
| image | `orig/main.dol` is the load source (retail, 8 178 976 B, entry 0x80004050, 10 sections, bss 0x807C66C0 + 0xC2CF0 = 0x808893B0). `build/SLSEXJ/main.elf` is the decomp's REBUILD and is **NOT the load source and NOT an address table** |
| derived boot values | `_stack_end` 0x808893B0, `_stack_addr` 0x808993B0, `_db_stack_addr` 0x8089B3B0, `__ArenaLo` 0x8089B3C0, `__ArenaHi` 0x81700000, `_SDA_BASE_` 0x808856C0 (r13), `_SDA2_BASE_` 0x808885A0 (r2) |
| the locked scratchpad | **0xE0000000 + 64 KiB, mapped**; 512 tags of 32 B = the 16 KiB `fn_805ED2C0` zeroes; `tls_platform_lc_dcbz_l` is cpu.c's `ppc_dcbz_l`, and **a machine check there is a NAMED FATAL**. `dcbz` (NOT `_l`) has **no cpu.c model at all** — the reference is the chunk's inline rendering (§25.5). **HID2's DMAQL is bits 20..23 = `(HID2 >> 8) & 0xF`** (§26.2) |
| endianness | `port_endian.py --scan` → `1051 + 10 + 79 == 1140` (pass 1), `51 + 13 + 10 == 74` (pass 2), `296 = 193 + 103 + 0` (pass 3); `port_build.py --be --endian-scan` → **990/990, 8 excluded** |
| excluded units (8) | `memcpy.c`, `memset.c`, `msl_c.c`, `msl_cpp.c`, `OSError.c`, `__init_hardware.c`, `OSAlarm.c`, `OSContext.c` |
| held rows | all 335 measured on this tree, 0 of 319 dispatch (AP-EW, two gates, ledger bit-identical). `hold_cause.py`'s buckets are SCREENING HINTS, not causes |
| row board | **content-blocked**: `partial_gap.py` reads 0 appendable rows on all 165 remaining partial functions. The lever is targeted input or a save-state |
| dispatch-weighted progress | `port_progress.py --coverage`: every piece **29.11 %** (60.03 % without the idle loop), some piece **40.34 %** (83.20 %) — unchanged by every Phase 1 session, because Phase 1 is not the runner |

## Do first — one control run, and believe it before anything else

```powershell
pwsh -NoProfile -File logs_ap\perf\cadence_run.ps1 -Tag base_next59 -Frames 900
```

`TLS_*` is scrubbed by the script; take `logs_ap/HOST.lock`, delete it after, ONE `tls_runner` at a
time (`Get-Process` first). **Accepted reference**: frame 180 AND frame 300 both read **321 000 blks**,
frame 300 CPU low-teens / high-teens ms, shadow **0 page(s) differ**, exit 0, ~30–35 s. **Every
control in this series has read exactly that** (`base_next45` … `base_next54`, then `base_next56`;
`base_next57` and `base_next58` were both left unused by AP-FS and AP-FT, which moved no runner byte): the newest read **321 000 at both
frames**, CPU 15.13 / 24.85 ms, Gfx 0.27 / 16.03 ms, shadow **0 page(s) differ**, exit 0, 33.6 s,
`[AuroraPublish]` 500 frame(s) / 233 draw(s) / 16 copy cmd(s) / failures 0. **A slow host is NOT a
defect: the block counts and the shadow are the readings that do not move.** A 900-frame run cannot
read the handover or vtx2100: **READ THE FRAME ROWS**, not the RENDER/STALL tag.

## Then verify the inherit, and stop if any disagrees

```powershell
git log --oneline -4                         # HEAD is THIS BRIEF'S own commit; the three under it are the AP-FT batch 50a94091 (the accumulating leaf), the AP-FS brief and the AP-FS batch feb94c3f. If those three are not your top three, STOP and re-read this file.
python tools/port_split_bl.py --check-rows   # 0 of 2259
python tools/port_reconcile_rows.py          # clean (2887 rows defined)
Get-FileHash port\native\manifest.tsv, build\manifest_full.tsv   # 21DD1C9A… on both
Get-FileHash build\recomp\tls_runner.exe     # A305A6E7… = logs_ap\exe_batch72.sha256
python tools/port_endian.py --scan           # 1140 / 74 / 296 and THREE identities that add up
python tools/port_image.py                   # the retail DOL census, the stack derivation, the SDA pair
python tools/port_platform.py                # 5/5 + 19/19, 91 + 49 + 493, link 166 distinct, identity 228 = 62 + 166
python tools/port_code_check.py              # cases compared: 2048 ; differing: 0  (44 kinds)
python tools/port_code_proto.py              # 48 = 48 + 0 ; call sites 24 = 18 + 6 refused ; 0 incompatibles
python tools/port_chain.py atn_HUD_projectWorldPoints   # 10 bodies / 5 716 B
python tools/port_chain.py atn_Model_updateMatrices     # 5 bodies / 4 560 B — THE NEXT BODY's closure
python tools/port_chain.py fn_80090834       # 0 bodies to write
python tools/port_chain.py fn_800908FC       # 0 bodies to write
python tools/port_chain.py fn_805ED5A0       # 0 bodies to write
python tools/port_chain.py fn_80099F74       # 0 bodies to write
python tools/port_chain.py fn_8009A018       # 0 bodies to write
python tools/port_chain.py DCZeroRange       # 0 bodies to write
python tools/port_chain.py fn_80476130       # 0 bodies to write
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
~2.22 % — OF WHICH THE LAST SEVEN BATCHES TOOK 3.079 %.** `port_boot_order.py` reads **158 READY / 3
BLOCKED**, share **0.488 %**, and **not one missing symbol is on the entry path**. Every cheap body of
weight IN THE 166 is PAID; **every single body left in `port_code_price.py` is worth under 0.026 %**,
so the ranking is no longer where the work is — and the seven batches that proved it were chosen by
`port_chain.py`, whose universe is the `asm` bodies.

**1. THE MECHANISM IS PROVEN END TO END THIRTEEN TIMES — REPEAT IT, AND DO NOT RE-DERIVE IT.** Eight
steps, all on disk:

1. read the function's `asm` block in `src/<unit>.c` — **that is the specification, INCLUDING its
   asymmetry** (a `ps_sum0` reads its own destination's odd half; `fres` writes both halves while
   `frsqrte` writes only the even one; a `lis`/`addi` pair is NOT one immediate; **a MWCC macro like
   `clrlslwi`/`extrwi` is NOT an instruction — `extrwi rA,rS,nb,sh` IS `rlwinm rA,rS,sh+nb,32-nb,31`**;
   a `bclr 4,1` IS `blelr`; a `bc 16,0` IS `bdnz`);
2. read its retail rendering — **`python tools/port_retail.py <addr> <bytes> --follow`**, one
   command. **THE RENDERING IS ALSO HOW YOU LEARN WHAT THE RUNNER MODELS**: AP-FJ's head was refused
   for four sessions until the chunk showed `dcbz_l` -> `ppc_dcbz_l` and `dcbst` -> the fallback
   (trap (PP)); AP-FR's `dcbz` had NO model at all and the chunk's inline rendering became the
   reference;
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
   the emitted lines and match them to what the generator's formula predicts** (traps (LLL)/(MMM));
7. re-emit the fixture table (`--write-fixtures`) — **a fixture table is only valid for the case
   generator that produced it** (it has now bitten two batches running), and the emitter is
   idempotent;
8. `python tools/port_platform.py` — the identity must add up and `NEWLY undefined` must be explained,
   then `port_code_proto.py` must read 0 incompatibles, then `port_build.py --be` must read 990/990.

**2. `atn_Model_updateMatrices` IS NOW THE WHOLE OF THE REMAINING WORK IN THIS BRANCH — its closure
is 5 bodies / 4 560 B and the root alone is 1 036 B / 0.784 % (1.6x the entire 166).** The four
remaining leaves, in the order that makes the next batch cheapest:

| leaf of THAT closure | PPC bytes | its own share | what it needs |
|---|---|---|---|
| `fn_80090C58` | 1 148 (287 instr) | 0.000 % | `game_radar.c:718` — **THE NEXT BODY, and the last radar leaf**: the same SCALAR shape as AP-FT's `fn_800909B0` (which it should be priced and written against), 287 instructions, a 1-body closure, and the biggest remaining leaf by bytes. Check whether it shares the record layout before designing its case set |
| `fn_8009A0F8` | 456 (114 instr) | **0.014 %** | `game_focus.c:1112` — the caller of BOTH blend loops. **ITS CLOSURE IS `fn_805ED460` AND NOTHING ELSE NOW**, but that is a COMPILED C body whose callee **`fn_805ED400` is in the 166**: land that first. The body is a double-buffered locked-scratchpad pipeline (`lis r3, 0xe000`; bases 0xE0001800 / 0xE0001AA0, 0x2A0 apart) over 0x20-matrix slices, with a stack record table indexed by a `(idx+1) & 1` fold, two `fn_805ED460` DMA copies and a `fn_805ED5A0` wait per slice — and **its record pointer is `base[idx] + (ptr & 31) * 0x14`, which is NOT a byte offset: transcribe it, do not "fix" it** |
| `fn_8009A2C0` | 464 (116 instr) | 0.005 % | `game_focus.c:1239` — the same shape as `fn_8009A0F8` with a 0x20-byte record stride |
| `fn_800910D4` | 1 456 | 0.002 % | `game_compass.c`, d1 — the largest single leaf |

**Beware `fn_805ED400` (36 B) and its neighbour `fn_805ED430`**: both are in the 166 and both are
`mtspr DMA_U / DMA_L` bodies. **In a transcription of the GUEST they copy NOTHING** — the DMA engine
is not modelled — which is exactly why `fn_8009A0F8`'s scratchpad must be SEEDED by its case on both
sides (the oracle's `s_o_locked` is reached through `o_external_write`, the port's through the mapped
0xE0000000 region), and why such a case can only compare what the two sides both compute.

**3. THE LONG TAIL AFTER IT IS NOT WORTH A BATCH: 158 READY BODIES, 0.146 % BETWEEN THEM.** The tier
below the head is `fn_80209960` 0.026 %, `fn_802150F0` 0.015 %, `quest_updateFlow` 0.015 % (493
bodies), `event_processScriptAction` 0.012 %, and 154 more under 0.012 %. **A leaf batch here buys
almost nothing** (AP-FB measured a seven-leaf batch at 0.007 %), so after the head the timeline work
is over and the honest next item is **item (d)** — the boot — unless a re-price finds another false
refusal (AP-FJ found two in one session).

**4. ITEM (d): NOTHING IN THE LINK BLOCKS THE BOOT ANY MORE — `main`, `WinMain`, the GX FIFO hook, the
first frame, and a RUNTIME reachability instrument.** Everything a boot needs is in place:
`tls_boot_map_regions()` / `tls_boot_load()` / `tls_boot_write_bootinfo()`, the stack AND SDA pairs,
`tls_platform_set_time(TLS_TIME_VIRTUAL, 60 000 000)`, `tls_platform_set_halt()`, forty-eight
callable bodies, and **`tls_guest_call`'s binding table (five registers wide)**. The interface that
sees ALL of the guest's GIO is `gx_pipeline_feed_byte`/`feed_bytes`. **This is the frontier.**

**5. DO NOT RE-OPEN**: the FP-guard class (AP-EP), the lazy-CR0 class (AP-ET), the appendable tail
(AP-EV), the hold class (AP-EW), the endianness retrofit (AP-EY), the platform model (AP-EZ), the
three code-layer decisions (AP-FA), the five FP functions' arithmetic, the seven AP-FB bodies, AP-FD's
seven-region dispatch, AP-FE's hash, AP-FF's trio, AP-FG's closure, AP-FH's three, AP-FI's HID0 trio,
AP-FJ's two bodies and its mapped scratchpad, AP-FK's `fn_800D6898` and its fifteen-word window,
AP-FL's three matrix leaves and the `or`-rotation of `atn_Matrix_concat`, AP-FM's `fn_8009A490`,
AP-FN's `fn_800832AC` (container ORDER; `cmplwi` is UNSIGNED), AP-FO's `fn_8009A504` (the PERMUTED
index), AP-FP's `mem_alloc` (the 5-vs-3 answer), AP-FQ's `atn_Lockon_updateTargetTextures`, **AP-FR's
four leaves, their DO-WHILE counts (drive 1..3 and NEVER 0), `DCZeroRange`'s align-DOWN block count
whose sum can wrap to zero blocks, the two mixed-radix lattices, and that `ps_muls0`/`ps_muls1` are
one instruction behind an `lfs` operand**, and **AP-FS's radar loops (the FIRST `PSMTXConcat` operand
is the left factor), the safe count 0, and `fn_805ED5A0`'s `len >= 15` case set (which must not be
"improved" into `DMAQL + k`)**, and **AP-FT's `fn_800909B0` (the two halves do NOT share a register
assignment, and its case set must keep one output matrix's accumulator clear of every product register)**.
`0x8005B734` stays HELD AS UNPROVEN (it needs a frame-slot instrument, not another bisect).

## Tools you will use

**Phase 1 (the work)**: `python tools/port_platform.py` (compile 5/5 + N/N → the three vector sets →
link → identity, with `NEWLY undefined` as its own line) · `python tools/port_code_check.py` (the
2 048-case bit-for-bit comparison; **`--write-fixtures` rewrites `s_fixture[]` IN PLACE and is
idempotent — use it instead of pasting**; `--emit-fixtures` only prints) ·
`python tools/port_code_proto.py` (the prototype census) · **`python tools/port_chain.py <symbol>`**
(price a dependency closure from the `asm` bodies, and print what it cannot price) · **`python
tools/port_retail.py <addr> <bytes>`** (the retail instruction stream with its call targets named) ·
`python tools/port_boot_order.py` · `python tools/port_bytes.py` · `python tools/port_image.py` ·
`python tools/port_code_price.py` · `python tools/port_defsym.py --from … --from … --map
build/symbols.map --rsp build/defsym_args.rsp` (a FIXED POINT) · `python tools/port_symusage.py` ·
`python tools/port_endian.py --scan | --out port/generated/c_only_be` ·
`python tools/port_build.py --src port/generated/c_only_be --out build\port_be --be --endian-scan` ·
`tools/DolRecomp/src/cpu/` (cpu.c = the model of record: the estimate tables at 1128/1139, the
walkers at 1162/1198, `force_25_bit` 1392, the fma tie 1413, `extend_f32_bits` 810, **`ppc_dcbz_l`
1027**, `psq_check_enabled` — PSE always, **LSQE only for the NON-indexed form** — the `ps_*` ops
1789-1897, and **NO `ppc_dcbz`**) · `recomp/replacements.c` (the instruction fallback) ·
`port/generated/asm_inventory.tsv` · `build/symbols.map` (**39 941 symbols with sizes, `addr size
name` — THREE fields**) · **`build/guest_image.mem1`** (the THIRD reading) · `recomp/host_runner.c`'s
`init_wii_low_memory` · **`build/asm_diff.py`** (canonicalises an `asm` block against
`port_retail.py` and compares them MECHANICALLY).

**Row/runner (only if you take rows)**: `tools/gate_once.ps1 -Log <log>` ·
`docs/apdz_tools/ledger_diff.py <old>.a1 <new>.a1 --frames` · `tools/native_regs.ps1 -Frames 900
-ExtraEnv "TLS_NATIVE_LEAFREGS=1"` · `port_split_bl.py --check-rows` · `port_reconcile_rows.py` ·
`port_row_evidence.py` · `hold_undispatched_rows.py` · `reemit_row_check.py` ·
`port_progress.py --coverage` · `price_fns.py` / `port_emit_batch.py --write` / `partial_gap.py` /
`hold_retest.py` / `hold_cause.py`.

## Traps (all measured; (A)–(E), (AA)–(NNN) are the code layer's)

**(A) A FIXTURE TABLE IS ONLY VALID FOR THE CASE GENERATOR THAT PRODUCED IT** — re-emit; never
hand-edit. Changing `TLS_CASE_KINDS` re-points EVERY row: measured twice (AP-FR 26 rows, AP-FS).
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
**(EE) A RANKING CANNOT SEE A DEPENDENCY.** Price a candidate's CLOSURE before choosing — **and price
its CALLEES' closure too: AP-FS chose three 0.000 % bodies over two 0.014 % ones because the latter
drag an asm body that is in the 166.**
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
INSTRUCTION.** `dcbt` emits nothing; `dcbst`/`mtdbat3*` are the instruction FALLBACK; `dcbz_l` is the
real model; **`dcbz` has no model at all**; and the DMA registers (`mtspr DMA_U/DMA_L`) move NO
MEMORY, so a body that reads what a DMA copied reads whatever the case seeded.
**(QQ) A `*/` INSIDE A COMMENT'S PROSE ENDS THE COMMENT.**
**(RR) A POISONED POINTER FIELD IS A HANG, NOT A FAILURE.**
**(SS) A MODULUS ON A SIGNED NEGATIVE DIVIDEND LANDS OUTSIDE ITS TABLE.**
**(TT) AN ORDINAL-RANGE REPORT ARM CATCHES EVERY NEW KIND ABOVE ITS BOUND** — read the emitted line
for every new kind.
**(UU) A DECOMPILED C CALLER CAN LOSE ITS ARGUMENTS.**
**(VV) AN ORDINAL-RANGE ARM CATCHES A NEW KIND IN THE WRITE ARM TOO** — the seeding arm must sit
ABOVE every range arm (five batches have now had to say so).
**(WW) A CENSUS CAN READ A COMMENT AS A CALL SITE.**
**(XX) A NEW TEST'S FIRST FAILURE IS MORE OFTEN THE TEST THAN THE BODY** — now SEVEN occurrences; and
**AP-FS measured the strongest form: the failure can arrive BEFORE the first run (a placeholder in an
assertion, caught by re-reading it). Compute the expectation BY HAND FROM THE OPERANDS and READ THE
VALUES, not the verdict.**
**(YY) A PREDICATE THAT ANSWERS THE OTHER QUESTION IS A NEW SUB-SHAPE OF (XX).**
**(ZZ) THE THIRD OPEN ORDINAL RANGE WAS THE ORACLE'S DRIVER.** All three are now CLOSED.
**(AAA) A CASE GENERATOR BUILT FROM INDEPENDENT-LOOKING MODULO AXES IS A LATTICE, AND TWO PERIODS
THAT SHARE A FACTOR COLLAPSE IT.** The rule: a MIXED RADIX must divide by the PREVIOUS AXIS'S
MODULUS (`count = m % 4`, `tuple = (m / 4) % 4` — AP-FS measured 12 / 12 / 12 / 11 that way).
**(BBB) A CLOSED RANGE MUST BE CLOSED OVER THE KINDS THE BLOCK HANDLES.**
**(CCC) A LINE-CONFINED CENSUS CANNOT SEE A TWO-LINE SIGNATURE, AND THE HOLE MOVES INTO YOUR STYLE.**
**(DDD) A CONDITIONAL BRANCH'S CONDITION IS THE LAST INSTRUCTION THAT SET CR0.**
**(EEE) A MODEL THAT READS AN ARGUMENT REGISTER AFTER A CALL IS READING THE CALLEE'S SCRATCH.**
**(FFF) TWO KINDS OF THING IN ONE FIELD.**
**(GGG) A CASE ARM THAT WRITES A FIELD AT THE WRONG OFFSET IS INVISIBLE TO THE COMPARISON.**
**(HHH) A BORROWED BODY WITH SIDE EFFECTS CAN ONLY BE COMPARED AT ITS BOUNDARY.**
**(III) A DIMENSION THAT SWITCHES EVERYTHING OFF MUST NOT BE AN AXIS.**
**(JJJ) A DO-WHILE LOOP MAKES COUNT 0 A HANG, NOT A NO-OP** — and its test-first sibling is often one
function away (AP-FR's blends against `fn_8009A490`; AP-FS's radar loops against those blends).
**(KKK) `ps_muls0` IS INDISTINGUISHABLE FROM `ps_muls1` WHEN THE OPERAND WAS LOADED BY `lfs`.**
**(LLL) A SHAPE CENSUS CAN BE CHECKED AGAINST ITS FORMULA, NOT ONLY COUNTED** — a census with the
right number of buckets says the set does not reach zero; a census that matches its formula says the
set reaches the arm it names.
**(MMM) A CASE SET THAT CANNOT REACH THE DISCRIMINATING BRANCH MUST SAY SO — AND IF THE ONLY WAY TO
REACH IT IS A HANG, IT MUST NOT BE REACHED.** `fn_805ED5A0`'s interesting input is a permanent spin,
so its case set is confined to `len >= 15` and the loss of discrimination is stated in the generator,
the body, the doc and the test rather than papered over.
**(NNN) `extrwi` IS `rlwinm` AND THE TWO READINGS OF ONE INSTRUCTION DO NOT LOOK ALIKE** —
`extrwi rA,rS,nb,sh` = `rlwinm rA,rS,sh+nb,32-nb,31`.
**(OOO) A REGISTER ASSIGNMENT BELONGS TO AN INSTRUCTION SEQUENCE, NOT TO A BODY.** MWCC reassigns
across the two halves of one function: in `fn_800909B0` slot 9's product is `f27` in the first half
and `f11` in the second, while `f27` becomes the WEIGHT register there — so a table (or a helper)
derived from the first half silently destroys the weight and corrupts every later slot. Measured as
three differing words; found by the comparison, in the ORACLE, while the literal transcription was
right.
**(PPP) A SCRATCH REGISTER IS NOT FREE BECAUSE THE RETAIL USED IT AS ONE.** Check it against every
register the sequence depends on: the same model's `f0` scratch WAS slot 4's product register in the
second half, so one slot stayed wrong after the table was fixed.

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
INSTRUCTION.**

## Definition of done for the session

One of: **`fn_80090C58` worked** (1 148 B, 287 instructions, a 1-body closure, the last radar leaf) so
that `atn_Model_updateMatrices`'s closure is **4 bodies / 3 412 B**; **`fn_8009A0F8` + `fn_8009A2C0`
worked** (which needs `fn_805ED400` first — an asm body IN the 166); **`atn_Model_updateMatrices`
itself written** — the last body of weight in the project, 1 036 B, **0.784 %** — with the identity
re-measured and the closure price re-read (`port_chain.py atn_HUD_projectWorldPoints`: **10 bodies /
5 716 B** today, and it reads **0 bodies** once this closure is paid, which is when the ROOT — 476 B
— becomes writable); `main`/`WinMain` written and measured against the 166; a runtime reachability
instrument that follows `tls_guest_call`'s bindings; targeted content that dispatches
previously-unreached rows with proof; or a new measured mechanism. **Re-pricing a REFUSED note is
also a valid session.**

For a Phase 1 change the proof is the compile pass rate and the census identity, not a picture — and
it must state **what it refused, what it did not place, and what it introduced and supplied itself**.
AP-FS's answer: refused driving `DMAQL > len` or a `len` with the top bit set (permanent spins), and
an unsigned count with the top bit set; placed nothing; introduced three bodies (`radar.c` new,
`cache.c`), three prototypes, kinds 40–42, two lattices, two tests (15 checks), the emitter's
skip-list entries and **three traps (MMM)/(NNN)** — and **NO data symbol**, so the fixed point stayed
at `6D73C09F… / 609`.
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

**Naming**: the section tags are a namespace — `AP-EE … AP-FT` are used; **`AP-FU` is free**. A second
batch of the same mechanism shares the tag with `(BATCH 1)` / `(BATCH 2)`.
