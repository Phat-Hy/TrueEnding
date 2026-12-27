import io, sys

p = r'G:\Program\Project The Maybe(Not) Last Story\DEEPSEEK_HARNESS_HANDOVER.md'
lines = open(p, encoding='utf-8', errors='replace').read().split('\n')
assert lines[5].startswith('> 📌 **MESSAGE TO THE NEXT SESSION'), lines[5][:60]
assert lines[206].startswith('> 📌 **MESSAGE TO THE NEXT SESSION'), lines[206][:60]
msg = '''> 📌 **MESSAGE TO THE NEXT SESSION — session 49 hand-off (2026-12-27, phase 6 — natural Event 403 verified; after Event 403 the port runs the story to phase 14 with no map-load consumer; the console arc differs only in the ladder)** (the standalone copy is `NEXT_SESSION_PROMPT.md`; evidence §27cn 96-100 there, 91-95 for the context).
>
> MISSION CONTINUATION — Project The Maybe(Not) Last Story
> (G:\\Program\\Project The Maybe(Not) Last Story — native PC recompilation of The Last Story / Wii SLSEXJ)
>
> Work autonomously. Measure instead of guessing. Commit per logical change with the numbers in the message.
> Keep the build green. **0 changes to `src/`.** Every runner launch is `--window --minimized`, one at a time.
>
> =====================================================================
> 0. READ THESE, IN THIS ORDER
> =====================================================================
>
>   a. AGENTS.md §1 (Aurora-first) and §4 — the standing rules still apply.
>   b. DEEPSEEK_HARNESS_HANDOVER.md — **§27cn 100 first, then 99, 98, 97** (the post-Event-403 story, the
>      natural play evidence, the scenario opcode-2/op-4 decode, the fade math + map-load consumers),
>      then 65-67 for why the guards exist and 62-63 for the console arc.
>   c. `docs/ROADMAP.md` phase 6 row and the last change-log rows.
>   d. A Dolphin savestate set is already on disk: `logs_ap/keep/dolphin_SLSEXJ_s01.sav` / `s02` / `s03`.
>      No new savestate is required for the next step.
>
> =====================================================================
> 1. STATE
> =====================================================================
>
> Runner **`7880FDD1…`** / DLL **`5ABF3930…`** (no source change in session 49). `mission_check` PASS;
> tracked tree clean at the handoff commit **`fffc5efb`** + `3c2849d9`; AGENTS.md **65 244 bytes** (at
> the cap — trim before adding). **`src/` untouched.** SaveData live = the natural auto-save
> **`112B189E…`** (backup `logs_ap/keep/port_save_112B189E/`); the older natural save **`D93A5AA2…`** is
> preserved at `logs_ap/keep/port_save_D93A5AA2/`. **Restore the live SaveData from one of these after
> every `mission_check` / load test.** No runner process left. User's completion: `logs_ap/play_trace.bat`
> (interactive play with `TLS_WATCH_ADDR`) → the natural Event 403 trace is in `interactive_debug.log`
> (interactive mode `freopen`s stdout there; `play_trace.log` only holds stderr).
>
> =====================================================================
> 2. WHAT SESSION 49 SETTLED (phase 6)
> =====================================================================
>
>   a. Title auto-save loader verified, loaded-field null virtual call fixed and promoted (pad-mgr
>      change, gate PASS; `TLS_PAD_MGR_LEGACY` default OFF), save/console phase mismatch resolved (the
>      natural save is phase 10 = var1(1000)=10, not 5).
>   b. **NATURAL (UNPOKED) EVENT 403 EVIDENCE** — the user played `logs_ap/play_trace.bat` from New Game:
>      events 401 f1034-2276, 402 f4979-5493, **403 f7937-8645**; sequence state 5→6 f7937, 6→9 f7947,
>      9→10 f7949, 10→13/14/4 f8645, 4→5 f8647; eventpack handle +0x29C 0x818616C0 f7937-7947; transition
>      start f7817 / reload f7937 (scenario cmd 2 fn_8039D3E0). Same trace as the late-poke run (ev115-117).
>   c. **Scenario cmd 2** (fn_8039D3E0) subtypes: 0/2 → world_startMapTransition 0x80370B78 (r4=map,
>      r5=spawn, r6; map 0xFF000000 / spawn 30 at f7094 late-poke), 1/3 → world_reloadMapTransition
>      0x80370BD0 (r4=0x0A at f7214; swaps/clears the block's +0x6C/+0x70 map fields).
>   d. **The transition request completes, and its fade math is decoded** (fn_8006A0F4): +0x4C += +0x50
>      per tick, done when **+0x4C >= +0x5C + +0x54 + +0x58**; start sets +0x5C=0x3B9AC9FF (never
>      completes), reload sets +0x5C=0; +0x58 is ticked by fn_80373118 from the event op0x25 handler; in
>      the late-poke run the fade cleared +0x48 at **f7140** (+0x4C=0x10 = 10+6); the draw block
>      0x8036A790 clears world+0x54F0 when block+0x48 == 0. Console s02 savestate: same arithmetic
>      (+0x4C=53 = 10+43).
>   e. **After Event 403 the port's story runs on** (ev118, 20 000 frames): events 0x8181DBA0 f7988-8322…;
>      var1(1000) 9 f6640, 10 f7154, 11 f7988, 12 f8520, 13 f9619, 14 f9621 → **flat to f20000**;
>      world+0x54E4 goes 8 at event start / 0 at event end; **world+0x5538 stays 0 → world_updateMapTransition
>      0x8036F268 never runs** (atpc 0 hits).
>   f. **The map-load consumers are named (all callers of 0x8036F268)**: world_advanceChapter 0x80370F8C
>      (0x803710F4/0x80371128; callers GameOverTask ×3 + NewCampPartsTop 0x80529D3C); **scenario opcode 4**
>      handler 0x8039D930 (call 0x8039D974; handler table 0x8074F0B0, 12-byte entries, index 4); **scenario
>      opcode 0x6E** handler 0x803AB328 → 0x80371164 (call 0x803712A0); NewCampPartsMapSelect 0x8051F7D4
>      (slot 0x80793534) → 0x8052009C (call 0x805201B8). **None ever ran** in ev118/ev119b.
>   g. Console arc (§27cn 62-63): s01 (flag=1, block +0x48=1/+0x4C=32/+0x54=30/+0x70=0xFF000000, phase 10);
>      s02 (flag=2, +0x48=0/+0x4C=53/+0x54=10/+0x58=43/+0x6C=0xFF000000/+0x70=0, phase 10); s03 (flag=0,
>      +0x58=126, phase **16**) — same scene dg004_01.sc / same pool across all three: a **same-map reload**.
>      Every op-4 container is closed on the console (var1(30)=1, var1(27)=0, var1(290)=0, phase<26), so
>      the console's transition must come from an engine path, not the scene's script.
>
> =====================================================================
> 3. WHAT IS OPEN / NEXT (in order)
> =====================================================================
>
>   a. **What opens the map-load path after the fade?** The 4 named consumers never ran by f20000.
>      Candidates: (i) a scenario container gate for opcode 4 / 0x6E not yet satisfied in the port (the
>      console has the same closed op-4 containers, so this is unlikely to be the difference); (ii) an
>      engine caller of world_advanceChapter / world_updateMapTransition the port never reaches (e.g. the
>      GameOverTask or the event-end path fn_8047F994 — enumerate their guards); (iii) the phase ladder's
>      stop at 14 (find the container gated on var1(1000)==14 and its other gate; console reaches 16).
>   b. **Read the console savestates s01/s02/s03 for the scenario state** (`tools/dolphin_state.py`,
>      reader `logs_ap/_dolphin_arc.py`) — in particular the GameEventScript / scenario cursor and the
>      container that writes the phase, to see what the console does between phase 10 and 16 that the
>      port does not.
>   c. **The same-map reload's effect**: s02→s03 keeps the same pool/loader-name (game_scene/dg004_01.sc),
>      so the reload is a scene restart. Determine what the scene loader (0x803D2A6C / 0x803D83A8 /
>      0x803D164C / 0x803D2194 are called every frame from the GameTask 0x8036B7F4 function) does when
>      the transition completes and whether it depends on world+0x54E4 (the GameTask switch, 15 states,
>      table 0x8078A290; state 8 = event; handlers at 0x8036c058/0x8036c030/0x8036c478/0x8036c668/
>      0x8036c720/0x8036c7d0/0x8036c570) or on the world+0x5538 state.
>   d. Do NOT edit `src/`. Keep diagnostics default-OFF and scrub-listed; gate any runner change; commit
>      docs (§27cn new sections, ROADMAP change log, AGENTS row) the same session; restore the live
>      SaveData after mission_check; verify the runner hash before quoting a number.
>
> =====================================================================
> 4. USEFUL FACTS / TOOLING
> =====================================================================
>
>   - Watch: `TLS_WATCH_ADDR=<addr>,...` (max 4, 300 reports) + `TLS_WATCH_FROM/TO=<frame>` to bound it
>     (otherwise the early field-entry transition spends the cap). Frame numbers are guest frames.
>   - atpc: `TLS_DUMP_AT_PC='pc,pc2:rN:len:max[:minframe]'` — fires only for **cross-chunk** entries
>     (dispatcher); intra-chunk calls are `goto` and never hit it; indirect bctrl goes through the
>     dispatcher and does.
>   - Interactive mode (`--frames` absent) `freopen`s stdout to `interactive_debug.log`; `play_trace.bat`
>     is the traced interactive launcher. `build\\recomp\\tls_runner.exe --window --minimized --novsync --fps 60`.
>   - Static: `tools/dol_static.py words/find/strfind/vtable/callers/ids`, `tools/dol_xref.py dis`.
>     `dol_static.py` reads the DOL's section table (addresses must be mapped); `find` finds a pointer
>     value in the data sections; `callers` is direct-bl only. `vtable -> RTTI -> name` names classes.
>   - The scenario handler table base 0x8074F0B0 (12-byte entries {addend, slot, handler}); size table
>     0x8074ED24; walker fn_8039CF8C; opcode 2 = fn_8039D3E0, opcode 4 = 0x8039D930, opcode 0x6E = 0x803AB328.
>     Update-function table for world+0x54E4 at 0x8078A290 (states 0..14).
>   - The natural New Game layout (with the 20-entry prefix + late poke `TLS_POKE=81169244:8:4700-5400;8116C2A4:1:4700-5400`):
>     world 0x811671C0, EventMgr 0x8115F080, request block 0x81396880 (world+0x5620), second block
>     world+0x5624, Event 403 sequence 0x8181D220, EventMgr+0x70 = 0x8115F0F0, var1(1000) 0x81169244.
>     Guards used: TLS_RETICLE_ZERO_GUARD, TLS_NODE_ZERO_GUARD, TLS_MATRIX_SET/COUNT/SLOT/CALLER_GUARD.
>
> =====================================================================
> 5. WHERE THE EVIDENCE IS
> =====================================================================
>
>   - §27cn 96-100 in this file; §91-95 for the loaded-field / Event 403 context; §62-63 for the console arc.
>   - Drivers: logs_ap/_probe_ev118.ps1, _probe_ev119.ps1 (and _probe_ev117.ps1 for the earlier run);
>     logs: logs_ap/nav_ev117.log, nav_ev118.log, nav_ev119.log, nav_ev119b.log;
>     natural play: interactive_debug.log (20 MB), logs_ap/play_trace.bat.
>   - Saves: logs_ap/keep/port_save_112B189E/ (live), logs_ap/keep/port_save_D93A5AA2/ (older natural).
>   - Console: logs_ap/keep/console_state6_clean/, logs_ap/keep/dolphin_SLSEXJ_s01.sav / .s02.sav / .s03.sav.
'''
newlines = lines[:5] + msg.split('\n') + [''] + lines[206:]
open(p, 'w', encoding='utf-8', newline='\n').write('\n'.join(newlines))
standalone = '\n'.join(l[2:] if l.startswith('> ') else (l[1:] if l.startswith('>') else l) for l in msg.split('\n'))
open(r'G:\Program\Project The Maybe(Not) Last Story\NEXT_SESSION_PROMPT.md', 'w', encoding='utf-8', newline='\n').write(standalone + '\n')
print('spliced; lines now', len(newlines))
