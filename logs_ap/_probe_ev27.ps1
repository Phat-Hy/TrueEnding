# logs_ap/_probe_ev27.ps1 - WHERE DOES THE ZERO IN RETICLE RECORD 0x80D2D084 COME FROM?
# (2026-12-26, session 48, goal round 1, phase 6.)
#
# The zero is written to record 0x80D2D068 +0x1C at f4 437. The builder's record copy is
# 0x8009DB38 (visible path, 0x8009DAFC block) / 0x8009DC44 (not-visible path, 0x8009DBB0 block),
# storing stack 0x64 which was set from r31 at 0x8009D97C. r31 is either *(r28+0x54) (mode >= 2)
# or the return of fn_8047614C(*(r24+8), *(r25+4)) (mode < 2). Log first-record sources for frames
# 4436-4439 with TLS_RETICLE_SOURCE_TRACE=4436 and watch the record word at the same frames.
#
#   pwsh logs_ap/_probe_ev27.ps1 -Tag ev27
param(
    [string]$Tag = 'ev27',
    [int]$Frames = 4440,
    [string]$Poke = '81169244:8:1500-2400;8116C2A4:1:1500-2400'
)
$ErrorActionPreference = 'Stop'
Set-Location 'G:\Program\Project The Maybe(Not) Last Story'
$root = (Get-Location).Path

$cur = 'build\recomp\tls_runner.exe'
$h = (Get-FileHash $cur -Algorithm SHA256).Hash.Substring(0, 8)
if ($h -ne '36B94D18') { Write-Host "FAIL: runner is $h" -ForegroundColor Red; exit 9 }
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
$env:TLS_RETICLE_SOURCE_TRACE = '4436'
$env:TLS_WATCH_ADDR = '80D2D084'
$env:TLS_WATCH_FROM = '4436'
$env:TLS_WATCH_TO = '4439'

Write-Host "runner: $h  ARM: $Tag  RETICLE+NODE guards; source trace from 4436"

(Get-Process -Id $PID).ProcessorAffinity = [IntPtr]0xFFF
$log = "logs_ap/nav_$Tag.log"
$t0 = Get-Date
& build\recomp\tls_runner.exe --window --minimized --frames $Frames *> $log
Write-Host ("{0} done in {1:n1} min (exit {2})" -f $Tag, ((Get-Date) - $t0).TotalMinutes, $LASTEXITCODE)

Select-String -Path $log -Pattern '^\[ReticleSource\]' | Select-Object -First 20 | ForEach-Object { $_.Line }
Select-String -Path $log -Pattern 'WATCH 0x80D2D084' | Select-Object -First 12 | ForEach-Object { $_.Line }
Write-Host "$Tag DONE"
