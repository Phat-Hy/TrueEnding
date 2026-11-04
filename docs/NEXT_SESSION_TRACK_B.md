# TRACK B — NEXT SESSION (paste as the first message of the session)

> Previous brief: `git log --oneline -- docs/NEXT_SESSION_TRACK_B.md`. Read `DEEPSEEK_HARNESS_HANDOVER.md`
> §5c.46 **AP-DE** first, then **AP-DD**, **AP-DC**, **AP-DB** and **AP-CX**. **AP-DE** is the last batch:
> **the locked L1 scratchpad (0xE0000000) is a JOURNALABLE region, not MMIO**, which revived **both**
> functions the HOLD list had kept out since AP-CL (`0x800B4390`, the paired-single walk, and
> `0x800B543C`) — their output is now compared **byte for byte** (885 224 points, +10 622 688 compared
> bytes, 0 differing). It also **measured the continuation-piece probe gap** by emitting the piece that
> RETURNS (every split function's epilogue, a 4-column row the table had never rendered): 16 rows,
> `[NativeCheck] 804783B8 MISMATCH-PC native=804781E8 oracle=80473FF0 … guard=1`, **303 523 wrong pc**,
> and the rows were removed — that gap is now the cheapest large win in the queue. And it found that the
> **300-frame check's band is part of its contract**: at 300 frames it was clean and worthless because
> 0 of the batch's 133 rows had dispatched (handover is 1 680).
> **AP-DD** is the batch before it: the in-block call inside a PIECE (4 728 calls absorbing 24 768
> dispatches), its +26 720 block delta, and the `xoris` high-half-immediate bug. **AP-DC**: 90 rows,
> the emitter's refusals down to branch pieces + returning pieces. **AP-DB**: the replacement gate's
> fixed 1 024-slot hash table (the vehicle could not hold a 700-row manifest at all) and the indirect
> class measured. **AP-CX** closed the charge-counter question (a *substitution*, to the digit).

You are **Track B** (native PC port) for *Project The Maybe(Not) Last Story*. Workspace
`G:\Program\Project The Maybe(Not) Last Story`, branch `track-b`. Track A (decompilation) reports from a
line this repo cannot see — see the "Track A" row of the state table and `docs/TRACK_A_AGENT.md` for the
split and the host lock.

The destination is a native x86-64 build from decompiled C, **not** a faster static-recompilation runner.
The runner is the vehicle; every migrated function is verified by the gate.

## Read in this order

1. `docs/NATIVE_PORT_PLAN.md` — the plan, the arithmetic, the phases.
2. `DEEPSEEK_HARNESS_HANDOVER.md` §5c.46 **AP-DE** — §2 the locked-scratchpad region (why it was refused,
   why it is sound, the arithmetic that proves it is compared); §3 the two revived functions and the
   three-term block total; §4 **the returning piece and the probe gap** (the datum the fix needs);
   §5 the check's band. Then **AP-DD** (the in-block call inside a piece, the charge rule, the `xoris`
   bug), **AP-DC** (the hex-immediate lesson, the two refusal families), **AP-DB** (the gate-table
   defect, the emitter's semantics table and the pair rule, the indirect measurement), **AP-CX** (the
   charge is a substitution; per-row quotes only at a fixed row set).
3. **AP-CT** — the batch rule, the MERGE/CROSS split, the multi-exit refusal. **AP-CU** — the
   store-carrying in-block call and the continuation-frame rule. **AP-CS** §5 — the continuation-piece
   gap (the same gap AP-DE measured, and the held `fn_8071C420`). AP-CR — the in-block call and the
   corrected classification. AP-CQ — the continuation split. AP-CP — tail calls. AP-CO / AP-CL — the
   exact charge. AP-CK — the store journal. AP-CI / AP-CG — the vehicle and coverage.
4. `.agents/skills/recomp-debugging.md`.
5. `docs/TRACK_A_PILOT.md` — the body shape Track A writes, including the in-block call and the
   rotate/merge rules.

## State you inherit (verify, do not trust)

