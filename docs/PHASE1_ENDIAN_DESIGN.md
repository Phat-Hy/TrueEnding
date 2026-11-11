# PHASE 1'S LINK TARGET — THE ENDIANNESS RETROFIT, DESIGNED AND PROTOTYPED

> **AP-EY UPDATES THIS DOCUMENT IN FOUR PLACES, and §11 is the current state.** (1) **The census in §1
> was 123 sites short**: pass 1's pun regex did not accept a `const` qualifier, so `*(const u32 *)…`
> sites were never counted, rewritten OR refused — and the identity `934 + 10 + 73 == 1017` was
> satisfied the whole time. The census is **1 140 sites in 303 units** and the identity is
> **`1051 + 10 + 79 == 1140`**. (2) **Pass 2 exists** (`tools/port_endian_typed.py`): the typed
> guest-pointer VARIABLE class, **74 sites = 51 rewritten + 13 refused + 10 byte**. (3) **Pass 3
> exists** (`tools/port_endian_ptr.py`): the **guest-POINTER pun** class (`*(T **)`, a 4-byte guest
> pointer behind an 8-byte host read/write) — **296 sites: 193 rewritten reads + 103 rewritten writes
> + 0 refused == 296**, the LAST endianness class in the tree. (4) **The data layer in §8 is COMPLETE**:
> **350 symbols**, the link is **228 distinct** (225 CODE + 2 boot parameters + `WinMain`). All three
> passes run from ONE command — `python tools/port_endian.py --out port/generated/c_only_be` — and the
> tree still compiles **990/990**. §10's ordering is superseded by §11.6.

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

## 11. AP-EY — PASS 2, THE CENSUS CORRECTION, THE COMPLETE DATA LAYER, AND THE CLASS NOBODY COUNTED

### 11.1 The census was short by 123 sites (and the identity could not tell)

Pass 1's `PUN` regex was `\*\s*\(\s*(u8|u16|…)\s*\*\s*\)`. It has no `const`, so a site like
`*count = *(const u32 *)((const u8 *)fifo + 0x14);` — a real read in `GXFifo.c`, a function the tree's
own callers reach — was **never counted, never rewritten and never refused**, while the identity printed
`934 + 10 + 73 == 1017` and was *satisfied*. Accepting the qualifier:

| reading | AP-EX | AP-EY |
|---|---|---|
| units with a pun | 291 | **303** |
| pun sites (census) | 1 017 | **1 140** |
| — byte accesses (no rewrite) | 73 | **79** |
| — sites a transform must handle | 944 | **1 061** |
| rewritten | 934 (367 read / 567 write, 277 units) | **1 051 (484 read / 567 write, 292 units)** |
| refused (absolute addresses) | 10 | **10** |
| identity | 934 + 10 + 73 == 1 017 ✓ | **1 051 + 10 + 79 == 1 140 ✓** |

**An identity proves the transform handled what it SAW; it cannot prove it saw everything.** The 123
sites were found by enumerating the shape by hand in a scratch scan — a second derivation — which is the
only instrument that catches a hole in the first one. The same exercise caught pass 2's own version of
it (§11.2).

### 11.2 Pass 2: typed guest-pointer VARIABLES (`tools/port_endian_typed.py`)

