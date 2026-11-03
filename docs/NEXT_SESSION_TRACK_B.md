# TRACK B — NEXT SESSION (paste as the first message of the session)

> The previous message of this kind is in git — `git log --oneline -- docs/NEXT_SESSION_TRACK_B.md`.
> Its items are DONE or superseded by §"Next work" below; read `DEEPSEEK_HARNESS_HANDOVER.md` §5c.46
> **AP-CL** before doing anything else — it is the pilot and the protocol correction.

You are **Track B** (native PC port) for *Project The Maybe(Not) Last Story*. Workspace:
`G:\Program\Project The Maybe(Not) Last Story`, branch `track-b`. Track A (decompilation) is a
separate agent in `G:\Program\tls-track-a` on branch `track-a` — see `docs/TRACK_A_AGENT.md` for the
split and the host lock, and `docs/TRACK_A_PILOT.md` for the batch protocol that now drives migration.

**The destination is a native x86-64 build from decompiled C**, not a faster static-recompilation
runtime. The runner is the vehicle; every migrated function is verified by the gate.

## State you inherit (verify, do not trust)

| | |
|---|---|
| runner | **`…`** — the acceptance protocol with the **sentinel oracle + real decrementer** (AP-CL: exact charge), store journal/rollback/byte comparison (AP-CK), clamped-decrementer helpers kept only for diagnosis, `TLS_NATIVE_TRACE` / `TLS_NATIVE_DIAG` |
| gate | **PASS attempt 1** with `TLS_NATIVE_CHARGE=1;TLS_NATIVE_CHECK=1;TLS_NATIVE_SELFTEST=1`: handover **1 680**, popup `A81F3E35…`, content `54CB46BD…`, luma 89.89 / 38.20, save 1 348 992 / 29 344 B, zero `[NativeCheck]`, `[NativeMem] … 0 differing byte(s)` (`logs_ap/gate_pilot33d.log.a1`) |
| natives | **55 functions migrated and accepted** (2 protocol-era + 31 pilot + 12 + 7 Track A handovers + **3 tail calls**). `[NativeCharge] 38 214 744 block(s) over 15 646 702 native call(s)`; gate PASS `logs_ap/gate_tail7.log.a1` |
| pilot | 3 agents, 40 leaf functions, **~50 minutes**, median **1.5 min/function** (agent 2: 13 in 14 min). 31 DONE, 1 PARTIAL, 7 held back with named reasons — `docs/TRACK_A_PILOT.md`, AP-CL §5 |
| batch tooling | `tools/port_pilot.py` — `--select` (file-disjoint partitions, excludes existing replacements), `--absorb` (compile with the runner's flags), `--integrate` (manifest rows + copy into `port/native/`) |
| manifest | `port/native/manifest.tsv`: 33 rows + THE STORE RULE + the sentinel-oracle rule. Mixed int/float args are expressible (`u32,f32,u32` = r3, f1, r4) |
| core | `tools/DolRecomp/` is git-ignored; patches 0001 (committed) + 0002 + 0003 reproduce it |
| control band | frame 300 CPU **9.6-11.6 ms** on a quiet host (four CPU-heavy host apps were running by the end of the last session) |
| executed code | 3 664 functions / 1.98 MB; the 99 % slice is **449 game functions / 449 776 B**; 68 ≤ 100 B, 101 ≤ 300 B, 150 ≤ 1 000 B, 102 ≤ 3 KB, 28 > 3 KB |
| queue | `docs/PORT_DECOMPILE_QUEUE.md` |

## Do first — one control run

```
pwsh -NoProfile -File logs_ap\perf\cadence_run.ps1 -Tag base_next4 -Frames 900
```

Expect **frame 300 CPU ~9-12 ms** on a quiet host. Take `logs_ap/HOST.lock` before any run
(`track-b-<what> <utc>`) and delete it after; one `tls_runner` at a time. A 900-frame run reports
`mode=STALL` spuriously.

## Next work, in order

1. **Calls — the wall, and the first half of it is done.** The `pc` return kind and the optional
   tail-target column landed (`5c.46 AP-CP`): a body returns the guest pc to continue at, the chassis
   dispatches it, `lr` is untouched, and the oracle stops at the target. **Three tail calls are
   accepted** (`0x8008CD50` `atn_Matrix_concat` -> `PSMTXConcat`, `0x800763C0`, `0x80490EA0`); five
   more tail-only rows exist in the queue. **What is not done: a `bl` caller with a continuation.**
   The next step is the split: cut the caller at each `bl` into pieces keyed by the guest pc the
   chassis dispatches, each returning the next pc, entry piece charging the cycles/blocks and
   continuation pieces charging **nothing**. The probe already takes an explicit stop pc, which is the
   piece boundary. **A same-chunk tail call cannot be accepted yet** (`0x800A05FC`, held): the
   original's in-chunk `b` runs the callee inside the *first* block, so the oracle cannot stop at the
   boundary and its store comparison covers the callee's frame. The leaf seam is **~3 batches wide, not empty**: 78
   true leaves after Track A's stricter filter, **~31 remaining** after its second handover
   (`5c.46 AP-CO` §2), 10 of them paired-single; **9 tail-only**; **335 with `bl`/`bctrl`**. Leaf
   batches continue *in parallel* with the call work. Land the **continuation split**: the caller is
   cut at each `bl` into pieces keyed by the guest pc the chassis dispatches, and each piece returns
   the pc to continue at (a `pc` return kind in the manifest) instead of always `ctx->lr`. That is
   exactly what a cross-chunk `bl` already does (`ctx->lr = ret; ctx->pc = target; return;`), so the
   chassis counts the callee's and the caller's blocks natively and **nothing is charged**. Start with
   a **tail call** — `atn_Matrix_concat` (16 B) calls `PSMTXConcat`, which the chassis already replaces,
   and needs no continuation at all: set the arguments, `ctx->pc = callee`, return, `lr` untouched.
   Then take Track A's caller batches (whole-function C + `// CALLS:` headers, which this session
   splits mechanically).
