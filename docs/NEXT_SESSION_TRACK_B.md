# TRACK B — NEXT SESSION (paste as the first message of the session)

> **§5c.46 AP-FF (BATCH 4, NEWEST): THE CHEAPEST CLOSED CLOSURE IN THE QUEUE LANDS — `atn_LoadHandle_getName` (28 B), `shockwave_freeEmitter` (68 B) and its reference-counted destructor `fn_804730E4` (32 B): **128 PPC bytes, three bodies, zero symbols outside them**, and it completes the cocoon-shockwave unit.** **`228 = RESOLVED 55 + still-missing 173`** (`189 = 16 + 173`), **`READY 152 / BLOCKED 16`**, vectors **91 + 49 + 167**, units **5/5 + 11/11**, `990/990`, **0 incompatibles**, `NEWLY undefined: 0`, data layer **591 = 364 + 224 + 3** (`lbl_8087F518` was ALREADY placed, so nothing new had to be supplied). No runner byte moved, no gate owed. Both retail addresses are RETARGETED ones (`0x80473F18` / `0x80473F88`) and both bodies match the `asm` blocks instruction for instruction; **a fourth SDA cross-check came free** (`lwz r3, -25000(r13)` in the retail IS `lbl_8087F518` = `_SDA_BASE_` − 25000). **The four traps were all in the CASE GENERATOR, not in the bodies**: (a) **A FIXED KIND MAKES `index & 1` A CONSTANT** (the no-payload half never ran — the sub-index must be `index / TLS_CASE_KINDS`); (b) **A GENERIC `(BASE, COUNT)` REGION CANNOT EXPRESS THREE UNRELATED ADDRESSES** — the free path's observables are at `obj+4`, `payload+0x4c` and `manager+0x3edc`, and the first arm printed one meaningful word and two STALE ones from a neighbouring kind, which agreed on both sides and so PASSED while comparing the wrong thing; (c) **AN EMITTED FIXTURE CANNOT COVER A KIND THE TEST CANNOT DESCRIBE** (the emitter now skips the town call log and this kind by name); (d) **A SCRIPT THAT RE-INSERTS IS NOT IDEMPOTENT** (it duplicated a 4 891-character block). Model: `docs/PHASE1_CODE_LAYER.md` §13.
>
> **§5c.46 AP-FE (previous): THE SHARED DEPENDENCY LAYER LANDS — `str_findChar` (460 B, **called by 397 `asm` bodies**) and `atn_Model_findBoneIndex` (156 B), 616 PPC bytes, proven over **2 048 cases differing 0**; **`228 = RESOLVED 53 + still-missing 175`** (`189 = 14 + 175`), **`READY 154 / BLOCKED 16`** because `dialog_renderWindow` is now unblocked and **all 16 remaining blocked symbols are behind `dtor_80084684`**. Vectors now **91 + 49 + 134**, units **5/5 + 11/11**, `990/990`, **0 incompatibles**, `NEWLY undefined: 0`, data layer **591 = 364 + 224 + 3** and still a fixed point (`C1D42839…`). No runner byte moved, so no gate is owed. **The ranking could not see what made this the right pair**: `port_code_price.py` ranks share over the LINK's missing set and this root is 0.027 %, but counting callers across the 15 499 `asm` bodies gives **`memset` 835, `strlen` 523, `str_findChar` 397, `abort` 336** — the CRT/game layer the rest of the queue stands on. The CRT substitution policy is now written down with its price (`strlen`'s retail body at 0x8069533C is a 4-instruction byte loop, so the host's IS the substitution — and **the comparison cannot prove it**, which is stated); `abort` is NOT byte-exact and is owed as a named fatal. The session's sharpest trap: **A MACRO IN THE DECOMP'S ASM IS NOT AN INSTRUCTION** — `clrlslwi r8, r8, 24, 2` is really `rlwinm r8, r8, 2, 22, 29` = `(x << 2) & 0x3FC`, and that mask is the difference between a 256-entry index and a 4 GiB one because the byte goes through `extsb`; the cases feed high-bit bytes so it would fail. Second: **A HOST LIBC FUNCTION ON A GUEST POINTER ONLY WORKS WHERE MEM1 IS MAPPED** (the oracle died on case 14 calling `strlen` on a guest address into its `s_ram` model). Model: `docs/PHASE1_CODE_LAYER.md` §12; the cheapest-closure table is in the handover's AP-FE §8.
>
> **§5c.46 AP-FD (previous): THE FIRST NON-LEAF LANDS, the guest indirect call becomes a BINDING with a NAMED HALT, and THE BRIEF'S OWN ITEM 0 IS PRICED AT 3.5x — 7 bodies / 3 612 PPC bytes, not 2.** `town_updateInteractionPoints` (828 B, 0.032 %, READY, boot layer 3) is transliterated and proven over **2 048 cases with `differing: 0`**; the layer moved **`228 = RESOLVED 52 + still-missing 176`**, i.e. **`189 = 13 implemented + 176 still-missing`**, with **`NEWLY undefined: 0`**, **`91 + 49 + 116`** vectors passing, **990/990** still compiling, **0 incompatibles**, and **no runner byte moved** (binary `A305A6E7…`, manifests `21DD1C9A…`, so no gate is owed). It is the first body in the queue that is NOT A LEAF: seven `bctrl`s through vtables read out of guest memory, so `port/include/tls_guest_call.h` + `port/code/tls_guest_call.c` are a 32-slot BINDING table of native functions with **an unbound address a named fatal through `tls_platform_halt()`** — the same decision as `OSLoadContext`'s `rfi`. Skipping the call instead would have made every arena answer "not mine" and the guest memory would never be released, silently. **AND ITEM 0 IS NOW PRICED, NOT GUESSED**: `dtor_80084684` is **REFUSED** because `tools/port_chain.py` (new) walks the `asm` bodies and reads its real closure — `dtor_80084684` (120 B) -> `fn_80082970` (344 B) + `town_updateInteractionPoints` (828 B) -> `field_initContext` (40 B) + `fn_80082CAC` (1536 B) -> `fn_80084EE8` (72 B) -> `fn_8022AB18` (672 B) = **7 bodies / 3 612 bytes**, and the last three reach out to `OSGetMEM1ArenaHi/Lo`, `OSGetMEM2ArenaHi/Lo`, `memset` and `abort`, none of them in the 176 either — so **7 transliterations + 6 platform transcriptions**. AP-FC's graph could not see it because **A CALLEE THAT ONLY AN `asm` BODY CALLS IS INVISIBLE TO A LINK-BASED GRAPH**: nothing in the 990 units calls `fn_80082970`, so the link never names it and the destructor read as READY. `field_initContext` (40 B, leaf) IS landed, because it is the part of that closure that closes on its own. Two more traps, both measured: **A TEST'S EXPECTATION IS AN IMPLEMENTATION TOO** (`test_town_dispatch` first expected "2 bound calls per region"; a region whose LOWER bound already excludes the value makes ONE, and the 14 miss cases said so **while the oracle and the port agreed with each other**), and **THE PROTOTYPE CENSUS CAUGHT A SEMANTIC ERROR IN THE DECLARATION** (the second argument was declared `u32 id`; the tree's one call site is `game_depth.c:163 town_updateInteractionPoints(heap, buffer)` and the object is a set of ARENAS, so it is a guest pointer). Model: `docs/PHASE1_CODE_LAYER.md` §11.
>
> **§5c.46 AP-FC (previous): THE QUEUE IS MEASURED AS A GRAPH — `155 READY / 17 BLOCKED`, and the 17 are ONE CHAIN TWO FUNCTIONS DEEP.** `tools/port_boot_order.py` reads the retail text twice over (the chunks' per-instruction rendering: 127 320 call sites, 55 551 tail jumps, 11 644 distinct targets; and the two symbol tables) and answers what a share ranking cannot: **155 of the 172 addressed symbols have NO callee among the missing**, so item (c) is 155 INDEPENDENT transliterations — the bodies chain into the TREE, not into each other (`NEWLY undefined: 0` is the proof) — and **all 17 blocked ones hang off one chain: `town_updateInteractionPoints` (828 B, 0.032 %, READY) -> `dtor_80084684` (120 B, 0.012 %) -> 16 symbols**. Landing those two unlocks sixteen. **The address instrument had to be fixed first, and that is the session's second finding**: `tools/port_bytes.py` derives a symbol's retail address by MATCHING ITS BYTES out of the ELF against `build/guest_image.mem1`, and of the ten symbols whose bytes could be matched **four were RETARGETED** (`atn_Model_findBoneIndex` ELF 0x80091190 -> retail **0x80092814**; `bloom_processPasses` 0x800D2920 -> **0x800D3FA4**; two ATN wrappers) — the rebuild's symtab is NOT an address table. A fifth correction needed no bytes: `dtor_80084684` calls `fn_80082970`, `__register_global_object`, `town_updateInteractionPoints` in that order, and the retail text at its body has `bl` targets `0x80082970`/`0x80695420`/`0x80083AD4` in that order, so **`town_updateInteractionPoints` = 0x80083AD4** and the ELF's 0x80082450 is wrong — which is why the first run reported the destructor as READY. Provenance is now printed on every run (`elf 14 / elf->tsv 4 / map 4 / name 149`), with **`WARNING: 18 address(es) come from the DECOMP REBUILD symtab and are UNVERIFIED`**; the graph's status is measured for the 153 name/map-addressed symbols and unverified for the 18. **And a static call graph CANNOT order the boot**: BFS from the retail entry 0x80004050 reaches only **198 functions** before it dies (threads and dispatch tables are POINTERS), and the only missing symbols it reaches are `DCEnable`, `ICEnable`, `ICFlashInvalidate`, `mem_getAllocSize` and `town_updateInteractionPoints` at layer 3 — so item (d) needs a RUNTIME instrument, and the three HID0 bodies are on the boot path (they are refused only because the chunks model `mfhid0`/`mthid0` as no-ops while the hardware writes HID0 — a MODEL decision to make, not a body to type). Traps: **(a)** a BFS keyed by address follows nothing (2 of 172 reached); **(b)** a big-endian ELF read little-endian gives a plausible number (`e_shoff` 1 884 135 176 from a 10 MB file); **(c)** `symbols.map` is `addr size name` — THREE fields, and a four-field reader silently returns 0 of 39 941.

> **§5c.46 AP-FB (BATCH 1, previous): THE INTEGER / POINTER CLASS LANDS — 7 LEAVES, `228 = RESOLVED 51 + still-missing 177`, and THE QUEUE'S HEAD IS PRICED AND REFUSED WITH A REASON.** AP-FA proved the mechanism on paired-single math; this batch proves it on the shape the other 172 bodies have — a leaf that touches a GLOBAL at an absolute address, tests a word and stores or returns one — and the session's real product is the PRICE of the head. Landed, all seven priced for DEPENDENCE first (none calls anything): `fn_800A08E0` 60 B (1 word + 10 `stfs` from `lbl_80880C98` 0.0 / `lbl_80880C9C` 1.0), `fn_805E09A0` 12 B, `fn_806D4030` 24 B, `fn_805B6934`/`fn_805B6958` 36 B each, `atn_LoadHandle_constructor` 24 B, `atn_LoadHandle_getData` 28 B — **220 bytes, 0.007 % of measured runtime**. **That 0.007 % IS THE FINDING**: the whole remaining share is **1.367 %** and `fn_805ED2C0` 0.513 % + `atn_HUD_projectWorldPoints` 0.342 % + `fn_800D6898` 0.290 % hold **84 % of it**, so leaves are cheap per function and buy nothing — the next session must take the head. **The head is REFUSED with its price**: `fn_805ED2C0` is a LEAF (no callee among the 184) and its body is 1 024 + 512 cache instructions plus five SPR writes; `mfmsr`/`mtmsr`/`mfhid2`/`mthid2` are modelled and `dcbt`/`dcbst` are no-ops, but the `dcbz_l` loop is `ppc_dcbz_l` (**cpu.c:1027**) which maintains `locked_cache_valid/tag[512]`, sets `HID2[DCHERR]` on a second hit and **CAN TAKE A MACHINE CHECK** — and the function sets `MSR[ME]` (`0x1000`) and `DCHEE` (`0x100F0000` contains LCE `0x10000000`), so **a second call takes an exception `port/include/tls_ps.h` says this layer has no model for**. That is a DECISION (a locked-cache + machine-check model, or a named halt), not a body to type. `fn_800D6898` is refused for the other reason: its three callees `fn_80616400`/`fn_80616430`/`fn_806163B0` are in `src/`'s `asm` blocks, not among the 177, and not native-callable. **`python tools/port_platform.py`**: `code layer 8/8` units, **91 + 49 + 70** vectors 0 failed, link **`177 distinct`** = `CALLED 176` (A 172 / B 1 / C 2 / D 1) + `REFERENCE-ONLY (DATA) 0` + `absent 1`, **`228 = RESOLVED 51 + still-missing 177`**, `NEWLY undefined: 0` — so **`189 = 12 implemented + 177 still-missing`**. `port_code_check.py` **`2048 ; differing: 0`**; `port_code_proto.py` **`12 implemented = 12 defined + 0`**, **`12 call sites = 8 compatible + 4 refused`**, **0 incompatibles**, **one named RETURN-TYPE**; `port_build.py --be` **990/990, 8 excluded**. It **introduced and supplied 7 DATA symbols** (`lbl_80880C98/9C/83DC/7CA2D8/7C9AA0/7C2710/78FD70`, `census 589 = placed 362 + CODE 224 + unresolved 3`, fixed point `08508489…` byte-identical on two runs) and **fixed TWO SILENT CENSUS HOLES in the prototype tool**: `extern void *f(...)` (a pointer return) and `x; y;` (two statements on one line) were both invisible, while a parameter's NAME and a ZERO-ARGUMENT signature were both mis-compared. **Five new traps** are in §5c.46 AP-FB: a fixture table is only valid for the generator that produced it; an address that is not in the symbol's name is not cross-checked; a `lis`/`addi` pair is not one immediate; a zero-argument function makes a `(void)` declaration correct; and `extern T *f(...)`/`x; y;` are legal C a line-oriented census misses.

> **§5c.46 AP-FA (previous): THE THREE CODE-LAYER DECISIONS ARE MADE AND THE FIRST FIVE TRANSLITERATIONS ARE LANDED — `frsqrte` REUSES the project's 32-entry estimate model, `_SDA_BASE_`/`_SDA2_BASE_` are DERIVED (`0x808856C0` / `0x808885A0`), the prototypes are ONE table CENSUSED against the tree, and the vector/matrix queue head is proven BIT-FOR-BIT against the runner's own models over 2 048 cases.** The identity is now **`228 = RESOLVED 44 + still-missing 184`**, i.e. **`189 = 5 implemented + 184 still-missing`** (`184 = 183 CALLED + WinMain`), **`NEWLY undefined: 0`**, and the link reads **`CALLED 183 = A 179 / B 1 / C 2 / D 1`** with **0 reference-only DATA** left. **Decision (a)**: `port/code/tls_ppc_fp.c` transcribes `ppc_approx_rsqrt`/`ppc_approx_reciprocal` and their two tables (cpu.c:1128/1139/1162/1198) behind the platform's modelled FPSCR; `python tools/port_code_check.py` prints **`cases compared: 2048 ; differing: 0`** and prices the alternative: **of 4 096 sampled inputs an exact 1/sqrt differs in the estimate for 1 794 and in the REFINED result (`PSVECMag`'s return) for 177**. **Decision (b)**: the two FILE-BACKED sections inside the bss range are `.sdata`/`.sdata2` (retail `0x8087D6C0`/`0x808805A0`), the bases are those + the EABI's `0x8000`, and `port_image.py` prints TWO cross-checks — the convention validated on the decomp's rebuild (+0x8000 in both), and the result validated against **every `r13`/`r2` displacement in the retail text (25 115 + 41 875 sites): all inside their section, the lowest `r13` access EXACTLY on `.sdata`'s first byte**. **Decision (c)**: `port/include/tls_guest_api.h` is the one canonical prototype table, force-included into the PORT's units only, because a tree-wide force-include is a redefinition error in the 231 units that hold `extern void PSVECMag(void);` — so `tools/port_code_proto.py` CENSUSES the tree instead: **5 implemented = 5 defined + 0**, **5 call sites = 3 compatible + 2 REFUSED (argument-less decompiled wrappers, `game_stage_bgm.c:207` and `game_quest_reward.c:108`) + 0 incompatible declarations**. **The five**: `PSMTXMultVec` 0.331 %, `PSVECMag` 0.165 %, `PSVECDotProduct` 0.073 %, `PSMTXQuat` 0.050 %, `PSVECSquareMag` 0.035 % (**0.654 %**), each a line-by-line transliteration with TWO independent readings (`src/`'s `asm` block and the chunk's rendering — `PSMTXQuat` at `0x805F9190`), a **tracked 48-vector test** (`port/code/code_test.c`), and **3 data symbols the layer introduced and supplied itself** (`lbl_80888550/78/7C` → the data layer is **352 → 355** placed, census `582 = 355 + 224 + 3`). **NO RUNNER BYTE MOVED**: `tls_runner.exe` still `A305A6E7…`, manifest `21DD1C9A…` on both copies, `--check-rows` 0 of 2 259, so **no gate was owed**; the tree still compiles **990/990, 8 excluded**. The model, the refusals and the five traps are `docs/PHASE1_CODE_LAYER.md`.

> **§5c.46 AP-EZ (2/2, previous): THE IMAGE LOADS AND THE LINK IS DOWN TO CODE ONLY — `228 = RESOLVED 39 + still-missing 189`, `REFERENCE-ONLY (DATA) 0`, and the last two DATA symbols are DERIVED from the application's own linker script.** **`_stack_addr`/`_stack_end` were never unknowable**: `asm/ldscript.lcf` defines `_stack_end = _f_sbss2 + SIZEOF(.sbss2)` and `_stack_addr = _stack_end + 0x10000`, `.sbss2` is the last section of the `GROUP`, and in a DOL the end of the static image is `bssAddress + bssSize` — so both fall out of the image, and the derivation reproduces the accepted gate's own three numbers **to the digit** (BSS `0x807C66C0`, `_stack_end` `0x808893B0`, `_stack_addr` `0x808993B0` against `gate_b101_penult_ship.log`). **The load source is `orig/main.dol` (retail)**, not the decomp's rebuild — the rebuild ends at `0x808770D4`, **73 460 B smaller**, so its linker-script values would put the retail stack INSIDE the retail image's tail; its ELF symtab is used for the decomp's NAMES only, and **26 of 26 cross-check against retail chunk labels**. **The DOL header is the standard column-major one** (`textSize` at **0x090**), so `tools/dol_peek.py`'s "non-standard section header" note is a mis-parse of `dataAddress[6]`. **The loader's one rule**: `.bss` is in the MIDDLE of `asm/ldscript.lcf`'s `GROUP`, so two sections live inside the bss range — **zero `.bss` FIRST, then copy**, and `boot_test.c` checks both halves. **`python tools/port_platform.py` now runs 41 boot vectors as well as the 91 layer vectors**, including the 3 sampled data symbols whose words are compared **against the image FILE** (3 compared, 0 mismatch), `__OSErrorTable` = **17 NULL handlers**, and `OSGetStackPointer() == _stack_addr`. **The code layer is PRICED** (`python tools/port_code_price.py`): **`189 = 184 with a chunk label (3 also with a runner port body) + 5 with neither`**, total measured share **2.028 %**, and the top of the queue is small vector/matrix math — `PSMTXMultVec` 0.331 % / 84 B, `PSVECMag` 0.165 % / 68 B, `PSVECDotProduct` 0.073 % / 32 B. **The clock is now the GUEST's** (60 750 000 = 243 MHz/4 from the boot info, vs the runner's 60 MHz schedule — a named 1.25 % difference). **No gate is owed: no runner byte moved.**

