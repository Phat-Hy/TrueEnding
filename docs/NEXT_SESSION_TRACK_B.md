# TRACK B — NEXT SESSION (paste as the first message of the session)

> Previous brief: `git log --oneline -- docs/NEXT_SESSION_TRACK_B.md`. Read `DEEPSEEK_HARNESS_HANDOVER.md`
> §5c.46 **AP-DM** first (§1–16; every paragraph is a measurement), then **AP-DL** (the in-chunk call's
> continuation hand-over — accepted, 1 250 rows), AP-DK, AP-DJ, AP-DI, AP-DH, AP-DG, AP-DF, AP-DE, AP-DD,
> AP-DC, AP-DB (§6, the indirect class), AP-CX §2, AP-CT §4, AP-CU, AP-CS §5, AP-CP.

You are **Track B** (native PC port) for *Project The Maybe(Not) Last Story*. Workspace
`G:\Program\Project The Maybe(Not) Last Story`, branch `track-b`. Track A (decompilation) reports from a line
this repo cannot see — see the "Track A" row of the state table and `docs/TRACK_A_AGENT.md`.

The destination is a native x86-64 build from decompiled C, **not** a faster static-recompilation runner.

## The one-sentence state

**The `blocked` class's mechanism is BUILT and 37 of the 63 functions are expressible by it, 578 rows are
emitted and priced — and the batch is HELD at a single frame: the three-row test state and the accepted state
emit byte-identical GX command streams through frame 2 021 and DIVERGE AT FRAME 2 022, where the three-row
state emits 4 432 fewer bytes (one model's geometry not drawn), while every per-call CPU-state, memory, pc, lr
and drain comparison is bit-exact.** One frame's command diff decides whether the batch is certified or held
with a named mechanism.

## Read in this order

1. `DEEPSEEK_HARNESS_HANDOVER.md` §5c.46 **AP-DM** §1–16 — §1–7 the rule and the 578-row batch; §8 the ps1
   thread; §10–11 the `lfs`→ps1 fix (IN, correct, NOT the cause); §12 the register-file instrument and the
   pixel diff; §13 the three eliminated candidates; §14–16 the FIFO instrument and **frame 2 022**.
2. `docs/NATIVE_PORT_PLAN.md` §2 — the forms, including AP-DL's continuation hand-over.
3. `.agents/skills/recomp-debugging.md`.
4. `docs/TRACK_A_PILOT.md` — the body shape (its "second half" section is AP-DL's).

## State you inherit (verify, do not trust)

| item | value |
|---|---|
| runner | **1 250 manifest rows**, `--check-rows` clean at **1 250/1 250**, `port_reconcile_rows.py` clean; binary sha256 **`2E6F9AE6…`** = the **gated** binary (`logs_ap/exe_batch26c.sha256`) |
| gate | **PASS attempt 1**, `logs_ap/gate_apdm_final2.log` — handover **1 680**, popup `A81F3E35…`, content `54CB46BD…`, luma 89.89 / 38.20, save **1 348 992 / 29 344 B** |
| AP-DM batch | **578 rows over 38 functions**, `--check-rows` clean at **0 of 1 832** when installed; bodies in **`build/apdm_held/`** (39 files), spec **`build/fns_apdm.txt`**; both preserved in **`docs/apdm_tools/`** (committed, so they survive a clean) |
| the three held rows | `atn_Model_drawMeshNode` pieces **0x8009D5A8, 0x8009D62C, 0x8009D8C0** — install exactly these; **0x8009D58C / 0x8009D930 / 0x8009DCD0 stay out** (they magnify whatever the three do) |
| the divergence | identical FIFO through **2 021**; **first difference frame 2 022**: A 1 759 250 B vs B 1 754 818 B; 663 of the next 680 frames differ. Evidence: `logs_ap/wideA.log`, `wideB.log`, `logs_ap/perf/wideA.txt`, `wideB.txt` |
| per-call exactness | gpr/fpr/ps1/cr/xer/ctr/fpscr/**gqr/msr/hid2/sr/reserve**, memory (0 differing bytes), pc, lr, drain (0), charge (0) — 65 460 calls of `0x8009D5A8`, 0 disagreements (`logs_ap/apdm_wide.log`) |
| instruments | **`TLS_FIFO_HASH=<from>,<to>`** — per-frame FNV of every byte the pipeline consumes, in `gx_pipeline_feed_byte`/`feed_bytes`; patch in **`docs/apdm_tools/apdm_fifo_hash_gxpipe.patch`** (`git apply`). **`TLS_NATIVE_REGS=1`** — the register-file comparison (off by default: the accepted state disagrees with itself on 290 270 of 5 498 130 piece calls). `[NativeCont]`, `MISMATCH-DC`, `TLS_NATIVE_TRACE_PC`, `[NativePiece] … ** register file disagreed **`, `tools/diff_block.py`, `docs/apdm_tools/ppm_diff.py` |
| control band | last quiet reading **CPU 12.54 / Gfx 15.75 ms** (`logs_ap/perf/base_next19.log`) |
| emitters NOT yet landed | `addic`/`addic.` **now sets CA** (matches the chunk; measured XER 0x20000000 vs 0 on 320 183 calls of `fn_800ED42C`) — needs its own gate; `lfs`/`lfsx` **now write `ps1`** (matches the chunk and `cpu.c`'s `write_single_result`) — needs a re-emit + gate |
| held back | `port/decompiled/HOLD.txt` 4 pcs; `0x800BF100` (9-cycle drain, 600/1 910 calls, `delta=-9`, text in the manifest); `0x8046E55C` / `0x804716B8` pruned (never dispatched) |
| indirect (measured) | 4 201 355 true indirect calls over 707 sites; **582 sites (82 %) took exactly ONE target**; 60 pairs / 1 013 045 calls hit a target that has a row |

## Do first — one control run, and believe it before anything else

```powershell
pwsh -NoProfile -File logs_ap\perf\cadence_run.ps1 -Tag base_next20 -Frames 900
```

Take `logs_ap/HOST.lock` (`track-b-<what> <utc>`), delete it after, **one `tls_runner` at a time**
(`Get-Process` before every gate). Frame 300 CPU must be **low teens ms**, Gfx **high teens**. **A loaded host
fakes EVERYTHING**: the accepted state read handover 1 680 / luma 38.20, then — with `fifa15` running — 720 /
780 / 660 with a WHITE frame (luma 194.89) on all three attempts. If Gfx ~50 ms or handover 720, stop.

## Next work, in order

**1. ONE FRAME: 2 022.** Nothing in this project is better localised. In this order:

* Apply `docs/apdm_tools/apdm_fifo_hash_gxpipe.patch` (`git apply`), rebuild, and **extend it with a byte
  DUMP**: for an armed frame (`TLS_FIFO_DUMP=<frame>,<path>`) append the consumed bytes to a file from
  `gx_pipeline_feed_bytes`. **`TLS_GX_CAPTURE` cannot do this** — it hooks only `feed_byte`, which the
  display-list path bypasses (its file was empty; that is why this is specified).
* Run both states with the window **2 018…2 025**:
  `native_check.ps1 -Frames 2075 -Tag <t> -ExtraEnv "TLS_FIFO_HASH=2018,2025;TLS_FIFO_DUMP=2022,<path>"`.
  State A = the manifest as it stands; state B = the three rows installed (below). Two ~2-minute runs.
* Diff the dumps: the first command present in A and absent in B (or its differing payload), then read the
  guest pc that emitted it — `gx_pipeline_set_debug_pc` already records `cpu->pc`/`cpu->lr` per batch, so a
  one-line print in the FIFO hook names the emitter. That pc decides the mechanism:
  * **the row skips a draw** the per-call comparison cannot see (a count/flag the guest sets and then reads
    inside its own draw loop), or
  * **the display-list size/pointer** was reproduced in memory but interpreted differently at that point (a
    parser-state difference where the row's body hands over to a callee).

**2. Then certify or hold the batch.** Re-emit all 38 functions (`python tools/port_emit_batch.py --write --fns
(Get-Content build/fns_apdm.txt)`) — the `lfs`→ps1 fix changes every body with an `lfs` — then the standard
sequence: `--check-rows` → `port_native.py` → `gen_repl_gate.py` → `recomp_harness.py build-runner` →
`native_check.ps1 -Frames 900` → `invariant.ps1` with
`TLS_NATIVE_CHARGE=1;TLS_NATIVE_CHECK=1;TLS_NATIVE_SELFTEST=1;TLS_NATIVE_LEDGER=1` → `port_prune_rows.py` →
`port_reconcile_rows.py` → `port_row_evidence.py`. **If the references move, hold it again — with the frame and
the command named, which is what task 1 buys.**

**3. Land the two table fixes** (`addic` CA; `lfs`→ps1), each with its own gate and binary hash.

**4. The 582 one-target indirect sites** (AP-DB §6) — `TLS_LEDGER_PCS`/`TLS_PIECE_PCS` are **4 096** now; read
`TLS_NATIVE_INDIRECT=<table>` + `tools/indirect_scan.py`/`indirect_report.py`; skip
`atn_Task_executeChildren`'s 70-target site.

**5. Phase 1's link target** — `python tools/port_build.py --endian-scan`: 288 of 990 units pun guest memory.

## Reinstalling / toggling the batch (scripts in `docs/apdm_tools/`; copy to `build/` first)

```powershell
python build/normalise_manifest.py                          # comment the 6 must-stay-off rows, dedupe, canonical copy
python build/toggle_pcs.py 8009D5A8,8009D62C,8009D8C0       # install exactly the three held rows
python build/toggle_batch.py --keep 80074EC8,8009D58C,...    # bisect by function
python build/bisect_step.py <tag>                           # rebuild + gate in one command
python build/newly_expressible.py --fns                     # regenerate build/fns_apdm.txt (37 functions)
```

**A pc that already has a hand-written hook in `recomp/replacements.c` cannot also have a row** (the manifest's
cases are `#include`d into the same `switch (address)`; `gen_repl_gate.py` asserts uniqueness). `0x80091684`,
`0x8008D6C0`, `0x800A0A68` are such pcs — `port_emit_batch.py` skips them and says so.

## Traps (all measured)

* **A GATE IS ONLY A GATE ON A QUIET HOST.** Same accepted state, same hour: 1 680 / 38.20 quiet vs 720–780 /
  194.89 loaded (a white frame). Two experiments had to be **invalidated** for it (§12) — do not repeat them.
* **THE GX FIFO IS THE GUEST'S OUTPUT AND ONLY `gx_pipeline_feed_byte`/`feed_bytes` SEE ALL OF IT.** The MMIO
  handler sees nothing (a handler-level hash measured ZERO bytes for 2 400–2 900); `TLS_GX_CAPTURE` sees nothing
  either. Hash/dump there.
* **A `pc` ROW WAS CHECKED ON pc/lr/stores ONLY** until AP-DM added the register file. `r0` is excluded (the
  oracle's sentinel leaks into it through every `mflr`); `ps1`, `gqr`, `msr`, `hid2`, `sr` and the reservation
  are compared only with `TLS_NATIVE_REGS=1` — and **the accepted state disagrees with itself** under it, so it
  is a discovery instrument, not a gate criterion, until those 290 270 are triaged.
* **A DRAW-COUNT DIFFERENCE PER 500 FRAMES IS A PRESENT-BAND ARTEFACT** — those counters are per *presents*, so
  a state that presents at a different cadence shifts which guest frame lands in a band. Compare **guest
  frames**, not bands (this cost a round).
* **`emit_cross_chunk_call`** (the inline callee path) applies only when the callee's chunk is known AND the
  continuation is local; where it applies the original runs the callee INSIDE its one block. Read the chunk's
  own `label_<site>:` text before assuming either shape.
* **THE PRE-CALL SUSPEND TEST AT AN IN-CHUNK CALL IS CONDITIONAL ON THE CALLEE'S ADDRESS** (AP-DL §3): only a
  BACKWARD callee gets `if (downcount <= -BUDGET) { pc = callee; return; }`. **The RETURN is a hand-over at every
  site** through `return_dispatch_<chunk>`, charged **ZERO** (AP-DL §4–5).
* **A YIELDING ROW IS EXACTLY ONE DISPATCH** (`one_dispatch`, AP-DL §6); `tls_native_guest_call_yield` keeps the
  callee's `lr` when the callee suspends.
* **AN IN-CHUNK CALL WHOSE CALLEE CANNOT RETURN IS AN EDGE** (`never_returns()`): the region follows it and a
  piece containing one is a REGION even without a branch.
* **A RE-EMIT DOES NOT REWRITE A ROW THE MANIFEST ALREADY HAS** — and AP-DM turns piece SHAPES into regions, so
  `reset_batch_rows.py` (remove, then re-append) is mandatory for a re-shaped batch.
* **A REVERTED BATCH IS PROVEN BY THE BINARY HASH**, not a re-gate: `F3059AFF` (AP-DL), `23E1022F`,
  **`2E6F9AE6`** (current). An orphan body left in `port/native/` is still compiled — object count is the tell.
* **A REGION WITH A BACK EDGE MUST HAND THE HEAD OVER AND PAY THE CHUNK'S OWN CYCLE COSTS** (AP-DI §2); `DC`
  lines come from the chunk text — never guess a cost. **A REGION BODY MUST ENTER AT ITS OWN PC**
  (`goto label_<pc>`): 2 948 414 wrong pcs without it.
* **`stwux`/`stwu`/`lwzu` UPDATE rA**; only the store comparison and `MISMATCH-DC` saw that corruption.
* **A RECORD FORM SETS CR0** (AP-DH §3a); `ret:<off>` is ENTRY-RELATIVE and an entry piece needs no sentinel.
* **THE FIFO IS NOT JOURNALABLE** (AP-DG §4b); **AN UNARMED CHECK REPORTS CLEAN** (AP-DG §5).
* **DO NOT RE-DERIVE A SEMANTIC THE CORE IMPLEMENTS**: `psq_l/psq_st`, the float ops, `ppc_fcmp`, GQR, and the
  loop/suspension threshold → `tls_oracle_chain_threshold()`.
* **THE `-is` IMMEDIATES ARE HIGH-HALF**; a byte access must be `mem_read8`/`mem_write8`.
* Sandbox: generated files under `recomp/` can become unwritable; `Move-Item` to `build/` where `Remove-Item`
  fails. A failure names its pc in `[NativeCheck]` (`MISMATCH*`, `NON-RAM-STORE`, `INLINE-LEFT-CHUNK`, …).
* Carried: `--blocks 0` means UNLIMITED; the gate's handover must be **1 680** on an idle host; if `git status`
  shows files you did not edit, stop.

## Definition of done for the session

One of: **the AP-DM batch gate-accepted** (the 578 rows, or the three-row case certified and the batch
re-emitted and gated), **the frame-2 022 divergence explained** (a named mechanism, with the command and the
emitting pc in the handover), the 582 one-target indirect sites, or one of the four `HOLD.txt` pcs explained and
accepted — **plus, for any batch**: gate-accepted with `--check-rows` clean, one gate PASS under
`TLS_NATIVE_CHARGE=1;TLS_NATIVE_CHECK=1;TLS_NATIVE_SELFTEST=1;TLS_NATIVE_LEDGER=1`, zero `[NativeCheck]` of
every kind, `[NativeMem] … 0 differing byte(s)` and 0 non-RAM calls, the references unchanged (handover
**1 680**, popup `A81F3E35…`, content `54CB46BD…`, save **1 348 992 / 29 344 B**), a binary hash in
`logs_ap/exe_batch<N>.sha256`, `port_reconcile_rows.py` clean, `port_row_evidence.py` reporting **no
undispatched rows** — **and a control run first**, because a loaded host fakes every one of those numbers. If a
batch is withdrawn instead, prove it with the binary hash; if a mechanism is built but the gate's content never
reaches it, say so with the counter that proves it (`[NativeCont]`, `[NativeInline]`, `[FifoHash]`).
