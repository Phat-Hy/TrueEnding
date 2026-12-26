MISSION CONTINUATION — Project The Maybe(Not) Last Story
(G:\Program\Project The Maybe(Not) Last Story — native PC recompilation of The Last Story / Wii SLSEXJ)

Work autonomously. Measure instead of guessing. Commit per logical change with the numbers in the message.
Keep the build green. **0 changes to `src/`.** Every runner launch is `--window --minimized`, one at a time.
This file is the message the previous session left; the same block is installed at the top of
`DEEPSEEK_HARNESS_HANDOVER.md`, and the evidence lives in §27cn 61-64 there.

=====================================================================
0. READ THESE, IN THIS ORDER
=====================================================================

  a. AGENTS.md §1 (renderer strategy: Aurora-first) and §4 — the standing rules still apply.
  b. DEEPSEEK_HARNESS_HANDOVER.md — **§27cn 64 first, then 63, 62, 61.13, 61** (phase 6: the event stops,
     the console's side, the request, the counter).
  c. `docs/ROADMAP.md` phase 6 row and the last change-log rows.

=====================================================================
1. STATE
=====================================================================

Runner `AA57FE31…` / DLL `5ABF3930…`, unchanged — **no source was touched, so no build and no gate is
owed**. `mission_check` PASS, tracked tree clean at `f7d0f6a1`. **Eight commits this session**
(`bf15e4ce`, `fa7335fa`, `f6fc2a04`, `6c69e7f1`, `cf28f9f9`, `ceea3339`, `ddb31a12`, `f7d0f6a1`).
**Eighteen runner runs** (`op2x`, `op2y`, `op2z`; `op4a`…`op4i`; `op5a`, `op5b`; `ev1`…`ev4`) and **three
Dolphin savestates** the player took during play (`SLSEXJ.s01/s02/s03`, copied to `logs_ap/keep/`).
`AGENTS.md` was **NOT edited — 65 232 B, at the cap**; the §0 fold (six superseded 2026-11-16 binary rows,
lines 27-32, already owned by `docs/CANONICAL_HASHES.md`) is owed **before any row is added there**.

=====================================================================
2. WHAT THE SESSION SETTLED, in short lines
=====================================================================

  (i)   **The field's own scenario-command-2 EXECUTES**: `world_startMapTransition(world, 0xFF000000, 30,
        0)` at **f4 308** (`lr = 0x8039D43C`, inside `fn_8039D3E0`'s kind-0 case) and
        `world_reloadMapTransition(world, 10, 0)` at **f4 428** (`lr = 0x8039D470`); `world+0x54F0` 1 → 2 (§61.3).
  (ii)  **Its gate is the container's own 900-pass counter**: `op 0` increments `var0(5)`, `op 0x0B` continues
        only when `var0(5) >= 900`; measured 0/30/72/140 and 840 → 0 (turnover just before f3 820). The `op 1`
        waits (50 and 30) are passed by the pump retrying once per 2 frames (§61.2, §61.10).
  (iii) **The walk's stop point is `state+0x90`** (the command a pass began): container `0x17` stopped at its
        command 1 in 40 of 40 dumps — §60.9's "reaches past `+0x1CC`" is withdrawn (§61.1).
  (iv)  **The request lands in `*(world+0x5620)`**, `world+0x54F0 = 1` (start) / `= 2` (reload): §60.9's
        "`mgr+0x70`" is withdrawn; `= 2` also comes from the engine init block, so only `= 1` is a request (§61.4, §63.1).
  (v)   **`TLS_POKE` keeps four entries** (`s_poke[4]`, `recomp/host_runner.c:1848`); the rest are dropped
        silently — read the `[Poke] armed` lines (§61.11.6).
  (vi)  **All five op-4 containers are shut in the field's normal state** (`var1(27) = 0`, `var1(290) = 0`,
        `var1(30) = 1`, phase < 26): the scene's own script cannot step its queue (§61.13).
  (vii) **The console side is readable**: `tools/dolphin_state.py` decodes a Dolphin savestate (LZ4 blocks,
        MEM1 located by the DOL's own text signature) to guest RAM. First use: the player's states (§62).
  (viii)**The console at the fade** (`s01`): flag **1**, pending `{map 0xFF000000, spawn 30}`, `+0x4C = 32`,
        `+0x74 = -9.0`, phase **10**, the same `dg004_01.sc` pool at MEM2 `0x92642568`, all op-4 closed (§62.3).
  (ix)  **The arc** (`s02`, `s03`): after the transition the block is the engine's **init** form
        (`+0x6C = 0xFF000000`, `+0x70 = 0`, `+0x54 = 10`); 8 minutes later nothing is pending and the **phase
        is 16** — the console's story walks 10 → 16 while every op-4 container stays closed (§63).
  (x)   **The console's stepper is the event module's virtual method**: vptr `0x80793508`, vtable `0x80793510`,
        **slot 9 (`0x80793534`) = `fn_8051F7D4`** → `fn_8052009C` → `world_updateMapTransition` (§64.1).
  (xi)  **The port reaches phase 10 by itself** (8/8/9/10/10…), and then at **f4 432** — the frame event 403's
        assets load — **the machine goes quiet**: the scenario walker runs **5 times** around f4 208-4 428
        (container `0x4F` at f4 368) and **never again to f9 000**; **all eight event-module entries are 0
        hits**; A presses do not unfreeze it (§64.2-4). **The port starts event 403 and never comes back.**
  (xii) **The console's task list is the port's**: `*(0x8087EE94)` holds the same three tasks in all three
        savestates as the port reports (`up=0x80570CFC` / `vt 0x807790B0`, `up=0x80363DBC`, `up=0x803646C4`, the
        last two `vt=0`) — so the event is not a registered task; it runs inside one of these per-frame updates.

=====================================================================
3. WHAT TO DO FIRST — WHY DOES THE MACHINE GO QUIET AT f4 432?
=====================================================================

  (a) **Name the consumer of the field pump.** `fn_80398704` has **no direct caller**; its address appears once
      in data, at **`0x8078B138`**, in the table `{0x80394320, 0x80394BA4, 0x80398704, 0x8039BC6C}` (0x8078B130).
      The three task updates sit in a static table at **`0x80790070`** as `{fn, 0, -1}` triples. Hook the three
      updates (`0x80570CFC`, `0x80363DBC`, `0x803646C4`) either side of f4 432 and see which of them stops —
      and whether the one that calls `fn_80398704` is the one that stops.
  (b) **Hook the event's own start.** The request that pulls `ev0403_en.u16` at f4 432 is in the run's log
      (`[ResLoad] f=4432 req=0x80BD3840 ptr=0x927433E0 size=0x182E name='event2/dungeon/dg004/ev0403_en.u16'`);
      `TLS_RES_LOAD_PROBE=1` plus `TLS_DUMP_AT_PC` on the resource request call site names the caller, and that
      caller is where the event begins. The event module is `0x8051B000-0x80521000`; its object vptr is the
      static `0x80793508`.
  (c) **Compare with the console at the same phase.** `s01`/`s02` are at phase 10 with the event live and hold
      the whole guest RAM at the same addresses the port's probes read: `tools/dolphin_state.py <sav> --summary`
      reads the transition block; `--read 0x…:len`, `--u32`, `--str` read anything else. If the port's event
      never runs, the console's event state at phase 10 is the target to copy.
  (d) **The cheap controls**: the port's phase at f5 000-f8 600 reads 10 (the poke window ended at f2 400); the
      walker is called 5 times at f4 208-4 428 and zero times after — if a probe shows the walker back, check
      whether the phase leaves 10 (container `0x63` at `0x923D12B0`, gate `== 10`, writes 11 at its command 0).

=====================================================================
4. DO NOT
=====================================================================

  * Do not re-run the cursor probes or the phase-26 pokes: the walk's stop point is `state+0x90` and a phase
    above 16 switches the field's own script off (§61.11) — the phase has to be walked there.
  * Do not read `+0x138` as a cursor, `state+0x90` as a running command, or `world+0x70` as the transition
    request (§61.1, §61.4). Take the state from `r3`/`r15` and the world manager from `*(0x8087F430)`
    (heap: 0x811671C0 in the port, **0x81293400 on the console** — addresses are not constants).
  * Do not read `world+0x54F0 = 2` as "reload pending" without the block: the engine init writes 2 as well
    (§63.1). Only `= 1` is unambiguous.
  * Do not put more than **four** entries in `TLS_POKE` (or four ranges in `TLS_MEM_DUMP_BIN`); the rest are
    dropped silently (§61.11.6).
  * Do not quote the dispatcher as "every frame" without its window and gaps (rule cxxxii).
  * Still do not re-run `RELEASE_STRAIGHT=12`, the six wall-end arms, `HOLD=300`, `nav_place1`/`nav_place2`,
    another drive6 or rail draw, or `--fps 14` as a seed lever (§27cn 43-52).
  * Do not add a row to `AGENTS.md` before the §0 fold.

=====================================================================
5. THE INSTRUMENTS THAT WORK
=====================================================================

  * **Console side**: `tools/dolphin_state.py <sav> [--summary] [--u32 ADDR] [--read ADDR:LEN] [--str ADDR]
    [--raw OUT] [--dump-mem1 OUT] [--dump-mem2 OUT]`; readers `logs_ap/_dolphin_read{,2,3}.py`,
    `_dolphin_arc.py`. Savestates are **big-endian guest RAM**; slot copies in `logs_ap/keep/dolphin_SLSEXJ.s0*.sav`.
  * **Port probes**: `logs_ap/_probe_op2x/op2y/op2z/op4a…op4i/op5a/op5b/ev1…ev4.ps1` — two pokes
    (`81169244:8:1500-2400;8116C2A4:1:1500-2400`), `TLS_DUMP_AT_PC`, `TLS_MEM_DUMP_BIN`, `TLS_RES_LOAD_PROBE=1`.
  * **Offline scene**: `logs_ap/_sc_ops.py` (228 containers, conditions, command streams; needs the pool dumps
    re-copied from `logs_ap/keep/` into `build/recomp/`), `_entries_census.py` (entry table → resolved ids),
    `_steps_read.py` (step vector, 12-byte records), `_op_stop2.py`, `_xref_range.py` (lis+addi → target
    range), `_sym_lookup.py`.
  * Formats: **dumps and all guest memory are BIG-endian**; `TLS_POKE=<addr>:<value>:<from>[-<to>]` values are
    **HEX**; `TLS_DUMP_AT_PC` pc list up to 8, addr `r3..r9` or literal, minframe optional; `TLS_MEM_DUMP_BIN`
    4 ranges × 64 KB × 8 frames.

=====================================================================
6. RULES THIS SESSION ADDED (§27cn 61-64)
=====================================================================

  (cxliv) A walk's stop point is a state field (`state+0x90`), not a container cursor.
  (cxlv)  "The walk reaches past it" is a claim about execution, and it needs the stop point.
  (cxlvi) A wait is an op whose handler sets `out+4 = 1`; the pump's resume handler (table `0x8078A80C`) is
          what carries the walk past it — two different functions, only ops 1/5/0x3E have entries there.
  (cxlvii) A request that is written and never stepped is a queue, not a transition.
  (cxlviii) A script's own timer can be the gate: 900 passes is 1 800 frames, and a poke that only sets the
          phase does not shorten it.
  (cl)    `TLS_POKE` holds four entries and `TLS_MEM_DUMP_BIN` four ranges; the rest are dropped silently.
  (cli)   A console state is read from a Dolphin savestate, not from a screenshot.
  (clii)  The same request can be pending on both sides with only the consumer differing; `+0x4C` advancing
          past the setter's 1 and a non-zero `+0x74` are the tell.
  (cliii) A phase number is not a story state.
  (cliv)  A transition's after-state is the *init* block, not a zeroed one — compare `+0x6C`/`+0x70`.
  (clv)   The console's phase advances without any transition.
  (clvi)  The scene's ladder and the event's machine are different systems.
  (clvii) "The field is frozen" has a measurable shape: the walker's call count goes to zero.
  (clviii) A resource load is not an event: `ev0403_en.u16` loading proves the request, not the run.

=====================================================================
7. FILES
=====================================================================

  * Dossier: §27cn **61** (the request + the counter), **62** (the console's state at the fade), **63** (the
    three-state arc), **64** (the event module and the machine going quiet).
  * New tool: **`tools/dolphin_state.py`**. Savestates: `logs_ap/keep/dolphin_SLSEXJ.s01/s02/s03.sav` (+
    `dolphin_state_raw.bin`).
  * Drivers: `logs_ap/_probe_op2x/op2y/op2z.ps1`, `_probe_op4a…h.ps1`, `_probe_op5a/5b.ps1`,
    `_probe_ev1…ev4.ps1`; readers `_op2x_state.py`, `_op2x_world.py`, `_sc_ops.py`, `_op_stop2.py`,
    `_sym_lookup.py`, `_entries_census.py`, `_steps_read.py`, `_xref_range.py`, `_dolphin_state.py`,
    `_dolphin_read{,2,3}.py`, `_dolphin_arc.py`.
  * Logs: `logs_ap/nav_op2x.log`, `nav_op2y.log`, `nav_op2z.log`, `nav_op4a…i.log`, `nav_op5a/5b.log`,
    `nav_ev1…4.log`.
  * Runner `AA57FE31`, DLL `5ABF3930`.
