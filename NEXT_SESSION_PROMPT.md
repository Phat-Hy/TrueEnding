📌 **MESSAGE TO THE NEXT SESSION — session 50 hand-off (2026-12-27, phase 6 — the console's Event 403 transition is a fade with no scene reload; the phase-14 stop is the scenario's geometric entry 13/14, not a missing map-load consumer)** (the standalone copy is `NEXT_SESSION_PROMPT.md`; evidence §27cn 101 there; §99-100 for the Event 403 context).

MISSION CONTINUATION — Project The Maybe(Not) Last Story
(G:\Program\Project The Maybe(Not) Last Story — native PC recompilation of The Last Story / Wii SLSEXJ)

Work autonomously. Measure instead of guessing. Commit per logical change with the numbers in the message.
Keep the build green. **0 changes to `src/`.** Every runner launch is `--window --minimized`, one at a time.

=====================================================================
0. READ THESE, IN THIS ORDER
=====================================================================

  a. AGENTS.md §1 (Aurora-first) and §4 — the standing rules still apply.
  b. DEEPSEEK_HARNESS_HANDOVER.md — **§27cn 101 first**, then 100, 99 (the Event 403 / post-Event-403
     evidence and the fade math), then 65-67 for the guards and 62-63/96 only with §101's correction
     (the console's MEM2 addresses there were read through the old shifted mapping).
  c. `docs/ROADMAP.md` phase 6 row and the last change-log rows.
  d. Dolphin savestates are on disk: `logs_ap/keep/dolphin_SLSEXJ.s01.sav` / `s02` / `s03`. Use the
     corrected `tools/dolphin_state.py` (commit `a36bc074`); no new savestate is required.

=====================================================================
1. STATE
=====================================================================

Runner **`7880FDD1…`** / DLL **`5ABF3930…`** (no source or runner change in session 50; only
`tools/dolphin_state.py` and docs). `mission_check` PASS; tracked tree clean at the hand-off commit;
AGENTS.md is back under its display cap. **`src/` untouched.** SaveData live = the natural auto-save
**`112B189E…`** (backup `logs_ap/keep/port_save_112B189E/`); older natural save **`D93A5AA2…`** at
`logs_ap/keep/port_save_D93A5AA2/`. **Restore the live SaveData from one of these after every
`mission_check` / load test.** No runner process left.

=====================================================================
2. WHAT SESSION 50 SETTLED (phase 6)
=====================================================================

  a. **DOLPHIN STATE READER FIX (`a36bc074`).** `tools/dolphin_state.py` mapped MEM2 at
     `mem1_off + 24 MB`; Dolphin 2609 writes the **32 MB power-of-two m_ram**, the **0x40000 L1
     cache** and **two 4-byte markers** first (no FakeVMEM on Wii), so MEM2 starts **0x2040008**
     bytes after the MEM1 allocation base. The old mapping read every MEM2 guest address
     **0x840008 early** and reported every object +0x840008. Corrected: scene pool **0x91E02560**
     (old label 0x92642568), real Event::Sequence objects **0x929A9BA0..0x929E6AC0** (old labels
     0x931E9BA8..), GameEventScript+0x100 = **0x929ADA70** is now the valid 140×12 slot table.
     `console_state6_clean/mem2.bin` is a direct dump and is correct as-is.
  b. **THE CONSOLE'S EVENT 403 TRANSITION IS A FADE, NOT A SCENE RELOAD.** Same world 0x81293400,
     GameScene 0x8166D340, GameEventScript 0x8166DFA0, EventMgr 0x81171760 and script pool
     0x91E02560 across s01/s02/s03; pool first 0x1C000 bytes byte-identical (`b7a88d1d…`).
     s01: world+54F0=1, +5538=0, phase 10, block +48=1/+4C=32/+54=30/+58=0/+5C=0x3B9AC9FF/
     +6C=0/+70=0xFF000000; GES container 0x4F command 10 (`op 0x01`). s02 (fade complete):
     +54F0=2, +5538=0, +54E4=8, phase 10, +48=0/+4C=53/+54=10/+58=43/+5C=0/+6C=0xFF000000/+70=0;
     current event 0x929BF3C0 id 0x193 **state 10**; the **same** GES container 0x4F is at command 14
     (`op 0x25` event 0x193). s03: +54F0=0, +5538=0, phase **16**, current event 0x929B04E0 id 0x19E
     state 10, GES container 0x1F command 3 (`op 0x25` event 0x19E). The s02 arithmetic is the port's
     ev119b fade completion (53 = 10+43; port 16 = 10+6). `world+0x5538` = 0 in all three: the
     `world_updateMapTransition` state machine did not enter (its first store sets +5538 = request+1).
     **So the four map-load consumers are not missing for Event 403; that request is a same-map event
     fade.** §62.3(ii), §63.1/4/5 and §100.4's "same-map reload" is corrected by §101.
  c. **PHASE 14→15/15→16 IS A GEOMETRIC SCENARIO ENTRY.** GameEventScript+0x100 is the slot table
     (word0 = index into the entry's list at GameScene+0xE8 entry+0x28); keys map to containers via
     the tree at GES+0x80; a container's +0xC mode=1 calls `fn_803ACE18` (entry oriented box), mode=2
     is immediate. Phase-writing containers: 0x4F gate 9→10 mode2; 0x63 gate 10→11 mode1;
     0x1A gate 11→12 mode1; 0x1B gate 13→14 mode2; **0x1E gate 14→15 mode1**; **0x1F gate 15→16
     mode1**. Entry 13 (id 0x11) center **(374.91,15.00,-414.46)**, extents (43.20,46.33,4.00),
     list starts `1E 1F 20 64 23 24 26 27`; entry 14 (id 0x12) center **(296.21,30.00,-572.39)**,
     extents (27.81,12.19,10.22), list starts `1F 20 64 23 24 26 27 49`. Console s03 has entry 14's
     slot at index 0 (container 0x1F), phase 16, player (323.05,35.00,-615.97); entry 13 is already
     inactive (-1). The port ev118 reaches phase 14 (f9621) and stays there through f20000 after its
     fixed input prefix ends at f14500; it never drove the player into a 0x1E entry box. This is an
     **input/navigation gate**, not an engine or map-load failure. The phase-6 exit criterion (a real
     map transition / new map) is still open and later in the story.

=====================================================================
3. WHAT IS OPEN / NEXT (in order)
=====================================================================

  a. **Drive the port player into an entry that starts container 0x1E at phase 14** (direct entry 13
     box: centre 374.91,15.00,-414.46, extents 43.20/46.33/4.00; other entries 6-12 also contain 0x1E
     later in their lists) and then entry 14 (centre 296.21,30.00,-572.39) to run container 0x1F.
     Watch the slot table (GES+0x100), GES+0x90/+0x94, EventMgr+0x70 and var1(1000); verify phase 15
     then 16 in the port. Use a route/closed-loop navigation or interactive play that matches the
     player's actual position; do not assume the fixed open-loop prefix reaches the boxes.
  b. **Then find the real chapter/map transition.** Event 403's fade does not call
     `world_updateMapTransition`; the four consumers (scenario op4/0x6E, world_advanceChapter,
     NewCampPartsMapSelect) remain for actual map changes. Do not spend the next session on Event 403
     again; it is a fade with no reload.
  c. **Run-to-run warning.** `ev120` (same prefix + late phase-8 poke, 20k frames, added watch/dumps)
     did **not** reproduce ev118: at f19000 it was at phase 11, GES current container 0xD5, player
     (6.66,0.00,-262.28), 26 active slot records including 51 and 117, none 13/14. This is the known
     open-loop input / boot-landing sensitivity; it is a control, not a phase-14 witness. The
     phase-14 evidence remains ev118's log plus the console/static mechanism. Use a fixed landing or
     interactive play for the next trigger test.
  d. Do NOT edit `src/`. Keep diagnostics default-OFF and scrub-listed; gate any runner change; commit
     docs (§27cn new sections, ROADMAP change log, AGENTS row) the same session; restore the live
     SaveData after `mission_check`.

=====================================================================
4. USEFUL FACTS / TOOLING
=====================================================================

  - `tools/dolphin_state.py`: MEM2 gap **0x2040008**; `State` now returns true guest addresses. A
    re-run of `logs_ap/_s50_console.py` is the corrected s01/s02/s03 console table.
  - Console script pool **0x91E02560**; GES = **0x8166DFA0** (`+0x90` current command, `+0x94` current
    container, `+0xA0` dispatched entry id, `+0x100` slot table = **0x929ADA70**); EventMgr =
    0x81171760, EventMgr+0x64 array = 0x80B65EC0 (ten Event::Sequence at 0x929A9BA0..0x929E6AC0),
    EventMgr+0x70 current event; world = 0x81293400; GameScene = 0x8166D340.
  - `fn_80399148` entry loop + `fn_8039CF8C` dispatcher: slot table word0/index into entry+0x28 list;
    script key -> container through the tree at GES+0x80; container +0xC mode 1 = `fn_803ACE18`
    geometry, mode 2 = immediate; container +0xD0 commands/+0xCC count; op0x0C ends the script.
  - Phase-writing containers listed above; entry 13/14 trigger geometry above. `entry 23` list
    `4F 50 52 53 5A 5F 4D 63` is the earlier story chain seen in s01/s02.
  - Scenario handler table 0x8074F0B0 (12-byte), size table 0x8074ED24, walker 0x8039CF8C; op2
    fn_8039D3E0, op4 0x8039D930, op0x6E 0x803AB328; world_updateMapTransition 0x8036F268 sets
    world+0x5538 = request+1 at 0x8036F5D8; request setters 0x80370B78/0x80370BD0.
  - Natural New Game layout (20-entry prefix + late poke `TLS_POKE=81169244:8:4700-5400;8116C2A4:1:4700-5400`):
    world 0x811671C0, EventMgr 0x8115F080, request block 0x81396880 (world+0x5620), second block
    world+0x5624, Event 403 sequence 0x8181D220, EventMgr+0x70 = 0x8115F0F0, var1(1000)=0x81169244,
    guard variables TLS_RETICLE_ZERO_GUARD, TLS_NODE_ZERO_GUARD, TLS_MATRIX_SET/COUNT/SLOT/CALLER_GUARD.

=====================================================================
5. WHERE THE EVIDENCE IS
=====================================================================

  - §27cn **101** in DEEPSEEK_HARNESS_HANDOVER.md; §99-100 for the Event 403 trace; §62-63/96 only
    with §101's MEM2-address correction.
  - Console states: logs_ap/keep/dolphin_SLSEXJ.s01.sav / .s02.sav / .s03.sav; corrected summary
    `logs_ap/s50_console.txt`, produced by `logs_ap/_s50_console.py`; `tools/dolphin_state.py`
    (commit a36bc074).
  - Port: `logs_ap/_probe_ev120.ps1`, `logs_ap/nav_ev120.log`, `build/recomp/memdump_f19000_*`
    (ev120 control); `logs_ap/nav_ev118.log` and `logs_ap/_probe_ev118.ps1` for the phase-14 run;
    `logs_ap/nav_ev119b.log` for the fade math.
  - Saves: logs_ap/keep/port_save_112B189E/ (live), logs_ap/keep/port_save_D93A5AA2/ (older natural).
