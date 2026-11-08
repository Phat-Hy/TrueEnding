# TRACK B — NEXT SESSION (paste as the first message of the session)

> Previous brief: `git log --oneline -- docs/NEXT_SESSION_TRACK_B.md`. Read `DEEPSEEK_HARNESS_HANDOVER.md`
> §5c.46 **AP-EA** first (the **dynamic-exit piece form is LANDED**: a piece whose own exit is an
> INDIRECT call is a row — 1 741 rows, 14 new rows dispatched, 3 HELD with measurement, gate PASS attempt 1
> at the **UNCHANGED** references, charge = ledger 43 245 805 over 95 657 584 calls). **The three things it
> learned that the next session must not re-learn:** (a) a `bctrl` ends the ORIGINAL's block whatever the
> target is, so the row needs **NO block credit** (unlike a same-chunk RETURN); (b) `[NativeIndirect]` does
> **not** shrink when a `dyn` row lands — it is wired to an lr change per chassis dispatch and the row sets
> the same lr — so the migrated share is computed from the (site,target) pairs against the manifest
> (**48.8 % → 84.8 %**); (c) **cutting at an indirect continuation inside a REGION is wrong** and shipped two
> duplicate loop-label rows on the first try. Then **AP-DZ4** (the row-emission queue is empty and Phase 1
> is sized: 990/990 units compile, **996 pointer puns / 288 units**), **AP-DZ3**, **AP-DZ2** (`0x801F43E8`
> is still HELD for handing the probe sentinel back as a return address), **AP-DZ**, **AP-DY** (the 113
> `UNPROVEN` are not a run-length problem), **AP-DX**, **AP-DW** (the budget-tested credit), AP-DV (the
> register check is an acceptance criterion), AP-DU, AP-DT, AP-DS, AP-DR (the sentinel repair), AP-DQ … AP-CP.

You are **Track B** (native PC port) for *Project The Maybe(Not) Last Story*. Workspace
`G:\Program\Project The Maybe(Not) Last Story`, branch `track-b`. The destination is a native x86-64 build
from decompiled C, not a faster static-recompilation runner.

## The one-sentence state

