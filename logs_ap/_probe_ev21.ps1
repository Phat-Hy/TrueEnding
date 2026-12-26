# logs_ap/_probe_ev21.ps1 - WHO ZEROES THE MODEL NODE ARRAY SLOTS AT EVENT 403'S START?
# (2026-12-26, session 48, phase 6 follow-up to ev20.)
#
# ev20: model 0x91D8D550's node array 0x91D8D730 has 96 node pointers at f4 200; at f4 437 only
# every other group of four remains (entries 0-3, 8-11, ...; 4-7, 12-15, ... are 0), while the node
# objects themselves still exist. Links point into the zeroed slots (node3 child=4, node1 next=0x11).
# Watch node array[4..7] from f4 000 to f4 438 to catch the writer.
#
#   pwsh logs_ap/_probe_ev21.ps1 -Tag ev21
param(
    [string]$Tag = 'ev21',
    [int]$Frames = 4440,
    [string]$Poke = '81169244:8:1500-2400;8116C2A4:1:1500-2400'
)
$ErrorActionPreference = 'Stop'
Set-Location 'G:\Program\Project The Maybe(Not) Last Story'
$root = (Get-Location).Path

$cur = 'build\recomp\tls_runner.exe'
$h = (Get-FileHash $cur -Algorithm SHA256).Hash.Substring(0, 8)
if ($h -ne 'DE8EF2D7') { Write-Host "FAIL: runner is $h" -ForegroundColor Red; exit 9 }
if (@(Get-Process tls_runner -ErrorAction SilentlyContinue).Count) { Write-Host 'FAIL: runner alive' -ForegroundColor Red; exit 8 }

Get-ChildItem Env: | Where-Object { $_.Name -like 'TLS_*' } | ForEach-Object { Remove-Item "Env:\$($_.Name)" -ErrorAction SilentlyContinue }
Get-ChildItem build\recomp\atpc_*.bin -ErrorAction SilentlyContinue | Remove-Item -Force
Get-ChildItem build\recomp\memdump_*.bin -ErrorAction SilentlyContinue | Remove-Item -Force

$saveDir = Join-Path $root 'SaveData\title\00010000\534c5345\data'
Remove-Item (Join-Path $saveDir 'savedata.dat'), (Join-Path $saveDir 'banner.bin'),
             (Join-Path $root 'SaveData\tmp\savedata.dat') -Force -ErrorAction SilentlyContinue

$menu8 = '600-612:A,900-912:A,1200-1212:A,1440-1452:UP,1500-1512:A,1600-1612:A,1700-1712:A,1800-1812:A'
$env:TLS_INPUT_SCRIPT   = $menu8
$env:TLS_AURORA         = '1'
$env:TLS_AURORA_PUBLISH = '1'
$env:TLS_POKE           = $Poke
$env:TLS_RETICLE_ZERO_GUARD = '1'
$env:TLS_WATCH_ADDR     = '91D8D740,91D8D744,91D8D748,91D8D74C'
$env:TLS_WATCH_FROM     = '4000'
$env:TLS_WATCH_TO       = '4438'

Write-Host "runner: $h  ARM: $Tag  GUARD=1  WATCH=node array[4..7]"

(Get-Process -Id $PID).ProcessorAffinity = [IntPtr]0xFFF
$log = "logs_ap/nav_$Tag.log"
$t0 = Get-Date
& build\recomp\tls_runner.exe --window --minimized --frames $Frames *> $log
Write-Host ("{0} done in {1:n1} min (exit {2})" -f $Tag, ((Get-Date) - $t0).TotalMinutes, $LASTEXITCODE)

Select-String -Path $log -Pattern '^\[Runner\] WATCH 0x91D8D7' | Select-Object -First 40 | ForEach-Object { $_.Line }
Write-Host "$Tag DONE"
