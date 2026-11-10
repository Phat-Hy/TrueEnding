# TRACK B — NEXT SESSION (paste as the first message of the session)

> Previous brief: `git log --oneline -- docs/NEXT_SESSION_TRACK_B.md`. Read `DEEPSEEK_HARNESS_HANDOVER.md`
> §5c.46 **AP-EM** first (**THE SELF-RECURSIVE REGION ROW IS LANDED AND THE DEFECT WAS THE PROBE'S OWN STOP RULE —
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
> IS NOT JUST AN EARLY WARNING, IT IS A SUFFICIENT ONE** — AP-EL measured it predicting the content hash on nine
> builds, per sampled frame; (c) **NEVER BISECT WITH A HAND-ROLLED REPLICA OF THE GATE** (AP-EK's gave a third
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
> NESTED return, so the row and its body were both right and the probe was wrong.

You are **Track B** (native PC port) for *Project The Maybe(Not) Last Story*. Workspace
`G:\Program\Project The Maybe(Not) Last Story`, branch `track-b`. The destination is a native x86-64 build
from decompiled C, not a faster static-recompilation runner.

## The one-sentence state

**The accepted state is 2 148 rows — gate PASS attempt 1 on a quiet host (`logs_ap/gate_b73_apem_d4280.log`) at
popup `A81F3E35…`, content `54CB46BD…`, handover 1 680, save 1 348 992 / 29 344 B — with `[NativeCharge]`
45 225 795 = `[NativeLedger]` (190 451 607 calls), 3 539 888 206 bytes compared / 0 differing / 0 non-RAM, no
`[NativeLeak]` line, the register file compared on every one of the 177 474 658 piece calls with 0
disagreements, `[NativeCheck]` 0 of every kind, 2 148 pcs probed for 2 148 rows, `[NativeFifo]` 395 328 956 pipe
stores deferred / 27 655 041 streams over 1 259 360 736 bytes / 0 differing / 0 length skew, and the frame block
total is 37 884 596 for the SEVENTH consecutive gate, bit-identical at every sampled frame — 24.36 % of sampled
dispatches fully migrated / 40.34 % with some piece migrated (50.24 % / 83.20 % without the guest idle loop).**

## State you inherit (verify, do not trust)

| item | value |
|---|---|
| runner | **2 148** enabled manifest rows (237 commented: **113** `UNPROVEN (AP-DO)`, **124** held by measurement — 117 before AP-EL + AP-EL's 8 − AP-EM's 1), `port_split_bl.py --check-rows` clean **0 of 2 148**, binary **`0951E8CCC30B9C0B0904AB1A2E00144007583BFFD4B936E891A0F5096B6CEEC4`** (`logs_ap/exe_batch60.sha256`), 536 body files, 1 008 objects (linked), 137.63 MB |
| gate | **PASS attempt 1**, `logs_ap/gate_b73_apem_d4280.log` — handover 1 680, popup **`A81F3E35…`** (luma 89.89, bright>250 0.0185), content **`54CB46BD…`** (luma 38.20, 0.00 %), save 1 348 992 / 29 344 B, reached Game |
| gate log NOT to trust | **`logs_ap/gate_b63_apel_full47.log`** is the 47-row AP-EK state (content `65517FCF…`, total 37 884 577) and the bisect's nine logs (`gate_b64`…`gate_b71`) each describe a SUPERSEDED subset — none of them describes the shipped binary. `logs_ap/gate_b61_piece.log` (AP-EK's own failed gate) and `logs_ap/bisect_all_on.log` (a hand-rolled replica) are historical, and **_`gate_b72_apel_land39.log` describes the 2 147-row AP-EL state, superseded by AP-EM's 2 148_** |
| counters | `[NativeCharge]` **45 225 795** = `[NativeLedger]` (190 451 607 probes, 2 148 pcs), `[NativeMem]` 3 539 888 206 bytes / **0 differing** / **0 non-RAM calls**, `[NativePiece]` **177 474 658** calls, **0/0/0/0**, `[NativeSelftest]` PASS, `[NativeCheck]` 0, no `[NativeLeak]` line |
| `[NativeFifo]` | **395 328 956** write-gather-pipe store(s) deferred, **27 655 041** stream(s) compared over **1 259 360 736** byte(s), **0 differing**, **0 length skew**; 380 903 214 capture(s) taken. **A run whose `stream(s) compared` is 0 has proved the arm INERT, not that the form works** |
| charge | **45 225 795**, i.e. **+25 482 across AP-EM — ONE row, to the digit**: per-row ledger diff against `gate_b72_apel_land39.log.a1` is the single new line `0x800D4280 probe=174 blocks=25 482`, **pre-existing rows changed 0**, probe growth exactly **+174**. AP-EL's own **+91 958** is under it (7 charging new rows / +91 548 + 410 churn). **The frame block total is 37 884 596** — the invariant, **bit-identical at all 118 sampled frames** |
| `[NativeInline]` | 2 343 629 in-block calls, 6 846 408 dispatches absorbed, 15 916 suspended-without-writing-lr, 10 587 LEFT their chunk, 122 250 stack words repaired |
| register check | **0 rows / 0 disagreeing calls**. `TLS_NATIVE_REGS=1` is in the gate env; the summary prints `register file compared on every call: YES (TLS_NATIVE_REGS=1) - 0 disagreements is a measurement, not an unarmed run`. **`tools/native_check.ps1` does NOT arm it — pass `-ExtraEnv "TLS_NATIVE_REGS=1"`** |
| pixel A/B | `tools/ppm_diff.py a.ppm b.ppm [--crop x0,y0,x1,y1]`; `docs/apdz_tools/ppm_stats.py <ppm>` prints the gate's own luma/bright statistics |
| held rows | **124 by measurement**: 117 before AP-EL, AP-EL's 8 (the seven rows that took **0 calls** in the 3 520-frame gate — `0x8049AA5C`, `0x8049AA74`, `0x80083B28`, `0x80083DF0`, `0x8067E718`, `0x8067E80C`, `0x805F32A8` — plus **`0x8004CEBC`**, the AP-EK culprit), less **`0x800D4280`, which AP-EM LANDED** |
| latent (named) | **two.** (1) **`0x8004CEBC`** (tail of `fn_8004CD5C`, 133 400 dispatches): every per-row instrument clean, and it still shifts the schedule at ONE frame — **a back edge that hands its head back INTO ANOTHER PIECE** (`0x8004CF18 -> 0x8004CDC4`, and `0x8004CDC4` lies inside piece 0). This is NOT a stop-rule question (a yielding row is `one_dispatch`, so the oracle loop never runs) — it is the piece-cut/yield form. (2) **every body emitted before AP-EE omits the chunk's FP guard**, and that guard is an **`MSR[FP]` write** — the AP-EL and AP-EM rows were emitted under the fixed emitter and carry it; older bodies do not |
| unproven (113) | still commented `UNPROVEN (AP-DO)`; AP-DY proved run length is not the lever. They need **targeted input or a save-state** |
| indirect (measured) | 7 281 900 indirect calls over 1 723 (site,target) pairs; migrated share **84.8 %**. **The census TOTAL does not shrink when a `dyn` row lands** — it is an lr-change instrument |
| dispatch-weighted progress | `python tools/port_progress.py --coverage`: **every piece 24.36 %** (**50.24 %** without `SelectThread`, the idle loop at 51.5 %); **some piece 40.34 %** (**83.20 %** without idle) |
| what is left, priced | `python docs/apdz_tools/dispatch_left.py [N]` — rowless 2 995 / 56.33 %. **The next decision is PIECE COUNT, not share**: `tex_bakeCharacterTexture` 0.092 % is **43 pieces**, `fn_8057D8C4` 0.073 % / 10, `fn_8049AA1C` 0.048 % / 4 (2 landed), `atoi` 0.040 % / 2 (landed). **`memcpy`, `ps_neg`, the `blr` family and the AP-EK slice are DONE** — do not re-price them |
| `SelectThread` / `CXUncompressLZ` | 51.510 % (idle, needs no migration) / 2.839 % (entry-unreachable) — neither is work |

## Do first — one control run, and believe it before anything else

```powershell
pwsh -NoProfile -File logs_ap\perf\cadence_run.ps1 -Tag base_next39 -Frames 900
TLS_* is scrubbed by the script; take logs_ap/HOST.lock, delete it after, ONE tls_runner at a time
(Get-Process first). Accepted reference: frame 180 reads 321000 blks, frame 300 CPU low-teens ms and Gfx
high-teens, shadow clean. AP-EL's control (base_next38): 13.60 / 12.42 ms, Gfx 20.05 at frame 300, exit 0,
wall 32.2 s. A 900-frame run cannot read the handover or vtx2100 (both past frame 1 680) — READ THE FRAME ROWS,
not the RENDER/STALL tag. A loaded host fakes everything, including the gate: AP-EK's gate was 2/2 deterministic
and a third attempt host-moved; AP-EL's reproduction gate was 3/3 identical on a quiet host. Run nothing else
while a gate is in flight.
```

## Next work, in order

**1. `0x8004CEBC` — THE LAST NAMED SCHEDULE-SHAPE LATENT (AP-EM landed the other one).** AP-EL's culprit is
held, not fixed: a region whose back edge yields to a head that lies **in another piece**
(`0x8004CF18 -> 0x8004CDC4`, and `0x8004CDC4` is inside piece 0 of the same function) shifts the frame schedule at
one frame and moves the content reference, with every register, store and FIFO byte in agreement. **AP-EM proved
this is NOT a stop-rule question** — a yielding row is `one_dispatch`, so the oracle's re-dispatch loop never runs
and the entry-lr condition cannot be what differs. **And AP-EM read the two bodies, which settles WHAT the cut is:**
piece 0 (the entry row `0x8004CD5C`) carries the WHOLE function as a region — 99 labels, through the epilogue at
0x8004CF30 and the back edge `label_8004CF18` with its loop yield — while the culprit tail (`0x8004CEBC`) is a
**SECOND ENTRY into that same loop** (85 of the same labels), cut at the call continuation `0x8004CEB8 ->
0x8004CEBC`. So it adds native coverage only for dispatches that arrive at the continuation, and its yield head is
a label the OTHER piece owns. The rule to decide, with the measurement behind it: **a call-continuation piece whose
region is a subset of another piece of the same function is redundant coverage, and its back-edge hand-over moves
WHERE the dispatch boundary falls (the `−19` at f2790) without changing any guest-visible value.** A planner rule
("do not cut at a continuation inside a region that already covers it when the piece's yield head lies outside the
piece") would refuse exactly the row that moved AP-EK's reference frame — but it changes the plan of every function
with that shape, so it needs `bclr_audit.py`, `dispatch_left.py` and `--check-rows` on all 2 148 rows before any
gate, and the 0.032 % is the honest price of not having a schedule-sensitive row. Re-measure the row alone with
`tools/gate_once.ps1` if the rule is attempted — the fingerprint is the frame total at f2790 (321 019 ⇔ reference,
321 000 ⇔ moved).

**2. THE FP-GUARD RE-EMIT (AP-EE's latent) — a body-only change that needs its own gate.** Every body written
before AP-EE omits `ppc_fp_available_inline`, and that guard is an `MSR[FP]` **write**; it diverges only on the
calls that enter with FP disabled (none has hit it in 177 M calls, but the re-emit closes it). `python
tools/port_emit_batch.py --write --fns "…"` per slice (bodies only — `apdz_apply.py` asserts on an empty append),
then `--check-rows`, the armed 900-frame check with `TLS_NATIVE_REGS=1`, and a gate.

**3. THE `blocked` TAIL — priced, and it is a BAD trade unless done in bulk.** 243 functions / 0.413 % / ~2 379 rows
(`docs/apdz_tools/blocked_price.py`). Emit in ~50-row slices, skip the piece monsters, and check **entry
reachability** — and the sharper version AP-EJ measured: check that the row's own path reaches its tail pieces.

**4. The 113 `UNPROVEN` (AP-DO) rows need targeted content.** `fn_800B47AC` alone holds 33, then `fn_800AF544` 16,
`fn_800B5994` 7, `wcs_vformat` 7, `fn_800AC6DC` 6, `fn_804766B0` 6. `docs/apdz_tools/toggle_unproven_rows.py
on|off` installs/holds all 113 at once; `docs/apdz_tools/unproven_report.py <log>` is the census. A 6 000-frame
gate is priced (`tools/invariant.ps1` hardcodes `--frames 3520`; add `-Frames`, keep the input after 3 500).
`0x80615F30` (AP-EG's hold) and the seven AP-EL 0-call rows are the rows worth re-testing there.

**5. Phase 1's link target — a BUILD-side endianness retrofit, not a compile problem (AP-DZ4 §3).** 990 of 990
units compile (100 %, 8 excluded); the retrofit is **288 units / 996 pointer puns** / 0 bitfield decls / 0 `be*`
calls. Worst units: `game_net_voice_chat.c` 53, `game_net_patch_apply.c` 53, `game_town_castle_gate.c` 33.
`src/` is read-only, so this must be a build-time transform or a generated copy; that design question is the task.

**Aurora: the AGENTS.md §1 exit criteria are met (P1/P3, AP-BR's P4, AP-BX's present split) — that briefing item
is stale rather than open work.**

## How to bisect with the gate without paying for three attempts

`tools/gate_once.ps1 -Log <log>` invokes `tools/invariant.ps1` **verbatim** (same exe, env, args, shots and
references — it is not a replica) and stops the retry loop once **attempt 1** has written its verdict; on a quiet
host attempt 1 is the whole gate (AP-EL: nine builds, and the two states that also ran 3 attempts agreed 3/3).
It exits 0 on PASS and 1 on FAIL, and prints the per-attempt row. Then:

```powershell
python -c "import re;…"   # diff [Runner] Frame rows against logs_ap/gate_b62_revert.log.a1
```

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

`TLS_NATIVE_FRAMECHG=1` finds the FIRST differing frame, a block trace of that frame names the dispatch, and
`[NativeRetCh]`/`[NativeLedger]` give the per-row split. **The decisive tool is the per-row ledger diff**: pair
`^\[NativeLedger\]\s+0x([0-9A-F]{8}).*probe=(\d+).*blocks=(-?\d+)` from the old and new GATE logs and sum — it must
equal the `[NativeCharge]` delta to the digit (AP-EL: +91 958 = +91 548 new rows + 410 churn). **A delta that is
pure ATTRIBUTION is proven by the FRAME BLOCK TOTAL**, not by the charge sign: pair `^\[Runner\] Frame (\d+)
\((\d+) blks\)` and sum — 37 884 596 in the last six gates, and **bit-identical at every sampled frame** is the
strong statement (AP-EL). **Do NOT use a 900-frame ledger diff for this.**

## Re-emitting / reinstalling a batch

`python tools/port_emit_batch.py --write --fns "<pc>:<name>:<src>,…"` writes the bodies and appends a row for
every piece the manifest does not have — including pieces the manifest has COMMENTED as `UNPROVEN`. **Use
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
appear. **`AP-EE`, `AP-EI`, `AP-EJ`, `AP-EK`, `AP-EL` and `AP-EM` are now used; `AP-EN` is free.** A second batch of the
same mechanism shares the tag with `(BATCH 1)` / `(BATCH 2)`.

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
TIMELINE FIX** — and **a ZERO OR ±2 charge delta is a measurement**. **A CHARGE DELTA MAY BE PURE ATTRIBUTION:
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
stop. **A HOLD CHANGES THE MANIFEST, SO FINALIZE HOLDS BEFORE THE GATE.**

## Definition of done for the session

One of: **`0x8004CEBC` and the loop-across-a-piece-cut rule**, **the FP-guard re-emit (AP-EE's latent)**,
**the 113 unproven rows exercised**, or **Phase 1's link target** — plus, for any batch: gate PASS with
`--check-rows` clean under `TLS_NATIVE_CHARGE=1;TLS_NATIVE_CHECK=1;TLS_NATIVE_SELFTEST=1;TLS_NATIVE_LEDGER=1;
TLS_NATIVE_REGS=1`, **zero `[NativeCheck]` of every kind**, no `[NativeLeak]` line, `[NativeMem] … 0 differing
byte(s)` and 0 non-RAM calls, **`[NativeFifo]` with a NON-ZERO `stream(s) compared` and a non-zero byte count
whenever a FIFO row is in the batch, and its `differing` at 0**, charge = ledger (and ANY charge delta explained
line by line against the previous gate's ledger — with the **frame block total at every sampled frame** as the
tie-breaker for attribution vs a timeline move), `[NativePiece] … 0 wrong register file` with the `register file
compared on every call: YES` line present, the references as currently recorded in `tools/invariant.ps1` (handover
1 680, popup `A81F3E35…`, content `54CB46BD…`, save 1 348 992 / 29 344 B), a binary hash in
`logs_ap/exe_batch<N>.sha256`, reconcile clean (`python tools/port_reconcile_rows.py`), `port_row_evidence.py
<gate log>` reporting no undispatched enabled rows, an armed register check whose row count did not grow (it is 0),
and a control run first **with nothing else running while the gate is in flight**. If a row is held or a
mechanism's branch is unexercised, prove it with the counter and put the measurement inline in both manifest
copies **and in the handover**. If a row dispatches only a handful of times, say the number.
