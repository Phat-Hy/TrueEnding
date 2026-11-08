# TRACK B — NEXT SESSION (paste as the first message of the session)

> Previous brief: `git log --oneline -- docs/NEXT_SESSION_TRACK_B.md`. Read `DEEPSEEK_HARNESS_HANDOVER.md`
> §5c.46 **AP-CF** first (the **hot SDK leaf class**: `__fill_mem` 3.868 %, `memcmp` 1.526 %, `strlen`
> 0.680 %, `PSMTXRotRad` 0.382 % — **7 rows for 6.456 % of all sampled dispatches**, unlocked by 3
> translator-table entries, gate PASS attempt 1 at the **UNCHANGED** references — and the same batch's
> 900-frame check exposed a **planner** defect: a *conditional* `bclr` terminated a region), then **AP-EC**
> (the `blocked` class chosen by measured dispatch count), **AP-EB** (the `SELFDC` form), **AP-EA**
> (the `dyn` form). **What they learned that must not be re-learned:** (a) **a SHARE ranks a function; ENTRY
> REACHABILITY decides whether a row can take it** — `CXUncompressLZ` carries 2.839 % of the run and took
> **0 dispatch(es)** in the gate because every caller is in its own chunk; (b) **price the piece count
> against the share BEFORE emitting** (`docs/apdz_tools/blocked_price.py`, `price_fns.py`) — the whole
> remaining `blocked` tail is 243 functions / 0.413 % / **~2 379 rows**, a bad trade; (c) **a conditional
> `bclr` (`beqlr`/`bnelr`) is an exit AND a fall-through** — cutting the region there makes the body run off
> the end of a non-void function (`docs/apdz_tools/bclr_audit.py` audits every row under both rules); (d)
> **the GX FIFO store hazard is real and now measured** (0x806169D4 wrote 0xCC008000 on 3 of 24 028 calls);
> (e) `dcbf`/`dcbi`/`dcbst` are **exception forms** (`ppc_fallback_instruction` + `return`), NOT no-ops like
> `dcbt`. Then **AP-DZ4** (the row-emission queue is empty; Phase 1 is 996 puns / 288 units),
> **AP-DZ3/AP-DZ2/AP-DZ/AP-DY/AP-DX/AP-DW** (the budget-tested credit), AP-DV (the register check is an
> acceptance criterion), AP-DU … AP-CP.

You are **Track B** (native PC port) for *Project The Maybe(Not) Last Story*. Workspace
`G:\Program\Project The Maybe(Not) Last Story`, branch `track-b`. The destination is a native x86-64 build
from decompiled C, not a faster static-recompilation runner.

## The one-sentence state

**The accepted state is 1 803 rows — gate PASS attempt 1 (`logs_ap/gate_b47_apcf3.log`) at popup
`A81F3E35…`, content `54CB46BD…`, handover 1 680, save 1 348 992 / 29 344 B — with `[NativeCharge]`
44 206 303 = `[NativeLedger]` (105 071 077 calls), 1 690 375 400 bytes compared / **0 differing / 0
non-RAM**, 0 `[NativeLeak]`, the register file compared on every one of the 92 069 292 piece calls with
**0 disagreements**, no undispatched row, and the **hot SDK/libc leaf class is no longer invisible**: four
of the functions with the largest dispatch weight and no row (`__fill_mem`, `memcmp`, `strlen`,
`PSMTXRotRad`) are now rows, **taking dispatch-weighted migration from 5.54 % to 11.99 %** (24.73 %
without the guest idle loop).**

## State you inherit (verify, do not trust)

