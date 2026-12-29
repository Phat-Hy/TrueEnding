📌 MESSAGE TO THE NEXT SESSION — session 61 (2026-12-29, phase 6; session 60 + tooling done)

Project The Maybe(Not) Last Story (G:\Program\Project The Maybe(Not) Last Story — native PC recompilation of The Last Story / Wii SLSEXJ).

Work autonomously. Measure instead of guessing. Commit per logical change with the numbers. Keep the build green. **0 changes to `src/`.** Every runner launch is `--window --minimized`, one at a time.

READ FIRST: AGENTS.md §0 → **docs/PROBE_WORKFLOW.md** → **DEEPSEEK_HARNESS_HANDOVER.md §27cn 114-115** (session-60 story numbers + the checkpoint tooling). §27cn 113 has the route definitions. Do not read the whole 2.9 MB handover or 435 KB roadmap — grep the section, then `read` at the offset.

## STATE
- Runner **`0D0779019E6AB9F9CAA6C3E00F6263CC74EC84C0F11ED9EA6F02D762E69F2DD6`** (143 330 832 B) / DLL **`5ABF3930…`** (unchanged). Runner = session 51's `B00892AB` + the guest checkpoint; gate **PASS attempt 1** at unchanged references (`logs_ap/gate_s61_snapshot.log`: handover 1680, popup B6342AEC 29.79, content E7745C6E 100.50, save 1348992/29344). Old runner backed up at `logs_ap/runner_backup/tls_runner_B00892AB.exe`.
- SaveData restored **112B189E…** after tests. No `src/` change.
- **Checkpoint:** `logs_ap/keep/snap_phase14_f24500.bin` (phase 14, top of f24500; before the f24901 A and f24970 nav). Local, git-ignored artifact; if missing, regenerate with `pwsh tools/probe.ps1 -Name ckpt -Frames 26000 -PrefixPreset phase14 -SaveSnapshot 24500` (~17 min once). Validated: full vs resumed f24500→f25999 = **1500/1500 `[TB]` frames identical**, player/EventMgr/GES/slots dumps at f24500/f25000 **8/8 byte-identical**. Resumed runs are **guest-state/story only** (host GX/aurora/audio/low-memory shadow is not saved: f2000 full-vs-resume MEM_TRACE differs in 13 host-written 64 KB chunks) — **never picture or timing claims**.
- `TLS_SNAPSHOT_SAVE`/`LOAD` are gate-scrubbed (`invariant.ps1`, `shot_arm.ps1`). `--frames N` runs frames 0..N-1 (a dump/watch/MEM_TRACE at N needs `-Frames N+1`).

## HOW TO PROBE NOW (this is the cost fix — follow it)
1. **Resume, don't replay.** For phase-14+ work start from the checkpoint; the 17-minute prefix is gone:
   ```
   pwsh tools/probe.ps1 -Name s61a -Frames 25000 `
     -LoadSnapshot logs_ap/keep/snap_phase14_f24500.bin `
     -InputScript '24901-24961:A' `
     -Watch '8159E980,8159E97C,8159F6C4' -WatchFrom 24500 -WatchTo 25000 `
     -Dump '8159E420,0x1500;8115F080,0x2600;815C16C0,0x200;81841FB0,0xA80' -DumpFrames '24500:25000'
   ```
   `-InputScript` carries only the post-checkpoint inputs. For work later than f26 000, save a new checkpoint at a stable frame and resume from that.
2. **One run, several questions:** 4 watch addresses, 4 dump ranges × 8 frames, multi-PC `TLS_DUMP_AT_PC`, multi-window inputs, nav. Include a control in the same run.
3. **Readout only via `tools/probe_summary.py <log>`** (or a targeted Select-String); never read the raw 3-5 MB log. Decode dumps with a small script using the known offsets.
4. **Static-first:** decode entries/containers/opcodes offline (`tools/dol_static.py`, pool/entry readers) before running.
5. **Docs:** details only in §27cn N; AGENTS/ROADMAP/this prompt carry a headline + pointer. Keep this prompt short.

## WHAT SESSION 60 ESTABLISHED (details §27cn 113-114)
- Console: phase 14→15 at 270.98 s and 15→16 at 391.11 s by forcing the player into entry-13 (0x1E) / entry-14 (0x1F) boxes; natural no-input waits do not advance. Event 414 (0x19E) runs; **console post-Event-414 is the hide/A cycle**: +0x12A4 0xC5016000, radius 3, +0x560=0x16, slots 22 [15,27,38,40,41,47,48,49,51,57,96,109,110,111,112,117,118,127,129,130,133,138]; A+LUP → 0x05016000, radius 5, player walks.
- Console +0x560 is route-dependent: route3 (walk) keeps **0x16** through phase 12→14 and never shows 0x17/0x1C/0x1B; the A-press route is **0x16→4** and phase 14 at (434.41,5,-26.72). The port's A-slip route is 0x16→**0x17 f24160** (fn_8015076C→fn_8015E7A0) →**0x1C f24318** (fn_8012F440, r4=0x2D) →**0x1B f24410** (pointer-to-member thunk 0x80191960→fn_8015ECC4) and phase 14 at (326.04,5,-125.88).
- Port phase 14→15→16: A at f24901 releases the frozen +0x560=0x1B player (walking works; fields stay 0x1B/1/0x25016000), A+nav → phase 15 f28328 → phase 16 f28628; Event 414 f28633-f29148; hide f29157 (+0x12A4 A5016000, radius 3).
- Port post-Event-414: A before prompt slot 109 clears (29201/30301) does NOT release; slot 109 present f29200-f31000, gone by f32000; **A at f32101 releases**: +0x560 0x1B→2, +0x12A4→0x25016000, +0x55C 1→6→1; player walks; a second A at f33351 hides again.
- **Next story trigger (static, §27cn 114.5c):** entry 15 → **container 32** (mode 2, condition gvar 1000 == 16) reads **actor kind2 id 6** into local var[0x66] (op 0x23 = fn_803A0D74, lookup in *(0x8087FA00) via 0x805B4D94) and sets **gvar 1000 = 0x11 (phase 17)** when it is 0. Console post-event has **local[0x66]=77** → phase 17 is waiting for actor kind2 id 6's value to reach 0.

## NEXT, IN ORDER
1. **Actor kind2 id 6 → 77 → 0 → phase 17.** Identify which actor/field the op 0x23 read is (kind 2, id 6, w4=1; the same handler reads party lv64/lv65 from kind2 0x0B/0x0C), what sets its value to 77, and what makes it 0. Use the checkpoint: resume f24500, A 32101, then inspect/drive toward that objective; or save a checkpoint after the A release (f32160) and resume it for the exploration. Static decode of the TeamAIManager lookup first.
2. **The phase-14 action-state/route difference** remains open (console route3 0x16 / A-route 0x16→4; port 0x16→0x17→0x1C→0x1B; callers named in §114). The port's A at f24901 releases walking without changing +0x560.
3. Real phase-6 map transition later/open. Do not chase 102/103/105 (history).

## RULES
- 0 `src/` changes; runner/recomp edits require the gate (`pwsh tools/invariant.ps1 -Log logs_ap/gate_<tag>.log`); one runner at a time; SaveData restore 112B189E after probes/gate/`mission_check` (probes delete it to force New Game; the probe template restores it).
- Snapshot mechanism limits: guest state only (no picture/timing), invalid across CPUState/layout changes (header checks), gate-scrubbed; take checkpoints at a stable field frame before the inputs you will test.
- `tools/mission_check.ps1` PASS must be re-run after docs edits.
- Do not leave Dolphin or tls_runner running.
