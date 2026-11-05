# TRACK B — NEXT SESSION (paste as the first message of the session)

> Previous brief: `git log --oneline -- docs/NEXT_SESSION_TRACK_B.md`. Read
> `DEEPSEEK_HARNESS_HANDOVER.md` §5c.46 **AP-DI** first: **the loop hand-over is built and measured** — a region
> that contains a **back edge hands its loop head over** behind the chunk's own
> `downcount <= -(s64)DOLRECOMP_C_LOOP_CYCLE_BUDGET` test, the body **pays the chunk's own per-block decrementer
> costs inline** so the test fires in the same iteration, and the row names its heads in a 5th-column atom list
> (`yield:<head>,…` + `ret:<off>`). **The charge is ZERO and that is the measured law**, not an assumption:
> 38 670 597 loop yields in a 3 520-frame run, **every one charged 0**, because the suspension a row reproduces
> is a dispatch the original also spent. Manifest **1 248 rows, all accepted**, gate **PASS attempt 1 twice**
> (`gate_apdi3.log` is the accepted one, `gate_apdi2.log` the same row set one instrument earlier, `gate_apdi1.log` the same batch at 1 270 rows before the prune) at the unchanged references. The
> form found **three more defects**: the region body must **enter at its own pc** (it ran loops from their head —
> 2 948 414 wrong pcs in 20 s); **`stwux` updated rB instead of rA** (a silent register corruption inside a copy
> loop, named only by the store comparison); and one row (`0x802371BC`) still pays **59 cycles too many once in
> 24 441 calls**, which is exactly its loop head `0x80237350`'s cost — **held back, with the measurement**. A new
> instrument, `MISMATCH-DC`, is what sees an iteration count the pc cannot.

You are **Track B** (native PC port) for *Project The Maybe(Not) Last Story*. Workspace
`G:\Program\Project The Maybe(Not) Last Story`, branch `track-b`. Track A (decompilation) reports from a
line this repo cannot see — see the "Track A" row of the state table and `docs/TRACK_A_AGENT.md` for the
split and the host lock.

The destination is a native x86-64 build from decompiled C, **not** a faster static-recompilation runner.
The runner is the vehicle; every migrated function is verified by the gate.

## Read in this order

