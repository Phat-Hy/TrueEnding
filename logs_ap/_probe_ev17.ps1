# logs_ap/_probe_ev17.ps1 - WHAT OBJECT IS THE MODEL LOOP fn_8009ADA4 WALKING?
# (2026-12-26, session 48, phase 6 follow-up to ev15.)
#
# ev15/ev16: with the reticle guard on, the root node update enters fn_8009ADA4 (r5=0x815B4010)
# and never returns: math_normalizeAngle is called ~5,770 times in 20,000 blocks, and raising the
# budget to 3,000,000 blocks/frame still does not free fn_8053F114. Dump the object at r5 at the
# first block of fn_8009ADA4 (0x8009ADF0), so the node-tree fields can be read.
#
#   pwsh logs_ap/_probe_ev17.ps1 -Tag ev17
param(
    [string]$Tag = 'ev17',
    [int]$Frames = 4500,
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
$dumpFrames = '4437:4455:4500'
$env:TLS_MEM_DUMP_BIN   = "8181D220,300,$dumpFrames;815C16C0,C0,$dumpFrames;81169244,4,$dumpFrames"
# r5 at 0x8009ADF0 is the object passed as the model/target (ev15 trace: 0x815B4010)
$env:TLS_DUMP_AT_PC     = '8009ADF0:r5:200:1:4455'

Write-Host "runner: $h  ARM: $Tag  GUARD=1"

(Get-Process -Id $PID).ProcessorAffinity = [IntPtr]0xFFF
$log = "logs_ap/nav_$Tag.log"
$t0 = Get-Date
& build\recomp\tls_runner.exe --window --minimized --frames $Frames *> $log
Write-Host ("{0} done in {1:n1} min (exit {2})" -f $Tag, ((Get-Date) - $t0).TotalMinutes, $LASTEXITCODE)

Select-String -Path $log -Pattern '^\[DumpAtPc\] pc=0x8009ADF0' | Select-Object -First 3 | ForEach-Object { $_.Line }

$keep = Join-Path $root "logs_ap/keep/$Tag"
New-Item -ItemType Directory -Force -Path $keep | Out-Null
Get-ChildItem build\recomp\memdump_*.bin -ErrorAction SilentlyContinue | Copy-Item -Destination $keep -Force
Get-ChildItem build\recomp\atpc_*.bin -ErrorAction SilentlyContinue | Copy-Item -Destination $keep -Force
Write-Host "$Tag DONE"
