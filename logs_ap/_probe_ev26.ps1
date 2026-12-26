# logs_ap/_probe_ev26.ps1 - TARGETED NODE-ZERO GUARD (NO WHOLE RADAR SKIP): WHAT HAPPENS TO EVENT 403?
# (2026-12-26, session 48, phase 6 follow-up to ev25.)
#
# The broad TLS_RADAR_GUARD skipped all of radar_addBlipEntry and let fn_8053F114 run at f4 455, but
# EventMgr was still cleared at f4 460 and the sequence manager lost its sequence. This run uses the
# targeted guard in the existing Model::CalculateWorldMatrices case (0x8009A5A84/0x8009A5A8): skip a
# model only when its node-pointer array contains 0. It leaves radar_addBlipEntry running and tests
# whether the f4 460 teardown depends on the whole-function skip or not.
#
#   pwsh logs_ap/_probe_ev26.ps1 -Tag ev26
param(
    [string]$Tag = 'ev26',
    [int]$Frames = 4510,
    [string]$Poke = '81169244:8:1500-2400;8116C2A4:1:1500-2400'
)
$ErrorActionPreference = 'Stop'
Set-Location 'G:\Program\Project The Maybe(Not) Last Story'
$root = (Get-Location).Path

$cur = 'build\recomp\tls_runner.exe'
$h = (Get-FileHash $cur -Algorithm SHA256).Hash.Substring(0, 8)
if ($h -ne '5EF72B96') { Write-Host "FAIL: runner is $h" -ForegroundColor Red; exit 9 }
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
$env:TLS_NODE_ZERO_GUARD = '1'
$dumpFrames = '4437:4450:4455:4459:4460:4470:4500'
$env:TLS_MEM_DUMP_BIN   = "8181D220,300,$dumpFrames;8115F080,1E80,$dumpFrames;815C16C0,100,$dumpFrames;8087F540,8,$dumpFrames"
$env:TLS_DUMP_AT_PC     = '8053F114,8036F268,803A1B20,800D2494:r3:4:500:4437'

Write-Host "runner: $h  ARM: $Tag  RETICLE+NODE guards (no radar skip)"

(Get-Process -Id $PID).ProcessorAffinity = [IntPtr]0xFFF
$log = "logs_ap/nav_$Tag.log"
$t0 = Get-Date
& build\recomp\tls_runner.exe --window --minimized --frames $Frames *> $log
Write-Host ("{0} done in {1:n1} min (exit {2})" -f $Tag, ((Get-Date) - $t0).TotalMinutes, $LASTEXITCODE)

Select-String -Path $log -Pattern '^\[NodeZeroGuard\]' | Select-Object -First 10 | ForEach-Object { $_.Line }
Select-String -Path $log -Pattern '^\[DumpAtPc\] pc=0x(8053F114|8036F268|803A1B20|800D2494)' | Select-Object -First 10 | ForEach-Object { $_.Line }

$keep = Join-Path $root "logs_ap/keep/$Tag"
New-Item -ItemType Directory -Force -Path $keep | Out-Null
Get-ChildItem build\recomp\memdump_*.bin -ErrorAction SilentlyContinue | Copy-Item -Destination $keep -Force
Get-ChildItem build\recomp\atpc_*.bin -ErrorAction SilentlyContinue | Copy-Item -Destination $keep -Force
Write-Host "$Tag DONE"