2. **The paired-single layer, exported.** Three pilot functions needed the emulator's PSQ model
   (`extend_f32_bits`, `ps_muls0`, `ps_madds0` + tie correction, `psq_store_value`'s denormal flush,
   `fres`), and one body (`0x800B4390`) was marked PARTIAL because being bit-equal meant **copying
   ~150 lines of `cpu.c` into it**. That is the thing not to scale. Export those operations as
   callable host functions (a core patch + `port/psq.h`), and port the 10 PSQ leaves against them.
3. **Then the batch cycle repeats**: `tools/port_pilot.py --select` → agents → `--absorb` →
   `--integrate` → one gate run per ~30 rows. The held-back pilot rows are the first candidates:
   `0x80234C84` (wrong base/stride), `0x8009A018` (float→byte one off), `0x801F0544` (1 ulp),
   `0x800B4390` (PSQ, needs item 2), `0x800B543C` (MMIO — refuse unless the destination is proven
   MEM1/MEM2).
4. **Phase 1's link target** (still absent): link the 990 compiled units with `main` + SDK shims and
   reach a native boot frame. The platform headers, byte-order layer and split/build/queue tooling
   exist; the SDK surface (GX→aurora, Win32 threads, file DVD, audio, input, NAND) is the work.

## Traps (all measured)

* **The charge must be EXACT — the clamp is gone.** The oracle runs with the real `downcount` and
  `s.lr = TLS_ORACLE_LR` (outside every chunk), so `guard` is the original dispatch's further
  dispatches. Do not reintroduce the clamp: with 33 correct bodies it still moved the gate's frames
  while the handover stayed 1680 (`gate_pilot33.log.a1`).
* **A store migration is only sound because the oracle's writes are rolled back**, and the callee's
  own stack frame `[sp_lo, sp_entry)` is dead memory that the comparison skips (the rollback restores
  it). Bodies must store only to MEM1/MEM2 — `NON-RAM-STORE` (measured: `0xE00001A0` via a
  data-dependent pointer) makes the run unacceptable.
* **`port/native/*.c` compiles with `-ffp-contract=off`.** GCC's `-O2` default fuses `a*b+c` and cost
  1 ulp on `0x801F0544`. Use explicit `fmaf(...)` where the asm has `fmadds`.
* **Argument lists are a prefix of `r3..` (no skipped register) and may mix int/float**, because the
  ABI files the classes independently: `u32,f32,u32` = r3, f1, r4. A register the body reads but the
  row omits arrives as garbage.
* **Check `recomp/replacements.c` before queuing a function.** Three of forty pilot functions already
  had hand-written replacements; a row over one overrides a workaround and wires the address twice
  (`gen_repl_gate.py` asserts "missing or duplicated case labels"). `--select` now excludes them.
* **A batch gate is one run per ~30 rows**; a failure names its pc in `[NativeCheck]`, so bisect by
  commenting rows out. Reference frames move silently if the charge is off — check `[NativeCharge]`
  against the call count, not only "PASS".
* **Touching `tools/DolRecomp/src/cpu/*.c|h` costs a full 7-minute chunk rebuild** (mtime-based).
* Carried: `--blocks 0` means UNLIMITED; a charged run measures behaviour, not speed; performance with
  charging off runs different content; `[FrameSplit]` copy figures are per frame; cave totals are not
  comparable across sessions (quote interleaved pairs); the gate's handover must be **1 680**; a
  second agent has been seen in this checkout — if `git status` shows files you did not edit, stop.

## Definition of done for the session

**One function that CALLS another guest function migrated and accepted end to end** — gate PASS under
`TLS_NATIVE_CHARGE=1;TLS_NATIVE_CHECK=1`, zero `[NativeCheck]`, `[NativeMem] 0 differing byte(s)`, and
the callee's dispatches charged exactly once (the frame's `[NativeCharge]` total unchanged from the
original's) — with the calling convention written into `port/native/manifest.tsv`. Leaves are done
(33 accepted); calls are most of the remaining 449.