1. `docs/NATIVE_PORT_PLAN.md` — the plan, the arithmetic, the phases (§2 carries the REGION and the LOOP form).
2. `DEEPSEEK_HARNESS_HANDOVER.md` §5c.46 **AP-DI** — §1 state and the acceptance numbers; §2 the charge law and
   why it is zero; §3 the atom-list row; §4 the probe's two load-bearing differences; §5 the three defects; §6 the
   check's cost; §7 tooling; §8 order and the held row.
   Then **AP-DH** (the region form, CR0, `ret:<off>` entry-relative, the entry piece's sentinel, the loop law it
   refused, and the loaded host), **AP-DG** (the chunk-boundary rule, the chunk-exit row, the two emitter
   refusals, the unarmed check, `port_reconcile_rows.py`), **AP-DF** (`ret:<off>`, the −1 that failed), **AP-DE**
   (the locked scratchpad as journalable; §5 the check's band), **AP-DD**, **AP-DC**, **AP-DB**, **AP-CX** §2,
   **AP-CT** §4, **AP-CU**, **AP-CS** §5, **AP-CP**.
3. `.agents/skills/recomp-debugging.md`.
4. `docs/TRACK_A_PILOT.md` — the body shape Track A writes.

## State you inherit (verify, do not trust)

| item | value |
|---|---|
| runner | built from the committed sources; **1 249 manifest rows**, `--check-rows` clean at **1 249/1 249**, `port_reconcile_rows.py` clean; binary sha256 **`F80359B2…`** (`logs_ap/exe_batch25.sha256`) |
| instrument (NEW, verified) | **`MISMATCH-DC`** — the body's `ctx->downcount` against what the ORIGINAL's block left (`dc_entry − dcyc`), reported for every row whose body pays its own cycle costs (`[NativePiece] … 0 wrong decrementer drain`). Plus `TLS_NATIVE_TRACE_PC=<hex>` (trace ONE row of a 14-million-call run) and the `MISMATCH-MEM` **shape** line (both runs' store counts, `pc_end`, `guard`, `dcyc`, the row's own decrementer). The AP-DH `MISMATCH-LR-ORACLE` is skipped at a loop head, because a back edge never writes lr |
| gate | the **accepted** state is `logs_ap/gate_apdj1.log` (1 249 rows, PASS attempt 1, `[NativeCharge] 43 301 486` = `[NativeLedger]`, `[NativeMem] 972 796 010 / 0 differing / 0 non-RAM`, `[NativePiece] 54 079 408 / 0 wrong pc / 0 wrong lr / 0 wrong drain`, bin `F80359B2…`) (handover **1 680**, popup `A81F3E35…`, content `54CB46BD…`, luma 89.89 / 38.20, save **1 348 992 / 29 344 B**, `[NativeSelftest] PASS`) — AP-DI's accepted state before AP-DJ re-shaped three rows. `gate_apdi1.log`/`gate_apdi2.log` are the same PASS at 1 270 rows and one instrument earlier |
| control band | session start **CPU 13.25 / Gfx 20.18 ms** at frame 300 (`logs_ap/perf/base_next17.log`), against `base_next15`'s 13.15 / 18.84 on the last quiet day — i.e. quiet. **Take a control run before believing any gate**: the same accepted state has read handover 720 on a loaded host (AP-DH §6) |
| the batch | reproducible in three commands: `python build/batch_list.py > build/fns.txt` then `python tools/port_emit_batch.py --write --fns (Get-Content build/fns.txt)` — then `--check-rows`, build, `native_check.ps1 -Frames 3520`, gate, `port_prune_rows.py`, `port_reconcile_rows.py`, re-gate. **AP-DJ's batch: 3 yielding rows re-emitted** (the in-chunk-`bl` suspension form) and the held row **accepted** — 1 249 rows, nothing pruned. AP-DI's batch was 21 functions / 67 rows emitted, 22 pruned, 44 accepted |
| charge | **43 301 486** = AP-DI's 43 726 532 **− 425 046** over **+23 692** calls — the three re-shaped rows now stop their dispatch where the original stopped, so the dispatch census moves slightly (loop yields 38 670 597 → 38 894 124). **None of the movers is a loop row.** **None of the movers is a loop row.** The movers, all measured: **a row with an in-block callee charges the callee's yields**; **a clean PIECE row charges nothing** (returning, chunk-exit, region **and yield** rows — 38 670 597 yields, every one 0); **a whole-function row charges its loop's yields**; **a same-chunk TAIL is credited one block**; **a same-chunk RETURN piece is NOT**; and **a yield row is credited NOTHING** (a tail was a `goto` in the original; a yield head is a dispatch the original really spent) |
| natives | **1 249 rows, all accepted, every one dispatched** — 1 204 inherited + **45 yield rows**; `0x802371BC` is native now (24 349 calls, 0 blocks charged). **The untouched queue is now EMPTY** (AP-DK): 3 functions were left, all rendered — 1 held on a named defect, 2 never dispatched |
| held back | `port/decompiled/HOLD.txt` — 4 pcs (`0x80234C84`, `0x8009A018`, `0x801F0544`, `0x800A05FC`). **`0x802371BC` is NO LONGER held**: AP-DJ found the cause (the in-chunk `bl` is a suspension point), fixed the form and gated it in. The only holds left are the four in `HOLD.txt`, plus **`0x8046E890`** — AP-DK §3: an in-chunk call's RETURN splits the original's dispatch at the CONTINUATION, which the form cannot name yet (measured: `guard=1`, `MISMATCH-PC`, `delta=+39`, 2 bytes not stored). The accepted binary is proven unchanged by hash (`F80359B2…`, 699 objects) |
| tooling | **`tools/port_split_bl.py`** — `Chunks.downcounts(base)` (the chunk's own per-label cycle cost), `region_of()` → `(members, exits, calls, yields, bad)`, `parse_stop()`, and `--plan --asm` prints `YIELD <site> <mnem> -> <head> cond\|always` + `DC <addr> <n>`. **`tools/port_emit_pieces.py`** — renders both hand-over shapes, the `DC` lines only for a yielding region, `tls_native_guest_call_cycles` inside one and, since AP-DJ, `tls_native_guest_call_yield` for an in-block call whose callee can SUSPEND (the chunk's in-chunk `bl` is a suspension point), `goto label_<pc>` as every region's entry, the `yield:` atoms, and the `stwux` fix. **`recomp/host_runner.c`** — the probe takes a stop SET + `tail_credit`/`self_dc`; `tls_native_probe_loops`; `MISMATCH-DC`; `TLS_NATIVE_TRACE_PC`; `tls_native_guest_call_yield` (AP-DJ). **`tools/diff_block.py <chunk.c> <body.c> --from <pc>`** — the per-INSTRUCTION chunk-vs-body differ (the thing AP-DI wished for): run it FIRST when a drain disagrees. **`tools/dc_iter.py <plan> <head> <advance>`** — a walk loop's per-iteration cost set from the chunk's own decrements, which validates the cost model against every measured `dcyc`. **`tools/port_row_evidence.py <gate log>`** — the definition of done's "every new row dispatched" in one command (never-dispatched rows, the yield rows' call range, the run's loop-yield charge). **`tools/port_progress.py [--coverage]`** — progress in the plan's units (functions/bytes, and the dispatch-weighted view from `coverage.tsv`). **`tools/port_chunk_audit.py`** — every address the chunk emits more than once, and whether the copies agree (the planner keeps the first). **`tools/port_region_dump.py <pc> [lo] [hi]`** — a region's instructions with the chunk's decrements, transfer kinds and `[HEAD]` marks |
| core | `tools/DolRecomp/` is git-ignored; patches 0001 + 0002 + 0003 reproduce it byte for byte. **AP-DI did not touch it** |
| DLL | D3F7E31D… (G:/Program/aurora-spike/build2/libtls_aurora_live.dll), untouched |
| call wall | 400 game functions in the 99 % slice: **71 leaf / 166 split / 8 inline / 13 mixed / 63 blocked / 79 indirect**. The loop form retired the whole `region: contains a LOOP` refusal class, so `port_survey_queue.py` now reports **0 refusals by `region:`** and the next wall is the 63 `blocked` functions |
| the queue | `triage_untouched.py`: 37 untouched / 36 clean pieces; `port_survey_queue.py` prices what the table can render today and refuses only `blocked`-class pieces |
| indirect (measured) | 7 267 970 lr-test firings on 3 520 frames, 3 066 615 (42 %) callee returns → **4 201 355 true indirect calls over 707 sites**; **582 sites (82 %) took exactly ONE target**; only 60 pairs / 1 013 045 calls hit a target that has a row |
| executed code | 3 664 functions / 1.98 MB; the top 47 are 80 % of dispatches (`logs_ap/coverage.tsv`) |
| Track A | hands over files (no pushes, no writes into the live worktree) from its own line: G:\Program\TrueEnding-TrackA\build\port_batch{,2}\; treat the hash as provenance only |

## Do first — one control run, and believe it before anything else

```powershell
pwsh -NoProfile -File logs_ap\perf\cadence_run.ps1 -Tag base_next17 -Frames 900
```

Take `logs_ap/HOST.lock` before any run (`track-b-<what> <utc>`) and delete it after; **one `tls_runner` at a
time — check `Get-Process` for a second one before every gate**, because an orphaned runner locks the exe
(the link then fails with `collect2: error: ld returned 1`) and steals the frame pacing. Frame 300 CPU must
be in the **low teens ms** with Gfx in the **high teens**. **If Gfx is ~50 ms the host is loaded and the gate
is not an instrument** (AP-DH §6 measured the same accepted state at handover 1 680 idle and 720 loaded). A
900-frame run reports `mode=STALL` spuriously and cannot reach handover 1 680; that is expected.

## The check now costs 2.3× what it did, and that is the feature

`native_check.ps1 -Frames 3520` took **303 s** (was 132 s at 1 204 rows) and journaled **421 M** stores (was
103 M): the bodies RUN their loops instead of absorbing them, so the store comparison finally sees the work.
Consequences: a `[NativeMem]` line from a 300-frame run is **not** comparable with one from this band; and a
batch that suddenly gets *faster* is a batch whose loops stopped running.

## Where the port stands (measured, `python tools/port_progress.py --coverage`)

| axis | value |
|---|---|
| **dispatch share** of functions with EVERY piece native | **6.2 %** of all dispatches, **12.1 %** without the OS idle spin (`SelectThread` is 49.1 % of dispatches and needs no migration) |
| **block work** served natively | 67.06 M native dispatches + 43.73 M absorbed blocks of ~1 130 M = **~9.8 %** |
| functions **fully** migrated | **87** = 19.4 % of the 449-function first playable slice, 2.9 % of the 3 024-function measured path |
| bytes **fully** migrated | **16 232 B** = 3.6 % of the slice's 449 776 B, 0.8 % of the path's 1 921 252 B |
| functions touched (some piece native) | 222 (87 complete + **135 partial**; `gx_drawScreenQuad` is 96/119, `fn_8022DD1C` is 13/82) |
| **expressible** by the tools today | **187 of the 400** functions in the 99 % slice = 46.8 % — the walls left are **63 `blocked`** (15.8 %) and **79 indirect** (19.8 %) |
| Phase 1's link target (the native binary itself) | **0 %** — no `main`, no SDK shims, none of the 990 units linked; 288 of 990 still pun guest memory 996 times (the endian retrofit) |

Read this as: the *vehicle* is about a tenth of the work and about half of the mechanism; the *destination* has not
started. The plan's own arithmetic for the first playable slice is 450–1 350 agent-hours (3–5 months continuous), so
the sessions so far are a few percent of the effort — but each one has retired a whole refusal class, which is why
44 rows cost one gate this time.

## Next work, in order
**1. THE `blocked` CLASS — ONE named mechanism left: the CONTINUATION hand-over of an in-chunk call.**
An in-chunk `bl` does three things and the form covers two: (a) the pre-call budget test (the caller-side test in
`tls_native_guest_call_yield`, AP-DJ), (b) the callee's own back-edge suspension (the callee's `return` unwinding the
caller's frame, AP-DJ), and (c) **the callee's ordinary RETURN — the chunk's `blr` sets `pc = ctx->lr`, i.e. the
CONTINUATION, and returns**, so the original's dispatch ends at a pc that is neither a head nor an exit and the chassis
re-dispatches it. (c) is measured on `0x8046E890`: `guard=1`, `MISMATCH-PC native=8046EBC4 oracle=8046E9F4`,
`MISMATCH-DC delta=+39`, 2 bytes not stored; the charge rose +2 077 blocks over three rows and that is (c) and nothing
else. So a row must be able to name the CONTINUATION as a hand-over pc, and the charge must be allowed to be non-zero
for it. Test cases: `0x8046E890` (body `build/fn_8046E890.c.held`) and `0x800A05FC` (HOLD.txt). Read
`tls_native_guest_call_yield` and `region_of()`'s in-block-callee atom first.
**1b. THE HELD ROW `0x802371BC` IS CLOSED (AP-DJ).** Do not re-chase it: the 59-cycle drain was the in-chunk `bl`
being a suspension point, not a data-flow difference in the in-place table rewrite. The rendering is ruled out for
good by `tools/diff_block.py` (clean over all 215 instructions), and the cost model by `tools/dc_iter.py` (its
per-iteration set `{6,7,9,12,15}` + 4 reproduces every measured `dcyc` — 25, 72, 1000 — exactly). The row is
native: 24 349 calls, 0 blocks charged.
**2. THE 582 ONE-TARGET INDIRECT SITES** (AP-DB §6): a one-target site is a `pc` row whose body returns the
observed target, checked against the oracle's `pc_end`. Skip `atn_Task_executeChildren`'s 70-target site.

**3. Phase 1's link target** (still absent): link the 990 compiled units with `main` + SDK shims and reach a
native boot frame. `python tools/port_build.py --endian-scan`: 288 of 990 units pun guest memory 996 times —
that is the retrofit list.

## Traps (all measured)

* **A GATE IS ONLY A GATE ON A QUIET HOST** (AP-DH §6). Load moved the control band's Gfx 14.57 → 51.58 ms and
  the SAME accepted state's handover 1 680 → 720. Take a control run first; a failed gate on a loaded host is
  not evidence about a row set.
* **A REGION THAT CONTAINS A BACK EDGE MUST HAND THE HEAD OVER, AND MUST PAY THE CHUNK'S OWN CYCLE COSTS**
  (AP-DI §2). Both halves are load-bearing: without the hand-over the body runs the loop inline (AP-DH measured
  1.1 G blocks); without the drain the hand-over test fires in the WRONG ITERATION and the row moves the
  timeline while agreeing on the pc and the stores. `DC` lines come from the chunk text — never guess a cost.
* **A YIELD ROW IS CHARGED ZERO AND CREDITED NOTHING.** The `-1` same-chunk tail credit would under-charge one
  block per yield — 38 M of them in one run. `tls_native_probe_loops` passes `tail_credit = 0` for that reason.
* **AN IN-CHUNK `bl` IS A SUSPENSION POINT — THE SAME LAW ONE LEVEL DOWN** (AP-DJ §2). The chunk emits
  `ctx->lr = <cont>; if (downcount <= -BUDGET) { pc = <callee>; return; } goto label_<callee>;`, and when the
  callee suspends at one of its own back edges its `return` unwinds the CALLER's frame: the original's enclosing
  dispatch ends at the callee either way. A body that runs the callee to completion keeps executing past a point
  where the original had already handed over — and NOTHING but `MISMATCH-DC` can see it, because the head the body
  stops at later can be the same pc. A yielding region's in-block call MUST use `tls_native_guest_call_yield`
  (and `--check-rows` now fails a row that uses the cycle-neutral form), and the row must name the CALLEE as a
  `yield:` atom so the oracle stops there too.
* **RULING OUT THE RENDERING IS ONE COMMAND, NOT A SESSION.** `python tools/diff_block.py <chunk.c> <body.c>
  --from <pc> [--to <pc>]` compares the chunk's C against the body's per INSTRUCTION (address, decrement,
  mnemonic, and with `--c` the statements) and tolerates only the mechanical. AP-DI hand-compared families for a
  session and found nothing because there was nothing there; AP-DJ's `tools/dc_iter.py` then showed the cost
  model was exact and the difference was WHERE THE DISPATCH ENDS. Run the differ FIRST when a drain disagrees.
* **A YIELD ROW'S BODY PAYS ITS OWN DECREMENTER, SO THE PROBE MUST NOT** (`self_dc`). Charging both is the
  double-count that cost AP-DH its first gate, one level down.
* **AN IN-CHUNK CALL SPLITS THE DISPATCH TWICE, NOT ONCE — and the second split is at the CONTINUATION**
  (AP-DK §3). The chunk's `bl` is a `goto` into the callee; the callee's `blr` sets `pc = ctx->lr` (the
  continuation) and RETURNS, so the original's dispatch ends at a pc that is neither a loop head nor an exit, and
  the chassis re-dispatches it. `guard=1` with the row's charge not 0 is the tell. AP-DJ's form covers the call's
  budget test and the callee's own suspension, NOT this. A self-recursive callee hides it (the continuation stays
  inside the same body); a callee in a different function exposes it.
