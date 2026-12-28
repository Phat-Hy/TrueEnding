📌 **MESSAGE TO THE NEXT SESSION — session 55 hand-off (2026-12-28, phase 6 — THE PHASE-14 SETTER IS SLOT 12 (key 0x1B) at f14773; THE PHASE-14 FREEZE IS Event 402 (0x192) STATE 8 FROM THE SKIPPED PHASE-1 EVENT-402 PRELOAD (late phase-8 poke), NOT A HIDE/A/GATE/INPUT BUG)**

MISSION CONTINUATION — Project The Maybe(Not) Last Story
(G:\Program\Project The Maybe(Not) Last Story — native PC recompilation of The Last Story / Wii SLSEXJ)

Work autonomously. Measure instead of guessing. Commit per logical change with the numbers in the message.
Keep the build green. **0 changes to `src/`.** Every runner launch is `--window --minimized`, one at a time.
Read this, then AGENTS.md §0, docs/ROADMAP.md, and **§27cn 108** (this session); §27cn 106-107 hold the phase-11/12 and Event-415 state.

STATE
- Runner **`B00892AB2038E90F55E8305568E8D9B8E9F0760E138C166C8BE04F6DE2DBD330`** / DLL **`5ABF3930…`**. No `src/` or runner change this session (docs + probe scripts only).
- Gate last PASS attempt 1 on this runner: session 51 `logs_ap/gate_s51_navpos.log` (handover 1680, popup B6342AEC 29.79, content E7745C6E 100.50, save 1 348 992/29 344). Not re-run this session (no runner change).
- SaveData was restored to **112B189E075DB94F228A57217D1830AADC8F66356C4828B62792D902E7E76252** after the tests; restore again after any `mission_check`/load test (the probes delete `savedata.dat` to force New Game; `asset_preflight.ps1` in `mission_check` also deletes SaveData).
- `TLS_IGNORE_HOST_INPUT=1`; GPU clock 210 MHz at launch (attempt 1 was valid in every s55 run by reading the first `Seq: Game` line = 1680). The local-var-0 poke (`8116C2A4:1`) is **not needed** for the phase path; the phase-only poke plus mode 3 / state 2 is sufficient (s55g).
- The 20-entry field prefix and the probe environment are in `logs_ap/_probe_s55*.ps1`. The poked phase-8 path reaches phase 12 at f8469 and phase 13/14 at f14771/f14773; the natural path (no late phase-8 poke) is the next experiment.

