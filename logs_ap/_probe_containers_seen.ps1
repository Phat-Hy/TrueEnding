# logs_ap/_probe_containers_seen.ps1 - WHICH SCRIPT CONTAINERS DOES THE FIELD ACTUALLY DISPATCH? (2026-11-28).
#
# WHY.  armed1 corrected a reading that mattered: the scenario COMMAND DISPATCHER fn_8039CF8C runs every
# frame from f1 420 (61 hits, one per frame), and at f1 761 it is handed **0x923E2410** -- the field's own
# script container -- plus 0x923E02AC and 0x923E0ACC. So the scenario system is LIVE in the field, and the
# walker (fn_80399148) simply never matches a PC probe at its ENTRY even though it is the caller
# (`lr = 0x803996E0`, inside it): the hook is a BLOCK dispatch, not a function entry.
#
# That turns 5z 27cn 53's question into a census: the four command-2 records live in containers
# 0x923CA5E0 (id 0x17), 0x923CE610 (0x4F) and 0x923D7388 (0x6F). Does the field EVER hand one of those to
# the dispatcher? The dispatcher's second argument is the container, so `TLS_DUMP_AT_PC` at fn_8039CF8C on
# **r4** collects the set, sampled every 30th frame so 2 000 hits cover the whole run rather than 300 frames.
#
# Read: distinct r4 values, and whether any is an op-2 container.
#
#   pwsh logs_ap/_probe_containers_seen.ps1 -Tag seen1
param(
    [string]$Tag = 'seen1',
    [int]$Frames = 14000
)
$ErrorActionPreference = 'Stop'
Set-Location 'G:\Program\Project The Maybe(Not) Last Story'
$root = (Get-Location).Path

$cur = 'build\recomp\tls_runner.exe'
$h = (Get-FileHash $cur -Algorithm SHA256).Hash.Substring(0, 8)
if ($h -ne 'AA57FE31') { Write-Host "FAIL: runner is $h" -ForegroundColor Red; exit 9 }
if (@(Get-Process tls_runner -ErrorAction SilentlyContinue).Count) { Write-Host 'FAIL: runner alive' -ForegroundColor Red; exit 8 }

Get-ChildItem Env: | Where-Object { $_.Name -like 'TLS_*' } | ForEach-Object { Remove-Item "Env:\$($_.Name)" -ErrorAction SilentlyContinue }
Get-ChildItem build\recomp\atpc_*.bin -ErrorAction SilentlyContinue | Remove-Item -Force

$saveDir = Join-Path $root 'SaveData\title\00010000\534c5345\data'
Remove-Item (Join-Path $saveDir 'savedata.dat'), (Join-Path $saveDir 'banner.bin'),
             (Join-Path $root 'SaveData\tmp\savedata.dat') -Force -ErrorAction SilentlyContinue

$menu8 = '600-612:A,900-912:A,1200-1212:A,1440-1452:UP,1500-1512:A,1600-1612:A,1700-1712:A,1800-1812:A'
$env:TLS_INPUT_SCRIPT      = $menu8
$env:TLS_SHOT_GUEST        = '1'
$env:TLS_SHOT_FRAMES       = '6000,10000'
$env:TLS_AURORA            = '1'
$env:TLS_AURORA_PUBLISH    = '1'
$env:TLS_DUMP_AT_PC        = '8039CF8C:r4:4:2000:0'
$env:TLS_DUMP_AT_PC_EVERY  = '30'

Write-Host "runner: $h  ARM: $Tag"
Write-Host "TLS_DUMP_AT_PC=$env:TLS_DUMP_AT_PC  EVERY=$env:TLS_DUMP_AT_PC_EVERY"

(Get-Process -Id $PID).ProcessorAffinity = [IntPtr]0xFFF
$log = "logs_ap/nav_$Tag.log"
$t0 = Get-Date
& build\recomp\tls_runner.exe --window --minimized --frames $Frames *> $log
Write-Host ("SEEN {0} done in {1:n1} min (exit {2})" -f $Tag, ((Get-Date) - $t0).TotalMinutes, $LASTEXITCODE)

& python logs_ap\_seen_containers.py 2>&1 | Out-Host
Write-Host 'SEEN DONE'