**The accepted state is 1 741 rows — gate PASS attempt 1 (`logs_ap/gate_b44_apea2.log`) at popup
`A81F3E35…`, content `54CB46BD…`, handover 1 680, save 1 348 992 / 29 344 B — with `[NativeCharge]`
43 245 805 = `[NativeLedger]` (95 657 584 calls), 1 507 359 540 bytes compared / **0 differing**, 0
`[NativeLeak]`, the register file compared on every one of the 82 655 800 piece calls with **0
disagreements**, no undispatched row, and the dynamic-exit piece form now landed for **8 of the 10 targets**
that were refused a session ago (7 in full — `fn_806165B0` only its bctrl piece) — so **the top remaining
indirect target is 97 879 calls, not 516 661**,
and what is left is two named walls (the `blocked` in-block callee, Phase 1's 996 puns) plus the 113
`UNPROVEN`, which need targeted content rather than a longer run.**

## State you inherit (verify, do not trust)

| item | value |
|---|---|
| runner | **1 741** enabled manifest rows (17 emitted, 3 of them HELD), `port_split_bl.py --check-rows` clean **1 741/1 741**, binary **`CDC59530F920429C6060D142C02959889AA800CB308ABC660C4CFCEA24479958`** (`logs_ap/exe_batch42.sha256`), 282 native body files, 754 objects, 136.32 MB |
| gate | **PASS attempt 1**, `logs_ap/gate_b44_apea2.log` — handover 1 680, popup **`A81F3E35…`** (luma 89.89, bright>250 0.0185), content **`54CB46BD…`** (luma 38.20), save 1 348 992 / 29 344 B |
| counters | `[NativeCharge]` **43 245 805** = `[NativeLedger]` (95 657 584 native calls), `[NativeMem]` 1 507 359 540 bytes / **0 differing** / 0 non-RAM, `[NativePiece]` 82 655 800 calls, **0/0/0/0**, `[NativeSelftest]` PASS, `[NativeCheck]` 0, `[NativeLeak]` 0 |
| charge credit | **121 462** of **5 031 030** same-chunk RETURN pieces are charged −1 block (unchanged by AP-EA: every new row charges **0** blocks). `TLS_NATIVE_RETCHAIN=1` prints `[NativeRetCh]` with the per-row split |
| `[NativeInline]` | **368 742** in-block calls, **4 715 686** chunk dispatches absorbed, **6** suspended-without-writing-lr, **218** stack words repaired (AP-DR). Identical to AP-DZ3 to the digit |
| register check | **0 rows / 0 disagreeing calls** at 3 520 frames *inside the gate itself* (`TLS_NATIVE_REGS=1` is in the gate env), and 0 in the scrubbed 3 520-frame run. `pwsh -NoProfile -File tools/native_regs.ps1 -Tag <t> -Frames 3520` |
| the criterion | the gate command carries **`TLS_NATIVE_REGS=1`** and the `[NativePiece]` summary prints `register file compared on every call: YES (TLS_NATIVE_REGS=1) - 0 disagreements is a measurement, not an unarmed run`. A gate without it still passes; a gate with it cannot be fooled by an unarmed run |
| pixel A/B | `tools/ppm_diff.py a.ppm b.ppm [--crop x0,y0,x1,y1]` — differing pixels, bounding box, mean/max &#124;Δ&#124;, which channels moved |
| held rows | **four row-wise**: `0x801F43E8` (AP-DZ2: its body hands the probe **sentinel** back as a return address), and the three AP-EA continuations **`0x8008E740`, `0x8008E78C`, `0x8009EDA4`** (measured 0 dispatches: two in a range the content never enters, one that the callee's `return_dispatch_` CHAINS into because the bctrl's target was same-chunk on all 391 904 calls). Each is commented in both manifest copies with its measurement inline |
| latent | **none known.** `fn_8046E890`, `net_listClearAll` (AP-DX) repaired and gated; `0x807251DC` is emitted but deliberately not a row (0 calls) |
| unproven (113) | still commented `UNPROVEN (AP-DO)`; AP-DY proved run length is not the lever (6 000 frames dispatches 0 of 113, counters identical to the digit; a post-3500 button poke dispatches none while moving the native census by 11 calls). They need **targeted input or a save-state** |
| indirect (measured) | the current census (`logs_ap/perf/ind_apdw211.log`, gate env + `TLS_NATIVE_INDIRECT`) reports **7 281 900** indirect calls over **1 723** (site,target) pairs. The migrated share — pairs whose **target's containing function** holds a row — is **48.8 % → 84.8 %** with AP-EA. **The census TOTAL does not shrink when a `dyn` row lands** (an lr-change instrument); do not read it as unmigrated work |
| next wall, sized | `__pformatter` **97 879** (`blocked`: 31 pieces, 1 clean), `font_renderString` **47 890** (91 pieces, 77 clean — untried), `atn_Task_resume` **46 218** (`blocked`), `fn_8009ADA4` 37 688 (35 pieces, 22 clean), `fn_8004CD5C` 32 813 (0 clean), `fn_800C122C` 31 706, `fn_803F4698` 22 880, `field_getTextureSlot` 21 175. Rank with `docs/apdz_tools/remaining_targets.py` |

## Do first — one control run, and believe it before anything else

```powershell
pwsh -NoProfile -File logs_ap\perf\cadence_run.ps1 -Tag base_next30 -Frames 900
Take logs_ap/HOST.lock, delete it after, one tls_runner at a time (Get-Process first). Frame 300 CPU low
teens ms, Gfx high teens (AP-EA's control read 12.87 / 11.21 at frames 180/300, Gfx 14.38; AP-DX 13.09 /
18.98, AP-DV 13.04 / 18.05). A 900-frame control cannot read the handover or vtx2100 — both are past frame
1 680 — so cadence_run.ps1's RENDER/STALL tag will say STALL for a run that simply stops early; read the
frame rows, not that tag. A loaded host fakes EVERYTHING: the AP-DR experiment gate needed attempt 2
because attempt 1 read popup D48DE66F / luma 103.13. Gfx ~50 ms or handover 720 → stop.
```

## Next work, in order

**1. THE `blocked` CLASS IS THE NEXT MECHANISM, and AP-EA priced it.** A same-chunk `bl` whose callee can
RETURN but whose own execution LEAVES the chunk cannot be run in-block (`tls_native_guest_call` exits 4 with
`INLINE-LEFT-CHUNK`), and the emitter refuses the piece. That is the wall under `fn_806165B0`'s second
piece (`bl 0x80616440`), `atn_Task_resume`, `__pformatter` (31 pieces, 1 clean) and `fn_800A7ACC`. Today's
`dyn` machinery is most of the answer already: a body that runs ONE dispatch of the callee and hands over
the pc the callee's dispatch ended at is the same one-dispatch contract `tls_native_guest_call_yield`
implements for a yielding region — what it lacks is (a) treating "the callee left the chunk" as a hand-over
instead of `exit(4)`, and (b) a row form that says "this row's in-block call can hand over mid-body". Price
it with `docs/apdz_tools/apdz_targets.py` before writing anything.

**2. A SIZE-ONLY BATCH.** `font_renderString` (91 pieces, 77 clean) and the `mixed`/`split` tail
(`fn_8009ADA4` 35 pieces, `fn_801370F4`, `fn_803F9624` 18 pieces) are expressible TODAY with no new
mechanism. This is the cheap batch a session can certify in a day: emit, `--check-rows`, 300/900-frame
check, gate. Expect most of it to charge 0 blocks (call pieces and dyn rows) and to dispatch only where the
content runs — measure with `port_row_evidence.py` and HOLD what never runs, as AP-EA did with three rows.

**3. The 113 `UNPROVEN` (AP-DO) rows need targeted content.** AP-DY: 6 000 frames dispatches 0 of 113
(counters identical to the 1 719-row run to the digit). The rows are alternate UI draw paths: `fn_800B47AC`
alone holds 33 of them (`game_sprite`, a GQX6/GX sprite emitter with an r7 mode argument), then
`fn_800AF544` 16, `fn_800B5994` 7, `wcs_vformat` 7, `fn_800AC6DC` 6, `fn_804766B0` 6. Read the callers/r7
modes of `fn_800B47AC` in `src/game_sprite.c`, and/or drive the title screen (which re-records the
references deliberately) into the save menu. `docs/apdz_tools/toggle_unproven_rows.py on|off` installs/holds
all 113 at once; `docs/apdz_tools/unproven_report.py <log>` is the census. A 6 000-frame gate is already
priced (add `-Frames` to `tools/invariant.ps1` — it hardcodes `--frames 3520` at line 425 — and keep the new
input after frame 3 500).

**4. Phase 1's link target — a BUILD-side endianness retrofit, not a compile problem (AP-DZ4 §3).**
`port_build.py --endian-scan` says 990 of 990 units compile (100 %, 8 excluded), and the retrofit list is
288 units / 996 pointer puns / 0 bitfield decls / 0 `be*` calls — the decompiled C still reads guest memory
through host pointers, which is right on a big-endian host and wrong here. Worst units:
`game_net_voice_chat.c` 53, `game_net_patch_apply.c` 53, `game_town_castle_gate.c` 33. `src/` is read-only,
so this must be a build-time transform or a generated copy; that design question is the task.

**Aurora: the AGENTS.md §1 exit criteria are met (P1/P3, AP-BR's P4, AP-BX's present split) — that
briefing item is stale rather than open work.** Do not spend a session re-proving it.

## How to work a register row when one appears again

`tools/native_regs.ps1 -Frames 900` (38 s) names the row and its `first=<reg>`; add `-TracePc <pc>
-ExtraEnv "TLS_NATIVE_REGDIF=1"` for every differing register plus r0 (excluded from the comparison),
r31/r30, entry_xer/oracle_start_xer and the oracle's guard (`logs_ap/perf/regs_apdv_regdif5.log` is the
worked example). Repair by translating the chunk's own instruction sequence for that pc range, in order,
with `ppc_*` helpers for the arithmetic families; re-run 900 frames until the row leaves; 3 520 for the
measurement; then the gate.

