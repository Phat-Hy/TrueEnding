# TRACK B — NEXT SESSION (paste as the first message of the session)

> Previous brief: `git log --oneline -- docs/NEXT_SESSION_TRACK_B.md`. Read `DEEPSEEK_HARNESS_HANDOVER.md`
> §5c.46 **AP-CT** before anything else — it is the batch you are inheriting (95 rows, accepted),
> and with **AP-CS** it records the four things the gate taught that the planner could not: a ROTATE,
> a MERGE, a piece whose caller lives in its own chunk (`tls_native_probe_piece`), and the multi-exit
> piece the manifest still cannot express.

You are **Track B** (native PC port) for *Project The Maybe(Not) Last Story*. Workspace
`G:\Program\Project The Maybe(Not) Last Story`, branch `track-b`. Track A (decompilation) reports from a
line this repo cannot see — see the "Track A" row of the state table and `docs/TRACK_A_AGENT.md` for the
split and the host lock.

**The destination is a native x86-64 build from decompiled C**, not a faster static-recompilation
runtime. The runner is the vehicle; every migrated function is verified by the gate.

## Read in this order

1. `docs/NATIVE_PORT_PLAN.md` — the plan, the arithmetic, the phases.
2. `DEEPSEEK_HARNESS_HANDOVER.md` §5c.46 **AP-CS** — the batch, the MERGE hazard, the rotate bug,
   `tls_native_probe_piece`, and the one residual refusal.
3. **AP-CR** — the in-block call (`tls_native_guest_call`) and the corrected classification of the
   400-function slice. **AP-CQ** — the continuation split. **AP-CP** — tail calls. **AP-CO / AP-CL** —
   the exact charge. **AP-CK** — the store journal. **AP-CI / AP-CG** — the vehicle and coverage.
4. `.agents/skills/recomp-debugging.md`.
5. `docs/TRACK_A_PILOT.md` — the body shape Track A writes, including the in-block call and the
   rotate/merge rules.

## State you inherit (verify, do not trust)

