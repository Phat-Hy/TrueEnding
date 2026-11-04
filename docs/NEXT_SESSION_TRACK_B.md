# TRACK B — NEXT SESSION (paste as the first message of the session)

> Previous brief: `git log --oneline -- docs/NEXT_SESSION_TRACK_B.md`. Read `DEEPSEEK_HARNESS_HANDOVER.md`
> §5c.46 **AP-DG** first: **a piece never crosses a 16 KiB chunk boundary**, and the planner was reading one
> chunk. 19 of the 103 queued functions span two chunks, so every call in the second chunk was invisible and
> the boundary piece was refused on a truncated instruction stream. Cutting at the boundary and adding the
> **chunk-exit row** (a 4-column `pc` row whose body returns the boundary pc — the datum the oracle's
> chunk-exit stop already reports) took the same queue from 178 to **229 rows**, and the session landed
> **1 179 manifest rows, gate PASS attempt 1 at the unchanged references**, `--check-rows` clean at
> 1 179/1 179, `[NativePiece] 48 288 251 / 0 wrong pc / 0 wrong lr`, `[NativeCharge] 43 326 727` (AP-DF's
> 43 303 344 **+ 23 383 over +15.4 M calls**), `[NativeLedger]` equal to the digit. **The queue that fed five
> batches is drained**: untouched **37 functions / 36 clean pieces**, survey **16 rows left**, and the refusal
> wall is now the branch chain (`cmpwi 52 / b 25 / cmplw 14 / bc 9`) — i.e. **the multi-exit form is the next
> session's job, and it is now the only one standing between the port and the rest of the 99 % slice.**
> **Two batches were priced, and the second is a warning**: the untouched queue appended **289 rows, 71 pruned
> (24 %)**; the 38 partially-migrated functions still held **255 emittable rows**, **240 appended and 184 pruned
> (77 %)** — a partial's remaining pieces are its DEEP ones, cold by construction. **An emitted row is not
> coverage; the ledger is.**
> **AP-DG also names four defects it fixed**: the emitter accepted an in-block callee that LEAVES the chunk
> (only the queue filter refused it); a `--fns` batch **overwrote a hand-written body**; a piece that stores
> to the **GX FIFO (0xCC008000)** cannot be probed and **cost a whole gate run** — 24 697 NON-RAM stores,
> 0 draws, both references black; and **`native_check.ps1` was reporting "clean" with the protocol OFF**.

You are **Track B** (native PC port) for *Project The Maybe(Not) Last Story*. Workspace
`G:\Program\Project The Maybe(Not) Last Story`, branch `track-b`. Track A (decompilation) reports from a
line this repo cannot see — see the "Track A" row of the state table and `docs/TRACK_A_AGENT.md` for the
split and the host lock.

The destination is a native x86-64 build from decompiled C, **not** a faster static-recompilation runner.
The runner is the vehicle; every migrated function is verified by the gate.

## Read in this order

