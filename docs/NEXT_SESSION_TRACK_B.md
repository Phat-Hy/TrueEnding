# TRACK B — NEXT SESSION (paste as the first message of the session)

You are **Track B** (native PC port: static recompilation + GX/aurora runtime) for *Project The
Maybe(Not) Last Story*. Workspace: `G:\Program\Project The Maybe(Not) Last Story`, branch
`track-b`. Track A (byte-matching decompilation) is a separate agent in `G:\Program\tls-track-a` on
branch `track-a` — read `docs/TRACK_A_AGENT.md` for the split and the host lock.

Read first, in this order: `AGENTS.md` §1 and §4, `DEEPSEEK_HARNESS_HANDOVER.md` §5c.46 **AP-CE**
(the last session — read §1-§5 before touching the copy path; they overturn §9.7), then
`.agents/skills/recomp-debugging.md`.

## State you inherit (verify, do not trust)

| | |
|---|---|
| runner | `F189FBB7…` (copy-split + sub-rect readback + corrected per-frame print + `TLS_GXCOPY_LR`), gated PASS attempt 1 in `logs_ap/gate_apce_units.log` |
| DLL | `D3F7E31D…` (draw-shape counter + **strip-stitch merge, default on**; `TLS_AURORA_MERGE=0` reverts), gated in `logs_ap/gate_merge_default.log` |
| cave frame (guest 1 890-2 190) | **52.7-65.1 ms (15.4-19.0 fps)** across six runs of two binaries — quote pairs, never a single number |
| title (frame 180) | 60.0 fps, CPU 10.2-10.4 ms; frame 300 CPU **8.6-11.1 ms** (the band) |
| copy term (cave) | **7-15.6 ms/frame = acq 5.5-14.0 + conv 1.4-1.6**, of which `Map` is 4.2-10.6 and the copy submit 0.01 |
| branch | `track-b`, working tree clean at this commit |

**The units trap that cost two sessions.** `[FrameSplit]`'s copy figures are now **per frame**. In
older logs the milliseconds were divided by 30 but the call count was not, so "255 calls" is
**8.5 per frame**, and the quoted `us/call` is 30x too small. Anything read from a pre-AP-CE log
must be divided/multiplied accordingly.

## Do first — one control run, because the band is what makes numbers comparable

```
pwsh -NoProfile -File logs_ap\perf\cadence_run.ps1 -Tag base_next -Frames 900
```

Expect **frame 300 CPU ~8-11 ms**. If it is tens of milliseconds, something reintroduced a
per-frame host call: rerun with `-ExtraEnv "TLS_FRAME_SPLIT=1"` and read
`blocks / drain / steps / alarms / input / EFB copies`. That instrument is how the WinMM
`joyGetPosEx` bug (20.9 ms per call, ~5 calls per frame) was found — do not delete it.

## Next work, in order

1. **Deferred copy servicing — the last renderer lever with real money in it (~12 ms).** AP-CE §5
   has the design and the evidence: the copy's 14.5 ms is the CPU blocking on the layer's GPU
   progress (`Map`), not bytes (copy submit 0.01 ms) and not the swizzle (1.4-1.6 ms). Submit each
   copy into the staging texture / an atlas, record a **pending** entry, and `Map` + convert only
   when the destination is next **bound as a texture** (or at frame end). Picture-neutral iff the
   flush precedes any guest read: AP-BA establishes no guest code reads these destinations as raw
   memory, and they are only sampled as textures, so the hook is one nameable site in the texture
   path. Ceiling: §9.4's skip-copies floor, **26.06 fps**; expect ~40 fps-frame arithmetic, not 60.
   Gate everything: the references must not move (`A81F3E35…` / `54CB46BD…`, handover 1 680).
2. **A caller-aware sampler.** `TLS_PC_HIST` measures **callees** (top PCs are `PSMTXConcat`,
   `_savegpr_27`, `PSVECMag`), so it cannot name the hot game code. Sample the guest stack
   (`ctx->gpr[1]` + LR chain) and rank **callers**. `TLS_GXCOPY_LR` (shipped) is the narrow version
   of this for the copy issuers only — the cave's copies come from ~22 direct call sites, dominated
   by **0x800A9E24** and **0x800C056C** (handover §5c.46 AP-CD §10) — so the general sampler should
   reuse its shape.
3. **The present path** (after 1): the layer submits a picture aurora overwrites.
   `TLS_AURORA_SKIP_LAYER` saves ~7 ms of present but raises guest CPU 2-5 ms, so the fix is
   structural, and AP-CE §2 is the measurement that explains why: the layer's draws are also what
   the copies wait for. `TLS_AURORA_GPU_BLIT=1` is ~4 ms but ±1 LSB — it needs a deliberate gate
   re-record, not a default flip.

## Traps (all measured)

* **The copy figures are per frame** (see the units trap above). "255 calls" = 8.5.
* **Cave totals are not comparable across sessions or even adjacent runs of the same binary**
  (52.90 and 62.80 ms measured on one binary). Quote interleaved pairs.
* The destination conversion is **1.4-1.6 ms**; the loop refactor that produced it is a cleanup,
  not the win. Do not re-optimize it expecting milliseconds.
* The sub-rect readback is **neutral** (means 59.59 vs 58.98 ms) — keep it, but do not count it.
* `TLS_AURORA_SKIP_COPIES=1` gives 26 fps and **destroys the picture** (content luma 0, popup text
  gone): the copies are load-bearing. Diagnostic only.
* A per-row `memcpy` out of the mapped staging is **worse** (13 → 17-22 ms). The merge is
  byte-identical on 14 frames; parity is on the **merged** vertex count.
* One `tls_runner.exe` at a time, host idle; the gate's handover must be **1 680**. Take
  `logs_ap/HOST.lock` before a run. **A second agent has been seen working in this checkout** —
  if `git status` shows files you did not edit, or a `tls_runner` is running that you did not
  start, stop and coordinate before measuring.

## Definition of done for the session

The cave at **≤ 33 ms (30 fps)** or a written, measured statement of what still blocks it. Today
that statement is: copies ~14 (of which ~8 is the GPU's draw progress, ~2.6 the per-readback sync,
~1.5 conversion), present ~19-21, guest ~16-38 — the copy sync is the largest single term that is
not the recompiler.
