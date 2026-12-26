MISSION CONTINUATION — Project The Maybe(Not) Last Story
(G:\Program\Project The Maybe(Not) Last Story — native PC recompilation of The Last Story / Wii SLSEXJ)

Work autonomously. Measure instead of guessing. Commit per logical change with the numbers in the message.
Keep the build green. **0 changes to `src/`.** Every runner launch is `--window --minimized`, one at a time.
This file is the message the previous session left; the same block is installed at the top of
`DEEPSEEK_HARNESS_HANDOVER.md`, and the evidence lives in §27cn 61-65 there.

=====================================================================
0. READ THESE, IN THIS ORDER
=====================================================================

  a. AGENTS.md §1 (renderer strategy: Aurora-first) and §4 — the standing rules still apply.
  b. DEEPSEEK_HARNESS_HANDOVER.md — **§27cn 65 first, then 64, 63, 62, 61** (the event is
     `Event::Sequence`, the field is waiting on `op 0x25`, and the main thread is spinning in a
     `GXSetArray` list walk).  §64's "event module" attribution is **withdrawn**.
  c. `docs/ROADMAP.md` phase 6 row and the last change-log rows.

=====================================================================
1. STATE
=====================================================================

Runner `AA57FE31…` / DLL `5ABF3930…`, unchanged — **no source was touched, so no build and no gate is
owed**. `mission_check` PASS, tracked tree clean at `fb37726e` (the handoff commit is one ahead).
**Eight runner runs this session** (`ev5`…`ev12`), all `--window --minimized`. No new
Dolphin savestates; the three player states `s01/s02/s03` are the previous session's. **No new files in
`src/`.** `AGENTS.md` was **NOT edited — 65 232 B, at the cap**; the §0 fold (six superseded 2026-11-16
binary rows, lines 27-32, already owned by `docs/CANONICAL_HASHES.md`) is owed **before any row is added**.

=====================================================================
2. WHAT THE SESSION SETTLED
=====================================================================

(i) **The field pump is reached through the root node tree, not a task update.** `fn_80398704`
(`GameEventScript` vtable slot `+0x10`) is called by `fn_800D2868` at `0x800D28F8` (`lr = 0x800D28FC`);
`fn_800D2868` is called by `fn_800D2494`; the main-loop root call is `fn_800D2494(0x80B8DCC0)` with
`lr = 0x80479C68`.  `ev6` shows it every second frame through f4 435.  The three TaskManager callbacks
`0x80570CFC` (twice a frame), `0x80363DBC`, `0x803646C4` are also running every frame through f4 435.
**All of them stop together after f4 435**; one lone `fn_800D2494` runs at f8 009 (`ev6`) / f8 010 (`ev7`).
So no single task update is the thing that stops.

(ii) **The field script is waiting on `op 0x25`, not frozen.** `state+0x90 = 0x923CE938` =
scene pool `0x923C71E0 + 0x7758` = **container `0x4F`, command 14 (`op 0x25`, handler `fn_803A1B20`)**.
The handler ran exactly once at f4 429 (`lr = 0x8039D138`), looking up event id `0x193` (403), and the
cursor stayed there through f6 000.  This is the event wait/run command; the field will resume when the
event ends.  `ev7`: `fn_803A1B20` 1 hit; `fn_8047F580`, `fn_8054FBCC`, `fn_805406A4` 0 hits.

(iii) **The event 403 object is `Event::Sequence`, vptr `0x807943e0` (NOT `0x80793508`).**  In the port
it is at `0x8181D220`: `+0x190 = 0x193`, `+0x194` **5 at f4 428, 6 at f4 430**, `+0x38` 0x26 -> 0x22,
`+0x98` 0x10000000 -> 0x501A0000 -> 0x50120000.  `EventMgr+0x70` goes `0 -> 0x8181D220` by f4 432 and
`EventMgr+0x1E78` `0 -> 1`.  The vtable's update slot `+0x10` is **`fn_8053F114`**, hit once at f4 435;
the event stays state 6 through f4 700.

(iv) **The old "event module" vptr `0x80793508` is `NewCampPartsMapSelect`.** Vtable `0x80793510`,
slot 9 `0x8051F7D4`; AP-AR (§16697-16830) already named it and measured **zero instances** in a
Chapter-1 capture.  `ev4`'s eight 0-hit probes (the `0x8051…` entries) are therefore **not evidence about
event 403** and are withdrawn as such.  The class the savestate actually holds for event 403 is
`Event::Sequence`: console 403 at `0x931ff3c8` is state **5** in `s01` (flags 0x26, `+0x98 = 0x10000000`),
**10** in `s02` (flags 0x22, `+0x98 = 0x50020000`), and **5** again in `s03`.  The console walks
5 -> 6 -> ... -> 10; the port reaches 6 and stalls.

