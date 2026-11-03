# TRACK B — NEXT SESSION (paste as the first message of the session)

> The previous message of this kind (the one this session was given) is in git at `2c0ef070`'s tree
> if you ever need it; its items 1 and 2 are DONE and its items 3-4 are now items 3-4 below, unchanged.

You are **Track B** (native PC port) for *Project The Maybe(Not) Last Story*. Workspace:
`G:\Program\Project The Maybe(Not) Last Story`, branch `track-b`. Track A (decompilation) is a
separate agent in `G:\Program\tls-track-a` on branch `track-a` — see `docs/TRACK_A_AGENT.md` for the
split and the host lock.

**The destination is a native x86-64 build from decompiled C**, not a faster static-recompilation
runtime. Read, in this order: `docs/NATIVE_PORT_PLAN.md` (the plan, the arithmetic, the phases),
`DEEPSEEK_HARNESS_HANDOVER.md` §5c.46 **AP-CJ** (what landed: the acceptance protocol, the oracle's
fidelity bug, the first accepted function), then **AP-CI** and **AP-CG** for the vehicle and the
coverage numbers, then `.agents/skills/recomp-debugging.md`.

## State you inherit (verify, do not trust)

| | |
|---|---|
| runner | **`E72CE7F6…`** — the migration acceptance protocol (block + decrementer charging, `TLS_NATIVE_CHARGE`), the clamped-decrementer oracle (`TLS_NATIVE_CHECK`), `TLS_NATIVE_TRACE` / `TLS_NATIVE_DIAG` |
| gate | **PASS attempt 1, twice, WITH charging**: handover **1 680**, popup `A81F3E35…`, content `54CB46BD…`, luma 89.89 / 38.20, save 1 348 992 / 29 344 B (`logs_ap/gate_native_accept.log`, `gate_native_charge2.log`) |
| natives | **1 function migrated and accepted**: `0x800A05AC` (`port/native/fn_800A05AC.c`) — 177 448 calls, 3 387 720 dispatches charged (19.091/call), **zero** `[NativeCheck]`, 2 calls in the slice-fresh regime |
| manifest | `port/native/manifest.tsv` has that one row; the protocol is documented in its header and in `tools/port_native.py` |
| DLL | `D3F7E31D…` (untouched this session; it lives at `G:/Program/aurora-spike/build2/libtls_aurora_live.dll`) |
| control band | frame 300 CPU **8.68-10.53 ms** across five runs this session; frame 180 10.07-11.85 ms |
| executed code | 3 664 functions / 1.98 MB; the 99 % slice is **449 game functions / 449 776 B** (`logs_ap/coverage.tsv`) |
| existing C | 2 481 definitions, only 11 608 B of executed code — the hot path is still MWCC asm |
| port skeleton | 990/990 asm-free units compile for x86-64 (`tools/port_build.py`), 8 documented exclusions |
| decompile queue | `docs/PORT_DECOMPILE_QUEUE.md` |

## Do first — one control run

```
pwsh -NoProfile -File logs_ap\perf\cadence_run.ps1 -Tag base_next2 -Frames 900
```

Expect **frame 300 CPU ~8-11 ms**. If it is tens of ms, a per-frame host call is back: rerun with
`-ExtraEnv "TLS_FRAME_SPLIT=1"` and read blocks / drain / steps / alarms / input / EFB copies.

Take `logs_ap/HOST.lock` before any run (`track-b-<what> <utc>`) and delete it after; one
`tls_runner` at a time. A 900-frame run reports `mode=STALL` spuriously — that field is only
meaningful at ≥ 2 100 frames, where `vtx2100 > 1000` means RENDER.

## Next work, in order

1. **THE CHARGE IS ONLY SOUND FOR PURE FUNCTIONS — that is the wall the accepted pilot did not
   hit, and it is the wall the *queue* will hit.** The oracle charges by *running the original*
   against the same guest RAM (`CPUState s = *ctx` shares the arena), so for any function that
   reads-modifies-writes memory the original runs twice: an incrementing store becomes two, and `r3`
   can agree while the guest's memory has moved twice. `0x800A05AC` is pure (`mem_read32` only),
   which is exactly why it could be the pilot and why it proves the *protocol*, not the *class*.
   Pick one mechanism, cheap first:
   (a) **journal the writes and roll them back** — `g_mem_write_journal` already exists for the
   store path and the oracle's writes go through `mem_write32`, so arming it around the oracle run
   can undo exactly them (also gives you the byte-for-byte write comparison for free);
   (b) mark the pages the oracle wrote (`tls_dirty_mark_page` already does this) and restore just
   those pages from a shadow;
   (c) a two-pass gate (row off, record per-dispatch block counts; row on, replay them) — sound, but
   keyed to the dispatch sequence.
   Also add the assertion the oracle still does **not** make: compare a defined guest region before
   and after the native call, so a migration is accepted on its *stores*, not only on `r3`. That is
   Phase 1's "function-granular differential harness" in its cheapest form, and doing it here is what
   makes item 3 affordable later.
