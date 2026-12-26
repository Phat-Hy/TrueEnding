# logs_ap/_probe_ev16.ps1 - IS EVENT 403 STARVED BY THE 321K BLOCK BUDGET AFTER THE RETICLE GUARD?
# (2026-12-26, session 48, phase 6 follow-up to ev15.)
#
# ev14/ev15: with the zero-list guard on, the root node update is entered at f4 455 and then the
# frame-end PC is math_normalizeAngle inside a deep model/world call chain; event state stays 6.
# This run raises the per-frame block budget from f4 437 (TLS_BLOCKS_FROM) to 3,000,000 and asks
# whether fn_8053F114 / fn_80398704 get called and whether Event::Sequence leaves state 6.
#
#   pwsh logs_ap/_probe_ev16.ps1 -Tag ev16
param(
    [string]$Tag = 'ev16',
    [int]$Frames = 4800,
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
$env:TLS_BLOCKS_FROM    = '4437:3000000'
$dumpFrames = '4437:4440:4450:4460:4480:4500:4600:4700'
$env:TLS_MEM_DUMP_BIN   = "8181D220,300,$dumpFrames;815C16C0,C0,$dumpFrames;81169244,4,$dumpFrames"
$env:TLS_DUMP_AT_PC     = '8053F114,80398704,800D2494:r3:4:1000:4437'

Write-Host "runner: $h  ARM: $Tag  GUARD=1  BLOCKS_FROM=$env:TLS_BLOCKS_FROM"

(Get-Process -Id $PID).ProcessorAffinity = [IntPtr]0xFFF
$log = "logs_ap/nav_$Tag.log"
$t0 = Get-Date
& build\recomp\tls_runner.exe --window --minimized --frames $Frames *> $log
Write-Host ("{0} done in {1:n1} min (exit {2})" -f $Tag, ((Get-Date) - $t0).TotalMinutes, $LASTEXITCODE)

Select-String -Path $log -Pattern '^\[DumpAtPc\] pc=0x(800D2494|80398704|8053F114)' | Select-Object -First 20 | ForEach-Object { $_.Line }

$keep = Join-Path $root "logs_ap/keep/$Tag"
New-Item -ItemType Directory -Force -Path $keep | Out-Null
Get-ChildItem build\recomp\memdump_*.bin -ErrorAction SilentlyContinue | Copy-Item -Destination $keep -Force
Get-ChildItem build\recomp\atpc_*.bin -ErrorAction SilentlyContinue | Copy-Item -Destination $keep -Force
Write-Host "$Tag DONE"
