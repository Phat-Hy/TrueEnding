# TRACK B — NEXT SESSION (paste as the first message of the session)

> Previous brief: `git log --oneline -- docs/NEXT_SESSION_TRACK_B.md`. Read `DEEPSEEK_HARNESS_HANDOVER.md`
> §5c.46 **AP-DF** first, then **AP-DE**, **AP-DD**, **AP-DC**, **AP-DB** and **AP-CX**. **AP-DF** closes
> the continuation-piece probe gap: **the piece that RETURNS is checked, not assumed.** A `ret:<off>` row
> (the 4-column `pc` row plus the frame slot its epilogue loads lr from) makes the probe put the ORACLE
> SENTINEL in that slot, so the original's own `blr` leaves every chunk and the run stops at the piece's
> return — with `pc_end` set to the saved frame value, which is exactly what the body returns. 16 rows,
> 1 752 108 calls, `0 wrong pc`, and the family is no longer opt-in: every `--plan` now yields each split
> function's epilogue. **The charge lesson cost one gate run**: a same-chunk TAIL is credited one block
> (AP-CP), a same-chunk RETURN PIECE is **not** — it charges the piece protocol's zero, and the batch's
> block delta is **+56**, the 56 calls in 1.75 M whose oracle ran a block at all.
> **AP-DE** is the batch before it: **the locked L1 scratchpad (0xE0000000) is a JOURNALABLE region, not
> MMIO**, which revived **both** functions the HOLD list had kept out since AP-CL (`0x800B4390`, the
> paired-single walk, and `0x800B543C`) — their output is compared **byte for byte**. **AP-DD**: the
> in-block call inside a PIECE (4 728 calls absorbing 24 768 dispatches) and the `xoris` high-half bug.
> **AP-DC**: 90 rows and the hex-immediate lesson. **AP-DB**: the replacement gate's fixed 1 024-slot hash
> table (the vehicle could not hold a 700-row manifest at all) and the indirect class measured.
> **AP-CX** closed the charge-counter question (a *substitution*, to the digit).

You are **Track B** (native PC port) for *Project The Maybe(Not) Last Story*. Workspace
`G:\Program\Project The Maybe(Not) Last Story`, branch `track-b`. Track A (decompilation) reports from a
line this repo cannot see — see the "Track A" row of the state table and `docs/TRACK_A_AGENT.md` for the
split and the host lock.

The destination is a native x86-64 build from decompiled C, **not** a faster static-recompilation runner.
The runner is the vehicle; every migrated function is verified by the gate.

## Read in this order

1. `docs/NATIVE_PORT_PLAN.md` — the plan, the arithmetic, the phases.
2. `DEEPSEEK_HARNESS_HANDOVER.md` §5c.46 **AP-DF** — the `ret:<off>` form, the frame sentinel, the two
   shortcuts that failed, and the charge rule it cost a gate run to prove. Then **AP-DE** — §2 the
   locked-scratchpad region (why it was refused, why it is sound, the arithmetic that proves it is
   compared); §3 the two revived functions and the three-term block total; §5 the check's band. Then
   **AP-DD** (the in-block call inside a piece, the charge rule, the `xoris` bug), **AP-DC** (the
   hex-immediate lesson, the two refusal families), **AP-DB** (the gate-table defect, the emitter's
   semantics table and the pair rule, the indirect measurement), **AP-CX** (the charge is a
   substitution; per-row quotes only at a fixed row set).
3. **AP-CT** — the batch rule, the MERGE/CROSS split, the multi-exit refusal. **AP-CU** — the
   store-carrying in-block call and the continuation-frame rule. **AP-CS** §5 — the continuation-piece gap,
   which AP-DF closed; it is also the story of the still-held `fn_8071C420`. AP-CR — the in-block call and the
   corrected classification. AP-CQ — the continuation split. AP-CP — tail calls. AP-CO / AP-CL — the
   exact charge. AP-CK — the store journal. AP-CI / AP-CG — the vehicle and coverage.
4. `.agents/skills/recomp-debugging.md`.
5. `docs/TRACK_A_PILOT.md` — the body shape Track A writes, including the in-block call and the
   rotate/merge rules.

