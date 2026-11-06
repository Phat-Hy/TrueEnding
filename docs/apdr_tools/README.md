# docs/apdr_tools — the instruments that settled AP-DR, and how to re-run them

AP-DR (handover §5c.46) found that the held row `0x800A1340` was NOT the popup mover: a probe defect was.
An in-block callee STORES the oracle sentinel into the caller's 8-byte linkage area, and a dispatch that
RESUMES a suspended callee loads it back as its return address. These are the four steps that found it, in
the order that made it cheap. All four are instruments in `recomp/host_runner.c`; nothing here needs a
patch or a rebuild between steps.

## 1. The per-frame accounting dump — `TLS_NATIVE_FRAMECHG=1`

```
[NativeFrameChg] <frame> <frame blocks> <cumulative [NativeCharge]>
```

One line per frame, printed before the 30-frame `[Runner] Frame …` report. **Two runs of two states differ
at the FIRST frame whose pair is not identical** — that is the whole point, because the gate's own line is
every 30th frame and a 132-block divergence hides inside it.

```
pwsh -NoProfile -File tools/native_check.ps1 -Tag dr1 -Frames 2100 -ExtraEnv "TLS_NATIVE_FRAMECHG=1"
# …toggle the row, rebuild, same command with another tag, then diff the two [NativeFrameChg] streams.
```

Measured for AP-DR: identical through frame 1947 (charge at 1687 equal to the digit, 10 622 017), first
difference at **frame 1948**.

## 2. The block trace of that frame — `TLS_BLOCK_TRACE=<frame>,<relative path>`

One `pc lr=<lr>` line per chassis dispatch of that frame. Two runs then differ at the FIRST line whose
guest took a different path.

**THE PATH MUST BE RELATIVE AND SPACE-FREE.** `sscanf(e, "%d,%499s", &f, p)` truncates at the first space,
and the workspace path (`…\Project The Maybe(Not) Last Story\…`) has three, so `fopen` fails and the run
says NOTHING — not even the `[BlkTrace]` line. Run it from the workspace root with `logs_ap\bt_a.txt`.

Measured for AP-DR: accepted 41 217 dispatches, with the row 40 809, first difference line **#38 832**
(`800A13D8` against `8FFFFFFC`).

## 3. `[NativeLeak]` — the permanent invariant, no switch

Already printed by every run (capped at 16 lines). Two forms:

* `the dispatch of <pc> LEFT the ORACLE SENTINEL in lr (it was <lr>)` — names the dispatch that returned
  the sentinel into lr;
* `the chassis is dispatching the ORACLE SENTINEL 8FFFFFFC: … last lr_slot pc=… ea=… val=… pending=…`
  followed by `[sp+0xNNN] (=<ea>) holds the sentinel` for every stack word that still holds it.

**It must be ZERO in an accepted state.** The `pending=` field separates the probe's own `ret:<off>` slot
(restored by the probe) from a callee's frame slot (the leak).

## 4. The same-chunk return split — `TLS_NATIVE_RETCHAIN=1`

```
[NativeRetCh] <rows> row(s) returned into their OWN chunk: <chained> with the decrementer NOT exhausted
              (the original CHAINED - each costs this row one block the original never spent) and
              <exhausted> with it exhausted (the original dispatched the target too - no credit)
[NativeRetCh]   0x<row> same-chunk return(s): chained=<n> exhausted=<m>
```

This is the charge-model debt AP-DR §11 measured and deliberately did NOT charge: 52 516 chained against
1 177 365 exhausted on the accepted set (2 100 frames), 75 rows. It also rules a row OUT as the cause of a
timeline move: `0x800A1340` contributes 530 of 31 238.

## The two fixes that came out of it

* `tls_repair_oracle_lr_store(ctx, caller_sp, saved_lr)` — the MEMORY half of "the sentinel must never
  reach the guest". Counted by `[NativeInline] … stack word(s) repaired …` (218 per gate with the row).
* `tools/invariant.ps1`'s `$EXPECTED_SHA` — re-recorded `A81F3E35…` → `05E45FF1…` with the argument written
  above it, because the OLD hash was recorded over the one leak the accepted state admitted at frame 1688.
