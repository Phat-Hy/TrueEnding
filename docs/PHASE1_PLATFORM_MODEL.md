# PHASE 1 — THE PLATFORM LAYER MODEL (§5c.46 AP-EZ)

**The decision this document records, in one sentence.** The port supplies the 8 excluded units'
interfaces through a hand-written platform layer (`port/platform/`) that keeps the guest's OS state at
the guest's own addresses, transcribes the decompiled bodies wherever a body exists on disk, models the
PowerPC state those bodies read and write (MSR, HID0/2, L2CR, FPSCR, the decrementer, the time base),
and has **no PPC exception model** — so an alarm is ordered and cancellable but **never fires**, and
`OSLoadContext` (`rfi`) is a named fatal rather than a stub that returns.

Measured, one command (`python tools/port_platform.py`):

```
platform layer: 4/4 unit(s) compile
=== platform layer smoke test (AP-EZ) ===  ok MEM1 mapped at 0x80000000 (64 MiB)
=== 91 passed, 0 failed ===
link: 251 undefined reference occurrence(s), 191 distinct
  CALLED (needs CODE): 188
    A: asm body in src/ from a COMPILED unit (transliteration) : 184
    B: C body in an EXCLUDED unit (transcription)               : 1
    C: asm body in an EXCLUDED unit (transcription)             : 2
    D: NO body anywhere (SDK contract / intrinsic / shim)       : 1
  REFERENCE-ONLY (DATA): 2
  absent entirely      : 1
baseline 228 = RESOLVED 37 + still-missing 191
  NEWLY undefined: 0
```

---

## 1. The work item, and what it was priced as

AP-EY left Phase 1 item (c) as **"the 225 CALLED symbols"**, split by hand into three jobs:

| the brief's split | count | the brief's price |
|---|---|---|
| `OS*` (the 8 excluded units) | 23 | the platform layer — a design decision |
| `PPC*` + `__*` | 8 + 6 | 2–3-line shims over modelled SPRs, and two trivial intrinsics |
| `fn_*` + named game functions | 153 + 35 | **decompilation, not porting — "their units are not in the tree"** |

This session re-derived all three numbers from the tree instead of trusting them, and two of the three
were wrong in a way that changes the price of the remaining work.

## 2. `__OSErrorTable` is DATA, and a prototype is not a call

`src/OSMemory.c` carries

```c
extern void __OSErrorTable(void);
```

a **wrong declaration of a data symbol**. The real definition is `OSErrorHandler __OSErrorTable[17];`
in `src/OSError.c` — `0x44` bytes (17 × 4) at **0x807CB2B0**, which is `build/symbols.map`'s own entry.
Both `tools/port_defsym.py` and `tools/port_link_split.py` classified a symbol as CALLED with
`re.search(name + r'\s*\(', tree)`, and a prototype contains those exact characters. So the identity
that has been quoted for two sessions —

```
census 578 = placed 350 + CODE 225 + unresolved 3
```

— was wrong by one in a place that matters: the platform layer would have been asked to write a
function that is really 17 pointers in MEM1, and 1 of the "225 CALLED" would never have been resolved.

**The corrected identity** (printed by `tools/port_defsym.py`):

```
census 579 = placed 352 + CODE 224 + unresolved 3
```

