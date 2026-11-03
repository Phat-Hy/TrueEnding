# TRACK B — NEXT SESSION (paste as the first message of the session)

You are **Track B** (native PC port: static recompilation + GX/aurora runtime) for *Project The
Maybe(Not) Last Story*. Workspace: `G:\Program\Project The Maybe(Not) Last Story`, branch
`track-b`. Track A (byte-matching decompilation) is a separate agent in `G:\Program\tls-track-a` on
branch `track-a` — read `docs/TRACK_A_AGENT.md` for the split and the host lock.

Read first, in this order: `AGENTS.md` §1 and §4, `DEEPSEEK_HARNESS_HANDOVER.md` §5c.46 **AP-CD
§4-§9** (they are the last session and they are current), `.agents/skills/recomp-debugging.md`.

## State you inherit (verify, do not trust)

| | |
|---|---|
| runner | `33019A27…` (joystick fix + `TLS_FRAME_SPLIT` + EFB copy instrument), gated PASS in `logs_ap/gate_snapcache.log` |
| DLL | `D3F7E31D…` (draw-shape counter + **strip-stitch merge, default on**; `TLS_AURORA_MERGE=0` reverts), gated PASS in `logs_ap/gate_merge_default.log` |
| cave frame (guest 1 890-2 190) | **47.50 ms = 21.05 fps** (CPU 21.5, present 25.3) |
| title (frame 180) | 60.0 fps, CPU 10.3-10.8 ms |
| cave split | EFB copies **13.0-14.5 ms in ~255 calls**, present ~21 ms, guest code ~15 ms |
| branch | `track-b`, 62+ commits ahead of `origin/track-b`; working tree clean at `443d335a` |

## Do first — one control run, because the band is what makes numbers comparable

```
pwsh -NoProfile -File logs_ap\perf\cadence_run.ps1 -Tag base_next -Frames 900
```

Expect **frame 300 CPU ~8-10 ms** (the last session's joystick-poll fix). If it is tens of
milliseconds, something reintroduced a per-frame host call: rerun with
`-ExtraEnv "TLS_FRAME_SPLIT=1"` and read `blocks / drain / steps / alarms / input / EFB copies`.
That instrument is how the WinMM `joyGetPosEx` bug (20.9 ms per call, ~5 calls per frame) was found -
do not delete it.

## Next work, in order

1. **The copy-conversion loop (~6-8 ms).** The remaining 13-14.5 ms is the scalar per-pixel swizzle
   at ~10 ns/px (`recomp/gfx_d3d11.c`, the `for (gy…)` loop in `d3d11_efb_copy_to_guest_impl`):
   a float→int + clamp for `px`, a four-way format branch and tile arithmetic **per pixel**.
   Unswitch it into per-format loops (RGBA8 tiled is the common case), precompute an x-index table
   per copy (`dst_w` entries), and keep the output **byte-identical** — the gate is the test.
2. **A caller-aware sampler.** `TLS_PC_HIST` measures **callees** (the top PCs are `PSMTXConcat`,
   `_savegpr_27`, `PSVECMag`), so it cannot name the game code that is hot. Sample the guest stack
   (`ctx->gpr[1]` + LR chain, the guest ABI has frame records) and rank **callers**; then hand the
   top callers to the Track A agent as decomposition targets.
3. **The present path** (only after 1): the layer submits 13-21 ms of a picture aurora's blit then
   overwrites. `TLS_AURORA_SKIP_LAYER` saves ~7 ms of present but raises guest CPU by 2-5 ms
   (the draw phase services copies), so the fix is structural: parse + service copies **without**
   the submit. `TLS_AURORA_GPU_BLIT=1` is worth ~4 ms but moves the picture by ±1 LSB — it needs a
   deliberate gate re-record, not a default flip.

## Traps from the last session (all measured)

* `TLS_AURORA_SKIP_COPIES=1` gives 26 fps and **destroys the picture** (content luma 0, popup text
  gone): the copies are load-bearing. Diagnostic only.
* A per-row `memcpy` out of the mapped staging is **worse** (13 → 17-22 ms): the staging is already
  cached.
* The merge is byte-identical on 14 frames (12 field + 2 gate frames × 2 runs) — do not "improve" it
  without a gate; the parity rule is on the **merged** vertex count.
* One `tls_runner.exe` at a time, host idle; the gate's handover must be **1 680**. Take
  `logs_ap/HOST.lock` before a run if the Track A agent is active (it builds MWCC units).
* Absolute timings are only comparable within one band; quote interleaved pairs otherwise.

## Definition of done for the session

The cave at **≤ 33 ms (30 fps)** or a written, measured statement of what still blocks it (today:
copies ~13, present ~21, guest ~15 — the renderer half is closer than the recompiler half).
