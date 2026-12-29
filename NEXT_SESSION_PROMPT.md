📌 MESSAGE TO THE NEXT SESSION — session 64 (2026-12-29; session 63 console-oracle work done)

Project The Maybe(Not) Last Story (G:\Program\Project The Maybe(Not) Last Story — native PC recompilation of The Last Story / Wii SLSEXJ).

Work autonomously. Measure instead of guessing. Commit per logical change with the numbers. Keep the build green. **0 changes to `src/`.** Every runner launch is `--window --minimized`, one at a time.

READ FIRST: AGENTS.md §0 → **docs/PROBE_WORKFLOW.md** → **DEEPSEEK_HARNESS_HANDOVER.md §27cn 117 rounds 28-33** (session 63) and 117.0-117.27 before it. Do not read the whole 2.9 MB handover — grep the section, then `read` at the offset.

## STATE
- Runner **`9667E8AA6F5E5BA0AE4BDF11D2D21730C4486EA0E16791EBA5253FB2A7CD6292`** / DLL `5ABF3930…` (unchanged this session; NO recomp/runner change, NO gate needed). 0 `src/` changes. SaveData restored 112B189E.
- **Host load note:** PetitPlanet (UnityWndClass, pid 13116) has held the foreground since 22:36 — a gate/picture run under it is INVALID (GPU-saturating load); resumed `TLS_SNAPSHOT_LOAD` guest-state probes were frame-driven and fine. Do not run `invariant.ps1` until the host is quiet.
- **Dolphin savestate keys (Dolphin 2609 defaults):** Load State Slot N = F1..F8, Save State Slot N = **Shift+F1..F8** (F5 alone = LOAD slot 5). Saving while another fullscreen game holds the foreground is refused; no console savestate was obtained — direct memory dumps only. Backups of s01-s03 in `logs_ap/keep/StateSaves_backup_s64/`.
- Console scripts: `logs_ap/_s64_console_post414_wait{,2,3,4}.py` (copies of `_s60_console_post414.py`; visible Dolphin, `dolphin_SLSEXJ.s02_padpatch.sav`; stdout `logs_ap/_s64_console_post414_wait*_run.out.txt`). ~9-10 min per run. Direct dumps: `logs_ap/keep/s64_console*`, `s64_console2_*`, `s64_console3_*`, `s64_console4_*`, `s64p_*`, `s64q_*`, `s64r_*`, `s64s_*`.
- Port probes (resumed v2 checkpoints): `s64g/h/i/l/m/n/o/p` (ZR/FULL_R lock-on), `s64j` (CoverSlip duration parity), `s64o` (action trace + pad masks).

## WHAT SESSION 63 ESTABLISHED (details §27cn 117 rounds 28-33)
- **Console parity through the ground fight:** after the post-414 A+LUP the console settles at **(375.37,5.00,-598.73)** with flags 0x22 / mode 0 / +0x55C=1 / +0x560=0x5A / +0x564=1 / +0x12A4=0x05016000 / +0xF80=0 — the port's post-CoverSlip fields; E18 kills the same 5 ground members (flags [26,26,26,26,22,22,22,26,26] = 3/9, 33%), archers stay idle (state 2 act 98 at (599.6,95.2,-665)/(563.1,95.2,-619.7)/(525.8,95.2,-574.4)), slots 27/109 end and 113 appears as in the port f37000. 57/110/68/102/103/105 are regional trigger entries, not the fight. With console-duration inputs (`35300-35330:LUP,35301-35311:A`, s64j) the CoverSlip+0x5A path matches the console to the digit: (362.77,30.40,-599.32) at +59 frames, terminal (375.37,5,-598.73).
- **CONSOLE LOCK-ON FOUND (rounds 32-33):** after the post-fight control lock clears (the neutral 25 s real window; the console player then walks in all 8 directions, ~0.9 u/frame: LUP (375.37,5,-598.73)→(427.0,5,-583.62), etc.), **ZR (cl 0x0004) and FULL_R (cl 0x0200) held set `player+0xFC0` = the archer target `0x817447C0` (TeamAI E18 item 6 at (525.8,95.2,-574.4)) and `+0x12A4` = `0x05016020`**; on release `+0xFC0=0` and `+0x12A4=0x05016000`. Repeated holds show the same target; ZR+LUP moves while keeping the target. So **+0xFC0 = lock-on target actor pointer, +0x12A4 bit 0x20 = aim/lock flag, ZR/FULL_R = lock-on/aim**. Deep fields at the console terminal: pl_FC0=FC4=FC8=0, pl_650=2, pl_658=0x81575AE0 (Gun), pl_64C=0, pl_67C=0, pl_5C=0x80F95010, wm_11C=1, pl_12A8=0x22104480, pl_544=0x3F800000, head_54C=0, cs_11C=0, tut28=0, dA70=0, w54E4=0, w5760=0xFFFFE321 (decreases per frame).
- **THE PORT'S GAP IS THE CONTROL/ACTION STATE, NOT INPUT OR VISIBLE FIELDS:** s64l (f38000, ZR 38101-38601 under the middle archer), s64n (f37000, LUP 37200-37400 then ZR 37500-38001), s64m (nav + ZR), s64i/h (ZR/FULL_R held 37101-39101), s64p (neutral to 39001 then ZR 39001-39401): **all 0 watches on +0xFC0/+0x12A4** (both stay 0 / 0x05016000). The port player walks (s64n LUP: (387.67,5,-596.72)→(567.01,5,-549.63) in 200 frames, 0.95 u/frame). **s64o:** the pad masks `0x80E9D618`/`0x80E9D628` DO get 0x00080000 (ZR) on even frames (fn_800DDD18+0x418) and clear on odd frames, and `TLS_ACTION_TRACE` over 38100-38500 shows the field control queries **only actions 4/6/9/14/15/17 (all bit 0)** — the ZR/aim action is never queried in this state. The console's free state does query it. Player visible fields match the console before ZR (mode 0/+0x55C=1/+0x560=0x5A/+0x564=1/+0x12A4=0x05016000/+0xFC0=0; *(player+0x5C)+0x11C=1 both).
- **Static:** the field control at 0x800E5710 takes player+0x648 (Sword)+4==0 → fn_800E62AC (sword handler; sets +0x12A4 bit 0x20 at 0x800E6B78; fn_800E73EC/0x800E7590 is its sub-handler; 0x800E4424 tests bit 0x20); the port's queried set 4/6/9/14/15/17 means its field control is in a different top-level branch/state. Phase-17 script = **container 0x20 / entry 15** (local66==0 → gvar1000=17; then ops 0x19/0x24/0x26/0x2C/0x1F/0x1C/0x20 on kind3 id3); slot 113 = container 0x73 (gvar 0xC0=3; op0x1F/0x1C kind3 id10). Slot = entry index; entry+0x28 points to the u32 container id.
- Port field-control manager *(0x8087F0A8)=0x80C96D80 at f37000/f38000: +0x40=1, +0x44=3F4CCCCD, +0x48=3FB33333, +0x50=0x1E, +0x60=1, +0x64=40800000, +0x68=0x1C2, +0x6C=1, +0x70=2, +0x78=0, +0x7C=1, +0x80=0xA, +0x8C=40A00000, +0x90=1, +0x98=1, +0x9C=0x4B, +0xA0=40000000, +0xA4=-90, +0xA8=3DCCCCCD, +0xAC=3FC00000, +0xB4=1, +0xB8=1, +0xC0=3EAA7EFA, +0x110=3F800000, +0x488..+0x4DC=0, +0x498/+0x49C floats (BFE647F4/FFFFFD5E f37000, BFBAFD10/FFFFFB6A f38000), +0x4E0..+0x51C constants.

