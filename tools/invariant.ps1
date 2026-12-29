# Chapter-1 progression invariant (handover 5c.35).
#
# Replaces the old "3-A present-1448" guard (mean=(102,188,205) p50=203), which is
# SUPERSEDED: that baseline was the game sitting frozen on the title screen at frame
# 1448, i.e. it encoded the script-filter bug. Once the guest's script evaluator was
# allowed to run (5c.34) the game progresses Boot -> Strp -> Titl -> Game, and frame
# 1448 is the save-data dialog instead of the title.
#
# This guard is stronger than a percentile snapshot because the new flow is
# DETERMINISTIC: two identical runs produced a pixel-identical screenshot hash.
#
# It checks two things:
#   1. the sequence progression reaches 'Game' (the structural claim), and
#   2. frame 3500 is pixel-identical to the recorded reference (the visual claim).
#
# Usage:  pwsh tools/invariant.ps1 [-Log logs_ap\invariant.log]
#
# HOST RULE (2026-11-20). This script PINS ITSELF (0xFFF) before the first attempt and the runner inherits
# the mask, so a run here is valid with other applications open - CPU load is what the pin covers, and the
# gate must not be scheduled around an idle machine. Two things it cannot pin away: a TIMING claim (not this
# script's job - use the in-run interleaved A/B and an idle host) and a GPU-SATURATING game, which moves the
# boot enough to black the popup frame while the content frame still matches. The GPU state is therefore
# printed into the log at the start, and it is what a popup mismatch must be read against.
# Exit code 0 = pass, 1 = fail.
#
# -Log exists because this sandbox sometimes denies writes INSIDE logs/ while allowing
# them everywhere else in the workspace (the directory's inherited grant is
# inherit-only, so the confined token cannot add files to it - measured, handover
# 5c.46 AP-N). logs_ap/ is the scratch directory the project already uses for exactly
# this; the default stays logs/invariant.log.
param(
    [string]$Log = '',
    # 2026-11-15 (§5v): AN ARM THE GATE SETS ITSELF. A renderer experiment must be measured by the
    # gate, on the gate's own script, its own frames and its own save-deletion - because a hand-rolled
    # run's content at "guest frame N" is a different scene (§5v addendum: 46 938 vtx against the
    # gate's 261 681 on the same env and script). `-ArmEnv 'TLS_GX_NO_RASTER=1'` is applied AFTER the
    # scrub loop below, exactly like TLS_AURORA=1, so an inherited value can never be confused with
    # the arm; `-Arm` is a label that goes into the console block, the per-attempt logs and the TSV.
    # The instrument-defining variables are REFUSED here: an arm may vary renderer knobs, never what
    # the gate measures (a gate that measures a different renderer is not a gate).
    [string]$Arm = '',
    [string[]]$ArmEnv = @(),
    # An ARM is an experiment, not a verdict: one attempt is enough to read two hashes, and three
    # attempts of a deliberately-moved picture cost 15 minutes to say the same thing three times.
    # The DEFAULT stays 3 - a reference check still retries.
    [int]$MaxAttempts = 3,
    # PIN THE RUNNER'S CORE SET (2026-11-17, dossier 5z 27ad). The gate had the same exposure as
    # every other launcher on this 6P+4E hybrid host: the single emulated guest can be scheduled on an
    # E-core, the wall-clock boot then lands on a different guest frame, and the two reference frames
    # are read at fixed GUEST numbers - so an unpinned gate can FAIL for a reason that has nothing to
    # do with the picture. Measured on tools/shot_arm.ps1 (same policy): 4 of 4 pinned runs reached
    # handover 1 680 and the content reference `CA211041`/38.17, against seven different handovers in
    # twelve unpinned runs. `-NoAffinity` restores the old behaviour for an A/B of the pin itself.
    [string]$Affinity = 'FFF',
    [switch]$NoAffinity
)

$ErrorActionPreference = 'Stop'
$root = Split-Path -Parent (Split-Path -Parent $MyInvocation.MyCommand.Path)
Set-Location $root

