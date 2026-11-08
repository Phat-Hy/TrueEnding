# TRACK B — NEXT SESSION (paste as the first message of the session)

> Previous brief: `git log --oneline -- docs/NEXT_SESSION_TRACK_B.md`. Read `DEEPSEEK_HARNESS_HANDOVER.md`
> §5c.46 **AP-DZ4** first (the **row-emission queue is EMPTY, measured**: `triage_untouched.py` finds **2**
> functions with no row anywhere inside and **2** clean pieces in total, both the pcs AP-DK pruned for taking
> 0 calls in 3 520 frames — and Phase 1's link target is sized: **990/990 units compile**, so it is an
> **endianness retrofit of 996 pointer puns across 288 units**, not a compile problem), then **AP-DZ3** (the
> last two clean indirect targets; 1 727 rows), **AP-DZ2** (`hud_projectWorldPoints` `0x8009F444`, the biggest
> single one-target site at **596 997 calls**, is a **4-byte thunk** — and the row that FAILED that batch was
> the one the classifier called *clean*: `0x801F43E8` is HELD, its body hands the probe **sentinel** back as a
> return address), **AP-DZ** (the four highest-call unmigrated indirect targets, 846 541 calls), **AP-DY**
> (the **113 `UNPROVEN` rows are NOT a run-length problem**: 6 000 frames dispatches **0 of them** with
> counters identical to the 1 719-row run **to the digit**), **AP-DX** (the **latent inner-leader rows are
> landed**: 4 charge moves in 2 bodies, gate PASS at the UNCHANGED references with every counter identical to
> AP-DW to the digit), **AP-DW** (the same-chunk RETURN's **budget-tested credit**: 119 679 of 4 964 638
> charged −1 block, `[NativeCharge]` 43 369 338 → 43 250 228, popup re-recorded `05E45FF1` → `A81F3E35` on a
> controlled A/B), AP-DV (the register-disagreeing set 28 rows / 417 615 calls → **0 / 0**, now an acceptance
> criterion), AP-DU, AP-DT, AP-DS, AP-DR (the sentinel-store repair), AP-DQ, AP-DP, AP-DO, AP-DN, AP-DM,
> AP-DL, AP-DK, AP-DJ, AP-DI, AP-DH, AP-DG, AP-DF, AP-DE, AP-DD, AP-DC, AP-DB (§6, the indirect class),
> AP-CX §2, AP-CT §4, AP-CU, AP-CS §5, AP-CP.

You are **Track B** (native PC port) for *Project The Maybe(Not) Last Story*. Workspace
`G:\Program\Project The Maybe(Not) Last Story`, branch `track-b`. The destination is a native x86-64 build
from decompiled C, not a faster static-recompilation runner.

## The one-sentence state

**The accepted state is 1 727 rows — gate PASS attempt 1 at popup `A81F3E35…`, content `54CB46BD…`,
handover 1 680, save 1 348 992 / 29 344 B — with `[NativeCharge]` 43 245 805 = `[NativeLedger]`
(92 088 168 calls), 0 differing bytes, 0 `[NativeLeak]`, the register file compared on every one of the
79 086 384 piece calls with **0 disagreements**, and the last session's four results: **the latent
inner-leader charge defects are gone and the batch that removed them is provably neutral** (AP-DX),
**the 113 `UNPROVEN` rows are not a run-length problem and that is now measured** (AP-DY), **three
batches took the migrated share of the indirect class from 28.4 % to 64.7 %** — 2 716 243 of the
measured 4 201 355 indirect calls (AP-DZ, AP-DZ2, AP-DZ3) — and **the row-emission queue is EMPTY,
measured** (AP-DZ4), so the next work is a mechanism, not a batch.**

## State you inherit (verify, do not trust)