(v) **The main thread is spinning, not asleep, in `atn_Reticle_updateDraw`.**  From f4 440 the frame-end
PC is **`0x8009E030` (`atn_Reticle_updateDraw+0x1D0`)**.  `fn_8009DE60` walks `r26 = *(record+0x1C)`
as 12-byte `{attr, ptr, stride}` records, calling `GXSetArray` (`fn_80613910`) and advancing `r26 += 0xC`
until the first word is `0xFF` (`0x8009E01C`-`0x8009E038`).  At f4 420 it processed 76 records / 324 GX
arrays; at **f4 437** it processed **413 records / 2,586 GXSetArray calls** before the 3,000-hit cap.
The first bad triple after record `0x80D2D068` was **`{0, 0x98000000, 0}`**, then `{0, 0xFF000000, 0}`,
`{0, 0, 0x20}`, ... and never a `0xFF`.

(vi) **The record's list pointer is zeroed at f4 437; the lists themselves are valid.**  Record
`0x80D2D068` +0x1C (`0x80D2D084`) is `0x91D9AA40` at the start of f4 420-4 437.  A watch on that word
shows the normal per-frame cycle `0x91D9AA40 <-> 0x9292A360` at blocks `0x8009D9B0` / `0x8009DA40`
(`atn_Model_drawMeshNode`, i.e. `fn_8009D58C`) from f4 416 to f4 433, then at **f4 437**
`0x91D9AA40 -> 0x9292A360 -> 0`; by the f4 438 frame-start dump it is **0** (and `+0x38` is 0).
`ev10` / `ev12` prove **both** `0x91D9AA40` and `0x9292A360` are valid GXSetArray lists with `0xFF`
sentinels at every sampled frame.  The zero list pointer makes `fn_8009DE60` read from address 0; the
function has no zero guard.  The main thread is starved in this loop, which is why node, event and task
updates stop; the one node update at f8 009/f8 010 is when the loop yields once.

(vii) **The zero's source is inside the builder.**  The watched write is first seen at block
`0x8009DA40`, after `fn_800C258C` at `0x8009DA34`.  At `0x8009DA24` the value is loaded from
`*(r24+0x5C)`; when that is zero, `fn_800C258C` tests a point against an object's `+0xD0` box and returns
0 when it is outside.  We have not yet separated (a) an event invalidating the reticle target, (b) the
phase-forced port path leaving the HUD target in an invalid state, or (c) a port bug in the builder.

=====================================================================
3. WHAT TO DO FIRST — WHY IS RECORD+0x1C ZEROED AT f4 437?
=====================================================================

  (a) **Name the zero source.**  Probe `fn_8009D58C` entry (`r3/r4/r5`, the builder) and
      `fn_800C258C` entry / return around f4 437, plus `*(r24+0x5C)`.  At `0x8009DA40` the result is either
      `*(r24+0x5C)` or `fn_800C258C`'s return.  Decide whether the zero is a legitimate "target not in
      the box" that should skip/remove this record, a state difference caused by the phase pokes, or a
      port bug.  The builder is `fn_8009D58C` / `atn_Model_drawMeshNode`; the record is 0x4C bytes and
      its `+0x1C` is the GX array list head.

  (b) **The cheapest causal test is a guard, not a poke.**  In a gated test build, make
      `fn_8009DE60` treat `r26 == 0` as an immediate return, or make the builder not pass a record whose
      target is invalid.  If event 403 then leaves state 6 and reaches **10**, and the field script's
      `state+0x90` advances past command 14, the HUD list is the only blocker.  A frame-level `TLS_POKE`
      cannot do this cleanly: the zero is written inside the same host frame and `r26` was already loaded
      at function entry.  Until that build exists, do not claim the event can proceed.

  (c) **Compare with the console at the same event state.**  There is no savestate at Event::Sequence
      state 6; `s01` is state 5 and `s02` is state 10.  The console's `HUD+0x958` active reticle count is
      **0** at both s01/s02 frame starts (it is cleared at the snapshot), so a mid-frame capture or a new
      state-6 savestate is needed.  The console HUD manager is `0x80D20FE0` in those saves; the port's HUD
      manager is a different heap address — compare fields and classes, not addresses.

  (d) **After the guard.**  Probe `fn_8053F114` again and the field script's `state+0x90`; expect event
      403 state 6 -> 7 -> 8 -> 9 -> 10, then `op 0x25` to continue.  Then watch `world+0x54F0` and
      `world_updateMapTransition` (`0x8036F268`).  This is the first time the event update can actually
      be followed past state 6; do not assume the transition will still be the next blocker.

=====================================================================
4. DO NOT
=====================================================================

- Do not treat `0x80793508` / `0x8051F7D4` / the `0x8051B000-0x80521000` region as event 403.  That is
  `NewCampPartsMapSelect`, a camp/map-select UI; the active event is `Event::Sequence` (`0x807943e0`).
- Do not re-run the phase-poke family as a first step: the two pokes from session 47 already produce
  phase 10 and Event::Sequence state 6.
