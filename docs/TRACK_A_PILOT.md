# TRACK A PILOT — the measured cost of one migration (2026-11-03)

**Read this before anything else.** You are one of **three Track A pilot agents**. The project's
destination is a native x86-64 build; the static-recompilation runner is the delivery vehicle. Track B
has built the vehicle: a decompiled function becomes a row in `port/native/manifest.tsv`, runs natively
inside the game, and is accepted only when the gate passes under `TLS_NATIVE_CHARGE=1;TLS_NATIVE_CHECK=1`
with **zero** `[NativeCheck]` lines and **`[NativeMem] … 0 differing byte(s)`**. Two functions are
accepted so far (`0x800A05AC`, `0x8008CD1C`).

What no session has measured is the **marginal cost of one more migration** — the number that decides
how many agents are worth running. This pilot measures it: three agents, file-disjoint partitions,
leaf functions only, one deliverable shape that Track B absorbs without a porting pass.

## The deliverable, and why this shape

Write **one file per function** in `port/decompiled/`:

```c
/* Port of <name> (0x<PC>, <bytes> B, <file>) - what it does, read off the assembly.
 *   ASM: src/<file>:<line>
 * One short paragraph, the way port/native/fn_8008CD1C.c does it.
 */
// PORT-ROW: 0x<PC>  tls_native_fn_<PC>  <s32|u32|f32|void>  <arg types or none>
#include "cpu/cpu.h"

<ret> tls_native_fn_<PC>(CPUState* cpu, <args>) {
    ...
}
```

* `// PORT-ROW:` must be exactly that, on one line, because `tools/port_pilot.py --absorb` reads it.
* **`src/` C is NOT the deliverable.** Track A's `src/` functions take guest *pointers*; the vehicle's
  guest RAM is a big-endian image addressed by `u32`, so every `src/` function needs a hand-written
  wrapper before it can run — that wrapper is exactly the per-function cost this pilot exists to
  remove. Write the body in the vehicle's own form instead: `CPUState*` first, `u32` arguments, every
  access through `mem_read*`/`mem_write*`.
* Use [port/native/fn_8008CD1C.c](../../port/native/fn_8008CD1C.c) as the style reference and
  [port/native/fn_800A05AC.c](../../port/native/fn_800A05AC.c) as the simple case.

## Rules — a body that breaks one of these cannot be accepted

1. **Guest memory is big-endian, so the accessor does the swap and nothing else may.** Every read/write
   of guest memory goes through `mem_read8/16/32`, `mem_write8/16/32` (declared in `cpu/cpu.h`).
   Never cast a guest address to a pointer, never `memcpy` guest memory, never use a struct overlay,
   and **never use an MSB-first bitfield over a guest word** (`{ u32 hi:27; … }` is correct for
   big-endian MWCC and lands in the opposite half on x86-64 - and it compiles). Get the value through
   the accessor and then use explicit shifts and masks.
2. **Arguments**: list, in order, every GPR **and FPR** the body reads before writing it (`r3`, `r4`,
   …, `f1`, `f2`, …). The generated case passes `gpr[3+k]` to the k-th integer argument and
   `fpr[1+m]` to the m-th float argument (the PowerPC ABI files the two classes independently), so a
   register you read but do not declare arrives as garbage. Mixed signatures are supported:
   `u32,f32,u32` means r3, f1, r4. Extra declared arguments are harmless; missing ones are a bug.
   Declare all integer arguments before the float ones in the same parameter order the asm reads
   them, and keep that order in the body.
3. **Return**: `s32`/`u32` when the body computes a value into `r3`, `f32` when it computes `fpr1`,
   `void` when `r3` is left as it arrived (a pure store function). The gate compares the declared
   result register, and `void` means "accepted on the stores".
