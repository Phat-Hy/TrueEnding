# TRACK B — NEXT SESSION (paste as the first message of the session)

> Previous brief: `git log --oneline -- docs/NEXT_SESSION_TRACK_B.md`. Read
> `DEEPSEEK_HARNESS_HANDOVER.md` §5c.46 **AP-DH** first: **the multi-exit manifest form is built** — a piece
> that contains a branch is a **REGION** rendered as C control flow, and **one row covers every exit it can
> take** (no exit SET in the manifest: the body returns the pc its own control flow reached, and the oracle
> stops at the same exit by itself — a call leaves the chunk, a return hits the `ret:<off>` sentinel, a
> boundary is the chunk's last instruction). On the untouched queue the form prices **113 region pieces / 129
> rows where the linear table offered 16**. It found **four defects in the existing table** (the record forms
> never wrote **CR0**; `ret:<off>` must be **entry-relative**; an **entry piece needs no sentinel at all** —
> `return cpu->lr`; `mtgqr6` missing, and the store-hazard rule over-broad). It measured **the loop law** and
> refused it: **a region that contains a back edge cannot be run inline** (the body runs every iteration in
> one dispatch, the original suspends and is re-dispatched, and the charge feeds back through
> `ctx->downcount`; row `0x800C0AF0`: `guard = 1057`/call over 1.08 M calls = **1.1 G blocks**, the whole
> run's budget). And it found that **the gate stopped being an instrument on this host** — a running game
> moved the control band's Gfx time **14.57 → 51.58 ms** and the SAME accepted state's handover **1 680 →
> 720**. **No batch was accepted; the manifest is at 1 179 rows; the 57 loop-free region rows are
> check-clean and gate-unmeasured.**

You are **Track B** (native PC port) for *Project The Maybe(Not) Last Story*. Workspace
`G:\Program\Project The Maybe(Not) Last Story`, branch `track-b`. Track A (decompilation) reports from a
line this repo cannot see — see the "Track A" row of the state table and `docs/TRACK_A_AGENT.md` for the
split and the host lock.

The destination is a native x86-64 build from decompiled C, **not** a faster static-recompilation runner.
The runner is the vehicle; every migrated function is verified by the gate.

## Read in this order

1. `docs/NATIVE_PORT_PLAN.md` — the plan, the arithmetic, the phases (§2 now carries the REGION form).
2. `DEEPSEEK_HARNESS_HANDOVER.md` §5c.46 **AP-DH** — §1 state and the host finding; §2 the region form and
   why the exit set was unnecessary; §3 the four defects; §4 the instrument and its own false positive; §5
   the loop law (measured, refused); §6 the host contention and the ledger diff; §7 tooling; §8 order.
   Then **AP-DG** (the chunk-boundary rule, the chunk-exit row, the two emitter refusals, the unarmed check,
   `port_reconcile_rows.py`), **AP-DF** (`ret:<off>`, the sentinel, the −1 that failed), **AP-DE** (the
   locked scratchpad as journalable; §5 the check's band), **AP-DD**, **AP-DC**, **AP-DB**, **AP-CX** §2,
   **AP-CT** §4, **AP-CU**, **AP-CS** §5, **AP-CP**.
3. `.agents/skills/recomp-debugging.md`.
4. `docs/TRACK_A_PILOT.md` — the body shape Track A writes.

## State you inherit (verify, do not trust)

| item | value |
|---|---|
| runner | built from the committed sources; **1 179 manifest rows**, `--check-rows` clean at **1 179/1 179**, `port_reconcile_rows.py` clean; binary sha256 of the reverted state `C41ED38A…` (rebuild and re-hash — the exact value is not the point, the row set is) |
| instrument (NEW, verified) | `pc_end = (lr_slot >= 0 && s.pc == TLS_ORACLE_LR) ? returning_lr : s.pc`, plus **`MISMATCH-LR-ORACLE`** comparing `ctx->lr` against the lr the ORIGINAL's block left (`s_probe.stop_lr`) — the only check that works for a row with several call exits. **Verified on the 1 179 rows at the full 3 520 frames** (`logs_ap/b23_chk3520b.log`): `[NativeCheck] 0`, `[NativePiece] 50 027 038 / 0 wrong pc / 0 wrong lr`, `[NativeMem] 971 267 588 / 0 differing` |
| gate | the last **accepted** state is `logs_ap/gate_apdg5.log` (handover **1 680**, popup `A81F3E35…`, content `54CB46BD…`, luma 89.89 / 38.20, save **1 348 992 / 29 344 B**, `[NativeCharge] 43 326 727` = `[NativeLedger]`, `[NativePiece] 48 288 251`, `[NativeMem] 934 217 604 / 0 differing / 0 non-RAM`). **This session's gates are NOT evidence**: `gate_apdh1..5` all ran with a game on the host, and `gate_apdh4` failed at handover **720** on the *unchanged accepted state* |
| control band | session start **CPU 10.39 / Gfx 14.57 ms** at frame 300 (`logs_ap/perf/base_next13.log`, 900 frames); later the same script gave **18.96 / 51.58 ms** and handover **780** (`base_next14.log`) with `fifa15` running. **Take a control run before believing any gate** |
| the batch | reproducible in two commands: `python build/batch_list.py > build/fns.txt` (36 functions / 130 rows; loop-free subset 21 / 57) then `python tools/port_emit_batch.py --write --fns (Get-Content build/fns.txt)`. The manifest was reverted to `build/mh_1179.tsv` to keep the accepted state; the emitted bodies were removed |
| charge | **43 326 727** = AP-DF's 43 303 344 + 23 383. Rules, measured five ways: **a row with an in-block callee charges the callee's yields; a clean PIECE row charges nothing (including returning, chunk-exit and REGION rows — all 57 region rows charged `blocks = 0` over 4.1 M calls); a whole-function row charges its loop's yields; a same-chunk TAIL is credited one block; a same-chunk RETURN piece is NOT** |
| natives | 1 179 rows, all accepted — 904 inherited, +3 `fn_8071C420`, +289 untouched-queue, +240 partials, −2 refused, −255 pruned (the region batch is **not** in the manifest) |
| tooling | **`tools/port_emit_pieces.py`** — renders from `--plan --asm`; now renders a **REGION** (labels + gotos + per-exit hand-overs), the **branch family** (`bc` BO=12/4/16, `b`, `bclr`), the **compare family** (`cmpwi/cmpw/cmplw/cmplwi`, optional `crN`, CRn mask/shift as the chunk writes it), `cror/crxor`, `mtctr`, `mfgqr`/`mtgqr`, `subfic/subfc/subfe`, `addze`, `rlwimi`, `lwzu`, `sthbrx/stwbrx`, and the record forms **with CR0** (`rlwinm.`, `andi.`, `andis.`, `addic.`, `and./or./nor./xor.`, `srawi./sraw.`, `neg./extsb./extsh.`). **`port_split_bl.py`** — `region_of()`, `--plan` prints the region and its `EXIT` lines, `--check-rows` audits a region row against the region's own in-block calls. **`tools/native_check.ps1`** — arms `TLS_NATIVE_CHECK=1` **and now `TLS_NATIVE_CHARGE=1`** (the gate does; without it a region row's inlined loop never suspends and the journal explodes 13.7 M vs 424 k entries) |
| held back | `port/decompiled/HOLD.txt` — 4 pcs (`0x80234C84`, `0x8009A018`, `0x801F0544`, `0x800A05FC`). **`0x800A05FC` is now expressible on paper** (its tail target leaves the chunk mid-callee → the region form hands over there), but it needs the call/return nesting of item 3 |
| core | `tools/DolRecomp/` is git-ignored; patches 0001 + 0002 + 0003 reproduce it byte for byte. **AP-DH did not touch it** |
| DLL | D3F7E31D… (G:/Program/aurora-spike/build2/libtls_aurora_live.dll), untouched |
| call wall | 400 game functions in the 99 % slice: **71 leaf / 166 split / 8 inline / 13 mixed / 63 blocked / 79 indirect**; **178 migrated + 49 partial = 227 with at least one row of 187 expressible**. With the region form the *priced* number is **113 region pieces → 129 rows** on the untouched queue, 40 loop-free |
| the queue | `triage_untouched.py`: 37 untouched / 36 clean pieces; `port_survey_queue.py` prices **129 rows** with the region form (16 without it) and **one** refusal (`mtgqr6`, now fixed) |
| indirect (measured) | 7 267 970 lr-test firings on 3 520 frames, 3 066 615 (42 %) callee returns → **4 201 355 true indirect calls over 707 sites**; **582 sites (82 %) took exactly ONE target**; only 60 pairs / 1 013 045 calls hit a target that has a row |
| executed code | 3 664 functions / 1.98 MB; the top 47 are 80 % of dispatches (`logs_ap/coverage.tsv`) |
| Track A | hands over files (no pushes, no writes into the live worktree) from its own line: G:\Program\TrueEnding-TrackA\build\port_batch{,2}\; treat the hash as provenance only |

## Do first — one control run, and believe it before anything else

```powershell
pwsh -NoProfile -File logs_ap\perf\cadence_run.ps1 -Tag base_next15 -Frames 900
```

Take `logs_ap/HOST.lock` before any run (`track-b-<what> <utc>`) and delete it after; **one `tls_runner` at a
time — check `Get-Process` for a second one before every gate**, because an orphaned runner locks the exe
(the link then fails with `collect2: error: ld returned 1`) and steals the frame pacing. Frame 300 CPU must
be in the **low teens ms** with Gfx in the **high teens**. **If Gfx is ~50 ms the host is loaded and the gate
is not an instrument**: this session measured the same accepted state at handover 1 680 (idle) and 720
(loaded), and the control run's own handover moved 1680 → 780 with no code change. A 900-frame run reports
`mode=STALL` spuriously and cannot reach handover 1 680; that is expected. Ask the host's owner to stop
GPU-heavy work, or gate later — do not diagnose a row set against a loaded host.

## Next work, in order

**1. THE 57 LOOP-FREE REGION ROWS ARE TWO COMMANDS FROM A GATE.** `python build/batch_list.py > build/fns.txt`
then `port_emit_batch.py --write --fns …` → `--check-rows` → build → `native_check.ps1 -Frames 3520` → gate →
`port_prune_rows.py` → `port_reconcile_rows.py` → re-gate. They are check-clean (300 frames, `[NativeCheck]
0`, 0 wrong pc/lr, 0 differing bytes) and every row charges `blocks = 0`. If the gate passes, that is the
session's win and the form is proven. If it moves the picture **on a quiet host**, bisect by function (21
functions, ~5 gate runs, hottest first: `reticle_updateTargetNodes` 787 k + 787 k calls, `fn_8009C688` 441 k
×2, `fn_800C0900` 388 k). **Do not bisect with a vtx fingerprint** — measured, the same accepted state reads
50 013 / 672 / 40 110 / 216 under four different harness conditions.

**2. THE LOOP HAND-OVER AND ITS CHARGE LAW — the biggest single unlock left (73 of 113 region pieces).**
A region that contains a **back edge** must not run the loop inline: the original suspends at the back edge
whenever its decrementer is exhausted (`ctx->downcount <= -(s64)DOLRECOMP_C_LOOP_CYCLE_BUDGET`) and the
chassis re-dispatches the loop head. So the body must **hand the loop head over** (`return <head>`, exactly
like a chunk exit) behind the same test, and the row names that head. The probe needs `stop_pc = head` for
that exit (the oracle would otherwise chain through the loop in-chunk — measured: `guard = 1057` for one
call). **The charge is the unmeasured datum**: a same-chunk `b` tail is credited one block (AP-CP), a
returning piece is not (AP-DF), and this is a `bc` back edge — **measure it with one row and one gate**;
`s_probe.chained` (`s.downcount > tls_oracle_chain_threshold()`) already tells you whether the original's
block COULD have continued, which is the quantity the credit should depend on.

**3. THE 63 `blocked` FUNCTIONS** — an in-chunk callee that LEAVES the chunk. The region form is the
prerequisite and now exists, but it needs call/return nesting: the inlined callee's own cross-chunk call is
the exit, its continuation is a pc INSIDE it (so that pc wants its own row), and a callee that also has a
returning path needs a `tls_native_guest_call`-style sub-call (a static helper returning the pc it stopped
at, `cont` for the return path). `0x800A05FC` (held) is the test case.

**4. THE 582 ONE-TARGET INDIRECT SITES** (AP-DB §6): a one-target site is a `pc` row whose body returns the
observed target, checked against the oracle's `pc_end`. Skip `atn_Task_executeChildren`'s 70-target site.

**5. Phase 1's link target** (still absent): link the 990 compiled units with `main` + SDK shims and reach a
native boot frame. `python tools/port_build.py --endian-scan`: 288 of 990 units pun guest memory 996 times —
that is the retrofit list.

## Traps (all measured)

* **A GATE IS ONLY A GATE ON A QUIET HOST** (AP-DH §6). Load moved the control band's Gfx 14.57 → 51.58 ms
  and the SAME accepted state's handover 1 680 → 720. Take a control run first; a failed gate on a loaded
  host is not evidence about a row set.
* **ONE RUNNER AT A TIME, and check for orphans** — a stale `tls_runner` locks the exe (the link fails with
  `collect2: error: ld returned 1`) and corrupts the frame pacing. `Stop-Process -Name tls_runner -Force`
  before every build; `tools/native_check.ps1` and `invariant.ps1` each hold one for minutes.
* **A PIECE NEVER CROSSES A 16 KiB CHUNK BOUNDARY** (AP-DG §2) — chunk-exit row, plain 4-column `pc` row,
  charged 0. Delete `build/plan_*.txt` after touching `port_split_bl.py` (the survey caches them).
* **A RECORD FORM SETS CR0** (AP-DH §3a). Any `.` form the table renders must write CR0, because a `bc`
  reads it. `andi.`/`andis.` are ALWAYS record forms. `rlwinm.` was the one that produced a garbage oracle pc
  (0x3F800000 = the float 1.0f) with `guard = 0`.
* **`ret:<off>` IS ENTRY-RELATIVE, AND AN ENTRY PIECE NEEDS NO SENTINEL AT ALL** (AP-DH §3b/c). The probe
  writes the sentinel at `ctx->gpr[1] + off`, the r1 the dispatch ARRIVED with: a mid-function piece is
  already at its frame, an entry piece is not (`ret:52` where the truth was `+4`). An entry piece's own
  `mflr`/`stw`/`lwz`/`mtlr` round trip makes `cpu->lr` the return address — 4 columns, `return cpu->lr`.
* **A REGION THAT CONTAINS A LOOP OVER-CHARGES** (AP-DH §5): the oracle suspends per iteration AND the charge
  subtracts its cycles from `ctx->downcount`, so each call starts deeper into the exhausted regime. One row
  charged 1.1 G blocks. `region_of()` refuses back edges; the fix is the hand-over of item 2.
* **THE FIFO IS NOT JOURNALABLE** (AP-DG §4b): a row that writes `0xCC008000` cannot be probed; the emitter
  tracks `lis`-built bases — only a `lis`-built base is refused (a `li`-built small value is a tracking
  artifact, not a FIFO store).
* **AN UNARMED CHECK REPORTS CLEAN** (AP-DG §5). `native_check.ps1` arms CHECK **and CHARGE** itself and exits
  2 when the log has no `[NativePiece]` summary.
* **THE CHECK'S LENGTH MUST COVER THE BATCH'S BAND** (AP-DE §5): `-Frames 3520` (~5 min armed) unless the rows
  are known to run in frames 0-1 000.
* **THE BLOCK TOTAL HAS FIVE LEGITIMATE MOVERS**: an in-block callee with its own row (substitution), a row
  whose in-block callee has no row (its yields), a **whole-function row** (its loop yields), a same-chunk
  **tail** (−1), and the piece protocol's **zero** for every clean piece row (returning, chunk-exit and region
  rows alike). `[NativeLedger]`'s total must equal `[NativeCharge]` to the digit.