* **A REVERTED BATCH IS PROVEN REVERTED BY THE BINARY HASH, not by a re-gate.** Rebuild after the revert and
  compare `Get-FileHash build/recomp/tls_runner.exe` with `logs_ap/exe_batch<N>.sha256`: identical bytes mean the
  gate that accepted them still stands (AP-DK: `F80359B2…`, 699 objects). **And the object count is the check's
  own trap: an orphan body left in `port/native/` is still compiled, so 702 objects instead of 699 is how a
  departure from the gated hash was found. Move a row-less body to `build/<name>.c.held`.
* **A REGION BODY MUST ENTER AT ITS OWN PC** (`goto label_<pc>` as its first statement): a back edge puts a
  member BELOW the row's pc, so address order is not execution order. Measured: 2 948 414 wrong pcs.
* **`stwux rS, rA, rB` UPDATES rA** (`stwu` updates rA, `lwzu` updates its base): the third operand of an
  indexed UPDATE form is the INDEX, not the update target. The chunk's own text is the reference. A corruption
  like this changes no pc and no r3 — only the store comparison and `MISMATCH-DC` see it.
* **THE PC IS NOT THE ONLY OBSERVABLE OF A YIELDING ROW.** Two paths that hand over at the same head, store the
  same bytes and drain different cycles are otherwise invisible: that is what `MISMATCH-DC` exists for, and it
  is the check that held `0x802371BC` back.
