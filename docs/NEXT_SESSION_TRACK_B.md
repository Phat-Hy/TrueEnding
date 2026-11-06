# TRACK B — NEXT SESSION (paste as the first message of the session)

> Previous brief: `git log --oneline -- docs/NEXT_SESSION_TRACK_B.md`. Read `DEEPSEEK_HARNESS_HANDOVER.md`
> §5c.46 **AP-DQ** first (the one-row bisect: `0x80074FA4` is ACCEPTED, `0x800A1340` alone moves the popup
> and carries the whole +16 496-block delta), then **AP-DP** (both fixes: the counted-loop inner leader's
> EDGE cost, and the lr leak), then **AP-DO** (the 1 717-row baseline), **AP-DN**, **AP-DM** (§16's "one
> model's geometry not drawn" reading is WRONG — AP-DN §4 has the correction), AP-DL, AP-DK, AP-DJ,
> AP-DI, AP-DH, AP-DG, AP-DF, AP-DE, AP-DD, AP-DC, AP-DB (§6, the indirect class), AP-CX §2, AP-CT §4,
> AP-CU, AP-CS §5, AP-CP.

You are **Track B** (native PC port) for *Project The Maybe(Not) Last Story*. Workspace
`G:\Program\Project The Maybe(Not) Last Story`, branch `track-b`. The destination is a native x86-64 build
from decompiled C, not a faster static-recompilation runner.

## The one-sentence state

**The accepted state is 1 718 rows — AP-DO's 1 717 plus `0x80074FA4`, the `gx_beginQuadBatch` region whose
counted-loop inner leader was being charged on every iteration — gate PASS attempt 1 at the unchanged
references (popup `A81F3E35…`, content `54CB46BD…`, save 1 348 992 / 29 344), binary `671F21BD…`, and its
charge is IDENTICAL to the 1 717-row state (43 343 835 blocks): the row is timeline-neutral. One row
remains held: `0x800A1340`, fixed and exact on every comparable, but it alone moves the popup frame
(`BB30B25B`, luma 89.88) and carries the whole +16 496-block delta — and that is now a precise question
about ONE pre-call hand-over.**

## State you inherit (verify, do not trust)

| item | value |
|---|---|
| runner | **1 718 manifest rows**, `--check-rows` clean, binary **`671F21BD…`** (`logs_ap/exe_batch31.sha256`), 738 objects, 136.23 MB |
| gate | **PASS attempt 1**, `logs_ap/gate_b31b.log` — handover 1 680, popup `A81F3E35…`, content `54CB46BD…`, luma 89.89 / 38.20, save 1 348 992 / 29 344 B |
| counters | `[NativeCharge]` 43 343 835 = `[NativeLedger]`, `[NativeMem]` 1 337 279 342 bytes compared / **0 differing** / 0 non-RAM, `[NativePiece]` 77 296 176 calls, **0/0/0/0**, `[NativeSelftest]` PASS, `[NativeLedger] 0x80074FA4 probe=80219 charged=80219 blocks=0` |
| held (1) | **`0x800A1340`** — fixed (the lr leak) and held with its measurement inline; body in `port/native/fn_800A130C.c` |
| the two fixes | `tools/port_split_bl.py` + `tools/port_emit_pieces.py`: a counted-loop helper's INNER LEADER costs nothing at the label — the inline block cost rides the EDGE that enters the span from outside (`EDGE <site> <target> <n>`, rendered `cpu->downcount -= n; goto label;`). `recomp/host_runner.c`: `tls_native_guest_call_yield` restores `saved_lr` when the callee suspended without writing lr (the probe's sentinel must never reach the guest), plus `TLS_NATIVE_STORES_DUMP` |
| what the bisect proved | `0x80074FA4` alone: gate PASS, popup `A81F3E35`, charge **unchanged to the digit** → timeline-neutral. `0x800A1340` alone: FAIL 3/3 popup `BB30B25B`, charge **43 360 331** (the whole +16 496) → the popup move is that row, not the batch |
| the open datum | with `0x800A1340`: 49 rows' CALL COUNTS moved, headed by **`0x800A09D0` +24 probes at ~1 710 blocks each (+45 594)** and `0x80083614` −53 (−30 041). `0x800A09D0` is the row's own in-block callee and the region names `yield:0x800A09D0` — the chunk's PRE-CALL suspension test at `0x800A13D4` |
| register check | `TLS_NATIVE_REGS=1` over 3 520 frames: **169 rows** disagree (**7 446 715 calls**); neither the accepted `0x80074FA4` nor the held `0x800A1340` is among them. `0x8004F87C` **ps17 = 3FB26145E0000000 vs 0** is the newest datum |
| unproven (113) | still `UNPROVEN (AP-DO)`: bodies emitted and compiled, never dispatched in 3 520 frames |
| emitters NOT landed | `addic` CA (XER 0x20000000 vs 0 on 320 183 calls of fn_800ED42C) |
| latent | `fn_8046E890` and `net_listClearAll` carry the same inner-leader over-charge (bodies re-emitted with the edge and reverted, because their rows are accepted and the accepted binary must not move) — a candidate batch of its own |
| held back | HOLD.txt 4 pcs; 0x800BF100 (9-cycle drain, 600/1 910 calls); 0x8046E55C / 0x804716B8 pruned |
| indirect (measured) | 4 201 355 indirect calls over 707 sites; 582 sites (82 %) took exactly ONE target |