> **§5c.46 AP-EZ (1/2): PHASE 1 ITEM (c) IS PRICED AND ITS FIRST LAYER IS LANDED — 36 platform symbols defined, `228 = RESOLVED 37 + still-missing 191` with NEWLY undefined 0, a 91-vector smoke test RUN against MEM1 mapped at its guest address, 990/990 still compiling, and TWO of the brief's prices corrected.** The model is `docs/PHASE1_PLATFORM_MODEL.md`; the one command is **`python tools/port_platform.py`**. **The corrections: (a) `__OSErrorTable` is DATA, not CODE** — `src/OSMemory.c` declares `extern void __OSErrorTable(void);`, a bad prototype, and both `port_defsym.py` and `port_link_split.py` tested CALLED with `name\s*\(`, so the two-session identity `578 = 350 + CODE 225 + 3` was really **`578 = placed 351 + CODE 224 + 3`**; the CALLED test now lives in ONE module, `tools/port_symusage.py`, that all three tools import. **(b) The remaining work is NOT decompilation**: of the 224 CODE symbols, **193 have their PowerPC `asm` body in `src/`, in a COMPILED unit** (`port/generated/asm_inventory.tsv`, 15 499 functions), 12 have a C body in an excluded unit, 8 an asm body in one, and **11 have nothing anywhere**. After the layer's 36, what is left is **188 = A 184 + B 1 + C 2 + D 1** — **184 transliterations of a body that is on disk**, already ranked by measured runtime share. **The layer** (`port/platform/`, 36 definitions over 3 files, 803 lines; 1 475 with header/host/test): 23 `OS*` + 8 `PPC*` + 5 `__*`, **no PPC exception model** (alarms ordered and cancellable but never fire; `OSLoadContext`/`rfi` is a named fatal), **a real MSR[EE]** returning the previous level, **a clock at exactly the runner's 60 MHz with a deterministic `virtual` source**, **the guest's OS state at the guest's own addresses** (0x800000C0/D4/D8), and **SPR shims that start at 0**. It also defines **3 SPR accessors the census never contained** (`PPCMtdec`, `PPCMffpscr`, `PPCMtfpscr`) and made necessary **1 data symbol** (`WaitingQueue_807D1030` → the data layer is now **352**: 343 from the name + 9 from the map, 12 suffix cross-checks 12 agree / 0 conflict, all in MEM1). **`__fabs` WAS SILENTLY WRONG IN ALL 990 UNITS** — no prototype anywhere, so gcc read the `double` return out of **EAX as an int** (`cvtsi2ss %eax`); the fix is a **declaration in the force-include** (`port/include/tls_port_types.h`) and the codegen is now `cvtsd2ss %xmm0` (measured with `objdump -d`, both ways). **Not placed, and named instead of invented:** `_stack_addr`/`_stack_end`/`_SDA_BASE_`/`_SDA2_BASE_` (CW linker-script **boot parameters**; `OSGetStackPointer()` returns **0 until the harness sets them**) and `WinMain`. **NO GATE IS OWED — no runner byte changed** (`A305A6E7…`, `--check-rows` 0 of 2 259). Control `base_next46`: 321 000 blks at frames 180 and 300, CPU 12.60 / Gfx 17.03 ms, shadow clean, exit 0, 31.0 s.

> **§5c.46 AP-EY: PHASE 1'S ITEMS (a) AND (b) ARE DONE — pass 2 of the endianness retrofit is landed, PASS 1's census was 123 SITES SHORT, the guest DATA layer is COMPLETE, and a 296-site class that no instrument counted is now measured.** The numbers to inherit: the retrofit is **1 051 + 51 = 1 102 rewrites** over a census of **1 140 + 74 sites** with the two identities **`1051 + 10 + 79 == 1140`** (pass 1, cast-and-deref) and **`51 + 13 + 10 == 74`** (pass 2, typed guest-pointer VARIABLES), the transformed tree compiles **990/990 (100 %, 8 excluded)** — zero regressions — and a **fixed-point check** re-runs pass 2 on its own output and finds **0** further sites (only what it refused). **PASS 1'S CENSUS WAS SHORT BY 123**: its pun regex had no `const`, so `*(const u32 *)…` was never counted, never rewritten and never refused while the identity was satisfied — accepting the qualifier moved 1 017 → **1 140** and 934 → **1 051**. **The data layer is complete**: `tools/port_defsym.py --map build/symbols.map` places **350** symbols (331 `lbl_*` + **11 `<name>_<ADDR>`** cross-checked against the map **11 agree / 0 conflict** + **8 from the map**), the tool's identity is **`census 578 = placed 350 + CODE 225 + unresolved 3`**, and the link reads **228 distinct = 225 CALLED + 2 data + `WinMain`** (was 247). The 2 leftovers are `_stack_addr`/`_stack_end` — **linker-script/boot parameters, named and not invented**. **Two traps, both measured**: a symbol map answers "where is it" for CODE too, and the first `--map` run placed **198 of the 225 CALLED** symbols — a link that "succeeds" at 38 undefined by pointing 198 calls into the guest's **uncompiled** code (the tool now classifies by USAGE first); and an accessor that returns the unsigned type makes `if (*(s16 *)p < 0)` **always false** (the new signed `tls_bes16/bes32_ld/st` fix it, 18 vectors pass). **AND THE NEW CLASS: 296 GUEST-POINTER puns** (`*(T **)`, **191 reads / 103 writes**, 101 units, 292 of them `void **`) — a guest pointer is 4 bytes, the tree reads and writes them as 8-byte HOST pointers, so a write corrupts the next guest word; invisible to **both** censuses and to the build's pun scanner; and **PASS 3 LANDS IT** (`tools/port_endian_ptr.py`, the last stage of `port_endian.py --out`): **296 = 193 rewritten reads + 103 rewritten writes + 0 refused** in 101 units, `fixed point 0`, **990/990 still compiling** — via `tls_beptr_ld/st` (read a big-endian u32 and widen, narrow and store 4 bytes), whose precondition is the §8 fixed-address model and is stated in the header beside the pair; the vector test proves the property that IS the defect (**a store writes 4 bytes and does NOT touch the next word**). **The endianness retrofit is COMPLETE for every class it names (1 051 + 51 + 296 = 1 398 rewrites)**; the next Phase 1 jobs are the 225 CODE symbols and the boot harness. **The runner is untouched**: no row, no manifest, no counter, no gate — `build/recomp/tls_runner.exe` is still `A305A6E7…`.

