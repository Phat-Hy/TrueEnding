📌 MESSAGE TO THE NEXT SESSION — session 63 (2026-12-29, phase 6; session 62 + goal-round continuation done)

Project The Maybe(Not) Last Story (G:\Program\Project The Maybe(Not) Last Story — native PC recompilation of The Last Story / Wii SLSEXJ).

Work autonomously. Measure instead of guessing. Commit per logical change with the numbers. Keep the build green. **0 changes to `src/`.** Every runner launch is `--window --minimized`, one at a time.

READ FIRST: AGENTS.md §0 → **docs/PROBE_WORKFLOW.md** → **DEEPSEEK_HARNESS_HANDOVER.md §27cn 116-117** (session 61 + 62). Do not read the whole 2.9 MB handover or 435 KB roadmap — grep the section, then `read` at the offset.

## STATE
- Runner **`5E9908C551812F511B4C6FF70D948E6386E20CB774B73618FEF6A1CC35B307AC`** (143 334 240 B) / DLL `5ABF3930…`; gate PASS attempt 1 (`logs_ap/gate_s61b_hostsnap.log`). Session 62 made **no runner change** (no gate needed, no `src/` change).
- v2 checkpoints (local, git-ignored): `logs_ap/keep/snap_phase14_f24500_v2.bin`, `snap_phase16_f32100_v2.bin`, `snap_phase16_f32110_v2.bin`. v1 snapshots are INVALID (rejected). Resumed runs = guest-state/story only; re-declare any held input window from the checkpoint frame; `TLS_NAV` state restarts; `TLS_MEM_DUMP_BIN` max 64 KB per range. SaveData 112B189E.
- Probe tip: `-ExtraEnv` arrays do not survive `pwsh tools/probe.ps1 ...`; pass an array in-process (`$e=@('TLS_ACTION_PROBE=1','TLS_ACTION_TRACE=32200-32400'); & tools/probe.ps1 -ExtraEnv $e`). Snapshot CPUState is saved **little-endian** (host struct); guest MEM1/MEM2 are big-endian.

## WHAT SESSION 62 ESTABLISHED (details §27cn 117)
- **The A release at f32101 is `chr::ControlDive` (action id 2, vtable 0x80780600), not an inert state.** It runs f32101-f32155 and drops the player to the ground at (330.11,5,-676.26); after that he walks in all four directions (LUP/LDOWN/LLEFT/LRIGHT, s62g). The earlier "inert" line is narrowed: movement works, no combat/aim action starts.
- **The console's A+LUP release is `chr::ControlCoverSlip` (action id 1, vtable 0x80780510): +0x55C=6 / +0x560=1.** The port's is +0x55C=1 / +0x560=2. All 8 stick directions + A at f32101 still give Dive; poking +0x560=0x16 or holding the stick from f32100 does not change it.
- **The cover anchor:** player +0xC20 = **t2 = (323.579,29.923,-616.600)** = the console's post-event position x/z; +0xC2C = **t3 = (323.917,30,-623.736)** = the port's position; distance **7.14**. The console's prompt-clear shift to the cover anchor is **missing** in the port (the hidden player also does not slide with LLEFT/LRIGHT). The field selector's r24=5 (CoverSlip) needs the t2 cover context; the port at t3 takes r24=2 (Dive).
- **Aim is still unidentified and all tested inputs are negative:** A, B, X, Y, 1, 2, ZL, ZR, raw CL FULL_L/FULL_R (0x2000/0x0200) + combos. A 200-frame raw-0x2000 trace shows the field gates only query actions 4/6/9/14/15/17 (all bit 0); the held-action path is not exercised. Weapon switch 0x8014E0C0 wants player+0x5C manager (0x80F6CFF0) +0x11C == 2; it is 1. The input script has no nunchuk Z/C and no analog triggers; the runner declares a Classic Controller.
- **Combat context:** TeamAI entry 2 (player) ctl=1 (scripted); player mode +0x48 stays 0. A legitimate nav walk to (550.4,5,-725.1) at f32539, 7 units from active item0 (flags 0x26), with the arrival A press, starts nothing (s62l). So proximity to active enemies does not enable the player's battle state.
- **Hang warning:** a raw teleport into the active fight (x/z 549.5/-717.6 at f32120, s62k) wedges the guest at fn_801FEF40+0x114 / 0x801F0544 from ~f32300 (frame-end PC stuck, 321000 blks/frame, 60 fps, Gfx 0.94 ms, player frozen (549.53,5,-720.28), dumps byte-identical). The legitimate walk-in does not hang; do not teleport into live enemies.
- Container 0x53 (slot 27) decoded: op 0x24 args (3,5,5,0,3)/(3,5,4,0,1), HATE text, no player TeamAI op.
- **Continuation (goal round 1): the action state is the hide-cycle switch.** The f24500 v2 snapshot has +0x560=**0x1B**; a **one-frame poke +0x560=0x16 at f24500 persists** (f25000 still 0x16). With that persistent 0x16 the Event-414 hide state **cycles +0x12A4 C5↔E5** every ~250-300 frames (f29190 E, 29463 C, 29738 E, 30004 C, 30288 E, 30545 C, 30837 E, 31084 C, 31388 E, 31624 C, 31937 E; writer **fn_80141674+0xC0**, r4=0xB7/0xB8), the player sliding between **t2=(323.58,33,-616.6) at C5** and **t3=(323.92,33,-623.74) at E5** (s62o/r/v). Without the poke (0x1B) the hide state stays E5/t3 and never toggles (s62n). The cycle **stops at E5/t3 f31937**; A+LUP at f32101 (E phase) still gives **ControlDive**; A+LUP at f31701 (C phase) is **prompt-locked** (nothing, s62s); A at f32201 with the per-frame poke does nothing (s62t). New checkpoint **`logs_ap/keep/snap_phase16_f31500_v2.bin`**.

## NEXT, IN ORDER
1. **Fix the source of +0x560=0x1B at f24410** (`fn_8015ECC4`, after 0x17 f24160 / 0x1C f24318) so the field stays 0x16 like the console. The one-frame f24500 poke shows the downstream consequence; then press A+LUP at a **C5/t2 phase after the prompt clears** to get `ControlCoverSlip` (+0x55C=6/+0x560=1) like the console's post-414 A (which was at C5/t2). The prompt lock ends between f31701 and f32101.
2. **The player's battle state:** find what sets TeamAI entry 2 ctl 1→free and player mode 0→3 for the fight (the console's Event-414-end/free-control path, the phase-16 active scripts, op 0x3C control stack, `fn_8016DF3C(player,3)`). The player must enter battle mode before any attack/aim can work.
3. **The aim:** identify the held action (likely nunchuk Z / analog L = action 10); add input-script support only with a gate, and test only after the anchor/battle context is right. A console post-414 savestate (re-run `_s60_console_post414.py` with a savestate save at post-A+LUP) is the cheap oracle for the expected anchor/action/battle fields.
4. Phase-14 action-state/route difference and the real phase-6 map transition remain open.

## RULES
- 0 `src/` changes; runner/recomp edits require the gate (`pwsh tools/invariant.ps1 -Log logs_ap/gate_<tag>.log`); one runner at a time; SaveData restore 112B189E after probes/gate/`mission_check` (probes restore it).
- Snapshot limits: guest state + host asset table/rings only (no picture/timing); old v1 invalid; gate-scrubbed; save at a stable field frame before the inputs.
- `tools/mission_check.ps1` PASS must be re-run after docs edits.
- Do not leave Dolphin or tls_runner running.
