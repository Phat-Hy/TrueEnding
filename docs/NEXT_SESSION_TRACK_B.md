# TRACK B — NEXT SESSION (paste as the first message of the session)

You are **Track B** (native PC port) for *Project The Maybe(Not) Last Story*. Workspace:
`G:\Program\Project The Maybe(Not) Last Story`, branch `track-b`. Track A (decompilation) is a
separate agent in `G:\Program\tls-track-a` on branch `track-a` — see `docs/TRACK_A_AGENT.md`.

**The destination changed on 2026-11-03: a native x86-64 build from decompiled C, not a faster
static-recompilation runtime.** Read `docs/NATIVE_PORT_PLAN.md` first, then
`DEEPSEEK_HARNESS_HANDOVER.md` §5c.46 **AP-CG** (the pivot + the coverage numbers) and **AP-CI**
(the migration vehicle and the wall it found), then `.agents/skills/recomp-debugging.md`.

## State you inherit (verify, do not trust)

| | |
|---|---|
| runner | `40BC85FD…` — copy split + sub-rect readback + `TLS_COVERAGE` + `TLS_GXCOPY_LR` + the native-replacement vehicle (empty manifest), gate PASS attempt 1 in `logs_ap/gate_native_off.log` |
| DLL | `D3F7E31D…` (merge default on), gated in `logs_ap/gate_merge_default.log` |
| cave frame | 52-65 ms (15-19 fps) — host-dependent, quote pairs |
| executed code | **3 664 functions / 1.98 MB**; the **99 % slice is 449 game functions / 449 776 B** |
| existing C | 2 481 definitions, but only **11 608 B of executed code (0.6 %)** — the hot path is MWCC asm |
| port skeleton | **990/990 asm-free units compile for x86-64** (`tools/port_build.py`), 8 documented exclusions |
| decompile queue | `docs/PORT_DECOMPILE_QUEUE.md` (regenerate with `tools/port_queue.py`) |

## Do first — one control run

```
pwsh -NoProfile -File logs_ap\perf\cadence_run.ps1 -Tag base_next -Frames 900
```

Expect **frame 300 CPU ~8-11 ms**. If it is tens of ms, a per-frame host call is back; rerun with
`-ExtraEnv "TLS_FRAME_SPLIT=1"` and read `blocks / drain / steps / alarms / input / EFB copies`.

## Next work, in order

1. **Finish the migration acceptance protocol — this is the blocker for all of Phase 3 (§AP-CI §4).**
   A migrated function removes blocks from a frame that the runner *truncates at a block budget*, so
   the guest's own progress shifts and the gate moves (frame 2100 identical, frame 2800 not).
   Implement `g_native_charged_blocks`: the generated check helper already counts the original's
   block count in its `guard`; add that to the frame's block total so the budget cuts at the same
   guest point, then a migration is accepted when the gate passes **with** `TLS_NATIVE_CHARGE=1`
   and `TLS_NATIVE_CHECK=1` reports zero mismatches. Performance is measured with charging off.
   Then re-enable the parked pilot row `0x800A05AC` (its C in `port/native/fn_800A05AC.c` matches
   the assembly and the dumped data) and prove the whole loop end to end.
2. **The differential oracle's fidelity** (§AP-CI §2): it disagreed with the native implementation
   on exactly one call and the data sided with the native one. Until that is understood the oracle
   is advisory. Check `dolrecomp_find_original`/chunk block boundaries for `0x800A05AC`, and
   whether any part of the recompiled path reads state outside the scratch `CPUState` (e.g.
   `host_set_active_cpu`).
3. **Phase 1 continues**: link the compiled units into a native target with `main` + SDK shims, and
   build the differential harness at function granularity for Track A. The platform headers, the
   byte-order layer and the split/build/queue tooling already exist.
4. **Only then** the runtime items AP-CE left behind (deferred copy servicing, ~12 ms) — they are
   deprioritised but still the fastest way to make the *oracle* pleasant to run while Phase 2
   grinds.

## Traps (all measured)

* **Migrating a function changes the guest's progress** — do not accept a migration because the
  game looks right; use the charge-blocks protocol above.
* The copy figures in `[FrameSplit]` are **per frame** now ("255 calls" in older logs = 8.5/frame).
* Cave totals are not comparable across sessions or adjacent runs (52.90 and 62.80 ms measured on
  one binary). Quote interleaved pairs.
* The destination conversion is 1.4-1.6 ms; the sub-rect readback is neutral; neither is worth
  re-optimising.
* `TLS_AURORA_SKIP_COPIES=1` destroys the picture (diagnostic only). One `tls_runner` at a time;
  the gate's handover must be **1 680**. **A second agent has been seen working in this checkout** —
  if `git status` shows files you did not edit or a `tls_runner` you did not start, stop and
  coordinate before measuring.

## Definition of done for the session

The protocol in item 1 landed and **one** function migrated and accepted end-to-end (gate
unchanged under charging, zero oracle mismatches), with the speed number recorded with charging
off. That is the first native function in the shipped game, and it is worth more than ten rows
migrated without a sound acceptance test.
