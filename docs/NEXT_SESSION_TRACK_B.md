# TRACK B — NEXT SESSION (paste as the first message of the session)

> Previous brief: `git log --oneline -- docs/NEXT_SESSION_TRACK_B.md`. Read `DEEPSEEK_HARNESS_HANDOVER.md`
> §5c.46 **AP-DU** first (six more register rows cleared - the `cr` class is EMPTY, the set is down to 28 rows / 417 615 calls from 169 / 7 728 379, and the armed check also caught a regression this session introduced), then **AP-DT** (a folded row is NOT one line: the fold also drops CR0), then **AP-DS** (the 169 register-disagreeing rows are TRIAGED BY REGISTER, and 132
> of them were ONE mechanical gap: a body written before AP-DM performs only the `fpr` half of `lfs`,
> leaving `ps1` stale — 815 insertions in 62 bodies, **169 rows -> 37**),
> then **AP-DR** (the popup re-record `A81F3E35` -> `05E45FF1` and the sentinel-store repair), **AP-DQ**
> (the one-row bisect), **AP-DP** (the counted-loop inner leader's EDGE cost and the lr leak), **AP-DO**
> (the 1 717-row baseline), **AP-DN** (a wrapping `rlwinm` mask is not an empty mask — §4 corrects AP-DM
> §16's "one model's geometry not drawn" reading), **AP-DM**, **AP-DL**, **AP-DK**, **AP-DJ**, **AP-DI**,
> **AP-DH**, **AP-DG**, **AP-DF**, **AP-DE**, **AP-DD**, **AP-DC**, **AP-DB** (§6, the indirect class),
> AP-CX §2, AP-CT §4, AP-CU, AP-CS §5, AP-CP.

You are **Track B** (native PC port) for *Project The Maybe(Not) Last Story*. Workspace
`G:\Program\Project The Maybe(Not) Last Story`, branch `track-b`. The destination is a native x86-64 build
from decompiled C, not a faster static-recompilation runner.

## The one-sentence state

**The accepted state is 1 719 rows and unchanged in every reference — gate PASS attempt 1 at popup
`05E45FF1…`, content `54CB46BD…`, handover 1 680, save 1 348 992 / 29 344 B — with `[NativeCharge]`
43 369 338 = `[NativeLedger]`, 0 differing bytes, 0 `[NativeLeak]`, and the session's real result: the
register-disagreeing set is re-measured, triaged by register, and cut from **169 rows / 7 728 379
disagreeing calls to 28 rows / 417 615** - 94.6 % of the calls and 83 % of the rows, in three batches (AP-DS, AP-DT, AP-DU), with **zero new rows** and no reference moved.**

## State you inherit (verify, do not trust)

| item | value |
|---|---|
| runner | **1 719 manifest rows**, `port_split_bl.py --check-rows` clean 1 719/1 719, binary **`E08182BA…`** (`logs_ap/exe_batch35.sha256`), 287 objects, 136.24 MB |
| gate | **PASS attempt 1**, `logs_ap/gate_b35_apdu.log` — handover 1 680, popup `05E45FF1…` (luma 89.89, bright>250 0.0185), content `54CB46BD…`, luma 89.89 / 38.20, save 1 348 992 / 29 344 B |
| counters | `[NativeCharge]` 43 369 338 = `[NativeLedger]` (90 329 765 native calls), `[NativeMem]` 1 337 785 574 bytes compared / **0 differing** / 0 non-RAM, `[NativePiece]` 77 327 968 calls, **0/0/0/0**, `[NativeSelftest]` PASS, `[NativeLeak]` **0** |
| `[NativeInline]` | 368 764 in-block calls, 4 715 708 chunk dispatches absorbed, 5 suspended-without-writing-lr, **218 stack words repaired** (AP-DR) |
| **register check (armed)** | **28 rows / 417 615 disagreeing calls** out of 80 279 663 piece calls at 3 520 frames. Run it as `TLS_NATIVE_REGS=1;TLS_NATIVE_CHECK=1` — **`TLS_NATIVE_REGS` alone arms nothing and prints NO `[NativePiece]` lines at all** (AP-DS §2) |
| remaining register classes | gpr 10 rows / 151 612, fpr 5 / 99 988, **ps1 5 / 78 728**, xer 7 / 60 143, fpscr 1 / 27 144 — **the cr class is EMPTY** and every row carries its mechanism in AP-DU §7 |
| held rows | none row-wise; `HOLD.txt` still lists its 4 pcs; 0x800BF100 (9-cycle drain), 0x8046E55C / 0x804716B8 pruned |
| THE FIX (AP-DR) | `recomp/host_runner.c`: `tls_repair_oracle_lr_store(ctx, caller_sp, saved_lr)`, called from `tls_native_guest_call_yield` AND `tls_native_guest_call_impl` |
| THE FIX (AP-DS) | `tools/port_fix_lfs_ps1.py` — after every emitted `cpu->fpr[N] = (f64)tls_ldf32(cpu, …); /* lfs … */` the body also writes `cpu->ps1[N] = cpu->fpr[N];`. Landed: **815 insertions, 62 files, 0 deletions**; idempotent (`--write` rewrites, default reports and exits 1) |
| instruments | `TLS_NATIVE_FRAMECHG=1` → per-frame blocks/charge; `TLS_NATIVE_RETCHAIN=1` → `[NativeRetCh]`; `TLS_NATIVE_REGS=1;TLS_NATIVE_CHECK=1` → per-row `first=<reg>` in the `[NativePiece]` table (new, AP-DS) |
| unproven (113) | still commented `UNPROVEN (AP-DO)`; a run that reaches their content is still needed |
| emitters NOT landed | `addic` CA (XER 0x20000000 vs 0 on 320 183 calls of fn_800ED42C — now also visible as register row `0x800ED42C first=xer`, 34 532 of its calls in the gate window) |
| latent | `fn_8046E890` and `net_listClearAll` still carry the inner-leader over-charge (bodies re-emitted with the edge, then reverted) |
| charge-model debt | **52 516 blocks** of uncredited same-chunk CHAINED returns across **75 accepted rows** (2 100 frames) — measured, deliberately NOT charged (AP-DR §11) |
| indirect (measured) | 4 201 355 indirect calls over 707 sites; 582 sites (82 %) took exactly ONE target |

## Do first — one control run, and believe it before anything else

```powershell
pwsh -NoProfile -File logs_ap\perf\cadence_run.ps1 -Tag base_next26 -Frames 900
```

Take `logs_ap/HOST.lock`, delete it after, one `tls_runner` at a time (`Get-Process` first). Frame 300 CPU
low teens ms, Gfx high teens (AP-DS read 12.06 / 16.92 on a quiet host; AP-DR 12.79 / 18.21). **A loaded
host fakes EVERYTHING**: the AP-DR experiment gate needed attempt 2 because attempt 1 read popup
`D48DE66F` / luma 103.13. Gfx ~50 ms or handover 720 → stop.

## Next work, in order

1. **The 10 gpr rows** (151 612 calls) — every one is now a small, single-digit-count row:
   `801FED70` / `801FECE0` / `801FEDBC` (gpr6), `80075F6C` (gpr8), `8071C448` (gpr4 — its loop keeps
   r4/r5/r31 and its exit CR0 depends on which of its two breaks fired), `801F6CB0`, `800B3424`,
   `8071CBE0`, `800ABDA8` (gpr3), `80075E00` (gpr4). The rules AP-DT/AP-DU measured: **a folded row is
   not one line** (the fold drops CR0 too), **a row can hide a second defect behind its first**
   (`0x800763FC` reported `cr`, then `gpr3`), and **the exit CR0 is the LAST compare on the path taken,
   not every compare**. Prove each row with the armed check (`TLS_NATIVE_REGS=1;TLS_NATIVE_CHECK=1`)
   showing it LEAVE the table, then the gate — and re-read that check after every edit, because it also
   caught a result-branch inversion this session made (AP-DU §4).
2. **The 5 `fpr` rows and the 1 `fpscr` row** (127 132 calls): folded single-precision results
   (`cpu->fpr[d] = (f64)f1;` also needs `cpu->ps1[d] = cpu->fpr[d];`) and a `fcmpo`, which writes FPSCR's
   FPRF/exception bits — the body cannot get those from a C `<=`.
3. **The 7 `xer` rows** (60 143 calls) — the `addic`/overflow family, and the `addic` CA table fix lands
   here anyway (item 6).
4. **The 5 residual ps1 rows** (`0x80075E94`, `0x80075EB8`, `0x80075FF8`, `0x8007601C`, `0x801F4974`,
   78 728 calls) — hand-written bodies: `cpu->fpr[1] = (f64)f1;` for a single-precision *result* also
   needs `cpu->ps1[1] = cpu->fpr[1];` (the chunk's `write_single_result` does both).
5. **Promote the register check to an acceptance criterion — only once it reads 0.** It cannot be one
   today: 28 rows disagree and every gate in the project passes them, which is exactly why AP-DN's
   wrapping-`rlwinm` survived two gates before the picture caught it.
6. **The 52 516-block same-chunk-return charge correction** (AP-DR §11): `return_dispatch_<base>` CHAINS
   at a same-chunk target only while the decrementer is not exhausted, so a native hand-over there spends
   a block the original never spent — the mirror of AP-CP's tail credit WITH the budget test AP-DE's
   attempt lacked. `[NativeRetCh]` prints the split per row. It moves the accepted charge, so it is a
   batch with its own gate and its own argued re-record.
7. **The `addic` CA table fix** — 320 183 calls of `fn_800ED42C`; needs its own gate. (Now double-visible:
   it is also register row `0x800ED42C first=xer`.)
8. **A batch from the latent inner-leader rows**: `fn_8046E890` and `net_listClearAll` (which also has an
   expressible second piece `0x807251DC` the accepted set does not carry).
9. **The 113 unproven rows** need a run that reaches their content (save menu, boss phase, item slot, the
   network SDK): lengthen the run (a 6 000-frame gate is one attempt) or script the input.
10. **The 582 one-target indirect sites** (AP-DB §6); then **Phase 1's link target**
   (`port_build.py --endian-scan`: 288 of 990 units).

## Re-emitting / reinstalling a batch

`python tools/port_emit_batch.py --write --fns "<pc>:<name>:<src>,…"` writes the bodies and **appends a row
for every piece the manifest does not have — including pieces the manifest has COMMENTED as UNPROVEN,
which then become ACTIVE rows.** After any `--write`, diff the manifest row count and delete the appended
block. `build/assemble_batch_manifest.py` assembles the full manifest from `build/manifest_full.tsv` + the
fresh `build/emit_*.c.rows` and applies the OFF set. **A re-emit does not rewrite a row the manifest
already has** — `reset_batch_rows.py` first if a row's shape changed. A pc with a hand-written hook in
`recomp/replacements.c` cannot also have a row (0x80091684, 0x8008D6C0, 0x800A0A68 — the emitter skips
them and says so). `python build/toggle_row.py <pc> on|off` installs/holds ONE row in both manifest copies
with its note intact; `build/toggle_held_rows.py on|off` does the AP-DP pair.
**`python tools/port_fix_lfs_ps1.py`** (new) repairs a body written before AP-DM: it reports by default
and rewrites with `--write`, is idempotent, and touches ONLY lines of the emitter's own form — never a
hand-written body that folded the load into a local.

## Traps (all measured)

**`TLS_NATIVE_REGS=1` ALONE ARMS NOTHING.** The register comparison runs inside `tls_native_verify_piece`,
which needs the probe, which is armed by `TLS_NATIVE_CHECK` (or `TLS_NATIVE_TRACE`). Without it a 3 520-frame
run exits 0, reports `handover 1680`, and prints **no `[NativePiece]` line at all** — "clean" and "never
measured" look identical. **A FIXED EMITTER DOES NOT REWRITE THE BODIES ALREADY ON DISK** — that is what
AP-DS's 62 files were, and it is why a 1 250-row state carried a 4-million-call register divergence through
six gates. **A FABRICATED lr IS ALSO A STORE**: the probe's sentinel gets STORED into guest memory by every
in-block callee's `mflr r0; stw r0, N+4(r1)` at `[caller_sp+4]`, and a callee that SUSPENDS leaves its frame
live, so the dispatch that RESUMES it loads the sentinel back as its return address; **AP-CQ's excluded
window `[sp_entry, sp_entry+8)` is not dead memory in that case.** The repair is
`tls_repair_oracle_lr_store`; the `[NativeInline] … stack word(s) repaired` count is its evidence, and
`[NativeLeak]` is the invariant that must stay at zero. **THE TRACE PATH MUST BE RELATIVE** —
`TLS_BLOCK_TRACE`'s `sscanf("%d,%499s")` truncates at the first space and the workspace path has three, so
the run then silently writes nothing. **THE PER-FRAME CHARGE TOTAL FINDS THE FIRST DIFFERING FRAME**
(`TLS_NATIVE_FRAMECHG=1`), and the block trace of that frame then names the dispatch. **A COUNTED-LOOP HELPER
CHARGES ONCE AT ITS HEAD**; an inner leader's cost rides the EDGE that enters the span from outside
(`docs/apdp_tools/scan_loop_edge_dc.py`: 10 addresses, 6 rows). **A HAND-OVER AT A PRE-CALL TEST IS NOT A
DIFFERENT DISPATCH FROM ONE AT A LOOP HEAD.** **THE JOURNAL IS BLIND TO A PATH THAT STORES THE SAME
ADDRESSES** and to a window excluded by `tls_native_compare_byte`. **THE PROBE'S SENTINEL MUST NEVER REACH
THE GUEST** — check both halves: `ctx->lr` (AP-DP) and guest MEMORY (AP-DR). **A ONE-ROW GATE IS THE
CHEAPEST BISECT AND IT IS DECISIVE.** **A 2 100-frame check is not the gate** (the popup is 3 500). **A GATE
IS ONLY A GATE ON A QUIET HOST.** **A DETERMINISTIC POPUP MOVE IS NOT HOST NOISE.** **A WRAPPING `rlwinm`
(MB > ME) IS NOT AN EMPTY MASK.** **THE GX FIFO IS THE GUEST'S OUTPUT AND ONLY
`gx_pipeline_feed_byte/feed_bytes` SEE ALL OF IT.** A yielding row is exactly one dispatch; `_yield` keeps
the callee's lr on a suspension; a region with a back edge pays the chunk's own cycle costs;
`stwux/stwu/lwzu` update rA; a record form sets CR0; `ret:<off>` is entry-relative; `-is` immediates are
high-half; byte access via `mem_read8/mem_write8`; **`lfs`/`lfsx` and every single-precision RESULT write
BOTH `fpr[d]` and `ps1[d]`, while `fmr`/`fneg`/`fabs`/`lfd` write `fpr` only** (each verified against the
chunk). Sandbox: `Move-Item` to `build/` where `Remove-Item` fails. Carried: `--blocks 0` = UNLIMITED **and
unusable** (the boot frame never ends — AP-BV); the handover must be 1 680; if `git status` shows files you
did not edit, stop.

## Definition of done for the session

One of: the register-disagreeing rows cut further (today 28 rows / 417 615 calls — the 10 gpr rows are 151 612 of them, and every remaining one carries a measured mechanism in AP-DT §6), the 52 516-block
same-chunk-return correction landed with its own gate and argued re-record, the `addic` CA fix landed, the
113 unproven rows exercised, the latent inner-leader batch landed, the 582 one-target indirect sites, or
Phase 1's link target — plus, for any batch: gate PASS with `--check-rows` clean under
`TLS_NATIVE_CHARGE=1;TLS_NATIVE_CHECK=1;TLS_NATIVE_SELFTEST=1;TLS_NATIVE_LEDGER=1`, zero `[NativeCheck]` of
every kind, **zero `[NativeLeak]`**, `[NativeMem] … 0 differing byte(s)` and 0 non-RAM calls, charge =
ledger, the references as currently recorded in `tools/invariant.ps1` (handover 1 680, popup `05E45FF1…`,
content `54CB46BD…`, save 1 348 992 / 29 344 B) — **any change to a reference must be argued and recorded
in the section, never silently re-recorded** — a binary hash in `logs_ap/exe_batch<N>.sha256`, reconcile
clean, `port_row_evidence.py <gate log>` reporting no undispatched rows, an armed register check
(`TLS_NATIVE_REGS=1;TLS_NATIVE_CHECK=1`) whose row count did not grow, and a control run first. If a batch
is withdrawn, prove it with the binary hash; if a mechanism is built but the gate never reaches it, say so
with the counter that proves it.
