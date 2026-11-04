# TRACK B — NEXT SESSION (paste as the first message of the session)

> Previous brief: `git log --oneline -- docs/NEXT_SESSION_TRACK_B.md`. Read `DEEPSEEK_HARNESS_HANDOVER.md`
> §5c.46 **AP-DA**, **AP-CZ** and **AP-CX** before anything else. AP-DA is the biggest batch yet (576 rows,
> accepted): 198 rows from six functions, **all emitted** by `tools/port_emit_pieces.py` -- and the first
> batch where the binding constraint was not "can it be written" but "does it run": 46 of 244 emitted
> rows were never dispatched and had to come out, and **5 rows inherited from earlier sessions have
> never dispatched either** (the first errand of the next session). AP-CZ is the render-path batch
> (96 pieces of `gx_drawScreenQuad`, two of them the per-vertex loop body at 238 272 calls). AP-CX
> **closes the charge-counter question**: the 1 038 059 blocks were a **substitution** between
> `cmpr_encodeTexture`'s row and its in-block callee's row, reproduced to the digit by a per-pc ledger
> (`TLS_NATIVE_LEDGER=1`), so per-row charge quotes are valid with the row set fixed. 
You are **Track B** (native PC port) for *Project The Maybe(Not) Last Story*. Workspace
`G:\Program\Project The Maybe(Not) Last Story`, branch `track-b`. Track A (decompilation) reports from a
line this repo cannot see — see the "Track A" row of the state table and `docs/TRACK_A_AGENT.md` for the
split and the host lock.

The destination is a native x86-64 build from decompiled C, **not** a faster static-recompilation runtime.
The runner is the vehicle; every migrated function is verified by the gate.

## Read in this order

