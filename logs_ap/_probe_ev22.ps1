# logs_ap/_probe_ev22.ps1 - DOES SKIPPING THE STALE RADAR NODE WALK LET EVENT 403 ADVANCE?
# (2026-12-26, session 48, phase 6 follow-up to ev15-ev21.)
#
# ev21: the field model's node array (0x91D8D730) is overwritten at f4 435 by the character-texture
# cache bake, and the next root update enters radar_addBlipEntry (0x800902C0) -> fn_8009A5A8 ->
# fn_8009ADA4, which loops on the overwritten node pointers. Runner 82819FBD adds TLS_RADAR_GUARD=<from>
# which returns early from radar_addBlipEntry from that frame. This run turns on both guards and follows
# Event::Sequence, the field cursor, the phase and the transition PCs.
#
#   pwsh logs_ap/_probe_ev22.ps1 -Tag ev22
param(
    [string]$Tag = 'ev22',
    [int]$Frames = 10200,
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
$dumpFrames = '4437:4500:5000:6000:7000:8000:9000:10000'
$env:TLS_MEM_DUMP_BIN   = "8181D220,300,$dumpFrames;815C16C0,C0,$dumpFrames;81169244,4,$dumpFrames;8115F080,1E80,$dumpFrames"
$env:TLS_DUMP_AT_PC     = '8053F114,8036F268,803A1B20:r3:4:3000:4437'

Write-Host "runner: $h  ARM: $Tag  GUARDS on (radar from 4430)"

(Get-Process -Id $PID).ProcessorAffinity = [IntPtr]0xFFF
$log = "logs_ap/nav_$Tag.log"
$t0 = Get-Date
& build\recomp\tls_runner.exe --window --minimized --frames $Frames *> $log
Write-Host ("{0} done in {1:n1} min (exit {2})" -f $Tag, ((Get-Date) - $t0).TotalMinutes, $LASTEXITCODE)

Select-String -Path $log -Pattern '^\[RadarGuard\]' | Select-Object -First 5 | ForEach-Object { $_.Line }
Select-String -Path $log -Pattern '^\[DumpAtPc\] pc=0x(8053F114|8036F268|803A1B20)' | Select-Object -First 15 | ForEach-Object { $_.Line }

$keep = Join-Path $root "logs_ap/keep/$Tag"
New-Item -ItemType Directory -Force -Path $keep | Out-Null
Get-ChildItem build\recomp\memdump_*.bin -ErrorAction SilentlyContinue | Copy-Item -Destination $keep -Force
Get-ChildItem build\recomp\atpc_*.bin -ErrorAction SilentlyContinue | Copy-Item -Destination $keep -Force
Write-Host "$Tag DONE"
