# TRACK B — NEXT SESSION (paste as the first message of the session)

> Older banners (AP-FC and everything before) are in this file's history:
> `git log --oneline -- docs/NEXT_SESSION_TRACK_B.md`. The per-section record — decisions, proofs,
> refusals and every trap — is `DEEPSEEK_HARNESS_HANDOVER.md` §5c.46 **AT THE END OF THAT FILE**.
> **ITS FRONT PAGE IS STALE**: `NEXT SESSION — START HERE` still leads with **AP-EY**, eleven banners
> behind the newest (**AP-FI**). Read the §5c.46 block from the END, newest last, or read this file.

> **§5c.46 AP-FI (BATCH 7, NEWEST): THE HID0 TRIO LANDS — AND IT IS A DECISION, not a transliteration: `DCEnable` (20 B), `ICEnable` (20 B), `ICFlashInvalidate` (16 B), **56 PPC bytes**, and **THE FIRST BATCH WHOSE REFERENCE IS A NO-OP**.** `228 = RESOLVED 59 + still-missing 169` (`189 = 20 + 169`), **`READY 161 / BLOCKED 3`**, vectors **91 + 49 + 292**, units **5/5 + 13/13**, `990/990`, proto **29 = 29 + 0**, **`20 call sites = 16 compatible + 4 refused`**, `NEWLY undefined: 0`, data layer **603 = 376 + 224 + 3** unchanged. **`port_boot_order.py`'s layer 3 is now ONE symbol: `mem_getAllocSize`** — the three cache enables `__OSCacheInit` calls first are native. **No runner byte moved, so no gate is owed.** **THE MEASUREMENT THAT MADE IT A DECISION**: `chunk_0378`'s `label_805ED140` renders `mfhid0` as `ppc_fallback_instruction(...); return;` — which RETURNS from the block — so the reference's `DCEnable` is `fence(); return;` and never executes the `ori r3, r3, 0x4000` either: **the reference is a model of the disassembler giving up twice, not of the function.** The port takes the HARDWARE's side (HID0 is a real modelled register, written by a real `PPCMthid0`) and these three get **NO case kind**: the comparison's rule is "the port agrees with the reference", and here **AGREEMENT IS THE DEFECT** — so `differing: 0` staying UNCHANGED is the confirmation rather than a gap. The proof is the new `test_hid0_trio()`: DCE = HID0[17] 0x4000, ICE = HID0[16] 0x8000, ICFI = HID0[20] 0x0800, each EXACTLY its bit, as a READ-MODIFY-WRITE (an unrelated bit survives), and idempotently. Traps: (a) **A REFERENCE THAT NO-OPS IS NOT A MODEL** — the first batch where the right action is to NOT add a case kind; (b) **A ZERO-ARGUMENT PROTOTYPE ACCEPTS A ZERO-ARGUMENT CALL WITH NO DECLARATION AT ALL** — `port_split.py` removed the `asm` bodies, so `OSCache.c` calls `DCEnable()`/`ICEnable()` and `OSReset.c` calls `ICFlashInvalidate()` with no declaration in sight, which is CORRECT C for a 0-argument function, and `port_code_proto.py` counted all three as defects until the zero-slot test was moved first; (c) **A LAYER MUST COUNT ITS OWN DEPENDENCIES SEPARATELY FROM THE CENSUS'S, a second time** — the bodies spell `mfspr HID0`/`mtspr HID0`/`sync`/`isync` as RAW instructions because `src/OSCache.c` declares the six `PPC*` accessors it uses and NOT `PPCMthid0`/`PPCSync`/`PPCIsync`, and a census over `src/` finds ZERO uses of those names, so the layer supplied all three invisibly in `228 = 59 + 169`. Model: `docs/PHASE1_CODE_LAYER.md` §16.

> **§5c.46 AP-FH (BATCH 6, previous): THE CLOSURE'S 140-BYTE TAIL LANDS — `dungeon_destroyContext` (204 B), `fn_80084E78` (112 B), `fn_8022ADB8` (28 B): 344 PPC bytes, and the destructor's closure is now CLOSED with NOTHING refused inside it.** `228 = RESOLVED 56 + still-missing 172` (`189 = 17 + 172`), **`READY 164 / BLOCKED 3`**, vectors **91 + 49 + 283**, units **5/5 + 12/12**, `990/990`, proto **26 = 26 + 0**, **0 incompatibles**, `NEWLY undefined: 0`, data layer **603 = 376 + 224 + 3** (fixed point `449C4E26…`), `port_chain.py dtor_80084684` -> **0 bodies to write**. **No runner byte moved, so no gate is owed.** **THE IDENTITY DID NOT MOVE, AND THAT IS THE FINDING**: none of the three bodies is in the census (`dungeon_destroyContext` is reachable only through an ADDRESS — registered by `__register_global_object`, run by `__destroy_global_chain` — and its callees only through it), so the only numbers that can see them are the instruments that should: proto **24 -> 26**, vectors **267 -> 283**, and the closure pricer reading **0**. **A batch that lands three bodies and moves no identity line is a batch the link cannot see — the closure pricer is the instrument for exactly that.** Traps: (a) **A MODELLED CALL MUST PRESERVE THE CALLEE-SAVED SET** — the oracle keeps ONE `CPUState`, so a body assigning `gpr[30]`/`gpr[31]` (as these do, because the retail uses r30/r31) changes its CALLER's registers; the first run read as `dungeon_destroyContext` never taking its positive-flag branch because the callee set `gpr[31]` to the −1 it was passed. The retail's `stw r31,12(r1)`/`lwz r31,12(r1)` IS the model of the ABI. (b) **THE READ SIDE of AP-FG's byte trap** — the report read the flag with `& 0xFF` and printed `fl=00` for ever on BOTH sides; now `>> 24`. (c) **A TEST THAT POISONS A WORD A BODY READS THROUGH** is poison in the wrong place (the scratch block's `+0x14` is an address `fn_80084E78` walks to; the walk followed `0xA5A5A5A5` into unmapped memory and the harness died with NO output — the second time this project has lost the whole output to a crash in the first test). (d) the sixth body cost **344** bytes, not 140: the pricer prices the CALLEES, and the registrable root's own 204 bytes are added by hand. Also: the `flag` parameter is SIGNED (−1 = do not recurse), and the release order is **DESCENDING** (0x198 -> 0x138), the reverse of `fn_80082CAC`'s granting order. Model: `docs/PHASE1_CODE_LAYER.md` §15.

