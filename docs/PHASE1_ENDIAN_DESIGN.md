# PHASE 1'S LINK TARGET — THE ENDIANNESS RETROFIT, DESIGNED AND PROTOTYPED

> 5c.46 **AP-EX**. `src/` is read-only by project rule, so this cannot be an edit to the decompiled
> files. It is a **build-side source transform over the generated copy** plus a **guest-memory access
> contract**, and both exist and are measured: `tools/port_endian.py`, `port/include/tls_be.h`,
> `tools/port_build.py --be`. The transformed tree compiles **990/990**, the accessor contract is
> verified against known big-endian vectors, and the residual is **named and priced** — it is *not*
> "0 left".

## 1. The problem, measured

`python tools/port_build.py --endian-scan` (AP-DZ4) and `python tools/port_endian.py --scan`:

| reading | value |
|---|---|
| translation units that COMPILE on x86-64 | **990 of 990** (100 %), 8 excluded — Phase 1 is **not** a compile problem |
| units holding a pointer pun | **291** |
| pointer pun sites (`*(T *)(...)`) | **1 017** |
| — of those, `u32` | **764** (75 %) |
| — `f32` | **158** |
| — `u8`/`s8` (**no byte order — no rewrite needed**) | **73** |
| — `u16` / `u64` / `s32` | 18 / 3 / 1 |
| sites a transform must handle | **944** |
| **sites that WRITE** (`=`, `op=`, `++/--`) vs read | **603** writes / **414** reads |
| base shapes | `(expr)` 771, plain `*p`/`*p[i]` 246 |
| worst units | `game_net_patch_apply.c` 53, `game_net_voice_chat.c` 53, `game_town_castle_gate.c` 33, `game_drv_gx_transform.c` 24, `game_net_sdk_051.c` 24 |

**Why the write/read split is the whole design**: 59 % of the sites are LVALUES (`*(u32 *)((u8 *)p + 0xbe80) = 0;`).
An expression-level rewrite (`#define LOAD(p) …`) cannot touch an lvalue, so the retrofit has to be a
*statement* transformer, and its rule set is "read → accessor call, write → store call", in that order.

**And why the byte accesses matter**: 73 sites are `*(u8 *)…`, which is byte order free. A retrofit
rule that blindly swapped every pun would corrupt them. The scan's headline (1 017) is therefore 7 %
larger than the work (944).

## 2. The three mechanisms, and why two were rejected

**(a) A word-swapped guest image.** Keep every 32-bit guest word byte-reversed in the host buffer so
`*(u32 *)p` is right. **Rejected by the tree's own numbers**: it breaks the 73 byte accesses, every
`memcpy`/`memset` on guest buffers, the GX FIFO dumps, and the runner's existing memory model, which
already serves the recompiler and 2 259 native rows through `mem_read32`/`mem_write32`. It would also
be a *global* invariant that no per-file evidence can check.

**(b) Make the decompiler emit accessors and regenerate `src/`.** Out of scope: `src/` is read-only,
and regenerating it would invalidate the per-function match proofs the decompilation is graded on.

**(c) The per-site typed accessor transform over a GENERATED COPY — chosen.** `port/generated/c_only`
is already a generated copy (`tools/port_split.py`), `port/generated/` is untracked, and the build
already compiles out of it. A transform there changes no read-only file, is reproducible from the
tool, and — the deciding property — **its refusals are countable**, so "how much of the tree is
retrofitted" is a number rather than a claim.

**Not a mechanism, but worth stating**: the *shipped* Track B runner does not need any of this. Its
endianness correctness comes from the chunks and the port bodies calling `mem_read32`/`mem_write32`.
This work is for Phase 1's endgame — linking the whole decompiled tree as the product instead of
piece-by-piece replacement — which is why it is a design item and not a bug.

## 3. The contract: `port/include/tls_be.h`

Byte-wise, unaligned-safe, aliasing-free accessors, one pair per guest type:

```c
u32 tls_be32_ld(const void *p);        void tls_be32_st(void *p, u32 v);
u32 tls_be16_ld(const void *p);        void tls_be16_st(void *p, u32 v);
u64 tls_be64_ld(const void *p);        void tls_be64_st(void *p, u64 v);
f32 tls_bef32_ld(const void *p);       void tls_bef32_st(void *p, f32 v);
f64 tls_bef64_ld(const void *p);       void tls_bef64_st(void *p, f64 v);
```

Three decisions inside that header:

1. **Byte-wise, not `bswap(*(u32 *)p)`.** The sites are at unaligned offsets (`+ 0xc8`, `+ 0x5e8`)
   off pointers that can themselves be unaligned (`((u8 *)p + 0x12a4)`), so a typed load would be an
   alignment fault risk and a strict-aliasing violation. GCC folds the byte assembly back into one
   load + `bswap` wherever it can prove alignment; where it cannot, correctness was the tiebreak.
2. **Floats go through their BITS, never an FPU conversion.** A `(f32)` cast of a swapped word is
   correct for every normal value and *rounds a signalling NaN* — the same reason the chunk-level
   `f32` helpers are bit-level (`AP-EI`). `tls_bef32_ld` swaps the word and `memcpy`s it into a float.
