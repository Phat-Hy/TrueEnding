# TRACK B — NEXT SESSION (paste as the first message of the session)

> Previous brief: `git log --oneline -- docs/NEXT_SESSION_TRACK_B.md`. Read `DEEPSEEK_HARNESS_HANDOVER.md`
> §5c.46 **AP-DB**, **AP-DA** and **AP-CX** before anything else. AP-DB is this session: **75 rows from four
> untouched functions accepted (646 total)**, the emitter's semantics table extended to the whole
> float/paired-single/ALU/prologue families, **the indirect class measured**, and — the finding that
> matters most — **the vehicle itself could not hold a 700-row manifest**: the replacement gate's
> fixed **1 024-slot** hash table spun forever at the first dispatch once the switch reached **1 027
> case labels** (672 rows). That is fixed; there is no row-count ceiling in that path any more.
> AP-DA is the batch before it (198 emitted rows, and the "does it run" rule: 46 of 244 never
> dispatched). AP-CX **closed the charge-counter question** (the 1 038 059 blocks are a
> **substitution** between `cmpr_encodeTexture`'s row and its in-block callee's, reproduced to the
> digit by a per-pc ledger; per-row charge quotes are valid with the row set fixed).
You are **Track B** (native PC port) for *Project The Maybe(Not) Last Story*. Workspace
`G:\Program\Project The Maybe(Not) Last Story`, branch `track-b`. Track A (decompilation) reports from a
line this repo cannot see — see the "Track A" row of the state table and `docs/TRACK_A_AGENT.md` for the
split and the host lock.

The destination is a native x86-64 build from decompiled C, **not** a faster static-recompilation runtime.
The runner is the vehicle; every migrated function is verified by the gate.

## Read in this order

