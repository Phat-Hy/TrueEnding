# PROBE WORKFLOW — checkpoints, one-run matrices, compact readout

(2026-12-29, session 60. Read this before designing a probe; the numbers it refers to are in
DEEPSEEK_HARNESS_HANDOVER.md §27cn 114-115.)

The cost of a probe used to be dominated by two things: **every port run replayed the 24 500-frame
story prefix** (~15-17 min) and **every result was read out of a 3-5 MB log and written into four
big documents**. This file is the standing fix.

## 1. Checkpoint resume — `TLS_SNAPSHOT_SAVE` / `TLS_SNAPSHOT_LOAD`

**Session 61 (2026-12-29) — READ THIS BEFORE USING A CHECKPOINT.** Version 1 (runner `0D077901…`,
session 60) saved only guest state and **broke at f28354** on the first new resource load after the
resume: the host-backed DVD layer assigns every asset a synthetic id at first lookup and the guest
keeps that id, so a v1 resume had an **empty host asset table** (`[TLS DVD] read FAIL id=2
off=6146624 len=49472 dst=9226B120`), the 6 `CXDecompressFast` calls at f28354 (Event-414 material
preload) were skipped, and the story tore down (`Seq: (none)`, `Tasks: 0`, gvar 1000 15→0x77777777
via memcpy at f28406). The v1 validation had only reached f25 999, before that load.
**Version 2** (runner `5E9908C5…`, gate PASS attempt 1, `logs_ap/gate_s61b_hostsnap.log`) also saves
the host-side state the guest depends on: the 50-entry asset id table (path/size/order) and the
deferred DVD / IOS-IPC / message-queue rings (20 476 bytes; header `host_size`). Old v1 snapshots are
rejected loudly (`bad magic/version ... expected .../2`). **Validated through phase 16:** full run
`s61full` vs resume `s61val` from `snap_phase14_f24500_v2.bin` to f33 001 → all 24 dumps (player,
world, TeamAI array at 8 frames 28300…33000) **byte-identical** and the same watch transitions
(phase 15 f28328, phase 16 f28628, Event 414 f28633-f29148, A release f32101, local[0x66] drops).
`TLS_SNAPSHOT_SAVE` now accepts several `<frame>:<path>` entries separated by `;` (one full run can
save e.g. f24500 + f32100 + f32110). Current checkpoints (local, git-ignored):
`logs_ap/keep/snap_phase14_f24500_v2.bin`, `snap_phase16_f32100_v2.bin`, `snap_phase16_f32110_v2.bin`.

New runner `0D077901…` (session 60): a guest checkpoint at a frame boundary.

- **Save:** `TLS_SNAPSHOT_SAVE=<frame>:<path>` (probe.ps1: `-SaveSnapshot <frame>` writes
  `logs_ap/keep/snap_<Name>_f<frame>.bin`). The save happens at the **top of `<frame>`** (state
  left by `<frame>-1`, before that frame's GX begin/pokes/VBlank). Content: CPUState (GPRs/FPRs/PS1,
  PC/LR/CTR/CR/XER/FPS/FPSCR/MSR, timebase, TLB/cache/exception words), the 64 KB locked cache,
  MEM1 (64 MB) and MEM2 (64 MB) — ~128 MB, about a second.
- **Load:** `TLS_SNAPSHOT_LOAD=<path>` (probe.ps1: `-LoadSnapshot <path>`). The runner resumes the
  frame loop at the saved frame; boot/title/prefix are skipped. `--frames` stays the **absolute end
  frame**, so a checkpoint at 24 500 with `--frames 26 000` runs 1 500 frames.
- **The phase-14 checkpoint:** `logs_ap/keep/snap_phase14_f24500.bin`, saved from the natural
  session-60 route at f24 500 (phase 14, after the +0x560=0x1B set f24 410 and the container-0x1B
  finish f24 440, before the f24 901 A release and the f24 970 nav).
- **Validated (2026-12-29, v2):** full run `s61full` vs resume `s61val` from
  `snap_phase14_f24500_v2.bin` to f33 001 agrees on all 24 dumps (player/world/TeamAI array at
  f28300, 28600, 29100, 30000, 31500, 32100, 32200, 33000: **byte-identical SHA-256**) and on the
  same watch transitions (phase 15 f28328, phase 16 f28628, Event 414 f28633-f29148, A release
  f32101, local[0x66] 88/77/66/55/44/33). The v1 pair f24 500→f25 999 had agreed too, which is why
  the v1 asset-table gap went unnoticed until f28354. **Limitation that remains:** full-vs-resume
  `TLS_MEM_TRACE` at f2 000 has identical TB registers but 13 differing 64 KB chunks (host-written
  MEM1/MEM2 shadows: GX, aurora, audio, low memory) — see §27cn 115 — so guest-state/story only,
  no picture/timing.
- **Frame convention:** `--frames N` executes frames 0..N-1; a dump/watch/MEM_TRACE at frame N
  needs `-Frames N+1` (probe.ps1 warns when a dump/save frame is >= `-Frames`).