* **A PRUNED ROW CAN COME BACK ON A RE-EMIT**, and a re-emit **does not rewrite a row the manifest already
  has** — so a corrected `ret:` offset or row shape needs the old row removed first.
* **DO NOT RE-DERIVE A SEMANTIC THE CORE IMPLEMENTS**: `psq_l/psq_st` → `ppc_psq_load/store_inline`; floats →
  `ppc_fadds…`; compares → `ppc_fcmp`; GQR → `cpu->gqr[n]` (the helper takes the INDEX).
* **THE `-is` IMMEDIATES ARE HIGH-HALF**; **a `bc` BO=12 branches when the CR bit is SET, BO=4 when CLEAR,
  BO=16 decrements CTR**; BI is the absolute CR bit and the chunk tests `cr & (0x80000000u >> BI)`.
* **A BYTE ACCESS MUST BE `mem_read8`/`mem_write8`**; `rlwinm rD,rS,SH,0,31` is `tls_rotl32`.
* **AN ENTRY PIECE'S FRAME STORES ARE EXCLUDED FROM THE COMPARISON — and must still be written**; a
  CONTINUATION piece's frame is ABOVE `entry_sp` and IS compared.
* **A PIECE THAT LOOKS UNCONDITIONAL CAN RUN ONCE** (AP-DB §4): quote per-pc counts and prune with the ledger.
* **THE PER-PC LISTS ARE 2 048 SLOTS** (`TLS_LEDGER_PCS`, `TLS_PIECE_PCS`); the manifest is 1 179 — raise them
  before the next ~850 rows.
