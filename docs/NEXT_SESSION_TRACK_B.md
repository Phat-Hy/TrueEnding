# TRACK B — NEXT SESSION (paste as the first message of the session)

> Previous brief: `git log --oneline -- docs/NEXT_SESSION_TRACK_B.md`. Read `DEEPSEEK_HARNESS_HANDOVER.md`
> §5c.46 **AP-CP** before anything else — it is the calls work you are inheriting, and the primitive the
> `bl` split needs already exists.

You are **Track B** (native PC port) for *Project The Maybe(Not) Last Story*. Workspace
`G:\Program\Project The Maybe(Not) Last Story`, branch `track-b`. Track A (decompilation) reports from a
line this repo cannot see — see the "Track A" row of the state table and `docs/TRACK_A_AGENT.md` for the
split and the host lock.

**The destination is a native x86-64 build from decompiled C**, not a faster static-recompilation
runtime. The runner is the vehicle; every migrated function is verified by the gate.

## Read in this order

1. `docs/NATIVE_PORT_PLAN.md` — the plan, the arithmetic, the phases.
2. `DEEPSEEK_HARNESS_HANDOVER.md` §5c.46 **AP-CP** — the tail calls, the `pc` row, `tls_native_probe_tail`,
   the chunk-boundary stop, the same-chunk tail correction and the row it could not check.
3. **AP-CO** and **AP-CL** — batch 2 / the pilot, the exact charge (the sentinel oracle, not the clamp),
   the leaf-in-parallel rule and the numbers.
4. **AP-CK** — the store journal/rollback/comparison and the stack-frame exclusion.
5. **AP-CI** and **AP-CG** — the vehicle and the coverage numbers.
6. `.agents/skills/recomp-debugging.md`.
7. `docs/TRACK_A_PILOT.md` — the body shape Track A writes, now including the tail-call (`pc`) section.

## State you inherit (verify, do not trust)