1. `docs/NATIVE_PORT_PLAN.md` — the plan, the arithmetic, the phases.
2. `DEEPSEEK_HARNESS_HANDOVER.md` §5c.46 **AP-DG** — §2 the chunk-boundary rule and the four places it had to
   be taught (the `fallthrough` transfer kind, `chunk_bases`, the boundary cut with its `cross` flag, and the
   chunk-exit row); §1 the four accepted states and the row arithmetic; §4 the two new emitter refusals (the
   in-block callee that leaves the chunk; the store outside the journalable regions); §5 the unarmed check;
   §6 the hand-written body that was overwritten and `port_reconcile_rows.py`; §7 the charge. Then **AP-DF**
   (`ret:<off>`, the frame sentinel, the two shortcuts that failed, the piece protocol's zero), **AP-DE**
   (§2 the locked scratchpad as a journalable region; §3 the two revived functions; §5 the check's band),
   **AP-DD** (the in-block call inside a piece, the `xoris` bug), **AP-DC**, **AP-DB** (the gate table, the
   emitter's semantics table, the indirect measurement), **AP-CX** (the charge is a substitution).
3. **AP-CT** — the batch rule, the MERGE/CROSS split, and §4's multi-exit refusal, which is now the work.
   **AP-CU** — the store-carrying in-block call and the continuation-frame rule. **AP-CS** §5 — the
   continuation-piece gap (closed by AP-DF, and the story of the now-landed `fn_8071C420`). AP-CR — the
   in-block call and the corrected classification. AP-CQ — the continuation split. AP-CP — tail calls.
   AP-CO / AP-CL — the exact charge. AP-CK — the store journal. AP-CI / AP-CG — the vehicle and coverage.
4. `.agents/skills/recomp-debugging.md`.
5. `docs/TRACK_A_PILOT.md` — the body shape Track A writes, including the in-block call and the
   rotate/merge rules.

## State you inherit (verify, do not trust)

| item | value |
|---|---|
| runner | built from the committed sources, sha256 `9C0E39F0…` (`logs_ap/exe_batch22.sha256`); **1 179 manifest rows**, `--check-rows` clean at **1 179/1 179**, `port_reconcile_rows.py` clean |
| gate | **PASS attempt 1** with `TLS_NATIVE_CHARGE=1;TLS_NATIVE_CHECK=1;TLS_NATIVE_SELFTEST=1;TLS_NATIVE_LEDGER=1`: handover **1 680**, popup `A81F3E35…`, content `54CB46BD…`, luma 89.89 / 38.20, save **1 348 992 / 29 344 B**, **zero `[NativeCheck]`**, `[NativeMem] 24 678 399 call(s) stored, … 934 217 604 byte(s) compared, 0 differing byte(s), … 0 call(s) whose original wrote non-RAM memory`, `[NativeCharge]` **43 326 727 blocks over 61 290 040 calls** (0.707/call), `[NativePiece]` **48 288 251 checked / 0 wrong pc / 0 wrong lr**, `[NativeLedger]` **1 179 pcs / 43 326 727 blocks** (equal to `[NativeCharge]`), `[NativeInline]` 295 056 in-block calls absorbing 4 634 493 dispatches, `[NativeSelftest] PASS` (`logs_ap/gate_apdg5.log`; the earlier accepted states are `gate_apdg2` **1 194 rows**, `gate_apdg3` **1 123**, `gate_apdg4` **1 363**; the armed checks are `logs_ap/b22_chk3520d.log` and `b22_chk3520e.log`, both clean, and they quote a LARGER workload because CHARGE is off: `[NativePiece] 50 027 038`, `971 267 588` bytes compared) |
| charge | **43 326 727** = AP-DF's 43 303 344 **+ 23 383** over **+15 369 435** calls (0.0015 blocks per new call). The rule, measured five ways: **a row with an in-block callee charges the callee's yields (AP-DD §2); a clean PIECE row charges nothing — including a RETURNING piece whose target stays in its own chunk (AP-DF §4) and including the new CHUNK-EXIT row (AP-DG §2); a whole-function row charges its loop's yields (AP-DE §3).** A same-chunk **tail** is credited one block (AP-CP); a same-chunk **return piece** is NOT — `guard − 1` there moved frame 2800 and failed the gate (43 005 902 blocks). This run counts **2 788 138** same-chunk RETURN pieces at 0 and **0** same-chunk tails |
| natives | **1 179 rows, all accepted** — 904 inherited, **+3 `fn_8071C420`** (the body AP-CS held, now `ret:36`), **+289 from the untouched-queue batch** (107 functions named, 103 from triage + 4 partials), **+240 from the partials batch** (38 functions), **−2** refused by the two new emitter rules (`0x8009C45C` in-block callee leaves the chunk, `0x800C0390` GX-FIFO store), **−255 pruned** by the ledger (**71 of 290 = 24 %** in the first batch, **184 of 240 = 77 %** in the second). Held back: **4 pcs** in `port/decompiled/HOLD.txt` (`0x80234C84`, `0x8009A018`, `0x801F0544`, `0x800A05FC`) |
| manifest | `port/native/manifest.tsv`: the store rule (**MEM1, MEM2 *or the locked L1 scratchpad*** — AP-DE §2), the sentinel-oracle rule, the pc/tail rule (5th column), **the RETURNING PIECE's `ret:<off>`** (AP-DF), **THE CHUNK-EXIT ROW** (AP-DG: a 4-column `pc` row that returns the boundary pc, charged 0), THE CONTINUATION SPLIT (6th column), THE IN-BLOCK CALL, THE CHARGE-SUBSTITUTION RULE |
| tooling | **`tools/port_emit_pieces.py`** — renders piece bodies straight from `--plan --asm`; its table covers `psq_l/psq_st/psq_lx/psq_stx`, the whole float family, `lfd/stfd/sth/stwu/stwux/stmw/lmw/mflr/mtlr`, the integer ALU, the indexed loads/stores, the in-block call inside a piece, `rlwinm` SH≠0 as a rotate, **the piece that RETURNS** (`ret:<off>`, by default) and **the piece that runs off the chunk boundary** (AP-DG). It refuses: branch chains (`cmpwi`/`bc`/`b`/`mtctr`), **an in-block callee that leaves the chunk** (AP-DG §4a), and **a store whose `lis`-built base is outside MEM1/MEM2/locked scratchpad** (AP-DG §4b). **`tools/native_check.ps1`** is the pre-gate check (`-Tag`, `-Frames N`); since AP-DG it **arms `TLS_NATIVE_CHECK=1` itself** and **exits 2 if the log has no `[NativePiece]` summary** (an unarmed run is not a clean run). **`tools/port_reconcile_rows.py [--dry-run]`** (new) drops every manifest row whose `c_function` is not defined in `port/native/*.c`. **`tools/port_emit_batch.py --write --fns pc:sym:file,…`** writes bodies + manifest block, appends only rows the manifest lacks, and **refuses to overwrite a body whose header is not the emitter's own** (AP-DG §6). **`tools/port_prune_rows.py <gate log>`**, **`tools/triage_untouched.py [N]`**, **`tools/port_survey_queue.py [N]`**, **`tools/indirect_scan.py`** + **`tools/indirect_report.py`**, `tools/port_split_bl.py --plan [--asm] [--rows] | --list N | --classify | --check-rows`. `TLS_NATIVE_LEDGER=1`, `TLS_NATIVE_INDIRECT=build/indirect_heads.txt` |
| held back | `port/decompiled/HOLD.txt` — 4 pcs (the `fn_8071C420` hold is closed and its `HELD_…c.txt` is gone) |
| core | `tools/DolRecomp/` is git-ignored; patches 0001 + 0002 + 0003 reproduce it byte for byte. **AP-DG did not touch it** — the chunk-boundary rule and both new refusals live in `tools/` and `recomp/host_runner.c` |
| DLL | D3F7E31D… (G:/Program/aurora-spike/build2/libtls_aurora_live.dll), untouched |
| control band | session start frame 300 CPU **13.88 ms** / Gfx **19.10 ms** (`logs_ap/perf/base_next12.log`), against AP-DF's 12.57 / 19.27 — quote the pair and the run's own `[AuroraPublish]` mean (the accepted gate run: dirty 0.68 / feed 2.70 / readback 5.36 ms over 3 093 publishes), not a threshold |
| call wall | 400 game functions with a generated chunk in the 99 % slice, classified from the EMITTED code: 71 leaf, 166 split, 8 inline, 13 mixed, **63 blocked**, **79 indirect**. **178 migrated + 49 partial = 227 with at least one row of 187 expressible** (AP-DG §9) — the partial count is the new shape: a function can be 14 of 28 pieces and still count |
| the queue | `triage_untouched.py`: **37 untouched functions / 36 clean pieces**, and `port_survey_queue.py` says those emit **16 rows** — **the current table is spent**. Prune rates: 51 of 132 (39 %), 10 of 37 (27 %), 0 of 16 returning pieces, **71 of 290 (24 %)** for the untouched batch, **184 of 240 (77 %)** for the partials batch (a partial's leftover pieces are its deep ones — cold by construction). **An emitted row is not coverage; the ledger is** |
| indirect (measured) | **7 267 970** lr-test firings on the gate's 3 520 frames, of which **3 066 615 (42 %) are callee RETURNS** (`target == continuation` — filter them, `tools/indirect_report.py` does) → **4 201 355 true indirect calls over 707 sites**, 1 413 (site,target) pairs. **582 sites (82 %) took exactly ONE target**; 92 took 2-4, 24 took 5-16, **9 took >16** (the `atn_Task_executeChildren` shape, 70 targets). Only **60 pairs / 1 013 045 calls (24 %)** hit a target that already has a row; 1 350 pairs / 3 186 379 calls have none |
| executed code | 3 664 functions / 1.98 MB; the top 47 are 80 % of dispatches (logs_ap/coverage.tsv) |
| Track A | hands over files (no pushes, no writes into the live worktree) from its own line: G:\Program\TrueEnding-TrackA\build\port_batch{,2}\; treat the hash as provenance only — the bodies absorb because they compile here and the gate accepts them |

## Do first — one control run

```powershell
pwsh -NoProfile -File logs_ap\perf\cadence_run.ps1 -Tag base_next13 -Frames 900
```

Expect frame 300 CPU in the low-teens ms with the run's own Gfx time beside it (AP-DG measured 13.88 / 19.10;
the host has been busy for several sessions, so read the pair). Take `logs_ap/HOST.lock` before any run
(`track-b-<what> <utc>`) and delete it after; one `tls_runner` at a time. A 900-frame run reports
`mode=STALL` spuriously, cannot reach handover 1 680, and does not reach the band where most rows run — use
the gate for evidence. If a run looks pathological, check for a second runner first, and if it hangs before
the first guest block read the trap about the replacement gate.

## Next work, in order

**1. THE MULTI-EXIT MANIFEST FORM — now the only big design job, and the queue is drained behind it.**
`port_survey_queue.py` prices the remaining wall as **branch chains**: `cmpwi 52, b 25, cmplw 14, bc 9,
cmplwi 4`, i.e. ~104 of ~120 refusals. The pieces are those whose in-chunk control flow does not stay inside
the piece's linear range. Three parts:
   (a) **the emitter renders the chain** — `cmpwi/cmpw/cmplw/cmplwi` set CR0, `bc` tests a CR bit (BO=12
       branches when the bit is SET, BO=4 when it is CLEAR — get this backwards and the loop bound inverts),
       `b` is a goto, and a record form (`.`) sets CR0. Within a piece these are plain C control flow; the
       exit is still the trailing cross-chunk `bl`/`blr`/boundary. `piece_hazards()` already classifies the
       three shapes (local / MERGE / CROSS) — a local branch is free, a MERGE must be rendered inline
       (AP-CT §4: handing the pc over adds a dispatch the original never spent), a CROSS is the new row form.
   (b) **the row names a SET of exits.** The `pc` return type already exists; what is missing is the probe
       accepting one of N pcs. `tls_probe_impl` takes a single `stop_pc` today — extend it to a small list
       (build-side: the same `stop_pc`/`lr_slot` arguments, plus a count), and `tls_native_verify_piece`
       already compares against `s_probe.pc_end`, so it needed no change for `ret:<off>` and should need none
       here. The plan prints every branch target of a piece, so the row can carry them.
   (c) **the charge of a same-chunk branch exit is UNMEASURED.** A CROSS exit lands on a pc the chassis will
       dispatch natively; the original ran it in the same block. AP-CP's tail rule is the nearest analogue
       (one block back) but it was measured on a `b`, not a `bc`, and AP-DF's warning cuts the other way: a
       returning piece that returns into its own chunk charges ZERO. **Measure it: one row, one gate run,
       and the block total says which rule holds.** Do not extrapolate — AP-DF lost a gate to exactly that.
   This also unlocks the **63 `blocked` functions** (a piece keyed INSIDE another function's chunk) and the
   **9 indirect dispatch tables**.

**2. THE LAST 16 CLEAN ROWS** — one small batch, same loop, if you want them while the design is fresh:
`python tools/port_survey_queue.py 37` prices them; then `--emit_batch --write --fns …` →
`--check-rows` → **full-length armed check** → gate → `port_prune_rows.py` → `port_reconcile_rows.py` →
re-gate. **Do not re-emit the partials expecting rows**: that was priced this session — 38 partial
functions held 255 emittable rows, 240 were appended and **184 pruned (77 %)**, net +56 for two gate runs,
because a partial's remaining pieces are the deep, cold ones of a function whose hot path is already
migrated. The next large batch has to come from item 1.

**3. THE 582 ONE-TARGET INDIRECT SITES** (measured, AP-DB §6): a one-target site is a `pc` row whose body
returns the observed target, checked against the oracle's `pc_end` on every call. The site list comes out of
`[NativeIndirect]`; skip `atn_Task_executeChildren`'s 70-target site. Underneath it is the same "N (pc, lr)
pairs" problem as item 1.

**4. Phase 1's link target** (still absent): link the 990 compiled units with `main` + SDK shims and reach a
native boot frame. `python tools/port_build.py --endian-scan`: 288 of 990 units pun guest memory 996 times
with zero explicit `be*` calls — that is the retrofit list.

## Traps (all measured)

* **A PIECE NEVER CROSSES A 16 KiB CHUNK BOUNDARY** (AP-DG §2). The chunk file ends with
  `ctx->pc = <next chunk base>; return;`, so the original's block ended there and the chassis dispatched the
  next chunk itself. `port_split_bl.py` cuts at boundaries and marks the piece that runs off one; its row is
  a plain 4-column `pc` row whose body **returns the boundary pc** and charges 0. If a piece's instruction
  stream looks truncated (a plan whose last instruction is a random `lwz`, then `verdict`), the plan was
  generated by an older `port_split_bl.py` — **delete `build/plan_*.txt`**, because `port_survey_queue.py`
  caches plans but `port_emit_batch.py` regenerates them.
* **THE FIFO IS NOT JOURNALABLE AND A ROW THAT WRITES IT CANNOT BE PROBED** (AP-DG §4b). `0xCC008000` is the
  GX write-gather pipe: the oracle's stores go through the external hook and **cannot be undone**, so the
  guest's command stream is corrupted and the run turns black (`[AuroraPublish] fed 500 frame(s), 0 draw(s)`
  and both gate references `847B7F79…`, luma 0). The emitter now refuses a store whose `lis`-built base is
  outside MEM1/MEM2/the locked scratchpad; the runtime authority is `[NativeCheck] … NON-RAM-STORE at <ea>`.
  **A gate run that produces 0 draws and black references is this, not the renderer.**
* **AN UNARMED CHECK REPORTS CLEAN** (AP-DG §5). `native_check.ps1` sets `TLS_NATIVE_CHECK=1` itself now and
  exits 2 when the log has no `[NativePiece]` summary. If you write your own check, prove the protocol ran
  before believing zero lines.
* **THE LOCKED L1 SCRATCHPAD IS JOURNALABLE; THE GX FIFO IS NOT** (AP-DE §2). `0xE0000000..0xE000FFFF` is
  backed by `g_locked_cache`, so a store there is rolled back and compared like RAM.
* **A RETURNING PIECE'S ROW IS `ret:<off>` AND THAT TOKEN IS THE WHOLE CHECK** (AP-DF). `<off>` is the frame
  slot the epilogue loads lr from (the last `lwz rX, off(r1)` feeding the `mtlr rX`), and the probe puts the
  ORACLE SENTINEL there. A 4-column form of the same row is a returning piece **the probe cannot verify** —
  `--check-rows` fails it. "Run one chassis block then stop" does NOT work; and a same-chunk return piece
  charges ZERO, not −1.
* **A HAND-WRITTEN BODY IS NOT THE EMITTER'S TO REWRITE** (AP-DG §6). `port_emit_batch.py` refuses a body
  without its own header stamp; `port_reconcile_rows.py` then drops any manifest row whose `c_function` has
  no definition. Run both after every re-emit — a row with no body is a link error waiting.
* **THE CHECK'S LENGTH MUST COVER THE BATCH'S BAND** (AP-DE §5). Handover is guest frame 1 680; at 300 frames
  a late batch has not dispatched at all. Use `-Frames 3520` (~5 min armed) unless the rows are known to run
  in the boot/strap band (frames 0-1 000).
* **THE BLOCK TOTAL HAS FOUR LEGITIMATE MOVERS**: an in-block callee with its own row (a *substitution*,
  AP-CX §2), a row whose in-block callee has NO row (its yields are charged, AP-DD §2), a **whole-function
  row** (its own loop yields, AP-DE §3), and a same-chunk **tail** (−1, AP-CP). A clean PIECE row charges
  zero — including returning and chunk-exit rows. `[NativeLedger]`'s total must equal `[NativeCharge]` to
  the digit at every accepted state.
* **A PRUNED ROW CAN COME BACK ON A RE-EMIT.** `--write` re-emits every emittable piece of a function,
  including pruned ones; keep the pruned list (`build/pruned_batch20.txt`, and this session's 71) and
  subtract it, or reconcile with the ledger.
* **THE REPLACEMENT GATE'S HASH TABLE WAS A FIXED 1 024 SLOTS AND HUNG THE RUNNER AT 1 027 LABELS** (AP-DB §2).
  Fixed: sized `next_pow2 ≥ 2 × labels`; allocation failure turns the gate off. If a run hangs before the
  first guest block, look at `tls_repl_gate_init` and the label count in
  `recomp/tls_repl_gate_table.inc` before bisecting rows.
* **A SINGLE-PRECISION RESULT WRITES BOTH HALVES OF THE PAIR** (AP-DB §3): `fpr[d] = ps1[d] = value`.
* **DO NOT RE-DERIVE A SEMANTIC THE CORE ALREADY IMPLEMENTS** (AP-DB §3): `psq_l/psq_st` must call
  `ppc_psq_load/ppc_psq_store`; the float ops `ppc_fadds…`; the compares `ppc_fcmp`.
* **THE `-is` IMMEDIATES ARE HIGH-HALF** (AP-DD §3): `ori/xori/andi.` put the immediate in bits 0..15,
  `oris/xoris/andis.` in bits 16..31.
* **AN ENTRY PIECE'S FRAME STORES ARE EXCLUDED FROM THE COMPARISON — and must still be written** (AP-CX §4);
  a **CONTINUATION** piece's frame is ABOVE `entry_sp` and IS compared, byte for byte (AP-CU §3).
* **A PIECE THAT LOOKS UNCONDITIONAL CAN RUN ONCE**, and a hot function's tail pieces often never run (AP-DB
  §4). Quote per-pc counts and prune with the ledger before quoting a batch size.
* **THE INDIRECT INSTRUMENT HAS ONE FALSE POSITIVE** (AP-DB §6): a callee's epilogue restores lr to its
  caller's continuation, so it fires the lr test — those are 42 % of the raw count.
* **A same-chunk `bl` is a GOTO, not a dispatch** — the body calls `tls_native_guest_call`, never a piece; and
  a callee that LEAVES the chunk cannot be absorbed (the emitter refuses it now).
* **A BYTE ACCESS MUST BE `mem_read8`/`mem_write8`.** `(u8)mem_read32(cpu, ea)` reads the MOST SIGNIFICANT
  byte of the big-endian word at `ea`.
* `rlwinm rD,rS,SH,0,31` is a **ROTATE** (`tls_rotl32`); partial-mask ranges are shifts/masks — read the MASK.
* **A piece is not a range of instructions.** `--plan` prints BRANCH … MERGE (run that path INLINE, duplicate
  the epilogue) and BRANCH … CROSS (not expressible today — that is item 1).
* **`bc` POLARITY**: BO=12 branches when the CR bit is **SET**, BO=4 when it is **CLEAR**.
* **THE PER-PC LISTS ARE 2 048 SLOTS** (`TLS_LEDGER_PCS`, `TLS_PIECE_PCS`) and the manifest is 1 179; raise
  them before the next ~850 rows, not after — a full list stops recording silently.
* **A ROW'S `args` MUST MATCH THE ABI**: a contiguous int/float prefix of `r3..`; a piece body takes `none`
  and reads `cpu->gpr[]`/`fpr[]` directly; `r13`/`r2` are the small-data bases.
* Sandbox: generated files under `recomp/` can become unwritable ("Access is denied") because they carry no
  integrity label; `Move-Item` to `build/` works where `Remove-Item` does not.
* A failure names its pc in `[NativeCheck]` (`MISMATCH`, `MISMATCH-MEM`, `MISMATCH-PC`, `MISMATCH-LR`,
  `NON-RAM-STORE`, `INLINE-LEFT-CHUNK`, `INLINE-RUNAWAY`) — bisect by removing rows.
* The gate's internal call population is NOT bit-deterministic, its references are. Compare per-row counts,
  never just the total.
* **Carried**: `--blocks 0` means UNLIMITED; a charged run measures behaviour, not speed; performance with
  charging off runs different content; the gate's handover must be 1 680; a second agent has been seen in this
  checkout — if `git status` shows files you did not edit, stop.

## Definition of done for the session

One of: **the multi-exit manifest form landed** (item 1 — the branch pieces, the 63 `blocked`, the 9 dispatch
tables), the one-target indirect sites migrated (item 3), or another new instruction/exit family carried end
to end — plus, for any batch: gate-accepted with `--check-rows` clean, one gate PASS under
`TLS_NATIVE_CHARGE=1;TLS_NATIVE_CHECK=1;TLS_NATIVE_SELFTEST=1`, zero `[NativeCheck]` of every kind,
`[NativeMem] … 0 differing byte(s)` **and 0 non-RAM calls**, the references unchanged (handover 1 680, popup
`A81F3E35…`, content `54CB46BD…`, save 1 348 992 / 29 344 B), a binary hash in `logs_ap/exe_batch<N>.sha256`,
`port_reconcile_rows.py` clean, and **every new row dispatched at least once** (quote the
`[NativePiece]`/`[NativeLedger]` per-pc lines). Leaves, tail calls, cross-chunk `bl` callers, whole-function
in-block calls, the in-block call inside a piece, the store-carrying in-block call, the **locked-scratchpad
store**, **the returning piece**, **the chunk-exit piece** and the charge accounting are all done.
