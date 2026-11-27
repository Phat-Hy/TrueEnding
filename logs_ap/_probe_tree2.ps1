# logs_ap/_probe_tree2.ps1 - WHAT IS AT 0x809EDD00, THE REGISTRY THE WALKER SEARCHES (2026-11-28, session 45).
#
# tree1 proved the gate causally: with slot 10 at step 0 and entry 10's script id swapped from 0x17 to
# 0xD5 (a loaded id), the walker dispatches 0x923E2410 for eid 13 in every pass, beside entry 129's own
# dispatch of the same container. So "is this script id loaded" is the gate. state+0x80 and +0x84 both
# read 0x809EDD00 at f1 361 and at f2 133, so this run dumps that region at three frames to show the
# node layout (the walker searches node+0xC as the key and follows +0/+4 as children) and whether it is
# static.
#
#   pwsh logs_ap/_probe_tree2.ps1 -Tag tree2
param(
    [string]$Tag = 'tree2',
    [int]$Frames = 3400
)
$ErrorActionPreference = 'Stop'
Set-Location 'G:\Program\Project The Maybe(Not) Last Story'
$root = (Get-Location).Path

$cur = 'build\recomp\tls_runner.exe'
$h = (Get-FileHash $cur -Algorithm SHA256).Hash.Substring(0, 8)
if ($h -ne 'AA57FE31') { Write-Host "FAIL: runner is $h" -ForegroundColor Red; exit 9 }
if (@(Get-Process tls_runner -ErrorAction SilentlyContinue).Count) { Write-Host 'FAIL: runner alive' -ForegroundColor Red; exit 8 }

Get-ChildItem Env: | Where-Object { $_.Name -like 'TLS_*' } | ForEach-Object { Remove-Item "Env:\$($_.Name)" -ErrorAction SilentlyContinue }

$saveDir = Join-Path $root 'SaveData\title\00010000\534c5345\data'
Remove-Item (Join-Path $saveDir 'savedata.dat'), (Join-Path $saveDir 'banner.bin'),
             (Join-Path $root 'SaveData\tmp\savedata.dat') -Force -ErrorAction SilentlyContinue

$menu8 = '600-612:A,900-912:A,1200-1212:A,1440-1452:UP,1500-1512:A,1600-1612:A,1700-1712:A,1800-1812:A'
$env:TLS_INPUT_SCRIPT   = $menu8
$env:TLS_AURORA         = '1'
$env:TLS_AURORA_PUBLISH = '1'
$env:TLS_MEM_DUMP_BIN   = '809EDD00,200,1361:1600:2500:3300'

Write-Host "runner: $h  ARM: $Tag"
(Get-Process -Id $PID).ProcessorAffinity = [IntPtr]0xFFF
$log = "logs_ap/nav_$Tag.log"
$t0 = Get-Date
& build\recomp\tls_runner.exe --window --minimized --frames $Frames *> $log
Write-Host ("{0} done in {1:n1} min (exit {2})" -f $Tag, ((Get-Date) - $t0).TotalMinutes, $LASTEXITCODE)
Select-String -Path $log -Pattern '\[MemDumpBin\]' | ForEach-Object { $_.Line }
Write-Host "$Tag DONE"
