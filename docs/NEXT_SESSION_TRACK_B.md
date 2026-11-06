# TRACK B — NEXT SESSION (paste as the first message of the session)

> Previous brief: `git log --oneline -- docs/NEXT_SESSION_TRACK_B.md`. Read `DEEPSEEK_HARNESS_HANDOVER.md`
> §5c.46 **AP-DR** first (the held row is EXONERATED: the popup move was a pre-existing probe defect — an
> in-block callee STORES the oracle sentinel `0x8FFFFFFC` in the caller's 8-byte linkage area and a dispatch
> that RESUMES the suspended callee loads it back as its return address; the accepted state did it once per
> gate at frame 1688, which is why the popup hash had to be re-recorded `A81F3E35` → `05E45FF1` with luma
> unchanged 89.89), then **AP-DQ** (the one-row bisect), then **AP-DP** (the counted-loop inner leader's EDGE
> cost and the lr leak), then **AP-DO** (the 1 717-row baseline), **AP-DN**, **AP-DM** (§16's "one model's
> geometry not drawn" reading is WRONG — AP-DN §4 has the correction), **AP-DL**, **AP-DK**, **AP-DJ**,
> **AP-DI**, **AP-DH**, **AP-DG**, **AP-DF**, **AP-DE**, **AP-DD**, **AP-DC**, **AP-DB** (§6, the indirect
> class), AP-CX §2, AP-CT §4, AP-CU, AP-CS §5, AP-CP.

You are **Track B** (native PC port) for *Project The Maybe(Not) Last Story*. Workspace
`G:\Program\Project The Maybe(Not) Last Story`, branch `track-b`. The destination is a native x86-64 build
from decompiled C, not a faster static-recompilation runner.

## The one-sentence state

**The accepted state is 1 719 rows — the 1 718-row set plus `0x800A1340`, which is not merely neutral but
PROVEN neutral (+3 blocks over 2 100 frames) once the probe defect it exposed is fixed — gate PASS attempt 1
at popup `05E45FF1…` (**re-recorded** this session, luma unchanged 89.89; `A81F3E35…` had been recorded over a
fabricated return the accepted state itself admitted at frame 1688), content `54CB46BD…` (unchanged),
handover 1 680, save 1 348 992 / 29 344 B, binary `E0C08570…`, charge = ledger **43 369 338**,
`[NativeCheck]` 0, **0 differing bytes**, and **0 sentinel dispatches**.**

## State you inherit (verify, do not trust)

| item | value |
|---|---|
| runner | **1 719 manifest rows**, `port_split_bl.py --check-rows` clean 1 719/1 719, binary **`E0C08570…`** (`logs_ap/exe_batch32.sha256`), 738 objects, 136.23 MB |
| gate | **PASS attempt 1**, `logs_ap/gate_b32_apdr.log` — handover 1 680, popup **`05E45FF1…`** (re-recorded; luma 89.89, bright>250 0.0185), content **`54CB46BD…`**, luma 89.89 / 38.20, save 1 348 992 / 29 344 B |
| counters | `[NativeCharge]` 43 369 338 = `[NativeLedger]` (90 329 765 native calls), `[NativeMem]` 1 337 785 574 bytes compared / **0 differing** / 0 non-RAM, `[NativePiece]` 77 327 968 calls, **0/0/0/0**, `[NativeSelftest]` PASS, `[NativeLedger] 0x800A1340 probe=31238 charged=31238 blocks=0` |
| `[NativeInline]` | 368 764 in-block calls, 4 715 708 chunk dispatches absorbed, 5 suspended-without-writing-lr, **218 stack words repaired** (AP-DR) |
| held rows | **none row-wise**; `HOLD.txt` still lists its 4 pcs; 0x800BF100 (9-cycle drain), 0x8046E55C / 0x804716B8 pruned |
| THE FIX | `recomp/host_runner.c`: `tls_repair_oracle_lr_store(ctx, caller_sp, saved_lr)` — after an in-block callee runs, every stack word in `[current sp, caller_sp+8)` still holding `0x8FFFFFFC` becomes the call site's continuation. Called from `tls_native_guest_call_yield` AND `tls_native_guest_call_impl` |
| new instruments | `TLS_NATIVE_FRAMECHG=1` → `[NativeFrameChg] <frame> <blocks> <charge>` every frame; `TLS_NATIVE_RETCHAIN=1` → `[NativeRetCh]` per-row same-chunk-return split; `[NativeLeak]` is a PERMANENT invariant (capped at 16 lines) |
| unproven (113) | still commented `UNPROVEN (AP-DO)`; a run that reaches their content is still needed |
| emitters NOT landed | `addic` CA (XER 0x20000000 vs 0 on 320 183 calls of fn_800ED42C) |
| latent | `fn_8046E890` and `net_listClearAll` still carry the inner-leader over-charge (bodies re-emitted with the edge, then reverted) |
| charge-model debt | **52 516 blocks** of uncredited same-chunk CHAINED returns across **75 accepted rows** (2 100 frames) — measured, deliberately NOT charged (AP-DR §11) |
| indirect (measured) | 4 201 355 indirect calls over 707 sites; 582 sites (82 %) took exactly ONE target |
| register check | the 169-row figure is from BEFORE AP-DR and must be re-measured: the repair moves 218 guest words per gate, so the disagreeing set may have moved |

## Do first — one control run, and believe it before anything else

```powershell
pwsh -NoProfile -File logs_ap\perf\cadence_run.ps1 -Tag base_next25 -Frames 900
```

Take `logs_ap/HOST.lock`, delete it after, one `tls_runner` at a time (`Get-Process` first). Frame 300 CPU
low teens ms, Gfx high teens (AP-DR read 12.79 / 18.21 on a quiet host). **A loaded host fakes EVERYTHING**:
this session's experiment gate needed attempt 2 because attempt 1 read popup `D48DE66F` / content `D5DE67C2`
/ luma 103.13. Gfx ~50 ms or handover 720 → stop.

## Next work, in order

1. **The register check, re-measured** (`TLS_NATIVE_REGS=1`, 3 520 frames). The old 169-row list predates
   AP-DR and the repair rewrites 218 guest words per gate, so re-derive it and triage by *register*:
   ps17/ps1 and the fpr families are the known float write path (`0x8004F87C` ps17 =
   `3FB26145E0000000` vs 0 was the last datum); **gpr/cr/xer hits are new table defects** — that is exactly
   how AP-DN found the wrapping-`rlwinm` mask.
2. **The 52 516-block same-chunk-return charge correction** (AP-DR §11): `return_dispatch_<base>` CHAINS at a
   same-chunk target only while the decrementer is not exhausted, so a native hand-over there spends a block
   the original never spent — the mirror of AP-CP's tail credit WITH the budget test AP-DE's attempt lacked.
   `[NativeRetCh]` already prints the split per row. Landing it moves the accepted charge, so it is a batch
   with its own gate and its own argued re-record (precedent: AP-DR and AP-BR).
3. **A batch from the latent inner-leader rows**: `fn_8046E890` and `net_listClearAll` (which also has an
   expressible second piece `0x807251DC` the accepted set does not carry).
4. **The `addic` CA table fix** — still unlanded, 320 183 calls of `fn_800ED42C`; needs its own gate.
5. **The 113 unproven rows** need a run that reaches their content (save menu, boss phase, item slot, the
   network SDK): lengthen the run (a 6 000-frame gate is one attempt) or script the input.
6. **The 582 one-target indirect sites** (AP-DB §6); then **Phase 1's link target**
   (`port_build.py --endian-scan`: 288 of 990 units).

## Re-emitting / reinstalling a batch

`python tools/port_emit_batch.py --write --fns "<pc>:<name>:<src>,…"` writes the bodies and **appends a row
for every piece the manifest does not have — including pieces the manifest has COMMENTED as UNPROVEN, which
then become ACTIVE rows.** After any `--write`, diff the manifest row count and delete the appended block.
`build/assemble_batch_manifest.py` assembles the full manifest from `build/manifest_full.tsv` + the fresh
`build/emit_*.c.rows` and applies the OFF set. **A re-emit does not rewrite a row the manifest already has** —
`reset_batch_rows.py` first if a row's shape changed. A pc with a hand-written hook in `recomp/replacements.c`
cannot also have a row (0x80091684, 0x8008D6C0, 0x800A0A68 — the emitter skips them and says so).
`python build/toggle_row.py <pc> on|off` installs/holds ONE row in both manifest copies with its note intact;
`build/toggle_held_rows.py on|off` does the AP-DP pair.

## Traps (all measured)

**A FABRICATED lr IS ALSO A STORE.** The probe's sentinel gets STORED into guest memory by every in-block
callee's `mflr r0; stw r0, N+4(r1)` — at `[caller_sp+4]`, the caller's linkage area — and a callee that
SUSPENDS leaves its frame live, so the dispatch that RESUMES it at a loop head loads the sentinel back as its
return address and the chassis dispatches `0x8FFFFFFC`. **AP-CQ's excluded window `[sp_entry, sp_entry+8)` is
not dead memory in that case**, and because it is excluded the store comparison cannot see the difference. The
repair is `tls_repair_oracle_lr_store`; the `[NativeInline] … stack word(s) repaired` count is its evidence,
and `[NativeLeak]` is the invariant that must stay at zero. **THE TRACE PATH MUST BE RELATIVE** —
`TLS_BLOCK_TRACE`'s `sscanf("%d,%499s")` truncates at the first space and the workspace path has three, so the
run then silently writes nothing. **THE PER-FRAME CHARGE TOTAL FINDS THE FIRST DIFFERING FRAME**
(`TLS_NATIVE_FRAMECHG=1`), and the block trace of that frame then names the dispatch — that pair is what
turned "the picture moves" into "line #38 832 dispatches the sentinel". **A COUNTED-LOOP HELPER CHARGES ONCE
AT ITS HEAD**; an inner leader's cost rides the EDGE that enters the span from outside
(`docs/apdp_tools/scan_loop_edge_dc.py`: 10 addresses, 6 rows). **A HAND-OVER AT A PRE-CALL TEST IS NOT A
DIFFERENT DISPATCH FROM ONE AT A LOOP HEAD** — the brief that said so was wrong: with an exhausted decrementer
the chunk's own text is `ctx->pc = <callee>; return;`, so `0x800A09D0` is dispatched in BOTH worlds (2 264
accepted vs 2 288 with the row: a cascade, and the in-block path is taken only 99 times in a whole gate).
**THE JOURNAL IS BLIND TO A PATH THAT STORES THE SAME ADDRESSES** and to a window excluded by
`tls_native_compare_byte`. **THE PROBE'S SENTINEL MUST NEVER REACH THE GUEST** — check both halves: `ctx->lr`
(AP-DP) and guest MEMORY (AP-DR). **A ONE-ROW GATE IS THE CHEAPEST BISECT AND IT IS DECISIVE.** **A 2 100-frame
check is not the gate** (the popup is 3 500). **A GATE IS ONLY A GATE ON A QUIET HOST.** **A DETERMINISTIC POPUP
MOVE IS NOT HOST NOISE.** **A WRAPPING `rlwinm` (MB > ME) IS NOT AN EMPTY MASK.** **THE GX FIFO IS THE GUEST'S
OUTPUT AND ONLY `gx_pipeline_feed_byte/feed_bytes` SEE ALL OF IT.** A yielding row is exactly one dispatch;
`_yield` keeps the callee's lr on a suspension; a region with a back edge pays the chunk's own cycle costs;
`stwux/stwu/lwzu` update rA; a record form sets CR0; `ret:<off>` is entry-relative; `-is` immediates are
high-half; byte access via `mem_read8/mem_write8`. Sandbox: `Move-Item` to `build/` where `Remove-Item` fails.
Carried: `--blocks 0` = UNLIMITED **and unusable** (the boot frame never ends — AP-BV); the handover must be
1 680; if `git status` shows files you did not edit, stop.

