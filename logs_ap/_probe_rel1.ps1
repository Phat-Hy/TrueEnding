# logs_ap/_probe_rel1.ps1 - THE HOLD'S RELEASE, PAIRED ON ONE BINARY (2026-11-26, 5z 27cn 35; candidate (i)).
#
# THE LEVER. `nav_fliphold1`/`nav_fliphold3` (WALL_FLIP=3 + HOLD=600) are the first wall arms that leave the
# wall: 139.5 u of path, legs 2/9 and 3/9, passage 42.7 - and then the pocket jam. Read on the rows, the jams
# are NOT the wall's: at f16 705 the rail advanced leg 4/9 onto the passage (186,-585), |err| re-opened from
# +9.9 to -80.4, and the HOLD kept writing the side it chose for the OLD bearing. `s_nav_sign` is the
# err->lateral POLARITY, the flip negated it, and the law's lateral for err<0 is +s_nav_sign = -1: so a bare
# release would change nothing. The arm therefore releases AND restores:
#
#   TLS_NAV_WALL_FLIP_RELEASE=45   end the hold on the first frame |err| re-opens past 45 deg after having
#                                  been inside the deadband, and put back the polarity the flip overwrote.
#
# 45 is not a free parameter: the measured re-open is +9.9 (f16 665) -> +30.6 (f16 703) -> **-80.4 (f16 705)**
# because the rail advances at 705, so 45 fires on the advance frame itself and 20 would fire 25 frames
# earlier, before the advance. The predicted release is therefore f16 705, at (166.1,-546.5), with the
# passage leg live and 43.3 u away - i.e. exactly the staging point the block asks for, reached by the arm.
#
# ONE BINARY, ONE LANDING. The build moves the landing (5z 27cn 34 3), so this driver runs the CONTROL first
# (WALL_HOLD=1 only) and then the ARM on the same binary, prints each f14 000 landing, and says MATCHED or
# not; an unmatched pair is re-taken. Everything else is leg9e's arm exactly: the 9-leg rail, timeout 6 000,
# corridor law OFF, cycle 1, avoid 0, tol 14, --fps 16, cadence 1, 24 000 frames, default captures.
param([int]$Pair = 1, [int]$Release = 45, [string]$Phase = 'both',
      [string]$Want = '', [string]$Extra = '')
$ErrorActionPreference = 'Stop'
Set-Location 'G:\Program\Project The Maybe(Not) Last Story'

$rail = '170,-482,25;160,-545,18;163,-556,10;186,-585,15;224,-599,20;250,-642,20;330,-640,25;430,-630,25;574.7,-619.1'

function Run-Arm([string]$tag, [string]$envs) {
    $t0 = Get-Date
    # OUT-HOST IS LOAD-BEARING, not cosmetic: without it the child's whole console output becomes part of this
    # function's RETURN value, so `$ctrl -eq $arm` compares the landing against a transcript and prints
    # "NOT MATCHED" on a matched pair (this session's first arm run did exactly that).
    & pwsh -NoProfile -File tools/nav_auto.ps1 -Tag $tag -Frames 24000 -From 14000 -Tol 14 -Fps 16 `
        -CorridorOff -Cycle 1 -Avoid 0 -WpTimeout 6000 -Waypoints $rail -ArmEnv $envs 2>&1 | Out-Host
    $rc = $LASTEXITCODE
    Write-Host ("WALK {0} done in {1:n1} min (nav_freeze exit {2})" -f $tag, ((Get-Date) - $t0).TotalMinutes, $rc)
    if ($rc -ne 0) { Write-Host "WALK $($tag): INVALID per nav_freeze - recorded, not a law result" -ForegroundColor Red }
    $row = Select-String -Path "logs_ap/nav_$tag.log" -Pattern '^\[Nav\] f14000 p=' | Select-Object -First 1
    if ($row -match 'p=\(([-\d.]+),[-\d.]+,([-\d.]+)\)') { $land = "$($Matches[1]),$($Matches[2])" } else { $land = '?' }
    Write-Host ("LANDING {0}: f14 000 ({1}){2}" -f $tag, $land,
        $(if ($Want) { if ($land -eq $Want) { '  -> MATCHED (evidence)' } else { '  -> NOT MATCHED (re-take)' } } else { '' }))
    return $land
}

if ($Phase -ne 'arm') { $ctrl = Run-Arm "rel_ctrl$Pair" 'TLS_NAV_WALL_HOLD=1;TLS_NAV_LOG_EVERY=1' } else { $ctrl = $Want }
if ($Phase -ne 'ctrl') {
    # -Extra carries further behavioural arms into the SAME string, so a new grade is one parameter and not a
    # new driver (5z 27cn 38: `-Extra 'TLS_NAV_HDG_AT_RELEASE=157'`).
    $armenv = "TLS_NAV_WALL_HOLD=1;TLS_NAV_WALL_FLIP=3;TLS_NAV_WALL_FLIP_HOLD=600;TLS_NAV_WALL_FLIP_RELEASE=$Release;TLS_NAV_LOG_EVERY=1"
    if ($Extra) { $armenv = $armenv + ';' + $Extra }
    Write-Host ("arm env: {0}" -f $armenv)
    $arm = Run-Arm "rel_arm$Pair" $armenv
    Write-Host ("PAIR $Pair landings: control $ctrl  arm $arm  -> " + $(if ($ctrl -eq $arm) { 'MATCHED (evidence)' } else { 'NOT MATCHED (re-take)' }))
}
Write-Host 'HOLD-RELEASE AB DONE'