2. **Functions that CALL guest functions** — the manifest's second rule ("leaves first") and most of
   the queue is not leaves. A native body needs a way to re-enter the dispatcher without recursing
   through `tls_run_blocks`, and the callee's blocks must be charged **once** (the chassis counts
   them normally; a nested call must not charge them twice). Design it against the existing
   `dolrecomp_call_depth` / cross-chunk call convention rather than inventing a second one.
3. **Phase 1's link target** (the plan's owed deliverable, still absent): link the 990 compiled units
   with `main` + SDK shims and reach a native boot frame. The platform headers, the byte-order layer
   and the split/build/queue tooling already exist.
4. **Only then** the runtime items AP-CE left behind (deferred copy servicing, ~12 ms). Still
   deprioritised — but note it is now the thing that makes an *acceptance run* pleasant: a charged
   3 520-frame gate attempt is ~5 min (290 s measured) against ~2.2 min uncharged, because the
   oracle runs the original once per native call.

## Traps (all measured)

* **Migrating a function shifts the guest's own progress — never accept one because the game looks
  right.** Accept = gate PASS with `-ExtraEnv "TLS_NATIVE_CHARGE=1;TLS_NATIVE_CHECK=1"` **and** zero
  `[NativeCheck]` lines. Check the count, not the absence of a crash:
  `(Select-String -Path logs_ap\gate_*.log.a1 -Pattern 'NativeCheck').Count` → 0.
* **The charge is data-dependent and LARGE — never assume 1 per call.** 19.091 dispatches/call for
  this 20-instruction leaf, because every recompiled back edge suspends a loop while the decrementer
  is exhausted (`DOLRECOMP_C_LOOP_CYCLE_BUDGET`, 256). For one function that is 6 % of the frame's
  321 000-block budget.
* **Charging blocks alone is not enough.** That same suspend rule makes `ctx->downcount` decide *how
  many dispatches a frame's loops cost*, so the original's cycle usage is charged too. Strip the
  cycle half and the gate moves again.
* **A charged run measures behaviour, not speed.** Performance is measured with charging **off** — and
  then the binaries no longer run the same content (measured: one pilot run reached `Seq: Game` 600
  frames early; `vtx2100` 261 681 / 261 681 / 233 178 / 91 569 across four runs). A fixed-frame CPU
  average therefore measures the scene, not the function. Use the block arithmetic from the charged
  run and say so.
* **`--blocks 0` means UNLIMITED and a frame then never terminates** (measured: 200 frames did not
  finish in 5 minutes, killed; AP-BV saw 2 021 000 blocks in frame 0 alone). There is no
  "untruncated frame" instrument in this runner — do not try to build one that way.
* **Any code that starts a recompiled chunk at an arbitrary entry must clamp `ctx->downcount`
  first** (`tls_oracle_downcount`). While the decrementer is fresh, `return_dispatch_<chunk>`
  continues at the return target *inside the chunk*, so a run started at a function entry chains
  into its caller and returns the caller's `r3`. That single mechanism is what made the oracle
  "advisory only" for a whole session; the clamped re-runs agreed with the native 3/3.
* Carried, still true: `[FrameSplit]` copy figures are **per frame**; cave totals are not comparable
  across runs or sessions (quote interleaved pairs); the destination conversion (1.4-1.6 ms) and the
  sub-rect readback are not worth re-optimising; `TLS_AURORA_SKIP_COPIES=1` destroys the picture;
  the gate's handover must be **1 680**; **a second agent has been seen in this checkout** — if
  `git status` shows files you did not edit or a `tls_runner` you did not start, stop and coordinate
  before measuring.

## Definition of done for the session

**One function that WRITES guest memory migrated and accepted end to end** — gate unchanged under
`TLS_NATIVE_CHARGE=1`, zero `[NativeCheck]`, and a before/after guest-memory comparison showing the
native body's stores match the original's — with the purity/aliasing rule then written into
`port/native/manifest.tsv` so the next migration cannot skip it. That is the class of function the
449-function queue is actually made of; the accepted pilot is the easy half, and the port cannot
grow past pure leaves until the charge is sound for stores.
