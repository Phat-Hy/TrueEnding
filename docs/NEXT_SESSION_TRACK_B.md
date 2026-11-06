# TRACK B — NEXT SESSION (paste as the first message of the session)

> Previous brief: `git log --oneline -- docs/NEXT_SESSION_TRACK_B.md`. Read `DEEPSEEK_HARNESS_HANDOVER.md`
> §5c.46 **AP-DP** first (§1–7: both held rows are FIXED and the fixes are landed; §11: why they are
> held anyway — installing them moves the gate's popup frame), then **AP-DO** (§1–7, the accepted
> state), **AP-DN** (the mask fix and the frame-2 022 chain), **AP-DM** (§1–16; §16's "one model's
> geometry not drawn" reading is WRONG — AP-DN §4 has the correction), AP-DL, AP-DK, AP-DJ, AP-DI,
> AP-DH, AP-DG, AP-DF, AP-DE, AP-DD, AP-DC, AP-DB (§6, the indirect class), AP-CX §2, AP-CT §4, AP-CU,
> AP-CS §5, AP-CP.

You are **Track B** (native PC port) for *Project The Maybe(Not) Last Story*. Workspace
`G:\Program\Project The Maybe(Not) Last Story`, branch `track-b`. The destination is a native x86-64 build
from decompiled C, not a faster static-recompilation runner.

## The one-sentence state

**The accepted state is 1 717 rows, gate PASS attempt 1 at the unchanged references (popup `A81F3E35…`,
content `54CB46BD…`, save 1 348 992 / 29 344), binary `17E4C047…` — and the two rows that were held in
AP-DO are now FIXED and PROVEN (a counted-loop helper's inner leader was charged at the label instead of
on the edge; the in-block call's `lr` leaked the probe's sentinel) but they are held AGAIN because
installing them deterministically moves the popup frame (`BB30B25B`, luma 89.88 vs 89.89) while every
other reference and every native counter is the reference's.**

## State you inherit (verify, do not trust)

| item | value |
|---|---|
| runner | **1 717 manifest rows**, `--check-rows` clean, binary **`17E4C047…`** (`logs_ap/exe_batch30.sha256`), 738 objects, 136.23 MB |
| gate | **PASS attempt 1**, `logs_ap/gate_b30r.log` — handover 1 680, popup `A81F3E35…`, content `54CB46BD…`, luma 89.89 / 38.20, save 1 348 992 / 29 344 B |
| counters | `[NativeCharge]` 43 343 835 = `[NativeLedger]`, `[NativeMem]` 1 330 293 168 bytes compared / **0 differing** / 0 non-RAM, `[NativePiece]` 77 215 957 calls, **0/0/0/0**, `[NativeSelftest]` PASS |
| held (2) | **0x80074FA4** and **0x800A1340** — fixed, measured, and held with their measurements inline; bodies in `port/native/` |
| the fixes landed | `tools/port_split_bl.py` (per-section decrementer table + helper spans + `downcount_edges()` + the `EDGE` plan line), `tools/port_emit_pieces.py` (`EDGE` parse/render), `recomp/host_runner.c` (`TLS_NATIVE_STORES_DUMP`, the `lr`-leak restore, the `[NativeInline] … SUSPENDED without writing lr` line) |
| the open question | with both rows installed: gate **3/3 attempts** popup `BB30B25B` / luma 89.88, content `54CB46BD`, `[NativeCheck]` 0, 0 differing bytes, `[NativePiece]` 77 327 353 calls **0/0/0/0**, `[NativeCharge]` 43 360 331 = ledger — **+16 496 blocks**. Per-pc ledger diff: `0x800A09D0` **+24 calls** (~1 710 blocks each), `0x80083614` **−53 calls**, `0x800A05AC` +1 262 |
| register check | `TLS_NATIVE_REGS=1` over 3 520 frames: **169 rows** disagree on registers (**7 446 715 calls**); neither held row is among them. `0x8004F87C` **ps17 = 3FB26145E0000000 vs 0** is the newest datum |
| unproven (113) | still `UNPROVEN (AP-DO)`: bodies emitted and compiled, never dispatched in 3 520 frames |
| emitters NOT landed | `addic` CA (XER 0x20000000 vs 0 on 320 183 calls of fn_800ED42C) |
| held back | HOLD.txt 4 pcs; 0x800BF100 (9-cycle drain, 600/1 910 calls); 0x8046E55C / 0x804716B8 pruned |
| indirect (measured) | 4 201 355 indirect calls over 707 sites; 582 sites (82 %) took exactly ONE target |
| latent fixes | `fn_8046E890` and `net_listClearAll` are the same class as 0x80074FA4 (an inner leader inside a helper span) — their bodies were re-emitted WITH the edge and then reverted, because their rows are accepted and the binary must stay the accepted one |

## Do first — one control run, and believe it before anything else

```powershell
pwsh -NoProfile -File logs_ap\perf\cadence_run.ps1 -Tag base_next23 -Frames 900
```

Take `logs_ap/HOST.lock`, delete it after, one `tls_runner` at a time (`Get-Process` first). Frame 300 CPU
low teens ms, Gfx high teens (AP-DP read 13.02 / 19.08 on a quiet host). **A loaded host fakes
EVERYTHING**: the accepted state read 1 680 / luma 38.20 quiet, then 720 / 780 / 660 with a white frame
(luma 194.89) with `fifa15` running. Gfx ~50 ms or handover 720 → stop.

## Next work, in order

1. **Explain the popup move — it is a TIMELINE question, not a semantic one, and it gates two fixed
   rows.** Every observable is clean with the rows installed (pc, lr, stores, drain, registers over
   77 327 353 calls) and frame 2800 still matches; only frame 3500 moves, deterministically. The datum
   is **+16 496 charged blocks** and the per-pc `[NativeLedger]` diff against `gate_b29c.log.a1`. The
   cheapest discriminating test is **ONE ROW AT A TIME**: `python build/toggle_held_rows.py on` installs
   both, so install one by hand and gate (one gate per row, ~7 min each); if `0x80074FA4` alone moves
   it, the `gx_beginQuadBatch` row is the one — it is called **80 219 times** per gate and its four
   `yield:` heads are the only place a body hands a block over. Suspects, in order: (a) the yield path
   charges zero and hands the head over, and the chassis then dispatches it — the original does the same,
   so the count should be equal: measure it with `[NativeLedger]` and `[NativeCharge]` on the one-row
   state; (b) `0x800A09D0`'s charge is ~1 710 blocks per call, so 24 extra calls move 45 594 blocks —
   find WHY its call count moved (it is the held gauge row's in-block callee, and the region's own
   `yield:0x800A09D0` atom means the original suspends AT it); (c) the row's `ret:708` slot handling.
2. **The 169 register-disagreeing rows** (`TLS_NATIVE_REGS=1`, 7 446 715 calls). Triage by *register*:
   ps17/ps1 and fpr families are the known float write path, **gpr/cr/xer hits are new table defects** —
   exactly how AP-DN found the mask. `0x8004F87C` ps17 first.
3. **The `addic` CA table fix** — still unlanded, 320 183 calls of `fn_800ED42C`; needs its own gate.
4. **The 113 unproven rows** need a run that reaches their content (save menu, boss phase, item slot,
   the network SDK): lengthen the run (a 6 000-frame gate is one attempt) or script the input.
5. **The 582 one-target indirect sites** (AP-DB §6) — per-pc tables are 4 096 now.
6. **Phase 1's link target** (`port_build.py --endian-scan`: 288 of 990 units).

## Re-emitting / reinstalling a batch

`python tools/port_emit_batch.py --write --fns "<pc>:<name>:<src>,…"` writes the bodies and **appends a
row for every piece the manifest does not have — including pieces the manifest has COMMENTED as
UNPROVEN, which then become ACTIVE rows.** After any `--write`, diff the manifest row count and delete
the appended block (this session did it twice; `net_listClearAll` has an expressible second piece
`0x807251DC` that the accepted set does not carry). `build/assemble_batch_manifest.py` assembles the full
manifest from `build/manifest_full.tsv` + the fresh `build/emit_*.c.rows` and applies the OFF set.
**A re-emit does not rewrite a row the manifest already has** — `reset_batch_rows.py` first if a row's
shape changed. A pc with a hand-written hook in `recomp/replacements.c` cannot also have a row
(0x80091684, 0x8008D6C0, 0x800A0A68 — the emitter skips them and says so).
`python build/toggle_held_rows.py on|off` installs/holds the two AP-DP rows in both manifest copies with
their notes intact.

## Traps (all measured)

**A COUNTED-LOOP HELPER CHARGES ONCE AT ITS HEAD.** The chunk's `static void loop_XXXX` emits ONE
`ctx->downcount -= N` covering the whole loop body; the function's inline copy keeps a decrement at every
leader because a DISPATCH can enter mid-loop. A flat body has one copy of every address, so an inner
leader's cost must ride the EDGE that enters the span from outside (`EDGE <site> <target> <cost>`,
rendered `cpu->downcount -= n; goto label;`). **If a body contains a `DC` at an address inside a helper
span, it predates AP-DP** (`docs/apdp_tools/scan_loop_edge_dc.py` lists them: 10 addresses, 6 rows).
**THE JOURNAL IS BLIND TO A PATH THAT STORES THE SAME ADDRESSES** — the two sides of the AP-DP defect
stored 18 identical entries; only the per-label decrementer trace (`docs/apdp_tools/insert_dc_trace.py`)
could see it. **`TLS_NATIVE_STORES_DUMP` is the tool for "same pc, different stores"** and it prints the
exit datum too. **THE PROBE'S SENTINEL MUST NEVER REACH THE GUEST** — any `ctx->lr == 0x8FFFFFFC` at
verify is a leak; the in-block call restores `saved_lr` when the callee suspended without writing lr
(`[NativeInline] … SUSPENDED without writing lr`). **A 300-FRAME CHECK IS NOT THE GATE** and a 2 100-frame
check is not either: the popup frame is 3 500. **A GATE IS ONLY A GATE ON A QUIET HOST.** **A
DETERMINISTIC POPUP MOVE IS NOT HOST NOISE** — three identical attempts are a datum. **THE JOURNAL IS
BLIND TO A REGISTER**: only `TLS_NATIVE_REGS=1` sees it, armed over a frame range where the row takes its
divergent path. **A WRAPPING `rlwinm` (MB > ME) IS NOT AN EMPTY MASK** — `& 0x00000000u` in a body
predates AP-DN. **THE GX FIFO IS THE GUEST'S OUTPUT AND ONLY `gx_pipeline_feed_byte/feed_bytes` SEE ALL
OF IT.** **A DRAW-COUNT DIFFERENCE PER 500 FRAMES IS A PRESENT-BAND ARTEFACT.** A yielding row is exactly
one dispatch; `_yield` keeps the callee's lr on a suspension; a region with a back edge pays the chunk's
own cycle costs; `stwux/stwu/lwzu` update rA; a record form sets CR0; `ret:<off>` is entry-relative; the
FIFO is not journalable; do not re-derive a semantic the core implements; `-is` immediates are
high-half; byte access via `mem_read8/mem_write8`. Sandbox: `Move-Item` to `build/` where `Remove-Item`
fails. Carried: `--blocks 0` = UNLIMITED; the handover must be 1 680; if `git status` shows files you did
not edit, stop.

## Definition of done for the session

One of: **the AP-DP popup move explained and the two fixed rows installed at the unchanged references**,
the 169 register-disagreeing rows triaged to their table defects, the `addic` CA fix landed with its own
gate, the 113 unproven rows exercised, the 582 one-target indirect sites, or Phase 1's link target —
plus, for any batch: gate PASS with `--check-rows` clean under
`TLS_NATIVE_CHARGE=1;TLS_NATIVE_CHECK=1;TLS_NATIVE_SELFTEST=1;TLS_NATIVE_LEDGER=1`, zero `[NativeCheck]`
of every kind, `[NativeMem] … 0 differing byte(s)` and 0 non-RAM calls, the references unchanged
(handover 1 680, popup `A81F3E35…`, content `54CB46BD…`, save 1 348 992 / 29 344 B), a binary hash in
`logs_ap/exe_batch<N>.sha256`, reconcile clean, `port_row_evidence.py` reporting no undispatched rows,
and a control run first. If a batch is withdrawn, prove it with the binary hash; if a mechanism is built
but the gate never reaches it, say so with the counter that proves it.
