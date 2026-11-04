# TRACK B — NEXT SESSION (paste as the first message of the session)

> Previous brief: `git log --oneline -- docs/NEXT_SESSION_TRACK_B.md`. Read `DEEPSEEK_HARNESS_HANDOVER.md`
> §5c.46 **AP-DD**, **AP-DC**, **AP-DB** and **AP-CX** before anything else. **AP-DD** is the last batch:
> **the in-block call inside a PIECE** is emitted by the table and measured (4 728 calls absorbing 24 768
> dispatches, and the first batch since AP-CV whose block total moved — by exactly that callee), plus a
> HIGH-HALF-IMMEDIATE bug (`xoris`) the 300-frame check caught in 8 lines. **AP-DC** is the batch before:
> **90 rows from five functions (736 total)**, and the emitter's refusal list is down to **two real
> families** — 271 branch pieces (the multi-exit form) and **31 in-block-call pieces** (the next bounded
> emitter entry) — after a two-line fix for a HEX immediate that had been hiding every `xoris` piece in
> the queue. **AP-DB** is the batch before it: 75 rows, the emitter's float/paired-single/ALU table, **the
> indirect class measured**, and the finding that matters most — **the vehicle itself could not hold a
> 700-row manifest**: the replacement gate's fixed **1 024-slot** hash table spun forever at the first
> dispatch once the switch reached **1 027 case labels**. Fixed; no row-count ceiling in that path.
> **AP-CX** closed the charge-counter question (a *substitution*, reproduced to the digit).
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
| runner | built from the committed sources, `sha256 9E8595CD…` (`logs_ap/exe_batch19.sha256`); **778 manifest rows**, `--check-rows` clean at **778/778** |
| gate | **PASS attempt 1** with `TLS_NATIVE_CHARGE=1;TLS_NATIVE_CHECK=1;TLS_NATIVE_SELFTEST=1;TLS_NATIVE_LEDGER=1`: handover **1 680**, popup `A81F3E35…`, content `54CB46BD…`, luma 89.89 / 38.20, save **1 348 992 / 29 344 B**, **zero `[NativeCheck]`**, `[NativeMem] … 611 866 320 byte(s) compared, 0 differing byte(s)`, `[NativeCharge] 41 720 224` blocks over `37 666 833` calls (**41 693 504 + 26 720, and the delta is the new in-block row's callee**: 24 768 absorbed dispatches, AP-DD §2), `[NativePiece] 24 875 165` checked / 0 wrong pc / 0 wrong lr, `[NativeLedger] 778` pcs, `[NativeInline] 295 056` in-block calls absorbing `4 634 493` dispatches (`logs_ap/gate_batch19b.log.a1`; each batch's pre-prune run is kept too — `gate_batch19.log.a1` is the same state before 61 rows were pruned, same counters, which is the proof they contributed nothing) |
| natives | 778 rows, all accepted — 571 inherited + 75 (AP-DB) + 90 (AP-DC) + **41 (AP-DD)** + 1 re-emitted row of `fn_8004F5B8`, every body EMITTED. AP-DD: `fn_800B8964` 16 of 16, `gimmick_updateAll` 10 of 22, `fn_80497874` 9 of 19, `item_useConsumable` 5 of 22, `fn_8012A288` 1 of 23, `fn_8004F5B8` 33 of 33 (`0x8004FACC` is the in-block row, 4 728 calls; the coldest accepted rows ran **twice** in 3 520 frames). AP-DC: `fn_8007642C` 16 of 18 (hottest row 291 129 calls), `fn_8022C9C8` 5 of 13, `fn_8011E200` 20 of 25, `fn_8004F5B8` **32 of 32**, `fn_800B8F40` 17 of 18 (16 emitted rows never dispatched and are out). AP-DB: `fn_8022DD1C` **12 of 43** emitted (6 rows at 234 597 calls — the frame-restore tail), `fn_80073194` **16 of 32**, `fn_8009CC28` **26 of 28**, `fn_80200ED0` **21 of 21** (the coldest row 406 calls). 49 of the 124 emitted rows never dispatched and are out (bodies kept). The **5 inherited never-dispatched rows are gone** (two independent full runs agree) |
| manifest | `port/native/manifest.tsv`: the store rule, the sentinel-oracle rule, the pc/tail rule (5th column), THE CONTINUATION SPLIT (6th column), THE IN-BLOCK CALL (a same-chunk bl is not a piece), THE CHARGE-SUBSTITUTION RULE (AP-CX §2), and the HELD note for fn_8071C420 (migrates, gate passes, cannot be CHECKED — AP-CS §5) |
| tooling | **`tools/port_emit_pieces.py`** — renders piece bodies straight from `--plan --asm`; its table now covers `psq_l/psq_st/psq_lx/psq_stx` (via `ppc_psq_load_inline`/`ppc_psq_store_inline`), the whole float family (via `ppc_fadds`…/`ppc_fma`/`ppc_fcmp`/`ppc_fres`/`ppc_frsqrte`/`ppc_fctiw`/`ppc_frsp`), `lfd/stfd/sth/stwu/stwux/stmw/lmw/mflr/mtlr`, the integer ALU and the indexed loads/stores; **refuses only the branch chains** (`cmpwi`/`bc`/`b`/`mtctr`). **`tools/port_survey_queue.py`** (new) dry-runs the REAL emitter over the queue and prints `pieces / clean / emitted / refused / top refusal` per function — the tool that picks a batch and the tool that prices a translator entry. **`tools/port_emit_batch.py`** writes bodies + manifest block, takes `--fns pc:sym:file,…`, and appends only rows the manifest does not already have (so a table fix can be rolled out over an already-migrated function — that is how `fn_8004F5B8` went 32 → 33). **`tools/port_prune_rows.py <gate log>`** drops every row not in `[NativeLedger]`. **`tools/triage_untouched.py`** (skips a function when ANY row lies inside it) is still the right queue. **`tools/indirect_scan.py`** + **`tools/indirect_report.py`** are the indirect measurement. `tools/port_split_bl.py`: `--plan [--asm] [--rows]`, `--list N`, `--classify`, `--check-rows`. **`TLS_NATIVE_LEDGER=1`** (per-pc charge ledger, totals must equal `[NativeCharge]`), **`TLS_NATIVE_INDIRECT=build/indirect_heads.txt`** (per-site indirect targets) |
| held back | `port/decompiled/HOLD.txt` — 6 pcs (0x80234C84, 0x8009A018, 0x801F0544, 0x800B4390, 0x800B543C, 0x800A05FC); plus `port/native/HELD_fn_8071C420.c.txt` (the continuation-piece refusal, AP-CS §5) |
| core | `tools/DolRecomp/` is git-ignored; patches 0001 + 0002 + 0003 reproduce it byte for byte. Not touched |
| DLL | D3F7E31D… (G:/Program/aurora-spike/build2/libtls_aurora_live.dll), untouched |
| control band | session start frame 300 CPU **15.74 ms** / Gfx **20.28 ms** (`logs_ap/perf/base_next9.log`) — the host was busier than the 10-14 ms band this session, so quote the pair and the run's own Gfx time, not a threshold |
| call wall | 400 game functions with a generated chunk in the 99 % slice, classified from the EMITTED code: 71 leaf, 169 split (8 tail-only + 161 real), 8 inline, 13 mixed, 62 blocked, 77 indirect. **125 migrated + 12 partial = 137 with at least one row of 190 expressible**; 53 still without a row. `triage_untouched.py`: **124 untouched functions / 461 clean pieces** — and most of what is left is *cold* on the gate's content (61 of the last batch's 103 rows never dispatched) |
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