# HISTORICAL NOTE (5c.46 D -> E). Frame 3500 is back to its original value, and the tutorial
# page at frame 4000 is still fixed - so the visible improvement costs the reference frame
# nothing. What happened: 5c.46 D's first rule (a plate check inside the ink classification,
# plus a size gate on the glow path) fixed frame 4000 but moved this hash to 98F0FD10...;
# 5c.46 E restructured it so the CLASSIFICATION is unchanged and only the MATTE is gated by
# plate fraction - which restores this frame exactly, because the parchment then takes the
# same path it always did (is_ink_art, so neither matte nor glow) and renders untouched.
#
# RE-RECORDED IN 5c.46 AP-O (intended change). The TEV pixel shader was widened from 2D-only
# to every two-map batch, so the Chapter-1 water/glow geometry now goes through the guest's
# real TEV combiners instead of the legacy `tex * vertex-colour` expression. The old value was
# EAB33141824F9CF919F0A083E538C7F8BE121783A24C6E97C654253B71E1412F.
#
# Why this frame and not the old one: at frame 3500 the wall batches have two-stage chains
# (ras, then tex*ras) and render IDENTICALLY under both paths, while the water/glow batches
# have eight stages, of which the legacy path could evaluate only the first two. The dropped
# stages blend in a second texture weighted by prev.a, multiply by a dark 512x512 map at scale
# 2, and ADD a 256x1 gradient ramp times an EFB copy - which is why the legacy water was a
# blown-out pale sheet (region mean (62.9,62.4,53.9)) and the widened one is a dark reflective
# surface (24.4,25.0,24.5). Dolphin's own render of this scene
# (docs/evidence/dolphin_ref_run3_f5000_gameplay.png) is dark water, not a white sheet.
# Evidence: docs/evidence/cmp_f3500_widen_5c46apo.png (legacy | widened | 4x difference),
# cmp_f3500_smear_5c46apo.png (the clamp-vs-wrap sampler defect that had been keeping 3D
# batches off the TEV path) and host_f3500_tev3d_5c46apo.png.
#
# It reproduces exactly: two independent runs of the widened build both give D3329E35..., and
# the tutorial-page gate is untouched by it (page mean luma 150.33, crest 11.2 % dark).
#
# RE-RECORDED IN 5c.46 AP-Z (intended change, user-approved). The hero is visible now:
# stream-order staging EFB copies (the default, see recomp/gx_pipeline.c) plus the GXDrawDone
# flush make the character's 256x256 base texture bake real CMPR art instead of the
# all-transparent pattern - docs/evidence/host_5500_hero_visible_apZ.png shows the character
# rendered in the cave where it used to be absent entirely.
#
# The cost, stated plainly: that change MOVES THE SEQUENCE, so frame 3500 is no longer the
# cave but the "NEW TUTORIAL" menu (docs/evidence/host_3500_tutorial_menu_apZ.png), and the
# recorded hash moved from D3329E35... to C5447108.... This is a change in WHAT THE GATE
# MEASURES, so it was re-recorded deliberately rather than silently: the old reference and
# its reasoning are kept above, and the new frame is a stable, fully-drawn scene.
# TLS_EFB_ORDER=none restores the old inline copy behaviour if the old reference is needed.
#
# RE-RECORDED IN 5c.46 AP-AR (intended change, user-approved): the AP-AQ renderer fixes are now
# the BUILD DEFAULTS. Two host defects were fixed in AP-AQ and left default-off so the references
# recorded then stayed valid; AP-AR promotes both, because they are plain GX semantics - the
# guest's BP 0x20/0x21 scissor must clip, and CMODE0 bit 0 must decide whether the blend factors
# are applied at all:
#   * recomp/gfx_d3d11.c now applies the guest's scissor (a second rasterizer state, rs_scissor,
#     with ScissorEnable = TRUE; D3D11 ignores RSSetScissorRects without it, which is why the
#     AP-AP addendum's "the scissor changes nothing" measured an inert switch);
#   * it no longer promotes guest-disabled blends (dst_factor == 1/5/7) to adds.
# Both references moved, exactly as AP-AQ item 14 predicted, and each was re-measured on TWO
# independent runs of this exact instrument before being recorded (2026-10-30):
#   guest 2800 (content): 6465ACEF... luma 33.50 ->
#                         8938E36934002EC6B4840B3B9823538521C78D055F23E7C3C8CBAABCA7305DD7
#                         (mean RGB (60.07, 45.10, 49.14), luma 50.04, >250 0.00 %, <20 16.94 %);
#   guest 3500 (popup)  : C5535C7D... luma 253.63 ->
#                         F97A586365100E36814A51C63CA0F701FECBCD1D7650CF4A5CB7E3B6CA806293
#                         (mean RGB (45.57, 49.29, 49.20), luma 48.17, >250 2.02 %, <20 31.58 %).
# Both frames are now the cave; the 3500 frame carries the "NEW TUTORIAL" band and its (B) prompt
# on top of it (docs/evidence/ar_gate_promoted_pair.png), i.e. what the popup assertion was
# written to see. That makes "the popup frame must be BRIGHT (luma > 200)" false by construction,
# so it is REPLACED by a non-saturation bound and a bright-pixel window: the popup frame must not
# be a white-out (luma < 150, < 10 % of pixels above luma 250) yet must still carry the band's
# white text (at least 0.5 % above 250; measured 2.02 %). The content frame's measured 0.00 %
# bright fraction is the other half of the same swap guard.
# The superseded behaviour is one environment away and was measured after the promotion:
# TLS_NO_SCISSOR=1 TLS_FORCE_BLEND=1 returns 6465ACEF... and C5535C7D... exactly, so the old
# references are reproducible rather than lost.
#
# RE-RECORDED IN 5c.46 AP-AT (intended change, measured twice on an idle host): the CMPR "glow"
# compensation in the texture upload path was rewriting the cave's 256x256 rock atlas
# (0x91EBC460) into a red-dominant one - out_r is forced to 217..255 while G/B ramp from the
# baseline, so its grey decode (88.54,85.39,76.40) was being uploaded as (169.76,80.21,75.02),
# 75.16 % red-dominant texels. That upload was the whole "red rock" (layer 18.60 % red-dominant
# vs aurora 0.00 % on the same capture). The rewrite is now restricted to the sprite size class
# it was built for (<= 64x64; TLS_GLOW_ALL=1 restores the old behaviour and reproduces the
# superseded 8938E369... / F97A5863... references). Content frame: 8938E369... -> 5BB1538F...
# (mean RGB 42.35,46.45,49.53, luma 45.58, >250 0.00 %, red-dominant 18.60 % -> 0.00 %).
# Popup frame: F97A5863... -> 77BF4AB2... (mean RGB 45.60,49.43,49.11, luma 48.25, >250 2.02 %,
# red-dominant 0.07 %). Handover 1680 and the save (1 348 992 / 29 344 B) are UNCHANGED.
#
# RE-RECORDED AGAIN IN 5c.46 AP-AU (intended change, measured twice): the per-stage TEV texcoord
# is now the DEFAULT (it used to be "coordinate 0 for every stage", with TLS_TEV_TEXCOORD=1 as a
# diagnostic). Two independent reasons: (a) hardware - Dolphin's own PixelShaderGen comments the
# quirk "when the tex coord is not less than the number of tex gens ... then tex coord 0 is used",
# and a stage that names a coordinate the batch feeds must sample it; (b) measurement - at the
# content frame the layer-vs-aurora difference halves: mean |d| 11.20 -> 4.83, changed pixels
# 48.13 % -> 37.26 %, luma 45.58 -> 35.63 against aurora's 37.00 (docs/evidence/at_texcoord_g2800.png).
# Content frame: 5BB1538F... -> B4646917... (mean RGB 36.63,35.80,32.17, luma 35.63, >250 0.00 %,
# red-dominant 0.00 %). Popup frame: 77BF4AB2... -> 22B1CE31... (mean RGB 42.82,46.71,46.37, luma
# 45.51, >250 1.98 %, still inside the 0.5..10 % band window). Menu frames 400/900/1200/1600:
# 37.93 / 90.43 / 20.76 / 0.38 - guest 900 (the vignette) keeps its level EXACTLY (luma 90.43,
# 8.28 % above 250 both ways, though its hash moves 949D51EB... -> F7D0A0D9...), and the other
# three are fades that get slightly darker. Handover 1680 and the save (1 348 992 / 29 344 B)
# are UNCHANGED. The escape hatch is TLS_NO_TEV_TEXCOORD=1 (value-tested): it reproduces the
# superseded 5BB1538F... / 77BF4AB2... exactly.
#
# RE-RECORDED IN 5c.46 AP-BR - **P4 LANDED: THIS GATE NOW MEASURES AURORA, NOT THE LAYER.** The script
# sets TLS_AURORA=1 and TLS_AURORA_PUBLISH=1 ITSELF (right after the scrub loop, so an inherited value
# cannot silently put the layer back in front of the camera). aurora feeds the frame's bytes at the top
# of d3d11_present(), reads its own 640x448 EFB back and blits it into the 1280x720 back buffer BEFORE
# the screenshot, so the two hashes below are aurora's picture. TLS_LAYER=1 beats TLS_AURORA and
# reproduces the LAYER references exactly (B4646917... / 22B1CE31..., measured) - which is what makes
# "the promotion is the only difference" a measurement rather than a claim.
#
# The WINDOWS did not move, only the hashes - AP-BP measured that before any code was written:
#   guest 2800 (content): B4646917... luma 36.51 / 0.00 % -> 54CB46BD... luma 38.20 / 0.00 %
#   guest 3500 (popup)  : 22B1CE31... luma 46.18 / 2.03 % -> A81F3E35... luma 89.89 / 1.85 %
# Both sit inside 15..120 / < 10 % and < 150 / 0.5..10 % with margin (the popup frame is 28 luma
# brighter under aurora - the composite-half difference AP-BJ measured, arriving as a gate number).
#
# AP-CB RE-RECORD (2026-11-14): the present is now a GPU-to-GPU shared texture, not a CPU readback and
# resample (`docs/STAGE2_PLAN.md`), so both hashes were deliberately re-recorded. The re-record was
# authorised in advance (AP-BT §4/§5h) and the discipline is AP-BR's:
#   OLD (CPU blit)   content 54CB46BD… luma 38.20 | popup A81F3E35… luma 89.89
#   NEW (GPU quad)   content CA211041… luma 38.17 | popup A8E78736… luma 89.86
# The WINDOWS did not move (38.17 still inside 15..120, 89.86 still inside < 150, bright>250 0.00 % /
# 1.85 % unchanged, save sizes unchanged, handover still 1680) and the picture moves by AT MOST ONE LSB:
# measured on the title frame and on three consecutive field frames, back to back against the CPU blit:
#   title      mean |d| 0.0002  max 1  (199 of 921 600 pixels differ, none by more than 1)
#   field 2863/2864/2865  mean |d| 0.029/0.033/0.032  max 1  (each frame matches ITS OWN counterpart)
# An earlier apparent mean |d| of 73 was this project's recurring file-naming trap, not a picture
# difference: the present counter at a given guest frame moves by one between runs, so a shot must be
# identified by CONTENT, never by the number in its file name.
# The three hashes are stable across three consecutive attempts in one run (logs_ap/gate_rerec_a.log),
# which is what makes them a reference rather than an observation.
#
# THE BLOCKER AP-BQ RECORDED DID NOT REPRODUCE, and it is now instrumented instead of explained away.
# A 3 520-frame promotion run died at probe copy #1 689 in that session with nothing in the log. On
# this binary FOUR complete 3 520-frame promotion runs agree on both hashes
# (logs_ap/br_a.log, br_b.log, bq_record_c.log, bq_record_d.log), every one at handover 1680, and the
# DLL's own counters show the readback's FAILURE PATH WAS NEVER TAKEN: fail=0 over 3 086 calls, ~2.1
# pumped frames per publish (2.06 rising to 2.82 across the run, identically in both instrumented
# runs - deterministic, not load). Memory steps ONCE at ignition, not per publish: private bytes go
# 2 068 MB -> 6 336 MB over the first ~490 publishes (aurora's first textures and pipelines) and then
# grow ~40-60 KB per publish. So the old cause is unproven; if it returns, host_runner.c's
# SetUnhandledExceptionFilter now prints the fatal exception code, the faulting module and the
# publish/readback counters at the moment of death, instead of leaving a log that simply stops.
# RE-RECORDED 2026-11-15 (§5w 10) - INTENDED, and the first re-record since Stage 2.
#
# The guest's EFB copies now read AURORA's frame instead of the layer's (`TLS_EFB_COPY_AURORA`, default
# on; `=0` restores the old source on one binary). That is the whole of the change, and it moves exactly
# one of this gate's two frames:
#
#   content f2800 : CA211041... 38.17  ->  UNCHANGED (bit-identical, measured in three arms)
#   popup   f3500 : A8E78736... 89.86  ->  2040A5EAB20AA693C402EDC5B4E585794EBFDC3F056957DA85D7A5568A034D69  88.80
#
# WHY IT IS RIGHT, not merely measured: an inline EFB copy means "read the last completed frame", and
# with aurora publishing, the last completed frame IS aurora's - the layer's copy was reading its own
# raster, which only existed because the layer was still drawing at all. The change makes the guest's
# composite independent of the layer's vertex path (dossier §5w 8) and is worth **4.6-6.8 ms** of the
# field frame (§5w 9, two valid reps). The save, the handover (1 680) and the sequence are unchanged.
#
# The superseded reference is kept here so the old behaviour can be reproduced exactly:
#   TLS_EFB_COPY_AURORA=0  ->  A8E78736... (this hash, before this re-record)
# RE-RECORDED 2026-11-16 with the owner's consent, for LAND A (dossier §5z 19): the pipelined publish
# is now the DEFAULT and the picture is exactly ONE GUEST FRAME OLD by construction. Both references
# moved together and deterministically (3/3 attempts, handover 1680, save 1348992/29344):
#   popup   f3500 : 2040A5EA... 88.80  ->  B6342AECF919AE0AB3BEEBAE794603856F5A827A40050179EAD72CA9E6B4A28A  29.79
#   content f2800 : CA211041... 38.17  ->  E7745C6E8CF3E1D9EDC9E11C56F048E67B220697C1195D22C7634EF07FCA597C 100.50
# `TLS_AURORA_SHARED_PIPE=0` on the same binary restores the single-texture path and reproduces the
# superseded pair, which is the escape hatch and the proof that only the latency changed.
$EXPECTED_SHA = 'B6342AECF919AE0AB3BEEBAE794603856F5A827A40050179EAD72CA9E6B4A28A'
$SHOT_FRAME   = '3500'
$INPUT        = '600-612:A,900-912:A,1200-1212:A,1440-1452:UP,1500-1512:A,1600-1612:A,1700-1712:A,1800-1812:A'