| item | value |
|---|---|
| runner | **1 727** manifest rows, `port_split_bl.py --check-rows` clean **1 727/1 727**, binary **`19F74C80…`** (`logs_ap/exe_batch41.sha256`), 295 objects, 136.25 MB |
| gate | **PASS attempt 1**, `logs_ap/gate_b43_apdz3.log` — handover 1 680, popup **`A81F3E35…`** (luma 89.89, bright>250 0.0185), content **`54CB46BD…`**, luma 89.89 / 38.20, save 1 348 992 / 29 344 B |
| counters | `[NativeCharge]` **43 245 805** = `[NativeLedger]` (92 088 168 native calls), `[NativeMem]` 1 344 922 796 bytes compared / **0 differing** / 0 non-RAM, `[NativePiece]` 79 086 384 calls, **0/0/0/0**, `[NativeSelftest]` PASS, `[NativeCheck]` 0, `[NativeLeak]` 0 |
| charge credit | **119 679** of **4 964 638** same-chunk RETURN pieces are charged **−1 block** (the decrementer was NOT exhausted, so the original chained); the other 4 844 741 stay at 0. `TLS_NATIVE_RETCHAIN=1` prints `[NativeRetCh]` with the split per row |
| `[NativeInline]` | **368 742** in-block calls, **4 715 686** chunk dispatches absorbed, **6** suspended-without-writing-lr, **218** stack words repaired (AP-DR). *(The outgoing brief said 368 764 / 4 715 708 / 5; `gate_b39_apdw.log.a1` itself says 368 742 / 4 715 686 / 6 — the brief had drifted, the counters did not move.)* |
| register check | **0 rows / 0 disagreeing calls at 3 520 frames** (`logs_ap/perf/apdz3_regs3520.log`, charge OFF, 82 068 442 piece calls). Run it with `pwsh -NoProfile -File tools/native_regs.ps1 -Tag <t> -Frames 3520` (`-Charge` for the other switch position) |
| the criterion | the gate command carries **`TLS_NATIVE_REGS=1`** and the `[NativePiece]` summary prints `register file compared on every call: YES (TLS_NATIVE_REGS=1) - 0 disagreements is a measurement, not an unarmed run`. A gate without it still passes; a gate with it cannot be fooled by an unarmed run |
| pixel A/B | `tools/ppm_diff.py` (**new in AP-DX**, validated against AP-DW's own recorded pair). Usage: `python tools/ppm_diff.py a.ppm b.ppm [--crop x0,y0,x1,y1]`; it prints differing pixels, the bounding box, mean/max &#124;Δ&#124; and which channels moved |
| held rows | **one row-wise: `0x801F43E8`** (`fn_801F43E8`, `game_save_slot.c`) — HELD by AP-DZ2 with its measurement inline: the emitted body hands the probe **sentinel** back as a return address (`pc_end=8FFFFFFC`, `MISMATCH-PC native=C0000000 oracle=800D28FC`, 2 930 differing bytes, 24 `[NativeCheck]` lines) while the rest of its batch is clean. `HOLD.txt` still lists its 4 pcs; `0x800BF100` (9-cycle drain), `0x8046E55C` / `0x804716B8` pruned |
| latent | **none known.** `fn_8046E890` and `net_listClearAll` are repaired and gated (AP-DX). `0x807251DC` is emitted in the body but deliberately **not a row** — the gate never dispatches it (0 call(s) / 2 100 frames) |
| unproven (113) | still commented `UNPROVEN (AP-DO)`; a run that reaches their content is **now the largest measured gap**. **AP-DY measured that run length is NOT the lever**: a 6 000-frame run dispatches **0 of 113** with counters identical to the 1 719-row run to the digit, and a post-3500 button poke dispatches none either (census moves 11 calls, so the pad IS read). They need **targeted input or a save-state**, not a wider window |
| indirect (measured) | 4 201 355 indirect calls over 707 sites; 582 sites (82 %) took exactly ONE target. **AP-DZ + AP-DZ2 + AP-DZ3 migrated 2 716 243 of 4 201 355 calls = 64.7 %** (from 28.4 % at the start of that session). **The manifest-only road is EXHAUSTED**: every remaining target above ~40 000 calls is class `indirect` and the emitter REFUSES it — `fn_806165B0` 516 661, `fn_80076FD4` 516 653, `fn_800B326C` 366 989, `fn_8008E304` 330 069, `fn_8009EC2C` 305 381, `fn_800B35F8` 267 898, `__destroy_new_array` 237 118, `fn_80491234` 81 174, `atn_Task_resume` 46 218, `font_renderString` 47 890 (91 pieces, 77 clean) — because a piece whose **own exit is an INDIRECT call** needs a **dynamic exit** the manifest cannot express. Rank with `docs/apdz_tools/remaining_targets.py`. |

## Do first — one control run, and believe it before anything else

```powershell
pwsh -NoProfile -File logs_ap\perf\cadence_run.ps1 -Tag base_next29 -Frames 900
```

Take `logs_ap/HOST.lock`, delete it after, one `tls_runner` at a time (`Get-Process` first). Frame 300 CPU
low teens ms, Gfx high teens (AP-DX read 13.09 / 18.98, AP-DV 13.04 / 18.05, AP-DS 12.06 / 16.92). **A 900-frame
control cannot read the handover or `vtx2100`** — both are past frame 1 680 — so `cadence_run.ps1`'s
RENDER/STALL tag will say STALL for a run that simply stops early; read the frame rows, not that tag. **A
loaded host fakes EVERYTHING**: the AP-DR experiment gate needed attempt 2 because attempt 1 read popup
`D48DE66F` / luma 103.13. Gfx ~50 ms or handover 720 → stop.

## Next work, in order

**Read this first — THE ROW-EMISSION QUEUE IS EMPTY (AP-DZ4).** `tools/triage_untouched.py` reports
**2 functions with no row anywhere inside and 2 clean pieces in total**, and both are the pcs AP-DK
pruned for taking 0 calls in 3 520 frames (`0x8046E55C`, `0x804716B8`, both boss code).
`tools/port_survey_queue.py 18` dry-runs the real emitter over that queue and emits 2 rows, refusing
none. So **do not plan a session around "emit more rows"** — at 1 727 rows the expressible-and-
dispatched space is covered. The three items that remain are priced below.

1. **The 113 `UNPROVEN (AP-DO)` rows need *targeted* content — AP-DY proved run length is not the
   lever.** Read AP-DY first: 6 000 frames dispatches **0 of 113** (counters identical to the 1 719-row
   run **to the digit**), and poking `START/DOWN/A/B/2` after frame 3 500 dispatches **0** while moving
   the native census by **11 calls** — so the pad is read and the screens these pieces belong to are
   simply never opened. The rows are **alternate UI draw paths**: `fn_800B47AC` alone holds **33** of
   them (`game_sprite`, a GQX6/GX sprite emitter with an `r7` mode argument), then `fn_800AF544` 16,
   `fn_800B5994` 7, `wcs_vformat` 7, `fn_800AC6DC` 6, `fn_804766B0` 6. **The work is to find the state,
   not to run longer**: read the callers/`r7` modes of `fn_800B47AC` in `src/game_sprite.c`, and/or
   drive the title screen (which re-records the references deliberately) into the save menu.
   `docs/apdz_tools/toggle_unproven_rows.py on|off` installs/holds all 113 at once, `docs/apdz_tools/unproven_report.py
   <log>` is the census. If a subset dispatches: a **6 000-frame gate is already priced** (add `-Frames`
   to `tools/invariant.ps1` — it hardcodes `--frames 3520` at line 425 today — and keep the new input
   **after frame 3 500**, which leaves the 2 800/3 500 references, the handover 1 680 and the save sizes
   1 348 992 / 29 344 all untouched; measured after 6 000 frames).
2. **THE NEXT ITEM IS A MECHANISM: a piece whose own exit is an INDIRECT call.** AP-DZ/AP-DZ2/AP-DZ3 took the
   whole manifest-only tail of the indirect class (2 716 243 of 4 201 355 calls, **64.7 %**, from 28.4 %), and
   `docs/apdz_tools/remaining_targets.py` shows **every remaining target above ~40 000 calls is class
   `indirect`** and is **REFUSED** by the emitter: `fn_806165B0` 516 661, `fn_80076FD4` 516 653,
   `fn_800B326C` 366 989, `fn_8008E304` 330 069, `fn_8009EC2C` 305 381, `fn_800B35F8` 267 898,
   `__destroy_new_array` 237 118, `fn_80491234` 81 174, `atn_Task_resume` 46 218, `font_renderString` 47 890
   (91 pieces, 77 clean, still refused). A body in that class would have to **return a target it computes at
   run time**, which the manifest's static exits (`pc`, `ret:<off>`, `yield:`, `0x…` tail) cannot express — so
   this is an **emitter + piece-form + probe** change, then the usual 2 100-check → gate. It is a session.
3. **Phase 1's link target — a BUILD-side endianness retrofit, not a compile problem** (AP-DZ4 §3 measured it):
   `port_build.py --endian-scan` says **990 of 990 units already compile (100 %, 8 excluded)**, and the retrofit
   list is **288 units / 996 pointer puns / 0 bitfield decls / 0 `be*` calls in the tree** — the decompiled C
   still reads guest memory through host pointers, which is right on a big-endian host and wrong here. Worst
   units: `game_net_voice_chat.c` 53, `game_net_patch_apply.c` 53, `game_town_castle_gate.c` 33. **`src/` is
   read-only**, so this must be a build-time transform or a generated copy — that design question is the task.
4. **Aurora**: the outgoing brief listed `AGENTS.md` §1's three exit criteria as open work, but the handover's
   own later sections record **P1 and P3 met** and **aurora as the gate's renderer** (AP-BQ's publish path,
   AP-BR's P4, AP-BX's present split). **Re-read those before spending a session on it** — that briefing item
   is stale rather than the work.

