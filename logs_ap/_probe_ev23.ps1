# logs_ap/_probe_ev23.ps1 - WHAT HAPPENS TO EVENT 403 AND THE EVENT/SEQUENCE MANAGERS AT f4 455-4 500?
# (2026-12-26, session 48, phase 6 follow-up to ev22.)
#
# ev22: with TLS_RETICLE_ZERO_GUARD=1 and TLS_RADAR_GUARD=4430, Event::Sequence update fn_8053F114 runs
# at f4 455; by f4 500 the old EventMgr 0x8115F080 reads +0x64=0/+0x68=0 and the sequence manager has no
# current sequence, while the main thread sits in fn_800910D4+0x9C (atn_Model_updateMatrices) at ~1.4 fps.
# Dump the event object, EventMgr, and both globals at eight frames around that transition.
#
#   pwsh logs_ap/_probe_ev23.ps1 -Tag ev23
param(
    [string]$Tag = 'ev23',
    [int]$Frames = 4520,
    [string]$Poke = '81169244:8:1500-2400;8116C2A4:1:1500-2400'
)
$ErrorActionPreference = 'Stop'
Set-Location 'G:\Program\Project The Maybe(Not) Last Story'
$root = (Get-Location).Path

$cur = 'build\recomp\tls_runner.exe'
$h = (Get-FileHash $cur -Algorithm SHA256).Hash.Substring(0, 8)
if ($h -ne '82819FBD') { Write-Host "FAIL: runner is $h" -ForegroundColor Red; exit 9 }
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
$env:TLS_RADAR_GUARD    = '4430'
$dumpFrames = '4437:4450:4455:4460:4470:4480:4490:4500'
$env:TLS_MEM_DUMP_BIN   = "8181D220,300,$dumpFrames;8115F080,1E80,$dumpFrames;8087F540,8,$dumpFrames;8087EE90,8,$dumpFrames"
$env:TLS_DUMP_AT_PC     = '8053F114,8036F268,803A1B20:r3:4:1000:4437'

Write-Host "runner: $h  ARM: $Tag  GUARDS on (radar from 4430)"

(Get-Process -Id $PID).ProcessorAffinity = [IntPtr]0xFFF
$log = "logs_ap/nav_$Tag.log"
$t0 = Get-Date
& build\recomp\tls_runner.exe --window --minimized --frames $Frames *> $log
Write-Host ("{0} done in {1:n1} min (exit {2})" -f $Tag, ((Get-Date) - $t0).TotalMinutes, $LASTEXITCODE)

Select-String -Path $log -Pattern '^\[DumpAtPc\] pc=0x(8053F114|8036F268|803A1B20)' | Select-Object -First 10 | ForEach-Object { $_.Line }

$keep = Join-Path $root "logs_ap/keep/$Tag"
New-Item -ItemType Directory -Force -Path $keep | Out-Null
Get-ChildItem build\recomp\memdump_*.bin -ErrorAction SilentlyContinue | Copy-Item -Destination $keep -Force
Get-ChildItem build\recomp\atpc_*.bin -ErrorAction SilentlyContinue | Copy-Item -Destination $keep -Force
Write-Host "$Tag DONE"
