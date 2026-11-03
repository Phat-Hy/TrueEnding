# TRACK A AGENT BRIEF — decompilation for a native build

You are the Track A agent for **Project The Maybe(Not) Last Story** (The Last Story / Wii SLSEXJ).
This file is your whole starting context; read it before anything else, then follow its first
tasks in order. **Strategy changed 2026-11-03 — read §1 before you pick anything**: the objective
is no longer a byte-identical PowerPC relink, it is a **native x86-64 build from decompiled C**.
The full rationale is `docs/NATIVE_PORT_PLAN.md`.

## 0. Where you are

* **Your checkout: `G:\Program\tls-track-a`** — a `git worktree` of the main repo on branch
  **`track-a`**. Work only here. The main checkout (`G:\Program\Project The Maybe(Not) Last Story`,
  branch `track-b`) belongs to the Track B agent and is off-limits except to read documents.
* Git-ignored things your worktree cannot regenerate are wired in for you:
  `orig/` (the retail `main.dol`, 8 178 976 B) and `build/compilers/` (MWCC `Wii/1.0`) are
  **junctions** to the main checkout; `tools/*.exe` (dtk, objdiff, objdiff-cli) were copied in;
  `tools/w64devkit` is a junction (ninja/gcc).
* If `orig` or `build/compilers` ever look empty, the junctions were removed — recreate them with
  `New-Item -ItemType Junction -Path orig -Target 'G:\Program\Project The Maybe(Not) Last Story\orig'`.

## 1. What Track A is for now

**The destination is a native x86-64 executable built from this decompilation**, with a native
platform layer (GX through aurora, Win32 threads, file-based DVD, host audio) replacing the SDK.
The static-recompilation runner is no longer the product; it is the **oracle and delivery
vehicle**: its gate (`tools/invariant.ps1`, handover 1 680, popup `A81F3E35…`, content
`54CB46BD…`) is the behavioural contract, and decompiled functions are swapped into it one at a
time as native replacements, so the game stays playable throughout the port.

That changes what "good work" is:

| old target | new target |
|---|---|
| % of the retail binary matched byte-for-byte | **% of executed dispatches whose function has readable C** |
| order: address, subsystem, or byte count | **order: measured runtime weight** (`logs_ap/coverage.tsv`) |
| 100 % byte-matching C (objdiff 0 % diff) | **behaviour-equivalent readable C** — matching is a sanity check, not a requirement |
| every one of 18 055 functions | **the functions the game actually runs**, then the rest |

**The measured target** (Track B's `TLS_COVERAGE=1`, one 3 520-frame gate run, written to
`logs_ap/coverage.tsv`; the file is in the main checkout and is readable from your worktree too):

| | |
|---|---|
| distinct functions executed | **3 664 of 18 055** (20.3 %) |
| executed code bytes | **1 976 352 of 7 477 608** (26.4 %) |
| top **47** functions | **80 %** of all dispatches |
| top **126** / **223** / **561** | 90 % / 95 % / **99 %** |
| named already | 794 functions, 84.7 % of samples |
| still `fn_XXXXXXXX` | 2 870 functions, 15.2 % of samples |

So: **561 functions buy 99 % of the measured path.** That, not 18 055, is the first playable
native slice. Two rules follow:

1. **Skip the SDK and libc on that list — they are implemented, not decompiled.** `SelectThread`
   (49.1 % of dispatches: the guest OS idle spin, which does not exist in a native build),
   `__fill_mem`, `memcmp`, `strlen`, `__save_gpr`/`__restore_gpr`, `PSMTXConcat`, `PSVECMag`,
   `CXUncompressLZ`, `__GXSetDirtyState`. Track B reimplements these natively; decompiling them
   buys the port nothing. Work the `atn_*`, `gx_*`, model, HUD, task and sequence code.
2. **Order by runtime weight, not by address.** `logs_ap/coverage.tsv` is generated from the real
   run; regenerate it whenever Track B changes the runner, and work top-down among *game*
   functions.

**C style rule for a portable build — enforced from function one, no second pass.** The game is
big-endian PowerPC and the native build is little-endian x86-64. Where the original code type-puns
memory or assumes big-endian layout (on-disc structures, save data, guest RAM blobs), write the C so
the byte order is *explicit* (`be16/be32` helpers, byte-wise loads, or a documented conversion at the
load boundary). **Two things are forbidden because they compile and still break:**

* **pointer punning over guest memory** — never `*(u32*)p`, never a struct overlay;
* **MSB-first bitfields over a guest word** — `{ u32 hi:27; u32 f:1; … }` is correct for big-endian
  MWCC and lands in the opposite half on little-endian x86-64.

Track B measured how far the existing tree is from this (`python tools/port_build.py --endian-scan`):
of the 990 asm-free units that compile for x86-64, **288 contain 996 punning casts and not one
explicit `be*`/`read_be*` call**. That is the retrofit bill if the rule slips, which is why it is a
rule now and not a later pass. In the vehicle form the accessor does the swap, so the rule there
becomes: get the value through `mem_read32`/`mem_write32`, then use **explicit shifts and masks**.

**The deliverable for the queue is vehicle-shaped C, not `src/` C** (`docs/TRACK_A_PILOT.md`): one
file per function in `port/decompiled/` with a `// PORT-ROW:` header, `CPUState*` + `u32`/`f32`
arguments and `mem_read*`/`mem_write*` accesses. Measured at a **median 1.5 min/function** over 31
functions ("5c.46 AP-CL"). `src/` C takes guest *pointers* and would need a hand-written wrapper per
function, so it is optional now. The hard classes — paired-single maths (5-15x) and anything with a
call (not migratable yet) — are Track B's work items, not a reason to force them.

