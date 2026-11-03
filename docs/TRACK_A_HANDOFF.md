# Track A handoff — what to do, and what Track B actually needs from it

You are the **Track A** agent on *Project The Maybe(Not) Last Story* (`TrueEnding`): a byte-matching
decompilation (Track A) of *The Last Story* (Wii, `SLSEXJ`) and a native PC port (Track B) of the same game. Track B
is a different agent on a different branch, in a different checkout. Read `CONTRIBUTING_TRACKS.md` first — it owns
the rules. This file is the work order.


> [!NOTE]
> **Track A Status as of Batch 60 / Commit 29dde5f0**:
> - Completed all 222 pure blr stubs to 100.0% matching C.
> - Decompiled **479 accessors, getters, setters, math helpers, and SDK routines** across all engine subsystems to 100.0% matching C.
> - Batches 1 through 60 completed and pushed (600+ high-yield symbols named across all major engine systems, including GXBegin, GXSetTevDirect, GXSetTevIndTile, ec3_normalize, ec3_sqMag, ec3_addAssign, nemy_stepBehavior).
> - Byte-for-byte bit-identical match maintained on all commits (orig/main.dol: OK).

## 0. Where things stand (measured, do not re-derive)

```
build/SLSEXJ/report.json @ 5f233666 (re-measured at the start of the 9.16 session)
  All:  99.7676% fuzzy, 99.29063% matched, 99.77153% complete (999 / 1025 units complete)
  Code: 7,424,564 / 7,477,608 bytes matched (17,992 / 18,155 functions)
  Data: 800 / 1,432,252 bytes (0.0559%)
```

Conversions in §9.15-§9.16 are **byte-neutral for progress**: the asm bodies they replace already scored
100.0, so the numbers above are unchanged by them. The deliverable is C, not percentage.

`src/` is **inline assembly**, not C: 998 files, 17,968 `asm` function bodies, **0 C bodies**. Matching is
byte-for-byte, so **names never change the bytes** — renaming is safe for the match and does not require
re-deriving anything.

Track B runs the **same instructions** (its runner recompiles the retail DOL and links no `src/` object). So Track A
cannot change Track B's behaviour. What it can give Track B is **names** and, for a few functions, **readable C**.

## 1. Constraints (violating these costs the other track real runs)

* Work in **your own checkout** of this repository, on branch **`track-a`**. Never commit to `main`.
* **Never run the game** (`build/recomp/tls_runner.exe`, `Play_TheLastStory.bat`, `tools/invariant.ps1`). Those are
  Track B's instruments and only one runner may exist at a time.
* **Never touch**: `recomp/`, `tools/` (except `tools/DolRecomp`, and only surgically), `build/recomp/`,
  `DEEPSEEK_HARNESS_HANDOVER.md`, `docs/evidence/`, `CONTRIBUTING_TRACKS.md`.
* **You own**: `src/`, `config/`, `include/`, `configure.py`, `build/SLSEXJ/`, `docs/PROGRESS_LEDGER.json`,
  `docs/TRACK_A_LOG.md`, and the **Track A** table in `README.md`.
* Commit subject starts with `track-a:`. Put measured numbers in the message. One commit = one area.
* If you touch `tools/DolRecomp`, regenerate `docs/dolrecomp/cpu-core.patch`
  (`git -C tools/DolRecomp diff > docs/dolrecomp/cpu-core.patch`) in the same commit. A `cpu.h` edit rebuilds all
  459 chunks (317 s) — batch header edits.

## 2. The work, in priority order

### A1 — Name functions (highest value to Track B, lowest risk)

`config/symbols.txt` has extents for 18,103 functions but only **411** carry human names; the other **17,692** are
`fn_XXXXXXXX`. Track B's diagnostics print raw hex addresses and there is no name lookup wired into them yet.

**Start with these 12**, which are the routines behind one Track B probe (64 raw PCs, 12 routines, measured
2026-11-01). Naming them by hand turns that audit into named code:

| address | size | address | size |
| --- | --- | --- | --- |
| `fn_800A0610` | 708 B | `fn_8009B93C` | 172 B |
| `fn_800A05FC` | 20 B | `fn_8009D58C` | 1876 B |
| `fn_800A08D4` | 12 B | `fn_8009E448` | 344 B |
| `fn_8008FA24` | 2200 B | `fn_80471FD0` | 92 B |
| `fn_8008CCC0` | 20 B | `fn_8047202C` | 788 B |
| `fn_8008CCD4` | 20 B | `fn_80091684` | 1036 B |

Then the task/state chain Track B is stuck on (see A2), then subsystem by subsystem in batches of 10–40.

**Recipe per function:** find the evidence first (a string xref, a vtable slot, a call-site context, a known SDK
API), then rename consistently in `config/symbols.txt` *and* every declaration/caller in `src/`. A name that
disagrees with `src/` breaks the link, so rename in one commit per batch.

**Exit criteria:** `ninja build/SLSEXJ/report.json` clean, `python configure.py progress` unchanged or better (no
unit may drop), the DOL SHA unchanged, and `docs/TRACK_A_LOG.md` listing each name with its one-line evidence.

### A2 — Real C for the functions Track B cannot explain

This is not asm matching; it is **readable C that still matches byte-for-byte** (the actual "Method A"). Do **one**
function, not ten. Recommended order — smallest with the highest payoff first:

| function | size | why Track B needs it |
| --- | --- | --- |
| **`fn_8047A4C8`** | 2548 B | **the real task-manager constructor.** The whole image writes the manager slot `0x8087EE94` exactly once, at `0x8047A604` inside this function (`addi r3,r0,12` → `bl 0x80084320` → three words cleared → `stw r3,-26668(r13)`), and its only caller is `main`. Track B's Chapter-1 task-creation search now hangs on this function and the 12-byte object's `+0`/`+4`/`+8` words |
| `fn_8036F268` | 2276 B | the **only** writer of the field state `+0x5538 = 1` (writes it at `+0x360`); the whole Chapter-1 field stall hinges on it |
| `fn_800D7278` | 1252 B | the character-texture bake: issues an EFB copy, calls `GXDrawDone`, then reads it back |
| ~~`fn_802189EC`~~ | ~~456 B~~ | **struck from this list (2026-11-01).** It is the player weapon/protector **priority CSV loader** (`0x6AC` = 7 x `0xF4` bytes, `/boot/player_param.csv`, accessors `fn_80218BB4`/`fn_80218BC4`), not the task manager. The dossier's "task-manager constructor" reading came from `r13 = 0x808852A0`; `__init_registers` sets `r13 = 0x808856C0`, an exact `0x420` error. Track A's own report of this was right and is what corrected the dossier (5c.46 AP-BE) |

**`fn_80207F80` is done** (Track A converted it, 220 B, 48 sub-system inits in sequence) - that closes the entry
that used to be here.

**Exit criteria:** the unit still reports 100 % in `report.json` for that function, the function now exists as C in
`src/`, `docs/TRACK_A_LOG.md` describes in plain English *what it does and what it reads/writes* (which fields, in
what order, under which condition), and a reviewer can follow it without reading asm.

That plain-English description is the deliverable Track B actually consumes — not the C file itself.

### A3 — Track A's own backlog: the data section (0.06 %)

800 B of 1,432,252 B matched. This is Track A's own completeness work; **it does not help Track B at all**, because
Track B reads the retail data out of the DOL. Do it only after A1/A2, or when the owner asks.

## 3. Verification

```powershell
python configure.py progress                 # the numbers above; must not regress
ninja build/SLSEXJ/report.json               # regenerate after any matching change
# optional, per unit:
python tools/diff_helper.py <function> -a
```

No game, no GPU, no `tls_runner.exe`. If you need to check that a rename is consistent, the build does it.

## 4. Hand back

1. `docs/TRACK_A_LOG.md`: one entry per session — what you named (with evidence), what you decompiled (plain
   English), and the `configure.py progress` before/after.
2. The `track-a` branch pushed, one area per commit, numbers in the messages.
3. A short list of the **next** functions you would name or decompile, so the owner can rank them.

## 5. Anti-goals

* Do not asm-match more functions that are already matched, and do not rewrite matched asm for style.
* Do not attempt the 17,692 renames in one commit — batch, verify, log.
* Do not touch Track B's paths, its dossier, or its README tables, and do not run its instruments.
* Do not cite `docs/PROGRESS_LEDGER.json` as current: it is the 2026-10-09 milestone snapshot. The live figure is
  `python configure.py progress`.

## 6. If you are running autonomously (no human in the loop between steps)

You may keep working until you are blocked or out of budget, **but only under these rules** — they exist because
this repository is shared with a Track B agent whose measurements a busy machine silently invalidates.

**Loop over the queue in §2 in order. Never invent a new workstream.**

**One unit of work = the largest batch that leaves the tree green.** A rename batch of 10–40 functions, or one C
decompilation. After **every** unit, in this exact order:

1. `ninja build/SLSEXJ/report.json` — clean.
2. `python configure.py progress` — **no unit may drop** and the total may not go backwards. Record before/after.
3. Append the unit to `docs/TRACK_A_LOG.md` **before** committing (so token exhaustion leaves an accurate log).
4. Commit on `track-a`: `track-a: <what> (<n> names|1 fn) progress <before> -> <after>`.
5. Only then start the next unit.

**If a unit fails verification twice: `git restore .`, record the failure and the reason in the log, and move to
the next unit.** Never leave a rename half-applied — `config/symbols.txt` and `src/` disagreeing is a broken link,
which is worse than the unrenamed function.

**Hard stops — stop immediately and write the handoff note instead of continuing:**

* a unit that needs to touch a Track B path (`recomp/`, `build/recomp/`, the dossier, `docs/evidence/`);
* a change that would move any unit's match below its current value;
* a request from the human to pause, or a declared Track B measurement window (no builds, then);
* your budget is nearly spent — prefer stopping cleanly at a committed unit over starting a large one.

**Compaction safety:** at the start of each unit, re-read `CONTRIBUTING_TRACKS.md` and this file. Do not rely on a
summary of them. If you are unsure whether a path is yours, it is not — ask or skip it.

**When you stop** (budget, blocking condition, or the queue is done), leave the branch pushed and the log current,
and end with: what landed, the progress numbers, and the next 3–5 candidates ranked by Track B payoff.


## 7. Round-4 updates (2026-11-01) — four rounds of your output changed this order

Everything below comes from reviewing your batches 1-6, not from theory. The work has been good; these close the
gaps the reviews found.

### 7.1 Keep the vocabulary exact: a NAME is not a CONVERSION

The log has used "decompile", "name" and "convert" loosely, and a reader cannot tell them apart from the commit
subject. They have very different value to Track B:

* **name** = same instruction stream, new symbol. Improves grep, the symbol map in probe output, the model.
  Track B now consumes names directly (`recomp/tls_sym.c` turns every probe PC into `name+0xOFFSET`), so a name
  batch is real value - but it **cannot move the progress digits**, and `99.30 % -> 99.30 %` is the tell.
* **convert** = the `asm void` body replaced by readable C that still matches. That is the only thing that gives
  Track B a *specification*.

Self-check before committing: count both sides of `git diff -- src/` for `asm void`. A rename batch has the same
number on each side (`-asm void fn_X` → `+asm void newName`). A conversion has fewer `+` than `-`. If you claim a
conversion, that number must be in the log ("40 names, 0 conversions" or "1 conversion, 55/55 instructions").

### 7.2 The rename checklist (each item has cost a review round)

1. `config/symbols.txt` entry renamed in place, no duplicate left behind.
2. **Every** reference in `src/`: the definition, every prototype, every `bl`/`b` in asm blocks, every `extern`.
3. **The function's own labels too** — `lbl_fn_XXXXXXXX_*` inside its body → `lbl_<newName>_*`. You did this in
   `af5f17b` and it is now a requirement, because a later `grep fn_XXXXXXXX` otherwise finds a "leftover" and the
   reviewer (this one did) concludes the rename was incomplete.