## Do first — one control run, and believe it before anything else

```powershell
pwsh -NoProfile -File logs_ap\perf\cadence_run.ps1 -Tag base_next24 -Frames 900
```

Take `logs_ap/HOST.lock`, delete it after, one `tls_runner` at a time (`Get-Process` first). Frame 300 CPU
low teens ms, Gfx high teens (AP-DP read 13.02 / 19.08 on a quiet host). **A loaded host fakes
EVERYTHING**: the accepted state read 1 680 / luma 38.20 quiet, then 720 / 780 / 660 with a white frame
(luma 194.89) with `fifa15` running. Gfx ~50 ms or handover 720 → stop.

## Next work, in order

1. **The `0x800A1340` pre-call hand-over — it is the last row of the batch and the question is now one
   instruction wide.** The row is exact on pc, lr, stores, drain and the whole register file over its
   31 238 calls, yet installing it moves the guest's control flow: `0x800A09D0` is dispatched **24 more
   times**. That is the row's own in-block callee, and the region's atom list carries `yield:0x800A09D0`,
   the chunk's `if (downcount <= -BUDGET) { pc = 0x800A09D0; return; }` at `0x800A13D4`. Two candidates,
   both measurable with the tool that settled AP-DP (`docs/apdp_tools/insert_dc_trace.py`, frame-gated
   per-label downcount traces in BOTH the chunk and the body, temporary): (a) the downcount at the test
   differs because the chunk's test sits in the SAME block as `0x800A13C0`'s 6 cycles while the body
   charges them separately (the AP-DP class, one level down); (b) the hand-over's PRICE: handing over at
   a pre-call test makes the chassis dispatch `0x800A09D0`, whose row charges its whole oracle guard
   (~1 710 blocks), while the chunk's inline goto pays nothing — a hand-over that names an in-block
   callee would then be a different dispatch from one that names a loop head, and the charge model (0 for
   a yielding row) would need a column for it.
2. **The 169 register-disagreeing rows** (`TLS_NATIVE_REGS=1`, 7 446 715 calls). Triage by *register*:
   ps17/ps1 and fpr families are the known float write path, **gpr/cr/xer hits are new table defects** —
   exactly how AP-DN found the mask. `0x8004F87C` ps17 first.
3. **A batch from the latent inner-leader rows**: `fn_8046E890` and `net_listClearAll` (and
   `net_listClearAll` has an expressible second piece `0x807251DC` the accepted set does not carry).
   Their bodies are correct once emitted with the edge; the rows are accepted with the old bodies, so
   landing them is a batch with its own gate.
4. **The `addic` CA table fix** — still unlanded, 320 183 calls of `fn_800ED42C`; needs its own gate.
5. **The 113 unproven rows** need a run that reaches their content (save menu, boss phase, item slot,
   the network SDK): lengthen the run (a 6 000-frame gate is one attempt) or script the input.
6. **The 582 one-target indirect sites** (AP-DB §6); then **Phase 1's link target**
   (`port_build.py --endian-scan`: 288 of 990 units).

## Re-emitting / reinstalling a batch

`python tools/port_emit_batch.py --write --fns "<pc>:<name>:<src>,…"` writes the bodies and **appends a
row for every piece the manifest does not have — including pieces the manifest has COMMENTED as
UNPROVEN, which then become ACTIVE rows.** After any `--write`, diff the manifest row count and delete
the appended block (this session did it twice). `build/assemble_batch_manifest.py` assembles the full
manifest from `build/manifest_full.tsv` + the fresh `build/emit_*.c.rows` and applies the OFF set.
**A re-emit does not rewrite a row the manifest already has** — `reset_batch_rows.py` first if a row's
shape changed. A pc with a hand-written hook in `recomp/replacements.c` cannot also have a row
(0x80091684, 0x8008D6C0, 0x800A0A68 — the emitter skips them and says so).
`python build/toggle_row.py <pc> on|off` installs/holds ONE row in both manifest copies with its note
intact; `build/toggle_held_rows.py on|off` does the AP-DP pair.