| item | value |
|---|---|
| runner | **1 803** enabled manifest rows (176 commented: 113 `UNPROVEN (AP-DO)`, 63 held by measurement), `port_split_bl.py --check-rows` clean **0 of 1 803**, binary **`759E6E65404BD5F402D4E488426F18520CE9C62E2A5A1691E1C97BB38C73F1B0`** (`logs_ap/exe_batch45.sha256`), 300 body files, 771 objects, 136.55 MB |
| gate | **PASS attempt 1**, `logs_ap/gate_b47_apcf3.log` — handover 1 680, popup **`A81F3E35…`** (luma 89.89, bright>250 0.0185), content **`54CB46BD…`** (luma 38.20), save 1 348 992 / 29 344 B, reached Game |
| counters | `[NativeCharge]` **44 206 303** = `[NativeLedger]` (105 071 077 native calls), `[NativeMem]` 1 690 375 400 bytes / **0 differing** / **0 non-RAM calls**, `[NativePiece]` 92 069 292 calls, **0/0/0/0**, `[NativeSelftest]` PASS, `[NativeCheck]` 0, `[NativeLeak]` 0 |
| charge | 43 218 929 (AP-EC) → **44 206 303** (AP-CF, **+987 374**): **+992 379** from `0x805F8EB0` (PSMTXRotRad's returning piece, 1 074 727 calls, ~1 block each under AP-DE/AP-DW) and **−5 005** from `0x80616B14` (271 952 calls; 5 005 ended with the decrementer NOT exhausted, so the original CHAINED and the AP-DW credit fires −1). **Every one of the 1 796 previously-accepted rows moved by 0 blocks**, and the other 8 new rows are yielding regions that charge 0 (AP-DI). **The references never moved** — the AP-DZ lesson measured a fourth time, with the largest delta a batch has carried. Credit counts: 5 689 994 same-chunk RETURN pieces, 155 730 charged −1 |
| `[NativeInline]` | **1 693 302** in-block calls, **6 040 246** dispatches absorbed, **13** suspended-without-writing-lr, **10 506 LEFT their chunk** (the AP-EB branch, MEASURED), **78 389** stack words repaired (AP-DR — load-bearing on the hand-over path) |
| register check | **0 rows / 0 disagreeing calls** at 3 520 frames *inside the gate itself* (`TLS_NATIVE_REGS=1` is in the gate env). `pwsh -NoProfile -File tools/native_regs.ps1 -Tag <t> -Frames 3520` |
| the criterion | the gate command carries **`TLS_NATIVE_REGS=1`** and the `[NativePiece]` summary prints `register file compared on every call: YES (TLS_NATIVE_REGS=1) - 0 disagreements is a measurement, not an unarmed run` |
| pixel A/B | `tools/ppm_diff.py a.ppm b.ppm [--crop x0,y0,x1,y1]` — differing pixels, bounding box, mean/max &#124;Δ&#124;, which channels moved |
| held rows | **63 by measurement** (AP-DZ2, the AP-EA continuations, AP-EB's 32, AP-EC's 18, and AP-CF's 3) — each with its measurement inline in both manifest copies. AP-CF's three are: `0x806169D4` (the ORACLE wrote the GX FIFO, 0xCC008000, on 3 of 24 028 calls), `0x806255E0` and `0x806169C0` (**0 dispatch(es)** — entries reachable only by in-chunk calls) |
| latent | **none known.** `fn_8046E890`, `net_listClearAll` (AP-DX) repaired and gated; `0x807251DC` is emitted but deliberately not a row. **New since AP-CF:** `docs/apdz_tools/bclr_audit.py` proves no accepted row depends on the truncated-region rule — 15 of 1 803 plans are `bclr`-sensitive, **2 are emitted under the fixed walk** and **13 are hand-written bodies read one by one** (all render the conditional return with its fall-through; the list is the tool's `VERIFIED` table) |
| unproven (113) | still commented `UNPROVEN (AP-DO)`; AP-DY proved run length is not the lever. They need **targeted input or a save-state** |
| indirect (measured) | the census report is **7 281 900** indirect calls over **1 723** (site,target) pairs; the migrated share (pairs whose target's containing function has a row) is **84.8 %**. **The census TOTAL does not shrink when a `dyn` row lands** — it is an lr-change instrument |
| dispatch-weighted progress | `python tools/port_progress.py --coverage`: **every piece migrated 11.99 %** of all dispatches (**24.73 %** without `SelectThread`, the guest idle loop at 51.5 %); **some piece migrated 26.90 %** (55.47 % without idle). AP-CF moved the first from 5.54 %. |
| the remaining class, ranked | **the `blocked` tail is now a bad trade, and it is priced**: `docs/apdz_tools/blocked_price.py` says **243 rowless blocked functions with samples, 0.413 % combined, ~2 379 rows**. The largest remainders by weight: `memcpy` 0.322 % (refused on `bc BO=13` + the `dcbf`/`dcbi` exception form), the **paired-single family ~1.65 %** (`PSMTXConcat` 0.756 %, `PSMTXMultVec` 0.340 %, `PSMTXInvXpose` 0.200 %, `PSMTXMultVecArray` 0.182 %, `PSVECMag` 0.171 % — all refuse on `ps_mul`/`ps_muls0`/`ps_merge00`/`ps_merge10`), and the **GX FIFO writers** (`GXLoadTexMtxImm` 0.355 %, `GXSetArray` 0.348 %, `GXLoadPosMtxImm` 0.286 %, `LCDisable` 0.215 % on `dcbi`, `GXBegin` 0.052 %) |

## Do first — one control run, and believe it before anything else

```powershell
pwsh -NoProfile -File logs_ap\perf\cadence_run.ps1 -Tag base_next33 -Frames 900
Take logs_ap/HOST.lock, delete it after, one tls_runner at a time (Get-Process first). Frame 300 CPU low
teens ms, Gfx high teens (the quiet reference is logs_ap/perf/base_next28.log: 12.87 / 11.21 at frames
180/300, Gfx 14.38; AP-CF's own control read 24.36 / 13.64 at frame 180/300, Gfx 16.79 on a host with a
background build agent, i.e. +2.4 ms — noisier, still accepted because it is far under the stop rules).
A 900-frame control cannot read the handover or vtx2100 — both are past frame 1 680 — so
cadence_run.ps1's RENDER/STALL tag will say STALL for a run that simply stops early; read the frame rows,
not that tag. A loaded host fakes EVERYTHING. Gfx ~50 ms or handover 720 → stop.
```

## Next work, in order

**1. THE PAIRED-SINGLE FAMILY (~1.65 % of dispatches for ~5 functions, ALL refused on 4 instructions).**
`PSMTXConcat` 0.756 % (`ps_muls0`), `PSMTXMultVec` 0.340 % (`ps_mul`), `PSMTXInvXpose` 0.200 %
(`ps_merge10`), `PSMTXMultVecArray` 0.182 % (`ps_merge00`), `PSVECMag` 0.171 % (`ps_mul`). Price it first
with `python docs/apdz_tools/price_fns.py 805F89F0:PSMTXConcat,...` — that is the whole batch's row count
before anything is emitted. **Copy the rendering from the CHUNK, not from the ISA** (the chunk's `ps_*`
forms route through `ppc_ps_*` helpers; check whether `cpu.h` already exposes a `ps_mul`/`ps_muls0`/
`ps_merge*` helper before writing one). This is the same shape as AP-CF: a handful of table entries, then
the 900-frame check decides.

**2. `memcpy` (0.322 %) — TWO mechanisms, not a table entry.** Its corrected region is 167 instructions /
12 exits / 14 yields and now refuses on `bc BO=13` (the emitter renders BO 12/4/16/18 only); it also uses
`dcbf`/`dcbi`, which reach `ppc_fallback_instruction` (an ILLEGAL program exception that ENDS the block), so
it needs a branch form AND an exception-form rule. It is currently NOT in the manifest (its row was reset
and deliberately not re-appended).

**3. THE GX FIFO STORE-HAZARD FORM.** This is the item that has been refused for eight sessions and now has
a measured example: 0x806169D4 wrote 0xCC008000 on 3 of its 24 028 calls and the probe named it
(`[NativeCheck] … NON-RAM-STORE at CC008000`). The FIFO parser mutates global state eagerly per byte
(`gx_pipeline_feed_byte`), so "journal and roll back" is not the shape — what is needed is a DEFERRED feed
(buffer the bytes, run the oracle into the buffer, compare the two streams, publish one), or a
replacement-hook exception. Price the class before building: `GXBegin` alone is 0.052 % / 1 piece, but
`GXLoadTexMtxImm` + `GXSetArray` + `GXLoadPosMtxImm` + `GXLoadNrmMtxImm3x3` + `GXSetIndTexMatrix` +
`GXSetIndTexCoordScale` + `GXSetIndTexMatrix` are another ~1.2 % on the same mechanism.

**4. THE `blocked` TAIL — priced, and it is a BAD trade unless done in bulk.** 243 functions / 0.413 % /
~2 379 rows (`docs/apdz_tools/blocked_price.py`). If it is worked at all, emit in ~50-row slices, skip the
piece monsters (`fn_803C3894` 680 pieces / 0.007 %, `fn_8007C46C` 198 / 0.017 %, `fn_80209960` 146 /
0.026 %), and remember **entry reachability** — a `blocked` function whose callers are all in its own chunk
cannot be taken by a row no matter what its share says.

**5. The 113 `UNPROVEN` (AP-DO) rows need targeted content.** `fn_800B47AC` alone holds 33 of them
(`game_sprite`, a GQX6/GX sprite emitter with an r7 mode argument), then `fn_800AF544` 16, `fn_800B5994` 7,
`wcs_vformat` 7, `fn_800AC6DC` 6, `fn_804766B0` 6. `docs/apdz_tools/toggle_unproven_rows.py on|off`
installs/holds all 113 at once; `docs/apdz_tools/unproven_report.py <log>` is the census. A 6 000-frame
gate is already priced (add `-Frames` to `tools/invariant.ps1` — it hardcodes `--frames 3520` — and keep
the new input after frame 3 500).

**6. Phase 1's link target — a BUILD-side endianness retrofit, not a compile problem (AP-DZ4 §3).**
990 of 990 units compile (100 %, 8 excluded); the retrofit is **288 units / 996 pointer puns** / 0 bitfield
decls / 0 `be*` calls. Worst units: `game_net_voice_chat.c` 53, `game_net_patch_apply.c` 53,
`game_town_castle_gate.c` 33. `src/` is read-only, so this must be a build-time transform or a generated
copy; that design question is the task.

**Aurora: the AGENTS.md §1 exit criteria are met (P1/P3, AP-BR's P4, AP-BX's present split) — that
briefing item is stale rather than open work.**

## How to work a register row when one appears again

`tools/native_regs.ps1 -Frames 900` (38 s) names the row and its `first=<reg>`; add `-TracePc <pc>
-ExtraEnv "TLS_NATIVE_REGDIF=1"` for every differing register plus r0 (excluded from the comparison),
r31/r30, entry_xer/oracle_start_xer and the oracle's guard (`logs_ap/perf/regs_apdv_regdif5.log` is the
worked example). Repair by translating the chunk's own instruction sequence for that pc range, in order,
with `ppc_*` helpers; re-run 900 frames until the row leaves; 3 520 for the measurement; then the gate.

## How to work an instruction-table gap (AP-CF's shape, the cheapest kind of batch)

1. `python docs/apdz_tools/price_fns.py <pc>:<name>,…` — it names the ONE instruction each function
   refuses on, and the row count, before anything is emitted.
2. Read the CHUNK's rendering of that instruction (`build/recomp/generated/chunks/*.c`) and copy it
   verbatim into `tools/port_emit_pieces.py`. A store's `tls_store_note` is already inside
   `mem_write8/16/32`, so bodies do not add a second one.
3. Add the entry, re-price, repeat — the emitter refuses a piece on the FIRST gap, so fixing one often
   reveals the next (`fn_805ED2C0`: `mfmsr` → `mtmsr` → dropped).
4. `python docs/apdz_tools/apdz_apply.py "<fns>"`, then `python tools/port_native.py`, then the build.
5. **900 frames with the instruments BEFORE the gate** — that run is what caught both AP-CF defects
   (`cadence_run.ps1 -Tag chk_<x>900 -Frames 900 -ExtraEnv
   "TLS_NATIVE_CHARGE=1;TLS_NATIVE_CHECK=1;TLS_NATIVE_SELFTEST=1;TLS_NATIVE_LEDGER=1;TLS_NATIVE_REGS=1"`).
6. Then `port_row_evidence.py <gate log>`: **rows with NO dispatch must be held**, and each hold's
   measurement goes inline in both manifest copies. **All three AP-CF holds were found this way, and one of
   them was the second-hottest function on the board.**

## How to work a CHARGE row

`TLS_NATIVE_FRAMECHG=1` finds the FIRST differing frame, a block trace of that frame names the dispatch,
and `[NativeRetCh]`/`[NativeLedger]` give the per-row split. A charge change feeds the field budget, so it
moves the timeline: measure it as a controlled A/B with both reference PPMs captured (`cadence_run.ps1
-Shots "2800,3500" -ExtraEnv "TLS_NATIVE_CHARGE=1;TLS_NATIVE_CHECK=1;…"`), and argue any reference move
with `tools/ppm_diff.py` pixel counts. **A charge delta that does NOT move the picture still has to be
explained line by line** — diff the two gate ledgers by pc (AP-EB: −2 856 + 2 291 = −565; AP-EC:
−26 277 − 34 = −26 311; AP-CF: +992 379 − 5 005 = +987 374, every other row 0; `build/ledger_diff.py` is
the worked example of that diff and is worth rebuilding in `docs/apdz_tools/` if it is used again).

## Re-emitting / reinstalling a batch

`python tools/port_emit_batch.py --write --fns "<pc>:<name>:<src>,…"` writes the bodies and appends a row
for every piece the manifest does not have — including pieces the manifest has COMMENTED as `UNPROVEN`.
**Use `python docs/apdz_tools/apdz_apply.py "<fns>"`** when you want `build/manifest_full.tsv` kept
byte-identical. A **row whose SHAPE changed** needs it removed first: `python docs/apdz_tools/reset_one_row.py 0x<pc>`
then re-run the batch (a re-emit rewrites a body but never a row the manifest already has — AP-DD; a body
with no EMITTED stamp is HAND-WRITTEN and `port_emit_batch.py` refuses to overwrite it).
`python build/toggle_row.py <pc> on|off` installs/holds ONE row;
`docs/apdz_tools/hold_undispatched_rows.py <gate log> --write` holds a MEASURED set;
`docs/apdz_tools/toggle_unproven_rows.py on|off` does all 113. `build/manifest_full.tsv` is gitignored;
`port/native/manifest.tsv` is the tracked one — keep them byte-identical.

`python tools/port_native.py` regenerates `recomp/tls_native_decls.h` + `recomp/tls_native_cases.inc` from
the manifest (`--check` fails if stale). **Run it after every manifest edit and before the build.**

Two text-pass fixers exist (a fixed emitter does not rewrite a body already on disk):
`tools/port_fix_lfs_ps1.py` (the `ps1` half of `lfs`) and `tools/port_fix_sraw_srawi_ca.py` (XER[CA]).

**After changing the PLANNER (`tools/port_split_bl.py`), run `python docs/apdz_tools/bclr_audit.py`:** it
walks every row under both region rules and prints which rows' plans are sensitive, splitting them into
EMITTED bodies (re-emit) and HAND-WRITTEN bodies (read; record in its `VERIFIED` table). Exit 1 means a
sensitive row nobody has accounted for.

## Traps (all measured)

A LATENT DEFECT IS ONE THE CONTENT NEVER STEPS ON — "the landmine is removed and nothing moved". A ROW THAT
NEVER DISPATCHES IS NOT COVERAGE (`port_row_evidence.py`; AP-EB held 32 of 56, AP-EC 18 of 49, AP-CF 2 of
10 — and one of AP-CF's two was the second-hottest function on the board). **A SHARE RANKS A FUNCTION;
ENTRY REACHABILITY DECIDES WHETHER A ROW CAN TAKE IT** — `coverage.tsv` counts blocks a function EXECUTED,
not dispatches that ENTERED it, and an in-chunk `bl` runs the callee inside the caller's dispatch
(`CXUncompressLZ`: 2.839 %, 0 dispatch(es)). A CHARGE FIX IS A TIMELINE FIX. AN UNCONDITIONAL CREDIT IS NOT
THE SAME RULE AS A BUDGET-TESTED ONE (AP-DE vs AP-DW), and a `bctrl`/`bctr` exit needs NO credit at all
(AP-EA). **A `SELFDC`/`blocked` test must read the REACHABLE set, not the piece's linear range** (AP-EB).
**A CONDITIONAL `bclr` IS AN EXIT *AND* A FALL-THROUGH** — cutting the region there makes an emitted body
run off the end of a non-void function (AP-CF; the 900-frame check caught it on two rows, and
`bclr_audit.py` found the rule had been live since AP-DH). **A MECHANISM IS NOT EVIDENCE UNTIL THE CONTENT
TAKES ITS BRANCH** — AP-EB's hand-over fired 0 times until the batch was chosen by measured weight (AP-EC:
10 506). **PRICE THE PIECE COUNT AGAINST THE SHARE** (`fn_80209960`: 146 pieces / 0.026 % vs `std_cos`: 1
piece / 0.242 %; the whole `blocked` tail: 2 379 rows / 0.413 %). **`[NativeIndirect]` IS NOT A METER OF
UNMIGRATED WORK**; `[NativeInline]`'s left-chunk and stack-repair counters are the evidence for the AP-EB
form. WHEN A REFERENCE MOVES, MEASURE THE PICTURE, NOT THE HASH. `TLS_NATIVE_REGS=1` ALONE ARMS NOTHING —
the comparison needs `TLS_NATIVE_CHECK`. A FIXED EMITTER DOES NOT REWRITE THE BODIES ALREADY ON DISK.
**THE EMITTER CAN BE WRONG TOO — AND SO CAN THE PLANNER** (AP-CF). A row can disagree about XER[CA] while
agreeing about XER at its boundary. A FABRICATED lr IS ALSO A STORE (AP-DR; `[NativeLeak]` must stay 0) —
and on the hand-over path it is load-bearing (78 389 repairs). A CUT AT AN INDIRECT CONTINUATION INSIDE A
REGION IS WRONG (AP-EA). THE TRACE PATH MUST BE RELATIVE. THE PER-FRAME CHARGE TOTAL FINDS THE FIRST
DIFFERING FRAME. A COUNTED-LOOP HELPER CHARGES ONCE AT ITS HEAD. THE JOURNAL IS BLIND TO A PATH THAT STORES
THE SAME ADDRESSES. A ONE-ROW GATE IS THE CHEAPEST BISECT AND IT IS DECISIVE. A 2 100-frame check is not the
gate (the popup is 3 500). A GATE IS ONLY A GATE ON A QUIET HOST. A DETERMINISTIC POPUP MOVE IS NOT HOST
NOISE. A WRAPPING `rlwinm` (MB > ME) IS NOT AN EMPTY MASK. THE GX FIFO IS THE GUEST'S OUTPUT AND ONLY
`gx_pipeline_feed_byte/feed_bytes` SEE ALL OF IT — a piece that STORES to it cannot be probed (AP-CF
measured it: `NON-RAM-STORE at CC008000`, 3 of 24 028 calls on 0x806169D4), and its parser mutates global
state eagerly per byte, so a deferred feed is the shape, not a journal. **`dcbt`/`dcbtst` ARE no-ops
(`(void)ctx;` in the chunk); `dcbf`/`dcbi`/`dcbst` ARE NOT** — they reach `ppc_fallback_instruction` (an
ILLEGAL program exception) and end the block. A yielding row is exactly one dispatch; `_yield` keeps the
callee's lr on a suspension; a region with a back edge (or a `SELFDC` piece) pays the chunk's own cycle
costs; `stwux/stwu/lwzu` update rA — **so do `stbu`/`lbzu`** (AP-CF, and the register comparison is what
covers rA); a record form sets CR0; `mtctr + bdnz` leaves CTR = count − passes; `ret:<off>` is
entry-relative; `-is` immediates are high-half; byte access via `mem_read8/mem_write8`; `lfs/lfsx` and every
single-precision RESULT write BOTH `fpr[d]` and `ps1[d]`, while `fmr/fneg/fabs/lfd` write fpr only; `psq_l`
writes ps1; `fcmpo` writes CR0 AND the FPCC field of FPSCR; `sraw/srawi` and `addic` write XER[CA]. Sandbox:
`Move-Item` to `build/` where `Remove-Item` fails. Carried: `--blocks 0` = UNLIMITED and unusable; the
handover must be 1 680; if `git status` shows files you did not edit, stop.

## Definition of done for the session

One of: **a measured selection of the remaining class** certified (the paired-single family is the biggest
priced item, then `memcpy`'s two mechanisms, then the GX FIFO form, then the `blocked` tail), **the 113
unproven rows exercised**, or **Phase 1's link target** — plus, for any batch: gate PASS with `--check-rows`
clean under `TLS_NATIVE_CHARGE=1;TLS_NATIVE_CHECK=1;TLS_NATIVE_SELFTEST=1;TLS_NATIVE_LEDGER=1;TLS_NATIVE_REGS=1`,
zero `[NativeCheck]` of every kind, zero `[NativeLeak]`, `[NativeMem] … 0 differing byte(s)` and 0 non-RAM
calls, charge = ledger (and ANY charge delta explained line by line against the previous gate's ledger),
`[NativePiece] … 0 wrong register file` with the `register file compared on every call: YES` line present,
the references as currently recorded in `tools/invariant.ps1` (handover 1 680, popup `A81F3E35…`, content
`54CB46BD…`, save 1 348 992 / 29 344 B), a binary hash in `logs_ap/exe_batch<N>.sha256`, reconcile clean,
`port_row_evidence.py <gate log>` reporting no undispatched rows, an armed register check whose row count did
not grow (it is 0), and a control run first. If a row is held or a mechanism's branch is unexercised, prove
it with the counter (`0 call(s)`) and put the measurement inline in both manifest copies.
