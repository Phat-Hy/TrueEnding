📌 **MESSAGE TO THE NEXT SESSION — session 52 hand-off (2026-12-28, phase 6 — the player is owned by Event 415's end actor-control mask; the field waits at phase 11 on slot 11's geometric gate; the position poke was void; steer the live player into the box during Event 415)**

MISSION CONTINUATION — Project The Maybe(Not) Last Story
(G:\Program\Project The Maybe(Not) Last Story — native PC recompilation of The Last Story / Wii SLSEXJ)

Work autonomously. Measure instead of guessing. Commit per logical change with the numbers in the message.
Keep the build green. **0 changes to `src/`.** Every runner launch is `--window --minimized`, one at a time.
Read this, then AGENTS.md §0, docs/ROADMAP.md, and **§27cn 103** (this session); §27cn 102 has the nav/instrument history.

STATE
- Runner **`B00892AB2038E90F55E8305568E8D9B8E9F0760E138C166C8BE04F6DE2DBD330`** / DLL **`5ABF3930…`**. No `src/` or runner change this session (docs + probe scripts only).
- Gate last PASS attempt 1 on this runner (session 51): `logs_ap/gate_s51_navpos.log` (handover 1680, popup B6342AEC 29.79, content E7745C6E 100.50, save 1 348 992/29 344). Not re-run this session.
- Live SaveData restored to **112B189E075DB94F228A57217D1830AADC8F66356C4828B62792D902E7E76252** after the tests; restore again after any mission_check/load test.
- `TLS_IGNORE_HOST_INPUT=1` (default off) skips physical keyboard/XInput/WinMM; raw probes must set it explicitly. One run in this session (s52g first try) landed in `Seq: Titl` (handover not 1680) at a 270 MHz GPU — it was void; read the handover and check the GPU clock before trusting a run.
- **Memdumps are taken at the START of the frame, before the guest step** (`host_dump_mem_bin` runs before `tls_run_blocks`): they show what a frame-START poke wrote, NOT what the game then does with it. The actor update rewrites the player's +0x614 every frame, so position pokes at 0x8159E420+0x614 are void (s52i proved the gate read the real vector).