## How to work a CHARGE row

`TLS_NATIVE_FRAMECHG=1` finds the FIRST differing frame, a block trace of that frame names the dispatch, and
`[NativeRetCh]`/`[NativeLedger]` give the per-row split. A charge change feeds the field budget
(`g_native_charged_blocks` is added to the chassis block counter), so it moves the timeline: measure it as a
controlled A/B with both reference PPMs captured (`cadence_run.ps1 -Shots "2800,3500" -ExtraEnv
"TLS_NATIVE_CHARGE=1;TLS_NATIVE_CHECK=1;…"` — the gate's env, because CHARGE/CHECK change the picture and a
scrubbed run does not reproduce the references at all), and argue any reference move with `tools/ppm_diff.py`
pixel counts.

## Re-emitting / reinstalling a batch

`python tools/port_emit_batch.py --write --fns "<pc>:<name>:<src>,…"` writes the bodies and appends a row
for every piece the manifest does not have — including pieces the manifest has COMMENTED as `UNPROVEN`,
which then become ACTIVE rows. **Use `python docs/apdz_tools/apdz_apply.py "<fns>"`** instead when you want
`build/manifest_full.tsv` kept byte-identical (it snapshots, runs the batch, mirrors the appended block and
asserts the two copies agree). After any `--write`, diff the manifest row count.
`build/assemble_batch_manifest.py` assembles the full manifest from `build/manifest_full.tsv` + the fresh
`build/emit_*.c.rows` and applies the OFF set. A re-emit does not rewrite a row the manifest already has —
`reset_batch_rows.py` first if a row's shape changed. A pc with a hand-written hook in
`recomp/replacements.c` cannot also have a row (`0x80091684`, `0x8008D6C0`, `0x800A0A68` — the emitter
skips them and says so). `python build/toggle_row.py <pc> on|off` installs/holds ONE row in both manifest
copies with its note intact; `build/toggle_held_rows.py on/off` does the AP-DP pair.
`build/manifest_full.tsv` is gitignored (a build artifact); `port/native/manifest.tsv` is the tracked one —
keep the two byte-identical.