* **ONE RUNNER AT A TIME, and check for orphans** — a stale `tls_runner` locks the exe (the link fails with
  `collect2: error: ld returned 1`) and corrupts the frame pacing. `Stop-Process -Name tls_runner -Force`
  before every build; `tools/native_check.ps1` and `invariant.ps1` each hold one for minutes.
* **A PIECE NEVER CROSSES A 16 KiB CHUNK BOUNDARY** (AP-DG §2) — chunk-exit row, plain 4-column `pc` row,
  charged 0. Delete `build/plan_*.txt` after touching `port_split_bl.py` (the survey caches them).
* **A RECORD FORM SETS CR0** (AP-DH §3a). Any `.` form the table renders must write CR0, because a `bc` reads
  it. `andi.`/`andis.` are ALWAYS record forms. `rlwinm.` was the one that produced a garbage oracle pc
  (0x3F800000 = the float 1.0f) with `guard = 0`.
* **`ret:<off>` IS ENTRY-RELATIVE, AND AN ENTRY PIECE NEEDS NO SENTINEL AT ALL** (AP-DH §3b/c). The probe
  writes the sentinel at `ctx->gpr[1] + off`, the r1 the dispatch ARRIVED with. An entry piece's own
  `mflr`/`stw`/`lwz`/`mtlr` round trip makes `cpu->lr` the return address — 4 columns, `return cpu->lr`.