**How to work a register row when one appears again**: `tools/native_regs.ps1 -Frames 900` (38 s) names the
row and its `first=<reg>`; add `-TracePc <pc> -ExtraEnv "TLS_NATIVE_REGDIF=1"` for **every** differing
register plus `r0` (excluded from the comparison), `r31`/`r30`, `entry_xer`/`oracle_start_xer` and the
oracle's `guard` (`regs_apdv_regdif5.log` is the worked example). Repair by translating the **chunk's own
instruction sequence** for that pc range, in order, with `ppc_*` helpers for the arithmetic families; re-run
900 frames until the row leaves; 3 520 for the measurement; then the gate.

**How to work a CHARGE row**: `TLS_NATIVE_FRAMECHG=1` finds the FIRST differing frame, a block trace of
that frame names the dispatch, and `[NativeRetCh]`/`[NativeLedger]` give the per-row split. A charge change
**feeds the field budget** (`g_native_charged_blocks` is added to the chassis block counter), so it moves the
timeline: measure it as a controlled A/B with both reference PPMs captured (`cadence_run.ps1 -Shots "2800,3500"
-ExtraEnv "TLS_NATIVE_CHARGE=1;TLS_NATIVE_CHECK=1;…"` — **the gate's env, because `CHARGE`/`CHECK` change the
picture and a scrubbed run does not reproduce the references at all**), and argue any reference move with
`tools/ppm_diff.py` pixel counts.

