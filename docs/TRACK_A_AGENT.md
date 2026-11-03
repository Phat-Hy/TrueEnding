# TRACK A AGENT BRIEF — byte-matching decompilation

You are the Track A agent for **Project The Maybe(Not) Last Story** (native PC recompilation of
The Last Story / Wii SLSEXJ). This file is your whole starting context; read it before anything
else, then follow its first tasks in order.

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

## 1. What Track A is, and what it is for

Track A reproduces the retail `main.dol` **byte-for-byte** from `src/` + `asm/` + `config/`.

Current state (verify it yourself in task 1, do not trust this table blindly):

| | |
|---|---|
| code matched | **99.30 %** (7 425 512 / 7 477 608 B) |
| functions | 18 054 / 18 155 |
| units | 999 / 1 025 linked |
| remaining binary gap | **data**, 800 B of 1 432 252 B (0.06 %) |
| readable C | ~2 000 functions |
| `asm/` | 767 files, 126.8 MB of disassembly (the rest not yet C) |
| `config/symbols.txt` | 18 103 extents, but only **411 human names** — 17 692 are `fn_XXXXXXXX` |

**The rule that decides your priorities:** Track A does not change Track B's runtime. The runner
links no `src/` object — it recompiles the retail DOL — so matching the last data bytes, the last
38 sub-100 % functions, or more SDK asm **does not move the game's speed or its picture at all**.
What Track A can hand Track B, in order of value:

1. **Names.** Every Track B probe prints raw hex (`0x805F89F0`); with a name it prints
   `atn_Foo+0x24`. This is the cheapest, highest-yield thing you can do, and it makes every future
   Track B profile readable.
2. **Readable C of the functions Track B is stuck on** — the hot ones, or the ones named in
   `docs/TRACK_A_HANDOFF.md` §2.
3. Nothing else for Track B.

So: **prefer value over count.** A batch of 55 four-byte getters is low value; naming and
decompiling twenty functions the game actually spends time in is high value.

## 2. First tasks, in order

### Task 1 — prove the toolchain and record the baseline (do this first, once)

```powershell
cd G:\Program\tls-track-a
python configure.py
.\\tools\\w64devkit\\bin\\ninja.exe            # first run splits the DOL and builds 998 units
python configure.py progress                  # prints the match percentage
```

The first `ninja` may take 10-20 minutes (it splits the DOL, generates `build/SLSEXJ/config.json`
and rebuilds every unit). Record the `progress` output verbatim in your first commit message.

Known cross-track gap, fixed by copying: `tools/patch_ldscript.py` and `tools/project.py` exist only
on `track-b`, but the configured build invokes `patch_ldscript.py` during the SPLIT step. They have
been copied into your worktree; if you ever recreate it, copy them from the main checkout first, and
consider committing them on `track-a` so the worktree is self-contained.

### Task 2 — name the hot functions (cheap, high yield)

Track B profiled the cave frame and these are the guest PCs that actually burn time
(`TLS_PC_HIST`, 3 000-sample windows, field frames 2 092-2 194). Several are already named — check
`config/symbols.txt` before adding anything:

```
0x805F89F0  2.7 %    0x80695EF8  1.1 %    0x8008367C  0.8 %  (already atn_SmallAllocator_allocate+0x68)
0x80695EAC  0.8 %    0x805F93C0  0.7 %    0x805F9940  0.5 %
0x800BDB58  0.5 %    0x80006638  0.5 %
```

For each: find the containing function extent in `config/symbols.txt`, identify what it does
(callers via `tools/dol_xref.py` / `tools/find_xref.py`, callees, the data it touches), and give it
a real name. Naming does not change matching, so `progress` must be **identical** before and after —
that is your verification. Commit with the names and the evidence.

Also useful to Track B and cheap: the `d3d11_efb_copy_to_guest` path spends its time in **guest
code that issues ~255 EFB copies per frame** in the cave. If you find the guest function that
issues those copies, name it — it is the single most valuable name for the next Track B session.

### Task 3 — readable C for the top few, one at a time

Pick the top 3-5 from task 2 that are still `fn_XXXXXXXX`, and decompile them to readable C in
`src/`. They are probably **large** (the cave's hot code is rendering/model/HUD), so expect hours,
not minutes, per function — that is the trade you are making for value.

Rules for this: `objdiff-cli diff` per function, 100 % match before you commit, and `.agents/skills/decomp-matching.md`
for MWCC specifics (declaration order, `-inline deferred`, float constant placement, loop shape).

### Task 4 — hand back

Append to `docs/TRACK_A_HANDOFF.md` (in **your** worktree, `track-a`): what you named, what you
decompiled, and anything Track B should now be able to read that it could not before. Track B merges
`origin/track-a` regularly; that file is the handoff.

## 3. Machine rules — these cost runs, they are not preferences

1. **One `tls_runner.exe` at a time, host idle.** Track B's gate fingerprint is the handover frame:
   it must be **1 680**. A loaded host moves it (660 / 780 / 900 / 960 / 1080) and every Track B
   measurement taken then is **void, not a regression**. A 998-unit MWCC build saturates this
   machine exactly like a running 3D game does.
2. **Never run the game.** You do not launch `build/recomp/tls_runner.exe`, ever.
3. **Never run `tools/invariant.ps1`.** That is Track B's gate.
4. **Never build or link `recomp/` or the aurora DLL** — Track B owns those, and Windows holds the
   images while a run is in flight.
5. **Lock the host before a long build** (the Track B agent does the same before a run):
   create `G:\Program\Project The Maybe(Not) Last Story\logs_ap\HOST.lock` containing
   `track-a-build <utc-timestamp>`; delete it when the build finishes. If the file exists and its
   timestamp is under 30 minutes old, wait. If it is older, it is stale — replace it.

## 4. Path ownership

| you own | do not touch |
|---|---|
| `src/`, `asm/`, `config/`, `include/`, `configure.py`, `build.ninja`, `build/SLSEXJ/`, `docs/TRACK_A_HANDOFF.md` | `recomp/`, `tools/aurora_spike/`, `tools/w64devkit/`, `tools/DolRecomp/`, `logs_ap/`, `DEEPSEEK_HARNESS_HANDOVER.md`, `build/recomp/`, `SaveData/` |

Commit **explicit paths**, never `git add -A` (the other agent may have unstaged work in the shared
repo). Commit on `track-a` only. Style, from the existing history:

```
track-a: decompile <what> (<N> B) to 100.0% matching C
track-a: Batch <N> - name <k> core <areas> routines (covers <calls> calls across <files> files)
```

## 5. Verification, always

```powershell
python configure.py progress          # the number must not go down; naming must not change it
.\\tools\\w64devkit\\bin\\ninja.exe   # must finish green
tools\\objdiff-cli.exe diff -1 <unit> --format json   # per function, 0 % diff before committing
```

## 6. What "done" would look like

* `progress` at 99.30 % with the data gap closed (0.06 %) — the binary is then byte-identical.
* The top Track B hot functions have names, and the three or four largest are readable C.
* `docs/TRACK_A_HANDOFF.md` says what Track B can now read that it could not before.

If you run out of budget, stop at a committed, green state and write the handoff. Do not leave the
build red.