4. **Prototypes in other translation units**: `src/game_bloom.c:6` still declares
   `extern void atn_TaskBase_isValid(void);` while the new prototype takes `atn_TaskBase*`. C does not diagnose
   that across units and the caller is asm that sets `r3` itself, so it links - but the next person who converts
   that caller to C will call it with no argument. Sweep the externs of anything you renamed or converted.
5. Verification: `ninja build/SLSEXJ/report.json` clean, and `python configure.py progress` **identical** (a rename
   cannot change bytes, so any movement is a mistake, not progress).

### 7.3 The evidence bar for a name (your `fn_802189EC` entry is the model)

That entry earned its keep: instruction bytes, the resolved address, the string xref chain through `_SDA2_BASE_`,
the allocation size (`0x6AC` = 7 x `0xF4`), and the adjacent accessors - and it **contradicted the dossier**, which
turned out to be wrong by an exact `0x420` in `r13`. So:

* cite the **instruction and its address**, not just the conclusion;
* resolve SDA-relative operands from the real bases (`_SDA_BASE_ = 0x808856C0`, `_SDA2_BASE_ = 0x808885A0`, both
  set by `__init_registers` at `0x80004210`) - never from a probe's `r13`;
* if a name contradicts `DEEPSEEK_HARNESS_HANDOVER.md`, **say so explicitly** in the log with the conflicting
  citation. That is the case where Track A's work is worth the most to Track B, and it happened once already.

### 7.4 Alternate one conversion per naming batch

Six batches have produced ~120 names and 3 conversions (`fn_80207F80`, `atn_TaskBase_isValid`,
`atn_Task_initCookie`). Track B's queue is now **`fn_8047A4C8` first** (see A2 - it is the task manager's real
constructor, and the Chapter-1 task-creation question hangs on it), then `fn_8036F268`, then `fn_800D7278`. One
conversion per session beats ten names for the port; both are welcome, and the log should say which it did.

### 7.5 Where the next naming batch should come from: `docs/TRACK_A_QUEUE.md`

Not from a subsystem sweep. Track B's probe logs contain **137 distinct routines**; 36 now carry human names and
**101 are still `fn_`/`lbl_`**. `docs/TRACK_A_QUEUE.md` ranks the unnamed ones by how often Track B's instruments
actually hit them (resolved against your `config/symbols.txt`, so it is regenerable and always current).

Evidence that this is the highest-yield target: batch 1 was aimed at the 12 routines behind one 64-PC audit and took
them from **0/12 named to 12/12**, which is why every probe now prints `name+0xOFFSET`. Batches 5-8 named ~186
functions and moved that number by **zero on the routines Track B touches** — good for Track A's own coverage, no
leverage on the port. The queue's top five alone cover 2 785 logged hits.

Take the top 10-15 of that list first, then alternate one A2-style conversion per batch.

## 8. The EFB-copy path, mapped from the binary (2026-11-03)

Track B's cave frame spends 13-26 ms/frame inside `d3d11_efb_copy_to_guest`: **249-255 calls per frame,
~1.4 Mpx in total** (`DEEPSEEK_HARNESS_HANDOVER.md` §5c.46 §9). "Which guest function issues those copies"
is therefore the most valuable name left on the board. This section is the static map, plus the one-run
experiment that turns it into an answer.

### 8.1 Every guest EFB copy site

`GXCopyTex` is `0x80615560` (already named; the split asm labels it `fn_80615560`). The retail DOL has
exactly **30 direct `bl` sites**, each mapped to its owning function extent in `config/symbols.txt`:

| site | owning function | site | owning function |
|---|---|---|---|
| `0x80071DE4` | `gx_copyEfbRectToTexObj` (was `fn_80071D80`) | `0x800AD818` | `fn_800AD648+0x1D0` |
| `0x800A9E20` | `layout_drawPane+0x604` | `0x800ADA9C` | `fn_800AD834+0x268` |
| `0x800AA08C` | `fn_800A9E64+0x228` | `0x800ADEF8` | `fn_800AD834+0x6C4` **loop** |
| `0x800AA0C0` | `fn_800A9E64+0x25C` | `0x800ADF50` | `fn_800AD834+0x71C` **loop** |
| `0x800AA190` | `fn_800A9E64+0x32C` | `0x800AE1DC` | `fn_800AD834+0x9A8` |
| `0x800AA398` | `fn_800A9E64+0x534` | `0x800AEC48` | `fn_800AE568+0x6E0` |
| `0x800ABD40` | `fn_800AB774+0x5CC` | `0x800AF980` | `fn_800AF544+0x43C` |
| `0x800ABF90` | `fn_800ABD94+0x1FC` | `0x800B055C` | `fn_800AFFEC+0x570` |
| `0x800ABFC4` | `fn_800ABD94+0x230` | `0x800B11C8` | `fn_800B105C+0x16C` |
| `0x800AC094` | `fn_800ABD94+0x300` | `0x800B3084` | `fn_800B2EA0+0x1E4` |
| `0x800AC828` | `fn_800AC6DC+0x14C` | `0x800B384C` | `fn_800B3770+0xDC` |
| `0x800B6AB8` | `fn_800B6A00+0xB8` | `0x800B8ED8` | `fn_800B8964+0x574` |
| `0x800B8FCC` | `fn_800B8F40+0x8C` | `0x800B9024` | `fn_800B8F40+0xE4` |
| `0x800C0568` | `gx_captureEfbToTexture+0x60` | `0x800C05EC` | `gx_captureEfbToTextureFmt+0x5C` |
| `0x800D74D4` | `tex_bakeCharacterTexture+0x25C` **loop** | `0x804ABC24` | `fn_804ABA2C+0x1F8` |

`GXCopyDisp` (`0x80615420`) has two: `0x8007188C` (`fn_800713D4+0x4B8`) and `0x80071CB8`
(`gx_syncFrameFifo+0x1BC`) - that is the frame-present path, not the 255.

### 8.2 Only four sites are per-item, and those are where 255/frame can come from

1. **`atn_Model_updateAnimation` (`0x800BDBC8`, called once per frame from `main+0x224`).** At
   `0x800BE94C-0x800BE978` it walks a texture-copy request table - count at `0x910(manager)`, 8-byte
   entries at `0x914` = `{texObj, slotIndex}` - and for every entry whose slot equals the model slot it is
   currently updating (`r24 = 0..0x14`) calls `gx_copyEfbRectToTexObj(manager, texObj)`: **one GXCopyTex per
   entry**. This is the only loop in the binary that copies once per queued entry.
2. **`layout_drawPane` (`0x800A981C`)** copies the pane's own rectangle
   (`GXSetTexCopySrc(0,0,w,h)` at `0x800A9E00`, `GXCopyTex` at `0x800A9E20`) and is itself called once per
   pane from `fn_800AF544`'s loops (`0x800AFA4C-0x800AFA90`, count at `0xc(r29)`).
3. **`fn_800AD834`** loop `0x800ADDF4-0x800ADFEC`: a mip chain - width and height are quartered each
   iteration (`srawi r19,r19,2`), copies at `0x800ADEF8`/`0x800ADF50`, cap of 8 slots.
4. **`tex_bakeCharacterTexture` (`0x800D7278`)** loop `0x800D73A0-0x800D7518`, one copy per bake step.

### 8.3 The one-run experiment that settles which one

Track B's hook is at the guest **BP 0x52** write, i.e. inside guest `GXCopyTex`. The guest's LR at that
moment is the return address of the `bl GXCopyTex` - **exactly one of the 30 site addresses in 8.1**.
Log `ctx->lr` there for the cave window (if `GXCopyTex` has already clobbered LR through its own calls,
walk `ctx->gpr[1]` one frame up instead), then look the value up in the table:

* `0x80071DE4` -> the copies come from `atn_Model_updateAnimation`'s queue flush (path 1);
* `0x800A9E20` -> per-pane HUD copies from `layout_drawPane` (path 2);
* `0x800ADEF8` / `0x800ADF50` -> a per-effect mip chain (path 3).

### 8.4 The area arithmetic already narrows it

255 calls at ~1.4 Mpx/frame is an average of **~5 500 px per copy ~= 80x56 = 640x448 / 8**, with at most one
full-screen copy. So the hot copies are **many small regions**, which exonerates the two
`gx_captureEfbToTexture*` helpers (single full-screen captures) and points at path 1 or path 2. A 640x448
copy is 287 kpx, so two of them alone would be 40% of the measured area.

### 8.5 Names added this session (4, all verified from their bodies)

| address | name | evidence |
|---|---|---|
| `0x80071D80` | `gx_copyEfbRectToTexObj` | `GXSetTexCopySrc(0,0,w,h)` from `src+0x3c/0x40`; `GXSetTexCopyDst(w,h,GXGetTexObjFmt(dst),0)`; `GXCopyTex(dst->data@0x28, clear)`; `__GXFlushPixelEngine` |
| `0x800A96AC` | `gx_allocTextureBuffer` | `GXGetTexBufferSize(w,h,fmt,mip)` -> `alloc(size, 0x20, type 6)` via the manager vtable -> `DCInvalidateRange`; 11 call sites, all copy setup |
| `0x800C0508` | `gx_captureEfbToTexture` | full framebuffer rect from the GX state object (`lbl_8087EEE0+0x3c/0x40`), fmt 6 (RGBA8), into `obj+0x774` |
| `0x800C0590` | `gx_captureEfbToTextureFmt` | same full-screen capture, caller-supplied format, into `obj+0x79c` |

### 8.6 Two corrections to carry forward

* **`GXInitLightObj` at `0x80615FF0` is not a light function.** Its body is `memset(obj, 0, 0x20)` plus
  `rlwimi` packing of the wrap/format fields - a 0x20-byte `GXTexObj`, i.e. **`GXInitTexObj`**. Every copy
  setup calls it as `(obj, buf, w, h, fmt, wrapS, wrapT, mipmap)`. `0x80616250` (`GXClampLightAngle`) is the
  matching `GXInitTexObjLOD`. The GX-light names between `0x80615D20` and `0x806166E0` were assigned by
  pattern and are shifted; do not cite them without reading the body.
* **The progress line in §0 is stale, and it moved again mid-session.** `44b3c55c` measures
  `7,424,972 / 7,477,608 B (18,017 functions)` here, not `7,425,512 / 18,054`; `44effb39` - Batches 89-94
  plus five decompile batches, 611 `asm void` conversions - measures `7,424,564 B (17,992 functions)`.
  Both are 99.29-99.30 %, i.e. the losses are invisible in the rounded line. A rename cannot move the
  number (verified: same HEAD, same split artifacts, rename applied and reverted both give 17,992), so the
  gap belongs to those conversion batches - a handful of conversions that are byte-*fuzzy* rather than
  byte-exact - and it needs its own bisect before more batches land on top of it.

## 9. The copy issuers, measured - and the call-site census (2026-11-04)

**§8.3 and §8.4 are superseded.** They were written before Track B had the runtime attribution and their
"249-255 copies/frame" premise is a units error (§9.1). §8.1 (the 30 `GXCopyTex` sites), §8.2 (the four
per-item sites) and §8.5/§8.6 (the four names, and the `GXInitTexObj` correction) stand.

### 9.1 What the copies actually are (measurement replaces the estimate)

Track B instrumented the guest BP `0x52` write with `TLS_GXCOPY_LR=1` (commit `e1afd9a6`,
`DEEPSEEK_HARNESS_HANDOVER.md` §5c.46 AP-CD §9 item 10) and decoded `LR` as `call site + 4`:

* **28 800 copies across 2 200 frames** - ~13 per frame averaged over the run, **8.3-8.5 per frame inside
  the cave window** - over **22 distinct call sites**, 79 of them through the wrapper
  `gx_copyEfbRectToTexObj`.
* The old "~255 copies/frame" was a **units error**: `g_efb_n` counts were printed per 30-frame window.
  A single copy therefore costs **2.3-3.1 ms**, not 54-100 µs. The **absolute** copy cost
  (19.6-26.0 ms, then 13.0-14.5 ms after the earlier fix) is unaffected - only its per-copy
  interpretation changes.