* **THE FIFO IS NOT JOURNALABLE** (AP-DG §4b): a row that writes `0xCC008000` cannot be probed. Only a
  `lis`-built base is refused.
* **AN UNARMED CHECK REPORTS CLEAN** (AP-DG §5). `native_check.ps1` arms CHECK **and CHARGE** itself and exits
  2 when the log has no `[NativePiece]` summary.
* **THE CHECK'S LENGTH MUST COVER THE BATCH'S BAND** (AP-DE §5): `-Frames 3520` (~5 min armed, now ~303 s).
  This session's batch had **14 rows at zero in 300 frames and 44 rows all dispatched at 3 520** — a short
  check cannot price a batch.
* **THE BLOCK TOTAL HAS SIX LEGITIMATE MOVERS**: an in-block callee with its own row, a row whose in-block
  callee has no row (its yields), a **whole-function row** (its loop yields), a same-chunk **tail** (−1), the
  piece protocol's **zero** (returning, chunk-exit, region **and yield** rows), and a **yield row's zero
  credit**. `[NativeLedger]`'s total must equal `[NativeCharge]` to the digit.
* **A PRUNED ROW CAN COME BACK ON A RE-EMIT**, and a re-emit **does not rewrite a row the manifest already
  has** — so a corrected `ret:` offset, a new `yield:` atom, or a row shape needs the old row removed first.
  (This session: 22 emitted rows never dispatched and were pruned; the *bodies* of functions that lost every
  row were moved to `build/` by hand, because `port_prune_rows.py` only reports them.)