4. **No calls.** The body must not call another guest function, directly or by tail branch. If the asm
   has `bl <symbol>`, `b <symbol>` (not a `lbl_*` local label), `bctrl`, `bctr` or `blrl`, **STOP and
   report `BLOCKED calls`** — that class is not migratable yet (it is the next session's wall).
5. **Paired singles**: `psq_l`/`psq_st` with `GQR0` type float convert through the PSQ register and
   **flush a denormal result to +0** on store (`cpu.c: psq_store_value`). Reproduce that as a bit test
   (see `fn_8008CD1C.c`). If the function depends on a non-float GQR type, report
   `BLOCKED gqr-type` rather than guessing.
6. **Aliasing order**: if the original loads everything before storing (a snapshot copy), keep that
   order. Do not "improve" the original's order.
7. **No FP environment changes**, no `printf`, no globals, no host state. Read-only locals.
8. **Stores must be MEM1/MEM2.** A store to the GX FIFO or a hardware register is not representable
   in this class (the oracle refuses it) — if the asm stores to `0xCC…`/`0xCD…` or an MMIO address,
   report `BLOCKED mmio`.

## The loop, per function

1. Read the asm block (`src/<file>:<line>`) and the surrounding helpers it uses
   (`grep`/`resolve` in `config/symbols.txt` for addresses). Read the function's callers only if you
   need to know a structure's layout.
2. Write `port/decompiled/fn_<PC8>.c` in the shape above.
3. Compile it — this is the only local check, and it must pass before you move on. Use **exactly** the
   flags the runner uses for `port/native/*.c` (`tools/recomp_harness.py`), **without**
   `-include port/include/tls_port_types.h` (that header is for the `src/` tree and its `read_be16`
   clashes with `common/types.h`, which `cpu/cpu.h` pulls in):

```powershell
tools/w64devkit/bin/gcc.exe -std=gnu11 -O2 -fno-strict-aliasing -c port/decompiled/fn_<PC8>.c `
  -o build/port_pilot/fn_<PC8>.o -I recomp -I tools/DolRecomp/src -I port/include `
  -I build/recomp/generated -w
```

4. Append one line to `port/decompiled/REPORT_agent<N>.tsv` (header written by you first):

```
pc	name	file	bytes	status	iterations	minutes	args	ret	notes
```

`status` is `DONE`, `PARTIAL` or `BLOCKED <reason>`; `iterations` = write→compile→fix cycles;
`minutes` = wall-clock minutes you spent on it (check the clock); `notes` = anything a reviewer must
know (a structure offset you inferred, a denormal/NaN caveat, an assumption).

5. Move to the next function **in rank order**.

## Hard limits

* **Never** run `build/recomp/tls_runner.exe`, `Play_TheLastStory.bat` or `tools/invariant.ps1` — the
  runner is Track B's instrument and only one may exist at a time.
* **Never** edit `port/native/manifest.tsv`, `recomp/`, `src/`, `tools/`, or run `git`. You only create
  files under `port/decompiled/` and `build/port_pilot/`.
* **Never** rebuild the runner (`python tools/recomp_harness.py build-runner`) — Track B does that.
* **Time box: 4 hours.** Check the clock after every function; when you reach it, stop cleanly and
  report. A partial, compiled, reported set is the deliverable — not a finished partition.
* If a function is out of the expressible class (rules 2, 4, 5, 8), mark it `BLOCKED` and move on. The
  blocked count is a *result* of this pilot, not a failure.

## Your partition

Given in your prompt, one line per function: `rank pc name file bytes asm_line`.


## Tail calls: the `pc` row (5c.46 AP-CP)

A function whose assembly ends in `b <symbol>` (a TAIL call, not `bl`) is migratable today. It needs
no continuation at all, so it is the same one-file shape with two differences:

```
// PORT-ROW: 0x8008CD50  tls_native_fn_8008CD50  pc  u32,u32,u32  0x805F89F0
```

* the `return` column is **`pc`**: the body returns the guest pc to continue at, not a result;
* the optional **5th column** is the tail target in hex. It makes the oracle stop exactly where the
  original's block ended and lets the harness charge one block back when the target is in the same
  chunk as the entry (there the original chained inside the block; the chassis dispatches the callee
  separately, so one block has to be given back - measured, and it is the difference between a PASS
  and a frame-3500 failure).

The body sets the callee's argument registers explicitly and returns the target; `lr` must not be
touched on the tail path, so the callee returns to your caller:

```c
u32 tls_native_fn_8008CD50(CPUState* cpu, u32 dst, u32 a, u32 b) {
    cpu->gpr[3] = b;                 /* the callee's r3 = our r5 */
    cpu->gpr[4] = a;                 /* unchanged */
    cpu->gpr[5] = dst;               /* the callee's r5 = our r3 */
    return 0x805F89F0u;              /* b PSMTXConcat */
}
```

A function with paths that *return* (`blr`) instead of calling returns `cpu->lr` on those paths - see
`port/decompiled/fn_800763C0.c` (a setter with a tail call on one path only). Add a comment
`// TAIL: 0x<target>` next to the PORT-ROW line so a reviewer can see the target without reading the
body.
