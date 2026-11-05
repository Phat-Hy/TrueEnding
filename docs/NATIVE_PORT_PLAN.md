# NATIVE PORT — the plan after the 2026-11-03 decision

**Decision (owner, 2026-11-03): the destination is a native x86-64 build from decompiled C, not a
faster static-recompilation runtime.** Runtime optimisation of the translation layer stops as a
priority. The static-recompilation runner stays, and its role changes: it becomes the **oracle and
the delivery vehicle** — the oracle because its gate (`tools/invariant.ps1`) is a byte-exact
behavioural contract, the vehicle because decompiled functions can be swapped into it one at a
time (see Phase 3).

Anything below that reads like a promise is arithmetically supported; anything that reads like a
guess is labelled as one.

---

## 1. The measured target (new, from `TLS_COVERAGE`)

`recomp/host_runner.c` now has an execution-coverage meter (`TLS_COVERAGE=1`). It samples the
dispatch PC every 8th block, resolves it to its function through `config/symbols.txt`, and writes
`logs_ap/coverage.tsv` (`rank, start, samples, share, size, name`). One 3 520-frame run on the
gate's own input script — Boot → Strap → Title → Menu → Game → Gurgan Cave → tutorial band:

| measurement | value |
|---|---|
| frames / samples | 3 520 / 140 505 127 |
| **distinct functions executed** | **3 664** of 18 055 (**20.3 %**) |
| **executed code bytes** | **1 976 352 B** of 7 477 608 B (**26.4 %**) |
| dispatches covered by the **top 2** functions | 52.9 % |
| … by the top **47** functions | **80 %** |
| … by the top **126** functions | 90 % |
| … by the top **223** functions | 95 % |
| … by the top **561** functions | 99 % |
| samples in already-**named** functions | 794 functions, 84.7 % |
| samples still in `fn_XXXXXXXX` | 2 870 functions, 15.2 % |

Two facts change the plan, and a third was found while starting Phase 1:

1. **The game executes a fifth of its functions on the path that matters.** "100 % readable C"
   over 18 055 functions is the wrong target: unexecuted code cannot break the port. The target is
   **all *game* code on a playable path**. The 99 % slice is **561 functions**: **449 are game code
   still written as MWCC assembly (449 776 B)**, 29 are already C, 90 are SDK/libc (implemented
   natively). That 449-function / 450 KB set is the first playable slice.
2. **By dispatch share about a third of the executed set is SDK/idle; by bytes it is almost none.**
   `SelectThread` alone is 49.1 % of dispatches (the guest OS idle spin, absent in a native build),
   `__fill_mem` 3.9 %, `CXUncompressLZ` 2.8 %, `memcmp` 1.5 %, `__save_gpr`/`__restore_gpr` 1.9 %,
   `strlen` 0.7 %, `PSMTXConcat` 0.7 %. SDK/libc is *implemented* by the port, not decompiled — and
   it is only **33 KB of the 1.95 MB of executed code (1.7 %)**. The decompile target is therefore
   **3 024 game functions / 1 921 252 B** for the whole measured path.
3. **`src/` is a matching build, not a C tree — the finding that reorders Phase 1.** It holds
   **2 481 real C definitions** and **15 495 `asm void NAME(...) { ... }` blocks** written in MWCC
   inline assembly so the PowerPC binary reproduces byte-for-byte. The existing C reaches only
   **11 608 B of the executed code (0.6 %)**; the hot path is asm. So the native build's critical
   path is **asm → C conversion**, not the platform layer.

Caveats, stated so nobody reads more into the table than it says: one input script, one path
(later chapters, battles, menus and cutscenes will add functions); sampled every 8th block, so
3 664 is a **lower bound** and the TSV says "not sampled", never "not executed"; and
`SelectThread` dominating dispatches is why the old flat `TLS_PC_HIST` looked like "spread across
real rendering code" — keyed per function, half of the dispatch cost is one idle spin.

## 2. What "done" means, per phase

### Phase 0 — instrument and re-rank (this session, done)
- Execution-coverage meter (above), `logs_ap/coverage.tsv`.
- Track A's brief re-pointed: **objective = behaviour-equal C, ordered by measured runtime
  weight**, no longer "% bytes matched". Byte-matching is *not* required for a native port; it was
  the means to a byte-identical PowerPC relink, which is a different destination.
- Exit criterion: Track A is working from `coverage.tsv` rank order and its progress metric is
  "% of sampled dispatches whose function has readable C", not "% of binary matched".

### Phase 1 — the native skeleton (Track B, runs in parallel with Phase 2)

