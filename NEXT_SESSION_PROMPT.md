MISSION CONTINUATION — Project The Maybe(Not) Last Story
(G:\Program\Project The Maybe(Not) Last Story — native PC recompilation of The Last Story / Wii SLSEXJ)

Work autonomously. Measure instead of guessing. Commit per logical change with the numbers in the message.
Keep the build green. **0 changes to `src/`.** Every runner launch is `--window --minimized`, one at a time.
This file is the message the previous session left; the same block is installed at the top of
`DEEPSEEK_HARNESS_HANDOVER.md`, and the evidence lives in §27cn 68-69 there (with 67-65 for the event context).

=====================================================================
0. READ THESE, IN THIS ORDER
=====================================================================

  a. AGENTS.md §1 (Aurora-first) and §4 — the standing rules still apply.
  b. DEEPSEEK_HARNESS_HANDOVER.md — **§27cn 69, 68, 67 first, then 66, 65** (the reticle record writer, the Event::Actor readiness check,
     the event 403 controls, the character-texture/model node-array overlap, the f4 460 teardown).
  c. `docs/ROADMAP.md` phase 6 row and the last change-log rows.
  d. Ask the user for a Dolphin savestate at **Event::Sequence state 6 / the black transition**; the
     existing s01 (state 5), s02 (state 10), s03 (state 5) cannot answer the open question.

=====================================================================
1. STATE
=====================================================================

Runner **`36B94D18…`** / DLL **`5ABF3930…`**. Gates PASS attempt 1 at the unchanged references
(`B6342AEC…` / `E7745C6E…`, handover 1 680, save 1 348 992 / 29 344) for `21B420DF`, `82819FBD`,
`5EF72B96` and `36B94D18` (`gate_reticle_source3.log`); `DE8EF2D7` also passed earlier. `mission_check`
PASS; tracked tree clean at the handoff commit. **Twenty-two probe runs this session** (`ev13`…`ev32`,
including `ev28b`/`ev28c`), all `--window --minimized`. **No new Dolphin savestates.** **No files in
`src/`.** AGENTS.md **§0 fold done** (six superseded 2026-11-16 binary rows removed) and a session-48 row
added; the file is **59 381 bytes** (under the 65 232 cap).

=====================================================================
2. WHAT THE SESSION SETTLED
=====================================================================

(i) **The reticle zero-list band is real and has a guard.** `TLS_RETICLE_ZERO_GUARD=1` at `0x8009DE60`
    returns before the GXSetArray walk when the record's `+0x1C` is zero. `ev13`: at f4 437 the first 20
    guard hits are consecutive records `0x80D2D068`, `0x80D2D0B4`, … stride `0x4C`, all with `+0x1C=0`;
    the frame-end PC leaves `0x8009E030`. The event still stops at state 6 until the second path is handled.

(ii) **The second path is the model node walk in radar_addBlipEntry.** With the reticle guard, the root
     update enters `fn_800D2494` once at f4 455 and never returns; the trace is `fn_800D2494 -> ... ->
     fn_80368280 -> radar_addBlipEntry (0x800902C0) -> fn_8009A5A8 -> fn_8009ADA4`. `ev16` with
     3,000,000 blocks/frame still loops, so it is not merely the 321k cap.

(iii) **The field model's node array is overwritten by the character-texture bake at f4 435.** Model
      `0x91D8D550` (`modl`) has 85 nodes at `0x91D8D730`; at f4 200 all 85 pointers are valid, at f4 437
      pointers `4-7, 12-15, …` are 0. `ev21` watch: those entries flip to 0 at f4 435 by block pc
      `0x80615560` (`GXCopyTex`), lr `0x800D74D8` inside `tex_bakeCharacterTexture` (`0x800D7278`,
      `atn::TextureCacheManager4x128`). The texture data pointer `0x91D8D740` overlaps the node array.
      A zero node pointer makes `fn_8009ADA4` read low memory and loop.

