# TRACK B — NEXT SESSION (paste as the first message of the session)

> Previous brief: `git log --oneline -- docs/NEXT_SESSION_TRACK_B.md`. Read `DEEPSEEK_HARNESS_HANDOVER.md`
> §5c.46 **AP-CW**, **AP-CV** and **AP-CU** before anything else. AP-CW is the newest batch (173 rows, accepted) and
> AP-CV shows the batch TECHNIQUE: **the piece you skip is safe** — `fn_80095300` takes 28 of its 31 pieces
> and `fn_800CE6E0` 13 of its 20, the refused ones being the multi-exit shape, and the skipped piece's
> original chunk sets the registers the next migrated piece reads. AP-CU carries the two measurements the
> thread owed: **the store-carrying in-block call is OBSERVED** (with the negative test) and **a
> continuation piece's frame is NOT dead memory**.

You are **Track B** (native PC port) for *Project The Maybe(Not) Last Story*. Workspace
`G:\Program\Project The Maybe(Not) Last Story`, branch `track-b`. Track A (decompilation) reports from a
line this repo cannot see — see the "Track A" row of the state table and `docs/TRACK_A_AGENT.md` for the
split and the host lock.

The destination is a native x86-64 build from decompiled C, **not** a faster static-recompilation runtime.
The runner is the vehicle; every migrated function is verified by the gate.

## Read in this order

1. `docs/NATIVE_PORT_PLAN.md` — the plan, the arithmetic, the phases.
2. `DEEPSEEK_HARNESS_HANDOVER.md` §5c.46 **AP-CW**, **AP-CV**, **AP-CU** — the batches, the continuation-frame rule, the observed
   in-block call and its negative test, the staged-int helper, and the counter that does not add up.
3. **AP-CT** — the batch rule (rows per instruction), the MERGE/CROSS split, the multi-exit refusal.
   **AP-CS** — the ROTATE, the MERGE, the piece probe. **AP-CR** — the in-block call and the corrected
   classification of the 400-function slice. AP-CQ — the continuation split. AP-CP — tail calls.
   AP-CO / AP-CL — the exact charge. AP-CK — the store journal. AP-CI / AP-CG — the vehicle and coverage.
4. `.agents/skills/recomp-debugging.md`.
5. `docs/TRACK_A_PILOT.md` — the body shape Track A writes, including the in-block call and the
   rotate/merge rules.

## State you inherit (verify, do not trust)