## Definition of done for the session

One of: the register-disagreeing rows triaged to their table defects, the 52 516-block same-chunk-return
correction landed with its own gate and argued re-record, the `addic` CA fix landed, the 113 unproven rows
exercised, the latent inner-leader batch landed, the 582 one-target indirect sites, or Phase 1's link target —
plus, for any batch: gate PASS with `--check-rows` clean under
`TLS_NATIVE_CHARGE=1;TLS_NATIVE_CHECK=1;TLS_NATIVE_SELFTEST=1;TLS_NATIVE_LEDGER=1`, zero `[NativeCheck]` of
every kind, **zero `[NativeLeak]`**, `[NativeMem] … 0 differing byte(s)` and 0 non-RAM calls, charge = ledger,
the references as currently recorded in `tools/invariant.ps1` (handover 1 680, popup `05E45FF1…`, content
`54CB46BD…`, save 1 348 992 / 29 344 B) — **any change to a reference must be argued and recorded in the
section, never silently re-recorded** — a binary hash in `logs_ap/exe_batch<N>.sha256`, reconcile clean,
`port_row_evidence.py <gate log>` reporting no undispatched rows, and a control run first. If a batch is
withdrawn, prove it with the binary hash; if a mechanism is built but the gate never reaches it, say so with
the counter that proves it.