The 16 hottest issuers - **86.5 %** of all copies (the other six sites are the remaining 13.5 %):

| LR | copies | share | issuing function |
|---|---|---|---|
| `0x800A9E24` | 5 376 | **18.7 %** | **`layout_drawPane`** (`0x800A981C`, +0x604) |
| `0x800C056C` | 2 983 | 10.4 % | `gx_captureEfbToTexture` (+0x60) - **now 100 % C** |
| `0x800B9028` | 1 640 | 5.7 % | `fn_800B8F40` (+0xE4) |
| `0x800B8EDC` | 1 640 | 5.7 % | `fn_800B8964` (+0x574) |
| `0x800C05F0` | 1 640 | 5.7 % | `gx_captureEfbToTextureFmt` (+0x5C) - **now 100 % C** |
| `0x800AEC4C` | 1 608 | 5.6 % | `fn_800AE568` (+0x6E0) |
| `0x800ABF94`, `0x800ABFC8`, `0x800AC098` | 1 224 each | 4.2 % each | `fn_800ABD94` |
| `0x800AA090`, `0x800AA0C4`, `0x800AA194` | 1 131 each | 3.9 % each | `fn_800A9E64` |
| `0x800AC82C` | 1 021 | 3.5 % | `fn_800AC6DC` |
| `0x800B6ABC` | 813 | 2.8 % | `fn_800B6A00` |
| `0x800AF984` | 536 | 1.9 % | `fn_800AF544` |
| `0x800B0560` | 328 | 1.1 % | `fn_800AFFEC` |
| `0x800D74D8` | 189 | 0.7 % | `tex_bakeCharacterTexture` |
| `0x80071DE8` | 79 | 0.3 % | `gx_copyEfbRectToTexObj` |

So the copy budget is **one pane-draw function** (18.7 %), **two whole-screen capture helpers**
(16.1 %), and a long tail of UI/layout routines in `0x800A9E00-0x800C0600`. Readable C in
`layout_drawPane` is worth more to Track B than anything else on this list; that is why it is item 3 of
the work order, not item 5.

### 9.2 How the census below was made (reproducible, no game run)

Decode `orig/main.dol` directly; take function extents from `config/symbols.txt`; scan every word for
primary opcode 18 (`bl`/`bla`) with `LK` set; attribute each site to the enclosing extent; flag
`in_loop` when a later branch in the same function jumps back to at or below the site. This is
**independent of `asm/`**, so it cannot be fooled by a stale rename - the reason it is preferred over
grepping the split output. No emulator, no runner, no lock.

### 9.3 `PSMTXConcat` (`0x805F89F0`) - 913 sites / 230 callers

The single most-called matrix routine in the game. Top callers (`(n)` = how many of those sites are in
a loop):

| caller | sites | what it is |
|---|---|---|
| `fn_8022DD1C` | 26 | texture-cache neighbours `texCache_allocateSlot`, `tex_initDescriptor` |
| `fn_8012A288` | 16 | enemy path/steering - `path_getFollowerNode`, `enemy_updateNavSteering` |
| `fn_80358A5C` | 15 (15) | **all 15 in loops** |
| `fn_803FEF78` | 15 | battle - `chain_attack_changeState` |
| `fn_80497874` | 12 (12) | all in loops |
| `fn_8056E91C` | 12 (12) | all in loops |
| `fn_8022C9C8` | 11 | |
| `fn_80278634` | 9 (8) | |
| `fn_802915F4` | 9 | |
| `fn_802921F8` | 9 (9) | all in loops |

### 9.4 `PSVECMag` (`0x805F9940`) - 655 sites / 367 callers

| caller | sites | what it is |
|---|---|---|
| `fn_8022DD1C` | 10 | same texture-cache function as above - it is the hot spot of the whole math API |
| `fn_80230F3C` | 10 | |
| `fn_801E8534` | 9 | |
| `fn_8026D0F8` | 9 | |
| `fn_8026DB8C` | 8 (6) | |
| `fn_800F3EF4` | 6 (6) | all 6 in loops |

Scale for context: `PSMTXMultVec` 973 sites / 565 callers, `PSVECNormalize` 877 / 576. SDK math is
spread thin - the tail is the game, not the library - so converting the two or three `fn_` hot spots
above buys more than converting the routines themselves (which are already C in `src/`).

### 9.5 `model_updateBoneTransforms` is named but is **not** C

`0x800BDB58`, 0x70 B, body is still inline `asm` at `src/game_model.c:228`. **It is not skinning** -
despite the name it appends a `{matrixPtr, weight, slot}` record (stride 0x10) to a **ring buffer**
(`head +0xF8`, `cap +0xF4`, `count +0xA0`) and links it into a per-slot list at `+0x50`. 66 sites / 36
callers, dominated by `minimap_renderOverlay` 11, `hud_updateTargetReticle` 8 and `fn_800A9558` 8; its
0.5 % belongs to those callers, not to a skinning path. Name is fine; the C is the missing piece.

### 9.6 Two conversions landed this session, and what each cost

Both are byte-exact at 100.0 % (objdiff), unit `main/game_motion` 20/20 at 100 %, ninja green,
`orig/main.dol: OK`, progress unchanged - conversions cannot move the progress line, only the C share.

1. **`gx_captureEfbToTexture` (`0x800C0508`, 136 B)** - the #2 copy issuer. Body: full-framebuffer RGBA8
   capture into `obj+0x774`, size from the GX framebuffer state at `lbl_8087EEE0+0x3c/0x40`, then
   `__GXFlushPixelEngine`. Three things had to be right and each cost an iteration:
   * the clear flag must be a **`u32` parameter with `(u8)` at the call site** - a `u8` parameter makes
     MWCC 1.0 trust the ABI and drop the `clrlwi r4, r29, 24` the target has;
   * declare `w` then `h` but **assign `h` then `w`** - declaration order picks the callee-saved
     register, statement order picks the load order;
   * the destination pointer is `*(u32 *)((u8 *)obj + 0x774)`, not a `GXTexObj` field.
2. **`gx_captureEfbToTextureFmt` (`0x800C0590`, 288 B)** - same capture at `+0x79c`, then builds a
   texobj over the pixels at `obj+0x77c` (`GXInitTexObj` = the symbol named `GXInitLightObj`, then
   `GXInitTexObjLOD` = `GXClampLightAngle`, LOD/bias 0.0f from `lbl_80881088`), keeping format 0x16 and
   forcing 3 (`GX_TF_IA8`) for every other format. Reached 92.9 % (21 diffs) from two leads that were
   already paid for, then 100 % once the third was found:
   * the format parameter must be **`s32`** - the target's `cmpwi r29, 0x16` is a **signed** compare and
     a `u32` gives `cmplw`;
   * the format argument must **not** be copied into a local - a `u32 mode = fmt;` steals `r31`, which
     the target gives to `w`;
   * **the texobj address must be formed from a byte-pointer local.** Writing
     `(void *)((u8 *)obj + 0x77c)` twice makes MWCC 1.0 CSE the address into `r31` and carry it across
     both calls - two extra instructions, and every register shifts (`fmt->r31`, `w->r30`, `h->r29`
     instead of `fmt->r29`, `w->r31`, `h->r30`). Introducing `u8 *p = (u8 *)obj;` and using `p + 0x77c`
     gives the target's two independent `addi r3, r27, 0x77c` and the whole function falls into place
     (**72/72 instructions, 0 diffs**). `lbl_80881088` also had to be declared `f32` (it is
     `.sdata2 data:float`, value `0.0f`) rather than `u32`.

### 9.7 Three notes for the next agent

* **The verified baseline is 99.77 % fuzzy / 99.29 % matched / 99.77 % linked (999 / 1025 files), code
  7,424,564 / 7,477,608 B (17,992 / 18,155 functions), data 800 / 1,432,252 B.** §0 and §8.6 still
  quote the `18,054`-function line; it is not reproducible from a clean `configure.py` + `ninja`, and
  the matched-function count moves by ~25 with **no source change** depending on which
  `build/SLSEXJ/{obj,asm}` split artifacts are on disk. Pin the artifact state before bisecting
  anything.
* **If `ninja` hangs at startup** (0 CPU, no child process, `MWCC` line never printed) it is blocked
  acquiring `.ninja_lock` - a DSH file-sandbox artefact, not a build problem. Re-run with full file
  access, or invoke `build\compilers\Wii\1.0\mwcceppc.exe` with the command from
  `ninja -t commands build/SLSEXJ/src/<unit>.o` (a single unit is ~0.2 s, so the direct call is the
  cheaper loop anyway).
* **Stale no-argument prototypes remain in the callers' units.** `gx_captureEfbToTexture` is called from
  C only in `game_motion.c`, but nine other units still declare `extern void gx_captureEfbToTexture(void);`
  (and `game_texture.c` the same for `...Fmt`) because their calls are still inline `asm`. That is
  link-safe today and will bite the first agent who converts one of those callers to C - fix the
  declaration in the same commit as that conversion, as `game_motion.c` does here.

### 9.8 The per-TU `.sdata2` constant pool blocks conversions, and it is invisible in the source

This is the trap that stops small conversions in still-mostly-`asm` units, and it looks like a
compiler-mismatch bug until you see it. It was found on `fn_800B6A00` (`0x800B6A00`, **400 B, 100
instructions**, the 2.8 % copy issuer at `src/game_texture.c`), which reached **95.7 %** with 7 diffs
and could not be closed.

**The symptom.** The only remaining diff is one instruction in the float tail:

```
target:   lis r6, lbl_80732E98@ha        mine:   (nothing)
          lfd f6, lbl_80732E98@l(r6)             lfd f6, <magic>@sda21
```

Four bytes, and it makes the function 396 B instead of 400 B - so it is not "close", it is *wrong*.

**The cause.** `lbl_80732E98` is `.rodata:0x80732E98`, `.double 4503601774854144` =
`0x4330008000000000` = **2^52 + 2^31**, i.e. the constant MWCC 1.0 generates for `(f32)(unsigned)`
conversions. Where *that generated constant lives* is a **per-translation-unit** decision:
`-sdata2 48` puts a TU's generated float/double constants in `.sdata2` until the TU's pool reaches 48
bytes, then spills to `.rodata`. The retail `game_texture.c` TU was real C and its pool is full - the
run at `0x80880F50-0x80880F84` (`16, 32, 128/0, 0/0, 0, 32, 16, 0.25, 0.5, 0, 2, 1`) is that pool - so
the magic spilled to `.rodata` and is referenced far (`@ha`/`@l`). Today the same TU is all inline
`asm`, which only *names* those constants, so its pool starts empty, the magic lands in `.sdata2`, and
MWCC emits the one-instruction `sda21` form. **No amount of source shaping fixes this.**

**Proof.** Recompiling that one unit with `-sdata2 0` (all constants far) makes the function match
**100 %: 100/100 instructions, 400 B, 0 diffs.** The C itself is correct; only the constant's section
was wrong. The verified body is at the end of this section so it does not have to be re-derived.

**What this means for the work order.** Any conversion whose target contains a *compiler-generated*
float/double constant - `(f32)`/`(f64)` casts of integers, float literals that are not already named
symbols - is blocked until that TU has ≥48 B of its own C-generated `.sdata2` constants. The
`src/game_texture.c` UI cluster is exactly such a TU, which reframes item 4 of the work order: those
functions are not "hours of register fiddling", they are **blocked behind converting the same file's
other float-using functions first**. It also plausibly explains the ~25 byte-*fuzzy* conversions that
§8.6 could not attribute - the signature to look for is the `@ha`/`@l` pair above versus a lone `sda21`
load.

Two ways forward were proposed here and **both are now disproved - see §9.12**. The 48-byte pool
correctly explains *which* functions are blocked, but filling it does not unblock them: the constant
would still be a *compiler-generated local* symbol carried in our own object, which objdiff records as a
data-section diff. Read §9.12 before spending time on this.