* **DO NOT RE-DERIVE A SEMANTIC THE CORE IMPLEMENTS**: `psq_l/psq_st` → `ppc_psq_load/store_inline`; floats →
  `ppc_fadds…`; compares → `ppc_fcmp`; GQR → `cpu->gqr[n]`; the loop-suspend threshold →
  `tls_oracle_chain_threshold()` (a native body cannot see `DOLRECOMP_C_LOOP_CYCLE_BUDGET`, which only the
  chunk header defines).
* **THE `-is` IMMEDIATES ARE HIGH-HALF**; **a `bc` BO=12 branches when the CR bit is SET, BO=4 when CLEAR,
  BO=16 decrements CTR, BO=18 decrements CTR and branches when it reaches 0**; BI is the absolute CR bit and
  the chunk tests `cr & (0x80000000u >> BI)`.
* **A BYTE ACCESS MUST BE `mem_read8`/`mem_write8`**; `rlwinm rD,rS,SH,0,31` is `tls_rotl32`.
* **AN ENTRY PIECE'S FRAME STORES ARE EXCLUDED FROM THE COMPARISON — and must still be written**; a
  CONTINUATION piece's frame is ABOVE `entry_sp` and IS compared.
* **A PIECE THAT LOOKS UNCONDITIONAL CAN RUN ONCE** (AP-DB §4): quote per-pc counts and prune with the ledger.
* **THE PER-PC LISTS ARE 2 048 SLOTS** (`TLS_LEDGER_PCS`, `TLS_PIECE_PCS`); the manifest is 1 248 — raise them
  before the next ~800 rows.
