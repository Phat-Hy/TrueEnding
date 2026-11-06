# TRACK B — NEXT SESSION (paste as the first message of the session)

> Previous brief: `git log --oneline -- docs/NEXT_SESSION_TRACK_B.md`. Read `DEEPSEEK_HARNESS_HANDOVER.md`
> §5c.46 **AP-DO** first (§1–7: the batch is ACCEPTED and the acceptance quote is there), then **AP-DN**
> (the mask fix and the frame-2 022 chain), then AP-DM (§1–16; §16's "one model's geometry not drawn"
> reading is WRONG — AP-DN §4 has the correction), AP-DL, AP-DK, AP-DJ, AP-DI, AP-DH, AP-DG, AP-DF, AP-DE,
> AP-DD, AP-DC, AP-DB (§6, the indirect class), AP-CX §2, AP-CT §4, AP-CU, AP-CS §5, AP-CP.

You are **Track B** (native PC port) for *Project The Maybe(Not) Last Story*. Workspace
`G:\Program\Project The Maybe(Not) Last Story`, branch `track-b`. The destination is a native x86-64 build
from decompiled C, not a faster static-recompilation runner.

## The one-sentence state

**The AP-DM batch is ACCEPTED: 1 717 rows, gate PASS attempt 1 at the unchanged references (popup
`A81F3E35…`, content `54CB46BD…`, save 1 348 992 / 29 344), zero `[NativeCheck]` lines, 0 differing bytes,
0 wrong pc/lr/drain/register over 77 215 957 piece calls, `port_row_evidence` reporting no undispatched
row — and the frame-2 022 divergence that held it was ONE emitter defect (a wrapping `rlwinm` mask rendered
as zero), fixed and proven. Two rows are held with their measurements and 113 rows are marked UNPROVEN
because this window never runs them.**

## State you inherit (verify, do not trust)