> Previous brief: `git log --oneline -- docs/NEXT_SESSION_TRACK_B.md`. Read `DEEPSEEK_HARNESS_HANDOVER.md`
> §5c.46 **AP-EY** first (the two Phase 1 layers above, and the four instrument lessons: a census is a
> regex; a second derivation is what catches a hole; a symbol map will satisfy a CALL SITE with an
> address; an unsigned accessor turns a signed test into a constant), then **AP-EX** (the endianness retrofit designed and prototyped: `docs/PHASE1_ENDIAN_DESIGN.md`), then **AP-EW** (the whole 335-row hold class re-measured on the current tree: 0 of 319 installed rows dispatch, the ledger bit-identical, and the two instrument lessons), then **AP-EV** (the appendable tail is FINISHED, the emitter's indexed-`psq` defect, the DISPATCHABILITY rule), then **AP-EU**, then AP-ET.

> **§5c.46 AP-EW: THE HOLD CLASS IS RE-MEASURED — 0 OF 319 INSTALLED HOLDS DISPATCH, THE LEDGER COMES BACK BIT-IDENTICAL, AND THE TREE RESTORES TO THE SHIPPED BINARY BY HASH.** Every `HELD` note is a measurement at a timeline and the manifest has moved **1 080 rows** since the oldest, so all 335 commented rows were installed and measured in two sets. **The 113 `UNPROVEN` rows**: gate **PASS attempt 1** (`gate_b102_unprov_all.log`, 2 372 enabled), `ledger_diff.py` `(2259, 220301745, 45240597) -> (2259, 220301745, 45240597)`, 0 appeared/disappeared/changed, charge +0, frame block total 37 884 706 with 0 differing — **2 259 pcs probed, not 2 372**, so not one dispatched; the AP-DO verdict is RE-MEASURED, not stale. **The 206 dispatch holds**: gate `gate_b103_held_retest.log` **PASS attempt 1**, ledger 2 258 pcs (2 259 minus `0x80074FA4`, which the experiment had wrongly held — restored), **0 of 206 dispatched**, and the rebuild is **`A305A6E7…` — the shipped binary to the byte**, so `gate_b101_penult_ship.log` still describes the tree and the manifest diff is comment lines only. **Two instrument lessons.** (1) **"HELD, measured" IS TWO NOTES**: 206 dispatch holds (safe to install) vs 4 HOLDS FOR CAUSE — installing `0x801F43E8` put a known-broken body back and the armed filter named it in 80 s (**974 disagreeing calls, `first=fpr1`, 1 348 differing bytes**); `hold_retest.py` now installs only the dispatch signature. (2) **A STATIC EXPLANATION OF A HOLD NEEDS A CONTROL ON THE ACCEPTED SET**: `hold_cause.py` reads **CONTENT 185 / CONTINUATION 80 / PREDECESSOR 17 / SUBSUMED 53** on the commented rows, and the SAME classifier on the 2 259 ENABLED rows (every one dispatches) returns **CONTINUATION 287 / SUBSUMED 75 / PREDECESSOR 73** — those flags cover **362 rows that all dispatch**, so they are screening hints, NOT causes, and they were deliberately not written into the manifest. The one case worked by hand: **`gx_beginQuadBatch`'s last piece `0x80075D64` is a single `b 0x80075D74`** and every instruction in its range is already inside two native region bodies — the piece adds no semantics, no row can ever land there, and the 0.995 % function is as native as a row count can express. **New tools: `docs/apdz_tools/hold_retest.py`, `docs/apdz_tools/hold_cause.py`.** No rows landed, no counter moved.

> **§5c.46 AP-EV: THE APPENDABLE PARTIAL TAIL IS FINISHED — `fn_8022DD1C` goes to 82/82 pieces (2 259 enabled), 13 rows landed and 56 HELD, and the batch found TWO things the row count was hiding: the emitter wrote `rA = EA` for the NON-updating indexed `psq` forms (`psq_lx`/`psq_stx`, 180+176 sites), and 56 of the 69 rows could never dispatch because their pc is never a BLOCK BOUNDARY.** `price_fns.py` reads **82 of 82 pieces, 0 refusals** (the file header's "38 pieces are REFUSED" was 11 sessions stale). The re-emit rewrote **4 pre-existing enabled rows' bodies with the AP-EO FP guards** (`0x8022F020` 33->51, `0x8022F750` 10->14, `0x8022F9A4` 16->17, `0x8022F9D4` 59->95 lines) — named by a per-ROW diff against `HEAD`, because `reemit_row_check.py` only proves disk == a fresh emit — and `fp_guard_audit.py` reads **0 MISSING over 2 259 rows**. The armed 900-frame filter named the emitter defect in ONE run: **`0x8022F9D4 … first=gpr1`** (1 call); the fix is `upd = a if kind.endswith('ux') else None`, the wrong-update lines across all 537 bodies went **306 -> 0**, and the filter then read **0 rows / 0 disagreeing calls** (`[NativePiece]` 24 187 663 0/0/0/0, `[NativeLeafCR]` 25 005 899 leaf calls / 0). Gate **PASS attempt 1** (`gate_b100_penult.log`) named the rest (13 of 69 dispatch), the other **56 were HELD with their measurement**, and the **RE-GATE (`gate_b101_penult_ship.log`) is PASS attempt 1**: **2 259 rows, 13 APPEARED / 0 DISAPPEARED / 0 pre-existing CHANGED, charge 45 240 597 -> 45 240 597 (+0), frame block total 37 884 706 with 0 differing sampled frames**, `[NativeMem]` **4 631 307 124 / 0 differing / 0 non-RAM**, `[NativePiece]` **207 324 801 0/0/0/0** with the YES line, `[NativeFifo]` unchanged, `[NativeCheck]` 0, no leak, no undispatched row, `--check-rows` 0 of 2 259, reconcile clean. Binary **`A305A6E7…`** (`logs_ap/exe_batch72.sha256`). The 13 rows dispatch **1 045 115** times; `port_progress.py` is unchanged (29.11 % / 40.34 %). **THE MECHANISM (the session's real find): a row runs only where the guest landed on a block boundary — this function's ONE caller (`0x8022D718: bl 0x8022DD1C`) is in the SAME chunk and the recompiled code CHAINS into it with a `goto`, so its entry pc is never dispatched; the pcs that DO dispatch are the call-RETURN addresses (`0x8022DE08` 258 935 and `0x8022FAB4` 258 935, the same number). An entry row's dispatch census therefore measures its CALLER.** **The appendable partial board is now EMPTY.**

> **§5c.46 AP-EU (previous): `gx_drawScreenQuad` GAINS 19 ROWS (2 237 enabled) AND THE BATCH TOOL THAT SILENTLY APPENDED 0 ROWS IS FIXED.** `price_fns.py` reads **119 of 119 pieces, 0 refusals** (its header's "23 refused" note was stale), but `port_emit_batch.py --write` printed `REFUSED to overwrite a hand-written body` + `appended 0 rows … (nothing new)` with **exit 0** — the file IS emitted (`THIS FILE IS EMITTED, NOT TYPED.`) but predates the tool's exact stamp string, and the guard tested that one string in the first 400 chars. The guard now accepts either stamp and scans to the first `#include`. 23 rows appended, **7 pre-existing bodies changed only by ADDING the AP-EO FP guards** (`fp_guard_audit.py` 0 MISSING over 2 241 rows; `reemit_row_check.py` 119 reproduce / 0 change). 900-frame filter: 19 of 23 dispatch; gate **PASS attempt 1** (`gate_b96_aeu_quadlog.log`): **19 APPEARED / 0 disappeared / 0 pre-existing changed, charge delta 0**, frame block total **37 884 706 with 0 differing**, `[NativeMem]` **4 301 665 580 / 0 differing**, `[NativePiece]` **205 280 673 0/0/0/0** with the YES line, `[NativeFifo]` unchanged, `[NativeCheck]` 0, no leak. The 4 no-dispatch rows were **HELD with their measurement** and the RE-GATE (`gate_b97_aeu_ship.log`) is PASS attempt 1 with **no undispatched row**. Binary **`9B644C6C…`** (`logs_ap/exe_batch70.sha256`). The 19 rows dispatch **729 708** times. **A second run of the same batch (same session) then took the rest of the small tail: `fn_80478204` + `fn_8023193C` + `fn_800B5994` -> 17 appended, 9 landed, 8 held, RE-GATE PASS (`gate_b99_tail2_ship.log`), 2 246 rows, charge -22 = one row RETURN credit (`0x80478314`), frame table bit-identical, those 9 dispatch 999 013 times.** The appendable tail is now **`fn_8022DD1C` alone (69 pieces)**; `port_progress.py` does not move for either batch (the functions already counted in "some piece").

> Previous brief: `git log --oneline -- docs/NEXT_SESSION_TRACK_B.md`. Read `DEEPSEEK_HARNESS_HANDOVER.md`
> §5c.46 **AP-ET** first (it supersedes AP-ES's "next session's cheap class" sentence and CORRECTS the
> class's size), then AP-ES (below it):

> **§5c.46 AP-ET (previous): THE LAZY-CR0 CLASS IS CLOSED — 0 MISSING, 448 OK, 4 PARTIAL (all four are helper folds) at 2 218 rows. The audit's own blind spot was fixed first, and a NEW leaf-CR instrument caught two of the batch's own writes as wrong before the gate could be told they were fine.** `cr0_audit.py` counted `cpu->cr =` only IN the row's body, so **11 already-fixed rows read MISSING** (AP-DT/AP-DU/AP-DV write through `tls_cr0_set`); the audit now walks the call closure (port bodies + `recomp/*.c` + `recomp/*.h` + `cpu/*.c`), sums over call OCCURRENCES, and reads **1 766 no-site / 403 OK / 46 MISSING / 3 PARTIAL (1 helper-only)**. All 46 are hand-written bodies, so re-emit was unavailable (`price_fns.py` reads **0 refusals, 52 of 52 pieces**, and `port_emit_batch.py` refuses a hand-written body) — the writes were placed from an **explicit plan** through the new `docs/apdz_tools/cr0_apply.py` (exact line anchors, refuses a file on any mismatch, before/after SHA-256 recorded), **4 plans + 1 corrective, 36 rows, 134 write statements**. **`TLS_NATIVE_LEAFREGS=1`** (new, `recomp/host_runner.c`) compares CR at every LEAF row's exit, which `[NativePiece]` never did (its register comparison is only called for `pc` rows) — and it **caught two of the batch's writes**: `0x80695AD0` (three BRANCHLESS `cmpwi` written conditionally, 1 417 of 27 115 calls, CR7 EQ vs LT) and `0x80072914` (a selector ladder that did not STOP at the match, 52 661 of 52 661), both corrected. The leaf measurement then reads **24 336 568 leaf calls over 1 572 rows, 0 disagreements on every row the batch touched**, and **59 908 disagreements confined to the 7 rows it did NOT reach** (`0x8005B5F8` 22 445, `0x80083614` 20 080, `0x800DC1DC` 8 915, `0x8006D680` 5 894, `0x8005B8F8` 1 472, `0x800B3F40` 715, `0x800E0D70` 387). Gate **PASS attempt 1** (`gate_b94_apet_ship.log`; `gate_b93_apet_cr0.log` is the pre-correction binary and also PASS) — **charge delta 0, 0 rows appeared/disappeared/changed, frame block total 37 884 706 with 0 differing sampled frames**, `[NativeMem]` 4 297 972 356 / 0 differing, `[NativePiece]` 204 550 965 0/0/0/0 with the YES line, `[NativeFifo]` unchanged, `[NativeCheck]` 0, no leak, no undispatched row, `--check-rows` 0 of 2 218. The 36 rows dispatch **9 304 740** times in the gate (min `0x80069060` 57, max `0x80695AD0` 1 151 063) — none held. Binary **`1F296CA9…`** (`logs_ap/exe_batch68.sha256`). **THE GATE CANNOT SEE THIS FIX** (its ambient CR matches — the leaf counter is the measurement, the gate is the attribution proof). **10 MISSING + 2 PARTIAL remain, each named with its sites and its measured disagreements.**

> **§5c.46 AP-ES: AP-ER's REFUTED BATCH IS FINISHED — 10 of its 18 rows are LANDED at 2 218 rows, the `abort()` counter that condemned `0x8005B734` is REFUTED (it is a CONSTANT: the ACCEPTED gate prints the same 20 `abort() called from LR=0x8022B834`, and so does a gate with all 18 rows HELD), and the real second defect is NAMED and FIXED: `0x80490EA0` rendered `cmplwi` and never wrote CR0 — 0 register disagreements in the accepted gate BY COINCIDENCE, 10 966 / 18 841 `first=cr` on the two runs that diverged (`Seq: Game` at 1 080 and 540). Gate PASS attempt 1 THREE TIMES at the unchanged references (`gate_b92_apes_ship2.log`; `gate_b91` is counter-identical, `gate_b90` the same state before the counter fix): 2 218 rows, `ledger_diff.py` 10 appeared / 0 disappeared / 0 pre-existing changed, charge **−4 398 = ONE row's RETURN credit** (`0x8009C828`), frame block total **37 884 706 with 0 differing sampled frames**, `[NativeMem]` **4 297 972 356 B / 0 differing**, `[NativePiece]` **204 550 965 calls 0/0/0/0** with the armed YES line, `[NativeCheck]` 0, no leak, no undispatched row, `--check-rows` 0 of 2 218. **8 rows held with their measurement** (`0x8005B734` unmeasured — its `ret:20` piece reads the callee frame the store comparison excludes — and 7 entry-piece rows at 0 call(s) in 3 520 frames). Every piece **28.86 % -> 29.11 %** (59.52 % -> 60.03 % without idle). **Two instrument defects fixed: `[NativeMem]`'s byte counters were `u32` and WRAPPED AT 4 GiB** (a run that compared 4.298 GB printed "3 005 060 byte(s) compared" — exactly the inert-arm reading), and a hold note that cited a measurement which does not exist. Binary **`A6956F14…`** (`logs_ap/exe_batch67.sha256`). **New instrument `docs/apdz_tools/cr0_audit.py` prices a NEW 60-row class (58 MISSING + 2 PARTIAL of 2 218: a body that renders a `cmp*`/record form and writes no `cpu->cr`) — none of them is in this batch; that is item 0 below.**


> **§5c.46 AP-ER: A CHEAP-COMPLETION BATCH WAS ATTEMPTED AND **REFUTED**, AND THE TWO BLIND SPOTS ARE NAMED** — 18 rows priced at **1.03 %** (five of them completing a function with ONE row each; all nine functions priced at **0 refusals** with the emitter's new `fsel`/`stfsu`-family entries) and **two of the rows break the guest while every per-call instrument reads clean**. Reverted; the shipped state is unchanged at **2 208 rows** (`5B3D90BF…`, gate `gate_b84_aq3_2208.log`). The named defect: **`0x8005B734`** (`talk_parseDialogue` piece 1, a `ret:20` + 4-yield row) makes the guest call **`abort()` 20 times** with `[NativeMem]` **0 differing**, `[NativePiece]` **0/0/0/0** and `[NativeCheck]` **0** — **the guest's own `abort()` is an instrument the `[NativeCheck]` counters do not cover**, and a 2 000-frame run with an abort counter bisected 5 rows in **3 runs of ~2.5 min**. The second defect is unidentified: with the other 17 enabled the gate moves **handover to 540** and the popup to a white-out (luma 196.98), and a **600-frame run with the CHARGE OFF is clean**, so that detector needs the gate's own charge switch. **The blind spot: the callee's own stack frame is EXCLUDED from the store comparison** (379 300 494 bytes skipped at that gate), which is exactly what a `ret:<off>` row depends on. **Next session's cheap bisect: charge ON, 600 frames, watch for `[TLS Frame N] Seq: Game` (absent = clean) — ~1 minute per candidate.**


> **§5c.46 AP-EQ (BATCHES 2 AND 3): THE PARTIAL BOARD IS WORKED — 2 208 rows, EVERY PIECE MIGRATED 24.39 % -> 28.86 % in one session (55.01 % -> 59.52 % without the idle loop), charge delta 0 at BOTH landings and the frame block total BIT-IDENTICAL each time.** Batch 2 (`atn_Model_loadNodeMatrices`, 1.328 %) needed a MECHANISM: nine hand-written bodies plus four pieces they cannot take, so the four were emitted BESIDE them into `port/native/fn_8009B9E8_b.c` by the new `docs/apdz_tools/append_pieces.py` (derived from the emitter's own output, the hand-written file byte-untouched) — all four dispatch, 3 271 977 calls, all `yield:` rows so charge **+0**. Batch 3 took seven functions that COMPLETE from appendable rows only (the new `docs/apdz_tools/partial_gap.py` splits a partial gap into **1 190 appendable / 219 held**), and needed **four table entries of one shape**: `fsel` (149 chunk sites), `stfsu`/`stfsux`, `lfsu`/`lfsux`/`lfdu`/`lfdux`, and `lwzux`/`lbzux`/`lhzux` (208/13/2) — every one the rA-update rule AP-DI already owned. 31 rows written, **17 dispatched, 14 held** (the ENTRY-PIECE pattern) before the landing gate. Binary **`5B3D90BF…`**. **The lesson: THE EMITTER'S TABLE IS ONLY AS TESTED AS THE INSTRUCTIONS THE QUEUE CONTAINS** — `fsel`, `lwzux` and `stfsux` each blocked a hot function by itself, unrendered for eleven sessions; and **price twice**, because the first version of the update arm was silently incomplete in two independent ways and the second `price_fns.py` run named both.

> **§5c.46 AP-EQ: THE CHEAP COMPLETIONS — the board `port_progress.py` was hiding is the gap between "some piece migrated" and "every piece migrated", and **38 rows bought 2.28 points of it**.** The new `docs/apdz_tools/partial_price.py` joins the planner's piece list, the manifest and the gate's dispatch census: **175 functions hold 15.95 % of sampled dispatches with 0 < rows < pieces**, and their top nine were **127 rows for 6.7 %** — against **1.6 %** for the ENTIRE rowless remainder (the 55.969 % headline is 51.510 % `SelectThread` + 2.839 % entry-unreachable `CXUncompressLZ`). **Eight of the nine were free**: their files still say "14 pieces are REFUSED ... AP-CT 4 says the manifest cannot express yet" while the REGION form now renders all 28 — AP-ED's shape on HOT functions. The one real gap was **`adde`**, absent from the table next to `addc` (127 chunk sites) / `subfze` (15) / `adde.` (6) / `subfe.` (4); the whole CA carry family is now one arm with the chunk's shapes. **41 rows written, 3 held** (0 dispatch in 3 520 frames), **2 187 enabled rows**. Gate **PASS attempt 1** at the unchanged references, `ledger_diff.py` **38 appeared / 0 disappeared / 0 pre-existing changed**, charge **−7 916** and ALL of it one row's RETURN credit (`0x8009C1C0 probe=228212 blocks=-7916`), **frame block total 37 884 706 -> 37 884 706 with 0 differing sampled frames**, `[NativeMem]` **3 862 371 694** bytes / 0 differing, `[NativePiece]` **192 264 221** calls **0/0/0/0**, `[NativeCheck]` 0, no leak, no undispatched row. **every piece migrated 24.39 % -> 26.67 %** (50.30 % -> 55.01 % without idle). Binary **`B9E91960…`**. **New tools: `partial_price.py` (the SOME/EVERY gap, ranked) and `reemit_row_check.py` (per-ROW equivalence, because `reemit_drift.py` is DIFF by construction when a batch ADDS pieces — 74 of 78 reproduce, the 4 that do not change a comment or add a no-op `goto label;`).**

> **§5c.46 AP-EP: THE FP-GUARD HAND-INSERT PASS — THE CLASS IS CLOSED: the 68 rows AP-EO could not re-emit
> are landed, 908 guard lines over 68 files with `git diff --numstat` reading 908 added / **0 removed**, and
> `fp_guard_audit.py` reads **0 MISSING**. Two mechanisms, because the 68 split by what the body renders: **49 bodies**
> render each chunk instruction as its own line carrying its disassembly text, so the guard is placed in front of the
> line whose `/* <mnemonic> … */` comment is that instruction (matched in program order, `0x`-vs-decimal normalised);
> **19 bodies are HAND-WRITTEN** — a `stfs` is a `mem_write32`, an `lfs` is a `mem_read32`, six `psq_st` are ONE loop,
> a `fcmpo` is a C comparison — so they are placed from an explicit `(site pc, line, checksum)` plan
> (`docs/apdz_tools/fp_guard_manual.json`) and the map is a **FOLD: 266 sites -> 158 guard lines**, because the helper only ORs
> `MSR[FP]` and one guard per program POSITION is the whole write. The audit's 13 PARTIAL rows ARE those folds — a
> shape, not an unfinished pass. Gate **PASS attempt 1**, `ledger_diff.py` **charge delta 0, 0 rows changed, frame total
> 37 884 706 -> 37 884 706 with 0 differing sampled frames**, armed 900-frame register check **ROWS 0 / 0 disagreeing**
> over the SAME 21 413 498 piece calls, binary **`339809B9…`**. **The gate cannot see this fix and is not its evidence**
> — the guest enables FP early, so no call in the timeline enters an FP row with it clear; the text counter is the
> measurement and the gate is the attribution proof. Two instrument defects fixed (`u32`-only body regex, region-wide
> site count) and one new trap: **a guard placed by matching text can land inside a brace-less `if`/`for` and silently
> make the statement unconditional** (`0x8023329C`), which is why the hand-written class is placed from lines, never
> from matches), then **AP-EO** (**THE FP-GUARD RE-EMIT: 94 bodies, 4 004 guard lines, and the gate's ENTIRE accounting
> BIT-IDENTICAL** — AP-EE had guarded only the FP LOADS AND STORES; the chunk guards **every** FP instruction,
> **353 209 sites over 70 mnemonics**, because `ppc_fp_available_inline` is an `MSR[FP]` WRITE. `fp_guard_audit.py`
> measured the class before anything was touched: **162 of 2 149 rows had FP sites and no guard**; **94 functions**
> qualified for a wholesale re-emit on a drift proof (today's emitter reproduces every non-guard line), **68 are
> HELD** (hand-written bodies, or a one-row file the emitter would now fill with sibling functions). Gate **PASS
> attempt 1**, charge delta **0**, 0 rows changed, **0 differing sampled frames**, binary **`E23CF0FF…`**), then
> **AP-EN** (**THE AP-EK CULPRIT ROW IS LANDED, AND THE DEFECT WAS THE PROBE'S RETURN-SHAPE CREDIT** —
> one condition, `s.pc == TLS_ORACLE_LR`, on the same-chunk RETURN credit, which was armed by the row's SHAPE
> (`lr_slot >= 0`) instead of by the call having actually RETURNED: `0x8004CEBC` took **25 848** −1-block credits
> where only **1 230** were owed. **2 149 rows**, gate **PASS attempt 1 twice** at the unchanged references, and the
> row now costs **0 pre-existing rows changed and 0 differing sampled frames**. **AND THE BRIEF'S OWN
> "loop-across-a-piece-cut" PLANNER RULE WAS REFUTED BY MEASUREMENT BEFORE IT WAS BUILT — 96 enabled rows have
> exactly that shape, 95 of them accepted before this session** (`fn_8004CF3C`'s tail row `0x8004D09C` is the twin: accepted, −3 136 blocks, `cut_audit.py`)
> **— do not implement it**), then **AP-EM** (**THE SELF-RECURSIVE REGION ROW IS LANDED AND THE DEFECT WAS THE PROBE'S OWN STOP RULE —
> AP-CS's "stop at the dispatch lr" fired on a NESTED return, because the row's `entry_lr` (`0x800D4530`) is a label
> INSIDE its own region; one condition, `s.gpr[1] >= s_probe.sp_entry`, turned 122-of-176 `r1` disagreements into
> ZERO. 2 148 rows, gate PASS attempt 1 at the unchanged references, charge +25 482 = the row's own ledger line with
> ZERO pre-existing rows changed, frame total 37 884 596 with 0 differing sampled frames. The brief's "planner rule or
> body rule" was a false dichotomy — the INSTRUMENT was the defect**), then **AP-EL** (**THE AP-EK SLICE IS BISECTED
> AND 39 OF ITS 47 ROWS ARE LANDED — the culprit is ONE row, `0x8004CEBC`, the tail piece of `fn_8004CD5C`
> (133 400 dispatches, 0.032 %), and it reproduces the content frame move ALONE with every per-row instrument clean;
> the `−19` is not spread but confined to ONE sampled frame (f2790), and over nine builds the frame total at that frame
> is a PERFECT predictor of the content hash (321 019 ⇒ `54CB46BD…`, 321 000 ⇒ `65517FCF…`); `GXInitLightObj` —
> AP-EK's prime suspect — is INNOCENT**), then **AP-EK**
> (the failure this session reproduced to the digit: 3/3 identical, popup byte-identical, content `65517FCF…`,
> 177 607 738 piece calls, 0/0/0/0, and the `−19`), then **AP-EJ** (**THE `blr` FAMILY WAS NOT A SYMBOL CLAMP**;
> the tail piece carries the traffic — AP-EL found the same shape in its culprit: 133 400 tail vs 6 008 entry;
> `coverage.tsv` is a FUNCTION-ENTRY census and cannot see continuation pcs), then **AP-EI** (`ps_neg`; the
> chunk's `*_bits` helpers are bit-level FPU models, not casts; and a 900-frame non-dispatch of 0 against
> 862 812 in the gate), then **AP-EE** (the `bc` decode; and **`ppc_fp_available_inline` is an `MSR[FP]` WRITE**,
> not a test — the FP-guard re-emit is still open). **What they learned that must not be re-learned:**
> (a) **"every instrument clean" is not "attribution-neutral"** — AP-EK's 47 rows had 0 wrong pc/lr/drain/register
> file, 0 differing bytes and 0 FIFO differences and still moved a reference frame; (b) **THE FRAME BLOCK TOTAL
> IS A STRONG BUT NOT A SUFFICIENT PREDICTOR** — AP-EL measured it predicting the content hash on nine builds,
> per sampled frame, and **AP-EN measured the counter-example: 4 of 118 sampled frames moved (+110 blocks, total
> 37 884 596 -> 37 884 706) with BOTH reference frames unmoved and the gate PASSING twice.** A moved table must be
> reported and explained, but it is a proxy for the reference frames, not the verdict; and a table that reads
> EXACTLY 321 000 at every frame means **no charge was armed at all**; (c) **NEVER BISECT WITH A HAND-ROLLED REPLICA OF THE GATE** (AP-EK's gave a third
> picture) — AP-EL's `tools/gate_once.ps1` runs the gate script verbatim and stops after attempt 1, which on a
> quiet host is the gate (3/3);
> (d) **a SHARE ranks a function, the LOOP is the share, and the LAST piece is usually the traffic**; (e) **a 900-frame
> non-dispatch over-counts holds ~5× and can invert completely**; (f) **a row can dispatch a hundred thousand times
> and never take the branch it was built for**; (g) **the refusal may be in the hazard tracker, the planner, the
> symbol table — or the CHECKER** (AP-EL: `--check-rows` refused a `selfdc` row the emitter produced and the gate
> then measured clean at 46 756 calls); (h) **a "guard" in the chunk may be a REGISTER WRITE**; (i) **a refusal named
> after a value is usually a DECODE**; (j) **a C cast is not the chunk's conversion when the chunk models the FPU**;
> (k) **a manifest comment is not a row**; (l) **a debug print's own condition can lie**; (m) **`tools/native_check.ps1`
> does NOT arm `TLS_NATIVE_REGS`** — pass `-ExtraEnv "TLS_NATIVE_REGS=1"`; (n) **a handover's claim about a tool's
> precondition can be false** (AP-EL: the two manifest copies disagreed even though AP-EK said they were identical);
> (o) **AN INSTRUMENT'S OWN STOP RULE CAN BE THE DEFECT** — AP-EM: the oracle stopped at the dispatch lr on a
> NESTED return, so the row and its body were both right and the probe was wrong; (p) **A ROW'S SHAPE IS NOT A
> PER-CALL FACT** — AP-EN: a credit armed by "this row can return" was taken on calls that did not return, so the
> discriminator must be a value from the run (`s.pc == TLS_ORACLE_LR`), the same move as AP-EM's `sp_entry`;
> (q) **A BARE `tools/invariant.ps1` INVOCATION ARMS NOTHING** — it does not set the five `TLS_NATIVE_*` vars, and the
> unarmed run is a DIFFERENT TIMELINE that fails 3/3 identical and plausibly (AP-EN: popup `382D7157…` at **luma
> 89.72** against 89.89, content luma 116.35, every frame exactly 321 000, no accounting line in the log at all);
> (r) **PRICE A PLANNER RULE BEFORE YOU WRITE IT** — `docs/apdz_tools/cut_audit.py` refused AP-EL's proposed rule in
> minutes; the rule would have cost 95 already-accepted rows (96 with the row AP-EN landed); (s) **A FIX AT THE
> FOUR PLACES A DEFECT WAS SEEN IS NOT THE MECHANISM'S SCOPE** — AP-EE guarded the FP loads/stores it had caught
> disagreeing, while the chunk guards 70 mnemonics at 353 209 sites; (t) **A BODIES-ONLY RE-EMIT CAN CHANGE THE ROW
> SET** — `port_emit_batch.py` counted only ENABLED lines as "known", so a HELD pc looked new and would be appended
> as an enabled copy (measured: 59 rows appended on the AP-EO re-emit, none of them held; the regex now accepts a
> leading `#`). Always `git diff` the manifest after a re-emit; (u) **A LATENT THE GATE CANNOT SEE IS THE ONE TO
> MEASURE WITH A COUNTER, NOT A PICTURE** — 190 M calls at 0 register disagreements, and the FP-guard class was
> 162 rows.
> (y) **THE SOME/EVERY GAP IS THE CHEAPEST ROW ON THE BOARD, AND NOTHING RANKED IT** — AP-EQ: 175 functions with
> 0 < rows < pieces held **15.95 %** of sampled dispatches, and 38 rows bought **2.28 points**; a progress report that
> prints both numbers without the set between them hides the work. (z) **`reemit_drift.py` ANSWERS THE WRONG QUESTION
> FOR A COMPLETION** — whole-file equivalence is DIFF by construction when a batch ADDS pieces; ask per-ROW
> equivalence (`docs/apdz_tools/reemit_row_check.py`), and 4 of 78 "DIFF" rows turned out to be a comment and a no-op
> `goto label;`. (aa) **ONE TABLE ENTRY CAN BE A WHOLE HOT FUNCTION'S BLOCKER** — `adde` alone held `gx_beginQuadBatch`
> (0.995 %) off the board, next to `addc` (127 sites) unrendered for eleven sessions. (bb) **A BODY'S HEADER COMMENT IS
> NOT THE EMITTER'S CAPABILITY** — seven of the eight AP-EQ files claimed their missing pieces were refused "because
> the manifest cannot express the exit form"; they were refused when they were CUT, and the REGION form arrived later.
> Re-price a "refused" note.
> (cc) **THE EMITTER'S TABLE IS ONLY AS TESTED AS THE INSTRUCTIONS THE QUEUE CONTAINS** — AP-EQ batches 2-3:
> `fsel` (149 chunk sites), `lwzux` (208) and `stfsux` (13) sat unrendered for eleven sessions and each blocked a hot
> function BY ITSELF, which is AP-DM's `subfc`/`subfe` lesson again: a table's completeness cannot be read off the
> rows that exist, only priced from the functions that do not. **PRICE TWICE** — the first version of the update arm
> was silently incomplete in two independent ways (the outer store arm did not name `stfsu`/`stfsux`, and the indexed
> branch matched only the float form, so an integer `lwzux` reported its operands as a mnemonic: `"r4, r8, r0"`), and
> only the second `price_fns.py` run named both.
>
> (dd) **A BATCH CAN BE INSTRUMENT-CLEAN AND STILL ABORT THE GUEST** — AP-ER: 0 differing bytes, 0 wrong registers,
> 0 `[NativeCheck]` lines, **20 `abort()` calls** and a white-out popup; the per-call counters compare the body to the
> ORACLE, and the abort happens in code neither of them is watching. (ee) **THE FRAME A `ret:<off>` PIECE READS IS NOT
> COMPARED** — a callee's own stack-frame stores are skipped by design (379 MB at the b84 gate), so a `ret:` row's
> correctness rests on frame slots nothing checks. (ff) **BISECT WITH THE GUEST'S OWN SIGNAL WHEN THE INSTRUMENTS ARE
> SILENT** — the `abort()` counter (2 000 frames, ~2.5 min) and the `Seq:` handover (600 frames, ~1 min, **CHARGE
> ON**; charge off is clean on the same rows) are cheaper than a gate and decisive.
> (v) **A GUARD PLACED BY MATCHING TEXT CAN LAND INSIDE A BRACE-LESS `if`/`for` AND SILENTLY MAKE THE STATEMENT
> UNCONDITIONAL** — AP-EP: `0x8023329C` writes `if (r6arg != 0u)` then `f0 = tls_fmuls(f0, f2);` with NO braces, so
> a guard inserted in front of that statement makes it run on both arms. A hand-written body must be placed from an
> explicit `(site pc, line, checksum)` plan, never from a pattern match. (w) **GUARD LINES < FP SITES IS A SHAPE,
> NOT AN UNFINISHED PASS** — AP-EP: six `psq_st` fold into ONE loop position, and because `ppc_fp_available_inline`
> only ORs `MSR[FP]`, one guard per program POSITION is the whole write, so 266 sites took 158 lines and the audit's
> 13 PARTIAL rows ARE those folds; **do not top up a folded row to one line per site**. (x) **THE GATE CANNOT SEE A
> LATENT THE TIMELINE NEVER ENTERS** — AP-EP's 908 lines left every counter, every ledger line and every sampled
> frame bit-identical (0 register disagreements before and after), so a green gate is the ATTRIBUTION proof and the
> text counter is the measurement.

You are **Track B** (native PC port) for *Project The Maybe(Not) Last Story*. Workspace
`G:\Program\Project The Maybe(Not) Last Story`, branch `track-b`. The destination is a native x86-64 build
from decompiled C, not a faster static-recompilation runner.

## The one-sentence state

**The accepted state is 2 259 rows — gate PASS attempt 1 (`logs_ap/gate_b101_penult_ship.log`, the shipped binary,
and AP-EW's two gates `gate_b102_unprov_all.log` (2 372 enabled: all 113 `UNPROVEN` installed) and
`gate_b103_held_retest.log` (2 465 enabled: 206 dispatch holds installed) both PASS attempt 1 with the ledger
BIT-IDENTICAL, after which the tree restored to this very binary by hash;
`gate_b100_penult.log` is the same batch before its 56 holds, `gate_b99_tail2_ship.log` the 2 246-row AP-EU state,
`gate_b95_apet_cr0class.log` the 2 218-row AP-ET state, and every one carries the same references) at popup
`A81F3E35…`, content `54CB46BD…`, handover 1 680, save 1 348 992 / 29 344 B — with `[NativeCharge]` 45 240 597 =
`[NativeLedger]` (220 301 745 calls), 4 631 307 124 bytes compared / 0 differing / 0 non-RAM, no `[NativeLeak]` line,
the register file compared on every one of the 207 324 801 piece calls with 0 disagreements, `[NativeCheck]` 0 of
every kind, 2 259 pcs probed for 2 259 rows, `[NativeFifo]` 395 329 830 pipe stores deferred / 27 655 053 streams over
1 259 363 038 bytes / 0 differing / 0 length skew, and the frame block total is **37 884 706 with 0 of 118 sampled
frames differing**. AP-EV **finished the appendable partial board**: `fn_8022DD1C` emitted to 82/82 pieces (69 rows
appended, 13 landed, 56 held), which exposed an **emitter defect** — the NON-updating indexed `psq` forms
(`psq_lx`/`psq_stx`, 180+176 sites) were written with an `rA = EA` update the chunk does not perform, caught by the
armed filter as `0x8022F9D4 … first=gpr1` on 1 call and fixed with one expression (`306 -> 0` wrong lines) — and the
rule that explains every entry-piece hold: **a row dispatches only where the guest landed on a block boundary, and an
unmigrated predecessor CHAINS in-block (`goto label_…`), so its entry pc is never dispatched at all**. The pcs that do
dispatch here are the call-RETURN addresses (`0x8022DE08` 258 935 and `0x8022FAB4` 258 935, the same number), which is
why 56 of the 69 rows were held and why "0 call(s) in a 3 520-frame gate" is **two** diagnoses: content-never-takes-it,
or **predecessor-never-breaks-the-chain**. **Every landing moved the ledger by 0 and left the frame table
bit-identical** — a `yield:` row charges nothing and a hold changes nothing — so **every piece migrated 29.11 % /
60.03 % without the guest idle loop, some piece 40.34 % / 83.20 %** is unchanged by AP-EU/AP-EV: both functions
already counted in "some piece", and **the entire remaining partial board (335 commented rows: 113 `UNPROVEN` +
210 HELD) is a content / predecessor question, not a table one.**

**AP-EZ changed no runner byte** (`tls_runner.exe` is still `A305A6E7…`, the manifest is untouched,
`--check-rows` 0 of 2 259) and it is the session that turned Phase 1 item (c) from a price into a
work list: the **platform layer is landed** (36 symbols, 91 vectors run and passed against MEM1 mapped
at its guest address, 990/990 still compiling) and the link reads **`191 = 188 CALLED + 2 boot
parameters + WinMain`** with the identity **`228 = RESOLVED 37 + still-missing 191`, NEWLY undefined 0**.
Two of the brief's own prices were **wrong** and are corrected here: `__OSErrorTable` is **DATA**, and
**184 of the remaining 188 CODE symbols have their PowerPC body on disk** in a compiled unit's `asm`
block, so item (c) is **transliteration, not decompilation**. The model, the refusals and the six traps
are in `docs/PHASE1_PLATFORM_MODEL.md`; the one command is `python tools/port_platform.py`.

**AP-FA changed no runner byte either** (`tls_runner.exe` is still `A305A6E7…`, the manifest is
untouched, `--check-rows` 0 of 2 259) and it turned the code layer from a price into a work list
with a head: the **three decisions are made and written down** (`docs/PHASE1_CODE_LAYER.md` —
`frsqrte` reuses the project's estimate model, the SDA pair is derived, the prototypes are one
censused table) and the **first five transliterations are landed and proven** — `PSMTXMultVec`,
`PSVECMag`, `PSVECDotProduct`, `PSMTXQuat`, `PSVECSquareMag`, **0.654 %** of measured runtime,
**2 048 cases compared against cpu.c's own instruction models with 0 differing**, plus a tracked
**48-vector** test. The identity moved from `228 = 39 + 189` to **`228 = RESOLVED 44 +
still-missing 184`**, and the link's `CALLED` split is **`183 = A 179 + B 1 + C 2 + D 1`** with **0
reference-only DATA**. It also **introduced 3 DATA symbols and supplied them itself**
(`lbl_80888550/78/7C` — the `.sdata2` constants the vector bodies read), which is what the second
link's `NEWLY undefined` line is for, and it fixed a **fixed-point trap in the data layer** that
would have silently unplaced `WaitingQueue_807D1030` on a re-run.

## State you inherit (verify, do not trust)

| item | value |
|---|---|
| runner | **2 259** enabled manifest rows (**335** commented: **113** `UNPROVEN (AP-DO)`, **210** carrying a `HELD` note — **+56** of those from the AP-EV no-dispatch hold, every one with its measurement AND its mechanism inline), `port_split_bl.py --check-rows` clean **0 of 2 259**, binary **`A305A6E731EE612E204EC48E9D67F31D88AA8E9A393D3F23E28CFA97C63648B6`** (`logs_ap/exe_batch72.sha256`), **537** `port/native/fn_*.c` body files (one function spans TWO: `fn_8009B9E8.c` + `fn_8009B9E8_b.c`; the previous brief's "550/553 body files" was not a count of those files), 1 009 objects (linked), 138.60 MB, plus the shared header `recomp/tls_native_cr.h` (the compare shape for hand-written bodies) |
| gate | **PASS attempt 1**, `logs_ap/gate_b101_penult_ship.log` (AP-EV, the shipped binary — `fn_8022DD1C` landed 13 rows with 56 held, charge 0; `gate_b100_penult.log` = the same batch before the holds, 2 315 enabled, also PASS attempt 1; `gate_b99_tail2_ship.log` (AP-EU part 2 — `fn_80478204`/`fn_8023193C`/`fn_800B5994` rows landed, charge -22; `gate_b97_aeu_ship.log` = AP-EU part 1, the `gx_drawScreenQuad` rows, after `gate_b96_aeu_quadlog.log` landed them and the 4 no-dispatch rows were held; `gate_b95_apet_cr0class.log` = AP-ET, the class CLOSED, `gate_b94_apet_ship.log` is the pass before it, `gate_b93_apet_cr0.log` the pre-correction binary, both also PASS; `gate_b92_apes_ship2.log` = AP-ES, counter-identical to b93/b94; `gate_b91_apes_ship.log` is counter-identical to b92, `gate_b90_apes_cr0.log` is the same state before the byte-counter fix; `gate_b84_aq3_2208.log` = AP-EQ batches 2-3, `gate_b82_aq2_node.log` = batch 2 at 2 191, `gate_b81_aq_2187.log` = AP-EQ batch 1, `gate_b79_apep_fpinsert.log` = AP-EP, `gate_b78` = AP-EO — all carry the same references) — handover 1 680, popup **`A81F3E35…`** (luma 89.89, bright>250 0.0185), content **`54CB46BD…`** (luma 38.20, 0.00 %), save 1 348 992 / 29 344 B, reached Game |
| gate log NOT to trust | **`logs_ap/gate_b63_apel_full47.log`** is the 47-row AP-EK state (content `65517FCF…`, total 37 884 577) and the bisect's nine logs (`gate_b64`…`gate_b71`) each describe a SUPERSEDED subset — none of them describes the shipped binary. `logs_ap/gate_b61_piece.log` (AP-EK's own failed gate) and `logs_ap/bisect_all_on.log` (a hand-rolled replica) are historical, and **_`gate_b72_apel_land39.log` describes the 2 147-row AP-EL state and `gate_b73_apem_d4280.log` the 2 148-row AP-EM state — both superseded by AP-EN's 2 149 (whose accounting AP-EO kept bit-identical)_**. **`gate_b76_UNCHARGED_notagate.log` is NOT A GATE AT ALL**: it is the 3/3-identical run with no `TLS_NATIVE_*` armed (popup `382D7157…` luma 89.72, content luma 116.35, every frame exactly 321 000) — the trap, kept as evidence. **`logs_ap/gate_b85_aq4_cheap.log`, `gate_b87_bisect5.log`, `gate_b88_aq4_2208.log` and `gate_b89_apes_2218.log` describe the AP-ER/AP-ES bisect states — b89 is the same 2 218-row set BEFORE the `0x80490EA0` CR0 fix (2 of its 3 attempts FAILED: popup `AB1A29D5…`, and `Seq: Game` at 1 080) and b85/b87/b88 are superseded** |
| counters | `[NativeCharge]` **45 240 597** = `[NativeLedger]` (220 301 745 probes, 2 259 pcs), `[NativeMem]` **4 631 307 124** bytes compared / **0 differing** / 3 011 040 598 bytes skipped as the callee's own frame / **0 non-RAM calls**, `[NativePiece]` **207 324 801** calls, **0/0/0/0**, `[NativeSelftest]` PASS, `[NativeCheck]` 0, no `[NativeLeak]` line. **The byte counters are `u64` as of AP-ES — a `u32` "bytes compared" wrapped at 4 GiB and printed 3 005 060, which reads exactly like an inert arm** |
| `[NativeFifo]` | **395 329 830** write-gather-pipe store(s) deferred, **27 655 053** stream(s) compared over **1 259 363 038** byte(s), **0 differing**, **0 length skew**; **435 055 818** capture(s) taken. **A run whose `stream(s) compared` is 0 has proved the arm INERT, not that the form works** |
| charge | **45 240 597** (b101 = b99 to the digit). The AP-EV landing (13 `fn_8022DD1C` rows) moved it by **0** and changed no pre-existing row: `ledger_diff.py logs_ap/gate_b99_tail2_ship.log.a1 logs_ap/gate_b101_penult_ship.log.a1 --frames` prints `charge delta +0 ; per-row delta +0 ; CONSISTENT`, `13 APPEARED, 0 DISAPPEARED, 0 pre-existing CHANGED`, `block total 37 884 706 -> 37 884 706 (+0)`, `frames whose block count differs: 0` (the 13 are all `yield:`/0-block rows). **The AP-EU landing (19 `gx_drawScreenQuad` rows) also moved it by 0** — every new row is a `yield:`/0-block row: `ledger_diff.py` reads `+0 / CONSISTENT`, **19 appeared, 0 disappeared, 0 pre-existing changed**, frame table bit-identical. AP-ET landed **0** as well and changed **0 rows** — `ledger_diff.py logs_ap/gate_b92_apes_ship2.log.a1 logs_ap/gate_b94_apet_ship.log.a1 --frames` prints `charge delta +0 ; per-row delta +0 ; CONSISTENT`, `0 APPEARED, 0 DISAPPEARED, 0 pre-existing CHANGED`, `block total 37 884 706 -> 37 884 706 (+0)`, `frames whose block count differs: 0`. That is AP-EP's shape: **a CR write is a guest-register fix that the timeline does not (currently) consume, so the gate is the attribution proof and the LEAF-CR counter is the measurement.** AP-ES's landing was **−4 398** (ONE row's RETURN credit, `0x8009C828 probe=445144 blocks=-4398`), AP-EQ batch 1's **−7 916** (`0x8009C1C0`) |
| `[NativeInline]` | 2 488 470 in-block calls, 7 015 810 dispatches absorbed, **155 503** suspended without writing lr, **15 088** LEFT their chunk, **266 535** stack words repaired (b84; the AP-EO state was 2 344 373 / 6 871 713 / 15 911 / 10 583 / 122 438, so the AP-EQ rows moved it) |
| register check | **piece path: 0 rows / 0 disagreeing calls** (`logs_ap/perf/regs_apet4.log` and `leafcr_apet8.log`, 900 frames, 23 518 332 piece calls, charge off; the gate's own line is **0 wrong register file over 204 550 965 calls**). `TLS_NATIVE_REGS=1` is in the gate env; the summary prints `register file compared on every call: YES (TLS_NATIVE_REGS=1) - 0 disagreements is a measurement, not an unarmed run`. **`tools/native_check.ps1` does NOT arm it — pass `-ExtraEnv "TLS_NATIVE_REGS=1"`**. **THE PIECE PATH IS NOT THE WHOLE MANIFEST**: the comparison lives in `tls_native_verify_piece`, which the chassis ONLY calls for `pc` rows — a leaf row's registers (CR included) are compared NOWHERE. **`TLS_NATIVE_LEAFREGS=1` (new in AP-ET, with `TLS_NATIVE_CHECK=1`) closes the CR half of that gap**: `pwsh -NoProfile -File tools/native_regs.ps1 -Tag leafcr_next -Frames 900 -ExtraEnv "TLS_NATIVE_LEAFREGS=1"` prints `[NativeLeafCR] CR compared on every leaf-return call: YES …` plus one line per disagreeing row. AP-ET's final reading (`logs_ap/perf/leafcr_apet8.log`): **24 336 568 leaf calls over 1 572 rows, 0 disagreements on 0 rows** (and the piece path 23 518 332 calls 0/0/0/0) |
| pixel A/B | `tools/ppm_diff.py a.ppm b.ppm [--crop x0,y0,x1,y1]`; `docs/apdz_tools/ppm_stats.py <ppm>` prints the gate's own luma/bright statistics |
| **Phase 1 (AP-FF)** | **`python tools/port_platform.py`**: `platform layer: 5/5 unit(s) compile` · **`code layer: 11/11 unit(s) compile`** · **`91 passed, 0 failed`** · **`49 passed, 0 failed`** (boot harness) · **`167 passed, 0 failed`** (code layer: 18 symbols/addresses, 48 emitted fixtures, the 45-case dispatch test, 3 mutex checks, 18 string-hash/bone-lookup checks and 5 cocoon-trio checks) · `link: 173 distinct` (`CALLED 172 = A 168 + B 1 + C 2 + D 1`, `REFERENCE-ONLY (DATA) 0`, `absent 1`) · **`228 = RESOLVED 55 + still-missing 173`**, `NEWLY undefined: 0`. Proofs: **`port_code_check.py`** (`2048 ; differing: 0`), **`port_code_proto.py`** (18 = 18 + 0; 15 call sites = 11 + 4 refused; **0 incompatibles**), **`port_image.py`**, **`port_chain.py <symbol>`** (price a closure from the `asm` bodies and print what it cannot price), **`port_retail.py <addr> <bytes>`** (the retail instruction stream with call targets named - the SECOND READING as one command), **`port_code_price.py`** (the ranked 173), **`port_boot_order.py`** (`152 READY / 16 BLOCKED`). Models: `docs/PHASE1_CODE_LAYER.md` (§11 AP-FD, §12 AP-FE, §13 AP-FF) and `docs/PHASE1_PLATFORM_MODEL.md` |
| **data layer (AP-FD)** | `python tools/port_defsym.py --from build/link_undefined.txt --from build/link_undefined_platform.txt --out build/guest_data.ld --rsp build/defsym_args.rsp --map build/symbols.map` → **`census 590 = placed 363 + CODE 224 + unresolved 3`**, **354 from the name (342 `lbl_*` + 12 `<name>_<ADDR>`) + 9 from the map**, **12 suffix cross-checks: 12 agree / 0 conflict**, all 363 in MEM1. `--from` is repeatable because the data layer has two sources, and the tool reads its OWN previous script as a fourth source: **the data layer is a fixed point**. AP-FD's new symbol is **`lbl_807785D8`** — the field-context vtable whose ADDRESS `field_initContext` stores; **the code layer introduced it and the data layer places it by name**, and the first link printed it as its own `NEWLY undefined (1)` line. The 3 unresolved are `WinMain`, `_stack_addr`, `_stack_end` — boot parameters, named not invented (`tools/port_image.py` derives the last two). **`__OSErrorTable` is DATA at 0x807CB2B0 (17 x 4 B), not CODE** |
| **link (AP-FD)** | `gcc -o build/link_probe_platform.exe @build/platform_link_objs.rsp @build/defsym_args.rsp @build/image_defsym.rsp` → **176 distinct = 175 CALLED + 0 DATA + `WinMain`**, i.e. **`228 = RESOLVED 52 + still-missing 176`** — and since the pre-code-layer count was 189, that is **`189 = 13 implemented + 176 still-missing`** (the 13 are the five AP-FA vector/matrix bodies, the seven AP-FB integer/pointer leaves and AP-FD's `town_updateInteractionPoints`). `field_initContext` is a 14th body the census never contained — **introduced and supplied by the layer**, which is why `port_code_proto.py` reads 14 and the identity reads 13. `_stack_addr`/`_stack_end` are DERIVED (`tools/port_image.py`); `_db_stack_addr`/`__ArenaLo`/`__ArenaHi` come from the same derivation. The remaining 175 split by **provenance**: **A 171** asm body in `src/` from a COMPILED unit (`port/generated/asm_inventory.tsv`) — **transliteration**; **B 1** C body in an excluded unit (`fn_8068B29C`); **C 2** asm body in an excluded unit (`fn_80686B90`, `fn_8068B1A4`); **D 1** no body anywhere (`fn_805EBFD0`) |
| held rows | **AP-EW RE-MEASURED THE WHOLE CLASS (335 commented rows, all 0 dispatch on the current tree, ledger bit-identical, binary restored by hash).** `hold_cause.py` screens them as CONTENT 185 / CONTINUATION 80 / PREDECESSOR 17 / SUBSUMED 53 — **but its own control flags 362 of the 2 259 ENABLED rows, so the buckets are hints, not causes** (`--set enabled`). **222 held/other** of 335 commented (113 are `UNPROVEN (AP-DO)`): **+56 from AP-EV** (`0x8022DD1C`, `0x8022DE70`, `0x8022E0CC`, `0x8022E0DC`, `0x8022E12C`, `0x8022E13C`, `0x8022E18C`, `0x8022E19C`, `0x8022E264`, `0x8022E274`, `0x8022E2C4`, `0x8022E2D4`, `0x8022E324`, `0x8022E334`, `0x8022E590`, `0x8022E5AC`, `0x8022E674`, `0x8022E6BC`, `0x8022E730`, `0x8022E740`, `0x8022E790`, `0x8022E7A0`, `0x8022E7F0`, `0x8022E800`, `0x8022E844`, `0x8022E860`, `0x8022E870`, `0x8022E950`, `0x8022E960`, `0x8022E9B0`, `0x8022E9C0`, `0x8022EA10`, `0x8022EA20`, `0x8022EAE4`, `0x8022EB08`, `0x8022EB2C`, `0x8022EB98`, `0x8022EBA8`, `0x8022EC58`, `0x8022EC68`, `0x8022ECB8`, `0x8022ECC8`, `0x8022ED18`, `0x8022ED28`, `0x8022ED84`, `0x8022EE40`, `0x8022EE64`, `0x8022EE88`, `0x8022EEF4`, `0x8022EF04`, `0x8022F168`, `0x8022F18C`, `0x8022F1B0`, `0x8022F690`, `0x8022F6E4`, `0x8022F6F4`), each **0 call(s) in a 3 520-frame gate** and each carrying the AP-EV mechanism sentence (the pc is only reached by in-chunk chaining from an unmigrated predecessor). Carried: 123 before AP-EQ's batches, +3 (AP-EQ batch 1's `0x8009BD28/B34/B54`), +14 (batch 3's entry-piece holds: `0x8009F4AC`, `0x800955B0`, `0x800955FC`, `0x8009564C`, `0x8009569C`, `0x800956E4`, `0x8008E818`, `0x8008EE20`, `0x8008EE34`, `0x80236938`, `0x80236AA0`, `0x80236AE8`, `0x80236B30`, `0x800B5528`), +7 (AP-ES's entry-piece holds: `0x800BEDA8`, `0x80396298`, `0x8046FBB0`, `0x8009C688`, `0x8009C6F8`, `0x800A0610`, `0x800C24E4` — **0 call(s) in 3 520 frames**) — each held with its measurement inline in both copies. **AP-ET added none** (every row it touched dispatches; the 36 dispatch **9 304 740** times in the gate, min `0x80069060` 57, max `0x80695AD0` 1 151 063) |
| latent (named) | **THE FP-GUARD CLASS IS CLOSED AS OF AP-EP** (162 rows, `fp_guard_audit.py` 0 MISSING, the 13 PARTIAL are the hand-written FOLD rows — do not re-open, do not "top up"). **THE LAZY-CR0 CLASS IS CLOSED AS OF AP-ET: 46 of its 46 MISSING rows landed, and the audit reads 1 766 no-site / 448 OK / 0 MISSING / 4 PARTIAL (all four helper folds) / 0 unusable.** `python docs/apdz_tools/cr0_audit.py` now walks the **call closure** (port bodies + `recomp/*.c` + `recomp/*.h` + `cpu/*.c`) and sums over call OCCURRENCES, because its first form counted only in-body `cpu->cr =` writes and priced **11 already-fixed rows** (AP-DT/AP-DU/AP-DV write through `tls_cr0_set`) as MISSING. It reads **1 766 rows with no CR0-writing instruction in their piece, 448 OK, 0 MISSING, 4 PARTIAL (all four helper folds), 0 unusable**, and both instruments read zero: `[NativeLeafCR]` 24 336 568 leaf calls / 0 disagreements, and the piece path 23 518 332 calls 0/0/0/0. The class's shape: a body that renders a `cmp*`/record form and writes no `cpu->cr`; `0x80490EA0` was one and its missing `cmplwi` CR0 write is what derailed two gate runs (0 disagreements by COINCIDENCE in the accepted gate, 10 966 / 18 841 `first=cr` on the diverged ones) |
| unproven (113) | still commented `UNPROVEN (AP-DO)`; AP-DY proved run length is not the lever. They need **targeted input or a save-state** |
| indirect (measured) | 7 281 900 indirect calls over 1 723 (site,target) pairs; migrated share **84.8 %**. **The census TOTAL does not shrink when a `dyn` row lands** — it is an lr-change instrument |
| dispatch-weighted progress | `python tools/port_progress.py --coverage`: **every piece 29.11 %** (**60.03 %** without `SelectThread`, the idle loop at 51.5 %); **some piece 40.34 %** (**83.20 %** without idle). Unchanged by AP-EU/AP-EV (both functions already counted in "some piece"). The 11.2-point difference is what `docs/apdz_tools/partial_price.py` ranks |
| what is left, priced | **THE WHOLE PARTIAL SURFACE IS NOW MEASURED, NOT GUESSED (AP-EW): 335 commented rows, 0 of 319 installable ones dispatch, ledger bit-identical.** So the price of the remaining 11.23 % is CONTENT (input/save-state), not batches, hold re-tests, or predecessor hunts — and `hold_cause.py`'s buckets are hints (its control flags 362 enabled rows that all dispatch). **The APPENDABLE partial board is EMPTY as of AP-EV.** `python docs/apdz_tools/partial_gap.py` lists `fn_8022DD1C` at 0 appendable / 0 held and every other remaining partial function as a HELD-piece/content question (`appendable=0` on all 165). `partial_price.py 25` still ranks the top five (`gx_beginQuadBatch` 0.995 %, `atn_Model_loadTexMatrices` 0.863 %, `atn_Model_updateMatrices` 0.814 %, `font_renderString` 0.507 %, `atn_Model_drawMeshNode` 0.433 %) — **ZERO appendable rows, i.e. content, not batches** — and **AP-EV's §6 is the lens to split them**: a held piece is either a path this content never takes OR a pc whose predecessor block is unmigrated (and therefore never dispatched). Do not re-run the appendable batch mechanism; **it has nothing left to take.** `dispatch_left.py [N]` remains the ROWLESS board (2 978 functions / 55.969 %, of which 51.510 % idle and 2.839 % unreachable = **1.6 %** real). **`memcpy`, `ps_neg`, the `blr` family, the AP-EK slice, the FP guard and `atn_Model_loadNodeMatrices` are DONE** |
| `SelectThread` / `CXUncompressLZ` | 51.510 % (idle, needs no migration) / 2.839 % (entry-unreachable) — neither is work |

## Do first — one control run, and believe it before anything else

```powershell
pwsh -NoProfile -File logs_ap\perf\cadence_run.ps1 -Tag base_next47 -Frames 900
TLS_* is scrubbed by the script; take logs_ap/HOST.lock, delete it after, ONE tls_runner at a time
(Get-Process first). Accepted reference: frame 180 reads 321000 blks, frame 300 CPU low-teens ms and Gfx
high-teens, shadow clean. **AP-EZ's `base_next46` is the newest control: exit 0, wall 31.0 s, 321 000 blks at
frames 180 AND 300, CPU 12.60 / Gfx 17.03 ms at frame 300, shadow 0 page(s) differ -> clean — IN BAND.** AP-EY's
`base_next45` read 321 000 at both frames, CPU 12.12 / Gfx 19.25 ms, 30.1 s. AP-EL's control (base_next38): 13.60 / 12.42 ms, Gfx 20.05 at frame 300, exit 0,
wall 32.2 s; AP-EQ's `base_next40`: 321 000 blks at frame 180, CPU 13.41 / Gfx 18.46 ms at frame 300, exit 0, wall 31.9 s; **AP-EV's `base_next43`: 321 000 blks at frames 180 AND 300, exit 0, shadow 0 page(s) differ — but CPU 15.63 / Gfx 20.28 ms at frame 300 and wall 36.6 s, i.e. ABOVE the band, and the host stayed slow all session (the 900-frame filter took 79.8 s against 38 s and both gates 10.1 min). Read the block counts and the shadow as the readings that did not move, and do not treat a slow host as a defect.** AP-EU's `base_next42` (post-landing): 321 000 blks at frame 180, CPU 11.84 / Gfx 15.26 ms at frame 300, exit 0, shadow 0 page(s) differ; AP-ET's `base_next41`: 321 000 blks, CPU 12.85 / Gfx 16.50 ms, wall 32.0 s, shadow clean (AP-ES's `base_next40` re-run: 12.92 / 16.40, 31.2 s — the same band).** A 900-frame run cannot read the handover or vtx2100 (both past frame 1 680) — READ THE FRAME ROWS,
not the RENDER/STALL tag. A loaded host fakes everything, including the gate: AP-EK's gate was 2/2 deterministic
and a third attempt host-moved; AP-EL's reproduction gate was 3/3 identical on a quiet host. Run nothing else
while a gate is in flight. **The control run is UNCHARGED (the script scrubs `TLS_*`), so the AP-EN charge
fix cannot move it — its readings stand.** And for the GATE itself: **`tools/invariant.ps1` arms NOTHING by itself**;
export `TLS_NATIVE_CHARGE=1;TLS_NATIVE_CHECK=1;TLS_NATIVE_SELFTEST=1;TLS_NATIVE_LEDGER=1;TLS_NATIVE_REGS=1` before
you call it (that is exactly what `gate_once.ps1` does), or you will measure a different timeline that fails 3/3
with a plausible-looking picture.
```

## Next work, in order

**0. THE THREE CODE-LAYER DECISIONS ARE MADE (AP-FA) AND THE QUEUE HAS A HEAD — this section is now a
WORK LIST, not a design question.** `python tools/port_platform.py` prints:

```
platform layer: 5/5 unit(s) compile
code layer: 10/10 unit(s) compile
link: 176 distinct
  CALLED (needs CODE): 175 = A 171 (transliteration of an asm body in src/) + B 1 + C 2 + D 1
  REFERENCE-ONLY (DATA) 0  ;  absent 1
baseline 228 = RESOLVED 52 + still-missing 176   NEWLY undefined: 0
```

i.e. **`189 = 13 implemented + 176 still-missing`**. The three decisions and their proofs are
`docs/PHASE1_CODE_LAYER.md` §1-§3: **(a)** `frsqrte`/`fres` REUSE the project's 32-entry estimate
models (an exact 1/sqrt differs after the caller's Newton step for **177 of 4 096** sampled inputs);
**(b)** `_SDA_BASE_` = **0x808856C0** and `_SDA2_BASE_` = **0x808885A0**, derived from the image and
pinned by two cross-checks (the rebuild's own +0x8000 convention, and every `r13`/`r2` displacement
in the retail text landing inside its section); **(c)** the canonical prototypes live in
`port/include/tls_guest_api.h`, force-included into the PORT's units only, with the tree's side
CENSUSED by `tools/port_code_proto.py` (a tree-wide force-include is a redefinition error in 231
units - measured, not assumed).

**0a-BIS. THE TWO-FUNCTION UNLOCK IS HALF LANDED AND THE OTHER HALF IS PRICED AT 3.5x (AP-FD).**
`town_updateInteractionPoints` (828 B, 0.032 %, READY, boot layer 3) IS LANDED (§11 of
`docs/PHASE1_CODE_LAYER.md`). `dtor_80084684` (120 B, 0.012 %) is **REFUSED with its price measured**:
`python tools/port_chain.py dtor_80084684` reads its real closure as **7 bodies / 3 612 PPC bytes**
(`dtor_80084684` -> `fn_80082970` + [`town_updateInteractionPoints`, LANDED] -> `field_initContext`
(+ `fn_80082CAC`) -> `fn_80084EE8` -> `fn_8022AB18`) **plus 6 platform transcriptions**
(`OSGetMEM1ArenaHi/Lo`, `OSGetMEM2ArenaHi/Lo`, `memset`, `abort`), because the last three reach out of
the 176. AP-FC's "two bodies for 17 symbols" was right about the DEPENDENCE and wrong about the PRICE:
**a callee that only an `asm` body calls is invisible to a link-based graph.** Read the closure with
`tools/port_chain.py` BEFORE writing a body — it is one command and it has already changed a plan.

**0a-TER. BATCH 4 IS LANDED (AP-FF) AND THE NEXT BATCH IS STILL THE DESTRUCTOR'S CLOSURE — it is the
ONLY thing left that unlocks anything (all 16 BLOCKED symbols).** `atn_LoadHandle_getName` +
`shockwave_freeEmitter` + `fn_804730E4` (128 PPC bytes) are done and the cocoon-shockwave unit's
queue entries are complete; the cheapest-closure scan is exhausted (the next entries after these are
the HID0 trio, which are a MODEL decision, and `fn_805ED2C0`, which is refused).

THE DEPENDENCY LAYER IS LANDED (AP-FE) AND THE NEXT BATCH IS THE DESTRUCTOR'S CLOSURE.
`str_findChar` + `atn_Model_findBoneIndex` are done (616 PPC bytes; `dialog_renderWindow` unblocked;
`BLOCKED 16`, all behind `dtor_80084684`). `python tools/port_chain.py dtor_80084684` now reads
**5 bodies / 2 744 PPC bytes** (`dtor_80084684` 120 -> `fn_80082970` 344 -> `fn_80082CAC` 1536 ->
`fn_80084EE8` 72 -> `fn_8022AB18` 672) **plus 6 symbols OUTSIDE `src`'s asm bodies**:
`OSGetMEM1ArenaHi/Lo`, `OSGetMEM2ArenaHi/Lo` (platform transcriptions), `__register_global_object`
(already DEFINED by the 990 tree) and **`abort`** (not byte-exact: route it through
`tls_platform_halt()` as a named fatal, the same decision as `OSLoadContext`). Two of the five bodies
are a memory manager (`fn_80082CAC` 1 536 B hands each arena a slice of MEM1/MEM2, `fn_8022AB18`
672 B is the block init) — read them before writing, and note that `fn_80082CAC` also needs
`memset`, which is a host substitution.
The other cheap target, measured: `atn_LoadHandle_getName` (28 B) + `shockwave_freeEmitter`
(100 B) = **3 bodies / 128 bytes, 0 external**, both in `game_boss_cocoon_shockwave.c` where two
bodies are already landed. Everything else in the READY set is 25-493 bodies (handover AP-FE §8).

**0a. THE NEXT TRANSLITERATIONS — same mechanism, take them by measured share, and NOTE THAT THE
TAIL IS NOW CHEAP AND WORTHLESS (AP-FB).** `python tools/port_code_price.py` ranks the remaining
**177**; seven leaves were taken for **0.007 %** of runtime, and the top three of the **1.367 %** that
is left are `fn_805ED2C0` 0.513 % / 204 B, `atn_HUD_projectWorldPoints` 0.342 % / 476 B
(`game_hud.c`), `fn_800D6898` 0.290 % / 272 B (a checked runner port body) — **84 % of the remaining
share in three functions**. `fn_805ED2C0` is a LEAF and is REFUSED pending a decision: its `dcbz_l`
loop needs a locked-cache model whose second hit takes a MACHINE CHECK (`cpu.c:1027`), and this
layer's stated model has no exception delivery. `fn_800D6898` needs its three `asm` callees first. The mechanism is now proven end to end, so the
per-function cost is: transliterate the `asm` body into `port/code/<unit>.c` with `tls_ps`/`tls_f*`,
add the prototype to `tls_guest_api.h`, add cases to `port/code/code_cases.h` and the oracle, run
`python tools/port_code_check.py` (must read `differing: 0`), then `python tools/port_platform.py`
(the identity must add up and `NEWLY undefined` must be explained - a new `lbl_*` is the data
layer's, and it places it by name). **A function that reads `r2`/`r13`-relative data now has its
base. A function that calls another of the 184 needs that one first** - the queue is a dependency
graph near its top, not a flat list.

**0b. `main`/`WinMain` IS THE OTHER HALF AND IT IS NOW CHEAPER THAN IT WAS.** Everything it needs is
in place: the image loads, the stack and SDA pairs are derived and set, the clock has a
deterministic mode, `tls_platform_set_halt()` owns what a halt means, and the first five callable
bodies exist. A `main` that boots, loads and reaches `WinMain` can be written and measured against
the 184 before the code layer finishes - and the first thing it will need is the GX FIFO hook
(`gx_pipeline_feed_byte/feed_bytes`), which is the only interface that sees ALL of the guest's GIO.

**0a. THE 188 CODE SYMBOLS — PRICED BY MEASURED SHARE (`python tools/port_code_price.py`).**
**`189 = 184 with a chunk label (3 of which also have a runner port body) + 5 with NEITHER`**, where the
five are `IOS_Close`, `IOS_Ioctl`, `WinMain`, `dvd_prepareDriveReset`, `net_listRemoveNode` — and **two of
those five are PLATFORM, not game code** (the Starlet IPC pair). The whole 189 is **2.028 %** of measured
runtime. Ranked: `fn_805ED2C0` 0.513 %/204 B (body exists), `atn_HUD_projectWorldPoints` 0.342 %/476 B,
**`PSMTXMultVec` 0.331 %/84 B**, `fn_800D6898` 0.290 %/272 B (body exists), **`PSVECMag` 0.165 %/68 B**,
**`PSVECDotProduct` 0.073 %/32 B**, `PSMTXQuat` 0.050 %/164 B, `town_updateInteractionPoints` 0.032 %/828 B
— so the queue starts with eight vector/matrix functions of 6–40 instructions each, which are the easiest
transliterations on the board and can be verified numerically. **Three things the code layer needs first,
named:** (a) **`frsqrte` has no host equivalent** and the project's only model is `ppc_frsqrte` at
`tools/DolRecomp/src/cpu/cpu.c:1326`, which takes a `CPUState*` — `PSVECMag` is the first user, so choose
reuse-behind-a-local-register-type or reimplement, and say which; (b) **the retail `_SDA_BASE_`/`_SDA2_BASE_`
are still unknown** (not in `symbols.map`; the rebuild's 0x80873390/0x80876280 are its own layout) and any
body reading `r2`/`r13`-relative data needs them, derivable the way `_stack_addr` was; (c) the tree's
prototypes are `extern void f(void);`, so the port must supply correct ones (the `__fabs` lesson).
**184 of the 188 are provenance group A**: their PowerPC body is `src/<unit>.c`'s
`asm` block, the unit compiles, and `tools/port_split.py` removed the function (15 499 such functions,
7 414 584 B, ranked by measured runtime share in `port/generated/asm_inventory.tsv`). So the work is
**transliteration with the input on disk**, not decompilation — the same kind of translation the 2 259
runner rows already are, and the project has the conventions (`ppc_*` helpers, the emitter's table, a
register comparison for verification). Take them by **measured share, not alphabetically**:
`CXUncompressLZ` 2.84 %, `atn_SmallAllocator_allocate` 2.35 %, `atn_Reticle_updateDraw` 1.57 %,
`memcmp` 1.46 % (excluded unit), `atn_Model_loadNodeMatrices` 1.28 % (already a port body — reuse it),
`gx_beginQuadBatch` 0.96 %, … The remaining 4 are the floor: `fn_8068B29C` (C in `msl_cpp.c`),
`fn_80686B90` (asm in `msl_c.c`), `fn_8068B1A4` (asm in `msl_cpp.c`), `fn_805EBFD0` (no body anywhere).
**Price before writing**: a transliteration is not free just because the body is on disk — it needs the
tree's conventions and a verification, and `docs/PHASE1_PLATFORM_MODEL.md` §7 lists the four classes this
session refused.

**0b. THE LINK + `main` — item (d) is HALF DONE: THE IMAGE LOADS.** `port/platform/tls_platform_boot.{c,h}`
maps MEM1/MEM2 at their guest addresses, loads **`orig/main.dol`** (retail), zeroes `.bss` BEFORE copying
(because `.bss` is in the middle of `asm/ldscript.lcf`'s GROUP — two sections live inside the bss range),
derives `_stack_addr`/`_stack_end`/`_db_stack_addr`/`__ArenaLo`/`__ArenaHi` from the script plus the
image's bss end, and writes the Wii boot info block (mirroring `recomp/host_runner.c`'s measured model).
`boot_test.c` is **41 vectors, 0 failures**, and `python tools/port_image.py` prints the section census,
the derivation, the gate-log cross-check and the flat `.mem1`/`.mem2` images. **What is left of (d):**
`main`, `WinMain`, the GX FIFO hook, and the first frame — and a first frame needs the 188 CODE symbols
below. No longer needed: the stack/SDA pair is derived, and the boot info is written.

**0b-bis. THE LINK + `main`: what was (d) and is now the SHORTER of the two items.** The platform layer
already exposes the boot parameters it needs (`tls_platform_set_guest_stack()` for
`_stack_addr`/`_stack_end`, `tls_platform_set_guest_sda()` for `_SDA_BASE_`/`_SDA2_BASE_`,
`tls_platform_set_time(TLS_TIME_VIRTUAL, 60 000 000)` for the deterministic timeline,
`tls_platform_set_halt()` for what a halt means), and `OSGetStackPointer()` returns **0 until the stack
pair is set** — so an unmapped/unset boot is a named zero, not a plausible wrong number. Then: map MEM1 at
0x80000000 and MEM2 at 0x90000000 (`build/guest_map_test.c` proved it, and `port/platform/platform_test.c`
does it on every run), load the DOL/ISO into MEM1, wire the GX FIFO hook, take the first frame.

**0c. THE ROW BOARD IS CONTENT-BLOCKED — treat any row work as content work.** `partial_gap.py` lists **0
appendable** rows on all 165 remaining partial functions, and the whole 335-row commented board was
installed and measured at **0 of 319 dispatch** (AP-EW). The lever is targeted input or a save-state, not a
batch. **Do not re-test the hold class.**

**0d. THE APPENDABLE PARTIAL BOARD IS EMPTY (AP-EV) — there is nothing left to batch.** `partial_gap.py` lists
`fn_8022DD1C` at **0 appendable / 0 held** and every remaining partial function at `appendable=0`; the tail's last
function took **69 rows in one run, 13 of which dispatch** (`price_fns.py` 82/82 pieces, 0 refusals — its header's
"38 REFUSED" was stale by 11 sessions), and the 56 no-dispatch rows are HELD with their measurement and their
mechanism. So **item 1 below is the whole remaining partial board**, and AP-EV §6 is the tool that splits it: a
held piece at 0 calls is either (a) a path this content never takes, or (b) **a pc whose predecessor block is
unmigrated, so the recompiled code chains into it in-block and never dispatches it** — and (b) is un-held by
migrating the PREDECESSOR, not the piece. Price a hold by reading its note's log and by asking which of the two it
is (the entry row's census is a statement about its caller).

**0b. THE LAZY-CR0 CLASS IS CLOSED (AP-ET) — 0 MISSING, so there is nothing left to place.** `python
docs/apdz_tools/cr0_audit.py` now reads **1 766 no-site / 448 OK / 0 MISSING / 4 PARTIAL (all four helper folds) /
0 unusable**, and the two instruments both read zero: `[NativeLeafCR]` **24 336 568 leaf calls over 1 572 rows, 0
disagreements on 0 rows**, and the piece path **23 518 332 calls 0/0/0/0**. The four PARTIAL rows are shapes, not
defects — `0x80071088` (5 writes serve two loops' 18 static sites), `0x80072914` (2 for 6), `0x800D68D4` (4 for 7)
and `0x800B3F40` (5 for 8: three of its eight are the compiler's VECTORISER limit guards, whose CR0 the scalar tail
and the outer test overwrite before the piece exits — leave them). **What to reuse if the class ever reopens** (a
new row with a `cmp*` and no write): `cr0_sites.py <pc>` prints the body and the piece's CR sites, the write goes in
from an **explicit plan** through `docs/apdz_tools/cr0_apply.py` (plans 1–11 are the worked examples; never a
pattern match), then `cr0_audit.py` must drop it out of MISSING, **`native_regs.ps1 -ExtraEnv
"TLS_NATIVE_LEAFREGS=1"` must read 0 disagreements for it**, and the gate must move nothing. Three traps measured on
this class: **a write placed before each `if` is wrong when the guest is BRANCHLESS** (`0x80695AD0`: three `cmpwi`
then three `bclr`), **a ladder must stop at the compare that matched** (`0x80072914`), and **a `while` whose TEST is
the compare must be restructured to `for (;;) { write; if (!(test)) break; … }`** while a `mtctr`/`bdnz` loop must
NOT be (`0x800B3978`).
**1. THE REFUTED CHEAP BATCH IS FINISHED (AP-ES) — 10 of its 18 rows are landed.** `0x8005B734` stays HELD AS
UNPROVEN: the `abort()` counter that condemned it was a CONSTANT (the accepted gate prints the same 20 aborts at the
same `LR=0x8022B834`, and so does a gate with all 18 rows held), so nothing has measured that row's `ret:20` piece — the
callee's own frame is excluded from the store comparison (3 010 111 230 B at the b91 gate). A frame-slot instrument is
the way to un-hold it. The 7 entry-piece rows stay held with their 0-dispatch measurement. **Do not trust
`[NativeCheck]`/`[NativeMem]` alone for a `ret:` row.**

**1a. THE HOLD CLASS IS MEASURED, AND THE MEASUREMENT SAYS NONE OF IT EXPIRES (AP-EW).** Re-testing every
comment hold costs two gates and answers the question completely: **0 of 319 installed rows dispatch**
(`gate_b102_unprov_all.log`, `gate_b103_held_retest.log`, both PASS attempt 1 with the ledger bit-identical).
So **do not spend another session re-testing holds** — the next lever on this class is CONTENT (targeted input
or a save-state) or a mechanism, not a longer run and not a re-install. What AP-EW leaves behind is the
protocol: `hold_retest.py on` / `split <log> --write` (install the dispatch holds only — see (zz)) and
`hold_cause.py` as a SCREEN with its control (`--set enabled`); a verdict from it goes in a report, never in
the manifest.

**1b. THE HELD-PIECE CLASS IS NOW THE WHOLE PARTIAL BOARD, AND AP-EV MEASURED HOW TO PRICE IT.** 210 HELD rows
(56 of them AP-EV's), and the top functions by share — `gx_beginQuadBatch` 0.995 %, `atn_Model_loadTexMatrices`
0.863 %, `atn_Model_updateMatrices` 0.814 %, `font_renderString` 0.507 % (26 of its 219 held pieces),
`atn_Model_drawMeshNode` 0.433 %, `fn_8009ADA4` 0.416 % — have **ZERO appendable pieces**, so a batch cannot reach
them: they need a MECHANISM (a different cut, an `append_pieces.py` file beside a hand-written body, or targeted
content). **Before pricing a hold as content, ask the AP-EV question**: is the piece on a path this content never
takes, or is its pc simply never dispatched because its predecessor block is unmigrated? The second is answered by
migrating the PREDECESSOR (or by cutting the piece at a call-return address), and AP-EV's 56 holds are the worked
example of the diagnosis (`0x8022D718: bl 0x8022DD1C` in the same chunk → a `goto` → the entry pc never
dispatches; the RETURN addresses do, 258 935 times each).
**2. The 113 `UNPROVEN` (AP-DO) rows need targeted content.** `fn_800B47AC` alone holds 33, then `fn_800AF544`
16, `fn_800B5994` 7, `wcs_vformat` 7, `fn_800AC6DC` 6, `fn_804766B0` 6. `docs/apdz_tools/toggle_unproven_rows.py
on|off` installs/holds all 113 at once; `docs/apdz_tools/unproven_report.py <log>` is the census. A 6 000-frame
gate is priced (`tools/invariant.ps1` hardcodes `--frames 3520`; add `-Frames`, keep the input after 3 500).
**210 held/other rows now (56 of them from AP-EV)**, and 26 of the 219 held partial pieces are `font_renderString`'s — content or predecessor questions, not table ones.

**3. PHASE 1'S ENDIANNESS LAYERS ARE DONE AND THE DATA LAYER IS COMPLETE (AP-EY) — what is left is ONE endianness class (296 sites, measured and named) and the 225 CODE symbols.** `docs/PHASE1_ENDIAN_DESIGN.md` §11 is the current state; §1's census table there carries a correction banner.

**3a. The two landed layers, with their identities.** `python tools/port_endian.py --out port/generated/c_only_be` runs **BOTH passes** and prints both accountings:
- **pass 1 (cast-and-deref idiom)**: `1051 + 10 + 79 == 1140` — 1 051 rewritten (484 reads / 567 writes, 292 units), 10 REFUSED (all absolute addresses, correctly), 79 byte sites untouched. **The census was 1 017 until AP-EY, and the identity was satisfied the whole time while 123 `const`-qualified sites were invisible** (the regex had no `const`); accepting it moved the census to 1 140 and the rewrites to 1 051 at the same 990/990.
- **pass 2 (typed guest-pointer VARIABLES, `tools/port_endian_typed.py`)**: `51 + 13 + 10 == 74` — 74 deref sites over 56 variables in 19 units, resolved **per FUNCTION**; 13 refusals, **all in the two excluded CRT units**; the class's escapes (`&v`, a cast, a call argument, a host allocation), pointer-to-pointer declarators, `*v++`, non-leftmost writes and nested sites are REFUSED and printed with their site.
- **pass 3 (guest-POINTER puns, `tools/port_endian_ptr.py`)**: `296 == 193 rewritten reads + 103 rewritten writes + 0 refused` in 101 units — `*(T **)p` reads and writes a 4-byte guest pointer as an 8-byte host pointer, so the write form corrupted the next guest word; the class was invisible to BOTH other passes and to the build scanner.
- **Verification**: `python tools/port_build.py --src port/generated/c_only_be --out build/port_be --be --endian-scan` reads **990/990 (100 %), 8 excluded** (zero regressions from 1 102 rewrites); the **fixed-point check** (re-run pass 2 on its own output) reads **0** further sites; the contract test is **18 vectors** (`build/be_test2.c`) and now covers the SIGNED accessors, because `tls_be16_ld` returns `u32` and `if (*(s16 *)p < 0)` would otherwise be **always false**.

**3b. The DATA layer is COMPLETE — 352 symbols as of AP-EZ (350 at AP-EY), and the link is 191 distinct.** `python tools/port_defsym.py --from build/link_undefined.txt --from build/link_undefined_platform.txt --out build/guest_data.ld --rsp build/defsym_args.rsp --map build/symbols.map` prints **`census 579 = placed 352 + CODE 224 + unresolved 3`**, with **331 `lbl_*` + 12 `<name>_<ADDR>` + 9 from the map**; the 12 suffix addresses are **cross-checked against the map (12 agree / 0 conflict)** and all 352 land in MEM1. The 3 that are NOT placed are `_stack_addr`/`_stack_end` — **linker-script symbols of the original CW build, i.e. boot parameters** — plus `WinMain`; all named instead of invented, and the platform layer exposes the stack/SDA pair as settable boot parameters (`tls_platform_set_guest_stack` / `tls_platform_set_guest_sda`) whose **default is 0 and whose consumers all check**. **AP-EY's `census 578 = placed 350 + CODE 225 + unresolved 3` was wrong by one: `__OSErrorTable` is DATA** (a bad prototype in `src/OSMemory.c`) — see `docs/PHASE1_PLATFORM_MODEL.md` §2 and `tools/port_symusage.py`. **The trap: a symbol map answers "where is it" for CODE too** — placing a CALLED symbol makes the link succeed and jump into the guest's uncompiled code (the first `--map` run placed 198 of the 225 and would have "fixed" the link at 38 undefined).

**3c. What is LEFT, in order.**
1. ~~The guest-pointer pun class~~ — **DONE (AP-EY 3/3):** 296 sites landed (193 reads / 103 writes), 0 refused, fixed point 0, 990/990. The retrofit is complete for every class it names. Below is what the class WAS, kept because it is the shape of the next one: **296 sites** (`*(T **)`, **191 reads / 103 writes**, 101 units, 282 `void **`) — a guest pointer is 4 bytes and the tree reads/writes them as 8-byte HOST pointers, so **a write corrupts the next guest word**. Invisible to both censuses AND to the build's pun scanner. The mechanism is named (`tls_beptr_ld` reading a big-endian u32 and widening, `tls_beptr_st` narrowing and storing 4 bytes) but **it needs the §8 fixed-address model and turns 103 8-byte writes into 4-byte ones**, so it is a memory-model change as well as a byte-order one: it was MEASURED and not rewritten. **Give it the same discipline** (`rewritten + refused + byte == census` on 296, and 990/990 still compiling).
2. ~~The 225 CALLED symbols~~ — **THE PLATFORM THIRD IS LANDED AND THE REST IS REPRICED (AP-EZ).** The census is **224 CODE, not 225**: `__OSErrorTable` is DATA (a bad prototype in `src/OSMemory.c` fooled both classifiers; see `docs/PHASE1_PLATFORM_MODEL.md` §2). By **provenance**, not by name: **A 193** have their PowerPC `asm` body in `src/`, in a COMPILED unit (`port/generated/asm_inventory.tsv`) — **transliteration**, not decompilation; **B 12** have a C body in an excluded unit (`OSAlarm.c` 6, `OSContext.c` 2, `OSError.c` 3, `msl_cpp.c` 1); **C 8** an asm body in an excluded unit (`OSContext.c` 5, `msl_c.c` 1, `msl_cpp.c` 2); **D 11** nothing anywhere (8 `PPC*`, `__cntlzw`, `__fabs`, `fn_805EBFD0`). **The layer took 36** (A 9 / B 11 / C 6 / D 10). **What is left is `228 = RESOLVED 37 + still-missing 191`, i.e. 188 CALLED (A 184 / B 1 / C 2 / D 1) + 2 boot parameters + `WinMain`** — so the remaining code layer is **184 transliterations of a body that is on disk**, already ranked by measured runtime share. **Reproduce with `python tools/port_platform.py`**; the model and the refusals are `docs/PHASE1_PLATFORM_MODEL.md`.
3. **The link + `main`** (item (d), untouched): map MEM1/MEM2 at their guest addresses, define `_stack_addr`/`_stack_end` (the layer exposes `tls_platform_set_guest_stack()`, and `OSGetStackPointer()` returns **0 until the harness sets it**), plus `_SDA_BASE_`/`_SDA2_BASE_` (`tls_platform_set_guest_sda()`), load the image, wire the GX FIFO hook, then the first frame.

Do not re-derive the mechanism: the word-swapped-image and regenerate-src options are rejected with numbers in §2, and the self-address mapping is proven in §8 **and again this session by the platform layer, which keeps the guest's OS state at 0x800000C0/0x800000D4/0x800000D8 and runs its own 91 vectors against real MEM1**. **Tools**: `tools/port_platform.py` (compile 4/4 → smoke test → link → identity), `tools/port_endian.py` (all three passes), `tools/port_endian_typed.py`, `tools/port_endian_ptr.py`, `tools/port_defsym.py` (`--map` / `--rsp` / repeatable `--from`), `tools/port_link_split.py`, `tools/port_symusage.py` (the ONE CALLED-vs-referenced classifier — a prototype is not a call).

**3b. The `blocked` TAIL — still a BAD trade against item 1.** 243 functions / 0.413 % / ~2 379 rows
(`docs/apdz_tools/blocked_price.py`). Emit in ~50-row slices, skip the piece monsters, check that the row's own path
reaches its tail pieces (AP-EJ).

**4. SUPERSEDED BY 3a/3b/3c ABOVE (AP-EY) — "Phase 1's link target, a BUILD-side endianness retrofit" is now landed, twice.** 990 of 990
units compile (100 %, 8 excluded); AP-DZ4's pre-transform reading was **288 units / 996 pointer puns** / 0 bitfield decls / 0 `be*`
calls. `src/` is read-only, so this must be a build-time transform or a generated copy; that design question is the task.

**CLOSED — do not re-open: the FP-guard class (AP-EP).** A row reading **PARTIAL** in `fp_guard_audit.py` is a
hand-written body folding several sites onto one position (266 sites -> 158 lines); the helper only ORs `MSR[FP]`,
and the gate cannot see that class at all.

**Aurora: the AGENTS.md §1 exit criteria are met (P1/P3, AP-BR's P4, AP-BX's present split) — that briefing item
is stale rather than open work.**

## How to bisect with the gate without paying for three attempts

`tools/gate_once.ps1 -Log <log>` invokes `tools/invariant.ps1` **verbatim** (same exe, env, args, shots and
references — it is not a replica) and stops the retry loop once **attempt 1** has written its verdict; on a quiet
host attempt 1 is the whole gate (AP-EL: nine builds, and the two states that also ran 3 attempts agreed 3/3).
It exits 0 on PASS and 1 on FAIL, and prints the per-attempt row. Then, with the tool instead of the inline regex
every earlier session re-wrote:

```powershell
python docs/apdz_tools/ledger_diff.py logs_ap/gate_b84_aq3_2208.log.a1 <new gate log>.a1 --frames
```

which prints the charge delta, the rows that appeared/disappeared, every pre-existing row that changed (probe /
charged / blocks, with the per-row delta), and the `[Runner] Frame` table diff with the total and every differing
frame — all in one pass, cross-checked against `[NativeCharge]`. **AND NOTE WHAT IT WROTE THIS SESSION: a bare
`invariant.ps1` invocation arms nothing, and the unarmed run is a different timeline that fails 3/3 with a plausible
picture** (popup luma 89.72 against 89.89, every frame exactly 321 000) — `gate_b76_UNCHARGED_notagate.log`.

**The instrument that makes a 47-row bisect cheap is the frame row table, not the hash**: a build whose sampled
frame rows are identical to the accepted gate's is timeline-identical, and one whose rows differ at f2790 is not.
Bisect the row set with `tools/set_rows.py` (`exact` / `off` / `on`; the manifest's historical rows are
**space-aligned**, not tab-separated — the first version of that helper read `split('\t')[0]` and commented out
2 095 rows), and always build = **accepted base + subset**, never the subset alone.

## How to work a register row when one appears again

`tools/native_regs.ps1 -Frames 900` (38 s) names the row and its `first=<reg>`; add `-TracePc <pc> -ExtraEnv
"TLS_NATIVE_REGDIF=1"` for every differing register plus r0, r31/r30, entry_xer/oracle_start_xer and the oracle's
guard (`logs_ap/perf/regs_apdv_regdif5.log` is the worked example). Repair by translating the chunk's own
instruction sequence for that pc range, in order, with `ppc_*` helpers; re-run 900 frames until the row leaves;
3 520 for the measurement; then the gate. **AP-EE is the worked example of the `msr` outcome** (the chunk's FP
"guard" is a write), and **AP-EH of the emitter outcome** (a `bdnz` rendered as a bare return, ctr `0x400 vs
0x3FF`, 117 M dispatches). Read the COUNT first: a row that dispatches more in 900 frames than the whole gate's
block budget is failing to terminate a loop, not translating one.

## How to work an instruction-table gap (the cheapest kind of batch — AP-CF's shape)

1. `python docs/apdz_tools/price_fns.py <pc>:<name> …` — names the ONE instruction each function refuses on, and
   the row count, before anything is emitted. **PowerShell passes a comma list as ONE argv element: pass the
   specs as a `@(...)` array** — AP-EL lost one pricing run to exactly that trap (it priced `fn_8049AA1C` with a
   name containing the other fifteen specs).
2. Read the CHUNK's rendering (`build/recomp/generated/chunks/*.c`) and copy it verbatim into
   `tools/port_emit_pieces.py`. A store's `tls_store_note` is already inside `mem_write8/16/32`. **Call the same
   `ppc_*` helper by its REAL name** (`isync` → `ppc_memory_fence`, `dcbz_l` → `ppc_dcbz_l`).
3. **CHECK THE FOUR PLACES A REFUSAL CAN COME FROM THAT ARE NOT THE TABLE**: `store_hazard` (a LINEAR walk over
   the piece's instructions), a mnemonic in `REC0`/`DEST_FIRST` with no DOT arm, a `fallback` FORM, and — AP-EL —
   **the CHECKER itself** (`port_split_bl.py --check-rows`, which now knows that a `selfdc` row owns the
   one-dispatch contract for an indirect exit too).
4. Add the entry, re-price, repeat — the emitter refuses a piece on the FIRST gap, so fixing one reveals the next.
5. **A `case`/table/inline in the chunk can be a WRITE, not a test** — `ppc_fp_available_inline` is
   `cpu->msr |= 0x2000; return true;`.
6. `python docs/apdz_tools/apdz_apply.py "<fns>"` (the comma list is ONE argv here, by design), then
   `python tools/port_native.py`, then the build. **When only the BODIES change, use `python
   tools/port_emit_batch.py --write --fns "…"` directly** and check the two manifest copies still agree.
7. **900 frames with the instruments BEFORE the gate — but do not read a 900-frame non-dispatch as a hold, and DO
   pass `-ExtraEnv "TLS_NATIVE_REGS=1"`.**
8. Then `port_row_evidence.py <gate log>`: **rows with NO dispatch must be held**, measurement inline in both
   manifest copies (`docs/apdz_tools/hold_undispatched_rows.py "<gate log>.a1" --write` — quote the path). **A HOLD
   CHANGES THE MANIFEST, SO RE-GATE AFTER IT** — or, better, finalize every hold and note BEFORE the gate.

**AFTER CHANGING THE PLANNER, run `bclr_audit.py`, `dispatch_left.py` AND `port_split_bl.py --check-rows`.** The
audit is a SECOND derivation and it will disagree until it learns a new rule.

## How to work a CHARGE row

`TLS_NATIVE_FRAMECHG=1` finds the FIRST differing frame and prints every frame's block count with the cumulative
charge, and `[NativeRetCh]`/`[NativeLedger]` give the per-row split. **The decisive tool is
`docs/apdz_tools/ledger_diff.py <old>.a1 <new>.a1 --frames`** (AP-EN): it does the per-row pairing, sums the blocks,
cross-checks the sum against `[NativeCharge]` (printing `CONSISTENT` or `MISMATCH` if the two disagree), and reports
the sampled-frame totals with every differing frame. The rule it enforces: the summed per-row delta must equal the
`[NativeCharge]` delta to the digit, **and the frame block total at EVERY sampled frame decides attribution vs a
timeline move** — AP-EL's `0x8004CEBC` moved exactly one sampled frame (f2790, −19) and the content hash with it.
**AP-EN's counter-example is the other side of that rule: a charge fix can move 4 of 118 sampled frames (+110 total)
and leave BOTH reference frames untouched**, so a moved table must be reported and explained — never quietened, and
never re-recorded on its own. Current invariant: **37 884 706**, with frames 180 (+57), 1680 (+21), 1710 (+35),
2460 (−3) belonging to the AP-EN credit fix. **Do NOT use a 900-frame ledger diff for any of this.**

## Re-emitting / reinstalling a batch

`python tools/port_emit_batch.py --write --fns "<pc>:<name>:<src>,…"` writes the bodies and appends a row for
every piece the manifest does not have. **A BODIES-ONLY RE-EMIT CAN STILL CHANGE THE ROW SET** (AP-EO: 59 rows were
appended for pieces the manifest had never had; the `known` set used to count only ENABLED lines, so a HELD pc looked
new — the regex now accepts a leading `#`, but **always `git diff --numstat -- port/native/manifest.tsv` after a
re-emit, and revert with `git checkout -- port/native/manifest.tsv` if you meant bodies only**). Before any wholesale
re-emit, prove the drift: `python docs/apdz_tools/reemit_drift.py --rows <json> --safe-out <list>` dry-emits each
function, strips the added lines from both sides and diffs the rest, so only functions whose every other line is
byte-identical get rewritten (AP-EO took 94 of 162 that way). **Use
`python docs/apdz_tools/apdz_apply.py "<fns>"`** when you want `build/manifest_full.tsv` kept byte-identical.
A **row whose SHAPE changed** needs it removed first (`python docs/apdz_tools/reset_one_row.py 0x<pc>`), then
re-run the batch. `python build/toggle_row.py <pc> on|off` installs/holds ONE row; `tools/set_rows.py` sets a
whole set. `build/manifest_full.tsv` is gitignored; `port/native/manifest.tsv` is the tracked one — keep them
byte-identical, and **verify it: AP-EL found them 63 lines apart at hand-over** (`apdz_apply.py` refuses with
`copies disagree before the batch`, which is how it was caught).

`python tools/port_native.py` regenerates `recomp/tls_native_decls.h` + `recomp/tls_native_cases.inc` from the
manifest (`--check` fails if stale). **Run it after every manifest edit and before the build.**

Two text-pass fixers exist: `tools/port_fix_lfs_ps1.py` (`ps1` half of `lfs`) and
`tools/port_fix_sraw_srawi_ca.py` (XER[CA]).

## Naming discipline (learned the hard way)

**THE SECTION TAGS ARE A NAMESPACE AND IT IS ALREADY CROWDED.** Before writing a section, grep the file for the
tag — `Select-String -Path DEEPSEEK_HARNESS_HANDOVER.md -Pattern 'AP-[A-Z]{2}\b'` — and pick one that does not
appear. **`AP-EE` … `AP-FF` are used (`docs/PHASE1_CODE_LAYER.md` §11 = AP-FD, §12 = AP-FE, §13 = AP-FF); `AP-FG` is free.** A second batch of the
same mechanism shares the tag with `(BATCH 1)` / `(BATCH 2)`.

**AP-EZ added the platform layer and the link identity**: `port/platform/` (`tls_platform.h` = the model,
`tls_platform_os.c` 25 definitions, `tls_platform_ppc.c` 10, `tls_platform_dvd.c` 1, `tls_platform_host.c` = the
ONE file that includes a host header, `platform_test.c` = 91 vectors, **tracked** — unlike the retrofit's
`build/be_test2.c`, which is under a gitignored directory), **`tools/port_platform.py`** (compile 4/4 → run the
vectors → link → print `baseline = RESOLVED + still-missing` with `NEWLY undefined` as its own line) and
**`tools/port_symusage.py`** (ONE CALLED-vs-referenced classifier that `port_defsym.py`, `port_link_split.py` and
`port_platform.py` all import — a prototype is not a call). Two habits came with them: **a decompiled `asm` body is
available work, so classify a missing symbol by PROVENANCE before pricing it** (`port/generated/asm_inventory.tsv`
plus a definition scan of `src/`), and **put guest objects in guest memory** — a context on the host stack cannot
round-trip through a 4-byte guest pointer word.

**AP-EY added the endianness pass 2 and completed the data layer**: `tools/port_endian_typed.py` (the
typed guest-pointer VARIABLE class — `*v` / `v[i]` — run automatically by `port_endian.py --out`, with its own
`rewritten + refused + byte == census` and a per-site refusal list), the SIGNED accessors `tls_bes16/bes32_ld/st`
in `port/include/tls_be.h` (an accessor that returns the unsigned type makes `if (*(s16 *)p < 0)` always false),
`build/be_test2.c` (18 vectors, compiled and run) and **`tools/port_defsym.py --map <symbols.map> --rsp <file>`**
(the data layer — **it refuses to place a CALLED symbol**, because a symbol map answers "where is it" for CODE
too). Two habits came with them: **run a transform on its own output** (0 further sites is the cheap completeness
proof) and **cross-check a name's embedded address against the symbol map** (11 agree / 0 conflict is a validation,
not a trust).

**AP-EX added the endianness tooling**: `tools/port_endian.py` (`--scan` / `--out <dir>`, the retrofit
transform), `port/include/tls_be.h` (the guest-memory access contract), `tools/port_build.py --be`
(force-include it; `--src port/generated/c_only_be` is the transformed tree) and `build/be_test.c`-style
vector checks. The rule that came with it: **a mechanical source transform must print
`rewritten + refused + byte == census`** — the 69 refusals its first run had were one shape and would have
shipped as silent byte-order bugs.

**AP-EW added the hold tools**: `docs/apdz_tools/hold_retest.py` (`on` installs every DISPATCH hold, `split
<gate log> [--write]` keeps what the gate dispatched and re-holds the rest with the new measurement; asserts the
two manifest copies agree) and `docs/apdz_tools/hold_cause.py` (the static screen, with `--set enabled` as its own
CONTROL - run it there first, because a screen that flags rows that dispatch is not a verdict). **A tool that
toggles "every HELD row" must read WHY**: `0x801F43E8` is a for-cause hold and installing it costs 974 disagreeing
calls in 80 s.

**AP-EV added no tool, and that is a finding**: the batch mechanism (price, emit, per-ROW diff against `HEAD`,
900-frame armed filter, gate, hold, RE-GATE) took the last appendable function with the tools already on disk. What it
did add is one FIX in `tools/port_emit_pieces.py` (the indexed `psq` forms: `upd = a if kind.endswith('ux') else None`)
and one HABIT: **diff the bodies per ROW against `HEAD` after any re-emit, because `reemit_row_check.py` only proves
disk == a fresh emit, not disk == what shipped** (`git show HEAD:port/native/<file>` + a brace-matched per-function
compare).

**New tools AP-ET added:** `docs/apdz_tools/cr0_apply.py` (the PLAN applier — a list of `(file, 1-based line, exact
expected text, replacement)` entries, refuses a file on any anchor mismatch, records before/after SHA-256 in
`logs_ap/cr0_apply_record.json`; plans are `docs/apdz_tools/cr0_insert_plan.py` … `plan5.py`), `recomp/tls_native_cr.h`
(`tls_cr0_s32` / `tls_cr0_u32` / `tls_crn_s32` — the chunk's compare shape, for hand-written bodies), and
**`TLS_NATIVE_LEAFREGS=1`** in `recomp/host_runner.c` (CR compared at every LEAF row's exit, which the piece path never
covered; `native_regs.ps1 -ExtraEnv "TLS_NATIVE_LEAFREGS=1"` prints `[NativeLeafCR]` summary + per-row lines).
**AP-EU fixed `tools/port_emit_batch.py`'s body-stamp guard** (it accepted only one exact stamp string in the first 400 chars and rejected an emitter-written file whose header used the older words, so a 23-row append silently came out as 0 rows with exit 0; it now accepts either stamp and scans to the first `#include`). Also AP-ET: `docs/apdz_tools/cr0_sites.py <pc> …` (the body's numbered lines + the piece's CR sites, for a placement plan) and the plans `docs/apdz_tools/cr0_insert_plan.py` … `plan11.py`. Still useful: `tools/native_seq.ps1` (a short charge-ON probe that prints the `Seq:` trace and the guest `abort()` count
— a PROBE, not a gate; the abort count is a constant, so read the trace).

## Traps (all measured)

**THE REFUSAL MAY NOT BE WHERE IT LOOKS — AND THE CHECKER CAN BE THE ONE THAT IS WRONG.** **A LINEAR HAZARD WALK
CANNOT MODEL A BRANCH.** **`REC0`/`DEST_FIRST` LISTING A MNEMONIC IS NOT AN ARM.** **A ROW THAT DISPATCHES IS NOT A
ROW THAT EXERCISES ITS MECHANISM** — and its inverse: **a row that dispatches 117 million times is exercising the
WRONG mechanism**. **A CAPTURE THAT ARMS AND ENDS SYMMETRICALLY CAN STILL HAVE CAPTURED NOTHING.** **A STREAM
COMPARISON OF TWO EMPTY STREAMS PASSES FOR FREE.** **A SHARE RANKS A FUNCTION; ENTRY REACHABILITY DECIDES WHETHER A
ROW CAN TAKE IT — AND THE SHARE IS USUALLY THE LOOP, SO CUT AT EVERY CONTINUATION** — and AP-EL's addition: **the
TAIL piece carries the traffic, so the last cut is the most expensive one to get wrong** (`0x8004CEBC` 133 400 vs
`0x8004CD5C` 6 008). **A SIZE-ONLY BATCH BUYS BRANCHES THE CONTENT NEVER TAKES.** **A 900-FRAME NON-DISPATCH IS NOT
YET A HOLD — and it OVER-COUNTS about 5×.** A ROW THAT NEVER DISPATCHES IS NOT COVERAGE. **A CHARGE FIX IS A
TIMELINE FIX** — and **a ZERO OR ±2 charge delta is a measurement**. **A CREDIT ARMED BY A ROW'S SHAPE IS NOT ARMED BY
THE CALL** (AP-EN: `lr_slot >= 0` says the row CAN return, not that it DID), and **a moved frame table with the
references unmoved is a real, reportable outcome — not a reason to re-record, and not a pass by itself**. **A FIX AT
THE FOUR PLACES A DEFECT WAS SEEN IS NOT THE MECHANISM'S SCOPE** (AP-EE guarded the FP loads/stores it had caught;
the chunk guards 70 mnemonics at 353 209 sites). **A LATENT THE GATE CANNOT SEE IS MEASURED WITH A COUNTER, NOT A
PICTURE** (190 M calls at 0 register disagreements while 162 rows shipped an incomplete guard). **A BARE
`tools/invariant.ps1` ARMS NOTHING** — export the five `TLS_NATIVE_*` vars, or the run is a different timeline that
fails plausibly. **A CHARGE DELTA MAY BE PURE ATTRIBUTION:
prove it with the frame block total — and AP-EL's sharper form: prove it with the frame block total AT EVERY SAMPLED
FRAME, because one row's schedule shift lands on exactly one of them (`f2790`, −19) and moves the content hash.**
AN UNCONDITIONAL CREDIT IS NOT THE SAME RULE AS A BUDGET-TESTED ONE. **A `SELFDC`/`blocked` test must read the
REACHABLE set.** **A CONDITIONAL `bclr` IS AN EXIT *AND* A FALL-THROUGH.** **PRICE THE PIECE COUNT AGAINST THE
SHARE.** **`[NativeIndirect]` IS NOT A METER OF UNMIGRATED WORK.** WHEN A REFERENCE MOVES, MEASURE THE PICTURE, NOT
THE HASH. `TLS_NATIVE_REGS=1` ALONE ARMS NOTHING — the comparison needs `TLS_NATIVE_CHECK`. A FIXED EMITTER DOES
NOT REWRITE THE BODIES ALREADY ON DISK. **THE EMITTER CAN BE WRONG TOO — AND SO CAN THE PLANNER, THE SYMBOL TABLE,
THE HAZARD TRACKER AND THE CHECKER.** A FABRICATED lr IS ALSO A STORE. THE TRACE PATH MUST BE RELATIVE. A
COUNTED-LOOP HELPER CHARGES ONCE AT ITS HEAD. A ONE-ROW GATE IS THE CHEAPEST BISECT AND IT IS DECISIVE — AP-EL's
`0x8004CEBC` alone was that row. A 2 100-frame check is not the gate (the popup is 3 500). **A GATE IS ONLY A GATE
ON A QUIET HOST.** A DETERMINISTIC POPUP MOVE IS NOT HOST NOISE. A WRAPPING `rlwinm` (MB > ME) IS NOT AN EMPTY
MASK. **THE GX FIFO IS THE GUEST'S OUTPUT AND ONLY `gx_pipeline_feed_byte/feed_bytes` SEE ALL OF IT.** **`dcbt`/
`dcbtst` ARE no-ops; `dcbf`/`dcbi`/`dcbst`/`icbi`/`dcbz_l` AND ~95 sprg/spr MNEMONICS ARE
`ppc_fallback_instruction` — a NO-OP THAT ENDS THE BLOCK AT `pc+4`.** **A PLAN ANNOTATION THAT MEANS TWO THINGS WILL
BE MISREAD: `YIELD` covers back edges AND fallbacks.** **A SELF-RECURSIVE REGION ROW'S `r1` DISAGREEMENT CAN BE THE
PROBE'S OWN STOP RULE, NOT THE BODY** — AP-EM: `s.pc == entry_lr` fires on a **NESTED** return when the dispatch's
lr is a label inside the row's own region, so the oracle stopped k frames too deep while the body ran its own exit;
the fix is `&& s.gpr[1] >= s_probe.sp_entry` (our epilogue has restored r1, a nested return has not), and it took
122/176 → 0 with the frame total bit-identical and 0 pre-existing rows changed. **The brief's "planner rule or body
rule" was a false dichotomy — the instrument was the defect.** And the corollary, measured again: **a 900-frame
window does not even reach a row that dispatches 174 times in the gate** (`0x800D4280` took 0 calls at 900).
**A row whose back edge hands its head back INTO ANOTHER PIECE can dispatch
10^5 times with every instrument clean and still move a reference frame** (AP-EL: `0x8004CEBC`). `[NativeLeak]`
PRINTS ONLY ON A LEAK — its absence is the zero. A yielding row is exactly one dispatch; `_yield` keeps the
callee's lr on a suspension; `stwux/stwu/lwzu/stbu/lbzu/psq_lu` update rA **and so do `sthux`/`sthu`**; a record
form sets CR0; `mtctr + bdnz` leaves CTR = count − passes and a rendered `bdnz` MUST emit its `--cpu->ctr`;
`ret:<off>` is entry-relative; `-is` immediates are high-half; byte access via `mem_read8/mem_write8`; `lfs/lfsx`
and every single-precision RESULT write BOTH `fpr[d]` and `ps1[d]`; `psq_l` writes ps1; `fcmpo` writes CR0 AND
FPCC; `sraw/srawi` and `addic` write XER[CA]. **Paired-single ops must call the core's `ppc_ps_*` helpers by their
exact names.** **A "GUARD" IN THE CHUNK MAY BE A REGISTER WRITE.** **A REFUSAL NAMED AFTER A VALUE IS USUALLY A
DECODE, NOT A TABLE.** **A MANIFEST COMMENT IS NOT A ROW.** **A C CAST IS NOT THE CHUNK'S CONVERSION WHEN THE CHUNK
IS MODELING THE FPU.** **`coverage.tsv` IS A FUNCTION-ENTRY CENSUS AND IT CANNOT SEE CONTINUATION PCS.** **A
NON-ENTRY PIECE THAT NEVER WRITES lr RETURNS THE DISPATCH lr.** **"EVERY INSTRUMENT CLEAN" IS NOT
"ATTRIBUTION-NEUTRAL"** — and AP-EL's refinement: **the frame block total per sampled frame IS attribution-neutral,
and it predicts the content hash (nine builds: 321 019 at f2790 ⇔ `54CB46BD…`)**, so it is the cheapest apex
instrument the project has. **NEVER BISECT WITH A HAND-ROLLED REPLICA OF THE GATE** — `tools/gate_once.ps1` is not
one: it runs `tools/invariant.ps1` verbatim. **A DEBUG PRINT'S OWN CONDITION CAN LIE.** **`tools/native_check.ps1`
DOES NOT ARM `TLS_NATIVE_REGS`.** Sandbox: `Move-Item` to `build/` where `Remove-Item` fails. Carried:
`--blocks 0` = UNLIMITED and unusable; the handover must be 1 680; if `git status` shows files you did not edit,
stop. **A HOLD CHANGES THE MANIFEST, SO FINALIZE HOLDS BEFORE THE GATE.** **(gg) A COUNTER THAT CANNOT DISTINGUISH ROW
SETS IS NOT AN INSTRUMENT** — AP-ES: the 20 `abort()` calls are in the ACCEPTED gate, in the all-18 gate and in the
all-18-HELD gate, so AP-ER's "abort counter bisect" was reading a constant; check a new detector against the accepted
state before you trust its number. **(hh) A LAZY REGISTER CAN READ 0 DISAGREEMENTS BY COINCIDENCE** — `0x80490EA0`
omitted `cmplwi`'s CR0 write and the accepted gate's ambient CR0 matched on every call; when a run diverges, READ the
`[NativePiece] … ** register file disagreed on N call(s), first=<reg> **` line before you bisect a batch (AP-ES: it
named the cause on both diverged runs and the fix made the build 3/3 attempt-1 PASS). **(ii) A `u32` BYTE COUNTER
WRAPS AT 4 GiB AND READS EXACTLY LIKE AN INERT ARM** — 4 297 972 356 compared printed as 3 005 060; treat a
suspiciously tiny "byte(s) compared" as a counter question first. **(jj) A BATCH CAN EXPOSE A LATENT DEFECT IN A
PRE-EXISTING ROW** — AP-ES's batch signature was perfect (0 pre-existing rows changed, frame table bit-identical) and
it still could not land until an old row's wrong CR0 was fixed; the batch is not always the thing that is broken.
**(kk) AN INSTRUMENT'S SCOPE IS WHERE IT IS CALLED, NOT WHAT IT CHECKS** — AP-ET: the register comparison compares CR
correctly and could not see 36 leaf rows, because the chassis only calls `tls_native_verify_piece` for `pc` rows; before
trusting "0 disagreements", ask which PATH the instrument is on (and `TLS_NATIVE_LEAFREGS=1` now covers the CR half of
the leaf path). **(ll) A BRANCHLESS GUEST SEQUENCE MUST BE WRITTEN BRANCHLESSLY, AND A LADDER MUST STOP AT THE MATCH** —
AP-ET measured both on itself: `0x80695AD0`'s three `cmpwi` all execute before any test (writing them inside the `if`s
left CR6/CR7 stale, 1 417 of 27 115 calls), and `0x80072914`'s six-deep `cmpwi` ladder stops at the compare that matched
(the first version kept writing, 52 661 of 52 661 wrong); the new leaf counter caught both in one 77-second run.
**(mm) AN AUDIT'S REGEX IS AN INSTRUMENT TOO** — `cpu->cr =` inside the body missed 11 rows whose write lives in a
helper; the class was 46, not 58. **(nn) `price_fns.py` READING 0 REFUSALS DOES NOT MEAN THE BATCH CAN RE-EMIT** — all
48 owning functions priced clean and `port_emit_batch.py` refuses a hand-written body by design (AP-DG), so the cheap
path was the plan applier. **(oo) A CR FIX IS INVISIBLE TO THE GATE WHEN THE AMBIENT VALUE MATCHES** — AP-ET's landing
moved the ledger by 0 with 0 rows changed and 0 differing frames; the counter is the measurement, the gate is the
attribution proof (AP-EP's shape, now with a runtime counter instead of a text one).
**(vv) AN INDEXED `psq` FORM IS NOT AN UPDATE FORM** — AP-EV: `tools/port_emit_pieces.py` chose the indexed branch with
`if kind.endswith('x')` and then set `upd = a` for every `*x` kind, so `psq_lx` and `psq_stx` (180 + 176 sites) wrote
`rA = EA` where the chunk writes nothing; the D-form arm (`psq_lu`/`psq_stu`) was right, so the table looked tested for
six batches, and **no body emitted since AP-CG had ever contained an indexed `psq` site** — the first one that did
(`fn_8022DD1C`, 306 wrong lines) was named by the 900-frame filter in one run (`0x8022F9D4 … first=gpr1`, 1 call)
because the piece path DOES compare `rA` at a `pc` row's exit. **Price a table's arms against the SITES, not against
the rows that exist** (AP-EQ (cc) on the emitter's own update family). **(ww) A ROW IS ONLY DISPATCHABLE WHERE THE
GUEST LANDED ON A BLOCK BOUNDARY, AND AN UNMIGRATED PREDECESSOR CHAINS IN-BLOCK** — AP-EV: 56 of 69 landed rows never
dispatch because the function's ONE caller (`0x8022D718: bl 0x8022DD1C`) is in the SAME chunk and the recompiled code
chains into it with a `goto`, so the entry pc is never handed to `dolrecomp_dispatch_replacement`; the pcs that DO
dispatch are the call-RETURN addresses (`0x8022DE08` 258 935, `0x8022FAB4` 258 935 — the same number). **An entry row's
dispatch census therefore measures its CALLER**, and "0 call(s) in a 3 520-frame gate" is TWO diagnoses with different
prices: the content never takes the path, or the predecessor never breaks the chain (and only migrating the
predecessor un-holds it). Every AP-EV hold note now says which. **(xx) A "REFUSED" HEADER NOTE IS A STANDING
DEFECT** — AP-EV: `fn_8022DD1C.c` claimed "38 pieces are REFUSED … the multi-exit shape the manifest cannot express
yet" for eleven sessions and `price_fns.py` reads **82 of 82 pieces, 0 refusals**; the batch took every one of them in
one run. Re-price the note before you believe it (AP-EQ (bb), third time).
**(yy) A HOLD IS A MEASUREMENT AT A TIMELINE, SO IT EXPIRES - AND RE-TESTING THE WHOLE SET COSTS ONE GATE** -
AP-EW: 335 commented rows, two gates, the answer is **0 of 319 installed rows dispatch** with the ledger
BIT-IDENTICAL (not merely "no new rows appeared"), so the class's remaining lever is content/mechanism, not
another install; a stale hold and a content hole are indistinguishable from the note alone. **(zz) "HELD,
measured" IS TWO DIFFERENT NOTES** - 206 of AP-EW's 210 are dispatch holds (safe to install: 0 dispatch, nothing
changes) and 4 are holds FOR CAUSE, and installing `0x801F43E8` put a **known-broken** body back into the
timeline: **974 disagreeing calls, `first=fpr1`, 1 348 differing bytes** in an 80-second armed filter (its own
note already said so: "hands the probe SENTINEL back to the chassis as a return address"). A third case exists:
a note that says HELD while its row is ENABLED and dispatching (`0x80074FA4`, 80 219 probes) - the note is
history, the row state is the fact. **(aaa) A STATIC EXPLANATION OF A HOLD NEEDS A CONTROL ON THE ACCEPTED
SET** - AP-EW's classifier reads SUBSUMED/CONTINUATION/PREDECESSOR for 230 of the 335 held rows, and the same
classifier over the 2 259 ENABLED rows (every one of which dispatches) flags **362** of them: a region body
overruns piece boundaries and a row still dispatches when the guest reaches its pc from outside that region, so
"another body also covers this pc" is a CO-OCCURRENCE, not a cause. Run a screen on the accepted set before
believing it, and never write its verdict into the record as a cause.
**(bbb) COUNT A TRANSFORM'S REFUSALS AND MAKE THEM AN IDENTITY** - AP-EX: `rewritten + refused + byte ==
census` (934 + 10 + 73 == 1 017) turned "the transform handles the tree" into a checked claim, and the first
run's 69 refusals were **one shape** (a bare `&symbol` operand) that would otherwise have shipped as 69 silent
byte-order bugs. **(ccc) A SCAN'S HEADLINE IS NOT THE WORK** - 1 017 pun sites is **944** real ones (73 are
byte accesses, which have no byte order) and **603 of them are WRITES**, so a macro/expression rewrite cannot
do it at all; measure the lvalue/rvalue split before choosing the mechanism. **(ddd) A RETROFIT'S PROOF IS
THE PASS RATE IT PRESERVES** - 934 rewrites in 277 files with **990/990 still compiling** is the only evidence
that a mechanical source transform is faithful, because the untransformed tree also compiles and also runs.
**(eee) A TRANSFORM'S CENSUS IS A REGEX, AND A REGEX WITH A HOLE IS A SILENT MISS** - AP-EY: pass 1's `PUN` had
no `const`, so `*(const u32 *)…` sites were never counted, never rewritten and never refused **while the identity
`934 + 10 + 73 == 1017` was satisfied**; accepting the qualifier took the census to **1 140** and the rewrites to
**1 051**. An identity proves the transform handled what it SAW - never that it saw everything. **A SECOND
DERIVATION IS THE ONLY INSTRUMENT FOR THAT** (enumerate the shape by hand in a scratch scan and compare); it also
caught pass 2's own miss (`const u16* table;` dropped because the declaration detector required the statement to
begin at the type). And the same hole is in **every tool that shares the regex** - the build's pun scanner reads 75
on the transformed tree for exactly the same two reasons. **(fff) A STATEMENT TRANSFORM'S COMPLETENESS HAS A CHEAP
PROOF: RUN IT ON ITS OWN OUTPUT** - 0 further rewrite sites (plus the refusals and byte sites it declined) says the
rewrite is total over the census; a pass rate only says the output compiles. **(ggg) A SYMBOL MAP ANSWERS "WHERE IS
IT" FOR CODE TOO, AND PLACING A CALLED SYMBOL MAKES THE LINK SUCCEED AND JUMP INTO NOTHING** - AP-EY's first
`--map` run placed **198 of the 225 CALLED** symbols, i.e. a link that "succeeds" at 38 undefined by pointing 198
call sites at the guest's UNCOMPILED code. **Classify by USAGE before you place anything**, and print the
classification as an identity. **(hhh) AN ACCESSOR THAT RETURNS THE UNSIGNED TYPE TURNS A SIGNED COMPARISON INTO A
CONSTANT** - `tls_be16_ld` is `u32`, so `if (*(s16 *)p < 0)` reads as `if (0xFFFFu < 0)`: always false, and no
warning. **(iii) A GUEST POINTER IS 4 BYTES AND A HOST POINTER IS 8** - `*(T **)p` in this tree is **296 sites
(193 reads / 103 writes)** whose write form **corrupts the next guest word**, and it was invisible to
both endianness censuses AND to the build's pun scanner for three sessions of "the retrofit is 92 %
done". **Landed as pass 3** (`tools/port_endian_ptr.py`): 296 = 193 + 103 + 0 refused, fixed point 0,
990/990. Two lessons travel with it: **count a class nobody's regex can see by ENUMERATING THE SHAPE BY
HAND** (that is how all three of AP-EY's census holes were found), and **the census must exclude another
pass's sites** - pass 3's first run counted 89 single-`*` casts and reported 385 sites for a 296-site
class.
**(kkk) A PROTOTYPE CONTAINS A CALL'S CHARACTERS** - `src/OSMemory.c` declares
`extern void __OSErrorTable(void);`, a WRONG declaration of a DATA symbol, and `re.search(name + r'\s*\(')`
classified it as CALLED for two sessions — so the identity `578 = placed 350 + CODE 225 + unresolved 3` was
really `578 = 351 + 224 + 3`, and the platform layer would have been asked to write a function that is 17
pointers at 0x807CB2B0. **The test lives in ONE module now** (`tools/port_symusage.py`), because a hole fixed
in one of two tools that share a regex is still a hole. **(lll) AN IMPLICIT DECLARATION TURNS A DOUBLE INTO AN
INT AND THE TREE STILL COMPILES 990/990 WITH IT** - `__fabs` has no prototype anywhere (MWCC supplied it as a
builtin), so all three call sites compiled to `cvtss2sd %xmm0,%xmm0 ; call __fabs ; cvtsi2ss %eax,%xmm0`,
reading the double return out of **EAX as an integer**; the fix is a DECLARATION in the build's force-include
(`port/include/tls_port_types.h`), and the `objdump -d` after it reads `cvtsd2ss %xmm0,%xmm0`. **A pass rate
cannot see this class**, and the same hole read `PPCMfl2cr()` as `0xffffffff80000000` in the platform layer's
own first test. **(mmm) A GUEST POINTER IS 4 BYTES — INCLUDING IN NEW CODE** - `*(OSContext**)0x800000D8` is
AP-EY's pass-3 class reappearing inside the platform layer and taking 0x800000DC with it; every guest word is
now `tls_guest_ld32`/`tls_guest_st32`. **(nnn) THE SDK INCLUDE SET CANNOT SHARE A TU WITH A HOST HEADER, AND
`SetTimer` IS A WIN32 NAME** - `include/types.h` owns `memcpy`/`memset` with a u32 count, so `<windows.h>` and
`revolution/os.h` cannot coexist; hence one host-header file, three local byte helpers, `tls_alarm_set_timer`.
**(ooo) A DECOMPILED ASM BODY IS THE SPECIFICATION, INCLUDING ITS ASYMMETRY** - `OSSetCurrentContext` puts
0x2000 in **srr1** but only raises **MSR[RI]** on the FP-available branch and clears **MSR[FP]** on the other;
the symmetric model is wrong and the test that assumed it failed on the asm's own arithmetic. **(ppp) A LAYER
MUST COUNT ITS OWN DEPENDENCIES SEPARATELY FROM THE CENSUS'S** - 3 SPR accessors and 1 data symbol were needed
by TRANSCRIBED bodies, were never in the 228, and would have been invisible in `resolved 37 / still-missing
191` had the tool not printed `NEWLY undefined: 0` as its own line.

## Definition of done for the session

One of: **a HELD-piece mechanism that lands rows with proof** (the appendable tail is EMPTY, so there is nothing
else to batch), **the 113 unproven rows exercised**, or **Phase 1's link target** — plus, for any batch: gate PASS with
`--check-rows` clean under `TLS_NATIVE_CHARGE=1;TLS_NATIVE_CHECK=1;TLS_NATIVE_SELFTEST=1;TLS_NATIVE_LEDGER=1;
TLS_NATIVE_REGS=1`, **zero `[NativeCheck]` of every kind**, no `[NativeLeak]` line, `[NativeMem] … 0 differing
byte(s)` and 0 non-RAM calls, **`[NativeFifo]` with a NON-ZERO `stream(s) compared` and a non-zero byte count
whenever a FIFO row is in the batch, and its `differing` at 0**, charge = ledger (and ANY charge delta explained
line by line against the previous gate's ledger — with the **frame block total at every sampled frame** as the
tie-breaker for attribution vs a timeline move), `[NativePiece] … 0 wrong register file` with the `register file
compared on every call: YES` line present, the references as currently recorded in `tools/invariant.ps1` (handover
1 680, popup `A81F3E35…`, content `54CB46BD…`, save 1 348 992 / 29 344 B), a binary hash in
`logs_ap/exe_batch<N>.sha256`, reconcile clean (`python tools/port_reconcile_rows.py`), `port_row_evidence.py
<gate log>` reporting no undispatched enabled rows, an armed register check whose row count did not grow (it is 0), and
**for a CR/register class an armed `TLS_NATIVE_LEAFREGS=1` run that reads 0 disagreements on every row you touched**,
and a control run first **with nothing else running while the gate is in flight**. If a row is held or a
mechanism's branch is unexercised, prove it with the counter and put the measurement inline in both manifest
copies **and in the handover**. If a row dispatches only a handful of times, say the number (AP-ET's smallest was
`0x80069060` at **57**).

**For a PHASE 1 change the proof is the compile pass rate and the census identity, not a picture — and it must
state what it refused and what it did not place.** AP-EZ's shape, which is the template: `python
tools/port_platform.py` must read `4/4` units compiling, `N passed, 0 failed` vectors, the link's distinct
count with its **provenance split** (A transliteration / B C-in-excluded / C asm-in-excluded / D no body), and
the identity **`baseline = RESOLVED + still-missing` with `NEWLY undefined` printed as its own line**;
`port_build.py --be` must still read **990/990, 8 excluded**; and the write-up must name every symbol that was
**refused** (and the model consequence — AP-EZ: alarms never fire, `OSLoadContext` is fatal), every symbol that
was **not placed** (`_stack_addr`/`_stack_end`/`_SDA_BASE_`/`_SDA2_BASE_`/`WinMain` — boot parameters, whose
default is 0 and whose consumers all check), and every symbol the change **introduced and supplied itself**
(AP-EZ: `PPCMtdec`, `PPCMffpscr`, `PPCMtfpscr`, and the data symbol `WaitingQueue_807D1030`).
**No gate is owed for a Phase 1 change** as long as no runner byte moves — and if one does, the batch rules above
apply in full.

