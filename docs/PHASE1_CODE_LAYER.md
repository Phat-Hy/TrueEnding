# PHASE 1 — THE CODE LAYER (§5c.46 AP-FA)

**The decision this document records, in one sentence.** The code layer's remaining 184 bodies are
transliterated from the PowerPC `asm` that is already in `src/`, on a **paired-single register type
(`tls_ps`) whose arithmetic is a transcription of the runner's own `ppc_ps_*`/`ppc_f*` models**,
with **`frsqrte`/`fres` REUSING the project's 32-entry estimate tables rather than a 1/sqrt**, a
**derived `_SDA_BASE_`/`_SDA2_BASE_`** pair for the `r13`/`r2`-relative data, and **one canonical
prototype table** whose agreement with the tree is **censused rather than forced** — and the first
five functions (the vector/matrix queue head) are landed and proven **bit-for-bit against the
reference model over 2 048 cases**.

Measured, four commands:

```
python tools/port_platform.py      # 5/5 + 3/3 units, 91 + 49 + 48 vectors, link 184, identity 228 = 44 + 184
python tools/port_code_check.py    # 2 048 cases compared against cpu.c's models: 0 differing
python tools/port_code_proto.py    # 5 implemented = 3 compatible call sites + 2 refused, 0 conflicts
python tools/port_image.py         # the retail DOL + the SDA derivation with two cross-checks
```

---

## 1. Decision (a): `frsqrte` — reuse the model, because the last bits are the function

`frsqrte` (and `fres`) are hardware approximations with no host equivalent. The project has exactly
one model of them: `ppc_approx_rsqrt` / `ppc_approx_reciprocal` at `tools/DolRecomp/src/cpu/cpu.c`
(two 32-entry Dolphin-derived tables, `frsqrte_table` at cpu.c:1128 and `fres_table` at cpu.c:1139).

**The decision: reuse it.** `port/code/tls_ppc_fp.c` carries a transcription of both tables and both
walkers, and `port/include/tls_ps.h` states the reason. The alternative — reimplement over an exact
`1/sqrt` — was rejected **by measurement, not by taste**:

```
python tools/port_code_check.py
frsqrte (decision a): of 4 096 sampled positive inputs, the project estimate model and an exact
1/sqrt differ in the ESTIMATE for 1 794, and after the caller's Newton step (the refinement
PSVECMag performs) for 177
```

The estimate is only ~5 bits accurate and `PSVECMag` refines it with two Newton steps, so the
estimate's VALUE (not just its accuracy) reaches the result: a "just use `1.0f/sqrtf`" shortcut
would have changed **4.3 % of one function's outputs, silently**, with every instrument the project
has reading clean.

## 2. Decision (b): `_SDA_BASE_` / `_SDA2_BASE_` — derived, with two independent cross-checks

AP-EY's refusal was correct about the source and, like `_stack_addr`, wrong about the availability:
`asm/ldscript.lcf` orders the group `.data .bss .sdata .sbss .sdata2 .sbss2`, and a DOL carries no
section names — but **the two FILE-BACKED sections inside the bss range are `.sdata` and
`.sdata2`**, in address order. The bases are those addresses **+ 0x8000** (the EABI small-data-area
convention):

| derived | retail |
|---|---|
| `.sdata` | **0x8087D6C0** (the first file-backed section above `.bss`) |
| `.sdata2` | **0x808805A0** (the second) |
| `_SDA_BASE_` → `r13` | **0x808856C0** |
| `_SDA2_BASE_` → `r2` | **0x808885A0** |

**Cross-check 1 — the convention, on the rebuild's own layout.** The decomp's rebuild is not the
load source, but its section addresses and its SDA symbols are both readable from
`build/SLSEXJ/main.elf`: `.sdata` 0x8086B390 → `_SDA_BASE_` 0x80873390 (+0x8000) and `.sdata2`
0x8086E280 → `_SDA2_BASE_` 0x80876280 (+0x8000). The rule is +0x8000 in both cases.

**Cross-check 2 — the result, against the retail code's own displacements.** Every `r13`/`r2`
displacement in the retail text (read from the chunks' disassembly comments — 25 115 + 41 875
sites):

```
r13: displacement -32768..-20791 -> 0x8087D6C0..0x80880589   [.sdata 0x8087D6C0.., .sbss ends 0x808805A0]
r2 : displacement -32664..3576   -> 0x80880608..0x80889398   [.sdata2 0x808805A0.., .sbss2 ends 0x808893B0]
containment: r13 INSIDE .sdata/.sbss ; r2 INSIDE .sdata2/.sbss2 ;
lowest r13 access is .sdata's first byte: YES
```

