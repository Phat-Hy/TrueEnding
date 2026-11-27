# logs_ap/_probe_place2.ps1 - THE PASSAGE AS THE LEG AFTER THE WALL (2026-11-27, 5z 27cn 42).
#
# WHY. §27cn 39/40 closed the stick question: from `(166,-546)` the displacement can only be 53 or 233 (the
# channel), a straight walk out of the release goes 233, and the corpus's one successful arrival at the passage
# (`drive6`, 0.3 u) was a WALK at 142.2 deg from `(163.6,-555.8)`. §27cn 41 added `ly` to the row for the next
# time that question comes up. So the only untested lever is the PLACE: put the passage where the law is
# steering from a position it already reaches.
#
# THE GEOMETRY THIS TESTS. After the wall's JAM (f16 065) the sweep throws him to `(147,-523)` - and from THERE
# the passage is 84 u away at **bearing 148**, i.e. 5 deg from drive6's measured 142 success and 27 deg off the
# channel's 53/233. So the rail's leg 2 is the PASSAGE: the law steers at 148 from the first frame after the
# throw instead of walking back to the wall. The first draw of this rail (`nav_place1`) is NOT evidence - its
# prefix split at f15 000 (the pipelined present's coin flip) and it never reached the wall - so this is the
# second draw, and the check is the same one every pair uses: the inert prefix against `nav_rel_ctrl1`.
#
# No build and no gate: the rail is an env and the arm is the recorded one (`WALL_HOLD=1`, no flip). Runner
# AA57FE31 (the `ly=` column is on these rows - the first run to carry it).
param([string]$Tag = 'place2')
$ErrorActionPreference = 'Stop'
Set-Location 'G:\Program\Project The Maybe(Not) Last Story'

$rail = '170,-482,25;186,-585,20;224,-599,20;250,-642,20;330,-640,25;430,-630,25;574.7,-619.1'

$t0 = Get-Date
& pwsh -NoProfile -File tools/nav_auto.ps1 -Tag $Tag -Frames 24000 -From 14000 -Tol 14 -Fps 16 `
    -CorridorOff -Cycle 1 -Avoid 0 -WpTimeout 6000 -Waypoints $rail -ArmEnv 'TLS_NAV_WALL_HOLD=1;TLS_NAV_LOG_EVERY=1' 2>&1 | Out-Host
$rc = $LASTEXITCODE
Write-Host ("WALK {0} done in {1:n1} min (nav_freeze exit {2})" -f $Tag, ((Get-Date) - $t0).TotalMinutes, $rc)
if ($rc -ne 0) { Write-Host "WALK $($Tag): INVALID per nav_freeze - recorded, not a law result" -ForegroundColor Red }
$row = Select-String -Path "logs_ap/nav_$Tag.log" -Pattern '^\[Nav\] f14000 p=' | Select-Object -First 1
if ($row -match 'p=\(([-\d.]+),[-\d.]+,([-\d.]+)\)') { $land = "$($Matches[1]),$($Matches[2])" } else { $land = '?' }
Write-Host ("LANDING {0}: f14 000 ({1}){2}" -f $Tag, $land,
    $(if ($land -eq '97.5,-182.9') { '  -> MATCHED (check the prefix rows next)' } else { '  -> NOT MATCHED (re-take)' }))
Write-Host 'PLACE-FIRST RUN DONE'
