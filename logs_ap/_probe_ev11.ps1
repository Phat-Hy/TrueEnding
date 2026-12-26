# logs_ap/_probe_ev11.ps1 - WHO CHANGES THE BAD RETICLE RECORD'S LIST POINTER IN FLIGHT?
# (2026-11-28, session 48, roadmap phase 6 - follow-up to ev9/ev10.)
#
# ev10 showed record 0x80D2D068 has +0x1C = 0x91D9AA40 at frame start and that address
# holds a VALID GXSetArray list (9/10/11/13 & 0xff) at f4 200, 4 428, 4 430, 4 432, 4 435,
# 4 437 -- all sampled at the START of the host frame.  Yet ev9, later in host frame 4 437,
# had the same record consume {0, 0x98000000, 0}, {0, 0xFF000000, 0}, ... and never hit 0xFF.
# So a store inside frame 4 437 (or a different list address) must be considered.  The watch
# catches any store to the record's +0x1C word (0x80D2D084) and to the list head itself
# (0x91D9AA40), plus two later frames show the post-stall values.
#
#   pwsh logs_ap/_probe_ev11.ps1 -Tag ev11
param(
    [string]$Tag = 'ev11',
    [int]$Frames = 4720,
    [string]$Poke = '81169244:8:1500-2400;8116C2A4:1:1500-2400'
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
Get-ChildItem build\recomp\memdump_*.bin -ErrorAction SilentlyContinue | Remove-Item -Force

$saveDir = Join-Path $root 'SaveData\title\00010000\534c5345\data'
Remove-Item (Join-Path $saveDir 'savedata.dat'), (Join-Path $saveDir 'banner.bin'),
             (Join-Path $root 'SaveData\tmp\savedata.dat') -Force -ErrorAction SilentlyContinue

$menu8 = '600-612:A,900-912:A,1200-1212:A,1440-1452:UP,1500-1512:A,1600-1612:A,1700-1712:A,1800-1812:A'
$env:TLS_INPUT_SCRIPT   = $menu8
$env:TLS_AURORA         = '1'
$env:TLS_AURORA_PUBLISH = '1'
$env:TLS_POKE           = $Poke
# record 0x80D2D068+0x1C and the head of the list it points at
$env:TLS_WATCH_ADDR     = '80D2D084,91D9AA40,91D9AA70'
$env:TLS_WATCH_FROM     = '4415'
$env:TLS_WATCH_TO       = '4700'
$env:TLS_MEM_DUMP_BIN   = '91D9A000,2000,4432:4435:4437:4438:4440:4500:4600:4700;80D2D068,4C,4432:4435:4437:4438:4440:4500:4600:4700;8181D220,300,4432:4435:4437:4438:4440:4500:4600:4700;815C16C0,C0,4432:4435:4437:4438:4440:4500:4600:4700'

Write-Host "runner: $h  ARM: $Tag"
Write-Host "TLS_WATCH_ADDR=$env:TLS_WATCH_ADDR"

(Get-Process -Id $PID).ProcessorAffinity = [IntPtr]0xFFF
$log = "logs_ap/nav_$Tag.log"
$t0 = Get-Date
& build\recomp\tls_runner.exe --window --minimized --frames $Frames *> $log
Write-Host ("{0} done in {1:n1} min (exit {2})" -f $Tag, ((Get-Date) - $t0).TotalMinutes, $LASTEXITCODE)

Select-String -Path $log -Pattern '\[Runner\] WATCH ' | Select-Object -First 80 | ForEach-Object { $_.Line }

$keep = Join-Path $root "logs_ap/keep/$Tag"
New-Item -ItemType Directory -Force -Path $keep | Out-Null
Get-ChildItem build\recomp\memdump_*.bin -ErrorAction SilentlyContinue | Copy-Item -Destination $keep -Force
Write-Host "$Tag DONE"
