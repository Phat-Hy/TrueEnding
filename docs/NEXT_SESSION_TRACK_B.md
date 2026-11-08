# TRACK B — NEXT SESSION (paste as the first message of the session)

> Previous brief: `git log --oneline -- docs/NEXT_SESSION_TRACK_B.md`. Read `DEEPSEEK_HARNESS_HANDOVER.md`
> §5c.46 **AP-ED (BATCH 3)** first (the FREE-ROW SLICE: 30 single-piece leaves that already emitted and had no
> row, 0 % hold rate, ~1.84 % for no emitter work — and the rule it proved, that **one piece of many functions
> beats many pieces of one**; then the ~250 rows still free), then **AP-ED (BATCH 2)** (the last GX writer plus
> four table entries — and the refusal turned out
> to be a **`store_hazard` TRACKER defect**, not an emitter gap: a LINEAR walk applied both arms of one `if`
> and tracked 0xCC000000 instead of 0xCC008000), then **AP-ED (BATCH 1)** (the **GX FIFO store-hazard form**:
> a DEFERRED FEED at the only two functions that see the whole stream, slot 0 the ORIGINAL's bytes / slot 1
> the BODY's, compared and ONE published — and the batch's real lesson, that **GXBegin dispatched 63 478
> times and captured 0 bytes** because a one-dispatch row ENDS at the in-block call's pre-call suspend test),
> then **AP-CH** (the size-only tail and its 31 % hold rate), **AP-CG** (the paired-single family plus a
> symbol-table defect that hid 2 % of dispatches behind two four-byte "functions"), **AP-CF** (a PLANNER
> defect: a *conditional* `bclr` terminated a region). **What they learned that must not be re-learned:**
> (a) **a SHARE ranks a function; ENTRY REACHABILITY decides whether a row can take it** — `CXUncompressLZ`
> carries 2.839 % and took **0 dispatch(es)**, and `0x80625110` was landed at **2 calls** while carrying
> 0.078 %; (b) **the sharper version: a row can DISPATCH a hundred thousand times and never take the branch
> it was built for** — price a form by the path the content walks, not by the function's call count;
> (c) **THE REFUSAL MAY BE IN THE HAZARD TRACKER, NOT THE TABLE** — `store_hazard`'s walk is linear and it
> runs BEFORE the table, so a false EA there hides every real gap behind it (`mullw.` sat unseen for
> sessions this way); (d) **`REC0` LISTING A MNEMONIC IS NOT AN ARM** — `mullw.` and then the whole dotted
> ALU row refused because the dot was never stripped; (e) **price the piece count against the share BEFORE
> emitting** (`docs/apdz_tools/dispatch_left.py` does the WHOLE board in one run); (f) a conditional `bclr`
> is an exit AND a fall-through; (g) `dcbf`/`dcbi`/`dcbst` are **exception forms**, not no-ops like `dcbt`.

You are **Track B** (native PC port) for *Project The Maybe(Not) Last Story*. Workspace
`G:\Program\Project The Maybe(Not) Last Story`, branch `track-b`. The destination is a native x86-64 build
from decompiled C, not a faster static-recompilation runner.

## The one-sentence state

**The accepted state is 1 960 rows — gate PASS attempt 1 (`logs_ap/gate_b52_aped.log`) at popup
`A81F3E35…`, content `54CB46BD…`, handover 1 680, save 1 348 992 / 29 344 B — with `[NativeCharge]`
44 946 329 = `[NativeLedger]` (174 102 817 calls), 3 341 035 682 bytes compared / **0 differing / 0
non-RAM**, 0 `[NativeLeak]`, the register file compared on every one of the **161 101 032** piece calls with
**0 disagreements**, no undispatched row, and `[NativeFifo]` proving the GX stream is a first-class
observable: **367 073 370 pipe stores deferred, 25 640 544 streams over 1 190 165 758 bytes, 0 differing,
0 length skew** — **21.68 % of sampled dispatches fully migrated / 37.51 % with some piece migrated
(44.72 % / 77.36 % without the guest idle loop)**.**

## State you inherit (verify, do not trust)

| item | value |
|---|---|
| runner | **1 960** enabled manifest rows (1 137 commented: **113** `UNPROVEN (AP-DO)`, **105** held by measurement — unchanged for three batches), `port_split_bl.py --check-rows` clean **0 of 1 960**, binary **`DA606E3C0C2DF0CAC269885DC90DCA7D27DC9B3D69007360EC322F6C098DB082`** (`logs_ap/exe_batch52.sha256`), 366 body files, 846 objects, 136.93 MB |
| gate | **PASS attempt 1**, `logs_ap/gate_b52_aped.log` — handover 1 680, popup **`A81F3E35…`** (luma 89.89, bright>250 0.0185), content **`54CB46BD…`** (luma 38.20, 0.00 %), save 1 348 992 / 29 344 B, reached Game |
| counters | `[NativeCharge]` **44 946 329** = `[NativeLedger]` (174 102 817 probes), `[NativeMem]` 3 341 035 682 bytes / **0 differing** / **0 non-RAM calls**, `[NativePiece]` 161 101 032 calls, **0/0/0/0**, `[NativeSelftest]` PASS, `[NativeCheck]` 0, `[NativeLeak]` 0 |
| `[NativeFifo]` | **367 073 370** write-gather-pipe store(s) deferred, **25 640 544** stream(s) compared over **1 190 165 758** byte(s), **0 differing**, **0 length skew**; 348 205 634 capture(s) taken; **367 073 370 pipe store(s) reached the external hook while a capture was armed**. The last number distinguishes "the row never wrote the pipe" from "the write never reached the capture". **A run whose `stream(s) compared` is 0 has proved the arm INERT, not that the form works** |
| charge | **44 946 329** — **+775 890** across AP-ED batch 3, closing as **+775 891** (the ONE new returning piece `GXInitTexObjDefault`, 392 698 calls, `guard` ≈ 1.98, its in-block call running in one block where the original spent three — AP-CF's `+992 379` shape) **−1** from `0x8009F448`; the other 29 new rows charge **0**. Batch 2 was **exactly 0** (native calls +8 138 004, every row unchanged); batch 1 was **−35 828** (−35 760 from six returning pieces' AP-DW credit + −68 net, the field-feedback term AP-EB named) |
| `[NativeInline]` | 1 710 992 in-block calls, 6 057 936 dispatches absorbed, 15 917 suspended-without-writing-lr, **10 587 LEFT their chunk**, **78 470** stack words repaired |
| register check | **0 rows / 0 disagreeing calls**. `TLS_NATIVE_REGS=1` is in the gate env; the summary prints `register file compared on every call: YES (TLS_NATIVE_REGS=1) - 0 disagreements is a measurement, not an unarmed run` |
| pixel A/B | `tools/ppm_diff.py a.ppm b.ppm [--crop x0,y0,x1,y1]` |
| held rows | **105 by measurement** (AP-DZ2 1, AP-EA's continuations, AP-EB's 32, AP-EC's 18, AP-CF's 3, AP-CG's 2, AP-CH's 40). **AP-ED held NOTHING across all three batches: all 55 rows dispatch** — batch 3 at a **0 % hold rate**, because a single-piece leaf has no branches to buy. `0x80625110` takes **2** calls — dispatched, thin, written down as thin |
| latent | **none known.** `bclr_audit.py` reports 0 rows NOT accounted for (4 emitted, 13 hand-written and read). `0x807251DC` is emitted but deliberately not a row |
| unproven (113) | still commented `UNPROVEN (AP-DO)`; AP-DY proved run length is not the lever. They need **targeted input or a save-state** |
| indirect (measured) | 7 281 900 indirect calls over 1 723 (site,target) pairs; migrated share **84.8 %**. **The census TOTAL does not shrink when a `dyn` row lands** — it is an lr-change instrument |
| dispatch-weighted progress | `python tools/port_progress.py --coverage`: **every piece migrated 21.68 %** (**44.72 %** without `SelectThread`, the idle loop at 51.5 %); **some piece migrated 37.51 %** (**77.36 %** without idle) |
| what is left, priced | `python docs/apdz_tools/dispatch_left.py [N]` — re-priced after both AP-ED batches: **3 176 rowless functions carry 61.097 %** (from 3 202 / 69.09 %). Still led by **`SelectThread` 51.51 %** (idle, a native build has no such loop) and **`CXUncompressLZ` 2.839 %** (unreachable at its entry). The reachable remainder starts with the **three EXCEPTION forms** — `mtmsr` for `fn_805ED2C0` 0.527 %, `dcbi` for `LCDisable` 0.215 %, `bc BO=13` + the exception form for `memcpy` 0.322 % — then `ps_neg` (`math_normalizeAngle` 0.073 %, needs a core helper), then a tail of one-instruction unlocks worth **tenths** of a percent |

## Do first — one control run, and believe it before anything else

```powershell
pwsh -NoProfile -File logs_ap\perf\cadence_run.ps1 -Tag base_next35 -Frames 900
TLS_* is scrubbed by the script; take logs_ap/HOST.lock, delete it after, ONE tls_runner at a time
(Get-Process first). The accepted reference for this harness: frame 300 CPU low-teens ms, Gfx high-teens
(the quietest reading is logs_ap/perf/base_next28.log 12.87 / 11.21 at frames 180/300, Gfx 14.38; the first
batch's own control logs_ap/perf/base_next34.log read 12.79 / 12.44, Gfx 15.39, shadow clean — and the two
batches' 900-frame checks read 18.5-21.2 CPU on a host that was doing other work, so read the REFERENCES, not
the milliseconds). A 900-frame control cannot read the handover or vtx2100 — both are past frame 1 680 — so
its RENDER/STALL tag says STALL for a run that simply stops early; READ THE FRAME ROWS, not that tag. A
loaded host fakes EVERYTHING. Gfx ~50 ms or handover 720 → stop.
```

## Next work, in order

**1. ANOTHER FREE-ROW SLICE — the cheapest work on the board, and there is a lot of it left.**
`python docs/apdz_tools/dispatch_left.py 60` after batch 3 says **276 rows those 60 functions would add
today**; batch 3 took the top 30 (one piece each, leaves only) and **all 30 dispatched**. Roughly **250 rows
remain for ~4.5-5 % net of `SelectThread`**, and they need **NO emitter work** — the rows already emit and
simply have no manifest entry. How to take a slice: run `dispatch_left.py 60`, keep rows with `emit` 1,
`parked` BLANK and `cls` not `none`, prefer `piece` 1 (a single-piece leaf has no branches to buy, which is
why batch 3 held 0 of 30 against AP-CH's 40 of 128), skip anything whose `piece` count is large relative to
its share (`tex_bakeCharacterTexture` 43 pieces for 0.092 % is the worked example), then
`apdz_apply.py "<pc>:<name>:<src>,…"` → `port_native.py` → build → 900 frames → gate. **A 900-frame
non-dispatch is not yet a hold** — batch 3's check showed one and the 3 520-frame gate showed zero — so hold
only what the GATE says is undispatched.

**2. THE THREE EXCEPTION FORMS, one row each — the only mechanism-sized item left that is reachable.**
Each is NOT a no-op: the chunk reaches `ppc_fallback_instruction`, which raises an ILLEGAL program exception
and ENDS the block, so it is a row form. `dcbi` for `LCDisable` 0.215 %; `bc BO=13` + `dcbf`/`dcbi` for
`memcpy` 0.322 % (its corrected region is 167 insns / 12 exits / 14 yields); `mtmsr` + the cache-op rule for
`fn_805ED2C0` 0.527 %. **`lhzu`, `orc`, `sthu`, `stb`, `mullw.`, the dotted ALU row, `andc`, `divw`/`divwu`
and the `__save_gpr`/`__restore_gpr` stubs are DONE** — do not re-chase them.

**3. `ps_neg` / `math_normalizeAngle` 0.073 % — priced and deliberately deferred.** The core has NO
`ppc_ps_neg` helper; the chunk inlines `dolrecomp_ps_to_bits(fpr[D]) ^ 0x80000000u` on BOTH `fpr[D]` and
`ps1[D]` behind a `ppc_fp_available_inline` guard that `return`s — which in a `u32`-returning body is not a
bare `return;`. So this is a **helper-plus-guard decision**: either add `ppc_ps_neg_op` to the core (the
right shape — the body then calls the same helper the chunk calls, AP-CG's rule) or decide what the body
returns when FP is unavailable. Copy the chunk's text verbatim either way, including its use of `fpr[D]` on
both sides.

**4. THE ONE-INSTRUCTION TAIL.** `dispatch_left.py` now names a long list of functions whose first refusal is
a single mnemonic. **Price, do not guess**: `price_fns.py` names the ONE instruction each refuses on, and
**remember (c) above — a false EA in `store_hazard` runs BEFORE the table, so a refusal you have just "fixed"
in the table can reappear unchanged.** Take them in share order, in slices, and skip anything with `cls none`
or `parked` set (`parked` = already decided as `UNPROVEN`/held and must not be re-proposed).

**5. THE `blocked` TAIL — priced, and it is a BAD trade unless done in bulk.** 243 functions / 0.413 % /
~2 379 rows (`docs/apdz_tools/blocked_price.py`). If it is worked at all, emit in ~50-row slices, skip the
piece monsters (`fn_803C3894` 680 pieces / 0.007 %, `fn_8007C46C` 198 / 0.017 %), and remember **entry
reachability** — and AP-ED's sharper version: check that the row's own path reaches the pieces.

**6. The 113 `UNPROVEN` (AP-DO) rows need targeted content.** `fn_800B47AC` alone holds 33, then
`fn_800AF544` 16, `fn_800B5994` 7, `wcs_vformat` 7, `fn_800AC6DC` 6, `fn_804766B0` 6.
`docs/apdz_tools/toggle_unproven_rows.py on|off` installs/holds all 113 at once;
`docs/apdz_tools/unproven_report.py <log>` is the census. A 6 000-frame gate is already priced (add
`-Frames` to `tools/invariant.ps1` — it hardcodes `--frames 3520` — and keep the input after frame 3 500).

**7. Phase 1's link target — a BUILD-side endianness retrofit, not a compile problem (AP-DZ4 §3).**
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
   **PowerShell passes a comma list as ONE argv element: pass the specs as a `@(...)` array.**
2. Read the CHUNK's rendering of that instruction (`build/recomp/generated/chunks/*.c`) and copy it
   verbatim into `tools/port_emit_pieces.py`. A store's `tls_store_note` is already inside
   `mem_write8/16/32`. **Call the same `ppc_*` helper by its REAL name.**
3. **CHECK THE TWO PLACES A REFUSAL CAN COME FROM THAT ARE NOT THE TABLE.** `store_hazard` runs FIRST and
   its walk is LINEAR over the piece's instructions — a false EA there refuses a piece whose table entry is
   perfectly good (AP-ED batch 2: it tracked 0xCC000000 instead of 0xCC008000 on one arm of an `if` and
   refused six `psq_st`s). And a mnemonic listed in `REC0`/`DEST_FIRST` with no arm that handles the DOT
   (`mullw.`, `add.`, `subf.`, `and.`, `or.`, `xor.`, `nor.`) refuses for a reason no grep of the table
   explains. If a refusal survives a table fix, reconstruct the tracker's own walk with a per-store print.
4. Add the entry, re-price, repeat — the emitter refuses a piece on the FIRST gap, so fixing one often
   reveals the next (`stb` → `mullw.`; `mfmsr` → `mtmsr`; `psq_st` → the tracker).
5. `python docs/apdz_tools/apdz_apply.py "<fns>"`, then `python tools/port_native.py`, then the build.
6. **900 frames with the instruments BEFORE the gate.** Batch 1's check is what showed the FIFO counters at
   zero; AP-CF's caught both its defects; batch 2's read 0 differing over 50.5 MB of GX stream and 288.7 MB
   of memory before the gate ran.
7. Then `port_row_evidence.py <gate log>`: **rows with NO dispatch must be held**, measurement inline in both
   manifest copies. A row that dispatches TWICE is not held but its evidence is thin — say so.

## How to work a CHARGE row

`TLS_NATIVE_FRAMECHG=1` finds the FIRST differing frame, a block trace of that frame names the dispatch, and
`[NativeRetCh]`/`[NativeLedger]` give the per-row split. **The decisive tool is the per-row ledger diff**: pair
`^\[NativeLedger\]\s+0x([0-9A-F]{8}).*blocks=(-?\d+)` from the old and new gate logs and sum the deltas — it
must equal the `[NativeCharge]` delta to the digit (batch 1: −35 760 from six new rows + −68 from nine old =
−35 828; batch 2: **0**, with +8 138 004 native calls and every row unchanged). A charge change feeds the
field budget, so it moves the timeline: measure it as a controlled A/B with both reference PPMs captured
(`cadence_run.ps1 -Shots "2800,3500" -ExtraEnv "…"`) and argue any reference move with `tools/ppm_diff.py`.
**A charge delta that does NOT move the picture still has to be explained line by line** — and a ZERO delta
is a measurement too, which must be stated with the call-count growth that proves the rows ran.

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
`python docs/apdz_tools/bclr_audit.py` and `python docs/apdz_tools/dispatch_left.py`.** After changing
`store_hazard`'s rules, run `dispatch_left.py` too: it is the instrument that says how much of the board a
tracker change moved.

## Naming discipline (learned the hard way)

**THE SECTION TAGS ARE A NAMESPACE AND IT IS ALREADY CROWDED.** `AP-CI` and `AP-CJ` were both in use from
earlier sessions (the migration vehicle and the acceptance protocol) and the first batch was written up under
`AP-CI` by mistake; it is `AP-ED` now. **Before writing a section, grep the file for the tag** —
`Select-String -Path DEEPSEEK_HARNESS_HANDOVER.md -Pattern 'AP-[A-Z]{2}\b'` — and pick one that does not
appear. Both AP-ED batches share the tag with `(BATCH 1)` / `(BATCH 2)`, which is the pattern to follow for a
second batch of the same mechanism.

## Traps (all measured)

**THE REFUSAL MAY NOT BE WHERE IT LOOKS** (batch 2: `psq_st` "refused" because `store_hazard`'s linear walk
tracked a wrong EA before the table was ever consulted, and the table rendered `psq_st` all along). **A
LINEAR HAZARD WALK CANNOT MODEL A BRANCH** — a register self-updated on two arms of one `if` is offset
twice, so a second self-update now drops it from `known` and an unknown base is allowed (AP-DH's rule).
**`REC0`/`DEST_FIRST` LISTING A MNEMONIC IS NOT AN ARM**: the dotted ALU forms and `mullw.` all refused
because nothing stripped the dot. **A ROW THAT DISPATCHES IS NOT A ROW THAT EXERCISES ITS MECHANISM** (GXBegin:
63 478 dispatches, 0 bytes captured). **A CAPTURE THAT ARMS AND ENDS SYMMETRICALLY CAN STILL HAVE CAPTURED
NOTHING** — check the BYTE count and the store count, never the arm count. **A STREAM COMPARISON OF TWO EMPTY
STREAMS PASSES FOR FREE** — it is not evidence. **A SHARE RANKS A FUNCTION; ENTRY REACHABILITY DECIDES
WHETHER A ROW CAN TAKE IT** (`CXUncompressLZ` 2.839 % / 0 dispatches; `0x80625110` landed at 2 calls for
0.078 %). **A SIZE-ONLY BATCH BUYS BRANCHES THE CONTENT NEVER TAKES** (AP-CH 40 of 128 — against AP-ED batch 3's **0 of 30**, because a single-piece leaf has no branches: **PREFER ONE PIECE OF MANY FUNCTIONS OVER MANY PIECES OF ONE**, and check the 3 520-frame gate before believing a 900-frame non-dispatch). A ROW THAT NEVER
DISPATCHES IS NOT COVERAGE. **A FOUR-BYTE FUNCTION THAT REFUSES ON "returns but does not end in blr" IS A
CLAMPED SYMBOL EXTENT.** A CHARGE FIX IS A TIMELINE FIX — and **a ZERO charge delta is a measurement**. AN
UNCONDITIONAL CREDIT IS NOT THE SAME RULE AS A BUDGET-TESTED ONE (AP-DE vs AP-DW). **A `SELFDC`/`blocked` test
must read the REACHABLE set.** **A CONDITIONAL `bclr` IS AN EXIT *AND* A FALL-THROUGH.** **PRICE THE PIECE
COUNT AGAINST THE SHARE.** **`[NativeIndirect]` IS NOT A METER OF UNMIGRATED WORK.** WHEN A REFERENCE MOVES,
MEASURE THE PICTURE, NOT THE HASH. `TLS_NATIVE_REGS=1` ALONE ARMS NOTHING — the comparison needs
`TLS_NATIVE_CHECK`. A FIXED EMITTER DOES NOT REWRITE THE BODIES ALREADY ON DISK. **THE EMITTER CAN BE WRONG
TOO — AND SO CAN THE PLANNER, THE SYMBOL TABLE AND THE HAZARD TRACKER.** A FABRICATED lr IS ALSO A STORE
(AP-DR; `[NativeLeak]` must stay 0). THE TRACE PATH MUST BE RELATIVE. A COUNTED-LOOP HELPER CHARGES ONCE AT
ITS HEAD. THE JOURNAL IS BLIND TO A PATH THAT STORES THE SAME ADDRESSES. A ONE-ROW GATE IS THE CHEAPEST
BISECT AND IT IS DECISIVE. A 2 100-frame check is not the gate (the popup is 3 500). A GATE IS ONLY A GATE ON
A QUIET HOST. A DETERMINISTIC POPUP MOVE IS NOT HOST NOISE. A WRAPPING `rlwinm` (MB > ME) IS NOT AN EMPTY
MASK. **THE GX FIFO IS THE GUEST'S OUTPUT AND ONLY `gx_pipeline_feed_byte/feed_bytes` SEE ALL OF IT** — the
AP-ED deferred feed is how a piece that STORES to it is expressible, its publish is closed unconditionally at
the TOP of `tls_native_verify` (a REFUSED probe still runs its body, and a capture left armed would swallow
every later guest write — the black screen AP-DG measured), and `ppc_psq_store_inline`'s type-0 case is a
`mem_write32`, so paired stores are covered by it too. **`dcbt`/`dcbtst` ARE no-ops; `dcbf`/`dcbi`/`dcbst`
ARE NOT.** A yielding row is exactly one dispatch; `_yield` keeps the callee's lr on a suspension; a region
with a back edge pays the chunk's own cycle costs; `stwux/stwu/lwzu/stbu/lbzu/psq_lu` update rA **and so do
`sthux`/`sthu`**; a record form sets CR0; `mtctr + bdnz` leaves CTR = count − passes; `ret:<off>` is
entry-relative; `-is` immediates are high-half; byte access via `mem_read8/mem_write8`; `lfs/lfsx` and every
single-precision RESULT write BOTH `fpr[d]` and `ps1[d]`; `psq_l` writes ps1; `fcmpo` writes CR0 AND FPCC;
`sraw/srawi` and `addic` write XER[CA]. **Paired-single ops must call the core's `ppc_ps_*` helpers by their
exact names**; `ps_merge*`/`ps_mr`/`ps_sel` are inline assignments, `ps_sel` compares the SINGLE, `ps_cmp*`
is `ppc_fcmp` with the ordered flag. Sandbox: `Move-Item` to `build/` where `Remove-Item` fails. Carried:
`--blocks 0` = UNLIMITED and unusable; the handover must be 1 680; if `git status` shows files you did not
edit, stop.

## Definition of done for the session

One of: **another free-row slice with a LOW hold rate**, **the three exception forms** (`dcbi`, `bc BO=13`,
`mtmsr`), **`ps_neg` + the `ppc_ps_neg_op` helper**, **the 113 unproven rows exercised**, or **Phase 1's link target** — plus, for any batch: gate PASS
with `--check-rows` clean under
`TLS_NATIVE_CHARGE=1;TLS_NATIVE_CHECK=1;TLS_NATIVE_SELFTEST=1;TLS_NATIVE_LEDGER=1;TLS_NATIVE_REGS=1`, zero
`[NativeCheck]` of every kind, zero `[NativeLeak]`, `[NativeMem] … 0 differing byte(s)` and 0 non-RAM calls,
**`[NativeFifo]` with a NON-ZERO `stream(s) compared` and a non-zero byte count whenever a FIFO row is in the
batch, and its `differing` at 0**, charge = ledger (and ANY charge delta explained line by line against the
previous gate's ledger — a zero delta included, with the call-count growth that proves the rows ran),
`[NativePiece] … 0 wrong register file` with the `register file compared on every call: YES` line present, the
references as currently recorded in `tools/invariant.ps1` (handover 1 680, popup `A81F3E35…`, content
`54CB46BD…`, save 1 348 992 / 29 344 B), a binary hash in `logs_ap/exe_batch<N>.sha256`, reconcile clean,
`port_row_evidence.py <gate log>` reporting no undispatched rows, an armed register check whose row count did
not grow (it is 0), and a control run first. If a row is held or a mechanism's branch is unexercised, prove it
with the counter and put the measurement inline in both manifest copies **and in the handover**. If a row
dispatches but only a handful of times, say the number.
