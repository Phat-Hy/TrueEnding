# TRACK B — NEXT SESSION (paste as the first message of the session)

> Previous brief: `git log --oneline -- docs/NEXT_SESSION_TRACK_B.md`. Read `DEEPSEEK_HARNESS_HANDOVER.md`
> §5c.46 **AP-DV** first (the register-disagreeing set is **EMPTY**: 28 rows / 417 615 calls -> **0 / 0** in one
> batch, gate PASS attempt 1 at the UNCHANGED references, and **the register file is now an acceptance
> criterion** — the gate's recorded command arms it and the gate log says so; two of the last rows were a
> **CA gap in the piece TABLE itself**: plain `sraw`/`srawi` and `addic` write XER[CA] and the table did
> not), then AP-DU (six rows cleared; the armed check caught a regression the session introduced), AP-DT
> (a folded row is NOT one line: the fold also drops CR0), AP-DS (169 rows triaged by register; 132 were
> one mechanical `lfs`/`ps1` gap in 62 bodies), AP-DR (the popup re-record `A81F3E35` -> `05E45FF1` and the
> sentinel-store repair), AP-DQ (the one-row bisect), AP-DP (the counted-loop inner leader's EDGE cost and
> the lr leak), AP-DO (the 1 717-row baseline), AP-DN (a wrapping `rlwinm` mask is not an empty mask),
> AP-DM, AP-DL, AP-DK, AP-DJ, AP-DI, AP-DH, AP-DG, AP-DF, AP-DE, AP-DD, AP-DC, AP-DB (§6, the indirect
> class), AP-CX §2, AP-CT §4, AP-CU, AP-CS §5, AP-CP.

You are **Track B** (native PC port) for *Project The Maybe(Not) Last Story*. Workspace
`G:\Program\Project The Maybe(Not) Last Story`, branch `track-b`. The destination is a native x86-64 build
from decompiled C, not a faster static-recompilation runner.

## The one-sentence state

**The accepted state is 1 719 rows and unchanged in every reference — gate PASS attempt 1 at popup
`05E45FF1…`, content `54CB46BD…`, handover 1 680, save 1 348 992 / 29 344 B — with `[NativeCharge]`
43 369 338 = `[NativeLedger]`, 0 differing bytes, 0 `[NativeLeak]`, and the last session's real result:
**the register-disagreeing set is EMPTY**, 28 rows / 417 615 disagreeing calls -> **0 rows / 0**, in one
batch, with the register file compared on every one of the gate's 77 327 968 piece calls and reporting
zero.**

## State you inherit (verify, do not trust)

| item | value |
|---|---|
| runner | **1 719** manifest rows, `port_split_bl.py --check-rows` clean **1 719/1 719**, binary **`D95FDF5D…`** (`logs_ap/exe_batch36.sha256`), 287 objects, 136.25 MB |
| gate | **PASS attempt 1**, `logs_ap/gate_b37_apdv.log` — handover 1 680, popup `05E45FF1…` (luma 89.89, bright>250 0.0185), content `54CB46BD…`, luma 89.89 / 38.20, save 1 348 992 / 29 344 B |
| counters | `[NativeCharge]` 43 369 338 = `[NativeLedger]` (90 329 765 native calls), `[NativeMem]` 1 337 785 574 bytes compared / **0 differing** / 0 non-RAM, `[NativePiece]` 77 327 968 calls, **0/0/0/0**, `[NativeSelftest]` PASS, `[NativeLeak]` 0 |
| `[NativeInline]` | 368 764 in-block calls, 4 715 708 chunk dispatches absorbed, 5 suspended-without-writing-lr, 218 stack words repaired (AP-DR) |
| **register check** | **0 rows / 0 disagreeing calls at 3 520 frames** (`perf/regs_apdv_3520c.log`, 80 279 663 piece calls), and **0 in the gate itself** with the criterion armed. Run it as `pwsh -NoProfile -File tools/native_regs.ps1 -Tag <t> -Frames 3520` (charge OFF by default, to match the recorded baseline; `-Charge` for the other way) |
| **the criterion** | the gate command now carries **`TLS_NATIVE_REGS=1`**, and the `[NativePiece]` summary prints `register file compared on every call: YES (TLS_NATIVE_REGS=1) - 0 disagreements is a measurement, not an unarmed run`. A gate WITHOUT it still passes; a gate with it cannot be fooled by an unarmed run |
| held rows | none row-wise; `HOLD.txt` still lists its 4 pcs; `0x800BF100` (9-cycle drain), `0x8046E55C` / `0x804716B8` pruned |
| charge-model debt | **52 516 blocks** of uncredited same-chunk CHAINED returns across **75 accepted rows** (2 100 frames) — measured, deliberately NOT charged (AP-DR §11) |
| latent | `fn_8046E890` and `net_listClearAll` still carry the inner-leader over-charge (bodies re-emitted with the edge, then reverted) |
| unproven (113) | still commented `UNPROVEN (AP-DO)`; a run that reaches their content is still needed |
| indirect (measured) | 4 201 355 indirect calls over 707 sites; 582 sites (82 %) took exactly ONE target |