(iv) **A targeted guard is in place.** `TLS_NODE_ZERO_GUARD=1` in the existing `Model::CalculateWorldMatrices`
     case (`0x8009A584`/`0x8009A5A8`) scans the node array at `container+0x48` and skips only a model with a
     zero entry. `ev26`: first hit f4 455 `model=0x91D8D550 count=85 array=0x91D8D730 firstZero=4`,
     lr `0x8009044C`.

(v) **With the reticle guard plus either fix, fn_8053F114 runs at f4 455.** Event::Sequence `0x8181D220`
    remains state 6 through f4 459; at **f4 460** its vptr is 0 and `EventMgr 0x8115F080` has `+0x64=0,
    +0x68=0, +0x70=0x426af9E7, +0x1E78=0` while the global still points to `0x8115F080`. **No state
    7/8/9/10 was observed.**

(vi) **Then the main thread is in a garbage-count model-matrix loop.** From f4 495 the frame-end PC is
     `0x80091170` (`fn_800910D4+0x9C`), called from `atn_Model_updateMatrices` (0x800918EC); sampled loop
     counts are `0xA2140EE0`, `0xA2142EC0`, … and r5 `0x9968D834`…; ~0.9 s per 321,000 blocks (~1.1 fps).
     At f4 500 the true sequence manager has `pending=0`, no current name, `Tasks: 0`.

(vii) **The f4 460 teardown does not depend on the broad radar skip.** `ev24` (reticle + radar skip) and
      `ev26` (reticle + targeted node guard) produce the same f4 460 event vptr-0 / EventMgr-cleared state.
      The whole-function `TLS_RADAR_GUARD` remains diagnostic only.

(viii) **Console vs port:** console event 403 at `0x931ff3c8` is state 5 in s01, **10** in s02, 5 in s03;
       EventMgr stays alive with event list 10 and the event 403 object in all three. The port never showed
       state 10 before the teardown. Whether f4 460 is the **field/map transition** or a **freed/crashed
       event system** is the central open question.

(ix) **The reticle record's +0x1C zero is a copied null material, not a separate clear.** The watch says
     block 0x8009DA40 (`atn_Model_drawMeshNode+0x4B4`) changes 0x80D2D084; that block's record copy stores
     stack 0x64 = r31 at 0x8009DB38 (visible) or 0x8009DC44 (not-visible). `TLS_RETICLE_SOURCE_TRACE=4436`
     on runner `36B94D18` at block 0x8009DA40: at f4 437 HUD=0x80D22FE0 and record index 78
     (`HUD+0x8960+78*0x4C` = 0x80D2D068) has `r28=0, r31=0, stack64=0`; records 79..97 are also
     r28=0/r31=0, while earlier records have nonzero sources. r28 is loaded at 0x8009D5F0 from the material
     array; r31 at 0x8009D8A0-0x8009D8C4; the builder does not check r28. At record 78 r25=0x91D9B8A0,
     r25+4=0; at 80+ r25=0x7C6803A6… stride 0xC. So the walker sees a zero list from the builder, not a
     later memory clear.

(x) **The event 403 readiness check at f4 455 fails on an Event::Actor component.** `ev29`: `fn_80540120`
    returns 0 at 0x8054064C with lr=0x805401B0, and at 0x805401B0 r3=1 (the `fn_8013655C` return).
    `ev31`: the event+0x164 array (3 x 0x1C0 at 0x81829960) is three `Event::Actor` objects (vptr
    0x80775A20), types 6, 7, 1; the type 7/1 CharaTask check fails, so Event::Sequence remains state 6.
    Event/EventMgr are still cleared at f4 460 and no state 10 is observed; the field scenario object 0x815C16C0 is valid at f4459 (+0x90=0x923CE938, +0xB4=4) and zeroed by f4460 (vptr 0, +0x90=0xc260bae8, +0xB4=0x40da601c, +0xF0=0x426af9e7), so op0x25 does not resume.

=====================================================================
3. WHAT TO DO FIRST
=====================================================================

1. **Ask for a console savestate at Event::Sequence state 6 / the black transition.** Compare the event
   object's vptr/state, EventMgr list/+0x70/+0x1E78, the sequence manager, TaskManager and the field
   model/node-array state. That is the missing control.
