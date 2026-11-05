# TRACK B — NEXT SESSION (paste as the first message of the session)

> Previous brief: `git log --oneline -- docs/NEXT_SESSION_TRACK_B.md`. Read `DEEPSEEK_HARNESS_HANDOVER.md`
> §5c.46 **AP-DN** first (§1–13; every paragraph is a measurement), then **AP-DM** (§1–16, but read §4 of
> this brief first: AP-DM §16's "one model's geometry not drawn" reading is WRONG), AP-DL, AP-DK, AP-DJ,
> AP-DI, AP-DH, AP-DG, AP-DF, AP-DE, AP-DD, AP-DC, AP-DB (§6, the indirect class), AP-CX §2, AP-CT §4,
> AP-CU, AP-CS §5, AP-CP.

You are **Track B** (native PC port) for *Project The Maybe(Not) Last Story*. Workspace
`G:\Program\Project The Maybe(Not) Last Story`, branch `track-b`. The destination is a native x86-64 build
from decompiled C, not a faster static-recompilation runner.

## The one-sentence state

**The frame-2 022 divergence is SOLVED and it was never a form defect: the emitter rendered a *wrapping*
`rlwinm` mask (`MB > ME`) as ZERO, which zeroed `atn_Model_drawMeshNode`'s node-flags word `r26`
(0x10 in the accepted state, 0x00 with the three rows) at 0x8009D740, so `gx_beginQuadBatch`'s first test
at 0x8007557C took the other branch and frame 2 022 lost a GX *state* block, not geometry. The mask fix is
landed and proven exhaustively (496 wrong (MB,ME) pairs before, 0 now; the accepted binary is unchanged and
re-proven at `2E6F9AE6…`); the 578-row AP-DM batch is **withdrawn** and must be re-emitted with the fixed
emitter and re-gated.**

## State you inherit (verify, do not trust)

| item | value |
|---|---|
| runner | 1 250 manifest rows, `port_row_evidence`/reconcile clean, binary **`2E6F9AE6…`** = the gated binary (`logs_ap/exe_batch26c.sha256`) |
| tree | `recomp/` at `HEAD` (instruments saved as `docs/apdm_tools/apdm_frame2022_instruments.patch`); only `tools/port_emit_pieces.py` (the mask fix) and new `docs/apdm_tools/` files differ from `HEAD` |
| AP-DM batch | 578 rows over 38 functions, bodies `build/apdm_held/` (39 files), spec `build/fns_apdm.txt`, canonical manifest `docs/apdm_tools/manifest_full.tsv` |
| the three held rows | 0x8009D5A8, 0x8009D62C, 0x8009D8C0 — **not installed**; 0x8009D58C / 0x8009D930 / 0x8009DCD0 stay out |
| the named defect | `rlwinm` mask wrapping bug → `r26` zeroed → `0x8009D740` body `& 0x00000000` vs chunk `& 0xFFFFFFFD`; also `0x8009D884` (`0,30,28` → `0xFFFFFFFB`) |
| the register evidence | `[NativePiece] 0x8009D5A8 167433 call(s) ** register file disagreed **`, `MISMATCH-REG gpr native=0 oracle=0x10`, `pc_end=80476170 pc_ok=1` (`logs_ap/regTraceB.log`) |
| frame 2 022 | A 1 759 250 B `fnv=AC30F11694E7A11D`, B 1 754 818 B `fnv=EF0BB7FDFFCD2B11`; 21 446 draws BOTH; first differing draw index 4095 = same geometry, 327 fewer state bytes |
| the branch | block `0x8007557C` (`gx_beginQuadBatch+0x6B4`): `rlwinm. r0,r26,0,0,30` + `bc 12,2,0x80075D74`; A r26=0x10 → falls through to `fn_800742C8` (lr 0x80075A74), B r26=0 → `GXClearVtxDesc` (lr 0x80075DCC) |
| instruments | `TLS_FIFO_DUMP=<frame>,<path>` (+ `.draws`), `TLS_FIFO_WR=<frame>,<path>`, `TLS_BLOCK_TRACE=<frame>,<path>`, `TLS_STATE_AT=<frame>,<pc1\|pc2>,<path>`, `TLS_MEM_HASH=<from>,<to>`, `TLS_REG_HASH=<from>,<to>` — all in the patch |
| diff tools | `docs/apdm_tools/fifo_dump_diff.py`, `fifo_wr_diff.py`, `seq_diff.py` |
| control band | last quiet reading CPU 11.92 / Gfx 18.83 ms (`logs_ap/perf/base_next20.log`) |
| emitters NOT landed | `addic` CA (XER 0x20000000 vs 0 on 320 183 calls of fn_800ED42C); the `lfs`→`ps1` fix IS in the emitter |
| held back | HOLD.txt 4 pcs; 0x800BF100 (9-cycle drain, 600/1 910 calls); 0x8046E55C / 0x804716B8 pruned |
| indirect (measured) | 4 201 355 indirect calls over 707 sites; 582 sites (82 %) took exactly ONE target; 60 pairs / 1 013 045 calls hit a target with a row |

## Do first — one control run, and believe it before anything else

```powershell
pwsh -NoProfile -File logs_ap\perf\cadence_run.ps1 -Tag base_next21 -Frames 900
```

Take `logs_ap/HOST.lock`, delete it after, one `tls_runner` at a time (`Get-Process` first). Frame 300 CPU
low teens ms, Gfx high teens. **A loaded host fakes EVERYTHING**: the accepted state read 1 680 / luma 38.20
quiet, then 720 / 780 / 660 with a white frame (luma 194.89) with `fifa15` running. Gfx ~50 ms or handover
720 → stop.

## Next work, in order

1. **Re-emit the AP-DM batch with the fixed emitter, and prove the fix reached every body.** Run
   `python build/reset_batch_rows.py`, copy the `docs/apdm_tools/` tools into `build/`, emit from
   `build/fns_apdm.txt`, then **grep every emitted body for `& 0x00000000u`: it must be 0**. Then the
   three-row check: install exactly 0x8009D5A8, 0x8009D62C, 0x8009D8C0 and run
   `native_check.ps1 -Frames 2075 -ExtraEnv "TLS_NATIVE_REGS=1;TLS_NATIVE_TRACE_PC=8009D5A8"` — r26 must
   agree, and **frame 2 022's hash must be A's own** (`AC30F11694E7A11D`, 1 759 250 B). That single hash is
   now the sharpest acceptance datum this project has for the batch.
2. **Then the full 578-row batch → gate.** If the references move, the frame-2 022 pair says immediately
   whether the mechanism is the same one or a new one.
3. **The remaining table defects, each with its own gate and hash:** `addic` CA (still unlanded, 320 183
   calls of fn_800ED42C affected), and — new — **the 165 accepted rows whose register file already
   disagrees** (`TLS_NATIVE_REGS=1`, 1 899 564 calls). That list is the same class as the mask bug and is
   the real AP-DM queue; triage it by *register* (the ps1/ps17 families are the known ps1 write path;
   gpr/cr/xer hits are new table defects like this one).
4. **The 582 one-target indirect sites** (AP-DB §6) — per-pc tables are 4 096 now; skip
   `atn_Task_executeChildren`'s 70-target site.
5. **Phase 1's link target** (`port_build.py --endian-scan`: 288 of 990 units).

## Reinstalling the batch (docs/apdm_tools/ → build/)

`normalise_manifest.py` → `toggle_pcs.py 8009D5A8,8009D62C,8009D8C0` → `bisect_step.py <tag>`.
**`toggle_pcs.py` alone gives 1 257 rows, not 1 253**: its `BATCH` list does not contain
`cam_setLookAtTarget` (0x800ED42C), so that function's four rows (0x800ED46C/490/4AC/4BC) stay enabled even
though the accepted 1 250-row state has them disabled. To install *exactly* the three rows, rebuild
`port/native/manifest.tsv` from `build/manifest_accepted_1250.tsv` and enable exactly those three pcs (that
is what AP-DN did).
A pc with a hand-written hook in `recomp/replacements.c` cannot also have a row (0x80091684, 0x8008D6C0,
0x800A0A68 — the emitter now skips them and says so).

## Traps (all measured)

**THE JOURNAL IS BLIND TO A REGISTER.** A row that hands over at the right pc with the right stores, the
right drain and a WRONG REGISTER still reports `[NativeMem] 0 differing byte(s)` and `0 wrong pc` — the bad
value reaches guest memory later, through *chunk* code that stores it. Only `TLS_NATIVE_REGS=1` sees it, and
it must be armed over a frame range where the row takes its divergent path (AP-DM's 900-frame register run
missed frame 2 022 entirely). Read the per-pc `** register file disagreed on some calls **` lines, not just
the mismatch count.

**A GATE IS ONLY A GATE ON A QUIET HOST** — 1 680 / 38.20 quiet vs 720–780 / 194.89 loaded.
**THE GX FIFO IS THE GUEST'S OUTPUT AND ONLY `gx_pipeline_feed_byte/feed_bytes` SEE ALL OF IT.**
**`TLS_GX_CAPTURE` cannot dump a frame** (it hooks only `feed_byte`); use `TLS_FIFO_DUMP`.
**THE FIFO HASH DOUBLE-COUNTS A NESTED DISPLAY LIST** (1 759 250 hashed vs 1 378 790 consumed); compare
like with like.
**A pc ROW WAS CHECKED ON pc/lr/stores/drain/charge ONLY** until AP-DM; r0 is excluded from the register
check; the accepted state disagrees with itself on 1 899 564 calls under it.
**A DRAW-COUNT DIFFERENCE PER 500 FRAMES IS A PRESENT-BAND ARTEFACT** — compare guest frames.
**A WRAPPING `rlwinm` (MB > ME) IS NOT AN EMPTY MASK** — if an emitted body contains `& 0x00000000u`, that
body predates the fix.
`emit_cross_chunk_call` applies only when the callee's chunk is known and the continuation local.
**THE PRE-CALL SUSPEND TEST IS CONDITIONAL ON THE CALLEE'S ADDRESS (only backward)**; the RETURN is a
hand-over at every site, charged ZERO.
**A YIELDING ROW IS EXACTLY ONE DISPATCH**; `_yield` keeps the callee's lr on a suspension.
**AN IN-CHUNK CALL WHOSE CALLEE CANNOT RETURN IS AN EDGE** (`never_returns()`).
**A RE-EMIT DOES NOT REWRITE A ROW THE MANIFEST ALREADY HAS** — use `reset_batch_rows.py`.
**A REVERTED BATCH IS PROVEN BY THE BINARY HASH** (`2E6F9AE6…` this session); an orphan body is compiled.
**A REGION WITH A BACK EDGE HANDS THE HEAD OVER AND PAYS THE CHUNK'S OWN CYCLE COSTS.**
`stwux/stwu/lwzu` UPDATE rA; a record form sets CR0; `ret:<off>` is entry-relative.
**THE FIFO IS NOT JOURNALABLE**; an unarmed check reports clean.
**DO NOT RE-DERIVE A SEMANTIC THE CORE IMPLEMENTS**; `-is` immediates are high-half; byte access via
`mem_read8/mem_write8`.
Sandbox: `Move-Item` to `build/` where `Remove-Item` fails. Carried: `--blocks 0` = UNLIMITED; the handover
must be 1 680; if `git status` shows files you did not edit, stop.

## Definition of done for the session

One of: the AP-DM batch **re-emitted with the mask fix and gate-accepted**, the frame-2 022 pair certified
against the accepted hashes, the 582 one-target indirect sites, or one of the four HOLD.txt pcs explained
and accepted — plus, for any batch: gate-accepted with `--check-rows` clean, one gate PASS under
`TLS_NATIVE_CHARGE=1;TLS_NATIVE_CHECK=1;TLS_NATIVE_SELFTEST=1;TLS_NATIVE_LEDGER=1`, zero `[NativeCheck]` of
every kind, `[NativeMem] … 0 differing byte(s)` and 0 non-RAM calls, references unchanged (handover 1 680,
popup `A81F3E35…`, content `54CB46BD…`, save **1 348 992 / 29 344 B**), a binary hash in
`logs_ap/exe_batch<N>.sha256`, reconcile clean, `port_row_evidence.py` reporting no undispatched rows —
and a control run first. If a batch is withdrawn, prove it with the binary hash; if a mechanism is built but
the gate never reaches it, say so with the counter that proves it.