# ---------------------------------------------------------------------------------------------
# 5c.46 AP-AO: A SECOND, CONTENT-BEARING FRAME - because frame 3500 is a white screen.
#
# Measured in AP-AO: frame 3500 is a flat white field with the "NEW TUTORIAL" popup on it
# (mean RGB 253.59/253.56/253.48, 99.3 % of pixels above luma 250, and byte-identical to
# docs/evidence/host_3500_tutorial_menu_apZ.png), so the frame-3500 hash asserts the popup and
# the save - NOT the picture. A completely broken 3D layer, or the AP-AI white-out itself, would
# still PASS. The frame is deterministic (4/4 identical hashes) precisely because the popup sits
# on a stable UI plateau, which is also why it cannot see geometry.
#
# So the gate now also shoots guest frame 2800, which is a fully-drawn Gurgan Cave frame in the
# same run (luma 33.1, 46.3 % of pixels below luma 20, texture detail - see
# docs/evidence/ao_gate_f2800_content.png), and asserts THREE things about it:
#   1. its hash equals $EXPECTED_SHA_CONTENT (a pixel regression on real geometry);
#   2. its mean luma is inside [$CONTENT_LUMA_MIN, $CONTENT_LUMA_MAX], so a white-out, a black
#      screen or a lost render fails instead of passing;
#   3. fewer than $CONTENT_BRIGHT_MAX of its pixels are above luma 250 (the AP-AI saturation
#      signature).
# A fourth check keeps the two files from being swapped. It used to be "the popup frame is BRIGHT
# (luma > 200) and the content frame DARK (luma < 120)", which was true while frame 3500 sat on the
# white plateau. Since 5c.46 AP-AR both frames are cave frames (luma 48.17 / 50.04), so the guard
# is now built from the one thing that still distinguishes them: the popup band's white text.
# The popup frame must be non-saturated (luma < $POPUP_LUMA_MAX) but must carry bright pixels
# (>= $POPUP_BRIGHT_MIN, measured 2.02 %), and the content frame must have almost none
# (< $CONTENT_BRIGHT_MAX, measured 0.00 %). Swapping the two files fails both halves loudly.
#
# The two shot files are named by the PRESENT counter (gfx_d3d11.c writes
# d3d11_screenshot_<present>.ppm), and the present counter runs 64 ahead of the guest frame at
# this point of the timeline, so the names are not known a priori. They are taken from the run's
# own log: the last two `[D3D11] Dumped screenshot to ...` lines, in request order.
#
# BOTH REFERENCES MOVED WHEN THE SECOND SHOT WAS ADDED, and that is itself a measurement. With
# `TLS_SHOT_FRAMES=3500` alone the popup frame hashes C5447108...; with `TLS_SHOT_FRAMES=2800,3500`
# it hashes C5535C7D... in 2/2 runs (measured twice, AP-AO). So one extra screenshot at 2800
# changes what has been rendered by frame 3500: the field's scene clock is not a pure function of
# the guest frame number - the same effect that made AP-AN's three attempts disagree under host
# load. A gate reference is therefore only valid for a fixed INSTRUMENT as well as a fixed build.
# The values below are recorded for THIS shot list and were each measured twice on an idle host;
# a 3500-only run still produces C5447108... (kept here so the older reference is not lost).
# 5c.46 AP-BR: re-recorded on the PROMOTED (aurora) renderer - see the AP-BR block above for the old
# layer pair, the four runs that agree on this pair, and the escape hatch that reproduces the old one.
$CONTENT_FRAME          = '2800'
# RE-RECORDED 2026-11-16 with the popup reference, same land (TLS_AURORA_SHARED_PIPE=0 reproduces the old value).
$EXPECTED_SHA_CONTENT   = 'E7745C6E8CF3E1D9EDC9E11C56F048E67B220697C1195D22C7634EF07FCA597C'
$CONTENT_LUMA_MIN       = 15.0
$CONTENT_LUMA_MAX       = 120.0
$CONTENT_BRIGHT_MAX     = 0.10
# 5c.46 AP-AR: was $POPUP_LUMA_MIN = 200.0, i.e. "the popup frame is the white plateau". That frame
# is gone (the plateau was the renderer defect), so the assertion is inverted into what it was
# really guarding: the popup frame must NOT be a white-out, and must still show the band's text.
$POPUP_LUMA_MAX         = 150.0   # measured 86.45 (full image) / 89.89 (this script's sampling)
# RE-RECORDED 2026-11-16 with LAND A (dossier §5z 19). With the pipelined present the popup capture is
# one guest frame EARLIER, before the band's white text is drawn, so its bright fraction is 0.00 % and
# the old 0.5 % floor fails a correct run. The exact-hash reference above is what pins the scene now;
# this bound only has to exclude a saturated white-out, which the luma ceiling already does. The
# swap detector below gained an explicit "the two captures differ" clause to keep its old job.
$POPUP_BRIGHT_MIN       = 0.0     # measured 0.00 % at the re-recorded popup (was 1.85 % pre-Land A)
$POPUP_BRIGHT_MAX       = 0.10    # a wash would be ~100 %; the plateau was 99.30 %

# =============================== A REFERENCE PAIR IS KEYED BY THE BLOCK BUDGET ===============
# 2026-11-16, dossier 5z 22. Phase 4 recorded that the two reference frames are CAP-SPECIFIC; this
# session measured what that means, and it is worse than "more geometry":
#
#   * the price is 35.36 -> 55.72 ms on the field window (28.3 -> 17.9 fps) between the shipped
#     321 000-block cap and the guest's own demand (~5.10^5), because the extra blocks are the
#     guest's REAL per-frame work (guest CPU 26.6 -> 43.3 ms) plus the geometry it then draws
#     (aurora draws/frame on the field rows 8 863 -> 20 543), not the idle spin (~2 ns/block);
#   * and under the cap, WHETHER A PRESENTED FRAME IS COMPLETE IS A LOTTERY on where the cap lands.
#     Measured in ONE run, one variable (budget 321 000 through fed frame 3500, 521 000 from 3501 -
#     identical history, identical camera): fed frame 3499 is 31.36 % exactly (0,0,0) - a half-drawn
#     cave - fed 3500 is 0.00 % black but reads luma 88.80 where the SAME frame completed reads
#     108.28, and the popup text is legible only in the complete one.
#
# So a verdict that does not name its budget does not name its picture, and the honest instrument is
# a SECOND recorded pair rather than a re-record: the cut picture stays the fast development
# reference and the complete picture becomes checkable on demand. The owner chose that on 2026-11-16
# (option A): keep 321 000 as the default, record both, and put the next work into the guest CPU -
# which is the largest term in BOTH regimes (26.6 cut / 43.3 complete ms against Gfx 7.0 / 12.0).
#
# The gate therefore reads the budget out of the run's OWN rows and picks the pair. An unrecorded
# budget FAILS instead of falling back - "a picture change is a defect unless it was re-recorded
# deliberately" now has a mechanism, because the budget is one of the things that moves the picture.
#   to measure the complete arm:  pwsh tools/invariant.ps1 -ArmEnv 'TLS_BLOCKS_FROM=1890:500000'
$REFERENCE_PAIRS = @{
    '321000' = @{
        Popup   = 'B6342AECF919AE0AB3BEEBAE794603856F5A827A40050179EAD72CA9E6B4A28A'
        Content = 'E7745C6E8CF3E1D9EDC9E11C56F048E67B220697C1195D22C7634EF07FCA597C'
        Note    = 'the SHIPPED (cut) frame - 321 000 blocks, the guest stopped mid-work'
    }
    '521000' = @{
        Popup   = '507EE1344D185DCAC15F37349598EAA3C4CF3C7441909C84F11D75AACEDE5F9B'
        Content = '2ABB9705FBDD8F615D55DCE79E2D58D82597D71AE749A77662CE5EF2FB00A21E'
        Note    = 'the COMPLETE frame - 500 000 main cap + 21 000 of drains, the guest finishes'
    }
}

