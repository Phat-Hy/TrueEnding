# PROBE WORKFLOW — checkpoints, one-run matrices, compact readout

(2026-12-29, session 60. Read this before designing a probe; the numbers it refers to are in
DEEPSEEK_HARNESS_HANDOVER.md §27cn 114-115.)

The cost of a probe used to be dominated by two things: **every port run replayed the 24 500-frame
story prefix** (~15-17 min) and **every result was read out of a 3-5 MB log and written into four
big documents**. This file is the standing fix.

## 1. Checkpoint resume — `TLS_SNAPSHOT_SAVE` / `TLS_SNAPSHOT_LOAD`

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
- **Validated (2026-12-29):** the full run and the resumed run f24 500→f25 999 agree on
  **1 500/1 500 `[TB]` frames** (tb/d/steps/gt/gk/blocks/pc/lr/st/en, 0 mismatches) and on the
  player/EventMgr/GES/slots dumps at f24 500 and f25 000 (**8/8 byte-identical**); the gate PASSes
  attempt 1 on the same runner. **Limitation:** full-vs-resume `TLS_MEM_TRACE` at f2 000 has
  identical TB registers but 13 differing 64 KB chunks (host-written MEM1/MEM2 shadows: GX,
  aurora, audio, low memory) — see §27cn 115. Hence guest-state/story only, no picture/timing.
- **Frame convention:** `--frames N` executes frames 0..N-1; a dump/watch/MEM_TRACE at frame N
  needs `-Frames N+1` (probe.ps1 warns when a dump/save frame is >= `-Frames`).
- **Inputs after the checkpoint are yours:** the input script, `TLS_POKE`, `TLS_NAV`,
  `TLS_WATCH_*`, `TLS_DUMP_AT_PC`, `TLS_MEM_DUMP_BIN` are frame-driven; the frames before the
  checkpoint are simply skipped. Pass only the post-checkpoint inputs (e.g. `-InputScript
  '24901-24961:A,32101-32161:A'`).
- **What is NOT restored:** the host GX pipeline's register shadow, aurora/D3D render targets and
  the audio player. The guest's own GX state lives in guest memory/MMIO and IS restored. Therefore a
  resumed run is valid for **guest-state and story measurements**, and **not** for picture or
  timing claims. A snapshot taken while a host-side async stream is in flight is not guaranteed;
  the default DVD path is synchronous.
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
  # one-time: full run that saves the phase-14 checkpoint at f24500
  pwsh tools/probe.ps1 -Name s61ckpt -Frames 26000 -PrefixPreset phase14 -SaveSnapshot 24500
  # resume at f24500, test A at 24901 + nav, watch 4 addresses, dump 4 ranges at 3 frames
  pwsh tools/probe.ps1 -Name s61a -Frames 26000 `
       -LoadSnapshot logs_ap/keep/snap_s61ckpt_f24500.bin `
       -InputScript '24901-24961:A' -Watch '81169244,8159E980,8159E97C,8159F6C4' `
       -WatchFrom 24500 -WatchTo 26000 `
       -Dump '8159E420,0x1500;8115F080,0x2600;815C16C0,0x200;81841FB0,0xA80' `
       -DumpFrames '24500:25000:26000'
  ```
- **`tools/probe_summary.py <log>`** — the only readout: snapshot lines, WATCH transitions,
  DumpAtPc hits (capped at 40), last 8 NAV samples, markers, the last frame line, and SHA-256 of
  the dumps. **Never paste or read the raw 3-5 MB log**; use this or `Select-String` on a specific
  pattern.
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
