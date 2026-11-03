# BLOCKED — atn_Curve_evalHermite (0x80471FD0, 92 B, game_boss_cocoon_spin.c:2102)

Status: **BLOCKED gqr-type** (rule 5), reported by Track A pilot agent 3, 2026-11-03.

No `port/decompiled/fn_80471FD0.c` exists on purpose: a body here would be a guess, and the pilot's
rule 5 is explicit — if the function depends on a non-float GQR type, report `BLOCKED gqr-type`
rather than guessing.

## The assembly, complete

```
fres f11, f2                        f2 is READ before it is written -> a float ARGUMENT
psq_l f4, 0x0(r5), 0, 0             GQR0 type float - fine
psq_l f5, 0x8(r5), 0, 0
fmul f12, f1, f11                   f1 is READ before it is written -> the other float ARGUMENT
psq_l f6, 0x10(r5), 0, 0
psq_l f7, 0x18(r5), 0, 0
fmul f11, f12, f12
ps_merge10 f8, f4, f12
ps_merge10 f10, f4, f2
ps_merge00 f9, f11, f11
ps_mul f9, f9, f8
psq_l f0, 0x0(r3), 0, 6             <-- GQR6, and W=0 (both lanes)
psq_l f3, 0x0(r4), 0, 6             <-- GQR6
ps_madds1 f11, f4, f9, f8
ps_muls1 f12, f6, f9
ps_madds0 f11, f5, f9, f11
ps_madds0 f12, f7, f9, f12
ps_mul f11, f0, f11
ps_mul f12, f3, f12
ps_add f11, f12, f11
ps_mul f11, f11, f10
ps_sum0 f1, f11, f11, f11
blr                                 result in f1 -> f32 return
```

## Why it cannot be expressed as a fixed memory pattern

`psq_l f0, 0x0(r3), 0, 6` and `psq_l f3, 0x0(r4), 0, 6` load through **GQR6**. A GQR's *type and
scale are runtime state* (`cpu->gqr[6]`), and this game writes GQR6 from a register in at least ten
places, so the element size, the integer-vs-float conversion and the scale factor of those two loads
are all decided at run time by whoever wrote GQR6 last:

```
game_boss_cocoon_rush.c:124,206,250   mtspr GQR6, r0
game_drv_gx_texture_env.c:506,549     mtspr GQR6, r3   (saved/restored around 0x497..0x506)
game_event_cutscene_actor.c:1248..    mtspr GQR2..GQR5 (the same quantisation setup path)
game_reticle.c:649,819                mtspr GQR6, r4
game_sprite.c:651,726                 mtspr GQR6, r15 / r0
```

There are 65 `psq_l/psq_st …, 6` sites across `src/`, so this is a systematic class, not one odd
function. A body *could* decode `cpu->gqr[6]` at run time and reimplement types 4..7 with their
scale, but that is another copy of `cpu.c`'s `psq_load_value`/`gqr_scale`/`psq_type_size` — the same
"do not duplicate the emulator core in a body" problem that made 0x800B4390 a PARTIAL.

## What it does, for whoever unblocks it

A cubic Hermite evaluation, given `f1` = parameter t, `f2` = 1/segment-length (used as `fres f2`, i.e.
the reciprocal estimate of f2 rather than a division), four 8-byte control values at r5 (two
`ps_merge10`s turn f4 into the tangent pair), and two GQR6-quantised parameter blocks at r3/r4 that are
lane-wise multiplied into the two polynomial halves and summed by `ps_sum0` into f1. Once it is
expressible it will need: the exported paired-single model (merge/mul/madds1/muls1/add/sum0), the
exported `ppc_fres`, and a GQR-aware load helper — i.e. exactly the shared layer Track B is planning.

## Note on arguments (not the blocker)

Mixed int/float arguments are now supported by the vehicle (k-th int -> gpr[3+k], m-th float ->
fpr[1+m]), so the shape would be `f32 (CPUState*, u32 r3, u32 r4, u32 r5, f32 f1, f32 f2)`. The float
arguments are therefore **not** a reason to block this function any more; only the GQR6 dependency is.