WHAT WAS MEASURED (clean runs: filter, handover 1680, same 20-entry prefix + late phase-8 poke + guards; s52a–s52i)
- **Event timeline**: f7904 phase 10→11 + **Event 415** (`0x8181DBA0`, id 0x19F) becomes current (`fn_8047EA34+0x104` from container 0x63's `op 0x25`); f7917 its state-9 release sets the player **actor state 8, flags 0x22→0x26→0x27**; f8236 Event 415 ends and deactivates the player; nothing writes +0x38/+0x55C after f8251 through f16000.
- **The owner is the Event::Sequence actor-control mask, applied at the event end**: f8236 `fn_8047EFD8` clears EventMgr+0x70, sets **EventMgr+0x2380=0x19F** (0x8047F1E0) and `fn_8054FB14` sets **seq+0x98 bit 0x10000** (0x8054FBA8); the scenario dispatcher `fn_8039CF8C` (call 0x8039D110) consumes it via `fn_8047F580` → `fn_8054FBCC` → `fn_8053EF74` → **`fn_8000FAE8(record)`**, with the player record **mask 0x80013200, mode 7, ptr 0x8186D160** (obj+0x48 = 0x8159E420) → `atn_Task_setActive(player,0)` + `actor_setState(player,1)`. Same pass at f7818 for Event 403 (0x193). The records afterwards are the idle form 0x01000000/0x02023200/0x00013200, mode 0, ptr 0 — identical to console s03's idle 415 records.
- **Reactivation is only an Event::Sequence state-9 release**: `fn_8053F1B8` state 9 (0x8053F314) → `fn_8053E8D4(seq)` → `fn_805501E0(seq,0)` + per-record `fn_8000F1EC(record)` → `actor_setState(player,8)` (0x8000F8C4) + `setActive(player,1)` (0x8000F8E8). Observed f7121 (403) and f7917 (415). `fn_8000F1EC` is the only actor_setState(r4=8) site in the DOL; the field state machines (fn_803965FC/fn_803972A8/fn_80397BEC) only deactivate.
- **Not a battle**: f8238 actor 1→7 (`fn_8016FDCC`, lr 0x805B191C) and f8251 7→6→1 (`fn_8016EB48`) are TeamAIManager (0x805B3A6C/0x805B191C, vtable 0x80797790), triggered by the phase-11 script's op 0x1D/0x24 commands; EventMgr+0x2400=0.
- **f16000 state**: EventMgr+0x70/+0x2380/+0x2400=0, +0x2388=1; player 0x22/state 1 at **(186.49,13,34.9)**, +0x620=3.0; 26 active slots; **slot 11 armed with w0=0 → key 0x1A** (entry list 0x809A0964, same as console). Port key tree (root *(GES+0x80)=0x809EDD00, nodes 0x80A6Dxxx): key 0x1A → node 0x80A6D300, offset **0x38EC** (= console) → container **0x923CAACC, id 26, mode 1, 11 commands**, the phase-12 script (cmd0 set gvar 1000=0x0C).
- **The gate**: GES+0x148 sub-condition table (port 0x81860C50) slot 11 = {count 1, w1 8, ptr 0x80A87860} → leaf entry 11 → box **centre (249.888, 3.264, -12.18), rot 2.133, ext (199.731, 30.0, 8.459)**; `fn_80051CD8` tests |local| ≤ ext + w (w = player+0x620 = 3.0). The walker `fn_80398704` (GameEventScript vtable+0x10) → `fn_80399148` is NOT gated off: `*(*(0x8087F0A8)+0x78)` = 0 (port manager 0x80C96D80; console 0x80C94D80) and GES+0xB0 advances 0.5/frame.
- **s52h**: `TLS_DUMP_AT_PC=803ACE18` at f16001 shows the walker calls the gate for entry 11: r4=0x0B, r6=1, lr=0x8039954C, then r4=0x0B, r6=0, lr=0x803ACE88; then the other armed entries (40,41,48,49,57,70,102,103,…).
- **s52i** (same x/z poke): the vector at r5 (0x80899110) is the REAL player **(186.486, 13.000, 34.903, 3.000)** and slot 11 word1 (0x81842038) stayed **0** → the gate returned false because the real position is outside the box (relative (-63.402, 9.736, 47.083); local z −78.74 vs ext+w 11.46). The x/z poke at 0x8159E420+0x614 was rewritten by the actor update during each frame — **the position poke is void, not a gate failure**.
- Console: s01 player 0x22/state 0 (phase 10, transition start), s02 0x27/state 8 (phase 10, Event 403 state 10), s03 0x27/state 8 (phase 16, Event 414 state 10); GES current 0x4F/0x1F wait Events 0x193/0x19E. Console GES+0x148=0x929AE130 slot 11 leaf = [11], same box values.

NEXT, IN ORDER
1. **The player IS active during Event 415 (f7917–f8236) and the walker already evaluates entry 11's gate every pass in that window** (entry 11 < the blocking entry 31). Start the **live-player nav at ~f7920** (not f14500) with target (249.9, −12.2) — inside entry 11's box corridor (local half-width 8.46+3, half-length 199.73+3) — and verify phase 12 (`0x81169244`), slot 11 word1 (0x81842038), EventMgr+0x70, and the next container. Use `TLS_ignore_HOST_INPUT=1`; the nav's position source is already the live player.
2. If the nav cannot reach the box in the 319-frame window, find what triggers Event 415's end at f8236 (it may be positional or time-based) and whether the window can be moved; and revalidate the waypoints under the live-player source.
3. Then the entry 13/14 route (0x1E → phase 15, 0x1F → phase 16; §27cn 101/102 geometry) and the real map transition / Chapter 2. The phase-6 exit criterion remains open.

RULES
- 0 changes to `src/`; every runner launch is `--window --minimized`; one runner at a time; gate required for runner edits.
- `TLS_IGNORE_HOST_INPUT` is default-off and scrub-listed; set it explicitly in raw probes. `TLS_POKE` max 4 entries; `TLS_MEM_DUMP_BIN` max 4 ranges × 8 frames; `TLS_WATCH_ADDR` max 4.
- Restore SaveData **112B189E…** after tests. AGENTS.md is under the 65 536-byte instruction budget; do not re-expand old rows. mission_check PASS must be re-run after docs edits.