## State you inherit (verify, do not trust)

| item | value |
|---|---|
| runner | built from the committed sources, sha256 `51E8EF8A…` (`logs_ap/exe_batch21.sha256`, rebuild from the committed tree bit-identical); **904 manifest rows**, `--check-rows` clean at **904/904** |
| gate | **PASS attempt 1** with `TLS_NATIVE_CHARGE=1;TLS_NATIVE_CHECK=1;TLS_NATIVE_SELFTEST=1;TLS_NATIVE_LEDGER=1`: handover **1 680**, popup `A81F3E35…`, content `54CB46BD…`, luma 89.89 / 38.20, save **1 348 992 / 29 344 B**, **zero `[NativeCheck]`**, `[NativeMem] … 799 001 140 byte(s) compared, 0 differing byte(s)`, `[NativeCharge]` **43 303 344 blocks over 45 920 605 calls**, `[NativePiece]` **32 918 823 checked / 0 wrong pc / 0 wrong lr**, `[NativeLedger]` **904 pcs**, `[NativeInline]` 295 056 in-block calls absorbing 4 634 493 dispatches (`logs_ap/gate_batch20f.log.a1`; the 888-row state is `gate_batch20d` + `exe_batch20.sha256` = `5CF60FD6…`, the 861-row state `gate_batch20b` + `exe_batch20_861rows.sha256` = `626B4280…`, the pre-prune 911-row state `gate_batch20` + `exe_batch20_preprune.sha256` = `AEC1EF59…`) |
| charge | **43 303 344** = AP-DE's 43 303 288 **+ 56**, the 56 calls (of 1 752 108) where a returning piece's oracle ran a block at all. The rule, now measured three ways: **a row with an in-block callee charges the callee's yields (AP-DD §2); a clean PIECE row charges nothing — including a RETURNING piece whose target stays in its own chunk (AP-DF §4); a whole-function row charges its loop's yields (AP-DE §3).** A same-chunk **tail** is credited one block (AP-CP); a same-chunk **return piece** is NOT — trying `guard − 1` moved frame 2800 to `65517FCF…` and **failed the gate** (43 005 902 blocks). |
| natives | **904 rows, all accepted** — 888 inherited this session, **+16 returning pieces** (AP-DF) after the **110** of AP-DE (108 emitted from 19 functions across two passes, 61 of 169 pruned for never running; 2 hand-written revived). Held back: **4 pcs** (`0x80234C84`, `0x8009A018`, `0x801F0544`, `0x800A05FC`) plus `port/native/HELD_fn_8071C420.c.txt` — the last one is now expressible by AP-DF's shape and only needs its body re-emitted as a `ret:<off>` row |
| manifest | `port/native/manifest.tsv`: the store rule (**MEM1, MEM2 *or the locked L1 scratchpad*** — AP-DE §2), the sentinel-oracle rule, the pc/tail rule (5th column), **the RETURNING PIECE's `ret:<off>` 5th-column token (AP-DF)** — `<off>` is the frame slot the epilogue loads lr from, the last `lwz rX, off(r1)` feeding the `mtlr rX` — THE CONTINUATION SPLIT (6th column), THE IN-BLOCK CALL, THE CHARGE-SUBSTITUTION RULE |
| tooling | **`tools/port_emit_pieces.py`** — renders piece bodies straight from `--plan --asm`; its table covers `psq_l/psq_st/psq_lx/psq_stx` (via `ppc_psq_load_inline`/`ppc_psq_store_inline`), the whole float family (via `ppc_fadds`…/`ppc_fma`/`ppc_fcmp`/`ppc_fres`/`ppc_frsqrte`/`ppc_fctiw`/`ppc_frsp`), `lfd/stfd/sth/stwu/stwux/stmw/lmw/mflr/mtlr`, the integer ALU, the indexed loads/stores, the in-block call inside a piece, `rlwinm` SH≠0 as a rotate, and **now the piece that RETURNS** (`blr` → `return cpu->lr`, emitted BY DEFAULT as a `ret:<off>` row since AP-DF — see item 1 and the traps); it refuses the branch chains (`cmpwi`/`bc`/`b`/`mtctr`). **`tools/native_check.ps1` (new)** is the pre-gate check as a script (`-Tag`, `-Frames N`, prints every `[NativeCheck]` by kind and pc). **`tools/port_survey_queue.py [N]`** dry-runs the REAL emitter over the queue (`pieces / clean / emitted / refused / top refusal` per function) and prices any translator entry. **`tools/port_emit_batch.py --write --fns pc:sym:file,…`** writes bodies + manifest block and appends only rows the manifest lacks. **`tools/port_prune_rows.py <gate log>`** drops every row not in `[NativeLedger]`. **`tools/triage_untouched.py`** (skips a function when ANY row lies inside it) is the queue. **`tools/indirect_scan.py`** + **`tools/indirect_report.py`** are the indirect measurement. `tools/port_split_bl.py`: `--plan [--asm] [--rows]`, `--list N`, `--classify`, `--check-rows`. `TLS_NATIVE_LEDGER=1` (per-pc charge ledger, totals must equal `[NativeCharge]`), `TLS_NATIVE_INDIRECT=build/indirect_heads.txt` |
| held back | `port/decompiled/HOLD.txt` — 4 pcs; `port/native/HELD_fn_8071C420.c.txt` |
| core | `tools/DolRecomp/` is git-ignored; patches 0001 + 0002 + 0003 reproduce it byte for byte. **AP-DE and AP-DF did not touch it** — the locked-scratchpad region and the frame sentinel both live in `recomp/` |
| DLL | D3F7E31D… (G:/Program/aurora-spike/build2/libtls_aurora_live.dll), untouched |
| control band | session start frame 300 CPU **12.57 ms** / Gfx **19.27 ms** (`logs_ap/perf/base_next11.log`) — quote the pair and the run's own Gfx time, not a threshold |
| call wall | 400 game functions with a generated chunk in the 99 % slice, classified from the EMITTED code: 71 leaf, 169 split (8 tail-only + 161 real), 8 inline, 13 mixed, 62 blocked, 77 indirect. **132 migrated + 22 partial = 154 with at least one row of 190 expressible** (AP-DE §7); **105 untouched functions / 297 clean pieces** |
| the queue | `triage_untouched.py`: **105 untouched functions / 297 clean pieces**, and the top 16 of them emit **97 usable rows** now that returning pieces are checked (81 before AP-DF). Prune rates: 51 of 132 (39 %), 10 of 37 (27 %), 0 of 16 returning pieces (all dispatched). `fn_80478204` dispatched **3 of 8** and its returning piece 5 579 times; `fn_800748D8` and `fn_8009E1E4` dispatched **every** row |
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