# The budget a run actually used, from its own per-30-frame rows: the largest `blks` inside the field
# window. The `blks` field is what `tls_run_blocks` was ALLOWED, so its maximum over the window is the
# cap that was in force there (the runner prints the cap on every row, whether or not the guest
# yielded early). -1 means "no rows", e.g. a headless or aborted run - the caller keeps the default.
function Get-RunBudget {
    param([string]$LogPath, [int]$From = 1890, [int]$To = 2190)
    $max = -1
    foreach ($l in (Get-Content $LogPath -ErrorAction SilentlyContinue)) {
        $bm = [regex]::Match($l, '^\[Runner\] Frame (-?\d+) \((\d+) blks\)')
        if ($bm.Success) {
            $bf = [int]$bm.Groups[1].Value; $bb = [int]$bm.Groups[2].Value
            if ($bf -ge $From -and $bf -le $To -and $bb -gt $max) { $max = $bb }
        }
    }
    return $max
}

# Mean luma of a binary P6 PPM, sampled every $Step-th pixel. PowerShell-native on purpose: the
# gate must not depend on python being on PATH, and a 1/64 sample of a 1280x720 frame is within
# a few 0.1 of the full-image mean (which is all a luma window needs).
function Get-PpmStats {
    param([string]$Path, [int]$Step = 64)
    if (-not (Test-Path $Path)) { return $null }
    $bytes = [System.IO.File]::ReadAllBytes($Path)
    if ($bytes.Length -lt 32) { return $null }
    if ($bytes[0] -ne 0x50 -or $bytes[1] -ne 0x36) { return $null }   # 'P6'
    $nl = 0; $dataStart = -1
    for ($k = 0; $k -lt $bytes.Length; $k++) {
        if ($bytes[$k] -eq 10) { $nl++; if ($nl -eq 3) { $dataStart = $k + 1; break } }
    }
    if ($dataStart -lt 0) { return $null }
    $head = [System.Text.Encoding]::ASCII.GetString($bytes, 0, [Math]::Min($dataStart, 64))
    $mm = [regex]::Match($head, 'P6\s+(\d+)\s+(\d+)')
    if (-not $mm.Success) { return $null }
    $w = [int]$mm.Groups[1].Value; $h = [int]$mm.Groups[2].Value
    $pixels = $w * $h
    if ($dataStart + $pixels * 3 -gt $bytes.Length) { return $null }
    $sum = 0.0; $n = 0; $bright = 0
    for ($p = 0; $p -lt $pixels; $p += $Step) {
        $o = $dataStart + $p * 3
        $l = 0.299 * $bytes[$o] + 0.587 * $bytes[$o + 1] + 0.114 * $bytes[$o + 2]
        $sum += $l
        if ($l -gt 250) { $bright++ }
        $n++
    }
    return [pscustomobject]@{ Width = $w; Height = $h; Luma = ($sum / $n); Bright = ($bright / $n) }
}


# 5c.42 K: the game now CREATES its save during this run (the fn_800A4228 fabrication
# is retired and /dev/fs is a truthful device model), so the save must be removed
# before every run or the next one would start from "save present" and take the
# CONTINUE path instead. Deleting it makes each run a fresh-console boot, which is
# also what lets the guard below assert the save was created.
$SAVE_DIR  = Join-Path $root 'SaveData\title\00010000\534c5345\data'
$SAVE_FILE = Join-Path $SAVE_DIR 'savedata.dat'
$BANNER    = Join-Path $SAVE_DIR 'banner.bin'
# ALSO the save manager's staging copy. A run that is overrun (frames end while the
# save is still being staged) leaves a ZERO-BYTE SaveData\tmp\savedata.dat behind, and
# the next run then boots as "save present, load failed" and NEVER LEAVES THE TITLE -
# measured twice in one session: with that file present the run reports
# `Seq: Titl` at frame 3480 and creates no save, and deleting it restores
# D3329E35... exactly. This file is not covered by the title/ cleanup above, and its
# symptom (a "regression" that is really a leftover) is the worst kind to debug.
$TMP_SAVE  = Join-Path $root 'SaveData\tmp\savedata.dat'
Remove-Item $SAVE_FILE, $BANNER, $TMP_SAVE -Force -ErrorAction SilentlyContinue