**Built this session (first increment):**
1. `tools/port_split.py` — separates each `src/*.c` into (a) an **asm-free translation unit** in
   `port/generated/c_only/` and (b) the **asm inventory** (`port/generated/asm_inventory.tsv`:
   file, name, line, bytes, executed samples, share). It also elides MWCC inline-asm *statements*
   inside C bodies (`asm { sync }` in `OSCache.c`, `asm { nop }` in `dvd.c`) — PowerPC cache/MMU
   control with no x86-64 meaning — and drops asm prototypes.
2. `port/include/tls_port_types.h` — force-included type and **byte-order** layer (`be16/be32/be64`,
   `read_be16/read_be32`, `write_be*`). It exists because the SDK header every unit includes
   (`include/revolution/types.h`) says `#include "types.h"`, which resolves to itself under GCC's
   search order, so no typedefs arrive — a force-include fixes it without touching one decompiled
   line.
3. `tools/port_build.py` — the compile probe: builds the asm-free units for x86-64 with the
   project's own `tools/w64devkit` GCC and reports per-unit results + grouped error causes.
   **Result: 990/990 units compile (100 %), 8 documented exclusions** (`port/exclude.txt`: the CRT
   `memcpy`/`memset`, MSL C/C++, `OSError`, `__init_hardware`, and the two OS files whose exception
   handlers are asm-only — all of which the port implements natively).
4. `tools/port_queue.py` → `docs/PORT_DECOMPILE_QUEUE.md` — the 449-function queue, ordered by
   dispatch weight, with the per-file byte table.

**Remaining deliverables:**
1. **Native targets**: a linkable library from the compiled units plus `main` and the SDK shims —
   the step from "compiles" to "runs".
2. **The SDK surface as native code**: GX → aurora (already built; `recomp/gfx_d3d11.c` becomes the
   *oracle renderer*), OS threads/sync/alarms → Win32, DVD/filesystem → file I/O over the extracted
   `pack/`+`preload/` assets, DSP/audio → host audio, PAD/KPAD → host input, NAND saves → files.
   Much of this exists in `recomp/` as *emulation*; Phase 1 re-targets it to a *native API*.
3. **Endianness discipline in new C — the biggest retrofit risk.** The game is big-endian PowerPC;
   this build is little-endian x86-64. On-disc structures, save data and guest-RAM blobs must go
   through `be16/be32/read_be32`, and conversion happens at the load boundary. **This is Track A's
   style rule now** (its brief carries it), and the cost of ignoring it grows with every function.
4. **A boot target**: the earliest visible milestone is the strap/title screen rendered by native
   code with no recompiled function on that path.

### Phase 2 — decompile in dispatch order (Track A, the long pole)
Behaviour-equal C, by `coverage.tsv` rank. Batching by subsystem where that speeds review, but the
order is the runtime weight. Each function's verification is behavioural, not byte-exact: it must
reproduce the oracle's output on the gate and on targeted scene captures.

### Phase 3 — incremental cut-over (Track B + Track A together)

**The vehicle is built** (`5c.46 AP-CI`): `port/native/manifest.tsv` is the single protocol for
migrating a function. `tools/port_native.py` turns it into `recomp/tls_native_cases.inc` (the
`case 0x…:` blocks inserted into `replacements.c`'s address switch) and
`recomp/tls_native_decls.h`; `tools/gen_repl_gate.py` scans the cases file so a manifest row cannot
fail to run; `tools/recomp_harness.py` compiles `port/native/*.c` and regenerates both files on
every build. Each generated case also carries a **differential oracle** (`TLS_NATIVE_CHECK=1`) and a
**block/cycle meter** (`TLS_NATIVE_CHARGE=1`): `tls_native_probe()` re-runs the original PowerPC
function in a scratch `CPUState` through `tls_oracle_call_original()` at ENTRY state, journals its
guest stores and rolls them back, charges its dispatches and decrementer cycles; `tls_native_verify()`
then compares the native body's result **and its stores** against the original's, so a migration is
accepted on behaviour and on memory, not on "the gate still looks right".

**But the first pilot found a wall that changes the acceptance test.** `0x800A05AC`
(`fn_800A05AC`, a 20-instruction linear search) was implemented, wired and measured: the
differential oracle agreed on all but one call in thousands, yet **the gate moved**: frame 2100
was bit-identical with and without the pilot, frame 2800 (the content reference) was not. The
reason is structural: **the runner truncates every frame at a block budget** (321 000 blocks), so a
migration that removes ~1 000 blocks/frame makes the guest get *further* through its own work every
frame. The picture is a function of where the budget cut the frame.

So the acceptance protocol for a migration is not "the gate still passes" — it is:

1. **Charge the phase**: the replacement records the original's block count (`guard`, the further
   dispatches the oracle executed — the native dispatch itself is already counted) into a
   `g_native_charged_blocks` counter that `host_runner.c` adds to the frame's block total, **and**
   the original's decrementer usage back into `ctx->downcount`, because the recompiled chunks
   suspend a loop at every back edge once the decrementer is exhausted — so it decides how many
   dispatches a frame's loops cost. `TLS_NATIVE_CHARGE=1` for gate runs.
