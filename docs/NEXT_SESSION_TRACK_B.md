# TRACK B — NEXT SESSION (paste as the first message of the session)

> Previous brief: `git log --oneline -- docs/NEXT_SESSION_TRACK_B.md`. Read `DEEPSEEK_HARNESS_HANDOVER.md`
> §5c.46 **AP-CR** before anything else — it is the in-block call you are inheriting, it is accepted end
> to end, and it corrects the call wall's arithmetic (the "248 in-chunk callers" were 83, and the split
> class is 161 functions, not 31).

You are **Track B** (native PC port) for *Project The Maybe(Not) Last Story*. Workspace
`G:\Program\Project The Maybe(Not) Last Story`, branch `track-b`. Track A (decompilation) reports from a
line this repo cannot see — see the "Track A" row of the state table and `docs/TRACK_A_AGENT.md` for the
split and the host lock.

**The destination is a native x86-64 build from decompiled C**, not a faster static-recompilation
runtime. The runner is the vehicle; every migrated function is verified by the gate.

## Read in this order

1. `docs/NATIVE_PORT_PLAN.md` — the plan, the arithmetic, the phases.
2. `DEEPSEEK_HARNESS_HANDOVER.md` §5c.46 **AP-CR** — the in-block call (`tls_native_guest_call`), the
   corrected classification of the 400-function slice, `--check-rows`, the negative test, and the
   composition row set.
3. **AP-CQ** — the continuation split (the 6-column `pc` row, the linkage-area exclusion,
   `tls_native_verify_piece`) whose numbers AP-CR corrects.
4. **AP-CP** — tail calls, `tls_native_probe_tail`. **AP-CO** / **AP-CL** — batch 2 / the pilot, the
   exact charge (the sentinel oracle, not the clamp). **AP-CK** — the store journal/rollback/comparison.
   **AP-CI** / **AP-CG** — the vehicle and the coverage numbers.
5. `.agents/skills/recomp-debugging.md`.
6. `docs/TRACK_A_PILOT.md` — the body shape Track A writes, **now including the in-block call**.

## State you inherit (verify, do not trust)