## Do first — one control run, and believe it before anything else

```powershell
pwsh -NoProfile -File logs_ap\perf\cadence_run.ps1 -Tag base_next27 -Frames 900
```

Take `logs_ap/HOST.lock`, delete it after, one `tls_runner` at a time (`Get-Process` first). Frame 300 CPU
low teens ms, Gfx high teens (AP-DV read 13.04 / 18.05, AP-DS 12.06 / 16.92, AP-DR 12.79 / 18.21). **A
loaded host fakes EVERYTHING**: the AP-DR experiment gate needed attempt 2 because attempt 1 read popup
`D48DE66F` / luma 103.13. Gfx ~50 ms or handover 720 → stop.

## Next work, in order

1. **The 52 516-block same-chunk-RETURN charge correction** (AP-DR §11) — the largest measured, uncharged
   item left, and the register set no longer competes for the session. `return_dispatch_<base>` CHAINS at a
   same-chunk target only while the decrementer is not exhausted, so a native hand-over there spends a block
   the original never spent — the mirror of AP-CP's tail credit WITH the budget test AP-DE's attempt lacked.
   `[NativeRetCh]` prints the split per row. **It moves the accepted charge**, so it is a batch with its own
   gate and its own argued re-record (charge = ledger will read a different number and that is the point).
2. **A batch from the latent inner-leader rows**: `fn_8046E890` and `net_listClearAll` (which also has an
   expressible second piece `0x807251DC` the accepted set does not carry).
3. **The 113 unproven rows** need a run that reaches their content (save menu, boss phase, item slot, the
   network SDK): lengthen the run (a 6 000-frame gate is one attempt) or script the input.
4. **The 582 one-target indirect sites** (AP-DB §6); then **Phase 1's link target**
   (`port_build.py --endian-scan`: 288 of 990 units).
5. **The Aurora spike** — unchanged, `AGENTS.md` §1, three exit criteria, one session.

**How to work a register row when one appears again** (this is the method the last three batches used, and
it is now cheap): `tools/native_regs.ps1 -Frames 900` first (38 s) to see the row and its `first=<reg>`;
add `-TracePc <pc> -ExtraEnv "TLS_NATIVE_REGDIF=1"` to get **every** differing register plus `r0`
(excluded from the comparison), `r31`/`r30`, `entry_xer`/`oracle_start_xer` and the oracle's `guard`
(`regs_apdv_regdif5.log` is the worked example); repair the body by translating the **chunk's own
instruction sequence** for that pc range, in order, with `ppc_*` helpers for the arithmetic families; re-run
the 900-frame check until the row leaves; then `-Frames 3520` for the measurement; then the gate.

## Re-emitting / reinstalling a batch