## Traps (all measured)

**A COUNTED-LOOP HELPER CHARGES ONCE AT ITS HEAD.** The chunk's `static void loop_XXXX` emits ONE
`ctx->downcount -= N` covering the whole loop body; the function's inline copy keeps a decrement at every
leader because a DISPATCH can enter mid-loop. A flat body has one copy of every address, so an inner
leader's cost must ride the EDGE that enters the span from outside. **If a body contains a `DC` at an
address inside a helper span, it predates AP-DP** (`docs/apdp_tools/scan_loop_edge_dc.py`: 10 addresses,
6 rows). **A HAND-OVER AT A PRE-CALL TEST MAY BE A DIFFERENT DISPATCH FROM ONE AT A LOOP HEAD** — the
chassis dispatches the named callee, and if that callee has a row it charges its whole guard
(`0x800A09D0` ~1 710 blocks), where the chunk's inline goto paid nothing; that is the open question on
the held row. **THE JOURNAL IS BLIND TO A PATH THAT STORES THE SAME ADDRESSES** — the two sides of the
AP-DP defect stored 18 identical entries; only a per-label decrementer trace could see it.
**`TLS_NATIVE_STORES_DUMP` is the tool for "same pc, different stores"** and it prints the exit datum
too. **THE PROBE'S SENTINEL MUST NEVER REACH THE GUEST** — any `ctx->lr == 0x8FFFFFFC` at verify is a
leak; the in-block call restores `saved_lr` when the callee suspended without writing lr
(`[NativeInline] … SUSPENDED without writing lr`). **A ONE-ROW GATE IS THE CHEAPEST BISECT AND IT IS
DECISIVE** — this session turned "the batch moves the picture" into "one row moves it, the other is
charge-neutral" with two 7-minute gates. **A 2 100-frame check is not the gate** (the popup is 3 500).
**A GATE IS ONLY A GATE ON A QUIET HOST.** **A DETERMINISTIC POPUP MOVE IS NOT HOST NOISE** — three
identical attempts are a datum. **THE JOURNAL IS BLIND TO A REGISTER**: only `TLS_NATIVE_REGS=1` sees it.
**A WRAPPING `rlwinm` (MB > ME) IS NOT AN EMPTY MASK** — `& 0x00000000u` in a body predates AP-DN.
**THE GX FIFO IS THE GUEST'S OUTPUT AND ONLY `gx_pipeline_feed_byte/feed_bytes` SEE ALL OF IT.** A
yielding row is exactly one dispatch; `_yield` keeps the callee's lr on a suspension; a region with a
back edge pays the chunk's own cycle costs; `stwux/stwu/lwzu` update rA; a record form sets CR0;
`ret:<off>` is entry-relative; the FIFO is not journalable; do not re-derive a semantic the core
implements; `-is` immediates are high-half; byte access via `mem_read8/mem_write8`. Sandbox:
`Move-Item` to `build/` where `Remove-Item` fails. Carried: `--blocks 0` = UNLIMITED; the handover must be
1 680; if `git status` shows files you did not edit, stop.

## Definition of done for the session

One of: **`0x800A1340`'s pre-call hand-over explained and the row installed at the unchanged references**,
the 169 register-disagreeing rows triaged to their table defects, the `addic` CA fix landed with its own
gate, the 113 unproven rows exercised, the latent inner-leader batch landed, the 582 one-target indirect
sites, or Phase 1's link target — plus, for any batch: gate PASS with `--check-rows` clean under
`TLS_NATIVE_CHARGE=1;TLS_NATIVE_CHECK=1;TLS_NATIVE_SELFTEST=1;TLS_NATIVE_LEDGER=1`, zero `[NativeCheck]`
of every kind, `[NativeMem] … 0 differing byte(s)` and 0 non-RAM calls, the references unchanged
(handover 1 680, popup `A81F3E35…`, content `54CB46BD…`, save 1 348 992 / 29 344 B), a binary hash in
`logs_ap/exe_batch<N>.sha256`, reconcile clean, `port_row_evidence.py` reporting no undispatched rows,
and a control run first. If a batch is withdrawn, prove it with the binary hash; if a mechanism is built
but the gate never reaches it, say so with the counter that proves it.
