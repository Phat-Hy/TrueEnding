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
| **absolute-address puns** (`*(u32 *)0x80003118`) | **10 sites** (3 in `OSMemory.c`, 7 in excluded runtime units) | **SOLVED BY THE MAPPING, not by an accessor** — see §8: with MEM1/MEM2 mapped at their guest addresses these sites are already correct, and **the transform's refusal is the right answer** (rewriting them would be the bug) |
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

## 8. THE DATA LAYER: PUT THE GUEST AT ITS REAL ADDRESS (measured, and it changes the residual)

The link census (§9) is dominated by **331 undefined `lbl_*` symbols** — the guest's static data. There
are three ways to resolve a `lbl_8087FEB8` in a decompiled tree, and the cheapest one is the one this
host allows:

1. **A macro layer**: `#define lbl_X (*(u32 *)(guest_base + (X - 0x80000000)))` — wrong for every site
   that needs a different type or takes the address.
2. **A pointer table** filled at boot: `void *lbl_8087FEB8` — needs every reference rewritten from
   `lbl_8087FEB8[0]` to `((u8 *)lbl_8087FEB8)[0]`, i.e. 331 sites plus every derived expression.
3. **Map the guest at its real address and let the linker script define the symbols.** Then `lbl_8087FEB8`
   IS a host pointer to 0x8087FEB8, every expression in the tree keeps its shape, and — the part that
   matters for §6 — **`*(u32 *)0x80003118` becomes correct too, with no accessor at all**.

**Measured on this host** (`build/guest_map_test.c`, compiled and run):

```
MEM1 at 0x80000000: MAPPED
lbl_test address  : 000000008087feb8
write/read through lbl_test: 41 48 00 00 (inside MEM1)
RESULT: the guest can live at its real address on this host
```

`VirtualAlloc((void*)0x80000000, 64 MiB, MEM_RESERVE|MEM_COMMIT)` succeeds on Win64 and
`-Wl,--defsym,lbl_test=0x8087FEB8` produces a symbol that lands inside it and is read/writable. So the
331 `lbl_*` symbols are a **generated linker script** (one `--defsym` line per referenced symbol, from
the tree's own reference list), not 331 rewrites — and **the 10 absolute-address refusals are correct
as they stand**.

Caveat, stated because it decides the boot design: this binds the port to a **fixed-address** memory
model, which is exactly what a static recompilation wants and what the current runner does not do (it
mallocs). It also means the endianness accessors operate on pointers that are guest addresses — no
translation, one fewer moving part.

## 9. THE LINK, MEASURED (what is actually missing)

`build/link_objs.rsp` (990 objects, the transformed tree) linked with no `main`:

```
undefined reference occurrences: 722 ; distinct symbols: 578
  331  lbl_*   guest DATA (see §8 — a generated linker script)
  153  fn_*    guest CODE no compiled unit defines
   94  everything else:
        41  game functions (dialog_renderWindow, bloom_processPasses, msg_formatTextWithAlignment, …)
        23  OS* runtime (from the 8 excluded units: OSContext/OSError/OSAlarm/__init_hardware/memcpy/memset/msl_c/msl_cpp)
        11  compiler/libc intrinsics
        10  game statics (DCEnable, ICEnable, ICFlashInvalidate, NANDInit, IOS_Close, …)
         8  PPC* helpers (PPCMfl2cr, PPCMtl2cr, … — the cpu/ layer the runner already has)
         1  platform layer
```

**AND IT IS IMPLEMENTED AND RE-MEASURED.** `tools/port_defsym.py --from build/link_undefined.txt`
generates the data script (`PROVIDE(lbl_XXXXXXXX = 0xXXXXXXXX)` per symbol, all 331 inside MEM1), and
the same link with it reads:

```
undefined occurrences: 391 ; distinct symbols: 247      (was 578)
  331  lbl_* resolved  -> 0 remaining
  161  fn_* CODE
   86  others (46 game functions, 23 OS*, 11 intrinsics, 8 PPC*, 6 bus/cache statics)
```

Then `tools/port_link_split.py` asks the TREE which of the 247 are code and which are data — the name
cannot tell (`IpcBufferHi_8087FC68` is data, `PlayRecordCallback_805F7050` is a callback, `dtor_80084684`
is a destructor, and all three carry an address) but the usage can: **a code symbol is CALLED (`name(`),
a data symbol is only referenced**:

```
undefined symbols: 247
  CALLED as a function (needs CODE):            225
  only REFERENCED (data: place at its address):  21
  not in the tree at all:                         1   (WinMain - the boot entry)
```

So Phase 1's remaining work is **three named layers, not a mystery**: (a) the data layer of §8 (one
generated script, 331 symbols); (b) **225 CALLED symbols** (161 `fn_*` + 46 game + 23 `OS*` + 8 `PPC*` + 11 intrinsics …) that no unit
in `port/generated/c_only` defines — the excluded runtime units and the functions whose units are
missing from the tree — plus **21 data symbols with non-`lbl_` names** (`__GXData`, `IpcBufferHi_8087FC68`,
`Scb_807CB600`, …) that need placing at their addresses from the symbol map; (c) a `main` that maps the four regions, loads the DOL/ISO image into MEM1 and
wires the GX FIFO hook. **The endianness retrofit is done for 92 % of the idiom sites and the data
layer is proven on this host; neither is the link's blocker. The 153 missing functions are.**

## 10. Next steps, in order, when this becomes the session's target

1. **The typed-pointer pass** (76 sites in 17 units) — a type-tracking rewrite of `T *v = (T *)…` and its
   derefs, refusing on any escape (passed to a function, stored in a struct). This is the only
   endianness work left in compiled units.
2. **The generated data script** (§8): one `--defsym` per `lbl_*` the tree references.
3. **The missing-function layer** (§9): 153 `fn_*` + 41 game + 23 OS + 10 statics — the excluded units
   are 8 of them; the rest are units the tree does not contain, and that is the biggest concrete item.
4. **The link + `main`**: 990 objects + (1..3) + a boot harness (map MEM1/MEM2/registers at their guest
   addresses, load the image, wire the FIFO hook), then the first frame.
