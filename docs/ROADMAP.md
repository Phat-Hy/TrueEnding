# ROADMAP — from here to a finished port

**This is the blueprint. `AGENTS.md` §0 carries the one-sentence objective and the current position;
this file says what "finished" means and what has to happen, in order, to get there.**
If a session does not know what to do next, the answer is in §3 (the phase table) and the phase that
is marked **NEXT**.

---

## 1. Definition of done

The port is **finished** when, on the target laptop, with the retail USA disc image as the only input:

1. **The whole game runs**: Boot → Strap → Title → New Game → every chapter → credits, with no hang,
   no wedge and no placeholder — the story entry chain (`0x8036F5D8`) executes and the game advances
   between chapters on its own. *(Today: nothing past the first field has ever been executed.)*
2. **At playable speed**: **≥ 30 fps in the field**, measured by `tools/speed_report.ps1` on a
   `--window --minimized --novsync` run, with the guest **not** cut off by the 321 000-block cap.
   *(Today: 8.9 fps aurora / 18.0 fps fallback, cap hit every frame.)*
3. **Picture parity with Dolphin** at every milestone the gate covers, with the references recorded
   deliberately and reproducible on an idle host. *(Today: two frames, green.)*
4. **Complete I/O**: keyboard/gamepad, save and load through the game's own NAND path, audio
   streaming, and window/fullscreen behaviour a player would expect.
5. **`src/` untouched by the port** — the port is `recomp/`, `tools/`, generated chunks and the
   Aurora fork, always.

---

## 2. Where we are (2026-11-14, AP-BT) — the measured baseline

| dimension | state | evidence |
|---|---|---|
| guest execution | all 459 chunks of the retail DOL run natively | 472 objects, `tls_runner.exe` `17BFAC11…` |
| picture | **gate green**, 2 reference frames + structural checks | PASS attempt 1, handover 1 680 (`logs_ap/gate_apbt_instr.log`) |
| field speed | **8.9 fps** aurora / **18.0 fps** fallback | `tools/speed_report.ps1` on `logs_ap/perf/eb_A1_aurora.log` / `eb_B1_layer.log` |
| field budget | CPU 48-58 ms + Gfx 52-70 ms = **112-127 ms** | same |
| guest cost | 48-58 ms at the 321 000-block **cap** = 150-181 ns/block | `[Runner] Frame … blks` lines |
| present | **readback 5.2-31.5 ms + blit 11.7 ms** per present | `TLS_PRESENT_SPLIT=1`, §5j |
| functional reach | Boot → Title → New Game → **first field only** | README; the gate's own sequence trace |
| assets, toolchain, DLL | reproducible and self-contained in this folder | `docs/CANONICAL_HASHES.md`, `tools/mission_check.ps1` |

---

## 3. The phase table

Each phase has **one measurable exit criterion**, because this project's failure mode is a
plausible-sounding change that moves no number. Phases are ordered by dependency and by
milliseconds-per-session.

| # | phase | exit criterion (measurable) | cost | blocked by |
|---|---|---|---|---|
| **0** | **keep the gate green** | `tools/mission_check.ps1 -Gate` PASSes; 1 680 handover; both hashes unchanged | every session | — |
| **1** | **NEXT — AP‑CB Stage 2: shared-texture present** | field total **≤ 100 ms** and the present's readback **gone** from `TLS_PRESENT_SPLIT`; picture within ±1 LSB, re-record taken; gate PASS attempt 1 | 1-2 sessions | nothing — plan in `docs/STAGE2_PLAN.md` |
| **2** | **merge track‑b's landed wins** (cached blit, dirty-page resync, bulk tap, dispatch gate) | field total **≤ 80 ms**; gate PASS attempt 1 at unchanged references (all four were gated on track‑b) | 1 session | stage 2 first (its blit supersedes the cached one) |
| **3** | **price aurora's own GPU work** | a per-draw / per-vertex cost in ms, and the top-5 cost drivers named | 1 session | stage 2 (its split shows what is left) |
| **4** | **the guest's real per-frame demand** | the block count at which the guest yields *naturally*, and where it waits | 1 session | — (the 321 000 cap is a ceiling, not the demand) |
| **5** | **guest CPU: get from ~48 ms toward ~20 ms** | field CPU ≤ 30 ms with the same picture; gate PASS attempt 1 | 3+ sessions | stage 4 (you must know the demand before optimising it) |
| **6** | **functional reach: enter the story chain** | the gate's sequence trace shows `0x8036F5D8` entered and Chapter 1's story sequence running | 2+ sessions | stage 5 (at 10 fps the field is testable, not playable) |
| **7** | **progression: chapter 1 → 2 → end** | the sequence trace passes each chapter boundary; a recorded reference frame per chapter in the gate | multi-session | stage 6 |
| **8** | **content parity sweep** | every GX-semantics class named in `AGENTS.md` §1 verified against a Dolphin capture at the frames that exercise it | multi-session | stage 7 |
| **9** | **I/O completeness** | save → reload → continue in one run; gamepad + keyboard; audio stream at the right rate; no focus theft | 2 sessions | stage 7 |
| **10** | **the 30 fps gate** | `tools/invariant.ps1` gains a speed assertion (`-MaxFieldMs 33.3`) and PASSes it in the field | 1 session | stages 1-5 |

