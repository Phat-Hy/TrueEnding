MISSION CONTINUATION — Project The Maybe(Not) Last Story
(G:\Program\Project The Maybe(Not) Last Story — native PC recompilation of The Last Story / Wii SLSEXJ)

Work autonomously. Measure instead of guessing. Commit per logical change with the numbers in the message.
Keep the build green. **0 changes to `src/`.** Every runner launch is `--window --minimized`, one at a time.
This file is the message the previous session left; the same block is installed at the top of
`DEEPSEEK_HARNESS_HANDOVER.md`, and the evidence lives in §27cn 57-58 there.

=====================================================================
0. READ THESE, IN THIS ORDER
=====================================================================

  a. AGENTS.md §1 (renderer strategy: Aurora-first) and §4 — the standing rules still apply.
  b. DEEPSEEK_HARNESS_HANDOVER.md — **§27cn 58 first, then 57, 56, 55, 54** (the scenario-dispatch chain).
  c. `docs/ROADMAP.md` phase 6 row and the last change-log rows — where phase 6 stands.

=====================================================================
1. STATE
=====================================================================

Runner `AA57FE31…` / DLL `5ABF3930…`, unchanged — **no source was touched, so no build and no gate is
owed**. `mission_check` PASS, tracked tree clean at `c106ed0f`, no `tls_runner` alive, 4 commits
(`4fe240b6`, `d0973d82`, `792cc2a5`, `c106ed0f`). **Twelve runs were taken, all with no build and no
gate**: nine probe runs for §57 (five killed early once their sampling shape was proved wrong — kept,
because a sampling interval is part of a negative) and the three causal runs of §58 (`slot10`, `tree1`,
`tree2`). Every dispatch run proves its own caller by `lr` (`0x803996E0` = the scenario walker,
`0x80398D84` = the field pump in `fn_80398704`).

**`AGENTS.md` was NOT edited: it sits at 65 232 B, at the cap** — the fold it needs (§0's six superseded
2026-11-16 binary rows, lines 27-32, which `docs/CANONICAL_HASHES.md` already owns) is still a session of
its own; **do that fold before adding any row.**