# Probe flags must be genuinely REMOVED, not set to '' - getenv() treats an empty
# string as set, which silently keeps a flag enabled (handover 5c.33a).
# 5c.46 AP-AR: TLS_SCISSOR / TLS_NO_SCISSOR / TLS_NO_FORCE_BLEND / TLS_FORCE_BLEND now enable or
# re-enable the promoted renderer defaults, so a gate run must not inherit them from whatever
# shell launched it. The gate measures the DEFAULT renderer, which is what its references were
# recorded on. (TLS_BATCH_CUTOFF is here for the empty-string trap AP-AQ documents: unset is not
# the same as "".)
# 5c.46 AP-AT: TLS_GLOW_ALL=1 restores the superseded texture-upload glow rewrite (it reproduces
# 8938E369... / F97A5863... exactly), and the three new instruments (TLS_INK_STATS,
# TLS_TEX_DUMP_FINAL, TLS_TEV_UNIFORM) must not leak into a gate run either.
foreach ($v in 'TLS_SCRIPT_FILTER','TLS_NO_SCRIPT_FILTER','TLS_FAKE_FADE','TLS_NO_FAKE_FADE',
               'TLS_EFB_ALPHA','TLS_SCENE_SM_PROBE','TLS_FADE_RET','TLS_PRESENT_PROBE',
               'TLS_TEX_HASH_FULL','TLS_R8_TILE_8X4','TLS_ACTION_PROBE','TLS_SHOT_FRAMES',
               'TLS_SAVE_PROBE','TLS_NAND_PROBE','TLS_ISFS_SERVICE','TLS_SAVE_PRECREATE',
               'TLS_SHOT_GUEST','TLS_BATCH_CUTOFF',
               'TLS_SCISSOR','TLS_NO_SCISSOR','TLS_NO_FORCE_BLEND','TLS_FORCE_BLEND',
               'TLS_GLOW_ALL','TLS_INK_STATS','TLS_TEX_DUMP_FINAL','TLS_TEV_UNIFORM','TLS_TEV_TEXCOORD','TLS_NO_TEV_TEXCOORD',
               # 5c.46 AP-AZ: the per-bind texture log and the aurora live range/enable are instruments
               # too. TLS_TEX_CACHE_LOG cannot change the picture (it only prints, and its mean
               # reduction is guarded by the same variable) - but a gate run must measure ONE known
               # renderer, so none of these may leak in. 5c.46 AP-BR: TLS_AURORA / TLS_AURORA_PUBLISH
               # are now set DELIBERATELY below (aurora is the promoted renderer), and they are still
               # scrubbed first so that an inherited "0" cannot measure something else; TLS_LAYER is
               # scrubbed for the same reason in the other direction - an inherited TLS_LAYER=1 would
               # quietly measure the hand-rolled layer and every hash would miss.
               'TLS_TEX_CACHE_LOG','TLS_AURORA','TLS_AURORA_FROM','TLS_AURORA_TO','TLS_AURORA_FRAME',
               'TLS_AURORA_SHOTS','TLS_AURORA_NO_RESYNC','TLS_AURORA_TEX_BYTES','TLS_AURORA_STATS',
               'TLS_AURORA_LEGACY_FEED','TLS_AURORA_DUMP_DRAW','TLS_AURORA_PUBLISH','TLS_LAYER',
               # AP-CB Stage 2: the shared-texture present is an OPT-IN alternative renderer path -
               # an inherited value would silently change how the picture reaches the back buffer,
               # which is exactly the class of leak this loop exists to prevent.
               'TLS_AURORA_SHARED',
               # 2026-11-15 (§5w 10): the guest's EFB copies now read AURORA's frame by default, which
               # is a deliberate re-record (popup hash below). Both switches are scrubbed for the same
               # reason TLS_AURORA is: an inherited `=0` would silently put the layer's frame back in
               # front of the guest's composite and every hash would miss.
               'TLS_EFB_COPY_AURORA','TLS_EFB_COPY_AURORA_SHARED',
               # 2026-11-15: the SHARED present's readback instrument and the vertex-path probe are
               # instruments too - a gate run must never inherit either.
               'TLS_AURORA_SHARED_DUMP','TLS_GX_NO_RASTER',
               # 2026-11-16 (§5x): the store note's counter/ring and its old double-note arm are
               # OPT-IN now, and both change what the shipped path pays per store. The gate must
               # measure the shipped default, so neither may be inherited from the shell - an
               # inherited TLS_STORE_NOTE=1 would make the gate's own speed meaningless while its
               # picture stayed identical, which is the worst kind of leak.
               'TLS_STORE_NOTE','TLS_STORE_NOTE_TWICE',
               # 2026-11-16 (§5y): the present-phase timer and the XFB-decode escape hatch. The
               # timer only prints, but a gate log is evidence: 3 500 [PhaseSplit] lines per
               # attempt would bury the shots list. The escape hatch is an escape hatch - the gate
               # measures the shipped default, which must not inherit it.
               'TLS_PRESENT_SPLIT','TLS_XFB_ALWAYS_DECODE','TLS_EFB_COPY_READBACK',
               # 2026-11-16 (phase-3 follow-up): the copy-path PRICING probe (drops the guest's EFB
               # copies). It is a probe in the TLS_GX_NO_RASTER sense - it changes what the guest's
               # composite samples - and a gate run must never inherit it.
               'TLS_EFB_COPY_SKIP',
               # 2026-11-16 (Land A, dossier §5z 9): the pipelined publish CHANGES THE PICTURE by one
               # guest frame (proved: pipe(2800) = default(2799)). A gate run must never inherit it -
               # `-ArmEnv 'TLS_AURORA_SHARED_PIPE=1'` is the only way to measure that arm, and it is
               # applied after this loop like every other arm.
               'TLS_AURORA_SHARED_PIPE',
               # 2026-11-16 (Land B pricing, dossier §5z 10): the two draw-path probes. Both are
               # picture-invalid by construction (they drop draws, or clamp their vertex counts) and
               # both exist to price the encode before anyone writes the batching. A gate run must
               # never inherit either.
               'TLS_AURORA_MAX_DRAWS','TLS_AURORA_MAX_VTX_PER_DRAW',
               # 2026-11-16 (§5z 12): the batching CENSUS. It only counts, but a gate log is evidence and
               # 35 [DrawCensus] lines per attempt are noise; a gate run must measure the shipped default.
               'TLS_AURORA_BATCH_CENSUS',
               # 2026-11-16 (§5z 13): the array-base declaration cache. It only skips declarations that
               # restate a range already declared since the last INVAL_VTX, but it is a renderer change and
               # the default remains OFF until a timing pair exists - so the gate must never inherit it.
               'TLS_AURORA_ARRAYBASE_CACHE',
               # 2026-11-16 (§5z 16): the IN-RUN A/B toggle. It alternates two renderer settings every N
               # fed frames inside one run; both arms are picture-identical on their own, but a gate run
               # must measure one setting, so it must never be inherited.
               'TLS_AURORA_AB_TOGGLE',
               # 2026-11-16 (§5z 18): the degenerate-draw probe and its A/B selector. The dups are zero-area
               # primitives (picture-identical, verified by the gate) whose only cost is one draw command,
               # which is how the per-draw overhead was finally measured. Gate runs must not inherit either.
               'TLS_AURORA_AB_DUP','TLS_AURORA_DUP_DRAWS',
               # 2026-11-16 (5z 21): the EFB copy's specialised row loop and its in-run A/B.
               # Both arms are gate-verified picture-identical, but a gate run must measure ONE of them.
               'TLS_EFB_COPY_FASTLOOP','TLS_EFB_COPY_FASTLOOP_AB',
               # 2026-11-16 (5z 22, this session): THE BLOCK BUDGET. Phase 4 established that the
               # two reference frames are CAP-SPECIFIC - completing the frame moves both hashes
               # (`CA211041...` -> `AA30EED4...`) and draws 1.4-2.0x the geometry. So the budget is
               # part of the renderer's definition, not an instrument, and a gate run that inherited
               # a raised one from the shell would read as a picture regression with no cause in the
               # diff. It was absent from this list only because nobody had ever set it in a gate
               # shell. `-ArmEnv 'TLS_BLOCKS_FROM=1890:500000'` is the only way to measure that arm
               # (applied after this loop, like every other arm), and it is how the price was taken.
               'TLS_BLOCKS_FROM',
               # 2026-11-16 (5z 23): the in-run CPU A/B. It alternates an inert switch every N
               # frames and prints the arm on the timing's own row; both arms are picture-identical
               # on their own (the switch only skips diagnostics), but a gate run must measure one
               # setting, so it can never be inherited.
               'TLS_CPU_AB_TOGGLE','TLS_CPU_AB_ARM1','TLS_CPU_AB_INVERT',
               # 5c.46 AP-BR: the long-run instruments print (they cannot change the picture), but a
               # gate log is evidence and 3 500 sampler lines per attempt would bury the shots list.
               'TLS_MEMWATCH',
               # 2026-11-19 (5z 27ba): THE POKE. It writes a word into guest memory on a chosen frame,
               # so a run made with it is causal evidence and never a measurement - the guest's state
               # is fabricated and neither the picture nor the timing is the game's. A gate run must
               # never inherit one, and -ArmEnv may not set it either (it is not a renderer arm).
               'TLS_POKE',
               # 2026-12-29 (session 60): TLS_SNAPSHOT_SAVE/LOAD skips the story prefix or restores a
               # checkpoint - it fabricates/skips guest state AND does not restore the host GX/audio
               # state, so a gate or measurement run must never inherit one. Diagnostics only.
               'TLS_SNAPSHOT_SAVE','TLS_SNAPSHOT_LOAD',
               # 2026-12-26 (27cn 65): the reticle zero-list guard skips a guest draw path, so an
               # inherited arm would silently define the run. Gate runs must measure the unguarded
               # tree; a guarded run is causal evidence and passes the variable explicitly.
               'TLS_RETICLE_ZERO_GUARD',
               # 2026-12-26 (27cn 66): the radar start-frame guard skips radar_addBlipEntry; same rule.
               'TLS_RADAR_GUARD',
               # 2026-12-26 (27cn 66): targeted zero-node model guard; same rule.
               'TLS_NODE_ZERO_GUARD',
               # 2026-12-26 (27cn 68): reticle record source trace; read-only, but same rule.
               'TLS_RETICLE_SOURCE_TRACE',
               # 2026-12-26 (27cn 70): matrix-set-null guard skips atn_Model_updateMatrices; same rule.
               'TLS_MATRIX_SET_GUARD',
               # 2026-12-26 (27cn 70): invalid-count guard for fn_800910D4; same rule.
               'TLS_MATRIX_COUNT_GUARD',
               # 2026-12-26 (27cn 70): invalid-slot-count guard for the matrix copy loop; same rule.
               'TLS_MATRIX_SLOT_GUARD',
               # 2026-12-26 (27cn 70): caller guard at fn_80091A90; same rule.
               'TLS_MATRIX_CALLER_GUARD',
               # 2026-12-27 (session 51): TLS_IGNORE_HOST_INPUT skips the physical keyboard/XInput/
               # WinMM polling so only the scripted pad drives the guest. It is an input source
               # choice, not a renderer arm, and a gate run must not inherit it from a shell.
               'TLS_IGNORE_HOST_INPUT',
               # 2026-12-26 (27cn 74): event state-5 hold during the world transition fade;
               # same rule.
               'TLS_EVENT_DELAY_TRANSITION',
               # 2026-12-26 (27cn 70): character-texture bake GXCopyTex destination trace; same rule.
               'TLS_GXCOPYTEX_TRACE',
               # 2026-12-27 (ev90/91): restores the host's wrong third pad-manager write into the
               # 1-byte atn singleton at *(0x8087EF70), which corrupts the heap; default-off diagnostic.
               'TLS_PAD_MGR_LEGACY',
               # 2026-11-22 (5z 27cf): the per-frame [TB] row. It only prints (it cannot move the
               # picture), but it prints one line PER GUEST FRAME - 3 500 of them would bury the
               # shots list the same way TLS_MEMWATCH would. Scrubbed so a gate attempt can never be
               # launched by a shell that happens to have it exported.
               'TLS_TB_TRACE',
               # 2026-11-22 (5z 27ch): the per-frame 64 KB memory-chunk digests. Same reason as
               # TLS_TB_TRACE - it only prints, but ~24 KB of hex PER FRAME would bury a gate log.
               'TLS_MEM_TRACE',
               # 2026-11-25 (5z 27cn 27): the [Nav] sample cadence. Print-only, but at 1 it is a row
               # per guest frame; a gate attempt must be the recorded 60 no matter what the shell has.
               'TLS_NAV_LOG_EVERY',
               # 2026-11-25 (5z 27cn 28): the wall hold is BEHAVIOURAL - it changes the stick near
               # (171.1,-482.9) - so a gate attempt must never inherit one.
               'TLS_NAV_WALL_HOLD',
               # 2026-11-25 (5z 27cn 29): the post-escape retarget is BEHAVIOURAL too - it re-aims the
               # law at the passage point after a wall escape - so it is refused on the same rule.
               'TLS_NAV_POSTFREE', 'TLS_NAV_POSTFREE_TO',
               # 2026-11-26 (5z 27cn 30): the wall flip is BEHAVIOURAL - it negates the latched side at
               # a wall escape - so a gate attempt must never inherit one.
               'TLS_NAV_WALL_FLIP',
               # 2026-11-26 (5z 27cn 34): and so is the LENGTH of the flip's hold (its `=3` grade).
               'TLS_NAV_WALL_FLIP_HOLD',
               # 2026-11-26 (5z 27cn 35): and its RELEASE threshold - where the held side is handed back
               # to the recorded law.
               'TLS_NAV_WALL_FLIP_RELEASE',
               # 2026-11-27 (5z 27cn 40): and WALK OUT OF THE RELEASE - n frames of straight stick armed at
               # the release. Behavioural on the same rule.
               'TLS_NAV_WALL_FLIP_RELEASE_STRAIGHT',
               # 2026-11-27 (5z 27cn 38): the HEADING LEG AT THE HOLD'S RELEASE, plus the whole `TLS_NAV_HDG`
               # family, which this list had never scrubbed - a gap, since the heading leg owns the stick for
               # a turn and a dash and a gate attempt must never inherit one.
               'TLS_NAV_HDG_AT_RELEASE',
               'TLS_NAV_HDG','TLS_NAV_HDG_RATE','TLS_NAV_HDG_DASH','TLS_NAV_HDG_TOL','TLS_NAV_HDG_TURN',
               'TLS_NAV_HDG_FWD','TLS_NAV_HDG_BACK','TLS_NAV_HDG_AT','TLS_NAV_HDG_DASHLAT',
               'TLS_NAV_HDG_PULSE','TLS_NAV_HDG_PWAIT','TLS_NAV_HDG_NOTURN',
               'TLS_AURORA_TEST_NO_DEPTH','TLS_AURORA_TEST_WHITE_TEV','TLS_AURORA_TEST_MAT_WHITE') {
    Remove-Item "Env:\$v" -ErrorAction SilentlyContinue
}