* **A ROW'S `args` MUST MATCH THE ABI**; a piece body takes `none` and reads `cpu->gpr[]`/`fpr[]` directly.
* Sandbox: generated files under `recomp/` can become unwritable; `Move-Item` to `build/` works where
  `Remove-Item` does not.
* A failure names its pc in `[NativeCheck]` (`MISMATCH`, `MISMATCH-MEM`, `MISMATCH-PC`, `MISMATCH-LR`,
  `MISMATCH-LR-ORACLE`, `NON-RAM-STORE`, `INLINE-LEFT-CHUNK`, `INLINE-RUNAWAY`), and a row that charged a lot
  names itself in `[NativeDiag] … OVER-CHARGE guard=… dc_entry=…`.
* **Carried**: `--blocks 0` means UNLIMITED; a charged run measures behaviour, not speed; the gate's handover
  must be 1 680 **on an idle host**; if `git status` shows files you did not edit, stop.

## Definition of done for the session

One of: **the multi-exit manifest form ACCEPTED** (the 57 loop-free rows gated, references unchanged), the
**loop hand-over with its measured charge law** (73 pieces), the one-target indirect sites migrated, or
another new instruction/exit family carried end to end — plus, for any batch: gate-accepted with
`--check-rows` clean, one gate PASS under
`TLS_NATIVE_CHARGE=1;TLS_NATIVE_CHECK=1;TLS_NATIVE_SELFTEST=1;TLS_NATIVE_LEDGER=1`, zero `[NativeCheck]` of
every kind, `[NativeMem] … 0 differing byte(s)` **and 0 non-RAM calls**, the references unchanged (handover
1 680, popup `A81F3E35…`, content `54CB46BD…`, save 1 348 992 / 29 344 B), a binary hash in
`logs_ap/exe_batch<N>.sha256`, `port_reconcile_rows.py` clean, and **every new row dispatched at least once**
(quote the `[NativePiece]`/`[NativeLedger]` per-pc lines). Leaves, tail calls, cross-chunk `bl` callers,
whole-function in-block calls, the in-block call inside a piece, the store-carrying in-block call, the
locked-scratchpad store, the returning piece, the chunk-exit piece, **the loop-free region row** and the
charge accounting are all done.