| item | value |
|---|---|
| runner | built from the committed sources, sha256 `5CF60FD6…` (`logs_ap/exe_batch20.sha256`, rebuild from the committed tree bit-identical); **888 manifest rows**, `--check-rows` clean at **888/888** |
| gate | **PASS attempt 1** with `TLS_NATIVE_CHARGE=1;TLS_NATIVE_CHECK=1;TLS_NATIVE_SELFTEST=1;TLS_NATIVE_LEDGER=1`: handover **1 680**, popup `A81F3E35…`, content `54CB46BD…`, luma 89.89 / 38.20, save **1 348 992 / 29 344 B**, **zero `[NativeCheck]`**, `[NativeMem] … 798 759 412 byte(s) compared, 0 differing byte(s)`, `[NativeCharge]` **43 303 288 blocks over 44 186 761 calls**, `[NativePiece]` **31 184 979 checked / 0 wrong pc / 0 wrong lr**, `[NativeLedger]` **888 pcs**, `[NativeInline]` 295 056 in-block calls absorbing 4 634 493 dispatches (`logs_ap/gate_batch20d.log.a1`; the 861-row accepted state is `gate_batch20b` + `exe_batch20_861rows.sha256` = `626B4280…`, the pre-prune 911-row state is `gate_batch20` + `exe_batch20_preprune.sha256` = `AEC1EF59…`, same counters to the digit, which is the proof the pruned rows contributed nothing) |
| charge | **43 303 288** = AP-DD's 41 720 224 **+ 750 198** (`0x800B4390`, 159 164 calls) **+ 832 866** (`0x800B543C`, 50 950 calls) — the two whole-function rows' OWN guards. The 108 emitted piece rows charge **ZERO**: the block line is digit-identical between the 861-row and 888-row states. **A row with an in-block callee charges the callee's yields (AP-DD §2); a clean piece row charges nothing; a whole-function row charges its loop's yields (AP-DE §3).** |
| natives | **888 rows, all accepted** — 778 inherited, **110 added this session** (108 emitted from 19 functions across two passes, 61 of 169 pruned for never running; 2 hand-written revived). Held back: **4 pcs** (`0x80234C84`, `0x8009A018`, `0x801F0544`, `0x800A05FC`) plus `port/native/HELD_fn_8071C420.c.txt` (AP-CS §5 — the same gap AP-DE measured) |
| manifest | `port/native/manifest.tsv`: the store rule (**MEM1, MEM2 *or the locked L1 scratchpad*** — AP-DE §2), the sentinel-oracle rule, the pc/tail rule (5th column), THE CONTINUATION SPLIT (6th column), THE IN-BLOCK CALL (a same-chunk `bl` is not a piece), THE CHARGE-SUBSTITUTION RULE (AP-CX §2), and a **returning-piece** note: the emitter's `--returning-pieces` output is NOT manifest-able until the probe can stop at the frame-restored lr |
| tooling | **`tools/port_emit_pieces.py`** — renders piece bodies straight from `--plan --asm`; its table covers `psq_l/psq_st/psq_lx/psq_stx` (via `ppc_psq_load_inline`/`ppc_psq_store_inline`), the whole float family (via `ppc_fadds`…/`ppc_fma`/`ppc_fcmp`/`ppc_fres`/`ppc_frsqrte`/`ppc_fctiw`/`ppc_frsp`), `lfd/stfd/sth/stwu/stwux/stmw/lmw/mflr/mtlr`, the integer ALU, the indexed loads/stores, the in-block call inside a piece, `rlwinm` SH≠0 as a rotate, and **now the piece that RETURNS** (`blr` → `return cpu->lr`, gated behind `--returning-pieces` — see item 1 and the traps); it refuses the branch chains (`cmpwi`/`bc`/`b`/`mtctr`). **`tools/native_check.ps1` (new)** is the pre-gate check as a script (`-Tag`, `-Frames N`, prints every `[NativeCheck]` by kind and pc). **`tools/port_survey_queue.py [N]`** dry-runs the REAL emitter over the queue (`pieces / clean / emitted / refused / top refusal` per function) and prices any translator entry. **`tools/port_emit_batch.py --write --fns pc:sym:file,…`** writes bodies + manifest block and appends only rows the manifest lacks. **`tools/port_prune_rows.py <gate log>`** drops every row not in `[NativeLedger]`. **`tools/triage_untouched.py`** (skips a function when ANY row lies inside it) is the queue. **`tools/indirect_scan.py`** + **`tools/indirect_report.py`** are the indirect measurement. `tools/port_split_bl.py`: `--plan [--asm] [--rows]`, `--list N`, `--classify`, `--check-rows`. `TLS_NATIVE_LEDGER=1` (per-pc charge ledger, totals must equal `[NativeCharge]`), `TLS_NATIVE_INDIRECT=build/indirect_heads.txt` |
| held back | `port/decompiled/HOLD.txt` — 4 pcs; `port/native/HELD_fn_8071C420.c.txt` |
| core | `tools/DolRecomp/` is git-ignored; patches 0001 + 0002 + 0003 reproduce it byte for byte. **AP-DE did not touch it** — the locked-scratchpad region needed no core change |
| DLL | D3F7E31D… (G:/Program/aurora-spike/build2/libtls_aurora_live.dll), untouched |
| control band | session start frame 300 CPU **12.57 ms** / Gfx **19.27 ms** (`logs_ap/perf/base_next11.log`) — quote the pair and the run's own Gfx time, not a threshold |
| call wall | 400 game functions with a generated chunk in the 99 % slice, classified from the EMITTED code: 71 leaf, 169 split (8 tail-only + 161 real), 8 inline, 13 mixed, 62 blocked, 77 indirect. **132 migrated + 22 partial = 154 with at least one row of 190 expressible** (AP-DE §7); **110 untouched functions / 297 clean pieces** |
| the queue | `triage_untouched.py`: **110 untouched functions / 297 clean pieces** — and the usable rate has fallen: the top 16 functions emit **97 rows of which 81 are usable**, because 16 are returning pieces. Prune rates: 51 of 132 (39 %) in the first pass, 10 of 37 (27 %) in the second. `fn_80478204` dispatched **3 of 8** and lost its entry; `fn_800748D8` and `fn_8009E1E4` dispatched **every** row |
| indirect (measured) | **7 267 970** lr-test firings on the gate's 3 520 frames, of which **3 066 615 (42 %) are callee RETURNS** (`target == continuation` — filter them, `tools/indirect_report.py` does) → **4 201 355 true indirect calls over 707 sites**, 1 413 (site,target) pairs. **582 sites (82 %) took exactly ONE target**; 92 took 2-4, 24 took 5-16, **9 took >16** (the `atn_Task_executeChildren` shape, 70 targets). Only **60 pairs / 1 013 045 calls (24 %)** hit a target that already has a row; 1 350 pairs / 3 186 379 calls have none |
| executed code | 3 664 functions / 1.98 MB; the top 47 are 80 % of dispatches (logs_ap/coverage.tsv) |
| Track A | hands over files (no pushes, no writes into the live worktree) from its own line: G:\Program\TrueEnding-TrackA\build\port_batch{,2}\; treat the hash as provenance only — the bodies absorb because they compile here and the gate accepts them |