579 because the post-platform link introduces one more data symbol (`WaitingQueue_807D1030`, §5).
**`tools/port_symusage.py`** now owns the CALLED test for all three tools (one definition, because
AP-EY's lesson (fff) is that a hole in a shared regex is a hole in every tool that shares it): a
`name(` occurrence is a DECLARATION if the statement before it holds only type words and typedef names
(no `=`, no `->`, no `(`, no `,`), it does not contain a non-type keyword (`return`, `if`, `sizeof`, …),
and it ends at the matching `)` followed by `;` `,` `:` or `)`.

## 3. The remaining work, repriced: 184 of the 188 have their body ON DISK

The brief's "their units are not in the tree" is true of the *compiled* unit and false about the
*body*. `port/generated/asm_inventory.tsv` lists every MWCC `asm` function `tools/port_split.py`
removed from a compiled unit (15 499 of them, 7 414 584 B of PowerPC). Cross-referencing the 224
CODE symbols with that inventory and with a definition scan of `src/`:

| provenance | count | what the work actually is |
|---|---|---|
| **A** asm body in `src/` from a COMPILED unit | **193** | **transliteration** — the PowerPC body is on disk, in a unit that compiles |
| **B** C body in an EXCLUDED unit | **12** | **transcription** — the C is on disk, the unit cannot compile |
| **C** asm body in an EXCLUDED unit | **8** | **transliteration** again |
| **D** no body anywhere | **11** | the SDK contract / a compiler intrinsic / an SPR shim |

Of those, the platform layer took **36** (A 9, B 11, C 6, D 10) and the data layer took **1**
(`__OSErrorTable`). What is left is **188 = A 184 + B 1 + C 2 + D 1**:

* **184 are transliterations of an `asm` body that is in this repository**, most of them already ranked
  by measured runtime share in `asm_inventory.tsv` (`CXUncompressLZ` 2.84 %, `atn_SmallAllocator_allocate`
  2.35 %, …). That is not decompilation from a binary; it is the same kind of translation the runner's
  2 259 rows already are, and the project has the conventions for it (`ppc_*` helpers, the emitter's
  table, `[NativePiece]`'s register comparison for verification).
* **1** C body in an excluded unit (`fn_8068B29C`, `msl_cpp.c`), **2** asm bodies in excluded units
  (`fn_80686B90` `msl_c.c`, `fn_8068B1A4` `msl_cpp.c`) — the CRTs.
* **1** with no body anywhere (`fn_805EBFD0`).

**So the honest headline for item (c) after this session is: 191 undefined = 188 CODE + 2 boot
parameters + `WinMain`, and 184 of the 188 CODE symbols are one mechanical job with the input on disk.**

## 4. The 36 symbols, by provenance

| group | count | A | B | C | D | where they are |
|---|---|---|---|---|---|---|
| `OS*` | 23 | 7 | 10 | 6 | 0 | `tls_platform_os.c` (25 definitions; +2 `__*` helpers) |
| `PPC*` | 8 | 0 | 0 | 0 | 8 | `tls_platform_ppc.c` (10; +`__cntlzw`, `__fabs`) |
| `__*` | 5 | 2 | 1 | 0 | 2 | `tls_platform_dvd.c` (1), `tls_platform_os.c` (2), `tls_platform_ppc.c` (2) |
| **total** | **36** | **9** | **11** | **6** | **10** | 36 definitions over 3 files, 803 lines |

Plus **3 SPR accessors the census never contained**, defined because two *transcribed* bodies call them:
`PPCMtdec` (`src/OSAlarm.c`'s `SetTimer`), `PPCMffpscr` and `PPCMtfpscr` (`src/OSError.c`'s
`OSSetErrorHandler`). That distinction — "a symbol the census names" vs "a symbol the transcription
needs" — is the same one AP-EY made for data, and it is printed rather than discovered.

And **1 data symbol the layer made necessary**: `WaitingQueue_807D1030`, which
`__DVDClearWaitingQueue` self-links. Its name carries its address, so `tools/port_defsym.py` placed it
without a new decision, and the data layer went 350 → **352** symbols (`343` from the name — `331 lbl_*`
+ `12 <name>_<ADDR>` — plus `9` from the symbol map; **12 suffix cross-checks, 12 agree, 0 conflict**;
all 352 inside MEM1).

## 5. The model, in five parts

Each part states what it does **and what it deliberately does not do**, because a platform layer that
quietly omits something is the same instrument defect this project keeps finding in its transforms.

### 5.1 No PPC exception model (the decision `port/exclude.txt` already argued)

There is no decrementer exception, no external-interrupt dispatch, and no `rfi`.

* `OSSetAlarm` / `OSCancelAlarm` / `OSGetAlarmUserData` / `OSSetAlarmUserData` /
  `__OSCancelThreadAlarms` are the **transcribed C bodies** of `src/OSAlarm.c`, including
  `InsertAlarm`'s doubly-linked order by `fire` and the `tag == 0xFFFFFFFF && userData == thread`
  signature. `tls_alarm_set_timer` programs the modelled decrementer. **Nothing ever fires.** Any
  subsystem that blocks on an alarm never wakes; that is the one deliberately missing behaviour, and
  the smoke test proves the *ordering* (three alarms at 300/100/200 come out 100, 200, 300, adjacent
  relinks on cancel, thread-tagged cancellation) because the ordering is what a real run would depend on.
* `OSLoadContext` is `rfi`: a named fatal
  (`OSLoadContext (rfi): the port has no PPC exception/context-switch model`), not a stub that returns
  into a call the guest believes it has left.
* `OSSaveContext` is a **record**, not a swap: the port has no guest register file to save, so it
  records what exists in the model (r1, r2, MSR, `gpr[3] = 1` as the asm leaves it) and returns 0.

### 5.2 Interrupts are a real MSR[EE], read and written

`src/OSInterrupt.c`'s three bodies are `mfmsr` / `mtmsr` / `extrwi r3, r3, 1, 16` — they return the
**previous** enable bit. The model is one modelled MSR whose bit 15 (`0x8000`) is EE, so
`OSDisableInterrupts`/`OSEnableInterrupts`/`OSRestoreInterrupts` return exactly what the asm returned
and nesting is modelled correctly.

**Deliberate difference from the runner, measured:** `recomp/replacements.c` returns 1 unconditionally
(`case 0x805F1E80`, 0x805F1EA0, 0x805F1EC0: "dummy pass-through on native host"). The two agree on
every return value a *balanced* guest can observe — the second nested `OSDisableInterrupts` returns 0
here and 1 there, and no guest code distinguishes them because nothing is ever delivered. Nothing is
ever delivered, so the flag is a record of guest intent.

### 5.3 Time is a clock, and the clock is a boot parameter

`OSGetTime` is `mftbu/mftb` on the guest (a coherent 64-bit read). Here it is a 64-bit tick count from
`tls_host_monotonic_ns()` scaled by the guest's timer clock. **Default 60 000 000 Hz, which is exactly
the runner's model** — `recomp/host_runner.c` advances `cpu->timebase` by 1 000 000 per 1/60 s frame,
i.e. `OS_BUS_CLOCK` 240 MHz / 4. Two sources:

* `TLS_TIME_REAL` (default) — a real monotonic clock. A `while (OSGetTime() - start < ticks)` loop
  terminates in real time, which the guest requires and which no fake counter can give it.
* `TLS_TIME_VIRTUAL` — advanced only by `tls_platform_advance()`, so the boot harness's frame schedule
  reproduces the runner **deterministically**. This is the mode a frame-by-frame comparison against the
  reference timeline must use. The trade (real time vs determinism) is a switch, not a hidden choice.

`__OSGetSystemTime` is C in `src/OSTime.c` and already compiled: `OSGetTime() + *(OSTime*)0x800030D8`,
so the bias comes from the guest's own word.

### 5.4 The guest's OS state stays at the guest's addresses

`src/OSContext.c` reads and writes absolute words: **0x800000C0** (the `&~3` current-context mirror),
**0x800000D4** (current context), **0x800000D8** (the FPU-switched-out context). `OSGetCurrentContext`
and `OSClearContext` are C bodies; `OSSetCurrentContext`, `OSInitContext`, `OSSaveContext` and
`OSGetStackPointer` are asm, and every store of the asm is reproduced in order — including the
**asymmetry** of `OSSetCurrentContext`: the FP-available branch puts `0x2000` into **srr1** and only
raises **MSR[RI] (0x2)**, while the FP-unavailable branch additionally **clears MSR[FP]**. (The smoke
test asserted the symmetric version first and was wrong; the asm is the specification.)

These addresses must be MEM1, which is the **same §8 fixed-address model the 352-symbol data layer
already requires** — so this layer consumes that assumption rather than adding one.
`tls_platform_require_mem1()` makes an unmapped MEM1 a named message instead of a segfault, and
`port/platform/platform_test.c` maps MEM1 with `VirtualAlloc((void*)0x80000000, 64 MiB)` so the REAL
code paths run against REAL guest memory.

**Measured consequence, and the reason this is a section and not a footnote:** an `OSContext` on the
host **stack** cannot round-trip through those words, because the layer stores a **guest u32 pointer**
there and a host stack address is 64 bits wide. The first smoke-test run failed two vectors on exactly
that. Every guest object in the test now lives in MEM1 at a fixed guest address — which is also true of
the real tree (`&thread->context`).

### 5.5 SPR shims model state and start at zero

`PPCMfmsr/PPCMtmsr`, `PPCMfhid0`, `PPCMfhid2/PPCMthid2`, `PPCMfl2cr/PPCMtl2cr` are 2–3 lines over
modelled registers that begin at **0** and are written only by the guest. Nothing is invented: a
cache-enable routine that reads `HID0 == 0` concludes the cache is off and enables it, which is the
correct conclusion for a port whose memory is coherent and whose caches are the host's.
`PPCMtdec`/`PPCMffpscr`/`PPCMtfpscr` are the same kind of shim, and exist only because transcribed
bodies call them (§4).

There is **no `PPCMthid0`**: its three callers (`DCEnable`, `ICEnable`, `ICFlashInvalidate`) are asm
bodies in `src/OSCache.c`, a compiled unit — provenance group A — so they are that group's work.

## 6. Verification

| what | how | result |
|---|---|---|
| the layer compiles under the tree's own contract | `port_build.py`'s exact flags (`-std=gnu11 -O1 -fno-strict-aliasing`, `-include tls_port_types.h`, `-include tls_be.h`) | **4/4 units** |
| the model behaves | `port/platform/platform_test.c`, compiled and run: MEM1 mapped, 91 vectors | **91 passed, 0 failed** |
| the transformed tree still builds | `port_build.py --src port/generated/c_only_be --be --endian-scan` after the `tls_port_types.h` change | **990/990, 8 excluded** |
| the link moves | `gcc -o … @build/platform_link_objs.rsp @build/defsym_args.rsp` | **191 distinct = 188 CODE + 2 DATA + 1 absent** |
| the identity | `port_platform.py --baseline build/link_undefined4.txt` | **228 = RESOLVED 37 + still-missing 191, NEWLY undefined 0** |
| the data layer grew correctly | `port_defsym.py` over the union census | **579 = placed 352 + CODE 224 + unresolved 3**; 12 suffix cross-checks, 12 agree / 0 conflict |

The vectors are the model's claims, not a syntax check: `__cntlzw(0) == 32`; the four SPR round-trips;
`MSR[EE]` returning the *previous* level through a nested disable; virtual time exact at 1 000 000 per
frame; real time monotonic; `OSInitContext`'s `srr0`/`gpr[1]`/`srr1 = 0x9032`; the three context words
read back from 0x800000C0 / 0x800000D4 / 0x800000D8; both `OSSetCurrentContext` branches (including the
asymmetry of §5.4); the error table read back from **0x807CB2B0**; three alarms ordered 100/200/300 with
a cancel and a thread-tagged cancel; a mutex's owner/count/queue through lock, recursive lock, two
unlocks and `__OSUnlockAllMutex`; and the four DVD priority heads self-linked at **0x807D1030**.

## 7. What this session REFUSED, and what it did NOT place

**Refused (measured, not omitted):**

1. **An exception model.** No decrementer, no interrupt delivery, no `rfi`. Cost: alarms never fire;
   `OSLoadContext` is fatal. This is the exclusion list's own argument, now implemented as one.
2. **A guest register file.** `OSSaveContext` records; it cannot swap. A guest that depends on a real
   context switch (`OSLoadContext` from an exception handler) cannot run under this model at all.
3. **Host-allocated OS objects.** Contexts, threads, mutexes and alarms must live in MEM1 (§5.4). The
   layer does not silently accept a host-stack pointer; the guest words are 4 bytes and a 64-bit host
   pointer does not survive them.
4. **`PPCMthid0`**, because its callers are group-A work, not platform work.
5. **`fn_805EBFD0`** — no body anywhere, not even a prototype; it is not priced as a transliteration.

**Not placed (named, with the reason they are named and not invented):**

* `_stack_addr`, `_stack_end` — CW linker-script symbols, i.e. **boot parameters**. The layer exposes
  `tls_platform_set_guest_stack(addr, end)` and `OSGetStackPointer()` returns the modelled value,
  **0 until the harness sets it**, and every consumer checks for 0 rather than dereferencing a guess.
* `_SDA_BASE_`, `_SDA2_BASE_` — the same class. `tls_platform_set_guest_sda()`; `OSInitContext` writes
  them into `gpr[13]`/`gpr[2]` exactly as the asm did. `build/symbols.map` has neither, which is why
  they are parameters and not placements.
* `WinMain` — the boot entry. It is Phase 1 item (d), with the rest of `main`.

**Not done (Phase 1 item (d), the whole of it):** map MEM1/MEM2 at boot, define
`_stack_addr`/`_stack_end`, load the DOL/ISO image into MEM1, wire the GX FIFO hook, take the first
frame. This layer does not boot anything; it makes the link *exact* so that booting is the only thing
left.

**Standing gap noticed, not fixed:** the retrofit's own contract test, `build/be_test2.c` (22 vectors,
compiled and run per AP-EY), lives under a **gitignored** directory, so the proof of the endianness
contract is not in the repository. This session's equivalent is `port/platform/platform_test.c`, which
**is** tracked, and moving `be_test2.c`/`guest_map_test.c` beside it is a two-minute job for whoever
next touches that layer.

## 8. Traps measured this session

**(kkk) A PROTOTYPE CONTAINS A CALL'S CHARACTERS.** `re.search(name + r'\s*\(')` classified
`extern void __OSErrorTable(void);` as a CALLED symbol for two sessions, which put a piece of guest
DATA in the CODE layer and made the platform layer's job list wrong by one. Both tools that ask the
question now share one implementation (`tools/port_symusage.py`), because a hole fixed in one of two
tools that share a regex is still a hole.

**(lll) AN IMPLICIT DECLARATION TURNS A DOUBLE INTO AN INT, AND THE TREE SHIPPED 990/990 WITH IT.**
`__fabs` has no prototype anywhere in the tree (MWCC supplied it as a builtin), so gcc assumed
`int __fabs()` and the three call sites compiled to
`cvtss2sd %xmm0,%xmm0 ; call __fabs ; cvtsi2ss %eax,%xmm0` — the double return read out of **EAX as an
integer**. The fix is a DECLARATION, and the place for it is the build's force-include
(`port/include/tls_port_types.h`), which is the same layer that already carries the byte-order
contract; the codegen then reads
`cvtss2sd %xmm0,%xmm0 ; call __fabs ; cvtsd2ss %xmm0,%xmm0` (measured with `objdump -d` on
`build/port_be/game_manager.o`, both before and after). **A retrofit's pass rate cannot see this
class**, and the same hole bit the platform layer's own first smoke test: `PPCMfl2cr()` read as
`0xffffffff80000000` instead of `0x80000000` because `tls_platform.h` declared the helpers the layer
uses but not the eight `PPC*` accessors the test calls. Both are now declared in the header they belong
to.

**(mmm) A GUEST POINTER IS 4 BYTES — including inside the platform layer.** `*(OSContext**)0x800000D8`
is the shape the decompiled OS uses and it is **wrong** on x86-64: it reads and writes eight bytes and
takes 0x800000DC (the active-thread-queue head) with it. This is AP-EY's pass-3 class (296 sites) in NEW
code, found by the smoke test's second vector and fixed with `tls_guest_ld32`/`tls_guest_st32`, which
are now the only way the layer touches a guest word.

**(nnn) THE SDK INCLUDE SET CANNOT SHARE A TU WITH A HOST HEADER, AND `SetTimer` IS A WIN32 NAME.**
`include/types.h` declares `memcpy`/`memset` with a **u32** count, so any unit reaching
`revolution/os.h` cannot include `<string.h>`; `<windows.h>` pulls `<string.h>` in AND owns `SetTimer`
(`src/OSAlarm.c`'s static helper). Hence `tls_platform_host.c` as the single host-header file, three
local byte helpers, and `tls_alarm_set_timer`. One file boundaries worth of pain, once.

**(ooo) A DECOMPILED ASM BODY IS THE SPECIFICATION, INCLUDING ITS ASYMMETRY.**
`OSSetCurrentContext` sets `srr1 |= 0x2000` but only raises `MSR[RI]`, while the other branch clears
`MSR[FP]`; the "obvious" symmetric model is wrong, and the smoke test that assumed symmetry failed on
the asm's own arithmetic.

**(ppp) A LAYER MUST COUNT ITS OWN DEPENDENCIES SEPARATELY FROM THE CENSUS'S.** Three SPR accessors
(`PPCMtdec`, `PPCMffpscr`, `PPCMtfpscr`) and one data symbol (`WaitingQueue_807D1030`) were needed by
transcribed bodies and were **never in the 228**. Defining them moves no link number downward and would
have been invisible in the "resolved 37 / still-missing 191" identity if the tool had not printed
"NEWLY undefined: 0" as its own line.

---

## 12. AP-EZ (2) — THE IMAGE LOADS, THE DATA LAYER IS PROVEN AGAINST IT, AND THE LAST TWO DATA SYMBOLS ARE DERIVED

Phase 1 item (c)'s platform third landed in §1-§11. This second half does the part of item (d) that does
not need the code layer, and it removes the last two unresolved DATA symbols. One command each:
`python tools/port_image.py` and `python tools/port_platform.py`.

```
=== boot harness test (AP-EZ 2) ===   (41 passed, 0 failed)
=== platform layer smoke test (AP-EZ) ===   (91 passed, 0 failed)
link: 249 undefined reference occurrence(s), 189 distinct
  CALLED (needs CODE): 188   A 184 / B 1 / C 2 / D 1
  REFERENCE-ONLY (DATA): 0
baseline 228 = RESOLVED 39 + still-missing 189     NEWLY undefined: 0
```

### 12.1 `_stack_addr` / `_stack_end` were never unknowable — the linker script is in the tree

`tools/port_defsym.py` refused them as "LINKER-SCRIPT symbols of the original CW build, i.e. a BOOT
PARAMETER, named instead of invented". Correct about the source, wrong about the availability:

```
asm/ldscript.lcf
    _stack_end     = _f_sbss2 + SIZEOF(.sbss2);            /* the end of the static image */
    _stack_addr    = (_stack_end + 0x10000 + 0x7) & ~0x7;   /* + the 64 KiB main stack    */
    _db_stack_addr = (_stack_addr + 0x2000);                /* + the  8 KiB dbg stack     */
    __ArenaLo      = (_db_stack_addr + 0x1f) & ~0x1f;
    __ArenaHi      = 0x81700000;
```

`.sbss2` is the last section of the `GROUP`, and in a DOL the end of the static image is
`bssAddress + bssSize` — a field the header states. So both symbols are **derived**, and the derivation
reproduces the accepted reference's own numbers to the digit:

| number | derived here | `logs_ap/gate_b101_penult_ship.log` |
|---|---|---|
| BSS start | **0x807C66C0** | `BSS: 0x807C66C0 - 0x808893B0` |
| `_stack_end` | **0x808893B0** | `stackEnd=0x808893B0` |
| `_stack_addr` | **0x808993B0** | `stackBase=0x808993B0` |

They are emitted as `--defsym` lines (`build/image_defsym.rsp`, from `tools/port_image.py`), which is the
same discipline as the other 352 data placements: **a value derived from the image, with its source
quoted** — not an invented constant and not a refusal. `__ArenaLo` = **0x8089B3C0** and the runner's own
formula (`static_end + 0x10000 + 0x2000`, rounded up to 0x20) gives the same number, which is a second
derivation agreeing.

**The link, after: `228 = RESOLVED 39 + still-missing 189`, 0 reference-only DATA left.** The only things
between this and a running binary are **188 CODE symbols and `WinMain`**.

### 12.2 WHICH IMAGE, MEASURED — and it is not the one the repo's own notes point at

| image | bss | static end | verdict |
|---|---|---|---|
| **`orig/main.dol`** (retail, 8 178 976 B) | 0x807C66C0 + 0xC2CF0 | **0x808893B0** | **the load source** — matches the gate log exactly |
| `build/SLSEXJ/main.dol` / `main.elf` (the decomp's REBUILD) | 0x807B46C0 + 0xC2A14 | 0x808770D4 | **73 460 B smaller; NOT the load source** |

The rebuild's ELF is still the only place the decomp's own NAMES resolve (46 087 symtab entries), so it
is used for name→address — with a cross-check: 26 of the 26 names it resolves land on a **retail** chunk
label, which is what makes the rebuild's *code* addresses usable. Its LINKER-SCRIPT symbols must not be
used: `_stack_end` 0x808770D4 and `__OSErrorTable` 0x807B92B0 there are the rebuild's, and taking them
would put the retail stack **inside the retail image's tail** and the error table 73 KB low.

### 12.3 The DOL header is STANDARD, and a note in this repo says otherwise

Two wrong field orders were tried before the header was dumped word by word. It is the standard
COLUMN-MAJOR GameCube layout:

```
0x0000 textOffset[7]   0x001C dataOffset[11]
0x0048 textAddress[7]  0x0064 dataAddress[11]
0x0090 textSize[7]     0x00AC dataSize[11]
0x00D8 bssAddress      0x00DC bssSize        0x00E0 entryPoint
```

`tools/dol_peek.py`'s docstring records "the DOL in this tree has a non-standard section header
(textSize[0] reads as 0x8086E140)" and therefore reads the ELF instead. **0x080 is `dataAddress[6]`** —
that value is a mis-parse, not a defect in the file. With the standard order the retail DOL parses to 10
sections, all in MEM1, entry **0x80004050**, 8 178 720 bytes of image — and the tool's own check is that
the sections are inside a mapped region and inside the file.

### 12.4 The loader's one non-obvious rule: zero `.bss` FIRST, then copy

`asm/ldscript.lcf`'s `GROUP` is `.data .bss .sdata .sbss .sdata2 .sbss2`, so **`.bss` is in the MIDDLE**
and two sections live *inside* the bss range (retail: `data6` at 0x8087D6C0, `data7` at 0x808805A0, both
inside 0x807C66C0..0x808893B0). A loader that copies and then zeroes destroys them. `boot_test.c` checks
**both halves**: a section inside the bss range is non-zero after the load, and an address that is only
`.bss` is zero.

### 12.5 The 41 boot vectors, and what they are not

MEM1 and MEM2 mapped at their guest addresses; 10 sections in MEM1 / 0 in MEM2 / 0 outside; the entry
point's first word is a real PowerPC instruction; the three gate-log numbers; the bss order (both halves);
`__ArenaLo` and `__ArenaHi`; **10 sampled data symbols land in a section or in .bss — and the 3 that are in
a section have their word compared against the WORD IN THE IMAGE FILE** (`__GXData`, `__OSFpscrEnableBits`,
`_dtors`: 3 compared, 0 mismatch); `__OSErrorTable` is **17 NULL handlers** after the load; the boot info
block reads back (243 MHz, 60.75 MHz, `__OSCurrentThread` NULL, arena = the derived values on both
`0x80000030` and `0x8000310C`); and `OSGetStackPointer()` returns `_stack_addr`.

**What they are NOT**: this does not run a single guest instruction. It is the precondition, measured —
the data layer's addresses land on the image's own bytes, which is the one claim `port_defsym.py` could
not check.

### 12.6 The clock is now the GUEST's, and the difference from the runner is named

`tls_platform_timebase_hz()` has three sources in order: a PINNED value; `OS_BUS_CLOCK / 4` read from the
boot info block (**243 000 000 / 4 = 60 750 000**, the retail Wi value, which is what the decompiled
`OS_TIMER_CLOCK` macro divides by); and 60 000 000 as the last resort before MEM1 exists. The runner
advances `cpu->timebase` by **1 000 000 per 1/60 s frame**, i.e. a 60 MHz SCHEDULE — **1.25 % slower than
the guest's own clock arithmetic**, and that difference is now a stated property of the two models rather
than an accident. `boot_test.c` asserts the derivation reaches the OS layer.

### 12.7 The code layer, PRICED — `python tools/port_code_price.py`

```
the 189 CODE symbols that are all that is left
  identity: 189 = 184 with a chunk label (of which 3 ALSO have a runner port body) + 5 with NEITHER
  NEITHER: IOS_Close, IOS_Ioctl, WinMain, dvd_prepareDriveReset, net_listRemoveNode
  measured runtime share: 2.028 % in total ; 0.815 % of it is already in a runner port body
  26 symbol(s) take their address from the DECOMP REBUILD's symtab: 26 land on a RETAIL chunk label
```

Ranked by MEASURED share, the top of the queue is small and self-contained:

| symbol | share % | PPC bytes | source |
|---|---|---|---|
| `fn_805ED2C0` | 0.513 | 204 | `OSCache.c` (has a runner port body) |
| `atn_HUD_projectWorldPoints` | 0.342 | 476 | `game_hud.c` |
| `PSMTXMultVec` | 0.331 | 84 | `mtx.c` |
| `fn_800D6898` | 0.290 | 272 | `game_depth.c` (has a body) |
| `PSVECMag` | 0.165 | 68 | `vec.c` |
| `PSVECDotProduct` | 0.073 | 32 | `vec.c` |
| `PSMTXQuat` | 0.050 | 164 | `mtx.c` |
| `town_updateInteractionPoints` | 0.032 | 828 | `game_town.c` |

The whole 189 is **2.028 %** of measured runtime, and **184 of them have an instruction-level rendering on
disk** (one `label_<addr>:` per instruction across 459 DolRecomp chunk files) plus their PowerPC body in
`src/` — so every one of the 188 CODE symbols is transliterable from two independent readings of the same
function.

### 12.8 What the code layer needs first, named rather than discovered later

1. **`frsqrte` HAS NO HOST EQUIVALENT AND THE PROJECT HAS ONE MODEL OF IT** — `ppc_frsqrte` in
   `tools/DolRecomp/src/cpu/cpu.c:1326`, and it takes a `CPUState*` because it writes FP exception state.
   The first vector function the work list reaches (`PSVECMag`) uses it. The decision the next session
   must make: reuse that model behind a small local register type, or implement the approximation — and
   say which, because the two differ in the last bits.
2. **THE RETAIL `_SDA_BASE_` / `_SDA2_BASE_` ARE STILL UNKNOWN.** Neither is in `build/symbols.map`, and
   the rebuild's ELF has them at 0x80873390 / 0x80876280 *for its own layout*. Any transliterated body
   that reads `r2`/`r13`-relative data needs the retail values, which are derivable the same way
   `_stack_addr` was (from the retail `.sdata`/`.sdata2` extents) but not yet done.
3. **THE TREE'S PROTOTYPES FOR THESE ARE `extern void f(void);`** — argument lists were lost when the
   bodies were removed, so the port must supply its own correct prototypes in a header (the same lesson as
   `__fabs`: a missing prototype changes the codegen).
4. **TWO OF THE FIVE "NEITHER" ARE PLATFORM, NOT GAME CODE** — `IOS_Close` and `IOS_Ioctl` are the Starlet
   IPC interface, i.e. the same class as the 23 `OS*` this session landed, not decompilation.
## 13. AP-GC — THE LOCKED-CACHE DMA ENGINE, AND THE PLATFORM PRIMITIVE THAT MOVES BYTES

Part 6 of `port/platform/tls_platform.h` used to end with "THE TRANSFER ITSELF IS NOT MODELLED". It is
now. This section records what the platform owns, why the trigger is the `DMAL` write, and the three
consequences a reader of the layer has to know.

### 13.1 THE DECODE

```
DMA_U = (blocks >> 2 & 0x1F) | ( MAIN MEMORY & 0x1FFFFFFF )   physical address, 27 bits
DMA_L = (blocks << 2 & 0x0C) |  LOCKED CACHE | nibble         0x10 = LOAD (main memory -> LC)
blocks = ((DMA_U & 0x1F) << 2) | ((DMA_L >> 2) & 3)           and 0 IS 128
```

The engine is `tls_platform_lc_dma(lc, mem, blocks, load)` - SYNCHRONOUS, one call per run, `blocks`
32-byte blocks, `blocks == 0` meaning 128. `tls_platform_set_dma_u` only stores;
`tls_platform_set_dma_l` stores and then runs the engine if `DMAL[1]` is set, because `DMA_U` carries
only five of the count's seven bits and the enable lives in `DMA_L` - **the trigger is forced by the
field layout, not chosen**. `tls_platform_dma_decode` publishes the decode for the code layer's case
drivers, and `tls_platform_dma_transfers` is the counter they publish as `xt=`.

### 13.2 THE THREE CONSEQUENCES

1. **The queue drains.** `HID2[DMAQL]` (bits 24..27) is cleared on every transfer: a synchronous
   engine has an empty queue. `fn_805ED5A0` therefore cannot spin after a DMA in this layer, and its
   case still seeds the field by hand because that is the only way to drive the body at all.
2. **The LC tags are NOT touched.** `s_lc_tag`/`s_lc_valid` describe which main-memory blocks are
   LOCKED there - that is `dcbz_l`'s state. A DMA overwrites the locked cache's BYTES, which is
   exactly what the focus pipeline wants, and locks or evicts nothing.
3. **Bad ranges are named fatals, not host writes.** A run that leaves the 64 KiB scratchpad, or
   whose main-memory side is not committed host memory (`tls_host_guest_committed`), calls
   `tls_platform_halt` with the reason. Neither is reachable from the port's own case set; both are
   reachable from a hand-written case, which is who they are for.

### 13.3 WHERE IT DIFFERS FROM THE RUNNER, AND WHY THE RUNNER IS NOT THE MODEL HERE

`recomp/replacements.c:7381`/`:7399` replaces the two bodies at FUNCTION level with
`memcpy(dst, src, (lines == 0 ? 128 : lines) * 32)` - it reads the count out of the REGISTER, so
`blocks = 0xFFFFFFFF` would transfer 0xFFFFFFE0 bytes. The two retail `rlwinm`s keep SEVEN BITS, so the
field is the model and the runner's stand-in agrees only for the counts the retail itself can pass
(0..127, and 0 for a full 128-block run - `fn_805ED460` never passes anything else). That difference is
now DRIVEN by the case set (`blocks = 0xFFFFFFFF` decodes to 127 blocks = 4 064 bytes) and stated in
`port/code/cache.c` and §36 of `docs/PHASE1_CODE_LAYER.md`.

**AP-GC also corrected the DIRECTION**: `fn_805ED400` is a LOAD (main memory -> locked cache) and
`fn_805ED430` a STORE, and `DMA_U` holds the main-memory side. Three readings settle it - the argument
order at `fn_8009A0F8`/`fn_8009A2C0`'s call sites, the 27-bit mask (physical space, not a 64 KiB cache
offset), and the pipeline's dataflow - none of which a byte-less model had ever had to consult. The
platform header carries the full derivation.

### 13.4 WHAT IT REFUSED

The `mtdmau` setter as the trigger (it cannot see two of the seven count bits); asynchrony of any kind
(this layer has no scheduler behind the guest's own spins); a second copy of the register encoding for
the harnesses' `fn_805ED460` (they call the same primitive with decoded arguments); and touching the
LC tag model from the transfer (§13.2 item 2).