`python tools/port_emit_batch.py --write --fns "<pc>:<name>:<src>,…"` writes the bodies and **appends a row
for every piece the manifest does not have — including pieces the manifest has COMMENTED as UNPROVEN,
which then become ACTIVE rows.** After any `--write`, diff the manifest row count and delete the appended
block. `build/assemble_batch_manifest.py` assembles the full manifest from `build/manifest_full.tsv` + the
fresh `build/emit_*.c.rows` and applies the OFF set. **A re-emit does not rewrite a row the manifest
already has** — `reset_batch_rows.py` first if a row's shape changed. A pc with a hand-written hook in
`recomp/replacements.c` cannot also have a row (0x80091684, 0x8008D6C0, 0x800A0A68 — the emitter skips
them and says so). `python build/toggle_row.py <pc> on|off` installs/holds ONE row in both manifest copies
with its note intact; `build/toggle_held_rows.py on|off` does the AP-DP pair.

**Two text-pass fixers exist, and both exist for the same reason (a fixed emitter does not rewrite a body
already on disk):**
* `python tools/port_fix_lfs_ps1.py` — a body written before AP-DM performs only the `fpr` half of `lfs`.
  Reports by default, `--write` rewrites, idempotent, touches ONLY the emitter's own form.
* `python tools/port_fix_sraw_srawi_ca.py` — a body written before AP-DV performs a plain `sraw`/`srawi`
  without its **XER[CA]**. Same contract. If a NEW semantics gap is found in the table, write the third one
  in this shape rather than hand-editing 14 files.

## Traps (all measured)

