# TRACK B — NEXT SESSION (paste as the first message of the session)

> Previous brief: `git log --oneline -- docs/NEXT_SESSION_TRACK_B.md`. Read `DEEPSEEK_HARNESS_HANDOVER.md`
> §5c.46 **AP-EB** first (the **`blocked` class is a form now**: a same-chunk `bl` whose callee can RETURN
> but whose own execution LEAVES the chunk is a one-dispatch **`SELFDC`** row — 1 765 rows, 24 new rows
> dispatched, 32 HELD for 0 dispatches, gate PASS attempt 1 at the **UNCHANGED** references, and the charge
> moved **−565 blocks** for a reason that closes exactly). **What it learned that must not be re-learned:**
> (a) the form is **one dispatch** — the body pays the chunk's own `DC` costs, reproduces the pre-call and
> `return_dispatch_` tests, and hands over the pc the callee's dispatch ended at; (b) **the left-chunk
> branch fired 0 times in the gate** — the rows and the `SELFDC` accounting are certified, that branch is
> not yet evidence (the counter is the missing `LEFT their chunk` line); (c) a `SELFDC` test taken off a
> piece's LINEAR range is wrong — it must read the REACHABLE set (the audit caught `0x8067FD9C`); (d) a
> charge delta below the field-cut granularity is invisible **but still has to be explained line by line**
> (−2 856 from three new returning pieces' chained returns, +2 291 from the shifted content). Then
> **AP-EA** (the dynamic-exit form: `dyn` atom, `tls_native_probe_dyn`, `[NativeIndirect]` is NOT a meter
> of unmigrated work), **AP-DZ4** (the row-emission queue is empty; Phase 1 is 996 puns / 288 units),
> **AP-DZ3/AP-DZ2/AP-DZ/AP-DY/AP-DX/AP-DW** (the budget-tested credit), AP-DV (the register check is an
> acceptance criterion), AP-DU … AP-CP.

You are **Track B** (native PC port) for *Project The Maybe(Not) Last Story*. Workspace
`G:\Program\Project The Maybe(Not) Last Story`, branch `track-b`. The destination is a native x86-64 build
from decompiled C, not a faster static-recompilation runner.

## The one-sentence state

**The accepted state is 1 765 rows — gate PASS attempt 1 (`logs_ap/gate_b45_apeb2.log`) at popup
`A81F3E35…`, content `54CB46BD…`, handover 1 680, save 1 348 992 / 29 344 B — with `[NativeCharge]`
43 245 240 = `[NativeLedger]` (96 093 000 calls), 1 519 904 806 bytes compared / **0 differing**, 0
`[NativeLeak]`, the register file compared on every one of the 83 091 215 piece calls with **0
disagreements**, no undispatched row, and the **`blocked` class — 1 193 functions, 1 138 with no row, the
largest on the board — expressible as a one-dispatch `SELFDC` row**, certified on 24 rows whose blocking
branch (the callee LEAVING its chunk) is landed, audited, and **not yet exercised by this content**.**

## State you inherit (verify, do not trust)

| item | value |
|---|---|
| runner | **1 765** enabled manifest rows (56 emitted this batch, 32 of them HELD), `port_split_bl.py --check-rows` clean **1 765/1 765**, binary **`2BE1F160739F508BAE8F53C8E0B369D081CAB5AC9C4701B4784EF66DC4CA407C`** (`logs_ap/exe_batch43.sha256`), 286 native body files, 758 objects, 136.44 MB |
| gate | **PASS attempt 1**, `logs_ap/gate_b45_apeb2.log` — handover 1 680, popup **`A81F3E35…`** (luma 89.89, bright>250 0.0185), content **`54CB46BD…`** (luma 38.20), save 1 348 992 / 29 344 B |
| counters | `[NativeCharge]` **43 245 240** = `[NativeLedger]` (96 093 000 native calls), `[NativeMem]` 1 519 904 806 bytes / **0 differing** / 0 non-RAM, `[NativePiece]` 83 091 215 calls, **0/0/0/0**, `[NativeSelftest]` PASS, `[NativeCheck]` 0, `[NativeLeak]` 0, `[NativeCont]` 14 103 |
| charge | the batch moved it **−565**: −2 856 from three new RETURNING pieces whose same-chunk returns CHAIN (the AP-DW credit, 84 021 calls) + 2 291 from the shifted content. **The references did not move** — the AP-DZ lesson again: below the field-cut granularity. Credit counts this run: **124 332** of **5 115 051** same-chunk RETURN pieces |
| `[NativeInline]` | **369 395** in-block calls, **4 716 339** dispatches absorbed, **13** suspended-without-writing-lr, **218** stack words repaired (AP-DR), **0** left their chunk (the AP-EB branch, unexercised) |
| register check | **0 rows / 0 disagreeing calls** at 3 520 frames *inside the gate itself* (`TLS_NATIVE_REGS=1` is in the gate env). `pwsh -NoProfile -File tools/native_regs.ps1 -Tag <t> -Frames 3520` |
| the criterion | the gate command carries **`TLS_NATIVE_REGS=1`** and the `[NativePiece]` summary prints `register file compared on every call: YES (TLS_NATIVE_REGS=1) - 0 disagreements is a measurement, not an unarmed run` |
| pixel A/B | `tools/ppm_diff.py a.ppm b.ppm [--crop x0,y0,x1,y1]` — differing pixels, bounding box, mean/max &#124;Δ&#124;, which channels moved |
| held rows | **36 row-wise**: `0x801F43E8` (AP-DZ2, sentinel as a return address), three AP-EA continuations (`0x8008E740`, `0x8008E78C`, `0x8009EDA4`), and **32 AP-EB rows that took 0 dispatches** (all of `fn_804DF4BC`, four of `fn_800A7ACC`, `__pformatter`'s `%f`/`%e` and error paths). Each is commented in both manifest copies with its measurement inline |
| latent | **none known.** `fn_8046E890`, `net_listClearAll` (AP-DX) repaired and gated; `0x807251DC` is emitted but deliberately not a row |
| unproven (113) | still commented `UNPROVEN (AP-DO)`; AP-DY proved run length is not the lever (6 000 frames dispatches 0 of 113). They need **targeted input or a save-state** |
| indirect (measured) | the census (`logs_ap/perf/ind_apdw211.log`, gate env + `TLS_NATIVE_INDIRECT`) reports **7 281 900** indirect calls over **1 723** (site,target) pairs. The migrated share — pairs whose **target's containing function** holds a row — is **84.8 %**. **The census TOTAL does not shrink when a `dyn` row lands** (it is an lr-change instrument); do not read it as unmigrated work |
| the next wall, sized | **`blocked`: 1 193 functions, 1 138 with no row** — `fn_8012F440` (15 564 B, 78 pieces), `fn_804D25D4` (734), `player_updateEquipment` (128), `fn_806BCD40` (196), `dialog_updateScriptState` (77), `collision_queryGeometry` (45), `net_queue_transitionState` (131). Price with `python build/apeb_price.py` (this session's throwaway, in `build/`) or port it into `docs/apdz_tools/` |

## Do first — one control run, and believe it before anything else

```powershell
pwsh -NoProfile -File logs_ap\perf\cadence_run.ps1 -Tag base_next31 -Frames 900
Take logs_ap/HOST.lock, delete it after, one tls_runner at a time (Get-Process first). Frame 300 CPU low
teens ms, Gfx high teens (AP-EB's control read 12.87 / 11.21 at frames 180/300, Gfx 14.38; AP-EA 12.87 /
11.21; AP-DX 13.09 / 18.98). A 900-frame control cannot read the handover or vtx2100 — both are past frame
1 680 — so cadence_run.ps1's RENDER/STALL tag will say STALL for a run that simply stops early; read the
frame rows, not that tag. A loaded host fakes EVERYTHING. Gfx ~50 ms or handover 720 → stop.
```

## Next work, in order

**1. THE `blocked` CLASS AT SCALE — but choose by MEASURED DISPATCH COUNT, not by indirect calls.** AP-EB
opened 1 193 functions (1 138 with no row) and the batch chose its four by indirect-call rank, which puts
UI formatters first and hot gameplay functions nowhere. The runner already has the instrument the strategy
block describes: `TLS_COVERAGE=1` samples the dispatch PC every 8th block, resolves it through
`config/symbols.txt` and writes `logs_ap/coverage.tsv`. Run it over the gate's content, join it against
`--classify`'s `blocked` list, and take the top functions by real dispatches. Then emit in batches of
~50 rows, expect a third to half to never dispatch, and hold them with
`python docs/apdz_tools/hold_undispatched_rows.py <gate log> --write` (new this session; it reads the
undispatched set from the gate's own `[NativeLedger]` and keeps the two manifests byte-identical).

**2. EXERCISE THE AP-EB HAND-OVER.** The claim that a callee which leaves its chunk is a hand-over is
implemented and audited but **0 calls of evidence**: `[NativeInline]` has no `LEFT their chunk` line. Find
content that takes a blocked callee's exit (the `%f`/`%e` formatting paths of `__pformatter` are the
obvious candidates, and `atn_Task_resume`'s recursion never reaches its call site), or instrument one
callee's exit with `TLS_NATIVE_TRACE_PC`. Until then say it with the counter, exactly as AP-DX did with
`0x807251DC`.

**3. A SIZE-ONLY BATCH.** `font_renderString` (91 pieces, 77 clean), `fn_8009ADA4` (35 pieces),
`fn_801370F4`, `fn_803F9624` (18 pieces) are expressible TODAY with no new mechanism — the cheap batch a
session can certify in a day.

**4. The 113 `UNPROVEN` (AP-DO) rows need targeted content.** `fn_800B47AC` alone holds 33 of them
(`game_sprite`, a GQX6/GX sprite emitter with an r7 mode argument), then `fn_800AF544` 16, `fn_800B5994` 7,
`wcs_vformat` 7, `fn_800AC6DC` 6, `fn_804766B0` 6. `docs/apdz_tools/toggle_unproven_rows.py on|off`
installs/holds all 113 at once; `docs/apdz_tools/unproven_report.py <log>` is the census. A 6 000-frame
gate is already priced (add `-Frames` to `tools/invariant.ps1` — it hardcodes `--frames 3520` at line
425 — and keep the new input after frame 3 500).

**5. Phase 1's link target — a BUILD-side endianness retrofit, not a compile problem (AP-DZ4 §3).**
990 of 990 units compile (100 %, 8 excluded); the retrofit is **288 units / 996 pointer puns** / 0 bitfield
decls / 0 `be*` calls. Worst units: `game_net_voice_chat.c` 53, `game_net_patch_apply.c` 53,
`game_town_castle_gate.c` 33. `src/` is read-only, so this must be a build-time transform or a generated
copy; that design question is the task.

**Aurora: the AGENTS.md §1 exit criteria are met (P1/P3, AP-BR's P4, AP-BX's present split) — that
briefing item is stale rather than open work.**

## How to work a register row when one appears again

`tools/native_regs.ps1 -Frames 900` (38 s) names the row and its `first=<reg>`; add `-TracePc <pc>
-ExtraEnv "TLS_NATIVE_REGDIF=1"` for every differing register plus r0 (excluded from the comparison),
r31/r30, entry_xer/oracle_start_xer and the oracle's guard (`logs_ap/perf/regs_apdv_regdif5.log` is the
worked example). Repair by translating the chunk's own instruction sequence for that pc range, in order,
with `ppc_*` helpers; re-run 900 frames until the row leaves; 3 520 for the measurement; then the gate.

## How to work a CHARGE row

`TLS_NATIVE_FRAMECHG=1` finds the FIRST differing frame, a block trace of that frame names the dispatch,
and `[NativeRetCh]`/`[NativeLedger]` give the per-row split. A charge change feeds the field budget, so it
moves the timeline: measure it as a controlled A/B with both reference PPMs captured (`cadence_run.ps1
-Shots "2800,3500" -ExtraEnv "TLS_NATIVE_CHARGE=1;TLS_NATIVE_CHECK=1;…"`), and argue any reference move
with `tools/ppm_diff.py` pixel counts. **A charge delta that does NOT move the picture still has to be
explained line by line** (AP-EB: −2 856 + 2 291 = −565, and the diff of the two gate ledgers is how).

## Re-emitting / reinstalling a batch

`python tools/port_emit_batch.py --write --fns "<pc>:<name>:<src>,…"` writes the bodies and appends a row
for every piece the manifest does not have — including pieces the manifest has COMMENTED as `UNPROVEN`,
which then become ACTIVE rows. **Use `python docs/apdz_tools/apdz_apply.py "<fns>"`** when you want
`build/manifest_full.tsv` kept byte-identical (it snapshots, runs the batch, mirrors the appended block and
asserts the two copies agree). A **row whose SHAPE changed** needs it removed first:
`python build/reset_one_row.py 0x<pc>` (new this session) then re-run the batch — a re-emit rewrites a body
but never a row the manifest already has (AP-DD), and AP-EB shipped a `selfdc` row that had to become `dyn`
exactly that way. `python build/toggle_row.py <pc> on|off` installs/holds ONE row;
`docs/apdz_tools/hold_undispatched_rows.py <gate log> --write` holds a MEASURED set. `build/manifest_full.tsv`
is gitignored; `port/native/manifest.tsv` is the tracked one — keep them byte-identical.

`python tools/port_native.py` regenerates `recomp/tls_native_decls.h` + `recomp/tls_native_cases.inc` from
the manifest (`--check` fails if stale). **Run it after every manifest edit and before the build.**

Two text-pass fixers exist (a fixed emitter does not rewrite a body already on disk):
`tools/port_fix_lfs_ps1.py` (the `ps1` half of `lfs`) and `tools/port_fix_sraw_srawi_ca.py` (XER[CA]).
Both report by default, `--write` rewrites, are idempotent, and touch ONLY the emitter's own form.

## Traps (all measured)

A LATENT DEFECT IS ONE THE CONTENT NEVER STEPS ON — "the landmine is removed and nothing moved". A ROW THAT
NEVER DISPATCHES IS NOT COVERAGE (`port_row_evidence.py`; AP-EB held 32 of 56). A CHARGE FIX IS A TIMELINE
FIX. AN UNCONDITIONAL CREDIT IS NOT THE SAME RULE AS A BUDGET-TESTED ONE (AP-DE vs AP-DW), **and a
`bctrl`/`bctr` exit needs NO credit at all** (AP-EA). **A `SELFDC`/`blocked` test must read the REACHABLE
set, not the piece's linear range** (AP-EB: `0x8067FD9C`). **`[NativeIndirect]` IS NOT A METER OF UNMIGRATED
WORK** and `[NativeInline]`'s left-chunk line is the only evidence for the AP-EB hand-over (AP-EA/AP-EB).
WHEN A REFERENCE MOVES, MEASURE THE PICTURE, NOT THE HASH. `TLS_NATIVE_REGS=1` ALONE ARMS NOTHING — the
comparison needs `TLS_NATIVE_CHECK`; check the summary line before believing a 0. A FIXED EMITTER DOES NOT
REWRITE THE BODIES ALREADY ON DISK. THE EMITTER CAN BE WRONG TOO. A row can disagree about XER[CA] while
agreeing about XER at its boundary. A FABRICATED lr IS ALSO A STORE (AP-DR; `[NativeLeak]` must stay 0).
A CUT AT AN INDIRECT CONTINUATION INSIDE A REGION IS WRONG (AP-EA). THE TRACE PATH MUST BE RELATIVE. THE
PER-FRAME CHARGE TOTAL FINDS THE FIRST DIFFERING FRAME. A COUNTED-LOOP HELPER CHARGES ONCE AT ITS HEAD. A
HAND-OVER AT A PRE-CALL TEST IS NOT A DIFFERENT DISPATCH FROM ONE AT A LOOP HEAD. THE JOURNAL IS BLIND TO A
PATH THAT STORES THE SAME ADDRESSES. A ONE-ROW GATE IS THE CHEAPEST BISECT AND IT IS DECISIVE. A 2 100-frame
check is not the gate (the popup is 3 500). A GATE IS ONLY A GATE ON A QUIET HOST. A DETERMINISTIC POPUP MOVE
IS NOT HOST NOISE. A WRAPPING `rlwinm` (MB > ME) IS NOT AN EMPTY MASK. THE GX FIFO IS THE GUEST'S OUTPUT AND
ONLY `gx_pipeline_feed_byte/feed_bytes` SEE ALL OF IT. `port_emit_pieces.py` PARSES ITS THIRD ARGUMENT AND
NEVER USES IT. A yielding row is exactly one dispatch; `_yield` keeps the callee's lr on a suspension; a
region with a back edge (or a `SELFDC` piece) pays the chunk's own cycle costs; `stwux/stwu/lwzu` update rA;
a record form sets CR0; `mtctr + bdnz` leaves CTR = count − passes; `ret:<off>` is entry-relative; `-is`
immediates are high-half; byte access via `mem_read8/mem_write8`; `lfs/lfsx` and every single-precision
RESULT write BOTH `fpr[d]` and `ps1[d]`, while `fmr/fneg/fabs/lfd` write fpr only; `psq_l` writes ps1; must
be performed; `fcmpo` writes CR0 AND the FPCC field of FPSCR; `sraw/srawi` and `addic` write XER[CA].
Sandbox: `Move-Item` to `build/` where `Remove-Item` fails. Carried: `--blocks 0` = UNLIMITED and unusable;
the handover must be 1 680; if `git status` shows files you did not edit, stop.

## Definition of done for the session

One of: **the `blocked` class at scale, chosen by measured dispatch count**, the **AP-EB hand-over
exercised** (the `LEFT their chunk` counter non-zero), a **size-only batch** (`font_renderString` + the
mixed/split tail), **the 113 unproven rows exercised**, or **Phase 1's link target** — plus, for any batch:
gate PASS with `--check-rows` clean under
`TLS_NATIVE_CHARGE=1;TLS_NATIVE_CHECK=1;TLS_NATIVE_SELFTEST=1;TLS_NATIVE_LEDGER=1;TLS_NATIVE_REGS=1`,
zero `[NativeCheck]` of every kind, zero `[NativeLeak]`, `[NativeMem] … 0 differing byte(s)` and 0 non-RAM
calls, charge = ledger (and ANY charge delta explained line by line against the previous gate's ledger),
`[NativePiece] … 0 wrong register file` with the `register file compared on every call: YES` line present,
the references as currently recorded in `tools/invariant.ps1` (handover 1 680, popup `A81F3E35…`, content
`54CB46BD…`, save 1 348 992 / 29 344 B) — any change to a reference must be argued and recorded, never
silently re-recorded — a binary hash in `logs_ap/exe_batch<N>.sha256`, reconcile clean,
`port_row_evidence.py <gate log>` reporting no undispatched rows, an armed register check whose row count did
not grow (it is 0), and a control run first. If a row is held or a mechanism's branch is unexercised, prove
it with the counter (`0 call(s)`) and put the measurement inline in both manifest copies.
