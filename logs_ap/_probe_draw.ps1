# logs_ap/_probe_draw.ps1 - A DRAW OF THE MENUONLY FAMILY, READ AT ONE FRAME (2026-11-27, 5z 27cn 43/44).
#
# WHY A DRAW. §27cn 43 closed the last PLACE: drive6's own line and its hand-back point are occupied by 107
# logs and the walk from there is 60 or 240 in every one. Every stick shape, every target shape and every
# place is now measured, so the only thing left is the STATE AT THE STEP - and the one family that has ever
# produced it is the MenuOnly family (drive6, leg9, leg9e: 3 crossings in ~100 runs). A draw is not a
# reproduction: the drive6 replay diverges at f15 880 on every binary (§27cn 23-24), so this samples the
# family and carries `TLS_NAV_LOG_EVERY=1` so that a lucky draw can be read at ONE frame rather than
# inferred from a 60-frame average (§27cn 26: the crossing is decided inside a 60-frame window).
#
# THE ARM, and it is drive6's exactly:
#   * the 14-entry script = the 8 entry presses + the six stick windows (the 20-entry prefix MINUS the five
#     cover-spot `A` presses) - `-MenuOnly` plus `-Leg`, so the run's own banner names it;
#   * `TLS_NAV=574.7,-619.1,14500,14` (single target, the barrier - the recorded law, no rail);
#   * `TLS_NAV_PROGRESS=1` (nav_auto's default);
#   * the LEGACY law (`-CorridorOff`) - the corridor law is two sessions younger than drive6;
#   * `TLS_NAV_LOG_EVERY=1` through `-ArmEnv` (the only way it can be armed; it is scrub-listed everywhere).
#
# THE LANDING. This family's f14 000 has no row (TLS_NAV starts at 14 500); its landing is **f14 500 =
# `(3.6,21.1)`** (drive6's own first row). A draw whose f14 500 is not that is a DIFFERENT family and is
# recorded as VOID, not as a failed draw - the same rule §27cn 43's void draw earned.
#
#   pwsh logs_ap/_probe_draw.ps1 -Tag mdraw1 -Frames 21000
#   pwsh logs_ap/_probe_draw.ps1 -Tag rdraw1 -Family rail      # leg9e's arm: 8 presses + the 9-leg rail
param(
    [string]$Tag = 'mdraw1',
    [int]$Frames = 21000,
    [string]$Shots = '14500,20000',
    # 'drive6' = drive6's own script and arming (no rail, from 14500, the six stick windows);
    # 'rail'   = leg9e's arm (8 presses, NO sticks, the 9-leg corridor rail, from 14000, fps 16).
    [ValidateSet('drive6', 'rail')][string]$Family = 'drive6',
    # An EXTRA env for the child (`NAME=VALUE;...`). It must go through -ArmEnv: `nav_auto` sets its own
    # TLS_DUMP_AT_PC (the map-transition probe) before calling shot_arm, so an inherited value is
    # overwritten - which is how the first walking-frame facing dump produced 0 files.
    [string]$Extra = ''
)
$ErrorActionPreference = 'Stop'
Set-Location 'G:\Program\Project The Maybe(Not) Last Story'

$cur = 'build\recomp\tls_runner.exe'
$h = (Get-FileHash $cur -Algorithm SHA256).Hash.Substring(0, 8)
if ($h -ne 'AA57FE31') {
    Write-Host "FAIL: the tree's runner is $h, not AA57FE31 - a draw on a different binary is not this session's" -ForegroundColor Red
    exit 9
}
Write-Host "runner: $h (AA57FE31, the tree's, no swap)"

# drive6's six stick windows. `-MenuOnly` supplies the 8 entry presses; `-Leg` appends these.
$sticks = '3900-5100:LUP,6600-7100:LRIGHT,7100-8800:LUP,10200-10700:LRIGHT,10700-12600:LUP,14000-14500:LRIGHT'
# leg9e's 9-leg corridor rail (the family with 3 of the 4 recorded arrivals).
$rail = '170,-482,25;160,-545,18;163,-556,10;186,-585,15;224,-599,20;250,-642,20;330,-640,25;430,-630,25;574.7,-619.1'

$armEnv = 'TLS_NAV_LOG_EVERY=1'
if ($Extra) { $armEnv = "$armEnv;$Extra" }
$navArgs = @('-Tag', $Tag, '-MenuOnly', '-Target', '574.7,-619.1', '-CorridorOff',
             '-Shots', $Shots, '-ArmEnv', $armEnv, '-Frames', "$Frames")
if ($Family -eq 'drive6') {
    $navArgs += @('-Leg', $sticks, '-From', '14500', '-Tol', '14')
    $want = '3.6,21.1'; $landFrame = 14500; $landTag = 'drive6 family'
} else {
    $navArgs += @('-From', '14000', '-Tol', '14', '-Waypoints', $rail, '-WpTimeout', '6000', '-Cycle', '1', '-Avoid', '0', '-Fps', '16')
    $want = '-35.9,-40.2'; $landFrame = 14000; $landTag = 'leg9e rail family'
}

$t0 = Get-Date
& pwsh -NoProfile -File tools/nav_auto.ps1 @navArgs 2>&1 | Out-Host
$rc = $LASTEXITCODE
Write-Host ("DRAW {0} done in {1:n1} min (nav_freeze exit {2})" -f $Tag, ((Get-Date) - $t0).TotalMinutes, $rc)
if ($rc -ne 0) { Write-Host "DRAW $($Tag): INVALID per nav_freeze - recorded, not a field result" -ForegroundColor Red }

$log = "logs_ap/nav_$Tag.log"
$row = Select-String -Path $log -Pattern "^\[Nav\] f$landFrame p=" | Select-Object -First 1
$land = '?'
if ($row -and $row.Line -match 'p=\(([-\d.]+),[-\d.]+,([-\d.]+)\)') { $land = "$($Matches[1]),$($Matches[2])" }
Write-Host ("LANDING {0}: f{1:n0} ({2}){3}" -f $Tag, $landFrame, $land,
    $(if ($land -eq $want) { "  -> $landTag (read the draw)" } else { "  -> NOT $landTag (VOID, re-take)" }))

# The draw's own summary: closest passage (186,-585), closest corridor (250,-642), end, rows.
& python logs_ap\_wall_arms.py $log 2>&1 | Select-Object -Last 4
Write-Host 'DRAW DONE'
