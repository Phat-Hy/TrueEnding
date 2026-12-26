# logs_ap/_probe_ev30.ps1 - WHICH EVENT-403 COMPONENT MAKES fn_80540120 RETURN 0 AT f4 455?
# (2026-12-26, session 48, goal round 1, phase 6.)
#
# ev29: the return point 0x8054064C is reached at f4 455 with r3=0 and lr=0x805401B0, i.e. the
# "both fn_800128FC and fn_8013655C are nonzero" branch in the event+0x164 component loop
# returns 0. Log each component pointer at 0x8054017C and the fn_8013655C result at 0x805401B0.
#
#   pwsh logs_ap/_probe_ev30.ps1 -Tag ev30
param(
    [string]$Tag = 'ev30',
    [int]$Frames = 4457,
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
$env:TLS_DUMP_AT_PC = '8054017C,805401B0,8054064C:r3:0x40:40:4450'

Write-Host "runner: $h  ARM: $Tag  RETICLE+NODE guards; component probes 4450+"

(Get-Process -Id $PID).ProcessorAffinity = [IntPtr]0xFFF
$log = "logs_ap/nav_$Tag.log"
$t0 = Get-Date
& build\recomp\tls_runner.exe --window --minimized --frames $Frames *> $log
Write-Host ("{0} done in {1:n1} min (exit {2})" -f $Tag, ((Get-Date) - $t0).TotalMinutes, $LASTEXITCODE)

Select-String -Path $log -Pattern '^\[DumpAtPc\] pc=0x(8054017C|805401B0|8054064C)' | Select-Object -First 30 | ForEach-Object { $_.Line }
Write-Host "$Tag DONE"
