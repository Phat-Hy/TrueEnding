# TRACK B — NEXT SESSION (paste as the first message of the session)

> Previous brief: `git log --oneline -- docs/NEXT_SESSION_TRACK_B.md`. Read `DEEPSEEK_HARNESS_HANDOVER.md`
> §5c.46 **AP-DL** first: **the in-chunk call's CONTINUATION hand-over is built and accepted** — a callee's
> ordinary `blr` goes through `return_dispatch_<chunk>`, which tests the decrementer **before** it resumes at
> the continuation, so a yielding body must perform that test and hand the **continuation** over when it
> fires. Two corrections to the last brief: the pre-call suspend test exists **only for a BACKWARD callee**
> (`emit_direct_branch`: `if (local_backward)`), and **the continuation hand-over charges ZERO**, not a
> non-zero block — the chassis dispatches that pc itself, exactly like a loop head. Measured: `[NativeCharge]`
> **43 301 486 before and after** while `[NativeLedger]` probes rose by exactly the new row's 10 205 calls, and
> the new instrument **`[NativeCont]` reports 2 049 continuation hand-overs — the exact number of calls the
> old body got wrong** (AP-DK's run: 2 049 wrong pc + 2 049 wrong drain, 14 231 differing bytes). Manifest
> **1 250 rows**, gate **PASS attempt 1** at the unchanged references. Then **AP-DK** (the `b` back edge, the
> 32-atom cap, and the defect this form was derived from), AP-DJ (the in-chunk `bl` as a suspension point),
> AP-DI, AP-DH, AP-DG, AP-DF, AP-DE, AP-DD, AP-DC, AP-DB (§6, the indirect class), AP-CX §2, AP-CT §4, AP-CU,
> AP-CS §5, AP-CP.

You are **Track B** (native PC port) for *Project The Maybe(Not) Last Story*. Workspace
`G:\Program\Project The Maybe(Not) Last Story`, branch `track-b`. Track A (decompilation) reports from a
line this repo cannot see — see the "Track A" row of the state table and `docs/TRACK_A_AGENT.md` for the
split and the host lock.

The destination is a native x86-64 build from decompiled C, **not** a faster static-recompilation runner.
The runner is the vehicle; every migrated function is verified by the gate.

## The one-sentence state

**The `blocked` class's mechanism is BUILT and 37 of the 63 are expressible by it (578 rows emitted), but the
batch is HELD because THREE region rows of `atn_Model_drawMeshNode` move the gate's picture while every
observable this vehicle compares agrees — stores, pc, lr, drain, charge AND the whole register file — so the
one remaining question is WHICH unmodelled observable a `pc` row can still change. The accepted state is
untouched: 1 250 rows, re-gated on the new binary (`23E1022F…`), batch bodies in `build/apdm_held/`.**

## Read in this order

1. `docs/NATIVE_PORT_PLAN.md` — the plan, the arithmetic, the phases (§2 carries the REGION, the LOOP and the
   in-chunk-call forms).
2. `DEEPSEEK_HARNESS_HANDOVER.md` §5c.46 **AP-DL** — §1 state and the acceptance numbers; §2 the 2 049/2 049
   measurement; §3 the address rule that made the pre-call test conditional; §4 `return_dispatch` and why the
   continuation is a hand-over pc; §5 why the charge is zero; §6 the probe's one-dispatch rule; §7 the lr fix;
   §8 why `0x800A05FC` is NOT unblocked by this; §9 the diff-sized blast radius; §10 state and order.
   Then **AP-DK** (the `b` back-edge test, the 32-head cap, and the continuation defect named), **AP-DJ** (the
   in-chunk `bl` as a suspension point; the 59-cycle drain), **AP-DI** (the loop hand-over and the charge law),
   **AP-DH** (the region form, CR0, `ret:<off>` entry-relative, the loaded host), **AP-DG** (the chunk-boundary
   rule, the unarmed check), **AP-DF**, **AP-DE** (the locked scratchpad; §5 the check's band), **AP-DD**,
   **AP-DC**, **AP-DB**, **AP-CX** §2, **AP-CT** §4, **AP-CU**, **AP-CS** §5, **AP-CP**.
3. `.agents/skills/recomp-debugging.md`.
4. `docs/TRACK_A_PILOT.md` — the body shape (its "In-chunk calls, second half" section is new in AP-DL).

## State you inherit (verify, do not trust)

| item | value |
|---|---|
| runner | built from the committed sources; **1 250 manifest rows**, `--check-rows` clean at **1 250/1 250**, `port_reconcile_rows.py` clean, `port_row_evidence.py` says **rows with NO dispatch: none**; binary sha256 **`23E1022F…`** (`logs_ap/exe_batch26b.sha256`), **700 objects**, 135.20 MB — the AP-DL row set on the AP-DM host_runner ([NativeReg] counters, `TLS_NATIVE_REGS` off) |
| gate | the accepted state (re-gated on this binary) is `logs_ap/gate_apdm_restore.log` **attempt 2** — attempt 1 read popup `D31FF3EE` luma 89.83 on a host that had just run ~15 gates; `logs_ap/gate_apdl1.log` (PASS attempt 1; handover **1 680**, popup `A81F3E35…`, content `54CB46BD…`, luma 89.89 / 38.20, save **1 348 992 / 29 344 B**; `[NativeMem] 972 848 242 / 0 differing / 0 non-RAM`, `[NativePiece] 54 089 613 / 0 wrong pc / 0 wrong lr / 0 wrong drain`, `[NativeCharge] 43 301 486` = `[NativeLedger]` over 67 091 191 probes and 1 250 pcs, `[NativeSelftest] PASS`, `[NativeInline] 338 105 / 4 675 218`, **`[NativeCont] 2 049`**, loop yields 38 902 116 charged 0) |
| instrument | **`[NativeCont]`** (NEW, AP-DL) — how many continuation hand-overs actually fired and at which pcs. **`MISMATCH-DC`**, **`TLS_NATIVE_TRACE_PC`**, the `MISMATCH-MEM` **shape** line, and `[NativeTrace] <row> in-block call 0x<callee>: N dispatch(es), M cycle(s) paid[, ends at <pc> (SUSPENDED - handed over)]`. **`guard`** in the MISMATCH lines is the number of chunk calls the oracle needed *after* the first — for a yielding row it is now **0 by construction** (`one_dispatch`) |
| control band | session start **CPU 11.77 / Gfx 16.32 ms** at frame 300 (`logs_ap/perf/base_next18.log`), against `base_next17`'s 13.25 / 20.18 — quiet. **Take a control run before believing any gate**: the same accepted state read handover 720 on a loaded host (AP-DH §6) |
| charge | **43 301 486** — **unchanged from AP-DJ to the digit** over **+10 205** native calls, and the 10 205 are exactly the new row's (`[NativeLedger]` 67 080 986 → 67 091 191, no other row's census moved by one call). The continuation hand-over is a dispatch the CHASSIS still spends, so it is charged 0 like a loop head. The six legitimate movers are unchanged: an in-block callee with a row charges the callee's yields; a clean PIECE row charges nothing; a whole-function row charges its loop's yields; a same-chunk TAIL is credited one block; a same-chunk RETURN piece is NOT; a yield row is credited nothing |
| natives | **1 250 rows, all accepted, every one dispatched** — 1 204 inherited + **46 yield rows**. `0x8046E890` (held last session) is native: **10 205 calls, 0 blocks charged, 2 049 continuation hand-overs** |
| held back | `port/decompiled/HOLD.txt` — 4 pcs (`0x80234C84`, `0x8009A018`, `0x801F0544`, **`0x800A05FC`**). `0x800A05FC` is **NOT** unblocked by AP-DL: its refusal is a same-chunk tail whose callee calls OUT of the chunk at `0x800A0638`, so the original's dispatch ends mid-callee and the continuation `0x800A063C` is inside **another function** (AP-DL §8). Plus `0x8046E55C` / `0x804716B8`: rendered clean but **never dispatched** in 3 520 frames, pruned; both now contain FORWARD in-chunk calls, so a re-emit would also drop their stale `yield:` callee atoms |
| the queue | **EMPTY** except those two. `port_survey_queue.py` prices exactly 2 functions, `triage_untouched.py` agrees: every function the table can render today has a row or a named refusal |
| tooling | **`tools/port_split_bl.py`** — `Chunks.downcounts(base)`, `Chunks.return_dispatch(base)` (NEW: does the chunk emit the block a `blr` tests in?), `Transfer.susp` (NEW: read off the chunk text, never off the address rule), `region_of()` → `(members, exits, calls, yields, bad)`, `parse_stop()`, and `--plan --asm` prints `YIELD <site> <mnem> -> <head>` for `bc`/`b` loop heads **and** for a backward in-chunk call, plus **`CONT <site> -> 0x<continuation>`** for every in-chunk call. **`tools/port_emit_pieces.py`** — the in-chunk-call form is now three pieces (pre-call test **iff** the plan says `susp`, `tls_native_guest_call_yield`, then `tls_native_call_continuation()` → return the continuation), both hand-over shapes for `bc` **and** `b`, the `DC` lines for a yielding region, `goto label_<pc>` as every region's entry, the `stwux` fix. **`recomp/host_runner.c`** — the probe takes a stop SET + `tail_credit`/`self_dc` and **`one_dispatch` for a yielding row**; `tls_native_probe_loops`; `tls_native_guest_call_yield` (now keeping the callee's `lr` when the callee suspends); `tls_native_call_continuation`; `MISMATCH-DC`; `TLS_NATIVE_TRACE_PC`. **`tools/diff_block.py <chunk.c> <body.c> --from <pc>`** — the per-INSTRUCTION chunk-vs-body differ; **run it FIRST when a drain disagrees**. **`tools/dc_iter.py <plan> <head> <advance>`** — a walk loop's per-iteration cost set from the chunk's own decrements. **`tools/port_row_evidence.py <gate log>`**, **`tools/port_progress.py [--coverage]`**, **`tools/port_chunk_audit.py`**, **`tools/port_region_dump.py <pc> [lo] [hi]`** |
| core | `tools/DolRecomp/` is git-ignored; patches 0001 + 0002 + 0003 reproduce it byte for byte. **AP-DL did not touch it** |
| DLL | `D3F7E31D…` (`G:/Program/aurora-spike/build2/libtls_aurora_live.dll`), untouched |
| call wall | 400 game functions in the 99 % slice: 71 leaf / 166 split / 8 inline / 13 mixed / **63 blocked** / **79 indirect**. The loop form retired the `region:` class and AP-DL retired the continuation half of the in-chunk call; what is left in `blocked` is a callee that LEAVES the chunk |
| indirect (measured) | 4 201 355 true indirect calls over 707 sites; **582 sites (82 %) took exactly ONE target**; 60 pairs / 1 013 045 calls hit a target that has a row |