The lowest `r13` access lands **exactly on `.sdata`'s first byte**, which is what `-0x8000` from the
base means; the highest `r2` access lands 8 bytes below `.sbss2`'s start. Neither base can move by 8
bytes without leaving a section. So the pair is pinned by the image's own code, not only by a
convention.

`tools/port_image.py` prints all of this and emits `build/image_defsym.rsp` as **7 lines**;
`tls_boot_load()` sets the pair through `tls_platform_set_guest_sda()`, and `boot_test.c` checks the
two values, both platform accessors (`tls_platform_guest_r13()`/`r2()`), and that **`r2 - 80`
reaches 0x80888550 and reads 0x3F800000** — i.e. the `lfs f1, -80(r2)` at 0x805F919C inside
`PSMTXQuat` reaches the constant the decomp tree names `lbl_80888550`.

## 3. Decision (c): one prototype table, censused against the tree

`tools/port_split.py` removed the bodies and left declarations generated from the NAME, so the tree
holds `extern void PSVECMag(void);` in 231 units and the correct `f32 PSVECMag(const void *)` in one.
That is the `__fabs` shape: a signature the compiler cannot check, which compiles.

**The mechanism, and why it is a census and not a force-include.** Force-including
`f32 PSVECMag(const void *)` into the tree is a redefinition error in the 231 units that declare
`(void)` (C11 6.7p4) — the 990/990 would break on 231 files before any of the port ran. So:

* **`port/include/tls_guest_api.h` is the ONE canonical table**, force-included into the **port's
  own units** (`tools/port_platform.py`), which is where the `__fabs` lesson actually applies: new
  code with no visible prototype. A port body that disagrees with the header is a compile error.
* **the tree's side is checked**: `tools/port_code_proto.py` parses that header, censuses every
  declaration and every call site of every implemented symbol, and prints its identity:

```
implemented 5 symbol(s)
  PSVECDotProduct  declarations: (void) 112 inert / compatible 0 / INCOMPATIBLE 0
    call game_stage_bgm.c:207  PSVECDotProduct();  -> REFUSED: the decompiled call site passes NO
                                                      arguments (a wrapper defect, not a port defect)
  PSVECSquareMag   (void) 222 / 1 / 0   call game_actor_manager.c:144   -> compatible (1 argument)
  PSVECMag         (void) 231 / 1 / 0   call game_scene.c:120           -> compatible (1 argument)
  PSMTXMultVec     (void) 322 / 1 / 0   call game_manager.c:164         -> compatible (3 arguments)
  PSMTXQuat        (void)   9 / 0 / 0   call game_quest_reward.c:108    -> REFUSED: no arguments
identity: 5 implemented = 5 defined in port/code + 0 not
call sites: 5 = compatible 3 + refused 2 + unclassified 0
incompatible declarations: 0
```

So **the `(void)` declarations are inert** (that unit never calls), the **three call sites that
exist are already correctly prototyped**, and **two call sites cannot be made correct by any
transform** — `vec3_dot()` and the `PSMTXQuat()` caller are decompilation defects in a wrapper whose
arguments are absent from the source. They are REFUSED and named; inventing their arguments would
be a guess wearing a repair's clothes.

## 4. The model, and what it deliberately does not do

`port/include/tls_ps.h` is the register: `f64 ps0, ps1` per lane holding an f32-extended value,
because that is what the reference keeps in `fpr[]`/`ps1[]`. Every operation is a transcription of a
cpu.c function, named beside it. **Three Gekko quirks are not optional**, and each is a place a
"reasonable" reimplementation is silently wrong:

* **`force_25_bit`** (cpu.c:1392) — the multiplicand of `fmuls`/`ps_mul`/`ps_mulsN` is truncated to
  25 mantissa bits (the 750CL's own multiply precision).
* **`correct_single_fma_tie`** (cpu.c:1413) — a single-precision fused multiply-add on an f32 tie is
  nudged by the residual, so the last bit depends on it.
* **`extend_f32_bits`** (cpu.c:810) — a `psq_l` EXTENDS the f32 pattern (NaN payload and denormal
  included) instead of converting it; a C `(f64)f32` cast is a different value for a NaN payload.

**Two deliberate absences**, stated so they are not discovered later:

1. **No CR model.** `fcmpu` returns its 4-bit compare so a caller can branch on it, but the port
   writes no guest CR: CR is volatile across a call in the PPC ABI and these bodies are leaves.
2. **No exception delivery.** An FP exception the guest has ENABLED is a **named fatal** through
   `tls_platform_halt()` — the same decision as the platform layer's `OSLoadContext`.

`fres` writes **both** halves of the register and `frsqrte` only the even one (measured in the
chunk: `fpr[d] = ps1[d] = result` vs `fpr[d] = result`), and neither is built for single precision:
`tls_frsqrte`/`tls_fres` return **f64**, because cpu.c stores the estimate unrounded (cpu.c:1346).
A `ps_rsqrte`/`ps_res` (`tls_ps_rsqrte`/`tls_ps_res`) is provided for the paired form.

## 5. The first five functions, and the proof

| function | PPC bytes | share | body |
|---|---|---|---|
| `PSMTXMultVec` | 84 | 0.331 % | `src/mtx.c` |
| `PSVECMag` | 68 | 0.165 % | `src/vec.c` |
| `PSVECDotProduct` | 32 | 0.073 % | `src/vec.c` |
| `PSMTXQuat` | 164 | 0.050 % | `src/mtx.c` |
| `PSVECSquareMag` | 24 | 0.035 % | `src/vec.c` |

Together **0.654 %** of measured runtime. Each is a line-by-line transliteration of its `asm` body
in program order, with **two independent readings** used: the `asm` block in `src/`, and the chunk's
own instruction-level rendering (`PSMTXQuat` is at 0x805F9190 in
`build/recomp/generated/chunks/chunk_0381_text1_805F81C0.c`, and its operand order is that reading's,
not a re-derivation).

**The numeric proof is a comparison against the reference MODEL, not a fixture.**

* `port/code/oracle_ref.c` writes each instruction as a call into `cpu.c`'s own models
  (`ppc_ps_mul_op`, `ppc_ps_madd_op`, `ppc_fma`, `ppc_fcmp`, `ppc_fres`, `ppc_psq_load`, …) with
  explicit register numbers — a second reading of the same body, in a different model.
* `port/code/code_probe.c` drives the PORT's functions on real guest memory mapped at 0x80000000,
  with the `.sdata2` constants read out of `orig/main.dol`.
* Both are built from **one shared, model-free case generator** (`port/code/code_cases.h`), so a
  differing line is a model difference and nothing else.

```
python tools/port_code_check.py
built: oracle_ref (cpu.c model) and code_probe (the port)
cases compared: 2048 ; differing: 0
```

2 048 cases cover all five functions plus the special values (zero, -0, denormals, ±infinity,
qNaN/sNaN) and ordinary magnitudes. `port/code/code_test.c` is the **tracked** test: the same five
functions, 48 vectors = the `.sdata2` constants out of the image + analytic values (the dot product
32, `|(3,4,0)|` = 25/5, the identity matrix, a quarter turn, normalisation) + **28 bit-exact
fixture cases whose expected words came from the oracle**.

## 6. The identity, re-measured

```
platform layer: 5/5 unit(s) compile
code layer: 3/3 unit(s) compile
=== 91 passed, 0 failed ===        (the platform layer's vectors)
=== 49 passed, 0 failed ===        (the boot harness: 41 + 8 for the SDA pair)
=== 48 passed, 0 failed ===        (the code layer)
link: 244 undefined reference occurrence(s), 184 distinct
  CALLED (needs CODE): 183    A 179 / B 1 / C 2 / D 1
  REFERENCE-ONLY (DATA): 0
  absent entirely      : 1
baseline 228 = RESOLVED 44 + still-missing 184
  NEWLY undefined: 0
```

**`189 = 5 implemented + 184 still-missing`** (`184 = 183 CALLED + WinMain`), and **`228 = 44 +
184`** against the pre-platform baseline of 228. The five landed functions are in the resolved set by
name: `PSMTXMultVec`, `PSMTXQuat`, `PSVECDotProduct`, `PSVECMag`, `PSVECSquareMag`.

## 7. What was refused, what was not placed, and what the layer introduced and supplied itself

**Refused (measured, not omitted):**

1. **An exact `1/sqrt` for `frsqrte`/`fres`** — 177 of 4 096 sampled inputs would differ after the
   caller's refinement (§1).
2. **A global force-include of the five prototypes into the tree** — 231 + 222 + … conflicting
   declarations; 990/990 would break (§3).
3. **Repairing the two argument-less call sites** (`vec3_dot`, the `PSMTXQuat()` caller) — the
   arguments are absent from the source; a repair would be an invention.
4. **`PSVECNormalize` / `PSVECCrossProduct`** — their bodies are in `src/vec.c`, but nothing in the
   990-object tree calls them, so they are not in the 184 and were not transliterated to order.
5. **A CR model and FP exception delivery** — §4.
6. **A GQR file in the platform layer** — the psq forms need it, so it lives in
   `port/code/tls_ppc_fp.c` with `tls_gqr_get/set/reset`, defaulting to 0 (raw f32) exactly as the
   guest's own reset state. The guest's `mtspr 912+i` is not wired yet: **a body that reads a
   quantized GQR before the guest sets it would see the wrong format**, and that is a named gap.

**Not placed (named, with the reason):** `WinMain` (the boot entry, still item (d)); nothing else —
`_SDA_BASE_`/`_SDA2_BASE_` are placed now, DERIVED (§2).

**Introduced and supplied by this layer:** `lbl_80888550`, `lbl_80888578`, `lbl_8088857C` — three
**data** symbols the transliterations read, which the census never contained. They are
`lbl_<ADDR>`, so the data layer places them by name (352 → **355** placed, census 582 = 355 + 224 +
3), and finding them is what `NEWLY undefined` is for: the first link after the code layer landed
printed them as its own line.

## 8. Traps measured this session

**(a) AN OVERVIEW READ OF A MODEL FUNCTION IS NOT THE MODEL.** The first transcription of
`ppc_approx_reciprocal` used the *rsqrt* interpolation (`base + dec*i`, shift 26) because I read the
first ten lines of the function and pattern-matched the twin above it. The reciprocal's formula is
`base - (dec*i + 1)/2` with shift 29 (cpu.c:1219-1220). It cost one compile-and-compare cycle —
because there IS a compare — and it would have been invisible in any picture: every `PSMTXQuat`
output was wrong by about 0.2 %. **A second implementation in a different model is the instrument
for exactly this class**, which is why the oracle exists rather than a fixture table.

**(b) A NaN'S SIGN IS PART OF THE RESULT, AND THE HOST'S `fma` DOES NOT PICK THE REFERENCE'S.** The
one differing case out of 2 048 was `PSVECMag` of a vector containing `+inf`, where an intermediate
`0 × inf` reaches `fnmsubs`: the port produced `FFC00000` and the reference `7FC00000`. cpu.c forces
the DEFAULT qNaN (`0x7FF8000000000000`) when no INPUT is a NaN (cpu.c:1462) and then refuses to
negate it (cpu.c:1474) — so the sign of a NaN that neither operand contributed is the model's
choice, not the FPU's.

**(c) A FUNCTION THAT TAKES GUEST POINTERS CANNOT BE TESTED WITH A HOST ARRAY.** The first version of
`code_test.c` passed C `float[3]` locals to `PSVECDotProduct` and got garbage for all twelve
analytic vectors while the 2 048-case comparison passed — because the comparison writes BIG-ENDIAN
words into MEM1 and the analytic test did not. The contract is the point: these functions read guest
memory, so the test must put the data where the guest's byte order lives.

**(d) A DERIVED DATA LAYER IS A FIXED POINT, AND THE CENSUS WAS NOT ONE.** `port_defsym.py` builds
its census from the LINK's undefined lists, so a symbol the PORT introduced drops out of those lists
the moment it is placed: re-running the tool from the lists alone silently **unplaced**
`WaitingQueue_807D1030`, and the next link reported it as newly undefined again. The tool now reads
its own previous script as a fourth source (addresses still recomputed from the name/map, so nothing
is inherited on trust), and the proof is that two consecutive runs produce a **byte-identical**
`build/defsym_args.rsp`.

**(e) A CONTAINMENT CHECK PINNED THE SDA BASE, AND IT IS THE KIND OF CHECK TO REACH FOR.** The
`r13` displacements in the retail text bottom out at exactly `-0x8000`, and the address that
produces is exactly `.sdata`'s first byte; the `r2` ones top out 8 bytes below `.sbss2`. Neither base
can move by even 8 bytes without leaving its section — a range check over 66 990 real accesses is a
much stronger statement than "the convention says +0x8000".