# 5c.46 AP-BR: THE PROMOTED RENDERER IS WHAT THIS GATE MEASURES. Set AFTER the scrub loop, on purpose:
# the gate's references must be a property of this script, not of the shell that launched it.
# TLS_LAYER=1 (the escape hatch) is scrubbed above, so the ONLY way to see the layer is to run the
# runner directly with it - which is how the layer pair B4646917... / 22B1CE31... was re-verified.
$env:TLS_AURORA         = '1'
$env:TLS_AURORA_PUBLISH = '1'

# 2026-11-15 (§5v): THE ARM. Applied after the scrub loop for the same reason TLS_AURORA is: the arm
# is a property of the invocation, not of the shell. Refused outright if it would move the
# instrument (the renderer choice, the script, the shot list) - an arm varies a RENDERER KNOB, and
# the gate's job is to say whether that knob moves the picture.
$ArmLocked = @('TLS_AURORA','TLS_AURORA_PUBLISH','TLS_LAYER','TLS_INPUT_SCRIPT','TLS_SHOT_FRAMES',
               'TLS_SHOT_GUEST','TLS_AURORA_DLL')
$ArmApplied = @()
# `pwsh -File` hands a `-ArmEnv a=1,'b=2'` call over as ONE string, so a comma (or semicolon) list is
# split here as well as bound as an array. No lockable value contains either character.
$ArmEnv = @($ArmEnv | ForEach-Object { $_ -split '[,;]' } | Where-Object { $_ -ne '' })
foreach ($kv in $ArmEnv) {
    if ($kv -notmatch '^([A-Z][A-Z0-9_]*)=(.*)$') {
        Write-Host "FAIL: -ArmEnv '$kv' is not NAME=VALUE" -ForegroundColor Red; exit 1
    }
    $name = $Matches[1]; $value = $Matches[2]
    if ($ArmLocked -contains $name) {
        Write-Host "FAIL: -ArmEnv may not set $name - that is the instrument, not an arm" -ForegroundColor Red
        exit 1
    }
    Set-Item "Env:\$name" $value
    $ArmApplied += "$name=$value"
}
if ($Arm -eq '' -and $ArmApplied.Count -gt 0) { $Arm = ($ArmApplied -join ',') }

$env:TLS_INPUT_SCRIPT = $INPUT
# TLS_SHOT_GUEST=1 IS REQUIRED (5c.46 AP-AO). Without it, `TLS_SHOT_FRAMES` matches the PRESENT
# counter as well as the guest frame (gfx_d3d11.c:3245-3250) and the present counter wins first:
# `TLS_SHOT_FRAMES=3500` then writes build/recomp/d3d11_screenshot_3500.ppm from GUEST frame
# ~3436, not 3500. Every previous gate reference was therefore keyed to the present counter while
# its comment said "frame 3500" - and it went unnoticed because in this timeline both frames are
# the same white "NEW TUTORIAL" plateau, byte-identical (measured: present 2800 and present 3500
# both hash C5447108...). The gate is now guest-keyed, so 2800 means guest 2800 (the cave frame,
# present 2864) and 3500 means guest 3500 (present 3564).
$env:TLS_SHOT_GUEST   = '1'
# BOTH frames, one run: the content frame first, the popup plateau second (the logs list the
# shots in request order, which is what the attempt loop relies on to name the two files).
$env:TLS_SHOT_FRAMES  = "$CONTENT_FRAME,$SHOT_FRAME"

$exe = Join-Path $root 'build\recomp\tls_runner.exe'
if (-not (Test-Path $exe)) { Write-Host "FAIL: $exe not built" -ForegroundColor Red; exit 1 }

$ppm = Join-Path $root "build\recomp\d3d11_screenshot_$SHOT_FRAME.ppm"
Remove-Item $ppm -ErrorAction SilentlyContinue
$log = if ($Log) { Join-Path $root $Log } else { Join-Path $root 'logs\invariant.log' }
New-Item -ItemType Directory -Force -Path (Split-Path $log) | Out-Null
if ($Arm -ne '') {
    Write-Host ("ARM: {0}" -f $Arm) -ForegroundColor Cyan
    Write-Host ("     env: {0}" -f ($ArmApplied -join '; ')) -ForegroundColor Cyan
    Write-Host ("     the pair this arm is judged against is the one ITS OWN BLOCK BUDGET selects (5z 22)") -ForegroundColor Cyan
}

