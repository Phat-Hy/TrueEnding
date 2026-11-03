# TRACK A — NEXT SESSION (paste as the first message of the session)

> **This file was rewritten on 2026-11-03 (5c.46 AP-CM).** The previous version made the cave's GX
> EFB-copy issuer the #1 priority and demanded `objdiff … 0 %` before every commit. Both are retired:
> the EFB copy path belongs to the renderer Track B is replacing with aurora, and byte-matching is no
> longer the metric. What Track B consumes is **vehicle-shaped C for the queue**, and it now accepts
> it in **minutes per function** (measured: 31 functions, median 1.5 min, 40 attempted in ~50 min
> across three agents — `DEEPSEEK_HARNESS_HANDOVER.md` §5c.46 **AP-CL**).

You are **Track A** (decompilation) for *Project The Maybe(Not) Last Story*. Read in this order:
`docs/TRACK_A_AGENT.md` (mission, path ownership, machine rules — its §1 is authoritative),
`docs/TRACK_A_PILOT.md` (the exact deliverable shape and the batch protocol), then the handover §5c.46
**AP-CG** (why coverage replaced byte-matching) and **AP-CL** (the pilot, the acceptance protocol and
the walls).

## 0. The live line — verify this before anything else

* The only Track A line this repository can see is **`origin/track-a`**, currently **`41238a96`**, and
  the worktree `G:\Program\tls-track-a` is on it.
* **A report without a tip hash is not actionable.** Two Track A lines diverged on 2026-11-03 and are
  not related by history: the live one, and a session line whose base (`5f233666`) does not exist in
  this repository. Nothing from the second line could be merged, consumed or read by Track B.
* **Push to `origin/track-a`.** Commit early, commit often, push at the end of every batch. Then state
  the tip hash in your handoff and in every machine-readable report, e.g.
  `track-a @ 41238a96 + 8 commits`.
* Start by fast-forwarding: `git -C G:\Program\tls-track-a fetch && git merge --ff-only origin/track-a`.

## 1. What to work on, in order

**The queue, top-down, as behaviour-equivalent C — never for match percentage.**
`docs/PORT_DECOMPILE_QUEUE.md` is generated from `logs_ap/coverage.tsv` and ordered by measured
dispatch weight: the top 47 functions are 80 % of all dispatches, the top 561 are 99 %. Skip
SDK/libc (implemented natively by Track B) and skip the functions that `recomp/replacements.c`
already answers by hand — `tools/port_pilot.py --select` prints a partition with both exclusions
applied.

1. **Leaf functions first, in the vehicle's shape** (`docs/TRACK_A_PILOT.md` §"The deliverable"):
    `port/decompiled/fn_<PC8>.c` with a `// PORT-ROW: 0x<PC> tls_native_fn_<PC> <ret> <args>` header,
    `CPUState*` first, `u32`/`f32` arguments, every guest access through `mem_read*`/`mem_write*`.
    That is what Track B absorbs in minutes; `src/` C would need a hand-written wrapper per function
    because `src/` takes guest *pointers* and the vehicle's RAM is a big-endian image addressed by
    `u32`.
2. **The hard classes are known and priced.** Paired-single mathematics costs 5-15x a same-size
   integer leaf (the instruction is not the semantics: per-instruction rounding to f32, `ps_madds0` =
   fma + tie correction, denormal flush on `psq_st`), and anything with a **call** cannot be migrated
   yet at all — Track B is building that. Prefer integer/structural functions until Track B says the
   PSQ layer and the call convention have landed; do not spend a session duplicating the emulator's
   PSQ model into a body (that is what `0x800B4390` did, and it was rejected).
3. **Names are cheap and useful, but not the work.** They make the queue readable; they do not port a
   function.

## 2. The endianness rule — from function one, no second pass

`AP-CG §6` is now enforced, and Track B has measured how far the existing tree is from it: of the 990
asm-free units that compile for x86-64, **288 contain 996 pointer-punning casts over guest memory and
not one explicit `be*`/`read_be*` call** (`python tools/port_build.py --endian-scan`). Those units
*compile* and do not preserve semantics.

So: **yes, port C must be `be16`/`be32`/`read_be32`/`write_be32`-clean from function one.**

* Never cast a guest address to a pointer, and never overlay a struct on guest memory.
* Never use an MSB-first bitfield over a guest word (`{ u32 hi:27; … }` is correct for big-endian
  MWCC and lands in the opposite half on x86-64 — and it compiles).
* In the vehicle form the accessor does the byte swap, so the rule becomes: get the value through
  `mem_read32`/`mem_write32`, then do **explicit shifts/masks** on it.
* If a function's job is genuinely byte-order-sensitive (hashing, checksums, on-disc layout), say so in
  its header and write the order down.

## 3. Verification — behavioural, not byte-matching

* `python configure.py progress` must not go **down** from your work (build sanity).
* `ninja` must finish green.
* `tools/objdiff-cli.exe diff` is a **sanity check**: a wildly different function means the C is
  probably not that function. It is **not** a requirement, and a `100.0 % matching` session that moves
  0.00 % of executed coverage is the failure mode this brief exists to stop.
* The real acceptance is Track B's gate on the migrated function (references unchanged with
  `TLS_NATIVE_CHARGE=1;TLS_NATIVE_CHECK=1`, zero `[NativeCheck]`, `[NativeMem] 0 differing byte(s)`).
  You never run it — `tools/invariant.ps1` is Track B's instrument and only one `tls_runner` may exist.

## 4. Machine rules (they cost runs, they are not preferences)

* One `tls_runner.exe` at a time and a quiet host. A Track A build saturates this machine exactly like
  a running game, and Track B's gate fingerprint is the handover frame — it must be **1 680**.
* Take `logs_ap/HOST.lock` (`track-a-build <UTC>`) before a long build, delete it after; stale after
  30 min.
* Commit **explicit paths** (never `git add -A`), on `track-a`, then **push**.
* Do not build or link `recomp/` or the aurora DLL; do not run the game.

## 5. Handoff

Append to `docs/TRACK_A_HANDOFF.md`: the **tip hash**, the list of functions delivered with their pcs,
the bytes, what was blocked and why, and the batch's measured minutes per function. Track B merges
`origin/track-a` and re-runs `tools/port_pilot.py`.
