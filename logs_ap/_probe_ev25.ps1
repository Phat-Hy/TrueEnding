# logs_ap/_probe_ev25.ps1 - SIZE OF THE POST-EVENT atn_Model_updateMatrices LOOP (rn/loop count)
# (2026-12-26, session 48, phase 6 follow-up to ev23/ev24.)
#
# ev23/ev24: event 403 stays state 6 through f4 459, then EventMgr 0x8115F080 and the event object are
# cleared at f4 460 (not a state 10 transition); true sequence manager has no sequence and tasks 0;
# frame-end PC is fn_800910D4+0x9C at ~1.1 fps. fn_800910D4's loop counter is r6 (mtctr at 0x80091164).
# Probe 0x80091170 to read r6/r5 and 0x80091684 to capture the model object.
#
#   pwsh logs_ap/_probe_ev25.ps1 -Tag ev25
param(
    [string]$Tag = 'ev25',
    [int]$Frames = 4510,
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
$env:TLS_DUMP_AT_PC     = '80091170,80091684,800918EC:r3:4:10:4495'

Write-Host "runner: $h  ARM: $Tag  GUARDS on (radar from 4430)"

(Get-Process -Id $PID).ProcessorAffinity = [IntPtr]0xFFF
$log = "logs_ap/nav_$Tag.log"
$t0 = Get-Date
& build\recomp\tls_runner.exe --window --minimized --frames $Frames *> $log
Write-Host ("{0} done in {1:n1} min (exit {2})" -f $Tag, ((Get-Date) - $t0).TotalMinutes, $LASTEXITCODE)

Select-String -Path $log -Pattern '^\[DumpAtPc\] pc=0x(80091170|80091684|800918EC)' | Select-Object -First 15 | ForEach-Object { $_.Line }
Write-Host "$Tag DONE"