| item | value |
|---|---|
| runner | **1 717 manifest rows**, `--check-rows` 0, binary **`0D270538…`** (`logs_ap/exe_batch29.sha256`), 738 objects, 136.20 MB |
| gate | **PASS attempt 1**, `logs_ap/gate_b29c.log` — handover 1 680, popup `A81F3E35…`, content `54CB46BD…`, luma 89.89 / 38.20, save 1 348 992 / 29 344 B |
| counters | `[NativeCharge]` 43 343 835 = `[NativeLedger]`, `[NativeMem] 0 differing byte(s)` / 0 non-RAM, `[NativePiece] 77 215 957 calls, 0/0/0/0`, `[NativeSelftest] PASS` |
| this batch | 467 new rows accepted (1 717 = 1 250 + 467), bodies in `port/native/`, spec `build/fns_apdm.txt` |
| held (2) | **0x80074FA4** (18 stores vs the oracle's 37; 19 missed bytes at 0x80898F30; drain −3..−15; reaches `__GXSetVtxDesc` without the store block) and **0x800A1340** (`MISMATCH-LR-ORACLE native=8FFFFFFC oracle=800A189C`) — both commented out with the measurement inline |
| unproven (113) | marked `UNPROVEN (AP-DO)` in the manifest because the 3 520-frame Chapter-1 run never dispatched them; bodies emitted and compiled; `build/mark_unproven_rows.py` is the marker |
| the fixed defect | `tools/port_emit_pieces.py` — `rlwinm` with MB > ME now wraps (`[mb..31] | [0..me]`); the old formula returned ZERO for 496 of 1 024 (MB,ME) pairs |
| instruments | `docs/apdm_tools/apdm_frame2022_instruments.patch` — `TLS_FIFO_DUMP`, `TLS_FIFO_WR`, `TLS_BLOCK_TRACE`, `TLS_STATE_AT`, `TLS_MEM_HASH`, `TLS_REG_HASH` (the FIFO ones are in the tree now, inert when unarmed) |
| diff tools | `docs/apdm_tools/fifo_dump_diff.py`, `fifo_wr_diff.py`, `seq_diff.py` |
| control band | last quiet reading CPU 10.16 / Gfx 15.53 ms at frame 300 with this batch (`logs_ap/perf/base_batch29.log`); the accepted 1 250-row state read 11.92 / 18.83 |
| emitters NOT landed | `addic` CA (XER 0x20000000 vs 0 on 320 183 calls of fn_800ED42C) — the `lfs`→`ps1` fix IS in the emitter |
| held back | HOLD.txt 4 pcs; 0x800BF100 (9-cycle drain, 600/1 910 calls); 0x8046E55C / 0x804716B8 pruned |
| indirect (measured) | 4 201 355 indirect calls over 707 sites; 582 sites (82 %) took exactly ONE target; 60 pairs / 1 013 045 calls hit a target with a row |

## Do first — one control run, and believe it before anything else

```powershell
pwsh -NoProfile -File logs_ap\perf\cadence_run.ps1 -Tag base_next22 -Frames 900
```

Take `logs_ap/HOST.lock`, delete it after, one `tls_runner` at a time (`Get-Process` first). Frame 300 CPU
low teens ms, Gfx high teens. **A loaded host fakes EVERYTHING**: the accepted state read 1 680 / luma 38.20
quiet, then 720 / 780 / 660 with a white frame (luma 194.89) with `fifa15` running. Gfx ~50 ms or handover
720 → stop.

## Next work, in order

1. **The two held rows, and they are the same class of defect the batch just taught.** `0x80074FA4` is a
   region that reaches `__GXSetVtxDesc` (0x80613960) without a **19-byte store run at 0x80898F30** that the
   oracle makes first (and it is 3–15 cycles short on that path). Read its body's control flow the way
   AP-DN read `0x8009D740`: the body and the chunk must agree instruction for instruction, and a region that
   takes the call exit early is a **branch condition** defect, not a store defect. `0x800A1340` leaves the
   oracle's sentinel (`0x8FFFFFFC`) in `lr`, i.e. it runs the oracle's course where the original left the
   caller's continuation — read its exit list.
2. **The 113 unproven rows need a run that reaches their content** (save menu, boss phase, item slot, the
   network SDK). Either lengthen the run (a 6 000-frame gate is one attempt) or write an input script that
   opens the save menu; then uncomment them and re-gate. They cannot be claimed before that.
3. **The `addic` CA table fix** — still unlanded, 320 183 calls of `fn_800ED42C` affected; it needs its own
   gate + hash.
4. **The 165 accepted rows whose register file disagrees** under `TLS_NATIVE_REGS=1` (1.9 M calls). That
   list is where the next mask-class table defects hide: triage by *register* (ps1/ps17 families are the
   known `lfs` write path; **gpr/cr/xer hits are new table defects**), exactly as AP-DN found this one.
5. **The 582 one-target indirect sites** (AP-DB §6) — per-pc tables are 4 096 now; skip
   `atn_Task_executeChildren`'s 70-target site.
6. **Phase 1's link target** (`port_build.py --endian-scan`: 288 of 990 units).

## Re-emitting / reinstalling a batch

`python tools/port_emit_batch.py --write --fns "$(cat build/fns_apdm.txt)"` writes the bodies and appends
rows; `build/assemble_batch_manifest.py` assembles the full manifest from `build/manifest_full.tsv` + the
fresh `build/emit_*.c.rows` and applies the OFF set; `build/mark_unproven_rows.py <gate log>` marks rows the
run never dispatched. **A re-emit does not rewrite a row the manifest already has** — `reset_batch_rows.py`
first if a row's shape changed.
A pc with a hand-written hook in `recomp/replacements.c` cannot also have a row (0x80091684, 0x8008D6C0,
0x800A0A68 — the emitter skips them and says so).

## Traps (all measured)

**THE JOURNAL IS BLIND TO A REGISTER** — a row that hands over at the right pc with the right stores, the
right drain and a WRONG REGISTER still reports `[NativeMem] 0 differing byte(s)` and `0 wrong pc`; the bad
value reaches guest memory later through *chunk* code. Only `TLS_NATIVE_REGS=1` sees it, and it must be
armed over a frame range where the row takes its divergent path. Read the per-pc
`** register file disagreed on some calls **` lines.
**A WRAPPING `rlwinm` (MB > ME) IS NOT AN EMPTY MASK** — if a body contains `& 0x00000000u`, it predates the
fix. The emitter is now exact on all 1 024 (MB,ME) pairs.
**A 300-FRAME CHECK IS NOT THE GATE** — the two held rows above only appear at frames ≥ 2 022, and the
300-frame check was clean.
**A GATE IS ONLY A GATE ON A QUIET HOST** — 1 680 / 38.20 quiet vs 720–780 / 194.89 loaded.
**THE GX FIFO IS THE GUEST'S OUTPUT AND ONLY `gx_pipeline_feed_byte/feed_bytes` SEE ALL OF IT**;
`TLS_GX_CAPTURE` cannot dump a frame; the FIFO hash double-counts a nested display list.
**A DRAW-COUNT DIFFERENCE PER 500 FRAMES IS A PRESENT-BAND ARTEFACT** — compare guest frames.
`emit_cross_chunk_call` applies only when the callee's chunk is known and the continuation local.
**THE PRE-CALL SUSPEND TEST IS CONDITIONAL ON THE CALLEE'S ADDRESS (only backward)**; the RETURN is a
hand-over at every site, charged ZERO.
**A YIELDING ROW IS EXACTLY ONE DISPATCH**; `_yield` keeps the callee's lr on a suspension.
**AN IN-CHUNK CALL WHOSE CALLEE CANNOT RETURN IS AN EDGE** (`never_returns()`).
**A REVERTED BATCH IS PROVEN BY THE BINARY HASH**; an orphan body is compiled.
**A REGION WITH A BACK EDGE HANDS THE HEAD OVER AND PAYS THE CHUNK'S OWN CYCLE COSTS.**
`stwux/stwu/lwzu` UPDATE rA; a record form sets CR0; `ret:<off>` is entry-relative.
**THE FIFO IS NOT JOURNALABLE**; an unarmed check reports clean.
**DO NOT RE-DERIVE A SEMANTIC THE CORE IMPLEMENTS**; `-is` immediates are high-half; byte access via
`mem_read8/mem_write8`.
Sandbox: `Move-Item` to `build/` where `Remove-Item` fails. Carried: `--blocks 0` = UNLIMITED; the handover
must be 1 680; if `git status` shows files you did not edit, stop.

## Definition of done for the session

One of: **one of the two held rows (0x80074FA4, 0x800A1340) fixed and the batch re-gated at the unchanged
references**, the 113 unproven rows exercised, the `addic` CA fix landed with its own gate, the 165
register-disagreeing rows triaged to their table defects, the 582 one-target indirect sites, or Phase 1's link
target — plus, for any batch: gate PASS with `--check-rows` clean under
`TLS_NATIVE_CHARGE=1;TLS_NATIVE_CHECK=1;TLS_NATIVE_SELFTEST=1;TLS_NATIVE_LEDGER=1`, zero `[NativeCheck]` of
every kind, `[NativeMem] … 0 differing byte(s)` and 0 non-RAM calls, the references unchanged (handover
1 680, popup `A81F3E35…`, content `54CB46BD…`, save 1 348 992 / 29 344 B), a binary hash in
`logs_ap/exe_batch<N>.sha256`, reconcile clean, `port_row_evidence.py` reporting no undispatched rows, and a
control run first. If a batch is withdrawn, prove it with the binary hash; if a mechanism is built but the
gate never reaches it, say so with the counter that proves it.