- **Inputs after the checkpoint are yours:** the input script, `TLS_POKE`, `TLS_NAV`,
  `TLS_WATCH_*`, `TLS_DUMP_AT_PC`, `TLS_MEM_DUMP_BIN` are frame-driven; the frames before the
  checkpoint are simply skipped. Pass only the post-checkpoint inputs (e.g. `-InputScript
  '24901-24961:A,32101-32161:A'`).
- **What is NOT restored:** the host GX pipeline's register shadow, aurora/D3D render targets and
  the audio player. The guest's own GX state lives in guest memory/MMIO and IS restored. V2 also
  restores the host asset table and the deferred DVD/IPC/MQ completion rings; **v1 restored
  neither** (that is the f28354 break above). Therefore a resumed run is valid for **guest-state and
  story measurements**, and **not** for picture or timing claims. A snapshot taken while a host-side
  async stream is in flight is not guaranteed; the default DVD path is synchronous.
- **Build change invalidates old snapshots:** the header checks `sizeof(CPUState)`, MEM1/MEM2 and the
  locked-cache size; a mismatch fails loudly.
- **Gate-scrubbed:** both variables are in `invariant.ps1` and `shot_arm.ps1`'s scrub lists. Never
  inherit them into a gate or measurement; never leave them in the shell.

## 2. One run, many questions (probe matrix)

Use the limits together instead of one hypothesis per 17-minute run:

- 4 watch addresses (`TLS_WATCH_ADDR`); 4 dump ranges × 8 frames (`TLS_MEM_DUMP_BIN`);
  `TLS_DUMP_AT_PC` with several PCs (registers + caller LR); multi-window input scripts;
  `TLS_NAV` waypoints; `TLS_POKE` up to 4 entries.
- Put controls in the same run: a known-negative window, a second A window, both a `TLS_WATCH` and
  a `DumpAtPc` of the same event. A null result is evidence when a positive control in the same
  run passes.
- The example to copy: session 60's `_probe_s60e.ps1` (caller chain from one run), `s60b` (A +
  camera/direction sweep), `s60g` (A before/after the prompt in one run).

## 3. Tools

- **`tools/probe.ps1`** — the reusable launcher. It scrubs `TLS_*`, pins the affinity, handles the
  handover-1680 validity loop (full runs; skipped for `-LoadSnapshot`), copies dumps to
  `logs_ap/keep/<Name>/`, restores the canonical SaveData (`112B189E…`) and prints the compact
  summary. Standard presets: `-PrefixPreset boot20` and `-PrefixPreset phase14`; the phase-14
  preset also defaults the phase-7 poke (`81169244:7:4700`) and the session-60 nav (entry 13 →
  entry 14 from f24 970) unless you override `-Poke`/`-Nav`.
  ```
  # one-time: full run that saves several checkpoints in ONE run (v2, host state included)
  pwsh tools/probe.ps1 -Name s61full -Frames 33001 -PrefixPreset phase14 `
       -InputScript '<full prefix>,32101-32161:A' `
       -SaveSnapshot '24500:logs_ap/keep/snap_phase14_f24500_v2.bin;32110:logs_ap/keep/snap_phase16_f32110_v2.bin'
  # resume at f24500 with the post-checkpoint inputs only
  pwsh tools/probe.ps1 -Name s61a -Frames 26000 `
       -LoadSnapshot logs_ap/keep/snap_phase14_f24500_v2.bin `
       -InputScript '24500-24961:LUP,24901-24961:A,32101-32161:A' `
       -Nav '374.91,-414.46,24970,6' -NavWaypoints '374.91,-414.46,6;296.21,-572.39,6' -NavProgress `
       -Watch '81169244,8159E980,8159E97C,8159F6C4' -WatchFrom 24500 -WatchTo 33000 `
       -Dump '8159E420,0x1500;8116C000,0x700;8183C170,0x5E14;8166D000,0x10000' `
       -DumpFrames '28300:28600:29100:30000:31500:32100:32200:33000'
  ```
  NOTE: a window that the full run held from before the checkpoint (e.g. `9450-24961:LUP`) must be
  re-declared from the checkpoint frame in the resumed run (`24500-24961:LUP`), or the trajectory
  diverges (measured: phase 15 at f26466 instead of f28328). Also `TLS_NAV`'s internal state is
  host-side and not saved, so its sign/waypoint state restarts; avoid relying on its sweep state.
  `TLS_MEM_DUMP_BIN` is capped at 64 KB per range (a 0x1C200 range is rejected silently).
- **`tools/probe_summary.py <log>`** — the only readout: snapshot lines, WATCH transitions,
  DumpAtPc hits (capped at 40), last 8 NAV samples, markers, the last frame line, and SHA-256 of
  the dumps. **Never paste or read the raw 3-5 MB log**; use this or `Select-String` on a specific
  pattern.