## Re-emitting / reinstalling a batch

`python tools/port_emit_batch.py --write --fns "<pc>:<name>:<src>,…"` writes the bodies and **appends a row
for every piece the manifest does not have — including pieces the manifest has COMMENTED as UNPROVEN,
which then become ACTIVE rows.** After any `--write`, diff the manifest row count and delete the appended
block. `build/assemble_batch_manifest.py` assembles the full manifest from `build/manifest_full.tsv` + the
fresh `build/emit_*.c.rows` and applies the OFF set. **A re-emit does not rewrite a row the manifest
already has** — `reset_batch_rows.py` first if a row's shape changed. A pc with a hand-written hook in
`recomp/replacements.c` cannot also have a row (0x80091684, 0x8008D6C0, 0x800A0A68 — the emitter skips
them and says so). `python build/toggle_row.py <pc> on|off` installs/holds ONE row in both manifest copies
with its note intact; `build/toggle_held_rows.py on/off` does the AP-DP pair. **`build/manifest_full.tsv` is
gitignored** (a build artifact); `port/native/manifest.tsv` is the tracked one — keep the two byte-identical.

**Two text-pass fixers exist, and both exist for the same reason (a fixed emitter does not rewrite a body
already on disk):**
* `python tools/port_fix_lfs_ps1.py` — a body written before AP-DM performs only the `fpr` half of `lfs`.
  Reports by default, `--write` rewrites, idempotent, touches ONLY the emitter's own form.