`python tools/port_native.py` regenerates `recomp/tls_native_decls.h` + `recomp/tls_native_cases.inc` from
the manifest (`--check` fails if stale). **Run it after every manifest edit and before the build**; the gate
table `recomp/tls_repl_gate_table.inc` is regenerated by `tools/gen_repl_gate.py` (the build does it).

Two text-pass fixers exist, and both exist for the same reason (a fixed emitter does not rewrite a body
already on disk):

- `python tools/port_fix_lfs_ps1.py` — a body written before AP-DM performs only the fpr half of `lfs`.
- `python tools/port_fix_sraw_srawi_ca.py` — a body written before AP-DV performs a plain `sraw`/`srawi`
  without its XER[CA].

Both report by default, `--write` rewrites, are idempotent, and touch ONLY the emitter's own form. If a NEW
semantics gap is found in the table, write the third one in this shape rather than hand-editing 14 files.

## Traps (all measured)

A LATENT DEFECT IS ONE THE CONTENT NEVER STEPS ON — "the landmine is removed and nothing moved", not "a live
bug was fixed". A ROW THAT NEVER DISPATCHES IS NOT COVERAGE: an expressible piece becomes a row only if the
gate reaches it, and `port_row_evidence.py` is the instrument that decides (AP-EA held three rows that way).
A CHARGE FIX IS A TIMELINE FIX. AN UNCONDITIONAL CREDIT IS NOT THE SAME RULE AS A BUDGET-TESTED ONE (AP-DE
vs AP-DW). **And a `bctrl`/`bctr` exit needs NO credit at all** — the chunk ends the original's block even
for a same-chunk target, because it does not `goto` a computed pc (AP-EA). WHEN A REFERENCE MOVES, MEASURE
THE PICTURE, NOT THE HASH. `TLS_NATIVE_REGS=1` ALONE ARMS NOTHING — the comparison runs inside
`tls_native_verify_piece`, which needs the probe, which `TLS_NATIVE_CHECK` arms; check the summary line
before believing a 0. A FIXED EMITTER DOES NOT REWRITE THE BODIES ALREADY ON DISK. THE EMITTER CAN BE WRONG
TOO. A row can disagree about XER[CA] while agreeing about XER at its boundary. An instruction list
assembled by slicing a dump can silently lose an instruction. A FABRICATED lr IS ALSO A STORE (AP-DR:
`tls_repair_oracle_lr_store`; `[NativeLeak]` must stay 0). **A CUT AT AN INDIRECT CONTINUATION INSIDE A
REGION IS WRONG** — the region already contains that label, and the first AP-EA attempt shipped two rows that
duplicate it (AP-EA §2). **`[NativeIndirect]` IS NOT A METER OF UNMIGRATED WORK** — it counts an lr change
per chassis dispatch, so a `dyn` row keeps contributing to it (AP-EA §6). THE TRACE PATH MUST BE RELATIVE.
THE PER-FRAME CHARGE TOTAL FINDS THE FIRST DIFFERING FRAME. A COUNTED-LOOP HELPER CHARGES ONCE AT ITS HEAD.
A HAND-OVER AT A PRE-CALL TEST IS NOT A DIFFERENT DISPATCH FROM ONE AT A LOOP HEAD. THE JOURNAL IS BLIND TO A
PATH THAT STORES THE SAME ADDRESSES. A ONE-ROW GATE IS THE CHEAPEST BISECT AND IT IS DECISIVE. A 2 100-frame
check is not the gate (the popup is 3 500). A GATE IS ONLY A GATE ON A QUIET HOST. A DETERMINISTIC POPUP MOVE
IS NOT HOST NOISE. A WRAPPING `rlwinm` (MB > ME) IS NOT AN EMPTY MASK. THE GX FIFO IS THE GUEST'S OUTPUT AND
ONLY `gx_pipeline_feed_byte/feed_bytes` SEE ALL OF IT. `port_emit_pieces.py` PARSES ITS THIRD ARGUMENT AND
NEVER USES IT. A yielding row is exactly one dispatch; `_yield` keeps the callee's lr on a suspension; a
region with a back edge pays the chunk's own cycle costs; `stwux/stwu/lwzu` update rA; a record form sets
CR0; `mtctr + bdnz` leaves CTR = count − passes; `ret:<off>` is entry-relative; `-is` immediates are
high-half; byte access via `mem_read8/mem_write8`; `lfs/lfsx` and every single-precision RESULT write BOTH
`fpr[d]` and `ps1[d]`, while `fmr/fneg/fabs/lfd` write fpr only; `psq_l` writes ps1 and must be performed;
`fcmpo` writes CR0 AND the FPCC field of FPSCR; `sraw/srawi` and `addic` write XER[CA]. Sandbox: `Move-Item`
to `build/` where `Remove-Item` fails. Carried: `--blocks 0` = UNLIMITED and unusable; the handover must be
1 680; if `git status` shows files you did not edit, stop.