3. **The header is force-included by the BUILD (`-include port/include/tls_be.h`), never `#include`d
   by the transformed source.** The generated copy keeps no include of its own, so re-running
   `tools/port_split.py` and the transform in either order produces the same tree, and the contract
   lives in one place.

**Verified** (`build/be_test.c`, compiled and run — all vectors pass):

```
be32 0x41480000          (12.5f's bits, read big-endian)
bef32 12.5000 ; bef32+4 1.0000
st bytes DE AD BE EF ; roundtrip OK
f32 store -> 12.5000
be16 0x1234 ; be64 0x0102030405060708
```

## 4. The transform: `tools/port_endian.py`

| source shape | rewritten to |
|---|---|
| `*(u32 *)(E)` (read, any expression context) | `tls_be32_ld((E))` |
| `*(u32 *)(E) = V;` | `tls_be32_st((E), V);` |
| `*(u32 *)(E) op= V;` | `tls_be32_st((E), tls_be32_ld((E)) op (V));` |
| `*(u32 *)(E)++;` / `--` | `tls_be32_st((E), tls_be32_ld((E)) + 1);` |
| `*(f32 *)(E)` / `= V` | `tls_bef32_ld((E))` / `tls_bef32_st((E), V)` |
| `*(u8 *)…`, `*(s8 *)…` | **untouched** — a byte has no byte order |
| `*(T *)0x80003118` (absolute) | **REFUSED** — needs the memory hook, see §6 |

**It refuses rather than guesses.** A site is refused when the deref is not the whole left-hand operand
of a plain statement, when the operand cannot be bracketed (a bare `&sym` defeated the first version —
all 69 refusals were that one shape), or when the type has no accessor. The tool prints the accounting
every run, and the identity it enforces on itself is:

```
rewritten + refused + byte-access == the census
   934   +   10   +     73        ==  1 017      (after the `&operand` fix)
```

**Result**: **934 sites rewritten (367 reads / 567 writes) across 277 units; 73 byte accesses left
alone; 10 refused.**

## 5. Verification today

1. **Compilation, not claims**: `python tools/port_build.py --src port/generated/c_only_be --out
   build/port_be --be --endian-scan` reads **990/990 units compile (100 %)**, 8 excluded — the same
   pass rate as the untransformed tree, so the transform introduced **zero** compile regressions
   across 934 rewrites in 277 files.
2. **The build's own scanner agrees**: on the transformed tree it reads **31 units / 75 pun sites**,
   down from 291/1 017 — and 75 = 73 byte accesses + the absolute-address refusals that live in
   compiled units.
3. **The contract is unit-tested** against known big-endian vectors (§3), including the float path and
   both write forms.
4. **Reproducibility**: the transformed copy is generated (`port/generated/` is untracked), so
   `python tools/port_endian.py --out port/generated/c_only_be` is the whole recipe — no committed
   derived source to drift.

## 6. What it does NOT solve — the residual, priced

| class | size | what it needs |
|---|---|---|
| **absolute-address puns** (`*(u32 *)0x80003118`) | **10 sites** (3 in `OSMemory.c`, 7 in excluded runtime units) | `tls_guest_ptr(u32 guest_addr) -> void *` — **a Phase-1 memory-model hook**, not a byte-order question: the runner's MEM1/MEM2 mapping has to be exposed to the decompiled tree |
| **typed guest-pointer VARIABLES** (`u32 *q = (u32 *)p;` then `*q` / `q[i]`) | **126 dereference sites in 18 units** (50 of them in the excluded `msl_c.c`, so **76 in compiled units**) | a second pass that tracks the declared type of a pointer variable and rewrites its derefs the same way. The transform sees the *cast-and-deref* idiom only; this class is invisible to it, measured rather than assumed |
| **byte accesses** | 73 sites | nothing — correct by construction |
| **struct copies / `memcpy` on guest buffers** | not counted, not needed | byte-exact in either byte order |

So the honest state of the retrofit is **934 of 1 017 idiom sites done mechanically (92 %), with 79
sites in compiled units left** — 76 typed-pointer derefs and 3 absolute addresses — and both residuals
are named with a mechanism attached. That is the design question answered: it is a transform, the
transform works, and what remains is a type-tracking pass plus one memory hook.

## 7. Build wiring (as implemented)

```
python tools/port_endian.py --scan                        # the census
python tools/port_endian.py --out port/generated/c_only_be   # the transformed copy
python tools/port_build.py --src port/generated/c_only_be --out build/port_be --be --endian-scan
```

`--be` adds `-include port/include/tls_be.h` to the compile line; it is the only build change, and it
is a flag, so the untransformed tree still builds exactly as before (`--src port/generated/c_only`
without `--be` is the current 990/990 probe).

## 8. Next steps, in order, when this becomes the session's target

1. `tls_guest_ptr` (10 sites, and it is the hook every future absolute access needs).
2. The typed-pointer pass (76 sites in 17 units) — a type-tracking rewrite of `T *v = (T *)…` and its
   derefs, refusing on any escape (passed to a function, stored in a struct).
3. The **link**: the tree compiles to objects but does not link yet, and that is the actual Phase 1
   milestone — 990 objects + the platform layer + a `main` that boots MEM1/MEM2, the DVD image and the
   GX FIFO hook. The endianness retrofit is a prerequisite for *correctness* after the link, not for
   the link itself; the link should be attempted once (1) and (2) are in, or knowingly before.
