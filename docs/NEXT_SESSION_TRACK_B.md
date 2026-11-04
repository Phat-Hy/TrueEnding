# TRACK B — NEXT SESSION (paste as the first message of the session)

> Previous brief: `git log --oneline -- docs/NEXT_SESSION_TRACK_B.md`. Read `DEEPSEEK_HARNESS_HANDOVER.md`
> §5c.46 **AP-CQ** before anything else — it is the continuation split you are inheriting, it is accepted
> end to end, and it ends by naming the wall the next session owns (248 of 400 callers are IN-CHUNK).

You are **Track B** (native PC port) for *Project The Maybe(Not) Last Story*. Workspace
`G:\Program\Project The Maybe(Not) Last Story`, branch `track-b`. Track A (decompilation) reports from a
line this repo cannot see — see the "Track A" row of the state table and `docs/TRACK_A_AGENT.md` for the
split and the host lock.

**The destination is a native x86-64 build from decompiled C**, not a faster static-recompilation
runtime. The runner is the vehicle; every migrated function is verified by the gate.

## Read in this order

1. `docs/NATIVE_PORT_PLAN.md` — the plan, the arithmetic, the phases.
2. `DEEPSEEK_HARNESS_HANDOVER.md` §5c.46 **AP-CQ** — the continuation split: the 6-column `pc` row, the
   linkage-area exclusion, `tls_native_verify_piece`, the two negative tests, the two accepted splits and
   the **248 / 31 / 77** classification of the call wall.
3. **AP-CP** — the tail calls, `tls_native_probe_tail`, the same-chunk correction.
4. **AP-CO** / **AP-CL** — batch 2 / the pilot, the exact charge (the sentinel oracle, not the clamp).
5. **AP-CK** — the store journal/rollback/comparison and the stack-frame exclusion.
6. **AP-CI** / **AP-CG** — the vehicle and the coverage numbers.
7. `.agents/skills/recomp-debugging.md`.
8. `docs/TRACK_A_PILOT.md` — the body shape Track A writes, **now including the continuation split**.

## State you inherit (verify, do not trust)

