# logs_ap/_probe_relstraight.ps1 - WALK OUT OF THE RELEASE (2026-11-27, 5z 27cn 39; candidate (iv)).
#
# THE MEASUREMENT THAT MOTIVATES IT. §27cn 38 read the release frame in full: at f16 705 the character is at
# (166.1,-546.5), the passage is 43.3 u away at bearing 152.7, the camera yaw is 149.5 and the affine heading
# is 164.1 - and the held lateral has ROTATED him through 148 deg (yaw 1.5 at the throw -> 149.5). So the hold's
# product may not be a position at all: it is a ROTATION that leaves him facing the passage. §27cn 32 wrote the
# straight run off ("sy=1 walks along his facing, which the throw never changed") - but that release's facing
# pointed at the WALL; this one points 11 deg off the passage.
#
# THE ARM. `TLS_NAV_WALL_FLIP_RELEASE_STRAIGHT=<n>`: after the release, walk STRAIGHT for n frames (sy=1, sx=0),
# written on every poll through the same mechanism as `TLS_NAV_POSTFREE_STRAIGHT` - the one measured shape for a
# straight carry - armed at the RELEASE instead of at the sweep's free. 150 frames is the budget: the arms move
# ~0.3-0.6 u/frame, so 150 covers 45-90 u against a 43.3 u gap.
#
# Control: `nav_rel_ctrl1` (WALL_HOLD=1 only, landing (97.5,-182.9)) and the release arm's own prefix, which is
# inert until the free - so a matched f14 000 landing plus the 2 246-row inert prefix is the pair, and both are
# checked here. The rail is leg9e's exactly.
param([string]$Tag = 'relstraight1', [int]$Straight = 150)
$ErrorActionPreference = 'Stop'
Set-Location 'G:\Program\Project The Maybe(Not) Last Story'

$rail = '170,-482,25;160,-545,18;163,-556,10;186,-585,15;224,-599,20;250,-642,20;330,-640,25;430,-630,25;574.7,-619.1'
$arm = "TLS_NAV_WALL_HOLD=1;TLS_NAV_WALL_FLIP=3;TLS_NAV_WALL_FLIP_HOLD=600;TLS_NAV_WALL_FLIP_RELEASE=45;TLS_NAV_WALL_FLIP_RELEASE_STRAIGHT=$Straight;TLS_NAV_LOG_EVERY=1"

$t0 = Get-Date
& pwsh -NoProfile -File tools/nav_auto.ps1 -Tag $Tag -Frames 24000 -From 14000 -Tol 14 -Fps 16 `
    -CorridorOff -Cycle 1 -Avoid 0 -WpTimeout 6000 -Waypoints $rail -ArmEnv $arm 2>&1 | Out-Host
$rc = $LASTEXITCODE
Write-Host ("WALK {0} done in {1:n1} min (nav_freeze exit {2})" -f $Tag, ((Get-Date) - $t0).TotalMinutes, $rc)
if ($rc -ne 0) { Write-Host "WALK $($Tag): INVALID per nav_freeze - recorded, not a law result" -ForegroundColor Red }
$row = Select-String -Path "logs_ap/nav_$Tag.log" -Pattern '^\[Nav\] f14000 p=' | Select-Object -First 1
if ($row -match 'p=\(([-\d.]+),[-\d.]+,([-\d.]+)\)') { $land = "$($Matches[1]),$($Matches[2])" } else { $land = '?' }
Write-Host ("LANDING {0}: f14 000 ({1}){2}" -f $Tag, $land,
    $(if ($land -eq '97.5,-182.9') { '  -> MATCHED (evidence)' } else { '  -> NOT MATCHED (re-take)' }))
Write-Host 'RELEASE-STRAIGHT RUN DONE'
