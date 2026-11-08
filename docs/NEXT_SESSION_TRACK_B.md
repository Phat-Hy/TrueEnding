# TRACK B — NEXT SESSION (paste as the first message of the session)

> Previous brief: `git log --oneline -- docs/NEXT_SESSION_TRACK_B.md`. Read `DEEPSEEK_HARNESS_HANDOVER.md`
> §5c.46 **AP-ED** first (the **GX FIFO store-hazard form**: a DEFERRED FEED at the only two functions that
> see the whole stream, slot 0 the ORIGINAL's bytes / slot 1 the BODY's, compared and ONE published —
> **237 051 530 pipe stores deferred and 747 554 832 bytes compared with 0 differing**; and the batch's real
> lesson, that **GXBegin dispatched 63 478 times and captured 0 bytes** because a one-dispatch row ENDS at
> the in-block call's pre-call suspend test and the FIFO writes happen in the UN-PROBED follow-up dispatch),
> then **AP-CH** (the size-only tail and its 31 % hold rate), **AP-CG** (the paired-single family plus a
> symbol-table defect that hid 2 % of dispatches behind two four-byte "functions"), **AP-CF** (a PLANNER
> defect: a *conditional* `bclr` terminated a region), **AP-EC** (the `blocked` class chosen by measured
> dispatch count), **AP-EB** (the `SELFDC` form), **AP-EA** (the `dyn` form). **What they learned that must
> not be re-learned:** (a) **a SHARE ranks a function; ENTRY REACHABILITY decides whether a row can take
> it** — `CXUncompressLZ` carries 2.839 % of the run and took **0 dispatch(es)**; (b) **and AP-ED adds the
> sharper version: a row can DISPATCH a hundred thousand times and never take the branch it was built for**
> — price a form by the path the content actually walks, not by the function's call count; (c) **price the
> piece count against the share BEFORE emitting** (`docs/apdz_tools/dispatch_left.py` does the WHOLE board in
> one run); (d) **a conditional `bclr` is an exit AND a fall-through** (`bclr_audit.py`); (e) **a four-byte
> "function" that refuses on "returns but does not end in blr" is a CLAMPED SYMBOL EXTENT**, not code;
> (f) the GX FIFO store hazard is real, **it is now a FORM, and its parser mutates global state per byte,
> so a deferred feed is the shape, not a journal**; (g) `dcbf`/`dcbi`/`dcbst` are **exception forms**, not
> no-ops like `dcbt`.

You are **Track B** (native PC port) for *Project The Maybe(Not) Last Story*. Workspace
`G:\Program\Project The Maybe(Not) Last Story`, branch `track-b`. The destination is a native x86-64 build
from decompiled C, not a faster static-recompilation runner.

## The one-sentence state

**The accepted state is 1 920 rows — gate PASS attempt 1 (`logs_ap/gate_b50_apci.log`) at popup
`A81F3E35…`, content `54CB46BD…`, handover 1 680, save 1 348 992 / 29 344 B — with `[NativeCharge]`
44 170 439 = `[NativeLedger]` (148 904 142 calls), 3 046 589 596 bytes compared / **0 differing / 0
non-RAM**, 0 `[NativeLeak]`, the register file compared on every one of the **135 902 357** piece calls with
**0 disagreements**, no undispatched row, and the new `[NativeFifo]` line proving the GX stream is an
observable: **237 051 530 pipe stores deferred, 15 270 538 streams over 747 554 832 bytes, 0 differing,
0 length skew** — **18.71 % of sampled dispatches fully migrated / 34.54 % with some piece migrated
(38.59 % / 71.23 % without the guest idle loop)**.**

## State you inherit (verify, do not trust)

| item | value |
|---|---|
| runner | **1 920** enabled manifest rows (1 137 commented: **113** `UNPROVEN (AP-DO)`, **105** held by measurement — unchanged this batch), `port_split_bl.py --check-rows` clean **0 of 1 920**, binary **`32A15A9C785FE72825FF4203FD2DE42B18F4533F6FFE56EA7A2979779AD3FA48`** (`logs_ap/exe_batch50.sha256`), 326 body files, 806 objects, 136.81 MB |
| gate | **PASS attempt 1**, `logs_ap/gate_b50_apci.log` — handover 1 680, popup **`A81F3E35…`** (luma 89.89, bright>250 0.0185), content **`54CB46BD…`** (luma 38.20, 0.00 %), save 1 348 992 / 29 344 B, reached Game |
| counters | `[NativeCharge]` **44 170 439** = `[NativeLedger]` (148 904 142 probes), `[NativeMem]` 3 046 589 596 bytes / **0 differing** / **0 non-RAM calls**, `[NativePiece]` 135 902 357 calls, **0/0/0/0**, `[NativeSelftest]` PASS, `[NativeCheck]` 0, `[NativeLeak]` 0 |
| `[NativeFifo]` **(new)** | **237 051 530** write-gather-pipe store(s) deferred, **15 270 538** stream(s) compared over **747 554 832** byte(s), **0 differing**, **0 length skew**; 297 808 284 capture(s) taken; **237 051 530 pipe store(s) reached the external hook while a capture was armed**. The last number is the one that matters: it is what distinguishes "the row never wrote the pipe" from "the write never reached the capture". **A run whose `stream(s) compared` is 0 has proved the arm INERT, not that the form works** — that is exactly what the GXBegin-only build reported |
| charge | 44 206 267 (AP-CH) → **44 170 439** (AP-ED, **−35 828**): **−35 760** from six NEW returning pieces' AP-DW same-chunk-return credit (`0x80614750` −20 859, `0x80614578` −4 920, `0x80614584` −4 918, `0x80614590` −4 869, `0x80614768` −103, `0x8061475C` −91) **plus −68** net from nine pre-existing rows (−25 −24 −16 −7 −5 −1 +1 +4 +5), the field-feedback term AP-EB named. **The other nine new rows charge exactly 0** and native calls rose 130 796 823 → 148 904 142 (**+18 107 319**). **The references never moved.** |
| `[NativeInline]` | **1 710 992** in-block calls, **6 057 936** dispatches absorbed, **15 917** suspended-without-writing-lr, **10 587 LEFT their chunk** (10 506 → 10 587), **78 470** stack words repaired (78 389 → 78 470 — the same +81 events, both counters agreeing) |
| register check | **0 rows / 0 disagreeing calls**. `TLS_NATIVE_REGS=1` is in the gate env; the summary prints `register file compared on every call: YES (TLS_NATIVE_REGS=1) - 0 disagreements is a measurement, not an unarmed run` |
| pixel A/B | `tools/ppm_diff.py a.ppm b.ppm [--crop x0,y0,x1,y1]` |
| held rows | **105 by measurement** (AP-DZ2 1, AP-EA's continuations, AP-EB's 32, AP-EC's 18, AP-CF's 3, AP-CG's 2, AP-CH's 40) — each with its measurement inline in both manifest copies. **AP-ED held NOTHING: all 15 rows dispatched** |
| latent | **none known.** `bclr_audit.py` reports 0 rows NOT accounted for (4 emitted, 13 hand-written and read). `0x807251DC` is emitted but deliberately not a row |
| unproven (113) | still commented `UNPROVEN (AP-DO)`; AP-DY proved run length is not the lever. They need **targeted input or a save-state** |
| indirect (measured) | 7 281 900 indirect calls over 1 723 (site,target) pairs; migrated share **84.8 %**. **The census TOTAL does not shrink when a `dyn` row lands** — it is an lr-change instrument |
| dispatch-weighted progress | `python tools/port_progress.py --coverage`: **every piece migrated 18.71 %** (**38.59 %** without `SelectThread`, the idle loop at 51.5 %); **some piece migrated 34.54 %** (**71.23 %** without idle). AP-ED moved BOTH by the same **+1.83 %** — the first batch in a while to do so, because its rows are whole functions; a batch made mostly of held rows moves only the second number |
| what is left, priced | `docs/apdz_tools/dispatch_left.py [N]`. **`SelectThread` 51.51 %** (idle, a native build has no such loop), **`CXUncompressLZ` 2.839 %** (unreachable at its entry), then the reachable remainder: **`GXLoadTexMtxImm` 0.355 %** (the one GX writer NOT landed — it refuses on **`psq_st`**, a paired-store table gap, so it is a table entry and not a mechanism); the three EXCEPTION forms, one row each: `dcbi` for `LCDisable` 0.215 %, `bc BO=13` + the exception form for `memcpy` 0.322 %, `mtmsr` + the cache-op rule for `fn_805ED2C0` 0.527 % |

## Do first — one control run, and believe it before anything else

```powershell
pwsh -NoProfile -File logs_ap\perf\cadence_run.ps1 -Tag base_next35 -Frames 900
TLS_* is scrubbed by the script; take logs_ap/HOST.lock, delete it after, ONE tls_runner at a time
(Get-Process first). The accepted reference for this harness: frame 300 CPU low-teens ms, Gfx high-teens
(lowest noise seen: logs_ap/perf/base_next28.log 12.87 / 11.21 at frames 180/300, Gfx 14.38; AP-ED's own
control logs_ap/perf/base_next34.log read 12.79 / 12.44, Gfx 15.39, shadow clean). A 900-frame control
cannot read the handover or vtx2100 — both are past frame 1 680 — so its RENDER/STALL tag says STALL for a
run that simply stops early; READ THE FRAME ROWS, not that tag. A loaded host fakes EVERYTHING. Gfx ~50 ms
or handover 720 → stop.
```

## Next work, in order

**1. THE LAST GX WRITER IS ONE TABLE ENTRY: `psq_st` for `GXLoadTexMtxImm` 0.355 %.** It is the only member
of the class AP-ED left, and it refuses on a paired-store the emitter does not render. Copy the chunk's own
`psq_st` rendering verbatim (`build/recomp/generated/chunks/*.c`, search the function's pc), note that
`psq_st`/`psq_stu`/`psq_stx` write `ps1[d]` AND the memory word, that the `u` forms update rA under
`if (ok)` (a faulting paired access must not move rA — AP-CG's rule), and that its FIFO store is a **plain
`mem_write16`/`32` to 0xCC008000**, i.e. already covered by AP-ED's deferred feed — no new mechanism, and the
`store_hazard`/`FIFO_RANGES` rule already lets it through. **Check the count with `price_fns.py` FIRST**
(`python docs/apdz_tools/price_fns.py 80618420:GXLoadTexMtxImm`); if the refusal moves to a second
instruction, price that too before emitting.

**2. THE THREE EXCEPTION FORMS, one row each** (each is NOT a no-op: the chunk reaches
`ppc_fallback_instruction`, which raises an ILLEGAL program exception and ENDS the block, so it is a row
form): `dcbi` for `LCDisable` 0.215 %; `bc BO=13` + `dcbf`/`dcbi` for `memcpy` 0.322 % (its corrected region
is 167 insns / 12 exits / 14 yields); `mtmsr` + the cache-op rule for `fn_805ED2C0` 0.527 %.
**`lhzu`, `orc`, `sthu`, `mullw.`, `stb` and the `__save_gpr`/`__restore_gpr` stubs are DONE** — do not
re-chase them.

**3. THE `blocked` TAIL — priced, and it is a BAD trade unless done in bulk.** 243 functions / 0.413 % /
~2 379 rows (`docs/apdz_tools/blocked_price.py`). If it is worked at all, emit in ~50-row slices, skip the
piece monsters (`fn_803C3894` 680 pieces / 0.007 %, `fn_8007C46C` 198 / 0.017 %), and remember **entry
reachability** — and AP-ED's sharper version of it, which is to check that the row's own path reaches the
pieces, not just that the function is entered.

**4. The 113 `UNPROVEN` (AP-DO) rows need targeted content.** `fn_800B47AC` alone holds 33, then
`fn_800AF544` 16, `fn_800B5994` 7, `wcs_vformat` 7, `fn_800AC6DC` 6, `fn_804766B0` 6.
`docs/apdz_tools/toggle_unproven_rows.py on|off` installs/holds all 113 at once;
`docs/apdz_tools/unproven_report.py <log>` is the census. A 6 000-frame gate is already priced (add
`-Frames` to `tools/invariant.ps1` — it hardcodes `--frames 3520` — and keep the input after frame 3 500).

**5. Phase 1's link target — a BUILD-side endianness retrofit, not a compile problem (AP-DZ4 §3).**
990 of 990 units compile (100 %, 8 excluded); the retrofit is **288 units / 996 pointer puns** / 0 bitfield
decls / 0 `be*` calls. Worst units: `game_net_voice_chat.c` 53, `game_net_patch_apply.c` 53,
`game_town_castle_gate.c` 33. `src/` is read-only, so this must be a build-time transform or a generated
copy; that design question is the task.

**Aurora: the AGENTS.md §1 exit criteria are met (P1/P3, AP-BR's P4, AP-BX's present split) — that
briefing item is stale rather than open work.**

## How to work a register row when one appears again

`tools/native_regs.ps1 -Frames 900` (38 s) names the row and its `first=<reg>`; add `-TracePc <pc>
-ExtraEnv "TLS_NATIVE_REGDIF=1"` for every differing register plus r0, r31/r30, entry_xer/oracle_start_xer
and the oracle's guard (`logs_ap/perf/regs_apdv_regdif5.log` is the worked example). Repair by translating
the chunk's own instruction sequence for that pc range, in order, with `ppc_*` helpers; re-run 900 frames
until the row leaves; 3 520 for the measurement; then the gate.

## How to work an instruction-table gap (the cheapest kind of batch — AP-CF's shape)

1. `python docs/apdz_tools/price_fns.py <pc>:<name>,…` — names the ONE instruction each function refuses
   on, and the row count, before anything is emitted. `dispatch_left.py N` does it for the whole board.
   **PowerShell passes a comma list as ONE argv element: pass the specs as a `@(...)` array, or the tool
   reads the whole list as one pc.**
2. Read the CHUNK's rendering of that instruction (`build/recomp/generated/chunks/*.c`) and copy it
   verbatim into `tools/port_emit_pieces.py`. A store's `tls_store_note` is already inside
   `mem_write8/16/32`. **Call the same `ppc_*` helper by its REAL name.**
3. Add the entry, re-price, repeat — the emitter refuses a piece on the FIRST gap, so fixing one often
   reveals the next (AP-ED: `stb` → `mullw.`; AP-CF: `mfmsr` → `mtmsr` → dropped). **A refusal you have
   never seen may simply be BEHIND one you have** — `store_hazard` fires before the table, and `mullw.` was
   sitting in `REC0` with no arm for sessions because of it.
4. `python docs/apdz_tools/apdz_apply.py "<fns>"`, then `python tools/port_native.py`, then the build.
5. **900 frames with the instruments BEFORE the gate.** AP-ED's check is what showed the FIFO counters at
   zero; AP-CF's caught both its defects.
6. Then `port_row_evidence.py <gate log>`: **rows with NO dispatch must be held**, measurement inline in both
   manifest copies.

## How to work a CHARGE row

`TLS_NATIVE_FRAMECHG=1` finds the FIRST differing frame, a block trace of that frame names the dispatch, and
`[NativeRetCh]`/`[NativeLedger]` give the per-row split. **The decisive tool is the per-row ledger diff**: pair
`^\[NativeLedger\]\s+0x([0-9A-F]{8}).*blocks=(-?\d+)` from the old and new gate logs and sum the deltas — it
must equal the `[NativeCharge]` delta to the digit (AP-ED: −35 760 from six new rows + −68 from nine old =
−35 828). A charge change feeds the field budget, so it moves the timeline: measure it as a controlled A/B
with both reference PPMs captured (`cadence_run.ps1 -Shots "2800,3500" -ExtraEnv "…"`) and argue any
reference move with `tools/ppm_diff.py` pixel counts. **A charge delta that does NOT move the picture still
has to be explained line by line** — and a ZERO delta is a measurement too, which must be stated with the
call-count growth that proves the rows ran.

## Re-emitting / reinstalling a batch

`python tools/port_emit_batch.py --write --fns "<pc>:<name>:<src>,…"` writes the bodies and appends a row
for every piece the manifest does not have — including pieces the manifest has COMMENTED as `UNPROVEN`.
**Use `python docs/apdz_tools/apdz_apply.py "<fns>"`** when you want `build/manifest_full.tsv` kept
byte-identical. A **row whose SHAPE changed** needs it removed first:
`python docs/apdz_tools/reset_one_row.py 0x<pc>` then re-run the batch. `python build/toggle_row.py <pc>
on|off` installs/holds ONE row; `docs/apdz_tools/hold_undispatched_rows.py <gate log> --write` holds a
MEASURED set; `docs/apdz_tools/toggle_unproven_rows.py on|off` does all 113. `build/manifest_full.tsv` is
gitignored; `port/native/manifest.tsv` is the tracked one — keep them byte-identical.

`python tools/port_native.py` regenerates `recomp/tls_native_decls.h` + `recomp/tls_native_cases.inc` from
the manifest (`--check` fails if stale). **Run it after every manifest edit and before the build.**

Two text-pass fixers exist: `tools/port_fix_lfs_ps1.py` (`ps1` half of `lfs`) and
`tools/port_fix_sraw_srawi_ca.py` (XER[CA]).

**After changing the PLANNER or the SYMBOL TABLE (`tools/port_split_bl.py`), run
`python docs/apdz_tools/bclr_audit.py` and `python docs/apdz_tools/dispatch_left.py`.**

## Traps (all measured)

**A ROW THAT DISPATCHES IS NOT A ROW THAT EXERCISES ITS MECHANISM** (AP-ED: GXBegin 63 478 dispatches, 0
bytes captured, because the dispatch ended at the in-block call's pre-call suspend test and the stores
happened in the UN-PROBED follow-up dispatch). **A capture that arms and ends symmetrically CAN STILL HAVE
CAPTURED NOTHING** — check the BYTE count and the store count, never the arm count; AP-ED's
`pipe store(s) reached the external hook while a capture was armed` exists precisely to separate "the row
never wrote the pipe" from "the write never reached the capture". **A STREAM COMPARISON THAT COMPARES TWO
EMPTY STREAMS PASSES FOR FREE** — it is not evidence. A LATENT DEFECT IS ONE THE CONTENT NEVER STEPS ON. A
ROW THAT NEVER DISPATCHES IS NOT COVERAGE (`port_row_evidence.py`). **A SHARE RANKS A FUNCTION; ENTRY
REACHABILITY DECIDES WHETHER A ROW CAN TAKE IT** (`CXUncompressLZ`: 2.839 %, 0 dispatch(es)). **A SIZE-ONLY
BATCH BUYS BRANCHES THE CONTENT NEVER TAKES — ITS HOLD RATE IS THE PRICE** (AP-CH 40 of 128, AP-CF 20 %,
AP-CG 12 %). **A FOUR-BYTE FUNCTION THAT REFUSES ON "returns but does not end in blr" IS A CLAMPED SYMBOL
EXTENT.** A CHARGE FIX IS A TIMELINE FIX — and **a ZERO charge delta is a measurement, not an absence of
one**. AN UNCONDITIONAL CREDIT IS NOT THE SAME RULE AS A BUDGET-TESTED ONE (AP-DE vs AP-DW), and a
`bctrl`/`bctr` exit needs NO credit (AP-EA). **A `SELFDC`/`blocked` test must read the REACHABLE set.**
**A CONDITIONAL `bclr` IS AN EXIT *AND* A FALL-THROUGH** (AP-CF). **PRICE THE PIECE COUNT AGAINST THE
SHARE.** **`[NativeIndirect]` IS NOT A METER OF UNMIGRATED WORK.** WHEN A REFERENCE MOVES, MEASURE THE
PICTURE, NOT THE HASH. `TLS_NATIVE_REGS=1` ALONE ARMS NOTHING — the comparison needs `TLS_NATIVE_CHECK`. A
FIXED EMITTER DOES NOT REWRITE THE BODIES ALREADY ON DISK. **THE EMITTER CAN BE WRONG TOO — AND SO CAN THE
PLANNER AND THE SYMBOL TABLE** (AP-CF, AP-CG). A FABRICATED lr IS ALSO A STORE (AP-DR; `[NativeLeak]` must
stay 0). A CUT AT AN INDIRECT CONTINUATION INSIDE A REGION IS WRONG (AP-EA). THE TRACE PATH MUST BE
RELATIVE. A COUNTED-LOOP HELPER CHARGES ONCE AT ITS HEAD. THE JOURNAL IS BLIND TO A PATH THAT STORES THE
SAME ADDRESSES. A ONE-ROW GATE IS THE CHEAPEST BISECT AND IT IS DECISIVE. A 2 100-frame check is not the
gate (the popup is 3 500). A GATE IS ONLY A GATE ON A QUIET HOST. A DETERMINISTIC POPUP MOVE IS NOT HOST
NOISE. A WRAPPING `rlwinm` (MB > ME) IS NOT AN EMPTY MASK. **THE GX FIFO IS THE GUEST'S OUTPUT AND ONLY
`gx_pipeline_feed_byte/feed_bytes` SEE ALL OF IT — the AP-ED deferred feed is now the way a piece that STORES
to it is expressible, and its publish is unconditionally closed at the TOP of `tls_native_verify`, before the
`if (!s_probe.active)` test, because a REFUSED probe still runs its body and a capture left armed would
swallow every later guest write (the black screen AP-DG measured).** **`dcbt`/`dcbtst` ARE no-ops; `dcbf`/
`dcbi`/`dcbst` ARE NOT.** A yielding row is exactly one dispatch; `_yield` keeps the callee's lr on a
suspension; a region with a back edge pays the chunk's own cycle costs; `stwux/stwu/lwzu/stbu/lbzu/psq_lu`
update rA **and so do `sthux`/`sthu`**; a record form sets CR0; `mtctr + bdnz` leaves CTR = count − passes;
`ret:<off>` is entry-relative; `-is` immediates are high-half; byte access via `mem_read8/mem_write8`;
`lfs/lfsx` and every single-precision RESULT write BOTH `fpr[d]` and `ps1[d]`; `psq_l` writes ps1; `fcmpo`
writes CR0 AND FPCC; `sraw/srawi` and `addic` write XER[CA]. **Paired-single ops must call the core's
`ppc_ps_*` helpers by their exact names**; `ps_merge*`/`ps_mr`/`ps_sel` are inline assignments, `ps_sel`
compares the SINGLE, `ps_cmp*` is `ppc_fcmp` with the ordered flag. Sandbox: `Move-Item` to `build/` where
`Remove-Item` fails. Carried: `--blocks 0` = UNLIMITED and unusable; the handover must be 1 680; if
`git status` shows files you did not edit, stop.

## Definition of done for the session

One of: **`psq_st` / `GXLoadTexMtxImm`**, the **three exception forms** (`dcbi`, `bc BO=13`, `mtmsr`), **the
113 unproven rows exercised**, or **Phase 1's link target** — plus, for any batch: gate PASS with
`--check-rows` clean under
`TLS_NATIVE_CHARGE=1;TLS_NATIVE_CHECK=1;TLS_NATIVE_SELFTEST=1;TLS_NATIVE_LEDGER=1;TLS_NATIVE_REGS=1`, zero
`[NativeCheck]` of every kind, zero `[NativeLeak]`, `[NativeMem] … 0 differing byte(s)` and 0 non-RAM calls,
**`[NativeFifo]` with a NON-ZERO `stream(s) compared` and a non-zero byte count whenever a FIFO row is in the
batch, and its `differing` at 0**, charge = ledger (and ANY charge delta explained line by line against the
previous gate's ledger — a zero delta included, with the call-count growth that proves the rows ran),
`[NativePiece] … 0 wrong register file` with the `register file compared on every call: YES` line present, the
references as currently recorded in `tools/invariant.ps1` (handover 1 680, popup `A81F3E35…`, content
`54CB46BD…`, save 1 348 992 / 29 344 B), a binary hash in `logs_ap/exe_batch<N>.sha256`, reconcile clean,
`port_row_evidence.py <gate log>` reporting no undispatched rows, an armed register check whose row count did
not grow (it is 0), and a control run first. If a row is held or a mechanism's branch is unexercised, prove
it with the counter and put the measurement inline in both manifest copies **and in the handover — AP-ED's
GXBegin row is kept because it dispatches and passes every check, but its FIFO branch is NEVER TAKEN, and
that is written down rather than implied.**