1. **KEEP BATCHING THE UNTOUCHED QUEUE — ~40 accepted rows and ~15 minutes per pass, and the pruning is
   the price of cold content.** `python tools/port_survey_queue.py 24` prints the picks; the loop is:
   survey → `python tools/port_emit_batch.py --write --fns pc:sym:file,…` → **a 300-frame check with
   `TLS_NATIVE_CHECK=1` before the gate** (8 s, and it is what named the AP-DD `xoris` bug) →
   `--check-rows` → one gate run → **prune by `[NativeLedger]`** (`tools/port_prune_rows.py <log>`) →
   re-gate for the accepted state. Expect **40-60 % of emitted rows to be pruned**: 61 of the last batch's
   103 rows never dispatched, and coverage rank does not predict it (rank 408's function dispatched 16 of
   16, rank 296's 1 of 23). Two gate runs per batch; a gate run is 4-5 min, a row change ~1 s, and only
   editing `tools/DolRecomp/**` costs the 7-minute chunk rebuild.
2. **THE MULTI-EXIT MANIFEST FORM — the only structural gap left, and it is three backlog items in one.**
   It covers the emitter's remaining **271 branch-chain pieces**, the **62 `blocked`** functions (a piece
   keyed INSIDE an in-chunk callee that leaves the chunk) and the **9 indirect dispatch tables**. One row
   must be able to say "this piece exits to one of N (pc, lr) pairs, chosen by data", the probe must
   accept any of them from the oracle's `pc_end`, and `--check-rows` must audit it. Read AP-CT §4 and
   AP-CS §5 first; they are the same shape.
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
* **THE `-is` IMMEDIATES ARE HIGH-HALF** (AP-DD §3): `ori/xori/andi.` put the immediate in bits 0..15 and
  `oris/xoris/andis.` in bits 16..31. A wrong half is invisible to every static instrument and appears
  only as a store mismatch (`xoris r3,r3,0x8000` stored `0x0082CD..` where the oracle stored `0x8002CD..`);
  the 300-frame check named it in eight lines and one run cost 8 seconds.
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
  lists are the only per-row evidence: `[NativePiece]` and `[NativeLedger]` list **1 024** rows each
  (AP-CX 64 → 256, AP-CY 256 → 512, AP-DA 512 → 768, AP-DC 768 → 1 024 — each earlier time only AFTER a
  batch's rows had been hidden). At 736 rows there are 288 slots of headroom; **raise it before the next
  280 rows**, not after.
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
Plus one of: a **blocked function broken open** (the multi-exit form, item 2), the **one-target indirect sites migrated** (item 3), or the
**held paired-single function revived** (item 4). Leaves, tail calls, cross-chunk `bl` callers, whole-function
in-block calls, the store-carrying in-block call, the charge accounting and every emitter instruction
family except `ps_*` are all **done**.