- Do not put `fn_800D2868` in a long `TLS_DUMP_AT_PC` list: it is ~74 hits per node update and consumed
  `ev5`'s 2,400-hit cap inside f4 200-4 230.
- Do not use frame-level `TLS_POKE` to repair `record+0x1C` in-flight: the zero and the list walk occur
  inside one host frame.
- Do not read `world+0x54F0 = 2` as "reload pending" without the block; the engine init writes 2.
- Do not put more than **four** entries in `TLS_POKE` (or four ranges in `TLS_MEM_DUMP_BIN`); the rest
  are dropped silently.
- Still do not re-run `RELEASE_STRAIGHT=12`, the six wall-end arms, `HOLD=300`, `nav_place1`/`nav_place2`,
  another drive6 or rail draw, or `--fps 14` as a seed lever (§27cn 43-52).
- Do not add a row to `AGENTS.md` before the §0 fold.

=====================================================================
5. THE INSTRUMENTS THAT WORK
=====================================================================

- **Watch:** `TLS_WATCH_ADDR=80D2D084,91D9AA40,91D9AA70` + `TLS_WATCH_FROM=4415` `TLS_WATCH_TO=4700`
  prints every change of those words with block pc, lr, r3..r6 and frame.  Addresses are comma-separated,
  up to 4; base 16; the report is capped at 300.  This is how the `0x91D9AA40 <-> 0x9292A360 -> 0`
  cycle was found.
- **Probes:** `TLS_DUMP_AT_PC=<pc[,pc..]>:<r3..r9|literal>:<len>:<max>[:<minframe>]`; up to 8 PCs share
  one hit cap; `TLS_DUMP_AT_PC_EVERY` samples one dump per frame.  The register form gives `r3` and the
  log line carries `r3..r9`, `lr` and `frame`.
- **Memory:** `TLS_MEM_DUMP_BIN` 4 ranges x 8 frames x up to 64 KB; `TLS_POKE` 4 entries
  `<hexaddr>:<hexvalue>:<from>[-<to>]`, values HEX.  Dumps and guest memory are **big-endian**.
- **Console:** `tools/dolphin_state.py <sav> [--summary] [--u32 ..] [--read ..] [--dump-mem1/2 ..]`;
  savestates are big-endian guest RAM.  The port/console heap addresses differ; take live addresses
  from `r3`/globals and verify.
- **Offline scene:** `logs_ap/_sc_ops.py` (228 containers, conditions, command streams; copy the pool
  dumps from `logs_ap/keep/` into `build/recomp/` first), `_sym_lookup.py`, `_xref_range.py`,
  `_entries_census.py`, `_steps_read.py`.
- **Current key addresses (port, verify before reuse):** scenario state `0x815C16C0`; current
  `Event::Sequence` `0x8181D220`; EventMgr `0x8115F080`; root Task `0x80B8DCC0`; world `0x811671C0`;
  bad reticle record `0x80D2D068`; its watched `+0x1C` word `0x80D2D084`.  They are heap/run-dependent.

=====================================================================
6. RULES THIS SESSION ADDED (§27cn 65)
=====================================================================

- (clix) **The RTTI names the class**: `0x80793508` is `NewCampPartsMapSelect`, `0x807943e0` is
  `Event::Sequence`; a 0-hit result from the wrong class is not evidence.
- (clx) **An event's status is `Event::Sequence+0x194`** (5 idle, 6 started/awaiting, 10 the console's
  post-transition state); its node update is vtable `+0x10 = fn_8053F114`.
- (clxi) **A quiet main thread can be spinning in a GXSetArray list walk, not sleeping**; read the
  frame-end PC (`0x8009E030`) before calling it idle.
- (clxii) **A GXSetArray list is 12-byte `{attr, ptr, stride}` records terminated by a first word
  `0xFF`; a zero list pointer reads address 0 and there is no zero guard.**
- (clxiii) **`TLS_DUMP_AT_PC` shares one hit cap**; per-frame nodes such as `fn_800D2868` can consume it
  before the frames of interest.
- (clxiv) **A port HUD/heap address is not the console's**; compare fields and classes, not addresses.
- (clxv) **A live event's own update can run once and then be starved**; `fn_8053F114` hit at f4 435 but
  the event state stayed 6.

=====================================================================
7. FILES
=====================================================================

- Dossier: §27cn **65** (this session: Event::Sequence, the op-0x25 wait, the reticle GX-list walk),
  **64** (the withdrawn "event module" class), **63/62/61**.
- Drivers: `logs_ap/_probe_ev5.ps1` … `_probe_ev12.ps1`; logs: `logs_ap/nav_ev5.log` …
  `nav_ev12.log`; dumps: `logs_ap/keep/ev5` … `ev12` (ignored, like previous probe dumps).
- No new tool this session; `TLS_WATCH_ADDR` is in `recomp/host_runner.c` (already present).
- Runner `AA57FE31`, DLL `5ABF3930`.
