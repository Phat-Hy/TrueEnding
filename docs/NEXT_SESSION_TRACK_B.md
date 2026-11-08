# TRACK B — NEXT SESSION (paste as the first message of the session)

> Previous brief: `git log --oneline -- docs/NEXT_SESSION_TRACK_B.md`. Read `DEEPSEEK_HARNESS_HANDOVER.md`
> §5c.46 **AP-EC** first (the **`blocked` class batch chosen by MEASURED dispatch count** — 1 796 rows,
> 49 more rows for 7 hot functions, gate PASS attempt 1 at the **UNCHANGED** references, and AP-EB's
> missing evidence closed: **the left-chunk hand-over fires 10 506 times** with every check clean), then
> **AP-EB** (the form itself: a same-chunk `bl` whose callee can RETURN but whose own execution LEAVES the
> chunk is a one-dispatch **`SELFDC`** row; the charge moved and closed exactly). **What they learned that
> must not be re-learned:** (a) **choose the class by measured dispatch count** — `logs_ap/coverage.tsv`
> joined with `classify()` (`docs/apdz_tools/blocked_hot.py`) says only **291 of the 1 193 blocked functions have any
> samples**, and the hottest are `std_cos` 0.242 % / `std_sin` 0.239 %, not the UI formatters the
> indirect-call rank put first; (b) `fn_80209960` is **146 pieces for 0.026 %** — price a piece-count
> against the share before emitting; (c) the hand-over path makes `[NativeInline]`'s stack repair
> load-bearing (218 → **78 389**); (d) a `SELFDC`/`blocked` test must read the REACHABLE set, not the
> piece's linear range. Then **AP-EA** (the dynamic-exit form: `dyn` atom, `tls_native_probe_dyn`,
> `[NativeIndirect]` is NOT a meter of unmigrated work), **AP-DZ4** (the row-emission queue is empty;
> Phase 1 is 996 puns / 288 units), **AP-DZ3/AP-DZ2/AP-DZ/AP-DY/AP-DX/AP-DW** (the budget-tested credit),
> AP-DV (the register check is an acceptance criterion), AP-DU … AP-CP.

You are **Track B** (native PC port) for *Project The Maybe(Not) Last Story*. Workspace
`G:\Program\Project The Maybe(Not) Last Story`, branch `track-b`. The destination is a native x86-64 build
from decompiled C, not a faster static-recompilation runner.

## The one-sentence state

**The accepted state is 1 796 rows — gate PASS attempt 1 (`logs_ap/gate_b46_apeb3.log`) at popup
`A81F3E35…`, content `54CB46BD…`, handover 1 680, save 1 348 992 / 29 344 B — with `[NativeCharge]`
43 218 929 = `[NativeLedger]` (99 486 516 calls), 1 530 463 036 bytes compared / **0 differing**, 0
`[NativeLeak]`, the register file compared on every one of the 86 484 731 piece calls with **0
disagreements**, no undispatched row, and the **`blocked` class — 1 193 functions, only 291 with any
samples — expressible and now exercised**: the left-chunk hand-over fires **10 506 times**, and what is
left of the class is **~290 functions ranked by measured weight**, not a thousand.**

## State you inherit (verify, do not trust)