## Do first — one control run, and believe it before anything else

```powershell
pwsh -NoProfile -File logs_ap\perf\cadence_run.ps1 -Tag base_next19 -Frames 900
```

Take `logs_ap/HOST.lock` before any run (`track-b-<what> <utc>`) and delete it after; **one `tls_runner` at a
time** — check `Get-Process` before every gate, because an orphaned runner locks the exe (`collect2: error:
ld returned 1`) and steals the frame pacing. Frame 300 CPU must be in the **low teens ms** with Gfx in the
**high teens**; Gfx ~50 ms means the host is loaded and the gate is not an instrument. A 900-frame run reports
`mode=STALL` spuriously — expected.


> **THE HOST WENT LOADED AT THE END OF THIS SESSION, AND IT MATTERS FOR WHAT YOU TRUST.** `fifa15` ran
> (2 840 CPU-s, 1.7 GB) beside opera and audiodg, and the **accepted 1 250-row state that read handover
> 1 680 / luma 38.20 an hour earlier then read handover 720 / 780 / 660 with a WHITE frame (luma 194.89) on
> all three attempts** (`logs_ap/gate_apdm_final.log`). Every gate taken in that window is void. **Take the
> control run first and believe it.**
## Next work, in order

**1. FINISH THE AP-DM BATCH — THE ROW IS BIT-EXACT IN EVERY COMPARABLE PIECE OF STATE, so the divergence is
the FRAME CUT POINT (leading hypothesis), not the row.**
The mechanism is built (`never_returns()` in `port_split_bl.py`: a same-chunk `bl` whose callee can never
RETURN inside the chunk is an EDGE, not a call, so the region follows it and the body ends where the
original's dispatch ended; `port_emit_pieces.py` renders the third `bl` shape). 37 of the 63 `blocked`
functions are expressible by it; **578 rows over 38 functions are emitted, priced (`--check-rows` 0 of 1 832)
and HELD**. `build/fns_apdm.txt` is the batch spec; `build/newly_expressible.py --fns` regenerates it;
`build/toggle_batch.py` / `build/toggle_pcs.py` + `build/bisect_step.py` re-run a bisect step (each is a full
gate).

The hold is **three rows**: `atn_Model_drawMeshNode`'s `0x8009D5A8`, `0x8009D62C` (never dispatched) and
`0x8009D8C0`. With only those three installed the gate fails (`content 506EDF59… luma 42.45` vs `54CB46BD…
38.20`, `popup 25B1B9D3…`) and the guest's census moves — with `[NativeMem] 0 differing byte(s)`,
`[NativePiece] 0 wrong pc / 0 wrong lr / 0 wrong drain`, charge 0, and (measured with the new instrument)
**no GPR/CR/XER/CTR/FPSCR/FPR difference on 0x8009D5A8 over 65 460 calls**. With the oracle OFF
(`TLS_NATIVE_CHECK=`) it still fails, so the BODY is what the guest sees. What is left to check, in order:
`ps1[]` (paired singles — arm `TLS_NATIVE_REGS=1`, which compares fpr AND ps1 and reports per row), then
`gqr[]`, `MSR`, the time base (`mftb`) and the reserve/`lwarx` state — one of those is the observable.
**Measured on the quiet host:** with the register check widened to gpr/fpr/ps1/cr/xer/ctr/fpscr/**gqr/msr/hid2/sr/reserve**, row `0x8009D5A8` reports **no disagreement over 65 460 calls** (`logs_ap/apdm_wide.log`) on top of 0 differing bytes / 0 wrong pc / 0 wrong drain / 0 charge. The gate's PPMs are the hashed images, and the content pair differs on **24.2 % of pixels (222 812)** with the same camera: **the accepted frame has a black hole where the far cave wall should be; the three-row frame draws that wall** (`logs_ap/perf/gateA_content.png` vs `gateB_content.png`). Aurora's per-500-frame draw counts differ too (**1580/1350/836** vs **1592/1334/822**), and the three-row run's `[NativeCharge]` moved **−28 677 blocks**. Leading hypothesis: the guest's per-frame block consumption shifted, so the 300 000-block FRAME CUT lands on a different guest point and a later frame renders a different scene state — i.e. the rows are right and the reference frames are fragile to the cut. **Three candidates are now ELIMINATED with the code or the log:** the `emit_cross_chunk_call` inline path (the chunk's `label_8009D92C` is the plain `lr/pc/return` form, so the block accounting is 1:1 and charge 0 is right); the aurora mirror (`[AuroraDirty] shadow: 0 page(s) differ -> clean` in BOTH states); and the time base (it advances per FRAME, and the handover is 1 680 in both). **THE INSTRUMENT EXISTS AND IT LOCALISED THE DIVERGENCE.** `build/apdm_fifo_hash_gxpipe.patch` hashes every byte the pipeline consumes, per FRAME (`TLS_FIFO_HASH=<from>,<to>` → `[FifoHash] frame N <bytes> fnv=<hash>`); it belongs in `gx_pipeline_feed_byte`/`feed_bytes`, not the MMIO handler (the guest's geometry arrives through display-list calls, so a handler-level hash measured ZERO bytes). Applied to both states and gated: **aurora's draw counts are IDENTICAL through frame 1 500 (232/333/24) and differ at 2 000 (1 580 vs 1 592) and 2 500 (1 350 vs 1 334)**, and the per-frame FIFO hashes differ in every frame of 2 700..2 900 (frame 2 700: 1 747 050 bytes vs 1 756 752). So the guest's output is untouched until gameplay begins and differs after — while every row call is bit-exact. **THE FIRST DIFFERING FRAME IS 2 022** — 2 000..2 021 are identical, frame 2 022 has A 1 759 250 bytes against B 1 754 818 (**4 432 fewer bytes in the three-row state — one model's geometry not drawn**), and every frame after it differs. Narrow to 2 018..2 025, dump both FIFO streams there (add the dump to gx_pipeline_feed_bytes, where the hash lives — TLS_GX_CAPTURE sees nothing because it only hooks eed_byte), and decode the first command present in A and absent in B. Earlier: **the three windows 1 480..1 660, 1 650..1 750, 1 750..2 000 are IDENTICAL in both states** — the earlier 1 500..2 000 draw-count difference is a PRESENT-BAND artefact, not content — while 2 700..2 900 differs in every frame. **So bisect 2 000..2 700 with 
ative_check.ps1 -Frames <n> -ExtraEnv "TLS_FIFO_HASH=<from>,<to>" (two ~2-minute runs per step, no gate needed), then dump the two FIFO streams at the first differing frame and decode the first differing command.** Logs: `logs_ap/fifo_gateA.log`, `logs_ap/fifo_gateB.log`, `logs_ap/perf/fifoA.txt`, `logs_ap/perf/fifoB.txt`.**The next instrument is a per-DISPATCH trace of the GX FIFO command stream for the two states over one frame, starting at the first frame whose draw count differs** — the FIFO is the guest's output and nothing in this vehicle compares it. That is a session of its own and is the only way to certify the 578-row batch.

**The lfs→ps1 fix is IN and is NOT the cause.** The table's `lfs` wrote only `fpr[d]` while the chunk (and `cpu.c`'s `write_single_result`) write BOTH `fpr[d]` and `ps1[d]`; the fix is committed. Gated on a QUIET host (control CPU 12.54 / Gfx 15.75), the three rows WITH the fix still read **handover 1 680, popup 25B1B9D3…, content 506EDF59… luma 42.45 — the SAME two hashes as without it** (`logs_ap/gate_apdm_ps1.log`). So ps1[11] was a fellow symptom, not the cause. Next: (a) capture `build/recomp/d3d11_screenshot_2864.ppm` in both states (`cadence_run.ps1 -Shots 2800` gives the pair without a gate) and diff the PIXELS to find which draws move; (b) GQR / MSR / time base, which the checker does not compare; (c) the census contradiction — the 3-row run moved native calls by +744 766 and charged blocks by −28 677 once.

**2. LAND THE `addic` CA FIX** (`tools/port_emit_pieces.py`, in tree but not in the accepted binary): the table
rendered `addic`/`addic.` as a plain add and dropped CA, which the new register check caught on
`fn_800ED42C` — **XER 0x20000000 in the body against 0 in the chunk on 320 183 calls**. The fix matches the
chunk's own 64-bit-with-CA shape. It changes an accepted row's body, so it needs its own gate and its own
binary hash.

**3. TRIAGE THE ACCEPTED STATE'S REGISTER DISAGREEMENTS** (`TLS_NATIVE_REGS=1`): 290 270 of 5 498 130 piece
calls in a 900-frame run, on rows that have passed every gate for sessions — XER/CA on `0x8046FC88`, `fpr2`
on the `0x80075E00` family, `ps17` on `0x8004F87C`, and arming `ps1` pushes it to 743 526. Each cluster is a
candidate table bug of the `addic` kind. Until this is zero, the register check cannot become a gate
criterion.

**4. THE 582 ONE-TARGET INDIRECT SITES** (AP-DB §6): a one-target site is a `pc` row whose body returns the
observed target, checked against the oracle's `pc_end` — a hard-coded target is *checked*, not assumed.
`TLS_LEDGER_PCS`/`TLS_PIECE_PCS` are **4 096** now (raised by AP-DM). Read
`TLS_NATIVE_INDIRECT=<table>` + `tools/indirect_scan.py`/`indirect_report.py`. Take a hot first tranche, not
all 582. Skip `atn_Task_executeChildren`'s 70-target site.

**5. Phase 1's link target** (still absent): link the 990 compiled units with `main` + SDK shims and reach a
native boot frame. `python tools/port_build.py --endian-scan`: 288 of 990 units pun guest memory 996 times —
that is the retrofit list.

**4. The one latent gap AP-DL leaves**: a **non-region piece** that contains an in-chunk call still absorbs the
continuation split and lets the oracle **charge** it (`guard=1`) instead of handing it over — because a piece
has no continuation piece to key. No row in 3 520 frames splits that way (the accepted 1 250 charge exactly
what they did before), but the argument is AP-DL's own, and the fix is item 1's machinery. If a piece row ever
starts over-charging, this is why.

## The batch, when you have one

```powershell
python build/batch_list.py > build/fns.txt
python tools/port_emit_batch.py --write --fns (Get-Content build/fns.txt)
# then, in order:
python tools/port_split_bl.py --check-rows      # 0 of N need attention
python tools/port_native.py                     # regenerate cases + decls (REQUIRED after a manifest change)
python tools/recomp_harness.py build-runner
pwsh -NoProfile -File tools/native_check.ps1 -Frames 900 -Tag <tag>_chk900   # 45 s, armed, catches most
pwsh -NoProfile -File tools/invariant.ps1 -Log logs_ap/gate_<tag>.log `
     -ExtraEnv "TLS_NATIVE_CHARGE=1;TLS_NATIVE_CHECK=1;TLS_NATIVE_SELFTEST=1;TLS_NATIVE_LEDGER=1"   # ~5 min
python tools/port_prune_rows.py logs_ap/gate_<tag>.log
python tools/port_reconcile_rows.py
python tools/port_row_evidence.py logs_ap/gate_<tag>.log
```

`invariant.ps1` runs the runner itself and owns the references; `native_check.ps1 -Frames 3520` is the longer
armed pre-gate. Both write a log, so give them **different tags** or one overwrites the other.

## Traps (all measured)

* **A GATE IS ONLY A GATE ON A QUIET HOST** (AP-DH §6). Load moved the control band's Gfx 14.57 → 51.58 ms and
  the same accepted state's handover 1 680 → 720.
* **THE PRE-CALL SUSPEND TEST AT AN IN-CHUNK CALL IS CONDITIONAL ON THE CALLEE'S ADDRESS** (AP-DL §3).
  `emit_direct_branch` writes `if (downcount <= -BUDGET) { pc = <callee>; return; }` **only when the callee is
  BEHIND the site** (`local_backward`); a forward in-chunk call is a plain `goto`. Emitting the test at a
  forward site stops the dispatch where the original still had work — measured: 2 049 wrong pcs, 14 231
  differing bytes. `--plan` prints which kind each site is; the planner reads it off the chunk text.
* **THE RETURN OF AN IN-CHUNK CALL IS A HAND-OVER AT EVERY SITE, AND ITS TEST IS `return_dispatch_<chunk>`**
  (AP-DL §4). The callee's `blr` sets `pc = lr & ~3` and jumps to a block that tests the decrementer **before**
  it resumes at `label_<continuation>`; when the test fires the ORIGINAL's dispatch ended at the continuation.
  A body must do the same (`tls_native_call_continuation(cpu, <cont>)` → `return <cont>`) and `--check-rows`
  fails a yielding row that does not. **The charge for it is ZERO** — the chassis dispatches that pc itself,
  which is why the total did not move by one block.
* **A YIELDING ROW'S BODY HAS TO HAND OVER WHERE THE ORIGINAL'S DISPATCH ENDED, so the probe runs exactly ONE
  dispatch for it** (`one_dispatch` in `tls_probe_impl`). Re-dispatching past a boundary the row did not name
  is what produced every `guard>0` over-charge in this project's history; for the 45 accepted yield rows the
  loop never iterated (2 562 075 probe calls, every one charged 0), so the rule is provably inert for them and
  turns an unnamed boundary into a `MISMATCH-PC` instead of a silent extra block.
* **`tls_native_guest_call_yield` KEEPS THE CALLEE'S `lr` WHEN THE CALLEE SUSPENDS** (AP-DL §7) and restores
  the caller's only on the return path: a suspension leaves whatever the callee last wrote, and the original
  leaves exactly that.
* **A REGION THAT CONTAINS A BACK EDGE MUST HAND THE HEAD OVER, AND MUST PAY THE CHUNK'S OWN CYCLE COSTS**
  (AP-DI §2). Both halves are load-bearing; `DC` lines come from the chunk text — never guess a cost.
* **A YIELD ROW IS CHARGED ZERO AND CREDITED NOTHING**, and its body pays its own decrementer (`self_dc`) —
  charging both is the double-count that cost AP-DH its first gate.
* **AN IN-CHUNK `bl` IS A SUSPENSION POINT — the same law one level down** (AP-DJ §2). A yielding region's
  in-block call MUST use `tls_native_guest_call_yield`, and the row must name the CALLEE as a `yield:` atom
  **when the callee is behind the site** (that is the pre-call test's hand-over pc; a forward callee can never
  be one, and naming it is stale).
* **RULING OUT THE RENDERING IS ONE COMMAND, NOT A SESSION.** `python tools/diff_block.py <chunk.c> <body.c>
  --from <pc>`. AP-DL added no new evidence to that rule: the AP-DK row's text was fine all along; the
  difference was WHERE THE DISPATCH ENDS.
* **AN UNCONDITIONAL `b` BACK EDGE CAN STILL PAY THE SUSPEND TEST** (AP-DK §2): only the CFG-refusal case is a
  bare `pc = head; return;`. `--check-rows` fails a yielding row that uses the cycle-neutral call form. The
  atom cap is **32** (`tools/port_native.py`).
* **A REVERTED BATCH IS PROVEN REVERTED BY THE BINARY HASH**, not by a re-gate — and a **comment-only manifest
  edit** is proven harmless the same way (AP-DL: `F3059AFF…` before and after, 700 objects). An orphan body
  left in `port/native/` is still compiled, so the object count is the check's own trap.
* **A REGION BODY MUST ENTER AT ITS OWN PC** (`goto label_<pc>`): a back edge puts a member BELOW the row's pc.
  Measured cost of not doing it: 2 948 414 wrong pcs.
* **`stwux rS, rA, rB` UPDATES rA**; `stwu` updates rA; `lwzu` its base. The chunk's own text is the reference.
* **THE PC IS NOT THE ONLY OBSERVABLE OF A YIELDING ROW**: `MISMATCH-DC` and `guard` exist for the cycle path,
  and `[NativeCont]` for the hand-over that the pc alone cannot distinguish from a loop head.
* **ONE RUNNER AT A TIME**; `Stop-Process -Name tls_runner -Force` before every build.
* **A PIECE NEVER CROSSES A 16 KiB CHUNK BOUNDARY** (AP-DG §2). Delete `build/plan_*.txt` after touching
  `port_split_bl.py`.
* **A RECORD FORM SETS CR0** (AP-DH §3a); `andi.`/`andis.` always are; `rlwinm.` produced a garbage oracle pc.
* **`ret:<off>` IS ENTRY-RELATIVE AND AN ENTRY PIECE NEEDS NO SENTINEL** (AP-DH §3b/c).
* **THE FIFO IS NOT JOURNALABLE** (AP-DG §4b); **AN UNARMED CHECK REPORTS CLEAN** (AP-DG §5).
* **THE CHECK'S LENGTH MUST COVER THE BATCH'S BAND** (AP-DE §5): a 900-frame check is 45 s and catches most
  defects; the gate is 3 520 frames (~5 min).
* **A PRUNED ROW CAN COME BACK ON A RE-EMIT, AND A RE-EMIT DOES NOT REWRITE A ROW THE MANIFEST ALREADY HAS** —
  remove the old row first.
* **DO NOT RE-DERIVE A SEMANTIC THE CORE IMPLEMENTS**: `psq_l/psq_st`, the float ops, `ppc_fcmp`, GQR, and the
  loop/suspension threshold → `tls_oracle_chain_threshold()`.
* **THE `-is` IMMEDIATES ARE HIGH-HALF**; a `bc` BO=12 branches when the CR bit is SET, BO=4 when CLEAR, BO=16
  decrements CTR, BO=18 decrements CTR and branches at 0.
* **A BYTE ACCESS MUST BE `mem_read8`/`mem_write8`**; `rlwinm rD,rS,SH,0,31` is `tls_rotl32`.
* **AN ENTRY PIECE'S FRAME STORES ARE EXCLUDED FROM THE COMPARISON** — and must still be written.
* **THE PER-PC LISTS ARE 2 048 SLOTS**; the manifest is 1 250 — raise them before a large batch.
* **A ROW'S args MUST MATCH THE ABI**; a piece body takes none and reads `cpu->gpr[]`/`fpr[]`.
* Sandbox: generated files under `recomp/` can become unwritable; `Move-Item` to `build/` works where
  `Remove-Item` does not.
* A failure names its pc in `[NativeCheck]` (`MISMATCH`, `MISMATCH-MEM`, `MISMATCH-PC`, `MISMATCH-LR`,
  `MISMATCH-LR-ORACLE`, `MISMATCH-DC`, `NON-RAM-STORE`, `INLINE-LEFT-CHUNK`, `INLINE-RUNAWAY`).
* Carried: `--blocks 0` means UNLIMITED; a charged run measures behaviour, not speed; the gate's handover must
  be 1 680 on an idle host; if `git status` shows files you did not edit, stop.

## Definition of done for the session

**The continuation hand-over is DONE** (2026-11-05, AP-DL: 1 250 rows, gate PASS attempt 1, `[NativeCont]`
2 049, charge unchanged). One of: **the `blocked` class's remaining mechanism** (a piece keyed inside another
function — `0x800A05FC` is the case), the 582 one-target indirect sites, another new instruction/exit family
carried end to end, or one of the four `HOLD.txt` pcs explained and accepted (or held with a better reason than
"unexplained") — **plus, for any batch**: gate-accepted with `--check-rows` clean, one gate PASS under
`TLS_NATIVE_CHARGE=1;TLS_NATIVE_CHECK=1;TLS_NATIVE_SELFTEST=1;TLS_NATIVE_LEDGER=1`, zero `[NativeCheck]` of
every kind, `[NativeMem] … 0 differing byte(s)` and 0 non-RAM calls, the references unchanged (handover
**1 680**, popup `A81F3E35…`, content `54CB46BD…`, save **1 348 992 / 29 344 B**), a binary hash in
`logs_ap/exe_batch<N>.sha256`, `port_reconcile_rows.py` clean, `port_row_evidence.py` reporting **no
undispatched rows** (quote the `[NativePiece]`/`[NativeLedger]` per-pc lines) — **and a control run first**,
because a loaded host fakes every one of those numbers. If a mechanism is built but the gate's content never
reaches it, say so with the counter that proves it (`[NativeCont]`, `[NativeInline]`'s per-pc lines): an inert
test is not evidence.