2. **Event readiness at f4 455 is now measured.** `fn_80540120` returns 0 at 0x8054064C with
   lr=0x805401B0; the event+0x164 array is three `Event::Actor` objects (vptr 0x80775A20, types 6/7/1)
   and the type 7/1 CharaTask check returned 1 at 0x805401B0. Determine whether that Event::Actor wait is
   a normal scripted wait that the map transition at f4 460 steals, or the actor is stuck; the console
   state at Event::Sequence state 6 is still the missing control.
3. **Decide transition vs crash.** Watch who clears `EventMgr 0x8115F080` / event object `0x8181D220` at
   f4 460 (write watches on vptr/+0x64/+0x70/+0x194) and inspect the world transition state. If a new
   sequence or map would appear after the model-matrix loop, guard only the invalid
   `atn_Model_updateMatrices` count and let it run; otherwise treat f4 460 as a use-after-free event/field
   race.
4. **Ordering hypothesis:** the field script may be starting event 403 before the map transition has
   finished; the console's s02 event 403 state 10 and alive EventMgr do not show a teardown. Test delaying
   the event start until the transition completes (or pause the scenario walker on the transition), and
   check whether the event reaches state 10 and EventMgr survives. Do not implement a story fix from the
   hypothesis until the state-6 console control agrees.
5. If continuing measurements, use `TLS_RETICLE_ZERO_GUARD=1` + `TLS_NODE_ZERO_GUARD=1` (broad radar skip
   off); stop runs around f4 510 (the post-event loop is ~1.1 fps).

=====================================================================
4. DO NOT
=====================================================================

- Do not treat the reticle, radar or node guard as a fix: they are default-OFF diagnostics, scrubbed in
  `invariant.ps1` and `shot_arm.ps1`. Do not claim event 403 completed: no state 10 was seen, and the
  event object/EventMgr are cleared while state 6.
- Do not use the whole `TLS_RADAR_GUARD` to infer game behavior; use the targeted node guard (it gives the
  same f4 460 teardown, so the teardown is not a radar side effect).
- Do not treat a zero node-array slot as empty; node objects may still exist and links point to them.
- Do not run a 10,200-frame post-event probe at ~1.1 fps; it is a garbage-count loop, not idle.
- Do not re-run the old `RELEASE_STRAIGHT=12`, wall-end arms, `HOLD=300`, `nav_place1`/`nav_place2`,
  another drive6/rail draw, or `--fps 14`; they are prior-session negatives.
- Do not edit `src/`. Do not use two runners at once. Every launch `--window --minimized`.
- Do not use frame-level `TLS_POKE` to repair the in-flight `record+0x1C`; max 4
  `TLS_POKE`/`TLS_MEM_DUMP_BIN` ranges.
- Do not put more than four entries in `TLS_POKE` or four ranges in `TLS_MEM_DUMP_BIN`; the rest drop
  silently. `AGENTS.md` §0 fold is done; keep the current row and 59,213-byte size in mind before adding.

=====================================================================
5. INSTRUMENTS AND KEY ADDRESSES
=====================================================================

- **Watch:** `TLS_WATCH_ADDR=<hex,...>` + `TLS_WATCH_FROM` / `TLS_WATCH_TO`; up to 4 addresses, the report
  is capped at 300. This is how the f4 435 GXCopyTex write was found. Use `TLS_MEM_DUMP_BIN` for reads.
- **Probes:** `TLS_DUMP_AT_PC=<pc[,pc..]>:<r3..r9|literal>:<len>:<max>[:<minframe>]`; up to 8 PCs share
  one hit cap; `TLS_DUMP_AT_PC_EVERY` samples one dump per frame. The register form gives `r3` and the
  log line carries `r3..r9`, `lr` and `frame`.
- **Memory:** `TLS_MEM_DUMP_BIN` 4 ranges × 8 frames × up to 64 KB; `TLS_POKE` 4 entries
  `<hexaddr>:<hexvalue>:<from>[-<to>]`, values HEX. Dumps and guest memory are **big-endian**.