1. `docs/NATIVE_PORT_PLAN.md` — the plan, the arithmetic, the phases.
2. `DEEPSEEK_HARNESS_HANDOVER.md` §5c.46 **AP-DA** — the 198-row emitted batch, the "does it run" rule and
   the five never-dispatched rows. Then **AP-CZ** (the plan-driven emitter, and the per-vertex loop body
   at 238 272 calls), **AP-CX** (the charge resolution and the *substitution* rule), **AP-CW** (a
   render-path function's rows cost zero blocks; `stfs` stores the single; a callee-saved `f31` spill must
   be written when a REFUSED piece is the reader) and **AP-CV** (the piece you skip is safe).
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
| runner | built from the committed sources, `sha256 A908F6F4…` (`logs_ap/exe_batch16.sha256`); **576 manifest rows**, `--check-rows` clean at **576/576** |
| gate | **PASS attempt 1** with `TLS_NATIVE_CHARGE=1;TLS_NATIVE_CHECK=1;TLS_NATIVE_SELFTEST=1`: handover **1 680**, popup `A81F3E35…`, content `54CB46BD…`, luma 89.89 / 38.20, save **1 348 992 / 29 344 B**, **zero `[NativeCheck]`**, `[NativeMem] … 572 507 604 byte(s) compared, 0 differing byte(s)`, `[NativeCharge] 41 693 504` blocks over `34 092 742` calls, `[NativePiece] 21 301 074` checked / 0 wrong pc / 0 wrong lr, `[NativeInline] 290 328` in-block calls absorbing `4 609 725` dispatches (`logs_ap/gate_batch16b.log.a1`) |
| natives | 576 rows, all accepted - 173 inherited + **403 this session** in four batches (205 piece rows + 198 emitted): `fn_800AE568` **53 of 65 pieces** (AP-CX; 52 rows at 1 734 calls, piece 6 **once**), `fn_80219F84` **56 of 121** (AP-CY, ~1.8 instructions/row; 55 rows at 1 904, the entry at 1 181), `gx_drawScreenQuad` **96 of 119** (AP-CZ, EMITTED; 94 rows at 14 892, two at 238 272), and **198 emitted rows from six functions** (AP-DA: `fn_800AAE2C` 43, `fn_800AB774` 29, `layout_drawPane` 29, `fn_80073A6C` 21, `fn_800742C8` 28, `atn_ComDrawTextureMask_execute` 28, `atn_ComDrawFont_execute` 20 - 46 further emitted rows never dispatched and were dropped, bodies kept) |
| manifest | `port/native/manifest.tsv`: the store rule, the sentinel-oracle rule, the pc/tail rule (5th column), THE CONTINUATION SPLIT (6th column), THE IN-BLOCK CALL (a same-chunk bl is not a piece), **THE CHARGE-SUBSTITUTION RULE** (AP-CX §2: a row's charge is only its own when its in-block callees have no row), and the HELD note for fn_8071C420 (migrates, gate passes, cannot be CHECKED — AP-CS §5) |
| tooling | **`tools/port_emit_pieces.py`** - renders piece bodies straight from `--plan --asm` and REFUSES anything it cannot model (AP-CZ: 96 emitted, 23 refused, zero transcription). `tools/port_split_bl.py`: `--plan <name> [--asm] [--rows]` (piece table off the EMITTED code + the in-block calls + BRANCH … MERGE/CROSS/OUT hazards), `--list N`, `--classify`, `--check-rows`. **`build/triage_hazards.py`** (scratch, `build/` is ignored — re-create it from AP-CU §7) prints `pieces / clean / dirty / instructions / per-row` for the whole expressible queue; **`build/piece_sizes.py`** (AP-CX) prints every piece's instruction count so a big function's cheap half can be taken; **`tools/triage_untouched.py`** (AP-DA) is the triage that knows about PARTIAL migrations, which the other two do not. **`TLS_NATIVE_LEDGER=1`** prints the per-pc charge ledger (probe / early / charged / blocks) and its totals must equal `[NativeCharge]` |
| held back | `port/decompiled/HOLD.txt` — 6 pcs (0x80234C84, 0x8009A018, 0x801F0544, 0x800B4390, 0x800B543C, 0x800A05FC); plus `port/native/HELD_fn_8071C420.c.txt` (the continuation-piece refusal, AP-CS §5) |
| core | `tools/DolRecomp/` is git-ignored; patches 0001 + 0002 + 0003 reproduce it byte for byte. Not touched |
| DLL | D3F7E31D… (G:/Program/aurora-spike/build2/libtls_aurora_live.dll), untouched |
| control band | session start frame 300 CPU 10.05 ms / Gfx 16.45 ms (logs_ap/perf/base_next8.log); 10.17-18.86 ms Gfx across the thread. Always quote the run's own Gfx time |
| call wall | 400 game functions with a generated chunk in the 99 % slice, classified from the EMITTED code: 71 leaf (54 with rows), 169 split = 8 tail-only + 161 real splits, 8 inline, 13 mixed, 62 blocked, 77 indirect. **117 migrated + 10 partial = 127 with rows of 190 expressible** (the `partial` line: entry pc absent but pieces present); 63 still without a row |
| executed code | 3 664 functions / 1.98 MB; the top 47 are 80 % of dispatches (logs_ap/coverage.tsv) |
| Track A | hands over files (no pushes, no writes into the live worktree) from its own line: G:\Program\TrueEnding-TrackA\build\port_batch{,2}\; treat the hash as provenance only — the bodies absorb because they compile here and the gate accepts them |

## Do first — one control run

```powershell
pwsh -NoProfile -File logs_ap\perf\cadence_run.ps1 -Tag base_next9 -Frames 900
```

Expect frame 300 CPU ~10-14 ms on a quiet host, and read the **pair**. Take `logs_ap/HOST.lock` before any
run (`track-b-<what> <utc>`) and delete it after; one `tls_runner` at a time. A 900-frame run reports
mode=STALL spuriously, cannot reach handover 1 680, and does not reach the band where most rows run — use the
gate for evidence.

## Next work, in order

1. **BATCH THE REMAINING EXPRESSIBLE FUNCTIONS**, and FIRST re-authenticate the five rows that have never
   dispatched (AP-DA §3: `0x8046F5CC`, `0x8004A600`, `0x800A1934`, `0x800CE8FC`, `0x800CE98C`; the check is
   manifest pcs vs `[NativeLedger]` pcs, one script) — a row that never runs is not evidence.
   **The old triage is now misleading**: `build/triage_hazards.py` and `--classify` skip a function only
   when its ENTRY pc has a row, so the six AP-DA functions and `gx_drawScreenQuad` still appear at the top
   although they are 60-80 % migrated. Use **`tools/triage_untouched.py`** instead — it skips a function
   when ANY row lies inside it — which leaves **138 functions / 838 clean pieces** with no row at all, top:
   `fn_8022DD1C` **46 clean of 82** (10.5 instructions/row, 481 instructions), `fn_80073194` 34/49,
   `fn_80200ED0` 34/37, `fn_8004F5B8` 34/36, `fn_8009CC28` 31/37, `gimmick_updateAll` 27/37,
   `fn_8011E200` **26/35 at 4.1 instructions/row** (the cheapest untouched source), `fn_8012A288` 25/41,
   `item_useConsumable` 24/39, `fn_80497874` 23/36, `fn_800B8F40` 20/22, `fn_8007642C` 19/21,
   `fn_800B8964` **18/18**. The fast path is now `python tools/port_emit_pieces.py build/plan_<pc>.txt
   <out>.c <name> --write` over a plan, then `--check-rows`, then one gate run: AP-DA did 244 rows in one
   pass. **Then prune**: a row that did not appear in `[NativeLedger]` must come out (AP-DA §2), so read
   the per-pc lines before quoting a batch size. And the emitter's refusals are the current todo list —
   staged-int pairs (`lis`/`xoris`/`lfd`), `fmr`, `psq_*`, `stwu` prologues — each refused piece is a row
   waiting for one more translator entry.
2. **THE 62 BLOCKED FUNCTIONS** — an in-chunk callee that calls OUT of the chunk: the original's block ends
   MID-CALLEE, so the next piece must be keyed INSIDE another function. This is the only structural gap left
   (`tls_native_guest_call` refuses them with INLINE-LEFT-CHUNK), and the triage's dirty column prices it per
   function. A first break-open needs a manifest form for a piece keyed inside a callee plus a probe that can
   stop there — the same shape as the AP-CS §5 refusal, so read that first.
3. **The 77 indirect callers** (bctrl/bctr): a pc row whose body returns a ctr-derived target, with the
   oracle told to stop there. **Measure before building it** — per indirect site, how many distinct targets
   the gate's content takes and whether they are in the row set. Nothing has been measured here yet.
4. **The paired-single layer, exported**: extend_f32_bits, ps_muls0, ps_madds0 (+tie correction),
   psq_store_value, fres as host functions (core patch + port/psq.h). 0x800B4390 is held for copying ~150
   lines of cpu.c to be bit-equal. NOTE: plain type-0 psq_l/psq_st round-trip through mem_read32/mem_write32
   today (only the denormal flush on store differs), so a function whose psq pair is a spill is migratable
   now — `save_parseSlotStats` did exactly that and passed, and AP-CX relied on the same rule in reverse: a
   `psq_st` whose reload is overwritten by an `lfd` need not be reproduced at all.
5. **Phase 1's link target (still absent)**: link the 990 compiled units with main + SDK shims and reach a
   native boot frame. `python tools/port_build.py --endian-scan`: 288 of 990 units pun guest memory 996 times
   with zero explicit be* calls — that is the retrofit list.
6. **The continuation-piece probe gap (AP-CS §5, optional)**: fn_8071C420 migrates and its gate passes, but
   its last piece cannot be checked because the oracle chains into the caller. A probe that can be told the
   frame-restored return pc (a per-row "this piece returns the caller's lr" flag plus the piece's own dispatch
   pc, or a one-block credit) would revive it and the rest of its class.

## Traps (all measured)

* **A ROW'S CHARGE MOVES BETWEEN ROWS WHEN AN IN-BLOCK CALLEE HAS ITS OWN ROW** (AP-CX §2). The charge is the
  oracle's run of the ORIGINAL, so a body's in-block call never decides it — but installing the caller's row
  stops the callee from being dispatched as its own case, and its charge folds into the caller's guard. The
  gate's total is invariant; per-row quotes are not. `TLS_NATIVE_LEDGER=1` prints the per-pc ledger, and its
  totals must equal `[NativeCharge]` to the digit — if they do not, the instrument is wrong, not the run.
* **AN ENTRY PIECE'S FRAME STORES ARE EXCLUDED FROM THE COMPARISON — and must still be written** (AP-CX §4).
  `[NativeMem]`'s compared-byte total does not move when an entry piece adds stores (they are below
  `entry_sp`), so a wrong spill there is invisible to the store check; reproduce it because the **chunked**
  epilogue reads it. Mirror image of AP-CU §3: a CONTINUATION piece's frame is ABOVE `entry_sp` and IS
  compared, so every `stw`/`stfd`/`stb` it makes must be reproduced byte for byte.