* **A ROW'S `args` MUST MATCH THE ABI**; a piece body takes `none` and reads `cpu->gpr[]`/`fpr[]` directly.
* Sandbox: generated files under `recomp/` can become unwritable; `Move-Item` to `build/` works where
  `Remove-Item` does not.
* A failure names its pc in `[NativeCheck]` (`MISMATCH`, `MISMATCH-MEM`, `MISMATCH-PC`, `MISMATCH-LR`,
  `MISMATCH-LR-ORACLE`, `MISMATCH-DC`, `NON-RAM-STORE`, `INLINE-LEFT-CHUNK`, `INLINE-RUNAWAY`), and a row that
  charged a lot names itself in `[NativeDiag] … OVER-CHARGE guard=… dc_entry=…`.
* **Carried**: `--blocks 0` means UNLIMITED; a charged run measures behaviour, not speed; the gate's handover
  must be 1 680 **on an idle host**; if `git status` shows files you did not edit, stop.

## Definition of done for the session

**The loop hand-over is DONE** (2026-11-05, AP-DI: 1 248 rows, gate PASS attempt 1 twice, 38 670 597 yields
charged 0). One of: **the held row `0x802371BC` explained and accepted** (or held with a better reason than this
session's), the 63 `blocked` functions, the one-target indirect sites, or another new instruction/exit family
carried end to end — plus, for any batch: gate-accepted with `--check-rows` clean, one gate PASS under
`TLS_NATIVE_CHARGE=1;TLS_NATIVE_CHECK=1;TLS_NATIVE_SELFTEST=1;TLS_NATIVE_LEDGER=1`, zero `[NativeCheck]` of
every kind (now including `MISMATCH-DC`), `[NativeMem] … 0 differing byte(s)` **and 0 non-RAM calls**, the
references unchanged (handover 1 680, popup `A81F3E35…`, content `54CB46BD…`, save 1 348 992 / 29 344 B), a
binary hash in `logs_ap/exe_batch<N>.sha256`, `port_reconcile_rows.py` clean, and **every new row dispatched at
least once** (quote the `[NativePiece]`/`[NativeLedger]` per-pc lines) — **and a control run first, because a
loaded host fakes every one of those numbers.**