## NEXT, IN ORDER
1. **Compare the control/action state console vs port.** Console run (wait5): at the ZR-success state (after the neutral + a few moves) dump the field-control manager *(0x8087F0A8) fields +0x40..+0x520, the pad manager *(0x8087F018) fields (controller type/action tables), the action manager at +0x48C, the player+0x648 (Sword) object (+4/other fields) and +0x658 (Gun), and the same deep fields; compare with the port's values above. Find which field selects the aim-capable field-control branch.
2. **Action mapping:** determine what action id the pad mask 0x80000 (ZR) maps to (static: `fn_801231D0(mgr+0x48C, id)` and the PadManager tables 0x807328A8 / 0x80779950; the port trace shows action=4 real=11 mask=0; a trace with ZR shows which queried action's `real` bit is 0x80000 if any). The console's ZR lock-on must go through an action that the port never queries — find the action id and the branch that queries it.
3. **Branch/state:** trace why the port's field control does not call fn_800E62AC/fn_800E73EC (the sword/gun handlers that set +0x12A4 bit 0x20): candidate is the top-level state passed to 0x800E4278 (it decides which sub-handler runs) or the player+0x648 object's mode. A `TLS_DUMP_AT_PC` at 0x800E5710/0x800E5738/0x800E62AC/0x800E73EC in the port's post-fight state (with ZR) vs the console's behavior is the discriminator.
4. Then the aim/attack: once the port's field control responds to ZR like the console (+0xFC0 target + +0x12A4 bit 0x20), test A/other buttons to kill the 3 archers (E18 items 4-6) → local66 0 → gvar 1000 17 (container 0x20) → phase 17.
5. Also note the console's post-fight control lock (~few s game; wait3's early LUP did not move, wait4's neutral 25 s then LUP moved) — the port walks at f37000 already (s64n); if the lock is a real story step, compare the port's +0x55C/+0x560/+0x12A4 history at f36866..f37000 (not yet probed).
6. Real phase-6 map transition and the old phase-14 motion-0x16 / cover-anchor notes remain open.

## RULES
- 0 `src/` changes; recomp/runner edits require rebuild + gate (`pwsh tools/invariant.ps1 -Log logs_ap/gate_<tag>.log`) + new hash; no gate while a GPU/CPU-heavy game (PetitPlanet et al.) is running.
- One runner at a time, `--window --minimized`; `tools/probe.ps1` with `-LoadSnapshot/-Poke/-Dump (≤4 ranges × 64 KB)/-ExtraEnv`; `mission_check.ps1` after doc edits; restore SaveData `logs_ap/keep/port_save_112B189E` after probes/gate; never leave runner/Dolphin running.
- Console runs: never run a second Dolphin; the `Update available` dialog is closed by the scripts; do not steal the user's foreground game.

## ROUND 34 UPDATE (goal round 1) — see §27cn Round 34
- **Console wait5 (`_s64_console_post414_wait5.py`):** during ZR/FULL_R the console sets `+0xFC0 = 0x817447C0` (E18 item 6 archer) and `+0x12A4 = 0x05016020` while **`pl_1208 = 0`, `pl_F80 = 0`, `sw_4 = 0`, `gun_4 = 1`, `pl_58C = 0`, `pl_1394 = 0x815765a0`, `pl_FC4 = 0`** — the lock-on is NOT the chr::ControlCannonThrow / gmk::Cannonball (+0x1208) aim state. The two `li r4,0x20` (action 32 = ZR; table 0x807328A8 action 32 → real 19 = mask 0x80000) query sites (0x801396BC in fn_80139560 gated by +0x1208, and 0x801A1038 in chr::ControlCannonThrow fn_801A0C54) therefore do not explain the console effect; the true +0xFC0 setter is still open (fn_800E73EC's target search at 0x800E7554-0x800E7590: +0xFC0 ← +0xFC4 or fn_800FFE68, then +0x12A4 |= 0x20; gated by action 7 (CL A) or +0x12A8 bit 0x10000).
- **Port:** fn_800E4278 runs every 2 frames (s64v, r3=player, r4=world) but **fn_800E62AC (sword handler) is never dispatched** (s64x, 0 hits in 38000-38601 with ZR) → the state-1 block exits through the **r27 != 0 skip-weapon path** (0x800E56F4 cmpwi r27,0; bne 0x800E5874); r27 is set to 1 at 0x800E49A4/4BB0/4BEC/4F40/4FBC/52F4/5400 (paths via fn_800E8688/0xCB, fn_80155790/fn_80154EC4, action 0x13=19, fn_801539E0/fn_80153698 hide, fn_8054D798, fn_80108C10). No gmk::Cannonball (vtable 0x8078CE90) or chr::ControlCannonThrow (vtable 0x8077F0C8) instances exist in the f38000 snapshot. s64r (Sword+4=1 poke) gave 0 watches on +0xFC0/+0x12A4.
- **Tool caveat:** TLS_DUMP_AT_PC only fires at dispatched function entries in this runner (interior labels 0x800E4480/0x800E56F4 had 0 hits while function entry 0x800E4278 hit); put ONE PC per probe because the dump budget is global across the PC list.
- **Next:** probe which of the state-1 r27=1 feeder functions actually runs in the port (one PC per probe: fn_800E8688, fn_80155790, fn_80154EC4, fn_801539E0, fn_80153698, fn_8054D798, fn_80108C10) and find which hidden state makes r27=1 in the port but 0 in the console; then reach fn_800E73EC's target search / find the real +0xFC0 setter. Still 0 `src/` changes, runner `9667E8AA…`, no gate, SaveData 112B189E; PetitPlanet still foreground (no gate runs).

## ROUND 35 UPDATE (goal round 2) — see §27cn Round 35
- **RUNNER FIX (recomp/replacements.c) — the pad mask now carries the Classic triggers; the port's ZR/FULL_R lock-on matches the console.** `tls_service_controller_input`'s hand-built `mask` had no lines for ZL/ZR/FULL_L/FULL_R (game fn_800DDD18 mapping: ZR -> mask bit 19, ZL -> bits 13|18, FULL_L -> bit 16, FULL_R -> bit 17) and it overwrote the pad manager's mask on the frames between the game's own rebuilds; the field control tick (even frames here) never saw ZR, so fn_800E73EC took the no-aim branch (0x800E7598 -> fn_800E70EC). The mask now adds those bits; `tls_button_cl_mask` knows the script names FULL_L / FULL_R. New runner **B5F6891564387846213911704F32F5D63271A590C29EE144DE0F81CA5E26A18C** (143 334 752 B), gate **PASS** (`logs_ap/gate_s63_round2.log`: popup B6342AEC 29.79, content E7745C6E 100.5, save 1348992/29344; host busy with PetitPlanet during the gate — checks passed, not a speed claim). SaveData restored 112B189E; no runner/Dolphin left.
- **Verified in the port:** resume f38000, ZR 38101-38601 -> +0xFC0 = 0x8166DAC0 (an archer at (599.62,90.18,-664.97), flags 0x22) and +0x12A4 = 0x05016020 at f38102 (fn_800E73EC+0x198, target store 0x800E7584); release (ZR ends 38201) clears +0x12A4 bit 0x20 at f38202 (fn_800E62AC+0x8F4) and +0xFC0 at f38204 (fn_800E73EC+0x1C0). FULL_R -> same lock-on at f38102; FULL_L -> none (matches console battery). The console target 0x817447C0 is its own heap address for an archer; same behavior.
- **Still open: the fire/attack input.** ZR held + A (38202-38262, even field-tick parity) / X/Y/B/A/ZL/PLUS/MINUS/1/2 battery -> 0 changes on the archer flags (0x8166DAF8), +0xFC0, +0x12A4, +0x560. Logical actions: 7 = ZR (code 0x20 via fn_80122D48 / fn_800A58D0 channel-0 connected), 0x16 (22) = A (code 4) when tutorial+0x28==0, 0x1E (30) = code 9 (ZL bit 13) when tutorial+0x34==0 (port +0x28=+0x34=0); fn_800E62AC's locked-on branch calls fn_800E610C (lock-on walk) for action 0x16 and fn_8016DC14 for action 0x1E (sets +0xFC4 target, sound/effect — not an attack). Next: a console run with ZR held + button battery watching the archer TeamAI item flags (0x817447C0+0x38) / local66 to find the fire input, then kill the 3 archers -> local66 0 -> gvar 1000 17 (container 0x20). Note: the field tick parity in this state is EVEN (press windows must start even here; earlier sessions' odd-frame rule was for a different state); `-ExtraEnv 'NAME=1','NAME2=2'` (no `@(...)`) is the working syntax; TLS_ACTION_PROBE/TRACE produced no lines in the locked-on state (0x800A555C not reached in the window).

## ROUND 36 UPDATE (goal round 3) — see §27cn Round 36
- **The locked-on A is the attack.** fn_800E62AC's ZR-held continuation (0x800E6C2C) queries logical action 0x9 (fn_80122D84 → code 4 = A at tutorial+0x20=1) and runs the attack chain (fn_8016DCD4, fn_80219558, fn_8016D74C(player,target)); action 0x16 (fn_80122F24 = A at tutorial+0x28=0) only calls fn_800E610C (lock-on walk).
- **The pressed edge never reaches the field tick.** With the gated runner B5F68915 the top-of-frame mask write pre-seeds fn_800DDD18's held state, so the game's edge detector never sets pressed A (bit 11): s66e pad dumps at f38203 → C18=0x00081800, C28=0x00001000 (only Y's bit 12), C48=0x00081800. Mask-write-off experiment (runner 5092016D, source kept at logs_ap/keep/replacements_5092016D.c; TLS_PAD_MASK_WRITE=1 re-arms): s66h shows C28=0x00001800 at f38203/f38204 (pressed A and Y present) and the lock-on moves one tick later to f38104, but fn_800E610C / fn_8016DCD4 / fn_8016D74C still 0 hits (s66i/j/k) — the pressed edge is cleared by the pad update before/at the tick. Not a fix → REVERTED; runner rebuilt to the gated **B5F68915**. Evaluators do run every 2 frames (s66l/m).
- **Next:** pin which mask word the logical query reads (0x800DEEDC / fn_80121F08) + the exact pad-update vs field-tick order, or a console ZR+A oracle watching the archer TeamAI item flags (0x817447C0+0x38) / local66 at matched story time. Runner B5F68915 (gated), 0 src, SaveData 112B189E.

## ROUND 37 UPDATE (goal round 4) — see §27cn Round 37
- Static: fn_80121F08(code,flag) gate + tail (calls fn_800A555C(*(0x8087EF70)=0x8099DCD0, 0, code) → 0x800DEEDC reads the pad mask). Port gate fields pass (w54E4=0, 0x8087F9F8+0xA70=0, fn_8017C974=0).
- Open contradiction: TLS_ACTION_PROBE/TRACE showed 0 lines in the locked-on state (s65n/s65q) while s64o (pre-fix) had 2010 — next: DumpAtPc at fn_80121F08 and 0x800A555C entries (one PC per probe) during ZR+A to see if the pressed query path is even reached; and check which mask word 0x800DEEDC reads. Runner B5F68915 (gated), 0 src, SaveData 112B189E.

## ROUND 38 UPDATE (goal round 5) — see §27cn Round 38
- The pressed query chain is real: 0x800A555C(ignores r3, loads *(0x8087F018)) -> table 0x80732898 (chan) / 0x807328A8 (code) -> fn_800DEEDC reads **+0x3C28 (pressed)** bit 1<<table[code] (code 4 = A -> bit 11). s67c shows code 4 (and 9, 0x0F, 6, 0x0E) queried every tick in the locked-on state; fn_80121F08 gate passes in the port.
- CAVEAT: TLS_DUMP_AT_PC 0-hit readings at fn_800E610C/fn_8016DCD4/fn_8016D74C do NOT prove those functions were not called (fn_800E62AC gave 0 hits while its callee ran). The A-while-locked attack may run but does not damage the archer at y=95 from y=5 (probably a range/battle-mode gate in fn_8016D74C); battle mode +0x48 stays 0. Next: inspect fn_8016D74C / its range+battle-mode gate, and the ranged path (Gun +0x658 mode 1, chr::ControlCannonThrow +0x1208, gmk::Cannonball, phase-16 script), or a console ZR+A oracle watching the archer TeamAI flags (0x817447C0+0x38)/local66.

## ROUND 39 UPDATE (goal round 6) — see §27cn Round 39
- The locked-on A attack is `chr::ControlCharge` (fn_8016D74C -> fn_801A2CEC ctor, vtable 0x8077F578, sets player+0x560=0x0D, target at +0x638/+0x63C). It never starts in the port: +0x560 never changed in any ZR+A probe (s65k/s65v/s65w, and s66f with the mask-write-off runner). So the pressed A (code 4 -> pressed mask bit 11 at +0x3C28) still never reaches the field tick; the pad-update vs field-tick order is the open item. Next: instrument/witness the exact order (a watch on 0x80E9D628 with "by block pc" around the A press frame + the field tick pc), or make the pressed edge persist across the tick (e.g., the runner writing the latched trigger to +0x3C28 after the pad update — needs a gated runner change).

## ROUND 40 UPDATE (goal round 7) — see §27cn Round 40
- Attack gate decoded: r29=1 (fn_800E70EC returns 0 because tutorial+0x28=0); r30 = (r29 && fn_80178078(player) < 0.3) or the manager+0x5C+0x11C branches; fn_80178078 = fn_801248DC(actionMgr+0x48C,0) = control/stick direction. s67d: ZR + A with all 8 stick directions → +0x560 never changed (no ControlCharge 0x0D), archer flag unchanged → the pressed A still does not reach the field tick. Next: fix the pressed-edge delivery at the tick (e.g., the runner writing the latched trigger to +0x3C28 after the pad update — a gated runner change) or a console ZR+A oracle (watch 0x817447C0+0x38) to confirm the console's A starts ControlCharge.

## ROUND 41 UPDATE (goal round 8) — see §27cn Round 41
- Both the ZR (action 7 -> code 0x20 -> pressed bit 19) and the A queries (code 4 -> pressed bit 11) read +0x3C28 (pressed) through fn_80121F08 -> 0x800A555C -> fn_800DEEDC. The top-of-frame mask write (B5F68915) made the ZR press visible at the f38102 tick, so the same path should carry A; s66e showed the A top-write pressed bits (0x4800 at the top of 38202) were cleared before the frame end (C28=0x1000 = Y only) — a KPADRead-hook service call recomputed trig=0 after the top call had already advanced s_last_game_mask, or fn_800DDD18's rebuild dropped them.
- Next: add a default-off trace in tls_service_controller_input (frame, top-vs-KPADRead caller, mask, trig, s_last, pad mgr +0x3C18/+0x3C28) + a marker at fn_800E73EC entry; rebuild + gate; pin which call clears the pressed A and whether the f38102 tick saw the top write or a poll write. Then fix the pressed-edge delivery (write the latched trigger after the pad update / keep the pressed bit until the tick).

## ROUND 42 UPDATE (goal round 9) — see §27cn Round 42
- New gated runner **1865DB9F** = B5F68915 + `TLS_PAD_TRACE=<from>-<to>` (inert when unset; `g_tls_pad_poll` + a [PadTrace] print in tls_service_controller_input). Gate PASS `logs_ap/gate_s63_padtrace.log`.
- s67e order: top call every frame; 4 poll calls only on even frames (inside fn_800DDD18). Frame 38202 top writes C18=0x84800 C28=0x4800 (A edge, trig 0x4800); the polls then recompute trig 0 and fn_800DDD18's memset/rebuild leaves C28=0x1000 (Y only) by f38203 — the A pressed edge is wiped because fn_800DDD18 saw the held A already seeded by the top write. Pressed edges survive only on odd frames (ZR at 38101 works; A at 38202 does not).
- Fix direction: write the mapped latched trigger (s_ctrl_state.cl_trig/core_trig) to +0x3C28 from the poll calls after fn_800DDD18's memset, and/or stop pre-seeding +0x3C18 from the top call.

## ROUND 43 UPDATE (goal round 10) — see §27cn Round 43
- CORRECTION: fn_801240B4 (action 7 / ZR) uses its own switch; id 7 -> fn_800A55D4(singleton, 0, 0x0B) (held-family query), NOT the pressed +0x3C28 query. fn_801231D0 (A, actions 0x16/9/0x1E) -> fn_80121F08 -> 0x800A555C -> fn_800DEEDC -> +0x3C28 (pressed) bit 1<<table[code]. Hence ZR works and pressed A does not (round 42 trace: +0x3C28 wiped by fn_800DDD18 after the top write pre-seeded +0x3C18).
- Next: re-test the mask-write-off runner (logs_ap/keep/replacements_5092016D.c) or a gated variant (write only +0x3C28 from the top call; never pre-seed +0x3C18) with ZR + A + stick directions, because with C28=0x1800 (s66h) the remaining gate is r30 = fn_80178078(player) < 0.3 (control direction) / manager+0x11C.

## ROUND 44 UPDATE (goal round 11) — see §27cn Round 44
- New gated runner **24AEDCD8** = 1865DB9F + `TLS_PAD_MASK_WRITE=0` (disables the runner's writes of +0x3C18/+0x3C28/+0x3C38 so fn_800DDD18 builds the real edges; default ON = old behaviour). Gate PASS `logs_ap/gate_s63_maskwrite.log`.
- With mask write off the A press now registers: s68c (ZR + A + LRIGHT) +0x560 0x5A -> 0x02 at f38404 (Dive, fn_801B0D88) then -> 0x2D at f38462 (fn_801C0730); s68b (ZR + A neutral) 0 watches — neutral A reaches the weapon handler but fails the r30 gate fn_80178078(player) < 0.3 (control direction = facing with neutral stick), and any stick + A makes the field control pick the Dive and skip the weapon handler. No 0x0D ControlCharge yet.
- Next: check fn_801248DC (what fn_80178078 returns and its angle convention) to satisfy r30; or a console ZR+A oracle watching archer flags (0x817447C0+0x38)/local66 to see the console's actual archer-phase input. Note the 1865DB9F->24AEDCD8 blanket replace in AGENTS/ROADMAP also rewrote older round-35 wording (doc wart).

## ROUND 45 UPDATE (goal round 12) — see §27cn Round 45
- fn_801248DC (r30 gate) returns the control-direction ANGLE (pointer/stick via fn_800A56A8 → fn_805F9940 atan2; r4==0 → 0x80124B28 neutral = player facing). So `f1 < 0.3` means the control direction must be within 0.3 rad of angle 0; neutral A while locked-on faces the archer (fails), stick+A picks the Dive first. No code change; runner 24AEDCD8 (gated). Next: console ZR+A oracle (watch archer flags 0x817447C0+0x38 / local66) or the script/map element that starts the archer fight (battle mode +0x48 stays 0 in both).

## ROUND 46 UPDATE (goal round 13) — see §27cn Round 46
- fn_801248DC r4==0 returns f31 = atan2 of the raw stick vector from fn_800A56A8 (0x80124B28 `fmr f1,f31`; f31 set at 0x80124960 after fn_805F9940); no facing substitution there. Neutral stick should give ≈0 → the r30 gate could pass, yet s68b (ZR+A neutral, mask off) showed no +0x560 change: either the raw vector isn't zero or the action-9 block isn't reached (r27/r29/r30 or fn_801240B4(9) = held-family fn_800A55D4, code undecoded). Next: dump the pointer coords/f1 at the neutral-A tick, or decode fn_801240B4's default case 0x801246B0 for action 9.

## ROUND 47 UPDATE (goal round 14) — see §27cn Round 47
- fn_801240B4's default case (action 9 = attack) calls fn_800A55D4 (HELD-family), like action 7/ZR; only fn_801231D0 (actions 0x16/0x1E/...) uses 0x800A555C → +0x3C28 pressed. So the attack query is held and true while A is held; the pressed-edge ownership fix (TLS_PAD_MASK_WRITE=0) only matters for action 0x16/0x1E. s68b (held A, neutral stick) still no attack → the r30 gate (fn_80178078 = atan2 of the raw stick/pointer vector from fn_800A56A8 < 0.3) or the +0x5C branches is the blocker; stick deflections that satisfy it make the field control pick the Dive first.
- Next: measure the raw pointer/stick angle at the tick and find a stick input that keeps r27=0 (no Dive) while giving the angle < 0.3; or a console ZR+A oracle.

## ROUND 48 UPDATE (goal round 15) — see §27cn Round 48
- The locked-on attack block starts with fn_803761184(world) [fn_803761AC = (world+0x10FC == 0)]; the PORT has **world+0x10FC = 1** at f37000/f38000 → the attack (chr::ControlCharge) is skipped at the first chain check (0x800E6CEC `beq 0x800E7064`). world+0x5674 = 1 passes; the r30 angle gate is later. Next: find what sets/clears world+0x10FC (console value at the same point; likely the battle/combat-enabled or event-lock state).

## ROUND 49 UPDATE (goal round 16) — see §27cn Round 49
- world+0x10FC is cleared at 0x8036F694 in the world (re)init path (with +0x1150/+0x1178/+0x10F0/+0x110C/...); the other 7 direct-store hits are other classes. The setter of the port's 1 at f37000/f38000 is not a direct stw to the world base — find it by watching 0x8116C2BC from an earlier checkpoint or comparing the console value at the same point.

## ROUND 50 UPDATE (goal round 17) — see §27cn Round 50
- Read all 12 v2 checkpoints: world=0x811671C0 and **world+0x10FC = 1 from f24500 (phase 12) through f38000 (phase 16)** +0x5674=1. So the attack gate fn_803761AC (needs +0x10FC==0) fails for the whole route; either a port divergence or a legitimate story flag (the attack is then disabled by design here and the archer kill comes from another mechanic). Next: read the console's world+0x10FC at the post-414 point (add it to the console script) or watch 0x8116C2BC from an earlier prefix checkpoint.

## ROUND 51 UPDATE (goal round 18) — see §27cn Round 51
- world+0x10FC = 1 is set by **scenario event 0x19C (412)** (fn_801E996C @0x801E9B48: current queued id == 0x19C → *(0x8087F490)+0x10FC = 1; world reset 0x8036F694 is the only other writer, clearing it). So the melee attack gate is closed by design after Event 412. s68d (ZR + B/X/Y/ZL/PLUS/MINUS/1/2/A, mask off): 0 watches — no gun/fire input either. The archer fight must be a story/scenario trigger (battle mode +0x48) or an unreached path (archer platform at y=95 / a phase-16 trigger box), consistent with the idle console archers.
- Next: decode the phase-16 containers for the trigger that starts the archer fight (or an event after 412 clearing +0x10FC / setting +0x48); or read the console's +0x10FC/+0x48 at the post-414 point.

## ROUND 52 UPDATE (goal round 19) — see §27cn Round 52
- EventMgr setup table (0x8014E1C0-0x8014E22C, fn_8014C0B4(slot,id)): slot 5 -> 0x19D (413), 6 -> 0x19E (414), 9 -> **0x19F (415)**, 10 -> 0x1A0, 7/8/11 -> 0x1BA/0x1BB/0x1BC. Event 415 is the next story event after 414. The archer fight is most plausibly started by Event 415 (or 413) via a GES op 0x25 (event start 0x19F) from a phase-16 container once 414 completes.
- Next: find the container/script that starts event 0x19F (or 0x19D) — decode the phase-16 active containers for op 0x25 or a data reference to 0x19F; then run it and watch battle mode +0x48 / archer flags / local66.

## ROUND 53 UPDATE (goal round 20) — see §27cn Round 53
- Raw BE-word scan for 0x19F in the f38000 snapshot is too noisy (many tables/data hits). tools/scen_script.py --base <container> --dump <dump> is the only GES decoder (reads op tables from orig/main.dol). Next: locate the port script container pool / GES container table (analogous to console GES+0x100 0x929ADA70 / pool 0x923DF560) in the snapshot and decode the phase-16 active containers for op 0x25 with 0x19F or 0x19D.

## ROUND 54 UPDATE (goal round 21) — see §27cn Round 54
- No port GES/container-table address is documented (only console 0x929ADA70 / pool 0x923DF560 / Event::Sequence 0x929A9BA0). Need to locate the port GameEventScript in the f38000 snapshot (scan MEM2 for the container-pointer table / container header +0xCC count, +0xD0 first command; or trace the slot summary reader) then scen_script.py --base <container> on the phase-16 active containers for op 0x25 (0x19F/0x19D).

## ROUND 55 UPDATE (goal round 22) — see §27cn Round 55
- logs_ap grep for a port GES/container address found only texture/asset addresses (port MEM2 0x929Axxxx holds texture buffers, not the console's GES at 0x929ADA70). Next: structural scan of the f38000 snapshot for the port's 140x12 slot table (active entries 15/27/38/40/41/47/48/49/51/96/102/103/105/109/111/112/117/118/127/129/130/133/138 with pointers into a container pool) or trace the slot-summary reader.

## ROUND 56 UPDATE (goal round 23) — see §27cn Round 56
- Structural scan of the f38000 snapshot for a 140x12-byte table whose nonempty records == the 23 active slots: NOT found (all 4-byte alignments, MEM1+MEM2). The entry layout/stride assumption is wrong. Next: read the console slot table at 0x929ADA70 directly from logs_ap/keep/dolphin_s03_mem2.bin to learn the true entry size/fields, then re-scan the port snapshot with that pattern, or trace the slot-summary reader.

## ROUND 57 UPDATE (goal round 24) — see §27cn Round 57
- **Port slot table FOUND at 0x81841FB0 (GES = 0x81841EB0)**, layout as the console (140 x 12 B: word0 0xFFFFFFFF inactive / 0 active, word2 0xBF800000 -1.0f). f38000 active 23 slots: 15,38,40,41,47,48,49,51,**68**,96,102,103,105,111,112,**113**,117,118,127,129,130,133,138 (27/109 gone, 68 newly active).
- Next: read the GES object at 0x81841EB0 for the container array/pointers, decode active containers (68, 113, ...) with tools/scen_script.py for op 0x25 with 0x19F/0x19D.

## ROUND 58 UPDATE (goal round 25) — see §27cn Round 58
- GES object 0x81841EB0: header fields only from +0xC8 (1, 0x1F, 1, 0, 0, 0x11), pointers 0x8183B9E8 / 0x818612E8 = text/codec buffers (not the container array), sizes 0x10/0x6AA/0xC/0x8C, slot table at +0x100 = 0x81841FB0. Slot->container mapping comes from elsewhere. Next: xref the GES global / the code that reads +0x100 and dump the current container pointer (console "current container 0xD5"); or follow slot 113/68's runtime entry.

## ROUND 59 UPDATE (goal round 26) — see §27cn Round 59
- No static pointer to 0x81841EB0 in MEM1/MEM2 (scan). The slot table owner is referenced only from another heap object, or the object starts earlier (first non-zero at 0x81841F78). Next: scan for pointers to the table base 0x81841FB0 / 0x81841F78, or read the game's GES global (SDA) and its true object base.

## ROUND 60 UPDATE (goal round 27) — see §27cn Round 60
- Unique pointer to the slot table 0x81841FB0 is at 0x815C17C0 (structure ~0x815C17B0): fields 1, 0x8C, [0x81841FB0, 0x8C, 0x81842670, 5], 0x80B99EE0, 0x3A, 0x8183B730, 9, 0x8183BA10, 3, 0x80A89840 ... (0x8C=140 suggests parallel per-slot arrays). Next: identify this structure (static pointer/class) and the container array relation.

## ROUND 61 UPDATE (goal round 28) — see §27cn Round 61
- 0x81842670 / 0x81860C50 are plain data, not pointer arrays; the 0x815C17B0 structure (0x8C=140 counts, one slot-table pointer) is not a route to the container objects. Next: code-side — identify the function that reads the slot table / 0x815C17B0 (or watch the reads) to get the container pointer.
CORRECTION (round 61): 0x81860C50 IS a structured record array {u32 1, u32 8, ptr 0x80A87700/20/40/60}; 0x81842670 is the plain-data one. Next: inspect the 0x80A87700 objects (container/command descriptors?).

## ROUND 62 UPDATE (goal round 29) — see §27cn Round 62
- 0x81860C50 = 140-entry table {1,8,ptr} -> 0x20-byte objects at 0x80A87700 + i*0x20 (slot i object; index at +0); object 0 has 4 pointers 0x80D7BC40/50/60/70. The 0x815C17B0 structure = GES slot manager (slot table 0x81841FB0 + per-slot objects 0x80A87700.. + data 0x81842670). Slot 68 object = 0x80A88580, slot 113 = 0x80A88B20.
- Next: dump slot 68/113 objects and follow the pointers (0x80D7BC40..) to the container data; decode with scen_script.py for op 0x25 with 0x19F/0x19D.

## ROUND 63 UPDATE (goal round 30, final round of the budget) — see §27cn Round 63
- Goal NOT achieved (phase 17 not reached by the archer kill). State: runner 24AEDCD8 (gated), 0 src/, SaveData 112B189E, mission_check PASS.
- GES chain located: slot manager 0x815C17B0 -> slot table 0x81841FB0 (23 active incl. 68, 113) -> per-slot objects 0x80A87700+i*0x20 (0x81860C50) -> object 0 pointers 0x80D7BC40..70. Next: follow to the container data, decode with scen_script.py for op 0x25 (0x19F/415 or 0x19D/413), run the archer-fight event -> kill the 3 archers -> local66 0 -> gvar 1000 17 (container 0x20). world+0x10FC=1 (Event 412 flag) disables the melee attack by design; no button starts the archers; the console wait5 oracle (20-30 s after A+LUP, terminal player, archer TeamAI items, Dolphin state) is still the reference to complete.

## SESSION 64 ROUND 1 UPDATE (goal round 1) — see §27cn Round 64
- Goal NOT achieved (phase 17 not reached). Runner unchanged 24AEDCD8 (gated), 0 src/, SaveData 112B189E.
- GES chain resolved: the 0x80A87700+i*0x20 objects are only slot-index records (not containers). The field map's 66 command containers are the loaded "fixeddata" chunk at 0x923B0C80 = levels.pkh record 2206 (uoff D6C8497D, pk 0x144F5C0..0x1481BA0, usize 0x325CC); container 0x20 @ 0x923CBC18 = pk 0x146A558, 0xD5 @ 0x923E2410 = pk 0x1480D50 (bytes identical). GES state 0x815C16C0 (+0x88 scenarioData 0x815C0AE0, +0xE8 entry table 0x81642F90, +0x90 cursor, +0x94 current container, +0x100 slot table 0x81841FB0); entry idx -> node/container id = *(entry+0x28) (u32 table at 0x809A093C); state+0x148 = 0x81860C50 (the "sub-condition" table fn_803ACE18 uses; each record is the self index).
- Event 415 (0x19F) is launched by container 0x63 = entry 31 (149.88,13.00,5.42) at phase 10->11 (hide tutorial; matches session-57 Event 415 f8478-8810) — the round-52 "Event 415 next after 414" hypothesis is DEAD. Event 414 (0x19E) <- container 0x1F (entry 14) / 0x1E (entry 13). Field chunk op-0x25 map: 0x02/0x16->0x192, 0x4F->0x193, 0x6F->0x195+0x197, 0x23->0x197, 0x1E/0x1F->0x19E, 0x63->0x19F, 0x08->0x1A3+0x1A4, 0x3A->0x1A2+0x1A3, 0x1B->0x1A6, 0x33->0x1BF, 0x68->0x1BE, 0x16->0x1F41. NONE of the 23 active scripts at f38000 contains op 0x25; the op-0x25 launchers (0x08/0x3A/0x1B/0x68/0x33) are inactive (entries 35/39/12/32/46). EventMgr mode-0 setup table (player+0x648+4==0) has 25 events: 0x04,0x16,0x1C,0x22,0x2A,0x19D,0x19E,0x1BA,0x1BB,0x19F,0x1A0,0x1BC,0x1BD,0x1A1,0x1A2,0x1BE,0x1BF,0x1A3,0x1A4,0x16A,0x16A,0x15D,0x15C,0x15E,0x15F (slot order; other mode tables at 0x8014E57C/0x8014E724).
- Console wait6 (`_s64_console_post414_wait6.py`): world+0x10FC=1 & +0x5674=1 at phase 11, preload, 414-end and terminal (lv66=33) — console-faithful, melee disabled by design. lv64/lv65 are op 0x23 percentages of TeamAI E15 (key2 id11) / E16 (key2 id12) recomputed by container 0x49 — NOT timers (the wait5 100->50/0 drain = the two ally entries dying); wait6 needed the 3 ally items marked dead (flags |= 4) to reach phase 14 (then 15 at 144.85 s, 16 at 156.33 s, Event 414, A+LUP, ground fight -> (375.37,5,-598.73), lv66=0x21, E18 flags [26,26,26,26,22,22,22,26,26]). Console ZR: +0xFC0=0x817447C0 (archer), +0x12A4=0x05016020; ZR+A and ZR+B do nothing; X sets world+0x54E4=1 (menu) and stayed 1 -> Y/ZL/PLUS/MINUS/1/2 in that battery are VOID. Savestate: Shift+F5..F8 with foreground hit still wrote no file -> use the menu/a different hotkey path.
- Port (24AEDCD8, TLS_PAD_MASK_WRITE=0, player at (567.71,5,-619.42)): ZR 38101 -> +0xFC0=0x8166DAC0, +0x12A4=0x05016020 at f38104 (s69a/s69b); ZR+A/B/ZL add nothing. Entry 35 box poke (player to (208.91,5,-598.29) f38001-39000, s69f) does not trigger (gvar 16, lv66 33, EventMgr byte-identical) — leaf test + player-state gate pass, so the facing/distance pre-test or the candidate list blocks it. Stick at f38000: LDOWN ~= -x, LLEFT ~= (-0.55,-0.84), LUP ~= (+0.53,-0.85), LRIGHT ~= (+0.87,+0.5); TLS_NAV failed there (s69c walked east).
- NEXT: (1) port battery ZR+ZL/PLUS/MINUS/1/2 (no X) + ZR+right-stick + analog L/R triggers (mask off) watching +0xFC0/+0x12A4/+0x560/archer flag 0x8166DAF8; (2) entry 35 by real walk + facing (LDOWN from f38000) or poke facing; (3) find what sets gvar 1001=4 -> container 0x87 (slot 81) scripted archer kill (op 0x3A kind2 ids 0x15/0x16/0x17); (4) savestate via menu/hotkey.

## SESSION 64 ROUND 2 UPDATE (goal round 2) — see §27cn Round 65
- Goal NOT achieved (phase 17 not reached). Runner unchanged 24AEDCD8 (gated), 0 src/, SaveData 112B189E.
- WEAPON-MODE DISPATCH (0x800E5710): player+0x648 (class "Sword", vtable 0x807975E8) +4: 0 -> fn_800E62AC (sword handler), 1 -> fn_800E7650 (gun/other handler); the same +4 selects the EventMgr setup table (0/1/2 at 0x8014E130 / 0x8014E57C / 0x8014E724). Console + port are both in sword mode (sword+4=0, gun object+4=1; port sword obj 0x814D1CE0, gun 0x814D1FC0). The sword handler's only attack (action 9 -> fn_8016D74C) is gated by fn_803761AC = (world+0x10FC==0), and the console has +0x10FC=1 -> the player cannot attack in sword mode after Event 412. The gun handler fn_800E7650 queries actions 0x11/0x12/0x16/0x1E/7/0x1A/0x1B/6; with ZR held (+0x55C==1) it sets +0x12A4 |= 0x10 (gun-aim bit) and +0xFC0 = target via fn_800FFE68; A-in-aim is reachable only after bit 0x10 is set.
- s69g (TLS_POKE 0x814D1CE4=1 + ZR 38101): f38102 fn_800E7650+0x380 sets +0xFC0=0x8166DAC0, +0x12A4=0x05016010; ZR+A/B/1 give no watch transition on +0xFC0/+0x12A4/+0x560/archer flag, but the player dump changes at +0x2DC (5->0x1C0), +0x2E0 (0x8159F94C->0x815A0E10), +0x2E4 (float 1.0->14.0->9.0), +0x10DC (0->1), +0x10E0 (0->0x817E6210), +0x110C (1->0x01000001): the A press in gun mode DOES start something (fn_80155790 -> fn_80084320(0x20) + fn_801B0D88 action object; +0x10E0 = 0x817E6210). Next: identify that object/action and whether it is a shot/projectile that can damage the archers.
- Entry 77 = script 0x9E (node at levels.pk 0x1478834) sets gvar 1001=4 (the condition of the archer-kill container 0x87 / slot 81), then gvar 0xA=1, local 4=1, op 0x24/0x2C/0x1F/0x1C/0x15 gimmick 0x1770 ids 9..14 state 2. Entry 77 box: pos (436.55,0,-724.71), ext (2.0,109.8,160.6) (x 434.55..438.55, y ±109.8, z -885.3..-564.1).
- Position pokes do NOT trigger entries 35/77: s69f (entry-35 box centre (208.91,5,-598.29)) and s69h (entry-77 box centre (436.55,5,-724.71)) -> gvar 1000=16, gvar 1001=0, lv66=33, EventMgr byte-identical; s69d (LDOWN walk (567.71,5,-619.42)->(433.76,5,-608.64), crossing entry 77's x-range at z ~ -609..-610) -> gvar1001=0 in world dumps f38300/f39000. So fn_803ACE18 is only called for the entries the GES update visits (entry tree / candidate list, GES 0x815C0B60 area, list 0x816270F0 count 0x3A=58) plus the facing/distance pre-test at 0x8039AD78-0x8039ADEC (candidate+0x40 != 0); entries 35/77 seem not visited at phase 16. Next: parse the candidate tree at f38000 and the fn_8039ADFC caller iteration; find what activates entry 77's candidate (streamed area list). Note the field chunk is the same map for phases 2..26 (containers write gvar 1000 = 2..26; sub-stage nodes write gvar 1001 = 1..12 at pk 0x1476e54..0x147f6ac).

## SESSION 64 ROUND 3 UPDATE (goal round 3) — see §27cn Round 66
- Goal NOT achieved. Runner 24AEDCD8 (gated), 0 src/, SaveData 112B189E.
- BOWGUN = HOLD ZL IN THE HIDE/COVER STATE (+0x12A4 bit31 set, +0x139C==0, action 0x15=ZL via fn_801240B4, +0x143C<=0) -> fn_80153FA0 -> fn_80153FD8 sets player+0xC48 (1) -> the field control's equip block: +0xC48!=0 && +0x48==0 && (*(0x8087F0A8)=0x80C96D80 +0x278!=0 && manager(0x80F6CFF0)+0x11C==1) -> fn_8014DEE4(player,1): player+0x674=1, player+0x648 = *(player+0x654+4) = Bowgun 0x814D1FC0 (+4=1 -> gun handler fn_800E7650). Weapon slots at player+0x654 = [0x814D1CE0 Sword (+4=0 -> fn_800E62AC), 0x814D1FC0 Bowgun (+4=1)]. gvar 0x25 (37) fallback when +0x674<0: ==1 equip, ==2 + fn_8013539C()!=0 equip. ZL release (fn_80154344) clears +0xC48 and +0x12A4 bit 0x4000 -> sword back.
- PORT s69j (snap_phase16_f34000_m16_v2.bin, ZL 34001-34151): f34001 +0xC48 0->1 and +0x648 0x814D1CE0->0x814D1FC0 / +0x674 0->1; f34152 +0xC48->0, +0x12A4 0xC5016000->0xC5012000, sword back. s69k1 (ZL+ZR+A): bowgun equipped (+0x674=1) but +0x12A4=0xC5016000 (bit31) -> gun handler fn_800E7650 returns early (0x800E7730) -> +0xFC0=0, bit 0x10 never set. s69k2 (ZL + A tap + ZR + A): A tap did not clear bit31. NEXT: get bowgun equipped (+0xC48=1) with bit31 clear and +0x55C==1 (e.g. does the CoverSlip while ZL held keep +0xC48? or a crouch-aim action), then ZR aim + A fire -> watch archer flags 0x8166DAF8/0x816710F8/0x816746F8, local66 0x8116C43C, gvar1000 0x81169244.
- GES ENTRY-SCRIPT SELECTION (fn_80396298): entry+0x44 mode bit vs world+0x5694 (bit0 when ==0, bit1 when !=0); entry+0x30 gvar gate; script list entry+0x28/count entry+0x24 last->first; range [inst+4,inst+8] vs world+0x10D0; all condition records (inst+0x10, count inst+0xB0, stride 0x14) via fn_8039C7F0 (op 5 ==; 6..10 relations); if world+0x1B!=0 matched script must carry a {type1,varid 0x1B} condition. fn_80395848 applies to the slot table. fn_8039AB10 = trigger-candidate pass over ACTIVE slots (entry+0x40 facing pre-test + fn_803ACE18). THE gvar 1001 SUB-STAGE CHAIN = MODE 2 (world+0x5694 != 0): 34 entries f44=2 (69,71-93,...) -> inactive at f38000 (+0x5694=0, slots 69..92 = 0xFFFFFFFF) -> entry 81 (scripts 0x87 guard gvar1001==4 / 0xB0) is NOT the phase-16 archer kill (0x87 = 3x op 0x3A kind2 ids 0x15/0x16/0x17 -> fn_801765D8; bridge texts). CONTAINER 0xB7 (slot 96, guard gvar1000==16, f44=1) = archer monitor: local67=pct(E10); op0x0B IF local67==0 THEN gimmick 0x1770 ids 0x259-0x25E state 1, op0x18, op0x26 local0x6D, op0x3E (0x13A9/0x13AD), op0x1C kind3 id3 w4=2 v=0x12C ELSE end. op0x0B = conditional (fn_8039E8A8): true->cmd+w7 (0 fallthrough/1 end/else target), false->cmd+w9. Phase-17 container 0x20 full 27 cmds decoded in the dossier.

## SESSION 64 ROUND 4 UPDATE (goal round 4) — see §27cn Round 67
- Goal NOT achieved. Runner 24AEDCD8 (gated), 0 src/, SaveData 112B189E.
- CROUCH STATE: GES op 0x0F (fn_8039EACC at 0x8039EB64) calls fn_8016E970(player, 5) -> player+0x55C = 5 unless *(0x8087F0A8)+0xB8 != 0 and the current sequence id (*(0x8087F490)->+0x263C->+0x50) is 2 or 4. Port s69l/s69n (post-414 hide state 0xC5016000, ZL held, LUP 34900+): +0x55C 1->5 at f34917 (17 frames after the stick); with state 5 the A+LUP CoverSlip (needs +0x55C==1) never runs.
- HIDING BIT: fn_80155DAC(player, r4) sets +0x12A4 bit 0x40 = (r4 | +0x12A8 bit 0x4) (early-out if bit 0x4 && bit 0x40==r4). fn_800E7650's bit 0x40 branch (0x800E774C) clears +0xFC0, queries action 0x12, else fn_80155DAC(player,0).
- s69o: ZL held + POKE 0x8159F6C4:0x05016000 @34050-34052 (clears bit31) + ZR 34150+ + A 34200-34260: f34050/53 fn_80155DAC sets bit 0x40 (-> 0x05016040) -> gun handler blocked: +0xFC0=0, bit 0x10 never set, no archer change (f34300 dump +0x55C=1 +0x560=0x62 +0x648=bowgun +0x674=1 +0xC48=1 +0x12A4=0x05016040). So aim requires +0x12A4 bits 31 and 0x40 clear AND +0x55C==1 AND +0x648=gun (index 1).
- NEXT: test poking +0xC48=1 (0x8159F068) in the un-hidden 0x05016000 state (snap_phase16_f38000_v2.bin) to see whether the gun handler aims/fires with the bowgun equipped; then find the game path that sets +0xC48 (or gvar 0x25=1) in the un-hidden state; watch archer flags 0x8166DAF8/0x816710F8/0x816746F8, local66 0x8116C43C, gvar1000 0x81169244.

## SESSION 64 ROUND 5 UPDATE (goal round 5) — see §27cn Round 68
- Goal NOT achieved. Runner 24AEDCD8 (gated), 0 src/, SaveData 112B189E.
- BOWGUN AIM+SHOT (un-hidden state): s69p (snap_phase16_f38000_v2.bin; POKE 0x8159EA68=0x814D1FC0 & 0x8159EA94=1 @38001-38800; ZR 38050-38800; A 38150-38210): f38050 ZR -> +0xFC0=0x8166DAC0 (archer0 target) & +0x12A4=0x05016010 (gun aim bit 0x10) via fn_800E7650+0x380; f38152 aim cleared by fn_800E4278+0x1404 (0x800E567C); f38172 re-acquired. s69q: f38150 +0x560 0x5A->0x62; +0xF80 0->0x80B47E10 = chr::ControlShoot (vtable 0x80782000, ctor fn_801C7918, created via fn_80165C5C lr 0x800E90F4 = fn_800E8FB8 action-6 path; +0x10DC aim model 1->0); f38170 action ended (fn_80139B04); f38172 aim re-acquired (fn_80129978 recreate model 0x817E6210). ControlShoot ctor sets +0x560=0x62, calls fn_80097C08 with ids 0x17D..0x181 five times, stores vecs.
- The shot does NOT damage the archer: archer0 item flags stay 0x22 (alive), only the +0xB8..+0xE0 matrix words change (archer turns); no local66/gvar change. Open: why no hit (ledge geometry between y=5 and y=95? range? +0x1260 aim-target array vs +0xFC0? +0x12A4 bit 0x400? the damage op inside motcmd 0x17D..0x181?). NEXT: test from a clear line/other target, or trace ControlShoot's damage (fn_80097C08 ids), or check the +0x12A4 bit 0x400 / +0x1260 array.

## SESSION 64 ROUND 6 UPDATE (goal round 6) — see §27cn Round 69
- Goal NOT achieved. Runner 24AEDCD8 (gated), 0 src/, SaveData 112B189E.
- ControlShoot (obj 0x80B47E10 @f38160, s69r): [0]=vtable 0x80782000, +4=player, +8=0x81042900 = fn_80219E6C(0x133) shot-data record (global array *(0x8087F2C8)/*(0x8087F2CC) stride 0xD0, record+4==id); record: +8 ptr "Arrow" (UTF-16BE at 0x810101CC), +C ptr name, +40 1.0, +44 100000.0, +4C 35.0, +64 4, +68 10, +B0 0xC8, +C4 1.
- s69s (bowgun poked, ZR held, two A shots 38150-38210 & 38300-38360, dumps f38215/f38500): archer0 item (0x8166DAC0) flags stay 0x22 BUT +0x100 1->2, +0x10C 1->2, +0x2BC 0x08030140->0x08030240 (state bit), transform +0x110..+0x13C, +0x2E4 float 80.35 -> 85.05 (f38215) -> 15.75 (f38500). So the shot registers on the archer (aggro/state) but does NOT kill it.
- EVENT::SEQUENCE objects: 10 loaded at 0x8181BF00 + n*0x4C0 (vptr 0x807943E0, +0x14 seq id 0xA7B..0xA84, +0x1C next chain); events 0x19D/0x1A0/0x19A/0x1A1 NOT loaded; the 25-event 0x8014E130 list = player event-slot registration (fn_8014C0B4), not the loaded set; no field-chunk container references 0x19D/0x1A0/0x1A1 with op 0x25.
- NEXT: archer item HP/damage field and why the Arrow does not kill (multiple hits? +0x100 hit counter/state?); ControlShoot vtable methods; shot-data pointer tables (0x810101CC "Arrow"/0x810101D8); or find the event that runs the bowgun.

## SESSION 64 ROUND 7 UPDATE (goal round 7) — see §27cn Round 70
- Goal NOT achieved. Runner 24AEDCD8 (gated), 0 src/, SaveData 112B189E.
- CORRECTION: the archer0 item changes (+0x100 1->2, +0x10C 1->2, +0x2BC 0x08030140->0x08030240, transform) are the AIM LOCK (ZR) reaction — s69u (ZR only, no A) produces the same changes -> the arrow shot currently has NO observable effect on the archer (no damage, no flags). +0x2E4 = animation time (0x80098314), not HP.
- s69t (8 A presses, ZR held): every shot fires (aim cleared fn_800E4278+0x1404, re-acquired 20f later); archer0 unchanged beyond the aim reaction; flags 0x22; gvar1000=16, gvar1001=0.
- ControlShoot shot object: +0xC vec (142.94,5.53,-629.3), +0x18 vec (0.573,0,-0.819) from fn_800E932C; action sets player+0x55C=6/+0x560=98; shot-data record 0x133 "Arrow" used; end check fn_801C815C reads motion 0x17D/0x17E + model+0x234 + fn_80097C08(*(obj+0x24)).
- NEXT: where the arrow spawns/does damage: motcmd 0x17D..0x181 (fn_80097C08 / /database/motcmd/), battle context (player +0x48 battle mode / BattleManager / attack permission), or archer HP in the actor struct beyond item+0x400.

## SESSION 64 ROUND 8 UPDATE (goal round 8) — see §27cn Round 71
- Goal NOT achieved. Runner 24AEDCD8 (gated), 0 src/, SaveData 112B189E.
- SYMBOL TABLE config/symbols.txt names the battle/hitbox pipeline: hurtbox_processHitDamage 0x801092C8, hurtbox_testCollisionLayer 0x80108C10, hurtbox_testCollisionFlags 0x80108F38, hurtbox_dispatchHitEvent 0x80109828, battle_canTargetActor 0x8016F3D0, battle_awardExp 0x801765D8, battle_applyStatusEffect 0x8016EB48, battle_updateTargetAggro 0x80170A20, battle_updateActorStatus 0x80178A6C, skill_calculateDamage 0x800616C0, enemy_calcAttackTrajectory 0x8012DF7C, weapon_getDamageParam 0x8044D3A0, arms_calcWeaponHitbox 0x805A6614.
- hurtbox_processHitDamage callers incl. 0x800E5194 (field-control sword attack), 0x8012E1D8.. (enemy attack trajectory), 0x8010D1A4/0x8010D304, 0x801775CC, 0x801BFCF0/0x801BFD08, 0x801C99F4/0x801C9A08 (fn_801C951C, ControlShoot neighbourhood).
- fn_800E932C (aim geometry, called from the field control pre-dispatch 0x800E3B60, out vec → player+0xFA4) is the source of the ControlShoot +0xC/+0x18 vecs.
- NEXT: find the arrow projectile class that consumes the shot-data record (stride 0xD0, id +4, +0x44 speed 100000.0, +0x4C 35.0, +0x68 10) and calls hurtbox_testCollisionFlags/hurtbox_processHitDamage; verify it spawns after A (watch the class ctor / hurtbox calls at f38150-38170).

## SESSION 64 ROUND 9 UPDATE (goal round 9) — see §27cn Round 72
- Goal NOT achieved. Runner 24AEDCD8 (gated), 0 src/, SaveData 112B189E.
- NEGATIVES: s69v gvar 0x25 (0x81168338)=1 poke -> archer0 flags 0x22 (same aim-only diff); s69w TLS_PAD_MASK_WRITE=0 + pressed A 38151-38211 -> shot starts f38156, re-aim f38176, archer0 flags 0x22. Neither unlocks damage.
- Arrow shot data = "/boot/arrow_set.csv" (stride 0xD0 records, id +4, name "Arrow" +8); no gmk arrow class; chr::Control* has no shot/bullet class.
- Model commands: fn_80097C08 sets slot records (0x30 bytes at model+0x22C; table model+0x228, count +0x224, 12-byte entries, entry+8 data ptr); ControlShoot vtable+0xC fn_801C815C reads player motion +0x2DC (0x17D/0x17E), model+0xB0+0x234 anim time vs fn_80097D7C(model,0), then fn_80097C08(model,0,*(obj+0x24)=1).
- NEXT: dump the model command table entries / motcmd data for ids 0x17D..0x181 and id 1 to find the shot event; trace whether any arrow entity is created by the model command.

## SESSION 64 ROUND 10 UPDATE (goal round 10) — see §27cn Round 73
- Goal NOT achieved. Runner 24AEDCD8 (gated), 0 src/, SaveData 112B189E.
- The player model (0x8159E4D0) command table: count +0x224=570, ptr +0x228=0x8159F910, 12-byte entries {vtable 0x8078FE50, motion-data, event data}; ids 0x17D..0x181 (entries 381..385) = data/motion/na000_atg00..atg03 .motion clips ("attack gun" motions); id 1 = na000_wtm00_00.motion (wait).
- So the arrow spawn/damage must be an ANIMATION EVENT inside na000_atg0*.motion (loaded data at 0x92519E30 / 0x92518110 / 0x925164D0 / 0x92514830 / 0x92512B90); the port has port/generated/c_only/game_anim_event.c.
- NEXT: decode the anim events of na000_atg0*.motion (shot/hit op, shot-data id 0x133 "Arrow" or hurtbox/attack call) and check whether the port fired them during the ControlShoot (f38150-38170); if the anim-event dispatcher never runs, that is why the arrow never spawns.

## SESSION 64 ROUND 11 UPDATE (goal round 11) — see §27cn Round 74
- Goal NOT achieved. Runner 24AEDCD8 (gated), 0 src/, SaveData 112B189E.
- 0x92519E30 (atg00 "anim" data) = animation node/bone physics records ("anmn" blocks, bones rightarm/rightleg/mant_m2/leftupper/rightcoat2...) — NOT shot events.
- game_anim_event functions = fn_802747D0..fn_8027606C (call hurtbox_dispatchHitEvent / battle_updateTargetAggro / battle_awardExp); s69x DumpAtPc on all 9 = 0 hits during aim+shot (f38050-38290; shot fires f38152).
- NEXT: find the motion-event dispatch path (callers of fn_802747D0 / the motion loader) and whether na000_atg00.motion has an event record; compare with a motion known to dispatch a hit (e.g. the ground fight kills via battle_awardExp).

## SESSION 64 ROUND 12 UPDATE (goal round 12) — see §27cn Round 75
- Goal NOT achieved. Runner 24AEDCD8 (gated), 0 src/, SaveData 112B189E.
- ControlShoot +0x18 (0.5733, 0, -0.8190) is a UNIT DIRECTION and it is HORIZONTAL; +0xC (142.94, 5.53, -629.3) normalizes to (0.2215, 0.0086, -0.9752) — also horizontal. Needed direction to archer0 (599.62, 95.2, -664.97) from the player (567.71, 5, -619.42) is (0.301, 0.851, -0.430): the shot aims FLAT and passes ~90 units under the archers. That explains why the arrow never damages them.
- NEXT: decode fn_800E932C's out1/out2 pitch logic (from fn_800E8FB8) — why the aim direction stays horizontal when +0xFC0 = target is set; or console oracle the same ZR+A to compare the shot object dirs.

## SESSION 64 ROUND 13 UPDATE (goal round 13) — see §27cn Round 76
- Goal NOT achieved. Runner 24AEDCD8 (gated), 0 src/, SaveData 112B189E.
- Analysis only: both shot vectors from fn_800E932C(player,&out1,&out2,r6=1 via fn_800E8FB8) are horizontal with two different yaws (out1 (0.2215,0.0086,-0.9752) ≈ -77.2°, out2 (0.5733,0,-0.8190) ≈ -55.0°); r6=0 is the pre-dispatch mode storing player+0xFA4.
- The pitch must come from the aim camera or the target +0xFC0 in fn_800E932C (stores at 0x800E9E44/0x800E9E48/0x800E9EB0/0x800E9EB4).
- NEXT: read fn_800E932C's pitch inputs; compare port camera/aim state under ZR with the console oracle.

## SESSION 64 ROUND 14 UPDATE (goal round 14) — see §27cn Round 77
- Goal NOT achieved. Runner 24AEDCD8 (gated), 0 src/, SaveData 112B189E.
- fn_800E932C (788 lines) does NOT read the aim target (+0xFC0) or the camera: only player+0x528 (position, 5 reads) and +0x12A4 (flags, at 0x800E93A4 and 0x800E948C).
- The flat shot direction comes from a +0x12A4-flag branch. NEXT: read the branches around those two +0x12A4 reads to enumerate the bits and find which adds pitch; note console sword-aim +0x12A4=0x05016020 (bit 0x20) vs port gun-aim 0x05016010 (bit 0x10).

## SESSION 64 ROUND 15 UPDATE (goal round 15) — see §27cn Round 78
- Goal NOT achieved. Runner 24AEDCD8 (gated), 0 src/, SaveData 112B189E.
- fn_800E932C's two +0x12A4 reads: 0x800E93A4 extrwi bit 0x40 (hiding → cover aim geometry, fn_80092814 on player+0xB0) and 0x800E948C srwi bit31 (hidden → cover path, +0xC48, fn_80153B44); the port gun-aim state (0x05016010, both bits 0) takes the normal path .L_800E99BC → flat dirs are by design.
- Open: how the archers at y=95.2 are hit from y=5 — climb onto the wall? shot homing (+0x44=100000.0)? different weapon state? NEXT: check whether the map has a reachable upper level near the archers (walk/climb), or whether the shot data implies homing.

## SESSION 64 ROUND 16 UPDATE (goal round 16) — see §27cn Round 79
- Goal NOT achieved. Runner 24AEDCD8 (gated), 0 src/, SaveData 112B189E.
- No symbol names with homing/projectile/bullet. Open question: how the archers at y=95.2 are hit from y=5.
- Lead: the shot-data record 0x133 has +0x4C = 35.0 (a range?) while the target is ~105 units away from (567.71,5,-619.42) and ~90 units above; the arrow may be range-limited and expire (or the player must get within range / climb to the wall). NEXT: read the ControlShoot update fn_801C815C / fn_80165C5C for a distance/range test against the shot data +0x4C, and test a shot from closer (or on the wall).

## SESSION 64 ROUND 17 UPDATE (goal round 17) — see §27cn Round 80
- Goal NOT achieved. Runner 24AEDCD8 (gated), 0 src/, SaveData 112B189E.
- s69y (player poked to y=95.0 next to the archers, +0x52C=0x42BE0000, bowgun poked, ZR 38100+, A 38150-38210): player (573.1,95.0,-619.1); aim locks archer1 (0x816710C0 at +0xFC0); shot fires (+0x560=0x62, *+0x12A4=0x05016010); NO kill — local66 had no change line (still 33) through f38290; archer0 flags 0x22. Height/range not the whole story; the arrow damage is never applied.
- NEXT: dump archer1 (0x816710C0) item after the shot and watch its flags; find the arrow entity (shot-data ptr 0x81042900 / fn_801C815C callers) and the gun's hurtbox call path.

## SESSION 64 ROUND 18 UPDATE (goal round 18) — see §27cn Round 81
- Goal NOT achieved. Runner 24AEDCD8 (gated), 0 src/, SaveData 112B189E.
- CAVEAT: game_anim_event.c group (fn_802747D0..fn_8027606C) is mixed (combat/npc/quest/camera externs) — its 0-hit DumpAtPc (s69x) does not prove the motion event never runs.
- Open: shot fires (shot-data 0x133 "Arrow") but never damages. NEXT: find the true motion-event dispatcher (readers of the model command entries / "anim" blocks); find readers of shot-data 0x81042900; check the map for an upper level near the archers.

## SESSION 64 ROUND 19 UPDATE (goal round 19) — see §27cn Round 82
- Goal NOT achieved. Runner 24AEDCD8 (gated), 0 src/, SaveData 112B189E.
- "anim"/"anmn" tags are rodata only (motion files are opaque binary) — cannot find the motion-event dispatcher that way.
- NEXT: find readers of model command entries (0x8159F910, vtable 0x8078FE50) / anim clip data 0x92519E30; find readers of shot-data 0x81042900 (+0x44 100000.0, +0x4C 35.0, +0x68 10); scan the map (levels.pk rec 2206 at 0x923B0C80) for an upper-level entry near the archers.

## SESSION 64 ROUND 20 UPDATE (goal round 20) — see §27cn Round 83
- Goal NOT achieved. Runner 24AEDCD8 (gated), 0 src/, SaveData 112B189E.
- Shot-data field readers scan (window with +0x44, +0x4c, +0x68 floats/word) gives 92 candidate functions — too broad.
- NEXT: narrow by the record's distinctive fields (+0x40 1.0, +0x48 1, +0xB0 0xC8, +0xC4 1), or DumpAtPc sweep over the shot window on the candidates.

## SESSION 64 ROUND 21 UPDATE (goal round 21) — see §27cn Round 84
- Goal NOT achieved. Runner 24AEDCD8 (gated), 0 src/, SaveData 112B189E.
- Static shot-data reader narrowing failed (2299 functions with >=6 offset reads). Static approach exhausted.
- NEXT (runtime): DumpAtPc sweep over f38145-38175 on the 92 candidates; or memory-scan MEM1/MEM2 after the shot for 0x81042900 (shot-data ptr) to find any arrow object.

## SESSION 64 ROUND 22 UPDATE (goal round 22) — see §27cn Round 85
- Goal NOT achieved. Runner 24AEDCD8 (gated), 0 src/, SaveData 112B189E.
- s69z: -DumpAtPc on the ControlShoot class + fn_800E932C/fn_800E8FB8 (known to run) reports 0 hits -> THE DumpAtPc INSTRUMENT IS NOT FIRING (format/hook); the earlier s69x 0-hit result is NOT evidence.
- NEXT: positive-control DumpAtPc (single PC with/without 0x, addr token 0) or another instrument to tell whether fn_801C951C / the ControlShoot update execute after the shot.

## SESSION 64 ROUND 23 UPDATE (goal round 23) — see §27cn Round 86
- Goal NOT achieved. Runner 24AEDCD8 (gated), 0 src/, SaveData 112B189E.
- DumpAtPc works with a NUMERIC addr (not r3) and ONE PC per run (+ optional minframe as 5th field); colon-lists give 0.
- s70d: fn_801C951C (hurtbox_processHitDamage call sites 0x801C99F4/0x801C9A08) = 0 hits in the shot window f38140-38299 while the shot fires (fn_801C7918 ctor runs, +0x560 0x5A->0x62). The hit-resolution path is never entered.
- NEXT: xrefs of fn_801C951C in asm and the gate on its caller (codes 0xC/0xD, *(0x8087F048)); DumpAtPc fn_801C815C (ControlShoot update) with minframe.

## SESSION 64 ROUND 24 UPDATE (goal round 24) — see §27cn Round 87
- Goal NOT achieved. Runner 24AEDCD8 (gated), 0 src/, SaveData 112B189E.
- fn_801C951C is vtable slot +0xC of lbl_807821E0, installed by fn_801C9384 (ctor); sibling vtable lbl_80782168 is installed in fn_801C8F10 whose only caller is fn_8016D4B4 (battle). Chain to the hurtbox hit: fn_8016D4B4 -> fn_801C8F10 (0x80782168) -> fn_801C9384 builds 0x807821E0 object -> +0xC fn_801C951C.
- NEXT: DumpAtPc on 0x8016D4B4 / 0x801C8F10 / 0x801C900C in the shot window (minframe 38140) to find where the chain stops.

## SESSION 64 ROUND 25 UPDATE (goal round 25) — see §27cn Round 88
- Goal NOT achieved. Runner 24AEDCD8 (gated), 0 src/, SaveData 112B189E.
- Correction: 0x8016D4B4 is a call site (bl fn_801C8F10) inside fn_8016D454. fn_8016D454 (alloc 0x1C + fn_801C8F10) = 0 hits in the shot window (s70f). Its callers: 0x803249CC, 0x80461DB4, 0x805677B0, 0x80567844 — not the field-control/ControlShoot path.
- So the bowgun shot never builds the 0x80782168/0x807821E0 hitbox object. NEXT: identify the four callers; find the real arrow object (readers of shot-data 0x81042900); DumpAtPc fn_801C815C with minframe.

## SESSION 64 ROUND 26 UPDATE (goal round 26) — see §27cn Round 89
- Goal NOT achieved. Runner 24AEDCD8 (gated), 0 src/, SaveData 112B189E.
- s70g: fn_801C815C (ControlShoot vtable+0xC update) runs every 2 frames from f38150 (r3=0x80B47E10, lr=0x80139ADC) — the shot action updates normally, only advancing the motion.
- fn_8016D454 callers resolve to fn_803241E8, fn_80461838, fn_80567600 (three other modules) — the hitbox object factory the bowgun never calls.
- NEXT: identify those three (RTTI/vtable names, rodata strings) and find what is meant to create the Arrow's hitbox.

## SESSION 64 ROUND 27 UPDATE (goal round 27) — see §27cn Round 90
- Goal NOT achieved. Runner 24AEDCD8 (gated), 0 src/, SaveData 112B189E.
- RTTI: vtable 0x80782168 = chr::ControlTurnQuadruped (RTTI "chr::ControlTurnQuadruped"), vtable 0x807821E0 = chr::ControlUseSkill (RTTI "chr::ControlUseSkill"). So fn_801C951C (hurtbox_processHitDamage caller) = UseSkill, a player SKILL action — NOT the bowgun. Rounds 23-26 chased the wrong branch; the bowgun's 0 hits there is by design.
- All hurtbox_processHitDamage callers: fn_800417E8, fn_800E4278 (sword attack), fn_8010CF28, fn_8012DF7C (enemy trajectory), fn_801342D0, fn_80176E30 (battle), fn_801BE630, fn_801C951C (UseSkill). s70h: fn_8010CF28 = 0 hits in the shot window.
- NEXT: DumpAtPc fn_800417E8 / fn_801342D0 / fn_801BE630 / fn_80176E30 in the shot window, or find what spawns the Arrow projectile (anim/model command 0x17D..0x181).

## SESSION 64 ROUND 28 UPDATE (goal round 28) — see §27cn Round 91
- Goal NOT achieved. Runner 24AEDCD8 (gated), 0 src/, SaveData 112B189E.
- All hurtbox_processHitDamage caller functions probed in the bowgun shot window: fn_800417E8 0, fn_801342D0 0, fn_801BE630 0, fn_80176E30 120 (always-on battle update, every 2 frames). No shot hit path executes at all — ControlShoot is an animation-only action; shot-data 0x133 "Arrow" is stored but never consumed.
- NEXT: check whether phase 16 wants the bowgun at all (container 0x87/entry 81 is mode 2/inactive), and look for a different action/class that spawns a real projectile.

## SESSION 64 ROUND 29 UPDATE (goal round 29) — see §27cn Round 92
- Goal NOT achieved. Runner 24AEDCD8 (gated), 0 src/, SaveData 112B189E.
- Reassessment: the port's bowgun (chr::ControlShoot, action id 6) is animation-only; all hurtbox hit callers probed (7 zero, fn_80176E30 = always-on battle tick); the hitbox class chain belongs to UseSkill (chr::ControlUseSkill) / TurnQuadruped. The archer-kill container 0x87/entry 81 is MODE 2/inactive at phase 16.
- NEXT (final round): a console oracle run at phase 16 (savestate after Event 414): does a ZR+A bowgun shot spawn/damage the archers at all? Or record the blocker honestly.

## SESSION 64 ROUND 30 UPDATE (final round) — see §27cn Round 93
- Goal NOT achieved, left ACTIVE. Runner 24AEDCD8 (gated), 0 src/, SaveData 112B189E, no runner/Dolphin running.
- Bowgun (chr::ControlShoot) is animation-only; no shot hit caller runs; hitbox classes = ControlUseSkill / ControlTurnQuadruped; archer-kill container 0x87/entry 81 mode 2/inactive.
- Decisive next experiment: console oracle at phase 16 with a savestate after Event 414 — does ZR+A bowgun spawn/damage anything, or how do the archers die?