2. **Make the check sound for stores** (5c.46 AP-CK). The oracle re-runs the original against the
   *shared* guest RAM, so a function that stores must have those stores **journaled, rolled back
   and compared**: the generated case calls `tls_native_probe()` before the native body (run the
   original at entry state, journal its writes, capture the bytes it left, undo them in reverse
   order, charge blocks + cycles) and `tls_native_verify()` after it (compare the native body's
   stores byte for byte against the original's, then the result register). Stores outside
   MEM1/MEM2 cannot be undone and are reported as `NON-RAM-STORE` — such a function is refused.
3. **Verify with the gate and the oracle** under charging. Picture-identical + zero oracle
   mismatches + `[NativeMem] … 0 differing byte(s)` = accepted. The manifest's header carries the
   rule (MEM1/MEM2 only, `mem_write*` only, leaves only, keep the original's read/store order).
4. **Measure performance with charging off** — that is the real frame-rate number, and it is
   expected to *move the picture* until enough of the frame is native that the budget stops binding
   (which is the end state anyway: a native build has no block budget).

**The protocol has landed and the first function is accepted (2026-11-03, `5c.46 AP-CJ`).**
`0x800A05AC` is enabled in the manifest, and the gate passes with
`-ExtraEnv "TLS_NATIVE_CHARGE=1;TLS_NATIVE_CHECK=1"` at the unchanged references (handover 1 680,
popup `A81F3E35…`, content `54CB46BD…`, save 1 348 992 / 29 344 B) with **zero** `[NativeCheck]`
mismatches over 177 448 native calls. Two findings came with it and both are now in the vehicle:
* **The oracle was measuring the wrong code.** The recompiled chunks do not return to the chassis at
  every `blr`: while the decrementer is not exhausted they continue at the return target *inside the
  chunk*, so an oracle block started at a function entry could chain into the caller and report
  *that* code's `r3`. That is what the one-in-thousands disagreement was — every measured mismatch
  had a fresh decrementer (a slice start), a first block that ended at an unrelated pc, and agreed
  with the native once re-run with an exhausted decrementer. Oracle runs now start from a clamped
  `downcount`, so their block sequence is the function's own and their result no longer depends on
  *when* the dispatch happened.
* **Charging must include cycles, not just blocks.** A migration that removes loops from the
  decrementer changes the guest's suspend pattern — i.e. the frame's shape — even with the blocks
  charged. Both are restored now; the only approximation left is a dispatch that lands on a
  *fresh* slice (measured 2-3 in a 3 520-frame run), where the original would have chained its
  return into the caller inside one block and a native case cannot chain.

A decompiled function is swapped into the **existing runner** as a native replacement
(`recomp/replacements.c` already implements exactly this mechanism, keyed on guest PC), so:

- the game stays **playable throughout** — the "native build with a shrinking PowerPC fallback",
- every swap is verified by the existing gate against the same references,
- the moment the fallback is empty for a path, that path *is* a native build.

This is why the destination does not have to be reached before the game runs again: the port grows
inside the running game, one measured function at a time. The one honest caveat about *speed*: a
single function of these 449 removes ~2 000 dispatches/frame in the band where it is hot
(~0.6 % of the 321 000-block budget, ≈0.2 ms), which is below the run-to-run variance of the frame
and below the *content shift* that charging-off measurement causes by construction — so the
frame-time payoff arrives in aggregate, when the budget stops binding.

**Functions that CALL other guest functions are migrated too (2026-11-04, `5c.46 AP-CQ`), as a
continuation split.** A `bl` caller cannot be one body: the callee is guest code, so it has to be
run by the chassis. The caller is cut at each cross-chunk `bl` into pieces keyed by the pc the
chassis dispatches — the entry, then each continuation — and every piece is a manifest row whose
6th column names the pc its callee returns to. The entry piece sets `ctx->lr` and returns the callee
pc; the chassis dispatches the callee exactly as the original chunk did, and the callee's return
lands on the next row. **Nothing is charged**: the accepted split's `[NativeCharge]` total is
unchanged to the digit from the 55-function run (38 214 744 blocks), which is what "the callee's
dispatches are the chassis's" means numerically. A piece's result is a pc, not r3, and it is checked
against the pc the original's block actually ended at, plus the lr the callee returns through.

**A `bl` whose target is in the SAME chunk is not a piece at all (2026-11-04, `5c.46 AP-CR`).** It
compiled to `ctx->lr = <cont>; goto label_<callee>;` — the callee ran INSIDE the caller's block and the
chassis never dispatched it — so the caller's body makes the call IN ITS OWN BLOCK with
`tls_native_guest_call(cpu, <callee>)`, which runs the generated chunk at the callee pc exactly as the
goto did. The oracle already runs the whole original function in one probe, so its `guard` counts the
yields inside the callee too, and the charge stays exact with no pieces, no deferred journal and no
credit arithmetic; the journal is armed across the body, so the callee's stores are compared like the
body's own. The helper refuses the one case it cannot absorb — a callee whose own execution leaves the
chunk, because then the ORIGINAL's block ended there and no body can resume — and the planning tool
follows every in-chunk callee transitively to refuse those rows before they are written.

**A piece never crosses a 16 KiB chunk boundary (2026-11-04, `5c.46 AP-DG`).** The recompiler ends every
chunk file with `ctx->pc = <next chunk base>; return;`, so the ORIGINAL's block ended at the boundary and the
chassis dispatched the next chunk as its own block. The piece table now cuts there, and the piece that runs
off the boundary is a 4-column `pc` row whose body returns the boundary pc — the same datum the oracle's
chunk-exit stop already reports, so it is verified like any other pc row and charged 0. Before this, the
planner read one chunk per function, so for the **19 of the 103 queued functions (26 of the 400)** whose
extent spans two chunks every call in the second chunk was invisible and the boundary piece was refused on a
truncated instruction stream (AP-DG §2).

Those three mechanisms also **corrected the call wall's arithmetic.** `tools/port_split_bl.py` was
classifying transfers from the instruction COMMENT stream, which prints a local branch and a call the
same way, so every unconditional `b` inside a function read as a tail call to a same-chunk target. Read
from the code the recompiler actually emits, the **400** game functions in the 99 % slice are **71 leaf /
166 split / 8 inline / 13 mixed / 63 blocked / 79 indirect**: **187 expressible today**, and **178 migrated
+ 49 partial = 227 with at least one row** (`--classify`, after AP-DG's 1 179 rows). The 63 blocked are the
residue that does need the deferred design — pieces keyed INSIDE another function's chunk — and the
**multi-exit manifest form** (the emitter's branch-chain pieces) is what stands between the port and the
rest of the slice; the clean-piece queue is drained (37 untouched functions / 36 pieces / 16 rows).

**A region that contains a BACK EDGE hands its loop head over, and the CHARGE IS ZERO (2026-11-05, `5c.46
AP-DI`).** AP-DH refused every loop region because a body that runs the loop inline executes in one dispatch
what the original spread over `guard` of them, and charging `guard` fed back through `ctx->downcount` (row
`0x800C0AF0`: `guard` 1 057/call, 1.08 M calls, **1.1 G blocks**). The measured law that replaces it: the chunk
never runs a loop inline — `emit_direct_branch` gives a back edge either `if (downcount <= -BUDGET) { pc = head;
return; } goto label_head;` or, when the CFG refuses to loop it directly (an `mftb` / `mfspr TBL|TBU` in the
body, or a backward `bl`), a bare `pc = head; return;` — so **the row's job is to stop where the original
stopped**, not to charge the loop. The body therefore reproduces that test and returns the head behind it, and
**pays the chunk's own per-block decrementer costs inline** (the planner reads each `ctx->downcount -= N;` out of
the chunk text; the emitter re-emits it at that label), which is what makes the test fire in the SAME iteration.
The row names its heads in a 5th-column atom list (`yield:<head>,…`, up to 8, plus `ret:<off>` where the region
can also return), and `tls_native_probe_loops` stops the oracle at every one of them with **no same-chunk tail
credit** (a tail was a `goto`; a yield head is a dispatch the original really spent) and **no cycle charge** (the
body already paid). **Measured: 38 670 597 loop yields in a 3 520-frame run, every one charged 0**, and the run
accepted — so the six legitimate movers of the block total are now: an in-block callee with its own row, a row
whose in-block callee has no row, a whole-function row's loop yields, a same-chunk tail (−1), the piece
protocol's zero (returning / chunk-exit / region / **yield**), and a yield row's zero credit. The form found
three more defects — the region body must **enter at its own pc** (a back edge puts a member below the row's pc;
2 948 414 wrong pcs), **`stwux` updated rB instead of rA** (a silent register corruption inside a copy loop, seen
only by the store comparison: 534 stores missing on the one call in 6 136 that ran the loop to completion), and
**one row (`0x802371BC`) still pays 59 cycles too many once in 24 441 calls**, exactly its loop head
`0x80237350`'s cost — held back, which is why `MISMATCH-DC` (the body's decrementer against what the original's
block left) is now part of the check. **44 of them were emitted and every one dispatched; the batch is
ACCEPTED**: manifest **1 248 rows**, gate PASS attempt 1 at the unchanged references,
`[NativeCharge] 43 726 532` = `[NativeLedger]` over 67 057 294 calls, `[NativePiece] 54 055 500 / 0 wrong pc /
0 wrong lr / 0 wrong drain`, `[NativeMem] 972 715 642 / 0 differing / 0 non-RAM`, binary `141583AE...`.

**And the region form itself (2026-11-05, `5c.46 AP-DH`).** A piece that contains a branch is a **REGION**, and
one row covers every exit it takes: the recompiler does not end a block at a conditional branch, so a piece's
body is the whole instruction set every path reaches, rendered as C control flow with one `label_` per address,
one `goto` per edge, and every exit the body's own hand-over (a cross-chunk `bl` → `cpu->lr = <addr+4>; return
<callee>`; a `blr` → `return cpu->lr`; the chunk boundary → `return <base+0x4000>`). **The row needs no exit
SET** — the body returns the pc its own control flow reached and the oracle stops at the same exit by itself.
On the untouched queue the form prices **113 region pieces / 129 rows where the linear table offered 16**; it
also found four defects in the existing table (the record forms never wrote CR0; `ret:<off>` must be
entry-relative; an entry piece needs no sentinel at all; `mtgqr6` missing, and the store-hazard rule
over-broad). **57 of them were emitted, 32 pruned and 25 dispatched, and the batch is ACCEPTED**: manifest
**1 204 rows**, gate PASS attempt 1 at the unchanged references, `[NativeCharge] 43 326 668` =
`[NativeLedger]` over 64 519 517 calls (-59 blocks for +3 229 477 calls: the region rows charge nothing),
`[NativePiece] 51 517 728 / 0 wrong pc / 0 wrong lr`, `[NativeMem] 963 987 108 / 0 differing / 0 non-RAM`,
binary `2374E931...`. That batch was refused for two hours by the HOST, not by the rows: with a game running,
the same accepted state read handover 720 instead of 1 680 — so a control run comes before any gate.

**An in-chunk call suspends on BOTH sides, and each side's test is conditional in a different way (2026-11-05,
`5c.46 AP-DL`).** AP-DJ found that a same-chunk `bl` is a suspension point; what it could not see is that
DolRecomp writes the **pre-call** test `if (downcount <= -BUDGET) { pc = <callee>; return; }` **only when the
callee is BEHIND the site** (`emit_direct_branch`: `if (local_backward)`), so a *forward* in-chunk call is a
plain `goto` and the original's dispatch cannot end at the callee there — a body that emits the test at a
forward site stops where the original still had work (measured: 2 049 of 10 205 calls, 14 231 differing bytes).
The other side is unconditional: a callee's ordinary `blr` sets `pc = lr & ~3` and jumps to
`return_dispatch_<chunk>`, which tests the decrementer **before** it resumes at `label_<continuation>`, so the
**continuation is a hand-over pc at every in-chunk call**. The body now reproduces both tests
(`tls_native_call_continuation(cpu, <cont>)` → `return <cont>`), the planner reads `susp` off the chunk text and
prints a `CONT` line per call site, and a yielding row's probe now runs exactly **one** dispatch (`one_dispatch`)
so the comparison is "the body stopped where the ORIGINAL's dispatch stopped" rather than "somewhere the row
named". **The continuation hand-over charges ZERO**, by the same argument as a loop head — the chassis
dispatches that pc itself — and the measurement is exact: `[NativeCharge] 43 301 486` **before and after** while
`[NativeLedger]`'s probes rose by exactly the new row's 10 205 calls. Accepted: manifest **1 250 rows**, gate
PASS attempt 1, `[NativeCont] 2 049 hand-over(s) at 0x8046E9E0` (the exact number of calls the old body got
wrong), `[NativePiece] 54 089 613 / 0 wrong pc / 0 wrong lr / 0 wrong drain`, `[NativeMem] 972 848 242 /
0 differing / 0 non-RAM`, binary `F3059AFF...`. What this leaves in `blocked` is a different mechanism: a
same-chunk callee that **leaves** the chunk, whose continuation is a pc inside *another function*
(`--plan 0x800A05FC` prints that refusal).


## 3. Verification strategy

* **The gate is the contract, unchanged.** `tools/invariant.ps1`: handover 1 680, popup
  `A81F3E35…`, content `54CB46BD…`, save 1 348 992 / 29 344 B. A native replacement that moves any
  of them is wrong.
* **Differential testing per function**: the oracle (recompiled PPC binary) and the native build
  must agree on guest memory at function boundaries. This is the piece that makes Phase 2
  tractable at scale and is Phase 1 work (a harness that runs both and compares a defined memory
  range per call).
* **Scene captures**: the 12-frame field set and the six matched frames already exist as
  additional picture references.

## 4. Honest effort arithmetic

* **First playable native slice** (Boot → title → cave, 99 % of dispatches): **449 game functions,
  449 776 B of PowerPC assembly to turn into C** (plus 90 SDK/libc functions the port implements and
   29 functions already C). At ~1 KB / ~250 instructions per function, and at the pace of
   *behaviour-equal* C (no MWCC matching, no objdiff 0 % loop) of roughly 1-3 hours each, that is
   **450-1,350 agent-hours, i.e. 3-5 months of continuous work**. The platform layer runs in
   parallel and is no longer the critical path.
* **The whole measured path** (everything the 3 520-frame run executes): **3 024 game functions /
   1 921 252 B** — 6.8x the slice by bytes, so **most of a year**, consistent with the earlier
   estimate but now derived from the inventory rather than assumed.
* **The whole game** (all chapters, all menus, all battle systems): a multiple of that — the
  coverage run measures one path only. The honest statement is "2-4x the slice for the full game",
  i.e. most of a year of continuous work: not "years of community effort", and not "one more
  session".
* **What it buys**: no per-block dispatch (105 ns/block and 321 000 blocks/frame disappear), no
  emulated memory accessors, no EFB readback synchronisation, no double render, no 82 `TLS_*`
  switches. The cave frame becomes whatever the native renderer costs — the same order as any
  native Wii-era game on this hardware (single-digit to low-teens ms), not ~53 ms.

## 5. What stops

* Runtime optimisation of the translation layer (deferred copy servicing, present-path work,
  recompiler tuning) is **deprioritised**. It is not wasted work: it produced the instruments
  (§5c.46 AP-CE's copy split, `TLS_COVERAGE`) and the gate that the whole port is verified
  against — and it stays available if the port stalls.
* Track A stops optimising for `progress` (binary match %) and optimises for **executed coverage**
  (`logs_ap/coverage.tsv` rank order, behaviour-equal C).
* New GX-semantics work in the hand-rolled layer stays frozen (`AGENTS.md` §1).

## 6. Metrics to track from now on

| metric | source | today |
|---|---|---|
| executed functions with readable C | `coverage.tsv` + Track A's C set | **~15 % of samples** (84.7 % named, not the same thing as C) |
| dispatches covered by C functions | same | to be established |
| gate references identical | `tools/invariant.ps1` | PASS (with `TLS_NATIVE_CHARGE=1` too) |
| **functions migrated to native C and ACCEPTED** | `port/native/manifest.tsv` | **1 248 rows** (5c.46 AP-DI: 1 204 + **67 LOOP rows** emitted from 21 untouched functions, **1 held back** on a measured 59-cycle drain and 22 pruned by the ledger, so **44 accepted and every one dispatched** - a REGION that contains a back edge HANDS ITS LOOP HEAD OVER behind the chunk's own decrementer test and pays the chunk's own per-block cycle costs, so its charge is **0**: 38 670 597 loop yields, every one charged 0. Gate PASS attempt 1 twice (1 270 then 1 248 rows), `[NativeCharge] 43 726 532` = `[NativeLedger]`, `[NativePiece] 54 055 500 / 0 wrong pc / 0 wrong lr / 0 wrong drain`, `[NativeMem] 972 715 642 / 0 differing / 0 non-RAM`, binary `141583AE...`. It found three more defects (the region body must enter at its own pc; `stwux` updated rB instead of rA; one held row's 59-cycle drain) and added `MISMATCH-DC`. Before that: **1 204 rows** (5c.46 AP-DH: 1 179 + **57 REGION rows** - a piece that contains a branch, rendered as C control flow with one row covering every exit - of which 32 were pruned by the ledger and 25 dispatched 3 229 477 calls, **every one charged 0**; the block total moved -59. Gate PASS attempt 1 twice (1 236 then 1 204 rows). The 73 loop-containing region pieces were then refused on a MEASURED over-charge (row 0x800C0AF0: guard 1057/call, 1.1 G blocks) until AP-DI handed the back edge over - which is what landed, at charge 0. Before that: 1 179 rows** (5c.46 AP-DG; 5c.46 AP-DH left the row set unchanged and added the multi-exit form as tooling - see §2. 5c.46 AP-DH did NOT accept a batch: the 57 loop-free region rows are check-clean and gate-unmeasured because the host stopped being quiet; the 73 loop-containing region rows are refused on a measured 1.1 G-block over-charge. Before that: 904 rows** (5c.46 AP-DF: 888 + **16 RETURNING pieces** — every split function's epilogue, a `ret:<off>` row whose probe puts the oracle sentinel in the frame slot its epilogue loads lr from, so the piece's own return is what gets CHECKED; 1 752 108 calls, 0 wrong pc, gate PASS attempt 1 and a block delta of **+56**, the 56 calls whose oracle ran a block at all. The charge lesson: a same-chunk TAIL is credited one block, a same-chunk RETURN piece is not, and `guard − 1` failed the gate. Before that, AP-DE, 2026-11-04: 778 + **108 rows EMITTED from 19 untouched functions** across two passes — 81 of 132 dispatched and accepted, then 27 of 37 — plus **two held bodies REVIVED**; gate **PASS attempt 1** at the unchanged references, **zero `[NativeCheck]`**, `[NativeMem] 798 759 412 / 0 differing`, `[NativePiece] 31 184 979 / 0 wrong`, `[NativeCharge] 43 303 288` = AP-DD's 41 720 224 **+ 750 198 + 832 866, the two whole-function rows' own guards** (the 108 piece rows charge zero), binary `5CF60FD6…`. The finding: **the locked L1 scratchpad (0xE0000000) is a JOURNALABLE region, not MMIO** — it is a host buffer the runner owns — which is what re-admitted `0x800B4390` (the paired-single walk, held for duplicating the PSQ model) and `0x800B543C`, and their output is now compared byte for byte. Also measured: the piece that RETURNS (every split's epilogue) is emitted but **cannot be checked yet** — the oracle chains into a same-chunk caller — 16 rows, 303 523 wrong pc, removed; and the 300-frame check is only evidence when its length covers the batch's band). Before that: **778 rows** (5c.46 AP-DD: 736 + 103 EMITTED, 42 dispatched and accepted, 61 pruned; gate PASS attempt 1, `[NativeMem] 611 866 320 / 0 differing`, `[NativePiece] 24 875 165 / 0 wrong`, `[NativeCharge] 41 720 224` = AP-CV's 41 693 504 **+ 26 720, which is the new in-block row's callee** — 24 768 absorbed dispatches, the first legitimate move of that total; binary `9E8595CD…`; the in-block call inside a PIECE is emitted by the table now, and a high-half-immediate bug (`xoris`) that had been invisible to every static instrument was caught by the 300-frame check). Before that: 736 rows (5c.46 AP-DC: 646 + 106 EMITTED from five untouched functions, minus 16 that never dispatched; gate PASS attempt 1 at the unchanged references, `[NativeCharge] 41 693 504` **unchanged**, `[NativeMem] 588 460 850 / 0 differing`, `[NativePiece] 24 495 526 / 0 wrong`, binary `94650946…`; the emitter's refusals are now ONLY the branch pieces (271, the multi-exit form) and the in-block-call pieces (31) — a hex-immediate fix alone was worth 56 rows across the survey). Before that: 646 rows (5c.46 AP-DB: 576 inherited + 124 EMITTED from four untouched functions, minus 49 that never dispatched and minus the 5 inherited never-dispatched rows; gate PASS attempt 1 at the unchanged references, `[NativeCharge] 41 693 504` **unchanged**, `[NativeMem] 580 680 972 / 0 differing`, `[NativePiece] 23 736 017 / 0 wrong`, binary `AFA1F3B5…` in `logs_ap/exe_batch17.sha256`; the emitter's table was extended to the float/paired-single/ALU families by calling the core helpers the chunk calls, and **the vehicle could not hold the 700-row manifest at all** until the replacement gate's fixed 1 024-slot hash table was sized from the label count — it spun at the first dispatch at 1 027 labels). Before that: 576 rows (5c.46 AP-DA: 378 + 198 - six functions in one pass, ALL EMITTED by `tools/port_emit_pieces.py` from the plan (`fn_800AAE2C` 43, `fn_800AB774` 29, `layout_drawPane` 29, `fn_80073A6C` 21, `fn_800742C8` 28, `atn_ComDrawTextureMask_execute` 28, `atn_ComDrawFont_execute` 20); gate PASS with zero `[NativeCheck]`, `[NativeMem] 572 507 604 / 0`, `[NativePiece] 21 301 074 / 0 wrong`, `[NativeCharge] 41 693 504` **unchanged**. 46 of the 244 emitted rows were never dispatched and were removed - and 5 rows inherited from earlier sessions have never dispatched either, which is the next session's first errand). Before that: 378 (AP-CZ: 282 + 96 - `gx_drawScreenQuad` is 96 of its 119 pieces, EMITTED from the plan by `tools/port_emit_pieces.py` (96 emitted, 23 refused), the hottest function left at coverage rank 26; gate PASS with zero `[NativeCheck]`, `[NativeMem] 572 340 364 / 0`, `[NativePiece] 20 352 108 / 0 wrong`, `[NativeCharge] 41 693 504` **unchanged** - +1 876 392 calls = 94 rows x 14 892 + 2 rows x 238 272, and the two hot rows are the per-vertex loop body at 16 vertices x 14 892 quads). Before that: 282 (AP-CY: 226 + 56 - `fn_80219F84` is 56 of its 121 pieces, the whole field parser, at ~1.8 instructions per row; gate PASS with zero `[NativeCheck]`, `[NativeMem] 568 051 468 / 0`, `[NativePiece] 18 475 716 / 0 wrong`, `[NativeCharge] 41 693 504` **unchanged** - 55 rows x 1 904 + 1 181 = 105 901 new calls at zero charged blocks; the entry piece ran 1 181 times against 1 904 for every continuation, which is AP-CS 5s same-chunk-caller rule at 38 % instead of a few). Before that: 226 (AP-CX: 173 + 53 — `fn_800AE568` is 53 of its 65 pieces from ~250 instructions, ~4.7 per row, the densest source in the queue; gate PASS with zero `[NativeCheck]`, `[NativeMem] 567 704 940 / 0`, `[NativePiece] 18 369 815 / 0 wrong`, `[NativeCharge] 41 693 504` **unchanged** - 52 rows × 1 734 dispatches + 1 = 90 169 new calls at ZERO charged blocks; the charge-counter question is closed: the 1 038 059 blocks were a substitution between `cmpr_encodeTexture`'s row and its in-block callee's own leaf row, reproduced to the digit by a per-pc ledger). Before that: 173 (AP-CW: 164 + 9 from `atn_Model_loadNodeMatrices`, 9.4 M dispatches at zero charged blocks). Before that: 164 (AP-CV: 123 + 41 from `fn_80095300` 28/31 and `fn_800CE6E0` 13/20 pieces). Before that: 123 (AP-CU), 95 (AP-CT), 83 (AP-CS), 66 (AP-CR's in-block call), 62 (AP-CQ's splits), 55 (AP-CP's tail calls), 52 (AP-CO), 33 (AP-CL's pilot) |
| **the call wall, priced** | `python tools/port_split_bl.py --classify` | of the 400 game functions in the 99 % slice, classified from the EMITTED code: **71 leaf** (54 with rows), **169 split** (8 tail-only, all done, + 161 real splits = 2 157 pieces), **8 inline**, **13 mixed**, **62 blocked** (an in-chunk callee that leaves the chunk — the one class that still needs pieces keyed inside another function), **77 indirect** (`bctrl`). **190 expressible, 132 migrated + 22 partial = 154 with rows** — now with every function's epilogue expressible (AP-DF); `--classify` prints `partial` separately because a function whose prologue is refused has no entry row), so **110 untouched functions / 297 clean pieces** remain — and the top 16 of them emit 97 rows of which 16 are returning pieces the probe cannot check yet, i.e. ~2-8 usable rows per function |
| native build reaches frame N | `port/` target | not started |
| PPC fallback functions executed per frame | runner instrumentation | 3 664 on the measured path |

## 7. First three actions

1. **Phase 0 (done):** coverage meter + this document + Track A's brief re-pointed.
2. **Phase 1 start:** `port/` skeleton compiling `src/` for x86-64 with the platform header and a
   `be16/be32` discipline, and the differential-test harness stub.
3. **Phase 2 start:** Track A takes the top 47 (`coverage.tsv`) — 80 % of dispatches — as its
   first behaviour-equal-C batch, skipping SDK/libc entries on the list.