* **A PIECE THAT LOOKS UNCONDITIONAL CAN RUN ONCE** (AP-CX §4). `fn_800AE568`'s piece 6 is a `bl` in its own
  piece, but the piece BEFORE it is a MERGE piece whose taken branch jumps exactly to piece 6's entry — so in
  1 733 of 1 734 calls the chunk takes that path itself and never dispatches the row. Zero would have meant
  the instrument; one is the data. Quote per-pc counts, not assumptions.
* **A same-chunk bl is a GOTO, not a dispatch** — the body calls `tls_native_guest_call`, never a piece, and
  the callee's native row is deliberately NOT called. Unconditional call sites are what make a mechanism
  provable: `cmpr_encodeTexture`'s first site fired 64 859 times, its second (behind `cmpwi r0,0`) zero.
* **A BYTE ACCESS MUST BE mem_read8/mem_write8.** `(u8)mem_read32(cpu, ea)` reads the MOST SIGNIFICANT byte
  of the big-endian word at `ea`, not the byte at `ea`. Every lbz/stb routine is this class.
* **rlwinm rD,rS,SH,0,31 is a ROTATE.** Write `tls_rotl32`. Ranges with a partial mask (0,29 / 0,27 / 31,31 /
  16,20) are shifts/masks and C's `<</>>/&` are exact — read the MASK the emitter prints, not the field
  numbers: `rlwinm r8,r6,8,16,20` is `(x >> 3) << 11` (mask 0x0000F800); `rlwinm r5,r29,0,16,31` is
  `x & 0xFFFF` (AP-CX's pieces 55/56).
* **A piece is not a range of instructions.** `--plan` prints `BRANCH … MERGE` when a branch lands on another
  piece's entry (run that path INLINE, duplicate the epilogue: handing the pc over adds a dispatch the
  original never spent) and `BRANCH … CROSS` when it jumps past the continuation to a path with a DIFFERENT
  call (not expressible — one row has one 6th column). Skip that piece; the original chunk runs it.