**Report the tip hash.** Two Track A lines diverged on 2026-11-03 and the second was invisible to this
repository (its base `5f233666` does not exist here). Every report and every handoff names
`track-a @ <hash>`; push to `origin/track-a` at the end of each batch.

## 2. First tasks, in order

### Task 1 — prove the toolchain and record the baseline (once)

```powershell
cd G:\Program\tls-track-a
python configure.py
.\\tools\\w64devkit\\bin\\ninja.exe
python configure.py progress
```

Record the `progress` output in your first commit message. `progress` must not go **down** from
work you do (it is the build's sanity check), but it is **no longer the objective**: a function
decompiled to readable, behaviour-equivalent C that does not match MWCC's codegen is now
acceptable, and in many cases preferable (the native build does not run MWCC's output).

### Task 2 — the coverage queue (the main work)

Take the top of `logs_ap/coverage.tsv` and work down **among game functions**, decompiling one
function at a time to readable C in `src/`:

1. Start with the top 47 (80 % of dispatches). At the time of writing they are dominated by
   `atn_Reticle_updateDraw`, `atn_Model_loadNodeMatrices`, `atn_Model_loadTexMatrices`,
   `atn_Model_updateMatrices`, `atn_Model_setupMeshMaterial`, `atn_Model_drawMeshNode`,
   `reticle_updateTargetNodes`, `gx_beginQuadBatch`, `gx_applyRenderState`, `font_renderString`,
   and several still-unnamed `fn_8009A490` / `fn_800BF558` / `fn_805ED2C0` / `fn_800B64DC`.
2. Name the `fn_XXXXXXXX` entries on the list as you reach them — the name is what makes the
   next coverage run readable, and it is the cheapest thing you do.
3. Verify with `tools/objdiff-cli.exe diff -1 <unit> --format json` as a **sanity** check (a wild
   diff means the C is probably not the function), and with the behavioural rule: the native
   replacement must leave the gate's references unchanged.
4. The copy-issuing question is answered (handover §5c.46 AP-CD §10): the cave's copies come from
   ~22 direct `GXCopyTex` call sites, dominated by **`0x800A9E24`** and **`0x800C056C`**, and the
   per-item wrapper `gx_copyEfbRectToTexObj` is *not* the issuer (79 of 28 800). Prefer those two
   when you want the copy path in C.

### Task 3 — hand back

Append to `docs/TRACK_A_HANDOFF.md` (in **your** worktree, `track-a`): what you named, what you
decompiled, and **the executed-coverage number** you moved (the share of
`logs_ap/coverage.tsv` samples whose functions now have C). Track B merges `origin/track-a`
regularly; that file is the handoff.

## 3. Machine rules — these cost runs, they are not preferences

1. **One `tls_runner.exe` at a time, host idle.** Track B's gate fingerprint is the handover frame:
   it must be **1 680**. A loaded host moves it and every Track B measurement taken then is
   **void, not a regression**. A 998-unit MWCC build saturates this machine exactly like a running
   3D game does.
2. **Never run the game.** You do not launch `build/recomp/tls_runner.exe`, ever.
3. **Never run `tools/invariant.ps1`.** That is Track B's gate.
4. **Never build or link `recomp/` or the aurora DLL** — Track B owns those.
5. **Lock the host before a long build**: create
   `G:\Program\Project The Maybe(Not) Last Story\logs_ap\HOST.lock` containing
   `track-a-build <utc-timestamp>`; delete it when the build finishes. If the file exists and its
   timestamp is under 30 minutes old, wait. If it is older, it is stale — replace it. **A second
   agent has been observed in the Track B checkout**; if the lock vanished while your build ran,
   assume a run was started and re-check its age before trusting any timing.

## 4. Path ownership

| you own | do not touch |
|---|---|
| `src/`, `asm/`, `config/`, `include/`, `configure.py`, `build.ninja`, `build/SLSEXJ/`, `docs/TRACK_A_HANDOFF.md` | `recomp/`, `tools/aurora_spike/`, `tools/w64devkit/`, `tools/DolRecomp/`, `logs_ap/`, `DEEPSEEK_HARNESS_HANDOVER.md`, `build/recomp/`, `SaveData/` |

Commit **explicit paths**, never `git add -A` (the other agent may have unstaged work in the shared
repo). Commit on `track-a` only. Style, from the existing history:

```
track-a: decompile <what> (<N> B) to readable C, coverage rank <n>
track-a: Batch <N> - name <k> core <areas> routines (covers <c> calls across <files> files)
```

## 5. Verification, always

```powershell
python configure.py progress          # must not go down; it is a build sanity check now
.\\tools\\w64devkit\\bin\\ninja.exe   # must finish green
tools\\objdiff-cli.exe diff -1 <unit> --format json   # sanity, not a 100 % requirement
```

Behaviour, not bytes, decides acceptance: a decompiled function is right when it computes what the
retail code computes, and the native replacement leaves the gate's references unchanged.

## 6. What "done" looks like

* `logs_ap/coverage.tsv`'s top 561 **game** functions have readable C — that is 99 % of the
  measured path and the first playable native slice (`docs/NATIVE_PORT_PLAN.md` §4).
* The top 47 are readable C *and* named.
* `docs/TRACK_A_HANDOFF.md` says what Track B can now compile natively that it could not before,
  and the coverage percentage moved.
* Beyond that: every executed function on every path, which the plan puts at "most of a year of
  continuous work", not a session.

If you run out of budget, stop at a committed, green state and write the handoff. Do not leave the
build red.
