# TRACK B — NEXT SESSION (paste as the first message of the session)

> Previous brief: `git log --oneline -- docs/NEXT_SESSION_TRACK_B.md`. Read `DEEPSEEK_HARNESS_HANDOVER.md`
> §5c.46 **AP-EF** first (THE SECOND FREE-ROW SLICE — 134 single-piece rows for 0.912 %, 124 dispatch, TEN HELD,
> and the finding that **the remaining single-piece seam is UNDER 1 %, not the 4.5-5 % this brief used to claim**;
> then **AP-ED (BATCH 3)** (the first free-row slice, 30 rows, 0 % hold), **AP-ED (BATCH 2)** (the last GX writer
> plus the `store_hazard` TRACKER defect), **AP-ED (BATCH 1)** (the deferred FIFO feed; and that **GXBegin
> dispatched 63 478 times and captured 0 bytes**), **AP-CH** (size-only tail, 31 % hold), **AP-CG** (paired-single
> + a symbol-table defect hiding 2 %), **AP-CF** (a PLANNER defect: a *conditional* `bclr` terminated a region).
> **What they learned that must not be re-learned:** (a) **a SHARE ranks a function; ENTRY REACHABILITY decides
> whether a row can take it** (`CXUncompressLZ` 2.839 % / 0 dispatches; `0x80625110` landed at 2 calls); (b) **a
> row can dispatch a hundred thousand times and never take the branch it was built for**; (c) **THE REFUSAL MAY BE
> IN THE HAZARD TRACKER, NOT THE TABLE**; (d) **`REC0` LISTING A MNEMONIC IS NOT AN ARM**; (e) **price the piece
> count against the share BEFORE emitting**; (f) a conditional `bclr` is an exit AND a fall-through;
> (g) `dcbf`/`dcbi`/`dcbst` are **not** no-ops like `dcbt` — with the runtime fallback they END the block at
> `cia+4`, which is a row form; (h) **A 900-FRAME NON-DISPATCH OVER-COUNTS HOLDS ABOUT 5×** — AP-EF read 45 of 134
> at 900 frames and 9 of 134 at 3 520, so only the gate decides; (i) **A ROW WITH NO EMITTER WORK IS NOT FREE OF
> CHARGE** — the four `inline` rows of AP-EF carried +317 812 while two pre-existing rows lost −155 786, and the
> proof of neutrality was the FRAME BLOCK TOTAL (37 884 593 → 37 884 596), not the charge sign; (j) **A
> SELF-RECURSIVE REGION ROW CAN DISPATCH WITH A WRONG `r1`** while pc, lr and every store agree — the register file
> is the only instrument that sees it (`0x800D4280`, 122 of 174 calls, held); (k) **THE GATE IS ONLY A GATE ON A
> QUIET HOST, measured two-sided**: the same exe hash gave `D48DE66F/F6B2DA25` while a CPU-heavy tool ran, and
> `A81F3E35/54CB46BD` on the idle re-run — run nothing else while it is in flight.

You are **Track B** (native PC port) for *Project The Maybe(Not) Last Story*. Workspace
`G:\Program\Project The Maybe(Not) Last Story`, branch `track-b`. The destination is a native x86-64 build
from decompiled C, not a faster static-recompilation runner.

## The one-sentence state

**The accepted state is 2 084 rows — gate PASS attempt 1 on a QUIET host (`logs_ap/gate_b53c_aped.log`) at popup
`A81F3E35…`, content `54CB46BD…`, handover 1 680, save 1 348 992 / 29 344 B — with `[NativeCharge]` 45 108 355 =
`[NativeLedger]` (181 301 661 calls), 3 454 528 224 bytes compared / **0 differing / 0 non-RAM**, no `[NativeLeak]`
line (the tag prints only on a leak), the register file compared on every one of the **168 324 711** piece calls with
**0 disagreements**, `[NativeCheck]` **0 of every kind**, no undispatched enabled row, and `[NativeFifo]` proving the
GX stream is a first-class observable: **382 345 544 pipe stores deferred, 27 106 692 streams over 1 226 902 086
bytes, 0 differing, 0 length skew** — **22.46 % of sampled dispatches fully migrated / 38.29 % with some piece
migrated (46.32 % / 78.96 % without the guest idle loop)**.**

## State you inherit (verify, do not trust)

| item | value |
|---|---|
| runner | **2 084** enabled manifest rows (228 commented: **113** `UNPROVEN (AP-DO)`, **115** held by measurement — 105 before AP-EF + its 10), `port_split_bl.py --check-rows` clean **0 of 2 084**, binary **`E6AD8047F41A507555B897F6E58BAC5B101A939B0620DD576EF5E7958E2BE3E0`** (`logs_ap/exe_batch53.sha256`), 500 body files, 972 objects, 137.36 MB |
| gate | **PASS attempt 1 on a quiet host**, `logs_ap/gate_b53c_aped.log` — handover 1 680, popup **`A81F3E35…`** (luma 89.89, bright>250 0.0185), content **`54CB46BD…`** (luma 38.20, 0.00 %), save 1 348 992 / 29 344 B, reached Game |
| counters | `[NativeCharge]` **45 108 355** = `[NativeLedger]` (181 301 661 probes), `[NativeMem]` 3 454 528 224 bytes / **0 differing** / **0 non-RAM calls**, `[NativePiece]` 168 324 711 calls, **0/0/0/0**, `[NativeSelftest]` PASS, `[NativeCheck]` 0, no `[NativeLeak]` line |
| `[NativeFifo]` | **382 345 544** write-gather-pipe store(s) deferred, **27 106 692** stream(s) compared over **1 226 902 086** byte(s), **0 differing**, **0 length skew**; 362 603 322 capture(s) taken; **382 345 544 pipe store(s) reached the external hook while a capture was armed**. **A run whose `stream(s) compared` is 0 has proved the arm INERT, not that the form works** |
| charge | **45 108 355**, i.e. **+162 026** across AP-EF and it closes line by line: **+125 851** `0x8006F17C` (13 222 calls), **+86 562** `0x806167B0` (43 551), **+79 625** `0x80237B8C` (12 848), **+25 772** `0x805F9240` (7 926) — the four new **in-block-call** rows — **−56 254** `0x80237B20` and **−99 531** `0x8006D680` (the pre-existing rows whose sub-chains those four now own: probes 24 194 → 12 511 and 67 569 → 54 417), **+2/−1** the field-feedback term. **The other 130 new rows charge 0**, and the **frame block total moved 3 blocks in 37 884 593** (900-frame totals bit-identical at 9 630 488) |
| `[NativeInline]` | 2 250 053 in-block calls, 6 752 832 dispatches absorbed, 15 916 suspended-without-writing-lr, **10 587 LEFT their chunk**, 79 958 stack words repaired |
| register check | **0 rows / 0 disagreeing calls**. `TLS_NATIVE_REGS=1` is in the gate env; the summary prints `register file compared on every call: YES (TLS_NATIVE_REGS=1) - 0 disagreements is a measurement, not an unarmed run` |
| pixel A/B | `tools/ppm_diff.py a.ppm b.ppm [--crop x0,y0,x1,y1]` |
| held rows | **115 by measurement** (AP-DZ2 1, AP-EA's continuations, AP-EB's 32, AP-EC's 18, AP-CF's 3, AP-CG's 2, AP-CH's 40, **AP-EF's 10**). AP-EF's ten are two different measured facts: **nine took 0 call(s) in a 3 520-frame gate** (`0x8046E55C` 0.045 %, `0x8004A600` 0.021 %, `0x8046F5CC` 0.021 %, `0x800A1934` 0.017 %, `0x8046E410` 0.012 %, `0x804716B8` 0.005 %, `0x803C6D90` 0.003 %, `0x800A19B8` 0.003 %, `0x8067E344` 0.002 %) and **one was a defect**: `0x800D4280` dispatched 174 times with **122 wrong `r1`** |
| latent | **one known, named**: a **self-recursive region row** (`0x800D4280`, `bloom_renderExtractPass`, 728 B, one piece, three in-block calls to itself) dispatches with a stack-pointer disagreement while pc/lr/stores all agree, and its guard reads 84 blocks/call. `bclr_audit.py` still reports 0 rows unaccounted for; `0x807251DC` is emitted but deliberately not a row |
| unproven (113) | still commented `UNPROVEN (AP-DO)`; AP-DY proved run length is not the lever. They need **targeted input or a save-state** |
| indirect (measured) | 7 281 900 indirect calls over 1 723 (site,target) pairs; migrated share **84.8 %**. **The census TOTAL does not shrink when a `dyn` row lands** — it is an lr-change instrument |
| dispatch-weighted progress | `python tools/port_progress.py --coverage`: **every piece migrated 22.46 %** (**46.32 %** without `SelectThread`, the idle loop at 51.5 %); **some piece migrated 38.29 %** (**78.96 %** without idle) |
| what is left, priced | `python docs/apdz_tools/dispatch_left.py [N]` — after AP-EF: **3 013 rowless functions carry 57.701 %** (from 3 137 / 58.482 %). Still led by **`SelectThread` 51.510 %** (idle) and **`CXUncompressLZ` 2.839 %** (unreachable at its entry). The reachable remainder starts with the **two EXCEPTION forms** — `fn_805ED2C0` **0.527 %** (`mtmsr`, which the chunk renders as `ctx->msr = gpr[S]`, so it is a TABLE entry, then the first `dcbst`) and `LCDisable` **0.215 %** (`dcbi`, 512 iterations of it) — then **a class nobody has measured: the `cls none` dyn rows**, `fn_806136C0` 0.118 %, `__GXSetVtxDesc` 0.102 %, `fn_80072F64` 0.077 %, `__construct_new_array` 0.048 %, `fn_80616440` 0.046 %, `GXSetVtxAttrFmt` 0.031 % — **~0.48 % over ~15 one-piece rows that ALREADY emit** — then `ps_neg` (`math_normalizeAngle` 0.073 %, needs a core helper), then a long tail of one-instruction unlocks worth **tenths** of a percent. **The free single-piece leaf seam is spent: 0.847 % net of `CXUncompressLZ` for 371 leaf rows, and AP-EF took every piece-1 row at ≥0.002 % in the leaf/inline/split classes (134 rows / 0.912 %)** |
| `memcpy` | **0.322 %** but **not rowless**: it already carries a partial row, which is why it does not appear in `dispatch_left.py`. What it still refuses is `bc BO=13` plus the `dcbf`/`dcbi` form (its corrected region is 167 insns / 12 exits / 14 yields) |

## Do first — one control run, and believe it before anything else

```powershell
pwsh -NoProfile -File logs_ap\perf\cadence_run.ps1 -Tag base_next36 -Frames 900
TLS_* is scrubbed by the script; take logs_ap/HOST.lock, delete it after, ONE tls_runner at a time
(Get-Process first). The accepted reference for this harness: frame 300 CPU low-teens ms, Gfx high-teens
(the quietest reading is logs_ap/perf/base_next28.log 12.87 / 11.21 at frames 180/300, Gfx 14.38; the two
prior controls read logs_ap/perf/base_next34.log 12.79 / 12.44, Gfx 15.39, and logs_ap/perf/base_next35.log
13.92 / 12.33, Gfx 16.32, both shadow-clean — read the REFERENCES, not the milliseconds). A 900-frame control
cannot read the handover or vtx2100 — both are past frame 1 680 — so its RENDER/STALL tag says STALL for a run
that simply stops early; READ THE FRAME ROWS, not that tag. A loaded host fakes EVERYTHING — and AP-EF measured
that on the GATE, not the control: the same binary gave D48DE66F/F6B2DA25 while another tool ran and
A81F3E35/54CB46BD when it did not. **Run nothing else while a gate is in flight.** Gfx ~50 ms or handover 720 → stop.
```

## Next work, in order

**1. THE `cls none` DY SLICE — the one cheap class left, and the brief's exclusion of it has never been measured.**
AP-EF's own re-price shows ~15 rows at ~0.48 % that `dispatch_left.py` marks `emit` 1, `parked` blank, `cls none`
and that emit a **`dyn` row** (a piece ending at a `bctr` whose target is data-dependent — AP-EA shipped that form
for `bclr`/`bctr` callers). They were excluded from both free-row slices by *inherited rule*, not by measurement:
`0x806136C0` 0.118 %, `__GXSetVtxDesc` 0.102 %, `fn_80072F64` 0.077 %, `__construct_new_array` 0.048 %,
`fn_80616440` 0.046 %, `GXSetVtxAttrFmt` 0.031 %, `GXSetVtxDesc` 0.031 % — **not** `tex_bakeCharacterTexture` (43 pieces for 0.092 %)
— take the **one-piece** ones only, price them with `price_fns.py` first, and let a 3 520-frame gate answer. Watch
the two things a `dyn` row can get wrong: the target it hands over (the row returns what `cpu->ctr` computes) and
the **indirect census**, which does not shrink when a `dyn` row lands.

**2. THE TWO REACHABLE EXCEPTION FORMS, one row each — and the mechanism is now half-known.**
`fn_805ED2C0` **0.527 %**: the chunk renders `mfmsr` AND `mtmsr` (`ctx->gpr[5] = ctx->msr;` / `ctx->msr = ctx->gpr[5];`)
verbatim, so its first refusal is a plain **table entry**; behind it sits the same `dcbst` form as `LCDisable`.
`LCDisable` **0.215 %**: `lis/li/mtctr` then **`dcbi` inside a 512-iteration `bdnz` loop**, and the chunk renders
`dcbi` as `ppc_fallback_instruction(ctx, raw, cia); return;` — which with the runner's installed
`handle_instruction_fallback` (`recomp/replacements.c:157`) is a **NO-OP that ENDS THE BLOCK at `cia+4`**. That is
exactly a hand-over, so the piece must END at the cache op and the body must `return cia + 4` — check whether the
planner already cuts there (it does not: `_classify` has no arm for the fallback text, so the cache op sits
mid-piece and the emitter refuses on the MNEMONIC). **The open design question is whether this is a new transfer
kind or the existing `yield:` stop with a different body line** — answer it by reading how a `yield:` row's stop pc
is passed to the probe before writing any code, and remember that **the oracle can run these**: the fallback is
installed, so the ILLEGAL exception the emitter's comment names does NOT fire, and the guard counts one block per
cache op.

**3. `ps_neg` / `math_normalizeAngle` 0.073 % — priced and deliberately deferred.** The core has NO `ppc_ps_neg`
helper; the chunk inlines `dolrecomp_ps_to_bits(fpr[D]) ^ 0x80000000u` on BOTH `fpr[D]` and `ps1[D]` behind a
`ppc_fp_available_inline` guard that `return`s — which in a `u32`-returning body is not a bare `return;`. So this is
a **helper-plus-guard decision**: either add `ppc_ps_neg_op` to the core (the right shape — the body then calls the
same helper the chunk calls, AP-CG's rule) or decide what the body returns when FP is unavailable.

**4. THE SELF-RECURSIVE REGION ROW (`0x800D4280`) — the latent defect AP-EF named.** 174 dispatches, **122 wrong
`r1`**, pc/lr/stores all agree, guard 84 blocks/call, and the row is held. Its shape: a one-piece `inline` region
with **three in-block calls to its own entry**, and an `entry_lr` (0x800D4530) that is ALSO an internal `goto`
target (`b 0x800D4530` at 0x800D442C). The AP-CS `stop_at_entry_lr` rule stops the oracle there; the body runs to
its epilogue and pops. **Reproduce with `tools/native_regs.ps1 -Frames 900 -TracePc 0x800D4280 -ExtraEnv
"TLS_NATIVE_REGDIF=1"`** (remove the hold with `python build/toggle_row.py 800D4280 on` first), then decide whether
the fix is a planner rule ("a row's entry_lr may not be a pc inside its own region") or a body rule.

**5. THE ONE-INSTRUCTION TAIL.** `dispatch_left.py` names a long list of functions whose first refusal is a single
mnemonic. **Price, do not guess**: `price_fns.py` names the ONE instruction each refuses on, and **remember (c)
above — a false EA in `store_hazard` runs BEFORE the table.** Take them in share order, in slices, and skip
anything with `parked` set.

**6. THE `blocked` TAIL — priced, and it is a BAD trade unless done in bulk.** 243 functions / 0.413 % / ~2 379 rows
(`docs/apdz_tools/blocked_price.py`). If it is worked at all, emit in ~50-row slices, skip the piece monsters, and
remember **entry reachability** — and AP-ED's sharper version: check that the row's own path reaches the pieces.

**7. The 113 `UNPROVEN` (AP-DO) rows need targeted content.** `fn_800B47AC` alone holds 33, then `fn_800AF544` 16,
`fn_800B5994` 7, `wcs_vformat` 7, `fn_800AC6DC` 6, `fn_804766B0` 6. `docs/apdz_tools/toggle_unproven_rows.py on|off`
installs/holds all 113 at once; `docs/apdz_tools/unproven_report.py <log>` is the census. A 6 000-frame gate is
already priced (add `-Frames` to `tools/invariant.ps1` — it hardcodes `--frames 3520` — and keep the input after
frame 3 500).

**8. Phase 1's link target — a BUILD-side endianness retrofit, not a compile problem (AP-DZ4 §3).** 990 of 990 units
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
until the row leaves; 3 520 for the measurement; then the gate. **AP-EF's case is the exception to "repair the
body": the disagreement was one register (`r1`) on a SELF-RECURSIVE region, with pc, lr and every store in
agreement — so the body may be right and the PROBE's stop pc (the AP-CS `entry_lr` rule landing on an internal
label) may be wrong. Say which one before repairing it.**

## How to work an instruction-table gap (the cheapest kind of batch — AP-CF's shape)

1. `python docs/apdz_tools/price_fns.py <pc>:<name>,…` — names the ONE instruction each function refuses
   on, and the row count, before anything is emitted. `dispatch_left.py N` does it for the whole board.
   **PowerShell passes a comma list as ONE argv element: pass the specs as a `@(...)` array.**
2. Read the CHUNK's rendering of that instruction (`build/recomp/generated/chunks/*.c`) and copy it
   verbatim into `tools/port_emit_pieces.py`. A store's `tls_store_note` is already inside
   `mem_write8/16/32`. **Call the same `ppc_*` helper by its REAL name.**
3. **CHECK THE TWO PLACES A REFUSAL CAN COME FROM THAT ARE NOT THE TABLE.** `store_hazard` runs FIRST and
   its walk is LINEAR over the piece's instructions — a false EA there refuses a piece whose table entry is
   perfectly good (AP-ED batch 2: it tracked 0xCC000000 instead of 0xCC008000 on one arm of an `if` and
   refused six `psq_st`s). And a mnemonic listed in `REC0`/`DEST_FIRST` with no arm that handles the DOT
   (`mullw.`, `add.`, `subf.`, `and.`, `or.`, `xor.`, `nor.`) refuses for a reason no grep of the table
   explains. If a refusal survives a table fix, reconstruct the tracker's own walk with a per-store print.
4. Add the entry, re-price, repeat — the emitter refuses a piece on the FIRST gap, so fixing one often
   reveals the next (`stb` → `mullw.`; `mfmsr` → `mtmsr`; `psq_st` → the tracker).
5. `python docs/apdz_tools/apdz_apply.py "<fns>"`, then `python tools/port_native.py`, then the build.
6. **900 frames with the instruments BEFORE the gate — but do not read a 900-frame non-dispatch as a hold**
   (AP-EF: 45 of 134 non-dispatch at 900 frames, 9 at 3 520).
7. Then `port_row_evidence.py <gate log>`: **rows with NO dispatch must be held**, measurement inline in both
   manifest copies (`docs/apdz_tools/hold_undispatched_rows.py <gate log> --write` — it does exactly that and
   does not touch a pre-existing hold). A row that dispatches TWICE is not held but its evidence is thin — say
   so (`fn_805A1E8C` / `fn_805A1DE8` took **4 calls each** in AP-EF's gate and are written down as thin).

## How to work a CHARGE row

`TLS_NATIVE_FRAMECHG=1` finds the FIRST differing frame, a block trace of that frame names the dispatch, and
`[NativeRetCh]`/`[NativeLedger]` give the per-row split. **The decisive tool is the per-row ledger diff**: pair
`^\[NativeLedger\]\s+0x([0-9A-F]{8}).*blocks=(-?\d+)` from the old and new gate logs and sum the deltas — it
must equal the `[NativeCharge]` delta to the digit (AP-EF: +317 812 from four new rows and −155 786 from two
old = +162 026, with the other 130 new rows at 0). **A charge delta that is pure ATTRIBUTION is proven by the
FRAME BLOCK TOTAL, not by the charge sign**: pair `^\[Runner\] Frame (\d+) \((\d+) blks\)` and sum — AP-EF moved
37 884 593 → 37 884 596 over 118 rows, and the two reference frames were byte-identical. A charge change feeds
the field budget, so if the total DOES move, measure it as a controlled A/B with both PPMs captured
(`cadence_run.ps1 -Shots "2800,3500" -ExtraEnv "…"`) and argue any reference move with `tools/ppm_diff.py`.
**A charge delta that does NOT move the picture still has to be explained line by line** — and a ZERO delta is a
measurement too, which must be stated with the call-count growth that proves the rows ran.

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

**After changing the PLANNER or the SYMBOL TABLE (`tools/port_split_bl.py`), run
`python docs/apdz_tools/bclr_audit.py` and `python docs/apdz_tools/dispatch_left.py`.** After changing
`store_hazard`'s rules, run `dispatch_left.py` too: it is the instrument that says how much of the board a
tracker change moved.

## Naming discipline (learned the hard way)

**THE SECTION TAGS ARE A NAMESPACE AND IT IS ALREADY CROWDED.** `AP-CI` and `AP-CJ` were both in use from
earlier sessions and a batch was written up under `AP-CI` by mistake; it is `AP-ED`. **Before writing a section,
grep the file for the tag** — `Select-String -Path DEEPSEEK_HARNESS_HANDOVER.md -Pattern 'AP-[A-Z]{2}\b'` — and
pick one that does not appear. `AP-EF` was free when it was taken; **`AP-EE` and `AP-EG` are still free.** Both
AP-ED batches share the tag with `(BATCH 1)` / `(BATCH 2)`, which is the pattern for a second batch of the same
mechanism.

## Traps (all measured)

**THE REFUSAL MAY NOT BE WHERE IT LOOKS** (batch 2: `psq_st` "refused" because `store_hazard`'s linear walk
tracked a wrong EA before the table was ever consulted). **A LINEAR HAZARD WALK CANNOT MODEL A BRANCH**.
**`REC0`/`DEST_FIRST` LISTING A MNEMONIC IS NOT AN ARM.** **A ROW THAT DISPATCHES IS NOT A ROW THAT EXERCISES ITS
MECHANISM** (GXBegin: 63 478 dispatches, 0 bytes captured). **A CAPTURE THAT ARMS AND ENDS SYMMETRICALLY CAN STILL
HAVE CAPTURED NOTHING** — check the BYTE count and the store count, never the arm count. **A STREAM COMPARISON OF
TWO EMPTY STREAMS PASSES FOR FREE.** **A SHARE RANKS A FUNCTION; ENTRY REACHABILITY DECIDES WHETHER A ROW CAN TAKE
IT** — AP-EF re-measured it at the small end: nine leaves worth 0.129 % took 0 calls because their callers are
in-chunk. **A SIZE-ONLY BATCH BUYS BRANCHES THE CONTENT NEVER TAKES** (AP-CH 40 of 128 — against AP-ED batch 3's
**0 of 30** and AP-EF's 9 of 134, whose nine are reachability, not branches: **PREFER ONE PIECE OF MANY FUNCTIONS
OVER MANY PIECES OF ONE**). **A 900-FRAME NON-DISPATCH IS NOT YET A HOLD — and it OVER-COUNTS about 5×.** A ROW
THAT NEVER DISPATCHES IS NOT COVERAGE. **A FOUR-BYTE FUNCTION THAT REFUSES ON "returns but does not end in blr" IS
A CLAMPED SYMBOL EXTENT.** A CHARGE FIX IS A TIMELINE FIX — and **a ZERO charge delta is a measurement**. **A
CHARGE DELTA MAY BE PURE ATTRIBUTION: prove it with the frame block total.** AN UNCONDITIONAL CREDIT IS NOT THE
SAME RULE AS A BUDGET-TESTED ONE (AP-DE vs AP-DW). **A `SELFDC`/`blocked` test must read the REACHABLE set.** **A
CONDITIONAL `bclr` IS AN EXIT *AND* A FALL-THROUGH.** **PRICE THE PIECE COUNT AGAINST THE SHARE — and re-price the
brief's own arithmetic before emitting it** (AP-EF: the free-row seam is under 1 %, not 4.5-5 %).
**`[NativeIndirect]` IS NOT A METER OF UNMIGRATED WORK.** WHEN A REFERENCE MOVES, MEASURE THE PICTURE, NOT THE
HASH. `TLS_NATIVE_REGS=1` ALONE ARMS NOTHING — the comparison needs `TLS_NATIVE_CHECK`. A FIXED EMITTER DOES NOT
REWRITE THE BODIES ALREADY ON DISK. **THE EMITTER CAN BE WRONG TOO — AND SO CAN THE PLANNER, THE SYMBOL TABLE AND
THE HAZARD TRACKER.** A FABRICATED lr IS ALSO A STORE (AP-DR; the leak tag must stay absent). THE TRACE PATH MUST
BE RELATIVE. A COUNTED-LOOP HELPER CHARGES ONCE AT ITS HEAD. A ONE-ROW GATE IS THE CHEAPEST BISECT AND IT IS
DECISIVE. A 2 100-frame check is not the gate (the popup is 3 500). **A GATE IS ONLY A GATE ON A QUIET HOST — now
measured two-sided on ONE binary: loaded ⇒ D48DE66F/F6B2DA25, quiet ⇒ A81F3E35/54CB46BD.** A DETERMINISTIC POPUP
MOVE IS NOT HOST NOISE (and a NON-deterministic one is: two attempts of the same binary differing IS the
fingerprint). A WRAPPING `rlwinm` (MB > ME) IS NOT AN EMPTY MASK. **THE GX FIFO IS THE GUEST'S OUTPUT AND ONLY
`gx_pipeline_feed_byte/feed_bytes` SEE ALL OF IT** — the AP-ED deferred feed is how a piece that STORES to it is
expressible, and its publish is closed unconditionally at the TOP of `tls_native_verify`. **`dcbt`/`dcbtst` ARE
no-ops; `dcbf`/`dcbi`/`dcbst` ARE NOT** — the chunk calls `ppc_fallback_instruction`, the runner's
`handle_instruction_fallback` makes it a no-op that **ends the block at `cia+4`**, so it is a hand-over form, NOT
an exception. **A SELF-RECURSIVE REGION ROW CAN DISPATCH WITH A WRONG `r1` WHILE pc, lr AND EVERY STORE AGREE.**
`[NativeLeak]` PRINTS ONLY ON A LEAK — its absence is the zero. A yielding row is exactly one dispatch; `_yield`
keeps the callee's lr on a suspension; a region with a back edge pays the chunk's own cycle costs;
`stwux/stwu/lwzu/stbu/lbzu/psq_lu` update rA **and so do `sthux`/`sthu`**; a record form sets CR0; `mtctr + bdnz`
leaves CTR = count − passes; `ret:<off>` is entry-relative; `-is` immediates are high-half; byte access via
`mem_read8/mem_write8`; `lfs/lfsx` and every single-precision RESULT write BOTH `fpr[d]` and `ps1[d]`; `psq_l`
writes ps1; `fcmpo` writes CR0 AND FPCC; `sraw/srawi` and `addic` write XER[CA]. **Paired-single ops must call the
core's `ppc_ps_*` helpers by their exact names**; `ps_merge*`/`ps_mr`/`ps_sel` are inline assignments, `ps_sel`
compares the SINGLE, `ps_cmp*` is `ppc_fcmp` with the ordered flag. Sandbox: `Move-Item` to `build/` where
`Remove-Item` fails. Carried: `--blocks 0` = UNLIMITED and unusable; the handover must be 1 680; if `git status`
shows files you did not edit, stop.

## Definition of done for the session

One of: **the `cls none` dyn slice**, **the two exception forms** (`mtmsr` + `dcbi`), **`ps_neg` + the
`ppc_ps_neg_op` helper**, **the self-recursive-region defect**, **the 113 unproven rows exercised**, or **Phase 1's
link target** — plus, for any batch: gate PASS with `--check-rows` clean under
`TLS_NATIVE_CHARGE=1;TLS_NATIVE_CHECK=1;TLS_NATIVE_SELFTEST=1;TLS_NATIVE_LEDGER=1;TLS_NATIVE_REGS=1`, **zero
`[NativeCheck]` of every kind**, no `[NativeLeak]` line, `[NativeMem] … 0 differing byte(s)` and 0 non-RAM calls,
**`[NativeFifo]` with a NON-ZERO `stream(s) compared` and a non-zero byte count whenever a FIFO row is in the
batch, and its `differing` at 0**, charge = ledger (and ANY charge delta explained line by line against the
previous gate's ledger — with the **frame block total** as the tie-breaker for whether it is attribution or a
timeline move), `[NativePiece] … 0 wrong register file` with the `register file compared on every call: YES` line
present, the references as currently recorded in `tools/invariant.ps1` (handover 1 680, popup `A81F3E35…`, content
`54CB46BD…`, save 1 348 992 / 29 344 B), a binary hash in `logs_ap/exe_batch<N>.sha256`, reconcile clean
(`python tools/port_reconcile_rows.py`), `port_row_evidence.py <gate log>` reporting no undispatched enabled rows,
an armed register check whose row count did not grow (it is 0), and a control run first **with nothing else running
while the gate is in flight**. If a row is held or a mechanism's branch is unexercised, prove it with the counter
and put the measurement inline in both manifest copies **and in the handover**. If a row dispatches only a handful
of times, say the number.