| item | value |
|---|---|
| runner | built from the committed sources, `sha256 9EF30BBE…` (`logs_ap/exe_batch12.sha256`); **173 manifest rows**, `--check-rows` clean at **173/173**. The rebuild from the committed sources is bit-identical to the accepted binary |
| gate | **PASS attempt 1** with `TLS_NATIVE_CHARGE=1;TLS_NATIVE_CHECK=1;TLS_NATIVE_SELFTEST=1`: handover **1 680**, popup `A81F3E35…`, content `54CB46BD…`, luma 89.89 / 38.20, save **1 348 992 / 29 344 B**, **zero `[NativeCheck]`**, `[NativeMem] … 567 691 068 byte(s) compared, 0 differing byte(s)`, `[NativeCharge] 41 693 504` blocks over `31 071 314` calls, `[NativePiece] 18 279 646` checked / 0 wrong pc / 0 wrong lr, `[NativeInline] 290 328` in-block calls absorbing `4 609 725` dispatches (`logs_ap/gate_batch12.log.a1`) |
| natives | 173 rows, all accepted — 123 inherited + **50 this session** in three batches: `fn_80095300` **28 of 31 pieces** and `fn_800CE6E0` **13 of 20** (AP-CV), `atn_Model_loadNodeMatrices` **9 of 13** (AP-CW), plus AP-CU's `fn_80075F58` 9, `seq_stepPlaybackTimer` 9, `save_parseSlotStats` 9, `cmpr_encodeTexture` 1. 101 piece rows from 17 splits, 2 in-block rows, 5 mixed rows, 1 inline row |
| manifest | `port/native/manifest.tsv`: the store rule, the sentinel-oracle rule, the pc/tail rule (5th column), THE CONTINUATION SPLIT (6th column), THE IN-BLOCK CALL (a same-chunk bl is not a piece), and the HELD note for fn_8071C420 (migrates, gate passes, cannot be CHECKED — AP-CS §5) |
| tooling | `tools/port_split_bl.py`: `--plan <name> [--asm] [--rows]` (piece table off the EMITTED code + the in-block calls + BRANCH … MERGE/CROSS/OUT hazards), `--list N`, `--classify`, `--check-rows`. **`build/triage_hazards.py`** (scratch, `build/` is ignored — re-create it from AP-CU §7) prints `pieces / clean / dirty / instructions / per-row` for the whole expressible queue; it is how this session's six functions were picked |
| held back | `port/decompiled/HOLD.txt` — 6 pcs (0x80234C84, 0x8009A018, 0x801F0544, 0x800B4390, 0x800B543C, 0x800A05FC); plus `port/native/HELD_fn_8071C420.c.txt` (the continuation-piece refusal, AP-CS §5) |
| core | `tools/DolRecomp/` is git-ignored; patches 0001 + 0002 + 0003 reproduce it byte for byte. Not touched |
| DLL | D3F7E31D… (G:/Program/aurora-spike/build2/libtls_aurora_live.dll), untouched |
| control band | session start frame 300 CPU **11.86 ms** / Gfx 21.28 ms (`logs_ap/perf/base_next7.log`); 10.17-18.86 ms across the thread. Always quote the run's own Gfx time |
| call wall | 400 game functions with a generated chunk in the 99 % slice, classified from the EMITTED code: **71 leaf (54 with rows), 169 split = 8 tail-only + 161 real splits, 8 inline, 13 mixed, 62 blocked, 77 indirect**. **115 migrated**; **190 expressible, 75 of them still without a row** |
| executed code | 3 664 functions / 1.98 MB; the top 47 are 80 % of dispatches (`logs_ap/coverage.tsv`) |
| Track A | hands over files (no pushes, no writes into the live worktree) from its own line: `G:\Program\TrueEnding-TrackA\build\port_batch{,2}\`; treat the hash as provenance only — the bodies absorb because they compile here and the gate accepts them |

## Do first — one control run

```
pwsh -NoProfile -File logs_ap\perf\cadence_run.ps1 -Tag base_next8 -Frames 900
```

Expect frame 300 CPU ~10-14 ms on a quiet host, and read the pair. Take `logs_ap/HOST.lock` before any run
(`track-b-<what> <utc>`) and delete it after; one `tls_runner` at a time. A 900-frame run reports
mode=STALL spuriously, cannot reach handover 1 680, and does not reach the band where most rows run — use
the gate for evidence.

## Next work, in order

1. **THE CHARGE COUNTERS DO NOT AGREE — one hour with `TLS_NATIVE_TRACE`, before anyone quotes them per
   row** (AP-CU §6). `cmpr_encodeTexture` moves the charge TOTAL by **+1 038 059** blocks (≈16 per call,
   matching its in-block callee's 1 037 744 absorbed dispatches) but `[NativeCharge]`'s "native call(s)"
   by **+19** and its `b8+` bucket by **+21**. The two runs that bound it are
   `logs_ap/gate_batch10b.log.a1` (with the row) and `logs_ap/gate_batch10_nocmpr.log.a1` (without:
   **40 602 903 blocks, digit-identical to the 95-row run**, 0 differing bytes). The block total is
   corroborated by two independent deltas; the call count and the histogram are not.
2. **BATCH THE REMAINING EXPRESSIBLE FUNCTIONS** (75 per `--classify`, `migrated 115 / 190`), sorted by *clean pieces ÷ instructions* — and note
   that the unit of work is now **the piece, not the function**: a piece whose branch leaves it into a path
   containing a *different* call is the multi-exit class, but leaving that piece to the original chunk is
   always safe (the row before it hands over a pc, and a pc with no row runs the recompiled code). The
   triage's top of the queue: **`fn_80219F84` 114 clean pieces of 121, `gx_drawScreenQuad` 112 of 119,
   `fn_800AE568` 60 of 65, `fn_800AAE2C` 49 of 49 (594 instructions), `fn_800AB774` 47 of 50,
   `layout_drawPane` 46 of 51, `fn_80073A6C` 46 of 51** (`fn_80095300` 28 of 31 and `fn_800CE6E0` 13 of 20 are
   now taken — AP-CV — so the triage list moves down).
   `--plan <pc> --asm --rows`, then `--check-rows`, then one gate run per ~20-30 rows (~4-5 min; a row
   change is ~33 s). Still priced and unwritten: `task_lookupTagIndex` (2 pieces / 80 instructions of
   unrolled search), `sys_copyString` / `talk_parseDialogue` / `talk_parseQuotedString` (MSL string
   tagging: `rlwinm.` bit-30 tests, `mem_read8`-heavy), `cam_initTrajectoryParams` (6 pieces, one MERGE).
3. **THE 62 BLOCKED FUNCTIONS** — an in-chunk callee that calls OUT of the chunk: the original's block
   ends MID-CALLEE, so the next piece must be keyed INSIDE another function. This is the only structural
   gap left (`tls_native_guest_call` refuses them with `INLINE-LEFT-CHUNK`), and the triage's `dirty`
   column prices it per function.
4. **The 77 indirect callers** (`bctrl`/`bctr`): a `pc` row whose body returns a `ctr`-derived target, with
   the oracle told to stop there. Measure before building it.
5. **The paired-single layer, exported**: `extend_f32_bits`, `ps_muls0`, `ps_madds0` (+tie correction),
   `psq_store_value`, `fres` as host functions (core patch + `port/psq.h`). `0x800B4390` is held for
   copying ~150 lines of `cpu.c` to be bit-equal. NOTE: plain type-0 `psq_l`/`psq_st` round-trip through
   `mem_read32`/`mem_write32` today (only the *denormal flush on store* differs), so a function whose psq
   pair is a spill is migratable now — `save_parseSlotStats` did exactly that and passed.
6. **Phase 1's link target** (still absent): link the 990 compiled units with `main` + SDK shims and reach
   a native boot frame. `python tools/port_build.py --endian-scan`: 288 of 990 units pun guest memory 996
   times with zero explicit `be*` calls — that is the retrofit list.
7. **The continuation-piece probe gap** (AP-CS §5, optional): `fn_8071C420` migrates and its gate passes,
   but its last piece cannot be checked because the oracle chains into the caller. A probe that can be told
   the frame-restored return pc (a per-row "this piece returns the caller's lr" flag plus the piece's own
   dispatch pc, or a one-block credit) would revive it and the rest of its class.

## Traps (all measured)

* **A CONTINUATION PIECE'S FRAME IS NOT DEAD MEMORY** (AP-CU §3 — the batch's one body defect). The probe
  excludes `[sp_lo, sp_entry)` and the caller's linkage area, but a continuation piece is dispatched with
  `r1` already AT the frame, so `[frame, frame+N)` lies ABOVE `entry_sp` and every frame byte is compared.
  Reproduce every `stw`/`stfd`/`stb` the piece makes to its own frame, even when only the body reads them.
  An ENTRY piece's frame *is* below `entry_sp` and is excluded — which is why the mistake survived three
  sessions and cost one gate run (938 379 differing bytes, then 0).
* A same-chunk `bl` is a GOTO, not a dispatch — the body calls `tls_native_guest_call`, never a piece, and
  the callee's native row is deliberately NOT called. Unconditional call sites are what make a mechanism
  provable: `cmpr_encodeTexture`'s first site fired **64 859** times, its second (behind `cmpwi r0,0`)
  **zero**.
* **A BYTE ACCESS MUST BE `mem_read8`/`mem_write8`.** `(u8)mem_read32(cpu, ea)` reads the MOST SIGNIFICANT
  byte of the big-endian word at `ea`, not the byte at `ea`. Every `lbz`/`stb` routine is this class.
* **`rlwinm rD,rS,SH,0,31` is a ROTATE.** Write `tls_rotl32`. Ranges with a partial mask (`0,29` / `0,27` /
  `31,31` / `16,20`) are shifts/masks and C's `<<`/`>>`/`&` are exact — read the MASK the emitter prints,
  not the field numbers: `rlwinm r8,r6,8,16,20` is `(x >> 3) << 11` (mask `0x0000F800`).
* A piece is not a range of instructions. `--plan` prints `BRANCH … MERGE` when a branch lands on another
  piece's entry (run that path INLINE, duplicate the epilogue: handing the pc over adds a dispatch the
  original never spent) and `BRANCH … CROSS` when it jumps past the continuation to a path with a
  DIFFERENT call (**not expressible** — one row has one 6th column). Skip that piece; the original chunk
  runs it.
* **The staged-int idiom** (`lis 0x43300000` + `xoris` + `stw`/`lfd`/`fsubs`) is `(f32)(s32)x`. A PowerPC
  single-precision op keeps the double OPERANDS and rounds the RESULT (if it rounded the operands first
  the idiom could not work at all), so write it as one helper and read the pool constant from guest memory
  (`r28+5832`), not as an assumed `2^52 + 2^31`.
* A piece whose CALLER is in the same chunk needs the piece probe (`tls_native_probe_piece` stops at the
  dispatch lr). A CONTINUATION piece cannot use it — that gap is item 7.
* The charge must be EXACT. Real `ctx->downcount`, `s.lr = TLS_ORACLE_LR`, stop at the sentinel, at the
  row's boundary pc, at a chunk exit, or (pieces) at the dispatch lr. A clean piece charges **zero**
  blocks — measured three times: 27 piece rows at a digit-identical `[NativeCharge]` (AP-CU §5), 9 rows at
   **zero** blocks (AP-CW §2), and 41 rows at **+52 542** only because one carries an in-block call whose
   callee yields twice per call (AP-CV §3).
* The caller's linkage area `[sp_entry, sp_entry+8)` and the callee's frame `[sp_lo, sp_entry)` are
  excluded from the store comparison. Without the first, EVERY `bl` caller fails `MISMATCH-MEM` on 4 bytes
  per call. `port/native/*.c` compiles with `-ffp-contract=off`; a float ARGUMENT goes through
  `cpu->fpr[]` as `(f64)value`; `stfd`/`lfd` need `mem_write64`/`mem_read64`.
* Argument lists are a contiguous prefix of r3.. and may mix int/float: `u32,u32,f32` = r3, r4, f1. A
  register outside r3.. (r2, r11, r12) is read/written through `cpu->gpr[]` — and a continuation piece
  reads the callee-saved registers its predecessor left, with `args none`.
* **Sandbox**: generated files under `recomp/` (`tls_native_decls.h`, `tls_native_cases.inc`,
  `tls_repl_gate_table.inc`) can become unwritable ("Access is denied") because they carry no integrity
  label; `Move-Item` to `build/` works where `Remove-Item` does not, and the generator recreates them with
  the right label. If a build cannot regenerate one, move it aside before believing a compile error.
* A failure names its pc in `[NativeCheck]` (MISMATCH, MISMATCH-MEM, MISMATCH-PC, MISMATCH-LR,
  NON-RAM-STORE, INLINE-LEFT-CHUNK, INLINE-RUNAWAY) — bisect by commenting rows out. A gate run is
  ~4-5 min, a row change ~33 s (the 459 chunks do NOT rebuild on a `recomp/*.h` change; only touching
  `tools/DolRecomp/src/cpu/*.c|h` costs the full rebuild).
* The gate's internal call population is NOT bit-deterministic, its references are. Compare per-row counts
  (`[NativePiece]`, `[NativeInline]`, `[NativeMem]`, the histogram), never just the total — the earliest batch's
  per-row diff against `logs_ap/gate_batch9.log.a1` is the evidence that no pre-existing row moved.
* A row can run without taking the path you care about: read `[NativeInline]`'s per-pc lines before
  claiming a mechanism. A same-chunk CALLER never dispatches the callee's row (the original goto runs it
  inline), so continuation counts exceed the entry piece's by a few percent — not a defect (AP-CS §5).
* Carried: `--blocks 0` means UNLIMITED; a charged run measures behaviour, not speed; performance with
  charging off runs different content; `[FrameSplit]` figures are per frame; cave totals are not comparable
  across sessions; the gate's handover must be 1 680; a second agent has been seen in this checkout — if
  `git status` shows files you did not edit, stop.

## Definition of done for the session

One batch of **≥ 25 rows** from the remaining expressible functions (or the whole `dirty`-filtered set
of a many-piece function), gate-accepted with `--check-rows` clean, one gate PASS under
`TLS_NATIVE_CHARGE=1;TLS_NATIVE_CHECK=1`, **zero `[NativeCheck]` of every kind**, `[NativeMem] … 0
differing byte(s)`, the references unchanged (handover 1 680, popup `A81F3E35…`, content `54CB46BD…`,
save 1 348 992 / 29 344 B), a binary hash in `logs_ap/exe_batch<N>.sha256`, and **every new row dispatched
at least once** (quote the `[NativePiece]` per-pc lines). Plus one of: the charge-counter question
(item 1) resolved, the first `blocked` function broken open (item 3), or the indirect class measured
(item 4). Leaves, tail calls, cross-chunk `bl` callers, in-block calls and the store-carrying in-block call
are all **done**; the expressible queue and the multi-exit manifest form AP-CT §4 names are what stand
between the vehicle and the queue.
