# logs_ap/_probe_fork.ps1 - DOES PACING REACH THE f15 880 FORK? (2026-11-27, 5z 27cn 44).
#
# THE QUESTION. Three independent replays of drive6's own script - 82FDBDC8+fallback (nav_d6fb, 1.9 u),
# F077DAE1+aurora (nav_d6exact, 2.1 u) and the tree's AA57FE31+aurora (nav_mdraw1, 1.92 u) - leave drive6's
# trajectory at **f15 880** by 1.9-2.1 u and then diverge to the wall. The landing and the first ~1 380
# driven frames match to the digit, so the gap is a small rate difference accumulated after the nav takes
# over, not a different boot. §27cn 25/26 measured that `--fps` DOES reach the guest (`en14` differed in
# 171 of 2 100 boot frames; a 14-fps corridor arm parted at f19 220). This asks the narrow version: does a
# different pacing change the gap at f15 880?
#
# It is a short run by design: 17 000 frames reaches f15 880 with 1 100 frames of margin and still gives
# nav_freeze its 2 400 driven samples at cadence 1. If the gap moves, the pacing is a lever on the fork and
# the arm can be scanned; if it stays at ~1.9 u on every pace, the state is elsewhere and the fork is not
# the cap.
#
#   pwsh logs_ap/_probe_fork.ps1 -FpsList '14'
param(
    [string]$FpsList = '14',
    [int]$Frames = 17000,
    [string]$Prefix = 'fork'
)
$ErrorActionPreference = 'Stop'
Set-Location 'G:\Program\Project The Maybe(Not) Last Story'

$cur = 'build\recomp\tls_runner.exe'
$h = (Get-FileHash $cur -Algorithm SHA256).Hash.Substring(0, 8)
if ($h -ne 'AA57FE31') {
    Write-Host "FAIL: the tree's runner is $h, not AA57FE31" -ForegroundColor Red
    exit 9
}
Write-Host "runner: $h (AA57FE31, no swap)"

$sticks = '3900-5100:LUP,6600-7100:LRIGHT,7100-8800:LUP,10200-10700:LRIGHT,10700-12600:LUP,14000-14500:LRIGHT'

foreach ($fps in ($FpsList -split ',')) {
    $fps = [int]$fps.Trim()
    $tag = "$Prefix$fps"
    $t0 = Get-Date
    Write-Host ("=== fork probe: --fps {0} (tag {1}) ===" -f $fps, $tag)
    & pwsh -NoProfile -File tools/nav_auto.ps1 -Tag $tag -MenuOnly -Leg $sticks `
        -Target '574.7,-619.1' -From 14500 -Tol 14 -Frames $Frames -CorridorOff -Fps $fps `
        -Shots '14500' -ArmEnv 'TLS_NAV_LOG_EVERY=1' 2>&1 | Out-Host
    $rc = $LASTEXITCODE
    Write-Host ("FORK {0} done in {1:n1} min (nav_freeze exit {2})" -f $tag, ((Get-Date) - $t0).TotalMinutes, $rc)
    $log = "logs_ap/nav_$tag.log"
    if (Test-Path $log) {
        $row = Select-String -Path $log -Pattern '^\[Nav\] f14500 p=' | Select-Object -First 1
        if ($row -and $row.Line -match 'p=\(([-\d.]+),[-\d.]+,([-\d.]+)\)') {
            Write-Host ("  landing f14 500 ({0},{1}){2}" -f $Matches[1], $Matches[2],
                $(if ("$($Matches[1]),$($Matches[2])" -eq '3.6,21.1') { ' -> drive6 family' } else { ' -> NOT the family (VOID)' }))
        }
        & python logs_ap/_d6_cmp.py $log logs_ap/nav_drive6.log 1.9 2>&1 | Select-Object -First 4 | Out-Host
    }
}
Write-Host 'FORK PROBE DONE'