## Do first — one control run

```powershell
pwsh -NoProfile -File logs_ap\perf\cadence_run.ps1 -Tag base_next12 -Frames 900
```

Expect frame 300 CPU in the low-teens ms with the run's own Gfx time beside it (this session measured
12.57 / 19.27; the host has been busy for several sessions, so read the pair). Take `logs_ap/HOST.lock`
before any run (`track-b-<what> <utc>`) and delete it after; one `tls_runner` at a time. A 900-frame run
reports `mode=STALL` spuriously, cannot reach handover 1 680, and does not reach the band where most rows
run — use the gate for evidence. If a run looks pathological, check for a second runner first, and if it
hangs before the first guest block read the trap about the replacement gate.

## Next work, in order

**1. THE CONTINUATION-PIECE PROBE GAP — the cheapest large win, and it is now measured, not guessed.**
A split function's LAST piece ends in `blr`, so it is a 4-column `pc` row whose body returns the CALLER's
lr read from the frame. The probe cannot stop the oracle there: the piece is dispatched with
`cpu->lr = <its own pc>`, so the "stop at the dispatch lr" test never fires, and when the caller is in the
same 16 KiB chunk the oracle chains into it inside one block — `pc_end` becomes the caller's continuation,
`guard` charges a dispatch the original never spent, and the chained block's STORES are journaled as if
the piece had made them (measured: `0x804783B8`, 303 523 wrong pc over 16 rows, 8 + 8 printed lines). The
fix is bounded and the datum is already in the plan:

