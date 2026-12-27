📌 **MESSAGE TO THE NEXT SESSION — session 51 hand-off (2026-12-27, phase 6 — two instrument faults fixed, the player task is inactive at f8236; identify the owner and re-run the live-player nav)**

MISSION CONTINUATION — Project The Maybe(Not) Last Story
(G:\Program\Project The Maybe(Not) Last Story — native PC recompilation of The Last Story / Wii SLSEXJ)

Work autonomously. Measure instead of guessing. Commit per logical change with the numbers in the message.
Keep the build green. **0 changes to `src/`.** Every runner launch is `--window --minimized`, one at a time.
Read this, then AGENTS.md §0, docs/ROADMAP.md, and **§27cn 102** (this session); §27cn 101 has the phase-13/14 geometry.

STATE
- Runner **`B00892AB2038E90F55E8305568E8D9B8E9F0760E138C166C8BE04F6DE2DBD330`** / DLL **`5ABF3930…`**. No `src/` change.
- Gate PASS attempt 1 at the unchanged references on this runner: `logs_ap/gate_s51_navpos.log` (handover 1680, popup B6342AEC 29.79, content E7745C6E 100.50, save 1 348 992/29 344; GPU idle 210 MHz). The filter-only gate was `logs_ap/gate_s51_ignorehost.log` (also PASS). Commit `86b4c73f` contains the two runner changes.
- Live SaveData was restored to **112B189E075DB94F228A57217D1830AADC8F66356C4828B62792D902E7E76252** after the tests. Restore it again after any mission_check/load test.
- `TLS_IGNORE_HOST_INPUT=1` (default off) skips physical keyboard/XInput/WinMM polling; TLS_INPUT_SCRIPT, TLS_NAV and TLS_AUTO_ACCEPT still drive the pad. It is scrub-listed in tools/invariant.ps1 and tools/shot_arm.ps1; raw runner probes must set it explicitly. **Without it, typing in another window produces real guest B presses** (ev123/123b/124: 678/357/156 B=1, opened the in-game MAIN MENU; those runs are void).
- The nav now resolves the **live player** through `*(0x8087F8A0)+0x48` (0x8159E420), reading +0x614/+0x618/+0x61C, instead of the hardcoded quest-2624 marker at 0x816BC4C0. **The old nav/route results based on the marker need revalidation.** ev125 showed the marker still at (6.66,0,-262.28) while the player had moved to (186.49,13.0,34.9).

WHAT WAS MEASURED (clean runs: filter, handover 1680, same 20-entry prefix + late phase-8 poke + guards)
- ev125/ev126: f16000 state = **phase 11**; `world+54F0=0`, `+5538=0`, `+54E4=0`; **EventMgr+0x70=0**; GES current container **0xD5** (opening gate, ENDIF cmd `0x923E2548`); player live **(186.49,13.0,34.9)**, actor state **+0x55C=1**, +0x560=0, task flags **+0x38=0x22**. Captures: 5500 black, 10000 a small top-left field view, 14500/15000/16000 black. The corrected nav sees the live position (distance 487.3 to entry 13), writes stick, and logs repeated STUCK with no movement. A 200-frame A hold at 14550-14750 made no change (ev126).
- Corrected state watch (`TLS_WATCH_ADDR=8159E97C,8159E980,8159E458`; player+0x55C=0x8159E97C): at **f8236** `+0x38` 0x27→0x23→0x22 (`atn_Task_setActive`, lr=0x8000FB94; block 0x8000FAE8) and `+0x55C` 8→1 (`actor_setState`, lr=0x8000FCC4); f8238 actor 1→7 (`fn_8016FDCC+0x4C4`, lr=0x805B1A30); f8251 7→6→1 (`battle_applyStatusEffect+0x14/+0x360`). **No writes to +0x38/+0x55C after f8251 through f12 240**; still 1/0x22 at f20 000. The player task is inactive after f8236. Nearby calls are battle/actor status functions, EventMgr+0x70=0 and no map transition request. This is **not a collision wall and not the Event 403 fade**. (The same deactivate/reactivate machinery appears at f7818/f7917.)
- ev124 (diagnostic only, no phase-8 prefix): phase 2 at f14000; poking phase=14 and the player xyz to entry 13's centre (374.91,15,-414.46) at 0x8159E420+0x614/18/1C over 14400-15200 gave f14600 phase 14, slot13 active (0), player position set, but **GES current container stayed 0xD5** and there was no phase 15. This is not evidence that the 0x1E gate is broken (the player task was inactive and the story state was not a controllable phase 14); repeat only from a controllable phase-14 state.
- Session 50's geometry remains the reference: container 0x1E (entry 13, 374.91,15,-414.46; extents 43.20/46.33/4.00, mode 1) and 0x1F (entry 14, 296.21,30,-572.39; extents 27.81/12.19/10.22, mode 1); console s03 is phase 16 waiting event 0x19E.

NEXT, IN ORDER
1. **Name what owns the player after f8236.** Watch EventMgr+0x70 (0 at f16000), the GameTask/TaskManager/task tree, the caller at 0x8000FAE8 / lr=0x8000FB94, and the battle manager; compare with console s01/s02/s03. Find the normal re-activation condition/input and whether the field task is waiting on a battle, a cutscene or a story script.
2. Once the player task is active, re-run the **live-player** nav to entry 13, then entry 14; verify container 0x1E -> phase 15 and 0x1F -> phase 16. Use `TLS_IGNORE_HOST_INPUT=1`; revalidate waypoints under the new position source.
3. Only then pursue the real map transition / Chapter 2. The phase-6 exit criterion remains open; the Console Event 403 fade is not it.

RULES
- 0 changes to `src/`; every runner launch is `--window --minimized`; one runner at a time; gate required for runner edits.
- `TLS_IGNORE_HOST_INPUT` is default-off and scrub-listed; set it explicitly in raw probes.
- Restore SaveData **112B189E…** after tests. AGENTS.md is **63,390 bytes**; do not re-expand the old rows. mission_check PASS must be re-run after docs edits.