| | |
|---|---|
| runner | built this session from the committed sources; **`62` manifest rows**. Everything AP-CP had, plus `tls_native_verify_piece` (the pc a `pc` row continues at + the lr its callee returns through), the caller's **linkage area excluded from the store comparison**, and a `[NativePiece]` summary that names which piece pcs ran and how often |
| gate | **PASS attempt 1** with `TLS_NATIVE_CHARGE=1;TLS_NATIVE_CHECK=1;TLS_NATIVE_SELFTEST=1`: handover **1 680**, popup `A81F3E35…`, content `54CB46BD…`, luma 89.89 / 38.20, save 1 348 992 / 29 344 B, **zero `[NativeCheck]`**, `[NativeMem] 469 746 024 bytes compared, 0 differing`, `[NativeCharge] 38 214 744 blocks` — **digit for digit AP-CP's total** — over 16 314 554 native calls (`logs_ap/gate_split2.log.a1`; the same PASS one split earlier in `gate_split1.log.a1`; a third run on the committed binary, `sha256 A98888B5…` in `logs_ap/gate_final.exe.sha256`, gave `logs_ap/gate_final.log.a1` with `38 202 606` - the −56-call jitter of ONE pre-existing row, with all seven split rows identical, see AP-CQ §2) |
| natives | **55 functions + 3 continuation splits = 62 rows, all accepted**: 2 protocol-era, 31 pilot, 19 Track A, 3 tail calls, and 7 piece rows — `0x800C08B0`/`0x800C08F0` (branchy entry), `0x801370C8`/`0x801370E0` (unconditional `bl __ptmf_scall`), `0x800BFAC8`/`0x800BFB2C`/`0x800BFB54` (`motion_updateFogAdj`, a 3-piece chain whose middle piece calls again). `[NativePiece] 3 263 160 piece calls checked, 0 wrong pc, 0 wrong lr` |
| manifest | `port/native/manifest.tsv`: **the store rule**, **the sentinel-oracle rule**, **the `pc`/tail-call rule** (5th column = boundary pc), **THE CONTINUATION SPLIT** (6th column = the pc the callee returns to; 4-column last piece) |
| tooling | `tools/port_split_bl.py` — **new**: `--plan <name> [--asm] [--rows]` (piece table off the GENERATED CHUNK, so it cannot disagree with the recompiler), `--list N`, `--classify` (prices the whole queue in seconds, no runner). `tools/port_pilot.py` `--absorb`/`--integrate` now carry the whole `// PORT-ROW:` line (4/5/6 columns) |
| held back | `port/decompiled/HOLD.txt` — 6 pcs with reasons (`0x80234C84`, `0x8009A018`, `0x801F0544`, `0x800B4390`, `0x800B543C`, `0x800A05FC`); `--integrate` skips them and prunes any body without a row |
| core | `tools/DolRecomp/` is git-ignored; patches 0001 (committed) + 0002 + 0003 reproduce it byte for byte. **Not touched this session** |
| DLL | `D3F7E31D…` (`G:/Program/aurora-spike/build2/libtls_aurora_live.dll`), untouched |
| control band | frame 300 CPU **10.47-21.1 ms** across this session's runs (final control on the 62-row build, charging off: 10.94 ms with Gfx 17.30); the host carried the agent's own builds, so **quote the run's own Gfx time** with the CPU figure (measured pairs: 10.47 ms CPU / 17.99 Gfx; 21.09 / 22.01) or measure on a quiet host |
| call wall | **400 game functions with a generated chunk** in the 99 % slice: **40 leaf**, **4 tail-only**, **31 splittable (197 pieces = 197 rows; 3 functions / 7 pieces written)**, **248 whose call target is in the SAME chunk**, **77 with `bctrl`/`bctr`/`blrl`** (`python tools/port_split_bl.py --classify`) |
| executed code | 3 664 functions / 1.98 MB; the top 47 are 80 % of dispatches (`logs_ap/coverage.tsv`) |
| Track A | hands over **files** (no pushes, no writes into the live worktree) from its own line: `G:\Program\TrueEnding-TrackA\build\port_batch{,2}\`; treat the hash as provenance only — the bodies absorb because they compile here and the gate accepts them |

## Do first — one control run

```
pwsh -NoProfile -File logs_ap\perf\cadence_run.ps1 -Tag base_next6 -Frames 900
```

Expect **frame 300 CPU ~10-13 ms** on a quiet host (this session: 10.47 with the host's own builds
running; the same binary moved to 21.09 with Gfx 22.01 when the host was loaded, so always read the pair).
Take `logs_ap/HOST.lock` before any run (`track-b-<what> <utc>`) and delete it after; one `tls_runner` at
a time. A 900-frame run reports `mode=STALL` spuriously and cannot reach handover 1 680.

## Next work, in order

1. **THE 248 IN-CHUNK CALLERS — the call wall's real body, and the session's definition of work.** A call
   whose target is in the SAME 16 KB chunk compiled to `ctx->lr = <cont>; goto label_<target>;`: the
   callee ran inside the same block, the chassis never dispatched it, and neither a static charge nor the
   oracle (which cannot stop mid-block) is exact. Two candidate designs, costed in AP-CQ §4:
   * **deferred aggregate verification** (a vehicle change): the entry piece probes ONCE over the whole
     original function — journal, roll back every store including the callee's — and the comparison
     happens at the last piece's return; the two extra dispatches (callee + continuation) are credited
     back by the pieces that caused them, which is exact because each piece knows it was entered as a
     same-chunk continuation. Start from `tls_native_probe_tail`'s `-1` rule (AP-CP) — it is the same
     correction, one piece earlier.
   * **finer chunk granularity** (a `tools/DolRecomp` core change): 16 KB is what decides the
     classification; a smaller unit moves most of the 248 into the splittable set and costs a full
     recompile of all chunks plus a bigger dispatch table. Measure before committing to it.
2. **Batch the 28 remaining splittable functions** (~60 rows) — `python tools/port_split_bl.py --list 40` and
   `--plan <name> --asm --rows` give the piece table and the row templates; write the bodies in
   `port/decompiled/`, `--absorb` → `--integrate` → **one gate run per ~30 rows** (a gate run is ~4 min
   on this host, a row change costs ~33 s to build). Note `atn_Model_drawSubNodes` and several others are
   paired-single, so item 4 pays for itself here.
3. **The 4 remaining tail-only rows are free wins** (`thread_findAndNotify`, `thread_findTaskById`,
   `fn_801FED70`, `seq_bindSlotResource`, one PSQ) — each is one `pc` row with a 5th column.
4. **The paired-single layer, exported.** 10 leaves are PSQ; `0x800B4390` had to copy ~150 lines of
   `cpu.c` to be bit-equal and was held for it. Export `extend_f32_bits`, `ps_muls0`, `ps_madds0` (+tie
   correction), `psq_store_value` and `fres` as callable host functions (core patch + `port/psq.h`).
5. **Phase 1's link target** (still absent): link the 990 compiled units with `main` + SDK shims and reach
   a native boot frame. Note `python tools/port_build.py --endian-scan`: 288 of 990 units pun guest memory
   996 times with zero explicit `be*` calls — that is the retrofit list, and it is why the byte-order rule
   is enforced from function one.

## Traps (all measured)

* **The charge must be EXACT.** The oracle runs with the real `ctx->downcount` and `s.lr = TLS_ORACLE_LR`
  (outside every chunk), stopping when the run leaves the function's chunk. Do not reintroduce AP-CJ's
  clamp. A split piece charges **its own guard and nothing else**: no block is given back for a
  cross-chunk call, because the chassis dispatches the callee where the original chunk did; the accepted
  split's `[NativeCharge]` total is unchanged to the digit.
* **The caller's linkage area `[sp_entry, sp_entry + 8)` is dead memory** and is now excluded from the
  store comparison. Without it EVERY `bl` caller fails with `MISMATCH-MEM` on 4 bytes per call: the
  oracle writes its sentinel at `entry_sp + 4` (`stw r0, N+4(r1)`), the piece writes the real lr. No leaf
  can hit it (no lr to save), which is why the 55 leaf rows never did.
* **A same-chunk boundary is refused, not measured.** `tools/port_native.py` fails the build with
  "the call target is in the SAME chunk", and a same-chunk *tail* is held (`0x800A05FC`). Both are the
  same physics: the callee ran inside the same block.
* **A piece must reproduce the frame literally** (`stwu`, `mflr`/`stw r0, N+4(r1)`, `stw r31`), and leave
  the registers the original left at the boundary — `or r12, r3, r3` in `fn_801370C8` is the
  pointer-to-member `this`, not dead code. The continuation must read the caller's lr **out of the
  frame**: `cpu->lr` there is the callee's return address.
* **A `pc` row's result is a pc, not r3** — checked by `tls_native_verify_piece` (and non-vacuous: the
  two negative runs in AP-CQ §3). A wrong pc or lr is `MISMATCH-PC` / `MISMATCH-LR`.
* **A store migration is only sound because the oracle's writes are rolled back**, and the callee's own
  frame `[sp_lo, sp_entry)` is dead memory. Bodies must store only to MEM1/MEM2: `NON-RAM-STORE`
  refuses the run.
* **`port/native/*.c` compiles with `-ffp-contract=off`.** Use `fmaf(...)` where the asm has `fmadds`.
* **Argument lists are a contiguous prefix of `r3..`** (no skipped register) and may mix int/float: the
  ABI files them independently, `u32,f32,u32` = r3, f1, r4. A register the body reads but the row omits
  arrives as garbage; a register outside `r3..` (r2, r12, the FP env) must be read/written through
  `cpu->gpr[]` directly, as the accepted bodies do.
* **Never put a row on a pc `recomp/replacements.c` answers** (`--integrate` prints `SKIP`), and
  `port/decompiled/HOLD.txt` is the hold list.
* **A failure names its pc in `[NativeCheck]`** (`MISMATCH`, `MISMATCH-MEM`, `MISMATCH-PC`,
  `MISMATCH-LR`, `NON-RAM-STORE`) — bisect by commenting rows out. A gate run is ~4 min, a row change
  ~33 s (the 459 chunks do NOT rebuild on a `recomp/*.h` change; only touching
  `tools/DolRecomp/src/cpu/*.c|h` costs the full rebuild).
* **The gate's internal call population is NOT bit-deterministic, its references are.** Three runs of
  the same sources produced `[NativeCharge]` 38 214 744, 38 214 744 and 38 202 606: the difference was
  56 calls of ONE pre-existing row (`0x800763C0`), with every split row bit-identical. The hashes,
  luma, save and handover were identical in all three. So compare **per-row counts** (`[NativePiece]`,
  `[NativeMem]`, the histogram) when comparing across runs, never just the total.
* **A piece row can run without ever being dispatched** in the frames you looked at: check the
  `[NativePiece]` breakdown (pc + call count) before claiming a split is proven. `0x800C08F0` is
  dispatched 0 times in 900 frames and 12 822 times in the gate's 3 520.
* Carried: `--blocks 0` means UNLIMITED; a charged run measures behaviour, not speed; performance with
  charging off runs different content; `[FrameSplit]` figures are per frame; cave totals are not
  comparable across sessions (quote interleaved pairs); the gate's handover must be **1 680**; a second
  agent has been seen in this checkout — if `git status` shows files you did not edit, stop.

## Definition of done for the session

**The 248 in-chunk callers get a mechanism that is exact** — either the deferred aggregate comparison or a
chunk granularity whose arithmetic closes — proven on at least one function end to end: gate PASS under
`TLS_NATIVE_CHARGE=1;TLS_NATIVE_CHECK=1`, zero `[NativeCheck]` of every kind, `[NativeMem] 0 differing
byte(s)`, and the frame's `[NativeCharge]` total unchanged from the original's. Leaves are done, tail
calls are done, cross-chunk `bl` callers are done (31 of them are writable today); the in-chunk 248 and
the indirect 77 are what stand between the vehicle and the queue.