**Critical path: 1 → 2 → 4 → 5 → 6 → 7.** Stage 3 is parallel; 8-10 follow the story.

---

## 4. The two big unknowns, stated as unknowns

* **The guest's cost is code-shape, not flags** (§11 of the dossier): inlining the memory accessors
  bought 5.5 %, `-O2` on the chunks *lost* 9 %, the dispatcher is 2 %. What is left is the generated
  code itself — per-instruction `ctx->gpr[]` traffic, flag helpers, block entry through a 4 096-entry
  switch. **The lever is direct-threaded exits and register caching in the emitter**, which is a
  DolRecomp change (`tools/dolrecomp_patches/`) plus a full re-lift and a gate re-record. It is the
  largest single engineering item in the project and it is the only path from 18 fps to 60.
* **How much of the game actually runs is unmeasured.** The story chain has never been entered, so
  everything past the first field is an assumption. Phase 6 is therefore an *investigation*, not a
  known-cost task: it starts by re-running the field with the sequence trace on and naming the first
  function that never returns where it should.

---

## 5. How this file stays true — the living-document contract

**This roadmap is not a plan, it is the current plan.** It is updated *in the session that changes
reality*, not in a later one — otherwise the next session inherits a false plan and re-derives what
the file already knew.

**Update it when any of these happens, in the same session:**
* a phase **lands** → move it to "done" in §3 with its measured number, and add a §6 entry;
* a phase's **cost or exit criterion turns out wrong** → edit that row and say what the measurement
  was that moved it; **never delete a row** — strike it (`~~…~~`) and explain beneath it, because a
  wrong estimate is evidence too;
* a **new dependency or blocker appears** → add it to the row's "blocked by" and, if it is not in the
  table yet, add a row;
* a **number in §2 changes** (speed, picture, reach) → update §2 and `AGENTS.md` §0's table together,
  then run `pwsh tools/mission_check.ps1 -Gate`;
* **anything "comes up" that the plan did not anticipate** → §4 is for unknowns; a surprise that
  changes the order of the work belongs in §3 as a row, and a surprise that changes what "finished"
  means belongs in §1.

**Two rules that make the log useful rather than decorative:** append, do not rewrite; and every
entry names the binary (`docs/CANONICAL_HASHES.md`), the phase it touched, and the measurement that
justifies the change. `tools/mission_check.ps1` fails if this file and `AGENTS.md` §0 disagree about
the baseline, or if no phase is marked **NEXT** — so the two documents cannot drift silently.

---

## 6. Change log (append-only)

| date | phase | change | why |
|---|---|---|---|
| 2026-11-14 | — | **file created**, ten phases, critical path 1→2→4→5→6→7 | the project had measurements and a gate but no plan to a finished port |
| 2026-11-14 | 0 | gate re-established: assets restored via `DolphinTool`, PASS attempt 1 twice (runner `7CD3FF41`, then `17BFAC11`) | the "damaged image" verdict was withdrawn (§5i); work could restart |
| 2026-11-14 | 1 | **stage 2 pre-flighted, not started**: prize measured (17-43 ms per present), re-record approved, DLL rebuild proven picture-neutral, touchpoints verified | makes the next session execute instead of research |
| 2026-11-14 | 4 | added as a phase (the guest's real per-frame demand) | the 321 000-block figure is a cap, and no plan can size phase 5 without the demand |