| | |
|---|---|
| runner | built from the committed sources, `sha256 7D2CF86D…` (`logs_ap/exe_inblock2.sha256`); **`66` manifest rows**. Everything AP-CQ had, plus `tls_native_guest_call` (the in-block callee), `[NativeInline]` evidence, the whole-function `MISMATCH-LR` invariant, and a `[NativePiece]` summary that names which piece pcs ran and how often |
| gate | **PASS attempt 1** with `TLS_NATIVE_CHARGE=1;TLS_NATIVE_CHECK=1;TLS_NATIVE_SELFTEST=1`: handover **1 680**, popup `A81F3E35…`, content `54CB46BD…`, luma 89.89 / 38.20, save 1 348 992 / 29 344 B, zero `[NativeCheck]`, `[NativeMem] 497 284 084 bytes compared, 0 differing`, `[NativeCharge] 38 749 498 blocks` over 17 261 942 native calls, `[NativePiece] 4 381 266 checked, 0 wrong pc, 0 wrong lr`, `[NativeInline] 175 030 in-block guest call(s), 3 521 542 dispatch(es) absorbed` (`logs_ap/gate_inblock2.log.a1`). A vehicle-only control run reproduced AP-CQ **digit for digit** before any row was added (`logs_ap/gate_vehicle_cr.log.a1`, `38 214 744` / `469 746 024 / 0` / `3 263 160`) |
| natives | **66 rows, all accepted**: 2 protocol-era, 31 pilot, 19 Track A, 3 tail calls, 7 piece rows (3 splits), **1 in-block row** (`0x800A09D0`, the mechanism) and **3 mixed rows** (`fn_8007A36C`: 2 cross-chunk calls split + 1 in-block call inside piece 1). `[NativePiece]` shows `0x8007A36C`/`0x8007A380`/`0x8007A40C` at **372 702 calls each** — exactly paired |
| manifest | `port/native/manifest.tsv`: the store rule, the sentinel-oracle rule, the `pc`/tail-call rule (5th column), **THE CONTINUATION SPLIT** (6th column; 4-column last piece), **THE IN-BLOCK CALL** (a same-chunk `bl` is NOT a piece — the body calls `tls_native_guest_call`) |
| tooling | `tools/port_split_bl.py` **rewritten this session to read the code the recompiler EMITTED**, not the assembly operands: `--plan <name> [--asm] [--rows]` (piece table + the in-block calls a body must make), `--list N`, `--classify` (the corrected table), **`--check-rows`** (audits every manifest row against the emitted code: a body missing an in-block call, or a piece boundary in the same chunk, FAILS) |
| held back | `port/decompiled/HOLD.txt` — 6 pcs with reasons (`0x80234C84`, `0x8009A018`, `0x801F0544`, `0x800B4390`, `0x800B543C`, `0x800A05FC`); `--integrate` skips them and prunes any body without a row. `0x800A05FC` is now expressible IN PRINCIPLE but its tail target (`atn_Anim_evalNodeTransform`) calls out of the chunk, so it stays held (AP-CR §1/§6) |
| core | `tools/DolRecomp/` is git-ignored; patches 0001 + 0002 + 0003 reproduce it byte for byte. **Not touched** |
| DLL | `D3F7E31D…` (`G:/Program/aurora-spike/build2/libtls_aurora_live.dll`), untouched |
| control band | frame 300 CPU **10.17-18.86 ms** across this session's runs; always quote the run's own Gfx time (measured pairs: 10.17 ms CPU / 16.65 Gfx on a quiet host; 18.86 / 20.99 when the host carried a build). The session-start control is `logs_ap/perf/base_next6.log` |
| call wall | **400 game functions with a generated chunk** in the 99 % slice, classified from the EMITTED code: **71 leaf**, **169 split** (8 tail-only + **161 real multi-piece splits = 2 157 pieces**), **8 inline** (one in-block body), **13 mixed** (pieces + an in-block call), **62 blocked** (an in-chunk callee that leaves the chunk), **77 indirect**. Expressible today: **190**, of which 18 split + 1 inline + 3 mixed already have rows |
| executed code | 3 664 functions / 1.98 MB; the top 47 are 80 % of dispatches (`logs_ap/coverage.tsv`) |
| Track A | hands over **files** (no pushes, no writes into the live worktree) from its own line: `G:\Program\TrueEnding-TrackA\build\port_batch{,2}\`; treat the hash as provenance only — the bodies absorb because they compile here and the gate accepts them |

## Do first — one control run

```
pwsh -NoProfile -File logs_ap\perf\cadence_run.ps1 -Tag base_next7 -Frames 900
```

Expect **frame 300 CPU ~10-14 ms** on a quiet host, and read the pair (this session: 10.17 CPU / 16.65
Gfx). Take `logs_ap/HOST.lock` before any run (`track-b-<what> <utc>`) and delete it after; one
`tls_runner` at a time. A 900-frame run reports `mode=STALL` spuriously and cannot reach handover 1 680 —
and it does **not** reach the gauge/scenario band, so a row that only runs there shows no evidence: use
the gate.

## Next work, in order

1. **BATCH THE 190 EXPRESSIBLE FUNCTIONS.** 172 of them have no row: 161 real splits (2 157 pieces) + 8
   inline + 10 mixed + partial ones. Order by dispatch weight (`logs_ap/coverage.tsv`) and by size.
   `python tools/port_split_bl.py --list 40` and `--plan <name> --asm --rows` give the piece table, the
   row templates and the in-block calls a body must make; write the bodies in `port/native/` (or
   `port/decompiled/` + `python tools/port_pilot.py --absorb`), then **`--check-rows`**, then one gate
   run per ~30 rows (~4-5 min on this host; a row change is ~33 s).
2. **THE STORE-CARRYING IN-BLOCK CALL IS STILL UNOBSERVED.** `fn_8007A36C`'s in-block call sits behind a
   data-dependent branch the gate's data never takes (AP-CR §5), so "the journal covers the CALLEE's
   stores" is proven by construction only. `cmpr_encodeTexture` (0x80069288, 468 B, inline, two
   UNCONDITIONAL in-block calls, `cmpr_encodeBlock` storing a 32-byte block per call) is the named test;
   `--plan 0x80069288 --asm --rows` prints the site list. `fn_80219F84`… avoid: 121 pieces.
3. **THE 62 BLOCKED FUNCTIONS** — an in-chunk callee that calls OUT of the chunk. The original's block
   ends mid-callee, so the next piece must be keyed INSIDE another function (a continuation that lands
   in a callee's middle). This is the one part of AP-CQ's design (a) that is genuinely unbuilt, and it is
   now the only structural gap: `tls_native_guest_call` refuses these loudly (`INLINE-LEFT-CHUNK`), and
   `--classify` counts them.
4. **THE 77 INDIRECT CALLERS** (`bctrl`/`bctr`): the exit is data-dependent. Cheapest real progress: a
   `pc`-row form whose body returns `cpu->ctr & ~3`-derived target with the oracle told to stop there —
   measure before building it.
5. **The paired-single layer, exported** (unchanged): `extend_f32_bits`, `ps_muls0`, `ps_madds0` (+tie
   correction), `psq_store_value`, `fres` as callable host functions (core patch + `port/psq.h`).
   `0x800B4390` is held for copying ~150 lines of `cpu.c` to be bit-equal.
6. **Phase 1's link target** (still absent): link the 990 compiled units with `main` + SDK shims and
   reach a native boot frame. `python tools/port_build.py --endian-scan`: 288 of 990 units pun guest
   memory 996 times with zero explicit `be*` calls — that is the retrofit list.

## Traps (all measured)

* **A same-chunk `bl` is a GOTO, not a dispatch.** It compiles to `ctx->lr = <cont>; goto label_<callee>;`
  — the callee ran INSIDE the caller's block, so cutting there would add two dispatches the original
  never spent, and the oracle cannot stop mid-block. The body calls `tls_native_guest_call(cpu, <callee>)`
  instead; it runs the generated chunk at the callee pc in the caller's own block, restores `lr` and
  `downcount`, and charges **nothing** (the oracle's guard already counts the yields, because the oracle
  re-dispatches them the same way).
* **A body with an in-block call must build its frame in GUEST MEMORY** (`stwu`, `mflr`+`stw`, `stmw`) and
  restore r24..r31 + lr from it in the epilogue: a callee is dispatched with r1 on that frame. It must
  also include `recomp/tls_native_decls.h` for the declaration, and must **not** call the callee's native
  row (the reference ran the ORIGINAL code in-block).
* **Read the emitted code, not the assembly operands.** The emitter prints a local `b` and a call the same
  way; the distinguishing fact is the emitted transfer, and for a `goto label_<t>` whose target is outside
  the function's symbol extent, the extent itself. `--classify`/`--plan` do this for you now; do not
  hand-classify from the comment stream (that is how the "248" happened).
* **`--check-rows` before every batch.** A row whose body is missing an in-block call, or a piece boundary
  in the same chunk, is a build-time error, not a gate discovery.
* **The charge must be EXACT.** The oracle runs with the real `ctx->downcount` and `s.lr = TLS_ORACLE_LR`,
  stopping when the run leaves the function's chunk (or at the row's explicit boundary pc). Do not
  reintroduce AP-CJ's clamp. A split piece charges **its own guard and nothing else**; the accepted split's
  `[NativeCharge]` total is unchanged to the digit (AP-CR §5: three new pieces, `38 749 498` before and
  after, calls +`3 × 372 702`).
* **A `pc` row's result is a pc, not r3** (`tls_native_verify_piece`); a whole-function row's `ctx->lr`
  must still be the caller's lr (`MISMATCH-LR`, new this session, non-vacuous by the negative test).
* **The caller's linkage area `[sp_entry, sp_entry + 8)` and the callee's frame `[sp_lo, sp_entry)` are
  dead memory**, excluded from the store comparison. Without the first, EVERY `bl` caller fails
  `MISMATCH-MEM` on 4 bytes per call.
* **A store migration is only sound because the oracle's writes are rolled back**, and stores must be
  MEM1/MEM2: `NON-RAM-STORE` refuses the run. `JOURNAL-OVERFLOW` (32 768 stores in one call) stops the
  run rather than measuring corrupt memory.
* **`port/native/*.c` compiles with `-ffp-contract=off`.** Use `fmaf(...)` where the asm has `fmadds`.
  `lfs`/`stfs` round-trip exactly (store the loaded word with `mem_write32`); only an ARGUMENT goes
  through `cpu->fpr[]`.
* **Argument lists are a contiguous prefix of `r3..`** and may mix int/float: `u32,f32,u32` = r3, f1, r4.
  A register outside `r3..` (r2, r11, r12) is read/written through `cpu->gpr[]`.
* **Never put a row on a pc `recomp/replacements.c` answers** (`--integrate` prints `SKIP`), and
  `port/decompiled/HOLD.txt` is the hold list.
* **A failure names its pc in `[NativeCheck]`** (`MISMATCH`, `MISMATCH-MEM`, `MISMATCH-PC`,
  `MISMATCH-LR`, `NON-RAM-STORE`, `INLINE-LEFT-CHUNK`, `INLINE-RUNAWAY`) — bisect by commenting rows
  out. A gate run is ~4-5 min, a row change ~33 s (the 459 chunks do NOT rebuild on a `recomp/*.h`
  change; only touching `tools/DolRecomp/src/cpu/*.c|h` costs the full rebuild).
* **The gate's internal call population is NOT bit-deterministic, its references are.** Three runs of the
  same sources gave `[NativeCharge]` 38 214 744, 38 214 744 and 38 202 606 in AP-CQ (56 calls of ONE
  pre-existing row). Compare **per-row counts** (`[NativePiece]`, `[NativeInline]`, `[NativeMem]`, the
  histogram) across runs. A wrong body moves the totals AND the references (AP-CR §8).
* **A row can run without ever taking the path you care about**: `0x8007A380` was dispatched 372 702
  times and its in-block call fired ZERO — check `[NativeInline]`'s per-pc lines before claiming a
  mechanism is proven. `0x800C08F0` is dispatched 0 times in 900 frames and 12 822 in the gate's 3 520.
* Carried: `--blocks 0` means UNLIMITED; a charged run measures behaviour, not speed; performance with
  charging off runs different content; `[FrameSplit]` figures are per frame; cave totals are not
  comparable across sessions (quote interleaved pairs); the gate's handover must be **1 680**; a second
  agent has been seen in this checkout — if `git status` shows files you did not edit, stop.
* **The sandbox (measured this session)**: `pwsh` runs at Windows **Low** integrity, and `tools/` +
  `recomp/` were the only workspace directories whose inherited write grant was missing (every write
  there failed with "Access is denied" while `logs_ap/`, `port/`, `build/` worked). If it recurs, the
  build cannot regenerate `recomp/tls_native_cases.inc` — fix the directory grant before believing a
  build error.

## Definition of done for the session

**One batch of ≥ 20 rows from the 161 splittable + 8 inline + 13 mixed functions, gate-accepted**, with
`--check-rows` clean, one gate PASS under `TLS_NATIVE_CHARGE=1;TLS_NATIVE_CHECK=1`, zero `[NativeCheck]`
of every kind, `[NativeMem] 0 differing byte(s)`, the references unchanged — **and** the store-carrying
in-block call OBSERVED (item 2), so the last claim AP-CR states by construction is measured. Leaves are
done, tail calls are done, cross-chunk `bl` callers are done, in-block calls are done; the 62 blocked
functions and the 77 indirect ones are what stand between the vehicle and the queue.