* `--plan` prints the epilogue as `lwz rX, off(r1)` immediately followed by `mtlr rX` — that slot holds the
  return pc. Carry `off` (a 7th manifest column, or a per-row "returns the caller's lr" flag plus the
  offset) into the generated case.
* `tls_native_probe_piece()` gains a mode: save `[r1+off]`, write `TLS_ORACLE_LR` there (**journaled**, so
  the rollback puts it back), run the original — its `blr` now leaves every chunk and the run stops after
  the piece's own block with `guard = 0`. `tls_native_verify_piece()` then compares the body's returned pc
  against the SAVED original frame value, not against `pc_end`.
* `--check-rows` must audit the pair (a 4-column row carrying the flag must have the `lwz`/`mtlr` shape).
* Payoff: `python tools/port_emit_pieces.py <plan> <out> <name> --returning-pieces` already emits **16 rows
  across 19 functions**, ~1 hot row per split function over the remaining 110, and it revives `fn_8071C420`
  (held since AP-CS §5).
* Until it lands: **do not add a returning-piece row.** They cannot be checked, and 16 of them failed the
  first full-length check the day they were emitted.

**2. KEEP BATCHING** — ~2-8 usable rows per untouched function now. The loop, in order: `python
tools/port_survey_queue.py 24` → `python tools/port_emit_batch.py --write --fns pc:sym:file,…` → `python
tools/port_split_bl.py --check-rows` → **a FULL-LENGTH check** (`pwsh -NoProfile -File
tools/native_check.ps1 -Tag <tag> -Frames 3520 -ExtraEnv "TLS_NATIVE_CHARGE=1;TLS_NATIVE_CHECK=1;TLS_NATIVE_LEDGER=1"`,
≈5 min) → one gate run → `python tools/port_prune_rows.py <gate log>` → re-gate for the accepted state.
Two gate-class runs per batch; expect 25-40 % of emitted rows pruned. **The check's length must cover the
batch's band** (see traps). `fn_800A73A4` 11 emitted, `fn_80478204` 8, `fn_80475F20` 8, `fn_80474678` 8,
`fn_800ACCB8` 7 are the picks whose rows were pruned unseen this session — they will dispatch again only on
content that runs them.

**3. THE MULTI-EXIT MANIFEST FORM** — the only big design job left, and still three backlog items in one:
the emitter's remaining branch pieces (271), the 62 `blocked` functions (a piece keyed INSIDE an in-chunk
callee that leaves the chunk) and the 9 indirect dispatch tables. One row must say "this piece exits to one
of N (pc, lr) pairs, chosen by data"; the probe must accept any of them from the oracle's `pc_end`; and
`--check-rows` must audit it. Read AP-CT §4 and AP-CS §5 first — the same shape.

**4. THE 582 ONE-TARGET INDIRECT SITES** (measured, AP-DB §6): a one-target site is a `pc` row whose body
returns the observed target, checked against the oracle's `pc_end` on every call. The site list comes out of
`[NativeIndirect]`; skip `atn_Task_executeChildren`'s 70-target site. Underneath it is the same "N (pc, lr)
pairs" problem as item 3.

**5. Phase 1's link target** (still absent): link the 990 compiled units with `main` + SDK shims and reach a
native boot frame. `python tools/port_build.py --endian-scan`: 288 of 990 units pun guest memory 996 times
with zero explicit `be*` calls — that is the retrofit list.

## Traps (all measured)