=====================================================================
2. WHAT THE SESSION SETTLED, in seven lines
=====================================================================

  (i)   **The cursor is NULL at the walker's dispatch — 9 of 9 samples, two runs** (`cursor5` f1 355;
        `cursor5d` f2 020, f2 905 ×5, f2 907, f2 909), with real containers handed over
        (`0x923C7CE4` eid 2, `0x923E02AC` eid 118, `0x923E0ACC` eid 123, `0x923E2410` eid 130) and
        `state+0xA4` (the walker's step word) 0 every time (§57.2).

  (ii)  **And that is structural, not accidental**: the walker's slot-flag and `state+0xF4` tests sit
        inside the **`container+0xC == 0`** branch (`0x803993AC`/`0x803993B8` → `.L_80399530`'s 1/8/6/2
        switch); **every container the field dispatches is header-mode 2**, the three scenario-command-2
        containers included — so **§53's "route into the box" is withdrawn** and §54's "three conditions"
        describe a path the field never takes (§57.3).

  (iii) **The gate is the loaded-script registry at `state+0x80` — proved causally**: `TLS_POKE` set
        slot 10's step word to 0 **and** swapped entry 10's own `+0x28` array word 0 from `0x17` to
        `0xD5` (a loaded id), and **from f2 079 the walker dispatches `0x923E2410` twice per pass — once
        with `state+0xA0 = 13` (entry 10's eid) and once with 130**; the run's eid set is
        `{2, 13, 118, 123, 130}`, the pre-poke pass has only the old set, and the pokes persisted (§58.3).

  (iv)  **The dispatcher is event-driven, not per-frame**: 709 calls over **f1 027-3 459**
        (609 × `0x923E2410`, 613 from the walker), inter-dispatch gap widening
        **2 → 9 → 15 → 21 → 31 → 56 → 123 → 222 → 548** frames, **none after f3 459 in that window and
        none in f6 000-8 100 in another run** — §55's "once per frame" is the opening-event window (§57.5).

  (v)   **The state object's address is not a constant**: `0x815C16C0` in most runs, **`0x815C16E0` in
        one**, and a literal dump address silently reads the object's `-0x20` (§57.1). Take it from
        `r3`/`r15`.

  (vi)  **The registry is a map rooted at a static seed node `0x809EDD00`** (key word at `+0xC` = 1,
        value `+0x10` = `0x730`, right child `0x80A6D060`), byte-identical at f1 361/1 600/2 500/3 300;
        the container is `*(state+0x64 + f(sid)*4) + node+0x10` (`0x80399374`-`0x80399398`), consistent
        with `state+0x64 = 0x923C71E0` and eid 2's container at `+0xB04` (§58.4).

  (vii) **The field's own container `0x923E2410` is id `0xD5`, mode 2, 4 commands** (`0x17/0x44/0x00/0x45`),
        and it is **entry 129's** script id — the only `0xD5` container in the 0x92380000 arena; the
        container chain continues **past §53's `0xD1`** (`0xD4` at `0x923E231C` ends exactly at
        `0x923E2410`, `0xD6` starts at `0x923E2560`), so §53's 211-container chain was one segment, not
        the whole set.

=====================================================================
3. WHAT TO DO FIRST — ENUMERATE THE REGISTRY, THEN NAME ITS SOURCE
=====================================================================

  (a) **Walk the tree.** Root `*(state+0x80)` = `0x809EDD00` (static seed, key 1), right child
      `0x80A6D060`; dump the node regions with `TLS_MEM_DUMP_BIN` (4 ranges × 8 frames) at f2 163 and
      f6 000 and decode `+0xC` (key = script id) and `+0x10` (value) — that is the **loaded-id set** that
      decided entry 10's fate. **The nodes are heap: take the root from the run's own state (an `r3`
      dump) and do not trust a literal node address until it is shown stable across two runs.**

  (b) **Decode `scenarioData`'s `{count, pointer}` tables** — `+0x88` = 58 @ `0x816270F0`, `+0x90` = 9 @
      `0x8162BB70`, `+0x98`/`+0xA0` = 323 each (@ `0x8163F2D0` / `0x81649AB0`), `+0xAC` = 1198,
      `+0xB8` = 646, `+0xC0` = 4, `+0xC8` = 2, `+0xF0` = 8, `+0x100` = 22, `+0x110` = 13 — and test
      **which one lists `{0x03, 0xC8, 0xD1, 0xD5}` but not `{0x17, 0x4F, 0x6F}`**; that names where
      "loaded" comes from.

  (c) **Static.** Find the insert into the tree (who writes `state+0x80`'s root or links nodes; the
      walker's search is `0x80399304`-`0x80399354`) — the loader is the story's real gate.

  **Secondary path, unchanged**: crack the LZ (§53.8 says where it stops) and read `preload/na000_00.pk`
  offline — that answers the `FF000000` question statically and needs no run.

=====================================================================
4. DO NOT
=====================================================================

  * **Do not re-run the cursor probes** — §57 answered them (NULL, 9/9). Specifically **do not sample a
    dispatch window with `minframe` alone or with `TLS_DUMP_AT_PC_EVERY=<n>`**: 242 frame-modulo samples
    caught the dispatcher **zero** times because the guest's scripting tick is slower than the host frame
    and phase-locked away from the modulus; sample by **dispatch index** (`max`, `minframe 0`) or on a
    frame a previous run proved.
  * **Do not use a literal state address** (it moves, §57.1).
  * **Do not repeat box2-box5's pokes or the 3000-unit box** (§54's box is not the gate) and **do not
    read `slot10` as a positive** — it is the negative control: slot at 0, id not loaded, nothing
    dispatched.
  * **Do not arm a poke through `shot_arm`** (it scrubs `TLS_POKE`, and its `-ArmEnv` splits on the poke's
    own `;`) — use a `shot_arm`-less launcher, **delete the three save files first** (the exact deletion
    is §54.3a), and **always verify a poke persisted** with `TLS_MEM_DUMP_BIN` before believing its
    consequence.
  * **Do not quote the dispatcher as "every frame" without its window and gaps** (rule cxxxii).
  * **Do not name state offsets without their object** (rule cxxvii) — `+0xE4`/`+0xE8` belong to
    `scenarioData`, and the *state's own* `+0xE8` reads `0x191` (401) during the event.
  * Still do not re-run `RELEASE_STRAIGHT=12`, the six wall-end arms, `HOLD=300`, `nav_place1`/
    `nav_place2`, another drive6 or rail draw, or `--fps 14` as a seed lever (§27cn 43-52), and do not
    quote a walk without its **driven** frames.

=====================================================================
5. THE INSTRUMENTS THAT WORK
=====================================================================

  * **The `r3`-anchored state dump**: `logs_ap/_probe_cursor5.ps1` (PC `8039CF8C`, `r3`, len `0x140`,
    `max`, `minframe`) + **`logs_ap/_cursor_dump.py`**, which prints
    `+0x88/+0x8C/+0x90/+0x94/+0x9C/+0xA0/+0xA4/+0xF4/+0xFC/+0x100/+0x104/+0x12C` **by name**, reads the
    base from the dump's own file name, and computes the slot index.
  * **The dispatch census**: `logs_ap/_probe_cursor4.ps1` (`8039CF8C:r4:4:2000:0`, no cadence) — 709
    dispatches in 2 800 host frames, cheap and un-phase-locked.
  * **The causal pair**: `logs_ap/_probe_slot10.ps1` (one poke + `r4` census + slot persistence at four
    frames) and **`logs_ap/_probe_tree1.ps1`** (two pokes, `r3` dump of `0xC0` so `+0xA0` is inside it,
    eid readback). `logs_ap/_probe_tree2.ps1` for a static region at four frames.
  * **Data**: **`logs_ap/_cur_entry.py`** (entry → own `+0x28` → sid, with a full container parse of the
    arena, and the eid/container join), `_join2.py`, `_op2inv.py`, `_approach.py`.
  * **`TLS_MEM_DUMP_BIN="<addr>,<len>[,<f1:f2:…>][;<range2>…]"`** = up to 4 ranges of ≤ 64 KB × 8 frames;
    **`TLS_DUMP_AT_PC="<pc>[,<pc2>…]:<addr|r3..r9>:<len>:<max>[:<minframe>]"`**;
    **`TLS_POKE=<hexaddr>:<hexvalue>:<from>[-<to>]`** with `;` between pokes; **dumps and all guest memory
    are BIG-endian.**

=====================================================================
6. RULES THIS SESSION ADDED (§27cn 57-58)
=====================================================================

  (cxxix)   **A test inside a branch is evidence only for that branch** — the cursor test lives in
            `container+0xC == 0`, and no container the field dispatches has that mode.
  (cxxx)    **An object's address is not a constant** — the scenario state was `0x815C16C0` in one run and
            `0x815C16E0` in another; take it from `r3`/`r15`.
  (cxxxi)   **Step 0 is not a dispatch** — the slot word selects a script id from the entry's own array and
            that id must be in the registry.
  (cxxxii)  **"Every frame" is a window property** — a dispatcher measured over an event burst is not a
            per-frame dispatcher; state the window and the gaps.
  (cxxxiii) **A gate can be proved by supplying the missing input** — poking a loaded id into the entry's
            array turned a negative into a positive without a walk.
  (cxxxiv)  **A poked value must be observable in the game's own field** — `state+0xA0` separated the new
            dispatch (13) from the old one (130) on the same container.

=====================================================================
7. FILES
=====================================================================

Logs (§57-58): `logs_ap/nav_cursor4.log` (709 dispatches, r4 census + the frame/gap record),
`nav_cursor5.log`, `nav_cursor5d.log` (the cursor samples), `nav_slot10.log`, **`nav_tree1.log`** (the
eid-13 proof), `nav_tree2.log` (the registry region), and the missed shapes
`nav_cursor1/1b/2/3/5b/5c.log`.

Dumps (git-ignored) under `build/recomp/`: `atpc_8039CF8C_*_815C16C0.bin`,
`memdump_f{1500,2050,2500,3400}_81842028_C.bin`, `memdump_f{1600,1900}_809A0960_4.bin`,
`memdump_f{1361,1600,2500,3300}_809EDD00_200.bin`, plus §53-56's `memdump_f*.bin` for 0x9238..0x9241,
0x809A and 0x81642F90.

Drivers `logs_ap/_probe_cursor1/1b/2/3/4/5.ps1`, `_probe_slot10.ps1`, `_probe_tree1/2.ps1`; readers
`logs_ap/_cursor_dump.py`, `_cur_entry.py`. Runner `AA57FE31`, DLL `5ABF3930`.
