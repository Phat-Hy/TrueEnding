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

---

## 9. AP-FB (BATCH 1): the integer / pointer class — seven leaves, and what the head of the queue costs

The five functions above are GEKKO paired-single math checked against `cpu.c`'s own instruction
models. The rest of the 184 are not that shape at all: they are **leaves that touch a GLOBAL at an
absolute address, test a word, and return or store one**. This batch proves the mechanism on that
class and prices the head of the queue, which was the session's real question.

```
python tools/port_platform.py
    code layer: 8/8 unit(s) compile
    === 91 passed, 0 failed ===        (platform)   === 49 passed, 0 failed ===  (boot)
    === 70 passed, 0 failed ===        (code layer: 7 symbols/addresses + 42 fixtures + analytic)
    link: 177 distinct
      CALLED (needs CODE): 176   A 172 / B 1 / C 2 / D 1
      REFERENCE-ONLY (DATA): 0   absent 1
    baseline 228 = RESOLVED 51 + still-missing 177
      NEWLY undefined: 0
python tools/port_code_check.py
    cases compared: 2048 ; differing: 0
python tools/port_code_proto.py
    identity: 12 implemented = 12 defined in port/code + 0 not
    call sites: 12 = compatible 8 + refused 4 + unclassified 0
    incompatible declarations: 0 ; header symbols written without a definition: 0
```

**`189 = 12 implemented + 177 still-missing`**, and the identity is **`228 = RESOLVED 51 +
still-missing 177`** against the pre-platform baseline. The seven:

| function | bytes | share | unit | call sites | what it is |
|---|---|---|---|---|---|
| `fn_800A08E0` | 60 | 0.001 % | `game_gauge.c` | 1 compatible | 1 word + 10 `stfs`, from two `.sdata2` constants |
| `fn_805E09A0` | 12 | 0.000 % | `game_drv_gx_vertex_cache.c` | 1 refused | `*(u32 *)0x807CA2D8 = value` |
| `fn_806D4030` | 24 | 0.001 % | `game_net_sdk_025.c` | 1 refused | `out[0] = g[0x6c] ; return g[0x68]` |
| `fn_805B6934` | 36 | 0.000 % | `game_drv_audio_mix.c` | 1 compatible | `g[0xa0] ? g[0x4c] : lbl_808883DC` (f32) |
| `fn_805B6958` | 36 | 0.000 % | `game_drv_audio_mix.c` | 1 compatible | `g[0xa0] ? g[0x50] : 0` (u32) |
| `atn_LoadHandle_constructor` | 24 | 0.003 % | `game_boss_cocoon_shockwave.c` | 1 compatible | `obj[0] = &vtable ; obj[4] = 0` |
| `atn_LoadHandle_getData` | 28 | 0.003 % | `game_boss_cocoon_shockwave.c` | 1 compatible | `obj->p ? p->[0x48] : 0` |

**The seven are 0.007 % of measured runtime, and that is the batch's most important number.** The
remaining share is `1.367 %`, and the top three of it are `fn_805ED2C0` 0.513 %, 
`atn_HUD_projectWorldPoints` 0.342 %, `fn_800D6898` 0.290 % — **84 % of what is left sits in three
functions**. So a batch of leaves is cheap per function and buys almost nothing: the queue's head is
where the next session has to go, and it costs a MODEL, not a transliteration (below).

### 9.1 The head is REFUSED, with the reason and the price

**`fn_805ED2C0` (0.513 %, the head) was priced first and refused this batch.** Its body is two loops
of 1 024 + 512 cache instructions over the locked L1 scratchpad and five SPR writes
(`msr`, `hid2`, `dbatl3`, `dbatu3`). Two of those writes the platform already models
(`tls_platform_msr`, `tls_platform_hid2`), and `dcbt`/`dcbst` are reference no-ops — but the
`dcbz_l` loop is `ppc_dcbz_l` (`cpu.c:1027`), which is not a no-op: it maintains
`locked_cache_valid[512]`/`locked_cache_tag[512]`, sets `HID2[DCHERR]` on a second hit, and **can
take a MACHINE CHECK** (`first_hit_error && DCHEE && MSR[EE] && MSR[ME]`) — and section 4 above
states that this layer has NO exception delivery (`port/include/tls_ps.h`: an enabled FP exception
is a named fatal). Since `fn_805ED2C0` itself sets `MSR[ME]` (`ori r5,r5,0x1000`) and its `hid2`
write sets `DCHEE` (`0x100F0000`), **a second call with the same locked-cache tags takes a machine
check**, i.e. the reference's behaviour on the second call is an exception this layer cannot
express. That is a decision to make (a locked-cache + machine-check model, or a named halt), not a
body to type. `fn_800D6898` (0.290 %) is refused for the other reason: its three callees are not
among the 177 and are **not native-callable** — `fn_80616400`/`fn_80616430`/`fn_806163B0` are inside
`src/`'s `asm` blocks, so the port would need those three first (a dependency chain, exactly the
"queue is a graph" rule).

### 9.2 What the batch introduced and supplied itself: seven DATA symbols

`lbl_80880C98` (0.0), `lbl_80880C9C` (1.0), `lbl_808883DC` (0.0), `lbl_807CA2D8`, `lbl_807C9AA0`,
`lbl_807C2710`, `lbl_8078FD70` — all `lbl_<ADDR>` names, so the data layer places them by name with
no derivation. The first link after the bodies landed printed them as its own `NEWLY undefined (7)`
line, `port_defsym.py` then read **`census 589 = placed 362 + CODE 224 + unresolved 3`** (was 582 =
355 + 224 + 3), and the next link read `REFERENCE-ONLY (DATA) 0` and `NEWLY undefined: 0`. Two
consecutive runs of `port_defsym.py` produced a **byte-identical** `build/defsym_args.rsp`
(`08508489…`), so AP-FA's fixed point still holds.

**A second .sdata2 coincidence worth recording**: the chunk renders `fn_800A08E0`'s two loads as
`-30984(r2)` and `-30980(r2)`, and `_SDA2_BASE_` (0x808885A0) minus those two displacements is
**exactly** `lbl_80880C98` and `lbl_80880C9C`. The SDA derivation of section 2 is therefore
cross-checked a third time, by a function this batch discovered rather than by the one it was
derived from.

### 9.3 Two census holes in the prototype tool, both silent

`tools/port_code_proto.py` read **`call sites: 14`** on its first run over this batch, and two of
those "call sites" were **declaration lines it had failed to parse**:

1. **A POINTER RETURN WAS INVISIBLE.** `extern void *atn_LoadHandle_getData(const void *handle);`
   never matched, because the type alternative required `\s+` after `void` and the `*` broke it. So
   its two real call sites fell into "the unit has no visible prototype" and the declaration was
   never classified. The regex now takes `\s*\*?` as part of the return type.
2. **TWO STATEMENTS ON ONE LINE WERE INVISIBLE.** `game_depth.c:23` is
   `struct atn_LoadHandle; extern void atn_LoadHandle_constructor(void*);` — the line begins with
   `struct`, so the declaration was missed and the line was counted as a CALL. `decl_statements()`
   now splits on `;`.

And two classification defects, which changed real verdicts:

3. **A PARAMETER'S NAME IS NOT PART OF THE PROTOTYPE.** `extern void fn_800A08E0(void*);` was
   reported **INCOMPATIBLE** against `void fn_800A08E0(void *obj)` — the same signature, compared
   as text. `strip_param_names()` now drops the trailing identifier of each slot.
4. **A ZERO-ARGUMENT PROTOTYPE ACCEPTS A ZERO-ARGUMENT CALL, whatever the tree declares.**
   `fn_805B6934`/`fn_805B6958` take no arguments, so the tree's `extern void f(void);` and its
   `f()` call are CORRECT (the call passes 0 for 0). The old order tested the `(void)` declaration
   first and refused them as "passes NO arguments". The slot test now runs first.

The census after the fix: **12 implemented = 12 defined + 0 · 12 call sites = 8 compatible +
4 refused + 0 unclassified · 0 incompatibles**. The four refusals are all the AP-FA shape
(a decompiled call site with NO arguments for a 1- or 3-parameter signature:
`game_stage_bgm.c:207`, `game_quest_reward.c:108`, `game_drv_gx_tex_cache.c:177`,
`game_net_sdk_025.c:173`), and there is **one named RETURN-TYPE**: `game_map.c:37` declares
`extern void *atn_LoadHandle_getData(const void *)` — a host-sized pointer where the guest returns a
4-byte one, i.e. **AP-EY's pass-3 trap inside a DECLARATION**. The port's `u32` is the correct side;
the declaration is named, not rewritten (`src/` is read-only).

### 9.4 The proof for an integer body, stated as the instrument it is

For the five FP bodies the oracle is a *different model* (`cpu.c`'s `ppc_ps_*`/`ppc_f*`). For these
seven that instrument does not exist, because their instructions ARE loads, stores and integer
tests: `cpu.c`'s own model of a `lwz` is `mem_read32`. So the second reading is the **chunk's
instruction-level rendering, transcribed instruction by instruction with explicit register
numbers**, and the evidence is: one shared model-free case generator, the same guest addresses, the
same big-endian words, **2 048 cases, 0 differing** — plus a **digest of the memory the function
wrote**, which is what makes an integer body checkable at all. Every case poisons the object it
writes, so a store the port omits is a differing word and not a pass (`fn_800A08E0`'s 11 stores,
the published global, the two LoadHandle words).

The tracked test moved from 48 to **70 vectors**: 42 bit-exact fixtures re-authored from
`build/code_check/oracle.out` (the case generator now has 12 kinds, so every old index maps to a
different function — a fixture table is only valid for the generator that produced it), 7 checks
that each new symbol sits at its `lbl_<ADDR>` address and that the three constants read their
image values, plus the analytic and constant checks.

### 9.5 Traps measured this session

**(a) A FIXTURE TABLE IS ONLY VALID FOR THE CASE GENERATOR THAT PRODUCED IT.** Extending
`tls_case_function` from `index % 5` to `index % 12` silently re-pointed all 28 existing fixtures at
other functions: the run read **20 failed** and every failure was a fixture whose recorded words
belonged to a different case. Re-author from the oracle; never hand-edit the expected words.

**(b) AN ADDRESS THAT IS NOT IN THE NAME IS NOT CROSS-CHECKED.** `atn_LoadHandle_constructor` has
no `fn_<ADDR>` name, so its address comes from `build/SLSEXJ/main.elf`'s symtab (0x804727C4) — and
`label_804727C4` in the retail chunk is `lfs f0,12(r19) / fmuls f7,f28,f1 / stfs f0,128(r1)`,
i.e. **another function**. `port_code_price.py`'s "21 land on a retail chunk label" is a statement
about the 21 it checked; this pair shows it is not a closure. The second reading for those two is
the retail image, not the chunk.

**(c) A `lis`/`addi` PAIR IS NOT ONE IMMEDIATE.** `-32643 << 16` is 0x807D0000, not 0x807CA2D8;
the low half (`-23848`, `-25952`, `10000`) has to be added. Two of this batch's three "base"
constants would have been wrong by the low half if the port had copied the high immediate.

**(d) A ZERO-ARGUMENT FUNCTION MAKES A `(void)` DECLARATION CORRECT.** The census's "inert" bucket
conflates "the unit never calls" with "the declaration is exactly right", and for a 0-argument
function those are the same code and different claims. Classify by the SLOT COUNT, not by the
declaration's spelling.

**(e) `extern T *f(...)` AND `x; y;` ARE BOTH LEGAL C THAT A LINE-ORIENTED CENSUS MISSES.** Both
were silent: the tool's identity added up while two declarations were invisible. This is AP-EY's
lesson (eee) a third time — a census is a regex, and the only instrument for a hole is a second
derivation.

---

## 10. AP-FC: the queue is a GRAPH — measured, and it is FLATTER and SHALLOWER than the brief said

`tools/port_code_price.py` ranks the missing symbols by measured runtime share. That is the right
ranking for "which is worth most" and the wrong one for "what can be written next", and the brief
has said so in words since AP-EZ ("the queue is a dependency graph near its top, not a flat list").
**`tools/port_boot_order.py` measures it instead of asserting it**, from two independent readings:
the chunks' per-instruction rendering (459 files, 504 MB — `bl`/`bla` are call edges, a tail `b` is
a same-depth jump) and the two symbol tables (`build/symbols.map`, 39 941 entries **with sizes**;
`build/SLSEXJ/main.elf`'s symtab, 43 636, for the names the map does not carry).

```
python tools/port_boot_order.py
symbols: map 39941, ELF symtab 43636
missing CODE symbols: 177
retail text: 127320 call site address(es), 55551 tail-jump address(es), 11644 distinct call target(s)
missing resolved to an address: 172 (map 153 / ELF 19) ; unresolved 5
  unresolved: IOS_Close, IOS_Ioctl, WinMain, dvd_prepareDriveReset, net_listRemoveNode
```

**`unresolved 5` is an independent confirmation of the price tool's `177 = 172 + 5 with NEITHER`**:
the same five names, derived from a different table by a different rule.

### 10.1 The missing set is almost entirely MUTUALLY INDEPENDENT

```
  READY   (no callee among the missing) : 155 symbol(s), 1.309 % of measured runtime
  BLOCKED (>= 1 missing callee)        :  17 symbol(s), 0.058 % of measured runtime
  callee edges inside the missing set  :  17
```

**155 of the 172 are ready now, and all 17 blocked ones are ONE CHAIN OF DEPTH 2**:
`town_updateInteractionPoints` (828 B, 0.032 %, READY) -> `dtor_80084684` (120 B, 0.012 %)
-> **16 symbols** that all call the destructor's guard. So the graph has exactly **one internal
fan-in point**, two functions deep, and landing those two unlocks sixteen. The brief's "dependency
graph near its top" is therefore true only in the weak sense that a body's callees must exist:
**the missing bodies do not chain into each other; they chain into the TREE**, whose other symbols
the link already resolves (`NEWLY undefined: 0` is the proof). That converts item (c) from "a graph
to walk" into "155 independent transliterations, ranked by share, plus a two-function unlock".

**And that number is a CORRECTION.** The tool's first run said `16 blocked, every one by
`dtor_80084684``, because `town_updateInteractionPoints` had an ELF-derived address and the
destructor's call to it therefore resolved to nothing. Section 10.4 is how that was found and fixed.

### 10.2 A STATIC CALL GRAPH CANNOT ORDER THE BOOT — and that is a measurement, not a failure

```
boot order (BFS from 0x80004050): 198 address(es) reachable
  of the missing: 4 are on the entry path, 168 are not
  layer 3: DCEnable, ICEnable, ICFlashInvalidate, mem_getAllocSize
```

The walk dies after **198 functions**, because the boot path leaves the static call graph almost
immediately: threads, callbacks and dispatch tables are function POINTERS, which a `bl`/`b` scan
cannot follow (the project's own indirect census is 7 281 900 indirect calls over 1 723
(site,target) pairs). So **item (d) cannot be ordered by static reachability** — a runtime
instrument, or simply running the port until it stops, is the only thing that will order it.

Two things it does say, and both are actionable:

* **The four symbols on the entry path are the four smallest in the queue.** `DCEnable` (20 B),
  `ICEnable` (20 B), `ICFlashInvalidate` (16 B) and `mem_getAllocSize` (420 B) — the three HID0
  bodies are 4-5 instructions each, and a boot needs them. AP-FB refused them for a measured reason
  worth restating: **the chunks model `mfhid0`/`mthid0` as `ppc_fallback_instruction`, a NO-OP that
  ends the block**, so the reference's `DCEnable` writes nothing and the hardware's writes HID0. The
  port must decide which side it is on (it is the hardware's), and that decision is why they are not
  landed yet rather than laziness.
* **85 of the 172 addresses are never a static call target at all** (`atn_HUD_projectWorldPoints`,
  `dialog_renderWindow`, `event_processScriptAction`, `atn_Model_findBoneIndex`, …). That is a map
  of how much of this game runs through function pointers — and it is the second derivation that
  validates the **87 that ARE called** (a name→address table is only as good as the set that agrees
  with an independent reading).

### 10.3 Traps measured this session

**(a) A BFS KEYED BY ADDRESS FOLLOWS NOTHING.** The first version keyed edges by the address of
their `bl` and started at the entry, so it reached **2 addresses out of 172** — because it only
followed a call whose instruction sat exactly at the frontier address. The edges must be folded onto
the FUNCTION that contains them (`sym_at()` over a merged start table), and the walk must be over
functions. A reachability result this small is an instrument defect until proven otherwise.

**(b) A BIG-ENDIAN ELF READ LITTLE-ENDIAN GIVES A PLAUSIBLE NUMBER.** `build/SLSEXJ/main.elf` is a
PowerPC ELF (`EI_DATA == 2`); reading `e_shoff` little-endian produced **1 884 135 176** from a
10 MB file and the first symbol-table pass read **0** symbols. Check `EI_DATA` before `struct`.

**(c) `build/symbols.map` IS `addr size name` — THREE FIELDS.** A four-field reader silently returns
**0 of 39 941** symbols and the tool then reports `map 0 / ELF 43636` without failing, which reads
like a missing table rather than a parse hole. Print both counts and compare them against what the
other tools report.

### 10.4 THE ADDRESS PROVENANCE, AND WHY `build/SLSEXJ/main.elf` IS NOT AN ADDRESS TABLE

`tools/port_bytes.py` derives a symbol's retail address by MATCHING ITS BYTES: the function's bytes
come out of the ELF through its own `PT_LOAD` segments, and the search is over
`build/guest_image.mem1` (the flat 64 MiB MEM1 `port_image.py` already produces). Two facts came out
of it that matter more than the counts:

```
python tools/port_bytes.py
address provenance: name 149 / map 4 / ELF 19  (total 172)
byte derivation   : AGREE 6 / RETARGET 4 / AMBIGUOUS 0 / NOT-FOUND 152 / too small to match 10
RETARGETED: atn_LoadHandle_getName   ELF 0x80472868 -> retail 0x80473F18
            atn_Model_findBoneIndex  ELF 0x80091190 -> retail 0x80092814
            bloom_processPasses      ELF 0x800D2920 -> retail 0x800D3FA4
            shockwave_freeEmitter    ELF 0x804728D8 -> retail 0x80473F88
```

1. **THE ELF'S ADDRESSES ARE NOT THE RETAIL ONES.** Four of the ten symbols whose bytes could be
   matched came back RETARGETED: the rebuild's address is another function's slot. That is the same
   trap section 2's SDA cross-check covers for two symbols, measured here per symbol.
2. **FIVE OF THE 172 HAVE NO ADDRESS AT ALL** (`IOS_Close`, `IOS_Ioctl`, `WinMain`,
   `dvd_prepareDriveReset`, `net_listRemoveNode`) - the same five the price tool calls
   "5 with NEITHER", from a different table by a different rule.

**AND ONE MORE PROOF NEEDS NO BYTES AT ALL: THE DECOMP SOURCE'S OWN CALL ORDER.**
`dtor_80084684`'s asm calls `fn_80082970`, then `__register_global_object`, then
`town_updateInteractionPoints`; the retail text at its body has `bl` targets `0x80082970`,
`0x80695420`, `0x80083AD4` **in that order**. So `town_updateInteractionPoints` is **0x80083AD4**
and the ELF's 0x80082450 is wrong - which is exactly why the first graph reported the destructor as
READY. `port_boot_order.py --addr town_updateInteractionPoints=0x80083AD4` takes the correction, and
the tool now prints `WARNING: 18 address(es) come from the DECOMP REBUILD symtab and are UNVERIFIED`
on every run. **A name that carries no address and a rebuild's symtab are both claims; the retail
text is the evidence.**

What that leaves, stated so it is not mistaken for a finished state: the graph's status is measured
for **153 name/map-addressed symbols** and **UNVERIFIED for 18**. The 18 are not a corner - they are
game functions with real share - so the next step on this instrument is a byte/call-order derivation
for all of them, not another table.

The recipe, two commands, in order:

```
python tools/port_bytes.py --write build/retail_addr.tsv     # the corrections (RETARGETs) are recorded
python tools/port_boot_order.py --addr town_updateInteractionPoints=0x80083AD4
```

which prints `missing resolved to an address: 172 (elf 14 / elf->tsv 4 / map 4 / name 149 /
override->tsv 1)` and the WARNING above - i.e. every address states where it came from.


---

## 11. AP-FD: the first NON-LEAF — the guest indirect call, and the queue's recommended next step priced at 3.5x the brief

Every body landed in §5 and §9 is a LEAF. That is why the mechanism looked finished: a leaf needs
only `tls_ps` / `tls_bef32` / `tls_be32` and two guest addresses. This batch lands the queue's head
by DEPENDENCE — `town_updateInteractionPoints`, the function AP-FC measured as the root of the one
internal chain — and it needed a model the layer did not have.

```
python tools/port_platform.py
    platform layer: 5/5 unit(s) compile
    code layer: 10/10 unit(s) compile
    ===  91 passed, 0 failed ===   (platform)   ===  49 passed, 0 failed ===  (boot)
    === 116 passed, 0 failed ===   (code layer: 14 symbols/addresses + 39 fixtures + dispatch + mutex)
    link: 176 distinct
      CALLED (needs CODE): 175   A 171 / B 1 / C 2 / D 1
      REFERENCE-ONLY (DATA): 0   absent 1
    baseline 228 = RESOLVED 52 + still-missing 176
      NEWLY undefined: 0
python tools/port_code_check.py
    cases compared: 2048 ; differing: 0
python tools/port_code_proto.py
    identity: 14 implemented = 14 defined in port/code + 0 not
    call sites: 13 = compatible 9 + refused 4 + unclassified 0
    incompatible declarations: 0 ; header symbols without a definition: 0
python tools/port_build.py --src port/generated/c_only_be --out build\port_be --be --endian-scan
    990 ok / 8 excluded
```

**`189 = 13 implemented + 176 still-missing`**, and the identity is **`228 = RESOLVED 52 +
still-missing 176`**. The 14 `port_code_proto` implements are those 13 plus one body the census
never contained (`field_initContext`, supplied by this layer — the AP-FA shape).

| function | bytes | share | unit | what it is |
|---|---|---|---|---|
| `town_updateInteractionPoints` | 828 | 0.032 % | `game_town.c` | 7 region dispatches through guest vtables, under the object's own mutex; on the boot path at layer 3 |
| `field_initContext` | 40 | 0.000 % | `game_field.c` | six stores and one vtable address; a LEAF |

### 11.1 Decision (d): the guest indirect call is a BINDING, and an unbound address is a NAMED HALT

`town_updateInteractionPoints` is seven `bctrl`s: `lwz r12, 0x38(r28)` / `lwz r12, 0x18(r12)` /
`mtctr r12` / `bctrl`, at `0x80083B28`–`0x80083B3C` in the retail text and identically in the `src`
`asm` block. The layer had no way to express a call to a guest ADDRESS, and the two obvious
non-solutions are worse than the problem:

* a call to a name does not exist — the target is read out of guest memory at run time;
* **skipping the call is silent and catastrophic**: the question the guest asks its virtual method is
  "does this arena own this address", so a skipped call that returns 0 makes the walk miss every
  region and return normally. It compiles, links, runs, and the guest's memory is never released.

`port/include/tls_guest_call.h` + `port/code/tls_guest_call.c` are the model: **`u32
tls_guest_call(u32 addr, u32 r3, u32 r4)`**, a 32-slot BINDING table of native functions, and — for
an address with no binding — a **named fatal through `tls_platform_halt()`** carrying the address,
the same decision the layer already takes for `OSLoadContext`'s `rfi` and for an enabled FP
exception. A resolver hook exists for the proof (the recording stub) and is consulted only after the
binding table, so a real binding can never be shadowed by a test hook.

This is also the seam item (d) needs. AP-FC measured that a static walk from the retail entry dies
after 198 functions because threads, callbacks and dispatch tables are POINTERS (the project's own
indirect census: 7 281 900 indirect calls over 1 723 (site,target) pairs); a native port needs
exactly this table, populated by transliterations, to follow them.

**The register contract is stated, not discovered.** A guest call takes (r3, r4) and returns r3;
every other GPR — r4 included — is volatile across it in the PPC EABI, so a transliterated body
cannot know r4 afterwards. The retail body never relies on it (the only call that needs r4 sets it
first, `or r4, r29, r29` at `0x80083B78`), and the port passes r4 through unchanged. That is a
modelled assumption, and it is the same class as the absent CR model in §4.

### 11.2 THE BRIEF'S OWN ITEM 0 IS PRICED AT 3.5x, AND THE GRAPH COULD NOT SEE IT

AP-FC concluded that all 17 BLOCKED symbols hang off `dtor_80084684`, that its one missing callee is
`town_updateInteractionPoints`, and therefore that **two bodies unlock seventeen symbols**. Landing
`town_updateInteractionPoints` is done above — and **`dtor_80084684` is REFUSED this batch with its
measured price**, because the third body turned out not to be the second one.

`tools/port_boot_order.py`'s universe is the LINK's undefined set. A callee that only an `asm` body
calls is **invisible** to it: `dtor_80084684` calls `fn_80082970`, and nothing in the 990 transformed
units calls `fn_80082970`, so the link never names it and the graph never saw it. The new
`tools/port_chain.py` walks the `asm` bodies in `src/` instead:

```
python tools/port_chain.py dtor_80084684
  d0  dtor_80084684                  120 B  0.012 %  game_field.c
  d1  fn_80082970                    344 B  0.000 %  game_dungeon.c
  d1  town_updateInteractionPoints   828 B  0.032 %  game_town.c        <-- LANDED
  d2  field_initContext               40 B  0.000 %  game_field.c       <-- LANDED
  d2  fn_80082CAC                   1536 B  0.000 %  game_dungeon.c
  d3  fn_80084EE8                     72 B  0.000 %  game_field.c
  d4  fn_8022AB18                    672 B  0.000 %  game_res_texture.c
  total PPC bytes in the closure: 3612
```

With the two landed bodies taken out, the same command now reads **5 bodies / 2 744 PPC bytes**
(`dtor_80084684`, `fn_80082970`, `fn_80082CAC`, `fn_80084EE8`, `fn_8022AB18`) — that is the work
`dtor_80084684` still owes, and `port_chain.py town_updateInteractionPoints` reads **0 bodies to write**.

and the last three reach OUT of that closure: `fn_80082CAC` calls `OSGetMEM1ArenaHi/Lo`,
`OSGetMEM2ArenaHi/Lo` and `memset`; `fn_8022AB18` calls `memset` and `abort`. **None of those six is
in the 176 either** (again: nothing in the 990 units calls them), so the destructor's real price is
**7 transliterations + 6 platform transcriptions** — 3 612 PPC bytes, not 120 + 828. The two bodies
that were landed are the part of that closure which closes on its own; `port_chain.py
town_updateInteractionPoints` reads **1 body**.

**THE SAME INSTRUMENT FINDS A CHEAP NEXT TARGET, AND A SECOND KIND OF INVISIBLE BODY.**
`python tools/port_chain.py atn_Model_findBoneIndex` reads **3 bodies / 644 PPC bytes** —
`atn_Model_findBoneIndex` (156 B, 0.027 %) -> `str_findChar` (460 B, **0.152 %**) -> `strlen`
(28 B, **0.679 %**) — and it unlocks `dialog_renderWindow`, the one symbol AP-FC's graph attributed
to a blocker other than the destructor. **None of the three callees is in the 176**: the 990 C tree
never calls `strlen` or `str_findChar`, so the link never names them, so the price tool's ranking
(which ranks share over the link's missing set) cannot see that the second-cheapest closure in the
queue contains two of the hottest `asm` bodies in the timeline. The 176 is the LINK's answer to
"what does this tree need"; it is not the answer to "what does this port need", and the difference is
measurable with one command.

That is the same lesson as AP-FC's trap (DD) one level deeper: (DD) said a bucket naming one blocker
is only as good as that blocker's ADDRESS; this says a bucket naming one blocker is only as good as
that blocker's **PRESENCE IN THE LINK**, and a callee called only from `asm` is not in it.

### 11.3 The proof for a body whose output is a CALL SEQUENCE

The comparison against `cpu.c`'s models (§5) works when a body writes memory. This one writes
nothing: its entire observable behaviour is which vtable slot it calls, with which arguments, in
which order, and where it stops. So `code_cases.h` gained a **shared recording stub** and both sides
fill one log:

* `port/code/oracle_ref.c` performs the retail instructions with the retail REGISTER NUMBERS
  (`c->gpr[28]`, `c->gpr[12]`, …) and models `mtctr`/`bctrl` as a call into the stub;
* `port/code/code_probe.c` runs the port's transliteration, which reaches the same stub through
  `tls_guest_call`'s resolver;
* the compared line for that kind is `n=<count> lost=<n>` plus the full 16-slot log of
  `fn/r3/r4` triples, always the same length so a diff is a position and not a shift.

**`cases compared: 2048 ; differing: 0`**, and 146 of the 2 048 cases are this kind (14 kinds).
A third reading pins the thing two implementations can share a mistake about — `code_test.c`'s
`test_town_dispatch` states the semantics independently (see 11.4) and asserts the order itself:

| region offset | retail block | checked |
|---|---|---|
| 0x38  | 0x80083B28 | 1st |
| 0xc8  | 0x80083B8C | 2nd |
| 0x138 | 0x80083BF0 | 3rd |
| **0x198** | **0x80083C54** | **4th** |
| 0x150 | 0x80083CB8 | 5th |
| 0x168 | 0x80083D1C | 6th |
| 0x180 | 0x80083D80 | 7th, falls through into the mutex test |

**The order is not ascending.** A "reasonable" re-derivation sorts it and is wrong for every address
that two ranges could both claim. That is the retail text's order and the `asm` block's order, and
`code_test.c` fails if anyone changes it.

### 11.4 Traps measured this session

**(a) A CALLEE THAT ONLY AN `asm` BODY CALLS IS INVISIBLE TO A LINK-BASED GRAPH** — §11.2. The
instrument that fixes it is `tools/port_chain.py`, and its output is what changed the plan.

**(b) A TEST'S EXPECTATION IS AN IMPLEMENTATION TOO, AND THIS ONE WAS WRONG.** The first version of
`test_town_dispatch` expected "2 bound calls per region". That is wrong: a region whose LOWER bound
already excludes the value makes ONE call (`blt` jumps past the upper-bound call), so a miss costs
1, 2 or 3 calls per region depending on where the value falls. The 14 miss cases said so immediately
— while the oracle and the port agreed with each other, which is exactly the shape of a third-reading
defect: **two implementations agreeing does not catch a wrong expectation, and a wrong expectation
that FAILS is cheap; one that passes is not.** The test now simulates the instruction stream's
semantics against the case's own value and ranges rather than counting.

**(c) THE PROTOTYPE CENSUS CAUGHT A SEMANTIC ERROR IN THE DECLARATION.** The first version declared
the second argument `u32 id` — ABI-correct (the body only compares r4 as an unsigned 32-bit
quantity) and WRONG: `port_code_proto.py` read
`INCOMPATIBLE  game_depth.c declares town_updateInteractionPoints(void*,void*)` from the tree's one
call site, `game_depth.c:163  town_updateInteractionPoints(heap, buffer)`. The retail body agrees with
the tree: the object is a set of ARENAS (`fn_80082CAC` hands each one a slice of the MEM1/MEM2
arenas) and the seven vtable slots bound a range and then "release at this address", so r4 is an
arena-owned ADDRESS. The port declares it as a guest pointer and narrows to u32 inside (AP-EY pass 3:
a guest pointer is four bytes). **A parameter's type is part of the contract even when the machine
cannot tell the difference.**

**(d) A FIXTURE THAT OMITS A FIELD THE FORMAT PRINTS CANNOT FAIL THERE.** `kind_has_ret` excluded
kinds 3 and 4 ("the matrix bodies write only"), but `tls_case_report` prints the return field
unconditionally. The old fixtures simply did not record it, and every check passed because that field
is always 0 for a void body. The table is now **emitted** — `python tools/port_code_check.py
--emit-fixtures` reads `build/code_check/oracle.out` and prints the C table — which is AP-FB's trap
(a) turned into a mechanism instead of a warning.

**(e) THE PLATFORM'S OS STATE WORDS ARE HOST-ENDIAN, AND ONE OF THEM WAS A SEGFAULT.** The mutex test
crashed inside `OSLockMutex`: the platform keeps `__OSCurrentThread` at 0x800000E4 and reads it with
`tls_guest_ld32`, a RAW 32-bit load, while every guest word in the image and in a transliterated body
is big-endian. Writing that word with `tls_be32_st` made the platform read `0x00188081` and
dereference it. Nothing in the port loads the word directly (everything goes through
`OSGetCurrentThread`), so the deviation is invisible today — it is named in `code_test.c` and here.

**(g) THE NEW TOOL'S OWN DEFINITION REGEX MATCHED A COMMENT, AND SILENTLY MISSED A LANDED BODY.**
`port_chain.py` first reported `town_updateInteractionPoints` as *TO WRITE* on the same run that
listed `field_initContext` (same file) as native. Its `implemented()` census matched
`^[\w \*]*?\b(\w+)\s*\([^;{]*\)\s*\{` over the RAW file, so a line inside a header comment -
` * void field_initContext(void* self)   -- src/...` - matched and then consumed text all the way to
the next `{`, 103 characters later, and the scan resumed AFTER the real definition and skipped the one
below it. Comments are stripped before the census now. This is the project's oldest lesson in its own
tools (a census is a regex; the only instrument for a hole is a second derivation) arriving in a tool
written the same session that documents it.

**(f) AN OS STRUCT COMPILED WITH HOST POINTERS IS NOT THE GUEST'S LAYOUT.** `OSMutex` is 24 bytes in
the retail (2 × 4-byte queue words, a 4-byte owner, an `s32` count, 2 × 4-byte links) and 48 bytes
compiled against `include/revolution/os/OSThread.h` on x86-64. The platform layer, like the whole 990
tree, uses the header's layout consistently; a guest body that addressed a mutex's fields by OFFSET
would disagree. `town_updateInteractionPoints` only ever passes the mutex's ADDRESS, so it is inside
the port's convention — and the deviation is recorded rather than left for a future batch to find.

### 11.5 What was refused, what was not placed, and what the layer introduced

**Refused (measured):**

1. **`dtor_80084684`** (120 B, 0.012 %) — its closure is 7 bodies / 3 612 PPC bytes plus 6 platform
   transcriptions (§11.2). It is the next session's first body and its price is now measured.
2. **The mutex path in the 2 048-case comparison.** Every comparison case keeps `+0x1b0` zero, so
   `OSLockMutex`/`OSUnlockMutex` are never called there: they are transcriptions of bodies that
   already have the platform layer's 91 vectors, and a comparison through them would be testing them,
   not this body. The path IS covered — by `code_test.c`'s `test_town_mutex`, which plants a sentinel
   in the current thread's mutex queue, runs the body with a published mutex, and checks that the
   lock/unlock pair destroyed it and that the mutex at `self+0x1b4` came back balanced.
3. **The guest's `r1` frame** (`stwu r1, -0x20`) — not reconstructed; nothing reads it (§11 page 1).

**Not placed:** nothing new. `NEWLY undefined: 0`.

**Introduced and supplied by this layer:** `lbl_807785D8` — **one** data symbol (`field_initContext`'s
vtable address), placed by `port_defsym.py` by name. The first link after the bodies landed printed
it on its own `NEWLY undefined (1)` line; the data layer then read
**`census 590 = placed 363 + CODE 224 + unresolved 3`** (was 589 = 362 + 224 + 3) and the next link
read `NEWLY undefined: 0`, `REFERENCE-ONLY (DATA) 0`.

**Introduced as a mechanism:** `port/include/tls_guest_call.h`, `port/code/tls_guest_call.c`,
`tools/port_chain.py`, and `port_code_check.py --emit-fixtures`.


---

## 12. AP-FE: THE SHARED DEPENDENCY LAYER — and why "worth writing" is not "worth much share"

```
python tools/port_platform.py
    platform layer: 5/5 unit(s) compile
    code layer: 11/11 unit(s) compile
    ===  91 passed, 0 failed ===   ===  49 passed, 0 failed ===   === 134 passed, 0 failed ===
    link: 175 distinct
      CALLED (needs CODE): 174   A 170 / B 1 / C 2 / D 1
      REFERENCE-ONLY (DATA): 0   absent 1
    baseline 228 = RESOLVED 53 + still-missing 175
      NEWLY undefined: 0
python tools/port_code_check.py      -> cases compared: 2048 ; differing: 0
python tools/port_code_proto.py      -> 16 implemented = 16 defined + 0 ; 14 call sites = 10 + 4 refused ; 0 incompatibles
python tools/port_build.py --be      -> 990 ok / 8 excluded
python tools/port_boot_order.py      -> READY 154 / BLOCKED 16   (was 155 / 17)
```

**`189 = 14 implemented + 175 still-missing`.** Two bodies, **616 PPC bytes**, **0.179 %** of the
accepted timeline:

| function | bytes | share | unit | what it is |
|---|---|---|---|---|
| `str_findChar` | 460 | 0.152 % | `game_sky.c` | CRC-32 (MSB-first, poly 0x04C11DB7) of a NUL-terminated string, table-driven from `lbl_807348A0` |
| `atn_Model_findBoneIndex` | 156 | 0.027 % | `game_compass.c` | hash a bone NAME, find the model entry whose cached id matches, return its index or -1 |

And it **unblocks `dialog_renderWindow`**, the one symbol AP-FC's graph attributed to a blocker other
than the destructor: **`BLOCKED 16`, all of them behind `dtor_80084684`**, which is the queue's single
internal fan-in point.

### 12.1 THE MEASUREMENT THAT MADE THIS THE RIGHT PAIR: 397 / 523 / 835 callers

`port_code_price.py` ranks by measured share over the LINK's undefined set, and this pair's root is
worth 0.027 % there. Counting the callers of each symbol across the 15 499 `asm` bodies in `src/`
answers a different question, and it is the one that decides what to do next:

```
strlen          523 asm bodies        memset       835        abort        336
str_findChar    397 asm bodies        memcpy       (n/a)      OSGetMEM1ArenaHi  1
```

`strlen`, `memset` and `abort` are the CRT/SDK layer the REST of the queue stands on, and
`str_findChar` is the first GAME body in it. So a body can be worth writing because 397 other bodies
call it and be nearly invisible to a ranking by its own share — which is exactly the distinction
`port_chain.py` (AP-FD) draws and the price tool cannot.

### 12.2 The CRT substitution policy, stated where it is first needed

`port/exclude.txt` already replaces `memcpy.c`/`memset.c`/`msl_c.c`/`msl_cpp.c` because "the host C
runtime already provides" them. This batch is the first to DEPEND on that, so the policy is written
down (`port/code/strings.c`'s header) with its price:

| guest symbol | retail | the substitution | provable? |
|---|---|---|---|
| `strlen` | **0x8069533C**, 28 B | the host's `strlen` — the retail body is a 4-instruction byte loop (`li r3,-1 ; { lbzu r0,1(r4) ; addi r3,r3,1 ; cmpwi r0,0 ; bne }`), read with `tools/port_retail.py 0x8069533C 28` | **NO**, and named: both sides call the same host function |
| `memset`/`memcpy` | - | the host's; byte-exact | no code needed |
| `abort` | - | **NOT byte-exact** — the host's kills the process silently, so it goes through `tls_platform_halt()` as a named fatal when the destructor batch reaches it | - |

### 12.3 A MACRO IN THE DECOMP'S ASM IS NOT AN INSTRUCTION

The `src` transcription writes the CRC's table-index step as `clrlslwi r8, r8, 24, 2` — a MWCC macro
whose meaning is nowhere in the tree. The retail instruction is `rlwinm r8, r8, 2, 22, 29`, i.e.
**`(x << 2) & 0x3FC`**, and that mask is the whole difference between a 256-entry table index and a
4 GiB offset — because the byte is loaded through `extsb` (SIGN-extended) and the mask is what
discards the extension. Casting through `(s8)` and then masking with `& 0xFFu` reproduces it, and the
case generator feeds bytes with the **high bit set** on every odd cycle so a misreading fails loudly
instead of silently hashing garbage.

### 12.4 The proof, with a THIRD derivation the comparison gets for free

The port reads the 256-entry table out of `orig/main.dol`; the oracle DERIVES it from the polynomial
0x04C11DB7. So the 2 048-case comparison does two jobs at once — the port against the model, and
**the shipped image's table against the polynomial** — and `code_test.c` adds the same statement
entry by entry (256 words compared, 0 differ). The expected bone ids come from a third
implementation, `code_cases.h`'s bitwise `tls_case_crc`, which is what decides which element SHOULD
match: a wrong table, a wrong index mask or a wrong shift direction each turn a hit into the `-1`
the case prints.

The cases cover what makes this function non-trivial: lengths **0..40** (so 0, ≤8, exactly 8, 9, 16,
17, 24, 32, 40 all occur and both loops are exercised), **high-bit bytes**, and one family per cycle
with an **embedded NUL** so `strlen` truncates the hash. 128 hash cases and 128 lookup cases, and the
lookup's four outcome classes (`0`, `1`, `2`, `-1`) all occur.

`code_test.c` grew to **134 checks**: the table's address, the 256-word table comparison, six hash
cases against the bitwise value (empty, 1, 8, 9, 17, and a high-bit byte), the empty-string hash = 0,
and the three lookup outcomes (found, no match, no list).

### 12.5 Traps measured this session

**(a) A HOST LIBC FUNCTION ON A GUEST POINTER ONLY WORKS WHERE MEM1 IS MAPPED.** The oracle crashed on
case 14 — the first hash case — because it calls `strlen` on a guest address while its memory model is
a `s_ram` buffer reached only through `mem_read8`: the address is a WILD HOST POINTER. The probe maps
MEM1 at its guest addresses, so the same call is correct there. Two programs, one "model", two memory
models — and the fix is to model the guest's own byte loop on the side that needs it (`o_strlen`).
The harness now unbuffers stdout too, because a crashing harness whose output is a pipe prints
nothing, and this project has already spent time on a blank-output mystery.

**(b) A MACRO IN THE DECOMP'S ASM IS NOT AN INSTRUCTION** — §12.3.

**(c) THE RANKING CANNOT SEE A DEPENDENCY** — §12.1. A share ranking prices a function; a caller
census prices a LAYER, and the queue's next few batches are a layer.

**(d) AN IMPLICIT DECLARATION OF `strlen` WOULD HAVE COMPILED.** The port's own unit needed
`#include <string.h>`: the build flags carry `-Wno-implicit-function-declaration`, so a missing
prototype is a silent int-returning call — the `__fabs` lesson, arriving in a file written in the
session that documents it. The include is there with that reason beside it.

### 12.6 What was refused, what was not placed, and what the layer introduced

**Refused:** the destructor chain (AP-FD priced it at 5 bodies / 2 744 PPC bytes plus the platform
transcriptions, and it OWNS the 16 remaining BLOCKED symbols — it is the next batch, not this one);
`abort` (a decision, deferred to that batch with the policy written down); proving `strlen` (§12.2).

**Not placed:** nothing new. `NEWLY undefined: 0` on the link after the data layer ran.

**Introduced and supplied:** `lbl_807348A0` — **one** data symbol (the CRC table, 1 120 bytes in the
image), `lbl_<ADDR>` so the data layer places it by name. The first link printed it as its own
`NEWLY undefined (1)` line; `port_defsym.py` then read **`census 591 = placed 364 + CODE 224 +
unresolved 3`** (was 590 = 363 + 224 + 3, **355 from the name / 9 from the map**, suffix cross-checks
**12 agree / 0 conflict**) and two consecutive runs produced a **byte-identical** `defsym_args.rsp`
(`C1D42839…`) — the data layer is still a fixed point.

**Introduced as an instrument:** `tools/port_retail.py` — print a function's retail instruction stream
with its `bl`/`b` targets named, which is the SECOND READING the method requires, as one command
instead of an ad-hoc scan. Every body so far re-wrote that scan by hand, and two of this project's
traps live in the re-writing.


---

## 13. AP-FF (BATCH 4): the cheapest closed closure in the queue — and four harness traps

```
python tools/port_platform.py
    platform layer: 5/5 unit(s) compile
    code layer: 11/11 unit(s) compile
    ===  91 passed, 0 failed ===   ===  49 passed, 0 failed ===   === 167 passed, 0 failed ===
    link: 173 distinct
      CALLED (needs CODE): 172   A 168 / B 1 / C 2 / D 1
      REFERENCE-ONLY (DATA): 0   absent 1
    baseline 228 = RESOLVED 55 + still-missing 173
      NEWLY undefined: 0
python tools/port_code_check.py   -> cases compared: 2048 ; differing: 0
python tools/port_code_proto.py   -> 18 implemented = 18 defined + 0 ; 15 call sites = 11 + 4 refused ; 0 incompatibles
python tools/port_boot_order.py   -> READY 152 / BLOCKED 16
```

**`189 = 16 implemented + 173 still-missing`** (the 18 `port_code_proto` counts include
`field_initContext` and `fn_804730E4`, which the census never contained). Three bodies, **128 PPC
bytes** — the cheapest closed closure the AP-FE scan found, and it completes the
cocoon-shockwave unit's queue entries:

| function | bytes | unit | what it is |
|---|---|---|---|
| `atn_LoadHandle_getName` | 28 | `game_boss_cocoon_shockwave.c` | `handle->p ? p + 6 : 0` — completes the LoadHandle wrapper AP-FB started |
| `shockwave_freeEmitter` | 68 | `game_boss_cocoon_shockwave.c` | release `handle->p` and clear it |
| `fn_804730E4` | 32 | `game_boss_cocoon_rush.c` | the reference-counted destructor: decrement `obj+0x4c`, and at zero set the manager's flag at `+0x3edc` |

**Both retail addresses are RETARGETED ones** `port_bytes.py` derived (`atn_LoadHandle_getName` ELF
0x80472868 → retail **0x80473F18**; `shockwave_freeEmitter` 0x804728D8 → **0x80473F88**), and both
retail bodies match the `asm` blocks instruction for instruction. **A fourth SDA cross-check came
free:** `fn_804730E4`'s `asm` writes `lwz r3, lbl_8087F518` (absolute) while the retail instruction
is `lwz r3, -25000(r13)` — and `_SDA_BASE_` (0x808856C0, derived in AP-FA) minus 25000 IS
0x8087F518.

**Nothing new had to be placed:** `lbl_8087F518` was already in `build/defsym_args.rsp` (the data
layer reads its own previous script as a fourth source, AP-FA's fixed point), so the first link after
the bodies landed read `NEWLY undefined: 0` and the data layer stayed at
**`census 591 = placed 364 + CODE 224 + unresolved 3`**. The two bodies are in the census (resolved
55); `fn_804730E4` is a 17th body the census never contained (with `field_initContext`, the 18th).

### 13.1 Four harness traps, all measured, all in the CASE GENERATOR rather than the bodies

**(a) A FIXED KIND MAKES `index & 1` A CONSTANT.** The `getName` cases were meant to split half with
a payload and half without, and the split used `index & 1`. For a fixed kind `index = 16 + 18m`, so
`index & 1` is ALWAYS 0: the no-payload half never ran and the first run showed exactly one distinct
return. The case's ordinal is `index / TLS_CASE_KINDS` — the same sub-index the town and string cases
already used, and the one this arm forgot.

**(b) A GENERIC `(BASE, COUNT)` REGION CANNOT EXPRESS THREE UNRELATED ADDRESSES.** The free path's
three observables are the handle's pointer (`obj+4`), the payload's reference count (`+0x4c`) and the
manager's flag (`manager+0x3edc`). The first report arm declared `(TLS_CASE_OBJ, 3)` and so printed
`obj+0`, `obj+4`, `obj+8` — one meaningful word and TWO STALE WORDS left by a neighbouring kind. They
agreed on both sides (the case sequence is deterministic), so the comparison passed while comparing
the wrong thing: the exact failure mode a shared-payload harness is supposed to prevent. The kind now
prints the three addresses explicitly.

**(c) AN EMITTED FIXTURE CANNOT COVER A KIND THE TEST CANNOT DESCRIBE.** The re-emit recorded **4**
words for that kind (`ret` + 3) while `code_test.c`'s `kind_region_count` says 1, and the run failed
with three `4 word(s) recorded, the kind prints 1` messages. The emitter now SKIPS both kinds whose
line is not a contiguous word list — `TLS_CASE_TOWN` (a call log) and `TLS_CASE_SHOCK_FREE`
(scattered addresses) — with the reason written at the skip, so a fixture can never claim to cover
them.

**(d) A SCRIPT THAT RE-INSERTS IS NOT INDEMPOTENT.** Running the fixture-re-emit helper twice
duplicated a 4 891-character test block and the build failed with `redefinition of 'hash_of'`. The
helper now checks for its own marker first. This is a small thing that cost a rebuild cycle, and it is
the same class as every other entry here: an instrument that is not a fixed point is not an
instrument.

### 13.2 What was refused, what was not placed, and what the layer introduced

**Refused:** the destructor's closure (5 bodies / 2 744 PPC bytes + 6 external symbols — the next
batch, and it owns all 16 remaining BLOCKED symbols); the HID0 trio (`DCEnable`/`ICEnable`/
`ICFlashInvalidate` — 1 body each, but the chunks render `mfhid0`/`mthid0` as `ppc_fallback_instruction`,
so the reference writes nothing and the hardware writes HID0: a MODEL decision, not a body).

**Not placed:** nothing. **Introduced and supplied:** nothing new — `lbl_8087F518` was already placed.

---

## 14. AP-FG (BATCH 5): THE DESTRUCTOR'S CLOSURE — the queue's single fan-in point, and six things the instruments could not see

AP-FD priced `dtor_80084684` at **5 bodies / 2 744 PPC bytes + 6 symbols outside `src`** and refused
it. This batch lands all five, and the assumption inside that price turns out to be the batch's
subject: **every one of the six things below was invisible to a tool that already existed, and each
cost one measurable number.**

```
python tools/port_platform.py
    platform layer: 5/5 unit(s) compile
    code layer: 12/12 unit(s) compile
    ===  91 passed, 0 failed ===   ===  49 passed, 0 failed ===   === 267 passed, 0 failed ===
    link: 229 undefined reference occurrence(s), 172 distinct
      CALLED (needs CODE): 171   A 167 / B 1 / C 2 / D 1
      REFERENCE-ONLY (DATA): 0    absent 1
    baseline 228 = RESOLVED 56 + still-missing 172
      NEWLY undefined: 0
python tools/port_code_check.py   -> cases compared: 2048 ; differing: 0
python tools/port_code_proto.py   -> 24 implemented = 24 defined + 0 ; 17 call sites = 13 + 4 refused ; 0 incompatibles
python tools/port_build.py --be   -> 990/990, 8 excluded      (endian scan 1140 / 74 / 296, unchanged)
python tools/port_boot_order.py   -> READY 164 / BLOCKED 3      (was 152 / 16)
python tools/port_defsym.py       -> census 603 = placed 376 + CODE 224 + unresolved 3, fixed point A41DA26E
python tools/port_chain.py dtor_80084684 -> 0 body/bodies to write
```

**`189 = 17 implemented + 172 still-missing`**, and the identity is **`228 = RESOLVED 56 +
still-missing 172`**. **1 336 instructions, five bodies, 2 744 PPC bytes** — the largest single
batch the code layer has landed, and the one that empties the queue's only fan-in point:

| body | PPC bytes | instructions | unit | what it is |
|---|---|---|---|---|
| `dtor_80084684` | 120 | 30 | `game_field.c` | the singleton's lazy constructor + destructor registration |
| `fn_80082970` | 344 | 86 | `game_dungeon.c` | the field-context constructor |
| `fn_80082CAC` | 1 536 | 384 | `game_dungeon.c` | the arena slicer; six slices + two vtable `bctrl`s |
| `fn_80084EE8` | 72 | 18 | `game_field.c` | "give this block a slice of that arena" |
| `fn_8022AB18` | 672 | 168 | `game_res_texture.c` | the block allocator the arenas sub-allocate from |

**READY 164 / BLOCKED 3**: the sixteen symbols behind the destructor are READY, and the queue's
fan-in point has MOVED to `fn_80716420` (3 symbols, 0.000 %). So the next batch is no longer
"unlock something" — it is 164 independent bodies ranked by share, and the head is still
`fn_805ED2C0` (0.513 %), which stays REFUSED with its locked-cache/machine-check decision owed.

### 14.1 Decision: the ARENA MODEL is a BOOT PARAMETER and the tree already owns the getters

AP-FD left this as "transcribe the getters or read the boot info block, then say which". The answer
is **neither**: `src/OSArena.c` is not in `port/exclude.txt`, so the 990 tree already defines all
four, and

```
nm build/port_be/OSArena.o ->  T OSGetMEM1ArenaHi  T OSGetMEM1ArenaLo
                                T OSGetMEM2ArenaHi  T OSGetMEM2ArenaLo   (+8 more)
```

so `fn_80082CAC` calls the TREE's bodies — no second implementation, no duplicate symbol. What the
code layer owes is the **values**, and they are boot parameters like `_stack_addr` and the SDA pair:

* **MEM1**: `tls_boot_state.arena_lo/arena_hi` = **0x8089B3C0 / 0x81700000**, derived in AP-EZ (2)
  from `asm/ldscript.lcf` and cross-checked against the gate log.
* **MEM2**: **0x90002000 / 0x93FE0000**, the boot info block's own pair — but the retail **never
  assigns it**: a census over the units in `src/` finds **zero `bl OSSetMEM2Arena*` sites**, so the
  two statics keep their C initialisers (`0` and `(void *)-1`) and the retail's MEM2 span is
  **1 byte**, not 64 MiB.
* **the publish**: `tls_boot_apply_arena()` sets all four and reads them back. Without it a body
  computes a 1-byte span from `(void *)-1` and hands five degenerate arenas to the field context —
  it does not crash, it looks like success. That precondition is NAMED in the header and every
  harness calls it first.

**AND THE LARGE ARM IS UNREACHABLE, BY ARITHMETIC.** `fn_80082CAC` branches `span <= 0x400 ? one
arena : three`; the three-arena arm computes `r25 = span - 0x4100000` and then writes at `lo + r25`,
`lo + r25 + 0x20` and at `lo + span`. All three must be writable, and the port maps exactly two
64 MiB regions (0x80000000, 0x90000000):

| where the ends are | span | the constraint that fails |
|---|---|---|
| both ends in ONE region | `<= 0x4000000` | the arm needs `span > 0x4100000` |
| ends in different regions | `>= 0x10000000` | `lo + span - 0x4100000` lands in the 0x84000000..0x90000000 hole, or past MEM2 |

So the arm **cannot be executed inside the port's own address space at all** — a second, independent
reason it is dead (the first being that the retail never sets the statics). The port keeps the arm —
the body is the specification — and the case generator drives only the SMALL arm, with the
unreachability stated here rather than discovered by a fault.

### 14.2 Decision: `abort` is a NAMED FATAL, and in this closure it is unreachable

`fn_8022AB18` contains the closure's only `bl abort`, behind

```
lis r3, 0x1 ; subi r0, r3, 1 ; rlwinm. r0, r0, 0, 15, 15   ; 0xFFFF & 0x10000 == 0 -> CR0[EQ]
bne  -> li r31, 0x1000
bl abort
```

which is a compile-time assertion that 0x10000 is a power of two, compiled to `if (0) abort();`.
The policy from AP-FE §2 is applied rather than re-decided: **the host's `abort` is NOT byte-exact**
(it raises SIGABRT silently; the guest reports first), so an `abort` in transliterated code goes
through `tls_platform_halt()` with the body's name. Here the arm cannot be taken, and the port says
so in the code so the next body that reaches `abort` inherits the policy.

### 14.3 The mechanism grew one thing: `tls_guest_call5`

`fn_80082CAC`'s two `bctrl`s are the first guest indirect calls in the code layer that read more
than two argument registers: `(r3, r4, r5, r6, r7) = (self + 0x138, byte total, 0x20, 0, arena name)`.
AP-FD's header had already written the rule — "a body that needs more registers gets a wider typedef
rather than a reinterpreted one" — so `tls_guest_call_fn`/`tls_guest_resolver` widen to five
registers and `tls_guest_call(addr, r3, r4)` becomes a wrapper that passes three zeros. One dispatch,
one counter, and the AP-FD callers are untouched.

### 14.4 THE SIXTH BODY: an ADDRESS-TAKEN callee is invisible to a CALL-based closure

`dtor_80084684` builds `dungeon_destroyContext`'s address with a `lis`/`addi` pair and passes it to
`__register_global_object`. **There is no `bl` to it anywhere in the tree**, so `port_chain.py`'s
closure read "5 bodies / 2 744 B" while the real closure has six. That is AP-FD's trap (a) one
level out: a callee that only an `asm` body calls is invisible to a LINK-based graph; a callee whose
ADDRESS is taken is invisible to a CALL-based graph too. The rule the tool now follows is the
assembler's own spelling of "this symbol's address is a value here", `<name>@ha` / `<name>@l`:

```
python tools/port_chain.py dungeon_destroyContext
  d1  fn_80084E78   112 B  game_field.c        TO WRITE
  d2  fn_8022ADB8    28 B  game_res_texture.c  TO WRITE
  total PPC bytes in the closure: 140
```

**REFUSED this batch, WITH ITS PRICE: 2 bodies / 140 PPC bytes.** It is the cheapest item in the
whole queue and it is the next batch's first job — but it is not part of the 2 744 the brief asked
for, and it can only run from `exit()`'s walk of `__global_destructor_chain`, which the port does not
have. The port defines `dungeon_destroyContext` as a **named fatal** instead, so a future boot that
does walk the chain says this body's name rather than silently skipping a teardown.

### 14.5 `__register_global_object` IS A HOST-POINTER STRUCT THROUGH A 12-BYTE GUEST BLOCK

The tree defines it in `src/global_destructor_chain.c`, which compiles — so the port COULD call it.
It must not. `DestructorChain` is `{ void* next; void* destructor; void* object; }`: **24 bytes on
x86-64, 12 on the guest**, and the guest block `lbl_807C7090` is **0xC bytes** and sits IMMEDIATELY
below the singleton — `0x807C7090 + 12 == 0x807C709C`. The host build's `chain->destructor` store at
offset 8 lands on 0x807C7098..0x807C709F, i.e. **the first four bytes of the context the same
function just initialised**. Measured sizes, not inferred. So the port transcribes it with the
guest's three 4-byte pointers (`tls_register_global_object`) and the node's `destructor` field holds
the GUEST address **0x80082BE0** — a binding target, because a 32-bit field cannot hold a 64-bit
host function pointer. `code_test.c` asserts the three words AND the adjacency.

### 14.6 Traps measured this session

**(a) THE `bc` INSTRUCTION'S SENSE BIT IS `0x08`, NOT THE LOW BIT — and getting it wrong inverts
every `ble`/`bge` in the game.** `fn_80082CAC` has twelve conditional branches and the retail text
renders them in raw form (`bc 4, 1`, `bc 12, 2`), which reads like `bgt`/`bne`. It is not: the
PowerPC `BO` field's **bit 2 (0x08) is the sense** and bit 4 (0x10) is "test CR at all", so
`bc 12,2` = beq, `bc 4,1` = ble, `bc 4,5` = ble cr1 and `bc 16,0` = bdnz. Under that reading all
twelve branches agree with the `src` asm block instruction for instruction; under the LSB reading
seven of them invert. The instrument that settles it is the EMITTER'S OWN SOURCE —
`tools/DolRecomp/src/ir/dolir_builder.c`'s `branch_condition`: `cr_ok = ((bo >> 3) & 1) ? set : !set`.
A decoder is a model, and a model of a branch is not the mnemonic.

**(b) A FIXED POINT THAT LIVES IN A GITIGNORED ARTIFACT HAS A SIZE, NOT AN IDENTITY.** AP-FA
trap (d) made the data layer cumulative by reading its own previous script; `build/` is gitignored,
so that script IS the cumulative census. Overwriting it and rebuilding from the two link lists
produced

```
census 591 = placed 364 + CODE 224 + unresolved 3
```

— **the same total as the intact layer** — while the twelve symbols AP-FA/FB/FD/FE introduced had
been silently REPLACED by the twelve AP-FG introduced. The total cannot see it. Only the link's
`NEWLY undefined (12)` line can, and it named exactly those twelve. The fix is
`port/defsym_extra.txt`: a TRACKED list of every symbol the port introduced, so the fixed point
survives `build/` being wiped, and the census is **603 = 376 + 224 + 3** with the fixed point at
`A41DA26E…`. The general lesson is the project's oldest one in its newest place: an identity that
only adds up to its own total is not an identity.

**(c) A LIST FILE WITH `#` COMMENTS IS NOT A LIST OF SYMBOLS.** `port_defsym.py` placed eight
comment lines as "unresolved symbols" on the first run of the tracked list. The reader now strips
`#`. Same class as AP-FB trap (e): a census is a regex, and this one was reading a file format that
had never carried comments.

**(d) A BOOT FLAG WRITTEN AS A BIG-ENDIAN WORD PUTS THE BYTE AT `+3`.** `dtor_80084684` tests the
byte at `lbl_8087EF08` (`lbz`), while the case generator's `store()` writes big-endian WORDS — so
`store(addr, 1)` sets the byte at `addr+3` and the body reads 0. The first run of the batch showed
`flag=01` on the reference and `flag=00` on the port, i.e. two implementations disagreeing about
which branch they were on. The flag is now written as `0x01000000`, and the oracle reads it with
`mem_read8` rather than truncating `mem_read32`. **A byte is not a word's low byte.**

**(e) THE ALLOCATOR'S TIGHTEST BLOCK MAKES ITS OWN SENTINEL OVERWRITE ITS FREE HEADER.** At
`size == 0x1f9` the free region is ONE byte, so the sentinel's `stw` at `r8 + r7 + 4` starts one
byte past the header and clobbers it. `code_test.c` asserted the free tag there and failed — the
assertion was wrong, not the body: the tag is only observable when the free region is at least four
bytes. The test now reads it on a 0x400-byte block and says why.

**(f) THE HEADER PARSER HAD THE POINTER-RETURN HOLE AP-FB FIXED IN THE DECLARATION SCANNER.**
`void *fn_80082970(void *self);` does not match `^(type)\s+(\w+)\(` because the `*` sits where the
name is expected. Two bodies were therefore DEFINED, compiled, linked and tested while the census
read `22 implemented` and 24 were — and the same hole was in `defined_symbols()`. Fixed in both.
**A hole fixed in one copy of a regex is still a hole in the other copy**, which is AP-EY's lesson
(fff) arriving in the same tool for the second time.

**(g) A "REFUSED" PRICE CAN BE WRONG BY A FACTOR OF 19.** The brief said the closure was 5 bodies /
2 744 B + 6 symbols. It was **6 bodies** — the sixth, 140 bytes, was invisible to the tool that
produced the price. The reverse of AP-FD's 3.5x: here the price was too LOW, because the instrument
counted `bl` edges only. Both directions are the same defect.

### 14.7 What was refused, what was not placed, and what the layer introduced

**Refused (measured):**

1. **`dungeon_destroyContext` + `fn_80084E78` + `fn_8022ADB8`** — 2 bodies / **140 PPC bytes**,
   priced by the new `<name>@ha/@l` rule (§14.4). It is the cheapest item in the queue and the next
   batch's first job; it is defined as a named fatal for now.
2. **The LARGE arena arm** — unreachable inside the port's address space (§14.1), kept in the code
   and named UNEXERCISED rather than deleted or fed a wild pair.
3. **The four `OSGetMEM*Arena*` getters as port code** — the tree already defines them; the layer
   publishes their VALUES and borrows the bodies.
4. **byte-exact `abort`** — a named fatal (§14.2).

**Not placed:** nothing. `NEWLY undefined: 0` on the link after the data layer ran.

**Introduced and supplied:** **twelve data symbols** — `lbl_8087EF08`, `lbl_807C709C`,
`lbl_807C7090`, `lbl_80778598`, `lbl_80732048`, `lbl_80778560`, `lbl_80732088`, `lbl_807320F4`,
`lbl_80778550`, `lbl_80778558`, `lbl_807C80B0`, `lbl_807C80C8` — all `lbl_<ADDR>`, placed by name.
The first link after the bodies landed printed them as its own `NEWLY undefined (12)` line, which is
what that line is for. The data layer then read **603 = 376 + 224 + 3** (355 `lbl_*` + 12 suffixed
from the name, 9 from the map, 12 suffix cross-checks agree) and two consecutive runs produced a
**byte-identical** `build/defsym_args.rsp` (`A41DA26E…`).

**Introduced as a mechanism:** `tls_guest_call5` (§14.3), `tls_boot_apply_arena()` (§14.1),
`port/defsym_extra.txt` (the tracked fixed point, §14.6b), the `<name>@ha/@l` closure edge
(§14.4), and the three parser fixes (`port_code_proto.py`'s header and definition regexes,
`port_defsym.py`'s comment stripping).

---

## 15. AP-FH (BATCH 6): THE CLOSURE'S 140-BYTE TAIL — and the closure is now CLOSED, with nothing refused inside it

AP-FG landed the 2 744 bytes the brief asked for and then measured the closure's SIXTH body at
**2 bodies / 140 PPC bytes**, refusing it with a number. This batch pays it, and the three bodies
together are **344 PPC bytes** — the whole remaining closure:

```
python tools/port_platform.py
    platform layer: 5/5 unit(s) compile
    code layer: 12/12 unit(s) compile
    ===  91 passed, 0 failed ===   ===  49 passed, 0 failed ===   === 283 passed, 0 failed ===
    link: 229 undefined reference occurrence(s), 172 distinct
      CALLED (needs CODE): 171   A 167 / B 1 / C 2 / D 1
      REFERENCE-ONLY (DATA): 0    absent 1
    baseline 228 = RESOLVED 56 + still-missing 172
      NEWLY undefined: 0
python tools/port_code_check.py   -> cases compared: 2048 ; differing: 0     (25 kinds, was 23)
python tools/port_code_proto.py   -> 26 implemented = 26 defined + 0 ; 17 call sites = 13 + 4 refused ; 0 incompatibles
python tools/port_build.py --be   -> 990/990, 8 excluded
python tools/port_boot_order.py   -> READY 164 / BLOCKED 3                    (unchanged)
python tools/port_defsym.py       -> census 603 = placed 376 + CODE 224 + unresolved 3, fixed point 449C4E26
python tools/port_chain.py dtor_80084684           -> 0 bodies to write
python tools/port_chain.py dungeon_destroyContext  -> 0 bodies to write
```

| body | PPC bytes | instructions | retail | what it is |
|---|---|---|---|---|
| `dungeon_destroyContext` | 204 | 51 | **0x80082BE0** | the singleton's chain destructor; five releases, then the guard-and-dispatch |
| `fn_80084E78` | 112 | 28 | 0x80084E78 | release ONE field context: vtable reset, free-list tail, optional recursion |
| `fn_8022ADB8` | 28 | 7 | 0x8022ADB8 | walk the free-list tail at `payload + 0x1b8` to its end, return 0 |

**NOTHING MOVED IN THE IDENTITY, AND THAT IS THE POINT.** `228 = RESOLVED 56 + still-missing 172`,
`READY 164 / BLOCKED 3`, `NEWLY undefined: 0` — because none of the three is in the census: they are
reachable only through an ADDRESS (`dungeon_destroyContext` is registered with
`__register_global_object` and called by `__destroy_global_chain`; its two callees are only called by
it). The only numbers that moved are the ones that CAN see them: `port_code_proto.py` **24 -> 26**
implemented, the code-layer vectors **267 -> 283**, and `port_chain.py` reading **0 bodies to write**
for a closure that read "2 bodies / 140 B" an hour earlier. **A batch that lands three bodies and
moves no identity line is a batch whose bodies the link cannot see — and the closure pricer is the
instrument for exactly that.**

### 15.1 The `flag` parameter is SIGNED, and `-1` means "do not recurse"

`fn_80084E78(ctx, flag)` and `dungeon_destroyContext(self, flag)` both test their second argument with
`cmpwi rNN, 0` and a SIGNED branch (`bgt` / `ble`). `dungeon_destroyContext` releases the five field
contexts with `li r4, -1`, so the `ble` skips the recursion into `dtor_80084684`; a caller passing `0`
also skips it, and a caller passing a positive value does the guard-and-dispatch. `(s32)` is part of
the transliteration, and the case generator drives all three classes (`-1`, `0`, `+1`) for
`fn_80084E78` and both classes for `dungeon_destroyContext`.

### 15.2 The release order is DESCENDING, and it is the reverse of the granting order

`fn_80082CAC` (AP-FG) hands the five field contexts their arenas at `+0x138, +0x150, +0x168, +0x180,
+0x198` — ASCENDING. `dungeon_destroyContext` releases them `+0x198, +0x180, +0x168, +0x150, +0x138` —
DESCENDING. The order is not observable in the context's words (every block ends up with the same
vtable), so it is written down in the body's own comment and here, from the retail text, rather than
being left to be "re-derived" by whoever writes the next teardown.

### 15.3 Traps measured this session

**(a) A MODELLED CALL MUST PRESERVE THE CALLEE-SAVED SET.** The oracle keeps ONE `CPUState`, so a
body that assigns `c->gpr[30]`/`c->gpr[31]` — which these bodies do, because the retail uses r30/r31
for exactly this — silently changes its CALLER's registers too. The first run read as
`dungeon_destroyContext` never taking its positive-flag branch: `fn_80084E78` set `gpr[31]` to the
`-1` it was passed, and the caller's own `cmpwi r31, 0` then saw `-1`. **The retail's prologue and
epilogue (`stw r31, 12(r1)` / `lwz r31, 12(r1)`) ARE the model of the ABI**, and the oracle has to
reproduce them; a transcription with explicit register numbers is only faithful if it also models
what the hardware preserves across a call. Two of the 67 differing cases were this, and the other 65
were the same cause seen through the digest.

**(b) A BYTE READ OUT OF A WORD NEEDS THE RIGHT SHIFT — the READ side of AP-FG's trap (KK).**
AP-FG learned not to WRITE the boot flag as a big-endian word's low byte; the report then read it with
`& 0xFFu` and printed `fl=00` for ever, on both sides, so the field could never fail. It is now
`(read(...) >> 24) & 0xFFu`. A comparison field that is constant on both sides is not a comparison.

**(c) A TEST THAT POISONS A WORD A BODY READS THROUGH IS POISON IN THE WRONG PLACE.**
`code_test.c` poisoned a scratch block with `0xA5A5A5A5` and then called `fn_80084E78` on it — whose
`+0x14` is an ADDRESS it walks to. The walk followed 0xA5A5A5A5 into unmapped memory and the harness
died with no output at all (the second time this project has lost the whole output to a crash inside
the first test). The word a body READS THROUGH must be seeded with a valid value or zero; poison
belongs only in the words a body WRITES.

**(d) THE SIXTH BODY COST 344 BYTES, NOT 140.** `port_chain.py`'s `<name>@ha/@l` rule prices the
closure's CALLEES (140 B). The registrable body itself is 204 B more, and it is the one whose address
is stored — so a closure price must be read as "the callees", and the root's own size added by hand.

### 15.4 What was refused, what was not placed, and what the layer introduced

**Refused: nothing.** The closure has no refused member left. `dungeon_destroyContext` is a real body
now, not a named fatal, and `fn_8022AB18`'s `abort` remains the only unreachable arm in the five
bodies above it.

**Not placed: nothing.** `NEWLY undefined: 0`, and the data layer did not move — AP-FG had already
placed the twelve symbols these bodies read, which is why this batch introduced **no data symbols at
all** and the fixed point stayed at `603 = 376 + 224 + 3` (`449C4E26…`, three consecutive runs
byte-identical).

**Introduced as a mechanism:** nothing new — the two case kinds (23 `TLS_CASE_DESTROY`, 24
`TLS_CASE_RELEASE`) and the re-emitted fixture table (25 kinds, 48 fixtures, `AP-FB` trap (a) a sixth
time). And **the closure is closed**: the next batch is 164 independent READY bodies, and the head is
still `fn_805ED2C0` (0.513 %, REFUSED with its locked-cache / machine-check decision owed).

---

## 16. AP-FI (BATCH 7): THE HID0 TRIO — a DECISION, and the first batch whose reference is a no-op

`DCEnable` (20 B), `ICEnable` (20 B) and `ICFlashInvalidate` (16 B) are **56 PPC bytes**, they are on
the **boot path at layer 3** (`__OSCacheInit` calls them), and they have been REFUSED since AP-FC with
one sentence: "the chunks render `mfhid0`/`mthid0` as `ppc_fallback_instruction`, a NO-OP, so the
reference writes nothing while the hardware writes HID0; the port must decide which side it is on."

This batch decides, and the measurement makes the decision sharper than the sentence did.

```
python tools/port_platform.py
    platform layer: 5/5 unit(s) compile
    code layer: 13/13 unit(s) compile
    ===  91 passed, 0 failed ===   ===  49 passed, 0 failed ===   === 292 passed, 0 failed ===
    link: 226 undefined reference occurrence(s), 169 distinct
      CALLED (needs CODE): 168   A 164 / B 1 / C 2 / D 1
      REFERENCE-ONLY (DATA): 0    absent 1
    baseline 228 = RESOLVED 59 + still-missing 169
      NEWLY undefined: 0
python tools/port_code_check.py   -> cases compared: 2048 ; differing: 0     (unchanged: no new kind)
python tools/port_code_proto.py   -> 29 implemented = 29 defined + 0 ; 20 call sites = 16 + 4 refused ; 0 incompatibles
python tools/port_build.py --be   -> 990/990, 8 excluded
python tools/port_boot_order.py   -> 169 missing, READY 161 / BLOCKED 3
                                    layer 3: ONE symbol left - mem_getAllocSize (0.004 %)
python tools/port_defsym.py       -> census 603 = placed 376 + CODE 224 + unresolved 3 (unchanged)
```

**`189 = 20 implemented + 169`**, and **`228 = RESOLVED 59 + still-missing 169`** — this batch MOVES
the identity, unlike AP-FH: all three are in the census because `__OSCacheInit` (a C body in a
compiled unit) calls them. **The boot path's layer 3 is now a single symbol**, `mem_getAllocSize`.

### 16.1 The measurement: the reference does not merely skip the SPR write, it RETURNS

```
chunk_0378_text1_805EC1C0.c, label_805ED140:
    // 805ED140: sync          -> ppc_memory_fence();
    // 805ED144: mfhid0   r3   -> ppc_fallback_instruction(ctx, 0x7C70FAA6u, 0x805ED144u); return;
    // 805ED148: ori     r3, r3, 0x4000
    // 805ED14C: mthid0  r3   -> ppc_fallback_instruction(ctx, 0x7C70FBA6u, 0x805ED14Cu); return;
```

`ppc_fallback_instruction` **returns from the block**. So the reference's `DCEnable` is
`ppc_memory_fence(); (fallback); return;` — it never executes the `ori` either, and `gpr[3]` is
unchanged when it returns. **The reference is not a model of these three functions; it is a model of
the disassembler giving up twice.**

### 16.2 The decision: the port is on the hardware's side, and the comparison is the WRONG INSTRUMENT

The port writes HID0. That is the only reading under which these functions do anything, and it is what
makes `s_hid0` a real register rather than a constant 0 — the platform model's own note already says
so ("a cache-enable routine that reads HID0 == 0 concludes the cache is off and enables it, which is
the correct conclusion for a port whose memory is coherent and whose caches are the host's").

**And that is why these three get NO case kind.** The comparison's rule is "the port agrees with the
reference model"; here the reference is `return;`, so agreement would mean the port ALSO writes
nothing — **agreement is the defect**. An oracle arm would have to model the hardware instead of the
reference, and then the comparison would assert nothing about either. Their proof is
`port/code/code_test.c`'s `test_hid0_trio()`: nine checks that state the INTENT — each body's exact
bit, the read-modify-write, and idempotence:

| body | retail | instruction | HID0 bit |
|---|---|---|---|
| `DCEnable` | 0x805ED140 | `ori r3, r3, 0x4000` | **HID0[17] DCE** |
| `ICEnable` | 0x805ED2A0 | `ori r3, r3, 0x8000` | **HID0[16] ICE** |
| `ICFlashInvalidate` | 0x805ED290 | `ori r3, r3, 0x0800` | **HID0[20] ICFI** |

**A body whose reference is a no-op cannot be proven by a comparison against that reference. It needs
a statement of intent, and the statement is now a test rather than a paragraph.**

### 16.3 The barrier asymmetry is the body's, and a re-derivation smooths it away

`DCEnable` begins with `sync`, `ICEnable` with `isync`, and `ICFlashInvalidate` has **none at all** —
and in `ICEnable` the barrier is BEFORE the `mfspr`, not after it. That is exactly the class of
difference a "reasonable" rewrite normalises, so it is recorded here and in the bodies' comments.

### 16.4 Traps measured this session

**(a) A REFERENCE THAT NO-OPS IS NOT A MODEL, AND AGREEMENT WITH IT IS THE DEFECT** (§16.1–16.2). This
is the first batch in the code layer where the correct action is to NOT add a case kind. The
comparison's identity (`differing: 0`) is a claim about a MODEL, and a model that returns from the
block has nothing to say about a function whose whole content is a register write.

**(b) A ZERO-ARGUMENT PROTOTYPE ACCEPTS A ZERO-ARGUMENT CALL WITH NO DECLARATION AT ALL.**
`tools/port_split.py` removed the `asm` bodies from the compiled units, so `src/OSCache.c` CALLS
`DCEnable()`/`ICEnable()` and `src/OSReset.c` calls `ICFlashInvalidate()` **with no declaration in
sight** — legal in the original TU (the definition was further down the same file) and CORRECT C for a
0-argument function. `port_code_proto.py` tested `unit is None` FIRST and refused all three as "the
unit has no visible prototype", i.e. **it counted three correct call sites as defects**. AP-FB trap (d)
said "classify by SLOT COUNT, not by the declaration's spelling"; this is the case where there is no
declaration to spell anything. The zero-slot test now runs first: `20 = compatible 16 + refused 4`, and
the four that remain are the four decompiled argument-less call sites.

**(c) A LAYER MUST COUNT ITS OWN DEPENDENCIES SEPARATELY FROM THE CENSUS'S — a second time.** The
three bodies spell `mfspr HID0`/`mtspr HID0`/`sync`/`isync` as RAW instructions, because `src/OSCache.c`
declares the six `PPC*` accessors it uses and NOT `PPCMthid0`, `PPCSync` or `PPCIsync`. A census over
`src/` finds **zero** uses of those three names, so they are the layer's own dependency (AP-EZ lesson
(ppp)): supplying them moves no link number and would have been invisible in
`228 = RESOLVED 59 + 169` without printing the resolved set. `PPCMthid0` is the WRITER for the `s_hid0`
the model already read; `PPCSync`/`PPCIsync` are empty functions **because** a barrier on a coherent
host is a compiler barrier, and a non-inlined call is that barrier while a macro would not be.

### 16.5 What was refused, what was not placed, and what the layer introduced

**Refused:** the 2 048-case comparison as the instrument for these three (§16.2) — the decision, with
its measurement. Nothing else.

**Not placed:** nothing. `NEWLY undefined: 0`, and **no data symbols**: the trio reads and writes a
model register, so the data layer did not move and the fixed point stayed `603 = 376 + 224 + 3`
(`449C4E26…`).

**Introduced and supplied:** **three intrinsics the census never contained** — `PPCMthid0` (the HID0
writer), `PPCSync`, `PPCIsync` — in `port/platform/tls_platform_ppc.c`, plus the bodies in
`port/code/cache.c` and the `test_hid0_trio()` instrument. **Introduced as a mechanism:** the first
DECISION in the code layer that resolves to "this body gets no case kind", which is a shape the next
no-op-reference body should reuse rather than re-litigate.
---

## 17. AP-FJ (BATCH 8): THE BOOT PATH'S LAYER 3 CLOSES — and the queue's head by share comes with it

Two bodies, **624 PPC bytes between them**, and the two things the last three briefs kept naming as
owed: the boot path's last symbol, and the **0.513 % head** that had been REFUSED since AP-FB.

```
python tools/port_platform.py
    platform layer: 5/5 unit(s) compile
    code layer: 13/13 unit(s) compile
    ===  91 passed, 0 failed ===   ===  49 passed, 0 failed ===   === 327 passed, 0 failed ===
    link: 223 undefined reference occurrence(s), 167 distinct
      CALLED (needs CODE): 166   A 162 / B 1 / C 2 / D 1
      REFERENCE-ONLY (DATA): 0   absent 1
    baseline 228 = RESOLVED 61 + still-missing 167
      NEWLY undefined: 0
python tools/port_code_check.py   -> cases compared: 2048 ; differing: 0      (27 kinds, was 25)
python tools/port_code_proto.py   -> 31 implemented = 31 defined + 0 ; 22 call sites = 18 + 4 refused
python tools/port_boot_order.py   -> 167 missing, READY 159 / BLOCKED 3, share 0.778 %
                                     of the missing: **0 are on the entry path**
python tools/port_defsym.py       -> census 603 = placed 376 + CODE 224 + unresolved 3  (449C4E26)
python tools/port_build.py --be   -> 990/990, 8 excluded
python tools/port_chain.py mem_getAllocSize -> 0 bodies to write
python tools/port_chain.py fn_805ED2C0      -> 0 bodies to write
```

**The boot path has no missing symbol left.** `port_boot_order.py` printed a `layer 3` line at AP-FI
(`mem_getAllocSize` alone); it prints **none** now, and "of the missing: 0 are on the entry path"
is the same number said the other way. **No runner byte moved** (`A305A6E7…` / `21DD1C9A…`), so no
gate is owed.

| body | PPC bytes | share | retail | what it is |
|---|---|---|---|---|
| `mem_getAllocSize` | 420 | 0.004 % | **0x80084C24** | the field-context singleton's constructor, SECOND COPY (inlined, then the dispatch) |
| `fn_805ED2C0` | 204 | **0.513 %** | 0x805ED2C0 | the locked-cache enable: MSR[ME], 1 024 hints, HID2, DBAT3, 512 `dcbz_l` |

### 17.1 THE NAME LIES AND THE BODY DOES NOT — `mem_getAllocSize`

The decomp calls retail `0x80084C24` `mem_getAllocSize`, and 174 units in the tree declare
`extern void mem_getAllocSize(void);`. The body is **not** a size query: it is the field-context
singleton's constructor, and it is `fn_80082970`'s body **written out inline** - the same two zero-fill
loops, the same vtable stores, the same five `field_initContext` calls, the same `fn_80082CAC` - then
`__register_global_object`, the one-shot flag, and the dispatch:

```
python tools/port_retail.py 0x80084C24 420 --follow
  bl 0x80084E50 x5   -> field_initContext (the tree names it fn_80084E50)
  bl 0x80082CAC      -> fn_80082CAC
  bl 0x80695420      -> __register_global_object
  bl 0x80083AD4      -> town_updateInteractionPoints   (AP-FC's own derivation of that address)
```

So the retail carries the constructor TWICE: out of line (`fn_80082970`, reached by
`dtor_80084684`) and inlined here. The port keeps both as transliterations rather than calling one
from the other, and **the test compares them**, which is the only instrument that can see a
duplicated body: `code_test.c`'s `test_mem_get_alloc_size()` runs both on a zeroed singleton and
compares **all 0x1cc bytes** (after resetting the guest-call stub, because the two `bctrl`s hand out
pointer values that depend on the call count).

**And the ONE real call site in the tree settled the prototype.** `port_code_proto.py` reads
`declarations: (void) 174 inert / compatible 1` - 174 units declare it `(void)` and never call it,
and `game_battle.c:230` calls it **with one argument**:

```
call game_battle.c:230  mem_getAllocSize(tls_beptr_ld(((u8 *)p + 0xc)));  -> compatible (1 argument)
```

so the body's r3 is real (`or r30, r3, r3` at 0x80084C38, handed to the dispatch as r4) and the
one-slot prototype is the tree's own call, not a choice. **A name is a claim; the body and the call
sites are the evidence.**

### 17.2 THE HEAD BY SHARE, AND WHAT THE REFERENCE ACTUALLY MODELS — `fn_805ED2C0`

Refused since AP-FB with one sentence ("1 024 + 512 cache instructions over the locked L1 scratchpad
plus five SPR writes ... `ppc_dcbz_l` ... can take a MACHINE CHECK"). The measurement that turns it
into a body is **per instruction**, read out of the runner's own rendering
(`chunk_0378_text1_805EC1C0.c`) rather than argued:

| retail | the runner's rendering | what it means for the port |
|---|---|---|
| `mfmsr`/`ori`/`mtmsr` | `ctx->msr` read and written | modelling, not a transliteration |
| `dcbt` | `(void)ctx;` | a hint, nothing |
| `dcbst` | `ppc_fallback_instruction(...)` -> `pc += 4` | **the reference skips it** |
| `mfhid2`/`oris 0x100F`/`mthid2` | `ctx->hid2` | real state |
| `mtdbat3l`/`mtdbat3u` | the same fallback | **the reference skips them** |
| `dcbz_l` | **`ppc_dcbz_l(ctx, ea, cia)`** | **the real model: 512 tags, DCHERR, machine check, 32 bytes zeroed** |

So the body has ONE real part and the port owes it. `tls_platform_lc_dcbz_l()` is `cpu.c:1027`'s
`ppc_dcbz_l` transcribed: 512 tag/valid entries, `HID2[DCHERR]` on a HIT, the machine-check condition
(`first_hit_error && DCHEE && MSR[EE] && MSR[ME]`), and the eager 32-byte zero **of main memory** -
the runner's own choice, kept because the runner is the accepted reference (on hardware the block
goes to the locked cache and main memory is untouched until eviction; a port that modelled the
write-back would read different bytes with no eviction model to converge).

### 17.3 THE TWO DECISIONS: the scratchpad is MAPPED, and the machine check is a NAMED FATAL

**The region.** `0xE0000000 + 64 KiB` is now mapped at its guest address by
`tls_boot_map_regions()`, because the runner maps exactly that range to a dedicated buffer
(`g_locked_cache`, `cpu.h`; `resolve_guest_pointer` in `recomp/replacements.c`) and its `dcbz_l`
writes through `mem_write32`. A model buffer nobody could read at the guest address would make the
same shape untestable; the mapped region is also the precondition item (d) needs. It is NOT part of
MEM1 or MEM2, so the data layer's "all 376 placements in MEM1" rule is untouched.

**The machine check.** Where `ppc_dcbz_l` calls `ppc_take_exception(PPC_EXC_MACHINE_CHECK)`, this
layer calls `tls_platform_halt()` with a named reason - part 1 of the platform model (no exception
delivery) applied rather than re-decided, the same as `OSLoadContext`'s `rfi`. **The retail path
cannot reach it**: `fn_805ED390` is `OSDisableInterrupts(); fn_805ED2C0(); OSRestoreInterrupts()`, and
the check needs `MSR[EE]`. `test_locked_cache()` proves the fatal FIRES (`setjmp`/`longjmp`, the
`platform_test.c` pattern) instead of leaving it as a comment.

**A superset that no compared observable sees, and it is named.** `mtdbat3l`/`mtdbat3u` are modelled
as two registers (`tls_platform_set_dbat3l/3u`) although the runner skips them: "the reference does
not model it" is a fact about the reference, not a licence to discard the guest's write. Nothing
reads the pair yet - there is no `mfdbat3` and no BAT translation in this layer - and that gap is
written where the setters are defined.

### 17.4 THE PROOF: one case kind each, one shared digest, and the check only the test can make

`code_cases.h` grew **two kinds** (25 `TLS_CASE_MEMGET`, 26 `TLS_CASE_LCENABLE`) and
`TLS_CASE_KINDS` went 25 -> 27.

* **MEMGET** reuses the closed closure's seeding (the singleton, the vtables, the item tables, the
  flag byte cold on odd ordinals) and compares a **digest of the 0x1cc-byte context** plus the flag,
  the chain node's three words, and the dispatch log.
* **LCENABLE** has no guest-memory payload at all except the scratchpad, so its compared line is
  **model state plus memory**: HID2, MSR, the valid count and a tag digest on one side, and the
  region's first two words, a word PAST the 512th block, and a digest of the 16 KiB on the other.
  The tag digest loop is SHARED (`tls_case_lc_digest`) with each side's own accessors passed in, so
  the two models cannot disagree about how the state is read - only about what it is.
* The case parameters (`calls` 1 or 2, `msr`, `hid2`) come from three shared functions, and
  **`MSR[EE]` + a second call + no prior `DCHERR` is never emitted**: that triple IS the named fatal,
  and a comparison cannot pay a process exit to compare a line. `test_locked_cache()` pays it once.
* The oracle needed a hook the harness did not have: `s_cpu.external_read/external_write` answer the
  0xE0000000 range out of a 64 KiB buffer, exactly as the executor wires `g_locked_cache`. Without
  it, cpu.c's `ppc_dcbz_l` would zero nothing (an unmapped `mem_write32` warns and returns) and the
  comparison would be against a model that cannot write.

**2 048 cases, 0 differing, on the first run of both kinds.**

### 17.5 Traps measured this session

**(a) A DECOMPILED NAME CAN LIE ABOUT THE BODY, AND THE BODY IS THE SPECIFICATION** (§17.1). The same
lesson as AP-FF's RETARGETs from the other side: there the ADDRESS was wrong for a name, here the
NAME is wrong for a body. The instrument is `port_retail.py` plus the tree's own call sites.

**(b) THE REFERENCE MODELS HALF AN INSTRUCTION SET, SO "THE REFERENCE HANDLES IT" IS A CLAIM PER
INSTRUCTION** (§17.2). `dcbz_l` is modelled exactly; `dcbst`, `mtdbat3l` and `mtdbat3u` are the
instruction fallback, which only advances the pc. A body priced as "the reference does nothing here"
would have thrown away 512 modelled cache operations.

**(c) A `*/` INSIDE A COMMENT'S PROSE ENDS THE COMMENT.** The first draft of the new oracle comment
contained `mem_read*/mem_write*` and the file did not compile: the `*/` closed the block 40 lines
early. It is the same class as AP-FF's "a census is a regex" - a text transform meeting a character
it treats as syntax.

**(d) A POISONED POINTER FIELD IS A HANG, NOT A FAILURE.** The first warm-path test wrote `0xA5` over
the whole field context; the body correctly skips the rebuild, and `town_updateInteractionPoints`
then read `+0x1b0` as a mutex pointer and `OSLockMutex(0xA5A5A5A5)` slept for ever (found with
`gdb` attach + `thread apply all bt`: `OSSleepThread <- OSLockMutex <- town_updateInteractionPoints
<- mem_getAllocSize <- main`). AP-FH's trap (c) - "a test that poisons a word a body reads through is
poison in the wrong place" - one level out: the sentinel belongs in the words the body WRITES, and a
hang in a harness is worse than a failure.

**(e) A FIXTURE TABLE RE-POINTS WHEN THE KIND COUNT CHANGES - and this time the EMITTER was paid
before the failure was read.** The suite failed 20 fixtures with "N word(s) recorded, the kind prints
M" (AP-FB trap (a), seventh occurrence); re-emitting restored all 48. The kind of a fixture index is
`index % TLS_CASE_KINDS`, so every index moves when `KINDS` does - including the ones that still land
on the same kind.

### 17.6 What was refused, what was not placed, and what the layer introduced

**Refused:** the host's `dcbst`/`dcbt` semantics (hints; empty calls, for the same reason `PPCSync` is
one), the machine-check ARM in the comparison (a named fatal, proven once by the test instead), and
`mem_getAllocSize`'s 174 `(void)` declarations (inert; the one real call site agrees with the body).

**Not placed:** nothing. `NEWLY undefined: 0`, and **no data symbols** - both bodies read only
symbols the data layer already had (`lbl_8087EF08`, `lbl_807C709C`, `lbl_807C7090`, the two vtables,
the two item tables), so the census did not move: **`603 = 376 + 224 + 3`**, fixed point
`449C4E26…`.

**Introduced and supplied:** the locked-cache model (`tls_platform_lc_dcbz_l` + the tag accessors +
`tls_platform_lc_reset`), the two hint calls, the DBAT3 pair, the scratchpad mapping, and one case
hook (`s_cpu.external_read/external_write`) in the oracle.

**Introduced as a mechanism:** a compared field that is NOT guest memory. The other 27 kinds read
words a body wrote; LCENABLE's subject is a model register, so the two programs publish their state
into four guest words before the report, and the digest that condenses the 512 tags is one shared
loop. The next body whose output is a register rather than a store has the shape now.

### 17.7 A FOUR-SESSION-OLD REFUSAL WAS FALSE — `fn_800D6898` is ONE body, not a chain

The brief has carried `fn_800D6898` (0.290 %, the #2 body by share) as **REFUSED** since AP-FB with the
sentence "its three callees are not among the 177 and are **not native-callable** —
`fn_80616400`/`fn_80616430`/`fn_806163B0` are inside `src/`'s `asm` blocks". Re-price it, one command
each:

```
python tools/port_retail.py 0x800D6898 272 --follow
  callees, resolved: 0x80616400 fn_80616400 / 0x80616430 fn_80616430 / 0x806163B0 fn_806163B0
grep -n 'fn_806163B0|fn_80616400|fn_80616430' src/GXTexture.c
  25: void *fn_80616400(const void *obj);     94: void *fn_80616400(const void *obj)  { ... }
  28: u32   fn_80616430(const void *obj);    109: u32   fn_80616430(const void *obj)  { ... }
  22: u32   fn_806163B0(const void *p);       69: u32   fn_806163B0(const void *p)    { ... }
nm build/port_be/GXTexture.o
  000000000000004e T fn_806163B0     0000000000000076 T fn_80616400     00000000000000a9 T fn_80616430
```

**All three are C bodies in `src/GXTexture.c`, a COMPILED unit, and all three are already DEFINED in the
990 tree's own object** (`GXTexture.c` is not in `port/exclude.txt`). The retail's sizes agree
(`symbols.map`: 0x806163B0 = 12 B, 0x80616400 = 8 B, 0x80616430 = 12 B), so they are three tiny
accessors the port BORROWS, exactly as it borrows `OSArena.c`'s four getters (§14.1). So the closure is
**1 body / 272 PPC bytes** and the refusal was a claim about `asm` blocks that are C.

That is the project's own rule arriving at its own note — **"a REFUSED header note is a standing defect
— re-price it"** - and it moves `fn_800D6898` from "second refusal" to **the cheapest remaining body of
weight: 0.290 % for one body and one case kind**, ahead of the 25-body head. Its `port_chain.py` line
even prints the three as "OUTSIDE `src`'s asm bodies ... check the link's undefined list before pricing
them as work", which is the tool telling the reader exactly this and the brief not listening.

**Not landed in AP-FJ**: it is a body of its own with its own case kind and its own two readings, and
this batch's subject was the two decisions above. It is the next session's first job, with a price that
is now 1/25th of the head's.
---

## 18. AP-FK (BATCH 9): THE RE-PRICED BODY LANDS — `fn_800D6898`, one transliteration, and a SIGNED MODULUS that writes before its own table

AP-FJ re-priced this body from "REFUSED, a 4-body chain" to **1 body / 272 PPC bytes** (§17.7). This
batch pays it, and the body turned out to have a property nothing in the brief had noticed: the
`divw`/`mullw`/`subf` that chooses the table slot is **signed**, so a negative argument writes
*below* the table and returns a record pointer *before* the container.

```
python tools/port_platform.py
    platform layer: 5/5 unit(s) compile
    code layer: 14/14 unit(s) compile
    ===  91 passed, 0 failed ===   ===  49 passed, 0 failed ===   === 345 passed, 0 failed ===
    link: 221 undefined reference occurrence(s), 166 distinct
      CALLED (needs CODE): 165   A 161 / B 1 / C 2 / D 1
      REFERENCE-ONLY (DATA): 0   absent 1
    baseline 228 = RESOLVED 62 + still-missing 166
      NEWLY undefined: 0
python tools/port_code_check.py   -> cases compared: 2048 ; differing: 0      (28 kinds, was 27)
python tools/port_code_proto.py   -> 32 implemented = 32 defined + 0 ; 24 call sites = 18 compatible + 6 refused
python tools/port_boot_order.py   -> 166 missing, READY 158 / BLOCKED 3, share 0.488 %
python tools/port_defsym.py       -> census 603 = placed 376 + CODE 224 + unresolved 3  (449C4E26, unchanged)
python tools/port_chain.py fn_800D6898 -> 0 bodies to write (and the three callees read as native)
python tools/port_build.py --be   -> 990/990, 8 excluded
```

**No runner byte moved** (`A305A6E7…` / `21DD1C9A…`), so no gate is owed.

### 18.1 The body, and the three accessors it BORROWS

```
u32 fn_800D6898(void* self, void* obj, u32 index)        retail 0x800D6898, 68 instructions
    r30 = fn_80616400(obj)      the CLASS word (obj+0x14)
    r29 = fn_80616430(obj)      ONE bit (obj+0x1f & 1)
    r3  = fn_806163B0(obj)      the KEY: ((obj[0xc] & 0xFFFFFF) << 5)
    n   = self[0x8]             a SIGNED count
    search self[0x18C + 4i] for the key, i < n   ->  r6 = i, or r6 = index % n and the key is WRITTEN there
    (unsigned)(r30 - 8) <= 2    -> return 0                    (classes 8, 9, 10)
    r30 == 6                    -> return self + 16*r6 + (r29 ? 0x10C : 0x0C)
    otherwise                   -> return self + 16*r6 + (r29 ? 0x0C  : 0x8C)
```

The three callees are `src/GXTexture.c`'s C bodies, already `T` in `build/port_be/GXTexture.o`, so the
port calls them (the `OSArena.c` pattern). **The oracle does not** - it reads the same three words
itself - so the 2 048-case comparison proves the tree's accessors as well as this body. That is the
only place in the code layer where the port's second reading covers a TREE body.

### 18.2 THE SIGNED MODULUS WRITES BEFORE THE TABLE, AND RETURNS BEFORE THE CONTAINER

`divw r0, r28, r5 ; mullw r0, r0, r5 ; subf r6, r0, r28` is C's `%` on a **signed** dividend, so the
remainder carries the dividend's sign: for `index = 0x9E3779B1` (a negative `s32`) and `n = 2` the
slot is **-1**, and the body then

* writes the key at `self + 0x18C + 4*(-1)` = `self + 0x188` - four bytes **before** the table, still
  inside the container, and
* returns `self + 16*(-1) + 0x0C` = `self - 4` - **before the container**, which is a perfectly
  ordinary pointer value and a perfectly ordinary thing for the retail to compute from a caller that
  only ever passes a small non-negative index.

`0x800D6954`'s `slwi r0, r6, 4` has no clamp and neither does the write. Measured in the compared
output (`index 55`): the window word at `+0x188` holds the key and `ret` is `self - 4`.

**That decided the report's shape.** The compared window is **fifteen words** (`+0x170 .. +0x1A8`),
not the eight table entries: with `n <= 8` the slot lies in `(-n, n)`, so half the writes land below
`+0x18C`. A window of the table alone would have compared `ret` and *nothing else* about the write.
Fifteen is also the largest window a fixture row can hold (`fixture.bits[16]`, one of them the
return), which is why it is 15 and not 16.

### 18.3 `cmplwi` IS UNSIGNED, SO A CLASS BELOW 8 DOES NOT TAKE THE EARLY RETURN

`subi r0, r30, 8 ; cmplwi r0, 2 ; ble` compares **unsigned**: a class of 0 gives `0 - 8 = 0xFFFFFFF8`,
which is greater than 2, so classes 0..7 fall through to the record-pointer arms. Only 8, 9 and 10
return 0. A "reasonable" signed re-derivation returns 0 for every class below 8 and **passes every
case except that one** - which is exactly what the case generator now drives (`cls = 0` is one of its
four class shapes) and what the test states:

```
ok(r == TLS_CASE_DEPTH + 3u * 16u + 0x8Cu,
   "a class BELOW 8 does NOT take the early return (cmplwi is UNSIGNED)");
```

**The FIRST version of that check asserted +0x0C and failed**, because the flag was 0 at that point in
the test (so a non-6 class is `+0x8C`) - the test's own expectation was the defect, not the body. It
is the cheapest kind of failure and it is recorded because it was mine.

### 18.4 Traps measured this session

**(a) A MODULUS ON A SIGNED NEGATIVE DIVIDEND LANDS OUTSIDE ITS TABLE.** `arg % n` is negative for a
negative `arg`, so the slot write precedes the table and the returned record pointer precedes the
container (§18.2). A case set that only ever passes small positive indices cannot see it, and a
report window sized to the table cannot compare it.

**(b) AN ORDINAL-RANGE REPORT ARM CATCHES EVERY NEW KIND ABOVE ITS BOUND.** `tls_case_report`'s
`if (fn >= TLS_CASE_DTOR)` branch ends in a TEXALLOC `else`, so the new kind (ordinal 27) printed
`cache=… pay=… dig=…` - **and both sides agreed, so `differing: 0` did not notice**. The arm now
carries `fn != TLS_CASE_DEPTHGET`. This is AP-FF's trap (c) in a different costume: a report that
cannot describe its kind does not fail, it compares the wrong thing; the instrument that caught it
was READING the emitted line, not the comparison.

**(c) A DECOMPILED C CALLER CAN LOSE ITS ARGUMENTS.** `port_code_proto.py` finds **two real C call
sites** in a COMPILED unit - `game_depth.c:211 void fn_800D6A80(void) { fn_800D6898(); }` and line
218's twin - calling a three-parameter body with **zero arguments**. They are bucketed REFUSED (the
arguments are absent from the source: AP-FA's refusal #3, the same as `vec3_dot`'s `PSVECDotProduct()`),
and they are the mirror image of `mem_getAllocSize`'s 174 inert declarations: there the DECLARATION
lied, here the CALL does. `24 = 18 + 6 refused` is the honest census.

**(d) A FIXTURE ROW HOLDS SIXTEEN WORDS** (`fixture.bits[16]`, `{ index, words, bits }`), so a kind
whose line is `ret + N words` can only be fixtured for `N <= 15`. The window in §18.2 was 16 for one
run and the fixture path would have written past the struct; 15 is the boundary and the reason.

### 18.5 What was refused, what was not placed, and what the layer introduced

**Refused:** repairing `fn_800D6A80`/`fn_800D6B5C`'s argument-less call sites - the arguments are not
in the source, so a repair is an invention (AP-FA refusal #3). The division-by-zero arm is a NAMED
FATAL (`tls_platform_halt`), because the guest would take a program exception and this layer delivers
none; the case set never drives it and `test_depth_lookup()` proves it fires.

**Not placed:** nothing. `NEWLY undefined: 0`, and **no data symbols** - the depth container is the
case generator's scratch (0x8170B800), not a guest global - so the census did not move:
**`603 = 376 + 224 + 3`**, fixed point `449C4E26…`.

**Introduced and supplied:** `port/code/depth.c` (the body, and the three `extern` declarations of the
BORROWED accessors - not in `tls_guest_api.h`, for `OSArena.c`'s reason), the three harness-only
transcriptions in `port/platform/test_guest_stubs.c` (the tests have no 990 objects; the PORT links
the tree's own), the depth case kind, and the fifteen-word compared window.

---

## 19. AP-FL (BATCH 10): THE HEAD'S CLOSURE'S THREE LEAVES — 272 bytes worth more than the whole remaining queue

Three bodies, **272 PPC bytes**, **0.958 % of the measured timeline** - and **the entire remaining
166-symbol queue is 0.488 %**. That is the batch's headline and it is a correction to the ranking,
not a decoration: `port_code_price.py` ranks the LINK's undefined set, and none of these three is in
it (they are called only from `asm` bodies, so no compiled unit ever names them). The closure
pricer sees them; the price list cannot.

```
python tools/port_platform.py
    platform layer: 5/5 unit(s) compile
    code layer: 15/15 unit(s) compile
    ===  91 passed, 0 failed ===   ===  49 passed, 0 failed ===   === 361 passed, 0 failed ===
    link: 221 undefined reference occurrence(s), 166 distinct
      CALLED (needs CODE): 165   A 161 / B 1 / C 2 / D 1
      REFERENCE-ONLY (DATA): 0   absent 1
    baseline 228 = RESOLVED 62 + still-missing 166
      NEWLY undefined: 0
python tools/port_code_check.py   -> cases compared: 2048 ; differing: 0      (31 kinds, was 28)
python tools/port_code_proto.py   -> 35 implemented = 35 defined + 0 ; 24 call sites = 18 + 6 refused
python tools/port_boot_order.py   -> 166 missing, READY 158 / BLOCKED 3, share 0.488 %  (UNCHANGED)
python tools/port_defsym.py       -> census 604 = placed 377 + CODE 224 + unresolved 3
python tools/port_chain.py atn_HUD_projectWorldPoints -> 19 bodies / 8 760 B   (was 22 / 9 032)
python tools/port_build.py --be   -> 990/990, 8 excluded
```

**No runner byte moved** (`A305A6E7…` / `21DD1C9A…`), so no gate is owed.

| body | PPC bytes | share | retail | what it is |
|---|---|---|---|---|
| `PSMTXConcat` | 204 | **0.729 %** | 0x805F89F0 | the affine product, 24 paired-single multiply-adds over two 12-word matrices |
| `atn_Matrix_copy` | 52 | 0.143 % | 0x8008CD1C | six `psq_l` then six `psq_st` |
| `atn_Matrix_concat` | 16 | 0.086 % | 0x8008CD50 | three `or`s and a TAIL `b PSMTXConcat` with r3/r5 rotated |

### 19.1 THE ROTATION IS THE BODY

`atn_Matrix_concat` is four instructions and three of them permute the arguments:

```
or r0, r3, r3      r0 = arg1
or r3, r5, r5      r3 = arg3   <- the THIRD argument becomes PSMTXConcat's first matrix
or r5, r0, r0      r5 = arg1   <- the FIRST argument becomes the output
b  PSMTXConcat
```

so `atn_Matrix_concat(ab, b, a)` IS `PSMTXConcat(a, b, ab)`, and a "natural"
`atn_Matrix_concat(a, b, ab)` compiles, links, runs and is wrong on all twelve words. **The body is
the specification and the name is not**: the tree declares `extern void atn_Matrix_concat(void);`, so
the only evidence for the slots is the instruction stream plus a caller. `src/game_compass.c`'s two
call sites are the caller: `r3 = r1+0xa0` (a stack SCRATCH matrix), `r4` and `r5 = r26+0x60` the two
operands, and then `addi r4, r1, 0xa0 / bl atn_Matrix_copy` - i.e. the result is read back out of
**r3**, which is only true under the rotation.

The same reading settles `atn_Matrix_copy`, whose body reads r4 and writes r3: the decomp's `(void)`
declarations say nothing, and `src/game_audio_env_echo.c` builds the source in r4 and passes the
object's field in r3, so the FIRST slot is the destination.

### 19.2 `lbl_8087E7B8` IS A PAIR, AND THE `lis`/`addi` PAIR IS NOT ITS HIGH HALF

`PSMTXConcat` loads one constant: `psq_l f31, 0(r6)` where `lis r6,-32632` + `addi r6,r6,-6216`.
`-32632` is **0x8088** as a u16 (not 0x8078 - the value is negative and the high half is
0x8088), so the address is 0x8087E7B8 and the two image words there are `0x00000000, 0x3F800000`,
i.e. **{0.0, 1.0}**. The three `ps_madds1 fN, f31, fM, fB` steps broadcast **f31's odd element** and
add `fM.ps1` to the odd half only - the affine "1" - so a `tls_bc(1.0f)` re-derivation (both halves
1.0) would corrupt the even half of three of the twelve output words. The port writes
`tls_ps_madds1(f31, ...)` with f31 loaded by `tls_psq_load(&lbl_8087E7B8, 0, 0)`, and the test
asserts the pair's own two words.

### 19.3 THE ADDRESSES ARE DERIVED FROM THE INSTRUCTION STREAM, BECAUSE THE MAP HAS NONE

`build/symbols.map` carries **no** `PSMTX*` or `atn_Matrix_*` entry (it has `OSGetTime` and
`DCZeroRange`, so this is a gap in the retail map and not a parse failure). The three functions were
located in `chunk_0034_text1_8008C1C0.c` by their own bytes: the `b 0x805F89F0` at 0x8008CD5C is
`atn_Matrix_concat`, the two 13-instruction copy bodies end immediately below it, and `PSMTXConcat`
is the 51-instruction body at 0x805F89F0 that the branch targets. Both readings then agree
instruction for instruction, and **both copies of the copy body are the same 13 instructions** -
which is how the three addresses were pinned without a table.

**`atn_Matrix_copy_2` (0x8008CCE8, 52 B) is REFUSED with its price: 0.002 % of the timeline**
(3 213 samples against `atn_Matrix_copy`'s 200 304). It is the same 13 instructions as the body
landed, and it is not in the head's closure - landing it would double a case kind for a third of one
hundredth of a percent. `PSMTXConcatArray` (392 B) is **0.000 %** and refused for the same reason.

### 19.4 THE TRAP: THE SEEDING ARM SAT BELOW AN ORDINAL-RANGE ARM, AND `differing: 0` DID NOT NOTICE

The first run of this batch compared **stale memory on both sides and passed**:

```
0028 28 00000000 41456D7E ...        (non-zero: leftovers of the previous case's MTXQUAT)
0029 29 00000000 00000000 ...        (twelve ZEROS: the block happened to be zero)
```

`tls_case_write`'s arms are ordered, and `if (fn >= TLS_CASE_DTOR)` **catches every ordinal above
17** - so the new kinds (28, 29, 30) ran the destructor closure's seeding and `return`ed before
reaching the matrix arm placed below it. The operands were never written; both programs read whatever
the previous case left; the two lines matched; `differing: 0`. The instrument that caught it was
**READING THE EMITTED LINES** - exactly the one AP-FF trap (c) and AP-FK trap (b) prescribe, and this
is the same class in the WRITE arm rather than the REPORT arm. The arm now sits above the range, with
the measurement written beside it.

**The same shape was one line away in two more places, and both were fixed structurally rather than
patched:**

1. `tls_case_report`'s closure arm was `fn >= TLS_CASE_DTOR && fn != TLS_CASE_DEPTHGET` - an OPEN
   range with an exception list, i.e. AP-FK trap (b) waiting for the next kind. It is now the CLOSED
   interval **`fn >= TLS_CASE_DTOR && fn <= TLS_CASE_TEXALLOC`**: a kind added above `TEXALLOC`
   cannot inherit the closure's `else` by existing.
2. The ORACLE's driver had the same open range (`fn >= TLS_CASE_DESTROY` as its last branch), so a
   kind added above `DESTROY` would have silently run `fn_80084E78` instead of its own body. The
   three new kinds are matched BEFORE that branch, with the reason written there.

### 19.5 THE CENSUS READ A COMMENT AS A CALL SITE

`port_code_proto.py`'s first run over these three bodies read **`25 call sites = 18 + 7 refused`**,
and the seventh was:

```
call PSMTX.c:14  /* Function 3: PSMTXConcat (PSMTXConcat) */   -> REFUSED: the unit has no visible prototype
```

- a **comment**. `src/PSMTX.c`'s real declaration is `asm void PSMTXConcat(...)`, and `asm` is not a
type, so the unit has no parsed prototype; but the verdict was about prose. The scanner now blanks
every comment **while preserving the newline structure** (so every `file:line` a verdict quotes still
points where a reader would look), and the census is back to **`24 = 18 compatible + 6 refused`**.
This is `port_chain.py`'s AP-FD trap (g) - a census over a raw file reads prose as code - in its
other direction: there the hole HID a definition, here it INVENTED a call site.

### 19.6 THE TEST'S OWN EXPECTATION WAS WRONG - THE SECOND BATCH RUNNING

`test_matrix_leaves()` checks the translation column of `a * b` at word offsets 3, 7 and 11. The
first version asserted `33.0` at offset **28**, which is word **7** - the middle term, 22. The body
was right and the check failed, exactly as AP-FK §18.3 records for `cmplwi`. It is worth writing
down twice because the shape recurs: **a new test's first failure is more often the test than the
body, and the way to tell is to compute the expectation by hand from the operands, not from the
implementation.**

### 19.7 What was refused, what was not placed, and what the layer introduced

**Refused (measured):** `atn_Matrix_copy_2` (**52 B / 0.002 %**) and `PSMTXConcatArray`
(**392 B / 0.000 %**) - both implementable from the bodies already landed and both worth less than
the noise; the thirteen `ps_madds1`-free "simplifications" of `PSMTXConcat` (any of them changes the
affine term); and repairing the tree's `(void)` declarations for the three symbols (12+13+4
inert declarations, and `asm` prototypes that no transform may edit - `src/` is read-only).

**Not placed:** nothing. `NEWLY undefined: 0` after the data layer ran.

**Introduced and supplied: ONE data symbol** - `lbl_8087E7B8` (the {0.0, 1.0} pair), `lbl_<ADDR>` so
the data layer places it by name. The first link after the bodies landed printed it as its own
`NEWLY undefined (1)` line; the data layer then read **`census 604 = placed 377 + 224 + 3`** (was
603 = 376 + 224 + 3; **356 `lbl_*` + 12 `<name>_<ADDR>` = 368 from the name, 9 from the map, 12
suffix cross-checks agree, all 377 inside MEM1**) and two consecutive runs produced a
**byte-identical** `build/defsym_args.rsp` (`3FEC3EE3…`). AP-FG's trap (b) applies in full:
`port/defsym_extra.txt` gained the entry, because the fixed point lives in a **gitignored**
`build/`, and a symbol the port introduced is in neither link list.

**Introduced as a mechanism: `port_code_check.py --write-fixtures`.** The fixture table was a manual
paste every batch (AP-FF trap (d) is the paste going wrong), so the emitter now rewrites
`s_fixture[]` in `port/code/code_test.c` in place between its own two markers, and **re-running it is
a no-op** (measured: second run prints `already current`). The table went **51 rows / 17 kinds ->
60 rows / 20 kinds**, and the tracked test's vectors **345 -> 361** (9 fixtures + 7 matrix checks).

**And the batch's own accounting, stated as the rule requires:** 272 PPC bytes, three bodies, one
data symbol, two instrument fixes (`--write-fixtures`; the comment-blind prototype census), one
structural fix (the closed report interval) - against **0.958 %** of the accepted timeline, which is
**1.96x the entire remaining 166-symbol queue's 0.488 %**.

---

## 20. AP-FM (BATCH 11): THE ARRAY WALKER - 116 bytes for 0.480 %, and TWO OF THE BATCH'S OWN INSTRUMENTS WERE WRONG BEFORE THE BODY WAS

`fn_8009A490` is the best bytes-per-share body left in the whole project: **0.480 % of the accepted
timeline in 116 PPC bytes**, which is 3.7x the ratio of the closure's root and 4x the ratio of the
next leaf. It is the second leaf of `atn_HUD_projectWorldPoints`'s closure taken by **`port_chain.py`
rather than by the share ranking** - it is called only from `asm` bodies, so it is not in the link's
undefined set and `port_code_price.py` cannot see it at all (AP-FL's lesson, now applied twice).

```
python tools/port_platform.py
    platform layer: 5/5 unit(s) compile
    code layer: 16/16 unit(s) compile
    ===  91 passed, 0 failed ===   ===  49 passed, 0 failed ===   === 371 passed, 0 failed ===
    link: 221 undefined reference occurrence(s), 166 distinct
      CALLED (needs CODE): 165   A 161 / B 1 / C 2 / D 1
      REFERENCE-ONLY (DATA): 0   absent 1
    baseline 228 = RESOLVED 62 + still-missing 166
      NEWLY undefined: 0
python tools/port_code_check.py   -> cases compared: 2048 ; differing: 0      (32 kinds, was 31)
python tools/port_code_proto.py   -> 36 implemented = 36 defined + 0 ; 24 call sites = 18 + 6 refused
python tools/port_boot_order.py   -> 166 missing, READY 158 / BLOCKED 3, share 0.488 %  (UNCHANGED)
python tools/port_defsym.py       -> census 604 = 377 + 224 + 3   (3FEC3EE3..., two runs byte-identical)
python tools/port_chain.py fn_8009A490                -> 0 bodies to write
python tools/port_chain.py atn_HUD_projectWorldPoints -> 18 bodies / 8 644 B   (was 19 / 8 760)
python tools/port_build.py --be   -> 990/990, 8 excluded
```

**No runner byte moved** (`A305A6E7...` / `21DD1C9A...`), so no gate is owed.

| body | PPC bytes | share | retail | what it is |
|---|---|---|---|---|
| `fn_8009A490` | 116 | **0.480 %** | 0x8009A490 | 29 instructions: `out[i] = parent * (B[i] * A[i])`, two `bl PSMTXConcat` per iteration |

**THE IDENTITY DOES NOT MOVE, AND THE CLOSURE PRICE DOES** - the same shape as AP-FL, one body
deep: `228 = RESOLVED 62 + 166`, `READY 158 / BLOCKED 3` and the share are byte-identical to AP-FL
because the body is reachable only through `asm` call sites; the numbers that CAN see it are
`port_chain.py` (**19 / 8 760 -> 18 / 8 644**, exactly the 116 bytes), `port_code_proto.py`
(**35 -> 36** implemented) and the tracked test (**361 -> 371** vectors).

### 20.1 The five slots come from the instruction stream PLUS the one caller

The tree declares `extern void fn_8009A490(void);` in 30 units and never calls it from C, so - as
with AP-FL's `atn_Matrix_concat` - the declaration says nothing about the slots. They are read out of
the body (`or r27, r3, r3` .. `or r29, r7, r7`) and out of the one retail caller,
`src/game_compass.c:543`, inside `atn_Model_updateMatrices`:

```
    addi r3, r31, 0x30 / bl area_getAreaId
    mr   r6, r3                       <- the COUNT is an AREA ID
    mr   r4, r24 / mr r5, r28
    addi r7, r26, 0x60                <- ONE parent matrix
    lis  r3, 0xe000                   <- 0xE0000000, the LOCKED L1 SCRATCHPAD
    bl   fn_8009A490
```

so the body is `out[i] = parent * (B[i] * A[i])` for i < count, with `out` advanced per matrix,
`a`/`b` advanced per matrix, and the parent FIXED. The two properties a re-derivation gets wrong are
both in that line: the FIRST `bl PSMTXConcat` is `(r3, r4, r5) = (r30, r31, r27)`, i.e. **B before
A**, and the second is `(r29, r27, r27)`, i.e. **the parent on the LEFT of the product it just
wrote**. `test_focus_matrices()` states both as hand-computed numbers: with
`parent = R + t(100,200,300)`, `a0 = 2I + t(10,20,30)`, `b0 = I + t(1,2,3)` the translation column of
`out[0]` is **(122, 189, 333)**, while the swapped source order reads (124, 188, 336) and the
right-side parent reads (211, 422, 633).

### 20.2 THE LOOP IS TEST-FIRST, AND THE COUNT IS NOT CLAMPED

`b 0x8009A4E8` jumps PAST the body to `cmpwi r28, 0`, so **count 0 writes nothing** - and a do-while,
the natural C spelling of a loop whose counter is decremented at the bottom, writes one matrix too
many. That is why the destination is compared as a THREE-matrix array (36 words) with the whole array
poisoned: the two interesting extremes (`count 0` = nothing written, `count 3` = all of it) and every
state between them are visible as words, not as an absence.

**`cmpwi`/`bne` on a count of `0xFF......` does not clamp it.** The retail's only caller passes an
area id, so a negative r6 never happens - but nothing in the body stops it, and the port keeps the
body. That is the same class as AP-FK's signed modulus: a property of the instruction stream that no
"reasonable input" reveals. `tls_case_focus_count()` drives 0..3 and deliberately NOT a negative,
because a negative count is not a failing case, it is a 4-billion-iteration walk into whatever
follows the destination.

### 20.3 THE COMPARISON: 36 WORDS, AND WHY THE WINDOW CANNOT BE ONE MATRIX

The body writes `count` matrices; the compared region is THREE. Two consequences, both deliberate:

* a matrix the body does not write stays `0xA5A5A5A5` on BOTH sides, so "one matrix too few" and
  "one matrix too many" are differing words rather than a shorter line;
* the line is 36 words, which is **more than a fixture row holds** (`fixture.bits[16]`, one of them
  the return), so `TLS_CASE_FOCUSMV` is on the fixture emitter's skip list with that reason written
  at the skip, and its bit-exact proof is the tracked test's `test_focus_matrices()`. That is AP-FF
  trap (c) applied in advance rather than discovered: a fixture that claims to cover a kind it
  cannot describe is worse than no fixture.

**The emitted line was read before the comparison was believed** (AP-FF (c), AP-FK (b), AP-FL's
write arm): `0031` (count 0) is thirty-six `A5A5A5A5`; `0063` (count 1) is twelve words and
twenty-four poison; `0095` (count 2) is twenty-four and twelve; `0127` (count 3) is thirty-six
written; `0159` is count 0 again. The four shapes are four different lengths of written prefix, which
is exactly what the count is supposed to control.

### 20.4 Traps measured this session

**(YY) A NEW TEST'S FIRST FAILURE IS MORE OFTEN THE TEST - THIRD AND FOURTH OCCURRENCES, AND BOTH
IN ONE BATCH.** (i) The expectation composed `ref_mtx_concat(as[k], bs[k])` (A * B) where the body
computes **B * A** - the very register-order question the body was landed for - so six checks failed
while the body was right; the tell was that the body's own translation triple `(122, 189, 333)`
matched the hand computation while `words_differ` disagreed, i.e. READ THE VALUES, not the verdict.
(ii) `focus_poisoned()` counted the words that were **NOT** poison, which inverted all four of its
checks: "writes every word" read `36 != 0` and "count 0 writes nothing" read `36 != 36`... and the
printed count `36` next to a fully-written array is what identified it. A predicate that answers the
other question is a new sub-shape of AP-XX, and it is cheap: the instrument was one line.
AP-FK section 18.3 and AP-FL section 19.6 are the same letter; this batch is why it is worth writing
down twice.

**(ZZ) THE THIRD OPEN ORDINAL RANGE WAS IN THE ORACLE'S DRIVER.** AP-FL closed the report arm's
interval (`DTOR .. TEXALLOC`) and fixed the write arm's ordering; AP-FM found the driver's
`else if (fn >= TLS_CASE_DESTROY)` - which would have run `fn_80084E78` for ordinal 31 - and closed
it to the pair (`DESTROY`, `RELEASE`). Its final `else` used to run `PSVECMag` for **any** kind
without an arm, so a kind whose probe arm was also missing could agree `ret == 0` on both sides; it
now prints `ORACLE: no arm for kind N` and exits 2. **All three ordinal ranges in the harness are now
closed**, which is the structural fix rather than the exception list AP-FK used.

**(AAA) A `bc` SENSE BIT APPEARS IN THE BODY AND WAS DECODED FROM THE EMITTER, NOT FROM THE
MNEMONIC.** The loop's exit is rendered `bc 4, 2, 0x8009A4B8`, which reads like `ble`; `BO` bit 3 is
the sense bit (AP-FG trap (a)), so it is `bne`, which is what the `src` block says. The emitter's own
`branch_condition` (`cr_ok = ((bo >> 3) & 1) ? set : !set`) settles it.

### 20.5 What was refused, what was not placed, and what the layer introduced

**Refused (measured):** driving a NEGATIVE count (a 4-billion-iteration walk, not a case - the
comparison cannot pay a timeout for it), and a fixture row for this kind (36 words > 15; the tracked
test carries it instead). `fn_8009A504` (128 B, 0.059 %), the per-index sibling in the same unit, is
**not refused but priced**: it is the same shape with an index indirection, and it is worth a
fraction of this batch.

**Not placed: nothing.** `NEWLY undefined: 0`, and **no data symbols** - the body reads no global, so
the data layer did not move: **`604 = 377 + 224 + 3`**, fixed point `3FEC3EE3...`, two consecutive
runs byte-identical.

**Introduced and supplied: `port/code/focus.c`** (the body), one prototype in `tls_guest_api.h`, the
case kind, the 36-word compared window, and `test_focus_matrices()` as a third reading. **Introduced
as a mechanism:** nothing new - `--write-fixtures` (AP-FL) paid for itself on the first run, and the
batch's two instrument fixes are the closed driver range and the loud default.

### 20.6 THE CLOSURE'S REMAINING LEAVES ARE PRICED, AND THE ONE-BODY TIER IS FINISHED

`fn_8009A490` was the last leaf of this closure that was both cheap and self-contained. The
measurement that says so is two commands, run at the end of the session because that is when the NEXT
batch's price should exist:

```
python tools/port_chain.py atn_Lockon_updateTargetTextures  -> 3 bodies / 1 940 B  (+5 outside src)
python tools/port_chain.py atn_Model_updateMatrices         -> 14 bodies / 6 228 B (+10 outside src)
```

The first is the cheaper of the two and is **a whole batch at AP-FG's scale, not a tail**: it owns
`mem_alloc` (440 B) and `fn_800832AC` (872 B). And the one symbol in it that looked like a decision is
not one - `atn_LH_Texture_destructAndFree` is `T` in `build/port_be/game_depth.o` (a C body in
`src/game_depth.c`, the unit AP-FK borrowed its three accessors from), so it is BORROWED the way
`OSArena.c`'s getters are, with a transcription in `test_guest_stubs.c` for the harnesses that have no
990 objects; `abort` inside that closure is the standing named fatal of section 14.2. The second leaf
is two or three sessions of work and now starts from four native bodies (`fn_8009A490`,
`atn_Matrix_concat`, `atn_Matrix_copy`, `PSMTXConcat`).

**That is the shape to carry forward: a closure leaf is a BATCH when its closure is one body and a
PROJECT when it is fourteen. `port_chain.py` is the instrument that answers it, and the share ranking
cannot.**


---

## 21. AP-FN (BATCH 12): THE FIELD CONTEXT'S ALLOCATOR - 872 PPC bytes, a MECHANICAL two-readings check, and a case set that never reached an arm

`fn_800832AC` is the body **`mem_alloc` dispatches into** and therefore the first of the two bodies
`atn_HUD_projectWorldPoints`'s closure's ROOT (`atn_Lockon_updateTargetTextures`) needs. It is also
the first body in this layer whose two readings were compared by a PROGRAM rather than by an eye.

```
python tools/port_platform.py
    platform layer: 5/5 unit(s) compile
    code layer: 16/16 unit(s) compile
    ===  91 passed, 0 failed ===   ===  49 passed, 0 failed ===   === 386 passed, 0 failed ===
    link: 221 undefined reference occurrence(s), 166 distinct
      CALLED (needs CODE): 165   A 161 / B 1 / C 2 / D 1
      REFERENCE-ONLY (DATA): 0   absent 1
    baseline 228 = RESOLVED 62 + still-missing 166
      NEWLY undefined: 0
python tools/port_code_check.py   -> cases compared: 2048 ; differing: 0      (33 kinds, was 32)
python tools/port_code_proto.py   -> 37 implemented = 37 defined + 0 ; 24 call sites = 18 + 6 refused
python tools/port_boot_order.py   -> 166 missing, READY 158 / BLOCKED 3, share 0.488 %  (UNCHANGED)
python tools/port_defsym.py       -> census 604 = 377 + 224 + 3   (3FEC3EE3..., unchanged)
python tools/port_chain.py fn_800832AC                -> 0 bodies to write
python tools/port_chain.py mem_alloc                  -> 1 body / 440 B   (was 2 / 1 312)
python tools/port_chain.py atn_Lockon_updateTargetTextures -> 2 bodies / 1 068 B (was 3 / 1 940)
python tools/port_build.py --be   -> 990/990, 8 excluded
```

**No runner byte moved** (`A305A6E7...` / `21DD1C9A...`), so no gate is owed. **No data symbol** was
introduced: the body reads `lbl_807320F4` (already placed) and the container vtables are the case's
own scratch.

### 21.1 A MECHANICAL DIFF OF THE TWO READINGS

`build/asm_diff.py` canonicalises the `asm` block against the retail rendering - numbers to decimal,
`mr` -> `or`, `subi` -> `addi -imm`, the six condition mnemonics to `bc BO, BI, <absolute target>`
computed from the `src` label's OWN offset, and `bl <name>` to its address - and prints the positions
where they differ. For this body: **src 218 instructions / 872 bytes, retail 218, DIFFERENCES: 0**.
That is a stronger statement than the eye passes the earlier batches made, it is reusable (the next
two bodies in this closure are 110 and 157 instructions), and it was built because a 218-instruction
"both readings agree" written by hand is a claim rather than a measurement (AP-EG's rule that a
census is a regex, one level out: an eye is a regex too).

### 21.2 WHAT THE BODY IS, AND WHY THE ORDER IS THE SUBJECT

The field context's `malloc`, called as `fn_800832AC(ctx, request, ctx[4], kind)` after `mem_alloc`
has built the singleton. It takes the object's own mutex (`+0x1b0` non-zero means one is embedded at
`+0x1b4`) and then asks sub-containers until one answers non-zero:

| input | what it does |
|---|---|
| `kind == 0xd` | the `+0x168` container ALONE, its value returned |
| `kind == 0xe` | the `+0x180` container alone |
| mode word `= self[0] == 0` | `+0x38` (if `request <= 0x60` and `self[0x3c]`), then `+0xc8` (if `request <= 0x40` and `self[0xcc]`), then `+0x138`, `+0x150`, `+0x168` |
| mode word `== 1` | `+0xc8` (same two conditions), then `+0x150`, `+0x168` |
| mode word neither | straight to `+0x150`, `+0x168` |
| `kind == 0x9` | the `+0x198` container alone |

**The order is not the offset order, and the two modes have different orders.** `+0x138` is tried
before `+0x150` only in mode 0; the small pair is `+0x38`/`+0xc8` in mode 0 but `+0xc8` alone in mode 1.
A "natural" loop over ascending offsets is wrong in three of the six class/mode combinations.

**The mode word is loaded ONCE (`0x80083340`) and compared twice** - `cmpwi r3, 0` and, forty
instructions later, `cmpwi r3, 1` - so the two tests are one load and the value cannot change between
them; the four-hundred-instruction later arm at `0x800834C4` DOES reload it, because a callee may have
changed it. Both are transcribed as written.

**The two boundaries are UNSIGNED** (`cmplwi`), so `request = 0xFFFFFFF0` is larger than both and skips
the small containers entirely; the compared lines show exactly that (a 3-dispatch walk starting at
`+0x138` with `FFFFFFF0` in every `r4`).

### 21.3 THE CASE SET NEVER REACHED AN ARM, AND `differing: 0` DID NOT NOTICE

The first version of the five parameter functions used four independent modulo axes of the case
ordinal: class `m % 6`, mode `(m / 2) % 3`, request `(m / 6) % 6`, guards from `m % 2` and `(m / 3) % 2`.
The comparison read **`2048 ; differing: 0`** - and every one of the 62 kind-32 cases made **one or
two** dispatches:

```
n=1: 46 case(s)   n=2: 16 case(s)   n=3: 0   n=4: 0   n=5: 0
```

The reason is arithmetic: `m % 6` and `(m / 2) % 3` both have period 6 in `m`, so the (mode 0,
ordinary class) pair - the only one that walks all five containers - **never occurs**, and the
guards/answers axes were correlated with them too. **`differing: 0` was true and worth almost
nothing**: the three longest arms were never compared. This is AP-FF trap (a) ("a fixed kind makes
`index & 1` a constant") in its general form - a case generator built from independent-looking
modulo axes is a LATTICE, and two periods that share a factor collapse it - and the instrument that
catches it is READING THE EMITTED LINES and counting their shapes, which is what the last three
batches' traps keep saying.

The fix is an **explicit lattice** over the ordinal: (mode, class) is `(m % 3, (m / 3) % 6)` so all
eighteen pairs appear in `m = 0..17`; requests and guards get their own blocks (`m = 18..35` the same
grid with `0xFFFFFFF0`; `m = 36..47` one container answering at a time; `m = 48..61` request x guards).
The distribution after the fix, and the proof it took:

```
n=1: 18   n=2: 12   n=3: 19   n=4: 6   n=5: 7      all five arm lengths compared
```

### 21.4 The proof, and the two decisions this body did not need

* **The comparison** (2 048 cases, 0 differing) compares the **DISPATCH LOG** - `fn/r3/r4/r5/r6/r7`
per call, five slots always printed - plus the return value. The order, the arguments (`self+off`,
`request`, `arg3`, `kind`, `&lbl_807320F4`) and the short-circuit are all in the line, so a body that
asked the right containers in the wrong order, or swapped `r5`/`r6`, is a diff.
* **The tracked test** (`test_allocator`, 15 checks) states the table itself, from the retail
instruction stream: the five-step walk, each short-circuit, both unsigned boundaries
(`0x41` skips only `+0xc8`; `0xFFFFFFF0` skips both), the guard gating, the three class shortcuts, the
mode-2 arm and the mutex pair (a sentinel on the current thread is destroyed by the lock/unlock, and
the EMBEDDED mutex at `self + 0x1b4` comes back balanced).
* **The mutex is not in the comparison**, for the reason AP-FD gave for town: `bl OSLockMutex` is not a
  recorded call, so a case that took the lock would compare the PORT's real lock against the ORACLE's
  recorded event. The comparison keeps `+0x1b0` zero; the tracked test drives the real mutex.
* **Refused: nothing**, and this batch introduced **no data symbol** and no mechanism beyond
  `build/asm_diff.py` (an instrument, not a transliteration aid).

### 21.5 AP-FL'S CLOSED INTERVAL WAS ONE KIND TOO NARROW - TWO KINDS HAD BEEN COMPARING ONLY `ret`

While pricing the next body this session, one line of `tls_case_report` was re-read rather than trusted,
and it was wrong:

```
if (fn >= TLS_CASE_DTOR && fn <= TLS_CASE_TEXALLOC) {   /* 18..22 */
    if (fn == TLS_CASE_MEMGET) { ... }                   /* 25 - DEAD */
    else if (fn == TLS_CASE_LCENABLE) { ... }            /* 26 - DEAD */
```

**The block HANDLES two kinds above its own upper bound.** AP-FL closed the interval at `TEXALLOC` (22)
to stop new kinds inheriting the `else`, which was right, but the block's arms for `MEMGET` (25) and
`LCENABLE` (26) - added by AP-FJ - fell outside it. Both kinds therefore printed

```
0032 25 00000000
0033 26 00000000
```

i.e. **the index, the kind and the return value and NOTHING ELSE**, for every case since AP-FJ.
`differing: 0` kept reading clean because the port and the oracle printed the same three fields -
**the two constructor transcriptions' 0x1cc-byte outputs, the one-shot flag, the destructor-chain node,
the locked-cache tag array and both digests were not compared by the 2 048-case run at all.** The
tracked tests (`test_mem_get_alloc_size`, `test_locked_cache`) still proved the bodies, which is why
nothing failed: the comparison had been silently reduced to a `ret` check for two of its 33 kinds.

The fix is the bound `TLS_CASE_LCENABLE` - **the last kind the block actually handles** - and the
measurement that it worked is the emitted line, which now carries the payload:

```
0025 25 00000000 fl=01 chain=A5A5A5A5/... dig=170B05BF n=14 lost=0     (warm: flag set, skipped)
0058 25 00000000 fl=01 chain=807C7090/80082BE0/807C709C dig=E53A5EF5 n=16 lost=0
0026 26 00000000 msr=00001000 hid2=100F0000 lcv=512 lct=5D5375C5 dig=76EFDDC5 n=0 lost=0
```

**and `differing: 0` HOLDS with the payloads compared**, so AP-FJ's bodies and AP-J's oracle were right
and only the report was wrong. That is worth stating precisely: the defect was in the INSTRUMENT, it
survived two batches, and the only thing that found it was reading a line that had no payload in it.

**The trap (AP-FN, (BBB)): A CLOSED RANGE MUST BE CLOSED OVER THE KINDS THE BLOCK HANDLES, NOT OVER
THE LAST ONE THE AUTHOR REMEMBERED.** AP-FL's fix removed one hole (a new kind inheriting an `else`)
and created another (two existing kinds falling out of their own arm), and the identity stayed green
through both. The general rule: whenever a range arm is closed, enumerate what the arm CONTAINS - the
`DTOR .. LCENABLE` interval is 18..26 and it is 18..26 because that is what is inside it.

---

## 22. AP-FO (BATCH 13): THE INDEXED SIBLING - `fn_8009A504` (128 B, 0.059 %), and a census that cannot see a signature on two lines

`fn_8009A504` is `fn_8009A490`'s neighbour in `src/game_focus.c`, called by the same function on its
other path, and it differs from it in exactly one load and one multiply:

```
out[i] = parent * ( B[ idx[i] ] * A[i] )        i < count
   r3 out (advances 0x30)   r4 A (0x30)   r5 B (INDEXED, fixed)
   r6 idx (advances 4)      r7 count      r8 parent (fixed)
```

```
python tools/port_platform.py       -> 5/5 + 16/16, 91 + 49 + 390 passed, link 166, 228 = 62 + 166
python tools/port_code_check.py     -> 2048 ; differing: 0      (34 kinds, was 33)
python tools/port_code_proto.py     -> 38 implemented = 38 defined + 0 ; 24 = 18 + 6 refused
python tools/port_chain.py fn_8009A504 -> 0 bodies to write
python tools/port_defsym.py         -> 604 = 377 + 224 + 3   (3FEC3EE3..., unchanged)
python tools/port_build.py --be     -> 990/990, 8 excluded
```

**Both readings agree MECHANICALLY** (`build/asm_diff.py`: 32 of 32, DIFFERENCES: 0) - and that tool
needed its callee table widened (`PSMTXConcat` 0x805F89F0) before it could say so, which is the
instrument doing its job on itself.

### 22.1 THE INDIRECTION IS THE BODY, SO THE CASE SET CANNOT USE ASCENDING INDICES

`B[idx[i]]` differs from `B[i]` only when the index is not `i`. The case generator therefore draws its
indices from a **permutation** (`{0,1,2,3}`, `{2,0,3,1}`, `{3,2,1,0}`, `{1,3,0,2}`, cycled by the
ordinal), and the tracked test states both halves: `out[0]` IS `parent * (B[2] * A[0])` and is NOT
`parent * (B[0] * A[0])`. **An ascending index would have made this body and its sibling produce the
same twelve words**, i.e. a port that ignored `r31` entirely would have passed every case.

The index is a WORD scaled by `mulli ..., 0x30` - a SIGNED 32-bit multiply with no bounds check, so a
negative index wraps rather than faulting. The case set drives 0..3 (B holds four matrices); the
signed wrap is named and not driven, for the reason AP-FM gave for its count: a wild index reads
outside the block and the comparison cannot pay a fault for it.

### 22.2 THE CENSUS COULD NOT SEE THE BODY, AND IT SAID "TO WRITE"

`port_chain.py fn_8009A504` read **"1 body to write"** with the definition sitting in the file, because
its `implemented()` census is **LINE-CONFINED** - `[^;{}\n]*` for the parameter list and `[ \t]*\{` for
the brace, deliberately, so that a match cannot run out of a multi-line `#define` (its own comment
records that defect). A definition written as

```c
void fn_8009A504(void* out_, const void* a_, const void* b_, const u32* idx_, u32 count,
                 const void* parent_) {
```

is **invisible** to it: the parameter list crosses a line. The port's own style is one line, so the fix
is the style - and the constraint is now written into the body's comment, because the next body written
with a wrapped signature will silently reappear as "TO WRITE" and the next session will price it twice.
This is AP-FA trap (e) ("`extern T *f(...)` and `x; y;` are legal C that a line-oriented census
misses") arriving in a DIFFERENT tool, three batches after the last hole in this one.

**The trap (CCC): A CENSUS THAT IS LINE-CONFINED ON PURPOSE IS STILL A CENSUS WITH A HOLE, AND THE
HOLE MOVES INTO YOUR STYLE.** The tool cannot be relaxed without re-opening the `#define` defect, so
the rule is the port's: one-line signatures, brace on the same line, and re-run `port_chain.py` on the
new body IMMEDIATELY - before it is priced, not after.

## 23. AP-FP (BATCH 14): THE THIRD COPY OF THE CONSTRUCTOR - `mem_alloc` (440 B), the 5-vs-3 answered, and a `bc` whose CR0 a `subf` with Rc=0 never set

`mem_alloc` is `src/game_field.c:206`'s `asm` body, **110 instructions, 440 PPC bytes, retail
0x80084320** (the address is not in `build/symbols.map` either: it is the slot between
`fn_80084110`+0x210 and `mem_free`, and its size matches the `asm` block's instruction count exactly).
It is `mem_getAllocSize`'s body with a different tail - the **third** copy of the field-context
singleton's constructor in this retail - and it is the ONLY body left in front of
`atn_HUD_projectWorldPoints`'s closure beyond `atn_Lockon_updateTargetTextures`.

```
python tools/port_platform.py         -> 5/5 + 16/16, 91 + 49 + 415 passed, link 166, 228 = 62 + 166
python tools/port_code_check.py       -> 2048 ; differing: 0      (35 kinds, was 34)
python tools/port_code_proto.py       -> 39 implemented = 39 defined + 0 ; 24 = 18 + 6 refused
                                         mem_alloc: 285 (void) declarations, 0 compatible, 0 INCOMPATIBLE
python tools/port_chain.py mem_alloc  -> 0 bodies to write
python tools/port_chain.py atn_HUD_projectWorldPoints
                                      -> 15 bodies / 7 204 B      (was 16 / 7 644)
python tools/port_chain.py atn_Lockon_updateTargetTextures
                                      -> 1 body / 628 B           (was 2 / 1 068)
python tools/port_build.py --be       -> 990/990, 8 excluded
python tools/port_defsym.py           -> 604 = 377 + 224 + 3, NEWLY undefined: 0  (no new symbol)
```

The three copies, now adjacent in `port/code/dungeon.c`:

```
fn_80082970      retail 0x80082970   out of line, tail = town_updateInteractionPoints, returns self
mem_getAllocSize retail 0x80084C24   inlined,     tail = town_updateInteractionPoints, returns nothing
mem_alloc        retail 0x80084320   inlined,     tail = fn_800832AC(ctx, request, ctx[4], kind),
                                     and the EPILOGUE DOES NOT TOUCH r3 - so it returns the allocator's
                                     answer, which is the only return value any of the three has
```

### 23.1 THE "GUARDS" ARE NOT FLAGS - THEY ARE THE TWO BLOCKS THE SLICER CARVED

Four sessions of notes recorded, as an open question, that a `mem_alloc` attempt produced **five
recorded dispatches against the oracle's three** "while the post-call digest of the 0x1cc context was
IDENTICAL", and could not say which side was right. The retail says five, and the mechanism is not a
quirk of the case set:

```
fn_80082CAC  (the arena slicer the CONSTRUCTOR calls)
   bctrl                          @0x80082F80     <- the +0x138 field context's allocation method
   stw   r3, 60(r30)              @0x80082F84     -> ctx + 0x3c
   bctrl                          @0x800831E8
   stw   r3, 204(r30)             @0x800831EC     -> ctx + 0xcc

fn_800832AC  (the ALLOCATOR)
   lwz   r0, 60(r29)              @0x800833A0     <- the +0x38 container's "guard"
   lwz   r0, 204(r29)             @0x800833EC     <- the +0xc8 container's "guard"
```

Those two words are **the block pointers the slicer carved**, written three to four instructions after
the two `bctrl`s that produced them. So after a successful constructor run they are always NON-ZERO,
and the +0x38 and +0xc8 containers are always tried. A cold `mem_alloc` of an ordinary class with a
request `<= 0x40` makes **five** dispatches: the slicer's two (+0x138, +0x150), then +0x38, +0xc8, and
+0x138 where the field context's allocation slot finally answers and the walk stops.

The case set's shape census says so without reading a single digest (`n=` column, 58 cases):

```
n=1: 4   n=2: 11   n=3: 15   n=4: 6   n=5: 22
```

and the request ladder inside the cold path is the arithmetic, case by case: request `0x10` and `0x40`
give 5 (both guarded containers fit), `0x41` and `0x60` give 4 (the `+0xc8` arm needs `<= 0x40`),
`0x61` and `0xFFFFFFF0` give 3 (both `cmplwi`s are UNSIGNED, so the giant request is the LARGEST).

### 23.2 THE SECOND `bc 4,0` BRANCHES ON A CR0 THAT `subf` DID NOT SET

Both zero-fill loops are compiled as

```
cmplw  r9, r3 ; bc 4,0 -> skip        the loop's own guard: lo < hi
addi   r0, r3, 15
subf   r0, r9, r0                     ** Rc = 0 **   (word 7C090050 at 0x800843AC)
rlwinm r0, r0, 28, 4, 31              >> 4: the 16-byte block COUNT (7 and 5)
mtctr  r0
bc 4,0 -> skip                        <- re-tests the CR0 the `cmplw` set
```

A `subf` with `Rc = 0` does not touch CR0, so the second branch re-tests `lo < hi` - it is **not
taken**, and the loops run. A transcription that read it as "skip if `(hi + 15 - lo) >= 0`" would drop
both zero-fills in `mem_alloc`, in `mem_getAllocSize` AND in `fn_80082970`'s model, and all three
copies would still AGREE with each other: the digest cannot see it. The instrument is the **Rc bit in
the raw word**, and that is the third reading - the `asm` block's two `bge`s (reading 1) and
`port_retail.py`'s two `bc 4,0`s (reading 2) both show the branch without showing whether CR0 was
reloaded in between. `build/asm_diff.py` cannot see it either: both readings drop the branch in the
same place.

**The trap (DDD): A CONDITIONAL BRANCH'S CONDITION IS THE LAST INSTRUCTION THAT SET CR0, NOT THE LAST
ARITHMETIC ONE.** `subf`/`addi`/`rlwinm`/`mtctr` are all "between" the compare and the branch, and only
one of them has an Rc bit - check it in the encoding, not in the mnemonic.

### 23.3 THE 5-vs-3, RESTATED AS TWO INDEPENDENT DEFECTS

The retail explanation is 23.1. But this batch's FIRST run reproduced the same *shape* of
disagreement for a second, unrelated reason, and it is worth recording because it is a model defect
the earlier note could not have named:

`o_fn_800002AB18` (the block allocator, reached from the slicer) writes `c->gpr[29] = size`. In
`o_mem_alloc` the request lives in **r29**, so reading `c->gpr[29]` at the tail - as the retail's own
`or r4, r29, r29` does - hands the allocator **whatever block size the constructor last used** instead
of the caller's request. Measured: 18 of the 58 kind-34 cases printed a differing `r4` column with an
IDENTICAL `dig`, `fl`, `m`, `g3c`, `gcc` and `ret`, i.e. exactly the signature AP-FN recorded. The
port's C-local `r29` was right; the model was reading a clobbered register. The fix is AP-FH trap (a)'s
rule applied to an argument register rather than to a saved one: **the retail's r29/r30 are
callee-saved, so the model keeps them in C locals and puts them back after the calls.**

**The trap (EEE): A MODEL THAT READS AN ARGUMENT REGISTER AFTER A CALL IS READING THE CALLEE'S
SCRATCH.** `o_mem_getAllocSize` does the same thing with `c->gpr[30]` and passes only because nothing
on its path writes r30 - i.e. it is one added call away from the same defect.

### 23.4 THE LATTICE, AND WHY IT IS NOT THE ALLOCATOR'S

58 ordinals is what 2 048 / 35 gives (`index = 34 + 35m <= 2047 -> m <= 57`), and the set is an
explicit lattice over `m` rather than four modulo axes (AP-FN trap (AAA)):

| `m` | what it drives |
|---|---|
| 0..5 | COLD, class 0, the six-request ladder (`0x10 0x40 0x41 0x60 0x61 0xFFFFFFF0`) |
| 6..11 | COLD, class `0xd`/`0xe`/`0x9` twice each (the three single-container shortcuts) |
| 12..13 | COLD, class 0, request `0x00`/`0x3F` - the low end of both boundaries |
| 14..31 | WARM, the `{mode x guards x request}` lattice: mode `= (m-14)%3`, guards `3` on every other cell, request `r[((m-14)/6)%3]` - 18 cells, 16 distinct (mode 2 reads NO guard, so its two cells are the same run) |
| 32..38 | WARM, mode 0, both guards, ONE container answering: the stop position of the five-step walk |
| 39..41 | WARM, class `0xd`/`0xe`/`0x9`, nothing answering |
| 42..47 | WARM, mode 0, both guards, the six-request ladder again |
| 48..57 | COLD, class 0, ten cases whose ARENA PAIR differs - the slicer's four MEM1 and three MEM2 behaviours reached THROUGH `mem_alloc` |

The comparison payload is `ret` + `fl` + `m` + `g3c` + `gcc` + the chain node + a digest of the 0x1cc
bytes + an **eight**-slot call log (the allocator's own log is five; a cold case adds the slicer's two).
The two guard words are printed BY NAME, not left to the digest, because they are the finding: after a
cold run the line reads `g3c=81709000 gcc=8170B000` - the two 0x2000-byte slices - and after a warm
one `g3c=00000001 gcc=00000001` - the planted flags. Same field, two completely different meanings, and
the line says which case it is.

The cold path also POISONS the context instead of zeroing it, so every one of the constructor's 33
stores is a difference if it is missing; the only words that legitimately keep the poison are
`+0x1b4..+0x1cb` (the mutex BODY), which nothing reads while the mutex POINTER at `+0x1b0` is 0.

**The trap (FFF): TWO KINDS OF THING IN ONE FIELD.** `ctx+0x3c` is a flag to the case generator and a
block pointer to the body. A compared region that prints the field without saying which case produced
it would agree on both meanings.

## 24. AP-FQ (BATCH 15): THE LAST LEAF BUT ONE - `atn_Lockon_updateTargetTextures` (628 B, 0.282 %), a lazy record, a two-guard free, and a BYTE that was in the wrong half of its word

`atn_Lockon_updateTargetTextures` is `src/game_lockon.c:447`'s `asm` body, **157 instructions, 628 PPC
bytes, retail 0x800954DC** (the slot between `fn_80095300`+0x1DC and `fn_80095750`; 0x274 == 628
matches the instruction count exactly). It is the last leaf of `atn_HUD_projectWorldPoints`'s closure
that is not the root's other branch, and since AP-FP it prices as a **single body**.

```
python tools/port_platform.py     -> 5/5 + 17/17, 91 + 49 + 438 passed, link 171 distinct, 228 = 62 + 166
python tools/port_code_check.py   -> 2048 ; differing: 0      (36 kinds, was 35)
python tools/port_code_proto.py   -> 40 implemented = 40 defined + 0 ; 24 = 18 + 6 refused
                                     atn_Lockon_updateTargetTextures: 3 (void) inert / 0 compatible
python tools/port_chain.py atn_Lockon_updateTargetTextures -> 0 bodies to write
python tools/port_chain.py atn_HUD_projectWorldPoints      -> 14 bodies / 6 576 B  (was 15 / 7 204)
python tools/port_defsym.py       -> 609 = 382 + 224 + 3   (was 604 = 377 + 224 + 3)
                                     NEWLY undefined (5): lbl_80880B88..B98, fixed point 6D73C09F...
python tools/port_build.py --be   -> 990/990, 8 excluded
```

The body, per entry `k < self->[0x104]`:

```
idx   = a[k]                       SIGNED (`cmpwi r0,-1 ; bc 4,1`), and `<= -1` SKIPS the entry
entry = *(u32*)(b[k] + 0xc) + idx * 0x18
entry[8] == 0  ->  mem_alloc(0x14, 6)      FOUR sites, one before each store, first one wins
entry[0]  = alpha (f1)      entry[4] = alpha
entry[0xc] = vec[0]         entry[0x10] = vec[1]     entry[8] keeps the .sdata2 constant
entry[0x11] != 0 && entry[4] != 0  ->  atn_LH_Texture_destructAndFree(entry[4], 1)
                                       entry[0x11] = 0 (BYTE), entry[4] = 0 (WORD)
entry[4] = target                  ALWAYS - the store sits below the branch
```

### 24.1 THE BYTE AT `+0x11` IS THE SECOND BYTE OF THE BIG-ENDIAN WORD AT `+0x10`

The case generator's first version planted the free's flag with `store(entry + 0x10, 0x01000000)` -
"1 in the word at +0x10" - which puts the byte at **+0x10**, not +0x11. The body's
`lbz r0, 17(r24)` therefore read 0 for every case, **the free path never executed**, and the 2 048-case
comparison read `differing: 0` because both sides read the same (wrong) memory. This is AP-FG trap (KK)
("a byte is not a word's low byte") reproduced in a NEW arm, and the instrument that caught it was the
**shape count of the emitted lines**: `n=0: 35` of 56 cases, where the lattice predicts 18 - i.e. 17
cases whose call logs were empty for a reason the lattice did not contain. After the fix
(`0x00010000`) the distribution is

```
n=0: 31   n=1: 2   n=2: 1   n=3: 1   n=5: 4   n=6: 7
n=8: 3    n=9: 3   n=10: 1  n=11: 2  n=14: 1
```

and the fourteen-event maximum is exactly 2 slicer + 3 x 3 allocator + 3 frees.

**The trap (GGG): A CASE ARM THAT WRITES A FIELD AT THE WRONG OFFSET IS INVISIBLE TO THE COMPARISON.**
Both sides read the case's memory, so a case that never arms a branch makes `differing: 0` true and
worthless - the third time this family has appeared (AP-FF (c), AP-FN (AAA), AP-FP (VV)) and the first
time it was the BYTE-WITHIN-A-WORD shape rather than a range or a modulus. **Count the shapes, then
read one line per shape.**

### 24.2 THE WHOLE LOG IS A DIGEST, BECAUSE THIS KIND'S LOG DOES NOT FIT A LINE

Fourteen events is more than any earlier kind (town 15 in theory, `mem_alloc` eight), and the report's
line budget is 640 bytes. Printing a PREFIX would leave the tail unchecked - exactly the hole AP-FF (c)
describes - so `tls_case_log_digest()` hashes **all sixteen slots' six fields plus `n` and `lost`** and
the line prints `n= lost= lg=`. A differing `lg=` is a differing log, and `n=`/`lost=` are printed
beside it so a truncation is still detectable.

### 24.3 THE BORROWED FREE, AND WHAT THE HARNESS CANNOT PROVE

`atn_LH_Texture_destructAndFree` is a COMPILED C body in `src/game_depth.c`
(`nm build/port_be/game_depth.o` -> `T`), so the REAL port links the tree's own copy and
`port/code/lockon.c` only declares it. The two harness programs have no 990 objects, so
`code_cases.h` carries a transcription that **records the call and returns `this`** - the same rule
`test_guest_stubs.c` follows for `GXTexture.c`'s three accessors (AP-FK). Two consequences, both named
rather than hidden:

- the CALLEE'S OWN closure (`atn_LH_Texture_release_inline` -> `atn_LoadHandle_destructor` ->
  `dtor_80084684`) is the tree's business and is **not** re-derived here;
- the harness's free has a log entry instead of side effects, which is why **the case set never frees
  a pointer whose target the rest of the case then reads**: on the port that would be the tree's real
  destructor and the comparison would be comparing an event against a model of a different thing.

**The trap (HHH): A BORROWED BODY WITH SIDE EFFECTS CAN ONLY BE COMPARED AT ITS BOUNDARY.** Record the
call, return what the retail returns, and do not let the case depend on what the callee would have
done - the tree's copy is compiled and exercised elsewhere, and pretending to model it here would be a
second implementation with no second reading.

### 24.4 THE FIVE `.sdata2` FLOATS ARE `{1.0, 1.0, 0.0, 0.0, 0.0}`

Measured out of `orig/main.dol` at 0x80880B88..0x80880B98. Three of the five are 0.0, so the record's
fresh initialisation is observable as **"the word changed"** (the case poisons the block with 0xA5)
rather than as "which constant went where" - and the body then overwrites +0, +4, +0xc and +0x10 while
**+8 keeps the constant**, which is what makes a body that skipped the initialisation differ in one
printed field. The five are the batch's ONLY new data symbols (`NEWLY undefined (5)`), they are
`lbl_<ADDR>` names so they place by name, and `port/defsym_extra.txt` is what keeps the fixed point at
**609 = 382 + 224 + 3** across a wiped `build/`.

### 24.5 THE NULL TARGET IS ONE CASE, NOT HALF OF THEM

`cmpwi r4, 0 ; bc 12,2` at 0x8009552C returns before the loop's first test. A "natural" 50/50 split of
the target would have made **half of the lattice dead** - every row would run with no target and the
fifty-six cells would collapse to two behaviours. So exactly one cell carries the null
(m = 55, row 13 with count 3) and `test_target_textures()` proves the path a second time, where the
**empty log** is the assertion. **The trap (III): A DIMENSION THAT SWITCHES EVERYTHING OFF MUST NOT BE
AN AXIS.**

## 25. AP-FR (BATCH 16): THE LAST FOUR LEAVES OF THE CLOSURE - two matrix-blend loops (164 + 224 B), a `dcbz` range (44 B) and a two-word getter (28 B), and a case set whose SHAPE CENSUS matches its formula exactly

`atn_Model_updateMatrices`'s closure was **13 bodies / 6 100 B** after AP-FQ. This batch lands the
four cheapest of them - **460 PPC bytes** - and the closure is now **9 bodies / 5 640 B**, which
takes `atn_HUD_projectWorldPoints` from **14 / 6 576 B** to **10 / 6 116 B**:

| body | src unit | PPC B | share | retail | depth |
|---|---|---|---|---|---|
| `fn_80099F74` | `game_focus.c:1003` | 164 | 0.086 % | 0x80099F74 | d2 |
| `fn_8009A018` | `game_focus.c:1050` | 224 | 0.016 % | 0x8009A018 | d2 |
| `DCZeroRange` | `OSCache.c:93` | 44 | 0.058 % | 0x805ED220 | d1 |
| `fn_80476130` | `game_event_cutscene_mgr.c:347` | 28 | 0.060 % | 0x80476130 | d2 |

```
python tools/port_platform.py     -> 5/5 + 18/18 units, 91 + 49 + 471 passed, link 166 distinct
                                     228 = RESOLVED 62 + still-missing 166, NEWLY undefined: 0
python tools/port_code_check.py   -> 2048 ; differing: 0      (40 kinds, was 36)
python tools/port_code_proto.py   -> 44 implemented = 44 defined + 0 ; 24 = 18 + 6 refused
                                     0 INCOMPATIBLE; each of the four reads "(void) N inert"
python tools/port_chain.py atn_Model_updateMatrices -> 9 bodies / 5 640 B   (was 13 / 6 100)
python tools/port_chain.py atn_HUD_projectWorldPoints -> 10 bodies / 6 116 B (was 14 / 6 576)
python tools/port_defsym.py       -> 609 = 382 + 224 + 3   (UNCHANGED: no data symbol)
python tools/port_boot_order.py   -> 158 READY / 3 BLOCKED  (UNCHANGED: none of the four is in the 166)
python tools/port_build.py --be   -> 990/990, 8 excluded
```

The **link does not move and the identity does not move**, because none of the four is in the 166:
every one of them is called only from `asm` bodies, so they are invisible to the link-based ranking
and visible only to `port_chain.py` (AP-FL's lesson, four batches old and still the reason to pick
by closure rather than by share).

### 25.1 WHAT THE TWO BLEND LOOPS ARE

```
fn_80099F74 :  out[i] = src[ idxA[i] ] * wA[i] + src[ idxB[i] ] * wB[i]
fn_8009A018 :  out[i] = src[ idxA[i] ] * wA[i] + src[ idxB[i] ] * wB[i] + src[ idxC[i] ] * wC[i]
```

one 0x14-byte (0x1c for the three-term body) RECORD per output matrix, walked in lockstep with the
outputs; `r4` is the source MATRIX array and every index is a WORD scaled by a SIGNED
`mulli ..., 0x30` with no bounds check. The six loads per matrix are
`psq_lux fD, rN, r4, 0, 0` followed by five `psq_lu 8(rN)`, six `ps_muls0`, six `ps_madds0`, and six
`psq_stu fD, 8(r5)` - i.e. the body is twelve paired-single instructions per matrix, and the
prologue is a `mtctr` and one `addi`.

**THE SLOTS COME FROM THE INSTRUCTION STREAM PLUS THE ONE CALLER** (`src/game_focus.c:1221`, the
tail of `fn_8009A0F8`): `mr r3, r28` (the record), `mr r4, r25` (the source array), `mr r5, r24`
(the destination), `mr r6, r29` (the count) - and then `add r24, r24, r29*0x30`, which is the
destination advancing one matrix per iteration and is the fifth derivation of `out`'s stride.

### 25.2 THE LOOP IS A DO-WHILE, SO COUNT 0 IS A **HANG**, NOT A NO-OP - AND THAT IS THE MIRROR OF AP-FM

`mtctr r6` sits ABOVE the body and `bc 16, 0` (`bdnz`) tests CTR AFTER the decrement, so a count of
0 decrements 0 to 0xFFFFFFFF and walks **2^32 matrices** through whatever follows the destination.
Its sibling three functions away, `fn_8009A490`, is TEST-FIRST (`b` past the body to `cmpwi r28, 0`)
and AP-FM's whole case set is built on "count 0 writes NOTHING". **A case generator copied from the
sibling - or a `while (count--)` written from the prose - would have hung the harness on the first
run**, and a hang is worse than a failure (AP-FN trap (RR)). So:

- `tls_case_bl_count` is `1 + (m % 3)`: 1, 2, 3 and **never 0**;
- the retail's own caller guards it (`cmpwi r6, 0 ; beq` at `src/game_focus.c:1145`), so count 0 is
  unreachable in the game and the case set does not owe it;
- `test_matrix_blend` states the 2^32 walk in a comment and **does not drive it** - the same rule
  AP-FM followed for its unclamped count and AP-FK for its signed modulus.

The same shape appears once more in this batch: `DCZeroRange` is `mtctr` + `bdnz` too, and its
early `blelr` is the ONLY thing keeping a zero BLOCK count out of the loop - which matters because
`(nBytes + (addr & 31) + 31) >> 5` can be 0 with `nBytes != 0` when the sum wraps.

### 25.3 THE SHAPE CENSUS, CHECKED AGAINST THE FORMULA RATHER THAN MERELY COUNTED

AP-FN and AP-FQ found their case-set defects by COUNTING the shapes of the emitted lines. This batch
did something stronger, because these case sets are arithmetic and so is the thing being measured:
the census was **predicted**, then measured. `DCZeroRange`'s six-length x eight-offset lattice over
51 ordinals predicts

```
zeroed named words :  none : 9   two : 13   three : 21   four : 1   five : 7
```

and the run printed **9 / 13 / 21 / 1 / 7**. The `9` are the `nBytes == 0` early returns (m = 0, 6,
12, ... 48); the `1` is the single case (len 0x100 with offset 0) where `(256 + 0 + 31) >> 5 = 8`
blocks stop at byte 0xFF and the ninth block is NOT reached - i.e. the one cell that separates "the
count rounds UP" from "the count rounds up and then adds one". The blend kinds returned
**17 / 17 / 17** for counts 1 / 2 / 3, which is the mixed-radix lattice exactly (m = 3T + C).

**A census that matches its own formula is a different instrument from a census that has the right
number of buckets**: the first says the case set reaches the arm it names, the second only says it
does not reach zero.

### 25.4 THE BATCH'S FIRST TWO FAILURES WERE **BOTH THE TEST**, AGAIN (trap (XX), 5th and 6th)

`test_matrix_blend`'s first run failed two checks, and both expectations were mine, computed from
the wrong ELEMENTS:

1. `"matrix 1 is record 1's blend"` asserted `14 + 33 = 47` where the body computes
   `b[0]*1 + c[0]*1 = 13 + 31 = 44` - I had used `b[1]` and `c[1]`, i.e. one matrix element too far;
2. `"idxC = 2 gives 1 + 13 + 3 = 17"` summed `a[0] + b[0] + a[2]`, mixing a matrix index with an
   ELEMENT index.

The second one exposed a real hole in the test rather than only a typo: `c` had been planted at
BOTH `src+0x60` and `src+0x90`, so `idxC = 2` and `idxC = 3` produced the same number and the check
could not fail for the reason it named. The fix is a FOURTH distinct matrix (`d = 51..62`), after
which the two indices give 65 and 45. **The tell was reading the VALUES, not the verdict** - the
same tell AP-FM recorded, and the reason the expectations are small integers: a rounding difference
could not hide in 41, 44, 65 or 255.

### 25.5 `dcbz` HAS NO `cpu.c` MODEL, SO THE SECOND READING IS THE CHUNK'S OWN RENDERING

There is no `ppc_dcbz` in `tools/DolRecomp/src/cpu/`, and the accepted reference INLINES it:

```c
// build/recomp/generated/chunks/chunk_0378_text1_805EC1C0.c, label_805ED23C
u32 ea = ctx->gpr[3]; ea &= ~31u;
for (u32 i = 0; i < 32; i += 4) mem_write32(ctx, ea + i, 0);
```

So `o_dcbz32` (the oracle) is the `mem_write32` form and `tls_dcbz32` (the port) is the
`tls_be32_st` form over the same `ea & ~31`, and the comparison is between two transcriptions of ONE
rendering rather than between a body and a model. That is the strongest pair available for an
instruction the reference does not have a function for, and it is the AP-FJ/`dcbz_l` situation with
the sign flipped: there the model existed (`ppc_dcbz_l`) and the runner's rendering had to be read
to find it; here the model does not exist and the rendering IS the reference.

`dcbz` ALIGNS DOWN, which is why the count adds `addr & 31` before rounding up, and the case set
drives the offset 0/1/4/8/16/24/28/31 - `(32, 0)` is ONE block and `(32, 1)` is TWO. Both appear in
the emitted lines (`b0=`/`e0=`/`b1=`), so a body that ignored the offset would be a differing word
in a known position rather than a case that never happened.

### 25.6 `ps_muls0` AND `ps_muls1` ARE THE SAME INSTRUCTION WHEN THE OPERAND CAME FROM `lfs`

Worth stating so it is not "fixed" later: `lfs` writes BOTH halves of the register pair (the
chunk's own rendering writes `ctx->fpr[d]` and `ctx->ps1[d]`), so the six
`ps_muls0 fN, fN, f0` could have been six `ps_muls1` and produce identical numbers. That is a
property of the retail body, not a hole in the case set - but a rewriter who "corrected" it would be
changing a body whose output no case can distinguish, which is exactly the kind of change this
project refuses to make without a measurement.

### 25.7 A NEW UNIT, AND A FIXTURE TABLE THAT HAD TO BE RE-EMITTED

`fn_80476130` is `game_event_cutscene_mgr.c`'s, which the port had no unit for, so
`port/code/event_mgr.c` is new - and `code_sources()` globs `port/code/*.c` minus three names, so
the new file joins the census and the harness build with **no list to edit**.

`TLS_CASE_KINDS` 36 -> 40 **re-points every fixture row at another kind** - 26 fixture checks failed
on the first platform run, which is AP-FB trap (a) reproduced and caught in the same second it was
introduced. `python tools/port_code_check.py --write-fixtures` re-emitted the table from the oracle's
own output and the table went from 20 kinds covered to **21** (`TLS_CASE_EVMGR` is the only one of
the four new kinds whose line is a fixture-able word: the blends print 36 words and `DCZeroRange`
prints a digest, so both are on the emitter's skip list for the reasons AP-FM and AP-FJ recorded).

### 25.8 THE TRAPS THIS BATCH ADDS

**(JJJ) A DO-WHILE LOOP MAKES COUNT 0 A HANG, NOT A NO-OP - AND ITS TEST-FIRST SIBLING IS ONE
FUNCTION AWAY.** `mtctr` + `bdnz` decrements 0 to 0xFFFFFFFF and walks 2^32 times; `b` past the body
+ `cmpwi` walks zero times. The same generator cannot serve both, the retail's callers guard the
difference, and a harness hung on the first run is the measured consequence (AP-FN trap (RR)'s
family). Drive 1..n for a do-while and NAME the 0 case without driving it.

**(KKK) `ps_muls0` IS INDISTINGUISHABLE FROM `ps_muls1` WHEN THE OPERAND WAS LOADED BY `lfs`, AND
THAT IS NOT A HOLE.** `lfs` writes both halves, so the broadcast half does not matter; a case set
cannot separate what the hardware cannot separate. The tell is in the chunk's `lfs` rendering
(`fpr[d]` AND `ps1[d]`).

**(LLL) A SHAPE CENSUS CAN BE CHECKED AGAINST ITS FORMULA, NOT ONLY COUNTED.** Counting found AP-FN's
lattice defect and AP-FQ's byte-at-the-wrong-offset; this batch's census was *predicted* from
`(nBytes + off + 31) >> 5` over the 6 x 8 lattice and matched to the case (**9 / 13 / 21 / 1 / 7**,
including the one cell where the ninth block is not reached). A census with the right number of
buckets says the set does not reach zero; a census that matches its formula says the set reaches
the arm it names.

## 26. AP-FS (BATCH 17): THE RADAR TIER AND THE DMA SPIN - three more closure leaves (400 PPC bytes), a kind that CANNOT be made discriminating without hanging the harness, and the count 0 that is now SAFE

`atn_Model_updateMatrices`'s closure was **9 bodies / 5 640 B** after AP-FR. This batch takes the
three that are worth least by share and most by dependency - **400 PPC bytes** - and the closure is
**6 bodies / 5 240 B**:

| body | src unit | PPC B | share | retail | closure |
|---|---|---|---|---|---|
| `fn_80090834` | `game_radar.c:432` | 200 | 0.000 % | 0x80090834 | **1 body** (PSMTXConcat only) |
| `fn_800908FC` | `game_radar.c:489` | 180 | 0.000 % | 0x800908FC | **1 body** (PSMTXConcat only) |
| `fn_805ED5A0` | `OSCache.c:282` | 20 | 0.004 % | 0x805ED5A0 | **1 body** |

```
python tools/port_platform.py     -> 5/5 + 19/19 units, 91 + 49 + 484 passed, link 166 distinct
                                     228 = RESOLVED 62 + still-missing 166, NEWLY undefined: 0
python tools/port_code_check.py   -> 2048 ; differing: 0      (43 kinds, was 40)
python tools/port_code_proto.py   -> 47 implemented = 47 defined + 0 ; 24 = 18 + 6 refused
                                     0 INCOMPATIBLE; each of the three reads "(void) 2 inert"
python tools/port_chain.py atn_Model_updateMatrices -> 6 bodies / 5 240 B   (was 9 / 5 640)
python tools/port_defsym.py       -> 609 = 382 + 224 + 3   (UNCHANGED: no data symbol)
python tools/port_build.py --be   -> 990/990, 8 excluded
```

**THE BATCH IS CHOSEN BY DEPENDENCY, NOT BY SHARE, AND THAT IS THE WHOLE ARGUMENT.** The two
`game_focus.c` callers (`fn_8009A0F8` 0.014 %, `fn_8009A2C0` 0.005 %) outrank every body here by
measured share - and both of them price as `fn_805ED460`, a COMPILED C body whose callee
`fn_805ED400` is an ASM body **that is in the 166**. So taking them first means landing a DMA-register
body through a compiled intermediary, while these three price as **one-body closures** whose only
callee is `PSMTXConcat` (native since AP-FL). `fn_805ED5A0` is taken in the same batch because both
callers need it too: **after this batch the focus pair's closure is `fn_805ED460` and nothing else.**

### 26.1 THE TWO RADAR LOOPS ARE THE SAME LOOP WITH ONE OPERAND DIFFERENT

```
fn_80090834 :  dst[i] = parent * ( src[ idx[i] ] * a[i] )     6 slots, the source INDEXED
fn_800908FC :  dst[i] = parent * (      b[i]     * a[i] )     5 slots, both sources advancing
```

**THE REGISTER ORDER INSIDE EACH `PSMTXConcat` IS THE SPECIFICATION.** `fn_80090834` passes
`(src + idx*0x30, a + i*0x30, tmp)`, so the product is `src[idx] * a[i]`; `fn_800908FC` passes
`(b + i*0x30, a + i*0x30, tmp)`, so it is `b[i] * a[i]` - a DIFFERENT matrix first - and then both
pass `(parent, tmp, tmp2)`, so the parent multiplies on the LEFT. The tracked test states it as a
NUMBER: with `a = 1..12`, `b = 13..24` and `parent = {2,3,5,7,...}` the first word of the result is
`2*218 + 3*278 + 5*338 = 2960`, while the swapped order would give `2*110 + 3*314 + 5*518 = 3752`.
Both are small integers, so the check cannot pass by rounding.

**COUNT 0 IS SAFE HERE AND IT IS DRIVEN.** `cmplw r28, r26 ; blt` is a TEST-FIRST loop with an
UNSIGNED bound - the exact opposite of AP-FR's two blend loops, which are `mtctr` + `bdnz` and need
an external guard. So the case generator drives count **0, 1, 2, 3** (the destination is poisoned
whole, so a body that runs one iteration too many is a differing word), and the census confirms it:
**12 / 12 / 12 / 11** cases over the 47 ordinals, i.e. count 0 is a cell that EXISTS.

### 26.2 A KIND THAT CANNOT BE MADE DISCRIMINATING WITHOUT HANGING THE HARNESS

`fn_805ED5A0` is five instructions:

```
805ED5A0  mfhid2  r4
805ED5A4  rlwinm  r4, r4, 8, 28, 31      <- the assembler's `extrwi r4, r4, 4, 4`
805ED5A8  cmpw    r4, r3                 <- SIGNED
805ED5AC  bc      12, 1, 0x805ED5A0      <- `bgt`: loop while r4 > len
```

**THE TWO READINGS ARE THE SAME INSTRUCTION SPELLED TWO WAYS, AND THE ARITHMETIC IS THE PROOF**:
`extrwi rA,rS,nb,sh` is `rlwinm rA,rS,sh+nb,32-nb,31`, so `extrwi r4,r4,4,4` is
`rlwinm r4,r4,8,28,31` - exactly the retail word. That rotate puts HID2's bits **20..23** (the DMA
queue length) into the low nibble, i.e. `r4 = (HID2 >> 8) & 0xF`.

**THE LOOP CANNOT TERMINATE ON ITS OWN IN A MODEL.** It re-reads HID2 every iteration and nothing
inside it writes HID2; the retail relies on a DMA engine draining the queue asynchronously, which no
transcription of the guest can do. So `DMAQL > len` is a PERMANENT spin. Two consequences:

- **`len` IS NOT `DMAQL + k`, AND THE REASON IS THAT THE HARNESS MUST NOT BE ABLE TO HANG.** With
  `len = DMAQL + k` a correct extraction returns - but a WRONG one does not: the top nibble of the
  seed is `0xA`, i.e. 10, so a body reading the wrong four bits would spin for `len < 10`, which
  the comparison tool shows as a STALL and not as a failure (AP-FR trap (JJJ): a hang is worse than
  a fail). At **`len >= 15`** every 4-bit extraction terminates, so no future edit to the
  extraction can hang the 2 048-case run. The case set drives `DMAQL` 0..15 against `len` 15..18;
- **THE PRICE IS NAMED RATHER THAN HIDDEN: this kind CANNOT discriminate WHICH four bits the body
  reads**, because the only branch that could tell them apart is the permanent spin. What it proves
  is that the body TERMINATES on every cell the two callers can reach and leaves HID2 alone (the
  line prints `hid2=` beside `after=` and `ql=`). This is AP-FI's lesson - "a reference that no-ops
  is not a model" - from the other side: **a case set that cannot reach the discriminating branch
  does not get to claim it.** The extraction is one line, directly under the retail word it
  transcribes, and the truth about its coverage is written next to it.

The case's **census was predicted and matched**: `DMAQL` 0..15 over the 47 ordinals gives 3 cases per
value and 2 for the last (**3 x 15 + 2 = 47**), which is what the run printed.

### 26.3 THE FIRST FIXTURE FAILURE WAS THE STALE TABLE, AND ONE OF THIS BATCH'S OWN ASSERTIONS WAS A PLACEHOLDER

`TLS_CASE_KINDS` 40 -> 43 re-pointed every fixture row at another kind for the SECOND batch running
(AP-FR's trap (A) measured the first), and `--write-fixtures` fixed it in one command: 21 kinds
covered either way, because all three new kinds are on the emitter's skip list (two print 36 words,
one prints the model state).

Less comfortably: the first draft of `test_radar_loops()` contained an assertion whose text was
`"= 2 * (13 * 1)... wait, 13 not 1"` - a placeholder where the hand computation should have been,
written in the same edit as the function. It was caught by RE-READING the test before compiling, and
the replacement computes `t = b * a` word by word in the comment. **Trap (XX) says the first failure
of a new test is usually the test; this batch's lesson is that the failure can also arrive BEFORE the
first run, and the instrument is the same one - reading the expectation rather than trusting it.**

### 26.4 THE TRAPS THIS BATCH ADDS

**(MMM) A CASE SET THAT CANNOT REACH THE DISCRIMINATING BRANCH MUST SAY SO - AND IF THE ONLY WAY TO
REACH IT IS A HANG, IT MUST NOT BE REACHED.** `fn_805ED5A0`'s interesting input (`DMAQL > len`) is an
infinite loop in any model, so the case set is deliberately confined to `len >= 15` and the loss of
discrimination is stated in the generator, the body, the doc and the test. The alternative - `len =
DMAQL + k` - makes the case set able to hang the comparison tool on a plausible future edit, which
would be a defect introduced by a test.

**(NNN) `extrwi` IS `rlwinm` WITH `SH = sh + nb` AND `MB = 32 - nb`, AND THE TWO READINGS OF THE SAME
INSTRUCTION WILL NOT LOOK ALIKE.** `extrwi r4,r4,4,4` assembles to `rlwinm r4,r4,8,28,31`; a reader
who assumes the retail will print the mnemonic sees a different instruction and may "fix" a body that
is already right. Settle it with the identity, not with the mnemonic.

### 26.5 WHAT IT DID NOT DO

The two `game_focus.c` callers and `fn_800910D4` are NOT landed: the first two need `fn_805ED460`
(compiled) and therefore `fn_805ED400` (asm, **in the 166**), which is its own batch; the third is
1 456 B / 0.002 %. `fn_800909B0` (680 B) and `fn_80090C58` (1 148 B) are the remaining radar bodies -
170 and 287 instructions of `stfs`/`fmuls` bookkeeping, each with a 1-body closure, and they are the
next batch's obvious contents.

## 27. AP-FT (BATCH 18): THE ACCUMULATING RADAR LEAF - `fn_800909B0` (680 B, 170 instructions), the first SCALAR body in the layer, and THE TWO HALVES OF ONE BODY DO NOT SHARE A REGISTER ASSIGNMENT

`atn_Model_updateMatrices`'s closure was **6 bodies / 5 240 B** after AP-FS. This batch takes its
biggest non-root leaf - **680 PPC bytes, 170 instructions** - and the closure is **5 bodies /
4 560 B**:

```
python tools/port_platform.py     -> 5/5 + 19/19 units, 91 + 49 + 493 passed, link 166 distinct
                                    228 = RESOLVED 62 + still-missing 166, NEWLY undefined: 0
python tools/port_code_check.py   -> 2048 ; differing: 0      (44 kinds, was 43)
python tools/port_code_proto.py   -> 48 implemented = 48 defined + 0 ; 24 = 18 + 6 refused
python tools/port_chain.py atn_Model_updateMatrices -> 5 bodies / 4 560 B   (was 6 / 5 240)
python tools/port_defsym.py       -> 609 = 382 + 224 + 3   (UNCHANGED: no data symbol)
python tools/port_build.py --be   -> 990/990, 8 excluded
```

`fn_800909B0(dst, src, rec, count)` is `src/game_radar.c:541`, retail 0x800909B0, and it is the first
body in the layer with **no `PSMTXConcat` at all** - per 0x14-byte record:

```
dst = src[ rec[+0x04] * 0x30 ] * rec[+0x08]  +  src[ rec[+0x0c] * 0x30 ] * rec[+0x10]
```

twenty-four `lfs`/`fmuls` triples, twelve `stfs`, twelve `lfs`/`fadds`/`stfs` - all SCALAR single
precision. **The FIRST term OVERWRITES the destination** (through the body's own stack temp and six
`psq_st` pairs) and **the SECOND is added to what that wrote**, not to the caller's contents; the
test drives a destination pre-filled with 100 and requires 41, not 141.

### 27.1 THE FINDING: A REGISTER ASSIGNMENT BELONGS TO AN INSTRUCTION SEQUENCE, NOT TO A BODY

The port is a literal transcription, instruction by instruction. The ORACLE is table-driven - twelve
`(product register, matrix offset)` pairs, because the products are all computed before any `fadds`
runs and which internal register each lands in is therefore unobservable. **That reasoning is correct
and the first table was still wrong**, and the comparison said so in three words:

```
port      ... C9B 1B89DD 410F8D54 449024B7 ...      (words 7, 10, 11 differ)
reference ... C9B 1B89DD 410CFB40 429A6052 ...
```

MWCC **reassigns across the two halves of the same body**. In the first half slot 9's product is
`f27` (`fmuls f27, f7, f8` @0x80090A5C); in the second half `f27` is the **WEIGHT**
(`lfs f27, 16(r5)` @0x80090AD8) and slot 9's product is `f11` (`fmuls f11, f31, f27` @0x80090B48).

| slot | 0 | 1 | 2 | 3 | 4 | 5 | 6 | 7 | 8 | 9 | 10 | 11 |
|---|---|---|---|---|---|---|---|---|---|---|---|---|
| first half | 9 | 10 | 11 | 12 | 13 | 29 | 30 | 31 | 28 | 27 | 0 | 7 |
| **second half** | **28** | **26** | **25** | **24** | **0** | **7** | **8** | **9** | **10** | **11** | **12** | **13** |

so a table copied from the first half **destroys the weight register** part-way through and corrupts
every later slot. **Trap (OOO): a register assignment is a property of an INSTRUCTION SEQUENCE, not
of a body** - and it is exactly the sort of thing a literal transcription gets right for free and a
derivation gets wrong.

### 27.2 THE SECOND FAILURE WAS THE SAME TRAP ONE LEVEL DOWN

With a correct second table, ONE slot still differed - slot 4. The model loaded each matrix element
into `f0` as its scratch, and in the second half **`f0` IS slot 4's product register**
(`fmuls f0, f0, f27` @0x80090B20, `fadds f0, f31, f0` @0x80090B58). Every iteration after slot 4
overwrote it. The fix is a register that appears in NEITHER table (`f20`). **Trap (PPP): a scratch
register is not free because the retail used it as one - check it against every table entry the
sequence has.**

Both defects were in the ORACLE, both were found by the comparison, and the port - written the long
way - was right both times. That is the pair doing its job: **it is not a vote, it is a check, and
the expensive side can be the correct one.**

### 27.3 THE BATCH'S OWN TEST DRAFT HAD A COMMUTATIVITY HOLE

The first expectation for "the two indices are not interchangeable" swapped the index PAIR **and**
both weights: `b[0]*3 + a[0]*2` against `a[0]*2 + b[0]*3` - the same 41 by commutativity. Swapping
only the indices (weights held) gives `b[0]*2 + a[0]*3 = 26 + 3 = 29`, which is a real
discriminator. **A "swapped" case must swap ONE axis**, or it is an identity dressed as a test - a
new sub-shape of trap (XX), caught this time before compiling by reading the numbers.

### 27.4 THE LOOP IS GUARDED, SO COUNT 0 IS DRIVEN

`mtctr r6` / `cmpwi r6, 0` / `ble` above the body, plus the `bdnz` below, so count 0 is SAFE - the
third body in this closure with that shape, against two (`fn_80099F74`, `fn_8009A018`) that need the
guard they do not have. The census matches the formula: **12 / 12 / 11 / 11** over the 46 ordinals.

### 27.5 WHAT IT DID NOT DO

`fn_80090C58` (1 148 B, 287 instructions) is the last radar leaf and is NOT landed; `fn_8009A0F8` and
`fn_8009A2C0` are still gated behind `fn_805ED400` (asm, **in the 166**); `fn_800910D4` (1 456 B) is
untouched. The closure is **5 bodies / 4 560 B**: the 1 036-byte root (0.784 %) plus those four.

## 28. AP-FU (BATCH 19): THE LAST RADAR LEAF - `fn_80090C58` (1 148 B, 287 instructions), a destination that is NOT an argument, and a TRANSCRIPTION INSTRUMENT that counts its own citations

`atn_Model_updateMatrices`'s closure was **5 bodies / 4 560 B** after AP-FT. This batch takes its
largest non-root leaf - **1 148 PPC bytes, 287 instructions, the biggest single body any batch in
this layer has landed** - and the closure is **4 bodies / 3 412 B**, with
`atn_HUD_projectWorldPoints` moving **10 bodies / 5 716 B -> 5 bodies / 3 888 B**:

```
python tools/port_platform.py     -> 5/5 + 19/19 units, 91 + 49 + 509 passed, link 166 distinct
                                     228 = RESOLVED 62 + still-missing 166, NEWLY undefined: 0
python tools/port_code_check.py   -> 2048 ; differing: 0      (45 kinds, was 44)
python tools/port_code_proto.py   -> 49 implemented = 49 defined + 0 ; 24 = 18 + 6 refused
                                     0 INCOMPATIBLE; fn_80090C58 reads "(void) 2 inert"
python tools/port_chain.py atn_Model_updateMatrices     -> 4 bodies / 3 412 B   (was 5 / 4 560)
python tools/port_chain.py atn_HUD_projectWorldPoints   -> 5 bodies / 3 888 B   (was 10 / 5 716)
python tools/port_chain.py fn_80090C58                  -> 0 bodies to write
python tools/port_defsym.py       -> 609 = 382 + 224 + 3   (UNCHANGED: no data symbol)
python tools/port_boot_order.py   -> 158 READY / 3 BLOCKED  (UNCHANGED: not in the 166)
python tools/port_build.py --be   -> 990/990, 8 excluded
```

**The link does not move and the identity does not move**, for the fifth batch running: this body is
called only from `asm` bodies, so the link cannot see it and `port_code_price.py` cannot rank it. The
two tools that see it are `port_chain.py` (**4 / 3 412**) and the 2 048-case comparison.

### 28.1 THE DESTINATION IS NOT AN ARGUMENT - IT IS A POINTER WORD THE BODY ADVANCES

`fn_80090C58(pp, src, rec, count)` is `src/game_radar.c:718`, retail 0x80090C58. Per 0x1c-byte
record:

```
dst = *(u32*)pp                       the pointer is RELOADED, three times per iteration
A = src + rec[+0x04]*0x30   wA = rec[+0x08]
B = src + rec[+0x0c]*0x30   wB = rec[+0x10]
C = src + rec[+0x14]*0x30   wC = rec[+0x18]
*(u32*)pp = dst + 0x30
```

and inside: `dst[j] = A[j]*wA` (through a stack temp and six `psq_st` pairs, so it OVERWRITES),
then `+= B[j]*wB`, then `+= C[j]*wC` - **twelve multiplications per term, twenty-four `fadds`, and no
`PSMTXConcat` anywhere**, exactly as its sibling `fn_800909B0`. `r3` never changes; the WORD IT POINTS
AT is the thing that moves, and it is the only part of the output that is not a float. A
transliteration that hoisted the pointer into a local would compute all thirty-six numbers correctly
and leave the caller's word at the first matrix - so `TLS_CASE_AC_PP` is a new case block, the report
prints `pp=` before the array, and the tracked test asserts the word after count 0 / 1 / 2.

The three reloads are kept as three loads (`lwz r6, 0(r3)` at 0x80090E5C, 0x80090F9C, 0x80091034):
that is what makes a case whose destination ALIASES the pointer word a defined behaviour instead of
an assumption about the compiler.

### 28.2 THREE ASSIGNMENT REGIONS IN ONE ITERATION, AND WHY THE MODEL IS A REGISTER FILE

AP-FT's oracle was **table-driven** - twelve `(product register, matrix offset)` pairs - and it was
wrong twice, because MWCC reassigns across a body (trap (OOO)) and because a "scratch" register was
one half's product register (trap (PPP)). This body would have broken a table three times over, and
the retail says so in the instruction stream:

| register | first used as | then, at | becomes |
|---|---|---|---|
| `f28` | `wB` (0x80090D08) | 0x80090DE4 `fmuls f28, f17, f28` | B[9]*wB - **the last read of wB** |
| `f0` | `wC` (0x80090E6C) | 0x80090F08 `fmuls f0, f21, f0` | C[2]*wC - **after** the slot-3 and slot-5 multiplies at 0x80090EFC/0x80090EF0 |
| `f8` | term-1 slot 0 (0x80090D1C) | 0x80090DC8 | term-2 slot 0, then term-3 slot 1 (0x80090E9C) |
| `f15` | term-2 slot 10 (0x80090EA8) | 0x80090ECC | term-3 slot 6, after being slot 8's factor (0x80090EC0) |

So `o_fn_80090C58` is **one line per instruction with explicit register numbers** into `c->fpr[]` -
the design answer to (OOO)/(PPP) being *do not derive an assignment at all*. The port is the
INDEPENDENT second reading: one C local per register, arithmetic through `tls_fmuls`/`tls_fadds`. The
first run read `differing: 0` and the tracked test's sixteen hand-computed checks passed, so the pair
was right on its first attempt - which is worth recording precisely because AP-FT's was not.

### 28.3 THE MEASURED INSTRUMENT: A TRANSCRIPTION CAN COUNT ITS OWN CITATIONS

Every statement in this layer already carries the retail address it transcribes. That makes a
mechanical check available which no batch has used before, and it is one command:

```
retail  = the 212 instructions of `port_retail.py 0x80090C58 1148` in 0x80090CF4..0x80091040
cite    = every `@0x8009XXXX` in the function's text
```

The run reads: **212 retail instructions, 204 distinct addresses cited, 10 uncited - and they are
EXACTLY the ten `psq_l`/`psq_st` of the six consolidated pairs** (the other two are named in the range
note `(@0x80090DD8..@0x80090E34)`), plus the two guard instructions. So every non-`psq` instruction
of the loop body is cited once, and nothing is missing.

**IT IS MEASURED, NOT ASSERTED**: deleting one line - `fmuls f27, f27, f28` @0x80090DDC - from a COPY
of the transcription makes the check print **11 uncited** and name 0x80090DDC. That is how this
batch found its one real defect (a dropped `fmuls` in the second term's tenth slot) *before* the
first compile, and it is a strictly stronger instrument than reading: it cannot be fooled by a line
that looks right. **Trap (SSS): a transcription that carries its source addresses can be AUDITED BY
DIFFING THE ADDRESS SET AGAINST THE RENDERING, and the diff names the missing instruction.**

### 28.4 THE CASE SET: A TRIPLE INSTEAD OF A PAIR, AND THE CENSUS PREDICTED FROM THE FORMULA

`TLS_CASE_KINDS` 44 -> 45, kind **44 `TLS_CASE_ARBLEND3`**. Same two axes as AP-FT
(`count = m % 4`, 0 is SAFE and driven - the loop is guarded by `mtctr` + `cmpwi` + `ble` and closed
by `bdnz`) with the index axis widened from a PAIR to a TRIPLE over **eleven** tuples:
`count = m % 4`, `tuple = (m / 4) % 11`, divisor = the modulus above it (AP-FN trap (AAA)).

The eleven tuples are AP-FR's twelve **with the row that contains no `3` dropped**, and the reason is
what the axis has to reach: index 3 is the LAST of the four source matrices, so position A has a 3 in
rows 1/4/9, position B in rows 2/4/7, and position C in rows 3/6/10. Rows 4 (`{3,3,2}`), 6
(`{1,1,3}`) and 8 (`{0,0,2}`) put the SAME matrix in two terms with DIFFERENT weights - the
discriminator AP-FT added after its commutativity hole. All three weights are separate LCG streams,
so every eighth case multiplies a NaN / infinity / denormal / +-0.

**THE CENSUS WAS PREDICTED FROM THE FORMULA AND MATCHED**: 2 048 / 45 gives 45 ordinals, `m = 0..44`,
so `count = m % 4` is **12 / 11 / 11 / 11** and the run printed exactly that. Three more readings, all
mechanical, all on the emitted lines:

- **four distinct `pp` values**, exactly `0x8170E000 + 0x30*count` for count 0..3 - the pointer advance
  is compared on its own for every case;
- **every line's thirty-six-word region is a PREFIX**: `12*count` written words followed by
  `36 - 12*count` untouched `0xA5A5A5A5`. A body one iteration too long or too short breaks it;
- 45 distinct kinds appear in `oracle.out`, so the new kind is reached by the 2 048-case run and not
  only by the tracked test.

The tracked test `test_radar_accumulate3()` adds **16 checks** and every expectation is a small
integer computed by hand from the operands: `166 = 2 + 39 + 125`, `176`, `276`, `142` (only the second
and third indices swapped), `154` (only the first two), `63` and `96` from the SECOND record at
`+0x1c`, the pre-filled destination giving `166` and NOT `266`, and the pointer word after 0 / 1 / 2
records. **Each swap moves ONE axis and the weights are held**, so none of them is a commutativity.

### 28.5 THE TRAPS THIS BATCH ADDS

**(QQQ) A DESTINATION THAT IS A POINTER WORD IS PART OF THE OUTPUT.** `fn_80090C58` writes through
`*(u32*)r3` and advances it; a transcription that keeps the pointer in a local produces identical
floats and a WRONG answer to the only question the caller can ask afterwards. The case must SEED the
word, the report must print it, and the test must assert it - three places, because the comparison
alone would agree on both sides if the case seeded nothing.

**(RRR) A MODEL THAT IS A TABLE OF SLOTS CANNOT EXPRESS THREE ASSIGNMENT REGIONS IN ONE ITERATION.**
The answer to (OOO)/(PPP) is not a better table, it is a model of the REGISTER FILE: one statement per
instruction, explicit register numbers, `c->fpr[]` as the state. It is longer and it cannot be wrong
about which register holds what, because it never decides.

**(SSS) A TRANSCRIPTION THAT CARRIES ITS SOURCE ADDRESSES CAN BE AUDITED BY DIFFING THE ADDRESS SET
AGAINST THE RENDERING** - and the diff NAMES the missing instruction. Measured by deleting one line
from a copy: 10 uncited becomes 11 and the new one is 0x80090DDC. This is the first instrument in the
project that checks a transcription for OMISSIONS rather than for differences.

### 28.6 WHAT IT REFUSED, DID NOT PLACE, AND INTRODUCED

**Refused**: nothing new. The case set drives count 0..3, the destination is poisoned whole, and the
record array is seeded for all three records even when `count` is smaller - so no case reads a stale
field, and there is no input whose only reachable arm is a hang.

**Not placed**: nothing. **No data symbol**, so the fixed point stayed at **609 = 382 + 224 + 3** with
`NEWLY undefined: 0`.

**Introduced**: the body in `port/code/radar.c` (292 lines); ONE prototype; kind **44**; the eleven-
tuple lattice and `TLS_CASE_AC_PP`; `o_fn_80090C58` (256 lines, one per instruction) and the probe
arm; the report's `pp=` arm; `test_radar_accumulate3()` (16 checks); the emitter's skip-list entry
(44) and its comment; and **three traps (QQQ)/(RRR)/(SSS)**.

### 28.7 THE QUEUE NOW

`166 missing, READY 158 / BLOCKED 3`, share 0.488 %. **`atn_Model_updateMatrices`'s closure is 4
bodies / 3 412 B** and `atn_HUD_projectWorldPoints`'s is **5 bodies / 3 888 B**. What is left of the
root's closure: the 1 036-byte root itself (0.784 %), `fn_8009A0F8` (456 B) and `fn_8009A2C0` (464 B) -
both gated behind `fn_805ED460`, whose callee `fn_805ED400` is an ASM body **in the 166** - and
`fn_800910D4` (1 456 B). The radar tier of this closure is now COMPLETE: four bodies, 2 208 PPC bytes,
every one of them a one-body closure.

## 29. AP-FV (BATCH 20): THE TWO DMA PROGRAMMERS, A `rlwinm` CONVENTION ARBITRATED, AND A LANDED BODY CORRECTED - the FIRST batch in nine that MOVES THE LINK

`fn_805ED400` (LC -> RAM) and `fn_805ED430` (RAM -> LC) are `src/OSCache.c:222`/`:235`'s `asm` bodies:
**36 PPC bytes and 9 instructions each, retail 0x805ED400 and 0x805ED430**. They are the callees of
`fn_805ED460`/`fn_805ED500` - COMPILED bodies already in the 990 tree - which is what put them in
front of the focus pair: `fn_8009A0F8`'s closure names `fn_805ED460`, `fn_805ED460` calls these two,
and until they were native the pair could not link.

```
python tools/port_platform.py     -> 5/5 + 19/19 units, 91 + 49 + 518 passed
                                     link: 164 distinct (WAS 166), 228 = RESOLVED 64 + still-missing 164
                                     NEWLY undefined: 0
python tools/port_code_check.py   -> 2048 ; differing: 0      (47 kinds, was 45)
python tools/port_code_proto.py   -> 51 implemented = 51 defined + 0
                                     call sites 28 = compatible 18 + refused 10 + unclassified 0
                                     0 INCOMPATIBLE
python tools/port_chain.py fn_805ED400 / fn_805ED430 -> 0 bodies to write (both LANDED)
python tools/port_chain.py fn_8009A0F8              -> 1 body / 456 B, fn_805ED460 is COMPILED
python tools/port_boot_order.py   -> 156 READY / 3 BLOCKED (was 158 / 3), 0.488 %, NO entry-path line
python tools/port_defsym.py       -> 609 = 382 + 224 + 3   (UNCHANGED: no data symbol)
python tools/port_build.py --be   -> 990/990, 8 excluded
```

**THE LINK MOVES, AND THAT IS THE POINT OF THIS TIER.** Every batch since AP-FL has been invisible to
`port_code_price.py` because its bodies are called only from `asm` bodies. These two are called from
COMPILED C, so landing them takes the link from **166 distinct to 164** and the identity from
`228 = 62 + 166` to **`228 = 64 + 164`**, and the READY set from 158 to **156**. It is the first
identity change since AP-FJ.

### 29.1 WHAT THE TWO BODIES ARE, AND THE THREE PLACES THEY DIFFER

Nine instructions each, no memory access, no call:

```
fn_805ED400  DMA_U = (rotl32(blocks,30) & 0x1F) | ( src & 0x1FFFFFFF)      LC -> RAM
             DMA_L = (rotl32(blocks, 2) & 0x0C) |  dest             | 0x12
fn_805ED430  DMA_U = (rotl32(blocks,30) & 0x1F) | (dest & 0x1FFFFFFF)      RAM -> LC
             DMA_L = (rotl32(blocks, 2) & 0x0C) |  src              | 0x02
```

**THE WHOLE OBSERVABLE IS TWO SPRs**, so the kind publishes MODEL STATE into guest words (§17.4) and
the case is the three arguments. **The two bodies differ in exactly three places** and each is a check:
which pointer is masked into `U` (`src` vs `dest`), which goes into `L`, and the trigger nibble
(`0x12` vs `0x02`). The case's two axes are the BLOCK COUNT (a sparse table - `0, 1, 2, 3, 4, 127,
128, 0xFFFFFFFF` - because only blocks' bits 0..1 and 2..6 reach the fields, so `0..3` would exercise
one field and `0,4,8,...` the other) and the ALIGNMENT of both addresses (because the top three bits of
the masked pointer are CLEARED).

Census predicted from the formula and matched: 2 048 / 47 gives **43 ordinals per kind**, so
`blocks = m % 8` is **6 / 6 / 6 / 5 / 5 / 5 / 5 / 5** and all four alignments occur (`align =
(m / 8) % 4`, the divisor being the modulus above it - trap (AAA)). **Every one of the 86 emitted lines
was then recomputed from the operands by a THIRD implementation** (a 30-line Python transcription of
the two words, written from the retail words and not from either C side): **0 mismatches**. That is a
stronger instrument than reading the lines, and it is the first time this layer has re-derived a whole
kind's output outside the two implementations it compares.

### 29.2 THE `rlwinm` CONVENTION, AND WHY IT HAD TO BE ARBITRATED BEFORE ANYTHING WAS TRANSCRIBED

These bodies are two `rlwinm`s each, and the decomp spells them `extrwi`, `clrlwi`, `clrlslwi` - three
MWCC macros that are NOT instructions (trap (NNN)). The retail's own words are:

```
805ED400  rlwinm r6, r5, 30, 27, 31      805ED404  rlwinm r4, r4, 0, 3, 31
805ED410  rlwinm r6, r5,  2, 28, 29
```

and the question a transcription must answer is **which end the MB..ME range is counted from**. It is
not answerable from one instruction, and the project had already answered it WRONG once (§29.3). It is
answerable from a PAIR OF BODIES that set and clear the same bit, and the project has one:

```
LC enable   (fn_805ED2C0)   oris r4, r4, 0x100F     -> HID2 |= 0x10000000 (LCE, and platform[6])
LC disable                  rlwinm r4, r4, 0, 4, 2
                            -> the chunk renders it  & 0xEFFFFFFF   (chunk :13141, :16315)
```

Only the MSB-numbered reading makes the disable clear the bit the enable sets: `MB=4, ME=2` wraps to
"every bit except MSB-bit 3", and MSB-bit 3 IS LSB bit 28 = `0x10000000`. Under an LSB reading the
disable would clear `0x8`, a bit the enable word never touches. So:

```
rlwinm rA,rS,SH,MB,ME  ==  ((rS << SH) | (rS >> (32-SH))) & mask,   mask counts MB..ME from the MSB
```

and that is exactly what the project's renderer emits for all four words (`chunk_0378:16351`, `:16358`,
`:17142`). **Every `rlwinm`-derived expression already landed in this layer follows it** - `& 31`,
`>> 5`, `>> 4`, `>> 24`, `(x << 2) & 0x3FC`, `& 0xFFFFFF00`, `& 0xEFFFFFFF` - which is how the one
exception was found.

### 29.3 THE CORRECTION: `fn_805ED5A0` READ THE WRONG FOUR BITS, AND `differing: 0` COULD NOT SEE IT

`fn_805ED5A0` (AP-FS, §26.2) polls `HID2` with `rlwinm r4, r4, 8, 28, 31` and was landed - correctly
named and correctly reasoned about - as **`(HID2 >> 8) & 0xF`**, with §26.2 calling that "HID2's bits
20..23". Under the arbitrated convention it is `rotl32(v,8) & 0xF` = **`(HID2 >> 24) & 0xF`**, bits
24..27. Three independent readings agree: the convention above, the renderer's own line
(`chunk_0378:17142`), and the ISA's `extrwi` definition (`rS[(32-nb-sh)..(31-sh)]` = `24..27`).

**AND THE 2 048-CASE COMPARISON WAS BLIND TO IT, BY CONSTRUCTION.** The only branch that could separate
`>> 8` from `>> 24` is the permanent spin, and the case set is confined to the cell that terminates for
EVERY 4-bit extraction (trap (MMM), written by AP-FS itself). Both implementations said `>> 8`, so they
agreed; the case could not tell them apart; and `differing: 0` was true. **Trap (UUU): A PAIR OF
IMPLEMENTATIONS AGREES ON A SHARED MISREADING, AND THE ONLY INSTRUMENT THAT CATCHES IT IS A THIRD
READING OF THE INSTRUCTION** - here the renderer plus the enable/disable pair. The batch that found it
was the batch that had to transcribe the SAME instruction elsewhere.

The correction is in four places, and the fourth is the one that made it visible:

1. `port/code/cache.c` - `r4 = (r4 >> 24) & 0x0Fu;`
2. `port/code/oracle_ref.c` - the same line in `o_fn_805ED5A0`
3. the `ql=` field of the report - **an expression copied into the report is a THIRD COPY** of the
   semantics (trap (VVV)), and it was still `>> 8`;
4. the case SEED - `tls_case_dm_hid2` put the queue length at bits 8..11, i.e. the `q` axis of kind 42
   was **DEAD**: the body read 0 from `0xA0000000` on every case, and `q` only ever reached the
   printed line. It now sits at bits 24..27, and the census says what that bought: `ql=` was `0` on
   all 43 lines before and now reads **0..15 with the predicted 3 x 11 + 2 x 5 = 43**.

**THE CASE SET IS STILL SAFE UNDER BOTH READINGS**, deliberately: `q <= 15` and `len >= 15`, so
`>> 8` (which reads 0 from the new seed) and `>> 24` (which reads `q`) both terminate. A future edit
that made the queue larger than `len` would hang the harness, which is why it is not done.

### 29.4 THREE PLACES THE RUNNER AND THIS LAYER DIFFER, ALL NAMED

- **THE TRANSFER IS NOT MODELLED.** The runner replaces `0x805ED400`/`0x805ED430` at FUNCTION level
  (`recomp/replacements.c:7381`/`:7399`) with `memcpy(dst, src, (blocks == 0 ? 128 : blocks) * 32)`,
  so the retail bodies never execute there; here the transcription programs the two SPRs and moves
  nothing. **A caller's locked-cache contents are therefore whatever its CASE seeded** - trap (PP) at
  its sharpest - and the focus pair's case set will have to seed the scratchpad on both sides.
- **`mtdmau`/`mtdmal` HAVE NO CPU MODEL.** `cpu.c` has no DMA register; the chunk renders both as
  `ppc_fallback_instruction` (`chunk_0378:16371`). The oracle keeps two statics and the port keeps two
  platform statics, so the comparison is between two transcriptions of ONE rendering - the AP-FR
  `dcbz` situation, stated so it is not mistaken for a model.
- **THE TREE'S TYPES WIN AND THEY ARE NOT `const`.** `include/revolution/os/OSCache.h:24` declares
  `void fn_805ED400(void* dest, void* src, u32 blocks)` and `src/OSCache.c:248`'s compiled caller uses
  it; a `const void*` prototype is a CONFLICTING DECLARATION that fails the platform build. The first
  draft had one and the compiler said so in one line.

### 29.5 THE TRAPS THIS BATCH ADDS

**(TTT) AN `rlwinm`'s MASK IS MSB-NUMBERED AND ITS ROTATE IS A LEFT ROTATE - AND A FIELD ONE BODY
LEAVES ALONE CANNOT ARBITRATE IT, WHILE AN ENABLE/DISABLE PAIR CAN.** `rlwinm rA,rS,SH,MB,ME` is
`((rS << SH) | (rS >> (32-SH))) & mask`, where the mask keeps MB..ME counted FROM THE MSB. The
arbitration is a body that SETS a bit with `oris` and CLEARS it with `rlwinm`; a field that nothing
observes is a licence to guess, and the guess survives every comparison.

**(UUU) A PAIR OF IMPLEMENTATIONS CANNOT CATCH A SHARED MISREADING.** `differing: 0` is evidence about
the PAIR, not about the specification: both sides of §29.3 read the same four wrong bits for two
batches. The instruments that catch this class are a third reading of the instruction (the renderer, a
counterpart body) - never another run of the same two.

**(VVV) AN EXPRESSION COPIED INTO THE REPORT IS A THIRD COPY OF THE SEMANTICS.** The `ql=` field
re-derived `(HID2 >> 8) & 0xF` from the published word so the LINE would say what the body read - and
after the body was corrected the field still said `>> 8`, which is exactly the shape AP-FQ's `+0x11`
byte had (a field written at the wrong offset is invisible because both sides read it the same way).

### 29.6 WHAT IT REFUSED, DID NOT PLACE, AND INTRODUCED

**Refused**: the transfer itself (no engine is modelled - named, not hidden), and every input where
`DMAQL > len` (a permanent spin: derived and NOT driven, unchanged from AP-FS).

**Not placed**: nothing. **No data symbol**, so the data layer stayed at `609 = 382 + 224 + 3`.

**Introduced**: the two bodies in `port/code/cache.c` and a `tls_rotl32` helper; TWO prototypes (with
the tree's own non-`const` types); kinds **45/46**; the sparse block table and the alignment axis;
`TLS_CASE_DMA_ST` / `TLS_CASE_LCDMA_SRC` / `TLS_CASE_LCDMA_DST`; two oracle models, two probe arms, one
report arm; the platform's `tls_platform_dma_u/l` accessors and their two statics;
`test_lc_dma()` (9 checks); two emitter skip-list entries; **the `fn_805ED5A0` correction in four
places**; and **three traps (TTT)/(UUU)/(VVV)**.

### 29.7 THE QUEUE NOW

`164 distinct missing, READY 156 / BLOCKED 3`, share 0.488 %. **The focus pair's gate is now only
`fn_805ED460`, which is COMPILED** - so `fn_8009A0F8` (456 B) and `fn_8009A2C0` (464 B) can be landed
next, and after them `atn_Model_updateMatrices`'s closure is the 1 036-byte root plus `fn_800910D4`
(1 456 B) = **2 bodies / 2 492 B**.

## 30. AP-FW (BATCH 21): THE FOCUS PIPELINE - `fn_8009A0F8` (456 B, 114 instructions) and `fn_8009A2C0` (464 B, 116), the double-buffered locked-cache slice, and a model bug the SHAPE of the differing set found

`atn_Model_updateMatrices`'s closure was **4 bodies / 3 412 B** after AP-FV. This batch lands its
last two leaves that are not `fn_800910D4` - **920 PPC bytes, 230 instructions** - and the closure is
**2 bodies / 2 492 B**, with `atn_HUD_projectWorldPoints` moving **5 bodies / 3 888 B -> 3 / 2 968 B**:

```
python tools/port_platform.py     -> 5/5 + 19/19 units, 91 + 49 + 532 passed, link 164 distinct
                                     228 = RESOLVED 64 + still-missing 164, NEWLY undefined: 0
python tools/port_code_check.py   -> 2048 ; differing: 0      (49 kinds, was 47)
python tools/port_code_proto.py   -> 53 implemented = 53 defined + 0
                                     call sites 28 = compatible 18 + refused 10 + unclassified 0
                                     0 INCOMPATIBLE
python tools/port_chain.py fn_8009A0F8 / fn_8009A2C0 -> 0 bodies to write (both LANDED)
python tools/port_chain.py atn_Model_updateMatrices -> 2 bodies / 2 492 B   (was 4 / 3 412)
python tools/port_chain.py atn_HUD_projectWorldPoints -> 3 bodies / 2 968 B (was 5 / 3 888)
python tools/port_boot_order.py   -> 156 READY / 3 BLOCKED (unchanged), 0.488 %, NO entry-path line
python tools/port_defsym.py       -> 609 = 382 + 224 + 3   (UNCHANGED: no data symbol)
python tools/port_build.py --be   -> 990/990, 8 excluded
```

The link does not move (both bodies are called only from `asm` bodies), so the identity stays
`228 = 64 + 164` - but the CLOSURE now holds nothing but the root and one leaf.

### 30.1 WHAT THE TWO BODIES DO, AND THE FOUR WORDS THAT SEPARATE THEM

Each is a DOUBLE-BUFFERED LOCKED-CACHE PIPELINE: slice the caller's records into runs of at most 32,
DMA each run into one of two buffers (`0xE0001800` and `0xE0001AA0` / `0xE0001BA0`), blend the run
the PREVIOUS iteration fetched while the next is queued, and wait on the queue once per iteration.
The body keeps a five-word state block on its own frame (`cursor`, `remaining`, `i`, `base[2]`) and a
two-word record table (`table[k] = cursor & 31` at the moment buffer `k` was filled).

|  | `fn_8009A0F8` | `fn_8009A2C0` |
|---|---|---|
| record stride | 0x14 (`mulli ..., 20`) | 0x1c (`mulli ..., 28`) |
| second LC buffer | `0xE0001AA0` | `0xE0001BA0` |
| blend | `fn_80099F74` (two terms) | `fn_8009A018` (three terms) |
| destination | `r3` IS the array (`add r24, r24, r0`) | `r3` is the ADDRESS of a POINTER WORD |

**THE LAST ROW IS TRAP (QQQ) IN A SECOND BODY**, with one addition AP-FU's `fn_80090C58` did not
have: the pointer is read AFTER the queue wait - `lwz r5, 0(r24)` at 0x8009A44C sits BELOW
`bl fn_805ED5A0` at 0x8009A448 - and read AGAIN at 0x8009A468 to advance it. A transcription that
hoisted it above the call is right today and wrong the moment the wait can modify it.

**`rec = base[i] + (cursor & 31) * STRIDE` IS NOT A BYTE OFFSET** (the brief's instruction was to
transcribe it, not fix it): `table[k]` is the CURSOR's offset inside its 32-byte block, and it is
multiplied by the RECORD stride. The DMA's source is the same word rounded DOWN (`cursor & ~31`);
the two are computed from one register and mean different things.

**EVERY COMPARISON IS SIGNED** (`cmpwi`, `bge`, `bgt`), so a count with the top bit set is NEGATIVE:
it does not take the `>= 32` path, never stops the loop, and turns `mulli n, 20` into a wild byte
count. Derived, not driven - the same rule as AP-FM's unclamped count and AP-FK's signed modulus.

### 30.2 THE MODEL REUSED A REGISTER THE RETAIL KEEPS DISTINCT, AND THE SHAPE OF THE FAILURE SAID WHICH

The oracle is a transcription, and its first version kept the record pointer in `r5` - the register
the RETAIL uses for the DMA's byte count (`mulli r5, r30, 20`). The pipeline's `if` block then
overwrote `r5` **before** the blend consumed it, and the blend was handed `n * 20` as a RECORD
ADDRESS. The comparison read **20 differing cases out of 4 096**, and the set was the diagnosis:

**every one of them had `count` 33 or 40** - the only counts where the second slice's DMA runs, i.e.
the only ones that execute the `if` block that clobbers `r5`. `count = 32` was clean because
`remaining` is already 0 there and the block is skipped. A model bug that depends on a branch
produces a differing set with the BRANCH's shape, not the body's, and reading which cases differ is
what names the register. **Trap (XXX): a model's REGISTER ALLOCATION is part of the model; the retail
keeps the record in `r28` and the byte count in `r5`, and the port did too - the oracle was the side
that was wrong, for the third time in four batches** (AP-FT twice, here).

### 30.3 THE CASE SET: TWO AXES THAT REACH THE PIPELINE'S PARTS

`TLS_CASE_KINDS` 47 -> 49, kinds **47 (`TLS_CASE_FPA`) and 48 (`TLS_CASE_FPB`)**. 2 048 / 49 gives
**41 ordinals per kind**:

- **the COUNT**, from a table that straddles the 32-record slice boundary in both directions:
  `{0, 1, 2, 3, 31, 32, 33, 40}`. Count 0 returns before the prime; 1..31 is one slice; 32 is exactly
  one slice; **33 and 40 need a SECOND iteration and therefore the second buffer and the
  `(i + 1) & 1` fold** - without them the double-buffering, the reason the body exists, never runs.
- **the CURSOR's low five bits**, `{aligned, +4}`, because `table[i] = cursor & 31` multiplies into
  the record base.

Census predicted from the formula and matched: **6 / 5 / 5 / 5 / 5 / 5 / 5 / 5** over the eight counts
and **24 / 17** over the two alignments. Then three readings on the emitted lines, all mechanical:

- **the pointer word**: for kind 48 `pp=` is exactly `0x81720000 + count * 0x30`, and for count 0 it
  keeps the seeded value - 82 lines, 0 violations;
- **the shape**: count 0 leaves the whole 512-word destination at `0xA5A5A5A5`; `count >= 2` fills
  matrix 1; a non-zero count always writes the LAST word - 82 lines, 0 violations;
- **the digest**: 41 lines produce **36 distinct digests**, which is 35 non-zero counts (all
  distinct) plus the ONE all-poison digest the six count-0 lines share - i.e. `41 - 6 + 1`.

**THE RECORDS ARE SEEDED INTO THE LOCKED CACHE BY THE CASE**, because no DMA is modelled (trap (PP)):
the RAM the body hands `fn_805ED460` is never read, so the case writes the record arrays at
`0xE0001800` / `0xE0001AA0` / `0xE0001BA0` itself. The pattern has PERIOD = the stride in words and
is seeded PER BUFFER, which makes it invariant under the record-base shift while still differing
between `table = 0` and `table = 1` - a pattern with any other period would make the two read the
same record and the axis would be dead.

`test_focus_pipeline()` adds 14 checks and every expectation is a small integer from the operands:
`41 = 1*2 + 13*3`, `62 = 25 + 37`, `96 = 12*2 + 24*3`, **`87 = 37 + 50` for `cursor + 4`** (the
`(cursor & 31) * stride` term - and NOT 41), **`14 = 13 + 1` for matrix 32 out of the SECOND buffer**
(and matrix 32 is poison when the count is 32), `166 = 2 + 39 + 125` and `39 = 13 + 1 + 25` for the
three-term blend, and the pointer word after 0 and 2 records. **Two expectations in the first draft
were placeholders** (`85.0f` with the prose "= 39? no: 39") and were recomputed by hand before the
first compile - trap (XX)'s "the failure can arrive BEFORE the first run", fifth occurrence.

### 30.4 THE BORROWED `fn_805ED460`, AND WHY THE HARNESS COPY DOES NOT CALL THE CODE LAYER

`fn_805ED460` is a COMPILED tree body (`src/OSCache.c:248`), so the layer declares it and the two
harnesses get a transcription in `port/platform/test_guest_stubs.c` (§24.3's rule). The first version
transcribed the tree's whole loop and called `fn_805ED400` - **and `platform_test.exe` and
`boot_test.exe` then failed to link**, because those two harnesses link `port/platform` and nothing
from `port/code` (measured - that is how the comment got written). The stub now transcribes what the
BORROWER can observe and nothing else (trap (HHH)): it returns `(blocks + 127) >> 7`, which is the
queue length the caller hands `fn_805ED5A0`, and performs no transfer - which is exactly what the
transfer does here anyway (nothing). **Trap (YYY): A HARNESS STAND-IN MUST NOT DEPEND ON THE CODE
LAYER, BECAUSE TWO OF THE THREE HARNESSES DO NOT LINK IT** - and the failure is a link error in the
harness, not in the layer.

### 30.5 THE TRAPS THIS BATCH ADDS

**(WWW) A CASE THAT DOES NOT VARY THE CURSOR CANNOT SEE `(cursor & 31) * stride`.** The record base
is `base[i] + table[i] * stride`, and with an aligned cursor `table[i]` is 0 in every slice: the
whole indirection collapses and a transcription that treated the low five bits as a BYTE offset -
or dropped them - would produce identical output on every case. The axis is what makes trap (QQQ)'s
sibling visible, and the tracked test states it as a NUMBER (`87` against `41`).

**(XXX) A MODEL'S REGISTER ALLOCATION IS PART OF THE MODEL, AND THE SHAPE OF THE DIFFERING SET NAMES
THE REGISTER.** Twenty of 4 096 cases differed and every one had `count` 33 or 40 - the only counts
that execute the branch which clobbered the oracle's record pointer. The port was right; the third
oracle defect in four batches.

**(YYY) A HARNESS STAND-IN MUST NOT DEPEND ON THE CODE LAYER.** `platform_test` and `boot_test` link
`port/platform` only, so a stub that calls `fn_805ED400` fails to link there while working in the two
code harnesses - a failure that shows up as a LINK ERROR in a test, i.e. after the layer has already
compiled.

### 30.6 WHAT IT REFUSED, DID NOT PLACE, AND INTRODUCED

**Refused**: the transfer (no DMA engine - the LC contents are the case's), and every count with the
top bit set (a wild byte count and an unbounded loop: derived and NOT driven).

**Not placed**: nothing. **No data symbol**, so the data layer stayed at `609 = 382 + 224 + 3`.

**Introduced**: the two bodies in `port/code/focus.c`; TWO prototypes; kinds **47/48**; the count
table, the alignment axis and the two-buffer record pattern; `TLS_CASE_LCREC`, `TLS_CASE_FP_DST`,
`TLS_CASE_FP_PP`, `TLS_CASE_FP_SRC`; two oracle models plus the model of `fn_805ED460`; two probe
arms; one report arm (`cnt= d0= dl= dig= pp=`); the harness transcription of `fn_805ED460`;
`test_focus_pipeline()` (14 checks); two emitter skip-list entries; and **three traps
(WWW)/(XXX)/(YYY)**.

### 30.7 THE QUEUE NOW

`164 missing, READY 156 / BLOCKED 3`, share 0.488 %. **`atn_Model_updateMatrices`'s closure is 2
bodies / 2 492 B: the 1 036-byte ROOT (0.784 %) and `fn_800910D4` (1 456 B).** The head's closure is
**3 bodies / 2 968 B**. Everything else in both closures is native, so the next batch can be
`fn_800910D4`, then the root - and once the root is paid, `atn_HUD_projectWorldPoints` reads ZERO
bodies and its own 476-byte root becomes writable.


## 31. AP-FX (BATCH 22): `fn_800910D4` (1 456 B, 364 instructions) - the FOUR-term leaf, a transcription audited to 289 of 289 citations, and `ble`-as-`== 0` corrected in the TWO bodies that had it

`atn_Model_updateMatrices`'s closure was **2 bodies / 2 492 B** after AP-FW. This batch lands the
larger of the two - **1 456 PPC bytes, 364 instructions, 289 of them in the loop body**, the biggest
single leaf in the project - and the closure is **1 body / 1 036 B**, with
`atn_HUD_projectWorldPoints` moving **3 bodies / 2 968 B -> 2 / 1 512 B**:

```
python tools/port_platform.py     -> 5/5 + 20/20 units, 91 + 49 + 551 passed, link 164 distinct
                                     228 = RESOLVED 64 + still-missing 164, NEWLY undefined: 0
python tools/port_code_check.py   -> 2048 ; differing: 0      (50 kinds, was 49)
python tools/port_code_proto.py   -> 54 implemented = 54 defined + 0
                                     call sites 28 = compatible 18 + refused 10 + unclassified 0
                                     0 INCOMPATIBLE
python tools/port_chain.py fn_800910D4              -> 0 bodies to write (LANDED)
python tools/port_chain.py atn_Model_updateMatrices -> 1 body / 1 036 B     (was 2 / 2 492)
python tools/port_chain.py atn_HUD_projectWorldPoints -> 2 bodies / 1 512 B (was 3 / 2 968)
python tools/port_defsym.py       -> 609 = 382 + 224 + 3   (UNCHANGED: no data symbol)
python tools/port_build.py --be   -> 990/990, 8 excluded
```

The link does not move and the identity does not move, for the sixth batch running: this body is
called only from `asm` bodies, so neither the link nor `port_code_price.py` can see it. The tools that
do are `port_chain.py` (**1 / 1 036**) and the 2 048-case comparison.

### 31.1 THE FOURTH TERM, AND THE ONLY THING THAT SAYS SO

`fn_800910D4(pp, src, rec, count)` is `src/game_compass.c:66`, retail 0x800910D4, and it is
`fn_80090C58`'s body ONE TERM WIDER with a different record:

```
per 0x24-byte record:
    dst = *(u32*)pp                      the pointer is RELOADED, four times per iteration
    A = src + rec[+0x04]*0x30   wA = rec[+0x08]
    B = src + rec[+0x0c]*0x30   wB = rec[+0x10]
    C = src + rec[+0x14]*0x30   wC = rec[+0x18]
    D = src + rec[+0x1c]*0x30   wD = rec[+0x20]
    dst[j]  = A[j]*wA    then += B[j]*wB, += C[j]*wC, += D[j]*wD      (twelve words each)
    rec    += 0x24
    *(u32*)pp = dst + 0x30
```

**THE PROSE GIVES NO HELP AND THE STRIDE IS THE SPECIFICATION.** 364 lines of scalar
`lfs`/`fmuls`/`fadds`/`stfs` name no term; what fixes the count at FOUR is `addi r5, r5, 36` at
0x80091590 - a 0x24 record is four index/weight pairs after a spare word at `+0x00`, and the sibling's
0x1c record is three. A transcription that copied the sibling's `+0x14/+0x18` as the LAST pair would
read the fourth matrix never, compute three terms correctly, and be wrong on every record.

**THE FOUR `fadds` REGIONS ARE NOT FOUR PASSES.** MWCC fused them: the B term's twelve products are
computed in the A term's block (before A is published), C's while B is added, D's while C is added -
so five registers carry two meanings each. `f8` is `wA` then `B[0]*wB` then `C[1]*wC` then
`D[1]*wD`; `f0` is `A[0]` then `wC` then `C[2]*wC` then `wD` then `D[5]*wD` then the last region's
scratch; `f28` is `wB` and then `B[9]*wB` (its last read, 0x80091260). This is AP-FT's (OOO)/(PPP)
one body over, and the answer is the same: one C local per REGISTER, one statement per instruction.

**THREE OF THE FOUR STACK TEMPS ARE DEAD.** `r1+0x98` (the A term) is published by six
`psq_l`/`psq_st` pairs; `r1+0x68`, `r1+0x38` and `r1+0x08` are written and never loaded. They are C
locals anyway - omitting a store is an unmeasured judgement about what MWCC meant.

**THE DESTINATION IS A POINTER WORD** (trap (QQQ), third body with that shape), reloaded at
0x80091180, 0x800912D8, 0x80091418 and 0x80091548 and advanced by `stw r0, 0(r3)` at 0x800915EC.

### 31.2 THE CITATION INSTRUMENT AT FULL STRENGTH: 289 OF 289

AP-FU built the instrument (trap (SSS): a transcription that carries its source addresses can be
audited by diffing the address set against the rendering). This batch ran it as a SCRIPT over the
loop-body range and got a stronger result than AP-FU could claim:

```
python tools/cite_diff.py port/code/compass.c 0x800910D4 0x80091170 0x800915F0
  retail instructions in [0x80091170, 0x800915F0]: 289
  UNCITED: 0
  cited but not in the retail range: 0
```

**Every one of the 289 loop-body instructions is cited exactly once and nothing is cited that the
retail does not contain.** The first run read `UNCITED: 5`, and the five were the `psq_l` loads of the
six consolidated pairs - their `psq_st` partners were cited, so the pair was a single line whose
comment named only the first load (`@0x80091254, :6C, :7C, :8C, :9C, :AC` reads as one citation to a
regex). Writing all six addresses out took it to zero: **a citation that is abbreviated into a range
is not a citation**, and the instrument counted it correctly.

### 31.3 THE CASE SET: THE WHOLE RECORD BLOCK SEEDED, THE CENSUS PREDICTED, AND A THIRD IMPLEMENTATION

`TLS_CASE_KINDS` 49 -> 50, kind **49 `TLS_CASE_ARBLEND4`**. 2 048 / 50 gives **40 ordinals**
(`index = 49 + 50m <= 2047` -> `m <= 39`), so the mixed-radix lattice is `count = m % 4` and a
**QUADRUPLE** index table at `(m / 4) % 10`. Census predicted from the formula and matched:

```
count census  10 / 10 / 10 / 10        tuple census  4 4 4 4 4 4 4 4 4 4
pp = 0x8170E000 + count*0x30          0 violations over 40 lines
12*count words written, rest poison   0 violations
36-word payload digests              31 distinct = 30 non-zero counts + the ONE the ten count-0 lines share
```

**THE RECORD'S ROW DEPENDS ON THE RECORD** (`(m + 3r) % 10`). With one row for every record, a body
with the wrong STRIDE would read a neighbouring record whose fields are the same values again and
agree; three different rows make it read a different index and weight. The ten tuples put a `3` in
every position and repeat an index across two terms with DIFFERENT weights in four rows (AP-FT's
discriminator), and the fourth position differs from the third in all ten, so "the fourth pair is the
third read twice" is caught by every case.

**THE WHOLE 0x100-BYTE BLOCK IS SEEDED, NOT JUST THE THREE DRIVEN RECORDS** - and the measurement
that made it so is section 31.4's first mutation.

**THE THIRD IMPLEMENTATION.** AP-FV's instrument, applied to a body instead of two DMA programmers:
`build/a4_third.py` re-derives all 40 lines (36 words + the pointer word each = 1 480 words) from the
operands with its own f32 arithmetic and **0 mismatches**. Its FIRST run read 11 mismatches, and every
one was NaN-vs-NaN with a flipped sign: `cpu.c`'s `binary_fp` does not let the host decide what an
invalid operation produces - it substitutes the POSITIVE canonical NaN `0x7FF8000000000000`, while
x86's own default is negative. **Trap (AAAA): a third implementation of a float body must copy the
MODEL's NaN policy, not the host's** - and the 11 were the instrument's, not the body's, which is
trap (XX) ("the first failure of a new test is more often the test") in a new place.

### 31.4 FOUR MUTATIONS, MEASURED, AND ONE THAT IS A CRASH RATHER THAN A DIFFERING WORD

`differing: 0` is evidence about the PAIR (trap (UUU)), so the case set was tested by MUTATING the
port and reading WHICH cases differ (trap (XXX)):

| mutation | differing lines | shape |
|---|---|---|
| the D term reads the C pair (`+0x14/+0x18`) | **28** | all kind 49, counts 1/2/3 (2 at count 1) |
| the pointer store is dropped (`stw r0, 0(r3)`) | **30** | all kind 49, counts 1/2/3 - count 0 never enters |
| the C term's `fadds` is dropped | **30** | all kind 49, counts 1/2/3 |
| one iteration too many (`ctr = count + 1`) | **30** | all kind 49, counts 1/2/3 (the guard still stops count 0) |
| the record stride `0x24` -> `0x1c` | **the probe run FAILS** | no differing line at all |

**THE LAST ROW IS THE FINDING, AND IT NEEDED TWO ATTEMPTS TO PIN DOWN.** With only the three driven
records seeded, the sibling's stride made the probe read a record's fields out of the unseeded tail,
so the index word was the poison `0xA5A5A5A5`, the pointer went wild and the run CRASHED (trap (RRR):
a poisoned pointer field is a hang, not a failure). Seeding the whole block fixed *that*, and the
mutation still crashes - because **a record alternates an INDEX word and a FLOAT word, so a
misaligned read is a float used as an index** and no seeding can make both readings valid. The
detection is therefore the harness's exit status, which is loud but is not a differing word; that is
stated here rather than papered over. Seeding the whole block still buys something real: a body that
runs ONE ITERATION TOO MANY now reads a valid record 3 (words 27..35) and produces a differing word
instead of crashing - which is the fifth row of the table.

### 31.5 THE SECOND FINDING: `ble` IS NOT `== 0`, AND TWO LANDED BODIES HAD IT

The new body's guard was written `if ((s32)count <= 0)` because the retail is `cmpwi r6, 0` +
`bc 4,1` = **`ble`** (trap (II)), a SIGNED test. A census of every `if (count == 0u)` in `port/code`
found FOUR, and only two are wrong:

| body | retail word | correct guard | was |
|---|---|---|---|
| `fn_800909B0` (AP-FT) | `ble` @0x800909B8 | `(s32)count <= 0` | `count == 0u` - **WRONG** |
| `fn_80090C58` (AP-FU) | `bc 4,1` (ble) @0x80090CF0 | `(s32)count <= 0` | `count == 0u` - **WRONG** |
| `fn_8009A0F8` (AP-FW) | `bc 12,2` = **`beq`** @0x8009A118 | `count == 0u` | `count == 0u` - right |
| `fn_8009A2C0` (AP-FW) | `bc 12,2` = **`beq`** @0x8009A2E0 | `count == 0u` | `count == 0u` - right |

The difference is invisible to every instrument the project has: on 0..3 the two spellings are the
same function, and on `0x80000000` the retail returns while `== 0` would loop 2^31 times - i.e. the
cell that separates them is a HANG and is deliberately not driven (trap (MMM)), exactly as AP-FS
refused `DMAQL > len`. `differing: 0` therefore cannot see it, and the two bodies' own comments
already said `ble` - **an expression copied into the comment is a third copy (trap (VVV)) and it had
drifted from the code underneath it.** Corrected in four places (both ports, both models) and the
2 048-case run and all three tracked test sets are unchanged.

**Trap (ZZZ): AN EARLY-OUT WRITTEN `== 0` IS NOT THE INSTRUCTION'S `ble`.** `beq` and `ble` are two
different `bc` BO fields, a signed bound is not an unsigned one, and the corpus is full of bodies whose
only guard is that branch. Read the `bc` word, not the decompiled `if`.

### 31.6 THE TRAPS THIS BATCH ADDS

**(ZZZ) AN EARLY-OUT WRITTEN `== 0` IS NOT THE INSTRUCTION'S `ble`** - see 31.5. Two landed bodies
had it, four places were corrected, and nothing that can be driven sees the difference.

**(AAAA) A THIRD IMPLEMENTATION OF A FLOAT BODY MUST COPY THE MODEL'S NaN POLICY, NOT THE HOST'S.**
`cpu.c` substitutes the positive canonical NaN for an invalid operation and quietens a NaN operand
keeping its sign; x86's default NaN is negative. A Python transcription that writes `a * b` disagrees
on every `inf * 0` in the case set - 11 words over 40 lines, all of them the instrument's error.

**(BBBB) A RECORD THAT ALTERNATES AN INDEX WORD AND A FLOAT WORD CANNOT BE MADE SAFE UNDER A WRONG
STRIDE** - a misaligned read is a float used as an index, so the detection is a CRASH and not a
differing word. Seed the whole block anyway (it turns "one iteration too many" from a crash into a
differing word), and state that the stride mutation is caught by the harness's exit status.

### 31.7 WHAT IT REFUSED, DID NOT PLACE, AND INTRODUCED

**Refused**: every count with the top bit set (the retail returns; a `== 0` reading would loop 2^31
times - derived and NOT driven), and every record index outside 0..3 (the `mulli` is signed and an
index with the top bit set is a wild address).

**Not placed**: nothing. **No data symbol**, so the data layer stayed at `609 = 382 + 224 + 3` and
`NEWLY undefined: 0`.

**Introduced**: the body in `port/code/compass.c` (a NEW unit for `game_compass.c`, which
`code_sources()` globs so there is no list to edit); ONE prototype; kind **49**; `TLS_CASE_A4_REC`
(0x100 bytes, seeded whole) and `TLS_CASE_A4_WORDS`; `tls_case_a4_count` / `_index` (the ten-tuple
quadruple table) / `_weight` / `_word`; one oracle model (`o_fn_800910D4`, one line per instruction)
and its driver arm; one probe arm; the report arm for kinds 44+49; `test_compass_accumulate4()`
(**19 checks**); one emitter skip-list entry; `tools/cite_diff.py`, `build/a4_third.py` and
`build/a4_census.py` (the three instruments); **the `ble`-as-`== 0` correction in four places**; and
**three traps (ZZZ)/(AAAA)/(BBBB)**.

### 31.8 THE QUEUE NOW

`164 missing, READY 156 / BLOCKED 3`, share 0.488 %, `NEWLY undefined: 0`. **`atn_Model_updateMatrices`'s
closure is 1 body / 1 036 B - THE ROOT ITSELF, 0.784 %, the last body of weight in the project (1.6x
the entire 164).** `atn_HUD_projectWorldPoints`'s closure is **2 bodies / 1 512 B**, and it reads ZERO
bodies once the root is paid - which is when its own 476-byte root (0.342 %) becomes writable.
Everything else left in `port_code_price.py` is worth under 0.026 %.


## 32. AP-FY (BATCH 23): THE ROOT - `atn_Model_updateMatrices` (1 036 B, 259 instructions) - the whole pipeline behind one dispatch, a MODELLED STACK FRAME (the refusal that finally expired), and two case-set holes the MUTATIONS found

`atn_Model_updateMatrices`'s closure was **1 body / 1 036 B: itself** before this batch, and now it
reads **0 bodies**. `atn_HUD_projectWorldPoints`'s closure moves **2 bodies / 1 512 B -> 1 / 476 B -
ITS OWN ROOT**, which is the last thing standing between Phase 1 and the end of its timeline work:

```
python tools/port_platform.py     -> 5/5 + 20/20 units, 91 + 49 + 566 passed, link 164 distinct
                                     228 = RESOLVED 64 + still-missing 164, NEWLY undefined: 0
python tools/port_code_check.py   -> 2048 ; differing: 0      (51 kinds, was 50)
python tools/port_code_proto.py   -> 55 implemented = 55 defined + 0
                                     call sites 28 = compatible 18 + refused 10 + unclassified 0
                                     0 INCOMPATIBLE
python tools/port_chain.py atn_Model_updateMatrices   -> 0 bodies to write  (was 1 / 1 036)
python tools/port_chain.py atn_HUD_projectWorldPoints -> 1 body / 476 B      (was 2 / 1 512)
python tools/port_defsym.py       -> 609 = 382 + 224 + 3   (UNCHANGED: no data symbol)
python tools/port_build.py --be   -> 990/990, 8 excluded
```

The link does not move, for the seventh batch running (`asm`-only caller). What moves is the
CLOSURE, and with it the project's whole remaining Phase 1 shape: **one 476-byte body.**

### 32.1 THE TWO READINGS AGREE MECHANICALLY, AND GETTING THERE TOOK THREE FIXES TO THE INSTRUMENT

AP-FN's `build/asm_diff.py` canonicalises the `src` `asm` block and the retail rendering and prints
the positions where they differ. On this body it read **44 differences**, and every one was the
INSTRUMENT:

1. **`bl <name>` vs `bl <address>`**: the table of callees was three hardcoded names. It is now read
   from `build/symbols.map`, plus four DECOMP names that the map does not carry at all -
   `atn_Matrix_copy` is `0x8008CD1C` and the map calls it `fn_8008CD1C` (**trap (B)**: an address
   that is not in the symbol's name is not cross-checked);
2. **A MWCC MACRO IS NOT AN INSTRUCTION** (traps (NNN)/(TTT)): `extlwi rA,rS,n,b` is
   `rlwinm rA,rS,b,0,n-1`, `extrwi` is `rlwinm rA,rS,b+n,32-n,31`, `clrlwi` is `rlwinm rA,rS,0,n,31`,
   `srwi` is `rlwinm rA,rS,32-n,n,31` and `slwi` is `rlwinm rA,rS,n,0,31-n`. The retail prints the
   `rlwinm`; the decomp prints the macro. All five are expanded now;
3. **`lis rX, 57344` and `lis rX, -8192` are the same halfword** - the src prints it unsigned and
   the retail signed - so a `lis` immediate is canonicalised to its 16-bit value.

With those three in place: **259 src instructions = 259 retail, DIFFERENCES: 0.** The same script on
AP-FX's `fn_800910D4` reads **364 = 364, DIFFERENCES: 0** as well, so the previous batch's body is
confirmed by the same instrument it introduced.

### 32.2 WHAT THE BODY IS: A DISPATCHER WHOSE BRANCHES ARE THE OBJECT GRAPH

```
r31 = fn_8008D784(self)                       the model context: every later branch reads it
atn_Matrix_copy(self+0x60, a);  self->0x5c = ctx->0x48
if ((self->0x20c & 0x10) && (self->0x20c & 0x20) && fn_8008E2D4(sys_getMainManager()) == 3)
        self->0x5c = -1;  r30 = self+0x1c4            else r30 = self+0x164+0x18*ctx->0x48
r5  = area_getAreaId(ctx+0x30) * 0x30         the FIVE-instruction range test (below)
r29 = *(*(r30+8)+0x38)                        the definition block
r28 = fn_8008EECC(ctx+0x30)                   the matrix array
r24 = fn_80476130(r30)                        one matrix
DCZeroRange(self->0x58, def->0x10 * 0x30)     the destination is ZEROED first
then ONE half (r25) and ONE loop, and then, if any of def->0x1c/0x24/0x2c is non-zero, the pipeline
```

**`r25` IS A FIVE-INSTRUCTION UNSIGNED RANGE TEST AND IT PICKS THE HALF**: `r5 = area*0x30` goes
through `subfic r0,r5,0x1800` / `orc r4,r4,r5` / `srwi r0,r0,1` / `subf r0,r0,r4` / `srwi r25,r0,31`.
Because `0x1800 | ~r5` is `0xFFFFFFFF` for every small `r5`, `r25` is 1 for a small area id and 0 only
when `r5`'s bit 31 is set - and `0x08000000 * 48 == 0x80000000 (mod 2^32)` is the smallest area id
that does it. `r25 = 1` takes `fn_8009A504` / `fn_8009A490` / `fn_8009A0F8` / `fn_8009A2C0`;
`r25 = 0` takes `fn_80090834` / `fn_800908FC` / `fn_800909B0` / `fn_80090C58`. Both halves end in
`fn_800910D4`.

**AND THE TWO HALVES ARE NOT A COIN FLIP THE CASE MAY IGNORE.** In the `r25 = 0` half the two
non-indexed bodies are handed `area_getAreaId`'s answer as their COUNT (`mr r6, r3`), so the value
that produces `r25 = 0` also produces the iteration count. **MEASURED**: the first row table had one
cell with both "huge area" and "idx NULL" set, and the oracle ran it for twenty seconds without
finishing. That cell is derived and NOT driven (trap (MMM)), and it is the reason the ten rows carry
`huge = 1 => idx non-null`.

### 32.3 THE REFUSAL THAT EXPIRED: A BODY WHOSE OWN STACK IS OBSERVABLE

Every landed body before this one kept its stack temps as C LOCALS, because nothing ever
dereferenced them (AP-FU stated it: "this layer has no guest stack"). **The root breaks that:** it
hands `r1+0xa0`, `r1+0x70`, `r1+0x40` and `r1+0x10` to `atn_Matrix_concat` as the OUTPUT MATRIX and
`r1+0x8` to `fn_8009A0F8`/`fn_8009A2C0`/`fn_800910D4` as the ADDRESS OF A POINTER WORD. A host
local's address truncated to 32 bits is not a guest address, so the frame must live in MAPPED GUEST
MEMORY.

`port/platform/tls_platform.h` gains **part 7**: `TLS_GUEST_CODE_FRAME = 0x817FF000`, 16 KiB inside
MEM1, above `__ArenaHi` (0x81700000) so the game's allocator never hands it out and above every case
block (they top out at 0x81721FFF). The port's `r1` is that constant; the ORACLE's is 0x81200000.
The two never have to agree because every temp is transient - but **the oracle's choice had to be
made twice**, which is section 32.4.

### 32.4 THE FIRST TWO FAILURES WERE THE PAIR, AND THE SECOND WAS THE CASE

`differing: 0` is evidence about the pair (trap (UUU)), so both halves were measured, and both were
wrong in ways the comparison could see.

**1. THE ORACLE'S FRAME ALIASED ITS CALLEES' FRAMES.** The model was written with `r1 = 0x81000000` -
the address AP-FT, AP-FU and AP-FX all chose - and the FIRST run read **18 of 2 048 differing**,
every one a kind-50 case with `count >= 1`, i.e. exactly the cases that call a callee.
`o_fn_80090C58` and `o_fn_800910D4` put a temp at `r1+0x08`, which IS the root's destination pointer
word. **Trap (CCCC): a modelled frame is a GLOBAL guest address, and two models that share one ALIAS
each other** - and the differing set's shape (only `count >= 1`, only one kind) is what named the
callee rather than the body. The root's oracle frame is 0x81200000 and the batch read `differing: 0`.

**2. THE MUTATIONS FOUND TWO CASE-SET HOLES - AND THE SECOND ONE WAS IN MY OWN TEST.**

| mutation on the port | differing lines | shape |
|---|---|---|
| the `-1` store dropped | **16** | the four `-1` rows x four counts |
| the copy loop's `atn_Matrix_concat` arguments swapped (B*A for A*B) | **6** | kind 50, counts 1-3 |
| `r30 = r4 + 0x164` -> `0x1c4` (the WRONG sub-context) | **0, before the fix** | - |
| `if (r25 == 0)` -> `if (r25 != 0)` (the two halves swapped) | the run does not complete | a model hang |

**The third row is a case-set hole and the batch closed it.** Both sub-context words
(`self+0x164+8` and `self+0x1c4+8`) pointed at the SAME block, so a body that read the wrong one read
an IDENTICAL one and agreed - the same shape as AP-FW's dead `q` axis (**trap (WWW)'s family**). The
`-1` path now gets its own `TLS_CASE_MD_SUB2`/`MD_DEF2` with a DIFFERENT loop count (`(cnt+1)&3`),
and the same mutation reads **24 differing = the six non-`-1` rows x four counts**. **Trap (DDDD): a
case that plants the same block at two different pointers cannot see WHICH ONE WAS READ.**

The tracked test had the same class of defect one level up: its first version poisoned the whole
`self` block and planted only `self+0x164+8`, leaving `self+0x164+4` - the pointer `fn_80476130`
dereferences - at 0xA5A5A5A5, and the suite **crashed** (trap (RR): a poisoned pointer field is a
crash, not a failure). And two of its hand-computed expectations were WRONG: `out[4]` is `mR[1][0]`
(the rotation's `-1`), not the translation, and the translation lives at `out[7]` (**trap (XX)**'s
ninth and tenth occurrences, both caught by reading the values).

### 32.5 THE CASE SET: 40 ORDINALS, A TEN-ROW TABLE, AND `nr=` AS A STRUCTURAL OBSERVABLE

`TLS_CASE_KINDS` 50 -> 51, kind **50 `TLS_CASE_MODELMTX`**. 2 048 / 51 gives **40 ordinals**, and
the two axes are `count = m % 4` (the loop's and the pipeline's counts) over a **ten-row table** at
`(m / 4) % 10` - the divisor is the modulus above it (trap (AAA)). Census predicted and matched:

```
count census  10 / 10 / 10 / 10          row census  4 4 4 4 4 4 4 4 4 4
p58 = 0x81721A00 on all 40 lines         0 violations
self->0x5c = 0 on 24 lines, -1 on 16     0x30 bit 4 -> 0x30 bit 4 and 5 + fn_8008E2D4 == 3
nr= 3 (16 lines) / 4 (8) / 5 (12) / 6 (4)   the five borrowed callees, counted - DERIVED, not
                                            assumed: 2 fixed + 1 or 2 area calls, +2 on the -1 path
```

`nr=` is the batch's structural observable: the five borrowed bodies are RECORDERS in
`code_cases.h` (the real port links the tree's own compiled copies), so how many of them ran IS the
call structure, and it is compared line by line. The predicted census is `2 + 1 or 2` on the
ordinary rows and `4 + 1 or 2` on the `-1` rows = **16 / 8 / 12 / 4**, which is what the run printed.

Six planted blocks (`self`, the model context, two sub-contexts, two definition blocks, three
record blocks, the index array, four matrices, the destination) and a **twenty-matrix destination**,
because the worst case writes `4 * count` of them: `fn_8009A504`, the copy loop, `fn_8009A2C0` and
`fn_800910D4`.

### 32.6 THE TRAPS THIS BATCH ADDS

**(CCCC) A MODELLED FRAME IS A GLOBAL GUEST ADDRESS, AND TWO MODELS THAT SHARE ONE ALIAS EACH
OTHER.** AP-FT/AP-FU/AP-FX all chose `r1 = 0x81000000` and all are leaves, so nothing collided. The
root CALLS models that have frames, and a callee's temp store at `r1+0x08` overwrote the caller's
destination pointer word: 18 of 2 048 cases, every one with `count >= 1`. Give every model that
calls another its own frame, and read the shape of the differing set to find out WHICH callee.

**(DDDD) A CASE THAT PLANTS THE SAME BLOCK AT TWO DIFFERENT POINTERS CANNOT SEE WHICH ONE WAS
READ.** The two sub-context words pointed at one block, so `0x164 -> 0x1c4` was a mutation with 0
differing lines. Two blocks with different loop counts turn it into 24. The instrument that catches
this class is a MUTATION, not the comparison: `differing: 0` was true both before and after.

**(EEEE) A BODY THAT PASSES ITS OWN FRAME'S ADDRESSES TO ITS CALLEES NEEDS THE FRAME MODELLED.**
"this layer has no guest stack" was true for 22 batches because every temp was a C local. The root
hands `r1+0xa0` to `atn_Matrix_concat` and `r1+0x8` to three bodies that DEREFERENCE it, so the frame
is `TLS_GUEST_CODE_FRAME` - 16 KiB of MEM1 above `__ArenaHi`. A host local truncated to 32 bits is
not a guest address, and the failure would have been a wild write rather than a differing word.

### 32.7 WHAT IT REFUSED, DID NOT PLACE, AND INTRODUCED

**Refused**: the `huge area AND idx NULL` cell (the area id is that half's iteration count, so it is
a 0x08000000-iteration hang - derived and not driven), and `fn_8009A0F8`'s count in the `r25 = 1`
half, which is 0 because ONE locked-cache buffer cannot hold two strides' record patterns at once.

**Not placed**: nothing. **No data symbol**, so the data layer stayed at `609 = 382 + 224 + 3` and
`NEWLY undefined: 0`.

**Introduced**: the body in `port/code/compass.c`; ONE prototype; kind **50**; **`tls_platform.h`
part 7** (`TLS_GUEST_CODE_FRAME`, the modelled `r1`); eleven case blocks including `MD_SUB2`/`MD_DEF2`;
the ten-row lattice and `tls_case_md_*`; **the five RECORDERS** (`fn_8008D784`, `fn_8008E2D4`,
`fn_8008EECC`, `area_getAreaId`, `sys_getMainManager`) that the two harnesses link; one oracle model
(`o_atn_Model_updateMatrices`) and its driver arm; one probe arm; one report arm
(`w5c= p58= m60= nr= d0= dl= dig=`); `test_model_update_matrices()` (**14 checks**); one skip-list
entry; **three fixes to `build/asm_diff.py`** (callee resolution from `symbols.map` + four decomp
names, five macro expansions, the `lis` halfword); and **three traps (CCCC)/(DDDD)/(EEEE)**.

### 32.8 THE QUEUE NOW

`164 missing, READY 156 / BLOCKED 3`, share 0.488 %, `NEWLY undefined: 0`. **`atn_Model_updateMatrices`
reads ZERO bodies and `atn_HUD_projectWorldPoints` reads ONE: itself, 476 B, 0.342 %.** That is the
last body of the Phase 1 timeline. Everything else left in `port_code_price.py` is under 0.026 %.

## 33. AP-FZ (BATCH 24): THE FIRST NATIVE LINK ATTEMPT - the gap is exactly the 164, the DATA layer is already a command line, and the wall is a RELOCATION, not a body

Phase 1 had never linked an executable out of its 55 proven bodies: `port/code` and `port/platform`
are linked only by three HARNESS programs whose `main` is a test. Item (d) is "make the native build
execute", so the first question is not a DMA engine or a GX hook - it is **can one native executable
be linked at all, and what does it still need.** `python tools/port_native_link.py` answers it in one
run, and the answer is a ladder:

```
undefined symbols the 990 tree leaves: 164
data layer: 382 --defsym option(s) from build/defsym_args.rsp
pass 1: link 990 object(s) + 25 source(s), no stubs
pass 1: 219 undefined reference line(s), 163 distinct symbol(s) - these ARE the gap
pass 2: link again with a stub per gap symbol
LINK FAILED: relocation truncated to fit: IMAGE_REL_AMD64_REL32 against
             `PlayRecordCallback_805F7050' defined in *ABS* section
```

### 33.1 THE LADDER, AND WHY EACH RUNG IS A MEASUREMENT

1. **548 distinct undefined** when the 990 transformed units are linked alone with nothing else
   (605 reference lines). That is what "the tree" means by itself: it has no data layer and no
   runtime.
2. **548 -> 166** by feeding the DATA layer that `port_defsym.py` has been deriving all along:
   `build/defsym_args.rsp`, 382 `--defsym name=0xADDR` options. **They had never been passed to a
   LINK**, because the three harnesses link only the port and the port needs none of them. Two more
   (`_stack_end` 0x808893B0, `_stack_addr` 0x808993B0, both derived by `port_image.py`) close it.
3. **166 -> 164 distinct, and they are EXACTLY the set `port_code_price.py` ranks** (163 or 164
   depending on whether one stub file is counted): the native build's gap is not mysterious, it is
   the same 164 bodies the whole crawl has been about. **That is the strongest confirmation the price
   list has ever had**: an independent instrument - the linker - names the same set.
4. **And then a wall that is not about bodies at all.** `--defsym` places a guest address in the ABS
   section, and x86-64 code that takes its ADDRESS emits `IMAGE_REL_AMD64_REL32`, a 32-bit
   PC-relative form that cannot reach `0x8xxxxxxx`. `OSReset.o` taking the address of
   `PlayRecordCallback_805F7050` is the first instance.

### 33.2 WHAT THE WALL MEANS, STATED PLAINLY

**The guest data layer cannot be LINKER-FIXED.** `--defsym lbl_X=0x80xxxxxx` is a device for a
DEAD-symbol model, not for a program that dereferences those addresses: the platform layer maps MEM1
AT its guest address (0x80000000), so the symbol's value is right, but every reference to it must be
a 64-bit absolute relocation and the compiler is emitting a 32-bit relative one.
`-mcmodel=large` alone does not change it, so the next session's first question is a BUILD-FLAG and
code-model question - `-mno-direct-extern-access`, `-fno-pic`/`-no-pie`, or MSVC's `/LARGEADDRESSAWARE`
equivalent - and it is not a transliteration question. **Nothing in the 164 is what stops the link;
the link stops one layer below them.**

### 33.3 WHAT IT INTRODUCED, AND WHAT IT REFUSED

**Introduced**: `tools/port_native_link.py` - a two-pass link probe that ASKS THE LINKER for the gap
(pass 1, no stubs), generates one stub per gap symbol (pass 2) where a stub RECORDS and HALTS rather
than returning a value the guest could mistake for an answer (the rule `tls_guest_call.h` already
states for an unbound indirect call), links the 990 units + `port/code` + `port/platform` + a
generated `main` through a RESPONSE FILE (990 objects plus stubs is past the command line), and
prints the remaining undefined set.

**Refused**: guessing an entry point. **The retail entry `0x80004050` and the whole `__start`
scaffold above `WinMain` are `asm` bodies, and `WinMain` itself has no C body anywhere in the tree**
(it is one of the five `unresolved` symbols). A native `main` can therefore run the boot sequence the
platform layer owns - map, load, bootinfo, arena - and must STOP there. Starting the guest needs a
decision the project has not taken, and the probe says so in its own output rather than pretending.

**Not placed**: nothing. **No data symbol**, so the data layer stayed at `609 = 382 + 224 + 3`.
**No runner byte moved** and no `port/` file changed, so `port_platform.py`'s identity, the 2 048-case
comparison and the 990/990 build are all untouched by this batch.


## 34. AP-GA (BATCH 25): THE FIRST NATIVE EXECUTABLE BOOTS - and the wall AP-FZ named is NOT a code model: it is ONE FUNCTION that the data layer had placed as data, found by a name-mangling blindness in the classifier

Four items in a row land, and each one is a measurement rather than a reading:

1. **`python tools/port_native_link.py --run` LINKS AND RUNS.** Pass 1 asks the linker for the gap and
   reads **164 distinct undefined with NO `relocation truncated to fit` line**; pass 2 stubs them and
   links `build/native.exe`; `--run` executes the boot sequence the platform layer owns and prints it.
   **That is the first native execution in the project.** Exit 0.
2. **THE FLAGS THE BRIEF SENT THIS SESSION AFTER WERE MEASURED AND ARE NOT THE FIX** (section 34.1).
   Exactly one of them - `-mcmodel=large` - makes the link succeed, and it is REFUSED, because the
   reference it produces is a 64-bit pointer into unconverted PowerPC (trap (HHHH)).
3. **THE REAL BLOCKER WAS ONE SYMBOL AND IT WAS A CLASSIFIER HOLE, NOT A CODE MODEL** (34.2): the
   tree RENAMES guest symbols with `#define` (15 lines, all in `OSReset.c`), the classifier matched
   only the MANGLED name, so `PlayRecordCallback_805F7050` - a FUNCTION with 450 PPC bytes and 1 204
   instructions of `asm` in `src/OSReset.c` - was read as an ABSENT symbol and placed as DATA at its
   guest address. Placing it is what made `OSReset.o`'s call truncate.
4. **AND THEN THE SECOND FINDING, WHICH IS BIGGER THAN THE LINK** (34.3): **the 990 tree DEFINES the
   host runtime's own names** - `exit`, `abort`, `memcpy`, `memset`, `malloc`, `free`, `puts`,
   `strlen` are all defined by the tree in the image - so the CRT's `exit()` call runs the GUEST's
   `exit` (`src/init_user.c:28`), which walks the guest `_dtors` chain and calls the first word it
   finds there. The first native program booted, printed nothing (buffered), returned from `main`, and
   then **crashed in `exit` on `call *0x8072D440`** - i.e. the boot sequence had SUCCEEDED and the
   crash was the exit path.

```
python tools/port_platform.py     -> 5/5 + 20/20 units, 91 + 49 + 566 passed, link 165 distinct
                                     229 = RESOLVED 64 + still-missing 165, NEWLY undefined: 0
                                     CALLED 164 = A 160 + B 1 + C 2 + D 1, absent 1 (WinMain)
python tools/port_code_check.py   -> 2048 ; differing: 0      (51 kinds - UNCHANGED)
python tools/port_code_proto.py   -> 55 implemented = 55 + 0 ; 28 = 18 compatible + 10 refused
                                     0 INCOMPATIBLE
python tools/port_defsym.py       -> census 609 = placed 381 + CODE 225 + unresolved 3
                                     (WAS 382 + 224 + 3: ONE symbol moved from DATA to CODE)
python tools/port_code_price.py   -> 165 = 160 with a chunk label + 5 with NEITHER, share 0.488 %
python tools/port_boot_order.py   -> 165 missing, READY 157 / BLOCKED 3 (WAS 156 / 3), 0 on the entry path
python tools/port_build.py --be   -> 990/990, 8 excluded
python tools/port_native_link.py --run
  data layer: 381 --defsym option(s)
  pass 1: link 990 object(s) + 25 source(s), no stubs
  pass 1: 221 undefined reference line(s), 164 distinct symbol(s)   <- NO truncated line
  pass 2: link again with a stub per gap symbol
  LINKED: build/native.exe  (164 stubs, each HALTS and names itself)
  run exit 0
    native: MEM1 0x80000000 + 64 MiB and MEM2 0x90000000 + 64 MiB mapped
    native: image ORIG/MAIN.DOL loaded: entry 0x80004050, 10 section(s) (10 in MEM1, 0 in MEM2, 0 outside)
    native: 8178720 file byte(s), image end 0x808893A0, bss 0x807C66C0 + 0xC2CF0 -> static end 0x808893B0
    native: boot info written; arena MEM1 0x8089B3C0..0x81700000 MEM2 0x90002000..0x93FE0000 (read back)
    native: stack 0x808893B0..0x808993B0, SDA 0x808856C0 / 0x808885A0, timebase 60750000 Hz
    native: 164 stub(s) linked, 0 reached
```

Every boot value is the one the state table already quoted (`_stack_end` 0x808893B0, `__ArenaLo`
0x8089B3C0, `__ArenaHi` 0x81700000, SDA 0x808856C0 / 0x808885A0), and the entry is the retail
0x80004050. **Nothing in the run is new arithmetic; what is new is that it is the PROGRAM's own
reading of the image it loaded.**

### 34.1 THE FLAG LADDER, MEASURED ON FOUR REFERENCE SITES (the brief's first two hours)

Four micro-sites, one per reference form, compiled with the project's own flags plus each candidate
and inspected with `objdump -r`, then LINKED with `--defsym` and RUN:

| reference form | `-O1` | `-mcmodel=large` | `-mno-direct-extern-access` | `-fno-pic -no-pie` | `-fno-plt` |
|---|---|---|---|---|---|
| data read `lbl[0]` | REL32 -> `.refptr` (ADDR64) | same | same | same | same |
| data address `&lbl` | REL32 -> `.refptr` (ADDR64) | same | same | same | same |
| **call `f(0,0)`** | **REL32 to `f` = TRUNCATES** | `call *refptr(%rip)`, ADDR64 = **LINKS** | REL32, truncates | REL32, truncates | REL32, truncates |
| **address `(void*)f`** | **REL32 `lea` = TRUNCATES** | REL32 -> `.refptr`, **LINKS** | REL32, truncates | REL32, truncates | REL32, truncates |

Two readings made this a measurement rather than a guess:

- **A DATA SYMBOL PLACED BY `--defsym` LINKS AND ITS VALUE IS RIGHT.** PE/COFF already routes an
  extern data symbol through a `.rdata$.refptr.<sym>` section whose single relocation is
  `IMAGE_REL_AMD64_ADDR64`; the code references the refptr with REL32 and the linker fills 64 bits.
  Measured: a program linked against `--defsym,lbl_8045A2C0=0x8045A2C0` prints
  **`data addr = 000000008045a2c0`** - the guest address, exactly. **So `port_defsym.py`'s data layer
  was never the problem, and AP-FZ's "THE GUEST DATA LAYER CANNOT BE LINKER-FIXED" is TRUE ONLY FOR
  FUNCTION SYMBOLS.**
- **`-mcmodel=large` DOES fix both function forms, and that is exactly why it is refused**: the call
  becomes `call *0x0(%rip)` through a refptr holding `0x805F7050`, i.e. the link succeeds and the call
  jumps into POWERPC BYTES. Measured on the same probe: it links, and `(void*)f` prints
  `00000000805f7050`. A flag that makes the link succeed while producing a binary that executes
  unconverted guest code is not a fix (trap (HHHH)).

`-mno-direct-extern-access` and `-fno-pic -no-pie` change NOTHING on this target: the option is
accepted and every one of the four sites keeps the same relocation. That is the negative result the
brief asked for, and it is what sent this batch to the linker's own list instead of the flag list.

### 34.2 THE SYMBOL THAT STOPPED THE LINK, AND THE TWO MANGLINGS THAT HID IT

`port_symusage.py` is the ONE definition of "is this symbol CALLED or only referenced", and both
`port_defsym.py` and `port_link_split.py` import it because the answer decides whether a symbol gets a
DEFINITION or an ADDRESS. Its own docstring states the rule it then broke:

> *"a symbol map answers 'where is it' for CODE too, so placing a called symbol makes the link succeed
> and jump into uncompiled guest code"*

**IT MATCHED THE MANGLED NAME ONLY, AND THE TREE NEVER USES THE MANGLED NAME.** `port_split.py`
injects `#define <plain> <mangled>` (15 lines, ALL in `OSReset.c`) so that a guest name which collides
with a host declaration keeps its spelling in the text. The classifier looked for
`PlayRecordCallback_805F7050(`, the tree says `PlayRecordCallback(0, 0);`, so the call read as ABSENT
and the symbol was placed at 0x805F7050 - a FUNCTION with **450 PPC bytes / 1 204 instructions** of
`asm` in `src/OSReset.c`, called twice from `fn_805F7040`.

**The fix is an alias table and a base-name rule, both in `port_symusage.py`**: `Usage` now carries
`spellings` (mangled -> every `#define` alias) and `classify` tests all of them; `base_name()` is the
one place the `<name>_<ADDR>` mangling is stripped.

**And the same blindness was ONE LEVEL DOWN, in the provenance bucket.** `port_platform.py` looked the
symbol up in `port/generated/asm_inventory.tsv` (which says `PlayRecordCallback`) and in `src/` by the
MANGLED name, so the corrected census put a body with 1 204 instructions of on-disk `asm` into bucket
**D ("NO body anywhere - SDK contract / intrinsic / shim")**. With `base_name()` it reads
**A: asm body in src/ from a COMPILED unit**, which is the truth. The base name is consulted ONLY when
the inventory itself carries it - a blind suffix strip would turn `fn_800D6898` into `fn`.

What moved, all measured:

```
data layer   census 609 = 382 + 224 + 3   ->   609 = 381 + 225 + 3   (ONE symbol, DATA -> CODE)
the rsp      diff of build/defsym_args.rsp: exactly one line left it
             (-Wl,--defsym,PlayRecordCallback_805F7050=0x805F7050, 381 lines now)
price list   164 = 159 + 5   ->   165 = 160 + 5      share 0.488 % (unchanged)
boot order   156 READY / 3 BLOCKED   ->   157 / 3
identity     228 = RESOLVED 64 + still-missing 164   ->   229 = RESOLVED 64 + 165
suffix x-check  12 agree / 0 conflict   ->   11 / 0   (the twelfth WAS this symbol)
```

**THE IDENTITY IS RE-DERIVED, NOT EDITED - AND IT IS NOW TRACKED.** `build/link_undefined4.txt` (the
228-name baseline) was captured while the data layer still placed this function, so it could not contain
it. The new baseline is `port/link_baseline_ga.txt`: the UNION of the old baseline and the current
post-platform list (228 + 165 -> **229 = 165 + 64**), printed by construction, and `NEWLY undefined`
reads **0**. Rewriting the old file in place was refused: an identity that was measured wrong is
replaced by a re-derivation that prints its own arithmetic, not by a number chosen to match. **And it
was moved OUT of `build/` and into `port/`, because the old fixed point lived in a gitignored artifact
- trap (JJ): a fixed point there has a size, not an identity, and a fresh clone had no baseline at all.**

**AND THE 165 IS NOT 165 BODIES - IT IS 164 + ONE CRT ARTIFACT.** `port_platform.py`'s census link is a
`--noinhibit-exec` probe with NO `main`, so ld falls back to `WinMainCRTStartup` and `crtexewin.c`
names `WinMain`. Measured on a one-line program with no `main`:

```
ld.exe: ...libmingw32.a(lib64_libmingw32_a-crtexewin.o):crtexewin.c:(.text.startup+0xc6):
        undefined reference to `WinMain'
```

The NATIVE link defines `main`, so its pass 1 reads **164 distinct** - the 164 real code bodies, and
`WinMain` is not among them. **The code gap is 164 bodies; the census is 165 NAMES.**

### 34.3 THE SECOND FINDING: THE TREE DEFINES THE HOST RUNTIME'S OWN NAMES

`nm --defined-only build/native.exe` lists **eight** host-runtime names as DEFINED BY THE TREE:

```
T exit    T abort   T malloc  T free    T memcpy  T memset  T puts   T strlen
```

`exit` is `src/init_user.c:28` - a guest body that walks the guest's `_dtors` chain and ends in
`PPCHalt`. In the three harnesses this has never mattered (they link `port/` only). In a native link
the CRT's own `exit()` call resolves to it, and the FIRST native program died exactly there, one frame
below `main`:

```
Thread 1 received signal SIGSEGV
0x...fd132b in exit ()                          <- the guest's exit, in the image
#0  exit ()   #1  __tmainCRTStartup ()
  rbx = 0x8072d440                              <- symbols.map: `_dtors`
=> call *%rax                                   <- rax = uninitialised MEM1 at _dtors[0]
```

So the boot sequence had COMPLETED and the crash was the termination path - and the fix is the
platform's own termination, which no guest unit can define: `tls_platform_os.c`'s default halt and the
generated `main` now end through `ExitProcess`, and `main` flushes stdout first (the buffered boot
report was the other thing the crash ate). **The other seven are UNPAID**: any host call to `memcpy`,
`memset`, `malloc`, `free`, `puts` or `strlen` from the platform layer binds to the guest's body in
this link, which is why `tls_platform_os.c` already avoids them by hand (`tls_memzero`/`tls_memcopy`/
`tls_streq`) and why the port's own `exit(4)` was the one that got bitten. **Trap (GGGG).**

### 34.4 THE PROBE'S OWN THREE DEFECTS, ALL FOUND BY RUNNING IT

| defect | how it showed | fix |
|---|---|---|
| `g_native_stub_hits` DEFINED in both `native_stubs.c` and `native_main.c` | `LINK FAILED ... multiple definition of 'g_native_stub_hits'` - the link failed on the PROBE, not on the tree | `extern` in the stub file |
| the diagnostic filter matched only `error`/`undefined reference`/`truncated` | the same failure was reported as **"1 error line(s)"** with the one line that mattered invisible | every `ld.exe:` line is now printed (a diagnostic filter is part of the instrument) |
| `--run` printed stdout only | a stub HALTS through `tls_platform_halt`, whose reason goes to **stderr** - so the single line that names the first body reached was dropped and the run read `run exit 4` and nothing else | stdout and stderr are merged into one pipe |

All three are trap (XX) in the instrument rather than in the body, and the third is the one that
mattered: the whole point of the stub design is the NAME it prints on the way out.

### 34.5 THE FIRST GUEST CODE, AND THE FIRST STUB NAMED AT RUNTIME

`--call <symbol>` starts the guest at a NAMED C BODY. Two measured runs:

```
python tools/port_native_link.py --run --call OSGetMEM1ArenaLo
  native: guest call OSGetMEM1ArenaLo() -> 0x8089B3C0
      <- the arena the boot harness PUBLISHED into MEM1 one line earlier: a closed loop through
         the guest's own compiled C body reading its own static data out of the mapped image.

python tools/port_native_link.py --run --call fn_8061BB70
  native: guest call fn_8061BB70() ...
  [TLS PLATFORM] HALT: IOS_Close (not native yet)        run exit 4
      <- THE FIRST STUB THE GUEST ACTUALLY REACHES, NAMED, at run time. fn_8061BB70's body is
         `sub rsp,0x28 ; call IOS_Close ; add rsp,0x28 ; ret`, so the call chain is measured, not
         guessed: this is the brief's item 2 (b) instrument, working.
```

**The start point is bound through the ASSEMBLER, not through C**:

```c
extern void native_guest_entry(void);
__asm__(".globl native_guest_entry\n\t.set native_guest_entry, <SYMBOL>\n");
```

Two measured reasons: the tree's own headers already declare most candidates, so a second declaration
with a guessed type is a **conflicting declaration** (`have 'unsigned int(void)'` against
`OSArena.h`'s `void*(void)`), and a body with NO declaration is an error in this GCC. `.set` binds the
name at assembly time, so neither problem exists and a declared body and an undeclared one behave the
same.

### 34.6 THE TRAPS THIS BATCH ADDS, AND THE ONE IT CORRECTS

**(FFFF) CORRECTED - IT IS TRUE FOR FUNCTION SYMBOLS AND FALSE FOR DATA SYMBOLS.** A `--defsym` guest
address in the ABS section is reached FINE by a data reference (PE routes it through
`.rdata$.refptr.<sym>` with a 64-bit `ADDR64`, measured: the program prints `0x8045a2c0`), and it is
UNREACHABLE by a `call` or a `lea` (REL32, measured). **The wall was never "the guest data layer"; it
was a FUNCTION the data layer had placed.** The consequence for the future: a code symbol must be a
native body or a stub, never a `--defsym`.

**(GGGG) THE DECOMPILED TREE DEFINES THE HOST RUNTIME'S OWN NAMES, SO THE HOST RUNTIME CALLS GUEST
BODIES BY NAME.** Eight of them are defined by the tree in the image (`exit`, `abort`, `malloc`,
`free`, `memcpy`, `memset`, `puts`, `strlen`). The CRT's `exit` ran the guest's `exit`, which walks
the guest's `_dtors` - measured as the first native program's only crash, one frame below `main`, with
the boot sequence already complete. The platform layer must terminate through something no guest unit
can define (`ExitProcess`), and any host-side use of those eight names is a defect in a native link.

**(HHHH) A CODE-MODEL FLAG CAN MAKE A LINK SUCCEED AND THE BINARY WRONG.** `-mcmodel=large` turns
`call f` and `lea f(%rip)` into refptr-indirect forms whose 64-bit slot holds the GUEST address, so the
link reads clean and the call executes PowerPC. **The test is not "does it link"**: it is "does the
symbol resolve to a NATIVE body". A flag that moves the failure from the linker to the CPU is worse
than the linker error, because the linker error is the last instrument that checks.

**(IIII) A MANGLED NAME IS NOT THE NAME ANY TABLE USES, AND THERE ARE TWO MANGLINGS.** The tree's
`#define <plain> <mangled>` aliases (15 of them) and the decomp's `<name>_<ADDR>` form both break an
exact-name lookup, and the same hole appeared TWICE IN ONE BATCH - the CALLED classifier and the
provenance bucket - at two levels of the same pipeline. Any table keyed by a NAME needs the alias and
the base name, and the base name must be consulted only when the table carries it.

### 34.7 WHAT IT REFUSED, DID NOT PLACE, AND INTRODUCED

**Refused**: (1) `-mcmodel=large` as the fix - it links and jumps into PowerPC (34.1); (2) the
generated thunk section the brief suggested as the third candidate - a `movabs`-per-symbol thunk
inside the image makes the link succeed for exactly the same wrong reason, and it was not needed once
the classification was fixed; (3) guessing an entry point (unchanged from AP-FZ: the retail entry and
the `__start` scaffold are `asm` and `WinMain` has no C body anywhere); (4) editing `228 -> 229`
in place - the identity was re-derived and the derivation printed.

**Not placed**: no new data symbol, and ONE REMOVED - `PlayRecordCallback_805F7050` left the data
layer for the CODE layer, so `609 = 382 + 224 + 3` is now `609 = 381 + 225 + 3` and the price list is
`165 = 160 + 5`.

**Introduced**: `port_symusage.py`'s `spellings` alias table, `base_name()` and its use in
`port_platform.py`'s provenance split; the re-derived baseline `port/link_baseline_ga.txt` (229) and
its documented default; `ExitProcess` termination in `tls_platform_os.c`'s default halt; the probe's
generated boot report (memory map, sections, bss/static end, arena read-back, stack, SDA, timebase);
`--call <symbol>` with the assembler-alias binding; the merged stdout/stderr and the widened
diagnostic filter; `g_native_stub_hits` as an `extern`; and **three traps (GGGG)/(HHHH)/(IIII) plus
the correction to (FFFF)**.

**No runner byte moved**: `port/native/manifest.tsv` and `build/manifest_full.tsv` are still
`21DD1C9A...` on both, the binary is still `A305A6E7...`, `port_split_bl.py --check-rows` reads
`0 of 2 259`, reconcile reads 2 887 rows, `port_code_check.py` still reads 2 048 / 0 differing over 51
kinds, and the control run is `base_next64`: frame 180 AND frame 300 both **321 000 blks**, shadow
**0 page(s) differ**, exit 0. **No gate is owed.**

### 34.8 THE QUEUE NOW

**The executable exists and boots; nothing calls guest code on its own yet.** 164 bodies, share
0.488 %: `atn_HUD_projectWorldPoints` (476 B, 0.342 %) is still the head, `fn_80209960` 0.026 %,
`fn_802150F0` 0.015 %. **The DMA model for the locked cache is the right second half of item (d)** and
is unpaid: `fn_805ED400`/`fn_805ED430` program `DMA_U`/`DMA_L` and move NO MEMORY, and a real transfer
changes the case sets for kinds 45/46 (their MEM1 addresses are 4 KiB apart and 128 blocks would run
into other case blocks). **The entry chain is the only thing between `--call <body>` and `--start the
guest`**, and it is `asm` in the retail with no C body in the tree - so it is either transliterated
from `port_retail.py` at 0x80004050, or the project keeps naming start points.


## 35. AP-GB (BATCH 26): THE ENTRY CHAIN, PRICED - "start the guest" is 11 bodies / 3 496 B, ALL of them INVISIBLE to every link-based tool, and the largest is the game's `main` (1 160 B, 318 asm lines already on disk)

AP-GA left the project able to `--call` any body but with no START POINT, and the brief's item 0c says
the choice (a) transliterate the entry / (b) keep naming start points / (c) scaffold with the runner's
chunks has to be written down before a body is transliterated. **It could not be written down, because
nothing had ever priced the entry.** Both existing pricers start from a CALL:

- `port_code_price.py` ranks the bodies the LINK leaves undefined - i.e. what COMPILED code calls;
- `port_chain.py` climbs the call graph from a chosen `asm` body.

**The retail entry is not reached by a call, it is entered by the hardware**, so a body on the entry
chain can be in neither list and still be the whole of "the game starts". `tools/port_entry_chain.py`
walks the RETAIL stream from 0x80004050, follows every `bl`, and prices each body by PROVENANCE and by
LINK STATE. First measurement:

```
python tools/port_entry_chain.py            (depth 1 - the entry and its DIRECT callees)

address     bytes  provenance               body                   unit
0x80004050    360  NO BODY ON DISK          __start                -
0x80004210    144  NO BODY ON DISK          __init_registers       -
0x800042A0    188  NO BODY ON DISK          __init_data            -
0x80004360     36  NO BODY ON DISK          __init_hardware        -        (spec: src/__init_hardware.c, EXCLUDED)
0x80004030     12  NO BODY ON DISK          __set_debug_bba        -
0x805EB660   1368  NO BODY ON DISK          OSInit                 -
0x80004000     40  NO BODY ON DISK          __check_pad3           -
0x80004040      8  NO BODY ON DISK          __get_debug_bba        -
0x80675984    148  ASM in src/              InitMetroTRK_BBA       trk.c
0x805F88C0     32  ASM in src/              __init_user            init_user.c
0x80479A18   1160  ASM in src/              main                   game_event_cutscene_actor.c:463

bodies: 11         ASM in src/      3 body/ies  1 340 byte(s)
                   NO BODY ON DISK  8 body/ies  2 156 byte(s)
EVERY ONE OF THE 11 IS "INVISIBLE": not in the 165, not in the price list, not in any closure.
```

**THAT IS THE DECISION'S WHOLE INPUT, AND IT READS THREE WAYS.**

1. **"164 missing, none on the entry path" WAS TRUE AND MISLEADING.** The entry path has **no body in
   the transformed tree at all** except three asm specifications, so the link cannot report it, the
   price list cannot rank it and `port_chain.py` cannot climb it. The 164 is the set reachable from
   COMPILED calls; it is not the set the game needs to start. **A body can be missing, on the entry
   path, and invisible to all three instruments at once.**
2. **THE GAME'S `main` IS THE LARGEST BODY IN THE CHAIN AND ITS SPECIFICATION IS ALREADY ON DISK.**
   0x80479A18, 1 160 B, **318 lines of `asm` at `src/game_event_cutscene_actor.c:463`** - and
   `port_split.py` REMOVED it because it is an `asm` body in a compiled unit, so no undefined list ever
   named it. `__init_user` (0x805F88C0, 10 instructions, `src/init_user.c:9`) is the other one with a
   spec, and it calls the C body `__init_cpp` (which GCC then DROPPED as an unused static).
3. **THE REST IS THE PLATFORM'S ROLE, NOT A TRANSLITERATION.** `__init_registers`, `__init_data`,
   `__init_hardware`, `__flush_cache` are the four bodies every MWCC GameCube/Wii binary starts with -
   the memory/cache bring-up the platform layer ALREADY owns in `tls_boot_*` (`map -> load -> bootinfo
   -> arena`). They are not game code and they do not need a transliteration: they need to be *declared*
   as the boot sequence's first stage. `OSInit` (1 368 B) and `InitMetroTRK_BBA` (148 B) are SDK bodies
   with **no body on disk at all** - the same class as the five `unresolved` names.

**THE DECISION (item 0c), WRITTEN DOWN BEFORE ANY BODY IS TRANSLITERATED.** Answer **(a)** is taken, and
it is bounded: **3 bodies / 1 340 B of asm to transliterate** (`main` 1 160, `InitMetroTRK_BBA` 148,
`__init_user` 32), of which two already have their specification in `src/`, plus the four init bodies
DECLARED as the platform's stage 0 (they are already implemented as behaviour) and `OSInit` refused for
now (no body, no source, 1 368 B of retail-only asm - it is a *later* batch and it must be refused in
writing, not skipped). **`main` is the batch, and it is the same mechanism as every other body**: read
its 318-line `asm` block, transliterate into `port/code/game_event_cutscene_actor.c`, add a kind, an
oracle, a case set, the citation audit and a third reading. It is 1 160 B - 2.4x the largest body this
layer has landed - so it is a multi-batch job, and the first sub-batch is `__init_user` +
`InitMetroTRK_BBA` (180 B) because a start point needs the chain AROUND `main`, not only `main`.

**Answer (b) is kept as the INSTRUMENT it is, not as the destination**: `--call` already names the first
stub reached (AP-GA), and it stays useful for measuring reachability from any body that lands. **(c) is
refused as the destination, unchanged**, and the measurement above is the reason it is tempting: the
runner's chunks would "provide" `main` in one command, and the result would be the runner wearing a
native build's clothes.

### 35.1 THE INSTRUMENT'S OWN TWO DEFECTS, BOTH NAME-SHAPED, BOTH MEASURED

Its first two runs reported the guest's `main` as **native** and a C body in an excluded unit as
**in the tree**. Both are trap (IIII) again, one level out:

| defect | what it did | fix |
|---|---|---|
| the probe's own `main` is not the guest's | `build/native.exe` defines a symbol called `main` (the generated one), so a name test matched the guest's `main` at 0x80479A18 | `PROBE_OWN` lists the names `port_native_link.py` generates and they are never counted as the guest's |
| a C body in an EXCLUDED unit is not compiled | `src/OSAlarm.c` / `OSContext.c` / `OSError.c` have C bodies and are in `port/exclude.txt`: their text exists in the transformed tree and never reaches an object, so `__OSInitAlarm` read as "C in the tree" | exclusion is checked BEFORE the C/asm distinction |
| the GAP and the IMAGE use the LINK's names | `PlayRecordCallback` at 0x805F7050 is `PlayRecordCallback_805F7050` to the linker, so a body that IS in the gap read as invisible | every form (`<name>`, `<base>`, `<name>_<ADDR>`) is tested |

And a fourth, this time about COST: the first version re-read every chunk file per body (**283 s** for a
40-body walk). The chunks are cached once now, and the default depth is **1**: depth 3 reaches **300+
bodies**, because the entry calls `main` and `main` calls the engine. **That fan-out is the finding; it
is not a listing**, and an instrument that prints it is an instrument nobody uses.

### 35.2 WHAT IT REFUSED, DID NOT PLACE, AND INTRODUCED

**Refused**: `OSInit` (1 368 B, no body on disk and no `src/` unit - refused in writing as a later
batch rather than skipped silently), and answer (c) again. **Not placed**: nothing; **no data symbol**
(data layer stays `609 = 381 + 225 + 3`), **no `port/` file touched**, **no runner byte**. **Introduced**:
`tools/port_entry_chain.py` (the boot-vector pricer, with its three name traps and its cost trap
documented in place), the decision above, and **trap (JJJJ)**.

### 35.3 THE QUEUE NOW

**The entry is priced and the route is chosen.** `main` (1 160 B) is the head of the Phase 1-adjacent
work now, ahead of `atn_HUD_projectWorldPoints` (476 B, 0.342 %) - not because it is worth more dispatch
(it is worth 0.000 % of the runner's measured share, like everything else left) but because it is the
only body in the project whose absence means *the game cannot start at all*. The DMA model for the
locked cache (item 0a) and the seven other runtime names (item 0b, trap (GGGG)) stay where AP-GA left
them.

**(JJJJ) A BODY ON THE BOOT VECTOR IS INVISIBLE TO EVERY LINK-BASED INSTRUMENT AT ONCE.** The 164/165 is
the set reachable from COMPILED calls. The entry is entered by the hardware, and its chain is `asm`
bodies that `port_split.py` REMOVED, so the link cannot report them (nothing compiled calls them), the
price list cannot rank them, and `port_chain.py` cannot climb them. Measured: **11 bodies / 3 496 B,
0 of 11 in any list.** The fix is a pricer that starts from the VECTOR and reads the RETAIL stream
(`tools/port_entry_chain.py`), not another pass over the call graph.

## 36. AP-GC (BATCH 27): THE LOCKED-CACHE DMA ENGINE - the transfer modelled, the TWO DIRECTION LABELS CORRECTED (both were inverted), and the case set that now proves bytes move

`fn_805ED400` and `fn_805ED430` have programmed `DMA_U`/`DMA_L` since AP-FV and **moved nothing**:
trap (PP) at its sharpest, named in writing in `port/platform/tls_platform.h`, `port/code/cache.c`
and §29.4. This batch pays it. The engine lives in the platform's `tls_platform_set_dma_l` - the
place the brief named - and it forced a question that seven batches had never asked, because a model
that moves no bytes never has to answer it.

```
python tools/port_platform.py     -> 5/5 + 21/21 units (focus_dma.c is a NEW unit)
                                     91 + 49 + 578 passed (was 566: +12 checks - test_lc_dma goes
                                     9 -> 20 and test_focus_pipeline gains the one that says the
                                     run it reads arrived THROUGH the transfer)
                                     link: 165 distinct, CALLED 164 = A 160 + B 1 + C 2 + D 1
                                     identity 229 = RESOLVED 64 + still-missing 165
                                     NEWLY undefined: 0
python tools/port_code_check.py   -> 2048 ; differing: 0      (51 kinds, unchanged)
python tools/port_code_proto.py   -> 55 = 55 + 0 ; 28 = 18 + 10 refused ; 0 incompatibles
python tools/port_build.py --be   -> 990/990, 8 excluded
python tools/port_native_link.py  -> pass 1: 164 distinct, no truncated line ; LINKED ; --run exit 0
python build/a5_third.py          -> 80 line(s) recomputed ; mismatches: 0
python build/a5_mutations.py      -> 20 / 157 / (crash) / 74 / 157 differing
```

**No runner byte moved** - nothing under `recomp/` or `port/native/` was touched - so no gate is owed:
the binary is still `A305A6E7...`, both manifests still `21DD1C9A...`, `0 of 2 259` rows, reconcile
2 887.

### 36.1 THE CORRECTION: `DMA_U` IS MAIN MEMORY AND `DMA_L` IS THE LOCKED CACHE, SO 400 IS A LOAD

AP-FV's §29.1 says `fn_805ED400` is "LC -> RAM" and that `DMA_U` receives `src & 0x1FFFFFFF`. **Both
halves of that sentence are wrong, and nothing could see it while no bytes moved.** The corrected
model, with the three readings that settle it:

```
DMA_U = (blocks >> 2 & 0x1F) | ( MAIN MEMORY & 0x1FFFFFFF )      the physical address, 27 bits
DMA_L = (blocks << 2 & 0x0C) |  LOCKED CACHE | 0x12 / 0x02       nibble: 0x10 = bit 4 = LOAD
```

1. **THE CALL SITE'S ARGUMENT ORDER.** `fn_8009A0F8` and `fn_8009A2C0` both call
   `fn_805ED460(base[i], cursor - table[i], n * stride)` with `base[i]` loaded as
   `lis r3,0xE000 ; addi r3,r3,0x1800` (`addi r0,r3,0x1AA0` for the second buffer) and the cursor a
   main-memory record pointer - retail 0x8009A11C..0x8009A144 and 0x8009A164..0x8009A190 for
   `fn_8009A0F8`, 0x8009A410..0x8009A41C for `fn_8009A2C0`. So the FIRST argument is the locked
   cache. `fn_805ED400` masks its SECOND argument (`clrlwi src, src, 3`) into `U` and ORs its FIRST
   into `L`: **U is main memory, L is the locked cache.**
2. **THE MASK'S WIDTH.** `clrlwi ...,3` keeps 29 bits and `& 0x1FFFFFFF` keeps 27 - the size of the
   console's PHYSICAL space. That is what makes a KSEG0 `0x81700000` and a KSEG1 `0xA1700000` the
   same field value, which is only true of a physical address. A locked-cache offset needs 16 bits.
3. **THE PIPELINE'S DATAFLOW.** AP-FW §30.1 established that the two bodies read their records OUT of
   `0xE0001800` AFTER the DMA. A DMA whose SOURCE were the locked cache would fill the buffers with
   what they already held; the pipeline exists to bring records in.

So **`fn_805ED400` LOADS (main memory -> locked cache, nibble 0x12) and `fn_805ED430` STORES (0x02)**,
and `dest` is the transfer's DESTINATION in both bodies (the locked cache for 400, main memory for
430) - which is exactly how their callers pass it. **Seven batches agreed on the inversion** because
the port and the oracle were transcribed from the same nine words and the direction was prose in a
comment: trap (UUU) in a new place, and the only instrument that could catch it was a caller.

### 36.2 WHERE THE ENGINE LIVES, AND WHY THE TRIGGER IS FORCED RATHER THAN CHOSEN

`tls_platform_set_dma_l` (`port/platform/tls_platform_ppc.c`) decodes the pair and runs
`tls_platform_lc_dma` synchronously. Three reasons, all derived:

- **THE TRIGGER CANNOT BE THE `U` WRITE.** `DMA_U` carries only 5 of the count's 7 bits; `DMA_L`'s
  bits 2..3 carry the other two, and the enable is bit 1 of the same word. The transfer is therefore
  unrepresentable until `L` has been written - which is why both bodies write U first.
- **THE BODIES STAY TRANSCRIPTIONS.** One C statement per retail word is this layer's whole
  verification story. Putting the copy inside `fn_805ED400` would add statements with no retail word.
  The engine is the MACHINE's; the guest programs a register.
- **ONE PRIMITIVE, TWO CALLERS.** `tls_platform_lc_dma(lc, mem, blocks, load)` is called by the setter
  AND by the harnesses' transcription of the tree's `fn_805ED460`, so nothing duplicates the register
  encoding anywhere - not even in the platform.

Three consequences, each stated rather than papered over: **the queue drains** (`HID2[DMAQL]` bits
24..27 are cleared on every transfer, because a synchronous engine has an empty queue - `fn_805ED5A0`
still spins, and its case still seeds the field by hand); **the LC tags are not touched** (they
describe what is LOCKED there, `dcbz_l`'s territory - a DMA overwrites bytes and locks nothing); and
**a run past the scratchpad, or into main memory the host has not committed, is a NAMED FATAL**, not
a wild host write.

**AND THE DECODE IS THE ONLY THING THAT NAMES THE FIELDS.** Both the setter and `tls_platform_lc_dma`
mask `DMAL`'s control nibble, and the first mutation measurement showed why that redundancy earns its
place: aiming a mutation at the SECOND mask is absorbed by the first (measured: 0 differing), so the
mutations below aim at the decode, where the fields are named once.

### 36.3 THE CASE SET: TWO BLOCKS, TWO PATTERNS, TWO DIGESTS - AND WHY THE OLD ONE COULD NOT SURVIVE

Kinds 45/46 used to pass `TLS_CASE_LCDMA_SRC`/`DST`, two scratch addresses 4 KiB apart, and neither
was a locked-cache address. With a transfer that is not a case any more: a 128-block run would have
written across other case blocks, and under the corrected decode the `L` pointer would not have been
in the 64 KiB scratchpad at all (the engine would have refused it). So:

- **`TLS_CASE_LCDMA_RAM`** (0x81730000, main memory) and **`TLS_CASE_LCDMA_LC`** (0xE0004000, just past
  AP-FJ's 16 KiB LCEnable digest window), 0x1200 bytes each - 4 096 for the largest possible transfer
  plus 96 for the block-index axis;
- **two INDEPENDENT patterns**, seeded WHOLE every case: what the copy leaves untouched proves the
  LENGTH, and which pattern crosses proves the DIRECTION. The digests behave exactly that way and the
  emitted lines say so: for kind 45 `dr=` is the same `21479F45` on all 40 lines and `dc=` moves; for
  kind 46 `dc=` is the same `B1D5CBC5` and `dr=` moves;
- **the alignment axis became a 32-BYTE BLOCK INDEX.** `DMAL`'s bits 2..4 are count bits, the enable
  and the direction, so a pointer whose low five bits are not zero ORs its address into the control
  fields - the old axis drove exactly that corruption and then asked for `blocks * 32` bytes from it.
  The axis now selects which 32-byte block of the two case blocks the run starts at, exercising the
  same address bits (5..28) with every pointer legal;
- **the published state grew from two words to six**: `u=`, `l=`, `nb=` (the decoded block count),
  `lc=`, `rm=` and `xt=` (how many transfers THIS case ran). The last four are written by the DRIVER
  from ITS OWN model's decode, so the two sides compare two decodes rather than one copied expression
  (trap (VVV)) - and the line carries `dc=`/`dr=`, the digests of both blocks.

Census, predicted from the formula and matched: 2 048/51 gives **40 ordinals per kind**, so
`blocks = m % 8` gives **10 each** over the eight block values (both kinds together: 20), and
`blk = (m/8) % 4` gives **32 / 16 / 16 / 16** - asymmetric because 40 is not a multiple of 32, which
is a property of the radix, not a hole; every one of the four block indices occurs.

### 36.4 THE THIRD IMPLEMENTATION, AND WHAT THE MUTATIONS COST

`build/a5_third.py` recomputes all **80** lines from the operands and the RETAIL MASKS - the two
`rlwinm`s, the two `or`/`ori` chains, the 7-bit decode, the transfer and both FNV-1a digests - without
reading either C implementation: **mismatches: 0**. Its first run read **48**, and every one was the
INSTRUMENT (it copied at array index 0 instead of at the block-index axis's offset, so it disagreed
only for `blk >= 1`) - trap (XX) again, and the shape of the differing set named the field.

`build/a5_mutations.py` breaks the port on purpose, one statement at a time:

| mutation | differing |
|---|---|
| M1 the decode's `0 IS 128` | **20** (the two block values that decode to 128, both kinds) |
| M2 LOAD and STORE swapped | **157** |
| M3 `DMAL`'s low five bits treated as address (both masks) | **the harness FAILS** - a crash |
| M4 the count taken from `DMA_U` alone | **74** |
| M5 the length `blocks` instead of `blocks * 32` | **157** |

M3 is the trap, and it is AP-FX's (BBBB) in a new place: a misaligned locked-cache destination shifts
a record by 18 bytes, which puts a WEIGHT where the blend reads an INDEX, and the index is scaled by
`0x30` with no bound check. **THE CASE SET'S FIRST VERSION MADE THREE OF THE FIVE A CRASH**, because
it poisoned the locked cache with `0xA5A5A5A5` and a poison index is a wild read. The fix is AP-FX's
own lesson in a new register: **seed the cache with a VALID-BUT-DIFFERENT record pattern**, per
buffer (the second buffer is at `0x1BA0`, which is 4 mod 28 off the first's grid, so one continuous
pattern puts a weight where an index goes - measured, and the crash came back), and widen the window
to `0x200` words. Two of the five are now differing lines instead of crashes.

### 36.5 THE FOCUS KINDS NOW RUN ON THE ENGINE, WHICH IS WHAT FORCED `fn_805ED460` TO MOVE

Once bytes move, the two focus kinds' records cannot come from the case any more: `fn_805ED460` really
copies them. Three changes followed, and the first is the one that found a **crash**:

1. **THE ROOT'S CURSORS.** `atn_Model_updateMatrices` hands the pipeline `def->0x20`/`->0x28` as the
   cursor. AP-FY set them to **0** on the non-huge half - harmless while nothing moved, because the
   body read the locked cache. With the engine live, a cursor of 0 is a DMA of the IMAGE's first bytes
   into `0xE0001800`, the record's index word becomes arbitrary and `0xE0000000 + idx * 0x30` is a
   wild read: **the harness died with an access violation after 762 cases**, located by backtrace
   (`psq_load_value` <- `fn_8009A018` <- `fn_8009A2C0`). Both definition blocks now point at the
   record arrays the case already seeds, which carry 0..3 index words at the same field positions.
2. **`fn_805ED460` MOVED** out of `port/platform/test_guest_stubs.c` into `port/code/focus_dma.c`,
   where it can call the landed `fn_805ED400` (trap (YYY) is satisfied by the MOVE - `platform_test`
   and `boot_test` never reference it). **AND IT IS EXCLUDED FROM THE NATIVE LINK, BECAUSE THE TREE
   ALREADY HAS IT**: putting it in `port/code/cache.c` first made the native link fail with
   `multiple definition of 'fn_805ED460'; OSCache.o first defined here` - a GOOD failure that says the
   990 objects carry the real body, whose callee is now the port's. One line of skip-list in
   `tools/port_native_link.py`, and the native build reaches the engine through the guest's own caller.
3. **THE CASE SET.** The records are seeded in MAIN MEMORY (`TLS_CASE_FP_REC`) with the pattern written
   TWICE - at offsets 0 and `32 * stride` words - because the second run's source is the cursor
   advanced by exactly 32 records. A correct transfer therefore puts exactly the bytes AP-FW planted
   into exactly the addresses AP-FW planted them at, and **every compared value of both kinds is
   unchanged**. The locked cache is seeded with the valid-but-different pattern of §36.4.

### 36.6 WHAT IT REFUSED, DID NOT PLACE, AND INTRODUCED

**Refused**: the runner's `blocks * 32` length as the MODEL (`(blocks == 0 ? 128 : blocks) * 32` reads
the count out of the register and transfers 137 GB for `blocks = 0xFFFFFFFF`; the two `rlwinm`s keep
seven bits, so the field is the model and the runner's stand-in is named as differing above 127); the
`mtdmau` setter as the trigger (it cannot see two of the count's seven bits); a THIRD copy of the
register encoding in the platform (the primitive takes decoded arguments); letting the harnesses read
the case's seeding while the oracle moved bytes (a silent split); and `tls_platform_lc_dma`'s own two
masks as the mutation target (absorbed by the decode - measured 0 differing, so the mutations aim at
the decode).

**Not placed**: nothing. **No data symbol** - the data layer stays at `609 = 381 + 225 + 3`, and its
`--defsym` census is untouched (no `port/defsym*` file was edited). **No runner byte.**

**Introduced**: `tls_platform_lc_dma` + `tls_platform_dma_decode` + `struct tls_platform_dma` +
`tls_platform_dma_transfers` and five constants (`TLS_DMA_L_START`, `TLS_DMA_L_LOAD`,
`TLS_DMA_U_COUNT`, `TLS_DMA_L_COUNT`, `TLS_DMA_U_ADDR`, `TLS_HID2_DMAQL`, `TLS_DMA_BLOCK_BYTES`,
`TLS_DMA_MAX_BLOCKS`); the DRIVE of `HID2[DMAQL]`; `port/code/focus_dma.c` (a new unit) and its skip
entry; two new case blocks with their two patterns and the block-index axis; the six published words
and the two digests; the driver arms on both sides; `test_lc_dma` rewritten (9 -> 20 checks, two of
them stating that the BYTES moved and one that the queue drained); the re-seeded focus and root case
sets; `build/a5_third.py` and `build/a5_mutations.py`; and **three traps (KKKK)/(LLLL)/(MMMM)** plus
the correction of AP-FV's direction labels in five places (`cache.c`, `tls_platform.h`,
`tls_guest_api.h`, the kind enum, the test).

### 36.7 THE QUEUE NOW

Unchanged in every count: **165 missing**, `READY 157 / BLOCKED 3`, share 0.488 %, identity
`229 = 64 + 165`. What changed is what the executable can DO: `python tools/port_native_link.py --run`
now links a build in which a landed body's **memory side effect** is real, and the first path that
needs it (the focus pipeline, behind `atn_Model_updateMatrices`) runs on it. The next model question
is the one AP-GB left: the entry chain's first sub-batch (`__init_user` + `InitMetroTRK_BBA`, 180 B),
then `main` (1 160 B).

**(KKKK) A FIELD'S ROLE IS NOT IN THE BODY THAT WRITES IT - IT IS IN THE CALLER THAT PASSES IT.**
`fn_805ED400` masks its second argument; WHICH pointer that is cannot be read off the nine words, and
seven batches of agreement between two transcriptions of those nine words could not settle it. The
arbitration was the caller's argument order plus the mask's WIDTH (27 bits is physical space, not a
64 KiB cache offset) plus the pipeline's dataflow - three readings, none of them the pair.

**(LLLL) A MODEL THAT MOVES NO BYTES CANNOT BE WRONG ABOUT MEMORY, AND THAT IS WHY IT SURVIVES
REVIEW.** Every landed body up to AP-FY had no memory side effect, so the wrong direction was not a
wrong ANSWER - `differing: 0` was true. Paying trap (PP) turned a comment into a fact and the fact was
the opposite. **When a compensation is paid, re-read every comment that excused it.**

**(MMMM) AN ENGINE'S CASE MUST SEED BOTH SIDES, AND A POISON INDEX IS A CRASH.** A transfer's length
and direction are only observable if the bytes it did NOT copy are a known different value, and its
consumer's index words must stay in range under EVERY failure - so the alternative pattern is valid,
different, and planted on each buffer's OWN grid (`0x1BA0` is 4 mod 28 off `0x1800`). Measured three
ways: with poison, three of five mutations crashed the harness instead of differing; with one
continuous valid pattern, one of them did; with per-buffer valid patterns, two of five are crashes and
both are the misaligned-destination class (AP-FX's (BBBB)).

## 37. AP-GD (BATCH 28): THE HOST NAMES - trap (GGGG) WAS 7/8 WRONG ABOUT ITS OWN ATTRIBUTION, and the one name that WAS the tree's is now impossible instead of merely avoided

Item 0b. The brief asked for a RULE for the seven runtime names the tree was said to define
(`abort`, `malloc`, `free`, `memcpy`, `memset`, `puts`, `strlen`, plus `exit`) and a measurement of the
exposed call sites. **The measurement says the premise was wrong seven-eighths of the time**, and the
eighth was worse than recorded.

```
python tools/port_host_names.py --check -> CHECK: PASS - the host infrastructure binds to no tree body
python tools/port_platform.py           -> 5/5 + 21/21 units, 91 + 49 + 578 passed, link 165 distinct
                                           identity 229 = RESOLVED 64 + still-missing 165
                                           NEWLY undefined: 0
python tools/port_code_check.py         -> 2048 ; differing: 0
python tools/port_code_proto.py         -> 55 = 55 + 0 ; 28 = 18 + 10 ; 0 incompatibles
python tools/port_build.py --be         -> 989/989, 9 excluded, 1 stale object PRUNED
python tools/port_endian.py --scan      -> 1140 / 74 / 296 - UNCHANGED (the unit contributed nothing)
python tools/port_native_link.py --run  -> pass 1: 164 distinct, no truncated line ; LINKED ; exit 0
python tools/port_defsym.py             -> 609 = 381 + 225 + 3 - UNCHANGED
```

**No runner byte moved** (binary `A305A6E7...`, both manifests `21DD1C9A...`, `0 of 2 259` rows,
reconcile 2 887), so no gate is owed.

### 37.1 THE CORRECTION: SEVEN OF THE EIGHT WERE NEVER THE TREE'S

`nm` over the 989 tree objects names **2 870 external symbols, and exactly ONE of the eight is among
them: `exit`** (`build/port_be/init_user.o`). The other seven live in `memcpy.c`, `memset.c` and
`msl_c.c` - which are **EXCLUDED units** (`port/exclude.txt`), so they are not compiled and the tree
cannot define them; those calls bind to the MinGW CRT.

So AP-GA's line - "`nm --defined-only build/native.exe` lists **eight** of them as defined **BY THE
TREE**" - read a binary that contains BOTH the tree and the CRT and attributed every `T` to the tree.
**Trap (GGGG) is corrected, and the correction is the rule: the seven are protected by ONE TEXT FILE,
not by any code discipline.** Delete `msl_c.c` from `port/exclude.txt` and `abort`, `malloc`, `free`,
`puts` and `strlen` become guest bodies at once. `tools/port_host_names.py` now asserts that the four
protecting units are still listed, so the mechanism cannot be undone by a silent edit.

### 37.2 THE EIGHTH WAS WORSE THAN RECORDED: `exit` WAS DEAD CODE THAT SHADOWED THE CRT

`src/init_user.c` exports exactly one external symbol (`exit`; `__init_user` is an `asm` body this
pipeline REMOVES and `__init_cpp` is static), and **no object under `build/port_be` has an undefined
reference to `exit`** (measured, per object). So the guest's `exit` was dead code with one effect: it
**shadowed the MinGW CRT's `exit`**. `init_user.o` is linked explicitly; `libmingw32.a` is an ARCHIVE
whose members are pulled only for symbols nothing else defines - so the guest's body won, and the
CRT's own `__tmainCRTStartup` -> `exit` call ran GUEST code. **AP-GA's fix removed the PORT's call to
`exit`; it could not remove the CRT's**, which is why its SIGSEGV was one `return` away.

`build/host_exit_probe.c` reduces that to two lines - a program that returns from `main`, with
`_dtors` pointed at 0:

| | the binary's `exit` | a `main` that RETURNS |
|---|---|---|
| before (`init_user.c` compiled) | `T exit` at **0x140011310**, in the port's own object region | **exit code 0xC0000005** |
| after (excluded) | `T exit` at **0x140002ae88**, the CRT's member | **exit code 0** |

And in the real build: `build/native.exe`'s `exit` moved from `0x140011310` to `0x140002ae88`. **The
hazard is gone rather than managed** - a `return` from `main` is now safe, which is why the
ExitProcess discipline is a belt rather than the only brace.

THE COST OF THE EXCLUSION IS ZERO, MEASURED. `exit` was DEFINED, not UNDEFINED, and nothing in the
tree calls it - so removing the definition adds no symbol to the link's gap: **165 distinct, 164
CALLED, identity `229 = 64 + 165`, `NEWLY undefined: 0` are all unchanged**, as are the 2 048-case
comparison and the data layer's `609 = 381 + 225 + 3`. The port writes `__init_user` itself when the
entry chain is paid (item 0c), and the unit costs it nothing because the object already exports
nothing else.

### 37.3 THE RULE (three checks, in `tools/port_host_names.py`)

- **R1 - host infrastructure must not reference a name the TREE defines and the PORT does not.**
  "Host infrastructure" is `port/platform/tls_platform_*.o`: the only host code in the native link.
  A reference from `port/code/*` is the GUEST's own call and MUST stay - `dungeon.c`'s `memset` is the
  guest calling the guest's memset, so binding it to the tree is faithfulness, not a defect. Measured
  today: 56 host references, **0** of them served by the tree.
- **R2 - the seven are protected by `port/exclude.txt`**, and the four protecting units
  (`memcpy.c`, `memset.c`, `msl_c.c`, `init_user.c`) are asserted to be listed.
- **R3 - the `exit` path.** No guest body shadows the CRT's `exit` any more, and both host exit paths
  (the platform's default halt, the generated `main`) end through `ExitProcess`.

### 37.4 THE TRAP THIS BATCH FOUND ABOUT ITS OWN INSTRUMENT: A CENSUS THAT MOVES AND A LINK THAT DOES NOT

`tools/port_build.py` writes into `build/port_be` with `makedirs(exist_ok=True)` and **never removed
anything**, while every consumer GLOBS the directory (`port_native_link.py` links
`build/port_be/*.o`). So the first run of this batch's own fix read **989/989, 9 excluded - and the
native link still had the guest's `exit`**, because `init_user.o` was still on disk. A census that
moves while the link does not is the worst kind of green: it *looks* measured. `port_build.py` now
PRUNES the objects no included unit produces (by name, so unrelated artifacts survive) and prints
what it removed - measured: `pruned 1 stale object(s) ... init_user.o`.

### 37.5 WHAT IT REFUSED, DID NOT PLACE, AND INTRODUCED

**Refused**: the "rename in the platform layer" answer (a rename cannot reach the CRT's internal
callers - the shadow is what has to go); a link-time shim (a duplicate definition is a link error, and
`--defsym` cannot override an object); declaring the seven "handled" because the LINK is green (the
protection is one text file, so it is now asserted); and counting `port/code`'s references as defects
(they are the guest's own calls). **Not placed**: nothing - **no data symbol** (data layer stays
`609 = 381 + 225 + 3`). **Introduced**: `init_user.c` in `port/exclude.txt` with its justification,
the stale-object PRUNE in `tools/port_build.py`, `tools/port_host_names.py` (R1/R2/R3, `--check`),
`build/host_exit_probe.c` (the two-line before/after), and **two traps (NNNN)/(OOOO)**. The exclusion
moved the build census: **990/8 -> 989/9**.

### 37.6 THE QUEUE NOW

Unchanged in every count that prices work: **165 missing (164 + `WinMain`), `READY 157 / BLOCKED 3`,
0.488 %, `229 = 64 + 165`**. What changed is that the native link no longer contains a guest body in
the host runtime's place. **The next model-sized item is the ENTRY CHAIN (item 0c)**, whose first
sub-batch is `__init_user` + `InitMetroTRK_BBA` (180 B) - and `init_user.c` is now the one unit whose
body the port MUST write rather than borrow.

**(NNNN) A CENSUS THAT MOVES WHILE THE LINK DOES NOT IS THE WORST KIND OF GREEN.** `port_build.py`
wrote into a directory it never cleaned and every consumer globs it, so a unit that joined
`port/exclude.txt` kept its object and kept defining its symbols. The build said 989/9; the link said
990 and still had the guest's `exit`. **A directory that is a build OUTPUT and a LINK INPUT must be
pruned, and the prune must print** - "the number moved" is not evidence when the artifact did not.

**(OOOO) A SYMBOL THAT IS DEFINED BUT NEVER CALLED IS STILL LOAD-BEARING, BECAUSE IT SHADOWS.** The
guest's `exit` had no callers anywhere in the tree and made no difference to any census - and it was
the reason a `return` from `main` ran PowerPC-era C. **When an excluded unit is justified by "the host
provides this", check the reverse too: a tree body that shares a name with the host runtime is not
unused, it is an override.** The instrument is `nm` over the tree objects PLUS the link's own
resolution, never `nm` on the linked binary - a binary cannot tell you where a symbol came from.

## 38. AP-GE (BATCH 29): THE ENTRY CHAIN RUNS - `__init_user` + `__init_cpp` walk the DOL's `.ctors` (101 constructors, 88 of them invisible to every tool), the native build stops at the FIRST of them BY NAME, and item 0c's first sub-batch was half-priced

Item 0c, the half AP-GB left decided but unpaid. AP-GB's order was "`__init_user` + `InitMetroTRK_BBA`
(180 B) first, then `main`". **The 180 B is two bodies that are not the same size at all**, and the
measurement that separates them is a closure, not a byte count.

```
python tools/port_chain.py InitMetroTRK_BBA        -> 133 bodies to write (trk.c, wpad_core.c)
python tools/port_chain.py main                    -> 3 823 bodies to write
python tools/port_chain.py __init_user             -> 1 body / 72 B (`__init_cpp`, same unit)
python tools/port_entry_chain.py                   -> the chain is 11 bodies; `__init_user` now reads
                                                      `native` instead of `INVISIBLE`
python tools/port_platform.py                      -> 5/5 + 22/22 units, 91 + 49 + 594 passed
                                                      link 165 distinct, CALLED 164 = A160+B1+C2+D1
                                                      identity 229 = 64 + 165, NEWLY undefined: 0
python tools/port_code_check.py                    -> 2048 ; differing: 0 over 52 kinds
python build/a6_shape.py                           -> shape census PASS, 52 kinds, 39/40 each
python build/a6_third.py                           -> 78 lines recomputed from the operands, 0 mismatched
python build/a6_mutations.py                       -> 8 / 27 / 39 / 39 / 39 differing
python tools/port_code_proto.py                    -> 56 = 56 + 0 ; 28 = 18 + 10 ; 0 incompatibles
python tools/port_defsym.py                        -> 610 = 382 + 225 + 3 (was 609 = 381 + 225 + 3)
python tools/port_build.py --be                    -> 989/989, 9 excluded (UNCHANGED: init_user.c stays out)
python tools/port_host_names.py --check            -> CHECK: PASS
python tools/port_native_link.py --run             -> pass 1: 164 distinct, no truncated line; LINKED; exit 0
python tools/port_native_link.py --entry           -> HALTS at __init_cpp_exceptions (0x80696578)
```

**No runner byte moved** (binary `A305A6E7...`, both manifests `21DD1C9A...`, `0 of 2 259` rows,
reconcile 2 887), so no gate is owed.

### 38.1 THE PRICE: `InitMetroTRK_BBA` IS 148 B AND A 133-BODY CLOSURE THE RETAIL DOES NOT ENTER

`port_chain.py InitMetroTRK_BBA` prices the body AP-GB put first in the sub-batch at **133 bodies** -
the whole MetroTRK debugger plus five `wpad_core.c` functions. It is not a start-up path: it is a
debugger attachment, and the retail only calls it on a branch.

Decoded from the retail stream of `__start` (`tools/port_retail.py 0x80004050 360 --follow`):

```
80004194  bl    __get_debug_bba              ; lbz r3, -23088(r13)  - one SDA byte
80004198  cmplwi r3, 1
8000419C  bc    4,2, 0x800041A4              ; bne -> SKIP the next call
800041A0  bl    InitMetroTRK_BBA
800041A4  bl    __init_user
800041A8  or    r3, r14, r14
800041AC  or    r4, r15, r15
800041B0  bl    main
800041B4  b     exit
```

and the byte that gate reads is written by `__set_debug_bba` (`stb r0,-23088(r13)`, r0 = 1), which
`__start` calls **only when the boot-type word is 4** (`li r5,2 ; bl __set_debug_bba`, reached from
`cmplwi r7,4 ; bne` at 0x800040D0-0x800040DC). So on an ordinary boot the flag stays 0, the gate at
0x8000419C is taken, and **`InitMetroTRK_BBA` is never entered** - and its 133 bodies are not on the
entry path at all. `main`'s 3 823-body closure is the same kind of number one level out: the body is
1 160 B and a session of its own; what it CALLS is the game.

**THE PRICE IS THEREFORE ASYMMETRIC AND THE BRIEF'S SUB-BATCH SPLITS**: `__init_user` is 104 B of real
body (32 + 72, one excluded unit, no closure to write) and is PAID here; `InitMetroTRK_BBA` is REFUSED
BY MEASUREMENT at 133 bodies for a branch the disc does not take, and it joins `OSInit` (no body on
disk) as a named, priced, later batch. That is the answer to item 0c's (a), and it costs one session
rather than a quarter.

### 38.2 THE TABLE: `__init_cpp` CALLS 101 BODIES THAT NO CALL-BASED INSTRUMENT CAN SEE

`__init_cpp` (retail 0x805F88E0, 18 instructions) computes `_ctors` from a `lis`/`addi` pair -
`lis r31,0x8073 ; addi r31,r31,-11616` = **0x8072D2A0** - and walks it: *load, test, call, advance*.

0x8072D2A0 is **data2 of `orig/main.dol`** (the section table puts `text1`'s END there), 416 bytes =
104 words at file offset 0x7293A0. Read out of the image (`build/ctors_probe.py`,
`python tools/port_entry_chain.py`):

```
101 non-zero words, all inside the loaded image; the first is 0x80696578 __init_cpp_exceptions;
the first NULL is at 0x8072D434 (word 101); the same table has 2 dtors.
0x80696578 __init_cpp_exceptions
0x800082AC fn_800082AC
0x8003E688 fn_8003E688
...
```

**Not one of the 101 is in the link's 165-name gap, and not one is in `port_code_price.py`.** 13 of
them ARE defined in `build/native.exe` (the tree compiled them), and **88 are INVISIBLE** - no gap
entry, no price share, no closure edge, because a body reached through a table of POINTERS is not
reached by a `bl` anywhere in the image. The instruments that see them are the two that read DATA or
run: `build/ctors_probe.py` / `port_entry_chain.py`'s new section, and the native build itself.

**Trap (PPPP).** This is trap (MM) - "an address-taken callee is invisible to a call-based closure" -
a level further out: here the ADDRESS is not taken by code, it is STORED in a data section the linker
script names and nothing else mentions. `_ctors` is the shadow symbol (`symbols.map` line 18413, size
0), which is why the data layer places it by MAP rather than by a `<name>_<ADDR>` suffix.

### 38.3 THE TWO BODIES, AND THE CASES THAT PROVE THE WALK

`port/code/init_user.c` is a new unit: `__init_user` (8 instructions, a frame around one call) and
`static __init_cpp` (18). `init_user.c` STAYS in `port/exclude.txt` (AP-GD removed the `exit` shadow);
this unit defines `__init_user` and `__init_cpp` and **does not re-export `exit`**, which
`port_host_names.py --check` (R3) re-asserts and reads PASS.

Kind 51 (`TLS_CASE_INITUSER`, `TLS_CASE_KINDS` 51 -> 52) drives it with a **mixed-radix lattice over
the two things a table walk can get wrong** (trap (AAA): the divisor is the modulus above it):

* `n = m % 5` - how many entries the walk must CALL (0..4). **`n = 0` is the cell that separates
  `test-first` from `do-while`**, and it is driven.
* `mid = (m / 5) % 2` - a **zero planted at slot 1** with more entries BELOW it: the walk must stop
  there and call exactly one. A counter-driven walk calls all of them.
* the word one past the terminator is **0xDEADBEEF**, so an advance-before-test spelling calls it and
  the log names it.

The payload is not memory (`n= lost= lr= clr= r31= lg=`): **two call-log fields, three FRAME words and
an FNV digest over all 16 log slots**. The three frame words are `__init_user`'s own write (its LR
slot, 0x800041A8), `__init_cpp`'s LR slot (0x805F88D0 - the address the `bl` installs, which the
oracle had to model as a WRITE it had forgotten) and the saved r31 (0). They are poisoned by the case,
which is what makes "the frame was built" a compared field. **This is the first kind whose two models
must agree on the FRAME ADDRESS** (`TLS_CASE_INIT_FRAME` = 0x81801000): every other temp in this layer
is transient, but these words are the payload, and trap (CCCC) forbids a shared frame only because two
models in ONE address space alias each other - these never coexist.

Measured: `2048 / differing: 0` over **52 kinds**; the shape census (a new `build/a6_shape.py`) reads 52
kinds at 39/40 cases, no unexpected bare-payload kind, and kind 51's cell census **4 x 9 + 3** over
(n, mid) with the observed call census **8 / 19 / 4 / 4 / 4** - which is the formula's, not a guess.

**A THIRD IMPLEMENTATION** (`build/a6_third.py`) recomputes every field of all 39 lines - the table,
the walk, the log, the FNV digest and the three frame words - from the two axes and the retail's own
structure, reading neither C implementation: **78 lines, 0 mismatched.**

**FIVE MUTATIONS** (`build/a6_mutations.py`) measure the case set: `test-first -> do-while` **8** (the
eight `n = 0` cells - a branch-dependent mutation gives a differing set with the branch's SHAPE, trap
(XXX)), `stride 4 -> 8` **27**, inverted test **39**, dropped r31 save **39**, `__init_cpp` LR reverted
to the caller's **39**.

**AND THE FIRST MUTATION READ 0 DIFFERING, CORRECTLY (trap (QQQQ))**: "advance before the call" is an
EQUIVALENT program, because the target is already in `r12` when the `addi` runs - the calls are
identical and only a final `r31` nothing prints moves. A mutation that changes nothing observable is a
measurement of the MUTATION. The observable form of the same error is the STRIDE, which is what M2
breaks; and the derivation `build/a6_stride_third.py` predicts the 27 from the table formula, cell by
cell, so the number is checked rather than trusted.

### 38.4 THE NATIVE BUILD NOW WALKS THE GUEST'S OWN START-UP, AND NAMES WHERE IT STOPS

`python tools/port_native_link.py --entry` - a new mode, `--call __init_user` plus the `.ctors`
census - and `--call` now installs a **name-resolving guest-call resolver**: the generated `main`
carries the DOL's 101-entry table (addr, name) read out of the image, so an unbound guest call prints
the SYMBOL rather than a hex address. Measured:

```
native: .ctors 0x8072D2A0: 101 constructor(s) in the DOL; first __init_cpp_exceptions (0x80696578);
        the walk stops at the first NULL
native: guest call __init_user() ...
[TLS PLATFORM] HALT: guest call to __init_cpp_exceptions (0x80696578): a .ctors entry, so a body
                  reachable only through the table - no body in this build
```

That is the first time this project has executed the guest's own C-runtime start-up, walked the disc's
own constructor table, and stopped at a body it could NAME. `--run`, `--call OSGetMEM1ArenaLo`
(0x8089B3C0) and `--call fn_8061BB70` (`HALT: IOS_Close (not native yet)`, exit 4) all still read what
they read in AP-GA/AP-GB.

### 38.5 WHAT MOVED, WHAT DID NOT, AND THE FOURTH TRAP

* **The data layer moved by ONE**: `609 = 381 + 225 + 3` -> **`610 = 382 + 225 + 3`**. `_ctors` is the
  first non-`lbl_` data symbol the code layer has placed since AP-GA removed one, it places from the
  MAP bucket (9 -> 10), and the `NEWLY undefined (1): _ctors` line `port_platform.py` printed before
  `port_defsym.py` ran is exactly the mechanism working as designed.
* **The unit count moved by one** (21 -> 22 in the code layer) and the test count by sixteen
  (578 -> 594).
* **The transform build did not move**: 989/989 with 9 excluded - `init_user.c` stays excluded, so the
  tree still does not define `__init_user` or `exit`.
* **The link did not move**: 165 distinct, CALLED 164 = A160+B1+C2+D1, identity 229 = 64 + 165,
  `NEWLY undefined: 0`. The path is `port_platform.py` (writes the link's list) -> `port_defsym.py`
  (places `_ctors`) -> `port_platform.py` again (reads 0 new).

**Trap (RRRR): A CASE THAT SEEDS A FIXED IMAGE ADDRESS IS A GLOBAL SIDE EFFECT.** Kind 51's table is
at the DOL's own address, which is right (the address is the body's), so the 2 048-case run WRITES
over the loaded image's `.ctors` - and `code_test.c`'s `test_init_user()`, which reads the disc's
census, was placed at the END of the suite and read the last planted table instead: **5 checks failed
with the previous case's entries still in place.** It now runs FIRST, for exactly the reason AP-FG's
`test_dungeon_closure()` does, and it restores the words it overwrites.

## 39. AP-GF (BATCH 30): THE LAST BODY OF PHASE 1 HAD THE WRONG ADDRESS IN THE TOOL THAT RESOLVES IT - and the cross-check that was supposed to catch it did not exist, and could not have failed if it had

The next item was `atn_HUD_projectWorldPoints`, 476 B, **0.342 %**, "the last body of the Phase 1
timeline". Reading its retail stream to transliterate it turned up the thing that matters more than the
body: **the address every tool would have used is a different function's.**

```
config/symbols.txt:1824  atn_HUD_projectWorldPoints = .text:0x8009F4AC; // size:0x1DC   <-- THE RETAIL ONE
logs_ap/coverage.tsv:28  26  0x8009F4AC  501865  0.357  476  atn_HUD_projectWorldPoints
build/SLSEXJ/main.elf    atn_HUD_projectWorldPoints  T  8009de28                        <-- WRONG
tools/port_retail.py 0x8009F4AC 476 --follow  vs  src/game_hud.c:1412 (129-line asm block)
                         -> build/asm_diff.py: 119 instruction(s) ; DIFFERENCES 5 - and all five are
                            NAME-vs-ENCODING (`lbl_8087EFB4` vs `-26380(r13)`, `bl
                            atn_Model_updateMatrices` vs `bl 2148079236`), i.e. 119 of 119 agree.
tools/port_retail.py 0x8009DE28 476 --follow     -> instruction 0 is `lwz r3,-26592(r13)` and
                            instruction 3 calls 0x800512C0: A DIFFERENT FUNCTION.
```

So the body is at **0x8009F4AC**, and the ELF rebuild's symtab is wrong for it - the third independent
confirmation being `config/symbols.txt`, THE DECOMP'S OWN LINKER CONFIG, which carries 18 173 `.text`
symbols WITH SIZES and which this pipeline already uses for `bytes` in the census.

### 39.1 `--check-addresses` DID NOT EXIST, AND THE TEST IT DESCRIBED COULD NOT FAIL

`tools/port_code_price.py`'s docstring promised "`--check-addresses` reports how many of the resolved
names pass", and the flag was never written - so the cross-check it described has never run. THE TEST
IT DESCRIBED WAS ALSO WRONG: **"a `label_<addr>:` exists in a retail chunk" is true of every
instruction in `.text`**, so it would have passed at 0x8009DE28 (a real instruction) as easily as at
0x8009F4AC. It cannot distinguish a function START from the middle of one.

**Trap (SSSS): an address corroborated by "something exists there" is not corroborated.** The test
that CAN fail is about the body's EXTENT: **the word at `addr + size - 4` is `blr` (0x4E800020)**.
Measured: 0x8009F4AC + 476 - 4 = 0x8009F684 -> 0x4E800020 (a `blr`); 0x8009DE28 + 476 - 4 ->
0x5407063E (not). The same test on the second ELF-resolved name, `PlayRecordCallback_805F7050`, reads
`0x9421FFE0` (a `stwu r1,-0x20(r1)` prologue) at the config's 0x805F7050 and `blr` at its end, while
the ELF said 0x805F09A0.

### 39.2 THE FIX: THE DECOMP'S OWN CONFIG IS THE TABLE, THE ELF IS A COUNTED FALLBACK, AND THE ALIAS RULE APPLIES ONE LEVEL DOWN

`port_code_price.py` now resolves `fn_<ADDR>` -> `symbols.map` -> **`config/symbols.txt`** ->
`<base>_<ADDR>` by its BASE (trap (IIII), and only when the base's address agrees with the suffix) ->
the ELF (counted, warned about). Measured after:

```
address provenance: config 18, config-base 1, map 1, name 144, none 1     <-- 0 from the ELF
--check-addresses: 20 checked, 0 FAILED  (chunk label + `blr` + size == census bytes, per name)
atn_HUD_projectWorldPoints 0x8009F4AC  config       yes yes yes OK
PlayRecordCallback_805F7050 0x805F7050  config-base  yes yes  -  OK
```

`tools/port_bytes.py` gains the same source: **`name 145 / map 1 / config 18 / ELF 0`** (was
`name 145 / map 1 / ELF 14`, i.e. the "14 UNVERIFIED" the brief has been quoting since AP-EY), and its
one RETARGET (`bloom_processPasses` 0x800D2920 -> 0x800D3FA4) becomes an AGREE, because the config
already carries the corrected address.

**AND THE (IIII) HOLE WAS ONE LEVEL DOWN AGAIN**: the census is keyed by the `asm` block's own name
(`PlayRecordCallback`), and the link's spelling is `<base>_<ADDR>`, so `PlayRecordCallback_805F7050`
had NO census row - its size read 0, and the "450 B" the brief records for it is the census's LINE
column. The config says `size:0x4B4` = **1 204 B**, which is what the tool prints now.

### 39.3 THE SHARES ARE FIVE DAYS STALE, AND THE TOOL NOW SAYS SO

`port/generated/asm_inventory.tsv` (2026-11-03) is a derived snapshot of `logs_ap/coverage.tsv`
(2026-11-08). **Four of the 165 names disagree by more than 0.0005 %**, and the largest is exactly the
body this batch was opened for: **inventory 0.3420 % / 480 356 samples vs census 0.357 % / 501 865**.
`port_code_price.py` now prints that warning with the divergences and does NOT re-rank silently - a
change of instrument is its own batch with its own measurement. So the remaining Phase-1 set is
**0.503 %** by the census of record, not 0.488 % by the snapshot.

### 39.4 WHAT THIS BATCH DID NOT DO

**It did not land the body**, and the reason is measured rather than modest: `atn_HUD_projectWorldPoints`
calls THREE LANDED bodies (`PSMTXConcat`, `atn_Model_updateMatrices` - the ROOT with its 0x3c0-byte
destination and 240-word payload - and `atn_Lockon_updateTargetTextures`), so its case has to seed the
ROOT's own blocks correctly or the harness will die exactly as AP-GC's did on a zero cursor. That is a
batch of its own, and it can now start from an address that has been checked three ways instead of one
that was wrong. **`main` (0x80479A18, 318 `asm` lines, closure 3 823 bodies) remains the item 0c owes
and is 2-3 batches.**

**No runner byte moved**; nothing under `recomp/`, `port/` or `port/native/` changed at all - this batch
is four tools and this record. So no gate is owed: binary `A305A6E7...`, manifests `21DD1C9A...`,
`0 of 2 259` rows, reconcile 2 887, and `port_platform.py` is untouched at 5/5 + 22/22,
91 + 49 + 594, link 165 distinct, identity 229 = 64 + 165, `NEWLY undefined: 0`.

### 39.5 THE QUEUE GRAPH WAS BUILT ON THOSE ADDRESSES, SO IT MOVES TOO

`port_boot_order.py` builds the readiness graph BY ADDRESS, and it was reading a poisoned artifact:
`build/retail_addr.tsv` (AP-FC's) carried

    8009DE28  01DC  atn_HUD_projectWorldPoints  elf  NOT-FOUND

- i.e. **the derivation that could have caught the error had already recorded that it could not verify
that address, and the consumer preferred it over everything**. `port_boot_order.py` now treats a
`NOT-FOUND`/`AMBIGUOUS` row as a HINT and not an override (it takes the config/map/name chain when the
row is unverified), and it reads `config/symbols.txt` before the ELF. Measured after:

```
missing resolved to an address: 164 (config 18 / map 1 / name 145) ; unresolved 1 (WinMain)
  READY (no callee among the missing)  : 152 symbol(s), 0.475 % of measured runtime
  BLOCKED (>=1 missing callee)         : 12 symbol(s), 0.013 % of measured runtime
  callee edges inside the missing set  : 13
  addresses that the retail text CALLS     : 96 of 164        (was 82 of 160)
  addresses the entry path actually REACHES: 1 of 164         (was 0)
  of the missing: 1 are on the entry path
  deepest on the entry path: dungeon_initGlobalContext (layer 3)
```

**READY 157 / BLOCKED 3 IS NOW READY 152 / BLOCKED 12**, "0 of the missing are on the entry path" is
**1**, and "82 of 160 are called somewhere" is **96 of 164**. None of that is a change in the game: it
is three addresses that pointed at other functions, in a graph whose edges are addresses. **A census
built on addresses inherits every address error, and the only trace of it was a verdict column nobody
read.**

## 40. AP-GG (BATCH 31): THE LAST BODY OF THE PHASE 1 TIMELINE LANDS - and the two things its case could not see were both its own

Item 1, the last body, for the third batch running. **`atn_HUD_projectWorldPoints` is written and
measured**: 476 B, 119 instructions, retail **0x8009F4AC** (the address AP-GF settled three ways),
`src/game_hud.c:1412`, and its whole closure is **itself** - so `port_chain.py` now reads **0 bodies**
for it and for the ROOT behind it.

```
python tools/port_platform.py                 -> 5/5 + 23/23 units (hud.c is a NEW unit)
                                                 91 + 49 + 611 passed (was 594: +17 checks)
                                                 link 164 distinct, CALLED 163 = A159 + B1 + C2 + D1
                                                 identity 229 = RESOLVED 65 + still-missing 164
                                                 NEWLY undefined: 0
python tools/port_code_check.py               -> 2048 ; differing: 0      (53 kinds, was 52)
python build/a6_shape.py                      -> SHAPE CENSUS: PASS, 53 kinds at 38/39,
                                                 kind 52's cnt= census 14/8/8/8 and 32 of 32 cells
python build/a7_third.py                      -> 76 compared, 0 mismatched (kind 52, a THIRD
                                                 implementation from the eight-row lattice)
python build/a7_mutations.py                  -> 24 / 15 / 3 / 3 / 35 / 9 / 24 / 0 differing
python build/a6_third.py                      -> 76 compared, 0 mismatched   (was 78 = 2 x 39)
python build/a6_mutations.py                  -> 8 / 26 / 38 / 38 / 38       (was 8/27/39/39/39)
python build/a6_stride_third.py               -> predicted 26 of 38 - the measurement, DERIVED
python tools/port_code_proto.py               -> 57 = 57 + 0 ; 29 = 18 + 11 refused ; 0 incompatibles
python tools/port_defsym.py                   -> 611 = 383 + 225 + 3        (was 610 = 382 + ...)
python tools/port_build.py --be               -> 989/989, 9 excluded (UNCHANGED - no src change)
python tools/port_host_names.py --check       -> CHECK: PASS
python tools/port_native_link.py --run        -> pass 1: 163 distinct, LINKED, exit 0, 163 stub(s)
python tools/port_native_link.py --entry      -> .ctors 101 ; HALT at __init_cpp_exceptions
```

**No runner byte moved** - nothing under `recomp/` or `port/native/` was touched - so **no gate is
owed**: binary still `A305A6E7...`, both manifests still `21DD1C9A...`, `0 of 2 259` rows, reconcile
2 887, and the control is `base_next69` (321 000 blks at frames 180 AND 300, shadow 0 page(s) differ,
exit 0, 34.6 s).

### 40.1 WHAT THE BODY IS, AND THE ENTRY THAT IS A `b` AND NOT A `bl`

Two pointer arguments. `self` carries a 0x30-byte matrix at `+0x30`, the flag word at `+0x6c`, the
alpha at `+0x70`, the vec2 at `+0x74`, the lockon target at `+0x7c`, the alternate matrix source at
`+0x80` and one word at `+0x04`. `obj` is a HUD model object that the body hands to
`atn_Model_updateMatrices` **as that body's own `self`** (`mr r3, r31` at 0x8009F620) - so the retail
has ONE object carrying both layouts, and a case that split it in two would not be this function.

Five steps: copy `self+0x30..0x5f` into a frame Mtx; IF `(self->0x6c & 0x400)` AND
`*(lbl_8087EFB4 + 0x2f8) == 4`, left-multiply the frame by `*(lbl_8087EFB4+0x2fc) + 0x124`; loop
`i < obj->0x38` with `glob[i] = dst[i]` **before** the branch and
`dst[i] = self->0x80 ? src[i] : frame * dst[i]`; dispatch the ROOT with
`*(u32*)(obj + obj->0x50*0x18 + 0x178)` as its index array; and IF `obj == self->0x4 + 0x10` AND
`self->0x7c != 0`, dispatch `atn_Lockon_updateTargetTextures`.

**Three callees, all landed, none borrowed** - `PSMTXConcat` (AP-FL), `atn_Model_updateMatrices`
(AP-FY, and this is the ONLY body in the tree that calls it) and `atn_Lockon_updateTargetTextures`
(AP-FQ). So this kind runs the real pipeline behind one dispatch.

**THE LR IS DECLARED AND THE REASON IS A PROPERTY OF THE RETAIL (trap (WWWW)).** The only entry to
the body is `hud_projectWorldPoints` - `config/symbols.txt: hud_projectWorldPoints = .text:0x8009F444;
size:0x4` - and its whole body is `b 0x8009F4AC`, a **TAIL BRANCH** (measured in the chunk:
`// 8009F444: b 0x8009F4AC`). A `b` does not write LR, so the word the prologue saves is its caller's
caller's, and **no `bl` to 0x8009F4AC exists anywhere in the image** - which is exactly why
`port_boot_order.py` has always listed this body among the 68 "never called anywhere" (it scans `bl`
targets). Both models declare 0, the slot is outside every case block, and it cannot be compared by
accident.

**AND THE DECOMPILED CALLER IS A KNOWN HAZARD, WRITTEN DOWN RATHER THAN GUARDED.** The tree renders
`hud_projectWorldPoints` as `void hud_projectWorldPoints(void) { atn_HUD_projectWorldPoints(); }` -
**no arguments**, because the tree declares the body `(void)` at `src/game_hud.c:84` and the retail's
entry is a tail branch, so the decompiler could not see the two slots (trap (UU):
`port_code_proto.py` now reads this as a REFUSED call site, "0 argument(s) for a 2-parameter
signature", which is the +1 in `29 = 18 + 11`). **The caller is not dead**: its ADDRESS is taken at
`src/game_hud.c:874-876` (`lis r5, hud_projectWorldPoints@ha` / `addi r5, r5, @l`), so it goes into a
table - trap (PPPP)'s shape one level out. A native build that ever reaches that table entry would
call this body with whatever is in rcx/rdx. **It is not reached today** (the native boot sequence
stops at `__init_cpp_exceptions`, and no case drives `hud_projectWorldPoints`), and the honest fix is
to recover the two registers at 0x8009F444 from the retail's own caller - a batch of its own.

### 40.2 THE ROOT'S SEEDING IS NOW ONE FUNCTION, BECAUSE IT HAS TWO CALLERS

`atn_Model_updateMatrices` used to be reached by exactly one kind (50, as the SUBJECT). It is now
reached by two: kind 52 drives it as a CALLEE, and hands it **its own object** as the ROOT's `self`.
The eleven blocks it reads (`MD_CTX`, `MD_SUB`, `MD_DEF`, `MD_SUB2`, `MD_DEF2`, the three record
blocks, `MD_IDX`, `MD_MATS`, `MD_R5`, `MD_DST`) plus the five recorders and the locked cache's
valid-but-different seeding moved into **`tls_case_md_seed(index, store, self)`**, with the `self`
block a PARAMETER: kind 50 passes `TLS_CASE_MD_SELF`, kind 52 passes `TLS_CASE_HP_OBJ`.

That is not tidiness, it is trap (VVV) applied before the fact: two arms planting the same eleven
blocks would disagree the first time either was corrected, and this layer's whole verification story
is that the two MODELS are compared while the CASE is shared. What stays in each arm is its own
poison and its own fields, and nothing else. **The values did not move**: `tls_case_md_seed(index,
...)` computes the ROOT's row from `index / TLS_CASE_KINDS`, so kind 52's 38 ordinals walk all ten of
AP-FY's rows - including the four `-1` rows, which is why `nr=` reads 3 on some of this kind's lines
and 5 on others (AP-FY's census, measured again through a second caller).

### 40.3 THE CASE: EIGHT ROWS, TWO AXES, AND THE CENSUS IS THE FORMULA'S

`TLS_CASE_KINDS` 52 -> 53, kind **52 `TLS_CASE_HUDPROJ`**. 2 048 / 53 gives **38 ordinals**
(index = 52 + 53m <= 2047 -> m <= 37), and the two axes are `row = m % 8` and
`count = (m / 8) % 4` - the divisor is the modulus above it (trap (AAA)). Census, printed and matched:

```
cnt= census        14 / 8 / 8 / 8     (m = 32..37 are the six extras, all at count 0)
(row, count) cells 32 of 32 reached   - every row at every count, six of them twice
count >= 1         3 ordinals per row, i.e. 24 lines
```

The eight rows are the body's own branch condition, one bit each: `self->0x6c & 0x400` (bit 0),
`*(lbl_8087EFB4 + 0x2f8) == 4` (bit 1), `self->0x80 != 0` (bit 2), the lockon tail (bit 3).
**BITS 0 AND 1 ARE THE TWO HALVES OF ONE `&&` AND THEY ARE DRIVEN APART ON PURPOSE**: row 2 arms the
flag with the compare FALSE and row 3 does the opposite, so a body that dropped EITHER conjunct takes
the arm on a row where the retail does not. MEASURED: dropping either one is 3 differing lines.

Nine planted blocks, at 0x22000..0x23713 - below the ROOT's frame (0x817FF000) and this body's own
(0x81801F40), so no two models in one address space share a byte (trap (CCCC)). **Two of them are
POINTER WORDS AT THE IMAGE'S OWN `.bss` ADDRESSES** (`lbl_8087EFB4` 0x8087EFB4, `lbl_8087EF40`
0x8087EF40), which the case plants and the tracked test restores - trap (RRRR): a case whose subject
is at a real address is a case the whole process can feel, and NOTHING else in this layer reads those
two words.

### 40.4 THE FIRST DIFFERING CASE WAS A NaN THROUGH AN ARGUMENT REGISTER

The first run read **1 differing of 2 048**, and it differed in ONE field of one line:
`la=7FC00000` against `la=7F800001`. `la=` is the lockon record's first float, i.e. the alpha the body
loads with `lfs f1, 112(r30)` and passes in f1.

**The two sides disagree about what an `lfs` of a signalling NaN does, and neither is wrong in
isolation.** The oracle honours cpu.c's f32 -> f64 -> f32 round trip, which QUIETS it
(7F800001 -> 7FC00000); the port's `tls_bef32_ld`/`tls_bef32_st` pair is BIT-PRESERVING, because this
layer's rule is that a guest float is its big-endian BYTES and not a C `float`. That is **trap (AAAA)
one level out**: not the arithmetic's NaN policy but the LOAD/STORE round trip's, across a float
ARGUMENT register. Nothing in the body branches on it.

So the alpha and the vec2 are seeded FINITE (`& 0x7F7FFFFF` clears the exponent's top bit) and the
cell is **DERIVED and NOT DRIVEN** (trap (MMM)) - stated in the seeding arm rather than hidden by a
mask whose reason nobody wrote down. **Trap (TTTT).**

### 40.5 THE THIRD READING FOUND THE INSTRUMENT'S OWN OPERAND RANGE

`build/a7_third.py` recomputes kind 52's whole line from the eight-row lattice and the retail's
structure, reading NEITHER C implementation: the frame Mtx, both concatenations, the loop, the two
FNV digests, `nr=`/`w5c=` from the ROOT's own row, and `la=`/`lt=` from the tail's two conjuncts.
`rd=` - the ROOT's 0x3c0-byte digest - is NOT recomputed (that is kind 50's subject and it has no
third implementation either); what it IS checked against is the digest of the untouched 0xA5A5A5A5
block, so "the ROOT wrote" is measured rather than assumed.

Its FIRST run read **37 of 38**, one `dd=` field. The cause was the instrument's INPUT RANGE
(**trap (VVVV)**): the matrices were seeded `-256..255`, which is exact for ONE product, but this body
CONCATENATES TWICE when its arm is armed (`frame = dir * frame`, then `dst[i] = frame * dst[i]`), so
the second pass multiplies a product of two integers by a third - up to `3 * (3*256*256) * 256`
= 1.5e8, past f32's 2^24. Index 688 is the only one of the thirty-eight where the rounding shows.

The range is now `-16..15`, and the whole chain is bounded by `3 * (3*16*16 + 16) * 16 + 784 = 38 416`,
well inside 2^24 - so the affine product is the same bits under ANY association or fma policy and the
third reading is a check on the BODY (which operand pair, which arm, which order) instead of on the
FPU. `PSMTXConcat`'s own arithmetic stays covered bit-exactly by kinds 28/30 with random data.
MEASURED after: **76 compared, 0 mismatched** (2 files x 38 lines).

### 40.6 EIGHT MUTATIONS, AND TWO CASE-SET HOLES THAT WERE BOTH IN ONE FIELD

`build/a7_mutations.py` breaks `port/code/hud.c` one statement at a time:

| mutation | differing | shape |
|---|---|---|
| M1 the copy-out `glob[i] = dst[i]` dropped | **24** | every `count >= 1` line: `g0=`/`gl=`/`dg=` |
| M2 the loop's `PSMTXConcat` arguments swapped | **15** | rows whose loop concatenates, `count >= 1` |
| M3 the `self->0x6c & 0x400` conjunct dropped | **3** | row 3, the cell where the flag is clear |
| M4 the `== 4` conjunct dropped | **3** | row 2, the cell where `+0x2f8` is 3 |
| M5 the loop test `<=` (one iteration too many) | **35** | all but the three `bit2` rows at `count == 3` |
| M6 the alternate source ignored | **9** | rows 1/5/6, `count >= 1` |
| M7 the tail's EQUALITY dropped | **24** | every row whose target is non-zero but the equality fails |
| M8 the tail's TARGET GUARD dropped | **0** | **CORRECT - see below** |

**M7 READ 0 ON THE FIRST RUN, AND THAT WAS A CASE HOLE (trap (DDDD)).** The case seeded `self->0x7c`
from the SAME bit as the equality, so the second conjunct was false on exactly the rows where the
first was - a mutation that drops the equality changed nothing. It now seeds the target NON-ZERO on
every row except the last, whose equality is TRUE, so the three reachable combinations are
(equality true, target set) on rows 1 and 4, (equality true, target ZERO) on row 7, and (equality
false, target set) on the rest. **AND THE FIX STILL READ 0**, because `obj->0x104` - the number of
targets the lockon body walks - was **ALSO** driven from bit 3, so a body that wrongly entered the
tail looped zero times and wrote nothing. **Two different ties to one bit, in one field, found by the
same mutation one after the other.** With the count always 1, M7 reads 24.

**M8 READS 0 AND THAT IS A FINDING ABOUT THE BODY, NOT A HOLE (trap (QQQQ)).** Dropping the
`self->0x7c != 0` guard changes nothing because `atn_Lockon_updateTargetTextures`'s OWN first
instruction is `if (target == 0) return` - the caller's guard is REDUNDANT, the two spellings are an
EQUIVALENT PROGRAM, and no case can separate them because the callee runs the same test one call
down. That is the same shape as AP-GE's "advance before the call" reading 0 differing, and it is
printed rather than hidden by a mutation that "should" have moved.

**Two of the mutations were the MUTATION's fault first.** M6's first version inverted the
alternate-source test, which read `self->0x80 == 0` -> a `psq_l` from address `r28` and **crashed the
harness** (AP-FX's (BBBB) class: a mutation that crashes is a measurement of the mutation, not a
differing line); it now ignores the source instead and reads 9. And M2 reads 15 where the prediction
was 18, because three of the eighteen candidate pairs **commute** - a property of the seeded
matrices, stated rather than explained away.

### 40.7 THE TRACKED TEST'S FIRST FAILURE WAS ITS OWN ASSUMPTION

`test_hud_project_world_points()` adds **17 checks** and its first run had one failure: "dst[1] is
UNTOUCHED" asserted the poison `0xA5A5A5A5`, but the case plants THREE matrices and `dst[1]` is the
second of them - so "untouched" is a comparison against the case's own seed, not against a poison the
case has already overwritten (**trap (XX)**, the sixteenth occurrence). The guards it does assert by
hand are the two that matter: the GLOBAL holds the ORIGINAL `dst[0]` while the DESTINATION holds
`frame * dst[0]` (with `frame = [[1,0,0,10],[0,1,0,20],[0,0,1,30]]` and `dst[0] = diag(2)`, so the
product is `[[2,0,0,10],[0,2,0,20],[0,0,2,30]]` - arithmetic a person can check), and the tail's two
writes.

### 40.8 WHAT MOVED, AND BY HOW MUCH

* **The link's gap moved for the first time in twelve batches: 165 -> 164 distinct**, because the body
  is now DEFINED by the port. `CALLED 163 = A159 + B1 + C2 + D1` (A lost one), `REFERENCE-ONLY
  (DATA) 0`, `absent 1` (`WinMain`), and the identity is **`229 = RESOLVED 65 + still-missing 164`** -
  re-derived by the link and printed, with `port/link_baseline_ga.txt` untouched.
* **The data layer moved by ONE: `610 = 382 + 225 + 3` -> `611 = 383 + 225 + 3`.** `lbl_8087EF40` is
  the new placement; `lbl_8087EFB4` was ALREADY placed (the tree's compiled units read it), which is
  why the batch printed `NEWLY undefined (1): lbl_8087EF40` and not two. Both are in
  `port/defsym_extra.txt` now, and the tracked test asserts BOTH placements by address.
* **The unit count moved 22 -> 23** (`port/code/hud.c`) and the test count 594 -> **611**.
* **`port_code_price.py` re-ranked itself: 165 -> 164 = 163 + `WinMain`, and the remaining share is
  0.146 %** (it was 0.488 % on the tracked inventory / 0.503 % by the census of record). The top of the
  list is now `fn_80209960` and `fn_802150F0` at 0.026 % and 0.015 % - **everything left in Phase 1
  is under 0.026 % of measured dispatch.** Provenance `config 18 -> 17`, `--check-addresses` `20 ->
  19 checked, 0 FAILED`.
* **`port_boot_order.py`: 164 -> 163 resolved to an address (config 17 / map 1 / name 145), `READY 152
  -> 151 / BLOCKED 12`**, still 1 on the entry path (`dungeon_initGlobalContext`, layer 3), and the
  BLOCKED set is unchanged because this body blocked nothing.
* **`port_native_link.py` pass 1: 164 -> 163 distinct**, LINKED, 163 stubs, `--run` exit 0, `--entry`
  still HALTS at `__init_cpp_exceptions` (0x80696578).
* **`port_build.py --be`: 989/989 with 9 excluded, UNCHANGED** - the tree did not move.

### 40.9 WHAT IT REFUSED, DID NOT PLACE, AND INTRODUCED

**Refused**: the two conjuncts of the concatenation arm as ONE axis (they are two bits, and dropping
either reads 3); a NaN alpha as a driven cell (the load/store round trip's NaN policy is not something
either model specifies - derived, not driven); `rd=` as a THIRD-IMPLEMENTATION field (recomputing the
ROOT's 0x3c0-byte digest is kind 50's subject and would mean a third implementation of a 259-
instruction body); a guard in the transcription against the argument-losing caller (a statement with
no retail word in it - the fix is to recover the caller's registers, not to defend against them);
random matrices for this kind (the composed chain overflows f32's exact range and the third reading
would fail for the instrument's reason); and editing `port/link_baseline_ga.txt` to make the identity
read what it used to.

**Not placed**: nothing new except the ONE data symbol above - `lbl_8087EFB4` was already there.

**Introduced**: `port/code/hud.c` (the new unit, 119 cited instructions); ONE prototype
(`void atn_HUD_projectWorldPoints(void *self, void *obj)`) and TWO `extern u8` data symbols in
`tls_guest_api.h`; kind **52** with its nine blocks, its eight-row lattice and `tls_case_hp_mtx`;
**`tls_case_md_seed`** (the ROOT's seeding extracted so two kinds cannot drift); the seeding arm, the
report arm (`cnt= g0= gl= dg= d0= dd= nr= w5c= rd= la= lt=`), the oracle model
`o_atn_HUD_projectWorldPoints` and its driver arm, the probe arm, and `test_hud_project_world_points()`
(17 checks); the two defsyms in **three** copies of the data-layer list plus `port/defsym_extra.txt`;
`build/a7_third.py` and `build/a7_mutations.py`; the 53-kind updates to `build/a6_shape.py` (which now
CHECKS kind 51's and kind 52's censuses against their formulas instead of printing them), `a6_third.py`,
`a6_mutations.py` and `a6_stride_third.py`; this section; a handover banner; and **four traps
(TTTT)/(UUUU)/(VVVV)/(WWWW)**.

### 40.10 THE QUEUE NOW

**Phase 1's timeline work is DONE.** `port_chain.py` reads 0 bodies for this body and 0 for
`atn_Model_updateMatrices`; every name left in `port_code_price.py` is under 0.026 % of measured
dispatch; and what remains is the two REFUSALS in writing (`OSInit`, no body on disk, and
`InitMetroTRK_BBA`, 133 bodies on a branch the disc does not take) plus `main` (0x80479A18, 1 160 B,
closure 3 823 bodies) - which is item 0c's remaining debt and 2-3 batches of its own.

**(TTTT) A FLOAT THAT CROSSES AN ARGUMENT REGISTER IS NOT A LOAD/STORE ROUND TRIP.** The alpha is
`lfs`'d and passed in f1; cpu.c's model round-trips it through f64 (which QUIETS a signalling NaN)
while this layer's `tls_bef32_ld`/`tls_bef32_st` pair preserves the BITS, per the rule that a guest
float is big-endian bytes. ONE case of 2 048 differed, in one field. A float field that is only
passed on is a derived-not-driven cell until both sides agree on the NaN policy - and the shape of the
differing set (one field, one case) is what named it.

**(UUUU) TWO GUARDS DRIVEN FROM ONE BIT IS A CASE HOLE, AND THE FIX IS ONE BIT PER GUARD - MEASURED
TWICE IN ONE FIELD.** `self->0x7c` shared bit 3 with the equality, so dropping the equality read 0
differing; the fix shared nothing and STILL read 0, because `obj->0x104` (the lockon's target count)
was also driven from bit 3, so a wrong entry into the tail looped zero times. A guard is only
observable if the thing it guards has a DIFFERENT value on the rows where it is false - and the
instrument that finds this class is a MUTATION, because `differing: 0` was true before and after.

**(VVVV) A THIRD IMPLEMENTATION'S OPERAND RANGE IS PART OF THE INSTRUMENT - AND THE BOUND IS THE
COMPOSED CHAIN, NOT ONE OPERATION.** `-256..255` is exact for one `PSMTXConcat`, but this body
concatenates twice, so the second pass multiplies a product of two integers by a third and lands at
1.5e8, past f32's 2^24. 37 of 38 lines agreed and ONE `dd=` did not, and that case (index 688) is the
only one of the thirty-eight where the rounding shows. `-16..15` bounds the whole chain at 38 416.
A third reading is only independent of the FPU if its operands make the FPU irrelevant.

**(WWWW) THE RETAIL'S ONLY ENTRY TO A BODY CAN BE A `b`, AND THEN NO `bl`-SCAN SEES IT.**
`hud_projectWorldPoints` is `size:0x4` at 0x8009F444 and its body is `b 0x8009F4AC` - a tail branch,
which does NOT write LR. So the body's saved LR is its caller's caller's, no `bl` names it anywhere
in the image, and the decompiled caller is a C function that lost BOTH its arguments - while its own
address is taken into a TABLE at `src/game_hud.c:874`. A body can be reachable, argument-bearing and
invisible to every call-based instrument at once; the instruments that see it are the symbol config
(`size:0x4` is the tell), the chunk's own `b`, and `port_code_proto.py`'s REFUSED call-site line.

## 41. AP-GH (BATCH 32): THE PRICE OF `main` HAS BEEN WRONG IN EVERY BRIEF SINCE AP-GB - and what it costs is not its size

Item 0c's remaining debt is `main`, and every brief since AP-GB has priced it the same way: **"1 160 B /
318 asm lines, closure 3 823 bodies, **2.4x the largest body this layer has landed**"**. The last clause
is FALSE, and the reason it stayed false is that the project had no instrument that measures what makes
a body expensive - `port_chain.py` counts bodies and `port_code_price.py` counts dispatch time, and
neither says why one 1 160-byte body is one batch and another is three.

```
python tools/port_body_price.py --calibrate

body                              insns  bltgt   gap  indir GPRsaved  unplaced
atn_HUD_projectWorldPoints          119      5     0      0        0         0
fn_800910D4                         364      0     0      0        0         0
atn_Lockon_updateTargetTextures     157      4     0      0        0         0
main                                290     29     0      5       18        14
```

### 41.1 THE NUMBER WAS WRONG IN BOTH DIRECTIONS

`main` is **0x80479A18, `size:0x488` = 1 160 B, 290 instructions** - measured, and the chunk agrees
(`chunk_0285_text1_804781C0.c : 290 instruction(s) in [0x80479A18, 0x80479EA0)`). **AP-FX's
`fn_800910D4` is 1 456 B / 364 instructions and AP-FU's `fn_80090C58` is 1 148 B / 287**, so `main` is
NOT 2.4x the largest landed body: it is **74 instructions and 296 bytes SMALLER than `fn_800910D4`**.
It is the third-largest Phase-1 body, not the largest. The claim was never re-measured, and the body
it discouraged for three sessions is smaller than one that landed.

### 41.2 WHAT IT ACTUALLY COSTS, MEASURED FOUR WAYS

`tools/port_body_price.py <symbol>` prices the MECHANISM:

* **DIRECT `bl`** - 34 sites to **29 distinct targets**: **8 already native** (`fn_80071D60`,
  `mem_getAllocSize`, `fn_800BFAC4`, `sky_renderStub`, `fn_805A6BD8`, `fn_805A6D14`, `OSGetTime`,
  `strlen`), **0 in the link's gap**, **21 NEITHER**.
* **INDIRECT DISPATCH** - **5 `bctrl` sites** (0x80479AC0, 0x80479B38, 0x80479B7C, 0x80479BF4,
  0x80479E70): a call whose target is a REGISTER. The layer models that with `tls_guest_call`, so its
  price is case work, not a body - but each site needs a case that controls what the register holds.
* **THE FRAME** - `stmw r14, 0x58(r1)`: **18 GPRs saved (r14..r31)**. Every landed body saves **0**;
  `main` is the first body in this layer whose frame holds more than two registers.
* **DATA REFERENCES** - 37 sites, **15 distinct addresses, 14 NOT placed**: 0x8087EE90, EE94, EE98,
  EEB8, EEE0, EF70, EFE8, F0A8, F4E8, F530, F534, F538, F540, F9A0 - and the fifteenth,
  **`lbl_8087EFB4`, is already placed, by AP-GG**. So `main` is the data layer's biggest single
  addition since AP-FG (twelve) and it is priced to the address.

### 41.3 AND ZERO OF ITS 29 TARGETS IS IN THE LINK'S GAP - WHICH IS TRAP (PPPP) AGAIN

The 3 823-body closure is `port_chain.py`'s, not the LINK's. `main` is an `asm` body that **no compiled
unit calls**, so not one of its 21 unwritten callees appears in `build/link_undefined_platform.txt`
today: the link has never seen them. **Writing `main` PULLS ALL 21 INTO THE GAP**, so the prediction is
`164 -> 185 distinct` unless those bodies are written or stubbed first - and that is a derived number,
checkable on the first link after `main` lands. It is the sharpest illustration yet of why the closure
and the gap are two different measurements: a body can be worth 3 823 bodies to the crawl and zero to
the linker until it is written.

### 41.4 THE INSTRUMENT'S OWN TWO DEFECTS, FOUND BY ONE WRONG WORD

Both were caught because `strlen` and `strcpy` read **NEITHER** - an absurd verdict for CRT symbols,
and the absurdity is the instrument (trap (XX)):

1. **`nm` IS NOT ON PATH.** The tool called `nm` and caught `OSError` into an EMPTY SET, so **every
   callee of every body read "NEITHER"** and the summary table still looked like a measurement. The
   toolchain's own `tools/w64devkit/bin/nm.exe` is what the other tools use, and the tool now REFUSES
   to report if that binary, the native executable, or the symbol list is missing.
   **Trap (XXXX): an instrument that degrades to an empty set still prints a measurement** - the same
   shape as AP-GG's mutation that CRASHED instead of differing, and as AP-GF's `--check-addresses` that
   was described in a docstring and never written.
2. **THE ALIAS RULE, ONE LEVEL DOWN AGAIN (trap (IIII)).** `bl 0x80091684` is `fn_80091684` in
   `symbols.map` and **`atn_Model_updateMatrices`** in `config/symbols.txt`, and the PORT defines the
   latter - so a verdict on ONE name is wrong about half the time. MEASURED: with the map's name only,
   **every landed body read 0 already-native**; resolving the address to its whole candidate set reads
   `atn_HUD_projectWorldPoints` 3 native / 2 NEITHER (the two ABI save/restore helpers, which the layer
   deliberately does not model) and `atn_Lockon_updateTargetTextures` 2 / 2.

### 41.5 WHAT THIS BATCH DID NOT DO, AND WHY IT IS THE RIGHT STOPPING POINT

**It did not write `main`.** With the price in hand the work is now bounded and itemised rather than
guessed at: one body of 290 instructions (smaller than one already landed), 21 callees to place or
stub, 5 indirect dispatch sites to case, an 18-register frame, and 14 data symbols. That is a batch of
its own with a starting point, which is exactly what AP-GF gave the HUD body - and the HUD body then
landed in ONE session, against AP-GF's estimate of two.

**No runner byte moved**, no port file changed and no data symbol was placed, so **no gate is owed**:
binary `A305A6E7...`, manifests `21DD1C9A...`, `0 of 2 259` rows, reconcile 2 887, `port_platform.py`
untouched at 5/5 + 23/23, 91 + 49 + 611, link 164 distinct, identity `229 = 65 + 164`,
`NEWLY undefined: 0`. **Introduced**: `tools/port_body_price.py` (the mechanism pricer, calibrated on
three landed bodies), this section, a handover banner, and **trap (XXXX)**.

**(XXXX) AN INSTRUMENT THAT DEGRADES TO AN EMPTY SET STILL PRINTS A MEASUREMENT.** The mechanism pricer
called `nm`, the call failed with `OSError` because `nm` is not on PATH, the exception became an empty
set, and the report then said every callee of every body was "NEITHER" - in a table with columns, a
header and a calibration row, i.e. in the shape of evidence. The tell was one absurd word (`strlen`
NEITHER). **A tool whose input set can be empty must REFUSE, not report** - and the calibration step is
what turns "these numbers look plausible" into "these numbers are a measurement".

## 42. AP-GI (BATCH 33): THE GAME'S `main` LANDS - and the two instruments that could not see its callees had the same hole

Item 0c's last debt, the body AP-GH measured and REFUSED to write with the price in hand. **It landed
in one session**, which is what AP-GH predicted after `atn_HUD_projectWorldPoints` came in at one
against an estimate of two.

```
python tools/port_platform.py     -> 5/5 + 24/24 units (port/code/main.c is a NEW unit)
                                     91 + 49 + 638 passed (was 611: +27 checks)
                                     link 184 distinct, CALLED 183 = A178 + B1 + C3 + D1
                                     REFERENCE-ONLY (DATA) 0, absent 1
                                     identity 229 = RESOLVED 65 + still-missing 164
                                     NEWLY undefined (20) - all named, and 20 is the prediction
python tools/port_code_check.py   -> 2048 ; differing: 0      (54 kinds, was 53)
python build/a6_shape.py          -> SHAPE CENSUS: PASS, 54 kinds at 37/38, kind 53's
                                     tk= census 13/8/8/8 and 32 of 32 (row, tasks) cells
python build/a8_third.py          -> THIRD READING (kind 53): 74 compared, 0 mismatched
python build/a8_mutations.py      -> 37 / 37 / 37 / 24 / 37 / 37 / 37 / 24 / 12 differing
python build/asm_diff.py          -> 290 instruction(s) = 290 ; DIFFERENCES 65, and ALL 65 are
                                     NAME-vs-ENCODING (bl <name> vs bl <decimal>, lis rX,<sym>@ha
                                     vs lis rX,<decimal>, lwz rX,lbl vs lwz rX,-disp(r13))
python tools/cite_diff.py         -> retail 290 ; cited 290 distinct ; UNCITED 0
python tools/port_code_proto.py   -> 58 = 58 + 0 ; 29 = 18 + 11 refused ; 0 incompatibles
python tools/port_defsym.py       -> 643 = 395 + 245 + 3   (was 611 = 383 + 225 + 3)
python tools/port_build.py --be   -> 989/989, 9 excluded (UNCHANGED - no src/ change)
python tools/port_host_names.py   -> CHECK: PASS
python tools/port_boot_order.py   -> 184 missing, READY 164 / BLOCKED 19, 21 OF THEM ON THE ENTRY
                                     PATH (was 1), share 0.541 %
python tools/port_code_price.py   -> 184 = 183 + WinMain, share 0.146 % -> 0.541 %
python tools/port_native_link.py --run              -> pass 1: 184 distinct, LINKED, 183 stubs, exit 0
python tools/port_native_link.py --run --call guest_main
                                                    -> guest call guest_main() ...
                                                       HALT: taskManager_initSystem (not native yet)
```

**No runner byte moved** - nothing under `recomp/` or `port/native/` was touched - so **no gate is
owed**: binary still `A305A6E7...`, both manifests still `21DD1C9A...`, `0 of 2 259` rows, reconcile
2 887, and the control is `base_next70` (321 000 blks at frames 180 AND 300, shadow 0 page(s) differ,
exit 0, 31.0 s).

### 42.1 THE BODY, AND THE ONE THING THAT IS NOT A RETAIL WORD

1 160 B / **290 instructions**, retail **0x80479A18** (`config/symbols.txt:9971`, `size:0x488`), and
the chunk agrees (`chunk_0285_text1_804781C0.c : 290 instruction(s) in [0x80479A18,0x80479EA0)`).
`port/code/main.c` is one statement per retail word with its `@0x` citation. The structure:

  prologue        `stwu`, `mflr`, `stw LR`, `stmw r14` (18 GPRs)                    4 insns
  nine constants                                                                    21 insns
  two lazy-init arms (flag, two vtable stores, `stb`, a dispatch)                   19 insns
  the update chain   20 calls, 3 conditionals, 3 indirect dispatches                ~200 insns
  the task loop      `for (i = 0; i < *(u32*)g_TaskManager; i++)`, entries of 0x14   27 insns
  the tail           `if (*(u32*)(r1+0x4c) == 2) ...` and the back-edge

**`MAIN_ITERS = 2` IS THE HARNESS'S, AND IT IS THE ONLY STATEMENT IN THE FILE WITH NO RETAIL WORD.**
`main` is `for (;;)`: there is no epilogue, no `lmw` and no `blr`, and both back-edges (0x80479E90
and 0x80479E9C) jump to 0x80479A84. A case that entered it would never return, so BOTH models run two
iterations and stop AT the back-edge, and the report prints `it=2`. Two is not arbitrary: the
lazy-init arms test their flag on every iteration, so two iterations drive BOTH "flag clear -> build"
and "flag set -> skip" inside every case for free.

**THE `stmw` SAVES THE ENTRY REGISTERS AND ALL EIGHTEEN ARE DECLARED 0.** Not one of r14..r31 has
been written when 0x80479A24 runs (the first write is 0x80479A40), and r14/r15 are `__start`'s two
boot arguments (`or r3, r14, r14` / `or r4, r15, r15` immediately before its `bl main` at
0x800041B0). The case POISONS all 0xa8 bytes of the modelled frame, so the SAVE is still a compared
field - a model that saved 17 registers, or started at +0x5c, leaves poison behind. The LR slot is
NOT declared: `bl main` is at 0x800041B0 and `__start`'s next instruction is `b exit` at 0x800041B4,
so `MAIN_LR` is the disc's own return address.

### 42.2 THE BLOCK THE CASE SET CANNOT DRIVE, AND WHY IT IS NOT A HOLE IN THE INSTRUMENT

If a task entry's FIRST word is zero (`lwzx r0, r31, r0` at 0x80479DB0, `bc 4, 2` at 0x80479DB8
SKIPS when non-zero) the body runs the 20-instruction block at 0x80479DBC..0x80479E5C - the
`strlen(lbl_80775BC8)` / allocate / `strcpy` / `sky_renderStub` initialisation - and then falls into
`lwz r4, 0(r15)` at 0x80479E60 with `r4 = 0`, i.e. it executes **`lwz r12, 4(0)`**, a read at FIXED
ADDRESS 4. That is what the retail does; on a console it is a wild read, so a real boot's array never
holds a zero. **The port would fault at address 4 and the oracle's memory model would return 0**, so
the two models cannot agree on that cell and it is NOT DRIVEN (trap (MMM)). The case therefore gives
every entry a non-zero object pointer. The block's seven callees - `strlen`,
`field_initGridPoints`, `mem_free`, `mem_getAllocSize`, `strcpy`, `sky_renderStub`,
`msl_releaseRefCount` - are REFERENCED (so the link's gap grows by them) but executed by no case, and
the mutation harness records that as a hole it cannot measure rather than as a pass.

### 42.3 THE CASE: FIVE BITS, EIGHT ROWS, AND THE TASK COUNT AS THE SECOND AXIS

`TLS_CASE_KINDS` 53 -> 54, so 2 048 / 54 gives **37 ordinals** (index = 53 + 54m <= 2 047 -> m <= 36),
`row = m % 8` and `tasks = (m / 8) % 4`; the census is 13 / 8 / 8 / 8 and **32 of 32 (row, tasks)
cells** are reached. The five bits are the four live branches plus one logged argument:

  bit 0  `init_done` - `lbl_8087F538`'s byte
  bit 1  `*(lbl_8087F4E8 + 0x84) == 1` -> the fog/item arm is SKIPPED
  bit 2  `*(lbl_8087F540) != 0` -> the one `stfs`
  bit 3  `*(lbl_8087F0A8 + 8) != 0` -> the `fn_8004D258` arm
  bit 4  `*(lbl_8087F0A8 + 0x30) == 30` -> the `cntlzw` pair, i.e. `fn_80071D60`'s second argument

**`init_done` IS DRIVEN WITH A DIFFERENT VALUE ON PURPOSE.** If the case planted the two words the
body builds, a body that IGNORED the flag would write identical values and agree - the guard's two
arms would be indistinguishable (trap (UUUU)'s family). The case plants a DIFFERENT function word, so
a rebuild shows up twice: in `v0=`/`v1=` and in the recorded function of the two dispatches.

**THE PAYLOAD IS THE CALL LOG, NOT MEMORY**: `it= n= lost= lg= fw= sp= lr= tw= v0= v1= fl= ft=`.
`lg=` is an FNV-1a over 96 log slots x (fn, r3..r7) plus the count and the overflow counter - the
body's whole observable - and the 96 slots are needed: the worst case is 91 calls (2 iterations x 30 +
2 tasks + the prologue's). `fw=` is a digest of the 0xa8-byte frame, `tw=` of the 0x60-byte clock
struct, and the clock's six 64-bit deltas are hand-checkable integers (42.4).

### 42.4 THE CLOCK IS AN INPUT, AND ITS STEP IS WHAT MAKES `subfc`/`subfe` OBSERVABLE

`main` reads `OSGetTime` six times per iteration and stores six 64-bit deltas. With the model's
DEFAULT (a still virtual clock) every delta is 0 by construction, the three `subfc`/`subfe` pairs
subtract a value from itself, and the operand ORDER cannot be seen at all - the case set would be
comparing a constant with itself. So the platform gained ONE opt-in setter,
`tls_platform_set_virtual_time_step(u32)` (the base already existed as
`tls_platform_set_virtual_time`), and both sides pin the same pair from the case:

  base 0x00000010FFFFFF00, step 0x40000000 -> the six reads of one iteration are
  0x11_3FFFFF00, 0x11_7FFFFF00, 0x11_BFFFFF00, 0x11_FFFFFF00, 0x12_3FFFFF00, 0x12_7FFFFF00
  and the three deltas are (lo 0x40000000, hi 0), (0x40000000, 0) and (0x40000000, **1**).

The step is chosen so a carry happens INSIDE one iteration; the deltas are ITERATION-INVARIANT, which
is why two iterations leave the same six words as one. With step 0 - every body landed before this
one - the platform's behaviour is bit-for-bit what it was.

### 42.5 THE TWO INSTRUMENTS THAT COULD NOT SEE ITS CALLEES, AND THEY HAD THE SAME HOLE

`main` is an `asm` body that NO COMPILED UNIT CALLS, so the link had never seen its 21 unwritten
callees (AP-GH's trap (PPPP), measured). Writing it pulled them in - and then:

**`port_defsym.py` PLACED THIRTEEN OF THEM AS DATA**, one line each,
`PROVIDE(fn_800A5554 = 0x800A5554)`, because its classifier reads `port/generated/c_only_be` - the
tree with every `asm` body REMOVED and replaced by `/* [port_split] asm function X ... removed */`.
A body reached only from another `asm` block is PRESENT there as a COMMENT and ABSENT as a call, the
`name(` regex cannot see `bl fn_800A5554`, and the classifier's fall-through is "place it as data" -
**AP-GA's wall one level down**: in the native link a CALL to a `--defsym` absolute address is a REL32
that cannot reach 0x8xxxxxxx. `port_platform.py`'s provenance split had the SAME hole and read all 20
as REFERENCE-ONLY (DATA). The fix is ONE rule in ONE place (`port_symusage.Usage.set_asm_text`): the
`bl`/`b`/`bla` target set, built once from the RETAIL text, and both tools now pass it in. Measured
after: `placed 383 -> 395` (+12: the 12 data names this body needed that were not already placed),
`CODE 225 -> 245` (+20: exactly `main`'s callees), `unresolved 3` (unchanged), and the native link's
pass 1 went `164 -> 184`.

**AND THE PREDICTION WAS 185.** AP-GH derived `164 -> 185` from "21 NEITHER callees". The measurement
is **184**: 21 - `strcpy`. `strcpy` is not in `build/native.exe` because NOTHING REFERENCED IT YET,
so `port_body_price.py` read it NEITHER - but it is a CRT name, and the first link that calls it pulls
it from `libmingw32.a`. The price tool's "NEITHER" is a statement about the CURRENT binary, not about
the CRT's archive, and it over-predicts by exactly one for every host name. That single word is the
whole difference between the derived 185 and the measured 184.

### 42.6 WHAT MOVED, ALL MEASURED

* **The link's gap: 164 -> 184 distinct** (+20 code names), `CALLED 183 = A178 + B1 + C3 + D1`,
  `REFERENCE-ONLY (DATA) 0`, `absent 1` (`WinMain`). The tracked baseline is UNTOUCHED:
  `229 = RESOLVED 65 + still-missing 164`, and `NEWLY undefined (20)` is its own line naming all
  twenty. **This is the first time `NEWLY undefined` has not been 0**, and it is the mechanism working:
  a body no compiled unit calls can be worth 3 823 bodies to the crawl and 20 names to the linker.
* **The data layer: `611 = 383 + 225 + 3` -> `643 = 395 + 245 + 3`** (+12 placed, +20 CODE, 3
  unresolved unchanged). NINETEEN data names are in `port/defsym_extra.txt`; twelve of them were new
  undefined names, and the other seven were already placed because the tree's compiled units read them.
* **Units 23 -> 24** (`port/code/main.c`) and checks 611 -> **638** (+27, `test_guest_main`).
* **`port_code_price.py`: 163 -> 184 = 183 + WinMain**, share **0.146 % -> 0.541 %**, provenance
  `config 17 -> 26`, `--check-addresses` 19 -> 26 checked / 0 FAILED. The set is bigger because the
  gap is bigger, not because a body came back.
* **`port_boot_order.py`: 163 -> 184 missing, READY 151 -> 164 / BLOCKED 12 -> 19**, and **21 of the
  missing are now ON THE ENTRY PATH** (was 1) - because `main` is on it and its 20 callees are in the
  gap. `deepest` is still `dungeon_initGlobalContext` (layer 3). The BLOCKED set names its blockers,
  e.g. `atn_Model_updateAnimation` blocked by `field_initGridPoints, mem_free, msl_releaseRefCount`.
* **`port_native_link.py`: pass 1 163 -> 184, LINKED, 183 stubs, `--run` exit 0**, `--entry` still
  HALTS at `__init_cpp_exceptions`, and **`--run --call guest_main` executes the game's own `main`
  and HALTS at `taskManager_initSystem (not native yet)`** - the first time this project has run the
  game's frame loop at all.
* **`port_build.py --be`: 989/989 with 9 excluded, UNCHANGED** - no `src/` change.

### 42.7 THE INSTRUMENTS

**`build/a8_third.py` - a THIRD IMPLEMENTATION of kind 53's whole line**: it recomputes `n=`, `lg=`,
`fw=`/`sp=`/`lr=`, `tw=`, `v0=`/`v1=`, `fl=` and `ft=` from the case's lattice and the retail's own
structure, reading NEITHER C implementation, and it reads BOTH outputs (probe and oracle): **74
compared, 0 mismatched**. Its first run read 37 of 37 on every field EXCEPT `lg=`, and its own first
two defects were the instrument's (trap (XX) again): it hashed only the `n` used log slots instead of
all 96, and it wrote the six clock reads' high and low halves the wrong way round. The measured words
named both - the 24-word clock dump was compared field by field rather than against the digest.

**`build/a8_mutations.py` - NINE mutations, each naming the fact it tests**: 37 / 37 / 37 / 24 / 37 /
37 / 37 / 24 / 12 differing. Three of the nine taught something:
  * **M3's prediction was 13 and the measurement is 37** (trap (XXXX)'s family): inverting the
    lazy-init flag test also makes the NON-init rows SKIP the build and call nothing, so `n=`/`lg=`
    move on every row as well.
  * **M4 READ 0 TWICE (trap (QQQQ))**: the first version patched only the FIRST of the two `stb`s,
    and the two arms write the SAME global byte - an EQUIVALENT PROGRAM, so 0 measured the mutation.
    With both patched it reads 24, and **the docstring's first arithmetic for that 24 was 21** because
    rows 0..4 occur FIVE times each and only rows 5..7 four (trap (CCCCC)). The measurement stands and
    the prose was wrong twice.
  * The task-dispatch and `cntlzw` mutations read exactly the predicted 24 and 12, which is what makes
    the other seven numbers evidence rather than a table.

### 42.8 WHAT IT REFUSED, WHAT IT DID NOT PLACE, AND WHAT IT INTRODUCED

**Refused**: the block at 0x80479DBC (its only reachable outcome is `lwz r12, 4(0)`, a wild read - the
two models cannot agree there, so it is transcribed, cited and NOT DRIVEN); the symbol `main` (the
host CRT owns it and the boot harness defines it - no compiled unit references the guest `main`, so
only `--call main` is lost); a still clock (every 64-bit delta would be 0 by construction and three
instruction pairs unobservable); <string.h> in the body (the tree's `include/types.h` declares
`memset`/`memcpy` with u32 counts and the CRT's are size_t - a CONFLICTING DECLARATION, measured); the
25 callee prototypes in `tls_guest_api.h` (the native stub generator compiles that header
force-included and emits `void X(void)`, so a prototype with parameters is a `conflicting types`
ERROR - 38 diagnostics on the first link); the four function addresses as SYMBOLS (a symbol's address
is a HOST address in the two harnesses, so the stored frame words would disagree between them: they
are macros, one copy of the value); and treating the price tool's NEITHER as a statement about the CRT
(it over-predicted the gap by exactly one, `strcpy`).

**Not placed**: the symbol `main` (see above). **Placed**: nineteen data symbols, twelve of them new
(`lbl_8087EE94 EE B8 F4E8 F530 F534 F538 F9A0 807C8A98 80775B30 B60 B98 BC8` were the new undefined
ones; `EE90 EE98 EEE0 EF70 EFE8 F0A8 F540` were already placed through the tree's own references).

**Introduced**: `port/code/main.c` (the new unit, 290 cited instructions); kind **53** with its eight
rows, five bits and 96-slot log; `tls_mn_rec`/`tls_mn_reset`/`tls_mn_digest` and the 25 recorders;
`tls_case_set_writer` (the store hook the two frame-writing callees need); `TLS_CASE_MAIN_TICK_BASE`/
`_STEP`; the oracle's `o_guest_main` + `o_cntlzw`; the probe's and the test's driver arms;
`test_guest_main` (27 checks); `tls_platform_set_virtual_time_step`; `build/a8_third.py`;
`build/a8_mutations.py`; the 54-kind updates to `build/a6_shape.py` (which now CHECKS kind 53's
census, its `it=` and its `lost=` against the formula), `a6_third.py`, `a6_mutations.py`,
`a6_stride_third.py` (whose ORDINAL RANGE is now derived instead of `range(38)` - it was counting an
ordinal that no longer exists) and `a7_third.py`; the `bl`-target rule in `port_symusage.py` and its
two callers; the nineteen defsyms in three copies of the data-layer list plus `port/defsym_extra.txt`;
this section; a handover banner; and **four traps (YYYY)/(ZZZZ)/(AAAAA)/(BBBBB)** plus two more
((CCCCC)/(DDDDD)) for the two predictions the measurements corrected.

**(YYYY) A BODY CALLED ONLY FROM AN `asm` BLOCK IS ABSENT FROM A TREE THAT REMOVES `asm` BODIES, SO A
NAME-KEYED CLASSIFIER PLACES IT AS DATA.** `port_split` deletes every `asm` body and leaves one
comment per body, so `bl fn_800A5554` survives as prose and `fn_800A5554(` does not exist. MEASURED:
13 of `main`'s 20 callees were placed as data (`PROVIDE(fn_800A5554 = ...)`) by `port_defsym.py`, and
`port_platform.py`'s split called all 20 REFERENCE-ONLY (DATA). **Two instruments, one hole, and the
tell was a `PROVIDE(<function> = ...)` line in a linker script.** The fix is one rule in one place:
the `bl`/`b`/`bla` target set, built once from the RETAIL text (`src/`), and BOTH callers pass it.
A `b` counts because a tail branch is an entry too (AP-GG's (WWWW)).

**(ZZZZ) THE WORD AT A GLOBAL IS THE CALL TARGET, NOT A POINTER TO A TABLE.** `lwz r12, lbl_807C8A98`
loads the WORD at 0x807C8A98 into CTR, so the body CALLS that word. The case's first version planted a
pointer to a table of functions, and the recorded dispatch target became the case's SCRATCH ADDRESS;
the tracked test then asserted the table's CONTENTS and failed with the address in the message. **A
`lwz` then `mtctr` is one indirection, not two** - `lwz r12, 0(r3)` followed by `mtctr r12` is two,
and the two idioms are one instruction apart in the same body (0x80479B18 vs 0x80479AA4).

**(AAAAA) A MUTATION THAT PATCHES ONE OF TWO WRITES TO THE SAME GLOBAL IS AN EQUIVALENT PROGRAM.**
`main` writes the lazy-init flag in BOTH arms. Patching the first arm's `stb` read **0 differing** and
that is CORRECT (trap (QQQQ)): the second arm still set it. The observable form of "the flag is never
set" is to patch BOTH, and then it reads 24. **A 0-differing mutation is a measurement of the MUTATION
first** - and here the first fix was ALSO wrong in prose (see (CCCCC)).

**(BBBBB) A PROTOTYPE IN THE LAYER'S API HEADER IS A COMPILE ERROR IN THE NATIVE STUB GENERATOR.**
`port_native_link.py` emits `void <name>(void) { ++hits; halt(name); }` for every name in the gap and
compiles that file with `tls_guest_api.h` FORCE-INCLUDED. So a prototype WITH PARAMETERS in the header
is a `conflicting types` ERROR on the stub: MEASURED, 38 diagnostics on the first link after `main`
landed. **The header is the LAYER'S API - the bodies the port IMPLEMENTS.** A callee that is only
REFERENCED is declared where it is used. (A data `extern` is safe there: the stub generator defines
functions, not objects.)

**(CCCCC) A PREDICTED COUNT MUST BE DERIVED FROM THE OCCURRENCE TABLE, NOT FROM ARITHMETIC IN PROSE.**
The mutation that drops both `stb`s moves the five non-init rows, and the docstring said "5+4+4+4+4 =
21" while the measurement said 24. Rows 0..4 occur FIVE times each (37 = 4x8 + 5) and only rows 5..7
four, so it is 5+5+5+5+4. **The formula is the table, and an arithmetic line typed from memory is a
third copy of it** (trap (VVV) in a new place).

**(DDDDD) A `<string.h>` INCLUDE ON A GUEST BODY IS A CONFLICTING DECLARATION, AND THE TWO HOST NAMES
MUST BE DECLARED WITH THE CRT'S OWN SIGNATURE.** `main` calls `strlen` and `strcpy`; the tree's
`include/types.h` (reached through `tls_platform.h`) declares `memset`/`memcpy` with **u32** counts and
the CRT's prototypes are **size_t**, so including <string.h> in a port body is an error before it is a
style question. `extern unsigned long long strlen(const char*);` (size_t) and `extern char*
strcpy(char*, const char*);` are what bind, in the harnesses and in the native link alike.

## 43. AP-GJ (BATCH 34): THE ALLOCATOR PAIR LANDS, AND THE TWO BODIES ARE THE SAME 107 INSTRUCTIONS AT A 0x5A0 OFFSET

`mem_free` (0x800844D8) and `field_initGridPoints` (0x80084A78), `size:0x1AC` = 428 B each, in a new
unit `port/code/field.c`. They were the two names `port_boot_order.py` listed as blocking
`atn_Model_updateAnimation` (0.292 %, the largest single item left) and the cheapest mechanism in
`main`'s 20-callee queue: **four direct callees, all already native; ZERO indirect dispatch; no
`stmw`; one data address and it is already placed.**

```
python tools/port_platform.py     -> 5/5 + 25/25 units (field.c is a NEW unit)
                                     91 + 49 + 655 passed (was 638: +17 checks)
                                     link 182 distinct, CALLED 181 = A176 + B1 + C3 + D1
                                     REFERENCE-ONLY (DATA) 0, absent 1
                                     identity 229 = RESOLVED 65 + still-missing 164
                                     NEWLY undefined (18) - the two landed names are GONE
python tools/port_code_check.py   -> 2048 ; differing: 0      (55 kinds, was 54)
python build/a6_shape.py          -> SHAPE CENSUS: PASS, 55 kinds, kind 54's
                                     calls= census 13/8/8/8 and 32 of 32 (row, calls) cells
python build/asm_diff.py          -> 107 = 107 instructions on EACH, 18 printed differences on EACH
                                     and all 18 NAME-vs-ENCODING
python tools/cite_diff.py         -> 107 cited / 0 uncited on EACH
python build/a9_third.py          -> THIRD READING (kind 54, the INIT): 74 compared, 0 mismatched
python build/a9_mutations.py      -> 37 / 37 / 37 / 37 / 37 differing, and M6 a CRASH
python tools/port_code_proto.py   -> 59 = 59 + 0 ; 29 = 18 + 11 refused ; 0 incompatibles
python tools/port_defsym.py       -> 641 = 395 + 243 + 3   (was 643 = 395 + 245 + 3)
python tools/port_build.py --be   -> 989/989, 9 excluded (UNCHANGED - no src/ change)
python tools/port_host_names.py   -> CHECK: PASS
python tools/port_boot_order.py   -> 182 missing, READY 165 / BLOCKED 16, 19 ON the entry path,
                                     share 0.526 %
python tools/port_code_price.py   -> 182 = 181 + WinMain
python tools/port_native_link.py --run   -> pass 1: 182 distinct, LINKED, 181 stubs, exit 0
python tools/port_native_link.py --entry -> .ctors 101 ; HALT at __init_cpp_exceptions
```

**No runner byte moved** - nothing under `recomp/` or `port/native/` was touched - so **no gate is
owed**: binary `A305A6E7...`, manifests `21DD1C9A...`, `0 of 2 259` rows, reconcile 2 887. The control
is `base_next70` (321 000 blks at frames 180 AND 300, shadow 0 page(s) differ, exit 0, 31.0 s).

### 43.1 THE DUPLICATE, MEASURED BEFORE ANY CODE WAS WRITTEN

`tools/port_body_price.py` said both bodies had **the same** 8 `bl` sites to 4 targets, all native,
and the same single data address - which is either two bodies with an identical call shape or ONE body
at two addresses. The measurement:

* retail streams: **117 dumped lines each, 9 differing operand strings, and every one is a branch
  target exactly +0x5A0 away** (0x80084580 -> 0x80084B20, 0x800844F8 -> 0x80084A98, ...);
* `asm` blocks: **112 lines each, 12 differing, and every one is a LABEL NAME**;
* `asm_diff`: **107 = 107** on each (`port_retail`'s dump repeats a `bdnz` loop body at its target, so
  the real count is 107 and the dump's 117 is the tool's own line count - the 428-byte size agrees
  with 107 words and nothing else).

So `field_initGridPoints` is `mem_free` at +0x5A0, and the second transcription is GENERATED from the
first by shifting each `@0x` citation (traps (HHHHH)/(VVV) both apply: a duplicate body is not a
duplicate transcription, and the generation is a convenience - the evidence is `asm_diff` and
`cite_diff` run SEPARATELY on each).

### 43.2 WHAT THE BODY IS, AND WHY THE LAZY GUARD NEEDS TWO CALLS

On the first call it builds a static record at `lbl_807C709C` (0x1CC bytes) - a 32-byte size at +4,
two vtable-word pairs at +0x38/+0x40 and +0xC8/+0xD0, two counts (8 and 6), two arrays
`[+0x58,+0xC8)` and `[+0xE8,+0x138)` zeroed by `bdnz` loops of **7 and 5** iterations, five
`field_initContext` sub-contexts, `fn_80082CAC(record)`, the chain node registered with
`__register_global_object`, and the byte flag `lbl_8087EF08`. Then, on EVERY call, it does the only
thing its name promises: `fn_800832AC(record, argument, *(u32*)(record + 4), 0)`.

**THE INIT IS IDEMPOTENT ON EVERYTHING THE CASE CAN COMPARE EXCEPT THE FREE LISTS**, so a case that
called it once would not be able to tell a guarded body from an unguarded one. The case therefore
calls it **1..4 times** (the second axis) and ALTERNATES the two bodies, and a model that
re-initialised would ZERO the list the previous free built: `rc=` moves, and `calls=1` vs `calls=2`
differ on the same row (measured: `C4F48652` vs `76E6162E`).

### 43.3 THE PAYLOAD, AND THE ONE FIELD A THIRD IMPLEMENTATION CANNOT RECOMPUTE

`row= calls= n= lost= lg= fl= ri= rc= t0= c0=`. `lg=` is the 96-slot log of the GUEST CALLS the free
makes through the dispatcher (a real body on both sides); `ri=` is the init's own write window (its 18
scalars, the two arrays and +0x1B0, **in retail order**); `rc=` is the whole 0x1D0-byte record.

`build/a9_third.py` recomputes from the retail's constants everything the INIT owns and the free
cannot reach - `fl=`, `t0=` (32) and `c0=` (0x80778598) - and **REFUSES to recompute `ri=`/`rc=`**:
the init writes the two arrays that the free then appends its nodes INTO, so both digests are the JOINT
observable of this body and AP-FN's 218-instruction `fn_800832AC`, and recomputing them would be a
third implementation of THAT body (the same refusal kind 50 records for the ROOT's `rd=`). The init's
EXTENTS are measured by the mutation harness instead.

### 43.4 THE SIX MUTATIONS, AND THE ONE THAT CRASHED

`37 / 37 / 37 / 37 / 37` for M1 (the first loop's count `>> 5`, i.e. 3 iterations instead of 7), M2
(its first store one slot off), M3 (the two sub-container vtables swapped), M4 (the init's `stb`
dropped in the FIRST body) and M5 (the tail's third argument forced to 0) - every one moves every
line, which is what the alternating two-body case buys.

**M6 READ A CRASH, NOT A DIFFERING LINE, AND THAT IS THE MEASUREMENT**: dropping the `+0x1B0` store
leaves the case's poison there and the FREE dereferences it, so `record+0x1B0` is **an input of the
tail, not an output of the init** - the field is load-bearing in a way its position suggested it was
not. AP-FX's (BBBB) class, and it is recorded rather than removed.

### 43.5 WHAT IT REFUSED, WHAT IT PLACED, AND WHAT IT INTRODUCED

**Refused**: a third implementation of the record digest (the free owns the arrays - 43.3); a
POST-INIT record planted by the case (that would be a third copy of the init's semantics); TWO
separate kinds for the two bodies (they are one code; one kind that alternates them is what makes a
mutation in either arm observable); and the `__register_global_object` transcription per unit (the
port now has ONE, `tls_register_global_object`, promoted out of `dungeon.c`'s `static` - a second
copy would have been two chain heads). **Placed**: nothing new - all seven of the body's data symbols
were already placed by AP-FG. **Introduced**: `port/code/field.c` (both bodies), kind **54**, the
`ri=` digest, the shared `tls_register_global_object`, `test_field_allocator` (17 checks),
`build/a9_third.py`, `build/a9_mutations.py`, the 55-kind updates to the a6/a7/a8 instruments, this
section, a handover banner, and **four traps (EEEEE)/(FFFFF)/(GGGGG)/(HHHHH)**.

**(EEEEE) A MUTATION THAT CRASHES IS TELLING YOU THE FIELD IS AN INPUT.** M6 drops an init store and
the harness dies instead of differing, because the tail READS that word as a pointer. A crash is a
measurement of the field's ROLE, and the honest record says which class it is - do not "fix" it by
seeding the word.

**(FFFFF) A TEST THAT READS A FIELD AFTER THE THING THAT OVERWRITES IT IS MEASURING THE OVERWRITER.**
`test_field_allocator`'s first version asserted "the two arrays are zeroed by the init" AFTER one free
- and the free had filled all seven slots with {pointer, vtable} pairs, so both assertions failed and
the INIT's zeroing was never visible to the test at all. The extent is now measured where it IS
observable: by mutation (M1/M2 read 37).

**(GGGGG) A HARDCODED CASE INDEX IS A FUNCTION OF `TLS_CASE_KINDS`, AND THE FAILURE NAMES THE WRONG
BODY.** `code_test.c`'s `test_guest_main` drives kind 53 through indices 53/107/161/215/485, i.e.
`53 + 54*m`. With `TLS_CASE_KINDS` 55 those indices select KINDS 53/52/51/50/45 and **seven of its
checks failed with messages about the clock, the fog arm and the task loop** - the body was fine and
the INDEX was stale. Every such index must be written `KIND + KINDS*m` (and the pattern is now in the
file).

**(HHHHH) A DUPLICATE BODY IS NOT A DUPLICATE TRANSCRIPTION, AND IT *IS* A SHARED BLIND SPOT.**
`mem_free` and `field_initGridPoints` are the same 107 instructions, so a misreading of one is a
misreading of both - the pair cannot catch it. What CAN is that the case ALTERNATES them across calls
(so a mutation in one arm is not masked by the other) and that `asm_diff`/`cite_diff` were run
SEPARATELY on each. AP-GI's M4 read 0 for exactly the opposite reason - one of two writers patched -
and the analogy is recorded because it is the same trap from the other side.

## 44. AP-GK (BATCH 35): MSL's REFERENCE-COUNT RELEASE LANDS - 30 instructions, two counters, two dispatches, and the case set corrected the reading

`msl_releaseRefCount`, retail **0x806952C4**, `size:0x78` = 120 B, **30 instructions**,
`src/msl_cpp.c`, now `port/code/msl_cpp.c`. It was the last blocker `port_boot_order.py` named on
`atn_Model_updateAnimation`'s chain - and it is the smallest body this layer has landed by any measure.

```
python tools/port_platform.py     -> 5/5 + 26/26 units (msl_cpp.c is a NEW unit)
                                     91 + 49 + 667 passed (was 655: +12 checks)
                                     link 181 distinct, CALLED 180 = A176 + B1 + C2 + D1
                                     NEWLY undefined (17) - one more name gone
python tools/port_code_check.py   -> 2048 ; differing: 0      (56 kinds, was 55)
python build/a6_shape.py          -> SHAPE CENSUS: PASS
python build/asm_diff.py          -> 30 = 30 instructions, 120 bytes, DIFFERENCES 2
python tools/cite_diff.py         -> 30 cited / 0 uncited
python build/a10_third.py         -> THIRD READING (kind 55): 72 compared, 0 mismatched
python build/a10_mutations.py     -> 36 / 12 / 8 / 4 / 6 / 12 differing
python tools/port_code_proto.py   -> 60 = 60 + 0 ; 29 = 18 + 11 refused ; 0 incompatibles
python tools/port_defsym.py       -> 640 = 395 + 242 + 3
python tools/port_build.py --be   -> 989/989, 9 excluded (UNCHANGED)
python tools/port_host_names.py   -> CHECK: PASS
python tools/port_boot_order.py   -> 181 missing, READY 165 / BLOCKED 15, 18 ON the entry path
python tools/port_code_price.py   -> 181 = 180 + WinMain
python tools/port_native_link.py --run   -> 181 distinct, LINKED, 180 stubs, exit 0
python tools/port_native_link.py --entry -> .ctors 101 ; HALT at __init_cpp_exceptions
```

**No runner byte moved**, so **no gate is owed**: binary `A305A6E7...`, manifests `21DD1C9A...`,
`0 of 2 259` rows, reconcile 2 887; control `base_next70`.

### 44.1 THE BODY, AND THE ONE THING THE CASE TAUGHT BACK

The object carries a vtable pointer at +0, a SECONDARY count at +4 and a PRIMARY count at +8. The body
decrements +4 and, only if it reached zero, dispatches `*(*(self)+0x10)` (slot 4) with the object; then
decrements +8 and, only if THAT reached zero, dispatches `*(*(self)+8)` (slot 2) with `(self, 1)`.

**THE +8 DECREMENT IS INSIDE THE +4 ARM.** A re-derivation reads the two counters as symmetric and
writes them as two independent blocks; the retail puts `lwz r0, 8(r31)` at 0x806952F8, AFTER the
`bne` at 0x806952E4, so a case whose secondary count does not reach zero leaves the primary counter
**untouched**. The case's count axis and its bit 0 are separate for exactly this reason, and mutation
M2 measures it: moving the +8 store moves **12** lines, and 12 is exactly the `cnt = 1` census.

**AND THE CASE CORRECTED THE OTHER HALF OF THE READING.** The first version of the kind's comment said
the two VTABLE SLOT WORDS were gates - "a zero slot makes the body skip that dispatch". The measurement
says otherwise: **neither site tests `r12` for zero** (the only zero test in the body is
`cmpwi r31, 0`, on the ARGUMENT, and it is dead), so a zero slot still DISPATCHES and the recording
stub logs a call to address 0 (`d0=00000000` on rows 0/1/4/5). The bits are still driven - 0 vs
0x80500200 changes the recorded target - but the comment now says what the instructions do.

### 44.2 THE THIRD READING RECOMPUTES EVERY FIELD

`build/a10_third.py` derives the whole kind from the lattice: `c4=`, `c8=`, `n=`, the two dispatch
targets and `lg=` - the last from the recorded `(fn, r3..r7)` per dispatch and the 96-slot FNV the
report publishes. **72 compared (36 lines x 2 files), 0 mismatched.** It is the first kind in this
layer whose THIRD implementation is complete rather than partial: there is no callee to refuse, because
`msl_releaseRefCount` has none.

### 44.3 THE SIX MUTATIONS, AND WHY FIVE OF THE SIX ARE SMALLER THAN THE WHOLE SET

`36 / 12 / 8 / 4 / 6 / 12`. The first prediction said 36 for all six and the measurements say what the
lattice already knew:

* **M1** (the first guard inverted) and **M6** (the second) move every line a guard can reach: 36 and
  12 - and 12 is the `cnt = 1` census, because the second dispatch is only reachable when the FIRST
  guard fired.
* **M2** (the +8 store at the wrong offset) moves exactly the 12 `cnt = 1` lines: the decrement only
  runs inside the +4 arm.
* **M3** (the slot-4 dispatch reads slot 2) moves **8**, not 12: on the four rows where bits 1 and 2
  are EQUAL the two slot words hold the same value, so reading the wrong one is invisible. **That is a
  case-set property, stated rather than hidden** - the slots have to differ for a wrong-slot read to be
  visible, and the rows that make them differ carry the mutation.
* **M4** (the slot-2 read) moves **4** - the second dispatch runs on fewer rows and only some of those
  have the slots differing; **M5** (the destructor argument 1 -> 0) moves **6**.

### 44.4 WHAT IT REFUSED, WHAT IT PLACED, AND WHAT IT INTRODUCED

**Refused**: driving the dead `cmpwi r31, 0` (the only way is a null `this`, which faults one
instruction earlier - trap (MMM)); a per-row vtable with MORE slots (two are all the body reads);
printing the case's own seeds (the object's vtable pointer and the two slot words - trap (VVV)).
**Placed**: nothing. **Introduced**: `port/code/msl_cpp.c`, kind **55**, `build/a10_third.py`,
`build/a10_mutations.py`, the 56-kind updates to the a6/a7/a8/a9 instruments, `test_msl_release` (12
checks), the header prototype, and **one trap (IIIII)** - plus the correction of a reading (44.1).

**(IIIII) A HARDCODED CASE INDEX IS A FUNCTION OF `TLS_CASE_KINDS` - THIRD TIME, AND THE FIX IS THE
EXPRESSION.** `test_guest_main`'s five indices were `53 + 54*m` written as literals; when the kind
count moved 54 -> 55 -> 56 they silently selected OTHER KINDS and seven checks failed with messages
about the clock and the fog arm. They are now `KIND53_M(m)`, i.e. `TLS_CASE_MAIN + TLS_CASE_KINDS * m`,
and the same shape was used for kind 55's test from the start. **A number that is a function of a
constant is written as that function, or every later batch pays for it** - and this one paid twice.

## 45. AP-GL (BATCH 36): `LCDisable` - TEN INSTRUCTIONS, AND THE THIRD READING CAUGHT AN ADDRESS THE DISASSEMBLY DIFF COULD NOT SEE

`LCDisable`, retail **0x805ED3D0**, `size:0x28` = 40 B, **10 instructions**, `src/OSCache.c:207`, now
`port/code/lcdisable.c`: **no direct callees, no indirect dispatch, no frame, no data reference** - the
smallest body this layer has landed by every measure, and the last one-word callee on
`atn_Model_updateAnimation`'s chain that needed nothing else first.

```
python tools/port_platform.py     -> 5/5 + 27/27 units (lcdisable.c is a NEW unit)
                                     91 + 49 + 675 passed (was 667: +8 checks)
                                     link 181 distinct, CALLED 180 = A176 + B1 + C2 + D1
python tools/port_code_check.py   -> 2048 ; differing: 0      (57 kinds, was 56)
python build/a6_shape.py          -> SHAPE CENSUS: PASS, kind 56 lce= census 18/17 and 32 of 32 cells
python build/asm_diff.py          -> 10 = 10 instructions, 40 bytes, DIFFERENCES 2 (mfhid2/mthid2)
python tools/cite_diff.py         -> 10 cited / 0 uncited
python build/a11_third.py         -> THIRD READING (kind 56): 70 compared, 0 mismatched
python build/a11_mutations.py     -> 35 / 17 / 24 / 35 differing
python tools/port_code_proto.py   -> 61 = 61 + 0 ; 29 = 18 + 11 refused ; 0 incompatibles
python tools/port_defsym.py       -> 640 = 395 + 242 + 3 (UNCHANGED)
python tools/port_build.py --be   -> 989/989, 9 excluded (UNCHANGED)
python tools/port_host_names.py   -> CHECK: PASS
python tools/port_native_link.py --run   -> LINKED, 180 stubs, exit 0
python tools/port_native_link.py --entry -> .ctors 101 ; HALT at __init_cpp_exceptions
```

**The link's gap does NOT move (181), and that is stated rather than glossed**: no linked body calls
`LCDisable` yet - it is on `atn_Model_updateAnimation`'s chain, and that body is not written. The
batch's value is that the chain's cheapest leaf is BANKED and TESTED before the body that needs it, at
a cost of 40 bytes and one platform primitive.

**No runner byte moved**, so **no gate is owed**; control `base_next70`.

### 45.1 (JJJJJ) `lis rX, -N` LOADS -N SHIFTED, NOT ITS SIGN EXTENSION - AND `asm_diff` CANNOT SEE IT

The first version of `port/code/lcdisable.c` wrote `r3 = 0xFFFFE000u` for `lis r3, -8192`, reading the
signed 16-bit immediate as if `lis` sign-extended it. **It does not: it puts the immediate in the HIGH
half, so `lis r3, -8192` is exactly `0xE0000000`** - the locked cache's base, which is the whole point
of the instruction.

**`build/asm_diff.py` read 10 = 10 with 2 differences and neither was this**, because the operand TEXT
in the `asm` block is `-8192` in both the source and the retail: the difference is in the VALUE, not the
string. **`build/a11_third.py` found it**: it recomputes `nv=` from the retail's own block addresses,
read `nv=00000080` (128 of 512 slots still valid) on 16 lines, and that is the offset arithmetic
falling outside the array - because a walk starting at `0xFFFFE000` does not cover `[0xE0000000,
0xE0004000)`. The fix moved 16 lines to agreement.

**THE LESSON IS THE LAYER'S OWN PREMISE RESTATED**: a disassembly diff compares TEXT, and a
transliteration's defects are in the SEMANTICS - which is what the three readings exist for. `asm_diff`
plus `cite_diff` plus `differing: 0` would all have passed with the wrong base.

### 45.2 (KKKKK) A LATTICE AXIS THAT IS A "CLEARABLE BIT" MUST BE SET ON EVERY ROW

The lattice's first version had `bit 0 = HID2's LCE set or not`, and `hid2=` read **0 on every line**:
clearing a bit that is already clear is INVISIBLE, so the axis was a no-op. The fix is to seed LCE on
**every** row and make the axis the OTHER bits: `bit 0 = 0x0F0F0000 or 0`, so the report's `hid2=` reads
`0x00000000` or `0x0F0F0000` and three different wrong bodies are each visible -
a body that does not clear LCE reads `0x10000000`/`0x1F0F0000`, one that clears bits 2..4 reads
something else, one that clobbers HID2 reads `0`. **A mutation drove the first version to 0 differing
on that axis and the fixed one to 17.**

### 45.3 (LLLLL) AN ORDINAL CENSUS IS PER KIND, NOT PER MODULUS

`build/a6_shape.py`'s formula helper computed kind 52's (row, count) census and the checks for kinds
53/54/56 reused it. With `TLS_CASE_KINDS = 57` the ordinals are `k + 57*m < 2048`, so kind 52 has **36**
of them and kind 53 has **35** - and the census check failed with `KIND 53 tk CENSUS OFF THE FORMULA`
while both the case and the formula were correct. The helper now takes the kind. **This is the third
batch in a row where a derived count was reused from a different consumer** (AP-GI's (CCCCC) was the
same shape in the doc line) and the rule is the same: derive it from the thing you are checking.

### 45.4 THE PLATFORM PIECE, AND THE FOUR MUTATIONS

`tls_platform_lc_dcbi(ea)` invalidates one locked-cache block in AP-GC's `s_lc_valid`/`s_lc_tag` and
counts the calls; `tls_platform_lc_seed_valid(n)` is the case's seeding primitive (each seeded slot gets
a tag of its own index, so a body that invalidated the WRONG slots leaves a valid one behind).
**`dc=` is the count because 512 and 511 are indistinguishable in `nv=`** - both leave the array empty,
which is why the count is published.

`35 / 17 / 24 / 35`: M1 (the trip count 511) moves every line; M2 (the "clear bits 2..4" mask) moves the
17 rows whose other-bits bit is set; M3 (the stride 64) moves the 24 rows whose seeded extent reaches
past block 255; M4 (the `mthid2` dropped) moves every line, because every row seeds LCE.

**REFUSED**: a separate kind for the `dcbi` primitive (it is a platform service, not a guest body - the
case compares the three WORDS the drivers publish, kind 12's idiom); a case that seeds all 512 slots one
by one (the primitive does it and the tags are what makes a wrong-slot invalidation visible).
**PLACED**: nothing. **INTRODUCED**: `port/code/lcdisable.c`, the two platform primitives and the
counter, kind **56**, `build/a11_third.py`, `build/a11_mutations.py`, the 57-kind updates, the
per-kind census helper, `test_lc_disable` (8 checks), the header prototype, and **four traps
(JJJJJ)/(KKKKK)/(LLLLL)**.

## 46. AP-GM (BATCH 37): MSL's SATURATING DOUBLE -> u32 CAST LANDS - and the body `port_body_price.py` could not see reads THREE doubles through a `lis`/`addi` pair

`runtime_clampDouble`, retail **0x80695D84**, `size:0x5C` = **92 B**, **23 instructions**,
`src/runtime.c:844`, now `port/code/runtime.c`: **no direct callees, no indirect dispatch, ONE data
address**, and it is the cheapest slice `port_chain.py` names on `atn_Model_updateAnimation`'s chain -
92 B against `mem_realloc`'s 440 B (which is a third copy of the allocator and therefore not a
citation shift) and against `fn_8007A4CC`'s 100 B (which has a callee) and `fn_80071D80`'s 132 B
(five callees, four of them GX).

**IT IS MSL's `__cvt_fp2unsigned`, AND THE NAME `runtime_clampDouble` IS THE TRAP.** It is not a
clamp: it is the SATURATING double -> u32 conversion the C standard's unsigned cast needs on a CPU
with no unsigned convert instruction, and `src/OSContext.c:10` says so in a comment beside its own
`extern void` declaration. The four arms, and everything below is measured rather than read off the
name:

```
f1 < 0.0            -> 0
!(f1 < 2^32)        -> 0xFFFFFFFF      ; the clamp, and the UNORDERED case is HERE
0.0 <= f1 < 2^31    -> (u32)f1         ; one `fctiwz`, low word only
2^31 <= f1 < 2^32   -> (u32)(f1-2^31) + 0x80000000
```

```
python tools/port_platform.py     -> 5/5 + 28/28 units (runtime.c is a NEW unit)
                                     91 + 49 + 690 passed (was 675: +12 test_clamp_double, +3 fixtures)
                                     link 181 distinct, CALLED 180 = A176 + B1 + C2 + D1  (UNMOVED)
python tools/port_code_check.py   -> 2048 ; differing: 0      (58 kinds, was 57)
python build/a6_shape.py          -> SHAPE CENSUS: PASS, kind 57 16 of 16 patterns, 32 of 32 cells
python build/asm_diff.py          -> 23 = 23 instructions, 92 bytes, DIFFERENCES 5 - all five the
                                     instrument's (see 46.1)
python tools/cite_diff.py         -> 23 cited / 0 uncited
python build/a12_third.py         -> THIRD READING (kind 57): 70 compared, 0 mismatched ;
                                     sensitivity: the swapped-constants reading is wrong on 12 of 70
python build/a12_mutations.py     -> 6 / 2 / 4 / 6 / 6 / 21 differing (six mutations, see 46.5)
python tools/port_code_proto.py   -> 62 = 62 + 0 ; runtime_clampDouble: 55 INERT (void) declarations
                                     ; call sites 29 = 18 + 11 (UNCHANGED)
python tools/port_defsym.py       -> 641 = 396 + 242 + 3      (was 640 = 395 + 242 + 3)
python tools/port_build.py --be   -> 989/989, 9 excluded       (UNCHANGED)
python tools/port_host_names.py   -> CHECK: PASS
python tools/port_native_link.py --run   -> LINKED, 180 stubs, exit 0
python tools/port_native_link.py --entry -> .ctors 101 ; HALT at __init_cpp_exceptions
python tools/port_boot_order.py   -> READY 165 / BLOCKED 15    (UNCHANGED - see 46.3)
```

**THE THREE CONSTANTS ARE `{0.0, 2^32, 2^31}` IN THAT ORDER**, and that is the body's own trap:
`lbl_807667C0` holds `0000000000000000`, `41F0000000000000`, `41E0000000000000` - measured off
`orig/main.dol` (data4 section, file 0x729560 + 0x23940) - and the two BIG ones sit in the order the
three `lfd`s and three `fcmpu`s USE them, which is the reverse of the natural `{0, 2^31, 2^32}`. A
re-derivation that assumes the natural order clamps at 2^31: it saturates every value in
`[2^31, 2^32)` instead of converting it, and **never runs the `fsub`/`addis` path at all**. Six of
the case's 35 lines see it, and on the 2^32 - 1 row it is invisible to the return word and visible
only in `cv=` (mutation M1).

**THE `bge` AT 0x80695DB0 IS `LT == 0`, SO IT IS TAKEN FOR NaN TOO.** `fcmpu cr6` leaves LT clear for
UNORDERED and `bc 4,24` branches on "LT clear", so the second guard is `!(f1 < 2^32)` and NOT
`f1 >= 2^32`. The two differ on exactly one input class, and the case's qNaN row is the only thing in
the whole batch that can see the difference: a body written with `>=` runs `fsub` on a NaN and
returns 0 instead of 0xFFFFFFFF (mutation M2 = 2 lines).

**`fctiwz` + `stfd` + `lwz` IS THE CONVERSION AND ONLY THE LOW WORD IS READ.** `stfd f2,8(r1)`
writes 8 bytes and `lwz r3,12(r1)` reads the second of them. The high half is **UNDEFINED by the
ISA**, so the port writes only the integer at 12(r1) and leaves 8(r1) as the case poisoned it, while
the oracle's model makes its own choice there (`0xFFF80000 | result`). **The report therefore
compares the word the guest's own `lwz` reads (`cv=`) and the poison words on each side of the
frame (`fl=`/`fo=`), and deliberately does not compare the undefined half** - requiring two
implementations to agree about an undefined word would be inventing a hardware fact.

### 46.1 (MMMMM) `asm_diff` CANNOT SEE WHICH CONDITION REGISTER A BRANCH TESTS

`asm_diff` reads **23 = 23 instructions, 92 bytes, 5 differences**, and **all five are the
instrument's own spelling**:

| # | src (via `@ha`/`@l` and the assembler's implied BI) | retail |
|---|---|---|
| 1 | `lis r4, -32650` | `lis r4, 32886` |
| 11 | `bc 4, 0` | `bc 4, 24` |
| 14 | `bc 12, 0` | `bc 12, 28` |
| 19 | `bc 12, 0` | `bc 12, 28` |
| 20 | `addis r3, r3, 32768` | `addis r3, r3, -32768` |

The two `lis`/`addis` pairs are the SAME 16-bit field printed signed on one side and unsigned on the
other. The three branch lines are worse than cosmetic: `asm_diff`'s `BRANCH` table maps `bge` to
`(4, 0)` and `blt` to `(12, 0)` **with the BI hardcoded to cr0's LT**, so a `bge cr6` and a `blt cr7`
canonicalise to cr0's condition whatever register they name. **The instrument cannot distinguish a
body that branches on cr6/cr7 from one that branches on cr0** - and this body is three-quarters
branches on other registers. A transliteration that dropped `cr6` and tested cr0 (whose LT was left
by the FIRST `fcmpu`) would print the same three "differences" and pass. What caught the semantics is
the case set (the qNaN row exists for exactly that) and the third reading, not the diff. This is
**AP-GL's (JJJJJ) one step further out**: there the diff compared TEXT and missed a VALUE; here it
cannot even represent the OPERAND.

### 46.2 (NNNNN) A MUTATION'S EXPECTED LINE COUNT IS A SUM OVER PATTERNS OF EACH PATTERN'S MULTIPLICITY - and the multiplicities are NOT uniform

The first run of `build/a12_mutations.py` predicted **4** for M4 and **18** for M6 and measured **6**
and **21**. Both errors are one mistake: 35 ordinals over 16 patterns is `16*2 = 32` plus three, so
**patterns 0, 1 and 2 occur THREE times and patterns 3..15 TWICE**. The correct predictions are a SUM:

    M4  patterns 0 and 1        -> 3 + 3 = 6
    M6  patterns 0,1,2,3,5,6,7,8,9 -> 3+3+3 + 2*6 = 21

The layer has recorded this family three times (AP-GI's (CCCCC), AP-GJ's (GGGGG), AP-GL's (LLLLL))
as "a derived count reused from another consumer"; this is the same shape with a different owner -
**the lattice's own row census**. A prediction multiplied by one multiplicity is a number that came
from somewhere else.

### 46.3 (OOOOO) THE INSTRUMENTS SPLIT IN TWO, AND THIS BODY IS INVISIBLE TO HALF OF THEM

Three of the layer's instruments read the **RETAIL TEXT** (`port_body_price.py`, `port_chain.py`, and
the new third reading) and three read the **TRANSFORMED TREE** (`port_platform.py`'s link,
`port_boot_order.py`, `port_defsym.py`). `runtime_clampDouble` is reached only from `asm` bodies that
`port_split.py` removed, so:

* the retail-based tools see it - `port_chain` puts it at depth 1 of `atn_Model_updateAnimation`'s
  closure and `port_body_price` prices it at 92 B - which is how the batch could be chosen at all;
* the tree-based tools cannot, so **landing it moves NO link number** (181 distinct, CALLED 180
  unchanged), **no boot-order number** (READY 165 / BLOCKED 15 unchanged), and it was **not in the
  gap** to begin with. That is not a shortfall of the work; it is the measurement of a blind spot,
  and it is why this batch's only moving census lines are the layer's own (units, checks, kinds,
  data).

**And the same blindness produced the batch's most useful instrument finding**: `port_body_price.py`
reports **"DATA REFERENCES: 0 site(s)"** for a body that reads three doubles, because it matches the
`.sda21` form (`lwz rX, -N(r13)`) and this address is a `lis`/`addi` pair. The body's one data symbol
therefore had to be found by READING the instructions. AP-GI's record already says the price tool's
"14 unplaced" is its blind spot rather than the count; this is the same blind spot with its price
tag: a body can be the cheapest thing on a chain and still have its data invisible.

### 46.4 (QQQQQ) THE "UNPLACED" COLUMN WAS THE DELTA OF A SET PARSED FROM A FILE WHOSE LINES START WITH `-Wl,`

Choosing the slice required pricing `atn_Model_updateAnimation`, and the price tool's data column said
**"15 NOT placed"** of 16 - the number the brief has carried since AP-GH. Four of those fifteen are
in `build/defsym_args.rsp` and **are placed** (`lbl_8087EEB0`, `lbl_8087EF8C`, `lbl_8087EFA8`,
`lbl_8087EFB8`): the tool reads the placed set with

    m = re.match(r'--defsym[=,]\s*(\w+)', line.strip())

and `re.match` anchors at position 0, while `port_defsym.py` writes every line as
`-Wl,--defsym,NAME=0xADDR`. **The pattern never matched one line of the file it was reading**, so the
placed set was `port/defsym_extra.txt` ALONE - the code layer's own tracked introductions - and
"unplaced" silently meant "no code-layer batch has introduced it". After the one-line fix
(`(?:-Wl,)?--defsym`): the root reads **11 NOT placed, not 15**; `fn_80615400` reads **0, not 1**;
`fn_800BDB40` reads **0, not 1**.

**AND THE TOOL'S OWN `--calibrate` IS UNCHANGED BY THE FIX - all four bodies read 0 either way** -
because the four calibration bodies are exactly the ones whose data a code-layer batch introduced, so
the calibration could not see the defect it was calibrated against. That is (OOOOO)'s lesson at the
instrument level: a claimed "already placed" is only as good as the list it was deltaed against, and
this list had one consumer too few.

The body this batch landed is **not** affected in the part that matters: `port_body_price.py` still
reports **"DATA REFERENCES: 0 site(s)"** for `runtime_clampDouble`, because the `lis`/`addi` blindness
(46.3) is a different one - and it is why the 24-byte table had to be found by READING the
instructions rather than by trusting a census.

### 46.5 (PPPPP) THE EMITTED FIXTURE TABLE IS A FUNCTION OF `TLS_CASE_KINDS` TOO

When `TLS_CASE_KINDS` moved 57 -> 58, `port_platform.py` reported **646 passed, 41 FAILED**, and every
message named a DIFFERENT kind - "fixture case 119: 12 word(s) recorded, the kind prints 4", "case
128 (kind 12, 1 word(s))". The case generator was correct and the comparison was `differing: 0`; the
**emitted** table in `port/code/code_test.c` (`s_fixture[]`, written by
`port_code_check.py --write-fixtures`) had been emitted for 57 kinds, so its indices had all moved.
Re-emitting fixed all 41 with no hand edit. **A number that is a function of `TLS_CASE_KINDS` is
written as that function, or it is re-emitted** - and this is the first time the layer has caught the
fixture block rather than a test's indices paying for the move (AP-GJ's (GGGGG), AP-GK's (IIIII)).

### 46.6 THE PAYLOAD, THE SECOND AXIS, AND THE SIX MUTATIONS

`pat= pz= x= cv= fl= fo=` - and every compared field is one of the three things the body can get
wrong:

* **`pat`/`x`** are the case's own labels: sixteen input bit patterns, each chosen for the branch it
  drives - `+0.0` and `-0.0` (the lower guard's EQUAL case, and the integer path's 0), the smallest
  subnormal, `1.5`/`123.75` (truncation), `-1.5`/`-1.0`/`-1e300`/`-inf` (the negative arm),
  `2^31-0.5`, `2^31`, `2^31+0.5`, `2^32-1`, `2^32` (the equality the clamp actually tests), `+inf`,
  and **qNaN** (the one row that separates `!LT` from `>=`).
* **`cv=`** is the word the guest's own `lwz` reads - the LOW half of `fctiwz`'s result BEFORE the
  `addis`. It is what separates "the `fsub`/`fctiwz` path ran" from "it did not" independently of the
  return word, on the rows where the two paths happen to agree.
* **`fl=`/`fo=`** are the poison words on each SIDE of the 16-byte frame the `stwu` allocates. The
  `stfd` writes 8 bytes at r1+8, so both must survive: the store's OFFSET and WIDTH become compared
  facts instead of assumptions.
* **the second axis is the frame poison** (`0xA5A5A5A5` or `0x5A5A5A5A`), because the body has no
  other input - the poison is the only thing it could destroy that is not already an input, and 32 of
  32 `(pattern, poison)` cells are reached.

`6 / 2 / 4 / 6 / 6 / 21`: **M1** the two big constants swapped (6 - the "natural order" misreading);
**M2** `>=` instead of `!(<)` (2 - the qNaN rows); **M3** `>` instead of `>=` (4 - NaN plus the exact
2^32 row, so M3 - M2 is the equality); **M4** `<=` instead of `<` on the lower guard (6 - and the
RETURN WORD does not move on any of them, 0 either way, so only `cv=` sees it); **M5** the `addis`
dropped (6); **M6** the store at 8(r1) instead of 12(r1), the high half (21 - the nine converting
patterns, with the non-uniform multiplicities of 46.2).

**The third reading** (`build/a12_third.py`) is 70 compared / 0 mismatched over both output files,
and its own sensitivity line says what it would catch: the swapped-constants reading is wrong on
**12 of 70** lines. It parses `orig/main.dol` itself, uses the image's THREE WORDS AS THE GUARDS
(rather than hardcoding 2^31/2^32), takes the input from the printed `x=`, and transcribes the three
branches as the CR BITS the retail tests (`bc 12,0`, `bc 4,24`, `bc 12,28`) - so it is a third
reading of the retail, not a second copy of either implementation.

### 46.6 WHAT MOVED, WHAT WAS REFUSED, WHAT WAS NOT PLACED, WHAT WAS INTRODUCED

**MOVED**: units 27 -> **28**; checks 675 -> **690** (12 in `test_clamp_double` + the re-emitted
fixture table); `port_code_check` **2048 / differing 0 over 58 kinds**; `a6_shape` PASS with kind
57's 16 of 16 patterns and 32 of 32 cells; proto **62 = 62 + 0** with **55 inert** `(void)`
declarations for this symbol (the tree's own wrong prototype, measured); the data layer
**641 = 396 + 242 + 3**; `port_body_price` on the chain - **already native 11 -> 12, NEITHER 14 ->
13**; `port_chain`'s closure **183 -> 182** with `runtime_clampDouble` in "reached but already
native". **UNMOVED, AND SAID SO**: the link's gap (181 distinct / CALLED 180), the boot-order census
(READY 165 / BLOCKED 15), `port_build --be` (989/989, 9 excluded), `port_host_names`, the native
link's 180 stubs and `--entry`'s halt at `__init_cpp_exceptions`.

**REFUSED**: writing the undefined high half of `fctiwz`'s result (the ISA leaves it undefined - the
port writes only the low word and the payload compares only what the guest reads); a case that drives
the FPSCR's exception bits (neither side publishes them, and `ppc_fctiw`'s `VE` path needs a guest
MSR this layer does not model for FP); a `f64` return type anywhere (the retail returns r3 - the
whole reason `src/OSContext.c`'s `extern void` is wrong); and adding a **second** copy of the
`.sda21`-only price scan rather than stating its blind spot (46.3).

**PLACED**: `lbl_807667C0` - the 24-byte table of three doubles, a `lis`/`addi` address, added to
`port/defsym_extra.txt` (the tracked authority), to the code-test and probe defsym lists, and to the
header as an `extern`. It is the batch's only data move: 640 -> 641.

**NOT PLACED**: nothing that this body reads. The data words `atn_Model_updateAnimation` itself reads
are untouched - that body is still not written - and its gap is **9 indirect sites / 11 unplaced words
(after 46.4's instrument fix; the brief carried 15) / 69 `bl`s to 25 targets, 12 native and 13
NEITHER**. Three of the four words that left the unplaced list did so because the TOOL was wrong, not
because they moved: they were placed all along.

**INTRODUCED**: `port/code/runtime.c`, **kind 57** (58 kinds), the two frame/poison primitives as
case constants, `build/a12_third.py`, `build/a12_mutations.py`, the 58-kind updates to the a6 census,
`test_clamp_double` (12 checks), the re-emitted fixture table, the header prototype and `extern`, the
three defsym additions, the `port_body_price.py` placed-set fix, and **five traps
(MMMMM)/(NNNNN)/(OOOOO)/(QQQQQ)/(PPPPP)**.

**No runner byte moved** - nothing under `recomp/` or `port/native/` was edited - so **no gate is
owed**: binary still `A305A6E7...`, manifests still `21DD1C9A...`, `0 of 2 259` rows, reconcile
2 887, control `base_next70`.

## 47. AP-GN (BATCH 38): THE SMALLEST BODY IN THE LAYER LANDS - 20 B, 5 instructions - and BOTH readings of `rlwimi` were wrong in the same place, which is why the second one is mechanical

`fn_80615400`, retail **0x80615400**, `size:0x14` = **20 B**, **5 instructions**,
`src/GXFrameBuf.c:572`, now `port/code/gx_framebuf.c`: **no frame, no callee, no branch, one data
address** (`__GXData`, the `.sda21` pointer at 0x80888718 = `_SDA2_BASE_` + 376). It is the second of
the three sub-40-byte leaves `port_chain.py` named on `atn_Model_updateAnimation`'s chain, and the
smallest body this layer has landed - 20 B against AP-GL's `LCDisable` at 40.

**IT IS A TWO-BIT FIELD INSERT INTO THE GX DRIVER'S STATE BLOCK**: read `__GXData`, take the word at
`+0x23C`, `rlwimi r0, r3, 7, 23, 24`, store it back. Nothing else - no FIFO write, no TEV state, no
shader; the whole proof is the word it leaves behind. (AGENTS.md's renderer rule is about
`recomp/gfx_d3d11.c`'s hand-rolled layer and does not reach a guest counter field.)

```
python tools/port_platform.py     -> 5/5 + 29/29 units (gx_framebuf.c is a NEW unit)
                                     91 + 49 + 703 passed (was 690: +10 test_gx_gamma, +3 fixtures)
                                     link 181 distinct, CALLED 180 = A176 + B1 + C2 + D1  (UNMOVED)
python tools/port_code_check.py   -> 2048 ; differing: 0      (59 kinds, was 58)
python build/a6_shape.py          -> SHAPE CENSUS: PASS, kind 58 8 of 8 argument patterns,
                                     16 of 16 (pattern, seed) cells, and the w ^ seed invariant
python build/asm_diff.py          -> 5 = 5 instructions, 20 bytes, DIFFERENCES 1 (see 47.3)
python tools/cite_diff.py         -> 5 cited / 0 uncited
python build/a13_third.py         -> THIRD READING (kind 58): 68 compared, 0 mismatched ;
                                     sensitivity: the MSB-numbered fold is wrong on 42 of 68
python build/a13_mutations.py     -> 21 / 17 / 17 / 12 / 34 / 21 differing (six, see 47.4)
python tools/port_code_proto.py   -> 63 = 63 + 0 ; fn_80615400: 5 INERT (void) declarations
                                     ; call sites 29 = 18 + 11 (UNCHANGED)
python tools/port_defsym.py       -> 641 = 396 + 242 + 3      (UNCHANGED - see 47.5)
python tools/port_build.py --be   -> 989/989, 9 excluded       (UNCHANGED)
python tools/port_host_names.py   -> CHECK: PASS
python tools/port_native_link.py --run   -> LINKED, 180 stubs, exit 0
python tools/port_native_link.py --entry -> .ctors 101 ; HALT at __init_cpp_exceptions
python tools/port_boot_order.py   -> READY 165 / BLOCKED 15    (UNCHANGED - make (OOOOO) of it)
```

**THE FIELD IS THE ARGUMENT'S BITS 0..1, AT THE WORD'S BITS 7..8**, and this is the batch's one
substantive reading:

    rlwimi rA, rS, SH, MB, ME  =  rA with bits MB..ME (MSB-numbered, INCLUSIVE) replaced by the same
                                  bits of rotl(rS, SH)

    mask(23, 24) = bits 23..24 MSB  =  LSB bits 8..7  =  0x00000180
    a LEFT rotate by 7 puts a source LSB bit i at LSB bit i+7, so the two destination bits 7 and 8
    receive the source's LSB bits 0 and 1

    word = (word & ~0x180) | ((r3 & 3) << 7)

**AND THE RETAIL CANNOT SEE ITS OWN FIELD.** Four of the five call sites (`GXInit.c:1092`,
`game_script.c:3037`, `game_drv_gx_tex_cache.c:1203`, `game_drv_audio_dsp.c:259`) pass `li r3, 0`;
the fifth (`game_script.c:3117`) passes `lwz r3, 0x30(r3)`, a loaded word whose low bits nothing in
the image constrains. **A body that cleared bits 7..8 unconditionally would be indistinguishable from
the correct one on four of the five retail call sites** - so the mapping is a fact the LATTICE
measures, not one the game demonstrates. That is the batch's answer to "why case work for a
five-instruction body".

### 47.1 (RRRRR) A ROTATE'S DIRECTION FLIPS WHEN YOU NUMBER BITS FROM THE MSB - and the fold that follows is the NATURAL one, not the clever one

The first version of `port/code/gx_framebuf.c` wrote **`(((gamma >> 14) & 3) << 7)`**, from a
derivation that read `rlwimi` in MSB numbering and concluded "destination MSB 23 takes source MSB 16"
= `r3`'s LSB bit 15. **That is a rotate in the wrong direction**: a LEFT rotate moves a source LSB bit
`i` to LSB `i+7`, i.e. a destination MSB bit `k` receives the source's MSB bit **`k+SH`, not `k-SH`** -
so destination MSB 23 takes source MSB 30 = LSB bit 1. The answer is the *plain* `(r3 & 3) << 7`,
which is what the SDK's `SET_REG_FIELD(..., 2, 7, gamma)` would write and what a reader would guess.

**What caught it was not `asm_diff`** (it reads 5 = 5 with one difference and that difference is
cosmetic - 47.3), **and not `cite_diff`** (5 cited / 0 uncited, because the statement is cited). It was
**the oracle**: `port/code/oracle_ref.c` renders the instruction MECHANICALLY, as the ISA states it -

    r0 = (r0 & ~0x00000180u) | (o_rotl32(gamma, 7u) & 0x00000180u);

- and the comparison read **17 differing lines** on the first run. **A hand fold of `rlwimi` is a
derivation with a DIRECTION in it, and the direction is exactly what a hand gets wrong**; the mechanical
rendering has no direction to get wrong, which is why the two readings exist. The test's `0x00004000`
row (and the case's pattern 4) is there so that this specific bug cannot come back unnoticed.

### 47.2 (SSSSS) A LINE IS NOT A CASE: the mutation harness counts CASES, the third reading counts LINES

`build/a13_mutations.py`'s first predictions were **42 / 34 / 34 / 24 / 68 / 42** and every measured
value was **exactly half**: `21 / 17 / 17 / 12 / 34 / 21`. The cause is a unit, not an arithmetic: the
harness compares the probe's 2 048 lines with the oracle's PAIRWISE, so `differing` is a count of
**cases** with a line in each file; `build/a13_third.py` walks BOTH output files and reports **68**
lines for the same **34** cases. Both numbers are right and neither is the other's double.
**A prediction is only as good as the unit it was summed in**, and this is (NNNNN)'s family a third
time - after "the multiplicity is not uniform" (AP-GM) comes "the count is per pair, not per file".

### 47.3 THE INSTRUMENTS, AND THE ONE DIFFERENCE `asm_diff` PRINTS

`asm_diff` reads **5 = 5 instructions, 20 bytes, DIFFERENCES 1**, and the one difference is the
*symbol*: the `src` block writes `lwz r4, __GXData` (the assembler resolves the `.sda21` symbol) and
the retail renderer prints the encoded displacement `lwz r4, 376(r2)`. `asm_diff`'s canonicaliser maps
NAMES to numbers for `bl` targets (AP-FY) but not for `.sda21` loads, so this one is the instrument
speaking rather than the transcription. **`cite_diff` reads 5 cited / 0 uncited** - every instruction
has its `@0x`.

**AND THE WHOLE BATCH IS INVISIBLE TO THE TREE-BASED TOOLS, AGAIN (make (OOOOO) of it)**:
`fn_80615400` is not in `build/link_undefined_platform.txt`, is not in `port_boot_order.py`'s 181, and
its five retail callers are all inside `asm` bodies that `port_split.py` removed - so **landing it moves
no link number (181), no boot-order number (165 / 15), and no data-layer number (641)**. The two
instruments that see it are the retail-text ones: `port_chain.py`'s closure moves **182 -> 181**, and
`port_body_price.py` prices it at **20 B, 5 instructions, 0 callees**. AP-GM found this split; this
batch is its second, cleaner instance: two of the three sub-40-byte leaves now landed are bodies the
link has never heard of.

### 47.4 THE PAYLOAD, THE LATTICE, AND THE SIX MUTATIONS

`pat= arg= seed= w= lo= hi=` - and the compared words are the whole body:

* **`w=`** the word at `__GXData+0x23C` after the call. Its bits 7..8 are the argument's bits 0..1 and
  every other bit is the seed, so a wrong source bit, a wrong destination bit and a clobbered word are
  three different values.
* **`lo=`/`hi=`** the words just below and above - the case's poison (`0xC0DE0002` / `0xC0DE0004`) -
  which must survive: the store is one word at +0x23C. **M5 (the store moved to +0x238) moves all 34
  cases**, which is what makes these two fields worth printing.
* **the case also plants the POINTER WORD** at the image's own 0x80888718, because the body's first
  instruction is `lwz r4, __GXData`; without it the `stw` would land in the image's `.bss` (or fault
  at 0). The pointer itself is NOT printed - the case wrote it (trap (VVV)).
* **the second axis is the SEED** (`0x00000000` or `0xA5A5A5A5`): with 0 the insert only SETS; with
  0xA5 both field bits are already set, so a body that ORs instead of inserting cannot clear them, and
  every other bit of the word is set so a clobbering body is visible. 16 of 16 `(pattern, seed)` cells
  are reached, and `build/a6_shape.py` checks the **structural invariant** `(w ^ seed) & ~0x180 == 0`
  on every line - the insert's SHAPE, which no re-derivation of the source bits is needed for.

`21 / 17 / 17 / 12 / 34 / 21`: **M1** the MSB-numbered fold (21 - this batch's own first bug); **M2**
`(arg >> 16) & 3` (17); **M3** `(arg & 3) << 9` (17 - right source bits, wrong destination); **M4** the
masked insert becomes an OR (12 - only the 0xA5 seed rows can see a missing clear); **M5** the store
moved to +0x238 (34 - every case); **M6** the store dropped (21 - only the rows where the insert
changes something). The predictions are sums over the pattern table with each pattern's own
multiplicity (patterns 0 and 1 occur five times, 2..7 four times, over 34 ordinals).

**The third reading** (`build/a13_third.py`) is 68 compared / 0 mismatched over both files and
**derives the mask from MB and ME** (`mask(23,24)` walked bit by bit, asserted `= 0x180`) rather than
taking `0x180` from anywhere, so a batch whose port and oracle folded the same wrong mask would still
be caught. Its own sensitivity line: **the MSB-numbered fold is wrong on 42 of 68 lines**.

### 47.5 WHAT MOVED, WHAT WAS REFUSED, WHAT WAS NOT PLACED, WHAT WAS INTRODUCED

**MOVED**: units 28 -> **29**; checks 690 -> **703** (10 in `test_gx_gamma`, 3 in the re-emitted
fixture table); `port_code_check` **2048 / differing 0 over 59 kinds**; `a6_shape` PASS with kind 58's
8 of 8 patterns and 16 of 16 cells; proto **63 = 63 + 0** with **5 inert** `(void)` declarations for
this symbol; `port_chain`'s closure **182 -> 181**. **UNMOVED, AND SAID SO**: the link (181 distinct /
CALLED 180), the boot-order census (165 / 15), the data layer **641 = 396+242+3** (the one symbol this
body reads, `__GXData`, has been placed since AP-EX and is now only *named* by the code layer),
`port_body_price`'s counts for the ROOT's 25 direct targets (12 native / 13 NEITHER - this body is a
`d2`, so only the closure moves), `port_build --be` (989/989, 9 excluded), `port_host_names`, the
native link's 180 stubs, exit 0, and `--entry`'s halt at `__init_cpp_exceptions`.

**REFUSED**: naming the body `GXSetDispCopyGamma` (the map has no name for it and the neighbours only
make it LIKELY - the layer keeps `fn_80615400`); a case that seeds the REAL `__GXData` block (the case
owns a scratch object, and the test restores the image's pointer word - trap (RRRR)); a separate kind
for "clear the field" (one kind, one lattice); and re-deriving `w=` in the a6 census (that is the third
reading's job - the census checks the insert's SHAPE only).

**PLACED**: nothing new. `__GXData` was already placed by the 990-tree data layer; this batch adds it
to the code layer's two defsym lists so the probe and the tracked test can NAME it, which is the
AP-GE/AP-GI pattern for a symbol the code layer starts reading.

**NOT PLACED**: nothing this body reads. **The 11 data words `atn_Model_updateAnimation` itself reads
are still unplaced**, and that body is still not written.

**INTRODUCED**: `port/code/gx_framebuf.c`, **kind 58** (59 kinds), `build/a13_third.py`,
`build/a13_mutations.py`, the 59-kind update to the a6 census (with the `w ^ seed` invariant and the
`arg=` label), `test_gx_gamma` (10 checks), the re-emitted fixture table, the header prototype and
`__GXData` extern, the two defsym additions, and **three traps (RRRRR)/(SSSSS)** plus the second
instance of (OOOOO) written down as its own finding.

**No runner byte moved** - nothing under `recomp/` or `port/native/` was edited - so **no gate is
owed**: binary still `A305A6E7...`, manifests still `21DD1C9A...`, `0 of 2 259` rows, reconcile 2 887,
control not run (the unused tag is `base_next74`).

## 48. AP-GO (BATCH 39): A 24-BYTE SETTER WITH A GLOBAL DEFAULT - and the STORE-BEFORE-TEST ordering that no ordinary object can see

`fn_800BDB40`, retail **0x800BDB40**, `size:0x18` = **24 B**, **6 instructions**,
`src/game_model.c:217`, now `port/code/game_model.c`: no frame, no callee, no indirect dispatch, one
data address. The third of the sub-40-byte leaves on `atn_Model_updateAnimation`'s chain.

```
0x800BDB40  cmpwi r4, 0                  ; is the value zero?   (on the REGISTER)
0x800BDB44  stw   r4, 0x2FC(r3)          ; THE FIELD IS WRITTEN FIRST
0x800BDB48  bnelr                        ; value != 0 -> done
0x800BDB4C  lwz   r0, lbl_8087EFB8       ; the DEFAULT, out of a `.sda21` global
0x800BDB50  stw   r0, 0x2FC(r3)          ; ... into the same field
0x800BDB54  blr
```

```
python tools/port_platform.py     -> 5/5 + 30/30 units (game_model.c is a NEW unit)
                                     91 + 49 + 715 passed (was 703: +9 test_model_value_setter, +3 fixtures)
                                     link 181 distinct, CALLED 180 = A176 + B1 + C2 + D1  (UNMOVED)
python tools/port_code_check.py   -> 2048 ; differing: 0      (60 kinds, was 59)
python build/a6_shape.py          -> SHAPE CENSUS: PASS, kind 59 16 of 16 (v,g,al) cells
python build/asm_diff.py          -> 6 = 6 instructions, 24 bytes, DIFFERENCES 2 (bnelr / sda21)
python tools/cite_diff.py         -> 6 cited / 0 uncited
python build/a14_third.py         -> THIRD READING (kind 59): 68 compared, 0 mismatched ;
                                     sensitivity: "fetch the default first" is wrong on 8 of 68
python build/a14_mutations.py     -> 4 / 5 / 18 / 5 / 34 / 34 differing (six, see 48.2)
python tools/port_code_proto.py   -> 64 = 64 + 0 ; fn_800BDB40: 4 INERT (void) declarations
                                     ; call sites 29 = 18 + 11 (UNCHANGED)
python tools/port_defsym.py       -> 641 = 396 + 242 + 3      (UNCHANGED)
python tools/port_build.py --be   -> 989/989, 9 excluded       (UNCHANGED)
python tools/port_host_names.py   -> CHECK: PASS
python tools/port_native_link.py --run   -> LINKED, 180 stubs, exit 0
python tools/port_boot_order.py   -> READY 165 / BLOCKED 15    (UNCHANGED - (OOOOO) a third time)
```

**THE ORDERING IS THE BATCH.** `cmpwi` reads the REGISTER, so `store; if (v != 0) return; load; store`
and `field = v ? v : global` write the same word on every object the game passes. They differ on
exactly one input class: **an object whose field ALIASES the global** (`self = 0x8087EFB8 - 0x2FC`).
There the first store ZEROES the word the default then reads, so the retail answers 0 while a
"fetch the default first" body answers the planted value. **The case carries that aliasing as a third
axis**, which is what turns an ordering that no ordinary object can see into a compared word - and
mutation M1 measures exactly the four rows where it shows.

### 48.1 (TTTTT) A MUTATION THAT DOES NOT MOVE THE STATEMENT IT NAMES READS 0 - and `0` IS NOT EVIDENCE THE CASE IS BLIND

`build/a14_mutations.py`'s M1 first moved the `lwz` above the `bnelr` instead of above the `stw`: a
no-op, because the load has no side effect and the store still ran first. It read **differing 0**
against a derived prediction of **4**. A 0-differing mutation has two possible causes - the case cannot
see it, or the patch changed nothing that matters - **and only the derived prediction can tell them
apart**. With the `lwz` moved above the `stw` the measurement is **4**, as the lattice says. **The
mutation harness's own failure mode is silence; a prediction is what gives the silence a meaning.**

### 48.2 (UUUUU) A CENSUS INVARIANT BETWEEN TWO COMPARED FIELDS MUST ACCOUNT FOR THE PATHS WHERE THEY LEGITIMATELY COINCIDE

`build/a6_shape.py`'s first invariant for kind 59 was "`w=` and `gr=` agree IFF the aliasing axis is
set" - and it failed on **5 rows**. The reason is the body: on an ordinary row with `v = 0` the field
is written FROM the global, so the two words coincide for a reason that has nothing to do with
aliasing. The corrected invariant is `(w == gr) == (al == 1 or v == 0)`, which is derived from the
lattice rather than from the aliasing story. **An invariant is a claim about the case set, and it
needs the same derivation the expectations do** - the same lesson as (LLL)/(NNNNN) at one remove: the
census's formula for the expected cells ALSO had to use the case's `v` VALUES rather than its `v`
INDEX, and that cost a run.

### 48.3 THE PAYLOAD, THE LATTICE, AND THE SIX MUTATIONS

`v= g= al= w= nb= gr=`:
* **`w=`** the field after the call, read through the ALIASED pointer on half the rows;
* **`gr=`** the DEFAULT GLOBAL after the call - the field on the aliased rows, so `gr=` is where the
  store-before-test ordering shows;
* **`nb=`** the poisoned neighbour at `+0x300` - the store is 4 bytes and must not reach it;
* the three axes are the argument (0, 1, 0xFFFFFFFF, 0x7FFFFFFF), the planted global (0x11111111 /
  0x22222222) and the aliasing (0 / 1): 16 cells, all reached, and the two extras land on
  `(v=0,g=0,al=0)` and `(v=1,g=0,al=0)`.

`4 / 5 / 18 / 5 / 34 / 34`: **M1** the default fetched before the store (4 - only the aliased
`v = 0` rows); **M2** the default becomes a literal 0 (5 - only the ordinary `v = 0` rows); **M3** the
`bnelr` guard inverted (18 - every ordinary row flips, every aliased row answers the same either way);
**M4** the default reads the object's own field (5 - it is already 0 by then); **M5** both stores move
to +0x300 (34 - every case, which is what `nb=` is for); **M6** both stores dropped (34, for the
opposite reason).

**The third reading** (`build/a14_third.py`) is 68 compared / 0 mismatched, sees all 16 cells, and
carries its own sensitivity line: the "fetch the default first" reading is wrong on **8 of 68** lines
(4 cases per file) - the same reading M1 is.

### 48.4 WHAT MOVED, WHAT WAS REFUSED, WHAT WAS NOT PLACED, WHAT WAS INTRODUCED

**MOVED**: units 29 -> **30**; checks 703 -> **715**; `port_code_check` **2048 / differing 0 over 60
kinds**; `a6_shape` PASS with kind 59's 16 of 16 cells; proto **64 = 64 + 0** with **4 inert**
`(void)` declarations; `port_chain`'s closure **181 -> 180**. **UNMOVED**: the link (181 / CALLED
180), the boot-order census (165 / 15), the data layer **641 = 396+242+3**, `port_build --be`
(989/989), host names, the native link's 180 stubs, `--entry`'s halt. **This is (OOOOO) a third time**:
of the four cheap leaves the chain has named, the two that have landed are bodies the tree-based tools
cannot see.

**REFUSED**: a case that plants the real `__GXData`/`lbl_8087EFB8` content and leaves it (both tests
save and restore, trap (RRRR)); a separate kind for the `v = 0` path; and calling the body a
"constructor" - it is a setter with a default, and the map has no name for it.

**PLACED**: nothing new. `lbl_8087EFB8` has been in the data layer since AP-GG's list; this batch adds
it to the code layer's two defsym lists (and to the header) because the port now NAMES it - the same
pattern as AP-GN's `__GXData`.

**NOT PLACED**: the 11 data words `atn_Model_updateAnimation` itself reads, unchanged.

**INTRODUCED**: `port/code/game_model.c`, **kind 59** (60 kinds), `build/a14_third.py`,
`build/a14_mutations.py`, the 60-kind update to the a6 census (with the `(w == gr) == (al or v == 0)`
invariant), `test_model_value_setter` (9 checks), the re-emitted fixture table, the header prototype
and `lbl_8087EFB8` extern, the two defsym additions, and **two traps (TTTTT)/(UUUUU)**.

**No runner byte moved**, so **no gate is owed**; binary `A305A6E7...`, manifests `21DD1C9A...`,
`0 of 2 259` rows, reconcile 2 887, control not run (the unused tag is `base_next74`).

## 49. AP-GP (BATCH 40): THE PENDING-BIT QUEUE, FROM THE OTHER SIDE - a 32-byte change-detecting enqueue, and the CONSUMER that says what its bit means

`fn_80607120`, retail **0x80607120**, `size:0x20` = **32 B**, **8 instructions**, `src/vi.c:3126`, now
`port/code/vi.c`. No frame, no callee, no indirect dispatch, TWO `.sda21` data addresses. It is the
LAST leaf under 40 B on `atn_Model_updateAnimation`'s chain, and the first code-layer slice since AP-GM
to move the data census (**641 -> 642**).

```
0x80607120  lwz   r0, -22556(r13)   ; lbl_8087FEA4   the LATCH
0x80607124  cmpw  r0, r3            ; SIGNED - but the only bit consumed is EQ
0x80607128  bclr  12, 2             ; beqlr: unchanged -> NOTHING HAPPENS, not even the load below
0x8060712C  lwz   r0, -22568(r13)   ; lbl_8087FE98   the PENDING-BIT word
0x80607130  stw   r3, -22556(r13)   ; latch := the new value
0x80607134  ori   r0, r0, 0x0010    ; pending |= 0x10      <-- AN OR, NOT A STORE
0x80607138  stw   r0, -22568(r13)
0x8060713C  blr
```

```
python tools/port_platform.py     -> 5/5 + 31/31 units (vi.c is a NEW unit)
                                     91 + 49 + 728 passed (was 715: +13 test_vi_pending_bits)
                                     link 181 distinct, CALLED 180 = A176 + B1 + C2 + D1  (UNMOVED)
python tools/port_code_check.py   -> 2048 ; differing: 0      (61 kinds, was 60)
python build/a6_shape.py          -> SHAPE CENSUS: PASS, kind 60 32 of 32 (v,hit,fs) cells
                                     OR-vs-STORE discriminating rows 13 of 33 ; guard-dropped 12 of 33
python build/asm_diff.py          -> 8 = 8 instructions, 32 bytes, DIFFERENCES 5 (ALL the instrument's)
python tools/cite_diff.py         -> 8 cited / 0 uncited
python build/a15_third.py         -> THIRD READING (kind 60): 66 compared, 0 mismatched ;
                                     sensitivity: store-instead-of-OR 16 of 66, no-guard 24, |=v 20
python build/a15_mutations.py     -> 8 / 17 / 10 / 12 / 17 / 17 differing, every one AGREEing with a
                                     DERIVED prediction ; control after restore 0
python tools/port_code_proto.py   -> 65 = 65 + 0 ; fn_80607120: 2 INERT (void) declarations,
                                     RETURN-TYPE 0 ; call sites 29 = 18 + 11 (UNCHANGED)
python tools/port_defsym.py       -> 642 = 397 + 242 + 3      (was 641 = 396 + 242 + 3)
python tools/port_body_price.py   -> fn_80607120: 0 NOT placed (was 1) ;
                                     atn_Model_updateAnimation: 11 NOT placed (UNCHANGED)
python tools/port_chain.py        -> closure 180 -> 179 bodies ; 75 068 -> 75 036 PPC bytes (-32)
python tools/port_build.py --be   -> 989/989, 9 excluded       (UNCHANGED)
python tools/port_host_names.py   -> CHECK: PASS
python tools/port_native_link.py --run   -> LINKED, 180 stubs, exit 0
python tools/port_boot_order.py   -> READY 165 / BLOCKED 15    (UNCHANGED - (OOOOO) a fourth time)
python tools/port_code_price.py   -> 181 = 180 + 1 (WinMain)   (UNCHANGED)
```

### 49.1 (VVVVV) THE ROWS AN INVARIANT MUST EXCUSE ARE THE ROWS A MUTATION CANNOT SEE - ONE PREDICATE, WRITTEN ONCE

AP-GO's (UUUUU) said an invariant between two compared fields must allow the paths where they
legitimately coincide. **This batch found the sharper form: the coincidence is not an embarrassment to
be excused, it IS the mutation-blindness set, and the two should be the same expression.**

The pending word moves IFF the body took the unequal path - **except where the seed already has 0x10
set**, because there `fs | 0x10 == fs`. So the invariant cannot be `(f == fs) == (hit == 1)`; it is

```
(f == fs) == (hit == 1 or (fs & 0x10) != 0)
```

and the *same* predicate decides where mutation M1 ("store 0x10 instead of OR-ing it") is invisible: on
the `hit = 1` rows the body never touches the word at all, and on the `fs = 0x00000010` rows the OR is
idempotent. M1's derived prediction is **8** and it measures **8**; the complement of the exoneration
set among the 17 `hit = 0` rows is 13, and `build/a6_shape.py` now PRINTS both numbers
(**OR-vs-STORE discriminating rows: 13 of 33 ; guard-dropped discriminating rows: 12 of 33**).

**So the census reports the mutation harness's expected counts.** That is the point: a 13 in one tool
and an 8 in the other are not independent facts to be reconciled later, they are one derivation of one
lattice stated twice - and the two tools agreeing is a check on the derivation, not on the case.

### 49.2 (WWWWW) A FLAG WORD IS A QUEUE UNTIL A CONSUMER PROVES OTHERWISE - take the case's seeds from the field's OTHER WRITERS

The first seed set for `lbl_8087FE98` was `{0x00000000, 0x00000010}`: "nothing queued" and "this very
request already queued". Those two can distinguish an OR from a STORE on **no row at all** - both are
idempotent under either reading. They were chosen from the bit pattern of the mask, which is the wrong
source.

The right source is the field's other writers, and reading them is what turned "a second global" into a
mechanism:

| site | writes | drained by |
|---|---|---|
| `fn_80607230` (`vi.c:3211`) | `lbl_8087FE98 |= 0x80` | `__VISetRGBModeImm` |
| `fn_80607290` (`vi.c:3367`) | `ori r0,r0,0x02` | `fn_80606130` |
| `fn_80607290` (`vi.c:3407`) | `ori r0,r0,0x04` | `fn_806061A0` |
| `fn_80607290` (`vi.c:3497`) | `ori r0,r0,0x40` | `fn_806071A0` |
| **`fn_80607120` (this batch)** | **`ori r0,r0,0x10`** | **`fn_80607100`** |

and the consumer is `VIConfigure` (`src/vi3in1.c:414..475`), a drain loop:

```
lbl_VIConfigure_454:
    lwz   r0, lbl_8087FE98
    cntlzw r0, r0            ; 31 - clz = the index of the HIGHEST set bit
    subfic r0, r0, 0x1f
    slw   r26, r29, r0       ; r26 = 1 << that index = THE HIGHEST SET BIT ITSELF
    cmpwi r26, 0x10 ; beq -> bl fn_80607100
    ... 0x80/0x40/0x20/0x08/0x04/0x02/0x01 -> eight more arms ...
lbl_VIConfigure_500:
    lwz   r0, lbl_8087FE98
    andc  r0, r0, r26        ; clear THAT bit
    stw   r0, lbl_8087FE98
    b     lbl_VIConfigure_50c ; while (flags != 0)
```

**The 0x10 arm calls `fn_80607100`, and `fn_80607100` is the body that READS `lbl_8087FEA4`** (`vi.c:
3118`: `lwz r0, lbl_8087FEA4` / `mulli r0, r0, 0x22` / `add r3, r3, r0` / `b fn_80606F90`). So the two
words this batch writes are **a message pair**: the bit says "the mode changed", the latched word says
"to this", and the dispatcher reads the payload when it drains the bit. That is why `ori` and not `stw`
- a store of 0x10 would discard every request another function queued, and it is why the case's
realistic seed is **`0x00000086` = `0x80 | 0x04 | 0x02`**, three siblings queued, which must come out
`0x00000096`. A random-looking `0xA5A5A5A5` exercises the OR and proves nothing about the game; a seed
taken from a sibling proves both.

**The rule:** before choosing a case's seeds for a WORD, find the word's other writers. The seeds are a
claim about the game, and the game's own code is the only source that can support it.

### 49.3 THE PAYLOAD, THE LATTICE, AND THE SIX MUTATIONS

`v= hit= fs= ls= f= l= m0= m1= nb=`, plus the return word (field 2, which is `r3` = the mode on BOTH
paths, so it is a compared field for free).

* **`l=`** the latch after the call. **It is `v` on EVERY row** - taken path because the body stored it,
  equal path because it already held it. So the latch field can witness a DROPPED STORE and nothing
  else: it is structurally blind to the guard. `ls=` (the seed) is printed beside it so the blind half
  is a printed input and not an assumption.
* **`f=`** the pending word after the call - the guard's witness AND the OR's.
* **`m0=`/`m1=`/`nb=`** the three words at `0x8087FE9C`, `0x8087FEA0`, `0x8087FEA8`: the two
  destinations are 12 bytes apart, so those three are simultaneously the store-extent proof and the
  proof that each store lands at the address the retail names.
* the three axes: the mode `{0x00000000, 0x00000010, 0x7FFFFFFF, 0xFFFFFFFF}` - **`0x00000010` is the
  OR mask itself as a mode value**, which is what makes `pending |= v` agree with the retail on those
  rows and nowhere else; `hit` (whether the seed already equalled the mode); and the pending seed
  `{0x00000000, 0x00000010, 0x00000086, 0xFFFFFFEF}` (see 49.2). **32 cells over 33 ordinals**
  (`2 048 / 61`), every cell reached, `(v=0, hit=0, fs=0)` twice.

**Six mutations, 8 / 17 / 10 / 12 / 17 / 17** - and every prediction is COMPUTED, not asserted:
`build/a15_mutations.py` re-derives `v`, `fs`, the three poisons and `TLS_CASE_KINDS` from
`code_cases.h`, simulates the retail and each mutated statement over the 33 ordinals, and predicts the
number of ordinals on which any compared field moves. **M1** the OR becomes a store = **8** (the rows
whose seed has a bit outside 0x10); **M2** `ori` -> `oris` (bit 20) = **17**; **M3** `pending |= v` =
**10**; **M4** the guard dropped = **12**; **M5** the latch store dropped = **17**; **M6** the flag
store one word high = **17**, where `m0=` moves and `f=` does not.

**THE THIRD READING** (`build/a15_third.py`) is **66 compared / 0 mismatched, 32 of 32 cells**, and it
is the most independent one this layer has: it runs `tools/port_retail.py` itself and parses the eight
instructions out of the image, so the two `.sda21` displacements, the `ori` mask and the branch's BO/BI
`(12, 2)` are READ rather than restated; it re-derives `_SDA_BASE_` from `orig/main.dol` (the first
file-backed section inside the `.bss` range + `0x8000` - the rule `tools/port_body_price.py` hardcodes
as `0x808856C0`) and resolves both displacements through `build/symbols.map`, printing
`-22556(r13) -> 0x8087FEA4 (lbl_8087FEA4)` and `-22568(r13) -> 0x8087FE98 (lbl_8087FE98), 12 bytes
apart`; and it re-derives the lattice from `code_cases.h`. **WHAT IT DELIBERATELY CANNOT THIRD-READ is
the three poison words** - `0xFACE0000|k` is the case's own invention and has no image source - so they
are checked STRUCTURALLY (three distinct non-zero words, the same on every line, disjoint from every
input and answer) and the docstring says so instead of pretending otherwise.

Its three sensitivity lines are **16 / 24 / 20 of 66**, i.e. 8 / 12 / 10 cases - **exactly M1, M4 and
M3**. Two instruments that share no code agree to the case, which is what a sensitivity line is for.

**The one instruction difference with no observable in it:** `cmpw` is cr0's SIGNED compare and
`cmplw` is the unsigned one, and this body consumes only BI 2 (EQ) - which is sign-agnostic. The oracle
builds L, G and E as three separate bits and branches on E alone rather than writing `a == b`, so the
irrelevance is VISIBLE; and the mutation suite REFUSES to ask the case to see a `cmpw`/`cmplw` swap,
because a mutation that reads 0 for a reason like this one is not a blind case (AP-GO's (TTTTT), the
other way round).

### 49.4 WHAT MOVED, WHAT WAS REFUSED, WHAT WAS NOT PLACED, WHAT WAS INTRODUCED

**MOVED**: units 30 -> **31**; checks 715 -> **728**; `port_code_check` **2048 / differing 0 over 61
kinds**; `a6_shape` PASS with kind 60's **32 of 32** cells and its two discriminating-power lines;
proto **65 = 65 + 0** (was 64) with **2 inert** `(void)` declarations for this symbol and
**RETURN-TYPE 0** - the tree says `void`, the header says `u32`, and because both tree declarations are
inert the difference lands in the inert bucket rather than in a compatibility failure; the data layer
**641 = 396+242+3 -> 642 = 397+242+3**; `port_body_price` on this body **1 -> 0 unplaced**; the closure
**180 -> 179** bodies and **75 068 -> 75 036** PPC bytes.

**THE LINK MOVED AND MOVED BACK, AND THE MIDDLE READING IS THE INTERESTING ONE.** The first link after
`port/code/vi.c` landed read **182 distinct, NEWLY undefined 18**, naming `lbl_8087FEA4` - the batch's
own symbol, introduced by the batch's own reader. After `port_defsym.py` placed it the link reads
**181 / CALLED 180 / NEWLY 17**, i.e. **UNMOVED from the handover**. That is the `NEWLY undefined`
mechanism doing its job on a symbol that was in neither link list, and it is why the census and the link
disagree for exactly one run.

**UNMOVED AND SAID SO**: the boot-order census (**READY 165 / BLOCKED 15** - (OOOOO) a FOURTH time; the
`fn_80607120` on the chain is a d1 reached through `fn_8007192C`, not one of the root's 25 direct `bl`
targets), the root's **11 NOT placed** data words (unchanged - this batch's one placement is not among
them), `port_build --be` (989/989), host names, the native link's 180 stubs, `--entry`'s halt, and
`port_code_price`'s 181 = 180 + 1.

**REFUSED**: a name for the body. `config/symbols.txt` and `build/symbols.map` both call it
`fn_80607120` (size 0x20), and while §49.2 makes the mechanism plain, "the mechanism is plain" is not a
name - the pair `fn_80607120`/`fn_80607100` is a setter and its dispatcher, and the layer keeps the
addresses. Also refused: a `cmpw`/`cmplw` mutation (no observable, above); a case that plants the real
image words and leaves them (the test saves and restores all FIVE words it touches, trap (RRRR)); and a
kind of its own for "the pending word is a queue" (that is a fact about the field, not about a body).

**PLACED**: **`lbl_8087FEA4`** - the batch's only data move, and the first code-layer placement since
AP-GM. It is in neither link's undefined list (its only two readers are removed `asm` blocks), so
`port/defsym_extra.txt` is the only authority that can hold it; the batch adds it there, to the code
test's and the probe's defsym lists, and to the header. `lbl_8087FE98` had been in the layer since
AP-EX and is only NAMED now.

**NOT PLACED**: the 11 data words `atn_Model_updateAnimation` itself reads - that body is still not
written, and it remains 69 `bl` sites to 25 targets (12 native / 0 gap / 13 NEITHER), 9 indirect sites,
11 unplaced words.

**INTRODUCED**: `port/code/vi.c`, **kind 60** (61 kinds), `build/a15_third.py`,
`build/a15_mutations.py`, the 61-kind update to the a6 census (with the
`(f == fs) == (hit or (fs & 0x10))` invariant and the two discriminating-power lines),
`test_vi_pending_bits` (13 checks), the re-emitted fixture table, the header prototype (returning `u32`)
and the two externs, the three defsym additions, and **two traps (VVVVV)/(WWWWW)**.

**No runner byte moved** - nothing under `recomp/` or `port/native/` was touched and no `src/` file was
edited - so **no gate is owed**: binary `A305A6E7...`, manifests `21DD1C9A...`, `0 of 2 259` rows,
reconcile 2 887, and the control was not run (the unused tag is `base_next74`).

## 50. AP-GQ (BATCH 41): A TWENTY-BYTE GETTER, THE PAIR IT IS HALF OF, and an instruction that is PROVABLY DEAD

`fn_806163C0`, retail **0x806163C0**, `size:0x14` = **20 B**, **5 instructions**, `src/GXTexture.c:74`,
now `port/code/gx_texture.c`. No frame, no callee, no branch, **no data reference at all** — the
cheapest body left on `atn_Model_updateAnimation`'s chain, and the first code-layer slice since AP-GL's
`LCDisable` with zero data words.

```
0x806163C0  lwz    r0, 8(r3)          ; the object's word at +8
0x806163C4  rlwinm r3, r0, 0, 22, 31  ; keep MSB bits 22..31 = the LOW TEN bits
0x806163C8  addi   r0, r3, 1          ; +1
0x806163CC  rlwinm r3, r0, 0, 16, 31  ; keep MSB bits 16..31 = the LOW SIXTEEN bits
0x806163D0  blr
```

```
python tools/port_platform.py     -> 5/5 + 32/32 units (gx_texture.c is a NEW unit)
                                     91 + 49 + 740 passed (was 728: +12 test_texture_extent)
                                     link 181 distinct, CALLED 180 = A176 + B1 + C2 + D1  (UNMOVED)
python tools/port_code_check.py   -> 2048 ; differing: 0      (62 kinds, was 61)
python build/a6_shape.py          -> SHAPE CENSUS: PASS, kind 61 12 of 12 (f,sel) cells ;
                                     answer census {1:14, 2:3, 0x3FF:3, 0x400:13} ;
                                     carry rows (ten-bit field ALL ONES) 13 of 33
python build/asm_diff.py          -> 5 = 5 instructions, 20 bytes, DIFFERENCES 0  (a first)
python tools/cite_diff.py         -> 5 cited / 0 uncited
python build/a16_third.py         -> THIRD READING (kind 61): 66 compared, 0 mismatched ;
                                     12 of 12 cells ; reads BOTH bodies' text and PROVES the partition
                                     (source bits 0..9 | 10..19) and the DEAD clamp (1 024 values) ;
                                     sensitivity: MSB flip 48 of 66, ten-bit clamp 26, sister 38,
                                     other object 66, +1 dropped 66
python build/a16_mutations.py     -> 24 / 33 / 13 / 0 / 19 / 33 differing, every one AGREEing with a
                                     DERIVED prediction ; control after restore 0
python tools/port_code_proto.py   -> 66 = 66 + 0 ; fn_806163C0: 10 INERT (void) declarations,
                                     RETURN-TYPE 0 ; call sites 29 = 18 + 11 (UNCHANGED)
python tools/port_defsym.py       -> 642 = 397 + 242 + 3      (UNCHANGED - no data move)
python tools/port_body_price.py   -> 0 data references, 0 unplaced, 0 callees
python tools/port_chain.py        -> closure 179 -> 178 bodies ; 75 036 -> 75 016 PPC bytes (-20)
python tools/port_build.py --be   -> 989/989, 9 excluded       (UNCHANGED)
python tools/port_host_names.py   -> CHECK: PASS
python tools/port_native_link.py --run   -> LINKED, 180 stubs, exit 0
python tools/port_boot_order.py   -> READY 165 / BLOCKED 15    (UNCHANGED - (OOOOO) a FIFTH time)
python tools/port_code_price.py   -> 181 = 180 + 1 (WinMain)   (UNCHANGED)
```

### 50.1 THE PAIR IS THE IDENTITY, AND NEITHER BODY CAN SHOW IT ALONE

`fn_806163E0` (retail **0x806163E0**, **20 B**, `src/GXTexture.c:84` - 28 B was a DUMP-EXTENT read, corrected in AP-GR §51.1) is five instructions that differ in
exactly one: `rlwinm r3, r0, 22, 22, 31` where this body has `0, 22, 31`. So

```
fn_806163C0(obj) = ((w >>  0) & 0x3FF) + 1        w = *(u32 *)(obj + 8)
fn_806163E0(obj) = ((w >> 10) & 0x3FF) + 1
```

**two TEN-BIT fields packed into ONE word, each returned as field + 1, each clamped to sixteen bits.**
`build/a16_third.py` reads BOTH retail streams, builds both masks from MB/ME bit by bit, **maps each
destination bit back through the rotate** (`ROL(x,SH)`'s bit `i` is `x`'s bit `i - SH`, a MINUS sign
that the first version had as a plus and which made the pair look overlapping), and prints

```
source bits - C0 reads [0..9] ; E0 reads [10..19]
the pair is a PARTITION - both read ten bits (destination mask 0x3FF each) but from DISJOINT source
bits, 0..9 and 10..19, and the two rotl amounts (0 and 22) are what separates them
```

**The two DESTINATION masks are the SAME** — a first version of that check demanded
`mask & mask == 0` for two equal masks, which is unsatisfiable, and would have failed a correct
reading. The partition is a statement about SOURCE bits and only about source bits. That is also why
the sister is worth reading without being landed: it is the only witness to what the word at `+8`
*means*, and an independent oracle for the mask derivation (its `extrwi r3,r0,10,12` and this body's
`clrlwi r3,r0,22` are the same field width arrived at from opposite ends).

### 50.2 (XXXXX) A MUTATION THAT READS 0 BECAUSE THE STATEMENT IS **DEAD** IS NOT A BLIND CASE — AND THE DISTINCTION IS A RANGE PROOF

AP-GO's (TTTTT) named one cause of a zero: the patch changed nothing that matters. **This batch has the
other cause, and it is a different fact about the same zero: the statement cannot change the answer on
any input, ever.**

`x & 0x3FF` is in `[0, 0x3FF]`, so `+1` is in `[1, 0x400]` and `& 0xFFFF` cannot clear a set bit.
M4 **deletes** the final `rlwinm` and reads **differing 0** — and 0 is CORRECT. The proof is
EXHAUSTIVE, not sampled, and it is stated three times from three directions:

* `code_test.c`'s `test_texture_extent` walks all **1 024** reachable field values and asserts the
  answer is `field + 1`, that the maximum is `0x400`, and that no answer reaches bit 16;
* `build/a16_third.py`'s `range_proof` walks the same range from the parsed instruction;
* `build/a16_mutations.py` asserts it before it predicts, and prints `PREDICTED 0 of 33 ordinal(s)`
  with the note *the statement is DEAD, not invisible*.

**And the same instruction at a different width is decisive.** As `& 0x3FF` it turns `0x3FF + 1` into
0, and M3 measures **13 of 33** — which is exactly the number of rows whose ten-bit field is all ones,
the number the census PRINTS (`carry rows 13 of 33`) and the number the third reading's ten-bit-clamp
sensitivity reads (`26 of 66` lines, i.e. 13 cases). **So one instruction is dead at 16 and
load-bearing at 10, and the case carries the one row that makes the difference visible.**

### 50.3 (YYYYY) THE INSTRUMENT EXPANDS A MNEMONIC BY ITS DEFINITION; A PERSON READS IT BY ITS NAME

The decomp writes `clrlwi r3, r0, 22`. That is `rlwinm r3, r0, 0, 22, 31` — **the immediate is the
number of bits CLEARED from the MSB end, so `22` KEEPS ten.** A reader who takes `22` as "keep the
leftmost 22 bits" gets `0xFFFFFC00`, the exact complement, and M1 measures **24 of 33** for it.

**`asm_diff` reads `DIFFERENCES: 0` on this body** — a zero it shares with `__init_user` (AP-GE, §38) and AP-FY's 259-instruction root, but here it comes from the instrument EXPANDING a mnemonic by its definition — and
that is not luck: it expands `clrlwi rA,rS,n` to `rlwinm rA,rS,0,n,31` before comparing, i.e. it
applies precisely the ISA rule the trap is about. **The tool is immune because it expands by the
definition; the trap lives in the name.** (`cite_diff` reads 5 cited / 0 uncited.)

### 50.4 A GETTER'S COMPARED WORD IS THE RETURN — so the case's own LABELS are part of the instrument, and `differing: 0` cannot check them

The body writes no memory, so the payload is `f= g= sel=` and **the answer is the return word** (field
2). Two consequences, one of which cost a run:

* **the second axis had to be made OBSERVABLE.** `sel` picks which of two objects is passed, and the
  other object's word is `f ^ 0x3FF` — the tested field's BITWISE COMPLEMENT — so the two objects give
  different answers on every row. A body that ignored its argument (a hardcoded address, a `.sda21`
  global) cannot pass a single cell; the third reading's "other object" sensitivity reads 66 of 66.
* **THE FIRST VERSION PLANTED THE TWO WORDS BY OBJECT RATHER THAN BY `sel`**, so on the `sel = 1` rows
  `f=` named the word of the object that was *not* passed. **The comparison read `differing: 0` both
  before and after the fix** — the port and the oracle agreed, because they were handed the same
  pointer — and what caught it was `build/a6_shape.py`'s **answer census**, recomputing
  `((f & 0x3FF) + 1) & 0xFFFF` from the PRINTED word: **15 of 33 rows** disagreed with their own label.
  A case can be perfectly consistent and still be mislabelled, and only arithmetic over its own printed
  fields can say so. That is (UUU) one level down: `differing: 0` is a statement about the PAIR.

### 50.5 WHAT MOVED, WHAT WAS REFUSED, WHAT WAS NOT PLACED, WHAT WAS INTRODUCED

**MOVED**: units 31 -> **32**; checks 728 -> **740**; `port_code_check` **2048 / differing 0 over 62
kinds**; `a6_shape` PASS with kind 61's **12 of 12** cells and its two census lines; proto **66 = 66 +
0** with **10 inert** `(void)` declarations and **RETURN-TYPE 0**; the closure **179 -> 178** bodies and
**75 036 -> 75 016** PPC bytes. **`asm_diff` reads 0 differences for the first time.**

**UNMOVED AND SAID SO**: the link (**181 distinct / CALLED 180 / RESOLVED 65 / NEWLY undefined 17**),
the data layer (**642 = 397+242+3** — this body reads no static data at all, so unlike every batch since
AP-GM there is nothing to place), the boot-order census (**READY 165 / BLOCKED 15** — (OOOOO) a FIFTH
time: all eighteen call sites are inside `asm` blocks and no compiled C anywhere calls this body, so it
is in none of the tree-based lists), `port_build --be` (989/989), host names, the native link's 180
stubs, `--entry`'s halt, and `port_code_price`'s 181 = 180 + 1.

**REFUSED**: a name for either body (the map says `fn_806163C0` size 0x14 and `fn_806163E0` size 0x1C;
the ten-bit-extent-plus-one packing and the eighteen paired call sites make "2 x texobj extent
accessors" the LIKELY identity, and "likely" is not evidence — AP-GN's rule); **a kind for the sister** (it would
double the case for a mask the third reading already derives, and the pair relationship is a fact about
the two texts, not about a lattice); **a poison axis** (a getter stores nothing, so a "survives" field
would be an axis nothing depends on — worse than no axis); and **a mutation for `clrlwi` itself** (the
mnemonic is the reader's problem; the instruction the port emits is the same one).

**PLACED**: nothing. **NOT PLACED**: the 11 data words `atn_Model_updateAnimation` itself reads — that
body is still not written, and it remains 69 `bl` sites to 25 targets (12 native / 0 gap / 13 NEITHER),
9 indirect sites, 11 unplaced words.

**INTRODUCED**: `port/code/gx_texture.c`, **kind 61** (62 kinds), `build/a16_third.py`,
`build/a16_mutations.py`, the 62-kind update to the a6 census (the answer census, the `g == f ^ 0x3FF`
invariant, the no-zero invariant and the carry-row count), `test_texture_extent` (12 checks, including
the 1 024-value range proof), the re-emitted fixture table, the header prototype, and **two traps
(XXXXX)/(YYYYY)**.

**No runner byte moved** — nothing under `recomp/` or `port/native/` was touched and no `src/` file was
edited — so **no gate is owed**: binary `A305A6E7...`, manifests `21DD1C9A...`, `0 of 2 259` rows,
reconcile 2 887, and the control was not run (the unused tag is `base_next74`).

## 51. AP-GR (BATCH 42): THE PAIR, COMPLETE - and a size I got wrong, and two siblings that break a text-keyed mutation

`fn_806163E0`, retail **0x806163E0**, `size:0x14` = **20 B**, **5 instructions**,
`src/GXTexture.c:84`, now `port/code/gx_texture.c` beside its sister: no frame, no callee, no branch,
**no data reference**. It is the second half of the word AP-GQ's body reads.

```
0x806163E0  lwz    r0, 8(r3)          ; THE SAME WORD
0x806163E4  extrwi r3, r0, 10, 12     ; = rlwinm r3,r0,22,22,31 : ROL by 22 (= ROR by 10)
0x806163E8  addi   r0, r3, 1
0x806163EC  rlwinm r3, r0, 0, 16, 31  ; the same DEAD clamp
0x806163F0  blr
```

```
python tools/port_platform.py     -> 5/5 + 32/32 units (same unit, a SECOND body)
                                     91 + 49 + 751 passed (was 740: +11 test_texture_extent_hi)
                                     link 181 distinct, CALLED 180 = A176 + B1 + C2 + D1  (UNMOVED)
python tools/port_code_check.py   -> 2048 ; differing: 0      (63 kinds, was 62)
python build/a6_shape.py          -> SHAPE CENSUS: PASS, kind 62 12 of 12 (f,sel) cells ;
                                     answer census {1:13, 2:3, 0x3FF:3, 0x400:13} ;
                                     carry rows 13 of 32 ; and the NEW pair line: rows on which BOTH
                                     ten-bit fields give the same answer, 13 of 32
python build/asm_diff.py          -> 5 = 5 instructions, 20 bytes, DIFFERENCES 0
python tools/cite_diff.py         -> 5 cited / 0 uncited  (10 distinct in the file: both bodies)
python build/a17_third.py         -> THIRD READING (kind 62): 64 compared, 0 mismatched ; 12 of 12
                                     cells ; re-derives BOTH masks from the two retail texts and
                                     re-proves the partition ; sensitivity: SH-as-shift 42 of 64,
                                     MSB flip 48, ten-bit clamp 26, other object 64, +1 64
python build/a17_mutations.py     -> 21 / 24 / 32 / 13 / 0 / 29 differing, every one AGREEing with a
                                     DERIVED prediction ; control after restore 0
python tools/port_code_proto.py   -> 67 = 67 + 0 ; fn_806163E0: 9 INERT (void) declarations,
                                     RETURN-TYPE 0 ; call sites 29 = 18 + 11 (UNCHANGED)
python tools/port_defsym.py       -> 642 = 397 + 242 + 3      (UNCHANGED - no data move)
python tools/port_chain.py        -> 178 bodies / 75 016 PPC bytes  (UNCHANGED - see 51.3)
python tools/port_build.py --be   -> 989/989, 9 excluded       (UNCHANGED)
python tools/port_host_names.py   -> CHECK: PASS
python tools/port_native_link.py --run   -> LINKED, 180 stubs, exit 0
python tools/port_boot_order.py   -> READY 165 / BLOCKED 15    (UNCHANGED - (OOOOO) a SIXTH time)
```

### 51.1 (ZZZZZ) THE SIZE OF A BODY IS NOT THE LENGTH OF A DUMP

AP-GQ's record calls this body **28 B**, in §50, in the handover banner and in the brief. It is
**20 B**. `port_body_price.py` reads `size:0x14` and `[0x806163E0, 0x806163F4)`; the two
`.long 0x00000000` words at `0x806163F4` and `0x806163F8` are PADDING between this body and
`fn_80616400`, not part of it. The error came from running

```
python tools/port_retail.py 0x806163E0 28
```

- **a size argument I chose, not one the tool measured** - and the dump duly printed the padding rows.

**The size of a body is the `size:` field of `config/symbols.txt` (which `symbols.map` and
`port_body_price.py` both carry); a `port_retail.py` extent is whatever the caller asked for.** A dump
is a WINDOW, and a window larger than the body shows neighbours that look like instructions. The
correction is in the port file's own comment, in §50.1's `20 B`, and here, because a number quoted in
three documents is three places to fix.

### 51.2 (AAAAAA) WHEN TWO BODIES SHARE A STATEMENT SEQUENCE, A TEXT-KEYED MUTATION MUST BE KEYED ON THE CITATION

The unit now holds TWO five-instruction bodies, and three of their statements have the SAME text:
`r0 = tls_be32_ld(... 0x8u ...);`, `r0 = r3 + 1u;` and `r3 = r0 & 0x0000FFFFu;`. A mutation anchored on
any of those would match **twice**, and `build/a17_mutations.py`'s `count(old) != 1` guard would print
`SKIPPED` and move on - **so the mutation would silently never be measured, and the suite would still
print `6 of 6` if the guard were ever relaxed.**

The anchors therefore carry their **`@0x806163Ex` citation**, which is unique by construction because a
body's words are at distinct addresses. That is the same property `cite_diff.py` already relies on, used
for a second purpose: **the citation is the only per-body identifier a transcription has**, and the
moment a unit holds two bodies it stops being decoration and becomes the key.

### 51.3 THE PAIR IS NOW A PROPERTY OF TWO LANDED BODIES - and this batch was chosen by the PAIR, not by the chain

`port_chain.py` reads **178 bodies / 75 016 PPC bytes before and after this batch**, because
`fn_806163E0` is **not a callee of `atn_Model_updateAnimation` at all**: it is the sibling of a callee
(`fn_806163C0` is on the chain; this body is reached through eighteen `asm` call sites elsewhere). So
this is the first slice in twelve batches that the closure pricer did NOT name, and the reason is the
one AP-GQ's §50.1 established: **the two bodies read DISJOINT ten-bit halves of one word, and the pair
is only visible when both are read.** The selection criterion here is a partition, not a closure - and
`build/a17_third.py` re-derives it from the two retail texts and asserts it before it compares a line
(`this body 10..19, its sister 0..9`).

**The cost of that criterion is measured too**: the census now prints how many rows the two kinds
CANNOT separate - `kind 62 rows on which BOTH ten-bit fields give the same answer: 13 of 32` - because
on those rows a body that read the wrong half of the word is invisible. **19 of 32 ordinals separate
them, 13 do not**, and the number is a property of the table (`0x00000000`, `0x000FFC00`, `0x3FF00000`
and `0xFFFFFFFF` have equal halves) rather than of either body.

**And `TLS_CASE_KINDS` 62 -> 63 moved every kind's ordinal count from 33 to 32.** Nothing needed a hand
edit: `a6_shape`'s formulas and both `a1x` tools read `TLS_CASE_KINDS` rather than assuming it, so kind
61's answer census duly shifted (`1` from 14 rows to 13) and every expected-count comparison still
agreed. That is (IIIII) being paid for once and collected here.

### 51.4 THE PAYLOAD, THE LATTICE, AND THE SIX MUTATIONS

`f= g= sel=` plus the return word, the same shape as kind 61's, and for the same reason: a getter
writes nothing. The lattice is kind 61's with the FIELD MOVED - `row` sweeps the word at `obj + 8` and
`sel` picks which of two objects is passed, the other's word being `f ^ 0x000FFC00` (**bits 10..19**,
not kind 61's bits 0..9 - reusing kind 61's split would leave a wrong-half body answering the same on
13 of the 32 rows).

The six rows are chosen against this body's own failure modes, and the pair `0x00000400` /
`0x000003FF` is the one that matters: the first has the low field ZERO and this field 1, the second has
the low field ALL ONES and this field 0, so a body whose rotate went the wrong way cannot hide in
either.

`21 / 24 / 32 / 13 / 0 / 29`, every prediction computed by simulating the mutated statement over the 32
ordinals: **M1** `rlwinm`'s SH taken as a SHIFT (`w >> 22`) = **21**; **M2** the mask read the other way
round (`0xFFFFFC00`) = **24**; **M3** the `addi` dropped = **32**; **M4** the final clamp at ten bits =
**13**, exactly the carry rows; **M5** the clamp DELETED = **0**, the DEAD instruction (trap (XXXXX),
now demonstrated PER BODY - the sister's proof does not carry over and this script re-establishes it);
**M6** the load moved to `+0xC` = **29** (the three rows whose answer happens to be 0x57 do not exist;
the 29 is what the neighbour's field gives against the row's own).

**The third reading** is 64 compared / 0 mismatched with 12 of 12 cells, and its five sensitivities are
**42 / 48 / 26 / 64 / 64** - the first, second and third of which are M1, M2 and M4 halved into cases.

**ONE INSTRUMENT DEFECT, CAUGHT IN THIS BATCH:** the first `dir` sensitivity modelled the wrong
direction as `answer(fw, sh=10)`, i.e. a ROTATE by 10 - which is a *different* wrong body from the
shift a hand writes (`w >> 22`, or `w << 10`). A model of a mnemonic can mis-model the mnemonic it is
checking, which is (YYYYY) inside the instrument rather than inside the reader. The fix is
`shift_alt(word, 22)`, and the label says `w >> 22`.

### 51.5 WHAT MOVED, WHAT WAS REFUSED, WHAT WAS NOT PLACED, WHAT WAS INTRODUCED

**MOVED**: checks 740 -> **751**; `port_code_check` **2048 / differing 0 over 63 kinds**; `a6_shape`
PASS with kind 62's **12 of 12** cells, its answer census, its carry rows and its new pair-coincidence
line; proto **67 = 67 + 0** with **9 inert** `(void)` declarations and **RETURN-TYPE 0**.

**UNMOVED AND SAID SO**: units (**32** - the batch adds a body to an existing unit, not a unit);
`port_chain`'s closure (**178 / 75 016** - this body is not on the chain, 51.3); the link (**181 /
CALLED 180 / RESOLVED 65 / NEWLY 17**); the data layer (**642** - no data); the boot-order census
(**READY 165 / BLOCKED 15**, (OOOOO) a SIXTH time); `port_build --be` (989/989); host names; the native
link's 180 stubs; `--entry`'s halt; `port_code_price`'s 181 = 180 + 1.

**REFUSED**: one kind for both bodies (the two have DIFFERENT splits and the census prints the 13 rows
on which a shared kind could not separate them - 51.3); a name for either body (§50.5's reason, unchanged
by a second body); a poison axis; and a mutation for `extrwi`/`clrlwi` themselves (an alias, not a
statement - `asm_diff` expands both and reads 0 differences, which is (YYYYY)).

**PLACED**: nothing. **NOT PLACED**: the 11 data words `atn_Model_updateAnimation` itself reads -
unchanged, and that body is still 69 `bl` sites to 25 targets (12 native / 0 gap / 13 NEITHER), 9
indirect sites, 11 unplaced words.

**INTRODUCED**: `fn_806163E0` in `port/code/gx_texture.c`, **kind 62** (63 kinds), `build/a17_third.py`,
`build/a17_mutations.py`, the 63-kind update to the a6 census (the answer census for kind 62, the
`g == f ^ 0x000FFC00` invariant, the carry rows and the pair-coincidence count), `test_texture_extent_hi`
(11 checks, including a second independent 1 024-value range proof and a check that runs BOTH landed
bodies on one word), the re-emitted fixture table, the header prototype, and **two traps
(ZZZZZ)/(AAAAAA)** - plus the 28 B -> **20 B** correction to AP-GQ's record.

**No runner byte moved** - nothing under `recomp/` or `port/native/` was touched and no `src/` file was
edited - so **no gate is owed**: binary `A305A6E7...`, manifests `21DD1C9A...`, `0 of 2 259` rows,
reconcile 2 887, and the control was not run (the unused tag is `base_next74`).

## 52. AP-GS (BATCH 43): A CITATION SHIFT IN THE LoadHandle FAMILY - one statement changes, and it changes twice

`atn_LoadHandle_getStatus`, retail **0x80473EFC**, `size:0x1C` = **28 B**, **7 instructions**,
`src/game_boss_cocoon_shockwave.c:413`, now in `port/code/cocoon_shockwave.c` beside the three members
AP-FB and AP-FF already landed. No frame, no callee, no indirect dispatch, no data reference.

```
0x80473EFC  lwz   r3, 4(r3)     ; r3 = handle->payload
0x80473F00  cmpwi r3, 0
0x80473F04  bc 12, 2, +8        ; beq -> li r3,0 ; blr
0x80473F08  lbz   r3, 4(r3)     ; r3 = payload[4]      <-- A BYTE, and +4 again
0x80473F0C  blr
0x80473F10  li    r3, 0
0x80473F14  blr
```

```
python tools/port_platform.py     -> 5/5 + 32/32 units (a FOURTH body in an existing unit)
                                     91 + 49 + 761 passed (was 751: +10 test_loadhandle_status)
                                     link 181 distinct, CALLED 180 = A176 + B1 + C2 + D1  (UNMOVED)
python tools/port_code_check.py   -> 2048 ; differing: 0      (64 kinds, was 63)
python build/a6_shape.py          -> SHAPE CENSUS: PASS, kind 63 16 of 16 (st,lo,nul) cells ;
                                     answer census {0:20, 1:4, 0x7F:4, 0xFF:4} ;
                                     and the null/coincidence split: 16 null rows + 4 zero-byte rows
python build/asm_diff.py          -> 7 = 7 instructions, 28 bytes, DIFFERENCES 0
python tools/cite_diff.py         -> 7 cited / 0 uncited   (AFTER a first run of 0 cited / 7 UNCITED)
python build/a18_third.py         -> THIRD READING (kind 63): 64 compared, 0 mismatched ; 16 of 16
                                     cells ; derives both displacements and the `lbz` width from the
                                     text and compares the SIBLING at 0x80473F18 ; sensitivity:
                                     widened 28 of 64, dropped dereference 32, always-0 24, +6 28, +5 28
python build/a18_mutations.py     -> 14 / 16 / 12 / 14 / 14 / 12 differing, every one AGREEing with a
                                     DERIVED prediction ; control after restore 0
python tools/port_code_proto.py   -> 68 = 68 + 0 ; atn_LoadHandle_getStatus: 9 INERT (void)
                                     declarations, RETURN-TYPE 0 ; call sites 29 = 18 + 11
python tools/port_defsym.py       -> 642 = 397 + 242 + 3      (UNCHANGED - no data move)
python tools/port_chain.py        -> closure 178 -> 177 bodies ; 75 016 -> 74 988 PPC bytes (-28)
python tools/port_build.py --be   -> 989/989, 9 excluded       (UNCHANGED)
python tools/port_host_names.py   -> CHECK: PASS
python tools/port_native_link.py --run   -> LINKED, 180 stubs, exit 0
python tools/port_boot_order.py   -> READY 165 / BLOCKED 15    (UNCHANGED - (OOOOO) a SEVENTH time)
```

### 52.1 A CITATION SHIFT, AND THE ONE STATEMENT THAT CHANGES TWICE

The family is `getName` at **0x80473F18** - twenty-eight bytes ABOVE this body, i.e. immediately after
it - and the two share their first four instructions (`lwz r3,4(r3)` / `cmpwi r3,0` / `beq` / `li r3,0`
/ `blr`). **Exactly one statement differs**, and it differs in TWO ways at once:

```
getName    addi r3, r3, 6      a POINTER, six bytes in
getStatus  lbz  r3, 4(r3)      a BYTE, four bytes in
```

So the offset AND the width change together, and both are traps:

* **(CCCCCC) THE SAME DISPLACEMENT AT TWO DEREFERENCE LEVELS.** `lwz r3,4(r3)` and `lbz r3,4(r3)` are
  the same offset with a different register value - the first reads the handle's payload pointer, the
  second reads the payload's status byte. **A transcription that dropped the second dereference would
  read byte 4 of the HANDLE**, which is the payload pointer's TOP byte: `0x81` for the scratch payload,
  non-zero, and therefore indistinguishable from a plausible status. M2 measures **16 of 32** and the
  case prints that byte as `hb=` so the trap is a compared field; `test_loadhandle_status` asserts it
  is `0x81` AND that the answer is not it.
* **`lbz` TAKES THE MOST SIGNIFICANT BYTE**, so a case must plant the status as **`st << 24`**. The
  first draft of the arm stored the small word, which puts the byte at `+7` where `lbz 4(payload)`
  cannot see it - and **the comparison would still have read `differing: 0`**, because the port and the
  oracle would have been reading the same wrong byte. That is AP-FF's trap (d) reaching the case
  generator, and it is why `pw=` is printed: the census checks `pw == (st << 24) | lo` and the third
  reading checks `(pw >> 24) == st`, so the PLANTING is a compared fact.

### 52.2 (BBBBBB) A NULL CHECK AND A BYTE LOAD CAN RETURN THE SAME 0 - and the row that fixes one error breaks the other

The null arm returns 0, and the byte arm returns 0 whenever the status byte is 0. **On those rows the
guard is untestable.** Symmetrically, a body that loaded a WORD instead of a byte is invisible whenever
the word's low 24 bits are 0. So the two errors need DIFFERENT rows, and one row cannot carry both:

| row | answer | what it can see |
|---|---|---|
| byte 0, low 24 bits 0 | 0 | nothing: the guard and the width are both invisible |
| byte 0, low 24 bits `0x123456` | 0 | **the widened load** (`0x123456` against 0) |
| byte `0x7F`, low 24 bits 0 | `0x7F` | **the guard** (an unconditional 0 gives 0) |
| pointer null, byte `0x01` | 0 | **the guard** (the payload was never read) |

The first row is in the table anyway - it is the only one on which NOTHING is observable, and a case
without it cannot say which of the other three it is relying on. `build/a6_shape.py` now prints the two
sets separately rather than calling every zero row a coincidence:
**`20 of 32 rows answer 0 - 16 NULL rows, where the GUARD is what makes the answer 0, and 4 non-null
rows whose byte is 0, where an unconditional return 0 is invisible`**. The first version of that line
called all twenty a coincidence, which mis-described the sixteen on which the guard is exactly what is
being measured.

### 52.3 (AAAAAA) FIRED TWICE IN THIS BATCH, AND THE TWO SHAPES ARE DIFFERENT

AP-GR's trap was "two bodies share a STATEMENT SEQUENCE, so key the mutation on the citation". This
batch produced two more instances, both caught by the `count(old) != 1` guard:

1. **A WHOLE LINE SHARED BY TWO BODIES.** The guard line `if (r3 == 0u)  /* cmpwi r3, 0x0 */` is
   IDENTICAL in `getName`, so M3's anchor matched twice and the first mutation run printed
   `SKIPPED`. The fix is a TWO-LINE anchor: the next lines differ (`return (const char*)0;` against
   `return 0u;`).
2. **THE ANCHOR WENT STALE WHEN THE BODY GAINED ITS CITATIONS.** `cite_diff` read **0 cited / 7
   uncited** on the first pass, because the port's comments carried no `@0x` addresses; adding them
   changed three of the six anchors and the next run skipped ALL SIX. **An anchor is part of the
   transcription**, so any edit that crosses one invalidates it - and the guard is what turns that into
   a printed `SKIPPED` rather than a silently unmeasured mutation.

**The lesson both instances share:** the guard is not a formality. It fired twice in one batch, in two
different shapes, and each time the alternative was a suite that printed `6 of 6` without measuring six
of anything.

### 52.4 THE PAYLOAD, THE LATTICE, AND THE SIX MUTATIONS

`st= lo= nul= pw= hb=` plus the return word. Three axes - the status byte `{0x00, 0x01, 0x7F, 0xFF}`
(the `0x00` row for 52.2, and `0xFF` because one check separates `lbz` from `lbs` and from `lwz`), the
low 24 bits `{0x000000, 0x123456}`, and `nul` - **4 x 2 x 2 = 16 cells over 32 ordinals**
(`TLS_CASE_KINDS` is 64, so `2 048 / 64 = 32` exactly), each cell exactly twice.

`14 / 16 / 12 / 14 / 14 / 12`, every prediction computed by simulating the mutated statement over the
32 ordinals: **M1** the load widened to `lwz` = **14**; **M2** the second dereference dropped = **16**,
every non-null row; **M3** the guard always taken = **12**, invisible on the `st = 0` rows; **M4** the
payload displacement read as `+6` (the sibling's offset) = **14**; **M5** as `+5` = **14**; **M6** the
handle displacement read as `+0` = **12**.

**The third reading** is 64 compared / 0 mismatched with 16 of 16 cells, reads the retail text for both
displacements and the `lbz` width, prints the sibling's distance and offset, and its five sensitivities
are **28 / 32 / 24 / 28 / 28 of 64** - the first three of which are M1, M2 and M3 halved into cases,
and the last two M4 and M5.

**AND ONE INSTRUMENT CAUGHT WHAT THE OTHER FOUR COULD NOT:** `cite_diff` read `0 cited / 7 UNCITED`
while `asm_diff`, the 2 048-case comparison, the census and the third reading were all green - because
none of them looks at whether the port's own comments cite the retail words. That is (OOOOO) inside a
single body: the instruments partition the evidence, and a transcription can be correct and still fail
the one that reads its citations.

### 52.5 WHAT MOVED, WHAT WAS REFUSED, WHAT WAS NOT PLACED, WHAT WAS INTRODUCED

**MOVED**: checks 751 -> **761**; `port_code_check` **2048 / differing 0 over 64 kinds**; `a6_shape`
PASS with kind 63's **16 of 16** cells and its null/coincidence split; proto **68 = 68 + 0** with **9
inert** `(void)` declarations and **RETURN-TYPE 0**; the closure **178 -> 177** bodies and **75 016 ->
74 988** PPC bytes - this body IS on the chain, unlike AP-GR's.

**UNMOVED AND SAID SO**: units (**32** - a fourth body in an existing unit); the link (**181 / CALLED
180 / RESOLVED 65 / NEWLY 17**); the data layer (**642** - no data); the boot-order census (**READY 165
/ BLOCKED 15**, (OOOOO) a SEVENTH time); `port_build --be` (989/989); host names; the native link's 180
stubs; `--entry`'s halt; `port_code_price`'s 181 = 180 + 1.

**REFUSED**: a mutation for the guard DROPPED rather than always-taken (dropping it dereferences a null
guest pointer, which faults the probe rather than measuring anything - AP-GK's M6 was that shape and it
is not worth reproducing); a shared kind with `atn_LoadHandle_getName` (a pointer return and a byte
return are two different payloads); a name of our own (the map ALREADY carries
`atn_LoadHandle_getStatus`, the decomp's name - the first batch in three where the name did not have to
be derived).

**PLACED**: nothing. **NOT PLACED**: the 11 data words `atn_Model_updateAnimation` itself reads -
unchanged, and that body is still 69 `bl` sites to 25 targets (12 native / 0 gap / 13 NEITHER), 9
indirect sites, 11 unplaced words.

**INTRODUCED**: `atn_LoadHandle_getStatus` in `port/code/cocoon_shockwave.c`, **kind 63** (64 kinds),
`build/a18_third.py`, `build/a18_mutations.py`, the 64-kind update to the a6 census (kind 63's answer
census, the `pw == (st << 24) | lo` planting check, the `hb` invariant and the null/coincidence split),
`test_loadhandle_status` (10 checks), the re-emitted fixture table, the header prototype, and **two traps
(BBBBBB)/(CCCCCC)** - plus (AAAAAA)'s TWO further instances.

**No runner byte moved** - nothing under `recomp/` or `port/native/` was touched and no `src/` file was
edited - so **no gate is owed**: binary `A305A6E7...`, manifests `21DD1C9A...`, `0 of 2 259` rows,
reconcile 2 887, and the control was not run (the unused tag is `base_next74`).

## 53. AP-GT (BATCH 44): A FAMILY OF FOUR EQUAL-SIZE NEIGHBOURS - the offsets are the only difference, and the address order is not the field order

`fn_80477FA4`, retail **0x80477FA4**, `size:0x1C` = **28 B**, **7 instructions**,
`src/game_event_cutscene_cam.c:666`, now `port/code/event_cutscene_cam.c` - a NEW unit. No frame, no
callee, no indirect dispatch, no data reference.

```
0x80477FA4  lwz   r3, 4(r3)      ; r3 = handle->payload
0x80477FA8  cmpwi r3, 0
0x80477FAC  bc 12, 2, +0xC       ; beq -> li r3,0 ; blr
0x80477FB0  lwz   r3, 100(r3)    ; return payload[25]   <-- THE ONLY THING THAT VARIES
0x80477FB4  blr
0x80477FB8  li    r3, 0
0x80477FBC  blr
```

### 53.1 (DDDDDD) A FAMILY OF EQUAL-SIZE NEIGHBOURS SUPPLIES THE MUTANTS AND THE OFFSETS - AND ITS ADDRESS ORDER IS NOT ITS FIELD ORDER

The four bodies at `0x80477FA4`, `0x80477FC0`, `0x80477FDC` and `0x80477FF8` are **exactly `0x1C` apart**
and their instruction streams are IDENTICAL except for the immediate on the fourth:

| address | displacement | reads |
|---|---|---|
| `0x80477FA4` | `+100` | **this batch** |
| `0x80477FC0` | `+108` | fn_80477FC0 |
| `0x80477FDC` | `+96`  | fn_80477FDC |
| `0x80477FF8` | `+104` | fn_80477FF8 |

**The offsets are `96, 100, 104, 108` - a 4-BYTE STRIDE - but in ADDRESS order they read
`100, 108, 96, 104`: neither ascending nor cyclic.** A reader who takes a body's position in the unit as
its field index derives the wrong displacement for at least one of the four, and there is no rule of
thumb that fixes it: **the displacement is what the retail prints and nothing else.** `build/a19_third.py`
parses all four streams and asserts the stride AND the non-monotone order before it compares a line.

**And the family hands the mutation suite its mutants.** Three of this batch's six mutations (M1, M2, M3)
are not inventions - they are the three sibling bodies' instructions, verbatim. That is the honest form
of "a mutation the game itself contains": if a transcription carried the wrong displacement it would BE
one of the other three functions, and the case has to tell them apart.

**One concentration is stated rather than hidden:** M4 (the guard always taken) and M5 (the handle read
at `+0`, whose word the case plants as 0) **both measure 12**, because both answer 0 on every row. Two
mutations with the same count is not a defect when their MECHANISMS differ and the case's own seeds
explain the coincidence - the handle's `+0` word is 0 by construction, so M5 collapses onto M4 exactly as
`nb = 1` collapses a wrong displacement onto the null arm.

### 53.2 (BBBBBB) AGAIN, IN A THIRD PLACE: a wrong displacement answers the NULL ARM's 0

The case carries an `nb` axis: the three neighbour offsets hold either three DISTINCT non-zero words
(`0x11111111` / `0x22222222` / `0x33333333`) or **three ZEROS**. At `nb = 1` a body carrying a sibling's
displacement answers **0, which is exactly what the NULL arm answers**, so on those rows the only
witness is `v` itself - and when `v` is also 0 the row demonstrates nothing at all.

That is the same shape the last two batches hit (AP-GQ: the OR is idempotent where the seed already has
0x10; AP-GS: the byte arm and the null arm both return 0), and the census now says so in the currency
the mutation harness spends: **`kind 64 rows on which a WRONG DISPLACEMENT is visible: 14 of 31 - the
other 17 are null rows and zero-word rows, where it coincides with the null arm`**, which is exactly the
14 that M1/M2/M3 measure.

### 53.3 THE PAYLOAD, THE LATTICE, AND THE SIX MUTATIONS

`v= n0= n1= n2= nul=` plus the return word. Three axes - the word at `payload+100`
`{0, 1, 0x7FFFFFFF, 0xFFFFFFFF}`, the three neighbours (distinct non-zero or all zero) and `nul` -
**4 x 2 x 2 = 16 cells over 31 ordinals** (`TLS_CASE_KINDS` is 65, so `2 048 / 65 = 31`), one cell
getting a single row and the other fifteen two.

`14 / 14 / 14 / 12 / 12 / 16`, every prediction computed by simulating the mutated statement over the 31
ordinals: **M1/M2/M3** the displacement read as `+96` / `+104` / `+108` = **14 each** (the three sibling
bodies); **M4** the guard always taken = **12**; **M5** the handle read at `+0` = **12** (53.1's
concentration); **M6** the field load dropped so the PAYLOAD POINTER is returned = **16**, every non-null
row.

**The third reading** is 62 compared / 0 mismatched with 16 of 16 cells, parses all four bodies, and its
four sensitivities are **28 / 28 / 28 / 24 of 62** - the first three the three siblings and the fourth
M4, i.e. exactly 14/14/14/12 halved into cases.

**`TLS_CASE_KINDS` 64 -> 65 moved every kind's ordinal count from 32 to 31** and, again, nothing needed
a hand edit: kind 63's census duly shifted (`20 of 32` -> `19 of 31`) because every formula and every
`a1x` tool reads the constant. That is (IIIII) collected a second time in two batches.

### 53.4 WHAT MOVED, WHAT WAS REFUSED, WHAT WAS NOT PLACED, WHAT WAS INTRODUCED

**MOVED**: units 32 -> **33** (`port/code/event_cutscene_cam.c` is a NEW unit); checks 761 -> **768**;
`port_code_check` **2048 / differing 0 over 65 kinds**; `a6_shape` PASS with kind 64's **16 of 16** cells
and its separating-row line; proto **69 = 69 + 0**; the closure **177 -> 176** bodies and **74 988 ->
74 960** PPC bytes.

**UNMOVED AND SAID SO**: the link (**181 / CALLED 180 / RESOLVED 65 / NEWLY 17**); the data layer
(**642** - no data); the boot-order census (**READY 165 / BLOCKED 15**, (OOOOO) an EIGHTH time);
`port_build --be` (989/989); host names; the native link's 180 stubs; `--entry`'s halt;
`port_code_price`'s 181 = 180 + 1.

**REFUSED**: **one kind for all four bodies** - it is the obvious economy and it is wrong, because the
four differ in exactly the field the case compares and a shared kind's `v`/`n0`/`n1`/`n2` would have to
be the same for four different answers; **a mutation for the guard DROPPED** (dereferences a null guest
pointer, faults the probe - AP-GK's M6 shape); and **a name** (the map says `fn_80477FA4`, size 0x1C, and
the family's four forty-ish-byte accessors over a 16-byte window are not enough to call it a field).

**PLACED**: nothing. **NOT PLACED**: the 11 data words `atn_Model_updateAnimation` itself reads -
unchanged; that body is still 69 `bl` sites to 25 targets (12 native / 0 gap / 13 NEITHER), 9 indirect
sites, 11 unplaced words.

**INTRODUCED**: `port/code/event_cutscene_cam.c`, **kind 64** (65 kinds), `build/a19_third.py`,
`build/a19_mutations.py`, the 65-kind update to the a6 census (kind 64's cell and answer censuses, the
neighbour invariant and the separating-row count), `test_cam_field_window` (7 checks), the re-emitted
fixture table, the header prototype, and **one new trap (DDDDDD)** plus (BBBBBB)'s third instance.

**No runner byte moved** - nothing under `recomp/` or `port/native/` was touched and no `src/` file was
edited - so **no gate is owed**: binary `A305A6E7...`, manifests `21DD1C9A...`, `0 of 2 259` rows,
reconcile 2 887, and the control was not run (the unused tag is `base_next74`).

## 54. AP-GU (BATCH 45): THE FAMILY'S SECOND BODY - one immediate, and the case BLOCK is shared while the KINDS are not

`fn_80477FC0`, retail **0x80477FC0**, `size:0x1C` = **28 B**, **7 instructions**, the same object as
AP-GT's body and the same handle head, with `lwz r3, 108(r3)` where its sibling has `100`.

```
python tools/port_platform.py     -> 5/5 + 33/33 units (a SECOND body in the same unit)
                                     91 + 49 + 776 passed (was 768: +8 test_cam_field_window_hi)
                                     link 181 distinct, CALLED 180 = A176 + B1 + C2 + D1  (UNMOVED)
python tools/port_code_check.py   -> 2048 ; differing: 0      (66 kinds, was 65)
python build/a6_shape.py          -> SHAPE CENSUS: PASS, kind 65 16 of 16 (v,nb,nul) cells ;
                                     answer census {0:19, 1:4, 0x7FFFFFFF:4, 0xFFFFFFFF:4} ;
                                     wrong-displacement-visible rows 14 of 31
python build/asm_diff.py          -> 7 = 7 instructions, 28 bytes, DIFFERENCES 0
python tools/cite_diff.py         -> 7 cited / 0 uncited   (14 distinct in the file: both bodies)
python build/a20_third.py         -> THIRD READING (kind 65): 62 compared, 0 mismatched ; 16 of 16
                                     cells ; derives THIS body's displacement from its own text (108)
                                     and the family's other three from theirs ; sensitivity 28 / 28 /
                                     28 / 24 of 62
python build/a20_mutations.py     -> 14 / 14 / 14 / 12 / 12 / 16 differing, every one AGREEing with a
                                     DERIVED prediction ; control after restore 0
python tools/port_code_proto.py   -> 70 = 70 + 0 ; call sites 29 = 18 + 11 (UNCHANGED)
python tools/port_defsym.py       -> 642 = 397 + 242 + 3      (UNCHANGED - no data move)
python tools/port_chain.py        -> closure 176 -> 175 bodies ; 74 960 -> 74 932 PPC bytes (-28)
python tools/port_build.py --be   -> 989/989, 9 excluded       (UNCHANGED)
python tools/port_host_names.py   -> CHECK: PASS
python tools/port_native_link.py --run   -> LINKED, 180 stubs, exit 0
python tools/port_boot_order.py   -> READY 165 / BLOCKED 15    (UNCHANGED - (OOOOO) a NINTH time)
```

### 54.1 THE CASE BLOCK IS SHARED AND THE KINDS ARE NOT - and that is the distinction AP-GS refused on

The four bodies read four words that are 4 bytes apart in ONE object, so the case's BLOCK is the same for
all of them: `tls_case_cam2_at(index, off)` says what to plant at a given offset, and kind 65 plants the
`v` axis at `+108` where kind 64 plants it at `+100`. The REPORT is literally kind 64's five fields with
`v=` naming the word the body must return and `n0=`/`n1=`/`n2=` the three it must not.

**That is not the shared kind AP-GS refused.** The refusal was one KIND comparing four different answers
in one line; what is shared here is the OBJECT and the PRINTING, while each body keeps its own kind, its
own cells, its own answer and its own rule. The distinction is worth stating because the next two
siblings will use exactly this shape and a reader who takes "one block" for "one kind" will re-open a
refusal that has already been argued.

### 54.2 (EEEEEE) A CHECK THAT RUNS AFTER THE VERDICT DOES NOT VOTE

The kind-65 census block was first inserted **after** `print('SHAPE CENSUS: ...')`, and the run said
this:

```
kind 64 rows on which a WRONG DISPLACEMENT ... 14 of 31
SHAPE CENSUS: PASS
kind 65 (v, nb, nul) cell census: 16 of 16 cell(s)
...
```

**The verdict printed before the checks it was supposed to summarise.** Nothing was wrong with the
numbers - they were all correct - and the run was green; what was wrong is that a kind-65 FAILURE would
have been printed and then `return 0 if ok else 1` would already have decided. The tell was the ORDER OF
THE OUTPUT, not any number, and the fix was to move the block above the print.

**A census is a program, and its own control flow is part of the instrument.** The general form: in a
tool that accumulates `ok = False` and prints a verdict at the end, any later insertion is silent - the
layer's habit of appending a new kind's block at the END of a function is exactly the shape that breaks
it. After every such insertion, **read the output order**, not only the verdict.

### 54.3 (DDDDDD) AGAIN: the most dangerous wrong value in a family is the SIBLING THAT WAS JUST LANDED

Three of the six mutations are the family's other three displacements, and **M2 is `+100` - the body
AP-GT landed one batch earlier.** A transcription does not usually invent a number; it carries the one
already in the author's head, and in a four-body family the batch immediately before is exactly that
number. It measures **14 of 31**, the same as the other two siblings, and the test's PAIR check is what
makes the difference visible in the code layer rather than only in the harness: **one planted window,
both landed bodies, two different answers - 0x22222222 at `+100` and 0x44444444 at `+108`.** A
transcription that copied either body's displacement into the other passes every single-body check and
fails exactly there.

### 54.4 WHAT MOVED, WHAT WAS REFUSED, WHAT WAS NOT PLACED, WHAT WAS INTRODUCED

**MOVED**: checks 768 -> **776**; `port_code_check` **2048 / differing 0 over 66 kinds**; `a6_shape` PASS
with kind 65's **16 of 16** cells; proto **70 = 70 + 0**; the closure **176 -> 175** bodies and **74 960
-> 74 932** PPC bytes.

**UNMOVED AND SAID SO**: units (**33** - a second body in an existing unit); the link (**181 / CALLED
180 / RESOLVED 65 / NEWLY 17**); the data layer (**642**); the boot-order census (**READY 165 / BLOCKED
15**, (OOOOO) a NINTH time); `port_build --be` (989/989); host names; the native link's 180 stubs;
`--entry`'s halt; `port_code_price`'s 181 = 180 + 1.

**REFUSED**: one kind for the family (54.1); a mutation for the guard DROPPED (null dereference faults
the probe); and a name.

**PLACED**: nothing. **NOT PLACED**: the 11 data words `atn_Model_updateAnimation` itself reads -
unchanged.

**INTRODUCED**: `fn_80477FC0` in `port/code/event_cutscene_cam.c`, **kind 65** (66 kinds),
`build/a20_third.py`, `build/a20_mutations.py`, the 66-kind update to the a6 census, the shared
`tls_case_cam2_at` mapping, `test_cam_field_window_hi` (8 checks, including the PAIR), the re-emitted
fixture table, the header prototype, and **one new trap (EEEEEE)** plus (DDDDDD)'s second half.

**No runner byte moved** - nothing under `recomp/` or `port/native/` was touched and no `src/` file was
edited - so **no gate is owed**: binary `A305A6E7...`, manifests `21DD1C9A...`, `0 of 2 259` rows,
reconcile 2 887, and the control was not run (the unused tag is `base_next74`).

## 55. AP-GV (BATCH 46): THE FAMILY CLOSES - two bodies in one batch, and four landed bodies answering four different words

`fn_80477FDC` (retail **0x80477FDC**, `size:0x1C` = **28 B**, 7 instructions, `lwz r3, 96(r3)`) and
`fn_80477FF8` (retail **0x80477FF8**, `size:0x1C` = **28 B**, 7 instructions, `lwz r3, 104(r3)`), both in
`port/code/event_cutscene_cam.c`. **With them all four members of the `payload+96..+111` window are
native**, and it is the first batch in the layer to land TWO bodies as a pair.

```
python tools/port_platform.py     -> 5/5 + 33/33 units (two more bodies in the same unit)
                                     91 + 49 + 784 passed (was 776: +8 test_cam_field_window_family)
                                     link 181 distinct, CALLED 180 = A176 + B1 + C2 + D1  (UNMOVED)
python tools/port_code_check.py   -> 2048 ; differing: 0      (68 kinds, was 66)
python build/a6_shape.py          -> SHAPE CENSUS: PASS, kinds 66 and 67 each 16 of 16 (v,nb,nul)
                                     cells ; answer censuses {0:18, 1:4, 0x7FFFFFFF:4, 0xFFFFFFFF:4} ;
                                     wrong-displacement-visible rows 14 of 30 for BOTH
python build/asm_diff.py          -> 7 = 7 / 28 bytes, DIFFERENCES 0 on EACH body
python tools/cite_diff.py         -> 7 cited / 0 uncited on EACH body
python build/a21_third.py         -> THIRD READING (kinds 66, 67): 60 compared each, 0 mismatched,
                                     16 of 16 cells each ; parses ALL FOUR retail streams, asserts the
                                     window and the non-monotone address order, and derives each kind's
                                     displacement from its own text ; sensitivity 28 / 28 / 28 / 24 each
python build/a21_mutations.py     -> TWELVE mutations (six per body): 14 / 14 / 14 / 12 / 12 / 16 on
                                     EACH, every one AGREEing with a DERIVED prediction ; control 0
python tools/port_code_proto.py   -> 72 = 72 + 0 ; call sites 29 = 18 + 11 (UNCHANGED)
python tools/port_defsym.py       -> 642 = 397 + 242 + 3      (UNCHANGED - no data move)
python tools/port_chain.py        -> closure 175 -> 173 bodies ; 74 932 -> 74 876 PPC bytes (-56)
python tools/port_build.py --be   -> 989/989, 9 excluded       (UNCHANGED)
python tools/port_host_names.py   -> CHECK: PASS
python tools/port_native_link.py --run   -> LINKED, 180 stubs, exit 0
python tools/port_boot_order.py   -> READY 165 / BLOCKED 15    (UNCHANGED - (OOOOO) a TENTH time)
```

### 55.1 THE ADDRESS ORDER IS NOW PROVEN AT BOTH ENDS

In address order the four bodies read `+100`, `+108`, `+96`, `+104`. `fn_80477FDC` is the **lowest
address reading the lowest offset** - the only member for which address and field order agree - and
`fn_80477FC0` is the **highest address reading the second-highest offset**. A family laid out in field
order would read `96, 100, 104, 108`; this one misses at both ends, which is why AP-GT's (DDDDDD) is not
a curiosity about one body but a property of the record: **the displacements are facts about the code and
cannot be inferred from the layout.**

`build/a21_third.py` now parses all four streams and asserts the window *and* the non-monotone order
before it compares a line, and prints each kind's own displacement from its own text.

### 55.2 THE PAIR CLAIM, NOW TESTABLE

`test_cam_field_window_family` plants ONE object with four distinct words
(`0xAAAA0001` / `0xBBBB0002` / `0xCCCC0003` / `0xDDDD0004`) and drives **all four landed bodies**:

```
fn_80477FDC -> 0xAAAA0001   (+96)
fn_80477FA4 -> 0xBBBB0002   (+100)
fn_80477FF8 -> 0xCCCC0003   (+104)
fn_80477FC0 -> 0xDDDD0004   (+108)
```

**Four functions, one window, four different answers** - and a fifth check asserts they are pairwise
distinct, which is what makes "the family is four functions and not one compiled four times" a measured
statement rather than a hope. A transcription that copied any member's displacement into any other fails
at least two of the four checks; one that copied it into the member it "looks like" fails both. The test
also carries the null row (all four answer 0 with the window still holding its words) and the zero row
(all four answer 0, the (BBBBBB) coincidence).

### 55.3 (EEEEEE) WAS APPLIED, NOT RE-DISCOVERED

The kinds 66/67 census block was written **above** `print('SHAPE CENSUS: ...')` from the start, and the
output order confirms it (both kinds' lines print before the verdict). AP-GU paid for that once.

### 55.4 WHAT MOVED, WHAT WAS REFUSED, WHAT WAS NOT PLACED, WHAT WAS INTRODUCED

**MOVED**: checks 776 -> **784**; `port_code_check` **2048 / differing 0 over 68 kinds**; `a6_shape` PASS
with **16 of 16** cells for each of kinds 66 and 67; proto **72 = 72 + 0**; the closure **175 -> 173**
bodies and **74 932 -> 74 876** PPC bytes.

**UNMOVED AND SAID SO**: units (**33**); the link (**181 / CALLED 180 / RESOLVED 65 / NEWLY 17**); the
data layer (**642**); the boot-order census (**READY 165 / BLOCKED 15**, (OOOOO) a TENTH time);
`port_build --be` (989/989); host names; the native link's 180 stubs; `--entry`'s halt;
`port_code_price`'s 181 = 180 + 1.

**REFUSED**: a THIRTEENTH kind that drove all four bodies at once (the report compares ONE return word, so
a four-body kind would need four answers per line - 55.2's test is where that claim belongs, and it makes
it); rewriting the two LANDED kinds 64/65 to use the new parameterised `tls_case_cam_win` (churn is not
proof, and the older helpers are correct); and a name.

**PLACED**: nothing. **NOT PLACED**: the 11 data words `atn_Model_updateAnimation` itself reads.

**INTRODUCED**: `fn_80477FDC` and `fn_80477FF8` in `port/code/event_cutscene_cam.c`, **kinds 66 and 67**
(68 kinds), `build/a21_third.py`, `build/a21_mutations.py`, the 68-kind update to the a6 census (a
parameterised block for the two kinds, placed above the verdict), the shared `tls_case_cam_win` mapping,
`test_cam_field_window_family` (8 checks including the four-body distinctness), the re-emitted fixture
table, the two header prototypes.

**No runner byte moved** - nothing under `recomp/` or `port/native/` was touched and no `src/` file was
edited - so **no gate is owed**: binary `A305A6E7...`, manifests `21DD1C9A...`, `0 of 2 259` rows,
reconcile 2 887, and the control was not run (the unused tag is `base_next74`).

## 56. AP-GW (BATCH 47): SIX STORES AND NO RETURN - the first kind whose answer is six words, and the first body whose observable is a store EXTENT

`fn_80615700` (retail **0x80615700**, `size:0x1C` = **28 B**, **7 instructions**, `src/GXLight.c:60`), now
`port/code/gx_light.c` - a **NEW unit** (34). Six consecutive `stfs` into `obj+0x10..+0x24` and a `blr`:
NO frame, NO callee, NO branch, NO load, NO indirect site, NO data reference. It takes the object in `r3`
and the six floats in `f1..f6`; the canonical signature is `(void *obj, f32 a..f)` and the tree's
`(void)` declarations in three units are inert.

```
python tools/port_platform.py     -> 5/5 + 34/34 units (a NEW unit)
                                     91 + 49 + 793 passed (was 784: +9 test_gx_light_attn)
                                     link 181 distinct, CALLED 180 = A176 + B1 + C2 + D1  (UNMOVED)
python tools/port_code_check.py   -> 2048 ; differing: 0      (69 kinds, was 68)
python build/a6_shape.py          -> SHAPE CENSUS: PASS, kind 68 10 of 10 (pat, sd) cells
python build/asm_diff.py          -> src vs retail: 7 = 7 instructions / 28 bytes, DIFFERENCES 0
python tools/cite_diff.py         -> 7 cited / 0 uncited
python build/a22_third.py         -> THIRD READING (kind 68): 58 compared, 0 mismatched, 10 of 10 cells;
                                     displacements AND the f1..f6 mapping parsed from the retail text;
                                     sensitivities 18 / 18 / 24 / 24 / 27 / 24 of 29 rows
python build/a22_mutations.py     -> SIX mutations: 18 / 18 / 24 / 24 / 27 / 24, every one AGREEing with
                                     a DERIVED prediction ; control 0
python tools/port_code_proto.py   -> 73 = 73 + 0 ; call sites 29 = 18 + 11 (UNCHANGED shape)
python tools/port_defsym.py       -> 642 = 397 + 242 + 3      (UNCHANGED - no data move)
python tools/port_chain.py        -> closure 173 -> 172 bodies ; 74 876 -> 74 848 PPC bytes (-28)
python tools/port_build.py --be   -> 989/989, 9 excluded       (UNCHANGED)
python tools/port_host_names.py   -> CHECK: PASS
python tools/port_native_link.py --run   -> LINKED, 180 stubs, exit 0
python tools/port_boot_order.py   -> READY 165 / BLOCKED 15    (UNCHANGED - (OOOOO) an ELEVENTH time)
python tools/port_code_price.py   -> 181 = 180 + 1             (UNCHANGED - it is not one of the 181)
```

### 56.1 THE ANSWER IS SIX WORDS, SO THE CENSUS HAD TO LEARN A NEW SHAPE

Every kind before this one had exactly one answer: a return word, or a word the body wrote, or a log
digest. `fn_80615700` writes **six** words into one 24-byte window, returns nothing (the retail leaves
`r3` unread), and its six stores are identical except for the displacement and the FPR. So the report
arm prints **fifteen fields** - `sd=`, the six arguments `a=..f=`, the six stored words `w0=..w5=`, and
the two boundary words `lo=`/`hi=` - with the inputs first and the answers last so a third reading can
work left to right without the lattice.

The **two boundary words are not decoration**: `stfs` is a four-byte store, so `obj+0x0C` and
`obj+0x28` are simultaneously the store's EXTENT proof and the address proof, exactly as AP-GO's and
AP-GP's poisons were. The test states it directly with an all-ones last argument: `+0x24` becomes
`0xFFFFFFFF` and `+0x28` keeps its poison.

### 56.2 (FFFFFF): THE ORACLE IS ALSO AN INPUT DOMAIN, AND A SIGNALLING NaN IS OUTSIDE IT

`cpu.h` models the FPR file as `f64 fpr[32]`, and every `stfs` model in `port/code/oracle_ref.c` spells
the store as `bits_of_f32((f32)c->fpr[n])`. That round trip is exact for every value the case plants -
**MEASURED**, not assumed: `+0.0`, `-0.0`, `+INF`, `-INF`, a qNaN with a payload, and the smallest
denormal all survive it unchanged. It is **not** exact for a signalling NaN: on x86-64 the d2s
conversion quietens it, and `0x7F800001` comes back as `0x7FC00001` (measured with a two-line program
before the case was written).

**So an sNaN cannot be a case input.** The port copies bits (`tls_bef32_st` assembles and stores four
bytes), the oracle converts, and planting an sNaN would make the comparison measure **the model's
conversion** against the body's store - a model difference wearing a body difference's clothes. The
specials cell therefore carries a **qNaN with payload 1** (`0x7FC00001`, which round-trips) and the
**smallest denormal** (`0x01010101`, which round-trips and is byte-palindromic, so it is also a
witness the host-endian mutation cannot see). The trap is not about this body: it is about the
instrument, and it applies to every future kind whose input is a float.

### 56.3 THE BLINDNESS SETS ARE ONE PREDICATE, STATED TWICE

The lattice is **five argument patterns x two seeds** = 10 cells over the 29 ordinals kind 68 gets
(`2 048 / 69`), and each pattern exists to be blind to one class of error: `distinct` (blind to
nothing), `specials` (the -0.0 and the qNaN separate bit-copy from arithmetic), `pairs equal`,
`triples equal`, `all six zero`. The seed half is what witnesses a dropped store: `sd = 0` puts
`0x5A5A5A5A` in all six slots (a word no argument can produce), `sd = 1` puts ZERO everywhere - the
coincidence row, where a dropped store of a `+0.0` argument leaves the same word behind.

The shape census prints the blindness sets it DERIVES from a restatement of that table:

```
kind 68 rows on which a VALUE-level error is invisible (all six arguments equal): 5 of 29
kind 68 rows on which a HOST-ENDIAN store is invisible (all six byte-palindromic): 5 of 29
kind 68 rows on which the TRIPLE swap is invisible ((a,b,c) == (d,e,f)): 11 of 29
kind 68 rows on which the a0/a1 swap is invisible (a == b): 11 of 29
kind 68 rows on which a DROPPED first store is invisible (a == the seed): 5 of 29 ; and a
DROPPED last store (f == the seed): 2 of 29
```

and the mutation suite prints the **complement** of the same predicate as its prediction: 29 - 11 = 18,
29 - 11 = 18, 29 - 5 = 24, 29 - 5 = 24, 29 - 2 = 27, 29 - 5 = 24 - which is exactly what it measured.
That is (VVVVV) applied rather than quoted: **the rows an invariant must excuse are the rows a mutation
cannot see**, and here the same predicate is written twice, from opposite sides, by two instruments that
share no code. A drift between the 18/18/24/24/27/24 and the 11/11/5/5/2/5 is a defect in one of them.

**(IIIII) COLLECTED AGAIN, AND THIS TIME IT MOVED EVERY OLD KIND'S CENSUS.** `TLS_CASE_KINDS` 68 -> 69
moved every kind's ordinal count from 30 to 29 with NO hand edit: kinds 63/64/65/66/67 now print
`answer census {0: 17, ...}` where AP-GV printed `{0: 18, ...}`, and their "wrong displacement visible"
line moved `14 of 30` -> `14 of 29`. Nothing regressed - the formulas divide by the constant - and the
fixture table had to be re-emitted (`--write-fixtures`, (PPPPP)), which is the batch's one mechanical
step: TLS_CASE_KINDS changed, so every fixture INDEX points at a different case.

### 56.4 WHAT MOVED, WHAT WAS REFUSED, WHAT WAS NOT PLACED, WHAT WAS INTRODUCED

**MOVED**: units 33 -> **34**; checks 784 -> **793**; `port_code_check` **2048 / differing 0 over 69
kinds**; the census PASS with kind 68's block **above the verdict**; proto **73 = 73 + 0**; the closure
**173 -> 172** bodies and **74 876 -> 74 848** PPC bytes (-28, the body's own size).

**UNMOVED AND SAID SO**: the link (**181 / CALLED 180 / RESOLVED 65 / NEWLY 17**); the data layer
(**642**, no data move - the body has no data reference at all); the boot-order census (**READY 165 /
BLOCKED 15**, (OOOOO) an ELEVENTH time); `port_build --be` (989/989); host names; the native link's 180
stubs; `--entry`'s halt; `port_code_price`'s 181 = 180 + 1 (the body is reached from `asm` blocks only,
so it was never one of the 181); the proto call sites (29 = 18 + 11 - a FIFTH invertible `(void)`
declaration, no call site anywhere outside an `asm` block).

**REFUSED**: **an sNaN in the specials cell** (56.2 - the oracle's `f64` FPR quietens it, so the row
would measure the model); **a name** (the symbol map calls it `fn_80615700` at line 14287; the six
offsets `0x10..0x24` match the GX light object's `a0,a1,a2,k0,k1,k2` slots and the neighbouring symbols
are `GXInitLightDistAttn`/`GXInitLightSpot`/`GXInitLightObj`, but that is an observation about the
layout, not a name the retail gives this body, so the layer keeps the `fn_` name exactly as it did for
every other unnamed body); **a fixture row for kind 68** (fifteen named fields including a 24-byte
window whose ANSWER is the window - `fixture.bits[16]` cannot describe it, and the skip list in
`port_code_check.py` now says so); **a second body in the same unit** - `GXInitLightDistAttn` (36 B,
0x80615D20) and `fn_80478198` (32 B) are priced and named as next, and landing three bodies in one batch
would have had the pair's proof and this one's in one untested step.

**PLACED**: nothing. **NOT PLACED**: the 11 data words `atn_Model_updateAnimation` itself reads -
unchanged, and that body still reads **69 `bl`s to 25 DIRECT targets: 12 native / 0 in the gap / 13
NEITHER, i.e. UNMOVED** - this batch's body is not one of the root's 25, the chain reached it at
**depth 4** - with 9 indirect sites and 11 unplaced words.

**INTRODUCED**: `fn_80615700` in `port/code/gx_light.c` (the 34th unit); **kind 68**
(`TLS_CASE_LIGHTATTN`, 69 kinds) with its five-pattern/two-seed lattice, its write arm (the
twenty-ninth "above every range arm" arm) and its fifteen-field report arm; `build/a22_third.py` and
`build/a22_mutations.py` (in `build/`, which is gitignored, like their twenty-one predecessors); the
kind-68 census block and the `PAT68`/`bswap32` helpers in the a6 census; `test_gx_light_attn` (9
checks); the re-emitted fixture table; the header prototype.

**No runner byte moved** - nothing under `recomp/` or `port/native/` was touched and no `src/` file was
edited - so **no gate is owed**: binary `A305A6E7...`, manifests `21DD1C9A...`, `0 of 2 259` rows,
reconcile 2 887, and the control was not run (the unused tag is `base_next74`).

## 57. AP-GX (BATCH 48): TWO LEVELS AT TWO DIFFERENT DISPLACEMENTS - and the order is the trap

`fn_80478198` (retail **0x80478198**, `size:0x20` = **32 B**, **8 instructions**,
`src/game_event_cutscene_cam.c:846`), the **fifth body in `port/code/event_cutscene_cam.c`**:
`lwz r3, 4(r3)` / `cmpwi r3, 0` / `beq` / **`lwz r3, 84(r3)`** / **`lwz r3, 44(r3)`** / `blr`, with
`li r3, 0` on the null arm. The second load's **base is the first load's result**, so the word at
`payload+0x54` is a pointer and the answer is that object's `+0x2C` word.

```
python tools/port_platform.py     -> 5/5 + 34/34 units (a FIFTH body in an existing unit)
                                     91 + 49 + 802 passed (was 793: +9 test_event_cam_ptr)
                                     link 181 distinct, CALLED 180 = A176 + B1 + C2 + D1  (UNMOVED)
python tools/port_code_check.py   -> 2048 ; differing: 0      (70 kinds, was 69)
python build/a6_shape.py          -> SHAPE CENSUS: PASS, kind 69 16 of 16 (v, dec, nul) cells
python build/asm_diff.py          -> src vs retail: 8 = 8 instructions / 32 bytes, DIFFERENCES 0
python tools/cite_diff.py         -> 8 in range, 0 uncited
python build/a23_third.py         -> THIRD READING (kind 69): 58 compared, 0 mismatched, 16 of 16 cells;
                                     derives BOTH displacements and asserts D1 > D2 (0x54 then 0x2C);
                                     sensitivities 14 / 16 / 16 / 12 / 12 / 16 of 29 rows
python build/a23_mutations.py     -> SIX mutations: 14 / 16 / 16 / 12 / 12 / 16, all AGREE ; control 0
python tools/port_code_proto.py   -> 74 = 74 + 0 ; call sites 29 = 18 + 11 (UNCHANGED shape)
python tools/port_defsym.py       -> 642 = 397 + 242 + 3      (UNCHANGED - no data move)
python tools/port_chain.py        -> closure 172 -> 171 bodies ; 74 848 -> 74 816 PPC bytes (-32)
python tools/port_build.py --be   -> 989/989, 9 excluded       (UNCHANGED)
python tools/port_host_names.py   -> CHECK: PASS
python tools/port_native_link.py --run   -> LINKED, 180 stubs, exit 0
python tools/port_boot_order.py   -> READY 165 / BLOCKED 15    (UNCHANGED - (OOOOO) a TWELFTH time)
python tools/port_code_price.py   -> 181 = 180 + 1             (UNCHANGED)
```

### 57.1 THE FIRST DISPLACEMENT IS THE LARGER ONE, AND THAT IS THE WHOLE TRAP

`0x54` at level 1 and `0x2C` at level 2: **the numbers DESCEND with depth**, so a reader who assumes
"the payload's field is the small one" derives the pair backwards. The four errors this body can
have are all about the pair, and each has a different witness:

| error | answers | invisible where |
|---|---|---|
| `+0x54` read at BOTH levels (the same displacement twice) | the `d=` decoy at `inner+0x54` | `d == v` - the `dec = 1, v = 0` cell - and every null row: **15 of 29** |
| the pair SWAPPED (`payload+0x2C`, then `that+0x54`) | the `INNER2` object's `+0x54` word | the null rows only: **13 of 29** |
| the second dereference DROPPED | the `INNER` pointer word | the null rows only: **13 of 29** |
| the guard ALWAYS TAKEN | 0 | the null rows **and** the non-null `v = 0` rows: **17 of 29** |

Those four numbers are what the shape census prints, and the mutation suite prints their
**complements** as its predictions - **14 / 16 / 16 / 12** - written by an instrument that shares no
code with the census. That is (VVVVV) again, and it is why the two are run in the same batch.

**THE SWAP DECOY MUST BE A VALID GUEST POINTER.** `payload+0x2C` holds the address of a second case
object (`INNER2`), not an arbitrary word, because the swap mutation DEREFERENCES it: a decoy of
`0x11111111` would fault the probe, and the mutation would be a harness failure rather than a
measured difference. That is AP-GU's refusal ("a mutation for the guard DROPPED: it dereferences a
null guest pointer and faults the probe") arriving through the case generator instead of the suite,
and it is the rule: **a decoy that a mutation will dereference has to be a pointer the guest could
really hold.**

### 57.2 THE FIFTH BODY IN ONE UNIT, AND (AAAAAA) APPLIED RATHER THAN RE-DISCOVERED

Three of the five bodies in this unit share their first three instructions verbatim (`lwz r3, 4(r3)`
/ `cmpwi r3, 0` / `beq`) and two of them share the `if (r3 == 0u)` line. So the mutation suite's
anchors are **the whole cited block** - `@0x80478198` through `@0x804781B4` - and not a line: after
AP-GS, AP-GR and AP-GV fired (AAAAAA) three times between them, a batch that adds a FIFTH
seven-instruction body to this file has no excuse for a text-keyed anchor without its citation. The
`count(old) != 1` guard is what would turn a stale anchor into a printed SKIP, and in this batch it
was not needed - stated because "the guard did not fire" is only evidence when the suite says so.

### 57.3 A FINDING THAT DECIDES THE NEXT SLICE: THE TWO NAME TABLES DISAGREE AT 0x80615D20

Pricing the next named candidate (`GXInitLightDistAttn`, 36 B, `0x80615D20`) turned up a fact worth
more than the body:

```
config/symbols.txt   14297: GXInitLightDistAttn = .text:0x80615D20; // type:function size:0x24
build/symbols.map    80615D20 00000024 fn_80615D20
the retail            805D8638  bl 0x80615D20      (the caller has `li r3, 0x1` immediately before)
```

and the body there is `lwz r4, 376(r2)` (`__GXData`) / `lwz r0, 596(r4)` / `rlwimi r0,r3,4,25,27` /
`stw` / `lwz r0, 1532(r4)` / `oris` `0x0100` / `ori` `0x0004` / `stw` / `blr` - a two-field GX state
setter that takes ONE integer. The SDK's `GXInitLightDistAttn` takes a light-object pointer and two
floats.**The retail's OWN call sites settle it: 71 `bl` sites across the tree, all of them passing a
small integer in r3 (`li r3, 0x1` is typical) and nothing in f1..f3.** So the name in
`config/symbols.txt` is not a description of this body, and **the address is not in doubt** (the
retail's branch encodes it) - only the name is.

That is **(GGGGGG): a name from one table is not the other table's name, and the CALL SITES are the
evidence** - a 4-argument SDK API called with `li r3, 1` and no floats is a contradiction, and the
contradiction is the finding. The next batch that lands `0x80615D20` must therefore say WHICH name it
uses and why (this record's view: the tree's vocabulary is the layer's vocabulary, so the symbol stays
`GXInitLightDistAttn` and the record states that the mechanism is a 3-bit field insert at `+0x254`
plus a 2-bit OR at `+0x5FC`, with the SDK reading unsupported by the code). It has NOT been landed.

### 57.4 WHAT MOVED, WHAT WAS REFUSED, WHAT WAS NOT PLACED, WHAT WAS INTRODUCED

**MOVED**: checks 793 -> **802**; `port_code_check` **2048 / differing 0 over 70 kinds**; census PASS
with kind 69's block above the verdict; proto **74 = 74 + 0**; the closure **172 -> 171** bodies and
**74 848 -> 74 816** PPC bytes (-32, the body's own size).

**UNMOVED AND SAID SO**: units (**34** - a fifth body in an existing unit); the link (**181 / CALLED
180 / RESOLVED 65 / NEWLY 17**); the data layer (**642** - the body has no data reference); the
boot-order census (**READY 165 / BLOCKED 15**, (OOOOO) a TWELFTH time); `port_build --be` (989/989);
host names; the native link's 180 stubs; `--entry`'s halt; `port_code_price`'s 181 = 180 + 1.

**REFUSED**: a decoy at `payload+0x2C` that is not a mapped pointer (a swap mutation would fault, so
the decoy is the `INNER2` object); a `+0x54`-at-both-levels test that does not also plant the decoy
(the two answers coincide exactly when the decoy is 0 and `v` is 0); a name change (both tables agree
on `fn_80478198`, so there is nothing to decide).

**PLACED**: nothing. **NOT PLACED**: the 11 data words `atn_Model_updateAnimation` itself reads.

**INTRODUCED**: `fn_80478198` in `port/code/event_cutscene_cam.c`; **kind 69** (`TLS_CASE_CAMPTR`,
70 kinds) with its four-object case block (the handle, the payload, `INNER` and the `INNER2` swap
decoy), its write arm (the thirtieth "above every range arm" arm) and its three-field report arm;
`build/a23_third.py` and `build/a23_mutations.py`; the kind-69 census block; `test_event_cam_ptr`
(9 checks); the re-emitted fixture table; the header prototype; and **the (GGGGGG) finding** about
`0x80615D20`'s two names.

**No runner byte moved** - nothing under `recomp/` or `port/native/` was touched and no `src/` file was
edited - so **no gate is owed**: binary `A305A6E7...`, manifests `21DD1C9A...`, `0 of 2 259` rows,
reconcile 2 887, and the control was not run (the unused tag is `base_next74`).

## 58. AP-GY (BATCH 49): TWO GX STATE FIELDS IN ONE BODY - and the brief's own formula was the trap

`GXInitLightDistAttn` (retail **0x80615D20**, `size:0x24` = **36 B**, **9 instructions**,
`src/GXLight.c:519`), the **second body in `port/code/gx_light.c`**:

```
0x80615D20  lwz    r4, __GXData        ; r4 = *(u32 *)0x80888718
0x80615D24  lwz    r0, 0x254(r4)
0x80615D28  rlwimi r0, r3, 4, 25, 27
0x80615D2C  stw    r0, 0x254(r4)
0x80615D30  lwz    r0, 0x5fc(r4)
0x80615D34  oris   r0, r0, 0x100       ; |= 0x01000000
0x80615D38  ori    r0, r0, 0x4         ; |= 0x00000004
0x80615D3C  stw    r0, 0x5fc(r4)
0x80615D40  blr
```

```
python tools/port_platform.py     -> 5/5 + 34/34 units (a SECOND body in an existing unit)
                                     91 + 49 + 817 passed (was 802: +15 test_gx_light_dist)
                                     link 181 distinct, CALLED 180 = A176 + B1 + C2 + D1  (UNMOVED)
python tools/port_code_check.py   -> 2048 ; differing: 0      (71 kinds, was 70)
python build/a6_shape.py          -> SHAPE CENSUS: PASS, kind 70 28 of 28 (pat, s1, s2) cells
python build/asm_diff.py          -> src vs retail: 9 = 9 instructions / 36 bytes, DIFFERENCES 1
                                     and the one is a SPELLING (`__GXData` vs `376(r2)`) - see 58.1
python tools/cite_diff.py         -> 9 in range, 0 uncited
python build/a24_third.py         -> THIRD READING (kind 70): 56 compared, 0 mismatched, 28 of 28
                                     cells; derives the DESTINATION mask from MB/ME and the SOURCE
                                     mask by rotating it back by SH; sensitivities 20 / 20 / 22 /
                                     10 / 14 / 14 of 28 rows
python build/a24_mutations.py     -> SIX mutations: 20 / 20 / 22 / 10 / 14 / 14, all AGREE ; control 0
python build/a24_callers.py       -> 71 `bl` sites to 0x80615D20 ; 0 of them load f1..f3 before it
python build/a24_callers_r3.py    -> their r3 literals: 0 x24, 1 x43 ; 67 of 67 in 0..7, none outside
python tools/port_code_proto.py   -> 75 = 75 + 0 ; call sites 29 = 18 + 11 (UNCHANGED shape)
python tools/port_chain.py        -> closure 171 -> 170 bodies ; 74 816 -> 74 780 PPC bytes (-36)
python tools/port_build.py --be   -> 989/989, 9 excluded       (UNCHANGED)
python tools/port_host_names.py   -> CHECK: PASS
python tools/port_native_link.py --run   -> LINKED, 180 stubs, exit 0
python tools/port_boot_order.py   -> READY 165 / BLOCKED 15    (UNCHANGED - (OOOOO) a THIRTEENTH time)
python tools/port_code_price.py   -> 181 = 180 + 1             (UNCHANGED)
```

### 58.1 THE BRIEF'S FORMULA WAS WRONG, AND THE TWO-READING DISCIPLINE IS WHAT CAUGHT IT

The brief for this batch - and AP-GX's own commit message - stated the body as

```
w = (w & ~0x70) | ((r3 & 0x700) >> 4)        "the source bits are r3's 21..23"
```

and it is **a different function**. `rlwimi rA,rS,SH,MB,ME` rotates `rS` left by SH and inserts
**bits MB..ME of the ROTATED word** into `rA`. The mask's numbers are **PPC/MSB-first**: 25..27 is
value mask `0x70`. A LEFT rotate by 4 moves value bit `v` to `v+4`, so destination value bits 6,5,4
are filled from source value bits 2,1,0 - the argument's **LOW THREE BITS** (PPC 29..31).
Equivalently, in PPC numbering a left rotate by SH maps source bit `n` to `n-SH`, so destination
`25..27` comes from source **`29..31`**: the numbers **ADD** SH, they do not subtract it. The brief
subtracted.

**Three instruments agree with the definition, and none of them is the port's expression:**

| instrument | what it says |
|---|---|
| the ORACLE (`port/code/oracle_ref.c`) | `(r0 & ~0x70) \| (o_rotl32(sel, 4) & 0x70)` - the instruction by its definition |
| the EMITTER (`tools/port_emit_pieces.py:1299`) | `rot = tls_rotl32(src, SH)`; `dst = (dst & ~mask) \| (rot & mask)` |
| the RETAIL'S CALLERS | 71 `bl` sites; **67 of 67 literals are 0 or 1, none outside 0..7** |

The first version of the port carried the brief's fold, and `port_code_check` printed differing rows
(the captured tail began with lattice patterns 6, 1, 2 and 3). **The mutation suite's M1 is now exactly
that first version**, so the size of the error is measured rather than remembered: **20 of 28 rows**.
And the callers make the reading impossible to defend on other grounds - a field fed value bits 8..10
would need `0x100`/`0x200`/`0x400` at every site, and every one of the 67 literals is `0` or `1`.

**(YYYYY) IS THEREFORE SHARPER THAN IT WAS WRITTEN.** The trap said "the instrument expands a mnemonic
by its definition while a person reads it by its name". True - but the brief applied it to the wrong
pair of numbers: it correctly said the mask's bits name the DESTINATION, then derived the source by
moving the mask's numbers down by SH, which is what you get if you treat an MSB-first bit index as an
LSB-first value index. The rule the layer should carry: **read the mnemonic by its definition, and
then check the derivation against the CALL SITES**, because a wrong fold is a plausible function that
compiles, runs, and produces an answer on every row.

### 58.2 THE NAME IS DECIDED IN WRITING (GGGGGG)

Two tables disagree about this address and only about the name:

```
config/symbols.txt   14297: GXInitLightDistAttn = .text:0x80615D20; // type:function size:0x24
build/symbols.map    80615D20 00000024 fn_80615D20
```

The SDK's `GXInitLightDistAttn(lt_obj, ref_dist, ref_brightness, dist_func)` takes a light-object
pointer and **two floats**. This body cannot be that function, and the reason is not a reading of the
call sites but the instruction set: **it contains no FPR access at all** - no `lfs`, no `lfd`, no
floating-point arithmetic - and a float cannot arrive through a GPR. The call sites agree
(`build/a24_callers.py`: **0 of 71** load f1..f3 in the four words before the call; `li r3, 1` at
`0x805D8634` then `bl 0x80615D20` at `0x805D8638` is typical).

**Decision: the symbol stays `GXInitLightDistAttn`.** The tree's vocabulary is the layer's vocabulary
(the same decision `runtime_clampDouble` records against its own `fn_` name in `build/symbols.map`),
the address is certain, and the record states what the CODE does - a 3-bit field insert at `+0x254`
from the argument's low three bits, plus a 2-bit OR at `+0x5FC` - with the SDK's four-argument reading
recorded as unsupported. `port_code_proto` censuses **24 `(void)` declarations in the tree, all
INERT** (their call sites are `bl`s inside `asm` bodies that `port_split.py` stripped), so no tree
declaration is rewritten and the identity reads **75 = 75 + 0**.

The symbol is **not in the link's 181**: every call site is inside a stripped `asm` body, so
implementing it moves `port_code_proto`'s identity and nothing in the link, exactly as AP-GW's body
did. `port_code_price` stays `181 = 180 + 1`; the data layer does not move (the body's ONE data
reference, `__GXData`, has been placed since AP-EX: `port_body_price` reads 1 site / 1 distinct / 0
not placed) and **no `defsym` line was added**.

### 58.3 THE LATTICE: EVERY CELL IS LOAD-BEARING, AND THE TWO WRONG FOLDS MISS DIFFERENT ROWS

`7` argument patterns x `2` seeds at `+0x254` x `2` seeds at `+0x5FC` = **28 cells**, which is
exactly the ordinal count kind 70 gets (`2 048 / 71` leaves 28 for every kind from 18 up), so every
cell is visited exactly once and the census prints **28 of 28**.

| idx | argument | `Fc = arg & 7` | `P = (arg>>8)&7` | `M = (arg>>4)&7` | why it exists |
|---|---|---|---|---|---|
| 0 | `00000000` | 0 | 0 | 0 | the coincidence: every reading answers 0 |
| 1 | `00000001` | 1 | 0 | 0 | the field's LOW bit alone (word bit 4 = 0x10) |
| 2 | `00000002` | 2 | 0 | 0 | the field's MIDDLE bit alone (0x20) |
| 3 | `00000004` | 4 | 0 | 0 | the field's HIGH bit alone (0x40) |
| 4 | `00000007` | 7 | 0 | 0 | all three bits; with `s1 = 0xA5A5A5A5` it restores the seed |
| 5 | `00000100` | 0 | **1** | 0 | the brief's fold (PPC 21..23) answers 0x10 here |
| 6 | `00000010` | 0 | 0 | **1** | the mask's bits read from the argument answer 0x10 here |

The two seed axes carry the coincidences, one each, and they are **different coincidences**:
`s1 = 0xA5A5A5A5` with argument 2 writes the field back to the value it already had, so the word is
unchanged and an OR-instead-of-insert is invisible there; `s2 = 0xA5A5A5A5` **already holds both OR'd
bits**, so the correct answer is the seed and an assignment or a mis-shifted `oris` is invisible
there. That is why the `s2` axis is not symmetric decoration: each of its two values is the blind half
of a different mutation.

**The blindness sets, from the census: 8 / 8 / 6 / 18 / 14 / 14 of 28 rows.** The mutation suite
prints their **complements - 20 / 20 / 22 / 10 / 14 / 14** - from an instrument that shares no code
with the census, and every prediction AGREED. The census also **asserts that the two wrong folds are
blind on different ROWS** (`{0,6,7,13,14,20,21,27}` vs `{0,5,7,12,14,19,21,26}`), not merely the same
number of them - which is how a reader can tell two mutations from one stated twice. That is (VVVVV)
applied: two independent statements of one predicate, from opposite sides.

| mutation | rows differing (measured = derived) |
|---|---|
| M1 the source field taken as PPC 21..23 (**the brief's reading**) | 20 |
| M2 the mask's numbers used as SOURCE positions | 20 |
| M3 the field placed ONE BIT HIGH (mask 0xE0, shift 5) | 22 |
| M4 an OR instead of the insert | 10 |
| M5 the second field ASSIGNED instead of OR'd into | 14 |
| M6 the `oris` immediate used without its 16-bit shift | 14 |

**REFUSED, and named:** a mutation for `<<` versus `rotl`. For SH = 4 and mask `0x70` the rotate's
wrap contributes nothing to the masked field (`rotl(x,4) & 0x70 == (x & 7) << 4`), so the two are the
**same function** and a mutation for it would be invisible on every row - a difference with no
observable, which (VVVVV) says cannot be measured. Also refused: a store-ORDER mutation (the two fields
do not overlap and the report reads final state, so order is not observable), a fixture row for kind
70 (two fields `0x3A8` apart cannot be one sixteen-word window), and a second body in this batch.

### 58.4 WHAT MOVED, WHAT WAS REFUSED, WHAT WAS NOT PLACED, WHAT WAS INTRODUCED

**MOVED**: checks 802 -> **817** (+15 `test_gx_light_dist`); `port_code_check` **2048 / differing 0
over 71 kinds**; census PASS with kind 70's block **above** the verdict, 28 of 28 cells and six
blindness sets; proto **74 -> 75** (`75 = 75 + 0`); the closure **171 -> 170** bodies and
**74 816 -> 74 780** PPC bytes (-36, the body's own size). **(IIIII) AGAIN**: `TLS_CASE_KINDS` 70 -> 71
moved every kind's ordinal count from 29 to 28 with no hand edit (kinds 63..67 now print
`{0: 16, ...}` where AP-GX printed `{0: 17, ...}`; kind 69's four blindness lines moved
15/13/13/17 -> 14/12/16/12), and the fixture table was re-emitted with `--write-fixtures` (PPPPP)
because every fixture INDEX moved. Kind 70 was **added to that table's skip list** in the same edit -
the first emission gave it three fixture rows it cannot honour.

**UNMOVED AND SAID SO**: units (**34** - a second body in an existing unit); the link (**181 /
CALLED 180 / RESOLVED 65 / NEWLY 17**) - the symbol was never in it; the boot-order census (**READY
165 / BLOCKED 15**, (OOOOO) a THIRTEENTH time); `port_build --be` (**989/989**, 9 excluded); host
names; the native link's 180 stubs and `run exit 0`; `--entry`'s halt at `__init_cpp_exceptions`;
`port_code_price` **181 = 180 + 1**; and the data layer - the body's ONE data reference is `__GXData`,
already placed, with **no `defsym` line added**. The record does **not** quote the `642 = 397 + 242 +
3` census: its exact argv was not recovered this session (`--from build/link_undefined_platform.txt`
alone reads 568, and with `build/link_undefined.txt` 641), and quoting an unreproduced number is the
thing this layer avoids. The defensible measurement is the body's own: **1 data site, 1 distinct, 0
not placed**.

**REFUSED**: a `<<`-versus-`rotl` mutation (same function here - see 58.3); a store-order mutation (no
observable); a fixture row for kind 70; a second body in the batch (`mem_realloc` 440 B and
`fn_806159A0` 28 B are priced and named as next, but landing two proofs in one untested step is what
AP-GW refused and this batch keeps refusing); and **a name change** - the name is decided, not changed
(58.2).

**PLACED**: nothing. **NOT PLACED**: the 11 data words `atn_Model_updateAnimation` itself reads -
unchanged.

**INTRODUCED**: `GXInitLightDistAttn` in `port/code/gx_light.c` (the unit's second body) with the
derivation and the name decision written into its banner; **kind 70** (`TLS_CASE_GXLDIST`, 71 kinds)
with its 7 x 2 x 2 lattice, its write arm (**the thirty-first "above every range arm" arm**) and its
ten-field report arm; `o_fn_80615D20` in `oracle_ref.c` and its driver arm; `test_gx_light_dist`
(15 checks); `build/a24_third.py`, `build/a24_mutations.py`, `build/a24_callers.py`,
`build/a24_callers_r3.py` and `build/a24_lattice.py` (all in `build/`, which `.gitignore` covers);
the kind-70 census block and its parse block in `build/a6_shape.py`; the re-emitted fixture table and
the skip-list edit in `tools/port_code_check.py`; the header prototype.

**No runner byte moved** - nothing under `recomp/` or `port/native/` was touched and no `src/` file
was edited - so **no gate is owed**: binary `A305A6E7...`, manifests `21DD1C9A...`, `0 of 2 259` rows,
reconcile 2 887, and the control was not run (the unused tag is `base_next74`).

## 59. AP-GZ (BATCH 50): THREE NEGATED FLOATS - the first body whose answer is a COMPUTED float

`fn_806159A0` (retail **0x806159A0**, `size:0x1C` = **28 B**, **7 instructions**, `src/GXLight.c:260`),
the **third body in `port/code/gx_light.c`**:

```
0x806159A0  fneg  f4, f1
0x806159A4  fneg  f1, f2
0x806159A8  fneg  f0, f3
0x806159AC  stfs  f4, 52(r3)     ; obj+0x34 = -f1
0x806159B0  stfs  f1, 56(r3)     ; obj+0x38 = -f2
0x806159B4  stfs  f0, 60(r3)     ; obj+0x3C = -f3
0x806159B8  blr
```

```
python tools/port_platform.py     -> 5/5 + 34/34 units (a THIRD body in an existing unit)
                                     91 + 49 + 827 passed (was 817: +10 test_gx_light_neg)
                                     link 181 distinct, CALLED 180 = A176 + B1 + C2 + D1  (UNMOVED)
python tools/port_code_check.py   -> 2048 ; differing: 0      (72 kinds, was 71)
python build/a6_shape.py          -> SHAPE CENSUS: PASS, kind 71 10 of 10 (pat, sd) cells
python build/asm_diff.py          -> src vs retail: 7 = 7 instructions / 28 bytes, DIFFERENCES 0
python tools/cite_diff.py         -> 7 in range, 0 uncited
python build/a25_third.py         -> THIRD READING (kind 71): 56 compared, 0 mismatched, 10 of 10
                                     cells; derives the slot<-FPR mapping by REGISTER DATAFLOW and
                                     asserts the operation is a SIGN-BIT flip; sensitivities 28 / 11
                                     / 12 / 25 / 18 / 22 of 28 rows
python build/a25_mutations.py     -> SIX mutations: 28 / 11 / 12 / 25 / 18 / 22, all AGREE ; control 0
python build/a25_neg.c            -> MEASURED: `-a` is the sign flip for all 8 inputs ; `0.0f - a`
                                     differs on +0.0 and on a qNaN's sign, and QUIETENS an sNaN
python tools/port_code_proto.py   -> 76 = 76 + 0 ; call sites 29 = 18 + 11 (UNCHANGED shape)
python tools/port_chain.py        -> closure 170 -> 169 bodies ; 74 780 -> 74 752 PPC bytes (-28)
python tools/port_build.py --be   -> 989/989, 9 excluded       (UNCHANGED)
python tools/port_host_names.py   -> CHECK: PASS
python tools/port_native_link.py --run   -> LINKED, 180 stubs, exit 0
python tools/port_boot_order.py   -> READY 165 / BLOCKED 15    (UNCHANGED - (OOOOO) a FOURTEENTH time)
python tools/port_code_price.py   -> 181 = 180 + 1             (UNCHANGED)
```

`port_body_price.py` reads **28 B / 7 instructions, 0 callees, 0 indirect sites, 0 data references**,
so nothing is placed for this body and no `defsym` line was added. `asm_diff` reads a true
**DIFFERENCES 0** - unlike AP-GY's body, this one touches no `.sda21` word, so the spelling difference
that batch had to explain does not arise.

### 59.1 (IIIIII) A COMPUTED FLOAT'S ANSWER IS A PROPERTY OF THE HOST EXPRESSION - MEASURE IT

Every body landed so far either copied bits or did integer arithmetic. This one **computes**: `fneg`.
The layer's convention (`tls_bef32_st(p + 0x34u, -a)`) writes the natural C, and the natural C is only
correct if the host's `-a` means the hardware's sign flip. That is not a thing to assume - it is a
property of the compiler at the optimisation level - so `build/a25_neg.c` **printed the bits** of
`-a` and of `0.0f - a` for eight inputs before the case was written:

| input | `-a` | `0.0f - a` |
|---|---|---|
| `+0.0` | `80000000` (flip) | `00000000` - **differs** |
| `-0.0` | `00000000` (flip) | `00000000` - same |
| `1.0` | `BF800000` | `BF800000` - same |
| `+INF` / `-INF` | `FF800000` / `7F800000` | same |
| qNaN payload 1 | `FFC00001` (payload kept) | `7FC00001` - **sign not flipped** |
| sNaN payload 1 | `FF800001` (still signalling) | `7FC00001` - **QUIETENED** |
| smallest denormal | `80000001` | same |

So `-a` **is** the sign flip here (all eight), and the two readings differ on exactly the inputs a
specials cell exists to supply: `+0.0` and a qNaN's sign. That is why the case's pattern 1 is
`(+0.0, qNaN payload 1, -0.0)` in that order, and why M2 (`0.0f - a`) is invisible on 17 of 28 rows
instead of being an unmeasurable "arithmetic reading". The sNaN row is still refused, for the reason
AP-GW found and this table re-measures: the ORACLE puts the argument through a `f64` and back, and
that conversion quietens it - the port would flip it correctly and the row would compare the model's
conversion with the body's store.

**The second half of (IIIIII): a blindness set that is EMPTY is a CLAIM, not a lattice defect.** The
sign error is invisible on **0 of 28 rows** - `arg ^ 0x80000000 != arg` for every 32-bit word, so no
lattice of any size can witness it hiding. The two instruments therefore state it as a CHECKED claim:
the census asserts the set is exactly 0 (and would fail if a row ever hid it), and the third reading
asserts the same mutation's measured sensitivity is **28 of 28**. Printing "0 blind" and moving on
would be the shape AP-GQ warned about - a zero that is true for a reason nobody stated.

### 59.2 THE REGISTER SHUFFLE IS SCHEDULING, AND THE DATAFLOW IS WHAT PROVES IT

The retail negates in the order `f4 <- -f1`, `f1 <- -f2`, `f0 <- -f3` - the second `fneg` overwrites
the register the first one read - and then stores `f4`, `f1`, `f0` at **ascending** displacements. A
reader who matches the sequences positionally ("first `fneg` to first `stfs`") gets the same function
here; a reader who matches register numbers gets the same function too. Both are right, which is
exactly why neither is evidence: `build/a25_third.py` derives the mapping from a **register dataflow**
(`val[f4] = ('neg', f1)`; then `stfs f4, 52(r3)` names slot 52 with source `f1`) and PRINTS the derived
mapping (`+0x34<-f1, +0x38<-f2, +0x3C<-f3`), asserting it is ascending. A transcription that stored
`-f1` at `+0x3C` would be a different body, and M5 (the last two swapped, 18 of 28) and M3 (the first
two, 12 of 28) are that error in its two shapes. **The shuffle costs nothing and proves nothing - the
dataflow is what does.**

### 59.3 THE LATTICE, AND A SEED THAT IS AN ANSWER

`5` argument patterns x `2` seeds = **10 cells** over the 28 ordinals kind 71 gets (`2 048 / 72`), so
cells repeat 2 or 3 times and the census prints the multiplicities from the same formula the case uses.

| idx | a | b | c | what the pattern is FOR |
|---|---|---|---|---|
| 0 | `1.0` | `2.0` | `3.0` | three DISTINCT ordinary floats; the three answers are pairwise distinct |
| 1 | `+0.0` | qNaN(1) | `-0.0` | **the specials**: `+0.0` separates `fneg` from `0 - a`, `-0.0` is where `fabs` and `fneg` agree |
| 2 | `1.0` | `1.0` | `2.0` | `a == b` - the FIRST-TWO swap is blind here and only here |
| 3 | `pi` | `pi` | `pi` | all three equal - every permutation is blind |
| 4 | `+0.0` | `+0.0` | `+0.0` | all zero - and with `sd = 0` **the seed IS the answer** |

**THE SEED AXIS IS THE DESIGN POINT.** `sd = 0` plants `0x80000000` - which is `-0.0f`, i.e. **the
correct answer for a `+0.0` argument**. So the (all-zero, `sd = 0`) row is the one row on which a
DROPPED store leaves the right word behind, and it is the only nonempty blindness set among the five
proper mutations. Without it, "a dropped store" would be visible on every row and the lattice would
have nothing to say about it. `sd = 1` plants ZERO, the ordinary coincidence.

**The blindness sets: 0 / 17 / 16 / 3 / 10 / 6 of 28 rows.** The mutation suite prints their
**complements - 28 / 11 / 12 / 25 / 18 / 22** - and every prediction AGREED. The census also asserts
that **no two mutations share a blindness set**: three of them are permutations, and the patterns are
arranged so that `swap(a,b)` is blind on `{2,3,4}` (where `a == b` or all three are equal) while
`swap(b,c)` is blind on `{3,4}` only - so the two are told apart by WHICH rows they miss, not by how
many.

| mutation | rows differing (measured = derived) | blind |
|---|---|---|
| M1 the negation DROPPED | **28** | 0 - asserted as a claim |
| M2 `0.0f - a` instead of the sign flip | 11 | 17 (the patterns with no specials) |
| M3 the FIRST TWO arguments swapped | 12 | 16 |
| M4 the SECOND store dropped | 25 | 3 (all-zero with `sd = 0`) |
| M5 the LAST TWO arguments swapped | 18 | 10 |
| M6 the third store's MAGNITUDE (`fabs`) | 22 | 6 (the `-0.0` slot) |

**REFUSED, and named**: an sNaN cell (59.1 - the oracle would quieten it); a `<<`-style "the negation
applied twice" mutation (the identity function, invisible everywhere - a difference with no
observable); a mutation for the `f4`/`f1`/`f0` REGISTER NAMES (they are scheduling: the dataflow
mutations M3/M5 are the semantic version of the same error, and a register-renaming mutation would be
a no-op); and a fixture row for kind 71 (three answers plus two poisons are not one sixteen-word
window).

### 59.4 WHAT MOVED, WHAT WAS REFUSED, WHAT WAS NOT PLACED, WHAT WAS INTRODUCED

**MOVED**: checks 817 -> **827** (+10 `test_gx_light_neg`); `port_code_check` **2048 / differing 0 over
72 kinds**; census PASS with kind 71's block **above** the verdict, 10 of 10 cells and six blindness
sets; proto **75 -> 76** (`76 = 76 + 0`); the closure **170 -> 169** bodies and **74 780 -> 74 752**
PPC bytes (-28). **(IIIII) AGAIN**: `TLS_CASE_KINDS` 71 -> 72 moved the 29-row BOUNDARY from kind 60
to kind 32 with no hand edit - **MEASURED: exactly kinds 0..31 now carry 29 rows and the other 40 kinds
carry 28** (`k + 72*28 < 2048` is the condition, so 28 kinds lost their 29th ordinal) - while kind 70's
six blindness lines are **unchanged at 28 rows** because it already had 28, which is itself worth
saying: a kind's census only moves when the boundary crosses it, and assuming a shift is as wrong as
assuming there was none. The fixture table was re-emitted with `--write-fixtures` (PPPPP) because every
fixture INDEX moved; kind 71 was **added to that table's skip list** in the same edit.

**UNMOVED AND SAID SO**: units (**34** - a third body in an existing unit); the link (**181 / CALLED
180 / RESOLVED 65 / NEWLY 17**) - the symbol was never in it; the boot-order census (**READY 165 /
BLOCKED 15**, (OOOOO) a FOURTEENTH time); `port_build --be` (**989/989**, 9 excluded); host names; the
native link's 180 stubs and `run exit 0`; `--entry`'s halt; `port_code_price` **181 = 180 + 1**; and the
data layer - the body has **no data reference at all** (`port_body_price`: 0 sites), so nothing could
have moved and no `defsym` line was added.

**PLACED**: nothing. **NOT PLACED**: the 11 data words `atn_Model_updateAnimation` itself reads -
unchanged.

**INTRODUCED**: `fn_806159A0` in `port/code/gx_light.c` (the unit's third body) with the host
measurement recorded in its banner; **kind 71** (`TLS_CASE_GXNEG`, 72 kinds) with its 5 x 2 lattice, its
write arm (**the thirty-second "above every range arm" arm**) and its nine-field report arm;
`o_fn_806159A0` in `oracle_ref.c` and its driver arm; `test_gx_light_neg` (10 checks);
`build/a25_neg.c` (the host measurement), `build/a25_third.py` and `build/a25_mutations.py` (in
`build/`, which `.gitignore` covers); the kind-71 census and parse blocks in `build/a6_shape.py`; the
re-emitted fixture table and the skip-list edit in `tools/port_code_check.py`; the header prototype.

**No runner byte moved** - nothing under `recomp/` or `port/native/` was touched and no `src/` file was
edited - so **no gate is owed**: binary `A305A6E7...`, manifests `21DD1C9A...`, `0 of 2 259` rows,
reconcile 2 887, and the control was not run (the unused tag is `base_next74`).

## 60. AP-HA (BATCH 51): A SIX-BIT INSERT AT SH = 0 - and the two wrong folds are the correct function

`GXSetCurrentMtx` (retail **0x80618400**, `config/symbols.txt:14374` `size:0x20` = **32 B**, **8
instructions**, `src/GXTev.c:1089`), the **first body in `port/code/gx_tev.c`** - a **NEW unit**, the
**thirty-fifth**:

```
0x80618400  lwz    r4, __GXData        ; r4 = *(u32 *)0x80888718   (.sda21: 376(r2))
0x80618404  lwz    r0, 128(r4)
0x80618408  rlwimi r0, r3, 0, 26, 31   ; mask PPC 26..31 = 0x3F, SH = 0
0x8061840C  stw    r0, 128(r4)
0x80618410  lwz    r0, 1532(r4)
0x80618414  oris   r0, r0, 0x0400      ; |= 0x04000000
0x80618418  stw    r0, 1532(r4)
0x8061841C  blr
```

```
python tools/port_platform.py     -> 5/5 + 35/35 units (a NEW unit - the 35th)
                                     91 + 49 + 842 passed (was 827: +15 test_gx_current_mtx)
                                     link 181 distinct, CALLED 180 = A176 + B1 + C2 + D1  (UNMOVED)
python tools/port_code_check.py   -> 2048 ; differing: 0      (73 kinds, was 72)
python build/a6_shape.py          -> SHAPE CENSUS: PASS, kind 72 28 of 28 (pat, s1, s2) cells
python build/asm_diff.py          -> src vs retail: 8 = 8 instructions / 32 bytes, DIFFERENCES 1
                                     and the one is a SPELLING (`__GXData` vs `376(r2)`) - see 60.1
python tools/cite_diff.py         -> 8 in range, 0 uncited
python build/a26_third.py         -> THIRD READING (kind 72): 56 compared, 0 mismatched, 28 of 28
                                     cells; derives the DEST mask from MB/ME, the SOURCE mask by
                                     rotating it back by SH, and survives SH = 0; sensitivities
                                     14 / 24 / 12 / 14 / 14 / 24 of 28; both folds 0 of 56 (REFUSED)
python build/a26_mutations.py     -> SIX mutations: 14 / 24 / 12 / 14 / 14 / 24, all AGREE ; control 0
                                     ; TWO refusals printed with a prediction of 0 of 28
python build/a24_callers.py 0x80618400     -> 35 `bl` sites ; 35 of 35 load `li r3,` ; 0 load f1..f3
python build/a24_callers_r3.py 0x80618400  -> `li r3, 0` x35 ; nothing else (the field is NEVER nonzero)
python tools/port_code_proto.py   -> 77 = 77 + 0 ; call sites 29 = 18 + 11 (UNCHANGED shape)
python tools/port_chain.py        -> closure 169 -> 168 bodies ; 74 752 -> 74 720 PPC bytes (-32)
python tools/port_build.py --be   -> 989/989, 9 excluded       (UNCHANGED)
python tools/port_host_names.py   -> CHECK: PASS
python tools/port_native_link.py --run   -> LINKED, 180 stubs, exit 0 (source list 38 -> 39)
python tools/port_boot_order.py   -> READY 165 / BLOCKED 15    (UNCHANGED - (OOOOO) a FIFTEENTH time)
python tools/port_code_price.py   -> 181 = 180 + 1             (UNCHANGED)
```

`port_body_price.py` reads **32 B / 8 instructions, 0 callees, 0 indirect sites, 1 data reference**
(`__GXData`, placed since AP-EX: 1 site / 1 distinct / 0 not placed), so nothing was placed and no
`defsym` line was added. `asm_diff` reads **8 = 8 / 32 bytes with ONE difference**, and the one is the
`.sda21` spelling AP-GY's body also shows - the tree prints the symbol, the retail prints `376(r2)`.

### 60.1 THE SLICE WAS DECIDED BY THE OPERAND COUNT, AND THE SAME TEST DEFERS THE SIBLING

Both candidates were priced by the previous session at **32 B / 8 instructions / 0 callees / 1 placed
data word**, and both are the AP-GY shape one field wider. Three measurements chose between them, and
the third is the one that also settles the naming question the brief raised.

| | **A: 0x80618400** | B: 0x80617200 |
|---|---|---|
| the tree's own `asm` body | **YES** - `src/GXTev.c:1089`, named `GXSetCurrentMtx` | **YES** - `src/GXTexture.c:1088`, named `GXSetTexCoordScaleManually` (16 units declare it `(void)`) |
| retail `bl` sites | 35, **35 of 35 `li r3, 0`** | 45, 43 with a literal (35x0, 7x1, 1x3), 2 computed |
| `lfs`/`lfd` into f1..f3 before the call | 0 of 35 | 0 of 45 |
| registers the body actually reads | r3 only | r3 only |
| the SDK API of that name | `GXSetCurrentMtx(u32 id)` - **ONE integer**, a 6-bit matrix index | `GXSetTexCoordScaleManually(coord, enable, ss, ts)` - **FOUR arguments** |
| the rotate | `rlwimi r0,r3,0,26,31` - mask `0x3F`, **SH = 0, the degenerate case** | `rlwimi r0,r3,16,13,15` - mask PPC 13..15 = `0x00070000`, source mask `0x7` |
| the second field | `oris 0x0400` at `+0x5FC` (bit 26) | `ori 0x0006` at `+0x5FC` (**bits 1 and 2, one `ori`, no `oris`**) |
| `asm_diff` possible | yes (8 = 8, one spelling difference) | yes - the same shape |

**Decision: A**, and the discriminator is the OPERAND COUNT, which is the (GGGGGG) test applied to both
candidates at once. **B's name is contradicted by its own body**: `GXSetTexCoordScaleManually` takes
four arguments (a texcoord, an enable and two scales) and the body reads **one GPR** - no r4, no r5, no
r6 - exactly the contradiction AP-GY recorded at 0x80615D20, and a batch that lands it must write that
argument down rather than inherit it. **A's name is supported**: `GXSetCurrentMtx(u32 id)` takes one
integer, the field it writes is six bits wide (a matrix index 0..63) and all 35 call sites pass `li r3,
0` with nothing in f1..f3, so the SDK reading and the code agree. The second reason is the measurement
this batch wanted to make: **SH = 0 is the boundary where the third reading's `rotr(mask, SH)`
derivation degenerates** (60.2), and a transfer of that derivation to SH = 16 without having survived
SH = 0 would be a claim rather than a proof.

**AN ERROR IN THE FIRST DRAFT OF THIS SECTION, CORRECTED AND KEPT**: the first version of the table
above said B had *no* `asm` body anywhere in `src/` and therefore no first reading. That came from a
`Select-String` whose output was truncated at 30 matches - it never reached `src/GXTexture.c`, which
defines the body at line 1088. **The deletion of a fact from a search result is not evidence of the
fact's absence**, and the claim has been replaced by the two bodies' actual streams (A is
`GXTev.c:1089`, B is `GXTexture.c:1088`). The decision did not change - the operand count is the
discriminator either way - but the record would have been wrong about WHY, which is exactly what the
layer's two-reading discipline exists to prevent.

The name itself needed no argument beyond that measurement: `config/symbols.txt:14374` and the tree's
`asm` block agree on `GXSetCurrentMtx`, `build/symbols.map` says `fn_80618400`, and the layer keeps the
tree's vocabulary as it did for `runtime_clampDouble` and `GXInitLightDistAttn`. Unlike AP-GY, **the
SDK reading is SUPPORTED here**, so what the record has to state is the mechanism and not a refusal:
a 6-bit insert at `__GXData+0x80` from the argument's low six bits, plus value bit 26 OR'd into
`__GXData+0x5FC` (`matIdxA` and `dirtyState` in the SDK's own layout - an observation about the two
displacements, not a name for them). `port_code_proto` censuses **15 `(void)` declarations of the
symbol in the tree, all INERT** (every call site is a `bl` inside an `asm` body), and the identity
reads **77 = 77 + 0**.

**A NEW UNIT, NOT A FOURTH BODY IN `gx_light.c`, AND THE COUNT MOVES**: the layer's units follow the
retail's source files, and this body's is `GXTev.c`. `port_platform` therefore reads **35/35** where
AP-GZ read 34/34, and `port_native_link`'s source list moves 38 -> 39. Every other count in that tool
is unchanged.

### 60.2 (HHHHHH) AT THE BOUNDARY WHERE THE DERIVATION DEGENERATES: `rotr(mask, SH)` AT SH = 0

AP-GY's third reading introduced the derivation: the destination mask comes from MB/ME, and the
**source** mask comes from rotating the destination mask **back** by SH, with the shift itself derived
from the two masks' lowest set bits. That derivation has a boundary and this body is at it:

```
MB..ME = 26..31        ->  dest mask 0x0000003F, width 6, LSB 0
SH     = 0             ->  source mask = rotr32(0x3F, 0) = 0x0000003F
LSB(dest) - LSB(src)   ->  shift 0
```

so the source window IS the destination window and the field is the argument's **low six bits**. What
follows is the finding, and it is a **refusal stated three ways** rather than a measurement:

| instrument | what it says about the two AP-GY folds at this instruction |
|---|---|
| `build/a26_third.py` | derives `rotr(mask, SH) == mask` from the retail text, ASSERTS the identity, and measures their sensitivity as **0 of 56 lines** |
| `build/a6_shape.py` | ASSERTS their blindness is **28 of 28 rows** - the reverse of AP-GZ's "cannot hide" claim: here they cannot be SEEN |
| `build/a26_mutations.py` | computes their prediction as **0 of 28** and does not apply them: *"a mutation whose difference has no observable is not a measurement"* |

Both AP-GY folds are written by moving the destination's PPC bit numbers by SH - the brief's
`(w & ~mask) | ((arg & (mask << SH)) >> SH)` and the mask-as-source-positions
`(arg >> mask_lsb) & mask`. At SH = 0 the first subtracts nothing and the second shifts by the mask's
lowest set bit, which is 0. **They are not approximately right; they are the same function**, so a
suite that "measured" them would be separating a function from itself and the number it printed would
be a property of the case rather than of the body. That is (VVVVV) applied at the one value where the
distinction the last two batches argued about disappears.

**WHAT IS STILL WRONG AT SH = 0 IS THE MASK'S EXTENT, AND THAT IS WHAT THE PATTERN AXIS IS FOR.** A
five-bit mask loses bit 5 of the seed - measured **14 of 28** rows differ. A seven-bit mask lets the
argument's bit 6 into the field - measured **4 of 28**, and all four are the pattern whose argument is
`0x40`. So the width is witnessed from BOTH sides, which is why the lattice carries a bit one place
ABOVE the field as well as each of the six bits alone (60.3).

### 60.3 THE LATTICE: SINGLE BITS BECAUSE THE RETAIL NEVER VARIES THE FIELD, AND A COLLISION THE CENSUS CAUGHT

`7` argument patterns x `2` seeds at `+0x80` x `2` seeds at `+0x5FC` = **28 cells**, exactly the
ordinal count kind 72 gets (`2 048 / 73` leaves 28 for every kind from 4 up), so every cell is visited
exactly once and the census prints **28 of 28**.

**THE RETAIL NEVER EXERCISES THE FIELD**: all 35 `bl` sites pass `li r3, 0`, so a body that ignored its
argument would be indistinguishable from the correct one on every path the game takes. The lattice is
therefore the only place the field is ever non-zero - the same lesson AP-GZ recorded about its seed
("the lattice is where the body's inputs come from when the game does not vary them"), one step
stronger: there the seed had to be an *answer*, here the argument has to be **each bit alone**.

| idx | argument | why it exists |
|---|---|---|
| 0..5 | `0x01, 0x02, 0x04, 0x08, 0x10, 0x20` | each of the six field bits ALONE, ascending - five of them would leave one bit unwitnessed |
| 6 | `0x40` | **ONE BIT ABOVE THE FIELD**: the only row on which a seven-bit mask is visible, and the row where a correct body writes what the seed already held |

**THE SEED AXES CARRY THE COINCIDENCES, AND ONE OF THEM WAS CHOSEN BY A FAILURE.** The first version of
this case used `s1 = 0xA5A5A5A5` (the house seed of kinds 66..71) and the census **FAILED**:

```
KIND 72 CANNOT TELL drop1 FROM high: the same 2-row blindness set
```

`high` (the field one bit high) and `drop1` (the first store dropped) were both invisible on exactly
the `(0x40, s1 = 0)` rows: with the seed zero and the field zero, "the field was written elsewhere" and
"nothing was written" leave the same word. The fix was to the **lattice**, not to the check: `s1`'s
second value became **`0xA5A5A5A0`**, whose six-bit field is **exactly `0x20`, i.e. pattern 5's bit** -
so `(pattern 5, s1 = 0xA5A5A5A0)` is the insert's **no-op cell** (the word is written back to what it
held, AP-GY's design idiom one kind later), `drop1`'s blindness becomes
`{0x40 with s1 = 0} ∪ {0x20 with s1 = 0xA5A5A5A0}` = 4 rows on a DIFFERENT set from `high`'s 4, and
`or`'s blindness grows from 14 to 16 because the no-op cell hides it too. **The seed was changed
because the instrument proved the case could not tell two errors apart; weakening the check instead
would have hidden the defect.**

**The blindness sets: 14 / 4 / 16 / 14 / 14 / 4 of 28 rows.** The mutation suite prints their
**complements - 14 / 24 / 12 / 14 / 14 / 24** - from an instrument that shares no code with the
census, and every prediction AGREED. The census also asserts that **no two mutations share a blindness
set**: `high` and `drop1` are both 4 rows and are told apart by WHICH rows they miss, exactly the
AP-GZ lesson.

| mutation | rows differing (measured = derived) | blind |
|---|---|---|
| M1 the field FIVE bits wide (mask `0x1F`) | 14 | 14 (where the seed's bit 5 already answers) |
| M2 the field placed ONE BIT HIGH (mask `0x7E`, shift 1) | 24 | 4 (the `0x40` pattern, both seeds) |
| M3 an OR instead of the insert | 12 | 16 (every `s1 = 0` row, plus the no-op cell) |
| M4 the second field ASSIGNED | 14 | 14 (every `s2 = 0` row) |
| M5 `ori 0x400` instead of `oris 0x400` | 14 | 14 (every `s2 = 0xA5A5A5A5` row - it holds bit 10 too) |
| M6 the FIRST store dropped | 24 | 4 (`{0x40, s1 = 0} ∪ {0x20, s1 = 0xA5A5A5A0}`) |
| *refused* the source taken as the destination MINUS SH | **0** | 28 - asserted |
| *refused* the mask's bits used as source positions | **0** | 28 - asserted |

`test_gx_current_mtx` (15 checks) states the same facts against the body: the six bits alone, the bit
above the field writing nothing, argument 0 clearing a seed whose bit 5 is set (the width at its
bottom), `0xFFFFFFD2` from all ones (the insert preserves every other bit), `0x41 -> 0x01` (the
argument's bit 6 is dropped - the degenerate rotate as a check), the three second-field answers
(`0x04000000`, `0x5E5A5A5A`, and the seed unchanged from `0xA5A5A5A5`), the four extent words, the
`0x3F` all-six answer, the designed no-op cell, and a second block.

### 60.4 WHAT MOVED, WHAT WAS REFUSED, WHAT WAS NOT PLACED, WHAT WAS INTRODUCED

**MOVED**: units **34 -> 35** (a NEW unit, `port/code/gx_tev.c`); checks 827 -> **842** (+15
`test_gx_current_mtx`); `port_code_check` **2048 / differing 0 over 73 kinds**; census PASS with kind
72's block **above** the verdict, 28 of 28 cells, eight blindness statements and two asserted refusals;
proto **76 -> 77** (`77 = 77 + 0`); the closure **169 -> 168** bodies and **74 752 -> 74 720** PPC
bytes (-32, the body's own size); and the native link's source list 38 -> 39 (the new unit compiles
into `build/native.exe`; its stub count and exit code do not move). **(IIIII) AGAIN**: `TLS_CASE_KINDS`
72 -> 73 moved the 29-row BOUNDARY from kinds 0..31 to kinds **0..3** (`2 048 = 73*28 + 4`), MEASURED
from the run's own `bare three-field` line, and moved **no** kind's census that was already at 28 -
kinds 70 and 71 keep 28 rows. **(KKKKKK) AND THE SAME ARITHMETIC IS A DEBT**: the NEXT kind (`KINDS` 74)
takes kinds 50..73 to **27** rows, and kind 72's 28-cell design would then miss `(6, sd1, sd2)` -
measured - so that batch owes either a re-derivation of kinds 70 and 72 or a `CASES` move; the bill is
written into `docs/NEXT_SESSION_TRACK_B.md` §5b rather than discovered again. The fixture table was
re-emitted with `--write-fixtures` because every
fixture INDEX moved when the kind count changed (PPPPP); kind 72 was **added to that table's skip list**
in the same edit, for the reason kind 70 has: its two fields are 0x57C apart and a sixteen-word row
cannot describe one of them.

**UNMOVED AND SAID SO**: the link (**181 / CALLED 180 / RESOLVED 65 / NEWLY 17**) - the symbol was
never in it, because every call site is inside a stripped `asm` body; the boot-order census (**READY
165 / BLOCKED 15**, (OOOOO) a FIFTEENTH time); `port_build --be` (**989/989**, 9 excluded); host names;
the native link's **180 stubs** and `run exit 0`; `--entry`'s halt at `__init_cpp_exceptions`;
`port_code_price` **181 = 180 + 1**; and the data layer - the body's ONE data reference is `__GXData`,
placed since AP-EX (`port_body_price`: 1 site / 1 distinct / 0 not placed), with **no `defsym` line
added**. The record again does **not** quote the `642`-family census: its exact argv was not
reproduced, and the defensible measurement is the body's own.

**REFUSED**: **the two AP-GY folds as mutations** (60.2 - at SH = 0 they are the correct function, so
their sensitivity is 0 by construction and the census asserts the 28-of-28 blindness instead); a
fixture row for kind 72 (two fields 0x57C apart); a second body in the batch; and a name change - the
name needed no argument, but the measurement that cleared it is written down (60.1) because the same
test refutes the sibling candidate. Also refused: **rewriting kinds 70/71 to share the new seed** -
their lattices are landed proofs, and churn is not evidence.

**PLACED**: nothing. **NOT PLACED**: the 11 data words `atn_Model_updateAnimation` itself reads -
unchanged; and the sibling body at **0x80617200** stays unimplemented, priced and named, with its
call-site census in 60.1.

**INTRODUCED**: `GXSetCurrentMtx` in **`port/code/gx_tev.c`** (a new unit, the thirty-fifth) with the
SH = 0 derivation, the call-site measurement and the name decision in its banner; **kind 72**
(`TLS_CASE_GXCURMTX`, 73 kinds) with its 7 x 2 x 2 lattice, its write arm (**the thirty-third "above
every range arm" arm**), its eight-field report arm and the case block at `TLS_CASE_SCRATCH+0x52000`;
`o_fn_80618400` in `oracle_ref.c` and its driver arm; `test_gx_current_mtx` (15 checks) and its call in
`code_test.c`'s `main`; `build/a26_third.py` and `build/a26_mutations.py` (in `build/`, which
`.gitignore` covers); the kind-72 parse and census blocks in `build/a6_shape.py`; the re-emitted
fixture table and the skip-list edit in `tools/port_code_check.py`; the header prototype.

**No runner byte moved** - nothing under `recomp/` or `port/native/` was touched and no `src/` file was
edited - so **no gate is owed**: binary `A305A6E7...`, manifests `21DD1C9A...` on **both** copies
(re-hashed this session), `0 of 2 259` rows, reconcile 2 887, and the control was not run (the unused
tag is `base_next74`).


## 61. AP-HB (BATCH 52): A THREE-BIT INSERT AT SH = 16 - the batch that PAID (KKKKKK), and the two refusals are the same kind one shift over

`GXSetTexCoordScaleManually` (retail **0x80617200**, `config/symbols.txt:14333` `size:0x20` = **32 B**,
**8 instructions**, `src/GXTexture.c:1088`), the **third body in `port/code/gx_texture.c`** - so the
unit count stays **35**:

```
0x80617200  lwz    r4, __GXData        ; r4 = *(u32 *)0x80888718   (.sda21: 376(r2))
0x80617204  lwz    r0, 596(r4)         ; +0x254
0x80617208  rlwimi r0, r3, 16, 13, 15  ; mask PPC 13..15 = 0x00070000, SH = 16
0x8061720C  stw    r0, 596(r4)
0x80617210  lwz    r0, 1532(r4)        ; +0x5FC
0x80617214  ori    r0, r0, 0x0006      ; ONE `ori` - NO `oris` - bits 1 and 2
0x80617218  stw    r0, 1532(r4)
0x8061721C  blr
```

```
python tools/port_platform.py     -> 5/5 + 35/35 units (a THIRD body in an existing unit)
                                     91 + 49 + 858 passed (was 842: +16 test_gx_tex_scale)
                                     link 181 distinct, CALLED 180 = A176 + B1 + C2 + D1  (UNMOVED)
python tools/port_code_check.py   -> 2048 ; differing: 0      (74 kinds, was 73)
python build/a6_shape.py          -> SHAPE CENSUS: PASS, kind 73 27 of 27 (pat, seed) cells
python build/asm_diff.py          -> src vs retail: 8 = 8 instructions / 32 bytes, DIFFERENCES 1
                                     and the one is the SPELLING (`__GXData` vs `376(r2)`)
python tools/cite_diff.py         -> 8 in range, 18 cited distinct, 0 uncited
python build/a27_third.py         -> THIRD READING (kind 73): 54 compared, 0 mismatched, 27 of 27
                                     cells; derives DEST 0x00070000 from MB/ME, SOURCE 0x7 by rotating
                                     it BACK by SH, and shift 16 from the two masks' lowest set bits;
                                     ASSERTS `13..15 +- 16` are the same PPC field AND
                                     `rotl(x,16) == rotr(x,16)` on all 32 bit positions; sensitivities
                                     21 / 11 / 17 / 15 / 18 / 18 / 18 / 21 of 27; both folds 0 of 54
python build/a27_mutations.py     -> EIGHT mutations: 21 / 11 / 17 / 15 / 18 / 18 / 18 / 21, all AGREE
                                     ; control 0 ; TWO refusals printed with a prediction of 0 of 27
python build/a24_callers.py 0x80617200     -> 45 `bl` sites ; 43 load a literal `li r3,` ; 0 load f1..f3
python build/a24_callers_r3.py 0x80617200  -> `li r3, 0` x35, `1` x7, `3` x1 ; 43 of 43 in 0..7
python tools/port_code_proto.py   -> 78 = 78 + 0 ; call sites 29 = 18 + 11 (UNCHANGED shape)
python tools/port_chain.py        -> closure 168 -> 167 bodies ; 74 720 -> 74 688 PPC bytes (-32)
python tools/port_build.py --be   -> 989/989, 9 excluded       (UNCHANGED)
python tools/port_host_names.py   -> CHECK: PASS
python tools/port_native_link.py --run   -> LINKED, 180 stubs, exit 0
python tools/port_boot_order.py   -> READY 165 / BLOCKED 15    (UNCHANGED - (OOOOO) a SIXTEENTH time)
python tools/port_code_price.py   -> 181 = 180 + 1             (UNCHANGED)
```

`port_body_price.py` reads **32 B / 8 instructions, 0 callees, 0 indirect sites, 1 data reference**
(`__GXData`, placed since AP-EX: 1 site / 1 distinct / 0 not placed), so nothing was placed and no
`defsym` line was added.

### 61.1 THE DERIVATION, AND WHY IT IS AP-GY'S INSTRUCTION AT THE OTHER DEGENERATE SHIFT

`rlwimi RA,RS,SH,MB,ME` inserts the bits MB..ME **of the word rotated LEFT by SH**. The mask's numbers
are PPC (MSB-first), so:

* the **destination** is PPC `13..15` = value bits 18..16 = **`0x00070000`** (width 3, LSB 16);
* the **source** is that mask rotated BACK by SH, `rotr32(0x00070000, 16)` = **`0x00000007`**;
* the **shift** from the two masks' lowest set bits is **16**.

```
w(+0x254) = (w & ~0x00070000) | ((arg & 0x7) << 16)
w(+0x5FC) = w | 0x00000006
```

That is AP-GY's *source* (the argument's low three bits) at a much higher destination - and the family
now covers **SH = 0, 4 and 16**, which is every shift at which something degenerates. The arithmetic of
the degeneracy is one line and this batch wrote it down as a test:

> **`2 * SH` is `0 (mod 32)` only for `SH` in `{0, 16}`.** AP-HA met it at 0; this batch meets it at 16;
> **the two remaining leaves of this shape sit at exactly the two shifts where the direction of both
> folds stops being observable**, and no third such shift exists.

### 61.2 (HHHHHH) AT SH = 16: TWO REFUSALS, DERIVED, NOT MEASURED - AND THE (JJJJJJ) MIRROR THAT FOLLOWS

Both of AP-GY's wrong folds are built by moving the destination's PPC bit numbers by SH. Here that
movement is a no-op **in both directions**:

* **THE SUBTRACTION FOLD IS THE SAME FOLD.** `13..15 + 16` = `29..31` and `13..15 - 16` = `-3..-1` =
  `29..31` (mod 32), i.e. value bits 0..2 - the correct source mask. `build/a27_third.py` prints both
  and asserts they are equal, then refuses the mutation.
* **THE ROTATE'S DIRECTION HAS NO OBSERVABLE.** `rotl(x, 16) == rotr(x, 16)` for every word. The third
  reading checks it **exhaustively over the 32 source bit positions**, which is a proof rather than a
  sample because a rotate is a bit permutation: two rotations agree on every word exactly when they
  agree on every source bit's destination. A 2^16-value sweep corroborates it. 16 is its own inverse.

**Both mutations therefore compute the batch's own answer on every row**, and the honest statement is
the assertion - `build/a6_shape.py` prints `27 of 27` for each and FAILS if either separates a row -
not a measured number that happens to equal the total. That is (JJJJJJ)'s mirror, stated in AP-HA's
terms: *a mutation blind on every row is not a proof of blindness, it is a difference with NO
OBSERVABLE*. The two are also asserted blind on the **same** rows, because as functions they are
identical.

**WHAT IS LIVE IS THE ROTATE BEING OMITTED.** `(arg & 0x00070000)` - the mask's own bits taken as the
SOURCE field, which is the natural misreading of `MB..ME` and the one AP-GY had to measure at SH = 4 -
differs from the body on **7 of the 9 lattice patterns** and is blind only on `0x00000000` and
`0x00000008`. MEASURED: blind on **6 of 27** rows, exactly `{pattern 0} x {3 seeds} + {pattern 8} x {3
seeds}`. It is **M1** of the suite and the reason the case's pattern axis carries both cells.

**THE ONE `ori` IS A SEPARATE STATEMENT, AND IT HAS THREE NEIGHBOURS.** `ori` zero-extends its
immediate, so `0x6` is value bits 1 and 2. It is pinned against **`oris 0x6`** (bits 17 and 18, M6),
which has a genuinely blind column because the case's second seed already holds `0x00060006`; and
against **the sibling body's `ori 0x3`** (M7) - `fn_80617130`, the very next function in the retail
(200 B, `src/GXTexture.c` above the target's block), ends `ori r3, r3, 0x3` on the SAME `+0x5FC` word
at `src/GXTexture.c:1082`. A transcription that drifted one function up the file writes `0x3`.

### 61.3 (KKKKKK) PAID: BILL **(a)**, AND IT WAS SMALLER THAN THE BRIEF FEARED - BUT NOT FREE

`TLS_CASE_KINDS` 73 -> 74 moves the row count and the brief said so. MEASURED, before the batch wrote
a byte, with `build/a27_bill.py`:

| | `KINDS = 73` | `KINDS = 74` |
|---|---|---|
| 2 048 decomposes as | `73*28 + 4` | `74*27 + 50` |
| the row-count histogram | 4 kinds at 29, **69 at 28** | **50 at 28, 24 at 27** |
| the first kind with the short count | 4 | **50** |

So: kinds **0..3 go 29 -> 28** and kinds **50..73 go 28 -> 27**. The brief named kinds 50..73; the
first clause is the same arithmetic and is recorded here because it moved the `bare three-field` line
(`{0: 29, 1: 29, 2: 29, ...}` -> all 28) and every small lattice below kind 50.

**The two LANDED exactly-28-cell designs each lose exactly one cell, and it is the same structural
cell in both:**

* kind **70** (AP-GY, 7 x 2 x 2) misses `(pattern 6 = 0x00000010, s1 = 0xA5A5A5A5, s2 = 0xA5A5A5A5)`;
* kind **72** (AP-HA, 7 x 2 x 2) misses `(pattern 6 = 0x00000040, s1 = 0xA5A5A5A0, s2 = 0xA5A5A5A5)`
  - **exactly the cell the handover predicted.**

**AND THE MEASUREMENT THAT DECIDED THE BILL: neither lattice GAINS A COLLISION at 27 rows.** Every
one of the two kinds' adjacent blindness sets stays distinct, which is (JJJJJJ)'s test and the actual
risk - a lost cell can merge two mutation blind-spots and turn a live proof into two indistinguishable
functions without changing a single line of code. It does not happen here, so bill **(a)** was paid:

* `build/a24_third.py` and `build/a26_third.py` no longer assert `len(cell) != len(pats) * 4`. They
  assert against **`reachable_cells(kinds, len(pats))`**, a function of `TLS_CASE_KINDS` and `CASES`
  parsed from `code_cases.h`. **The assertion is not weakened - it is made a function of the case
  table** instead of a constant that was true when the record was written, so a lattice that loses a
  cell the formula still predicts is still a FAILURE. Both re-ran clean: kind 70 `27 of 27`, six
  sensitivities all AGREEing; kind 72 `27 of 27`, six sensitivities plus two refusals all AGREEing.
* `CASES` did **not** move (bill (b) refused), so the fixture table's row count, every historical
  record's own numbers, and the shape of the 2 048-case comparison stand as measured.

**THE CENSUS ITSELF WAS ALMOST FREE AND THAT IS A PROPERTY WORTH NAMING.** `build/a6_shape.py` already
derives every kind's expectation from `kind + KINDS*m < CASES` - so after `KINDS = 74` it printed
`27 of 28` -> `27 of 27` for kinds 70 and 72, `28 of 32` -> `27 of 32` for 52/53/54/56/57, and the
verdict stayed PASS with no edit to those blocks. **The hardcoded numbers lived in the THIRD READINGS,
not in the census** - which is the opposite of where the brief looked. (IIIII/PPPPP) the fixture table
was still re-emitted with `--write-fixtures`, because every fixture INDEX moved even though the row
count came back to 84; and kind 73 was added to that table's skip list in the same edit, for kind 70's
reason - its two fields are 0x3A8 apart.

### 61.4 THE LATTICE: 9 PATTERNS x 3 SEED PAIRS = 27 CELLS, ONE ROW EACH

The pattern axis is the SOURCE field, the field's neighbours and the MASK's own bits; the seed axis is
three pairs, each carrying a named coincidence that is the blind half of a DIFFERENT mutation:

| idx | argument | what it is FOR |
|---|---|---|
| 0 | `00000000` | the all-zero cell; one of the two rows on which the omitted rotate is blind |
| 1 | `00000001` | source bit 0 alone -> destination bit 16 |
| 2 | `00000002` | source bit 1 alone -> destination bit 17; **against seed 1 this is the INSERT'S NO-OP** |
| 3 | `00000004` | source bit 2 alone -> destination bit 18, the field's top |
| 4 | `00000007` | all three source bits: the widest insert |
| 5 | `00000008` | one bit ABOVE the field: writes nothing; the omitted rotate's OTHER blind row |
| 6 | `00010000` | the mask's position ONE BIT LOW - an omitted rotate would write it |
| 7 | `00070000` | the mask's OWN VALUE - the omitted rotate's loudest witness |
| 8 | `00060000` | two mask bits, one clear |

| seed | `s1` (+0x254) | `s2` (+0x5FC) | the coincidence it creates |
|---|---|---|---|
| 0 | `00000000` | `00000000` | the plain cell |
| 1 | `00020000` | `00060006` | `s1`'s field IS pattern 2's answer (the insert's no-op); `s2` ALREADY holds both `ori` bits, so `oris 0x6` is invisible on this whole column |
| 2 | `A5A5A5A0` | `A5A5A5A5` | every other bit set; `s2`'s bits 0,1,2 all set, which is where the sibling's `ori 0x3` cannot be told from `ori 0x6` |

**EIGHT LIVE MUTATIONS, BLINDNESS MEASURED AND EVERY SET DISTINCT**: `norot` 6, `narrow` (a two-bit
field) 16, `high` (one bit high) 10, `or` 12, `ovr` 18, `oris` 9, `sib` 9, `drop1` 6 - of 27. The
census prints each, asserts none is 0 or 27, and **asserts no two share a blindness set**; the
mutation suite prints each complement and every one AGREEs. `oris`, `sib` and `ovr` all blind on 9 rows
and on **different rows**, which is why the count alone would not have been evidence.

**THE LATTICE WAS DESIGNED AT 27 CELLS FROM THE START**, so unlike kinds 70/72 it loses nothing - and
that is why adding this kind did not need bill (b).

### 61.5 WHAT MOVED, WHAT WAS REFUSED, WHAT WAS NOT PLACED, WHAT WAS INTRODUCED

**MOVED**: checks 842 -> **858** (+16 `test_gx_tex_scale`); `port_code_check` **2048 / differing 0 over
74 kinds**; census PASS with kind 73's block **above** the verdict, **27 of 27** cells, ten blindness
statements and **two asserted refusals**; proto **77 -> 78** (`78 = 78 + 0`); the closure **168 -> 167**
bodies and **74 720 -> 74 688** PPC bytes (-32, the body's own size, exactly as the brief predicted);
and the fixture table re-emitted with every index moved (84 rows before and after, because kind 73 is
skipped). **THE BILL IS PAID, AND IT IS (a)** - §61.3.

**UNMOVED AND SAID SO**: units (**35** - a third body in an existing unit, which is why
`port_platform.py` reads 35/35 both before and after); the link (**181 / CALLED 180 / RESOLVED 65 /
NEWLY 17**) - the symbol was never in it, because every call site is inside a stripped `asm` body; the
boot-order census (**READY 165 / BLOCKED 15**, (OOOOO) a SIXTEENTH time); `port_build --be`
(**989/989**, 9 excluded); host names; the native link's **180 stubs** and `run exit 0`;
`port_code_price` **181 = 180 + 1**; and the data layer - the body's ONE data reference is `__GXData`,
placed since AP-EX (`port_body_price`: 1 site / 1 distinct / 0 not placed), with **no `defsym` line
added**.

**AND THE OPEN `642` NOTE IS NOW CLOSED, BECAUSE THIS BATCH REPRODUCED IT.** AP-GY's record said the
`642` figure was "the record's" and that its exact argv had not been reproduced, and AP-GZ/AP-GY/AP-HA
therefore quoted the `397 --defsym option(s)` line instead. Run this session,
`python tools/port_defsym.py --from build/link_undefined.txt --from
build/link_undefined_platform.txt --from port/defsym_extra.txt --map build/symbols.map` prints
**`397 in MEM1, 0 in MEM2, 0 outside`**, `LEFT FOR THE CODE LAYER (242)` and `UNRESOLVED (3)`,
i.e. **`642 = 397 + 242 + 3`, EXACTLY the recorded census, and UNMOVED by this batch**. The tracked
table's line adds `--rsp build/defsym_args.rsp`, which only redirects the option file and cannot change
the census. So the number is quotable again with the argv next to it - and the note is kept rather than
deleted, because *the way to close an unreproduced figure is to reproduce it, not to keep not quoting
it*.

**REFUSED**: **both AP-GY folds as mutations** (§61.2 - they are the correct function at SH = 16, so
their sensitivity is 0 by derivation and the census ASSERTS the 27-of-27 blindness instead of measuring
two functions); a fixture row for kind 73 (two fields 0x3A8 apart); **bill (b)** - moving `CASES` to
2 368 would have moved every kind's row count, the fixture table and every historical census, and
bill (a) was measured to be safe; a **third refusal** for the generic `(arg & (mask << SH)) >> SH`
template, which at SH = 16 shifts a 32-bit word by 32 and collapses to the constant zero - a mutation
that does not model any function a person would write, so it is not in the suite and this sentence is
where it is said; and a second body in the batch.

**PLACED**: nothing. **NOT PLACED**: the 11 data words `atn_Model_updateAnimation` itself reads -
unchanged.

**INTRODUCED**: `GXSetTexCoordScaleManually` in **`port/code/gx_texture.c`** (third body) with the
SH = 16 derivation, the two refusals, the `ori`-vs-`oris` argument and the call-site measurement in its
banner; **kind 73** (`TLS_CASE_GTXSCALE`, 74 kinds) with its 9 x 3 lattice, its write arm (**the
thirty-fourth "above every range arm" arm**), its nine-field report arm and the case block at
`TLS_CASE_SCRATCH+0x53000`; `o_fn_80617200` in `oracle_ref.c` and its driver arm; `test_gx_tex_scale`
(16 checks) and its call in `code_test.c`'s `main`; `build/a27_third.py`, `build/a27_mutations.py` and
`build/a27_bill.py` (in `build/`, which `.gitignore` covers); the kind-73 table, parse and census blocks
in `build/a6_shape.py` and its `KINDS` constant; **the `reachable_cells` derivation in
`build/a24_third.py` and `build/a26_third.py`** (bill (a)); the re-emitted fixture table and the
skip-list edit in `tools/port_code_check.py`; the header prototype.

**AND ONE CORRECTION, MADE BECAUSE THIS BATCH LANDED THE BODY THE CLAIM WAS ABOUT**: AP-HA's banner in
`port/code/gx_tev.c` said 0x80617200 "is declared 45 times and defined nowhere in the tree, so
`asm_diff` has nothing to diff against". **That is false** - the tree's own `asm` block is at
`src/GXTexture.c:1088`, and `asm_diff` reads 8 = 8 / 32 bytes on it. The search behind the claim was a
`Select-Object -First 30` that never reached line 1088, so the banner now records the correction and the
rule: **a truncated search is not evidence of absence**. A comment-only edit to a landed unit; no code
and no proof changed.

**No runner byte moved** - nothing under `recomp/` or `port/native/` was touched and no `src/` file was
edited - so **no gate is owed**: binary `A305A6E7...`, manifests `21DD1C9A...` on **both** copies,
`0 of 2 259` rows, reconcile 2 887, and the control was not run (the unused tag is `base_next74`).


## 62. AP-HC (BATCH 53): THREE INSTRUMENTS WERE LYING ABOUT THE NEXT BODY - and every one of them was found by trying to diff `mem_realloc`

This batch lands **no body**. It is an INSTRUMENT batch, and it exists because the brief's own §5b
named `mem_realloc` (0x800846FC, 440 B, 110 instructions) as the next slice and **the method's first
step - two independent readings of the `asm` block - did not work on it.** Three defects came out, all
three were measured before they were touched, all three are fixed, and every fix is
**regression-checked against six landed bodies, unchanged.**

```
python tools/port_retail.py 0x800846FC 440   -> 110 instruction(s), 440 B   (was: 120, out of order)
python build/asm_diff.py src/game_field.c mem_realloc build/retail_800846FC.txt 0x800846FC
                                             -> 110 = 110 / 440 bytes, DIFFERENCES 2   (was: 18)
                                            and both are the KNOWN `.sda21` spelling
python tools/port_body_price.py mem_realloc  -> 8 distinct data address(es), 0 data placements needed
                                            (the tool used to read 2 sites / 1 distinct)
```

### 62.1 `port_retail.py`: A RETAIL DUMP IS NOT A SET, AND IT IS NOT IN ADDRESS ORDER

Dumping `mem_realloc` printed **`120 instruction(s) in [0x800846FC, 0x800848B4)`** with the tool's own
warning beneath it: *"a range that is not 110 whole words"*. The addresses were not monotonic -
`...800847AC -> 8008480C -> ... -> 80084820 -> 800846FC` **wrapped** - and the file held **120 lines for
110 distinct addresses**, the ten repeats being exactly the two `bdnz` loop bodies (0x8008479C..0x800847AC
and 0x80084810..0x80084820), each rendered TWICE by the chunk. `instruction_stream` collected the
comments in FILE ORDER and returned them unsorted and un-deduplicated, so `asm_diff` was comparing a
120-instruction stream against a 110-instruction body.

**The fix is `sorted(set(...))` on the (address, text) pair, plus the sort**, and the pair (not the
address alone) is what is de-duplicated, so two genuinely different renderings of one address would
still both survive. The removed count is RETURNED and PRINTED - `10 DUPLICATE line(s) removed ... ;
110 distinct instruction(s), ordered by address` - because a body that silently shrinks is the same
class of defect one level down.

**AND THE WORKAROUND WAS ALREADY IN THE TREE, THREE TIMES.** `build/dump_retail_tmp.py`,
`build/dump2.py` and `build/dump3.py` each carry their own `seen = {}` loop that de-duplicates by
address and then `sorted(...)` - so somebody had already hit this and patched it locally, in scratch,
three times, without ever reaching the tool. **A workaround copied into three scratch scripts is a
defect report nobody filed**, and the guard (`len(stream) != size // 4`) is what made it findable at
all - but a guard is not a fix: a duplicate that keeps the count right, or a partial reorder, would
have passed it.

### 62.2 `asm_diff.py`: `@ha` IS THE **ADJUSTED** HALF, `@l` IS **SIGN-EXTENDED**, AND THE DECOMP'S NAMES ARE IN `config/symbols.txt`

With the dump fixed the diff ran and printed **18 differences**, and every one was the instrument's:

| src | retail | what it was |
|---|---|---|
| `lis r8, lbl_807C709C@ha` → `-32644` | `lis r8, 32892` | the instrument canonicalised `@ha` to the **signed** half |
| `lis r5, lbl_80778598@ha` → `32887` | `lis r5, 32888` | **one LOW**: `@ha` is `(addr + 0x8000) >> 16`, not `addr >> 16` |
| `addi r5, r5, lbl_80778598@l` → `34200` | `addi r5, r5, -31336` | `@l` is the **sign-extended** low half; -31336 IS 0x8598 |
| `addi r4, r4, dungeon_destroyContext@l` | `addi r4, r4, 11232` | a name that is not `lbl_<hex>` resolved NOWHERE |
| `stw r7, lbl_807C709C@l(r8)` | `stw r7, 28828(r8)` | the displacement regex was NUMERIC-ONLY |
| `bl field_initContext` | `bl 0x80084E50` | `field_initContext` is not in `symbols.map` (it calls it `fn_80084E50`) |

**THE `@ha` ONE IS THE FINDING, AND IT IS NOT A SPELLING.** `lis H, @ha` + `addi D, X, @l` reconstructs
an address only because `addi` **sign-extends** its 16-bit immediate, so the compiler rounds the high
half UP and lets the low half carry the borrow: for 0x80778598 the pair is `0x8078` and `-0x7A68`, and
`0x80780000 - 0x7A68 = 0x80778598`. **A reader who implements `@ha` as `addr >> 16` gets an address
0x8000 too low whenever bit 15 of the low half is set** - and this instrument did exactly that, while
the `lis` special case that was written to normalise signed/unsigned immediates could not fire, because
it tested `-?\d+` and the operand is a SYMBOL.

The fix is one table and two recursions: `sym_half()` resolves `name@ha/@h/@l` from
**`config/symbols.txt`** (the decomp's own table, read BEFORE `symbols.map` so a name present in both
keeps the decomp's spelling - AP-GF's rule, now applied inside `asm_diff`), `canon_num` recurses into a
displacement so a symbolic field is canonicalised like a numeric one, and `CALLEE` is fed from the same
table so `bl <decomp name>` resolves.

**REGRESSION-CHECKED, AND THE CHECK IS THE HEADLINE**: the six most recently landed bodies were re-run
and every one reads EXACTLY as its record says - `GXSetTexCoordScaleManually` 8 = 8 / **1**,
`fn_806163C0` 5 = 5 / **0**, `fn_806163E0` 5 = 5 / **0**, `GXSetCurrentMtx` 8 = 8 / **1**,
`GXInitLightDistAttn` 9 = 9 / **1**, `fn_806159A0` 7 = 7 / **0**. So the repair is a strict no-op on
everything already proved and `mem_realloc` goes from 18 to **2**, both of them the `.sda21` spelling
`lbl_8087EF08` vs `-26552(r13)` that every `.sda21` body shows.

### 62.3 `port_body_price.py`: A DATA REFERENCE IS ALSO A `lis` + `addi` PAIR

`port_body_price.py mem_realloc` printed **`DATA REFERENCES: 2 site(s), 1 distinct address(es), 0 NOT
placed`** for a body that addresses **EIGHT** distinct globals. The detector matched `-N(r13)` and
`(r2)` only - the `.sdata`/`.sda21` forms - and every other global in this body arrives as
`lis rX, <high>` + `addi rX, rX, <low>`. **A body that initialises and then rewrites a whole global
struct was priced as if it touched one word.**

The fix tracks the register set by each `lis` and forms `high << 16 + sign_extend(low)` at every
consumer, which is the ISA's own arithmetic - and because it is arithmetic it needs **no symbol table**
(the retail stream carries no symbol for these; only the decomp's `asm` block does). It reports its own
block, so the old reading is still printed and no number the record already quotes is replaced:

```
  DATA REFERENCES: 2 site(s), 1 distinct address(es), 0 NOT placed
  ABSOLUTE ADDRESSES formed by `lis` + `addi` (NOT seen by the line above): 7 distinct
    80082BE0  fn_80082BE0                 UNPLACED      <- dungeon_destroyContext, a CODE address
    80732048 ... 807C709C                                placed (six of them)
  -> this body touches 8 distinct data address(es) in TOTAL, 1 of them NOT placed
```

**THE ONE "UNPLACED" IS THE THING THE TOOL STILL CANNOT SAY AND THE RECORD NOW DOES**: 0x80082BE0 is
`dungeon_destroyContext`, taken as an ADDRESS and handed to `__register_global_object` - a CODE symbol
used as DATA, which the LINK resolves and the data layer was never going to place. Interior offsets
(`addi r3, r31, 0x138`) are deliberately not reported: they are fields of a struct whose own base is
already in the set, and counting them would turn one global into twenty.

**AND THIS BLIND SPOT WAS ALREADY DOCUMENTED TWICE, IN PROSE, AND NEVER FIXED IN THE TOOL.**
`tools/port_platform.py:242` says of a `lis`/`addi` address that "`port_body_price.py` reports '0 data
references' for the body it belongs to", and `tools/port_code_check.py:115` says the same. Both were
written as explanations of why a `defsym` line exists. **The same shape as §62.1: the knowledge was in
the tree, in three workarounds and two comments, and the instrument stayed wrong.**

### 62.4 SO `mem_realloc` IS PRICED, AND THE BRIEF'S PRICE WAS RIGHT FOR THE WRONG REASON

Corrected reading, all of it measured this batch:

| | value | note |
|---|---|---|
| size | **440 B** (`size:0x1B8`), **110 instructions** | the config, the de-duplicated dump and `asm_diff`'s two streams all agree - the earlier `120` was the chunk's extent and the repeats |
| direct `bl` | **8 sites / 4 distinct targets, ALL FOUR NATIVE** | `fn_80082CAC`, `fn_800832AC`, `field_initContext`, `__register_global_object` - **NOT a citation shift** |
| indirect | **0** | |
| data addresses | **8 distinct: 7 placed + 1 code address** | **nothing to place, no `defsym` line** |
| tree `asm` body | `src/game_field.c:479` | whole-tree grep: 734 mentions, ONE definition |
| `asm_diff` | **110 = 110 / 440 B, DIFFERENCES 2** | both the `.sda21` spelling |

The brief said "440 B, 8 `bl`s of which 4 are native, NOT a citation shift" and "nothing is placed" -
**both true**, and the second was true by luck: the tool could not see six of the eight addresses, and
they happen to be already placed because AP-GJ's `mem_free`/`field_initGridPoints` address the SAME
singleton. That is now a checked fact rather than an unexamined one, and the check is what found
`dungeon_destroyContext`'s address in the list.

**AND THE CASE MACHINERY FOR IT ALREADY EXISTS**: the body's one absolute base is
`lbl_807C709C`, and `TLS_CASE_FLD_REC` is **0x807C709C** - the field record AP-GJ's kind 43/44 already
seat, poison and restore, with `TLS_CASE_FLD_RECW` = 116 words covering the whole struct. The lazy-init
interlock (`lbl_8087EF08` as a byte flag; the tail reading `[ctx+4]`, which the init writes as `0x20`)
is therefore a two-arm case over a block the layer already knows how to seed. That is the next
session's slice, and it starts from a body that is now diffable, priced and reachable.

### 62.5 WHAT MOVED, WHAT WAS REFUSED, WHAT WAS NOT PLACED, WHAT WAS INTRODUCED

**MOVED**: `tools/port_retail.py` (de-duplicate + order, and print the removed count);
`tools/port_body_price.py` (the absolute-address block, and the returned `unplaced` now counts it);
`build/asm_diff.py` (`sym_half`, the displacement recursion, `CALLEE` fed from `config/symbols.txt`) -
which lives in gitignored `build/`, so §62.2 is the record of what it computes, as §46-§61 are for the
others. And the **re-priced `mem_realloc`** in `docs/NEXT_SESSION_TRACK_B.md` §5b.

**UNMOVED AND SAID SO**: every code-layer number - `port_platform` **5/5 + 35/35**, **91 + 49 + 858**,
link **181 / CALLED 180 / RESOLVED 65 / NEWLY 17**, `port_code_check` **2048 / differing 0 over 74
kinds**, census **PASS**, proto **78 = 78 + 0**, closure **167 / 74 688**, `port_build --be`
**989/989**, host names, **180** native stubs / `run exit 0`, `port_boot_order` **165 / 15**,
`port_code_price` **181 = 180 + 1**, the data layer **642 = 397 + 242 + 3**, and the six landed bodies'
`asm_diff` readings (62.2). **No body was landed**, so nothing in this batch could move a proof.

**REFUSED**: changing `canon_num`'s numerics GLOBALLY (a real `-4(r1)` displacement must stay negative,
so the sign rules are applied where the SEMANTICS are - `@ha` rounded, `@l` sign-extended, a numeric
`lis` masked - and nowhere else); replacing the old `DATA REFERENCES` line with the new one (the record
quotes it for a dozen bodies, so the new reading is printed BESIDE it); and reporting interior offsets
as data addresses.

**PLACED**: nothing. **NOT PLACED**: nothing new - and for `mem_realloc` specifically that is now
CHECKED rather than assumed.

**INTRODUCED**: three instrument repairs with their derivations in the code, `build/retail_800846FC.txt`
and `build/retail_80615D20.txt` / `build/retail_806159A0.txt` (regenerated, correct dumps), and **three
traps**: (LLLLLL) **a tool's output is not a SET and not an ORDER** - de-duplicate on the (address,
text) pair, sort by address, and SAY how many lines were dropped, because *a workaround copied into
three scratch scripts is a defect report nobody filed*; (MMMMMM) **`@ha` is the ADJUSTED half and `@l`
is SIGN-EXTENDED** - `addr >> 16` is 0x8000 too low whenever the low half's bit 15 is set, and the
adjustment exists precisely because `addi` sign-extends; (NNNNNN) **a data reference is also a
`lis` + `addi` pair** - a price tool that sees only `.sda21` will price a whole global struct as one
word, and two comments in the tree already said so while the tool stayed wrong.

**No runner byte moved** - nothing under `recomp/` or `port/native/` was touched and no `src/` file was
edited - so **no gate is owed**: binary `A305A6E7...`, manifests `21DD1C9A...` on **both** copies,
`0 of 2 259` rows, reconcile 2 887, and the control was not run (the unused tag is `base_next74`).


## 63. AP-HD (BATCH 54): `mem_realloc` IS ITS SIBLING WITH ONE INSTRUCTION CHANGED - and the record could not see that instruction until the case learned to compare the DISPATCH

`mem_realloc` (retail **0x800846FC**, `config/symbols.txt:1567` `size:0x1B8` = **440 B**, **110
instructions**, `src/game_field.c:479`), the **third body in `port/code/field.c`** - so the unit count
stays **35**:

```
0x800846FC  stwu   r1, -32(r1)          ; a 0x20 frame - the siblings' is 0x10
0x80084710  or     r30, r4, r4          ; the SECOND argument (the size) is kept
0x80084718  or     r29, r3, r3          ; and the first
0x8008471C  lbz    r0, -26552(r13)      ; THE LAZY GUARD - the body's only branch
0x80084724  bc     4, 2, 0x80084880     ; bne -> straight to the tail
  ...       the ~40-store initialisation: ten scattered stores, a `bdnz` loop of 7 over +0x58..
            +0xC4, eight more stores at +0xC8..+0xE4, a second `bdnz` loop of 5 over +0x E8..
            +0x134, five `field_initContext` calls, `[+0x1B0] = 0`, `fn_80082CAC`,
            `__register_global_object` and the flag byte set to 1
0x8008488C  or     r6, r30, r30         ; ** THE SIZE - where `mem_free` writes `li r6, 0` **
0x80084894  bl     0x800832AC           ; fn_800832AC(&record, old, *(record+4), size)
```

```
python tools/port_platform.py     -> 5/5 + 35/35 units (a THIRD body in an existing unit)
                                     91 + 49 + 869 passed (was 858: +11 test_mem_realloc)
                                     link 181 distinct, CALLED 180 = A176 + B1 + C2 + D1  (UNMOVED)
python tools/port_code_check.py   -> 2048 ; differing: 0      (75 kinds, was 74)
python build/a6_shape.py          -> SHAPE CENSUS: PASS, kind 74 27 of 27 (pat, sd, c) cells
python build/asm_diff.py          -> src vs retail: 110 = 110 instructions / 440 bytes, DIFFERENCES 2
                                     and BOTH are the `.sda21` SPELLING (`lbl_8087EF08` vs
                                     `-26552(r13)`) - the body READS and WRITES that byte
python tools/cite_diff.py         -> 110 in range, 324 cited distinct, 0 uncited
python build/a29_third.py         -> THIRD READING (kind 74): 54 compared, 0 mismatched, 27 of 27
                                     cells, 27 DISTINCT digests; derives both loop counts (7 and 5)
                                     from the operands, all 19 scattered stores' source registers
                                     from the stream, and asserts the 19/16 multiset difference
                                     against `mem_free`
python build/a28_mutations.py     -> FOUR mutations: differ on 18 / 27 / 18 / 27, all AGREE with a
                                     DERIVED prediction ; control 0 ; ONE refusal at 27 of 27 blind
python tools/port_code_proto.py   -> 79 = 79 + 0 ; call sites 29 = 18 + 11 (UNCHANGED shape)
python tools/port_chain.py        -> closure 167 -> 166 bodies ; 74 688 -> 74 248 PPC bytes (-440)
python tools/port_build.py --be   -> 989/989, 9 excluded       (UNCHANGED)
python tools/port_host_names.py   -> CHECK: PASS
python tools/port_native_link.py --run   -> LINKED, 180 stubs, exit 0
python tools/port_boot_order.py   -> READY 165 / BLOCKED 15    (UNCHANGED - (OOOOO) a SEVENTEENTH time)
python tools/port_code_price.py   -> 181 = 180 + 1             (UNCHANGED)
```

`port_body_price.py` reads **8 `bl` sites to 4 distinct targets, ALL FOUR NATIVE** (`fn_80082CAC`,
`fn_800832AC`, `field_initContext`, `__register_global_object`), **0 indirect sites**, and - after
AP-HC's repair - **8 distinct data addresses, 0 data placements needed**. The one address the tool
calls UNPLACED is **`dungeon_destroyContext`'s CODE address** (`0x80082BE0`, taken as a value and
handed to `__register_global_object`), which the LINK resolves and the data layer was never going to
place.

### 63.1 THE BODY IS THE SIBLING'S, AND THE DIFFERENCE IS ONE INSTRUCTION - MEASURED, NOT ASSERTED

`mem_free` is 0x800844D8 (428 B, 107 instructions) and `field_initGridPoints` is 0x80084A78 (the same
107 at +0x5A0), both landed in AP-GJ and both in this file. A multiset difference of the two retail
streams leaves

| | count | what it is |
|---|---|---|
| only in `mem_realloc` | **19** | `stwu r1,-32`/`addi r1,r1,32` (the 0x10-wider frame), `stw`/`lwz` of **r29** (one more saved register), `or r30,r4,r4` and `or r29,r3,r3` (both arguments kept), `or r4,r29,r29`, **`or r6, r30, r30`**, the four 0x04-shifted frame slots, and five `bc`s whose targets differ |
| only in `mem_free` | **16** | the same frame at 0x10, the single saved r30, `or r30,r3,r3`, `or r4,r30,r30`, **`li r6, 0`**, and five `bc`s |

**So the one SEMANTIC difference in the whole body is `or r6, r30, r30` against `li r6, 0`**, and
`build/a29_third.py` asserts exactly that from the retail text: it disassembles both bodies, takes the
multiset difference, requires 19/16, and requires `or r6, r30, r30` to be exclusive to this one and
`li r6, 0` to the sibling. **The first version of that assertion said 19/17 and FAILED** - the honest
count is 19 and 16, and the correction is in the script. That also makes the mutation set exact rather
than hypothetical: `M1` is not a guess about what a transcriber might write, it is the body already in
this file one function up.

### 63.2 THE CASE COULD NOT SEE THE ONE INSTRUCTION THAT MATTERS, AND THE FIX WAS TO COMPARE THE DISPATCH

The first lattice was 3 `(old,size)` pairs x 3 record seeds x 3 call counts = 27 cells, and it read
`differing: 0` on the first run. Then the mutation suite measured **M1 (`r6 = r30` -> `r6 = 0`, i.e.
`mem_free`) as invisible on ALL 27 ROWS.** The record after the call does not depend on the fourth
argument at all - because `fn_800832AC` forwards its arguments through a `bctrl` to a vtable slot, the
harness's stub answers 0 whatever it is handed, and the RECORD is untouched by the choice.

**That is a lattice defect, not a check defect, and the fix is the observable the layer already had.**
`alloc_dispatch` passes `(self+off, request, arg3, KIND)` to the callee, so the SIZE arrives as the
callee's own `r6` - and `code_cases.h` already carries a recorder (`tls_mn_rec`) that keeps `r3..r7`
plus a digest (`tls_mn_digest`), which kinds 43/44 use as `lg=`. Kind 74 now resets the log in its
write arm and prints **`n= lost= lg=`**. MEASURED after the change: M1 differs on **18 of 27** rows -
exactly the rows whose size is not already 0, because on those the mutant's tail call IS the correct
one (pattern 0's size is 0, the lattice's named coincidence).

**A second, smaller defect came out of the same run**: the saved-LR store's mutation was also
invisible, because the case poisoned `0x20` bytes of the frame while the body's LAST prologue store is
`stw r0, 36(r1)` = base+0x04. **The poison run is now `0x40`**, and `fw=` (the word at `r1+0x24`)
makes it a compared field.

### 63.3 THE LATTICE: 3 x 3 x 3 = 27, AND THE RANGE PROOF IS ONE STATEMENT IN TWO DIRECTIONS

| axis | values | what it drives |
|---|---|---|
| `p` | `(old, size)` = `(blk+0x00, 0)`, `(blk+0x40, 4)`, `(blk+0x80, 0x20)` | **pattern 0's size is 0, so on it the tail call IS `mem_free`'s, byte for byte** - the named coincidence, and the cell that makes M1's blindness a derivation |
| `sd` | the whole record seeded `0xA5A5A5A5`, `0x00000000`, `0xFFFFFFFF` | what the initialisation does NOT overwrite, so a store that moved is a differing digest |
| `c` | 1, 2 or 3 calls | **the lazy guard**: the flag is seeded to 0, so call 1 initialises and sets it and calls 2..3 take the `bne` |

**FOUR LIVE MUTATIONS, EVERY PREDICTION DERIVED, AND ONE REFUSAL THAT IS THE OTHER HALF OF A PAIR:**

| | mutation | derived blindness | MEASURED differing |
|---|---|---|---|
| M1 | **the sibling carryover**: `r6 = 0` | the 9 rows whose size is already 0 | **18 of 27** |
| M2 | the FLAG STORE dropped | 0 - `fl=` is a compared field | **27 of 27** |
| M3 | the FIRST zeroing loop 6 times instead of 7 | the 9 rows whose seed is already 0 | **18 of 27** |
| M4 | the saved-LR store moved one word up | 0 - `fw=` is a compared field | **27 of 27** |
| - | **REFUSED**: the FIRST loop **8** times instead of 7 | **all 27** | not applied |

**THE REFUSAL IS A DERIVATION FROM THE STORE ORDER**: the extra iteration writes `+0xC8..+0xD4`, and
the eight-store block that FOLLOWS the loop writes `+0xC8..+0xD4` too - in the retail's own order,
after the loop. So the extra work is overwritten before anything can read it: a difference with **no
observable**, which is (JJJJJJ)'s mirror. **So one statement, tested at both ends of its range, is
blind in nine rows in one direction and in all twenty-seven in the other** - a single-direction test
would have called the loop correct.

**AND ONE MUTATION WAS DESIGNED AND DROPPED, FOR (JJJJJJ)**: "the SECOND zeroing loop 4 times instead
of 5" is blind on exactly the same nine seed-0 rows as M3, because both loops write the same VALUE
into the same KINDS of words - the only axis that can hide either is the seed. Two mutations with one
blindness set cannot be told apart by this lattice, and the rule is to fix the lattice or the set
rather than weaken the check. The SET moved: the first loop's two directions give the strictly better
pair, so the second loop's variant is not carried, and this section is what says so instead of the
mutation quietly disappearing.

### 63.4 WHAT THE THIRD READING CAN AND CANNOT RECOMPUTE - SAID OUT LOUD

`build/a29_third.py` is the first third reading in the layer whose body ends in a **native call**, and
that changes what a third reading can be. It RECOMPUTES from the instruction stream: the frame size
(the `stwu` and the matching `addi r1, r1, N` must agree), **both loop counts** from the
`addi`/`addi`/`addi`/`subf`/`rlwinm` register flow (`(end + 15 - start) >> 4` = **7** and **5**),
**all 19 scattered stores' SOURCE REGISTERS** (the first is `stw r7, 28828(r8)` - based on the PAGE,
not on `r31`, and reading it as a `D(r31)` invented a +0x709C slot and missed +0x0, which the first
run reported as "the stream does not store to +0x0"), the chain node's address, and which register the
tail's fourth argument comes from.

It RECOMPUTES from the printed inputs: `sd=`, `old=`, `sz=`, `c=` against `code_cases.h`, and the five
compared words the INITIALISATION alone decides (`fl=`, `w4=`, `w1B0=`, `head=`, `fw=`).

**IT CANNOT RECOMPUTE `ri=`, `dg=` OR `lg=`** - two digests over the 464-byte record and one over the
dispatch log - because those depend on what `field_initContext`, `fn_80082CAC` and `fn_800832AC` did.
**That is not a gap a cleverer reading can close**; it is closed by the case comparing those fields on
both sides, and by the mutation suite saying whether the case can SEE a difference at all. What the
reading adds is that no row can be internally inconsistent (five derived words checked on every row)
and that the digests are **27 distinct values over 27 rows** - a collapsed digest would mean the
record stopped depending on the lattice. **A reader who wants the full claim should read the three
instruments together; any one of them alone is weaker than this record says.**

### 63.5 (KKKKKK) PAID AGAIN, AND THIS TIME IT WAS FREE - MEASURED BEFORE THE KIND WAS WRITTEN

`KINDS` 74 -> 75 turns `2 048 = 74*27 + 50` into **`75*27 + 23`**, so kinds **0..22 keep 28 rows** and
kinds **23..74 get 27**. **The three lattices whose cell count is exactly the ordinal count - kind 70
(28 cells), kind 72 (28) and kind 73 (27) - ALL STAY AT 27 ROWS, so NO CELL IS LOST.** Measured with
`build/a27_forward.py` before the batch wrote a line, and confirmed by the census: kinds 70, 72 and 73
still print `27 of 27`. 27 kinds (23..49) each lose ONE row, which moves no cell and no denominator
because every census denominator is derived from `kind + KINDS*m < CASES`. **And the bill was cheaper
than AP-HB's because AP-HB paid bill (a) permanently**: `a24_third.py` and `a26_third.py` assert
against `reachable_cells(kinds, npat)` and needed no edit at all. **`KINDS` 76 is where a SECOND cell
goes** (`76*26 + 72`, kinds 72..75 to 26) - so the one after this is not free.

### 63.6 WHAT MOVED, WHAT WAS REFUSED, WHAT WAS NOT PLACED, WHAT WAS INTRODUCED

**MOVED**: checks 858 -> **869** (+11 `test_mem_realloc`); `port_code_check` **2048 / differing 0 over
75 kinds**; census PASS with kind 74's block **above** the verdict, **27 of 27** cells, four derived
blindness statements, the asserted range pair and the two asserted claims; proto **78 -> 79**
(`79 = 79 + 0`); the closure **167 -> 166** bodies and **74 688 -> 74 248** PPC bytes (-440, the body's
own size, exactly as priced); the fixture table re-emitted with every index moved (84 rows before and
after, because kind 74 is skipped). **The (KKKKKK) bill is free** - §63.5.

**UNMOVED AND SAID SO**: units (**35** - a third body in an existing unit); the link (**181 / CALLED
180 / RESOLVED 65 / NEWLY 17**) - every one of the body's 4 callee targets was already native, so this
is not a citation shift; the boot-order census (**READY 165 / BLOCKED 15**, (OOOOO) a SEVENTEENTH
time); `port_build --be` (**989/989**, 9 excluded); host names; the native link's **180 stubs** and
`run exit 0`; `--entry`'s halt at `__init_cpp_exceptions`; `port_code_price` **181 = 180 + 1**; and the
data layer - **8 distinct data addresses, 0 placements**, so **no `defsym` line was added**.

**REFUSED**: **the second zeroing loop's `short` mutation** (§63.3 - one blindness set with M3's);
**the first loop's `long` variant as a MEASUREMENT** (it is this batch's refusal, blind on all 27
rows); a fixture row for kind 74 (fourteen fields, two digests over a fixed 464-byte record and one
over the call log - a sixteen-word window describes none of it); and a second body in the batch.

**PLACED**: nothing. **NOT PLACED**: the 11 data words `atn_Model_updateAnimation` itself reads -
unchanged.

**INTRODUCED**: `mem_realloc` in **`port/code/field.c`** (third body) with the 19/16 derivation, the
sibling comparison and the three instrument notes in its banner; **kind 74** (`TLS_CASE_MEMREALLOC`, 75
kinds) with its 3 x 3 x 3 lattice, its write arm (**the thirty-sixth "above every range arm" arm**),
its fourteen-field report arm and the case block that REUSES `TLS_CASE_FLD_REC` and adds
`TLS_CASE_FLD_R1_REAL` / `TLS_CASE_FLD_CHAIN`; `o_mem_realloc` in `oracle_ref.c` and its driver arm
(**written out rather than factored into the sibling, because a shared helper would be a third copy of
the semantics with a mutation that is invisible in both**); `test_mem_realloc` (11 checks) and its
call in `code_test.c`'s `main`; `build/a29_third.py`, `build/a28_mutations.py` (in `build/`, which
`.gitignore` covers); the kind-74 table, parse and census blocks in `build/a6_shape.py` and its `KINDS`
constant; the re-emitted fixture table and the skip-list edit in `tools/port_code_check.py`; the header
prototype.

**ONE ASSERTION WAS CORRECTED BY ITS OWN FAILURE, AND THE CORRECTION IS KEPT**: `test_mem_realloc`'s
first version asserted that both zeroing loops left their LAST word (`+0xC4`, `+0x134`) at zero, and
it FAILED - those words are free-list slots the TAIL re-writes, so a loop's extent cannot be asserted
after the call. The test now asserts only that the loops RAN (each array's first word is no longer the
poison) and NAMES `build/a28_mutations.py`'s `short1` as the extent proof - a claim the allocator
cannot invalidate.

**No runner byte moved** - nothing under `recomp/` or `port/native/` was touched and no `src/` file was
edited - so **no gate is owed**: binary `A305A6E7...`, manifests `21DD1C9A...` on **both** copies,
`0 of 2 259` rows, reconcile 2 887, and the control was not run (the unused tag is `base_next74`).