| | |
|---|---|
| runner | built from the committed sources, `sha256 ADBA71D2…` (`logs_ap/exe_batch9.sha256`); **`95` manifest rows**, `--check-rows` clean at 95/95. Everything AP-CR/AP-CS had, plus `[NativePiece]`'s list raised to 64 rows and `[NativeInline]`'s to 32 (the 16-slot cap silently hid every piece past the sixteenth once the batch passed 16) |
| gate | **PASS attempt 1** with `TLS_NATIVE_CHARGE=1;TLS_NATIVE_CHECK=1;TLS_NATIVE_SELFTEST=1`: handover **1 680**, popup `A81F3E35…`, content `54CB46BD…`, luma 89.89 / 38.20, save **1 348 992 / 29 344 B**, zero `[NativeCheck]`, `[NativeMem] 511 533 420 bytes compared, 0 differing`, `[NativeCharge] 40 602 903 blocks` over 20 734 984 calls, `[NativePiece] 7 878 476 checked, 0 wrong pc, 0 wrong lr`, `[NativeInline] 199 198 in-block calls absorbing 3 545 710 dispatches` (`logs_ap/gate_batch9.log.a1`) |
| natives | **95 rows, all accepted**: 2 protocol-era, 31 pilot, 19 Track A, **11 tail calls**, **24 piece rows (10 splits)**, 1 in-block row (`0x800A09D0`), 3 mixed rows (`fn_8007A36C`). AP-CS added 17 (4 tail-only + 5 continuation splits), AP-CT added 12 (`fn_800B33A8` = **8 rows from 43 instructions**, all dispatched 6 693 times; `save_computeCrc32` = 2; `fn_800C0A50` = 2, 15 instructions, the smallest MERGE case) |
| manifest | `port/native/manifest.tsv`: the store rule, the sentinel-oracle rule, the `pc`/tail rule (5th column), **THE CONTINUATION SPLIT** (6th column), **THE IN-BLOCK CALL** (a same-chunk `bl` is not a piece), and the **HELD note for `fn_8071C420`** (migrates, gate passes, cannot be CHECKED — see AP-CS §5) |
| tooling | `tools/port_split_bl.py`: `--plan <name> [--asm] [--rows]` (piece table off the EMITTED code + the in-block calls + **BRANCH … MERGE/CROSS/OUT** hazards), `--list N`, `--classify`, **`--check-rows`** (a row missing an in-block call, or a piece boundary in the same chunk, FAILS) |
| held back | `port/decompiled/HOLD.txt` — 6 pcs (`0x80234C84`, `0x8009A018`, `0x801F0544`, `0x800B4390`, `0x800B543C`, `0x800A05FC`); plus `port/native/HELD_fn_8071C420.c.txt` (the continuation-piece refusal, AP-CS §5) |
| core | `tools/DolRecomp/` is git-ignored; patches 0001 + 0002 + 0003 reproduce it byte for byte. **Not touched** |
| DLL | `D3F7E31D…` (`G:/Program/aurora-spike/build2/libtls_aurora_live.dll`), untouched |
| control band | frame 300 CPU **10.17-18.86 ms** across this session's runs; always quote the run's own Gfx time. Session-start control: `logs_ap/perf/base_next6.log` (10.17 CPU / 16.65 Gfx) |
| call wall | **400 game functions with a generated chunk** in the 99 % slice, classified from the EMITTED code: **71 leaf** (54 with rows), **169 split** = 8 tail-only (all done) + 161 real splits = 2 157 pieces, **8 inline**, **13 mixed**, **62 blocked**, **77 indirect**. **Expressible: 190, of which 41 have rows** |
| executed code | 3 664 functions / 1.98 MB; the top 47 are 80 % of dispatches (`logs_ap/coverage.tsv`) |
| Track A | hands over **files** (no pushes, no writes into the live worktree) from its own line: `G:\Program\TrueEnding-TrackA\build\port_batch{,2}\`; treat the hash as provenance only — the bodies absorb because they compile here and the gate accepts them |

## Do first — one control run

```
pwsh -NoProfile -File logs_ap\perf\cadence_run.ps1 -Tag base_next7 -Frames 900
```

Expect **frame 300 CPU ~10-14 ms** on a quiet host, and read the pair (this session: 10.17 CPU / 16.65
Gfx). Take `logs_ap/HOST.lock` before any run (`track-b-<what> <utc>`) and delete it after; one
`tls_runner` at a time. A 900-frame run reports `mode=STALL` spuriously, cannot reach handover 1 680,
and **does not reach the band where most rows run** — use the gate for evidence.

## Next work, in order

1. **BATCH THE 149 REMAINING EXPRESSIBLE FUNCTIONS.** Sort by **pieces ÷ instructions** — the
   many-piece functions are the cheapest rows in the queue (AP-CT: 8 rows from 43 instructions, all
   eight dispatched 6 693 times). `python tools/port_split_bl.py --list 40` and `--plan <name> --asm
   --rows` print the piece table, the row templates, the in-block calls and the hazards; write the
   bodies in `port/native/`, run **`--check-rows`**, then one gate run per ~20 rows (~4-5 min; a row
   change is ~33 s). The families AP-CT priced and did not write: `fn_80075F58` and
   `seq_stepPlaybackTimer` (9 pieces each, both the u32→double staging idiom `lis 0x43300000` +
   `xoris` + `lfd`/`fsubs` — write ONE helper first), `task_lookupTagIndex` (2 pieces / 80
   instructions of unrolled search), `sys_copyString` / `talk_parseDialogue` /
   `talk_parseQuotedString` (MSL string-tagging: `rlwinm.` bit-30 tests, `mem_read8`-heavy),
   `cam_initTrajectoryParams` (6 pieces, one MERGE).
2. **THE STORE-CARRYING IN-BLOCK CALL IS STILL UNOBSERVED** (AP-CR §5). `fn_8007A36C`/`fn_8007A41C`
   both put their in-block call behind a data-dependent branch the gate's data never takes.
   `cmpr_encodeTexture` (0x80069288, 468 B, inline, two UNCONDITIONAL in-block calls, `cmpr_encodeBlock`
   storing a 32-byte block per call) is the named test; `--plan 0x80069288 --asm --rows` prints the
   sites. Avoid `fn_80219F84` (121 pieces).
3. **THE 62 BLOCKED FUNCTIONS** — an in-chunk callee that calls OUT of the chunk: the original's block
   ends MID-CALLEE, so the next piece must be keyed INSIDE another function. This is the only structural
   gap left (`tls_native_guest_call` refuses them with `INLINE-LEFT-CHUNK`).
4. **The 77 indirect callers** (`bctrl`/`bctr`): a `pc` row whose body returns a `ctr`-derived target,
   with the oracle told to stop there. Measure before building it.
5. **The paired-single layer, exported**: `extend_f32_bits`, `ps_muls0`, `ps_madds0` (+tie correction),
   `psq_store_value`, `fres` as host functions (core patch + `port/psq.h`). `0x800B4390` is held for
   copying ~150 lines of `cpu.c` to be bit-equal — and every body in the batch that touches
   `psq_l`/`psq_st` needs it (`--list` filters them out today).
6. **Phase 1's link target** (still absent): link the 990 compiled units with `main` + SDK shims and
   reach a native boot frame. `python tools/port_build.py --endian-scan`: 288 of 990 units pun guest
   memory 996 times with zero explicit `be*` calls — that is the retrofit list.
7. **The continuation-piece probe gap** (AP-CS §5, optional): `fn_8071C420` migrates and its gate
   passes, but its last piece cannot be checked because the oracle chains into the caller. A probe that
   can be told the frame-restored return pc (a per-row "this piece returns the caller's lr" flag plus
   the piece's own dispatch pc, or a one-block credit) would revive it and the rest of its class.

## Traps (all measured)

* **A same-chunk `bl` is a GOTO, not a dispatch** — the body calls `tls_native_guest_call`, never a
  piece, and the callee's native row is deliberately NOT called (the reference ran the original body).
* **A BYTE ACCESS MUST BE `mem_read8`/`mem_write8`.** `(u8)mem_read32(cpu, ea)` reads the MOST
  SIGNIFICANT byte of the big-endian word at `ea`, not the byte at `ea`; the staged-byte and
  string-tagging routines are all `lbz`/`stb` and a cast silently reads the wrong byte.
* **`rlwinm rD,rS,SH,0,31` is a ROTATE, not a shift.** A body that writes `x << SH` is wrong whenever
  bits leave the top; the gate named it as `MISMATCH-PC` plus one missing store. Ranges with a partial
  mask (`0,29` / `0,27` / `31,31`) are shifts/masks, and those ARE fine as C shifts.
* **A piece is not a range of instructions.** `--plan` prints `BRANCH … MERGE` when a branch lands on
  another piece's entry: the body must run that path INLINE (duplicate the epilogue), because handing
  the pc over adds a dispatch the original never spent. A branch PAST the continuation to a DIFFERENT
  call (`BRANCH … CROSS`, e.g. `dtor_80084684`) is NOT expressible: one row has one 6th column, so a
  piece with two callees and two continuations cannot say which lr it means. Refused, not measured.
* **A piece whose CALLER is in the same chunk needs the piece probe.** `tls_native_probe_piece` stops
  the oracle when the run comes back to the dispatch lr — for an ENTRY piece that is the caller's
  return address, and without it the oracle chained into the caller and charged 3 blocks per call
  (387 047 calls in one run; the pictures moved). A CONTINUATION piece cannot use it: its dispatch lr
  is the callee's return address, so that gap is still open (item 7).
* **The charge must be EXACT.** Real `ctx->downcount`, `s.lr = TLS_ORACLE_LR`, stop at the sentinel, at
  the row's boundary pc, at a chunk exit, or (pieces) at the dispatch lr. A split piece charges its own
  guard and nothing else; an in-block row charges the oracle's guard, which already counts the callee's
  yields.
* **The caller's linkage area `[sp_entry, sp_entry+8)` and the callee's frame `[sp_lo, sp_entry)` are
  dead memory**, excluded from the store comparison. Without the first, EVERY `bl` caller fails
  `MISMATCH-MEM` on 4 bytes per call.
* **A store migration is only sound because the oracle's writes are rolled back**; stores must be
  MEM1/MEM2 (`NON-RAM-STORE` refuses the run), and 32 768 stores in one call stops the run
  (`JOURNAL-OVERFLOW`) rather than measuring corrupt memory.
* **`port/native/*.c` compiles with `-ffp-contract=off`.** Use `fmaf` where the asm has `fmadds`;
  `lfs`/`stfs` round-trip exactly (store the loaded word with `mem_write32`); a float ARGUMENT goes
  through `cpu->fpr[]`, and `stfd`/`lfd` need `mem_write64`/`mem_read64`.
* **Argument lists are a contiguous prefix of `r3..`** and may mix int/float: `u32,u32,f32` = r3, r4,
  f1. A register outside `r3..` (r2, r11, r12) is read/written through `cpu->gpr[]`.
* **Never put a row on a pc `recomp/replacements.c` answers** (`--integrate` prints `SKIP`), and the two
  hold lists are `port/decompiled/HOLD.txt` and the HELD note in `port/native/manifest.tsv`.
* **A failure names its pc in `[NativeCheck]`** (`MISMATCH`, `MISMATCH-MEM`, `MISMATCH-PC`,
  `MISMATCH-LR`, `NON-RAM-STORE`, `INLINE-LEFT-CHUNK`, `INLINE-RUNAWAY`) — bisect by commenting rows
  out. A gate run is ~4-5 min, a row change ~33 s (the 459 chunks do NOT rebuild on a `recomp/*.h`
  change; only touching `tools/DolRecomp/src/cpu/*.c|h` costs the full rebuild).
* **The gate's internal call population is NOT bit-deterministic, its references are.** Compare per-row
  counts (`[NativePiece]`, `[NativeInline]`, `[NativeMem]`, the histogram), never just the total. A
  wrong body moves the totals AND the pictures (AP-CS §3-§4).
* **A row can run without taking the path you care about**: `fn_8007A380` was dispatched 372 702 times
  and its in-block call fired ZERO. Check `[NativeInline]`'s per-pc lines before claiming a mechanism.
* **A same-chunk CALLER never dispatches the callee's row** (the original goto runs it inline): expect
  the continuation pieces' counts to exceed the entry piece's by a few percent, and do not read that as
  a defect (AP-CS §5).
* Carried: `--blocks 0` means UNLIMITED; a charged run measures behaviour, not speed; performance with
  charging off runs different content; `[FrameSplit]` figures are per frame; cave totals are not
  comparable across sessions; the gate's handover must be **1 680**; a second agent has been seen in
  this checkout — if `git status` shows files you did not edit, stop.
* **The sandbox (measured)**: `pwsh` runs at Windows **Low** integrity, and `tools/` + `recomp/` were the
  only workspace directories whose write grant was missing (every write failed "Access is denied" while
  `logs_ap/`, `port/`, `build/` worked). If a build cannot regenerate `recomp/tls_native_cases.inc`, fix
  the directory grant before believing a compile error.

## Definition of done for the session

**One batch of ≥ 25 rows from the 149 remaining expressible functions, gate-accepted**, with
`--check-rows` clean, one gate PASS under `TLS_NATIVE_CHARGE=1;TLS_NATIVE_CHECK=1`, zero `[NativeCheck]`
of every kind, `[NativeMem] 0 differing byte(s)`, the references unchanged (`handover 1 680`, popup
`A81F3E35…`, content `54CB46BD…`, save 1 348 992 / 29 344 B) — **and** the store-carrying in-block call
OBSERVED (item 2), so the last claim AP-CR states by construction is measured. Leaves are done, tail
calls are done, cross-chunk `bl` callers are done, in-block calls are done; the 149-function batch, the
62 `blocked` and the 77 `indirect` are what stand between the vehicle and the queue, plus the
multi-exit manifest form AP-CT §4 names.