- **`tools/snap_mem.py <snap> u32|read ...`** (new, session 61) — offline reads of a snapshot's
  MEM1/MEM2, no runner launch: world locals, TeamAI, containers, object fields all decode from the
  128 MB memory image.
- **`tools/teamai_read.py <snap> [--items]`** (new, session 61) — the TeamAIManager roster:
  ctl/key/id/total/alive%; for key-2 entries the percentage is the value op 0x23 w4=1 returns
  ((item+0x38 & 0x05)==0), and `--items` prints each EnemyTask's flags/mode/state/action/position.
- **Snapshot CPUState endianness (session 62):** the runner writes the host `CPUState` struct raw,
  so its registers are **little-endian** in the snapshot (`gpr[13]` at file offset 32+13*4, read with
  `struct.unpack_from('<I')`), while guest MEM1/MEM2 are big-endian. The snapshot's `mem1`/`mem2`
  scan must use `Snap.read(0x80000000, ram_size)`/`Snap.d` (there is no `mem1` attribute).
- **`-ExtraEnv` arrays (session 62):** PowerShell unrolls an array across the `pwsh tools/probe.ps1`
  process boundary, and the extra element is bound to the next positional parameter (`PrefixPreset`
  ValidateSet error). Build the array and invoke the script **in-process**:
  `$e=@('TLS_ACTION_PROBE=1','TLS_ACTION_TRACE=32200-32400'); & tools/probe.ps1 -Name s62j ... -ExtraEnv $e`.
  `TLS_ACTION_PROBE=1` + `TLS_ACTION_TRACE=<from>-<to>` logs every `0x800A555C` call in the window;
  in a 200-frame field state it queries logical actions 4/6/9/14/15/17 only (all bit 0) — the
  held-action aim (action 10/11) is not queried by those gates, so a negative trace does not prove
  the button wrong.
- **Position teleports into live enemies (session 62):** `TLS_POKE` x/z into an active enemy
  (e.g. 549.5/-717.6 at f32120) can **wedge the guest** in a list loop at `fn_801FEF40+0x114` /
  `0x801F0544` (frame-end PC stuck, 321 000 blks/frame at 60 fps, 0.94 ms Gfx, all dumps identical
  from f32300). A legitimate `TLS_NAV` walk into the same fight does not hang. Use walking (or
  non-colliding pokes) for combat-context tests, and treat a frozen dump series + tiny Gfx as a
  guest wedge, not a scene.
- **State-poke persistence (session 62 continuation):** a **one-frame** `+0x560=0x16` poke at
  f24500 **persists** (f25000 still 0x16) because the free-walk field does not rewrite +0x560. That
  single diagnostic write changed the downstream Event-414 hide state from fixed E5/t3 to the
  console's C5↔E5 / t2↔t3 cycle (`fn_80141674+0xC0`, ~250-300 frames). A run with `TLS_POKE` is
  **causal evidence, never a measurement**; the poke is in the gate's scrub list. A new pre-prompt
  checkpoint is `logs_ap/keep/snap_phase16_f31500_v2.bin`.
- Dump decoding stays a small one-off Python script using the known field offsets (player +0x614/
  +0x618/+0x61C/+0x620, +0x38 flags, +0x48 mode, +0x55C state, +0x560 action, +0x12A4 cover bits,
  +0xF80 action object; world local vars at +0x50E4+4*i, gvar 1000 at +0x10E4+4*1000; slot table
  at 0x81841FB0, 140 entries × 12 bytes, id != 0xFFFFFFFF).

## 4. Token-light documentation rule

- **One canonical record:** the detailed numbers go only in
  `DEEPSEEK_HARNESS_HANDOVER.md` §27cn N (and, for tooling, this file).
- **Headline + pointer elsewhere:** the AGENTS.md §0 session row, the `docs/ROADMAP.md` change-log
  row and `NEXT_SESSION_PROMPT.md` carry 2-4 lines with the decisive numbers and "§27cn N"; they do
  not repeat the full account.
- **NEXT_SESSION_PROMPT.md stays short** (a delta: state, what changed, next in order, rules, and
  the § pointers). The next session reads the dossier sections it needs, not the 2.9 MB handover.
- **Read large docs by offset/grep**, never whole: the handover is ~2.9 MB, ROADMAP ~435 KB. Use
  `Select-String`/`grep` for the section, then `read` at the offset.
- **Probe output:** run `probe_summary.py`; write the decisive numbers directly into the dossier
  section; do not dump raw frames or full dumps into the conversation.

## 5. Static-first

Decode scripts/containers/entries/opcodes offline before running: `tools/dol_static.py`
(disassembly, xrefs), the scenario pool/entry-table readers (see §27cn 114.5c, where the
phase-17 trigger was decoded entirely offline), and the existing dumps. Form an exact hypothesis
and the frame at which it predicts a change; then design one matrix run to confirm/deny it.

The console remains the cheap oracle for "what does the game do next" (savestates at the
milestones), but its wall-clock seconds vary with the host, so compare **states/positions**, never
seconds.