* **The staged-int idiom** (`lis 0x43300000` + `xoris` + `stw`/`lfd`/`fsubs`) is `(f32)(s32)x`. A PowerPC
  single-precision op keeps the double OPERANDS and rounds the RESULT (if it rounded the operands first the
  idiom could not work at all), so write it as one helper and read the pool constant from guest memory
  (`r28+5832`), not as an assumed `2^52 + 2^31`.
* **A piece whose CALLER is in the same chunk needs the piece probe** (`tls_native_probe_piece` stops at the
  dispatch lr). A CONTINUATION piece cannot use it — that gap is item 6.
* **The charge must be EXACT.** Real `ctx->downcount`, `s.lr = TLS_ORACLE_LR`, stop at the sentinel, at the
  row's boundary pc, at a chunk exit, or (pieces) at the dispatch lr. A clean piece charges zero blocks —
  measured five times now, most recently AP-CX's 53 rows at an unchanged `[NativeCharge]` total.
* **The caller's linkage area `[sp_entry, sp_entry+8)` and the callee's frame `[sp_lo, sp_entry)` are
  excluded** from the store comparison. Without the first, EVERY bl caller fails MISMATCH-MEM on 4 bytes per
  call. `port/native/*.c` compiles with `-ffp-contract=off`; a float ARGUMENT goes through `cpu->fpr[]` as
  `(f64)value`; stfd/lfd need `mem_write64`/`mem_read64`, `stfs` needs `tls_stf32` (the SINGLE — the f64's low
  word is wrong).