* **THE LOCKED L1 SCRATCHPAD IS JOURNALABLE; THE GX FIFO IS NOT** (AP-DE §2). `0xE0000000..0xE000FFFF` is
  backed by `g_locked_cache`, so a store there is rolled back and compared like RAM, and a row that stages
  display lists into it is now acceptable. Anything else outside MEM1/MEM2 still reports `NON-RAM-STORE` and
  is still refused. Before claiming a row was refused for write-scope, read WHICH address:
  `[NativeCheck] … NON-RAM-STORE at <ea>`.
* **A RETURNING PIECE'S ROW IS UNPROVEN TODAY** (AP-DE §4): 16 emitted, 303 523 wrong pc, all removed. The
  emitter refuses them by default; `--returning-pieces` is the opt-in that produces rows the probe cannot
  check. Do not add one until item 1 lands.
* **THE 300-FRAME CHECK'S LENGTH MUST COVER THE BATCH'S BAND** (AP-DE §5). Handover is guest frame 1 680; at
  300 frames this batch's rows had not dispatched at all, and the check was clean and worthless. Use
  `-Frames 3520` unless you know the rows run early (the boot/strap band is frames 0-1 000).
* **THE BLOCK TOTAL HAS THREE LEGITIMATE MOVERS**: an in-block callee with its own row (a *substitution*,
  AP-CX §2), a row whose in-block callee has NO row (its yields are charged, AP-DD §2), and a **whole-function
  row**, which charges its own loop yields (AP-DE §3: +750 198 and +832 866). A clean PIECE row charges zero.
  `[NativeLedger]`'s per-pc totals must equal `[NativeCharge]` to the digit at every accepted state.
* **A PRUNED ROW CAN COME BACK ON A RE-EMIT.** `tools/port_emit_batch.py --write` re-emits every emittable
  piece of a function, including pieces whose rows were pruned, so `appended N rows` can exceed the batch you
  meant. AP-DE had to delete 51 such re-adds by name: keep the pruned list (`build/pruned_batch20.txt`) and
  subtract it.
* **THE REPLACEMENT GATE'S HASH TABLE WAS A FIXED 1 024 SLOTS AND HUNG THE RUNNER AT 1 027 LABELS** (AP-DB §2).
  Fixed: sized `next_pow2 ≥ 2 × labels`; allocation failure turns the gate off. If a run hangs before the
  first guest block — no output past the controller banner, 100 % CPU, `--frames 1` also hangs,
  `TLS_NATIVE_TRACE` prints no native call — look at `tls_repl_gate_init` and the label count in
  `recomp/tls_repl_gate_table.inc`'s header (888 rows = 1 143 labels) before bisecting rows.
* **A SINGLE-PRECISION RESULT WRITES BOTH HALVES OF THE PAIR** (AP-DB §3): `fpr[d] = ps1[d] = value`. The
  `ppc_fadds` family does it; `ppc_fma`, `fres` and the ps_* ops do not — the body must. A later `psq_st`
  (W=0 stores both halves) is what catches the omission.
* **DO NOT RE-DERIVE A SEMANTIC THE CORE ALREADY IMPLEMENTS** (AP-DB §3): `psq_l/psq_st` must call
  `ppc_psq_load/ppc_psq_store` (denormal flush included); the float ops must call `ppc_fadds…` and the compares
  `ppc_fcmp`. That rule is what let AP-DE delete the 150-line duplicate in `0x800B4390`'s body and made its
  locked-scratchpad output match to the byte on the first run.
* **THE `-is` IMMEDIATES ARE HIGH-HALF** (AP-DD §3): `ori/xori/andi.` put the immediate in bits 0..15,
  `oris/xoris/andis.` in bits 16..31. A wrong half is invisible to every static instrument and appears only as
  a store mismatch.
* **AN ENTRY PIECE'S FRAME STORES ARE EXCLUDED FROM THE COMPARISON — and must still be written** (AP-CX §4);
  a **CONTINUATION** piece's frame is ABOVE `entry_sp` and IS compared, byte for byte (AP-CU §3).
