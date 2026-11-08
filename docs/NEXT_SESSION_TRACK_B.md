# TRACK B — NEXT SESSION (paste as the first message of the session)

> Previous brief: `git log --oneline -- docs/NEXT_SESSION_TRACK_B.md`. Read `DEEPSEEK_HARNESS_HANDOVER.md`
> §5c.46 **AP-CH** first (the **size-only tail**: `font_renderString` + `fn_8009ADA4` + the wide-string
> pair fitted in full for 128 rows at three table entries and NO new mechanism — **1 905 rows**, gate PASS
> attempt 1 at the **UNCHANGED** references, charge −36 closing exactly, and **40 of the 128 rows never
> dispatch**: a size-only batch pays for branches the content never takes), then **AP-CG** (the
> paired-single family as a table + a symbol-table defect that hid 2 % of dispatches behind two four-byte
> "functions"), then **AP-CF** (the hot SDK leaf class; the 900-frame check that found a PLANNER defect — a
> *conditional* `bclr` terminated a region), then **AP-EC** (the `blocked` class chosen by
> measured dispatch count), **AP-EB** (the `SELFDC` form), **AP-EA** (the `dyn` form). **What they learned
> that must not be re-learned:** (a) **a SHARE ranks a function; ENTRY REACHABILITY decides whether a row
> can take it** — `CXUncompressLZ` carries 2.839 % of the run and took **0 dispatch(es)**; (b) **price the
> piece count against the share BEFORE emitting** (`docs/apdz_tools/dispatch_left.py` now does this for the
> WHOLE board in one run: 3 202 rowless functions carry 69.09 % of dispatches, but 51.51 % of that is the
> idle `SelectThread` and 2.84 % is the unreachable `CXUncompressLZ`); (c) **a conditional `bclr` is an exit
> AND a fall-through** (`bclr_audit.py` audits every row under both region rules); (d) **a four-byte
> "function" that refuses on "returns but does not end in blr" is a CLAMPED SYMBOL EXTENT, not code** — the
> MWCC runtime stubs carry a label every 4 bytes inside one 76-byte function; (e) **the GX FIFO store hazard
> is real and measured** (0x806169D4 wrote 0xCC008000 on 3 of 24 028 calls), and its parser mutates global
> state per byte, so a deferred feed is the shape, not a journal; (f) `dcbf`/`dcbi`/`dcbst` are **exception
> forms**, NOT no-ops like `dcbt`.

You are **Track B** (native PC port) for *Project The Maybe(Not) Last Story*. Workspace
`G:\Program\Project The Maybe(Not) Last Story`, branch `track-b`. The destination is a native x86-64 build
from decompiled C, not a faster static-recompilation runner.

## The one-sentence state

**The accepted state is 1 905 rows — gate PASS attempt 1 (`logs_ap/gate_b49_apch2.log`) at popup
`A81F3E35…`, content `54CB46BD…`, handover 1 680, save 1 348 992 / 29 344 B — with `[NativeCharge]`
44 206 267 = `[NativeLedger]` (130 796 823 calls), 3 002 196 172 bytes compared / **0 differing / 0
non-RAM**, 0 `[NativeLeak]`, the register file compared on every one of the **117 795 038** piece calls
with **0 disagreements**, no undispatched row, **16.88 % of sampled dispatches fully migrated / 32.71 %
with some piece migrated** (34.82 % / 67.46 % without the guest idle loop) — up from 5.54 % three
batches ago, because the last three batches priced the WHOLE board instead of working a class list.**

## State you inherit (verify, do not trust)