* **Argument lists are a contiguous prefix of r3.. and may mix int/float**: `u32,u32,f32` = r3, r4, f1. A
  register outside r3.. (r2, r11, r12) is read/written through `cpu->gpr[]` — and a continuation piece reads
  the callee-saved registers its predecessor left, with args `none`. r13 / r2 are the small-data bases:
  `mem_read32(cpu, cpu->gpr[13] - 26592u)` is the current text context (AP-CX's pieces 27/28/53/54).
* **Sandbox**: generated files under `recomp/` (`tls_native_decls.h`, `tls_native_cases.inc`,
  `tls_repl_gate_table.inc`) can become unwritable ("Access is denied") because they carry no integrity
  label; `Move-Item` to `build/` works where `Remove-Item` does not, and the generator recreates them with
  the right label. If a build cannot regenerate one, move it aside before believing a compile error.
* **A failure names its pc** in `[NativeCheck]` (MISMATCH, MISMATCH-MEM, MISMATCH-PC, MISMATCH-LR,
  NON-RAM-STORE, INLINE-LEFT-CHUNK, INLINE-RUNAWAY) — bisect by commenting rows out. A gate run is ~4-5 min,
  a row change ~33 s (the 459 chunks do NOT rebuild on a `recomp/*.h` change; only touching
  `tools/DolRecomp/src/cpu/*.c|h` costs the full rebuild).
* **The gate's internal call population is NOT bit-deterministic, its references are.** Compare per-row
  counts (`[NativePiece]`, `[NativeInline]`, `[NativeMem]`, the histogram), never just the total. The per-pc
  lists are the only per-row evidence: `[NativePiece]` now lists **768** rows and `[NativeLedger]` 768 pcs
  (AP-CX raised 64 → 256, AP-CY 256 → 512, AP-DA 512 → 768 — each time because the list had filled and
  hidden a batch's rows).
* **A row can run without taking the path you care about**: read the per-pc lines before claiming a
  mechanism. A same-chunk CALLER never dispatches the callee's row (the original goto runs it inline), so
  continuation counts exceed the entry piece's by a few percent — not a defect (AP-CS §5).
* Carried: `--blocks 0` means UNLIMITED; a charged run measures behaviour, not speed; performance with
  charging off runs different content; `[FrameSplit]` figures are per frame; cave totals are not comparable
  across sessions; the gate's handover must be 1 680; a second agent has been seen in this checkout — if
  `git status` shows files you did not edit, stop.

## Definition of done for the session

One batch of **≥ 25 rows** from the remaining expressible functions (or the whole dirty-filtered set of a
many-piece function), gate-accepted with `--check-rows` clean, one gate **PASS** under
`TLS_NATIVE_CHARGE=1;TLS_NATIVE_CHECK=1`, zero `[NativeCheck]` of every kind, `[NativeMem] … 0 differing
byte(s)`, the references unchanged (handover 1 680, popup `A81F3E35…`, content `54CB46BD…`, save
1 348 992 / 29 344 B), a binary hash in `logs_ap/exe_batch<N>.sha256`, and **every new row dispatched at
least once** (quote the `[NativePiece]` per-pc lines — and if a row ran once, say why). Plus one of: the
first `blocked` function broken open (item 2), the indirect class measured (item 3), or the
paired-single layer exported (item 4). Leaves, tail calls, cross-chunk `bl` callers, in-block calls, the store-carrying
in-block call and the charge accounting are all **done**; the expressible queue and the multi-exit manifest
form AP-CT §4 names are what stand between the vehicle and the queue.
