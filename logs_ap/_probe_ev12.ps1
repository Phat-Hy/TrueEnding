# logs_ap/_probe_ev12.ps1 - WHAT IS AT THE RECORD'S OTHER LIST POINTER 0x9292A360?
# (2026-11-28, session 48, roadmap phase 6 - follow-up to ev11.)
#
# ev11 watched 0x80D2D084 (record 0x80D2D068 + 0x1C) and saw the normal per-frame cycle:
#   0x91D9AA40 -> 0x9292A360  at block 0x8009D9B0 (atn_Model_drawMeshNode+0x424)
#   0x9292A360 -> 0x91D9AA40  at block 0x8009DA40 (atn_Model_drawMeshNode+0x4B4)
# At f4 437 the second write became 0 instead of 0x91D9AA40 (and the field/build state survives).
# The list at 0x91D9AA40 is a valid GXSetArray list with a 0xFF sentinel (ev10).  The other
# pointer, 0x9292A360, is the one that is new here: dump it at the same frames.  If it is the
# unterminated list ev9 walked, this is the other half of the bug.
#
#   pwsh logs_ap/_probe_ev12.ps1 -Tag ev12
param(
    [string]$Tag = 'ev12',
    [int]$Frames = 4550,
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
$env:TLS_MEM_DUMP_BIN   = '9292A000,2000,4200:4428:4432:4435:4437:4438:4440:4500;80D2D068,4C,4200:4428:4432:4435:4437:4438:4440:4500;8181D220,300,4200:4428:4432:4435:4437:4438:4440:4500;815C16C0,C0,4200:4428:4432:4435:4437:4438:4440:4500'

Write-Host "runner: $h  ARM: $Tag"
Write-Host "TLS_MEM_DUMP_BIN=$env:TLS_MEM_DUMP_BIN"

(Get-Process -Id $PID).ProcessorAffinity = [IntPtr]0xFFF
$log = "logs_ap/nav_$Tag.log"
$t0 = Get-Date
& build\recomp\tls_runner.exe --window --minimized --frames $Frames *> $log
Write-Host ("{0} done in {1:n1} min (exit {2})" -f $Tag, ((Get-Date) - $t0).TotalMinutes, $LASTEXITCODE)

$keep = Join-Path $root "logs_ap/keep/$Tag"
New-Item -ItemType Directory -Force -Path $keep | Out-Null
Get-ChildItem build\recomp\memdump_*.bin -ErrorAction SilentlyContinue | Copy-Item -Destination $keep -Force
Write-Host "$Tag DONE"
