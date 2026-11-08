# TRACK B — NEXT SESSION (paste as the first message of the session)

> Previous brief: `git log --oneline -- docs/NEXT_SESSION_TRACK_B.md`. Read `DEEPSEEK_HARNESS_HANDOVER.md`
> §5c.46 **AP-EK** first (**A 47-ROW PIECE-COUNT SLICE MOVED A REFERENCE FRAME WITH EVERY ROW INSTRUMENT CLEAN** —
> content frame `54CB46BD…` → `65517FCF…` (luma 38.20 → 37.86) on a **−19-block** frame total while 0 wrong
> pc/lr/drain/register file, 0 differing bytes and 0 FIFO differences said the rows were perfect; NOT SHIPPED, the 47
> rows removed, the binary restored **bit-identically** to `239C654B…`, and a control gate PASS attempt 1 to prove the
> host was quiet. **"Every instrument clean" is not "attribution-neutral" — read the frame block total even when
> everything else is zero, and bisect with the GATE, never with a replica: a hand-rolled single-attempt replica gave a
> third picture for the same build**), then **AP-EJ** (**THE `blr` FAMILY WAS NOT A SYMBOL CLAMP** — it was the
> "non-entry piece with no `mtlr`" refusal, and the rule was refusing *the exact datum the probe expects*: the oracle
> always runs with `s.lr = TLS_ORACLE_LR` (`host_runner.c:638`), so `expected = entry_lr` (`:1261`) = what
> `return cpu->lr` reports; two functions taken, 3 rows shipped and 1 HELD at 0 calls, **and the tail piece dispatched
> 206 230 times against 75 775 at its entry** — the refused piece was the one with the traffic. Also the tool truth:
> **`coverage.tsv` is a FUNCTION-ENTRY census and cannot see continuation pcs at all**), then **AP-EI** (**`ps_neg` IS
> NOT A CORE HELPER, and `(f32)x` IS NOT ITS CONVERSION** — the chunk defines the paired-single sign forms on its OWN
> single-precision bit model (`dolrecomp_ps_to_bits` IS `dolrecomp_f32_to_bits`, which TRUNCATES toward zero and
> FLUSHES denormals while a C cast rounds to nearest), so the body prelude now carries those two functions verbatim;
> two rows for 0.091 %, charge delta 0, frame total bit-identical — and the 900-frame check dispatched one of them
> **zero** times against 862 812 in the gate), then **AP-EE** (THE `bc` REFUSAL WAS A DECODE — the four-literal branch
> table (12/4/16/18) was standing in
> for DolRecomp's **four-bit BO decode** (0x04 CTR-ignored, 0x10 CR-ignored, 0x02 invert, 0x08 CR polarity, 0x01 hint
> dropped), so BO=13 is `bt` and BO=5 is BO=4; `memcpy` 0.322 % taken as **one region** for **charge delta 0** with the
> frame block total bit-identical — **and the defect the register file caught: the chunk's FP "guard"
> `ppc_fp_available_inline` is not a test, it is `cpu->msr |= 0x2000`** (it forces `MSR[FP]` on and never fails), so a
> body that omits it diverges on exactly the calls that enter with FP disabled — 6 of 502 139 for `memcpy`, with pc,
> lr and every store agreeing), then **AP-EH** (THE FALLBACK FORM — `ppc_fallback_instruction` is a **no-op that ends
> the block at `pc+4`**, not the ILLEGAL exception this brief used to claim; six rows for 0.742 %, and **the emitter bug
> the register file caught**: a fallback arm keyed on the plan's YIELD set also matched a `bdnz`, so the loop lost its
> condition and `--cpu->ctr` and the row dispatched 117 514 658 times in 900 frames), then **AP-EG** (the `cls none`
> slice — the last "excluded class" turned out to be a PLANNER WORD, not a mechanism: 13 rows, 12 dispatch, charge
> +2, frame total bit-identical), then **AP-EF** (the second free-row slice and the finding that **the free seam is
> UNDER 1 %, not the 4.5-5 % this brief carried**; 134 rows, 124 dispatch, 10 held), then **AP-ED (BATCH 3)**, **(BATCH
> 2)** (the `store_hazard` TRACKER defect), **(BATCH 1)** (the deferred FIFO feed), **AP-CH** (size-only tail, 31 %
> hold), **AP-CG** (paired-single + a symbol-table defect), **AP-CF** (a *conditional* `bclr` terminated a region).
> **What they learned that must not be re-learned:** (a) **a SHARE ranks a function; ENTRY REACHABILITY decides
> whether a row can take it** — and the sharper form AP-EH measured: **the share is the LOOP, not the function**
> (`fn_805ED2C0`'s entry took 2 227 calls, the pc its first cache op hands over to took **2 374 656**), so cut a piece
> at every continuation or the batch reports a 500× under-count; (b) **a row can dispatch a hundred thousand times and
> never take the branch it was built for** (GXBegin: 63 478 dispatches, 0 bytes); (c) **THE REFUSAL MAY BE IN THE
> HAZARD TRACKER, NOT THE TABLE**; (d) **`REC0` LISTING A MNEMONIC IS NOT AN ARM**; (e) **price the piece count against
> the share BEFORE emitting**; (f) a conditional `bclr` is an exit AND a fall-through; (g) **the fallback bucket is not
> the cache ops**: 377 occurrences over ~100 mnemonics, mostly `mtspr`/`mtsprg*`/`mfspr`/`mthid0`; (h) **A 900-FRAME
> NON-DISPATCH OVER-COUNTS HOLDS ABOUT 5×** (45 of 134 at 900 frames vs 9 at 3 520); (i) **A ROW WITH NO EMITTER WORK
> IS NOT FREE OF CHARGE** — the four `inline` rows of AP-EF carried +317 812 while two pre-existing rows lost −155 786,
> and the proof of neutrality is the FRAME BLOCK TOTAL; (j) **A SELF-RECURSIVE REGION ROW CAN DISPATCH WITH A WRONG
> `r1`** (`0x800D4280`, 122 of 174 calls, held); (k) **THE GATE IS ONLY A GATE ON A QUIET HOST** — measured two-sided on
> one binary; (l) **A PLAN ANNOTATION THAT MEANS TWO THINGS WILL BE MISREAD** — YIELD covers both back edges and
> fallbacks, and the emitter was wrong for exactly that reason until the fallback got its own `FALLBACK` line; (m) **A
> "GUARD" IN THE CHUNK MAY BE A REGISTER WRITE** (AP-EE: `ppc_fp_available_inline` sets `MSR[FP]` and returns true, so
> omitting it diverges only on the calls that enter with FP off — invisible to the stores, visible to the register
> file); (n) **A REFUSAL NAMED AFTER A VALUE IS USUALLY A DECODE** (AP-EE: BO is four bits + a hint, not twelve
> mnemonics — copy the decider out of `dolir_builder.c`/`emitter.c`, never add the next literal); (o) **A MANIFEST
> COMMENT IS NOT A ROW** (`# ---- memcpy (0x800062F8 …)` sat there with no row under it, which is why the board kept
> calling `memcpy` "already partially migrated"); (p) **A DEBUG PRINT'S OWN CONDITION CAN LIE** (`reg_bad >= 500 ||
> reg_bad >= 300` is `>= 300`, so the msr mismatch printed as an out-of-bounds `gqr100` and cost a wrong diagnosis).

You are **Track B** (native PC port) for *Project The Maybe(Not) Last Story*. Workspace
`G:\Program\Project The Maybe(Not) Last Story`, branch `track-b`. The destination is a native x86-64 build
from decompiled C, not a faster static-recompilation runner.

## The one-sentence state

**The accepted state is 2 108 rows — gate PASS attempt 1 on a quiet host (`logs_ap/gate_b60_apej2.log`, the re-gate
AFTER the AP-EJ hold) at popup `A81F3E35…`, content `54CB46BD…`, handover 1 680, save 1 348 992 / 29 344 B — with
`[NativeCharge]` 45 108 355 = `[NativeLedger]` (188 542 701 calls), 3 535 416 744 bytes compared / **0 differing /
0 non-RAM**, no `[NativeLeak]` line, the register file compared on every one of the **175 565 751** piece calls with
**0 disagreements**, `[NativeCheck]` **0 of every kind**, **2 108 pcs probed for 2 108 rows** (no undispatched enabled
row), and `[NativeFifo]` proving the GX stream is a first-class observable: **394 444 272 pipe stores deferred,
27 610 805 streams over 1 257 148 906 bytes, 0 differing, 0 length skew** — **24.13 % of sampled dispatches fully
migrated / 39.98 % with some piece migrated (49.77 % / 82.44 % without the guest idle loop)**.**

## State you inherit (verify, do not trust)

| item | value |
|---|---|
| runner | **2 108** enabled manifest rows (230 commented: **113** `UNPROVEN (AP-DO)`, **117** held by measurement — 105 before AP-EF + its 10 + AP-EG's 1 + **AP-EJ's 1**), `port_split_bl.py --check-rows` clean **0 of 2 108**, binary **`239C654BF75F9A3CAF093B77084BEE50FD30F4CF061610EFEFCC871011EFBFAF`** (`logs_ap/exe_batch58.sha256`), 520 body files, 992 objects (linked), 137.45 MB |
| gate | **PASS attempt 1**, `logs_ap/gate_b60_apej2.log` — handover 1 680, popup **`A81F3E35…`** (luma 89.89, bright>250 0.0185), content **`54CB46BD…`** (luma 38.20, 0.00 %), save 1 348 992 / 29 344 B, reached Game. `logs_ap/gate_b62_revert.log` is a **second, independent PASS attempt 1 on the same bit-identical binary** (run after AP-EK's revert; it reproduced charge 45 108 355 / 188 542 701 probes / 175 565 751 piece calls to the digit) |
| gate log NOT to trust | **`logs_ap/gate_b61_piece.log`** is AP-EK's *failed* gate (the 47-row slice, content `65517FCF…`) and **`logs_ap/bisect_all_on.log`** is a hand-rolled replica attempt that did NOT reproduce the gate (content luma 116.35) — neither describes the shipped binary |
| counters | `[NativeCharge]` **45 108 355** = `[NativeLedger]` (188 542 701 probes), `[NativeMem]` 3 535 416 744 bytes / **0 differing** / **0 non-RAM calls**, `[NativePiece]` 175 565 751 calls, **0/0/0/0**, `[NativeSelftest]` PASS, `[NativeCheck]` 0, no `[NativeLeak]` line |
| `[NativeFifo]` | **394 444 272** write-gather-pipe store(s) deferred, **27 610 805** stream(s) compared over **1 257 148 906** byte(s), **0 differing**, **0 length skew**; 377 085 402 capture(s) taken. **A run whose `stream(s) compared` is 0 has proved the arm INERT, not that the form works** |
| charge | **45 108 355**, i.e. **delta 0 across AP-EJ as well as AP-EI and AP-EE**: per-row ledger diff against AP-EI's gate is **0 changed rows**, the three dispatched new rows (`0x800DC12C` 75 775, `0x800DC1C0` 206 230, `0x806180B0` 83 486) charge **0**, and the probe growth is **exactly** their sum (**+365 491**). **The frame block total is 37 884 596 for the FIFTH consecutive gate** — that is the invariant that separates attribution from a timeline move |
| `[NativeInline]` | 2 250 053 in-block calls, 6 752 832 dispatches absorbed, 15 916 suspended-without-writing-lr, **10 587 LEFT their chunk**, 79 958 stack words repaired |
| register check | **0 rows / 0 disagreeing calls**. `TLS_NATIVE_REGS=1` is in the gate env; the summary prints `register file compared on every call: YES (TLS_NATIVE_REGS=1) - 0 disagreements is a measurement, not an unarmed run`. **`tools/native_check.ps1` does NOT arm it — pass `-ExtraEnv "TLS_NATIVE_REGS=1"` (AP-EE)** |
| pixel A/B | `tools/ppm_diff.py a.ppm b.ppm [--crop x0,y0,x1,y1]` |
| held rows | **117 by measurement** (AP-DZ2 1, AP-EA's continuations, AP-EB's 32, AP-EC's 18, AP-CF's 3, AP-CG's 2, AP-CH's 40, **AP-EF's 10**, **AP-EG's 1**, **AP-EJ's 1** = `0x806181C0`, the chunk-boundary tail of `fn_806180B0`, 0 calls in a 3 520-frame gate). AP-EF's ten are two different measured facts: nine took **0 call(s) in a 3 520-frame gate** and **one was a defect** (`0x800D4280`, 174 dispatches, **122 wrong `r1`**) |
| latent | **two, both named.** (1) a **self-recursive region row** (`0x800D4280`, `bloom_renderExtractPass`, 728 B, one piece, three in-block calls to itself) dispatches with a stack-pointer disagreement while pc/lr/stores all agree, guard 84 blocks/call; `bclr_audit.py` reports 0 rows unaccounted for. (2) **every body emitted before AP-EE omits the chunk's FP guard**, and that guard is an **`MSR[FP]` write** (`ppc_fp_available` forces it on and never fails) — it diverges only if a row is entered with FP disabled, which no shipped row has hit (0 disagreements over 175.6 M calls), but any re-emit takes the fix |
| unproven (113) | still commented `UNPROVEN (AP-DO)`; AP-DY proved run length is not the lever. They need **targeted input or a save-state** |
| indirect (measured) | 7 281 900 indirect calls over 1 723 (site,target) pairs; migrated share **84.8 %**. **The census TOTAL does not shrink when a `dyn` row lands** — it is an lr-change instrument |
| dispatch-weighted progress | `python tools/port_progress.py --coverage`: **every piece migrated 24.13 %** (**49.77 %** without `SelectThread`, the idle loop at 51.5 %); **some piece migrated 39.98 %** (**82.44 %** without idle) |
| what is left, priced | `python docs/apdz_tools/dispatch_left.py [N]` — rowless 2 995 / 56.33 %. **The next decision is PIECE COUNT, not share**: `tex_bakeCharacterTexture` 0.092 % is **43 pieces**, `fn_8057D8C4` 0.073 % / 10, `fn_8049AA1C` 0.048 % / 4, `atoi` 0.040 % / 2 — take the LOW-piece functions in share order. **`memcpy` (AP-EE), `ps_neg` (AP-EI) and the `blr` family (AP-EJ) are DONE** — do not re-price them |
| `SelectThread` / `CXUncompressLZ` | 51.510 % (idle, needs no migration) / 2.839 % (entry-unreachable, AP-CF's measurement) — neither is work |

## Do first — one control run, and believe it before anything else

```powershell
pwsh -NoProfile -File logs_ap\perf\cadence_run.ps1 -Tag base_next38 -Frames 900
TLS_* is scrubbed by the script; take logs_ap/HOST.lock, delete it after, ONE tls_runner at a time
(Get-Process first). The accepted reference for this harness: frame 300 CPU low-teens ms, Gfx high-teens, and
frame 180 reads 321000 blks (321000 is the accepted per-frame budget). AP-EE measured the frame-180 number across
four control logs — base_next32 / 34 / 35 / 37 all read exactly 321000, and the "321488, always +488" this brief
used to carry is not reproduced by any of them, so do not treat 321488 as the reference. The quiet references:
base_next28 12.87 / 11.21 at frames 180/300 with Gfx 14.38; base_next34 12.79 / 12.44 Gfx 15.39; base_next35
13.92 / 12.33 Gfx 16.32; base_next37 13.23 / 13.96 Gfx 17.25 (AP-EE); all shadow-clean. A 900-frame control
cannot read the handover or vtx2100 — both are past frame 1 680 — so its RENDER/STALL tag says STALL for a run
that simply stops early; READ THE FRAME ROWS, not that tag. A loaded host fakes EVERYTHING, and that includes the
GATE: the same exe hash gave D48DE66F/F6B2DA25 while another tool ran and A81F3E35/54CB46BD on the idle re-run.
**Run nothing else while a gate is in flight.** Gfx ~50 ms or handover 720 → stop.
```

## Next work, in order

**1. BISECT AP-EK'S 47-ROW PIECE-COUNT SLICE — it is priced (0.366 %), measured, and it fails on ONE reference frame.**
The slice was 16 functions / 47 pieces, all emitting today, max 4 pieces per function; every per-row instrument was
clean (`0 wrong pc/lr/drain/register file`, 0 differing bytes, 0 FIFO differences) and the **content frame 2800 moved
`54CB46BD…` → `65517FCF…` (luma 38.20 → 37.86)** with the popup frame **byte-identical** and the **frame block total
37 884 577 (−19)**. Re-emit it with `docs/apdz_tools/apdz_apply.py` (the exact 16 specs are in
`DEEPSEEK_HARNESS_HANDOVER.md` AP-EK §1), then **bisect by halves WITH THE GATE** — candidate causes, in order:
(a) **`GXInitLightObj` `0x80615FF0`** (4 pieces): a light parameter wrong in one bit darkens the WHOLE frame ~1 %
with `bright>250` unchanged, which is the measured shape; (b) the −19-block **schedule** shift, which would be
attribution spread across many rows. Hot rows to start from: `0x8049AACC` 266 587, `atoi`'s `0x80684600` /
`0x80684644` 223 437 each, `0x8007A9FC` 155 494, `0x8004CEBC` 133 400. **A half that passes the content frame is
shippable**; record the culprit with its own measurement either way.

**2. THE SELF-RECURSIVE REGION ROW (`0x800D4280`) — the latent defect AP-EF named, still open.** 174 dispatches, **122
wrong `r1`**, pc/lr/stores all agree, guard 84 blocks/call, and the row is held. Its shape: a one-piece `inline`
region with **three in-block calls to its own entry**, and an `entry_lr` (0x800D4530) that is ALSO an internal `goto`
target (`b 0x800D4530` at 0x800D442C). The AP-CS `stop_at_entry_lr` rule stops the oracle there; the body runs to its
epilogue and pops. **Reproduce with `tools/native_regs.ps1 -Frames 900 -TracePc 0x800D4280 -ExtraEnv
"TLS_NATIVE_REGDIF=1"`** (remove the hold with `python build/toggle_row.py 800D4280 on` first), then decide whether
the fix is a planner rule ("a row's entry_lr may not be a pc inside its own region") or a body rule.

**3. THE FP-GUARD RE-EMIT (optional, AP-EE's named latent) — a body-only change that needs its own gate.** Every body
written before AP-EE omits `ppc_fp_available_inline`, so it diverges from the oracle if it is ever entered with
`MSR[FP]=0`. No shipped row has hit it (0 register disagreements over 175.6 M calls in AP-EJ's gate), but the emitter
now renders the guard, so re-emitting the FP-heavy bodies would close it. `port_emit_batch.py --write --fns …` per
slice, then `--check-rows`, the 900-frame check with `TLS_NATIVE_REGS=1`, and a gate. Low risk, no new rows.

**4. THE `blocked` TAIL — priced, and it is a BAD trade unless done in bulk.** 243 functions / 0.413 % / ~2 379 rows
(`docs/apdz_tools/blocked_price.py`). If it is worked at all, emit in ~50-row slices, skip the piece monsters, and
remember **entry reachability** — and the sharper version: check that the row's own path reaches the pieces.

**5. The 113 `UNPROVEN` (AP-DO) rows need targeted content.** `fn_800B47AC` alone holds 33, then `fn_800AF544` 16,
`fn_800B5994` 7, `wcs_vformat` 7, `fn_800AC6DC` 6, `fn_804766B0` 6. `docs/apdz_tools/toggle_unproven_rows.py on|off`
installs/holds all 113 at once; `docs/apdz_tools/unproven_report.py <log>` is the census. A 6 000-frame gate is
already priced (add `-Frames` to `tools/invariant.ps1` — it hardcodes `--frames 3520` — and keep the input after
frame 3 500). `0x80615F30` (AP-EG's hold) is the other row worth re-testing at 6 000 frames.

**6. Phase 1's link target — a BUILD-side endianness retrofit, not a compile problem (AP-DZ4 §3).** 990 of 990 units
compile (100 %, 8 excluded); the retrofit is **288 units / 996 pointer puns** / 0 bitfield decls / 0 `be*` calls.
Worst units: `game_net_voice_chat.c` 53, `game_net_patch_apply.c` 53, `game_town_castle_gate.c` 33. `src/` is
read-only, so this must be a build-time transform or a generated copy; that design question is the task.

**Aurora: the AGENTS.md §1 exit criteria are met (P1/P3, AP-BR's P4, AP-BX's present split) — that briefing item
is stale rather than open work.**

## How to work a register row when one appears again

`tools/native_regs.ps1 -Frames 900` (38 s) names the row and its `first=<reg>`; add `-TracePc <pc>
-ExtraEnv "TLS_NATIVE_REGDIF=1"` for every differing register plus r0, r31/r30, entry_xer/oracle_start_xer
and the oracle's guard (`logs_ap/perf/regs_apdv_regdif5.log` is the worked example). Repair by translating
the chunk's own instruction sequence for that pc range, in order, with `ppc_*` helpers; re-run 900 frames
until the row leaves; 3 520 for the measurement; then the gate. **AP-EH is the worked example of the other
outcome: the failure was not the body's translation but the EMITTER's own form (a `bdnz` rendered as a bare
return), and the signature was a register that was simply never written (`ctr 0x400 vs 0x3FF`) plus a
dispatch count in the tens of millions. Read the COUNT first: a row that dispatches more in 900 frames than the
whole gate's block budget is not translating a loop, it is failing to terminate one.**

**and AP-EE is the worked example of the THIRD outcome: the register was `msr`, on 6 of 502 139 calls.** A
`first=msr` mismatch with pc, lr and every store agreeing is not a body bug at all — nothing in the row writes MSR.
It is the chunk calling a `ppc_*` helper the body skipped, and in this core `ppc_fp_available_inline` is an
**`MSR[FP]` write**. So the recipe for a lone `msr`/`hid2`/`fpscr` disagreement is: read the chunk's lines for the
piece, list every `ppc_*` call in them, and ask of each what it does to `CPUState` — then call it from the body.
Before trusting the print, check the print's own conditions: `MISMATCH-REG gqr100` was a broken `>= 300` test
reading `gqr[100]` out of bounds, and the true register was only named by `[NativePiece]`.

## How to work an instruction-table gap (the cheapest kind of batch — AP-CF's shape)

1. `python docs/apdz_tools/price_fns.py <pc>:<name> …` — names the ONE instruction each function refuses
   on, and the row count, before anything is emitted. `dispatch_left.py N` does it for the whole board.
   **PowerShell passes a comma list as ONE argv element: pass the specs as a `@(...)` array** (AP-EH lost a run
   to exactly this trap: `"0x805ED3D0:LCDisable,0x805ED2C0:fn_805ED2C0"` is ONE function whose name contains a
   comma, and it prices only the first pc).
2. Read the CHUNK's rendering of that instruction (`build/recomp/generated/chunks/*.c`) and copy it
   verbatim into `tools/port_emit_pieces.py`. A store's `tls_store_note` is already inside
   `mem_write8/16/32`. **Call the same `ppc_*` helper by its REAL name** (`isync` → `ppc_memory_fence`,
   `dcbz_l` → `ppc_dcbz_l`, which owns its own exception checks).
3. **CHECK THE THREE PLACES A REFUSAL CAN COME FROM THAT ARE NOT THE TABLE.** `store_hazard` runs FIRST and
   its walk is LINEAR over the piece's instructions — a false EA there refuses a piece whose table entry is
   perfectly good (AP-ED batch 2). A mnemonic listed in `REC0`/`DEST_FIRST` with no arm that handles the DOT
   refuses for a reason no grep of the table explains. And a **fallback** instruction refuses with its own
   mnemonic (`dcbi`) even though the reason is the FORM, not the opcode.
4. Add the entry, re-price, repeat — the emitter refuses a piece on the FIRST gap, so fixing one often
   reveals the next (`stb` → `mullw.`; `mfmsr` → `mtmsr`; `psq_st` → the tracker; AP-EH: `mfhid2` → `isync`
   → `dcbz_l`; AP-EE: `bc BO=13` → `stfdu`).
5. **A `case`/table/inline in the chunk can be a WRITE, not a test** — AP-EE: `ppc_fp_available_inline` in front
   of every FP instruction is `cpu->msr |= 0x2000; return true;` here, so a body that "obviously does not need the
   guard" diverges on the calls that enter with FP off. When a chunk line calls a `ppc_*` helper, ask what that
   helper does to `CPUState` before deciding it is a check.
5. `python docs/apdz_tools/apdz_apply.py "<fns>"`, then `python tools/port_native.py`, then the build.
   **When only the BODIES change (a re-emit after an emitter fix) `apdz_apply.py` asserts on an empty
   append — use `python tools/port_emit_batch.py --write --fns "…"` directly** and check the two manifest
   copies still agree.
6. **900 frames with the instruments BEFORE the gate — but do not read a 900-frame non-dispatch as a hold**
   (AP-EF: 45 of 134 non-dispatch at 900 frames, 9 at 3 520), and **do read a suspicious DISPATCH count**.
   **PASS `-ExtraEnv "TLS_NATIVE_REGS=1"`**: `tools/native_check.ps1` arms `TLS_NATIVE_CHECK`/`TLS_NATIVE_CHARGE`
   but **NOT `TLS_NATIVE_REGS`**, and AP-EE's pre-fix check therefore reported "0 wrong register file" on the same
   binary whose gate found six — a check that is not armed is not a check.
7. Then `port_row_evidence.py <gate log>`: **rows with NO dispatch must be held**, measurement inline in both
   manifest copies (`docs/apdz_tools/hold_undispatched_rows.py "<gate log>.a1" --write` — quote the path; the
   tool exits silently with its usage line if `$log.a1` is parsed as a property). A row that dispatches TWICE
   is not held but its evidence is thin — say so.

**AFTER CHANGING THE PLANNER, run `bclr_audit.py`, `dispatch_left.py` AND `port_split_bl.py --check-rows`.**
The audit is a SECOND derivation of the planner's rules and it will disagree until it learns a new one
(AP-EH: 3 rows flagged "`yield` on a row the chunk does not compile as a region" until its own `is_region`
gained the fallback trigger).

## How to work a CHARGE row

`TLS_NATIVE_FRAMECHG=1` finds the FIRST differing frame, a block trace of that frame names the dispatch, and
`[NativeRetCh]`/`[NativeLedger]` give the per-row split. **The decisive tool is the per-row ledger diff**: pair
`^\[NativeLedger\]\s+0x([0-9A-F]{8}).*blocks=(-?\d+)` from the old and new GATE logs and sum — it must equal the
`[NativeCharge]` delta to the digit (AP-EH: −2, one row; AP-EG: +2, two rows at +1; AP-EF: +162 026, six rows).
**A delta that is pure ATTRIBUTION is proven by the FRAME BLOCK TOTAL**, not by the charge sign: pair
`^\[Runner\] Frame (\d+) \((\d+) blks\)` and sum — 37 884 596 in the last three gates. **Do NOT use a 900-frame
ledger diff for this**: AP-EG's read −35 923 over 23 rows and the gate reproduced none of it, because at 900
frames the content is mid-scene and an in-block absorption shifts the dispatch mix inside the window.

## Re-emitting / reinstalling a batch

`python tools/port_emit_batch.py --write --fns "<pc>:<name>:<src>,…"` writes the bodies and appends a row
for every piece the manifest does not have — including pieces the manifest has COMMENTED as `UNPROVEN`.
**Use `python docs/apdz_tools/apdz_apply.py "<fns>"`** when you want `build/manifest_full.tsv` kept
byte-identical. A **row whose SHAPE changed** needs it removed first:
`python docs/apdz_tools/reset_one_row.py 0x<pc>` then re-run the batch. `python build/toggle_row.py <pc>
on|off` installs/holds ONE row; `docs/apdz_tools/hold_undispatched_rows.py <gate log> --write` holds a
MEASURED set; `docs/apdz_tools/toggle_unproven_rows.py on|off` does all 113. `build/manifest_full.tsv` is
gitignored; `port/native/manifest.tsv` is the tracked one — keep them byte-identical.

`python tools/port_native.py` regenerates `recomp/tls_native_decls.h` + `recomp/tls_native_cases.inc` from
the manifest (`--check` fails if stale). **Run it after every manifest edit and before the build.**

Two text-pass fixers exist: `tools/port_fix_lfs_ps1.py` (`ps1` half of `lfs`) and
`tools/port_fix_sraw_srawi_ca.py` (XER[CA]).

## Naming discipline (learned the hard way)

**THE SECTION TAGS ARE A NAMESPACE AND IT IS ALREADY CROWDED.** Before writing a section, grep the file for the tag —
`Select-String -Path DEEPSEEK_HARNESS_HANDOVER.md -Pattern 'AP-[A-Z]{2}\b'` — and pick one that does not appear.
**`AP-EE` is now used (the `bc` decode + the FP-guard/MSR defect); `AP-EI`, `AP-EJ` and `AP-EK` are still free.** A
second batch of the same mechanism shares the tag with `(BATCH 1)` / `(BATCH 2)`.

## Traps (all measured)

**THE REFUSAL MAY NOT BE WHERE IT LOOKS.** **A LINEAR HAZARD WALK CANNOT MODEL A BRANCH.** **`REC0`/`DEST_FIRST`
LISTING A MNEMONIC IS NOT AN ARM.** **A ROW THAT DISPATCHES IS NOT A ROW THAT EXERCISES ITS MECHANISM** — and its
inverse, which AP-EH measured: **a row that dispatches 117 million times is exercising the WRONG mechanism**. **A
CAPTURE THAT ARMS AND ENDS SYMMETRICALLY CAN STILL HAVE CAPTURED NOTHING.** **A STREAM COMPARISON OF TWO EMPTY
STREAMS PASSES FOR FREE.** **A SHARE RANKS A FUNCTION; ENTRY REACHABILITY DECIDES WHETHER A ROW CAN TAKE IT — AND
THE SHARE IS USUALLY THE LOOP, SO CUT AT EVERY CONTINUATION** (`fn_805ED2C0`: 2 227 entry calls vs 2 374 656 at the
pc its cache op hands over to). **A SIZE-ONLY BATCH BUYS BRANCHES THE CONTENT NEVER TAKES** (AP-CH 40 of 128). **A
900-FRAME NON-DISPATCH IS NOT YET A HOLD — and it OVER-COUNTS about 5×.** A ROW THAT NEVER DISPATCHES IS NOT
COVERAGE. **A FOUR-BYTE FUNCTION THAT REFUSES ON "returns but does not end in blr" IS A CLAMPED SYMBOL EXTENT.** A
CHARGE FIX IS A TIMELINE FIX — and **a ZERO OR ±2 charge delta is a measurement**. **A CHARGE DELTA MAY BE PURE
ATTRIBUTION: prove it with the frame block total.** AN UNCONDITIONAL CREDIT IS NOT THE SAME RULE AS A BUDGET-TESTED
ONE. **A `SELFDC`/`blocked` test must read the REACHABLE set.** **A CONDITIONAL `bclr` IS AN EXIT *AND* A
FALL-THROUGH.** **PRICE THE PIECE COUNT AGAINST THE SHARE — and re-price the brief's own arithmetic before emitting
it.** **`[NativeIndirect]` IS NOT A METER OF UNMIGRATED WORK.** WHEN A REFERENCE MOVES, MEASURE THE PICTURE, NOT THE
HASH. `TLS_NATIVE_REGS=1` ALONE ARMS NOTHING — the comparison needs `TLS_NATIVE_CHECK`. A FIXED EMITTER DOES NOT
REWRITE THE BODIES ALREADY ON DISK — **so after an emitter fix, re-emit every body the batch touches and re-run the
check**. **THE EMITTER CAN BE WRONG TOO — AND SO CAN THE PLANNER, THE SYMBOL TABLE AND THE HAZARD TRACKER.** A
FABRICATED lr IS ALSO A STORE. THE TRACE PATH MUST BE RELATIVE. A COUNTED-LOOP HELPER CHARGES ONCE AT ITS HEAD. A
ONE-ROW GATE IS THE CHEAPEST BISECT AND IT IS DECISIVE. A 2 100-frame check is not the gate (the popup is 3 500). **A
GATE IS ONLY A GATE ON A QUIET HOST — measured two-sided on ONE binary.** A DETERMINISTIC POPUP MOVE IS NOT HOST
NOISE (and a NON-deterministic one is). A WRAPPING `rlwinm` (MB > ME) IS NOT AN EMPTY MASK. **THE GX FIFO IS THE
GUEST'S OUTPUT AND ONLY `gx_pipeline_feed_byte/feed_bytes` SEE ALL OF IT.** **`dcbt`/`dcbtst` ARE no-ops;
`dcbf`/`dcbi`/`dcbst`/`icbi`/`dcbz_l` AND ~95 sprg/spr MNEMONICS ARE `ppc_fallback_instruction` — a NO-OP THAT ENDS
THE BLOCK AT `pc+4`** (377 occurrences; NOT an ILLEGAL exception, because the runner always installs the hook). **A
PLAN ANNOTATION THAT MEANS TWO THINGS WILL BE MISREAD: `YIELD` covers back edges AND fallbacks, and keying the
fallback renderer on it cost a build and 117 million dispatches** — that is why the planner now prints its own
`FALLBACK <site> -> 0x<target>` line and the arm sits at the END of the instruction table. **A SELF-RECURSIVE REGION
ROW CAN DISPATCH WITH A WRONG `r1` WHILE pc, lr AND EVERY STORE AGREE.** `[NativeLeak]` PRINTS ONLY ON A LEAK — its
absence is the zero. A yielding row is exactly one dispatch; `_yield` keeps the callee's lr on a suspension; a region
with a back edge pays the chunk's own cycle costs; `stwux/stwu/lwzu/stbu/lbzu/psq_lu` update rA **and so do
`sthux`/`sthu`**; a record form sets CR0; `mtctr + bdnz` leaves CTR = count − passes **and a rendered `bdnz` MUST
emit its `--cpu->ctr`**; `ret:<off>` is entry-relative; `-is` immediates are high-half; byte access via
`mem_read8/mem_write8`; `lfs/lfsx` and every single-precision RESULT write BOTH `fpr[d]` and `ps1[d]`; `psq_l` writes
ps1; `fcmpo` writes CR0 AND FPCC; `sraw/srawi` and `addic` write XER[CA]. **Paired-single ops must call the core's
`ppc_ps_*` helpers by their exact names**; `ps_merge*`/`ps_mr`/`ps_sel` are inline assignments, `ps_sel` compares the
SINGLE, `ps_cmp*` is `ppc_fcmp` with the ordered flag. **A "GUARD" IN THE CHUNK MAY BE A REGISTER WRITE — AP-EE
measured that `ppc_fp_available_inline` (353 209 sites, in front of every FP instruction) is
`cpu->msr |= 0x00002000u; return true;` in this core, i.e. it forces `MSR[FP]` ON and never fails, so a body that
omits it diverges exactly on the calls that enter with FP disabled while pc, lr and every store agree; the emitter's
`_fp_avail(pc)` now renders it, and the instrument that sees it is the REGISTER FILE (`first=msr`).** **A REFUSAL
NAMED AFTER A VALUE IS USUALLY A DECODE, NOT A TABLE** (AP-EE: `_cr_test` listed 12/4/16/18 and refused 13, but BO
is four bits — 0x04 CTR-ignored, 0x10 CR-ignored, 0x02 invert, 0x08 CR polarity, 0x01 hint dropped — so BO=13 is `bt`
and BO=5 is BO=4; copy the decider out of `dolir_builder.c:257-275` / `emitter.c:290-309` instead of adding the next
literal). **A MANIFEST COMMENT IS NOT A ROW** (`# ---- memcpy (0x800062F8 …) 1 of its pieces, EMITTED` sat there with
no row under it, which is why the board kept describing `memcpy` as "already partially migrated"). **A C CAST IS NOT
THE CHUNK'S CONVERSION WHEN THE CHUNK IS MODELING THE FPU** — AP-EI: `dolrecomp_f32_to_bits` truncates toward zero
and flushes denormals, `(f32)x` rounds to nearest, so `ps_neg` had to copy the helper into the body prelude; the same
applies to `f32_from_bits`, `f64_from_bits` and every other `*_bits` conversion in the chunk prelude. **`coverage.tsv`
IS A FUNCTION-ENTRY CENSUS AND IT CANNOT SEE CONTINUATION PCS** — AP-EH's `0x805ED3E0` (1 186 816 gate calls) and
AP-EJ's `0x800DC1C0` (206 230) are both ABSENT from it, so "not in coverage.tsv" is NOT "never dispatched"; the only
instrument that sees a continuation's reach is a row on that pc plus `[NativePiece]`. **A NON-ENTRY PIECE THAT NEVER
WRITES lr RETURNS THE DISPATCH lr** (AP-EJ: `return cpu->lr` is exactly the probe's `expected = entry_lr`, which is
why the old refusal was wrong) — and **the piece carrying the traffic is often the LAST one**, so a function is only
done when its tail pieces are rows. **A HOLD CHANGES THE MANIFEST, SO RE-GATE AFTER IT**: a gate that predates the
hold no longer describes the shipped binary (AP-EJ shipped `gate_b60_apej2.log`, the post-hold re-gate).
**"EVERY INSTRUMENT CLEAN" IS NOT "ATTRIBUTION-NEUTRAL"** — AP-EK's 47-row slice had 0 wrong pc / lr / drain /
register file, 0 differing bytes and 0 FIFO differences, and still moved the CONTENT frame (`54CB46BD…` → `65517FCF…`)
on a **−19-block** frame total: absorbing work into new rows also changes the SCHEDULE of suspensions, and the block
total is the only early warning. **NEVER BISECT WITH A HAND-ROLLED REPLICA OF THE GATE** — AP-EK's single-attempt
replica (same env and args, no `--novsync`/`--fps`) returned a THIRD picture for the same build (content luma 116.35,
and 112 968 vtx at frame 2820 against the gate's 303 927); its numbers look comparable and are not. Bisect with
`tools/invariant.ps1` itself, and read a PPM's luma with `docs/apdz_tools/ppm_stats.py`. **A DEBUG PRINT'S
OWN CONDITION CAN LIE** (`reg_bad >= 500 || reg_bad >= 300` is `>= 300`, so an `msr` mismatch printed as `gqr100`
read out of bounds and sent this session chasing the wrong register until `[NativePiece]`'s `first=msr` corrected it).
**`tools/native_check.ps1` DOES NOT ARM `TLS_NATIVE_REGS`** — its default run reported "0 wrong register file" on the
very binary whose gate found six — so pass `-ExtraEnv "TLS_NATIVE_REGS=1"` or the check cannot see the comparison.
`stwux/stwux/stbu/stfdu` update rA. Sandbox: `Move-Item` to `build/` where `Remove-Item` fails.
Carried: `--blocks 0` = UNLIMITED and unusable; the handover must be 1 680; if `git status` shows files you did not
edit, stop.

## Definition of done for the session

One of: **the AP-EK slice bisected and landed**, **the self-recursive-region defect**, **the FP-guard re-emit
(AP-EE's latent)**, **the 113 unproven rows exercised**, or **Phase 1's link target** — plus, for any batch: gate PASS
with `--check-rows` clean under
`TLS_NATIVE_CHARGE=1;TLS_NATIVE_CHECK=1;TLS_NATIVE_SELFTEST=1;TLS_NATIVE_LEDGER=1;TLS_NATIVE_REGS=1`, **zero
`[NativeCheck]` of every kind**, no `[NativeLeak]` line, `[NativeMem] … 0 differing byte(s)` and 0 non-RAM calls,
**`[NativeFifo]` with a NON-ZERO `stream(s) compared` and a non-zero byte count whenever a FIFO row is in the
batch, and its `differing` at 0**, charge = ledger (and ANY charge delta explained line by line against the previous
gate's ledger — with the **frame block total** as the tie-breaker for attribution vs a timeline move),
`[NativePiece] … 0 wrong register file` with the `register file compared on every call: YES` line present, the
references as currently recorded in `tools/invariant.ps1` (handover 1 680, popup `A81F3E35…`, content `54CB46BD…`,
save 1 348 992 / 29 344 B), a binary hash in `logs_ap/exe_batch<N>.sha256`, reconcile clean
(`python tools/port_reconcile_rows.py`), `port_row_evidence.py <gate log>` reporting no undispatched enabled rows,
an armed register check whose row count did not grow (it is 0), and a control run first **with nothing else running
while the gate is in flight**. If a row is held or a mechanism's branch is unexercised, prove it with the counter and
put the measurement inline in both manifest copies **and in the handover**. If a row dispatches only a handful of
times, say the number.