**`TLS_NATIVE_REGS=1` ALONE ARMS NOTHING.** The register comparison runs inside `tls_native_verify_piece`,
which needs the probe, which is armed by `TLS_NATIVE_CHECK` (or `TLS_NATIVE_TRACE`). Without it a 3 520-frame
run exits 0, reports `handover 1680`, and prints **no `[NativePiece]` line at all** — "clean" and "never
measured" look identical. Since AP-DV the summary says which of the two it was; **check that line before
believing a 0.** **A FIXED EMITTER DOES NOT REWRITE THE BODIES ALREADY ON DISK** — that is what AP-DS's 62
files were and what AP-DV's 50 `sraw`/`srawi` lines were. **THE EMITTER CAN BE WRONG TOO**, and then every
body it wrote is: plain `sraw`/`srawi` and `addic` write XER[CA], and the piece table did not. **A row can
disagree about XER[CA] while agreeing about XER at its boundary** — `addze` writes CA back to the value it
consumed, so only a register dump with `entry_xer` and the neighbouring registers can see it. **An
instruction list assembled by slicing a dump can silently lose an instruction between the slices**:
0x801F6D0C (`mulli r0,r6,12`) cost a 1 720-byte regression because a "correct" arithmetic reading of
`add r3,r31,r0` was built on a listing that did not include it — **the store comparison caught it, not the
register check.** **A FABRICATED lr IS ALSO A STORE**: the probe's sentinel gets STORED into guest memory by
every in-block callee's `mflr r0; stw r0, N+4(r1)` at `[caller_sp+4]`, and a callee that SUSPENDS leaves its
frame live, so the dispatch that RESUMES it loads the sentinel back as its return address; **AP-CQ's excluded
window `[sp_entry, sp_entry+8)` is not dead memory in that case.** The repair is `tls_repair_oracle_lr_store`;
the `[NativeInline] … stack word(s) repaired` count is its evidence, and `[NativeLeak]` is the invariant that
must stay at zero. **THE TRACE PATH MUST BE RELATIVE** — `TLS_BLOCK_TRACE`'s `sscanf("%d,%499s")` truncates at
the first space and the workspace path has three, so the run then silently writes nothing. **THE PER-FRAME
CHARGE TOTAL FINDS THE FIRST DIFFERING FRAME** (`TLS_NATIVE_FRAMECHG=1`), and the block trace of that frame
then names the dispatch. **A COUNTED-LOOP HELPER CHARGES ONCE AT ITS HEAD**; an inner leader's cost rides the
EDGE that enters the span from outside (`docs/apdp_tools/scan_loop_edge_dc.py`: 10 addresses, 6 rows). **A
HAND-OVER AT A PRE-CALL TEST IS NOT A DIFFERENT DISPATCH FROM ONE AT A LOOP HEAD.** **THE JOURNAL IS BLIND TO
A PATH THAT STORES THE SAME ADDRESSES** and to a window excluded by `tls_native_compare_byte`. **THE PROBE'S
SENTINEL MUST NEVER REACH THE GUEST** — check both halves: `ctx->lr` (AP-DP) and guest MEMORY (AP-DR). **A
ONE-ROW GATE IS THE CHEAPEST BISECT AND IT IS DECISIVE.** **A 2 100-frame check is not the gate** (the popup is
3 500). **A GATE IS ONLY A GATE ON A QUIET HOST.** **A DETERMINISTIC POPUP MOVE IS NOT HOST NOISE.** **A
WRAPPING `rlwinm` (MB > ME) IS NOT AN EMPTY MASK.** **THE GX FIFO IS THE GUEST'S OUTPUT AND ONLY
`gx_pipeline_feed_byte/feed_bytes` SEE ALL OF IT.** A yielding row is exactly one dispatch; `_yield` keeps the
callee's lr on a suspension; a region with a back edge pays the chunk's own cycle costs; `stwux/stwu/lwzu`
update rA; a record form sets CR0; `mtctr` + `bdnz` leaves CTR = count − passes (a compared register);
`ret:<off>` is entry-relative; `-is` immediates are high-half; byte access via `mem_read8/mem_write8`;
**`lfs`/`lfsx` and every single-precision RESULT write BOTH `fpr[d]` and `ps1[d]`, while
`fmr`/`fneg`/`fabs`/`lfd` write `fpr` only** (each verified against the chunk); **`psq_l` writes ps1 and must
be performed, not skipped**; **`fcmpo` writes CR0 AND the FPCC field of FPSCR, and `ppc_fcmp` is the model
that does both**. Sandbox: `Move-Item` to `build/` where `Remove-Item` fails. Carried: `--blocks 0` =
UNLIMITED **and unusable** (the boot frame never ends — AP-BV); the handover must be 1 680; if `git status`
shows files you did not edit, stop.

## Definition of done for the session

One of: the 52 516-block same-chunk-return correction landed with its own gate and argued re-record, the 113
unproven rows exercised, the latent inner-leader batch landed, the 582 one-target indirect sites, Phase 1's
link target, or the Aurora spike's three exit criteria — plus, for any batch: gate PASS with `--check-rows`
clean under
`TLS_NATIVE_CHARGE=1;TLS_NATIVE_CHECK=1;TLS_NATIVE_SELFTEST=1;TLS_NATIVE_LEDGER=1;TLS_NATIVE_REGS=1`, zero
`[NativeCheck]` of every kind, **zero `[NativeLeak]`**, `[NativeMem] … 0 differing byte(s)` and 0 non-RAM
calls, charge = ledger, **`[NativePiece] … 0 wrong register file` with the `register file compared on every
call: YES` line present**, the references as currently recorded in `tools/invariant.ps1` (handover 1 680,
popup `05E45FF1…`, content `54CB46BD…`, save 1 348 992 / 29 344 B) — **any change to a reference must be
argued and recorded in the section, never silently re-recorded** — a binary hash in
`logs_ap/exe_batch<N>.sha256`, reconcile clean, `port_row_evidence.py <gate log>` reporting no undispatched
rows, an armed register check whose row count did not grow (it is 0 — it cannot grow), and a control run
first. If a batch is withdrawn, prove it with the binary hash; if a mechanism is built but the gate never
reaches it, say so with the counter that proves it.