# --minimized: every runner launch in this project starts the window minimised and
# without activation (host_runner.c), so a verification run can never steal focus.
# The screenshot is captured from the back buffer BEFORE Present, so a minimised
# window does not change it - this script is itself the check that it does not.
#
# RETRY POLICY. A run can boot to the title and never advance: a stale
# SaveData\tmp\savedata.dat (see above), or a host loaded enough that the scripted
# presses race the attract screen. A FAIL is only meaningful when every attempt
# agrees, so retry before reporting - the same rule tools/page_run.ps1 already applies
# to the page. Measured this session: the identical binary reported FAIL (Seq: Titl at
# frame 3480, no save) and then PASS at the recorded hash once the stale staging file
# was gone.
$Attempts = if ($MaxAttempts -ge 1) { $MaxAttempts } else { 3 }
$ok = $false
$seqs = @()
$sha = ''
$saveLen = 0
$bannerLen = 0
$reachedGame = $false
# 5c.46 AP-AO: PER-ATTEMPT LOGS AND THE HANDOVER FRAME. This loop used to overwrite ONE log,
# so "three attempts, three different hashes" could not be explained after the fact - the only
# surviving evidence was the last attempt. Each attempt now keeps its own log and the summary
# records the guest frame at which the sequence actually reached 'Game' (the telemetry prints
# `[TLS Frame <n>] Seq: Game` every 60 frames). That number is the whole question: if it moves
# between attempts, `TLS_SHOT_FRAMES=3500` is anchored to a drifting event and the hash moves
# with it - which is what AP-AN measured (3C601DDE / 1F9BE875 / 4201F485).
$summary = "$log.summary.tsv"
Remove-Item $summary -ErrorAction SilentlyContinue
# The arm is written beside the log as well as inside its TSV: a log whose arm is only in the
# console scrollback is not evidence (§5v addendum - the void cross-check was exactly that).
if ($Arm -ne '') {
    Set-Content "$log.arm.txt" ("arm : {0}`nenv : {1}`n" -f $Arm, $(if ($ArmApplied.Count) { $ArmApplied -join '; ' } else { '(none)' }))
}
Set-Content $summary "attempt`thandover`tsha`tshaContent`tlumaContent`tbrightContent`tsave`tbanner`treachedGame`tlumaPopup`tbrightPopup`tarm"
# Pin BEFORE any attempt: a child inherits its parent's affinity mask, so this covers every attempt
# (5z 27ad). Printed, because the mask is part of the measurement.
if (-not $NoAffinity) {
    try {
        $want = [Convert]::ToInt64($Affinity, 16)
        $usable = (1L -shl [Math]::Min([Environment]::ProcessorCount, 62)) - 1L
        $mask = $want -band $usable; if ($mask -eq 0) { $mask = $usable }
        (Get-Process -Id $PID).ProcessorAffinity = [IntPtr]$mask
        $eff = (Get-Process -Id $PID).ProcessorAffinity.ToInt64()
        $n = 0; for ($i = 0; $i -lt 20; $i++) { if ((($eff -shr $i) -band 1) -eq 1) { $n++ } }
        Write-Host ("affinity: 0x{0:X} ({1} logical CPUs; -NoAffinity opts out)" -f $eff, $n) -ForegroundColor DarkGray
        if ($eff -ne $want) { Write-Host ("NOTE: asked 0x{0:X}, clamped to 0x{1:X} on this host" -f $want, $eff) -ForegroundColor Yellow }
    } catch {
        Write-Host ("WARNING: could not pin affinity ({0}) - an E-core placement can move the handover" -f $_.Exception.Message) -ForegroundColor Yellow
    }
}

