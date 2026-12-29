📌 MESSAGE TO THE NEXT SESSION — session 62 (2026-12-29, phase 6; session 61 done)

Project The Maybe(Not) Last Story (G:\Program\Project The Maybe(Not) Last Story — native PC recompilation of The Last Story / Wii SLSEXJ).

Work autonomously. Measure instead of guessing. Commit per logical change with the numbers. Keep the build green. **0 changes to `src/`.** Every runner launch is `--window --minimized`, one at a time.

READ FIRST: AGENTS.md §0 → **docs/PROBE_WORKFLOW.md** → **DEEPSEEK_HARNESS_HANDOVER.md §27cn 116** (session 61) and §114-115 (session 60 + checkpoint tooling). Do not read the whole 2.9 MB handover or 435 KB roadmap — grep the section, then `read` at the offset.

## STATE
- Runner **`5E9908C551812F511B4C6FF70D948E6386E20CB774B73618FEF6A1CC35B307AC`** (143 334 240 B) / DLL **`5ABF3930…`** = session 60's checkpoint + **host-side state in the snapshot (v2)**; gate **PASS attempt 1** at unchanged references (`logs_ap/gate_s61b_hostsnap.log`: handover 1680, popup B6342AEC 29.79, content E7745C6E 100.50, save 1348992/29344). The old runner is at `logs_ap/runner_backup/tls_runner_0D077901.exe`.
- **v1 snapshots (runner 0D077901) are INVALID past f25 999 and rejected loudly by v2** (`expected .../2`). The v1 resume's empty host asset table broke phase 15's Event-414 preload (`[TLS DVD] read FAIL id=2 … dst=9226B120`, 6 CXDecompressFast skipped, Seq none/Tasks 0/gvar 15→0x77777777 at f28406 in s61c).
- **v2 checkpoints** (local, git-ignored): `logs_ap/keep/snap_phase14_f24500_v2.bin`, `snap_phase16_f32100_v2.bin`, `snap_phase16_f32110_v2.bin` (saved in one run; `TLS_SNAPSHOT_SAVE` accepts `frame:path;frame:path`). Validated: full `s61full` vs resume `s61val` from f24500→33001 → all 24 dumps (player/world/TeamAI array at 8 frames) **byte-identical** + the same watch transitions.
- Resumed runs are still guest-state/story only (host GX/aurora/audio not saved). Re-declare any input window the full run held before the checkpoint (`24500-24961:LUP`, not just `24901-24961:LUP`), or the trajectory diverges (phase 15 at f26466 instead of f28328). `TLS_NAV`'s state is host-side and restarts. `TLS_MEM_DUMP_BIN` max 64 KB per range. `TLS_SNAPSHOT_*` are gate-scrubbed. SaveData restored **112B189E…**.

## WHAT SESSION 61 ESTABLISHED (details §27cn 116)
- **Phase-17 trigger decoded.** op 0x23 (`fn_803A0D74`, kind2 id6 w4=1) reads **TeamAI entry 18** (manager `*(0x8087FA00)=0x8111D380`, 27 entries × 0x37C at 0x8183C170; entry 18 = key 2 id 6, **9 EnemyTask items**): `fn_805AE5EC` returns `(u32)(100.0*counted/9)` with `counted =` items whose `+0x38 & 0x05 == 0`. Console post-Event-414 has **77 = 7/9**. Container 32 (slot 15, gvar 1000==16) reads it into local[0x66]; **if 0, sets gvar 1000=17** (then bridge/Yuris TeamAI ops; texts "ホールの橋OBJロック再起動処理", "ユーリス魔法詠唱ボイスON"). Tools: `tools/teamai_read.py --items`, `tools/snap_mem.py`.
- **Port runtime.** Event 414 ends f29148; local[0x66] flickers 88/77, then A at f32101 releases the player and the value goes 77→66 f32083, 66→55 f32139, 55→44 f32351, **44→33 f32549** (idle run), where it stays through f42 000; no phase 17. The 3 drops are the **party killing the 3 ground members**: the writer is `battle_awardExp` 0x801765D8 (lr 0x80176624) setting item+0x38 0x22→0x26 at f32139/32351/32549 (idle; nav run 32139/32379/32505).
- **The 3 archers** (entry 18 items 4/5/6, the same objects as team 5 entry 10) at (599.6,95.2,-665.0), (563.1,95.2,-619.7), (525.8,95.2,-574.4) stay `flags 0x22`, `state 2`, `act 98`, alive; the party does not reach them. Container 183 (slot 96) monitors team 5 and on 0 ends reinforcements; container 135 (slot 81, **gvar 1001==4**) is a later script that kills them (`このタイミングで上のアーチャーを殺す`, op 0x3A kind2 ids 0x15/0x16/0x17). At phase 16 the player is expected to kill them (bowgun: player+0x658 Gun vtable 0x8078F228; local[0xD0]=0 at f32110 = crouch/aim allowed; texts 3/79/221).
- **The port's post-release player is inert for actions:** after the A release it is `flags 0x22 / mode 0 / +0x55C=1 / +0x560=2`; the console's post-414 A+LUP release is **`+0x55C=6 / +0x560=1`**. A/B/X/Y/1/2/ZL/ZR produce no change in `+0xF80` (0 after the release action 0x80A89EE0 ends f32155), `+0x560`, `+0x55C` or flags — even after teleporting the player onto archer 5 at (563.1,95.2,-619.7) (s61e7). Poking `+0x55C=6/+0x560=1` every frame does not enable the actions either (s61e8). TeamAI entry 2 (player, key3 id3) is `ctl=1` (scripted) at f24500/f32110; phase-12 free-roam was `ctl=2`.

## NEXT, IN ORDER
1. **The post-Event-414 control state (this blocks the archers and phase 17).** Find how the console's A+LUP release lands in `+0x55C=6/+0x560=1` while the port's A at f32101 lands in `+0x55C=1/+0x560=2`; why the port's A/B/ZL/ZR queries do nothing (action manager / tutorial gating / TeamAI ctl / action-stack object). Compare against the console post-414 savestate; check the phase-16 active scripts (slot 27/container 83, containers 85/86/107, the Event-414 end path). Fixing this is expected to unlock attack/aim → kill the 3 archers → `local[0x66]=0` → gvar 1000=0x11.
2. Optional causal proof (not yet run): poke the 9 team-6 flags/count so local[0x66]=0 and watch gvar→17 (container 32 cmd8) — confirms the gate end-to-end without the fight.
3. The phase-14 action-state/route difference (console 0x16 / A-route 0x16→4; port 0x16→0x17→0x1C→0x1B) and the real phase-6 map transition remain open. Do not chase 102/103/105 (history).

## RULES
- 0 `src/` changes; runner/recomp edits require the gate (`pwsh tools/invariant.ps1 -Log logs_ap/gate_<tag>.log`); one runner at a time; SaveData restore 112B189E after probes/gate/`mission_check` (probes restore it).
- Snapshot limits: guest state + host asset table/rings only (no picture/timing); old v1 invalid; gate-scrubbed; save at a stable field frame before the inputs.
- `tools/mission_check.ps1` PASS must be re-run after docs edits.
- Do not leave Dolphin or tls_runner running.