1. `docs/NATIVE_PORT_PLAN.md` — the plan, the arithmetic, the phases.
2. `DEEPSEEK_HARNESS_HANDOVER.md` §5c.46 **AP-DB** — the gate-table defect (§2), the emitter's semantics
   table and **the pair rule** (§3), the batch technique (§4), and **the indirect measurement** (§6:
   82 % of the observed indirect sites took exactly ONE target on the gate's content). Then **AP-DA**
   (the "does it run" rule), **AP-CZ** (the plan-driven emitter, the per-vertex loop body at 238 272
   calls), **AP-CX** (the charge resolution, the *substitution* rule), **AP-CW** (`stfs` stores the
   single; a callee-saved `f31` spill must be written when a REFUSED piece is the reader), **AP-CV**
   (the piece you skip is safe).
3. **AP-CT** — the batch rule (rows per instruction), the MERGE/CROSS split, the multi-exit refusal.
   **AP-CU** — the store-carrying in-block call and the continuation-frame rule. **AP-CS** — the ROTATE,
   the MERGE, the piece probe. AP-CR — the in-block call and the corrected classification. AP-CQ — the
   continuation split. AP-CP — tail calls. AP-CO / AP-CL — the exact charge. AP-CK — the store journal.
   AP-CI / AP-CG — the vehicle and coverage.
4. `.agents/skills/recomp-debugging.md`.
5. `docs/TRACK_A_PILOT.md` — the body shape Track A writes, including the in-block call and the
   rotate/merge rules.

## State you inherit (verify, do not trust)

| item | value |
|---|---|
| runner | built from the committed sources, `sha256 AFA1F3B5…` (`logs_ap/exe_batch17.sha256`, rebuild bit-identical); **646 manifest rows**, `--check-rows` clean at **646/646** |
| gate | **PASS attempt 1** with `TLS_NATIVE_CHARGE=1;TLS_NATIVE_CHECK=1;TLS_NATIVE_SELFTEST=1;TLS_NATIVE_LEDGER=1`: handover **1 680**, popup `A81F3E35…`, content `54CB46BD…`, luma 89.89 / 38.20, save **1 348 992 / 29 344 B**, **zero `[NativeCheck]`**, `[NativeMem] … 580 680 972 byte(s) compared, 0 differing byte(s)`, `[NativeCharge] 41 693 504` blocks over `36 527 685` calls, `[NativePiece] 23 736 017` checked / 0 wrong pc / 0 wrong lr, `[NativeInline] 290 328` in-block calls absorbing `4 609 725` dispatches (`logs_ap/gate_batch17c.log.a1`; the 700-row run `gate_batch17b.log.a1` is the same run **before** the 54 never-dispatched rows were pruned and its counters are digit-identical, which is the proof they contributed nothing) |
| natives | 646 rows, all accepted — 571 inherited + **75 this session** from four untouched functions, every body EMITTED: `fn_8022DD1C` **12 of 43** emitted (6 rows at 234 597 calls — the frame-restore tail), `fn_80073194` **16 of 32**, `fn_8009CC28` **26 of 28**, `fn_80200ED0` **21 of 21** (the coldest row 406 calls). 49 of the 124 emitted rows never dispatched and are out (bodies kept). The **5 inherited never-dispatched rows are gone** (two independent full runs agree) |
| manifest | `port/native/manifest.tsv`: the store rule, the sentinel-oracle rule, the pc/tail rule (5th column), THE CONTINUATION SPLIT (6th column), THE IN-BLOCK CALL (a same-chunk bl is not a piece), THE CHARGE-SUBSTITUTION RULE (AP-CX §2), and the HELD note for fn_8071C420 (migrates, gate passes, cannot be CHECKED — AP-CS §5) |
| tooling | **`tools/port_emit_pieces.py`** — renders piece bodies straight from `--plan --asm`; its table now covers `psq_l/psq_st/psq_lx/psq_stx` (via `ppc_psq_load_inline`/`ppc_psq_store_inline`), the whole float family (via `ppc_fadds`…/`ppc_fma`/`ppc_fcmp`/`ppc_fres`/`ppc_frsqrte`/`ppc_fctiw`/`ppc_frsp`), `lfd/stfd/sth/stwu/stwux/stmw/lmw/mflr/mtlr`, the integer ALU and the indexed loads/stores; **refuses only the branch chains** (`cmpwi`/`bc`/`b`/`mtctr`). **`tools/port_survey_queue.py`** (new) dry-runs the REAL emitter over the queue and prints `pieces / clean / emitted / refused / top refusal` per function — the tool that picks a batch and the tool that prices a translator entry. **`tools/port_emit_batch.py`** writes bodies + manifest block. **`tools/port_prune_rows.py <gate log>`** drops every row not in `[NativeLedger]`. **`tools/triage_untouched.py`** (skips a function when ANY row lies inside it) is still the right queue. **`tools/indirect_scan.py`** + **`tools/indirect_report.py`** are the indirect measurement. `tools/port_split_bl.py`: `--plan [--asm] [--rows]`, `--list N`, `--classify`, `--check-rows`. **`TLS_NATIVE_LEDGER=1`** (per-pc charge ledger, totals must equal `[NativeCharge]`), **`TLS_NATIVE_INDIRECT=build/indirect_heads.txt`** (per-site indirect targets) |
| held back | `port/decompiled/HOLD.txt` — 6 pcs (0x80234C84, 0x8009A018, 0x801F0544, 0x800B4390, 0x800B543C, 0x800A05FC); plus `port/native/HELD_fn_8071C420.c.txt` (the continuation-piece refusal, AP-CS §5) |
| core | `tools/DolRecomp/` is git-ignored; patches 0001 + 0002 + 0003 reproduce it byte for byte. Not touched |
| DLL | D3F7E31D… (G:/Program/aurora-spike/build2/libtls_aurora_live.dll), untouched |
| control band | session start frame 300 CPU **15.74 ms** / Gfx **20.28 ms** (`logs_ap/perf/base_next9.log`) — the host was busier than the 10-14 ms band this session, so quote the pair and the run's own Gfx time, not a threshold |
| call wall | 400 game functions with a generated chunk in the 99 % slice, classified from the EMITTED code: 71 leaf, 169 split (8 tail-only + 161 real), 8 inline, 13 mixed, 62 blocked, 77 indirect. **117 migrated + 11 partial = 128 with at least one row of 190 expressible**; 62 still without a row. `triage_untouched.py`: **134 untouched functions / 693 clean pieces** |
| indirect (measured) | **7 267 970** lr-test firings on the gate's 3 520 frames, of which **3 066 615 (42 %) are callee RETURNS** (`target == continuation` — filter them, `tools/indirect_report.py` does) → **4 201 355 true indirect calls over 707 sites**, 1 413 (site,target) pairs. **582 sites (82 %) took exactly ONE target**; 92 took 2-4, 24 took 5-16, **9 took >16** (the `atn_Task_executeChildren` shape, 70 targets). Only **60 pairs / 1 013 045 calls (24 %)** hit a target that already has a row; 1 350 pairs / 3 186 379 calls have none |
| executed code | 3 664 functions / 1.98 MB; the top 47 are 80 % of dispatches (logs_ap/coverage.tsv) |
| Track A | hands over files (no pushes, no writes into the live worktree) from its own line: G:\Program\TrueEnding-TrackA\build\port_batch{,2}\; treat the hash as provenance only — the bodies absorb because they compile here and the gate accepts them |

## Do first — one control run

```powershell
pwsh -NoProfile -File logs_ap\perf\cadence_run.ps1 -Tag base_next10 -Frames 900
```

Expect frame 300 CPU ~10-14 ms on a quiet host (this session measured 15.74 with Gfx 20.28, so the host
matters), and read the **pair**. Take `logs_ap/HOST.lock` before any run (`track-b-<what> <utc>`) and
delete it after; **one `tls_runner` at a time** — and if a run looks pathological, check for a second
runner FIRST (this session wasted 30 minutes on a hang that was the gate table, and another 10 on a run
that was competing with a half-killed gate job). A 900-frame run reports mode=STALL spuriously, cannot
reach handover 1 680, and does not reach the band where most rows run — use the gate for evidence.

## Next work, in order

1. **BATCH THE REMAINING UNTOUCHED QUEUE — it is now cheap.** `python tools/port_survey_queue.py 24` prints the
   picks and the emitter converts **86 % of a branchy function's clean pieces** (124 of 145 on the four
   functions taken), so a session's worth of rows is one `emit_batch` pass away. The queue is
   **134 functions / 693 clean pieces**, top: `fn_8004F5B8` 34/36 (now emittable), `fn_80200ED0`-class
   functions, `fn_8011E200` 26/35 at 4.1 instructions/row (the cheapest source), `fn_8012A288` 25/41,
   `item_useConsumable` 24/39, `fn_80497874` 23/36, `fn_800B8F40` 20/22, `fn_8007642C` 19/21,
   `fn_800B8964` 18/18. The loop is: survey → `tools/port_emit_batch.py`-style write → `--check-rows` →
   one gate run → **prune by `[NativeLedger]`** → re-gate. Two gate runs per batch (the second is the
   accepted state); a gate run is 4-5 min and a row change ~1 s (only `tools/DolRecomp/**` costs 7 min).