**1. KEEP BATCHING — the returning piece is free now, so it is the cheapest increment per function.**
Every `--plan` yields each split function's epilogue (`ret:<off>`) and the probe checks it: over the top 16
untouched functions the emitter's total is **97 rows** (81 before AP-DF). The loop, in order: `python
tools/port_survey_queue.py 24` → `python tools/port_emit_batch.py --write --fns pc:sym:file,…` → `python
tools/port_split_bl.py --check-rows` → **a FULL-LENGTH check** (`pwsh -NoProfile -File
tools/native_check.ps1 -Tag <tag> -Frames 3520 -ExtraEnv "TLS_NATIVE_CHARGE=1;TLS_NATIVE_CHECK=1;TLS_NATIVE_LEDGER=1"`,
≈5 min) → one gate run → `python tools/port_prune_rows.py <gate log>` → re-gate for the accepted state.
Two gate-class runs per batch; expect 25-40 % of emitted rows pruned. **The check's length must cover the
batch's band** (see traps), and **a pruned row comes back on a re-emit** (keep `build/pruned_batch20.txt`
and subtract it). `fn_8008E818` (8 clean pieces, 47.9 instructions/row), `fn_8039AB10` (7 of 11),
`fn_8005E838` (7 of 13), `fn_800A8CB8` (7 of 8), `fn_80231508` (6 of 9), `mission_updateObjectiveTarget`
(6 of 7) are the top of `triage_untouched.py`'s queue (105 functions left, 297 clean pieces).

**2. THE MULTI-EXIT MANIFEST FORM** — the only big design job left, and still three backlog items in one:
the emitter's remaining branch pieces (271), the 62 `blocked` functions (a piece keyed INSIDE an in-chunk
callee that leaves the chunk) and the 9 indirect dispatch tables. One row must say "this piece exits to one
of N (pc, lr) pairs, chosen by data"; the probe must accept any of them from the oracle's `pc_end`; and
`--check-rows` must audit it. Read AP-CT §4 and AP-CS §5 first — the same shape. Note that AP-DF's trick
generalises: the probe already accepts a DATA-DEPENDENT stop when it can be told where to put the sentinel.

**3. THE 582 ONE-TARGET INDIRECT SITES** (measured, AP-DB §6): a one-target site is a `pc` row whose body
returns the observed target, checked against the oracle's `pc_end` on every call. The site list comes out of
`[NativeIndirect]`; skip `atn_Task_executeChildren`'s 70-target site. Underneath it is the same "N (pc, lr)
pairs" problem as item 2.

**4. `fn_8071C420`, now expressible** (held since AP-CS §5): its last piece needs exactly AP-DF's shape —
re-emit its body with a 4-column `ret:<off>` row and gate it. One function, one run.

**5. Phase 1's link target** (still absent): link the 990 compiled units with `main` + SDK shims and reach a
native boot frame. `python tools/port_build.py --endian-scan`: 288 of 990 units pun guest memory 996 times
with zero explicit `be*` calls — that is the retrofit list.

## Traps (all measured)

* **THE LOCKED L1 SCRATCHPAD IS JOURNALABLE; THE GX FIFO IS NOT** (AP-DE §2). `0xE0000000..0xE000FFFF` is
  backed by `g_locked_cache`, so a store there is rolled back and compared like RAM, and a row that stages
  display lists into it is now acceptable. Anything else outside MEM1/MEM2 still reports `NON-RAM-STORE` and
  is still refused. Before claiming a row was refused for write-scope, read WHICH address:
  `[NativeCheck] … NON-RAM-STORE at <ea>`.
* **A RETURNING PIECE'S ROW IS `ret:<off>` AND THAT TOKEN IS THE WHOLE CHECK** (AP-DF). `<off>` is the
  frame slot the epilogue loads lr from (the last `lwz rX, off(r1)` feeding the `mtlr rX`), and the probe
  puts the ORACLE SENTINEL there so the original's `blr` leaves every chunk and the run stops at the piece's
  own return; `pc_end` is then the SAVED frame value, which is what the body returns. A 4-column form of the
  same row is a returning piece **the probe cannot verify** — `--check-rows` fails it. Two rules that came
  out of getting this wrong: **"run one chassis block then stop" does NOT work** (the chunk continues at an
  in-chunk return target INSIDE one `tls_oracle_call_original` call, so the caller's continuation ran in the
  same call and its stores were journaled as the piece's); and **a same-chunk return piece charges ZERO,
  not −1** (the −1 tail credit moved frame 2800 and failed the gate).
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
  `recomp/tls_repl_gate_table.inc`'s header (904 rows = 1 259 labels) before bisecting rows.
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
* **THE PER-PC LISTS ARE 2 048 SLOTS** (`TLS_LEDGER_PCS`, `TLS_PIECE_PCS`) and the manifest is 904; raise them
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
dispatched at least once** (quote the `[NativePiece]`/`[NativeLedger]` per-pc lines). Plus **one** of: the
**multi-exit manifest form** (item 2 — the 271 branch pieces, the 62 `blocked`, the 9 dispatch tables), the
one-target indirect sites migrated (item 3), a held body revived (`fn_8071C420`, item 4), or another new
instruction/exit family carried end to end. Leaves, tail calls, cross-chunk `bl` callers, whole-function
in-block calls, the in-block call inside a piece, the store-carrying in-block call, the **locked-scratchpad
store**, **the returning piece** and the charge accounting are all done.
