# TRACK B — NEXT SESSION (paste as the first message of the session)

> The previous message of this kind (the one this session was given) is in git — `git log --oneline --
> docs/NEXT_SESSION_TRACK_B.md` — if you ever need it; its item 1 is DONE and its items 2-4 are now
> items 1-3 below, unchanged.

You are **Track B** (native PC port) for *Project The Maybe(Not) Last Story*. Workspace:
`G:\Program\Project The Maybe(Not) Last Story`, branch `track-b`. Track A (decompilation) is a
separate agent in `G:\Program\tls-track-a` on branch `track-a` — see `docs/TRACK_A_AGENT.md` for the
split and the host lock.

**The destination is a native x86-64 build from decompiled C**, not a faster static-recompilation
runtime. Read, in this order: `docs/NATIVE_PORT_PLAN.md` (the plan, the arithmetic, the phases),
`DEEPSEEK_HARNESS_HANDOVER.md` §5c.46 **AP-CK** (what landed: the store-sound oracle — journal,
rollback, byte comparison, the first store-writing function accepted), then **AP-CJ** (the
acceptance protocol and the oracle's fidelity bug), **AP-CI** and **AP-CG** for the vehicle and the
coverage numbers, then `.agents/skills/recomp-debugging.md`.

## State you inherit (verify, do not trust)

| | |
|---|---|
| runner | **`4A245E8D…`** — the acceptance protocol (block + decrementer charging, `TLS_NATIVE_CHARGE`), the clamped-decrementer oracle (`TLS_NATIVE_CHECK`), the **store-sound probe/verify** (`tls_native_probe`/`tls_native_verify`, `[NativeMem]`, `TLS_NATIVE_SELFTEST`), `TLS_NATIVE_TRACE` / `TLS_NATIVE_DIAG` |
| gate | **PASS attempt 1, twice, WITH charging + checking**: handover **1 680**, popup `A81F3E35…`, content `54CB46BD…`, luma 89.89 / 38.20, save 1 348 992 / 29 344 B (`logs_ap/gate_native_stores.log.a1`, `gate_native_stores2.log.a1` — digit for digit) |
| natives | **2 functions migrated and accepted.** `0x800A05AC` (pure leaf: 177 448 calls, 3 387 720 dispatches charged = 19.091/call, zero `[NativeCheck]`) and **`0x8008CD1C` `atn_Matrix_copy`** — the first **store-writing** function: 1 629 081 calls, 12 stores + 13 cycles each, 0 dispatches; 39 097 944 stores journaled and rolled back, **156 391 776 bytes compared, 0 differing**, zero `[NativeCheck]` |
| manifest | `port/native/manifest.tsv` has those two rows **and THE STORE RULE** (stores MEM1/MEM2 only; `mem_write*` only; leaves only; keep the original's read/store order when a body aliases; ≤ 32 768 stores/call; `void` rows compared on memory) |
| core | `tools/DolRecomp/` is git-ignored; the journal extension is `tools/dolrecomp_patches/0003-guest-write-journal-regions.patch` and the series 0001 (committed) + 0002 + 0003 was verified to reproduce the tree byte for byte |
| DLL | `D3F7E31D…` (untouched; `G:/Program/aurora-spike/build2/libtls_aurora_live.dll`) |
| control band | frame 300 CPU **9.63-11.57 ms** across seven runs this session (one 17.43 outlier whose own frame reports Gfx 26.31 ms = host load); frame 180 10.91-13.20 ms. Four CPU-heavy host apps were running by the end — quote the spread, not one number |
| executed code | 3 664 functions / 1.98 MB; the 99 % slice is **449 game functions / 449 776 B** (`logs_ap/coverage.tsv`) |
| port skeleton | 990/990 asm-free units compile for x86-64 (`tools/port_build.py`), 8 documented exclusions |
| decompile queue | `docs/PORT_DECOMPILE_QUEUE.md` |

## Do first — one control run

```
pwsh -NoProfile -File logs_ap\perf\cadence_run.ps1 -Tag base_next3 -Frames 900
```

Expect **frame 300 CPU ~9-12 ms** on a quiet host. If it is tens of ms, a per-frame host call is
back (or another process is eating the host): rerun with `-ExtraEnv "TLS_FRAME_SPLIT=1"` and read
blocks / drain / steps / alarms / input / EFB copies.

Take `logs_ap/HOST.lock` before any run (`track-b-<what> <utc>`) and delete it after; one
`tls_runner` at a time. A 900-frame run reports `mode=STALL` spuriously — that field is only
meaningful at ≥ 2 100 frames, where `vtx2100 > 1000` means RENDER.

## Next work, in order

1. **Functions that CALL guest functions — the wall the store work cleared the way to.** The
   manifest's second rule ("leaves first") and most of the queue is not leaves. The convention is
   now legible: a cross-chunk `bl` is emitted as `ctx->lr = <ret>; ctx->pc = <target>; return;`,
   i.e. **it returns to the chassis** and the chassis dispatches the callee as its own block, with
   `dolrecomp_call_depth` (`generated.h`) bounding host recursion for intra-chunk calls. A native
   body that calls a guest function must re-enter the dispatcher the same way — and the callee's
   blocks must be charged **exactly once** (the chassis counts them normally; a native body must
   not count them again). Design it against `dolrecomp_call` / `dolrecomp_call_depth`, not a second
   mechanism, and accept it with the frame's block total unchanged.
2. **Phase 1's link target** (the plan's owed deliverable, still absent): link the 990 compiled
   units with `main` + SDK shims and reach a native boot frame. The platform headers, the byte-order
   layer and the split/build/queue tooling already exist.
3. **Only then** the runtime items AP-CE left behind (deferred copy servicing, ~12 ms). Still
   deprioritised — but it is the thing that makes an *acceptance run* pleasant: a charged 3 520-frame
   gate attempt is ~5-6 min (290 s measured) against ~2.2 min uncharged, because the oracle runs the
   original once per native call.

## Traps (all measured)

* **Migrating a function shifts the guest's own progress — never accept one because the game looks
  right.** Accept = gate PASS with `-ExtraEnv "TLS_NATIVE_CHARGE=1;TLS_NATIVE_CHECK=1"` **and** zero
  `[NativeCheck]` lines **and** `[NativeMem] … 0 differing byte(s)`. Check the counts:
  `(Select-String -Path logs_ap\gate_*.log.a1 -Pattern 'NativeCheck').Count` → 0.
* **A store migration is only sound because the oracle's writes are rolled back.** The probe runs the
  original at ENTRY state, journals its writes, captures their final bytes and undoes them in reverse
  order; verify compares the native body's stores byte for byte. Do not "optimise" the journal away,
  and do not accept a body that stores through a host pointer instead of `mem_write*` (invisible to
  both the undo and the comparison).
* **Stores outside MEM1/MEM2 cannot be undone** — the probe reports `NON-RAM-STORE` and the run is
  **not** acceptable (a GX FIFO write would happen twice). A call with more than 32 768 stores stops
  the run (`JOURNAL-OVERFLOW`, exit 3) rather than measuring partially restored memory.
* **The instrument is not vacuous — keep proving it.** A deliberately wrong body (`snapshot[0] ^= 1`)
  produced eight `MISMATCH-MEM` lines and `[NativeMem] … 4268 differing byte(s)`; `TLS_NATIVE_SELFTEST=1`
  proves the undo with a repeated store (write A, write B, write A again) because a copy's final
  bytes are the same whether the undo ran or not.
* **The charge is data-dependent and can be LARGE — never assume 1 per call.** 19.091 dispatches/call
  for the 20-instruction pilot leaf, because every recompiled back edge suspends a loop while the
  decrementer is exhausted; 0 for `atn_Matrix_copy`, which is a straight-line leaf. Charging the
  original's *cycles* back is not optional: `ctx->downcount` decides how many dispatches a frame's
  loops cost.
* **A slice-fresh dispatch UNDER-charges by one block.** When the dispatcher starts a slice at a
  migrated function's entry, the original's block would have chained the `blr` into the caller and run
  the continuation inside the *same* block; a native case cannot chain, so the chassis dispatches that
  continuation as its own block. Measured 26 630 of 1 629 081 calls (1.63 %), 7.6 blocks/frame of
  321 000 (0.0024 %). The gate's reference hashes are identical anyway — but it bounds the protocol,
  so say it.
* **Touching `tools/DolRecomp/src/cpu/*.c|h` costs a full 7-minute chunk rebuild** (459 chunks), even
  if the content is unchanged — the dependency check is mtime-based. Copy files back with an
  identical mtime if you must, or accept the rebuild.
* **A charged run measures behaviour, not speed.** Performance is measured with charging **off** — and
  then the binaries can run different content. A fixed-frame CPU average measures the scene; quote the
  spread and say so. `--blocks 0` means UNLIMITED and a frame never terminates — there is no
  "untruncated frame" instrument.
* **Any code that starts a recompiled chunk at an arbitrary entry must clamp `ctx->downcount`**
  (`tls_oracle_downcount`), or the chunk chains the run into the caller and reports the caller's `r3`.
* Carried, still true: `[FrameSplit]` copy figures are **per frame**; cave totals are not comparable
  across runs or sessions (quote interleaved pairs); `TLS_AURORA_SKIP_COPIES=1` destroys the picture;
  the gate's handover must be **1 680**; **a second agent has been seen in this checkout** — if
  `git status` shows files you did not edit or a `tls_runner` you did not start, stop and coordinate
  before measuring.

## Definition of done for the session

**One function that CALLS another guest function migrated and accepted end to end** — gate unchanged
under `TLS_NATIVE_CHARGE=1;TLS_NATIVE_CHECK=1`, zero `[NativeCheck]`, `[NativeMem]` 0 differing
bytes, **and** the callee's dispatches charged exactly once (the frame's `[NativeCharge]` block total
unchanged from the original's) — with the calling convention and the charge rule written into
`port/native/manifest.tsv` so the next migration cannot skip it. Leaves are done; calls are most of
the remaining 449.