2. **THE MULTI-EXIT MANIFEST FORM — this is now the only structural gap.** It blocks all three of: the
   **62 `blocked`** functions (an in-chunk callee that leaves the chunk, so the next piece must be keyed
   INSIDE another function), every function's dirty tail (the emitter's remaining refusals are *only*
   `cmpwi`/`bc`/`b`/`mtctr`), and the **9 indirect dispatch tables**. One row needs to be able to say
   "this piece exits to one of N (pc, lr) pairs, chosen by data", and the probe needs to accept any of
   them from the oracle's `pc_end`. Read AP-CT §4 and AP-CS §5 first; they are the same shape.
3. **THE 582 ONE-TARGET INDIRECT SITES** (measured, AP-DB §6). A one-target site is expressible TODAY as
   a `pc` row whose body returns the observed target — the pc check compares the returned target against
   the oracle's `pc_end` on **every call**, so a hard-coded target is checked, not assumed. The site list
   with its targets and counts is derivable from `[NativeIndirect]`; start with the top sites by call
   count that are NOT already rows (`atn_Task_executeChildren`'s 70-target site is the one to skip).
4. **The held `0x800B4390`** (paired-single) is much closer than the brief used to say: `ppc_ps_madds0`,
   `ppc_ps_muls0`, `ppc_ps_sum0`, `ppc_fma`, `ppc_fcmp`, `psq_store_value` and `fres` are **already
   exported** from the core and bit-equal by construction, so the only missing emitter entries are the
   `ps_*` opcodes; the function is a LEAF with one self-contained loop, so it is a whole-function body.
5. **Phase 1's link target (still absent)**: link the 990 compiled units with main + SDK shims and reach a
   native boot frame. `python tools/port_build.py --endian-scan`: 288 of 990 units pun guest memory 996
   times with zero explicit be* calls — that is the retrofit list.
6. **The continuation-piece probe gap (AP-CS §5, optional)**: fn_8071C420 migrates and its gate passes,
   but its last piece cannot be checked because the oracle chains into the caller. A probe that can be
   told the frame-restored return pc (a per-row "this piece returns the caller's lr" flag plus the piece's
   own dispatch pc, or a one-block credit) would revive it and the rest of its class.

## Traps (all measured)

* **THE REPLACEMENT GATE'S HASH TABLE WAS A FIXED 1 024 SLOTS AND HUNG THE RUNNER AT 1 027 LABELS**
  (AP-DB §2). Fixed: sized `next_pow2 ≥ 2 × labels`, allocation failure turns the gate off. **If a run
  hangs at the first dispatch again** — no output past the controller banner, 100 % CPU, `--frames 1` also
  hangs, and `TLS_NATIVE_TRACE` prints **no** native call (so no body ran) — look at
  `tls_repl_gate_init` and the label count in `recomp/tls_repl_gate_table.inc`'s header before bisecting
  rows. The count grows with the manifest; nothing in this path should ever assert a fixed size again.
* **A SINGLE-PRECISION RESULT WRITES BOTH HALVES OF THE PAIR** (AP-DB §3): `fpr[d] = ps1[d] = value`, as
  `write_single_result` and the chunk's `fma` site both spell it. The `ppc_fadds` family does it for you;
  `ppc_fma`, `fres` and the `ps_*` ops do not — the body must. A later `psq_st` (W=0 stores both halves)
  is what would catch the omission in the store comparison.
* **DO NOT RE-DERIVE A SEMANTIC THE CORE ALREADY IMPLEMENTS.** `psq_l/psq_st` in a body must call
  `ppc_psq_load_inline`/`ppc_psq_store_inline` (the chunk's own call, denormal flush included), the float
  ops must call `ppc_fadds`… and the compares `ppc_fcmp`. A hand-written `mem_write32` for a type-0
  `psq_st` is *not* equal to the reference on a denormal.
* **THE INDIRECT INSTRUMENT HAS ONE FALSE POSITIVE** (AP-DB §6): a callee's epilogue restores lr to its
  caller's continuation and `blr`s, so it fires the same lr test — those pairs have
  `target == continuation`. Filter them (`indirect_report.py` does, and prints the raw number too).
* **A ROW'S CHARGE MOVES BETWEEN ROWS WHEN AN IN-BLOCK CALLEE HAS ITS OWN ROW** (AP-CX §2). The charge is
  the oracle's run of the ORIGINAL, so a body's in-block call never decides it — but installing the
  caller's row stops the callee from being dispatched as its own case, and its charge folds into the
  caller's guard. The gate's total is invariant; per-row quotes are not. `TLS_NATIVE_LEDGER=1` prints the
  per-pc ledger, and its totals must equal `[NativeCharge]` to the digit — if they do not, the instrument
  is wrong, not the run.
* **AN ENTRY PIECE'S FRAME STORES ARE EXCLUDED FROM THE COMPARISON — and must still be written** (AP-CX §4).
  `[NativeMem]`'s compared-byte total does not move when an entry piece adds stores (they are below
  `entry_sp`), so a wrong spill there is invisible to the store check; reproduce it because the **chunked**
  epilogue reads it. Mirror image of AP-CU §3: a CONTINUATION piece's frame is ABOVE `entry_sp` and IS
  compared, so every `stw`/`stfd`/`stb` it makes must be reproduced byte for byte.
* **A PIECE THAT LOOKS UNCONDITIONAL CAN RUN ONCE** (AP-CX §4), and **a HOT FUNCTION'S TAIL PIECES OFTEN
  NEVER RUN** (AP-DB §4: `fn_8022DD1C` is coverage rank 27 and 31 of its 43 emitted rows never
  dispatched). Quote per-pc counts, not assumptions; prune with the ledger before quoting a batch size.
* **A same-chunk bl is a GOTO, not a dispatch** — the body calls `tls_native_guest_call`, never a piece, and
  the callee's native row is deliberately NOT called.
* **A BYTE ACCESS MUST BE mem_read8/mem_write8.** `(u8)mem_read32(cpu, ea)` reads the MOST SIGNIFICANT byte
  of the big-endian word at `ea`, not the byte at `ea`.
* **rlwinm rD,rS,SH,0,31 is a ROTATE** (`tls_rotl32`; the emitter now does it). Ranges with a partial mask
  are shifts/masks — read the MASK the emitter prints, not the field numbers.
* **A piece is not a range of instructions.** `--plan` prints `BRANCH … MERGE` (run that path INLINE,
  duplicate the epilogue) and `BRANCH … CROSS` (not expressible — one row has one 6th column). Skip that
  piece; the original chunk runs it.
* **The staged-int idiom** (`lis 0x43300000` + `xoris` + `stw`/`lfd`/`fsubs`) is `(f32)(s32)x`; the
  emitter now renders it instruction by instruction (`lis`/`xoris`/`stw`/`lfd`/`fsubs` are all in the
  table), so the body needs no special case — but a PowerPC single op keeps the double OPERANDS and rounds
  the RESULT.
* **A piece whose CALLER is in the same chunk needs the piece probe** (`tls_native_probe_piece` stops at the
  dispatch lr). A CONTINUATION piece cannot use it — that gap is item 6.
* **The charge must be EXACT.** Real `ctx->downcount`, `s.lr = TLS_ORACLE_LR`, stop at the sentinel, at the
  row's boundary pc, at a chunk exit, or (pieces) at the dispatch lr. A clean piece charges zero blocks —
  measured six times now, most recently AP-DB's 75 rows at an unchanged `[NativeCharge]` total.
* **The caller's linkage area `[sp_entry, sp_entry+8)` and the callee's frame `[sp_lo, sp_entry)` are
  excluded** from the store comparison. `port/native/*.c` compiles with `-ffp-contract=off`; a float
  ARGUMENT goes through `cpu->fpr[]` as `(f64)value`; stfd/lfd need `mem_write64`/`mem_read64`, `stfs`
  needs `tls_stf32` (the SINGLE).
* **Argument lists are a contiguous prefix of r3.. and may mix int/float**: `u32,u32,f32` = r3, r4, f1. A
  register outside r3.. (r2, r11, r12) is read/written through `cpu->gpr[]` — and a continuation piece reads
  the callee-saved registers its predecessor left, with args `none`. r13 / r2 are the small-data bases.
* **Sandbox**: generated files under `recomp/` can become unwritable ("Access is denied") because they carry
  no integrity label; `Move-Item` to `build/` works where `Remove-Item` does not, and the generator
  recreates them with the right label.
* **A failure names its pc** in `[NativeCheck]` (MISMATCH, MISMATCH-MEM, MISMATCH-PC, MISMATCH-LR,
  NON-RAM-STORE, INLINE-LEFT-CHUNK, INLINE-RUNAWAY) — bisect by commenting rows out. A gate run is ~4-5 min,
  a row change ~1 s (the 459 chunks do NOT rebuild on a `recomp/*.h` change; only touching
  `tools/DolRecomp/src/cpu/*.c|h` costs the full rebuild).
* **The gate's internal call population is NOT bit-deterministic, its references are.** Compare per-row
  counts (`[NativePiece]`, `[NativeInline]`, `[NativeMem]`, the histogram), never just the total. The per-pc
  lists are the only per-row evidence: `[NativePiece]` and `[NativeLedger]` list **768** rows each
  (AP-CX 64 → 256, AP-CY 256 → 512, AP-DA 512 → 768 — each time because the list had filled and hidden a
  batch's rows). At 646 rows the list has 122 slots of headroom; **raise it before the next 100 rows** or a
  batch's rows will be invisible in the very log that is supposed to prove them.
* Carried: `--blocks 0` means UNLIMITED; a charged run measures behaviour, not speed; performance with
  charging off runs different content; `[FrameSplit]` figures are per frame; cave totals are not comparable
  across sessions; the gate's handover must be 1 680; a second agent has been seen in this checkout — if
  `git status` shows files you did not edit, stop.

## Definition of done for the session

One batch of **≥ 25 rows** from the remaining expressible functions, gate-accepted with `--check-rows`
clean, one gate **PASS** under `TLS_NATIVE_CHARGE=1;TLS_NATIVE_CHECK=1`, zero `[NativeCheck]` of every kind,
`[NativeMem] … 0 differing byte(s)`, the references unchanged (handover 1 680, popup `A81F3E35…`, content
`54CB46BD…`, save 1 348 992 / 29 344 B), a binary hash in `logs_ap/exe_batch<N>.sha256`, and **every new
row dispatched at least once** (quote the `[NativePiece]` per-pc lines — and if a row ran once, say why).
Plus one of: the **multi-exit manifest form** (item 2, which is now the whole structural backlog), a
**blocked function broken open**, the **one-target indirect sites migrated** (item 3), or the **held
paired-single function revived** (item 4). Leaves, tail calls, cross-chunk `bl` callers, in-block calls, the
store-carrying in-block call, the charge accounting and the emitter's instruction families are all **done**.