## Definition of done for the session

One of: **the `blocked` in-block callee form** (a callee that leaves the chunk, so the row hands over the pc
the callee's dispatch ended at — the only class left above ~40 000 indirect calls), a **size-only batch**
(`font_renderString` + the mixed/split tail) certified, **the 113 unproven rows exercised** (they need
targeted content), or **Phase 1's link target** — plus, for any batch: gate PASS with `--check-rows` clean
under `TLS_NATIVE_CHARGE=1;TLS_NATIVE_CHECK=1;TLS_NATIVE_SELFTEST=1;TLS_NATIVE_LEDGER=1;TLS_NATIVE_REGS=1`,
zero `[NativeCheck]` of every kind, zero `[NativeLeak]`, `[NativeMem] … 0 differing byte(s)` and 0 non-RAM
calls, charge = ledger, `[NativePiece] … 0 wrong register file` with the `register file compared on every
call: YES` line present, the references as currently recorded in `tools/invariant.ps1` (handover 1 680,
popup `A81F3E35…`, content `54CB46BD…`, save 1 348 992 / 29 344 B) — any change to a reference must be argued
and recorded in the section, never silently re-recorded, and for a charge batch that means the controlled A/B
and the pixel counts — a binary hash in `logs_ap/exe_batch<N>.sha256`, reconcile clean,
`port_row_evidence.py <gate log>` reporting no undispatched rows, an armed register check whose row count did
not grow (it is 0 — it cannot grow), and a control run first. If a batch is withdrawn or a row is held, prove
it with the counter (`0 call(s)` against the parent's count) and put the measurement inline in both manifest
copies.