* `python tools/port_fix_sraw_srawi_ca.py` — a body written before AP-DV performs a plain `sraw`/`srawi`
  without its **XER[CA]**. Same contract. If a NEW semantics gap is found in the table, write the third one
  in this shape rather than hand-editing 14 files.

## Traps (all measured)

**A LATENT DEFECT IS ONE THE CONTENT NEVER STEPS ON** — so "0 wrong decrementer drain" on the old form *and*
on the repaired one is not a contradiction, it is the definition: the first entry into a loop span pays the
same cost at the label or on the edge, so only a **second iteration** can distinguish them, and an empty list
never has one. Say "the landmine is removed and nothing moved", not "a live bug was fixed". **A ROW THAT NEVER
DISPATCHES IS NOT COVERAGE**: an expressible piece becomes a row only if the gate reaches it, and
`port_row_evidence` is the instrument that decides. **A CHARGE FIX IS A TIMELINE FIX**:
`g_native_charged_blocks` is added to the chassis block counter that cuts each field's budget, so an
accounting correction changes *which* guest work a field contains — "it only changes a reported number" is
false. **AN UNCONDITIONAL CREDIT IS NOT THE SAME RULE AS A BUDGET-TESTED ONE**: 97.6 % of same-chunk returns
happen with an exhausted decrementer, where the original dispatched the target and a credit gives back a block
it spent — that is why AP-DE's attempt moved the content frame and was reverted, and the test is the whole
difference. **WHEN A REFERENCE MOVES, MEASURE THE PICTURE, NOT THE HASH**: two PPMs from the same harness, one
`git stash` apart, reduced AP-DW's whole question to "0 differing pixels here, 400 in one box there", and
AP-DX's to "0 there and 0 there". **`TLS_NATIVE_REGS=1` ALONE ARMS NOTHING** — the comparison runs inside
`tls_native_verify_piece`, which needs the probe, which `TLS_NATIVE_CHECK` arms; without it a 3 520-frame run
exits 0, reports `handover 1680` and prints no `[NativePiece]` line at all. Since AP-DV the summary says
which of the two it was; **check that line before believing a 0.** **A FIXED EMITTER DOES NOT REWRITE THE
BODIES ALREADY ON DISK** — AP-DS's 62 files, AP-DV's 50 `sraw`/`srawi` lines, and AP-DP's two bodies that had
to be *re-re-emitted* in AP-DX. **THE EMITTER CAN BE WRONG TOO**, and then every body it wrote is. **A row can
disagree about XER[CA] while agreeing about XER at its boundary** — `addze` writes CA back to the value it
consumed, so only a dump with `entry_xer` and the neighbouring registers can see it. **An instruction list
assembled by slicing a dump can silently lose an instruction between the slices**: 0x801F6D0C
(`mulli r0,r6,12`) cost a 1 720-byte regression — the **store** comparison caught it, not the register one.
**A FABRICATED lr IS ALSO A STORE**: the probe's sentinel gets STORED into guest memory by every in-block
callee's `mflr r0; stw r0, N+4(r1)`, and a callee that SUSPENDS leaves its frame live, so the dispatch that
RESUMES it loads the sentinel back; **AP-CQ's excluded window `[sp_entry, sp_entry+8)` is not dead memory in
that case.** The repair is `tls_repair_oracle_lr_store`; the `[NativeInline] … stack word(s) repaired` count is
its evidence, and `[NativeLeak]` is the invariant that must stay at zero. **THE TRACE PATH MUST BE RELATIVE** —
`TLS_BLOCK_TRACE`'s `sscanf("%d,%499s")` truncates at the first space and the workspace path has three, so the
run then silently writes nothing. **THE PER-FRAME CHARGE TOTAL FINDS THE FIRST DIFFERING FRAME**
(`TLS_NATIVE_FRAMECHG=1`). **A COUNTED-LOOP HELPER CHARGES ONCE AT ITS HEAD**; an inner leader's cost rides the
EDGE that enters the span from outside (`docs/apdp_tools/scan_loop_edge_dc.py`: 10 addresses, 6 rows).
**A HAND-OVER AT A PRE-CALL TEST IS NOT A DIFFERENT DISPATCH FROM ONE AT A LOOP HEAD.** **THE JOURNAL IS BLIND
TO A PATH THAT STORES THE SAME ADDRESSES** and to a window excluded by `tls_native_compare_byte`. **A ONE-ROW
GATE IS THE CHEAPEST BISECT AND IT IS DECISIVE.** **A 2 100-frame check is not the gate** (the popup is 3 500).
**A GATE IS ONLY A GATE ON A QUIET HOST.** **A DETERMINISTIC POPUP MOVE IS NOT HOST NOISE.** **A WRAPPING
`rlwinm` (MB > ME) IS NOT AN EMPTY MASK.** **THE GX FIFO IS THE GUEST'S OUTPUT AND ONLY
`gx_pipeline_feed_byte/feed_bytes` SEE ALL OF IT.** **`port_emit_pieces.py` PARSES ITS THIRD ARGUMENT AND
NEVER USES IT** (`prefix`), so emitted symbol names come from the plan and `port_emit_batch.py`'s `name` only
stamps a comment — which is how a wrong header can be corrected *after* a gate, and **a comment cannot move an
`-O2` binary with no `-g`** (verified by hash: `A66A3F9F` came back unchanged). A yielding row is exactly one
dispatch; `_yield` keeps the callee's lr on a suspension; a region with a back edge pays the chunk's own cycle
costs; `stwux/stwu/lwzu` update rA; a record form sets CR0; `mtctr` + `bdnz` leaves CTR = count − passes (a
compared register); `ret:<off>` is entry-relative; `-is` immediates are high-half; byte access via
`mem_read8/mem_write8`; **`lfs`/`lfsx` and every single-precision RESULT write BOTH `fpr[d]` and `ps1[d]`,
while `fmr`/`fneg`/`fabs`/`lfd` write `fpr` only**; **`psq_l` writes ps1 and must be performed, not skipped**;
**`fcmpo` writes CR0 AND the FPCC field of FPSCR, and `ppc_fcmp` models both**; **`sraw`/`srawi` and `addic`
write XER[CA]**. Sandbox: `Move-Item` to `build/` where `Remove-Item` fails. Carried: `--blocks 0` = UNLIMITED
**and unusable** (the boot frame never ends — AP-BV); the handover must be 1 680; if `git status` shows files
you did not edit, stop.