* **A PIECE THAT LOOKS UNCONDITIONAL CAN RUN ONCE**, and a hot function's tail pieces often never run (AP-DB
  §4). Quote per-pc counts and prune with the ledger before quoting a batch size.
* **THE INDIRECT INSTRUMENT HAS ONE FALSE POSITIVE** (AP-DB §6): a callee's epilogue restores lr to its
  caller's continuation, so it fires the lr test — those pairs have `target == continuation` and are 42 % of
  the raw count. `indirect_report.py` filters them and prints the raw number too.
* **A same-chunk `bl` is a GOTO, not a dispatch** — the body calls `tls_native_guest_call`, never a piece.
* **A BYTE ACCESS MUST BE `mem_read8`/`mem_write8`.** `(u8)mem_read32(cpu, ea)` reads the MOST SIGNIFICANT byte
  of the big-endian word at `ea`.
* `rlwinm rD,rS,SH,0,31` is a **ROTATE** (`tls_rotl32`); partial-mask ranges are shifts/masks — read the MASK.
* **A piece is not a range of instructions.** `--plan` prints BRANCH … MERGE (run that path INLINE, duplicate
  the epilogue) and BRANCH … CROSS (not expressible — skip it; the original chunk runs it).
* **`bc` POLARITY**: BO=12 branches when the CR bit is **SET**, BO=4 when it is **CLEAR**. In AP-DE's
  `0x800B543C`, `cmpwi r7,32 / li r9,32 / bc 4,0` means `hi = min(r7, 0x20)`; backwards inverts the loop bound.
* **THE PER-PC LISTS ARE 2 048 SLOTS** (`TLS_LEDGER_PCS`, `TLS_PIECE_PCS`) and the manifest is 888; raise them
  before the next ~1 000 rows, not after — a full list stops recording silently.
* **A ROW'S `args` MUST MATCH THE ABI**: a contiguous int/float prefix of `r3..`; a piece body takes `none` and
  reads `cpu->gpr[]`/`fpr[]` directly; `r13`/`r2` are the small-data bases.
* Sandbox: generated files under `recomp/` can become unwritable ("Access is denied") because they carry no
  integrity label; `Move-Item` to `build/` works where `Remove-Item` does not.
* A failure names its pc in `[NativeCheck]` (`MISMATCH`, `MISMATCH-MEM`, `MISMATCH-PC`, `MISMATCH-LR`,
  `NON-RAM-STORE`, `INLINE-LEFT-CHUNK`, `INLINE-RUNAWAY`) — bisect by commenting rows out.
* The gate's internal call population is NOT bit-deterministic, its references are. Compare per-row counts,
  never just the total.
* **Carried**: `--blocks 0` means UNLIMITED; a charged run measures behaviour, not speed; performance with
  charging off runs different content; `[FrameSplit]` figures are per frame; cave totals are not comparable
  across sessions; the gate's handover must be 1 680; a second agent has been seen in this checkout — if
  `git status` shows files you did not edit, stop.

## Definition of done for the session

One batch of **≥ 25 rows** from the remaining expressible functions, gate-accepted with `--check-rows` clean,
one gate PASS under `TLS_NATIVE_CHARGE=1;TLS_NATIVE_CHECK=1`, zero `[NativeCheck]` of every kind,
`[NativeMem]` … **0 differing byte(s)**, the references unchanged (handover 1 680, popup `A81F3E35…`, content
`54CB46BD…`, save 1 348 992 / 29 344 B), a binary hash in `logs_ap/exe_batch<N>.sha256`, and **every new row
dispatched at least once** (quote the `[NativePiece]`/`[NativeLedger]` per-pc lines). Plus **one** of: **the
continuation-piece probe gap closed** (item 1 — it also revives `fn_8071C420`), a blocked function broken open
(the multi-exit form, item 3), the one-target indirect sites migrated (item 4), or another held body revived.
Leaves, tail calls, cross-chunk `bl` callers, whole-function in-block calls, the in-block call inside a
piece, the store-carrying in-block call, the **locked-scratchpad store** and the charge accounting are all
done; **the returning piece is emitted but not yet checkable**.