| item | value |
|---|---|
| runner | **1 905** enabled manifest rows (218 commented: 113 `UNPROVEN (AP-DO)`, 105 held by measurement), `port_split_bl.py --check-rows` clean **0 of 1 905**, binary **`EF9EE5A245F204F9300E262C1F0B008741213A034429BF30FF3BDC1FAA33CF4A`** (`logs_ap/exe_batch47.sha256`), 318 body files, 790 objects, 136.73 MB |
| gate | **PASS attempt 1**, `logs_ap/gate_b49_apch2.log` — handover 1 680, popup **`A81F3E35…`** (luma 89.89, bright>250 0.0185), content **`54CB46BD…`** (luma 38.20), save 1 348 992 / 29 344 B, reached Game |
| counters | `[NativeCharge]` **44 206 267** = `[NativeLedger]` (130 796 823 native calls), `[NativeMem]` 3 002 196 172 bytes / **0 differing** / **0 non-RAM calls**, `[NativePiece]` 117 795 038 calls, **0/0/0/0**, `[NativeSelftest]` PASS, `[NativeCheck]` 0, `[NativeLeak]` 0 |
| charge | 43 218 929 (AP-EC) → 44 206 303 (AP-CF, **+987 374**: +992 379 from `0x805F8EB0`'s returning piece, −5 005 AP-DW credit on `0x80616B14`) → 44 206 303 (AP-CG, **+0**: native calls rose 105 071 077 → 125 996 779 while the block total did not move, because every row in that batch is a one-dispatch leaf that charges 0 further blocks) → **44 206 267 (AP-CH, −36)**: **−32** from `0x8009B928` over 200 911 calls (the AP-DW credit on a returning piece) and **−4** from `0x80235958` over 2 221, with **every one of the 1 817 pre-existing rows moving 0 blocks**. **The references never moved in any of the five batches** — the AP-DZ lesson, measured five times |
| `[NativeInline]` | **1 710 912** in-block calls, **6 057 856** dispatches absorbed, **15 917** suspended-without-writing-lr (AP-DP's lr restore; the jump 13 → 15 917 is `memmove`'s four in-block callees, which are YIELDING regions — benign, `[NativeLeak]` is 0 and no piece check disagrees), **10 506 LEFT their chunk** (the AP-EB branch, MEASURED), **78 389** stack words repaired (AP-DR) |
| register check | **0 rows / 0 disagreeing calls** at 3 520 frames *inside the gate itself* (`TLS_NATIVE_REGS=1` is in the gate env). `pwsh -NoProfile -File tools/native_regs.ps1 -Tag <t> -Frames 3520` |
| the criterion | the gate command carries **`TLS_NATIVE_REGS=1`** and the `[NativePiece]` summary prints `register file compared on every call: YES (TLS_NATIVE_REGS=1) - 0 disagreements is a measurement, not an unarmed run` |
| pixel A/B | `tools/ppm_diff.py a.ppm b.ppm [--crop x0,y0,x1,y1]` — differing pixels, bounding box, mean/max &#124;Δ&#124;, which channels moved |
| held rows | **105 by measurement** (AP-DZ2, the AP-EA continuations, AP-EB's 32, AP-EC's 18, AP-CF's 3, AP-CG's 2, **AP-CH's 40**) — each with its measurement inline in both manifest copies. AP-CH's 40 are `font_renderString` / `fn_8009ADA4` pieces on branches the content never takes; the set came from the gate's own `[NativeLedger]` via `hold_undispatched_rows.py` |
| latent | **none known.** `fn_8046E890`, `net_listClearAll` (AP-DX) repaired and gated; `0x807251DC` is emitted but deliberately not a row. `docs/apdz_tools/bclr_audit.py` proves no accepted row depends on the truncated-region rule (**15 of 1 817** plans are `bclr`-sensitive: 2 emitted under the fixed walk, 13 hand-written bodies read and recorded in its `VERIFIED` table) |
| unproven (113) | still commented `UNPROVEN (AP-DO)`; AP-DY proved run length is not the lever. They need **targeted input or a save-state** |
| indirect (measured) | the census report is **7 281 900** indirect calls over **1 723** (site,target) pairs; the migrated share (pairs whose target's containing function has a row) is **84.8 %**. **The census TOTAL does not shrink when a `dyn` row lands** — it is an lr-change instrument |
| dispatch-weighted progress | `python tools/port_progress.py --coverage`: **every piece migrated 16.88 %** of all dispatches (**34.82 %** without `SelectThread`, the guest idle loop at 51.5 %); **some piece migrated 32.71 %** (67.46 % without idle — the upper bound). AP-CF took the first 5.54 % → 11.99 %, AP-CG 11.99 % → 16.59 %, AP-CH 16.59 % → 16.88 % but 31.49 % → 32.71 % on "some piece" — **a batch made mostly of held rows moves only the second number, and the second is the one that matches the priced share** |
| what is left, priced | `docs/apdz_tools/dispatch_left.py [N]` prices the WHOLE board in one run. **3 202 rowless functions carry 69.09 %**, of which **`SelectThread` 51.51 %** (idle, a native build has no such loop) and **`CXUncompressLZ` 2.839 %** (unreachable at its entry). The reachable remainder: the **GX FIFO writers ~1.7 %** (`GXLoadTexMtxImm` 0.355 %, `GXSetArray` 0.348 %, `GXLoadPosMtxImm` 0.286 %, `GXLoadNrmMtxImm3x3` 0.200 %, `GXSetIndTexMatrix` 0.181 %, `GXSetIndTexCoordScale` 0.164 %, `GXSetTevIndirect` 0.124 %, `GXBegin` 0.052 %); `__GXSetDirtyState` 0.474 % (4 of 8 pieces emit, then `stb`); and three EXCEPTION forms worth one row each: `dcbi` for `LCDisable` 0.215 %, `bc BO=13` + the exception form for `memcpy` 0.322 %, `mtmsr` + the cache-op rule for `fn_805ED2C0` 0.527 % |

## Do first — one control run, and believe it before anything else

```powershell
pwsh -NoProfile -File logs_ap\perf\cadence_run.ps1 -Tag base_next34 -Frames 900
Take logs_ap/HOST.lock, delete it after, one tls_runner at a time (Get-Process first). Frame 300 CPU low
teens ms, Gfx high teens (the quiet reference is logs_ap/perf/base_next28.log: 12.87 / 11.21 at frames
180/300, Gfx 14.38; AP-CF's control read 24.36 / 13.64 at frame 180/300, Gfx 16.79 on a host with a
background build agent, i.e. +2.4 ms — noisier, still accepted because it is far under the stop rules; the
AP-CG 900-frame check read 16.38 / 23.59 with Gfx 23.53 and the gate still matched every reference, so
read the REFERENCES, not the milliseconds). A 900-frame control cannot read the handover or vtx2100 — both
are past frame 1 680 — so cadence_run.ps1's RENDER/STALL tag will say STALL for a run that simply stops
early; read the frame rows, not that tag. A loaded host fakes EVERYTHING. Gfx ~50 ms or handover 720 → stop.
```

## Next work, in order

**1. THE GX FIFO STORE-HAZARD FORM (~1.7 % on ONE mechanism).** Eight writers refuse on `stb`/`sth` to
0xCC008000. `gx_pipeline_feed_byte` parses eagerly and mutates global state per byte, so "journal and roll
back" is the wrong shape; what fits is a DEFERRED FEED (buffer the bytes, run the oracle into the buffer,
compare the two streams, publish one) or a replacement-hook exception. AP-CF's measurement is the worked
example of the refusal: `0x806169D4` wrote 0xCC008000 on 3 of 24 028 calls and the probe named it. Price it
by writing the form for ONE function (`GXBegin`, 1 piece, 0.052 %) before wiring eight.

**2. THE THREE EXCEPTION FORMS, one row each** (each is NOT a no-op: the chunk reaches
`ppc_fallback_instruction`, which raises an ILLEGAL program exception and ENDS the block, so it is a row
form): `dcbi` for `LCDisable` 0.215 %; `bc BO=13` + `dcbf`/`dcbi` for `memcpy` 0.322 % (its corrected
region is 167 insns / 12 exits / 14 yields); `mtmsr` + the cache-op rule for `fn_805ED2C0` 0.527 %.
**`lhzu`, `orc`, `sthu` and the `__save_gpr`/`__restore_gpr` stubs are DONE** — do not re-chase them.

**3. THE `blocked` TAIL — priced, and it is a BAD trade unless done in bulk.** 243 functions / 0.413 % /
~2 379 rows (`docs/apdz_tools/blocked_price.py`). If it is worked at all, emit in ~50-row slices, skip the
piece monsters (`fn_803C3894` 680 pieces / 0.007 %, `fn_8007C46C` 198 / 0.017 %), and remember **entry
reachability**.

**4. The 113 `UNPROVEN` (AP-DO) rows need targeted content.** `fn_800B47AC` alone holds 33 of them, then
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
-ExtraEnv "TLS_NATIVE_REGDIF=1"` for every differing register plus r0 (excluded from the comparison),
r31/r30, entry_xer/oracle_start_xer and the oracle's guard (`logs_ap/perf/regs_apdv_regdif5.log` is the
worked example). Repair by translating the chunk's own instruction sequence for that pc range, in order,
with `ppc_*` helpers; re-run 900 frames until the row leaves; 3 520 for the measurement; then the gate.

## How to work an instruction-table gap (the cheapest kind of batch — AP-CF's shape)

1. `python docs/apdz_tools/price_fns.py <pc>:<name>,…` — names the ONE instruction each function refuses
   on, and the row count, before anything is emitted. `dispatch_left.py N` does it for the whole board.
2. Read the CHUNK's rendering of that instruction (`build/recomp/generated/chunks/*.c`) and copy it
   verbatim into `tools/port_emit_pieces.py`. A store's `tls_store_note` is already inside
   `mem_write8/16/32`, so bodies do not add a second one. **Call the same `ppc_*` helper by its REAL
   name** — AP-CG emitted `ps_muls0(...)` instead of `ppc_ps_muls0(...)` and the compile caught it, but a
   silently-wrong argument order would not.
3. Add the entry, re-price, repeat — the emitter refuses a piece on the FIRST gap, so fixing one often
   reveals the next (`fn_805ED2C0`: `mfmsr` → `mtmsr` → dropped).
4. `python docs/apdz_tools/apdz_apply.py "<fns>"`, then `python tools/port_native.py`, then the build.
   (A re-run whose rows all already exist prints `AssertionError: nothing appended` AFTER rewriting the
   bodies — that is the tool asserting there is nothing new, not a failure to fix the bodies.)
5. **900 frames with the instruments BEFORE the gate** — that run is what caught both AP-CF defects.
6. Then `port_row_evidence.py <gate log>`: **rows with NO dispatch must be held**, measurement inline in
   both manifest copies. AP-CF held 2 of 10, AP-CG 2 of 16.

## How to work a CHARGE row

`TLS_NATIVE_FRAMECHG=1` finds the FIRST differing frame, a block trace of that frame names the dispatch,
and `[NativeRetCh]`/`[NativeLedger]` give the per-row split. A charge change feeds the field budget, so it
moves the timeline: measure it as a controlled A/B with both reference PPMs captured (`cadence_run.ps1
-Shots "2800,3500" -ExtraEnv "TLS_NATIVE_CHARGE=1;TLS_NATIVE_CHECK=1;…"`), and argue any reference move
with `tools/ppm_diff.py` pixel counts. **A charge delta that does NOT move the picture still has to be
explained line by line** — diff the two gate ledgers by pc (AP-EB: −2 856 + 2 291 = −565; AP-EC:
−26 277 − 34 = −26 311; AP-CF: +992 379 − 5 005 = +987 374; AP-CG: +0, with 20.9 M more native calls —
**a zero delta is a measurement too, and it must be stated with the call-count growth that proves the rows
ran**).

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

**After changing the PLANNER or the SYMBOL TABLE (`tools/port_split_bl.py`), run
`python docs/apdz_tools/bclr_audit.py` and `python docs/apdz_tools/dispatch_left.py`:** the first walks
every row under both region rules (exit 1 = a sensitive row nobody has accounted for); the second re-prices
the board. AP-CG's `parse_symbols` change (a function's extent is its own `size`, clamped only by the next
SIZED symbol) touched exactly 4 functions and none held a row — **measure that before assuming it**:
`python -c "import sys;sys.path.insert(0,'tools');import port_split_bl as P;f=P.parse_symbols();print([hex(a) for a,v in f.items() if v['size'] and v['end']-v['addr']<v['size']])"`.

## Traps (all measured)

A LATENT DEFECT IS ONE THE CONTENT NEVER STEPS ON — "the landmine is removed and nothing moved". A ROW THAT
NEVER DISPATCHES IS NOT COVERAGE (`port_row_evidence.py`; AP-EB held 32 of 56, AP-EC 18 of 49, AP-CF 2 of
10, AP-CG 2 of 16). **A SHARE RANKS A FUNCTION; ENTRY REACHABILITY DECIDES WHETHER A ROW CAN TAKE IT** —
`coverage.tsv` counts blocks a function EXECUTED, not dispatches that ENTERED it (`CXUncompressLZ`: 2.839 %,
0 dispatch(es)). **A SIZE-ONLY BATCH BUYS BRANCHES THE CONTENT NEVER TAKES — ITS HOLD RATE IS THE PRICE**
(AP-CH: 40 of 128, against 20 % at AP-CF and 12 % at AP-CG; a hot ENTRY says nothing about a function's
other 90 pcs). **A FOUR-BYTE FUNCTION THAT REFUSES ON "returns but does not end in blr" IS A CLAMPED
SYMBOL EXTENT** — a per-register label inside a 76-byte runtime stub was being treated as a boundary (AP-CG:
that one fix exposed `__save_gpr`/`__restore_gpr`, 558 334 dispatches each). A CHARGE FIX IS A TIMELINE
FIX — and **a ZERO charge delta is a measurement, not an absence of one**. AN UNCONDITIONAL CREDIT IS NOT
THE SAME RULE AS A BUDGET-TESTED ONE (AP-DE vs AP-DW), and a `bctrl`/`bctr` exit needs NO credit at all
(AP-EA). **A `SELFDC`/`blocked` test must read the REACHABLE set, not the piece's linear range** (AP-EB).
**A CONDITIONAL `bclr` IS AN EXIT *AND* A FALL-THROUGH** (AP-CF). **A MECHANISM IS NOT EVIDENCE UNTIL THE
CONTENT TAKES ITS BRANCH** (AP-EC: 10 506 hand-overs). **PRICE THE PIECE COUNT AGAINST THE SHARE**
(`fn_80209960`: 146 pieces / 0.026 %; the whole `blocked` tail: 2 379 rows / 0.413 %). **`[NativeIndirect]`
IS NOT A METER OF UNMIGRATED WORK**; `[NativeInline]`'s left-chunk and stack-repair counters are the
evidence for the AP-EB form, and its SUSPENDED counter jumps with any row whose in-block callees are
yielding regions (AP-CG: 13 → 15 917 via `memmove`, benign). WHEN A REFERENCE MOVES, MEASURE THE PICTURE,
NOT THE HASH. `TLS_NATIVE_REGS=1` ALONE ARMS NOTHING — the comparison needs `TLS_NATIVE_CHECK`. A FIXED
EMITTER DOES NOT REWRITE THE BODIES ALREADY ON DISK. **THE EMITTER CAN BE WRONG TOO — AND SO CAN THE
PLANNER AND THE SYMBOL TABLE** (AP-CF, AP-CG). A row can disagree about XER[CA] while agreeing about XER at
its boundary. A FABRICATED lr IS ALSO A STORE (AP-DR; `[NativeLeak]` must stay 0) — and on the hand-over
path it is load-bearing (78 389 repairs). A CUT AT AN INDIRECT CONTINUATION INSIDE A REGION IS WRONG
(AP-EA). THE TRACE PATH MUST BE RELATIVE. THE PER-FRAME CHARGE TOTAL FINDS THE FIRST DIFFERING FRAME. A
COUNTED-LOOP HELPER CHARGES ONCE AT ITS HEAD. THE JOURNAL IS BLIND TO A PATH THAT STORES THE SAME
ADDRESSES. A ONE-ROW GATE IS THE CHEAPEST BISECT AND IT IS DECISIVE. A 2 100-frame check is not the gate
(the popup is 3 500). A GATE IS ONLY A GATE ON A QUIET HOST. A DETERMINISTIC POPUP MOVE IS NOT HOST NOISE.
A WRAPPING `rlwinm` (MB > ME) IS NOT AN EMPTY MASK. THE GX FIFO IS THE GUEST'S OUTPUT AND ONLY
`gx_pipeline_feed_byte/feed_bytes` SEE ALL OF IT — a piece that STORES to it cannot be probed, and its
parser mutates global state eagerly per byte, so a deferred feed is the shape, not a journal. **`dcbt`/
`dcbtst` ARE no-ops (`(void)ctx;` in the chunk); `dcbf`/`dcbi`/`dcbst` ARE NOT** (they reach
`ppc_fallback_instruction`, an ILLEGAL program exception, and end the block). A yielding row is exactly one
dispatch; `_yield` keeps the callee's lr on a suspension; a region with a back edge (or a `SELFDC` piece)
pays the chunk's own cycle costs; `stwux/stwu/lwzu` update rA — **so do `stbu`/`lbzu`/`psq_lu`** (AP-CF/
AP-CG, and the register comparison is what covers rA; for the paired update forms the chunk guards the
update with `if (ctx->exception) return;`, which the body reproduces as `if (ok)`); a record form sets CR0;
`mtctr + bdnz` leaves CTR = count − passes; `ret:<off>` is entry-relative; `-is` immediates are high-half;
byte access via `mem_read8/mem_write8`; `lfs/lfsx` and every single-precision RESULT write BOTH `fpr[d]` and
`ps1[d]`, while `fmr/fneg/fabs/lfd` write fpr only; `psq_l` writes ps1; `fcmpo` writes CR0 AND the FPCC
field of FPSCR; `sraw/srawi` and `addic` write XER[CA]. **Paired-single ops must call the core's
`ppc_ps_*` helpers by their exact names** (`ppc_ps_mul_op`, `ppc_ps_muls0`, `ppc_ps_madd_op(D,A,C,B,sub,neg)`,
`ppc_ps_madds0/1`, `ppc_ps_sum0/1`, `ppc_ps_res_op`, `ppc_ps_rsqrte_op`), `ps_merge*`/`ps_mr`/`ps_sel` are
inline assignments to `fpr[]`/`ps1[]`, `ps_sel` compares the SINGLE, and `ps_cmp*` is `ppc_fcmp` with the
ordered flag. Sandbox: `Move-Item` to `build/` where `Remove-Item` fails. Carried: `--blocks 0` = UNLIMITED
and unusable; the handover must be 1 680; if `git status` shows files you did not edit, stop.

## Definition of done for the session

One of: the **GX FIFO store-hazard form**, the **three exception forms** (`dcbi`, `bc BO=13`, `mtmsr`),
**the 113 unproven rows exercised**, or **Phase 1's link target** — plus, for any batch: gate PASS with `--check-rows` clean under
`TLS_NATIVE_CHARGE=1;TLS_NATIVE_CHECK=1;TLS_NATIVE_SELFTEST=1;TLS_NATIVE_LEDGER=1;TLS_NATIVE_REGS=1`,
zero `[NativeCheck]` of every kind, zero `[NativeLeak]`, `[NativeMem] … 0 differing byte(s)` and 0 non-RAM
calls, charge = ledger (and ANY charge delta explained line by line against the previous gate's ledger — a
zero delta included, with the call-count growth that proves the rows ran), `[NativePiece] … 0 wrong register
file` with the `register file compared on every call: YES` line present, the references as currently
recorded in `tools/invariant.ps1` (handover 1 680, popup `A81F3E35…`, content `54CB46BD…`, save 1 348 992 /
29 344 B), a binary hash in `logs_ap/exe_batch<N>.sha256`, reconcile clean, `port_row_evidence.py <gate log>`
reporting no undispatched rows, an armed register check whose row count did not grow (it is 0), and a
control run first. If a row is held or a mechanism's branch is unexercised, prove it with the counter
(`0 call(s)`) and put the measurement inline in both manifest copies.
