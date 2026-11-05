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

## `bl` callers: the continuation split (5c.46 AP-CQ)

A function that CALLS another guest function is migratable now, but **not as one body**. The callee
has to be run by the chassis, and the only way to hand it back is to return its pc - so the caller is
CUT at every `bl` into **pieces keyed by the pc the chassis dispatches**: the entry, then each
continuation address. One file per piece, exactly the shape above, plus the continuation column.

**Ask Track B for the piece table, do not derive it by hand:**

```powershell
python tools/port_split_bl.py --plan <name> --asm --rows
```

It reads the *generated chunk* (`build/recomp/generated/chunks/*.c`) rather than the `src/` asm, so
the piece pcs, the call targets and the continuation addresses are the ones the recompiler actually
uses, and it refuses the two classes that are not expressible yet (a call whose target is in the
SAME chunk - the callee ran inside the same block; and `bctrl`/`bctr`/`blrl` - a data-dependent
exit). `--asm` prints each piece's instruction listing, `--rows` the manifest row template.

The rows, for `fn_800C08B0` (the first one migrated this way):

```
// PORT-ROW: 0x800C08B0  tls_native_fn_800C08B0  pc  u32  0x80617A10  0x800C08F0
// PORT-ROW: 0x800C08F0  tls_native_fn_800C08F0  pc  none
```

* column 5 = **the pc this piece hands the chassis** (the callee). It is the oracle's stop.
* column 6 = **the continuation**: the body sets `cpu->lr` to it before returning the callee pc, so
  the callee returns there. `tls_native_verify_piece` compares BOTH the returned pc and that lr
  against the original's block, so a wrong target/continuation names the row.
* the **last piece has 4 columns** and returns the pc to continue at: the caller's lr, which the
  assembly restores from the frame (`lwz r0, 0x14(r1); mtlr r0; blr`). `cpu->lr` at that moment is
  the CALLEE's return address, not the function's, so the frame read is not optional.

**The frame is guest memory in a piece, unlike in a whole-function body.** The callee runs between
the pieces, so the entry piece must reproduce the prologue literally - `stwu r1, -N(r1)`,
`mflr`/`stw r0, N+4(r1)`, any `stw r31, ...` - and the continuation piece must restore what it
reads. Those stores are dead memory (below `entry_sp`, plus the caller's 8-byte linkage area at
`entry_sp+4`), which the probe excludes from the store comparison and still rolls back. Keep the
original's order; do not "keep locals in C variables" across a call.

**What a piece may not do:** dispatch a callee whose target is in its own chunk (the original ran it
inside the same block), call anything indirectly, or leave the guest register state at the boundary
different from the original's - the next piece and the callee both read it.

Verification is per piece and mechanical: charge = the piece's own loop suspensions only (a
non-looping piece charges **zero** blocks), stores compared byte for byte, and the next pc + lr
compared against the original's block. Two pieces of `fn_800C08B0` were accepted with the run's
`[NativeCharge]` total unchanged, which is the point: the callee's dispatches are the chassis's.

## In-chunk calls: `tls_native_guest_call` (5c.46 AP-CR)

A `bl` whose target is in the **same 16 KB chunk** is NOT a piece and must not be cut. The recompiler
emitted `ctx->lr = <cont>; goto label_<callee>;` for it — the callee ran INSIDE the caller's block, so
cutting there would add two chassis dispatches the original never spent. The body makes the call
itself, in its own block:

```c
#include "cpu/cpu.h"
#include "tls_native_decls.h"        /* tls_native_guest_call */

u32 tls_native_fn_XXXXXXXX(CPUState* cpu, ...) {
    /* ... the prologue reproduced in guest memory, see below ... */
    /* 800A0A20: bl 0x800A05AC   <-- the site list comes from --plan --rows */
    cpu->gpr[3] = node;              /* the arguments the callee reads */
    cpu->gpr[4] = mem_read32(cpu, row + 4u);
    cpu->gpr[5] = last;
    tls_native_guest_call(cpu, 0x800A05ACu);
    const u32 found = cpu->gpr[3];   /* the callee's r3, exactly as the `bl` left it */
    /* ... continue in C ... */
}
```

**Ask Track B for the site list, do not derive it by hand:** `--plan <name> --rows` prints every
in-block call the body must make, in site order, and `--check-rows` fails a manifest row whose body is
missing one.

What this costs you, and why:

* **The frame is guest memory here too.** The callee is dispatched with r1 pointing at your frame and
  builds its own below it, so reproduce `stwu` / `mflr`+`stw r0, N+4(r1)` / `stmw` literally and
  restore r24..r31 + lr from the frame in the epilogue. Keeping locals in C variables across the call
  is CORRECT (they are callee-saved in the guest too) — but the frame bytes must be there.
* **Do not call the callee's native row.** The reference chunk ran the ORIGINAL code in-block, so the
  in-block call runs the original too. A migrated callee is invisible here (and its native charge is
  not paid, which is why the run's `[NativeCharge]` total moves in a way that CLOSES arithmetically).
* **Charge nothing.** The oracle's probe runs the whole original function and its `guard` already
  counts the yields inside the callee (it re-dispatches them the same way). Measured: one row,
  175 030 in-block calls absorbing 3 521 542 dispatches, gate PASS with the references unchanged.
* **Leave the guest registers as the original did**, including the ones the callee reads (r3..r5) and
  the ones the epilogue restores.
* If the callee's OWN execution leaves the chunk (a cross-chunk call inside it), the original's block
  ended there and no body can resume — `tls_native_guest_call` refuses it (`INLINE-LEFT-CHUNK`) and
  `--plan` refuses the row before you write it. Those are the "blocked" class.

A caller can have BOTH shapes. `fn_8007A36C` is 3 pieces (two cross-chunk `bl`s) with an in-block call
inside piece 1; the three pieces were accepted, dispatched 372 702 times each, charging 0 blocks.

**One honest limit, for the reviewer:** a piece or body whose in-block call sits behind a branch the
gate's data never takes is NOT proven by the gate. `fn_8007A36C`'s in-block call fired zero times in
3 520 frames (`[NativeInline]` unchanged). Read `[NativeInline]`'s per-pc lines, and prefer call sites
that are unconditional.

## In-chunk calls, second half: the RETURN (5c.46 AP-DL)

An in-chunk call has two hand-over points, and the second one is not optional:

* **The call itself suspends only when the callee is BEHIND the site.** DolRecomp writes
  `ctx->lr = <cont>; if (downcount <= -BUDGET) { pc = <callee>; return; } goto label_<callee>;` for a
  *backward* callee (typically a self-recursive call) and a plain `goto` for a *forward* one. A body
  that emits the pre-call test at a forward site stops the dispatch where the original still had work
  to do. `port_split_bl.py --plan` prints which kind each site is (`YIELD … bl` with the
  `PRE-CALL suspend test` note, or only a `CONT` line).
* **The RETURN is a hand-over at every site.** The callee's `blr` does not simply continue: it sets
  `pc = lr & ~3` and jumps to `return_dispatch_<chunk>`, which tests the decrementer *before* it
  resumes at `label_<continuation>`. So when the body's in-block call returns, it must do the same:
  `if (tls_native_call_continuation(cpu, <cont>)) return <cont>;`. `--check-rows` fails a yielding
  row whose body does not hand its continuation over.
* **Charge nothing for it either.** The hand-over pc is one the chassis dispatches itself, so it is
  the same zero as a loop head — not a dispatch the row has to pay for.


### Three rules a body must not get wrong (5c.46 AP-CS, all measured by the gate)

* **`rlwinm rD,rS,SH,0,31` is a ROTATE.** Write `tls_rotl32(x, SH)`, never `x << SH`: when the mask
  spans the whole word the bits that leave the top come back at the bottom, and a shift is wrong
  whenever they do not. A mask that does NOT span the word (`0,29`, `0,27`, `1,31`, `31,31`, `16,31`)
  is a shift/mask and C's `<<`/`>>`/`&` are exact. This one cost a gate run: the wrong body flipped a
  branch and the gate reported `MISMATCH-PC` plus a store the original made and the body did not.
* **A piece is not a range of instructions.** `python tools/port_split_bl.py --plan <pc>` prints
  `BRANCH … MERGE` when a branch lands on another piece's entry pc: the original's `goto` ran that code
  in the SAME block, so YOUR body must run it too (duplicate the epilogue there). Returning that pc
  instead adds a chassis dispatch the original never spent, and the picture moves.
* **A piece's frame work is exact, not decorative.** Save/restore lr, r31..rN and any `stfd` slot in
  guest memory exactly as the assembly does, and restore what the epilogue restores - the oracle
  compares the stores byte for byte and the pc/lr the piece continues at.
