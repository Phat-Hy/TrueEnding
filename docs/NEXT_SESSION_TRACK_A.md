# TRACK A — NEXT SESSION (paste as the first message of the session)

You are **Track A** (byte-matching decompilation) for *Project The Maybe(Not) Last Story*.

## 0. Where you are — check this before anything else

* Your checkout is the worktree **`G:\Program\tls-track-a`**, branch **`track-a`**.
* **Verify the branch is the live line**: `git -C G:\Program\tls-track-a log --oneline -1` and
  `git -C G:\Program\tls-track-a fetch` (or `git ls-remote`). The first worktree was accidentally
  created from a **stale local `track-a` (79da3be4)** while the live line is **`origin/track-a`**
  (`44b3c55c`, 172 commits ahead). If you are behind, fast-forward before committing anything:
  `git -C G:\Program\tls-track-a merge --ff-only origin/track-a`.
* `orig/` (the retail DOL), `build/compilers` (MWCC `Wii/1.0`) and `tools/w64devkit` are junctions
  to the main checkout; `tools/*.exe` and `tools/patch_ldscript.py` + `tools/project.py` were copied
  in because they are git-ignored or only exist on `track-b`.

## 1. Read this, in full, then follow it

**`docs/TRACK_A_AGENT.md`** (in your worktree). It contains the mission, the current state, the
corrected priorities, path ownership, verification commands, commit style and the machine rules.
Task 1 is "prove the toolchain": `python configure.py`, `tools\w64devkit\bin\ninja.exe`,
`python configure.py progress`.

Baseline it must reproduce (the last run did, 1006/1006 targets, `orig/main.dol: OK`):

```
All: 99.77% fuzzy, 99.30% matched, 99.77% linked (999 / 1025 files)
  Code: 7425512 / 7477608 bytes (18054 / 18155 functions)
  Data: 800 / 1432252 bytes (0.06%)
```

## 2. What changed since the brief was written (read this before Task 2)

The first agent run disproved the brief's original Task 2. The eight "hot PCs" Track B gave were
**already named and are leaf stubs** — `PSMTXConcat` 2.7 %, `_restgpr_27` 1.1 %,
`atn_SmallAllocator_allocate+0x68` 0.8 %, `_savegpr_27` 0.8 %, `PSMTXMultVec` 0.7 %, `PSVECMag`
0.5 %, `model_updateBoneTransforms` 0.5 %, `__fill_mem+0xA4` 0.5 %. A flat PC histogram attributes a
callee's time to the callee, so **do not spend budget naming leaves**.

## 3. Priority, in order

1. **The guest function(s) that issue the cave's ~255 GX EFB copies per frame** (BP 0x52 /
   `GXCopyTex`-style setup). Track B emulates each copy with a readback; the copy path is
   13-14.5 ms of a 47.5 ms frame. Name them, record **how they are reached** (caller chain, module)
   and, if several, their relative frequency. This is the single highest-value Track A output for
   Track B.
2. **Callers, not callees.** The largest caller of `PSMTXConcat`/`PSVECMag` in the cave (model/bone
   code) is the next useful target; state whether `model_updateBoneTransforms` is decompiled to C or
   only named.
3. Only if the owner asks: the remaining **data** gap (800 B, 0.06 %) and the 101 unlinked units.

## 4. Machine rules (they cost runs, they are not preferences)

* **One `tls_runner.exe` at a time and host idle.** A Track A build saturates the machine exactly
  like a running game; Track B's gate fingerprint is the handover frame and it must be **1 680**.
* Take `G:\Program\Project The Maybe(Not) Last Story\logs_ap\HOST.lock` before a long build
  (contents `track-a-build <UTC>`), delete it after; stale after 30 min.
* Never run the game, never run `tools/invariant.ps1`, never build or link `recomp/` or the aurora
  DLL — that is Track B's.
* Commit **explicit paths** (never `git add -A`) on branch `track-a`; style:
  `track-a: decompile <what> (<N> B) to 100.0% matching C` /
  `track-a: Batch <N> - name <k> core <areas> routines (…)`.
* Verification: `python configure.py progress` must not go down; `ninja` must be green;
  `tools/objdiff-cli.exe diff` must be 0 % before a commit.

## 5. Handoff

Append to `docs/TRACK_A_HANDOFF.md` in your worktree: what you named, what you decompiled to C, and
what Track B can now read that it could not before. Track B merges `track-a` regularly.