## Definition of done for the session

One of: **the dynamic-exit piece form** (a piece whose own exit is an INDIRECT call — the only thing left
above ~40 000 indirect calls: `fn_806165B0` 516 661, `fn_80076FD4` 516 653, the rest named in item 2), **the
113 unproven rows exercised** (they need *targeted* content — AP-DY), Phase 1's link target, or the Aurora
board item — plus, for any
batch: gate PASS with `--check-rows` clean under
`TLS_NATIVE_CHARGE=1;TLS_NATIVE_CHECK=1;TLS_NATIVE_SELFTEST=1;TLS_NATIVE_LEDGER=1;TLS_NATIVE_REGS=1`, zero
`[NativeCheck]` of every kind, **zero `[NativeLeak]`**, `[NativeMem] … 0 differing byte(s)` and 0 non-RAM
calls, charge = ledger, **`[NativePiece] … 0 wrong register file` with the `register file compared on every
call: YES` line present**, the references as currently recorded in `tools/invariant.ps1` (handover 1 680,
popup `A81F3E35…`, content `54CB46BD…`, save 1 348 992 / 29 344 B) — **any change to a reference must be
argued and recorded in the section, never silently re-recorded**, and for a charge batch that means the
controlled A/B and the pixel counts (`tools/ppm_diff.py`; AP-DW §4 shows how to take them) — a binary hash in
`logs_ap/exe_batch<N>.sha256`, reconcile clean, `port_row_evidence.py <gate log>` reporting no undispatched
rows, an armed register check whose row count did not grow (it is 0 — it cannot grow), and a control run
first. If a batch is withdrawn, prove it with the binary hash; if a mechanism is built but the gate never
reaches it, say so with the counter that proves it — AP-DX withdrew `0x807251DC` that way (0 call(s) against
144 645).