> **§5c.46 AP-FG (BATCH 5, previous): THE DESTRUCTOR'S CLOSURE LANDS — `dtor_80084684` (120 B), `fn_80082970` (344 B), `fn_80082CAC` (1 536 B), `fn_80084EE8` (72 B), `fn_8022AB18` (672 B): 1 336 instructions, 2 744 PPC bytes, the queue's single fan-in point emptied.** `228 = RESOLVED 56 + still-missing 172` (`189 = 17 + 172`), **`READY 164 / BLOCKED 3`** (was 152 / 16 — the fan-in MOVED to `fn_80716420`), vectors **91 + 49 + 267**, units **5/5 + 12/12**, `990/990`, **0 incompatibles**, `NEWLY undefined: 0`, data layer **603 = 376 + 224 + 3**. **No runner byte moved, so no gate is owed** (`A305A6E7…` / `21DD1C9A…` / 0 of 2 259 rows / reconcile 2 887); control run IN BAND (exit 0, 30.6 s, frame 180 AND 300 both 321 000 blks, shadow 0 pages differ). **Six things no existing instrument could see:** (a) **THE `bc` SENSE BIT IS `0x08`, NOT THE LOW BIT** — `bc 12,2` = beq, `bc 4,1` = ble, `bc 4,5` = ble cr1, `bc 16,0` = bdnz; under the LSB reading SEVEN of `fn_80082CAC`'s twelve branches invert, and the instrument that settles it is the emitter's own source (`dolir_builder.c`'s `branch_condition` uses `(bo >> 3) & 1`); (b) **A FIXED POINT IN A GITIGNORED ARTIFACT HAS A SIZE, NOT AN IDENTITY** — rebuilding `defsym_args.rsp` from the link lists alone gave `591 = 364 + 224 + 3`, the SAME total, while the 12 symbols AP-FA/FB/FD/FE introduced had been silently replaced by the 12 AP-FG introduced; only the link's `NEWLY undefined (12)` line could see it. Fix: `port/defsym_extra.txt`, a TRACKED list; census now **603 = 376 + 224 + 3**, fixed point `A41DA26E…`; (c) **A BOOT FLAG WRITTEN AS A BIG-ENDIAN WORD PUTS THE BYTE AT `+3`** (measured: `flag=01` reference vs `flag=00` port); (d) the allocator's tightest block (`0x1f9`) makes its own sentinel overwrite its free header; (e) the ARENA MODEL is neither transcription nor a boot-info read — `src/OSArena.c` compiles in the 990, so the getters are the TREE's and the port owes only the VALUES (`tls_boot_apply_arena()`), with **ZERO `bl OSSetMEM2Arena*` sites in `src/`** so the retail MEM2 span is 1 and the LARGE arm is unreachable BY ARITHMETIC; (f) **AN ADDRESS-TAKEN CALLEE IS INVISIBLE TO A CALL-BASED CLOSURE** — the sixth body `dungeon_destroyContext` (with `fn_80084E78` + `fn_8022ADB8`) is priced at **2 bodies / 140 B** by the new `<name>@ha/@l` rule and is the next session's first job; the brief's own 5-body / 2 744 B price was LOW by a factor of 19, the reverse of AP-FD's 3.5x. Also `__register_global_object` is a HOST-pointer struct (24 B) through a 12-byte guest block ADJACENT to the context, so it is transcribed with 4-byte guest pointers. Model: `docs/PHASE1_CODE_LAYER.md` §14.

> **§5c.46 AP-FF (BATCH 4, previous): THE CHEAPEST CLOSED CLOSURE IN THE QUEUE LANDS — `atn_LoadHandle_getName` (28 B), `shockwave_freeEmitter` (68 B) and its reference-counted destructor `fn_804730E4` (32 B): 128 PPC bytes, three bodies, ZERO symbols outside them, and the cocoon-shockwave unit's queue entries are complete.** `228 = RESOLVED 55 + still-missing 173` (`189 = 16 + 173`), **`READY 152 / BLOCKED 16`**, vectors **91 + 49 + 167**, units **5/5 + 11/11**, `990/990`, **0 incompatibles**, `NEWLY undefined: 0`, data layer **591 = 364 + 224 + 3** (`lbl_8087F518` was ALREADY placed, so nothing new had to be supplied). **No runner byte moved, so no gate is owed.** Both retail addresses are RETARGETED ones (`0x80473F18` / `0x80473F88`) and both bodies match the `asm` blocks instruction for instruction; **a fourth SDA cross-check came free** (`lwz r3, -25000(r13)` in the retail IS `lbl_8087F518` = `_SDA_BASE_` − 25000). **The four traps were all in the CASE GENERATOR, not in the bodies**: (a) **A FIXED KIND MAKES `index & 1` A CONSTANT** (the no-payload half never ran — the sub-index must be `index / TLS_CASE_KINDS`); (b) **A GENERIC `(BASE, COUNT)` REGION CANNOT EXPRESS THREE UNRELATED ADDRESSES** — the free path's observables are at `obj+4`, `payload+0x4c` and `manager+0x3edc`, and the first arm printed one meaningful word and two STALE ones from a neighbouring kind, which agreed on both sides and so PASSED while comparing the wrong thing; (c) **AN EMITTED FIXTURE CANNOT COVER A KIND THE TEST CANNOT DESCRIBE** (the emitter now skips the town call log and this kind by name); (d) **A SCRIPT THAT RE-INSERTS IS NOT IDEMPOTENT** (it duplicated a 4 891-character block). Model: `docs/PHASE1_CODE_LAYER.md` §13.

> **§5c.46 AP-FE (previous): THE SHARED DEPENDENCY LAYER LANDS — `str_findChar` (460 B, called by 397 `asm` bodies) and `atn_Model_findBoneIndex` (156 B), 616 PPC bytes, proven over 2 048 cases differing 0; `READY 154 / BLOCKED 16` because `dialog_renderWindow` is unblocked.** **The ranking could not see what made this the right pair**: `port_code_price.py` ranks share over the LINK's missing set and this root is 0.027 %, but counting callers across the 15 499 `asm` bodies gives **`memset` 835, `strlen` 523, `str_findChar` 397, `abort` 336** — the CRT/game layer the rest of the queue stands on. **The CRT substitution policy is written down with its price** (`port/code/strings.c`): `strlen`'s retail body at 0x8069533C is a 4-instruction byte loop, so the host's IS the substitution — **and the comparison cannot prove it**, which is stated; `abort` is NOT byte-exact and is owed as a named fatal. Sharpest trap: **A MACRO IN THE DECOMP'S ASM IS NOT AN INSTRUCTION** — `clrlslwi r8, r8, 24, 2` is really `rlwinm r8, r8, 2, 22, 29` = `(x << 2) & 0x3FC`, and that mask is the difference between a 256-entry index and a 4 GiB one because the byte goes through `extsb`; the cases feed high-bit bytes so a misreading fails. Second: **A HOST LIBC FUNCTION ON A GUEST POINTER ONLY WORKS WHERE MEM1 IS MAPPED** (the oracle died on case 14 calling `strlen` on a guest address into its `s_ram` model). Model: `docs/PHASE1_CODE_LAYER.md` §12.

> **§5c.46 AP-FD (previous): THE FIRST NON-LEAF LANDS — the guest indirect call becomes a BINDING with a NAMED HALT, and THE BRIEF'S OWN ITEM 0 IS PRICED AT 3.5x.** `town_updateInteractionPoints` (828 B, 0.032 %, READY, boot layer 3) is transliterated; it is SEVEN `bctrl`s through vtable slots read out of guest memory, so `port/include/tls_guest_call.h` + `port/code/tls_guest_call.c` are a 32-slot BINDING table of native functions with **an unbound address a named fatal through `tls_platform_halt()`** — the same decision as `OSLoadContext`'s `rfi`. Skipping the call instead would have made every arena answer "not mine" and the guest memory would never be released, silently. **And item 0 was priced, not guessed**: `dtor_80084684` is REFUSED because `tools/port_chain.py` (new) walks the `asm` bodies and reads its real closure — `dtor_80084684` (120 B) -> `fn_80082970` (344 B) + `town_updateInteractionPoints` (828 B) -> `field_initContext` (40 B) + `fn_80082CAC` (1536 B) -> `fn_80084EE8` (72 B) -> `fn_8022AB18` (672 B) = **7 bodies / 3 612 bytes** at the time, so **5 bodies / 2 744 PPC bytes are still owed plus 6 symbols outside `src`** — the last three reach out to `OSGetMEM1ArenaHi/Lo`, `OSGetMEM2ArenaHi/Lo`, `memset` and `abort`. AP-FC's graph could not see it because **A CALLEE THAT ONLY AN `asm` BODY CALLS IS INVISIBLE TO A LINK-BASED GRAPH**. Model: `docs/PHASE1_CODE_LAYER.md` §11.

You are **Track B** (native PC port) for *Project The Maybe(Not) Last Story*. Workspace
`G:\Program\Project The Maybe(Not) Last Story`, branch `track-b`. The destination is a native x86-64
build from decompiled C, not a faster static-recompilation runner.

First: read `docs/PHASE1_CODE_LAYER.md` in full — §1–§8 are AP-FA (the three decisions, the five
landed vector/matrix bodies, the 2 048-case proof, five traps), §9 is AP-FB (the seven
integer/pointer leaves, the refusal of the queue's head with its price, the seven data symbols, two
silent census holes), §10 is AP-FC (the queue as a measured graph, the address-provenance derivation,
three traps that cost a full re-derivation), §11 is AP-FD (the guest indirect call, the destructor's
closure priced at 3.5x, the prototype-arity correction), §12 is AP-FE (the shared dependency layer,
the CRT substitution policy, the `clrlslwi` ambiguity), §13 is AP-FF (the cheapest closed closure,
four harness traps), §14 is AP-FG (the destructor's closure, the arena model, the `bc` sense bit,
the fixed point's identity, and a sixth body no instrument could see), §15 is AP-FH (the closure's
tail, the callee-saved-register model, and a batch that moves no identity line) and §16 is AP-FI (the
HID0 trio, a reference that is a no-op, and a batch that refuses to add a case kind) — then `docs/PHASE1_PLATFORM_MODEL.md` §1–§8 and §12, then
`DEEPSEEK_HARNESS_HANDOVER.md` §5c.46 **AP-FI**, AP-FH, AP-FG, AP-FF, AP-FE, AP-FD, AP-FC, AP-FB, AP-FA, AP-EZ (2/2),
AP-EZ (1/2), AP-EY, AP-EX, AP-EW and AP-EV.

## The one-sentence state

**The runner is untouched and the accepted state is still 2 259 rows** — gate PASS attempt 1
(`logs_ap/gate_b101_penult_ship.log`) at popup `A81F3E35…`, content `54CB46BD…`, handover 1 680, save
1 348 992 / 29 344 B, charge **45 240 597 = ledger** (220 301 745 probes, 2 259 pcs), `[NativeMem]`
**4 631 307 124 / 0 differing / 0 non-RAM**, `[NativePiece]` **207 324 801 calls 0/0/0/0** with the
armed YES line, `[NativeFifo]` **27 655 053 streams / 1 259 363 038 B / 0 differing / 0 skew**,
`[NativeCheck]` 0, no leak, frame block total **37 884 706 with 0 of 118 sampled frames differing**,
binary **`A305A6E7…`** (`logs_ap/exe_batch72.sha256`), manifests **`21DD1C9A…`** on both copies.

**And Phase 1 has moved six batches since AP-FC without touching it**: the code layer is now
**`228 = RESOLVED 59 + still-missing 169`** (`189 = 20 implemented + 169`), **`READY 161 / BLOCKED 3`**,
**91 + 49 + 292** vectors, **5/5 + 13/13** units, `990/990`, **0 incompatibles**, `NEWLY undefined: 0`.
**THE DESTRUCTOR'S CLOSURE IS CLOSED WITH NOTHING REFUSED INSIDE IT**, the 16 symbols that waited on it are
READY, and the queue's remaining fan-in is `fn_80716420` (3 symbols, 0.000 %) — so the next batch is 164
INDEPENDENT bodies ranked by share, not an unlock.

## State you inherit (verify, do not trust)

| item | value |
|---|---|
| runner | **2 259** enabled manifest rows (**335** commented: 113 `UNPROVEN`, 210 `HELD`), `port_split_bl.py --check-rows` **0 of 2 259**, reconcile clean (**2 887** rows defined), binary **`A305A6E731EE612E204EC48E9D67F31D88AA8E9A393D3F23E28CFA97C63648B6`**, manifests **`21DD1C9AED54B2BB80532B96C5DB04D10C74D308BF71C2A3C1B9F00D8BC515C7`** on both, 537 `port/native/fn_*.c` body files |
| gate | **PASS attempt 1**, `logs_ap/gate_b101_penult_ship.log` — **still describes the tree**, because AP-EY … AP-FI rebuilt nothing the runner links |
| Phase 1 layer | `python tools/port_platform.py` → `platform layer: 5/5` · **`code layer: 13/13`** · **`91 passed, 0 failed`** · **`49 passed, 0 failed`** · **`292 passed, 0 failed`** · `link: 169 distinct` · `CALLED 168 = A 164 + B 1 + C 2 + D 1` · `REFERENCE-ONLY (DATA) 0` · `absent 1` · **`228 = RESOLVED 59 + still-missing 169`** · `NEWLY undefined: 0` |
| code layer | `port/code/`: `tls_ppc_fp.c` (the FP model), `vec.c`, `mtx.c`, `gauge.c`, `gx_vertex_cache.c`, `net_sdk_025.c`, `audio_mix.c`, `cocoon_shockwave.c` (**5 bodies**), `town.c` (`town_updateInteractionPoints` + `field_initContext`), `strings.c` (`str_findChar` + `atn_Model_findBoneIndex`), **`dungeon.c`** (`dtor_80084684`, `fn_80082970`, `fn_80082CAC`, `fn_80084EE8`, `fn_8022AB18`, **`dungeon_destroyContext`, `fn_80084E78`, `fn_8022ADB8`**, and the transcribed `__register_global_object`), **`tls_guest_call.c`** (the guest indirect call, now `tls_guest_call5` too), **`cache.c`** (`DCEnable`, `ICEnable`, `ICFlashInvalidate` — the HID0 trio, with NO case kind and a test instrument instead), `code_test.c` (292 vectors), `code_cases.h` (**25 kinds**), `oracle_ref.c`, `code_probe.c`. Headers: `tls_ps.h`, **`tls_guest_call.h`** (five-register shape), `tls_guest_api.h` (the ONE prototype table — **25 prototypes + 23 extern data symbols**; a trailing comment after a `;` makes a prototype invisible to the census, so keep declarations bare) |
| the proof | `python tools/port_code_check.py` → `cases compared: 2048 ; differing: 0` · `frsqrte`: of 4 096 sampled positive inputs the project's estimate model and an exact 1/sqrt differ in the ESTIMATE for 1 794 and after the caller's Newton step for 177 |
| the prototypes | `python tools/port_code_proto.py` → **29 implemented = 29 defined + 0** · call sites **20 = compatible 16 + refused 4 + unclassified 0** · **0 incompatibles** · **0 header promises** · 1 RETURN-TYPE (`game_map.c:37`'s `extern void *atn_LoadHandle_getData(const void *)` — a host pointer for a 4-byte guest value). The 4 refusals are argument-less decompiled call sites: `game_stage_bgm.c:207`, `game_quest_reward.c:108`, `game_drv_gx_tex_cache.c:177`, `game_net_sdk_025.c:173` |
| data layer | `python tools/port_defsym.py --from build/link_undefined.txt --from build/link_undefined_platform.txt --from port/defsym_extra.txt --out build/guest_data.ld --rsp build/defsym_args.rsp --map build/symbols.map` → **`census 603 = placed 376 + CODE 224 + unresolved 3`**, **367 from the name (355 `lbl_*` + 12 `<name>_<ADDR>`) + 9 from the map**, **12 suffix cross-checks: 12 agree / 0 conflict**, all 376 in MEM1. Three consecutive runs are byte-identical (`449C4E26…`). **`port/defsym_extra.txt` is TRACKED and must stay complete**: the fixed point lives in `build/` (gitignored), and rebuilding from the link lists alone LOSES every symbol the port introduced while the total stays the same (AP-FG trap (b)) |
| the queue as a graph | `python tools/port_boot_order.py` → **169 missing**, **READY 161 (1.295 %) / BLOCKED 3 (0.000 %)**, **layer 3 is now ONE symbol: `mem_getAllocSize`**, and the fan-in has MOVED to **`fn_80716420`** (`fn_80716750`, `fn_80716840`, `fn_80716950`). 5 unresolved: `IOS_Close`, `IOS_Ioctl`, `WinMain`, `dvd_prepareDriveReset`, `net_listRemoveNode` |
| the closure pricer | `python tools/port_chain.py <symbol>` → the transitive closure from the `asm` bodies in `src/`, with the symbols it CANNOT price printed separately. It follows `bl`, tail `b` **AND `<name>@ha`/`@l` ADDRESS-TAKEN edges** (AP-FG). **both `dtor_80084684` and `dungeon_destroyContext` read 0 bodies to write** — the closure is CLOSED |
| the retail reader | `python tools/port_retail.py <addr> <bytes> [--follow]` → a function's retail instruction stream with its `bl`/`b` targets named. **This is the SECOND READING the method requires**; do not hand-write that scan again |
| address provenance | `python tools/port_bytes.py` → of the 170 addressed symbols, `name 149 / map 4 / elf->tsv 3 / ELF 14`, and **18 of the ELF-derived addresses are UNVERIFIED** (the tool prints the WARNING). 4 RETARGETs are recorded: `atn_Model_findBoneIndex` 0x80092814, `bloom_processPasses` 0x800D3FA4, `atn_LoadHandle_getName` 0x80473F18, `shockwave_freeEmitter` 0x80473F88 |
| code layer, priced | `python tools/port_code_price.py` → **169 = 164 with a chunk label + 5 with NEITHER**, total measured share **1.295 %**, of which 0.803 % is already in a runner port body. Top: `fn_805ED2C0` 0.513 %/204 B, `atn_HUD_projectWorldPoints` 0.342 %/476 B, `fn_800D6898` 0.290 %/272 B |
| cheapest closures | `fn_805ED2C0` 1/204 (REFUSED — **the last single-body decision of any weight**) · `mem_getAllocSize` 4/2 700 + 6 (**the only layer-3 symbol left**, on the boot path) · `fn_800D6898` 1/272 + 3 (REFUSED) · `bloom_processPasses` 2/1 460 · `mem_getAllocSize` 4/2 700 + 6 · `atn_HUD_projectWorldPoints` **25 bodies / 11 312 B** · `dialog_renderWindow` **460 bodies** · `quest_updateFlow` **493 bodies** |
| image | `orig/main.dol` is the load source (retail, 8 178 976 B, entry 0x80004050, 10 sections, bss 0x807C66C0 + 0xC2CF0 = 0x808893B0). `build/SLSEXJ/main.elf` is the decomp's REBUILD and is **NOT the load source and NOT an address table** |
| derived boot values | `_stack_end` 0x808893B0, `_stack_addr` 0x808993B0, `_db_stack_addr` 0x8089B3B0, `__ArenaLo` 0x8089B3C0, `__ArenaHi` 0x81700000, `_SDA_BASE_` 0x808856C0 (r13), `_SDA2_BASE_` 0x808885A0 (r2) |
| endianness | `port_endian.py --scan` → `1051 + 10 + 79 == 1140` (pass 1), `51 + 13 + 10 == 74` (pass 2), `296 = 193 + 103 + 0` (pass 3); `port_build.py --be --endian-scan` → **990/990, 8 excluded** |
| excluded units (8) | `memcpy.c`, `memset.c`, `msl_c.c`, `msl_cpp.c`, `OSError.c`, `__init_hardware.c`, `OSAlarm.c`, `OSContext.c` |
| held rows | all 335 measured on this tree, 0 of 319 dispatch (AP-EW, two gates, ledger bit-identical). `hold_cause.py`'s buckets are SCREENING HINTS, not causes — do not re-test the class |
| row board | **content-blocked**: `partial_gap.py` reads 0 appendable rows on all 165 remaining partial functions. The lever is targeted input or a save-state |
| dispatch-weighted progress | `port_progress.py --coverage`: every piece **29.11 %** (60.03 % without the idle loop), some piece **40.34 %** (83.20 %) — unchanged by every Phase 1 session, because Phase 1 is not the runner |

## Do first — one control run, and believe it before anything else

```powershell
pwsh -NoProfile -File logs_ap\perf\cadence_run.ps1 -Tag base_next51 -Frames 900
```

`TLS_*` is scrubbed by the script; take `logs_ap/HOST.lock`, delete it after, ONE `tls_runner` at a
time (`Get-Process` first). **Accepted reference**: frame 180 AND frame 300 both read **321 000 blks**,
frame 300 CPU low-teens / Gfx high-teens ms, shadow **0 page(s) differ**, exit 0, ~30–32 s. **Five
consecutive controls have read exactly that** (`base_next45` … `base_next50`); the newest, AP-FG's
`base_next50`, read **321 000 at both frames**, CPU 14.84 / 12.12 ms, Gfx 0.35 / 18.88 ms, 2 555.0 MB of
dirty-page copies over 716 frames, shadow **0 page(s) differ**, exit 0, 30.6 s — IN BAND. AP-FH and AP-FI
did not re-run it (no runner byte moved, so the reference stands); the tree it describes is unchanged to
the hash. **A slow host is NOT a defect: the block counts and
the shadow are the readings that do not move.** A 900-frame run cannot read the handover or vtx2100:
**READ THE FRAME ROWS**, not the RENDER/STALL tag.

## Then verify the inherit, and stop if any disagrees

```powershell
git log --oneline -4                         # HEAD 7eea7907 (the brief); 1ea8c845 AP-FI, 16589b95 AP-FH, dfa16593 AP-FG
python tools/port_split_bl.py --check-rows   # 0 of 2259
python tools/port_reconcile_rows.py          # clean (2887 rows defined)
Get-FileHash port\native\manifest.tsv, build\manifest_full.tsv   # 21DD1C9A… on both
Get-FileHash build\recomp\tls_runner.exe     # A305A6E7… = logs_ap\exe_batch72.sha256
python tools/port_endian.py --scan           # 1140 / 74 / 296 and THREE identities that add up
python tools/port_image.py                   # the retail DOL census, the stack derivation, the SDA pair
python tools/port_platform.py                # 5/5 + 13/13, 91 + 49 + 292, link 169, identity 228 = 59 + 169
python tools/port_code_check.py              # cases compared: 2048 ; differing: 0
python tools/port_code_proto.py              # 29 = 29 + 0 ; call sites 20 = 16 + 4 refused ; 0 incompatibles
python tools/port_chain.py dtor_80084684     # 0 bodies to write (the closure is closed)
python tools/port_chain.py dungeon_destroyContext   # 0 bodies to write
python tools/port_boot_order.py              # 161 READY / 3 BLOCKED ; layer 3 = mem_getAllocSize only
python tools/port_code_price.py              # the ranked 169
python tools/port_build.py --src port/generated/c_only_be --out build\port_be --be --endian-scan   # 990/990, 8 excluded
```

`tools/invariant.ps1` arms nothing by itself — `gate_once.ps1` sets
`TLS_NATIVE_CHARGE=1;TLS_NATIVE_CHECK=1;TLS_NATIVE_SELFTEST=1;TLS_NATIVE_LEDGER=1;TLS_NATIVE_REGS=1`.
A bare invocation measures a different timeline that fails 3/3 plausibly. **No gate is owed for Phase
1 work** — it is a compile pass rate and a census identity, not a picture. Any ROW batch still owes
the full gate, and the next free exe_batch number is **73**.

## Next work, in order

**0. THE CLOSURE IS CLOSED AND THE BOOT PATH'S LAYER 3 IS DOWN TO ONE SYMBOL. 161 READY BODIES, RANKED BY SHARE.**
`port_chain.py dtor_80084684` and `port_chain.py dungeon_destroyContext` both read **0 bodies to write**,
and the queue's only fan-in (`fn_80716420`, 3 symbols, 0.000 %) is not worth writing for. So the choice
is now purely "what buys the most timeline", and `port_code_price.py` answers it:

| body | share | PPC bytes | bodies in its closure | status |
|---|---|---|---|---|
| `fn_805ED2C0` | **0.513 %** | 204 | 1 | **REFUSED** — locked cache + machine check; the decision is owed (item 3) |
| `atn_HUD_projectWorldPoints` | 0.342 % | 476 | **25 / 11 312 B** | ready, expensive |
| `fn_800D6898` | 0.290 % | 272 | 4 (+3 outside) | **REFUSED** — its callees are `asm` bodies not native-callable |
| `fn_80209960` | 0.026 % | 2 560 | 7 / 5 696 B | ready |
| `fn_802150F0` | 0.015 % | 4 944 | 6 | ready |

**The cheap end is leaves; the SHARE is in 25+ body batches.** Two cheap decisions are also on the
table and both are worth more than another leaf: **the HID0 trio** (item 2) and **`fn_805ED2C0`'s
machine-check model** (item 3) — 0.513 % is 40 % of the whole remaining timeline and it is ONE body.

**0b. THE 23 ``lbl_*`` DATA SYMBOLS ARE THE ONLY DATA THE LAYER INTRODUCED THAT IS STILL UNPLACED-SENSITIVE.**
`port/defsym_extra.txt` is TRACKED and must stay complete: the data layer is a fixed point that lives in
`build/` (gitignored), and rebuilding from the link lists alone loses every symbol the port introduced
while the TOTAL stays the same (AP-FG trap (b), `591 = 364 + 224 + 3` either way). The current census is
**603 = 376 + 224 + 3** and three consecutive runs are byte-identical at `449C4E26…`.

**0c. THE DECISIONS AP-FG/AP-FH TOOK, so they are not re-taken:** the ARENA MODEL is a boot parameter
published by `tls_boot_apply_arena()` and the getters are the TREE's own `src/OSArena.c` bodies (§14.1);
`abort` is a named fatal (§14.2) and in `fn_8022AB18` it is unreachable; `__register_global_object` is
transcribed with 4-byte guest pointers because the tree's version is a HOST-pointer `DestructorChain`
(24 B) written through a 12-byte guest block ADJACENT to the singleton (§14.5); and the closure is CLOSED
(§15).

**1. THE MECHANISM IS PROVEN END TO END FOUR TIMES — REPEAT IT, AND DO NOT RE-DERIVE IT.** Eight
steps, all on disk:

1. read the function's `asm` block in `src/<unit>.c` — **that is the specification, INCLUDING its
   asymmetry** (a `ps_sum0` reads its own destination's odd half; `fres` writes both halves of a
   register while `frsqrte` writes only the even one; a `lis`/`addi` pair is NOT one immediate;
   **a MWCC macro like `clrlslwi r8, r8, 24, 2` is NOT an instruction**);
2. read its retail rendering — **`python tools/port_retail.py <addr> <bytes> --follow`**, one
   command, which names the `bl`/`b` targets against `build/symbols.map`. Take the operand order from
   it where the two could disagree, and remember a symbol whose name carries no address may have an
   ELF address that is another function's slot (four measured RETARGETs);
3. transliterate into `port/code/<unit>.c`, one C statement per instruction, in program order, with
   `tls_ps` / `tls_f*` / `tls_be32_ld/st` — never simplify a body. A **guest indirect call** is
   `tls_guest_call(addr, r3, r4)`, and an unbound address is a named halt;
4. add its prototype to `port/include/tls_guest_api.h` (**bare declaration, no trailing comment** —
   the census regex requires `;` at end of line) and any `lbl_<ADDR>` it reads as an `extern`; if the
   tree has a call site, **the tree's arity and types win** (`port_code_proto.py` will tell you — it
   caught `u32 id` where `game_depth.c:163` passes a pointer);
5. add its kind to `port/code/code_cases.h` (seed the globals it reads, poison the memory it writes),
   its body to `port/code/oracle_ref.c` (instruction by instruction with explicit register numbers)
   and the driver arm to `port/code/code_probe.c` and `port/code/code_test.c`; **a case's sub-index is
   `index / TLS_CASE_KINDS`, never `index & 1`**, and a kind whose output is not a contiguous word
   list (a call log, three unrelated addresses) needs its own report arm AND must be on the emitter's
   skip list;
6. `python tools/port_code_check.py` — it MUST print `differing: 0`;
7. re-emit the fixture table (`--emit-fixtures`) — **a fixture table is only valid for the case
   generator that produced it**, and the emitter is idempotent so re-running it is safe;
8. `python tools/port_platform.py` — the identity must add up and `NEWLY undefined` must be explained
   (a new `lbl_*` is the data layer's and it places it by name; if the data layer already had it, say
   so), then `port_code_proto.py` must read 0 incompatibles, then `port_build.py --be` must read
   990/990.

**2. THE HID0 TRIO IS A DECISION, NOT A BODY.** `DCEnable` (20 B), `ICEnable` (20 B) and
`ICFlashInvalidate` (16 B) are the three smallest closures in the queue, and the chunks render
`mfhid0`/`mthid0` as `ppc_fallback_instruction` — a NO-OP that ends the block — so the reference
writes nothing while the hardware writes HID0. **The port must decide which side it is on (it is the
hardware's), and then its proof has to be a different instrument than a reference comparison.** They
are on the boot path at layer 3.

**3. `fn_805ED2C0` (0.513 %, the head by share) IS STILL REFUSED, and its decision is still owed.**
1 024 + 512 cache instructions over the locked L1 scratchpad plus five SPR writes; `ppc_dcbz_l`
(`cpu.c:1027`) maintains `locked_cache_valid/tag[512]`, sets `HID2[DCHERR]` on a second hit and can
take a MACHINE CHECK, and the function itself sets `MSR[ME]` and `DCHEE`. Either model the locked
cache and make the machine check a named fatal (with the 2 048-case comparison run at `MSR[EE]=0`), or
refuse it permanently and say so. `fn_800D6898` (0.290 %) stays refused for the other reason: its
three callees are not native-callable.

**4. ITEM (d)'s REMAINDER: `main`, `WinMain`, the GX FIFO hook, the first frame — and a RUNTIME
reachability instrument**, because AP-FC measured that a static one cannot do it (BFS from the entry
reaches 198 functions before threads and dispatch tables become pointers). Everything a boot needs is
in place: `tls_boot_map_regions()` / `tls_boot_load()` / `tls_boot_write_bootinfo()`, the stack AND
SDA pairs, `tls_platform_set_time(TLS_TIME_VIRTUAL, 60 000 000)`, `tls_platform_set_halt()`, twenty-three callable bodies, and **`tls_guest_call`'s binding table (now five registers wide)** — which is exactly the dispatcher a boot
needs to follow a function pointer. The interface that sees ALL of the guest's GIO is
`gx_pipeline_feed_byte`/`feed_bytes`.

**5. DO NOT RE-OPEN**: the FP-guard class (AP-EP), the lazy-CR0 class (AP-ET), the appendable tail
(AP-EV), the hold class (AP-EW), the endianness retrofit (AP-EY), the platform model (AP-EZ), the
three code-layer decisions (AP-FA), the five FP functions' arithmetic, the seven AP-FB bodies, AP-FD's
seven-region dispatch, AP-FE's hash, AP-FF's trio, or AP-FG's closure (five bodies, the arena model,
the `tls_boot_apply_arena()` publish, the `dungeon_destroyContext` fatal). `0x8005B734` stays HELD AS UNPROVEN (it needs a
frame-slot instrument, not another bisect).

## Tools you will use

**Phase 1 (the work)**: `python tools/port_platform.py` (compile 5/5 + N/N → the three vector sets →
link → identity, with `NEWLY undefined` as its own line) · `python tools/port_code_check.py` (the
2 048-case bit-for-bit comparison; `--emit-fixtures` prints the fixture table) ·
`python tools/port_code_proto.py` (the prototype census: implemented = defined, call sites =
compatible + refused, incompatibles must be 0) · **`python tools/port_chain.py <symbol>`** (price a
dependency closure from the `asm` bodies, and print what it cannot price) · **`python
tools/port_retail.py <addr> <bytes>`** (the retail instruction stream with its call targets named) ·
`python tools/port_boot_order.py` (the queue as a graph: READY / BLOCKED / boot layers) ·
`python tools/port_bytes.py` (a retail address derived by MATCHING BYTES; `--write
build/retail_addr.tsv`) · `python tools/port_image.py` (the retail DOL census, the stack and SDA
derivations, the flat `.mem1`/`.mem2`) · `python tools/port_code_price.py` (the ranked 173) ·
`python tools/port_defsym.py --from … --from … --map build/symbols.map --rsp build/defsym_args.rsp` (a
FIXED POINT) · `python tools/port_symusage.py` (the ONE CALLED-vs-referenced classifier) ·
`python tools/port_endian.py --scan | --out port/generated/c_only_be` ·
`python tools/port_build.py --src port/generated/c_only_be --out build\port_be --be --endian-scan` ·
`tools/DolRecomp/src/cpu/` (cpu.c = the FP model of record: the estimate tables at 1128/1139, the
walkers at 1162/1198, `force_25_bit` 1392, the fma tie 1413, `extend_f32_bits` 810, `ppc_dcbz_l`
1027, the `ps_*` ops 1789-1897) · `port/generated/asm_inventory.tsv` (15 499 asm functions ranked by
measured share) · `build/symbols.map` (39 941 symbols **with sizes**, `addr size name` — THREE
fields) · `recomp/host_runner.c`'s `init_wii_low_memory`.

**Row/runner (only if you take rows)**: `tools/gate_once.ps1 -Log <log>` ·
`docs/apdz_tools/ledger_diff.py <old>.a1 <new>.a1 --frames` · `tools/native_regs.ps1 -Frames 900
-ExtraEnv "TLS_NATIVE_LEAFREGS=1"` · `port_split_bl.py --check-rows` · `port_reconcile_rows.py` ·
`port_row_evidence.py` · `hold_undispatched_rows.py` · `reemit_row_check.py` ·
`port_progress.py --coverage` · `price_fns.py` / `port_emit_batch.py --write` / `partial_gap.py` /
`hold_retest.py` / `hold_cause.py`.

## Traps (all measured; (A)–(E), (AA)–(HH) and (II)–(NN) are the code layer's)

**(A) A FIXTURE TABLE IS ONLY VALID FOR THE CASE GENERATOR THAT PRODUCED IT** — and a fixture that
omits a field the format prints cannot fail there. Re-emit; never hand-edit.
**(B) AN ADDRESS THAT IS NOT IN THE SYMBOL'S NAME IS NOT CROSS-CHECKED, AND THE REBUILD'S SYMTAB IS
NOT AN ADDRESS TABLE.** Four measured RETARGETs. Resolve by name (`<name>_<ADDR>`), then
`symbols.map`, then the ELF marked UNVERIFIED; for a call target, the decomp source's own call ORDER
against the retail `bl` order is a fifth derivation that needs no bytes.
**(C) A `lis`/`addi` PAIR IS NOT ONE IMMEDIATE.**
**(D) A ZERO-ARGUMENT FUNCTION MAKES A `(void)` DECLARATION CORRECT** — classify by SLOT COUNT.
**(E) `extern T *f(...)` AND `x; y;` ARE LEGAL C THAT A LINE-ORIENTED CENSUS MISSES.**
**(AA) A BFS KEYED BY ADDRESS FOLLOWS NOTHING** — fold edges onto the function that contains them.
**(BB) A BIG-ENDIAN ELF READ LITTLE-ENDIAN GIVES A PLAUSIBLE NUMBER** — check `EI_DATA`.
**(CC) `build/symbols.map` IS `addr size name` — THREE FIELDS.**
**(DD) A MISSING-BLOCK BUCKET THAT NAMES ONE BLOCKER IS ONLY AS GOOD AS THAT BLOCKER'S ADDRESS — AND,
DEEPER, AS ITS PRESENCE IN THE LINK.** A callee only an `asm` body calls is invisible to a link-based
graph: `dtor_80084684` read as READY for two sessions.
**(EE) A RANKING CANNOT SEE A DEPENDENCY.** `str_findChar` is 0.027 % by share and called by 397
bodies; `memset` 835, `strlen` 523, `abort` 336. Price a candidate's CLOSURE before choosing.
**(FF) A HOST LIBC FUNCTION ON A GUEST POINTER ONLY WORKS WHERE MEM1 IS MAPPED** — the oracle's
`s_ram` model needs the guest's own byte loop, and a crashing harness with piped output prints nothing.
**(GG) A GENERIC `(base, count)` OUTPUT REGION CANNOT DESCRIBE A KIND WHOSE OBSERVABLES ARE
SCATTERED** — it will print stale words from a neighbouring kind, agree on both sides, and PASS.
**(HH) A FIXED KIND MAKES `index & 1` A CONSTANT** — a case's sub-index is `index / TLS_CASE_KINDS`.

**Carried and still true**: every instrument clean is not attribution-neutral (the frame block total
per sampled frame is the cheap apex instrument, and it is not sufficient either); a charge delta may
be pure attribution; never bisect with a hand-rolled replica of the gate; a 900-frame non-dispatch
over-counts ~5×; a manifest comment is not a row; a hold changes the manifest, so finalize holds
BEFORE the gate; a pc row whose body is `return cpu->lr` is a four-column row and dispatches; an
indexed `psq` form is not an update form; a row runs only where the guest landed on a BLOCK BOUNDARY
and an unmigrated predecessor chains in-block; a "REFUSED" header note is a standing defect — re-price
it; `--blocks 0` = UNLIMITED; the handover must be 1 680; **if `git status` shows files you did not
edit, stop**. A SYMBOL MAP ANSWERS "WHERE IS IT" FOR CODE TOO. A TRANSFORM'S CENSUS IS A REGEX, AND A
REGEX WITH A HOLE IS A SILENT MISS — including in the tool you wrote yourself this session. A
PROTOTYPE IS NOT A CALL, AND AN IMPLICIT DECLARATION CHANGES THE CODEGEN WHILE THE TREE STILL
COMPILES 990/990. A GUEST POINTER IS 4 BYTES. A GUEST FLOAT IS BIG-ENDIAN BYTES, NOT A C `float`. A
DECOMPILED ASM BODY IS THE SPECIFICATION, INCLUDING ITS ASYMMETRY. **A MACRO IN THE DECOMP'S ASM IS
NOT AN INSTRUCTION.**

**(II) THE `bc` SENSE BIT IS `0x08`, NOT THE LOW BIT.** `bc 12,2` = beq, `bc 4,1` = ble, `bc 4,5` =
ble cr1, `bc 16,0` = bdnz; a decoder that uses the low bit **inverts every `ble`/`bge`**. Settle it
with the emitter's own source (`tools/DolRecomp/src/ir/dolir_builder.c`'s `branch_condition`:
`(bo & 0x10) == 0` means "test CR at all", `(bo >> 3) & 1` is the sense), never with the mnemonic.
**(JJ) A FIXED POINT THAT LIVES IN A GITIGNORED ARTIFACT HAS A SIZE, NOT AN IDENTITY.** Rebuilding
the data layer from the two link lists alone produced the SAME total (`591 = 364 + 224 + 3`) with
twelve symbols silently swapped; only the link's `NEWLY undefined (n)` line could see it.
`port/defsym_extra.txt` is the tracked authority. **(KK) A BYTE IS NOT A WORD'S LOW BYTE.** A boot
flag tested with `lbz` must be written as `0x01000000` through a big-endian word store, or the body
reads 0. **(LL) A DEGENERATE-BUT-VALID SIZE CAN MAKE A SENTINEL OVERWRITE ITS OWN HEADER** — the
allocator's free tag is only observable at `freeSize >= 4`; the assertion was wrong, not the body.
**(MM) AN ADDRESS-TAKEN CALLEE IS INVISIBLE TO A CALL-BASED CLOSURE** — `<name>@ha`/`@l` is the only
place that edge exists. **(NN) A HOLE FIXED IN ONE COPY OF A REGEX IS STILL A HOLE IN THE OTHER** —
`port_code_proto.py`'s header parser and its definition scanner both had the pointer-return hole AP-FB
had already fixed in the declaration scanner, so two landed bodies read as "not defined".