- **Console:** `tools/dolphin_state.py <sav> [--summary] [--u32 ..] [--read ..] [--dump-mem1/2 ..]`;
  savestates are big-endian guest RAM. Port/console heap addresses differ; take live addresses from
  `r3`/globals and verify.
- **Current port addresses (verify before reuse):** scenario state `0x815C16C0`; Event::Sequence
  `0x8181D220`; EventMgr `0x8115F080`; root Task `0x80B8DCC0`; world `0x811671C0`; field model
  `0x91D8D550` (node array `0x91D8D730`); HUD reticle record `0x80D2D068` (its `+0x1C` word `0x80D2D084`);
  true sequence manager `0x80BB5CC0`; context `0x80898778`.
- **Offline:** `logs_ap/_sc_ops.py`, `_sym_lookup.py`, `_xref_range.py`, `_entries_census.py`,
  `_steps_read.py`.

=====================================================================
6. RULES THIS SESSION ADDED (§27cn 66-69)
=====================================================================

- (clxvi) A diagnostic guard that skips a function is not a fix; keep it default OFF and scrub it.
- (clxvii) A zero node-array entry is not an empty slot; the node object may still exist and links point
  to it.
- (clxviii) `GXCopyTex`'s block can be the writer of non-GX memory: the texture data pointer
  `*(*(tex+0xC)+0x28)` can equal a freed model buffer.
- (clxix) A frame-end `math_normalizeAngle` or `fn_800910D4` at 1 fps is a loop, not idle.
- (clxx) A raised 3M-block budget does not rescue a garbage/infinite loop.
- (clxxi) The event manager being invalidated while Event::Sequence is still state 6 is not event
  completion; check its list/global and the event object vptr across consecutive frames.
- (clxxii) When a broad skip and a targeted skip produce the same transition, the broad skip was not the
  cause; use the targeted guard for the next experiment.
- (clxxiii) A watch's block pc is the whole recompiled block; name the writer by the block's store and its
  source registers, not by the block pc alone.
- (clxxiv) A zero list pointer can be a copied null source field, not a separate clear.
- (clxxv) `fn_80540120` returns 1 only when the Event::Actor component checks pass; return 0 keeps
  Event::Sequence at state 6.
- (clxxvi) The event+0x164 readiness loop checks `Event::Actor` types 1 and 7; `fn_8013655C` returning 1
  at 0x805401B0 is a CharaTask readiness failure.

=====================================================================
7. FILES
=====================================================================

- Dossier: **§27cn 69/68** (Event::Actor readiness; the reticle record's copied null material), **67**
  (targeted node guard, same f4 460 teardown), **66** (reticle/radar guards, node-array overlap, f4 460
  teardown, model-matrix loop), **65** (event 403 state 6, op 0x25, reticle GXSetArray walk).
- Drivers: `logs_ap/_probe_ev13.ps1` … `_probe_ev32.ps1` (including `ev27`/`ev29`/`ev30`/`ev31`/`ev32`;
  `ev28b`/`ev28c` used `_probe_ev27.ps1`); logs `nav_ev13.log` … `nav_ev32.log`; dumps `logs_ap/keep/ev13`
  … `ev32` (ignored).
- Gates: `logs_ap/gate_reticle_guard.log`, `gate_reticle_guard2.log`, `gate_radar_guard.log`,
  `gate_node_zero_guard.log`, `gate_reticle_source3.log`. Runner backups: `logs_ap/runner_backup/`
  `tls_runner_DE8EF2D7.exe`, `..._21B420DF.exe`, `..._82819FBD.exe`, `..._36B94D18.exe`; current
  `36B94D18`.
- `TLS_*` diagnostics added: `TLS_RETICLE_ZERO_GUARD`, `TLS_RADAR_GUARD`, `TLS_NODE_ZERO_GUARD`,
  `TLS_RETICLE_SOURCE_TRACE` (all default OFF, scrub-listed).