WHAT WAS MEASURED (valid runs; s55a..s55n, s55c not run)
- **s55a — the phase-14 setter is slot 12.** Slot 12 w0 `0x81842040` **FFFFFFFF→0 at f14773** (block 0x80395A88, fn_80395848+0x240, r3=0x809A0968, r4=0x1B, r5=0x809EDD00, r6=0x815C1740); phase **12→13 at f14771** and **13→14 at f14773**. Slot tables: f14772 = phase-12 set (21,29,38,40,41,47,48,49,51,57,70,102,103,105,110,111,112,117,118,127,129,130,133,138); f14774 = phase-13 set {12,38,40,41,42,43,47,48,49,51(1),57,102,103,105,106,110,111,112,117(1),118,127,129,130,133,138}; f15000 = phase-14 set {13,38,40,41,42,43,47,48,49,51(1),57,102,103,105,106,110,111,112,117(1),118,127,129,130,133,138}. Slot 12 removed at f14893. Slot 11 stayed inactive.
- **s55b/d/f — the phase-14 player is frozen, and A/held-A/nav do not move it.** Player at (386.477,5.001,-72.383); flags 0x22 / mode 3 / state 2; entry-13 nav from f15000 jams 6 times through f23000. 11 A taps at f14800-16812 and 200-frame A holds at f14800-15000 / f19500-19700 have no effect; EventMgr+0x70 stays constant; world+0x54F0/+5538/+54E4 do not change; GES+0x8C stays 0 and the current container is 0xD5. HIDE and A are not the explanation.
- **s55g — the local-var-0 poke is unnecessary; +0x560 is not the gate.** Without `8116C2A4:1`: phase 2→8 f4700 (the poke), 8→9 f6499, 9→10 f7049, 10→11 f7904, 11→12 f8469, 12→13 f14771, 13→14 f14773. Setting 0x8159E980 (+0x560) = 4 from f14500 does not move the player.
- **s55h — no scenario block.** GES+0x8C=0; GES+0x94 current container 0x923E2410 (key 0xD5) and command pointer cycles 0x923E24E0/0x923E2500/0x923E2548.
- **s55i/j/l — the only TeamAI change is the player's entry 2.** TeamAIManager 0x8111D380 is byte-identical at f9000/f15000; entry array 0x8183C170 (27 × 0x37C); the player 0x8159E420 is in entries 2/3/5; only entry 2 (0x8183C868, player +0x254) changes: +0x23C **0x02030000→0x01030100**, +0x208 0→4, +0x210 0x1F→0, +0x240 0x010A0000→0. The kind word +0x23C is recomputed every 2 frames by the TeamAI update; the underlying +0x208/+0x210 writes at f14773 are `fn_805AEA74` (lr 0x805B3C10) and `fn_805AEAC4` (lr 0x805B3EE8).
- **s55m — the TeamAI commands are the phase-13 script.** `TLS_DUMP_AT_PC=803A0B1C,803A0BE4:r3:0x16:64:14760` at f14773 gives op 0x1F r5=0x923CDF60 and op 0x1D r5=0x923CDF78, i.e. container **0x49** (id 73, slot 21, phase-13 script) cmd17/18. Its kind 1/TeamAI order is normal phase-13 scripted control (console s03 phase16 Event 414 head player also kind 1; console s02 phase10 Event 403 head player kind 0).
- **s55n — Event 0x192 (Event 402) is state 8.** EventMgr+0x70 = 0, +0x2380 = 0, +0x2400 = 0 at f14500/f15000; Event::Sequence 0x192 at 0x8181BF00 is **state 8**, all other nine are state 5. Console s01/s02/s03 all have Event 0x192 state 5 (s02 current 0x193 state 10; s03 current 0x19E state 10). The s52 handover identifies 0x192 as **Event 402, the actor-data preload event** (phase-1 container 0x02; the late phase-8 poke skips the preload, which is also why the poked Event 403 is a diagnostic artifact). The phase-13 script's cmd11 op 0x2C is the event-start candidate. The poked phase-14 cutscene starts Event 402 without the preloaded actor data and Event 402 sticks at state 8; the phase-13 script's TeamAI control then holds the player.
- **Console TeamAI/event aid:** console TeamAIManager 0x81125780, array 0x929F4FB0, player 0x81643C20 in entries 2/3/5; Event::Sequence ids 0x191,0x192,0x193,0x195,0x197,0x19E,0x19F,0x1BD,0x1BE,0x1BF (no 0x1A6 object).

NEXT, IN ORDER
1. **Drive the natural New Game path** — the 20-entry field prefix with **no late phase-8 poke** — through phase 1 (container 0x02) and the event-402 preload, then to phase 10/11/12/13/14. Check Event 0x192 (Event 402) state: the natural path should preload it (state 5 idle until the phase-13 script starts it) and the phase-14 cutscene should reach state 10 / Event 414. This is the console-faithful path; do **not** treat the poked phase-14 freeze as a natural-game defect.
2. If the natural path cannot be driven quickly, **simulate the event-402 preload** in the poked path (start the event-402 preload before phase 13, or preload the EventMgr actor records) as a diagnostic; the s52 handover has the phase-1 container 0x02 / fn_8053F6F0 route.
3. **Re-check the phase-11/Event-415 question on the natural path.** The poked path also skips the phase-1 event-402 preload; the console s02 no-input Event 415 absence and the port's poked phase-11/415 path share that caveat.
4. Only after the natural phase-14 cutscene reaches Event 414, continue the entry 13/14 route (0x1E→phase 15, 0x1F→phase 16) and the real phase-6 map transition / Chapter 2.

RULES
- 0 changes to `src/`; every runner launch is `--window --minimized`; one runner at a time; gate required for runner edits.
- `TLS_IGNORE_HOST_INPUT` is default-off and scrub-listed; set it explicitly in raw probes. `TLS_POKE` max 4 entries; `TLS_MEM_DUMP_BIN` max 4 ranges × 8 frames; `TLS_WATCH_ADDR` max 4.
- Restore SaveData **112B189E…** after tests (the probes delete `savedata.dat`; `mission_check`/`asset_preflight` also delete SaveData). `mission_check` PASS must be re-run after docs edits.