# THE HOST RULE (2026-11-20): a PINNED run is valid under CPU load - this is what the pin is for - so the
# gate no longer waits for an idle machine and does not refuse when other applications are open. What it
# still records, because it cannot be pinned away, is the GPU: a full-screen 3D game moved the boot enough
# to black the POPUP frame while the CONTENT frame matched exactly (logs_ap/gate_swEEP.log, the sweep
# build's first attempt, 40 % GPU / 42 W). The line below is printed into the log so a picture claim
# carries the GPU state it was taken in; a mismatch in the popup ON TOP OF a saturated GPU is a host, not
# a change, and a mismatch on an idle GPU is a verdict.
$gpu = ''
try {
    $gpu = (& nvidia-smi --query-gpu=utilization.gpu,clocks.current.graphics,power.draw --format=csv,noheader 2>$null | Select-Object -First 1)
} catch { }
if ($gpu) {
    Write-Host ("gpu: {0}" -f $gpu.Trim()) -ForegroundColor DarkGray
    $pct = 0; $mhz = 0
    if ($gpu -match '^\s*(\d+)') { $pct = [int]$Matches[1] }
    if ($gpu -match ',\s*(\d+)\s*MHz') { $mhz = [int]$Matches[1] }
    # TWO signals, because the measured failure was the SECOND one (2026-11-20): a run at 1 % GPU but
    # 210 MHz - the dGPU at its idle clock - failed with a BRIGHT popup (luma 88.74, the tutorial card)
    # while the very next run at 2 250 MHz reproduced B6342AEC/29.79 exactly. A slow card makes the boot
    # land differently, and the dossier already records that the card's appearance is biased by boot
    # speed. So: a busy GPU or an un-ramped one both mean "re-run before believing a popup mismatch".
    if ($pct -ge 25) {
        Write-Host ("NOTE: the GPU is {0}% busy - a picture claim taken now carries that risk (CPU load is fine: the run is pinned)" -f $pct) -ForegroundColor Yellow
    } elseif ($mhz -gt 0 -and $mhz -lt 1000) {
        Write-Host ("NOTE: the GPU is at {0} MHz (idle clock) - the measured card case: a BRIGHT popup frame (luma ~89) appearing here is the tutorial card, not a regression; re-run once the clock has ramped" -f $mhz) -ForegroundColor Yellow
    }
} else {
    Write-Host 'gpu: nvidia-smi did not answer - the GPU state of this run is unrecorded' -ForegroundColor DarkGray
}
for ($attempt = 1; $attempt -le $Attempts; $attempt++) {
    $attemptLog = "$log.a$attempt"
    Remove-Item $ppm -ErrorAction SilentlyContinue
    Remove-Item $SAVE_FILE, $BANNER, $TMP_SAVE -Force -ErrorAction SilentlyContinue

    & $exe --window --minimized --frames 3520 *> $attemptLog
    Copy-Item $attemptLog $log -Force
    $handover = -1
    $hm = Select-String -Path $attemptLog -Pattern '\[TLS Frame\s+(\d+)\] Seq: Game' | Select-Object -First 1
    if ($hm) { $handover = [int]$hm.Matches[0].Groups[1].Value }

    # WHICH REFERENCE PAIR DOES THIS RUN OWE? (5z 22) The budget the run actually used decides it,
    # read from the run's own rows - not from the arm, and not from a constant. An unrecorded budget
    # is a FAILURE, not a fallback: falling back would silently compare a complete frame against the
    # cut reference and report "the picture moved" when what moved was the workload.
    $runBudget = Get-RunBudget -LogPath $attemptLog
    $refPair = if ($runBudget -ge 0) { $REFERENCE_PAIRS["$runBudget"] } else { $null }
    $refNote = '(no reference pair selected - the run has no field rows)'
    if ($runBudget -ge 0) {
        if (-not $refPair) {
            Write-Host ("FAIL: this attempt ran at a {0}-block budget, which has NO recorded reference pair." -f $runBudget) -ForegroundColor Red
            Write-Host  "      A reference encodes a picture, and the picture is a function of the budget (5z 22)." -ForegroundColor Red
            Write-Host  "      Recorded budgets: $(($REFERENCE_PAIRS.Keys | Sort-Object) -join ', ')" -ForegroundColor Red
            Write-Host  "      To record a new one, read the pair from THIS run's own two captures and say why." -ForegroundColor Red
            exit 1
        }
        $EXPECTED_SHA         = $refPair.Popup
        $EXPECTED_SHA_CONTENT = $refPair.Content
        $refNote = ("{0} blocks/frame - {1}" -f $runBudget, $refPair.Note)
    }

    # Name the two shots from the log (present-keyed file names, request order).
    $shotPaths = @(Select-String -Path $attemptLog -Pattern 'Dumped screenshot to (\S+\.ppm)' |
                  ForEach-Object { $_.Matches[0].Groups[1].Value })
    $contentPpm = if ($shotPaths.Count -ge 2) { Join-Path $root $shotPaths[$shotPaths.Count - 2] } else { '' }
    $popupPpm   = if ($shotPaths.Count -ge 1) { Join-Path $root $shotPaths[$shotPaths.Count - 1] } else { '' }
    # With TLS_SHOT_GUEST=1 the file names are the PRESENT counter (guest 3500 -> present 3564),
    # so the old fixed `d3d11_screenshot_3500.ppm` path no longer identifies the shot: existence
    # is checked on the two files the log named. (Measured, 5c.46 AP-AO: the first guest-keyed run
    # of this gate failed every attempt at the old path with `no screenshot produced`.)
    if ($shotPaths.Count -lt 2 -or -not (Test-Path $contentPpm) -or -not (Test-Path $popupPpm)) {
        Write-Host ("attempt {0}: expected two shots, the log named {1} (handover {2})" -f `
                    $attempt, $shotPaths.Count, $handover) -ForegroundColor Yellow
        Add-Content $summary ("{0}`t{1}`t`t`t`t`t0`t0`tFalse`t`t`t{2}" -f $attempt, $handover, $Arm)
        continue
    }

    # 1. structural: the sequence must reach Game
    $seqs = Select-String -Path $attemptLog -Pattern 'Seq: (\S+)' |
            ForEach-Object { $_.Matches[0].Groups[1].Value } | Select-Object -Unique
    $reachedGame = $seqs -contains 'Game'

    # 2. visual: guest 3500 (the popup plateau) and guest 2800 (real content) must match their
    #    recorded references, and the content frame must still BE content.
    $sha = (Get-FileHash $popupPpm -Algorithm SHA256).Hash
    $shaContent = if ($contentPpm -and (Test-Path $contentPpm)) {
        (Get-FileHash $contentPpm -Algorithm SHA256).Hash } else { '' }
    $cs = if ($contentPpm) { Get-PpmStats -Path $contentPpm } else { $null }
    $ps_ = if ($popupPpm)   { Get-PpmStats -Path $popupPpm }   else { $null }
    $lumaContent   = if ($cs)  { [math]::Round($cs.Luma, 2) }   else { -1 }
    $brightContent = if ($cs)  { [math]::Round($cs.Bright, 4) } else { -1 }
    $lumaPopup     = if ($ps_) { [math]::Round($ps_.Luma, 2) }  else { -1 }
    $brightPopup   = if ($ps_) { [math]::Round($ps_.Bright, 4) } else { -1 }
    $contentOk = ($shaContent -eq $EXPECTED_SHA_CONTENT) -and
                 ($lumaContent -ge $CONTENT_LUMA_MIN) -and ($lumaContent -le $CONTENT_LUMA_MAX) -and
                 ($brightContent -lt $CONTENT_BRIGHT_MAX)
    # 5c.46 AP-AR: the popup frame must be a real scene, not the white plateau (luma bound), and
    # must still show the band's white text (bright-pixel window). $swapOk then additionally
    # requires the content frame to have no such band, so the two files cannot be swapped.
    $popupOk = ($lumaPopup -lt $POPUP_LUMA_MAX) -and
               ($brightPopup -ge $POPUP_BRIGHT_MIN) -and ($brightPopup -lt $POPUP_BRIGHT_MAX)
    # §5z 19: the bright-band discriminator is gone (see $POPUP_BRIGHT_MIN), so the pair is now
    # separated by being two DIFFERENT captures that each match their own reference; a swap makes the
    # popup hash the content reference and fails $ok above. Kept explicit so the intent survives.
    $swapOk = $popupOk -and ($brightContent -lt $CONTENT_BRIGHT_MAX) -and ($sha -ne $shaContent)

    # 3. structural (5c.42 K): the run must have CREATED its own save, byte-exact in size,
    # because that is the defect this invariant now also guards.
    $saveLen   = if (Test-Path $SAVE_FILE) { (Get-Item $SAVE_FILE).Length } else { 0 }
    $bannerLen = if (Test-Path $BANNER)    { (Get-Item $BANNER).Length }    else { 0 }
    $saveOk    = ($saveLen -eq 1348992) -and ($bannerLen -eq 29344)

    $ok = $reachedGame -and ($sha -eq $EXPECTED_SHA) -and $contentOk -and $swapOk -and $saveOk
    Add-Content $summary ("{0}`t{1}`t{2}`t{3}`t{4}`t{5}`t{6}`t{7}`t{8}`t{9}`t{10}`t{11}" -f `
        $attempt, $handover, $sha, $shaContent, $lumaContent, $brightContent, $saveLen, $bannerLen, $reachedGame,
        $lumaPopup, $brightPopup, $Arm)
    Write-Host ("attempt {0}/{1}: reachedGame={2} handover={3} popup={4} content={5} luma={6}/{7} save={8}/{9}" -f `
                $attempt, $Attempts, $reachedGame, $handover, $sha.Substring(0, 8),
                $(if ($shaContent) { $shaContent.Substring(0, 8) } else { 'none' }),
                $lumaPopup, $lumaContent, $saveLen, $bannerLen)
    if ($ok) { break }
}

Write-Host ""
Write-Host "sequences : $($seqs -join ' -> ')"
Write-Host "reached Game : $reachedGame"
Write-Host "handover  : guest frame $handover (--frames 3520)"

# PHASE 10'S MISSING STATEMENT (2026-11-16, 5z 22): THE BLOCK BUDGET AND THE PAIR IT SELECTED.
# Phase 4 established that both reference frames are CAP-SPECIFIC; 5z 22 measured that the budget also
# decides WHETHER a presented frame is complete at all. So the verdict names its budget, the reference
# pair that budget selected, and how many field rows hit the cap. Both numbers are read from the run's
# own rows, so this block describes what happened rather than what was requested.
$budgetMax = if ($runBudget -ge 0) { $runBudget } else { -1 }
$budgetRows = 0; $budgetHit = 0
if ($budgetMax -ge 0) {
    foreach ($l in (Get-Content $attemptLog -ErrorAction SilentlyContinue)) {
        $bm = [regex]::Match($l, '^\[Runner\] Frame (-?\d+) \((\d+) blks\)')
        if ($bm.Success) {
            $bf = [int]$bm.Groups[1].Value; $bb = [int]$bm.Groups[2].Value
            if ($bf -ge 1890 -and $bf -le 2190) { $budgetRows++; if ($bb -eq $budgetMax) { $budgetHit++ } }
        }
    }
}
if ($budgetMax -lt 0) {
    Write-Host "block budget : (no per-30-frame rows in this attempt - a headless or aborted run)"
} else {
    Write-Host ("block budget : {0} blocks/frame - the cap, hit on {1} of {2} field rows (1890-2190)" -f $budgetMax, $budgetHit, $budgetRows)
    Write-Host ("reference    : {0}" -f $refNote)
    Write-Host  "               A different budget needs its own recorded pair (5z 22); an unrecorded one FAILS."
}

Write-Host "popup  f$SHOT_FRAME : sha $sha"
Write-Host "                  expected $EXPECTED_SHA"
Write-Host "                  luma $lumaPopup (must be < $POPUP_LUMA_MAX, i.e. not a white-out), bright>250 $brightPopup (must be $POPUP_BRIGHT_MIN..$POPUP_BRIGHT_MAX - the tutorial band's text)"
Write-Host "content f$CONTENT_FRAME : sha $shaContent"
Write-Host "                  expected $EXPECTED_SHA_CONTENT"
Write-Host "                  luma $lumaContent (must be $CONTENT_LUMA_MIN..$CONTENT_LUMA_MAX), bright>250 $brightContent (must be < $CONTENT_BRIGHT_MAX)"
Write-Host "save created : savedata.dat=$saveLen banner.bin=$bannerLen (expect 1348992 / 29344)"
Write-Host "per-attempt evidence: $summary and $log.a<attempt>"
Write-Host ""

if ($ok) {
    Write-Host 'PASS - Chapter-1 progression invariant holds: the sequence reached Game, the save was created, the popup frame is its recorded cave scene (not a white-out) and frame 2800 still renders the cave' -ForegroundColor Green
    exit 0
} else {
    if (-not $reachedGame) { Write-Host 'FAIL: the sequence never reached Game (all attempts)' -ForegroundColor Red }
    if ($sha -ne $EXPECTED_SHA) {
        Write-Host "FAIL: frame $SHOT_FRAME differs from the recorded reference." -ForegroundColor Red
        Write-Host '      If this change is intended, re-record EXPECTED_SHA and update handover 5c.35.'
    }
    if (-not $contentOk) {
        Write-Host "FAIL: the content frame $CONTENT_FRAME does not pass its checks (AP-AO)." -ForegroundColor Red
        if ($shaContent -ne $EXPECTED_SHA_CONTENT) { Write-Host "      sha $shaContent != $EXPECTED_SHA_CONTENT" }
        if ($lumaContent -lt $CONTENT_LUMA_MIN -or $lumaContent -gt $CONTENT_LUMA_MAX) {
            Write-Host "      mean luma $lumaContent is outside $CONTENT_LUMA_MIN..$CONTENT_LUMA_MAX - a white-out or a black screen fails here by design"
        }
        if ($brightContent -ge $CONTENT_BRIGHT_MAX) { Write-Host "      $brightContent of its pixels are above luma 250 (AP-AI saturation)" }
    }
    if (-not $swapOk) {
        Write-Host "FAIL: the two shots look swapped or the popup frame is not the recorded scene (popup luma $lumaPopup bright>250 $brightPopup, content luma $lumaContent bright>250 $brightContent)" -ForegroundColor Red
        if (-not $popupOk) {
            Write-Host "      popup frame: luma must be < $POPUP_LUMA_MAX and bright>250 in $POPUP_BRIGHT_MIN..$POPUP_BRIGHT_MAX"
        }
        if ($brightContent -ge $CONTENT_BRIGHT_MAX) {
            Write-Host "      content frame: $brightContent of its pixels are above luma 250 (it is not the content frame)"
        }
    }
    if (-not $saveOk) { Write-Host "FAIL: the game did not create its save (savedata.dat=$saveLen banner.bin=$bannerLen)" -ForegroundColor Red }
    exit 1
}