The verified C (100 % under `-sdata2 0`; needs `fn_806163C0`/`fn_806163E0` declared as returning `u32`
taking `void *`, `fn_80615190(void *, u32)`, `fn_8005DFC8(u32,u32,void*,u32,f32,f32,f32,f32,f32)`,
`fn_800B3454(void *)`, `seq_stepPlaybackTimer(void *)`, the `GX*` copy/z prototypes, and
`lbl_80880F68/6C/70/74` as `f32`):

```c
void fn_800B6A00(void *p)
{
    u32 *gx = (u32 *)lbl_8087EEE0;
    u8 *b = (u8 *)p;
    u16 h;
    u16 w;
    void *dest;
    u32 v;
    u32 packed;
    u8 bytes[4];

    w = (u16)fn_806163C0(b + 0x5c);          /* GXTexObj width  */
    h = (u16)fn_806163E0(b + 0x5c);          /* GXTexObj height */

    v = gx[0x12];                            /* framebuffer clear colour, AARRGGBB */
    dest = (void *)*(u32 *)(b + 0x84);
    bytes[0] = (u8)(v >> 16);                /* -> GXColor {r,g,b,a} */
    bytes[1] = (u8)(v >> 8);
    bytes[2] = (u8)v;
    bytes[3] = (u8)(v >> 24);
    packed = *(u32 *)bytes;
    fn_80615190(&packed, 0xffffff);          /* GXSetCopyClear(colour, 0x00FFFFFF) */

    GXSetZMode(1, 3, 1);
    GXSetTexCopySrc(0, 0, w, h);
    GXSetTexCopyDst(w, h, 4, 0);             /* GX_TF_RGB565 */
    GXCopyTex(dest, 1);
    __GXFlushPixelEngine();

    fn_800B3454(p);
    seq_stepPlaybackTimer((void *)lbl_8087EEE0);

    if (*(u32 *)(lbl_8087EFA8 + 0x308) != 0) {
        s32 fw = *(u32 *)(lbl_8087EEE0 + 0x3c);   /* s32: the target divides signed */
        s32 fh = *(u32 *)(lbl_8087EEE0 + 0x40);

        fn_8005DFC8(lbl_8087EEB0, 0xffffffff, b + 0x5c, 0,
                    lbl_80880F6C, (f32)(fh - fh / 4) - lbl_80880F70, lbl_80880F68,
                    (f32)fw * lbl_80880F74, (f32)fh * lbl_80880F74);
    }
}
```

Two details in that body are worth keeping even if the function has to be re-derived later: the `gx`
pointer local is what makes MWCC hoist `lwz r31, lbl_8087EEE0` above the two calls and then reuse `r31`
for `h`, and the two `(f32)` arguments must be in exactly that order - the first is the *bottom quarter
cut* (`fh - fh/4`) minus a constant, the second and third are `fw`/`fh` scaled - which is the opposite
of what the linear reading of the target's tail suggests.

### 9.9 What the gates actually prove (`orig/main.dol: OK` is not a byte comparison)

Worth fixing before anyone leans on it again:

* `orig/main.dol: OK` comes from `rule check = dtk.exe shasum -c orig\main.dol.sha1 -o build/SLSEXJ/ok`.
  `orig/main.dol.sha1` contains `ed4f97b8...  orig/main.dol`, i.e. **the hash of the input file**, and
  `shasum -c` verifies that **input**. It proves nobody edited the retail DOL; it says nothing about the
  build. Direct check: `orig/main.dol` hashes to `ed4f97b8...` (8,178,976 B) while
  `build/SLSEXJ/main.dol` hashes to `7d0c448f...` (8,105,408 B). The build is **not** byte-identical to
  the retail DOL, and the check still prints OK - verified by making a function 4 bytes short and
  watching the check pass.
* The real byte comparison is the `dol_diff` target (`dtk.exe dol diff config.yml
  build\SLSEXJ\main.elf`), and **it currently fails on the first symbol**: `Expected to find
  _eti_init_info (type Object, size 0x20) at 0x80008194 / Instead, found ... size 0x30 at 0x80006C48`.
  That failure is **pre-existing** - it reproduces with `src/game_motion.c` reverted to `41238a96` - so
  it is not caused by these conversions; but it means the project has no working end-to-end DOL
  comparison today.
* Therefore the only gates that mean anything right now are the objdiff ones: **per-function 100.0 %,
  unit all-100 %, and the `PROGRESS` line not dropping.** Treat `orig/main.dol: OK` as a
  "the retail DOL is still pristine" guard only.

### 9.10 Which targets are convertible *today*: the far-form float triage

§9.8 gives a mechanical test, so the work order can be filtered instead of discovered the hard way. A
compiler-generated float/double constant that the retail TU spilled to `.rodata` is loaded **far**:
`lis rN, sym@ha` + `lfs/lfd f, sym@l(rN)`. A constant that stayed in `.sdata2` is loaded `sda21`. So:
**a function containing any far-form `lfs`/`lfd` needs a generated constant, and is blocked** until its
TU has produced 48 B of `.sdata2` constants of its own. (`fctiwz`+`stfd`+`lwz` - float *to* int - needs
no constant and is not a blocker.)

Scanning every `lfs/lfd ... @l(rN)` in `asm/asm/auto_0*_text.s` and bucketing by `config/symbols.txt`
extent gives the whole copy-issuer list in one pass:

| function | size | instrs | far-form floats | verdict |
|---|---|---|---|---|
| `layout_drawPane` | 1592 | 398 | 1 (`lbl_80732B30`) | **blocked** (item 3) |
| `fn_800B8F40` | 1564 | 391 | 1 (`lbl_80732ED0`) | blocked |
| `fn_800B8964` | 1500 | 375 | 2 | blocked |
| `fn_800AE568` | 1900 | 475 | 2 (`lbl_80732C78`) | blocked |
| `fn_800ABD94` | 2144 | 536 | 4 (`lbl_80732BB0/BB8`) | blocked |
| `fn_800A9E64` | 2144 | 536 | 2 (`lbl_80732B30`) | blocked |
| `fn_800AC6DC` | 1500 | 375 | 3 (`lbl_80732BE8`) | blocked |
| `fn_800B6A00` | 400 | 100 | 1 (`lbl_80732E98`) | blocked (C is verified, §9.8) |
| `fn_800AF544` | 2300 | 575 | 2 (`lbl_80732C78`) | blocked |
| `fn_800AFFEC` | 2224 | 556 | 2 (`lbl_80732CC0`) | blocked |
| `fn_800AB774` | 1552 | 388 | 1 (`lbl_80732BB0`) | blocked |
| `fn_800AD834` (mip chain) | 3380 | 845 | 3 (`lbl_80732C30`) | blocked |
| **`tex_bakeCharacterTexture`** | **1252** | **313** | **0** | **convertible - the largest unblocked copy issuer** |
| **`gx_copyEfbRectToTexObj`** | **132** | **33** | **0** | **convertible - done, §9.11** |

That is the whole point: **item 3 and ten of the twelve item-4 functions are blocked by one 8-byte
constant each**, not by register work. `tex_bakeCharacterTexture` (`0x800D7278`) is the one large
unblocked issuer, and it is also one of the four per-item sites of §8.2 (path 4, the bake step), so it
is the natural next conversion.

**How to unblock a TU (the pool-order rule).** The retail TU's `.sdata2` constants are laid out in
compilation order, so the *earliest* ones were generated before the pool hit 48 B. Convert a TU's
functions in that order - the ones whose generated constants sit at the low `.sdata2` addresses - and
each one lands in `.sdata2` in *your* build too (pool still under 48 B), matching. Once your build has
generated 48 B, the next constant spills to `.rodata` and that function matches as well. The pool
boundary is visible directly: the first function that needs a far-form load is the first one past the
cap. For the UI cluster that means `layout_drawPane` / `fn_800A9E64` are the *last* of their TU, not the
first - the opposite of the order the copy-share table suggests.

### 9.11 `gx_copyEfbRectToTexObj` (`0x80071D80`, 132 B) - 100.0 %, first try

The wrapper every `atn_Model_updateAnimation` queue flush goes through (79 copies, §9.1). It reads the
source rect size from the GX state object, asks the destination texobj for its format, and copies:

```c
void gx_copyEfbRectToTexObj(void *src, void *tex)
{
    GXSetTexCopySrc(0, 0, (u16)*(u32 *)((u8 *)src + 0x3c), (u16)*(u32 *)((u8 *)src + 0x40));
    GXSetTexCopyDst((u16)*(u32 *)((u8 *)src + 0x3c), (u16)*(u32 *)((u8 *)src + 0x40),
                    fn_80616400(tex), 0);
    GXCopyTex((void *)*(u32 *)((u8 *)tex + 0x28), 0);
    __GXFlushPixelEngine();
}
```

**33/33 instructions, 0 diffs.** Why it falls out with no fuss: the rect fields are referenced *twice*
from `src` rather than cached in locals, so MWCC re-loads them per call exactly as the target does -
had they been `u32 w = ...; u32 h = ...;` the second call would have reused callee-saved registers and
the whole body would have shifted. `fn_80616400` (`0x80616400`, `lwz r3, 0x14(r3)` + `blr`) is
`GXGetTexObjFmt`. `game_script.c` needed the same four `GX*` prototypes plus
`u32 fn_80616400(void *)`; the `GXCopyTex` clear flag is a plain literal `0`, so no `clrlwi` appears and
the `u8` parameter is correct there.

### 9.12 Correction to 9.8: the blocker is **data ownership**, not the pool

§9.8 said "convert the TU's earlier functions, the pool fills, and the blocked function then drops in".
**That is wrong**, and the experiment that disproves it takes two minutes:

* Take `gx_captureEfbToTextureFmt` (100.0 % as committed) and replace its `lbl_80881088` arguments with
  the literal `0.0f`. Instructions: **72/72 identical, 0 diffs**. objdiff score: **99.861, not 100.0**.
* The residual is a **data diff**: the object gains `.sdata2=4` and objdiff reports
  `DATA DIFF: [.sdata2-0] size=4`. The reference object has **no** `.sdata2` section at all - the retail
  `.sdata2` bytes are owned by the separate split data objects (`asm/asm/auto_11_*_sdata2.s`), not by
  the code object.
* The same effect was already visible in the `fn_800B6A00` `-sdata2 0` run: 100/100 instructions, 99.9 %.

So the rule is architectural, not a compiler quirk:

> **A function is convertible to 100.0 % only if every constant it touches already exists as a named
> symbol.** Anything the compiler must *generate* - a float/double literal, the `(f32)(unsigned)`
> magic, a jump table, a string, a `static const` - becomes a section in our object, and the reference
> object has no matching section. The instructions match; the object does not.

That is why every conversion in this file references `lbl_80881088`, `lbl_8087EEE0`, `lbl_80880D28`… by
name: named externs generate no data.

**Consequences.**

1. §9.10's far-form test is still the right triage - it finds exactly the functions that would need a
   generated constant - but "blocked" is *terminal under the current build*, not "blocked until the pool
   fills". `layout_drawPane` and the ten blocked copy issuers need a **data-matching milestone** (let C
   own `.sdata2`/`.rodata` for a section, drop the corresponding split data object, then conversions may
   generate constants) before they can be finished. That is a project decision - it changes what
   "matched" means for every unit at once - and should not be started casually.
2. **The conversion work available today is the "ready" set**, i.e. functions with zero far-form float
   loads. Per TU (from the triage):

| TU | convertible now | instructions |
|---|---|---|
| `game_script.c` | `gx_copyEfbRectToTexObj` - done, §9.11 | 33 |
| `game_layout.c` | `fn_800AA6C4` (134), `fn_800AA8DC` (337), `fn_800A9E54` (4), `fn_800AAE20` (3) | **478** |
| `game_texture.c` | `fn_800B64DC` 54, `fn_800B68BC` 54, `fn_800B6BEC` 33, `fn_800B678C` 27, `fn_800B6994` 27, `fn_800B67F8` 26, plus eight stubs ≤ 33 (`fn_800B6B90`, `fn_800B687C`, `fn_800B6878`, `fn_800B6860`, `fn_800B675C`, `fn_800B671C`, `fn_800B66E0`, `fn_800B66A4`, `fn_800B6684`) | **~400** |
| `game_texture.c` | `tex_bakeCharacterTexture` (313) - **not** blocked, the largest ready copy issuer | 313 |