## Definition of done for the session

One of: the destructor's closure landed (`dtor_80084684` + `fn_80082970` + `fn_80082CAC` +
`fn_80084EE8` + `fn_8022AB18`, 2 744 PPC bytes + 6 external symbols, unlocking all 16 BLOCKED
symbols), more transliterations landed with `port_code_check.py` reading `differing: 0` and the
identity re-measured, the `fn_805ED2C0` / HID0 exception-model DECISION written down and either
implemented or refused with numbers, `main`/`WinMain` written and measured against the 173, targeted
content that dispatches previously-unreached rows with proof, or a new measured mechanism.

For a Phase 1 change the proof is the compile pass rate and the census identity, not a picture — and
it must state **what it refused, what it did not place, and what it introduced and supplied itself**
(AP-FA's shape: AP-FB supplied seven data symbols, AP-FC could not verify 18 addresses, AP-FD supplied
one data symbol and the guest-call mechanism, AP-FE supplied one data symbol and proved the image's
CRC table IS the polynomial's, AP-FF supplied nothing because the data layer already had the symbol,
AP-FG supplied TWELVE data symbols and had to rebuild the fixed point from a tracked list because its
own `build/` artifact was gitignored, AP-FH supplied NOTHING and moved no identity line at all
- which is what a batch the link cannot see looks like).
`python tools/port_platform.py` must read **5/5 AND N/N** units compiling, **N passed 0 failed on ALL
THREE test sets**, the link's distinct count with its provenance split, and
**baseline = RESOLVED + still-missing** with `NEWLY undefined` as its own line;
`port_code_check.py` must read `differing: 0`; `port_code_proto.py` must read **0 incompatibles**; and
`python tools/port_build.py --be` must still read **990/990, 8 excluded**. No gate is owed as long as
no runner byte moves — if one does, the full batch rules apply: gate PASS with `--check-rows` clean
under the five `TLS_NATIVE_*` vars, zero `[NativeCheck]` of every kind, no `[NativeLeak]`,
`[NativeMem] … 0 differing` and 0 non-RAM, `[NativeFifo]` with a non-zero stream(s) compared and
differing 0, charge = ledger with any delta explained line by line, the references as recorded in
`tools/invariant.ps1`, a binary hash in `logs_ap/exe_batch73.sha256`, reconcile clean, no undispatched
enabled row, an armed register check that did not grow, and a control run first with nothing else
running.

**Naming**: the section tags are a namespace — `AP-EE … AP-FI` are used; **`AP-FJ` is free**. A second
batch of the same mechanism shares the tag with `(BATCH 1)` / `(BATCH 2)`.
