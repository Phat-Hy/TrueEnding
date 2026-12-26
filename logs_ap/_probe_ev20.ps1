# logs_ap/_probe_ev20.ps1 - IS THE 4-NODE MODEL LIST CYCLIC, AND WAS IT VALID BEFORE EVENT 403?
# (2026-12-26, session 48, phase 6 follow-up to ev19.)
#
# ev19: model 0x91D8D550 (magic "modl") has +0x48 = 0x91D8D730, an array of four node pointers
# (0x91D9B6E0, 0x91D9B770, 0x91D9B800, 0x91D9B8B0). fn_8009ADA4 loops node->+0x24 and recurses on
# node->+0x20. Dump the four node objects at f4 200 (pre-event), f4 437 and f4 455 to see whether
# their +0x20/+0x24 links already form a cycle before the event starts.
#
#   pwsh logs_ap/_probe_ev20.ps1 -Tag ev20
param(
    [string]$Tag = 'ev20',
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
$env:TLS_MEM_DUMP_BIN   = '91D9B000,2000,4200:4437:4455;91D8D550,2000,4200:4437:4455;8181D220,300,4200:4437:4455;815C16C0,C0,4200:4437:4455'

Write-Host "runner: $h  ARM: $Tag  GUARD=1"

(Get-Process -Id $PID).ProcessorAffinity = [IntPtr]0xFFF
$log = "logs_ap/nav_$Tag.log"
$t0 = Get-Date
& build\recomp\tls_runner.exe --window --minimized --frames $Frames *> $log
Write-Host ("{0} done in {1:n1} min (exit {2})" -f $Tag, ((Get-Date) - $t0).TotalMinutes, $LASTEXITCODE)

$keep = Join-Path $root "logs_ap/keep/$Tag"
New-Item -ItemType Directory -Force -Path $keep | Out-Null
Get-ChildItem build\recomp\memdump_*.bin -ErrorAction SilentlyContinue | Copy-Item -Destination $keep -Force
Write-Host "$Tag DONE"