3. The triage's `minAddr` column has a second use: it is the **retail compilation order** of the TU
   (float constants are emitted in source order), so it shows which functions the retail compiler saw
   first. Both `game_layout.c` (`0x80880D28` → `0x80880D74`) and `game_texture.c`
   (`0x80880F54` → `0x80880F74`) stop at 32 B of float constants before spilling to `.rodata`
   (`0x80732B30`, `0x80732E98`, `0x80732ED0`, …), i.e. the 48-byte cap includes alignment padding.

**Reusable method.** `build/poolscan.ps1` / `build/poolorder.ps1` in this session's clone implement it:
index every `lfs`/`lfd` in `asm/asm/auto_0*_text.s`, classify `@sda21(` as near and `@l(` as far,
bucket by `config/symbols.txt` extent, print per-TU tables. ~40 lines of PowerShell - worth re-writing
rather than rediscovering.

### 9.13 `model_updateBoneTransforms`: 97.5 %, three register names from done

§9.5 flagged that this function is named but not C, has 66 sites / 36 callers, and is a ring-buffer
append (not skinning). It is **not** blocked (zero far-form float constants), it is 112 B / 28
instructions, and the reconstruction below reaches **97.5 %: 28/28 instructions, identical 112 B, no
structural diff** - the only remaining differences are three register *names*. It is not committed,
because a 97.5 % function lowers the matched-byte line.

What it does (verified from the body, and it corrects the earlier guesses):

```c
void model_updateBoneTransforms(void *mgr, void *matrix, u32 slot, f32 weight)
{
    u8 *m = (u8 *)mgr;
    s32 head;
    s32 next;
    u8 *rec;

    if (*(u32 *)(m + slot * 4) == 0) {          /* per-slot list head must be non-NULL */
        return;
    }

    head = *(s32 *)(m + 0xf8);                   /* ring write cursor   */
    next = head + 0x10;                          /* stride 0x10         */
    if (next > *(s32 *)(m + 0xf4)) {             /* *signed* compare vs cap */
        rec = 0;
    } else {
        *(s32 *)(m + 0xf8) = next;
        rec = (u8 *)(*(u32 *)(m + 0xf0) + head); /* base + old cursor   */
    }
    if (rec == 0) {                              /* wrap -> silently drop */
        return;
    }

    *(u32 *)(rec + 0x0) = (u32)matrix;           /* record: {matrixPtr, weight, slotLink} */
    *(f32 *)(rec + 0x4) = weight;
    *(u32 *)(rec + 0x8) = 0;

    *(u32 *)(rec + 0x8) = *(u32 *)((u8 *)m + slot * 4 + 0x50);   /* push onto slot list */
    *(u32 *)((u8 *)m + slot * 4 + 0x50) = (u32)rec;
    *(u32 *)((u8 *)m + slot * 4 + 0xa0) = *(u32 *)((u8 *)m + slot * 4 + 0xa0) + 1;  /* count++ */
}
```

**The exact remaining diff** (target → ours):

```
slwi r7,r5,2          ->  slwi r5,r5,2           (slot*4 temp)
lwzx r0,r3,r7         ->  lwzx r0,r3,r5
addi r5,r6,0x10       ->  addi r7,r6,0x10        (next)
cmpw r5,r0            ->  cmpw r7,r0
stw  r5,0xf8(r3)      ->  stw  r7,0xf8(r3)
add  r5,r0,r6         ->  add  r6,r0,r6          (rec)
stw  r4,0(r5)  (x3)   ->  stw  r4,0(r6)  ...
stfs f1,4(r5)         ->  stfs f1,4(r6)
```