| item | value |
|---|---|
| runner | **1 796** enabled manifest rows (105 emitted across AP-EB+AP-EC, 50 HELD), `port_split_bl.py --check-rows` clean **1 796/1 796**, binary **`69DEC9A54C451F651691130879E0E85974C8F0644AA0CFFDF8C89695166CEA2D`** (`logs_ap/exe_batch44.sha256`), 286 body files (+7 new), 765 objects, 136.53 MB |
| gate | **PASS attempt 1**, `logs_ap/gate_b46_apeb3.log` — handover 1 680, popup **`A81F3E35…`** (luma 89.89, bright>250 0.0185), content **`54CB46BD…`** (luma 38.20), save 1 348 992 / 29 344 B |
| counters | `[NativeCharge]` **43 218 929** = `[NativeLedger]` (99 486 516 native calls), `[NativeMem]` 1 530 463 036 bytes / **0 differing** / 0 non-RAM, `[NativePiece]` 86 484 731 calls, **0/0/0/0**, `[NativeSelftest]` PASS, `[NativeCheck]` 0, `[NativeLeak]` 0 |
| charge | 43 245 805 (AP-EA) → 43 245 240 (AP-EB, −565) → **43 218 929** (AP-EC, −26 311; −26 277 from the new rows, almost all `0x802328CC`'s 298 329 chained same-chunk returns, −34 from the existing rows). **The references never moved** — the AP-DZ lesson measured three times. Credit counts: **150 725** of **5 418 042** same-chunk RETURN pieces |
| `[NativeInline]` | **618 575** in-block calls, **4 965 519** dispatches absorbed, **13** suspended-without-writing-lr, **10 506 LEFT their chunk** (the AP-EB branch, MEASURED), **78 389** stack words repaired (AP-DR — load-bearing on the hand-over path) |
| register check | **0 rows / 0 disagreeing calls** at 3 520 frames *inside the gate itself* (`TLS_NATIVE_REGS=1` is in the gate env). `pwsh -NoProfile -File tools/native_regs.ps1 -Tag <t> -Frames 3520` |
| the criterion | the gate command carries **`TLS_NATIVE_REGS=1`** and the `[NativePiece]` summary prints `register file compared on every call: YES (TLS_NATIVE_REGS=1) - 0 disagreements is a measurement, not an unarmed run` |
| pixel A/B | `tools/ppm_diff.py a.ppm b.ppm [--crop x0,y0,x1,y1]` — differing pixels, bounding box, mean/max &#124;Δ&#124;, which channels moved |
| held rows | **54 row-wise**: `0x801F43E8` (AP-DZ2), three AP-EA continuations, 32 AP-EB rows, 18 AP-EC rows — each with its measurement inline in both manifest copies |
| latent | **none known.** `fn_8046E890`, `net_listClearAll` (AP-DX) repaired and gated; `0x807251DC` is emitted but deliberately not a row |
| unproven (113) | still commented `UNPROVEN (AP-DO)`; AP-DY proved run length is not the lever. They need **targeted input or a save-state** |
| indirect (measured) | the census report is **7 281 900** indirect calls over **1 723** (site,target) pairs; the migrated share (pairs whose target's containing function has a row) is **84.8 %**. **The census TOTAL does not shrink when a `dyn` row lands** — it is an lr-change instrument |
| the remaining class, ranked | **~290 blocked functions have any samples.** Top of `docs/apdz_tools/blocked_hot.py`: `atn_Model_setupMeshMaterial` 0.779 % (row), `std_cos` 0.242 % / `std_sin` 0.239 % (**now rows**), `fn_8023193C` 0.169 % (row), `fn_80618030` 0.168 % (row), `fn_806165B0` 0.136 % (row), `atn_Task_executeChildren` 0.118 % (row), `fn_80231754` 0.115 % (row), `__pformatter` 0.057 % (row), `GXBegin` 0.051 % (**refused**: GX FIFO store hazard), `actor_dispatchMessage` 0.044 % (row) |

## Do first — one control run, and believe it before anything else

```powershell
pwsh -NoProfile -File logs_ap\perf\cadence_run.ps1 -Tag base_next32 -Frames 900
Take logs_ap/HOST.lock, delete it after, one tls_runner at a time (Get-Process first). Frame 300 CPU low
teens ms, Gfx high teens (AP-EB/AP-EC control 12.87 / 11.21 at frames 180/300, Gfx 14.38; AP-EA 12.87 /
11.21; AP-DX 13.09 / 18.98). A 900-frame control cannot read the handover or vtx2100 — both are past frame
1 680 — so cadence_run.ps1's RENDER/STALL tag will say STALL for a run that simply stops early; read the
frame rows, not that tag. A loaded host fakes EVERYTHING. Gfx ~50 ms or handover 720 → stop.
```

## Next work, in order

**1. THE REST OF THE `blocked` CLASS, ranked by measured dispatch count.** Only **~290** of the 1 193 have
any samples, and the list is now lead by functions that already hold rows — so the next batch is the ones
*without*: rerun `docs/apdz_tools/blocked_hot.py` (tracked as of AP-EC) against
a FRESH `logs_ap/coverage.tsv` (the current one predates AP-EA/AP-EB/AP-EC, so it under-reports the rows
that now exist), then emit ~50 rows per batch at a time. Expect half of them to never dispatch (hold them
with `python docs/apdz_tools/hold_undispatched_rows.py <gate log> --write`) and **check the piece-count
against the share before emitting** — `fn_80209960` was 146 pieces for 0.026 % and was correctly refused.

**2. `GXBegin` (`0x80614790`, 0.051 % of ALL sampled dispatches) is refused on its STORE hazard, not its
class.** It writes the GX FIFO (`0xCC008000`), which the probe cannot journal or roll back — so this is a
new row form (or a replacement-hook exception), not a planner tweak. Price it before building: 0.051 % is
about a fifth of what `std_cos` carried.

**3. A SIZE-ONLY BATCH.** `font_renderString` (91 pieces, 77 clean), `fn_8009ADA4` (35 pieces),
`fn_801370F4`, `fn_803F9624` (18 pieces) are expressible TODAY with no new mechanism.

**4. The 113 `UNPROVEN` (AP-DO) rows need targeted content.** `fn_800B47AC` alone holds 33 of them
(`game_sprite`, a GQX6/GX sprite emitter with an r7 mode argument), then `fn_800AF544` 16, `fn_800B5994` 7,
`wcs_vformat` 7, `fn_800AC6DC` 6, `fn_804766B0` 6. `docs/apdz_tools/toggle_unproven_rows.py on|off`
installs/holds all 113 at once; `docs/apdz_tools/unproven_report.py <log>` is the census. A 6 000-frame
gate is already priced (add `-Frames` to `tools/invariant.ps1` — it hardcodes `--frames 3520` at line 425 —
and keep the new input after frame 3 500).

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
explained line by line** — diff the two gate ledgers by pc (AP-EB: −2 856 + 2 291 = −565; AP-EC:
−26 277 − 34 = −26 311).

## Re-emitting / reinstalling a batch

`python tools/port_emit_batch.py --write --fns "<pc>:<name>:<src>,…"` writes the bodies and appends a row
for every piece the manifest does not have — including pieces the manifest has COMMENTED as `UNPROVEN`.
**Use `python docs/apdz_tools/apdz_apply.py "<fns>"`** when you want `build/manifest_full.tsv` kept
byte-identical. A **row whose SHAPE changed** needs it removed first: `python docs/apdz_tools/reset_one_row.py 0x<pc>`
then re-run the batch (a re-emit rewrites a body but never a row the manifest already has — AP-DD).
`python build/toggle_row.py <pc> on|off` installs/holds ONE row;
`docs/apdz_tools/hold_undispatched_rows.py <gate log> --write` holds a MEASURED set;
`docs/apdz_tools/toggle_unproven_rows.py on|off` does all 113. `build/manifest_full.tsv` is gitignored;
`port/native/manifest.tsv` is the tracked one — keep them byte-identical.

`python tools/port_native.py` regenerates `recomp/tls_native_decls.h` + `recomp/tls_native_cases.inc` from
the manifest (`--check` fails if stale). **Run it after every manifest edit and before the build.**

Two text-pass fixers exist (a fixed emitter does not rewrite a body already on disk):
`tools/port_fix_lfs_ps1.py` (the `ps1` half of `lfs`) and `tools/port_fix_sraw_srawi_ca.py` (XER[CA]).

## Traps (all measured)

A LATENT DEFECT IS ONE THE CONTENT NEVER STEPS ON — "the landmine is removed and nothing moved". A ROW THAT
NEVER DISPATCHES IS NOT COVERAGE (`port_row_evidence.py`; AP-EB held 32 of 56, AP-EC 18 of 49). A CHARGE FIX
IS A TIMELINE FIX. AN UNCONDITIONAL CREDIT IS NOT THE SAME RULE AS A BUDGET-TESTED ONE (AP-DE vs AP-DW), and
a `bctrl`/`bctr` exit needs NO credit at all (AP-EA). **A `SELFDC`/`blocked` test must read the REACHABLE set,
not the piece's linear range** (AP-EB). **A MECHANISM IS NOT EVIDENCE UNTIL THE CONTENT TAKES ITS BRANCH** —
AP-EB's hand-over fired 0 times until the batch was chosen by measured weight (AP-EC: 10 506). **PRICE THE
PIECE COUNT AGAINST THE SHARE** (`fn_80209960`: 146 pieces / 0.026 % vs `std_cos`: 1 piece / 0.242 %).
**`[NativeIndirect]` IS NOT A METER OF UNMIGRATED WORK**; `[NativeInline]`'s left-chunk and stack-repair
counters are the evidence for the AP-EB form. WHEN A REFERENCE MOVES, MEASURE THE PICTURE, NOT THE HASH.
`TLS_NATIVE_REGS=1` ALONE ARMS NOTHING — the comparison needs `TLS_NATIVE_CHECK`. A FIXED EMITTER DOES NOT
REWRITE THE BODIES ALREADY ON DISK. THE EMITTER CAN BE WRONG TOO. A row can disagree about XER[CA] while
agreeing about XER at its boundary. A FABRICATED lr IS ALSO A STORE (AP-DR; `[NativeLeak]` must stay 0) —
and on the hand-over path it is load-bearing (78 389 repairs). A CUT AT AN INDIRECT CONTINUATION INSIDE A
REGION IS WRONG (AP-EA). THE TRACE PATH MUST BE RELATIVE. THE PER-FRAME CHARGE TOTAL FINDS THE FIRST
DIFFERING FRAME. A COUNTED-LOOP HELPER CHARGES ONCE AT ITS HEAD. THE JOURNAL IS BLIND TO A PATH THAT STORES
THE SAME ADDRESSES. A ONE-ROW GATE IS THE CHEAPEST BISECT AND IT IS DECISIVE. A 2 100-frame check is not the
gate (the popup is 3 500). A GATE IS ONLY A GATE ON A QUIET HOST. A DETERMINISTIC POPUP MOVE IS NOT HOST
NOISE. A WRAPPING `rlwinm` (MB > ME) IS NOT AN EMPTY MASK. THE GX FIFO IS THE GUEST'S OUTPUT AND ONLY
`gx_pipeline_feed_byte/feed_bytes` SEE ALL OF IT — and a piece that STORES to it cannot be probed. A yielding
row is exactly one dispatch; `_yield` keeps the callee's lr on a suspension; a region with a back edge (or a
`SELFDC` piece) pays the chunk's own cycle costs; `stwux/stwu/lwzu` update rA; a record form sets CR0;
`mtctr + bdnz` leaves CTR = count − passes; `ret:<off>` is entry-relative; `-is` immediates are high-half;
byte access via `mem_read8/mem_write8`; `lfs/lfsx` and every single-precision RESULT write BOTH `fpr[d]` and
`ps1[d]`, while `fmr/fneg/fabs/lfd` write fpr only; `psq_l` writes ps1; `fcmpo` writes CR0 AND the FPCC
field of FPSCR; `sraw/srawi` and `addic` write XER[CA]. Sandbox: `Move-Item` to `build/` where
`Remove-Item` fails. Carried: `--blocks 0` = UNLIMITED and unusable; the handover must be 1 680; if
`git status` shows files you did not edit, stop.

## Definition of done for the session

One of: **a measured selection of the remaining `blocked` class** certified, the **`GXBegin` store-hazard
form**, a **size-only batch** (`font_renderString` + the mixed/split tail), **the 113 unproven rows
exercised**, or **Phase 1's link target** — plus, for any batch: gate PASS with `--check-rows` clean under
`TLS_NATIVE_CHARGE=1;TLS_NATIVE_CHECK=1;TLS_NATIVE_SELFTEST=1;TLS_NATIVE_LEDGER=1;TLS_NATIVE_REGS=1`,
zero `[NativeCheck]` of every kind, zero `[NativeLeak]`, `[NativeMem] … 0 differing byte(s)` and 0 non-RAM
calls, charge = ledger (and ANY charge delta explained line by line against the previous gate's ledger),
`[NativePiece] … 0 wrong register file` with the `register file compared on every call: YES` line present,
the references as currently recorded in `tools/invariant.ps1` (handover 1 680, popup `A81F3E35…`, content
`54CB46BD…`, save 1 348 992 / 29 344 B), a binary hash in `logs_ap/exe_batch<N>.sha256`, reconcile clean,
`port_row_evidence.py <gate log>` reporting no undispatched rows, an armed register check whose row count did
not grow (it is 0), and a control run first. If a row is held or a mechanism's branch is unexercised, prove
it with the counter (`0 call(s)`) and put the measurement inline in both manifest copies.
