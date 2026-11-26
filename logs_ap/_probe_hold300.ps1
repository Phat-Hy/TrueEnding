# logs_ap/_probe_hold300.ps1 - THE HOLD'S LENGTH, NOT ITS SIDE (2026-11-26, 5z 27cn 35, candidate (ii)).
#
# WHY THIS EXISTS. `nav_fliphold1`/`nav_fliphold3` (HOLD=600) walk the throw off the wall, reach legs 2/9 and
# 3/9, come within 42.7 of the passage - and then the rail advances leg 4/9 onto the passage (186,-585) at
# f16 705 with err -80.4, while the HOLD keeps writing the flipped side -1. The law's own rule for that err is
# +1, so the hold is now steering the AWAY side, and the next 400 frames walk him into the pocket
# (136.2,-564.5). So the failure is at the hold's END, exactly as the handover block says, and the cheapest
# test needs NO BUILD: `TLS_NAV_WALL_FLIP=3` with `TLS_NAV_WALL_FLIP_HOLD=300`, an arm that already exists.
#
# 300 frames ends the hold at f16 545 at (185.5,-532.0) - the anchor of 5z 27cn 20, where forward is inert -
# which is 160 frames BEFORE the leg-4 advance. From there the law decides, and in the window that follows
# (f16 671-704) `err` is +12..+30, for which the law's own rule is the SAME side -1 the hold was writing, so
# the prediction is: the walk to legs 2/9 and 3/9 survives, and the divergence appears only where it should,
# at the leg-4 advance where err re-opens NEGATIVE.
#
# THE CONTROL IS ALREADY TAKEN, ON THIS BINARY, AT THIS LANDING: `nav_hold_ctrl2` (`WALL_HOLD=1` only,
# landing (97.5,-182.9), matched prefix to f16 280). The arm is inert until the free, so a matched f14 000
# landing is a matched prefix (5z 27cn 34 3). This driver prints the landing and says MATCHED or not.
#
# Everything else is leg9e's arm exactly as the recorded wall runs carried it: 9-leg rail, timeout 6 000,
# corridor law OFF, cycle 1, avoid 0, tol 14, --fps 16, cadence 1, 24 000 frames, default captures.
param([string]$Tag = 'hold300_1')
$ErrorActionPreference = 'Stop'
Set-Location 'G:\Program\Project The Maybe(Not) Last Story'

$rail = '170,-482,25;160,-545,18;163,-556,10;186,-585,15;224,-599,20;250,-642,20;330,-640,25;430,-630,25;574.7,-619.1'
$arm = 'TLS_NAV_WALL_HOLD=1;TLS_NAV_WALL_FLIP=3;TLS_NAV_WALL_FLIP_HOLD=300;TLS_NAV_LOG_EVERY=1'

$t0 = Get-Date
& pwsh -NoProfile -File tools/nav_auto.ps1 -Tag $Tag -Frames 24000 -From 14000 -Tol 14 -Fps 16 `
    -CorridorOff -Cycle 1 -Avoid 0 -WpTimeout 6000 -Waypoints $rail -ArmEnv $arm
$rc = $LASTEXITCODE
Write-Host ("WALK {0} done in {1:n1} min (nav_freeze exit {2})" -f $Tag, ((Get-Date) - $t0).TotalMinutes, $rc)
if ($rc -ne 0) { Write-Host "WALK $($Tag): INVALID per nav_freeze - recorded, not a law result" -ForegroundColor Red }
$row = Select-String -Path "logs_ap/nav_$Tag.log" -Pattern '^\[Nav\] f14000 p=' | Select-Object -First 1
if ($row -match 'p=\(([-\d.]+),') { $x = $Matches[1] } else { $x = '?' }
Write-Host ("LANDING {0}: f14 000 x={1}   control (nav_hold_ctrl2) x=97.5  -> {2}" -f $Tag, $x,
    $(if ($x -eq '97.5') { 'MATCHED (evidence)' } else { 'NOT MATCHED (re-take)' }))
Write-Host 'HOLD-LENGTH RUN DONE'