Target: `head`→r6, `next`→r5, `rec`→r5 (rec reuses next's register), `slot*4`→r7.
Ours: `head`→r6, `next`→r7, `rec`→r6 (rec reuses *head*'s register), `slot*4`→r5.

So MWCC coalesced the record pointer onto `head` where the retail compiler left it on a fresh register
that happened to be `next`'s. Ten variants were tried - all six declaration orders of
`head`/`next`/`rec` (96.9-97.5 %), `rec` as `u32`, `m` as `u32 *`, and no `m` local at all (79-90 %) -
and none moved the allocation. Next things worth trying, in order: making `next`'s live range end
before `rec` is defined (e.g. computing `rec` from a *second* load of `0xf8` so the value is not a
shared local), or forcing `rec` into a fresh register with a dummy third branch. Everything else about
this function is solved, so it should be a short job from here.

### 9.14 `tex_bakeCharacterTexture` is a multi-session target, not an afternoon

§9.10 named it the largest *unblocked* copy issuer (1252 B / 313 instructions, zero far-form floats),
so it is available. It is also the hardest shape in the UI cluster:

* `stmw r14, 0x48(r1)` - **all 18 callee-saved registers are live at once** (r14-r31), so every
  declaration-order guess perturbs a large fraction of the 313 instructions;
* three nested loops plus a fourth inner loop (`26` `lbl_` labels), one with a `bdnz` and an `rlwimi`
  nibble swizzle;
* two virtual dispatches through a vtable (`lwz r12, 0x0(r3)` / `lwz r12, 0xc(r12)` / `bctrl`);
* 13 helper calls (`GXGetTexBufferSize`, `GXCopyTex`, `GXSetTexCopySrc/Dst`, `GXDrawDone`, `GXFlush`,
  `memset`, `DCInvalidateRange`/`DCFlushRange`, `seq_setViewportAndScissor`, `fn_800C0FBC`,
  `fn_800D6E48`, `fn_806163C0/E0/400`, `fn_80478198`, `fn_806140C0`, `gx_drawScreenQuad`,
  `seq_stepPlaybackTimer`).

For comparison, this session's successful conversions were 33-72 instructions with 2-5 live
callee-saved registers. Reconstructing 313 instructions with an 18-register frame is a multi-pass job
of the same class as `layout_drawPane`, and it should be budgeted as one - start it when there is room
for 30+ objdiff iterations, not at the end of a session. Its loop structure and helper list are already
mapped in §8.2 (path 4, `0x800D73A0-0x800D7518`, one copy per bake step) if that helps.


### 9.15 Batches 1-2 in game_texture.c (six conversions, 420 B)

Continuing the ready set from §9.12 after layout_drawPane turned out to be blocked:

| function | bytes | what it does |
|---|---|---|
| `fn_800B6684` | 32 | `__construct_new_array(lbl_807C74A0, mission_updateStub, 0, 0xc, 0x10)` - element ctor is `mission_updateStub` |
| `fn_800B66E0` | 60 | EFB capture into `lbl_8087EFB4` then `fn_800B33A8(p)` |
| `fn_800B671C` | 64 | dtor guard: `if (p && count > 0) dtor_80084684(p); return p;` |
| `fn_800B687C` | 64 | same dtor guard (a second copy of the same helper shape) |
| `fn_800B6994` | 108 | viewport/scissor from the texobj at `p+0x5c`: `seq_setViewportAndScissor(gx, 0, 0, w, h)` |
| `fn_800B6B90` | 92 | destructor: frees the `atn_LH_Texture` at `p+0x5c`, then conditionally dtor's the object |

All six are 100.0 % and unit `main/game_texture` is all-100. Three things they cost, all reusable:

* **`dtor_80084684` takes ONE argument, not two.** The target calls it after `atn_LH_Texture_destructAndFree`
  without setting `r4`; a two-argument prototype forces an `mr r4, r31` and makes `fn_800B6B90`
  96 B instead of 92 B. The `count > 0` test in the source is a guard on the caller's own parameter,
  not an argument.
* **Do not cache call-argument address expressions in a local.** `fn_800B6994` first came out 4 B
  long because `(u8 *)p + 0x5c` was CSE'd into a register and each call became `mr r3, r31`; the
  target has two independent `addi r3, r29, 0x5c`. Same lesson as §9.6's texobj address, and the same
  fix: form it from a byte-pointer local and let each call re-materialise it.
* **`fn_800B6678`-class register swaps are the wall.** Four functions were attempted and reverted at
  96.9-99.6 % with **identical instruction counts and sizes**, differing only in which of two temporaries
  got `r5` versus `r6`/`r7`: the two vtable constructors `fn_800B66A4` (60 B, 97.7 %),
  `fn_800B675C` (48 B, 97.5 %), `fn_800B6BEC` (132 B) and the virtual-dispatch loop `fn_800B678C`
  (108 B, 99.6 %, where the target chains both vtable loads through `r12` and C codegen insists on an
  intermediate register). Declaration order, `u32 *` vs `u8 *` bases, hoisted locals, store order and
  `void /*` casts were all tried; none moved the allocation. Budget these as "known-shape, stuck on
  allocation" rather than as fresh work.

**Tooling hazard worth knowing.** The splice helper writes the file *before* compiling, so a failed
variant leaves the file modified - and an over-wide `Start..Next` range silently deletes whatever sits
between the two anchors. That is how `fn_800B6878` (an empty function whose only reference is a vtable
slot in `.data`) disappeared: the compile still succeeded, and the loss only surfaced as
`undefined: 'fn_800B6878'` at **link** time. Two guardrails now exist in this clone's helper: a
`MaxLines` span check, and the habit of running `git diff --stat` plus a full
`ninja` (not just the unit) after every splice batch.

### 9.16 Batch 3: fourteen asm blocks became C at 100.0 %, and the walls are now named precisely

This session retired **14 hand-written asm blocks** (1 684 B) into matching C with **no change to the
progress numbers** (conversions are byte-neutral: the asm already scored 100.0). Landed in
`src/game_draw_2d.c` (13) and `src/game_pane.c` (1):

| unit | function | bytes | instrs | what it is |
|---|---|---|---|---|
| game_draw_2d | `fn_800B2E18` | 16 | 4 | tail-call wrapper: `fn_800502A8(d, (u8 *)a + 0x30)` |
| game_draw_2d | `fn_800B2E5C` | 64 | 16 | dtor guard (§9.15 shape) |
| game_draw_2d | `fn_800B322C` | 64 | 16 | dtor guard, same body |
| game_draw_2d | `fn_800B3878` | 64 | 16 | dtor guard, same body |
| game_draw_2d | `fn_800B38B8` | 64 | 16 | dtor guard, same body |
| game_draw_2d | `fn_800B38F8` | 64 | 16 | dtor guard, same body |
| game_draw_2d | `fn_800B3938` | 64 | 16 | dtor guard, same body |
| game_draw_2d | `fn_800B320C` | 28 | 7 | tail-call wrapper: `route_createSegment(q, *(u32 *)(p+8), p+4, 0, 0)` |
| game_draw_2d | `fn_800B375C` | 20 | 5 | `lbl_8087EFB0 = 0; *(u32 *)(tex + 0x954) = 0;` |
| game_draw_2d | `fn_800B3C3C` | 140 | 35 | 5-iteration free loop + vtable store + dtor |
| game_draw_2d | `fn_800B33A8` | 172 | 43 | sprite-batch begin: GX state + `p->14 & 1` |
| game_draw_2d | `fn_800B365C` | 256 | 64 | two GX batches + param copy (`GXSetTexCopySrc/Dst`, `GXCopyTex`) |
| game_draw_2d | `fn_800B23C8` | 436 | 109 | route-node builder: 11 straight-line calls |
| game_pane | `fn_800AC5F4` | 232 | 58 | texture-pane ctor (alloc, light obj, clamp angle) |

**The ready set is much larger than §9.12 said.** §9.12's triage only listed functions that *touch a float
constant*, because that is what the far-form test detects. A function with **no** float constants at all is
invisible to that test and equally convertible. Corrected inventory of asm blocks per unit:

| unit | asm blocks | with zero far-form floats (convertible) |
|---|---|---|
| `game_draw_2d.c` | 28 | **25** |
| `game_pane.c` | 6 | 2 |
| `game_layout.c` | 5 | 2 |

So the near-term ceiling in these three units alone is ~30 blocks / ~5 KB, not the 12 functions §9.12 listed.
Also, §9.12's guess that `fn_800AA6C4` (134 instrs) is "nine 4x4 matrix templates + vtable" is close but the
shape is hostile: it builds nine `s * identity` 4x4 matrices **on the stack** from two `.sdata2` floats
(`lbl_80880D50/0D54`) and copies them into `p+8, +0x18, ...` with interleaved `psq_l`/`psq_st`, frame `0xd0`.
Reproducing MWCC's exact interleaving of those 134 instructions is a scheduling problem, not a semantics one.

#### Tools (in `build/`, gitignored, rewrite from these descriptions)

* `cvt.ps1 -File -Names -Unit` — replaces `asm void NAME(void) { ... }` with C from `build/cv/NAME.c`,
  **derives the forward declaration from the definition's own signature line** (so the "redeclared as"
  trap cannot recur), rebuilds one unit and prints the per-function diff. Guards: the anchor is the exact
  header + a column-0 `}`, a `MaxLines` span check, and the file's `asm void` count must fall by exactly
  `-Names.Count`.
* `swp.ps1 -File -Name -Bodies a.c,b.c,... -Unit -Sym` — sweeps candidate bodies for a function that is
  already C, leaves the best-scoring one in place, prints every score. This is the iteration engine.
* `rev.ps1 -File -Names` — restores an asm block *and* its declaration from `HEAD`. A 96-99 % body lowers
  the matched-byte line, so an unconvertible function must go back to asm; this makes that one command.

#### Lessons that cost iterations

1. **The compile must be checked before the score is trusted.** If the unit build fails, the old `.o` stays
   and objdiff reports the *previous* — sometimes 100.0 % — result. Two conversions "succeeded" this way
   before the failure was noticed. Always confirm exit 0.
2. **A float constant declared `extern u32` silently emits a u32->f32 conversion.** `f32 v = lbl_80880F00;`
   with `extern u32 lbl_80880F00;` produces `lwz` + stack round-trip + `lfs` + `fsubs` with the `0x4330`
   magic: 3-5 extra instructions, a bigger frame, and a cascade of register-name diffs that looks like an
   allocation problem. It is not — declare the constant `f32`. This alone explained the first failures of
   `fn_800B2D2C` and `fn_800B326C`.
3. **Every register set before a `bl` is an argument, including duplicates.** `town_registerInteractionPoint`
   takes **8** args and its 5th and 6th are both `lbl_80732C00` (`lis r7` then `mr r8, r7`);
   `GXClampLightAngle` takes **9**. Reading only the `li rN` lines misses the `mr r8, r7` duplicate and
   under-counts by one, which shows up as an 8-byte-short function at ~96 %.
4. **A callee's return value can be the next call's argument with no instruction in between.** In
   `fn_800AC5F4` the context passed to `town_registerInteractionPoint` is the return value of
   `dungeon_initGlobalContext` — already in `r3`, so there is no `mr`. The source must be
   `ctx = dungeon_initGlobalContext();` **with a non-void return type**; a void declaration makes the
   call unrepresentable.
5. **Widening a prototype can require widening an asm block in the same file.** `fn_800B257C` is still an
   `asm void f(void)` body but is now called with 3 arguments, so its *asm header* had to become
   `asm void fn_800B257C(void *p, void *e, s32 flag)` — otherwise MWCC rejects the caller's definition
   ("redeclared as"). `nofralloc` bodies take parameters without changing a byte.
6. **Callee-saved allocation is monotone in declaration order.** With N values live across calls MWCC uses
   `r(32-N)..r31` in declaration order (params first, then locals). That makes declaration order the knob
   and explains most "one register off" diffs: `fn_800B3C3C` needed `u8 *q; s32 i;` (not the semantic
   order) to put `q` in `r31`.
7. **`? &a : &b` is how MWCC compiles a min/max over memory operands**, and it looks alarming
   (`stfs` four values to the frame, `mr r5, r6` / `addi r5, r1, 8`, `lfs f0, 0(r5)`, `frsp`). Both
   `fn_800B3978` and the second half of `fn_800B2D2C` are this shape. Nothing was landed for them.

#### The walls, now measured rather than guessed

| shape | example | best score reached | why it cannot cross |
|---|---|---|---|
| virtual dispatch | `atn_HUD_drawNodeList` (92 B), `fn_800B35F8` (92 B), `fn_800B326C` (188 B) | **99.565 %**, identical size and count | target chains both loads through `r12` (`lwz r12,0(r3)` / `lwz r12,0x10(r12)`); MWCC always materialises the vtable in a fresh scratch (`r5`). Eight spellings tried (direct cast, `((fp**)v)[n]`, typedef'd vtable, struct member, hoisted local, `u32` local, two-step, function-pointer local) |
| float temp allocation | `fn_800B2D2C` (236 B) | **95.475 %**, exact size/frame/spill slots | the `f32 d[3]` local-array shape reproduces the three `stfs` spills at `0x8/0xc/0x10` and the frame, but not which of `f1..f5` holds which product; all six statement orders scored 95.1-95.5 |
| 8-way unrolled fill | `fn_800B3F40` (276 B) | 65.8 % (hoisted base: frame appears) / 45.4 % (advancing pointer: no unroll) | retail both re-loads `p->buf` per store *and* unrolls 8-wide; each property is reachable alone, not together |
| register pair swap | `fn_800B2E2C` (48 B) | 97.5 % | `lbl_80732DD0` lands in `r5` where retail used `r6` (and `1` takes the other); six body spellings, same class as §9.15's `fn_800B66A4` |
| register pair swap | `fn_800B3770` (256 B) | 96.016 % | `p` gets `r30` and `gx` `r31`; retail is the reverse. Reordering declarations, splitting the reloaded `gx` into a second local and adding `u16` call-site casts each moved the score but not the pair |

All five were **reverted to asm**, so the units stay all-100. Do not re-derive them; if the allocation wall
ever matters, the lever is a different compiler version, not more C spellings.

#### Still open (largest first, all zero far-form floats)

`fn_800AA8DC` 1 348 B · `fn_800B2EA0` 872 B · `fn_800B3CC8` 632 B (has a `bctrl`) · `fn_800AA6C4` 536 B
(stack-matrix scheduler) · `fn_800B3A94` 424 B (mip alloc + the 8-way fill wall) · `fn_800B3978` 284 B
(address-selected min) · `fn_800B2D2C` 236 B (float temps) · `fn_800ACFC8` 296 B (same min shape) ·
`fn_800B3770` 256 B (pair swap) · `atn_HUD_drawNodeList`/`fn_800B35F8`/`fn_800B326C` (vtable `r12`).
**Correction to §9.13.** `model_updateBoneTransforms` was attempted again from the body printed in
§9.13 and from five variants of it (named `off = slot * 4`, named tail pointer, declaration reorders).
Nothing exceeded **89.8 %**: retail keeps `slot * 4` in `r7`, `next`/`rec` both in `r5` and `m + off`
in the dead `r4`, while this build gives `next` `r7`, `rec` `r3` and `m + off` `r5`. §9.13's "97.5 % with
28/28 instructions" is **not reproducible from the body as written**, so treat that body as an
approximation, not a near-miss: re-derive it or leave it as asm. It is 112 B at 100.0 % as asm today.

### 9.17 The ready set is 11 806 functions, not 30 - and repeated shapes are the way to scale

§9.12 estimated the convertible work at ~12 functions by reading the far-form-float triage. That triage was
only ever run over the *copy-issuer cluster*. Run project-wide it says something completely different:

```
asm blocks in src/:                                   15 162
  zero far-form float constants:                      14 073
  zero far-form floats AND no bctrl:                  11 806     <- convertible today
    of which <= 40 instructions:                       5 582   440 908 B
    of which <= 16 instructions:                       2 499   100 936 B
```

The far-form test and the `bctrl` test are cheap and mechanical, so this is re-derivable in seconds with
`build/ready.ps1 -All`. The conclusion to carry forward: **the blocking story of §9.10/§9.12 is true only for
the UI/copy cluster; the rest of `src/` is ordinary conversion work with no data milestone required.**
~3 356 blocks are genuinely blocked (far-form constants), not 15 000.

#### Scale lever: repeated shapes

Many functions are N copies of one body with different branch labels. Grouping by *normalised body*
(labels -> `LBL`) finds them, and one solved shape converts the whole group in a single batch:

| unit | shape | copies | bytes |
|---|---|---|---|
| `game_stage_bgm.c` | dtor guard | 30 | 1 920 |
| `game_scene_gameover.c` | dtor guard | 10 | 640 |
| `game_enemy.c` / `game_scene_event.c` | dtor guard | 9 + 9 | 1 152 |
| `game_map_stream.c` / `game_ui_menu_equip.c` / `game_scene_town.c` | dtor guard | 8 + 8 + 8 | 1 536 |
| `game_net_sdk_051.c` | dtor guard | 7 | 448 |
| `game_area.c` / `game_ui_menu_status.c` / `game_cursor_ui.c` | dtor guard | 6 + 6 + 6 | 1 152 |
| `game_ui_hud_prompt.c` | dtor guard | 5 | 320 |
| `game_event.c` | `lbl_807C68C0` range check + one-case switch | 13 | 2 860 |
| `game_event.c` | same family, 36 instructions | 7 | 1 008 |

That is **146 functions / 12 720 B at 100.0 %** from ~8 distinct shapes. `build/shapes.ps1 -MinCount 4`
prints the remaining groups; the largest untouched ones are `game_event`-sized families in `game_stage.c`
(5x220 B, 6x144 B, 7x116 B), `game_physics.c` (4x220 B), `game_collision.c` (4x232 B, 4x144 B),
`game_state.c`/`game_effect.c` (5x144 B each), `game_wii_home_menu_draw.c` (5x164 B) and
`game_net_func_call.c` (4x184 B). They are *similar* to the two `game_event` shapes but not identical
(different globals and offsets), so each needs its own first instance before the copies fall out.

#### The dtor-guard shape, as landed

```c
void *fn_XXXXXXXX(void *p, s32 count)
{
    if (p != 0 && count > 0) {
        dtor_80084684(p);
    }
    return p;
}
```

`build/dtorbatch.ps1 -Files a,b,c` finds every block in those files whose normalised body is exactly this
shape, widens `dtor_80084684` to one argument, converts them all, and verifies each at 100.0 %. It reported
0 failures on 112 guards across 12 units.

#### The `game_event` state-machine shape, as landed

```c
s32 fn_XXXXXXXX(void)
{
    s32 r;
    s32 hi;
    s32 lo;
    s32 v;
    s32 span;
    s32 d; s32 c; s32 b; s32 a;          /* declaration order sets the frame slots */

    if (*(u32 *)(lbl_807C68C0 + 8) != 0) {
        hi = *(s32 *)(lbl_807C68C0 + 0x4c);
        lo = *(s32 *)(lbl_807C68C0 + 0x48);
        v = lo - hi / 2;
        span = lo + hi / 2 - v;
        if (span > 0) {
            v += rand() % span;
        }
        a = 0; b = 0; c = 0; d = v;      /* statement order sets the store order */
        battle_getCharacterState(0, &d, &c, &b, &a);
        *(u32 *)lbl_807C6A40 = 1;
        r = 7;
    } else {
        r = -1;
    }
    switch (r) {
    case 7:
        *(u32 *)lbl_807C6A40 = 1;
        return 7;
    }
    return -1;
}
```

Two things make this one work and are worth remembering: the **declaration order is reversed relative to
the initialisation statements** (so `d` lands in the highest frame slot while `a = 0` is the first store),
and the one-case `switch` is what produces the `cmpwi r0, 7 / bne` tail with the flag store repeated in
both paths. `rand() % span` is `divw`/`mullw`/`subf`, i.e. signed modulo - `rand()` must be declared
`extern s32 rand(void)`.

#### Result of the first sweep (measured)

| batch | shape | functions | bytes |
|---|---|---|---|
| 3 | mixed helpers in game_draw_2d / game_pane | 14 | 1 684 |
| 4 | dtor guard, game_stage_bgm | 30 | 1 920 |
| 5 | dtor guard, 11 units | 82 | 5 248 |
| 9 | dtor guard, all remaining 90 units | 177 | 11 328 |
| 6 | `game_event` range-check + one-case switch, 2 shapes | 20 | 3 868 |
| 7 | same family in game_stage / game_physics / game_collision | 34 | 6 088 |
| 8 | same family in game_state / game_effect / game_action, plus a new 4-way `strcmp` dispatch in game_wii_home_menu_draw | 19 | 2 836 |
| **total** | **8 distinct shapes** | **376** | **32 972** |

The dtor guard is now **exhausted project-wide**: 289 of them are C and a re-scan finds zero.

Two things this sweep proved about scaling:

* **The shape count is the only real cost.** 376 functions came from 8 shapes; each new shape cost 1-4
  iterations, each copy cost nothing. `build/shapes.ps1` finds them, `build/groupdump.ps1 -File x.c` prints one
  representative body per group, `build/cvt.ps1` converts a batch, `build/swp.ps1` sweeps variants of one body.
* **Variant files are not the source of truth.** Reusing `build/cv/NAME.c` for a copy silently reused a
  *pre-correction* body twice (the 36-instruction `game_event` shape and the `game_collision` copies it was
  applied to), scoring 91 % where the corrected body scores 100 %. Extract the winning body from `src/` once it
  is at 100 % and template from that.

Also: `game_field.c` **defines** `dtor_80084684` as an asm block, so widening its call sites requires widening
that asm *header* to `asm void dtor_80084684(void *p)` - and `(?m)^...$` anchors need `\r?$` in this tree, or a
CRLF file silently ignores the replacement (that is how a body got deleted and restored from HEAD in one step).

### 9.18 Batches 10-14: 56 functions / 5 152 B, and the four walls that stopped the rest

This session took the repeated-shape list to exhaustion and started on the one-off set. State: still
99.77 % fuzzy / 99.29 % matched / 99.77 % linked, 7,424,564 B / 17,992 fn - every conversion here was
byte-neutral, the deliverable is the C.

| batch | what | functions | bytes |
|---|---|---|---|
| 10 | `game_action` state machines, verbatim from `game_collision`/`game_stage` siblings | 6 | 1 392 |
| 11 | `game_net_func_call` metaclass helpers (flag 3/0/1/else) | 4 | 736 |
| 12 | small wrappers: ax setters, md5 init + dtors, talk strcpy, bta_sys variadic log, game_state writers | 23 | 944 |
| 13 | AXAlloc interrupt setters, game_event selectors, game_mission/player_skill deleting dtors | 12 | 1 200 |
| 14 | one-offs: counted scans, float range test, zero fill, guarded callbacks | 11 | 880 |
| **total** | | **56** | **5 152** |

#### The repeated-shape list is now all walls

After these batches `build/shapes.ps1 -MinCount 3` reports **16 groups / 5 756 B**, and every group above
~100 B is one of four walls:

| group | bytes | score | why |
|---|---|---|---|
| 3x284 B `game_map_ladder` / `game_scene_title` / `game_map_water_flow` | 2 556 | **99.014** | only delta is the src/t callee-saved pair (target src=r31/t=r30; build swaps them). Twelve spellings tried: declaration order both ways, block scope, assignment-in-condition, initialiser form, roles swapped (alloc vs loaded), void**/u32*/u8*/const types, mem_free return type. Every compiling one gives the identical 14-instruction diff |
| 2x3x204 B `game_net_patch_apply`, 3x132 B `game_system_home_render`, 3x124 B `msl_cpp` | 2 000 | ~95 | the container destructor zero-fill is `lwz r0,4(r3); subf r0,r0,r0; stw` - MWCC folds any x - x spelling to `li r0,0`, so the three bytes and the instruction never appear. The *beq chain* is reproducible: one `if (p)` per beq (a 4-deep nest gives four beqs, CR0 is reused, no second cmpwi) |
| 4x64 B `game_net_func_call` | 256 | 35 | retail copies a 12-byte struct through two dead stack temps; MWCC forwards the registers and deletes the stores (32 B vs 64 B) |
| 4x44 B ptmf + 4x3x48 B ptmf + 3x36 B bctr + 3x20 B trampoline | 788 | 98.9 | the 9.16 r12 vtable-chain wall and __ptmf_scall (not expressible from C) |

Also measured: the 3x20 B group is `mr r5,r3; mr r3,r4; lwz r12,0(r5); mtctr; bctr` (a swapped-argument
trampoline), and the 4x8 B group is `twi 31,0,0; blr` (an unconditional trap) - both need a spelling that
has not been found, but they are 60 B and 32 B.

#### New templates (extract from `src/`, do not re-derive)

1. **Counted scan loop** - `for (i = 0; i < n; i++)` over a strided array gives `mtctr` + `bdnz`, and
   `i * stride` is strength-reduced to a running `addi`:

   ```c
   u8 *e = base + i * 0xd5c;      /* the multiply disappears into the induction add */
   for (i = 0; i < n; i++) { ... }
   ```

   Two instances landed (`fn_804DD15C`, `fn_804EB7C8`). The compare operand order matters: put the
   *argument* first (`if (id == *(u8 *)(e + 0xcc))`) or the `cmplw` operands come out swapped. Element
   type matters too: `s32 *` gives `cmpwi`, `u32 *` gives `cmplwi`.

2. **Float range test** - `lo <= v && v < hi` compiles to `fcmpo; cror eq,lt,eq; bne` for the lower bound
   and `fcmpo; bge` for the upper (`fn_800C79DC`). A `>=` returned directly is
   `fcmpo; cror eq,gt,eq; mfcr; extrwi` (`fn_8019E4A4`).

3. **Variadic shim** - `if (flag == 0) fn(a);` where `fn` is variadic and the argument is the wrapper own
   parameter: the argument is already in r3, so no `li r3` appears, and the callee `bne cr1` prologue is
   what makes MWCC emit `crclr 6` before the tail `b`. The flag must be declared `u8` (the load is `lbz`).
   Seven functions, `bta_sys.c`.

4. **Redundant null check** - one `if (p)` per `beq`; MWCC reuses CR0 so a nested `if (p)` costs one beq
   and no cmpwi. Needed for every deleting destructor with more than one beq.

5. **Struct-typed store** - `struct S { u32 a,b,c; } *s = p; s->b = (u32)((u8 *)p + 4);` is required to keep
   the store base at p (a `void*` spelling folds the address into the value register:
   `stw r4, 0(r4)` instead of `stw r4, 4(r3)`).

#### One-offs: the volume is here

`build/ready.ps1 -MaxInstrs 20` is **2 732 blocks / 121 908 B**; the 5 255-block cheap set is 417 KB.
Batch 14 proved ~11 in a session is realistic at 80 B each, with per-function declaration widening being
the usual cost. Reverts to expect: any 80 B function whose only delta is a 2-3 register shuffle (98 %,
`fn_800A05AC`, `fn_806CCF50`) - check the diff before investing; if every instruction matches but names
differ, revert and take the next one.

#### Process notes from this session

* `cvt.ps1` rewrites the forward declaration from the body own signature, but **not** the prototypes of
  *callees*. A callee declared `(void)` in that unit fails the compile; the stale `.o` then still reports
  100.0. Always check the exit code (this session hit it once with `dtor_80084684` in `game_mission.c`,
  which was declared `(void)` there, not `(void*)`).
* `rev.ps1` failed to find a block that `git show HEAD:file` clearly contains; `git checkout -- <file>` was
  the reliable revert for a file with a single uncommitted change.
* A whole batch can be nine one-offs plus four repeat groups; gate once, commit once, log the shapes.
* `docs/TRACK_A_LOG.md` is stored in git as LF. Appending an entry written with CRLF rewrote the whole file
  (~1 300 lines) into the diff - a 34-line entry became a 1 334-line replacement and a 220 KB patch.
  Normalise the appended text to LF before `git add` (checked with `python -c` over the blob bytes).

### 9.19 Batches 15-17: 17 more one-off functions (1 360 B), and the psq wall

Continuing on the one-off pool after §9.18. Three batches, all 80 B functions:

| batch | functions | units | bytes |
|---|---|---|---|
| 15 | 10 | game_effect x2, game_event, game_battle, game_battle_calc, game_camp_party_select x3, game_net_sdk_057, game_player_skill | 800 |
| 16 | 6 | GXPixel, game_boss_cocoon_shield, game_net_sdk_045, game_player_skill x2, game_town_market_stall | 480 |
| 17 | 1 | game_net_sdk_060 | 80 |

Shape notes that will recur:

* **Interrupt-locked setters/swaps** (`OSDisableInterrupts` / `OSRestoreInterrupts`) work when the token
  stays in r3 across the body (no call in between). The units often declare both routines `(void)` - they
  must be `u32 OSDisableInterrupts(void)` and `void OSRestoreInterrupts(u32)`, else the compile fails
  and the stale object reports 100.0.
* **Aliasing forces a reload.** `fn_80717630` reads `*(u32 **)p` twice; caching it in a local gives 76 B
  instead of 80 B. Same for `fn_806FE8B0`, which re-reads its global after a call.
* **`s32` vs `u32` operands** pick `cmpw` vs `cmplw`, and the operand order follows the source order:
  `if (b == a)` and `if (id == *(u8 *)(e + 0xcc))` are the forms that match.
* Ten of the seventeen needed no second iteration; the four reverts were all register/schedule choices.

#### New wall: 12-byte float vector copies

`fn_8048A350` (game_quest_sub_dialog) and `fn_802CCAAC` (game_post_radial_blur) both copy three floats
and retail builds them as `psq_l` (two floats) + `lfs`/`stfs` for the third, with the scalar store
scheduled before the `psq_st`. Neither a three-`u32` copy nor `struct { f32 x, y, z; }` assignment makes
MWCC emit paired-single stores: 46 % / 33 %, and 68 B / 104 B instead of 80 B. The trigger for psq
codegen (alignment pragma? a 2-float struct member?) is still unknown - do not re-derive it from the
typed-struct angle alone.

#### Other near-misses, all one instruction/register

`fn_80635AEC` (btm_inq, 99.5 %), `crowd_selectWaypointByWeight` (79.5 % - MWCC fuses the element address
into `lhzux`; retail uses `lhzx` + `add` + `lhz`), `fn_80560F9C` (game_wii_classic_button, 81.5 %),
`fn_80390374` (game_system_net_ssl, 79.25 % - a single `lfs` shared by five `stfs`, which needs the
constant in a local *after* the early return), `fn_800A05AC`, `fn_806CCF50`.

### 9.20 The SDK pool: 44 functions / 1 840 B in four batches, and the GXData unlock

Batches 18-21 (this session, after §9.19) took the *SDK* units, which §9.17's triage had lumped in with
everything else and never been worked. They turned out to be the highest-yield area in the project
because their sources are known SDK code and their shapes repeat exactly per unit.

| batch | units | functions | bytes |
|---|---|---|---|
| 18 | GXTev | 12 | 592 |
| 19 | GXBump, GXFrameBuf, GXAttr, GXTexture, GXMisc, GXLight | 9 | 476 |
| 20 | GXGeometry, GXFrameBuf, GXTexture, GXLight, GXMisc | 15 | 500 |
| 21 | GXFrameBuf, GXFifo, GXPixel, GXLight, GXTexture | 8 | 272 |
| **total** | **10 units** | **44** | **1 840** |

Progress is unchanged (7,424,564 B / 17,992 fn) - every conversion was byte-neutral - and `asm` blocks
went 14,728 -> 14,684. All ten units are all-100.

#### The unlock: `__GXData` is a *pointer*, and the units declared it `u32`

Nothing in `src/GX*.c` could be expressed in C because the SDA symbol was declared
`extern u32 __GXData;` while retail's code is `lwz rN, __GXData` (the slot holds a *pointer* to the GX
state block). One declaration change per unit, plus a **partial** `GXData` whose unnamed pads place
every named field on its retail offset, makes the official SDK bodies reproduce byte-for-byte:

```c
/* GX internal state, partial: only the words the C bodies here touch are named. */
typedef struct GXData {
    u16 pad00;              /* 0x0000 */
    u16 bpSentNot;          /* 0x0002 */
    u8  pad04[0x22c - 0x004];
    u32 peCtrl;             /* 0x022c */
} GXData;

#define GX_FIFO_U8(v)  (*(volatile u8 *)0xcc008000 = (v))
#define GX_FIFO_U32(v) (*(volatile u32 *)0xcc008000 = (v))
```

The offsets measured so far (all consistent across units, which is why a shared header is the obvious
next refactor - see the end of this section):

| unit | words |
|---|---|
| GXTev | 0x80 `mtxIdx`, 0x1c0 `tevSwapMode[16]`, 0x200 `tevKsel[8]`, 0x220 `tevAlpha[4]`, 0x254, 0x544..0x558 viewport floats |
| GXBump | 0x180 `tevColorIn[16]`, 0x1c0 `tevColorOp[16]` |
| GXFrameBuf | 0x230, 0x234, 0x238, 0x23c, 0x240, 0x244, 0x248, 0x24c |
| GXAttr | 0x14, 0x18, 0x524, 0x525 |
| GXTexture | 0x170, 0x174, 0x254 |
| GXMisc | 0x22c (and the separate `__peReg` halfword file) |
| GXLight | 0x254 |
| GXGeometry | 0x7c, 0x108+4n, 0x254 |
| all | `bpSentNot` at 0x2 (a **u16**, stored with `sth`), `dirtyState` at 0x5fc |

#### The two idioms (both new, both reusable)

1. **A packed-word insert is a bitfield store on a register-resident local.**
   `reg = (reg & ~M) | ((v << s) & M)` does **not** fold: MWCC emits `rlwinm` + `rlwimi`, one
   instruction too many. A one-member-vs-pads bitfield struct over the same local compiles to a bare
   `rlwimi`, which is the retail form:

   ```c
   typedef struct { u32 hi : 27; u32 updateEnable : 1; u32 func : 3; u32 compareEnable : 1; } ZModeBits;
   ...
   reg = gx->tevAlpha[2];
   ((ZModeBits *)&reg)->compareEnable = compareEnable;
   ((ZModeBits *)&reg)->func = func;
   ((ZModeBits *)&reg)->updateEnable = updateEnable;
   ```

   **Field position is MSB-first**: a field at LSB `k` of a 32-bit word needs `hi : 31-k` in front of
   it (and for a `u16` container, `15-k`). Signed 1-bit fields and `u32` ones generate the same
   `rlwimi`; the *width* is what the mask comes from. This single trick converted 40+ functions
   including every TEV/BP setter, and it reproduces the multi-insert sequences exactly, down to
   `GXSetZMode` putting the `stb` between the second and third `rlwimi`.

2. **The two volatile FIFO stores decide the shadow-store order.** `0xcc008000` is the write-gather
   pipe; a volatile store there cannot be reordered past another, and it forces a re-load of any
   shadow word read afterwards. Three orderings occur and each maps to one source shape:

   | retail | source shape |
   |---|---|
   | `stb; stw reg; stw reg->shadow` (one load) | `reg = gx->word; ...insert...; GX_FIFO_U8; GX_FIFO_U32(reg); gx->word = reg;` |
   | `stw reg->shadow; stb; lwz shadow; stw` | `...; gx->word = reg; GX_FIFO_U8; GX_FIFO_U32(gx->word);` |
   | `stb; lwz __GXData; lwz shadow; stw; sth` (a "flush") | `GX_FIFO_U8(0x61); gx = __GXData; GX_FIFO_U32(gx->word); gx->bpSentNot = 0;` |

   Declaring `gx` first instead of after the byte write moves the `lwz` to slot 0 and breaks the
   flush shape even though the instruction multiset is identical.

#### The walls, measured (do not re-derive)

| shape | example | score | why |
|---|---|---|---|
| **constant-valued field** | GXSetNumTevStages (36 B), __GXInitVtxDesc (52 B) | 97.2 / 98.077 % | identical instruction sequence, identical size, but retail materialises the constant in `r0` and the word in `r3` while this build swaps the pair. Eight spellings for the first, three for the second (assignment vs initialiser, bitfield on the local vs on the member): all identical. A field whose value is a *parameter* is fine; a field whose value is a *constant* is a wall |
| psq vector copy | fn_8048A350, fn_802CCAAC, GXLoadPosMtxImm (80 B), fn_80618240 (68 B), fn_80618300 (76 B), fn_806185A0 (32 B) | 33-68 % | 12-byte float-vector copies are `psq_l`/`psq_st` in retail; neither `u32 x3` nor a typed struct assignment emits paired-single (see §9.19) |
| shift folded into the rotate | GXInitTlutRegion (32 B), fn_80618630 (60 B), fn_80616610 (40 B) | - | a `>> 9` / `>> 5` / `>> 1` inside an insert comes out as `rlwimi` with `SH=23/27/31`; a bitfield cannot express it. *Standalone* shifts are fine (`extrwi` matches, cf. fn_806163E0) |
| volatile scheduling | fn_806156C0 (56 B), __GXSetIndTexMtx (40 B), fn_80617F80 (52 B), fn_806177B0 (56 B) | 55 / 56.4 / 51 % | retail hoists a constant's `lis`/`addi` or a pointer load across another volatile store, or schedules a third `rlwimi` after the `lwz __GXData`. Multiset and volatile order match; the interleaving does not |
| garbage register | GXClearVtxDesc (36 B), fn_806141C0 (16 B) | - | the field value arrives in `r3` from a function that takes no arguments. There is no C spelling for "use the incoming register" |
| XF/BP index writes | (none landed here) | - | `GXLoadTexMtxImm`-class functions index `.sdata2` floats; those are §9.10's far-form wall |

#### Where the volume is now

The GX units are essentially finished: `build/ready.ps1 -MaxInstrs 20` still lists 43 GX blocks /
1 908 B, but they are the reverted walls above plus the psq group. **The same SDK-source argument
applies to the other SDK families, which are untouched and much larger**:

| unit | ready blocks (<= 20 instrs) | bytes | what it is |
|---|---|---|---|
| `bta_dm.c` | 31 | 1 744 | Bluetooth device manager |
| `trk.c` | 31 | 1 204 | TRK debugger |
| `wpad_core.c` | 25 | 1 068 | WPAD core |
| `msl_c.c` / `msl_cpp.c` | 17 + 17 | 1 580 | MSL C/C++ runtime |
| `kpad.c` / `rfcomm.c` / `bta_sys.c` / `btm_*` | 12-13 each | ~2 500 | BT/WPAD stack |
| `dvd.c` / `dvd_broadway.c` / `vi.c` / `ax*.c` | mixed | - | more SDK |

Start each of those exactly the way GXTev was started: read one body, find the SDA **pointer** global it
dereferences (`__GXData`, `__peReg`, `__cpReg`, `__piReg`, `__dspReg`, `__PADStatus`...), declare it as
a pointer to a partial struct with named offsets, then write the SDK body.

#### Open refactor (safe, but do it as its own commit)

The nine partial `GXData` structs are duplicates of one layout and already agree on every shared
offset (`bpSentNot` 0x2, `dirtyState` 0x5fc, 0x254). `0x1c0` is the only observed conflict
(`GXSetTevSwapMode`'s per-stage swap word vs `GXSetTevColorOp`'s per-stage colour-op word - most likely
two nearby arrays and a mislabelled name in one of them). Consolidating them into
`include/revolution/gx/GXData.h` with one union at 0x1c0 is byte-neutral and would let a new unit start
with a single `#include`; verify with `ninja` + `objdiff` per unit, not by eye.

### 9.21 The repair pass: +60 functions / +908 B, and the last 38 blocks are a relocation wall

Everything in 9.16-9.20 was **byte-neutral** (the asm being replaced already matched). This section is
the first work in the session that moved the matched numbers **up**, and it is worth doing the same
sweep at the start of every session because it is mechanical and it pays.

#### Measure first: `report.json` already knows what is unmatched

```python
# every function below 100 %, with its unit and size
import json
r = json.load(open('build/SLSEXJ/report.json'))
for u in r['units']:
    for f in u.get('functions', []):
        if (f.get('fuzzy_match_percent') or 100) < 100:
            print('%-34s %-30s %6s B  %.3f%%' % (u['name'], f['name'], f['size'], f['fuzzy_match_percent']))
```

At the start of this session that printed **98 functions**: 38 `asm` blocks (35 012 B) and **60 C bodies
(908 B) that earlier sessions had converted and left in place below 100 %** (47.5 %-99.5 %). The rule in
9.18/9.19 - an unconvertible body goes back to asm because it lowers the matched-byte line - had not
been applied to them (9.18 records `rev.ps1` failing on blocks `git show HEAD:file` plainly contains, and
the checklist evidently stopped there).

#### The revert that works: pull the original block out of git history

The conversion commit is always a `-S` hit for `asm void <name>(`, so the block to restore is the text
just before it:

```
git log --format=%H -S'asm void fn_801E6374(' -- src/game_net_packet.c   # oldest hit = last asm version
git show <oldest>:src/game_net_packet.c                                  # extract 'asm void ... { ... }'
```

`build/repairstale.py` (gitignored) does it per function: splice the block over the C definition,
restore the forward declaration from the same revision, rebuild the unit, and **keep the splice only if
objdiff reports 100.0 %** - otherwise put the C body back. 60 of 60 restored, 0 rejected, 0 compile
failures:

```
before:  99.77 % fuzzy, 99.29 % matched, 7,424,564 B, 17,992 / 18,155 functions
after:   99.77 % fuzzy, 99.30 % matched, 7,425,472 B, 18,052 / 18,155 functions
```

48 of the 60 are the 9.18 zero-fill wall
(`*(u32 *)((u8 *)p + 4) -= *(u32 *)((u8 *)p + 4)` for `lwz r0,4(r3); subf r0,r0,r0; stw`) - now reverted
for good, do not re-derive. The rest are one-register walls except three that were genuinely fixable:
`math_fabsf`, `math_absf`, `f32_abs` need the **double** result bound to a named local,

```c
f32 math_fabsf(f32 val) { f64 t = __fabs(val); return (f32)t; }   /* fabs f0,f1 ; frsp f1,f0 */
```

while `return __fabs(val);` coalesces to `fabs f1,f1; frsp f1,f1` (12 B, 96.667 %).

#### The last 38 blocks (35 012 B) are a *relocation* wall, not a spelling problem

After the pass the project has exactly 38 functions below 100 %, all `asm`, all in the 99.89-99.99 %
band - one instruction each. Two mechanisms, neither reachable from the inline assembler:

| example | retail | this tree | why |
|---|---|---|---|
| `btm_dev.c fn_806327B8` (452 B, 99.956 %) | `addic. r31, r0, <RELOC>` | `addic. r31, r0, 0x18` | the `@l` of `lbl_80820018` was transcribed as its literal value; writing `addic. r31, r0, lbl_80820018@l` does not assemble - `(33023) illegal object reference in constant expression`. `lis`/`addi` pairs take `@ha`/`@l` fine, this instruction cannot |
| `trk.c TRKSaveExtended1Block` (452 B, 99.912 %) | `mfspr r30, HID2` (x2) | `mfspr r30, 1011` | name-only difference; SPR 1011 *is* HID2, so the bytes may already be identical |

So the remaining 0.47 % of matched code needs either a **C body whose codegen emits that relocation**
(the `addic.`+`@l` cases almost certainly come from `if (<array symbol address>)`, which the compiler
lowers to `lis @ha` + `addic. @l` + `beq`), or an assembler that can express it. Before spending a
session on them, check whether they matter to `ninja dol_diff` at all: a missing relocation whose
addend is already the correct value may still link to identical bytes, in which case these 38 are a
*bookkeeping* gap (objdiff compares relocations, the DOL does not) rather than a real difference.