| | |
|---|---|
| runner | **`5CF60DEF…`** — sentinel oracle with the real decrementer (exact charge), store journal/rollback/byte comparison, `pc` return kind + tail-target column + `tls_native_probe_tail`, `TLS_NATIVE_CHECK` / `TLS_NATIVE_CHARGE` / `TLS_NATIVE_TRACE` / `TLS_NATIVE_DIAG` / `TLS_NATIVE_SELFTEST` |
| gate | **PASS attempt 1** with `TLS_NATIVE_CHARGE=1;TLS_NATIVE_CHECK=1;TLS_NATIVE_SELFTEST=1`: handover **1 680**, popup `A81F3E35…`, content `54CB46BD…`, luma 89.89 / 38.20, save 1 348 992 / 29 344 B, **zero `[NativeCheck]`**, `[NativeMem] 469 643 448 bytes compared, 0 differing` (`logs_ap/gate_tail7.log.a1`) |
| natives | **55 functions migrated and accepted**: 2 protocol-era + 31 pilot + 19 Track A handovers + **3 tail calls** (`0x8008CD50` `atn_Matrix_concat` -> `PSMTXConcat`, `0x800763C0`, `0x80490EA0`). `[NativeCharge] 38 214 744 blocks over 15 646 702 calls` |
| manifest | `port/native/manifest.tsv`: 55 rows, **the store rule**, **the sentinel-oracle rule**, **the `pc`/tail-call rule** (return kind `pc` + optional 5th column = tail target in hex) |
| held back | `port/decompiled/HOLD.txt` — 6 pcs with reasons (`0x80234C84`, `0x8009A018`, `0x801F0544`, `0x800B4390`, `0x800B543C`, `0x800A05FC`). `--integrate` skips them and prunes any body without a row |
| tooling | `tools/port_pilot.py` — `--select` (file-disjoint partitions; skips already-migrated pcs and pcs `recomp/replacements.c` answers), `--absorb` (compile with the runner's flags), `--integrate` (rows + copy + prune + SKIP/HOLD) |
| core | `tools/DolRecomp/` is git-ignored; patches 0001 (committed) + 0002 + 0003 reproduce it byte for byte |
| DLL | `D3F7E31D…` (`G:/Program/aurora-spike/build2/libtls_aurora_live.dll`), untouched |
| control band | frame 300 CPU **9.6-17.4 ms** across this session's runs — the host had four CPU-heavy apps by the end, so quote the spread and the run's own Gfx time, or measure on a quiet host |
| queue | 449 game functions / 449 776 B (99 % of dispatches): **105 leaves** (10 paired-single, ~39 written), **9 tail-only** (3 done, 1 held, 5 left), **335 with `bl`/`bctrl`** (158 integer-only ≤ 1 KB). Track A's stricter count: 78 true leaves, ~31 remaining -> 2-3 batches |
| executed code | 3 664 functions / 1.98 MB; the top 47 are 80 % of dispatches (`logs_ap/coverage.tsv`) |
| Track A | hands over **files** (no pushes, no writes into the live worktree) from its own line: `G:\Program\TrueEnding-TrackA\build\port_batch{,2}\`; treat the hash as provenance only — the bodies absorb because they compile here and the gate accepts them |

## Do first — one control run

```
pwsh -NoProfile -File logs_ap\perf\cadence_run.ps1 -Tag base_next5 -Frames 900
```

Expect **frame 300 CPU ~9-12 ms** on a quiet host. Take `logs_ap/HOST.lock` before any run
(`track-b-<what> <utc>`) and delete it after; one `tls_runner` at a time. A 900-frame run reports
`mode=STALL` spuriously.

## Next work, in order

1. **THE `bl` CONTINUATION SPLIT — the definition of done for the session.** A `bl` caller is the
   other half of the call wall and most of the queue (335 of 449). The shape is already decided and one
   primitive is already built:

   * cut the caller at each `bl` into **pieces keyed by the guest pc the chassis dispatches** (the
     entry, then each continuation address the chunk would return to);
   * every piece is a `pc` row (the kind AP-CP added): it returns the pc to continue at. At a call
     site: `cpu->lr = <continuation>; return <callee>;` — the chassis dispatches the callee exactly as
     the original chunk's cross-chunk `bl` did, and the callee's return lands back at the continuation,
     which is another row;
   * **the entry piece charges** its own blocks/cycles (the probe already does: `tls_native_probe_tail`
     takes the stop pc — the call-site boundary — and applies the one-block correction when the
     boundary is inside the same chunk); **a continuation piece charges NOTHING** (the chassis counted
     its block, and the original's continuation ran inside the chunk it returned to). That needs a way
     to mark a row as a continuation — a 6th column, a `cont` return kind, or a `tls_native_probe_none`
     entry; pick one and write it into the manifest's header;
   * split Track A's whole-function bodies mechanically from their `// CALLS: <site> -> <callee>
     tail|normal live: …` headers, then accept with **one gate run per batch**;
   * a same-chunk *tail* call (`0x800A05FC`, held) becomes checkable under the same rule — split it and
     the oracle stops at the boundary.
2. **Then the batch cycle**: `--select` → Track A (or the 3-agent pilot, see AP-CL) → `--absorb` →
   `--integrate` → one gate run per ~30 rows. The 5 remaining tail-only rows are free wins
   (`thread_findAndNotify`, `thread_findTaskById`, `fn_801FED70`, `seq_bindSlotResource`, one PSQ).
3. **The paired-single layer, exported.** 10 leaves are PSQ; `0x800B4390` had to copy ~150 lines of
   `cpu.c` to be bit-equal and was held for it. Export `extend_f32_bits`, `ps_muls0`, `ps_madds0` (+tie
   correction), `psq_store_value` and `fres` as callable host functions (core patch + `port/psq.h`).
4. **Phase 1's link target** (still absent): link the 990 compiled units with `main` + SDK shims and
   reach a native boot frame. Note `python tools/port_build.py --endian-scan`: 288 of 990 units pun
   guest memory 996 times with zero explicit `be*` calls — that is the retrofit list, and it is why the
   byte-order rule is enforced from function one.

## Traps (all measured)

* **The charge must be EXACT.** The oracle runs with the real `ctx->downcount` and `s.lr = TLS_ORACLE_LR`
  (outside every chunk), stopping when the run leaves the function's chunk. Do not reintroduce AP-CJ's
  clamp: it makes the block count the worst case, and with 33 correct bodies it moved frames 2800/3500
  while the handover stayed 1680.
* **A tail target inside the same chunk** means the original ran the callee inside the same block; the
  native case dispatches it, so the probe charges one block back — but the oracle also cannot stop
  mid-block, so the body cannot be checked. That is why `0x800A05FC` is held.
* **A store migration is only sound because the oracle's writes are rolled back**, and the callee's own
  frame `[sp_lo, sp_entry)` is dead memory that the comparison skips. Bodies must store only to
  MEM1/MEM2: `NON-RAM-STORE` (measured at `0xE00001A0` via a data-dependent pointer) refuses the run.
* **`port/native/*.c` compiles with `-ffp-contract=off`.** `-O2`'s default fused `a*b+c` and cost 1 ulp
  on `0x801F0544`. Use `fmaf(...)` where the asm has `fmadds`.
* **Argument lists are a contiguous prefix of `r3..`** (no skipped register) and may mix int/float:
  the ABI files them independently, `u32,f32,u32` = r3, f1, r4. A register the body reads but the row
  omits arrives as garbage.
* **Never put a row on a pc `recomp/replacements.c` answers.** Three pilot functions and three of
  Track A's batch 2 were already replaced by hand; the address gets wired twice and the build refuses
  to link. `--integrate` prints `SKIP`; do not override it without deciding whether the hand-written
  body is a workaround or faithful.
* **`port/decompiled/HOLD.txt` is the hold list.** A held body stays out of the manifest with its
  reason; `--integrate` will not resurrect it.
* **A batch gate is one run per ~30 rows**, ~8-9 min charged. A failure names its pc in
  `[NativeCheck]` (`MISMATCH`, `MISMATCH-MEM`, `NON-RAM-STORE`) — bisect by commenting rows out.
* **Touching `tools/DolRecomp/src/cpu/*.c|h` costs a full 7-minute chunk rebuild** (mtime-based).
* Carried: `--blocks 0` means UNLIMITED; a charged run measures behaviour, not speed; performance with
  charging off runs different content; `[FrameSplit]` figures are per frame; cave totals are not
  comparable across sessions (quote interleaved pairs); the gate's handover must be **1 680**; a second
  agent has been seen in this checkout — if `git status` shows files you did not edit, stop.

## Definition of done for the session

**One function that CALLS another guest function WITH A CONTINUATION migrated and accepted end to end**
— gate PASS under `TLS_NATIVE_CHARGE=1;TLS_NATIVE_CHECK=1`, zero `[NativeCheck]`, `[NativeMem] 0
differing byte(s)`, and the frame's `[NativeCharge]` total unchanged from the original's (the callee's
dispatches are the chassis's, not a charge) — with the calling convention written into
`port/native/manifest.tsv`. Leaves are done; tail calls are open (`0x800A05FC` under the same rule); the
335 `bl` functions are the queue.