The class is a variable introduced with a guest pointer type — a parameter of that type, or a local
declared with one — that is then dereferenced in its own function. **Resolved per FUNCTION, not per
unit**: two functions in one file reuse `p` for different types, so a unit-wide symbol table both
over-counts (another function's uses) and misses (a local shadowing a parameter).

| source shape | rewritten to |
|---|---|
| `*v` (read) | `tls_be32_ld(v)` |
| `*v = X;` | `tls_be32_st(v, X);` |
| `*v op= X;` | `tls_be32_st(v, tls_be32_ld(v) op (X));` |
| `(*v)++` | `tls_be32_st(v, tls_be32_ld(v) + 1);` |
| `v[i]` (read) | `tls_be32_ld(v + (i))` |
| `v[i] = X;` | `tls_be32_st(v + (i), X);` |
| `u8 *` / `s8 *` | **BYTE** — no byte order, no rewrite |

**Refused (and printed with the site):** an ESCAPE (`&v`, a cast of `v` to another pointer type, `v` as a
call argument, `v` returned, a HOST allocation behind a guest-typed pointer); a pointer-to-pointer
declarator; a name declared twice in one function; a deref under `++`/`--` where the POINTER is what is
incremented (`*v++` — one parenthesis from `(*v)++`); a WRITE site that is not the leftmost operand of a
plain statement; a nested site. A **rebind** (`v = <guest expr>`) is *not* an escape: the declaration's
type governs every deref, and the tree rebinds constantly.

**The order bug worth remembering**: the deref shape is read off the character **before** the name, so a
classifier that tests the `=` **after** the name first classifies `*a = x` as a rebind of `a` — the first
version did exactly that and silently dropped **every store site in the tree** (`AXAux.c` went 6 -> 0
sites with the identity still satisfied).

**The census, measured:** **74 deref sites over 56 variables** in 19 units —
**51 rewritten + 13 refused + 10 byte == 74**. Zero refusals are in a compiled unit: all 13 are in the
two excluded CRT units (`msl_c.c`'s wide-string helpers, `OSError.c`'s panic printer). AP-EX priced the
class at "76 sites in 17 units / 126 total", from a scan that counted every *use* of a typed pointer
variable rather than the deref sites; this is the same class measured properly, not a different one.

### 11.3 Verification: the pass rate, a fixed point, and 18 vectors

1. **Compilation**: `python tools/port_build.py --src port/generated/c_only_be --out build/port_be --be
   --endian-scan` reads **990/990 (100 %), 8 excluded** — so **1 102 rewrites in 292 units cost zero
   compile regressions**.
2. **A FIXED POINT, which is the cheap proof of completeness for a statement transform**: re-running
   pass 2 over its own output finds **0** further rewrite sites — only the **13 refusals and 10 byte
   sites it declined** (`{rewritten: 0, byte: 10, refused: 13, census: 23}`). A pass rate says the
   output compiles; the fixed point says the input was covered.
3. **The contract is unit-tested at 18 vectors** (`build/be_test2.c`, compiled and run): the six AP-EX
   ones plus the **signed class**, which exists because `tls_be16_ld` returns `u32` and therefore
   `if (*(s16 *)p < 0)` rewritten as `if (tls_be16_ld(p) < 0)` is **always false**. `tls_bes16_*` /
   `tls_bes32_*` return the signed type, sign-extend on load and cast on store: `bes16 0xFFFF == -1`,
   `bes16 < 0` TRUE, `be16 (unsigned) 0xFFFF` still 0xFFFF, `bes32 0xFFFFFFFF == -1`,
   `bes16 0x8000 == -32768`, `bes16 0xFFFE == -2`, store `-1 -> FF FF`, store `-3 -> FF FF FF FD`,
   `bes32` round-trip -3.

### 11.4 The data layer is COMPLETE: 350 symbols, `578 = 350 + 225 + 3`

`python tools/port_defsym.py --from build/link_undefined.txt --out build/guest_data.ld
--rsp build/defsym_args.rsp --map build/symbols.map`:

```
guest data layer: 350 symbol(s) -> build\guest_data.ld
  census 578 = placed 350 + CODE (called: needs a definition, NOT an address) 225 + unresolved 3
  placed from the NAME 342 (lbl_* 331, <name>_<ADDR> 11) + from the MAP 8
  suffix cross-check against the map: 11 agree, 0 CONFLICT
  in MEM1: 350 ; in MEM2: 0 ; outside any mapped region: 0
  UNRESOLVED (3): WinMain, _stack_addr, _stack_end
```

* **11 `<name>_<ADDR>`** are the decomp's own convention for a static it did not map to `lbl_`:
  `Scb_807CB600`, `IpcBufferHi_8087FC68`, `IpcBufferLo_8087E7A0`, `IpcNumUnIssuedReqs_80880114`,
  the four `Stm*` IPC fields, `s_homeDir_807EB280`, `s_libState_80880120`,
  `PlayRecordCallback_805F7050`. **Each is cross-checked against `build/symbols.map` by base name:
  11 agree, 0 conflict** — so the convention is *validated*, not trusted.
* **8 come from the symbol map** (39 941 symbols of the shipped image): `__GXData` 0x80888718,
  `gTRKState` 0x80831F90, `gTRKCPUState` 0x80832038, `__OSFpscrEnableBits` 0x8087E770,
  `__OSExpireSetExpiredFlag` 0x8087FCBC, `__DVDThreadQueue` 0x8087FCD8,
  `__global_destructor_chain` 0x808803DC, `_dtors` 0x8072D440.
* **2 are BOOT PARAMETERS and are reported as such**: `_stack_addr` / `_stack_end` are linker-script
  symbols of the original CW build (the guest stack region). Placing them at an invented address would
  be a guess wearing a placement's clothes, so the tool refuses and names them. `WinMain` is the entry,
  not data.

**THE TRAP IN THIS LAYER.** `symbols.map` also answers *where* for CODE, and the first `--map` run
placed **540** symbols — it gave addresses to **198 of the 225 CALLED** ones, which would have "fixed"
the link at **38 undefined** by pointing 198 call sites at the guest's **uncompiled** code: a binary
that links, boots, and jumps into whatever the ISO has at 0x80016FB4. **Classify by USAGE first** — a
symbol that is called is never given an address — and print the classification as an identity.

**The link, re-measured**: **371 occurrences / 228 distinct, 0 `lbl_*` left** = **225 CALLED**
(153 `fn_*` + 35 named game functions + 23 `OS*` + 8 `PPC*` + 6 `__*`) **+ 2 data + 1 absent**.

### 11.5 The last endianness class, FOUND AND LANDED: 296 GUEST-POINTER puns (`*(T **)`)

A guest pointer is **4 bytes**. The tree reads and writes them through `*(T **)p`, which is a **HOST**
pointer — **8 bytes** on x86-64 — so a read takes the next guest word with it and **a write corrupts
it**:

```
guest-POINTER pun sites `*(T**)`: 296 in 101 unit(s)
  by pointee type: void 282, u8 12, u32 1, char 1
  reads 191 / writes 103
  in EXCLUDED units: 0 ; in COMPILED units: 296
  worst units: game_property.c 64, game_util_md5.c 20, game_drv_gx_transform.c 15,
               game_camp_quest_log.c 12, game_net_sdk_036.c 7, game_net_spectate_hud.c 7
```

It was invisible to **both** transform censuses (pass 1 needs exactly one `*`; pass 2 only sees named
variables) **and** to the build's pun scanner — three instruments sharing two blind spots is not three
measurements. **PASS 3 rewrites it** (`tools/port_endian_ptr.py`, the last stage of
`port_endian.py --out`):

| source shape | rewritten to |
|---|---|
| *(void **)p (read) | `tls_beptr_ld(p)` |
| *(void **)p = v; | `tls_beptr_st(p, v);` |
| *(void **)((u8 *)p + 0x14) | `tls_beptr_ld(((u8 *)p + 0x14))` |
| *(void **)0x80003130 | `tls_beptr_ld((void *)0x80003130)` |
| *(u8 **)(*(u8 **)((u8 *)p + 0x14) + 8) | `tls_beptr_ld((tls_beptr_ld(((u8 *)p + 0x14)) + 8))` (nested) |

**The census and the identity**: **296 sites — 193 rewritten reads + 103 rewritten writes + 0 refused
== 296**, in 101 units. The refusals it implements are real and cost nothing here: an unbracketable
operand, a cast with more than two `*`, `op=`/`++`, a **host allocation on the right-hand side**
(truncating a 64-bit host pointer to 4 bytes is a different bug), a write that is not the leftmost
operand of a plain statement. A single-`*` cast is *not counted* — that is pass 1's class, and counting
another pass's sites would inflate this census (its first run did exactly that: 385 "sites", 89 of them
pass 1's).

**The accessors**: `tls_beptr_ld(const void *) -> void *` reads a big-endian u32 and widens;
`tls_beptr_st(void *, const void *)` narrows and stores **4 bytes**. Their **precondition is the memory
model of §8** — the guest is mapped at its real address, so a 32-bit guest address IS a host pointer.
That is stated in `tls_be.h` next to the pair, because under a malloc-based model the same rewrite would
be wrong. The vector test now proves the two properties that matter: `beptr 0x8087FEB8` round-trips, and
**`beptr store did NOT touch the next word`** (the bytes after the slot are checked explicitly — that is
the defect, not the byte order).

**And the fixed point**: re-running pass 3 over its own output finds **0** sites (0 rewritten, 0
refused) — the class is fully covered.

### 11.6 The work list, now (supersedes §10)

1. ~~The typed-pointer pass~~ — **DONE (AP-EY)**: 51 rewritten, 13 refused, 10 byte, `74` accounted,
   990/990, fixed point 0.
2. ~~The generated data script~~ — **DONE (AP-EY)**: 350 symbols, suffix cross-checked, 2 boot parameters
   named, link 247 -> 228.
3. ~~The guest-pointer pun class~~ — **DONE (AP-EY 3/3)**: 296 sites (193 reads / 103 writes), 0
   refusals, fixed point 0, 990/990. **The endianness retrofit is now COMPLETE for every class it
   names**, and the only byte-order work left is whatever a NEW class turns out to be — which now has a
   procedure: enumerate the shape by hand, count it, make the identity an equation, and run the transform
   on its own output.
4. **The 225 CALLED symbols**, in three different kinds of work: **23 `OS*`** = the 8 excluded units,
   i.e. the port's **platform layer** (a design decision, not a link fix); **153 `fn_*`** = functions
   whose units the tree does not contain (**decompilation**); **8 `PPC*` + 6 `__*`** = 3-line shims whose
   *values* (MSR, HID0/2, L2CR) are the boot harness's model, not constants to invent; **35 named game
   functions** = the same as the `fn_*` case, with names.
5. **The link + `main`**: map MEM1/MEM2 at their guest addresses, define `_stack_addr`/`_stack_end`,
   load the image, wire the GX FIFO hook, then the first frame.
