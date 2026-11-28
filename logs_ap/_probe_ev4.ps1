# logs_ap/_probe_ev4.ps1 - IS THE PORT'S EVENT MODULE ALIVE AFTER THE FIELD STOPS?
# (2026-11-28, session 47, roadmap phase 6.)
#
# ev2/ev3: the scenario walker is called 5 times around f4 208-f4 428 (container 0x17 through the pump, then
# container 0x4F at f4 368-4 428) and **never again through f9 000**; the phase stops at 10; A presses at
# f4 500/4 800/5 200/5 600/6 200/7 000/7 800 change nothing; event 403's assets load at f4 432.  So the field
# is suspended for an event the port does not complete.
#
# This run censuses the EVENT module instead: the virtual-method slots of the object whose vptr is the static
# 0x80793508 (vtable 0x80793510: 80510080, 8051CF7C, 8051CA78, 8051EC54, 8051EF24, 8051F13C, 8051FF60) plus
# the event-end function 0x8047F994 that earlier sessions saw run at f3 263.  If none of them runs after
# f4 432, the event is not executing at all; if some do, the census names the event's live entry.
#
#   pwsh logs_ap/_probe_ev4.ps1 -Tag ev4
param(
    [string]$Tag = 'ev4',
    [int]$Frames = 9000,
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
$env:TLS_DUMP_AT_PC     = '80510080,8051CF7C,8051CA78,8051EC54,8051EF24,8051F13C,8051FF60,8047F994:r3:40:32:4300'
$env:TLS_MEM_DUMP_BIN   = '81169244,4,4300:6000'

Write-Host "runner: $h  ARM: $Tag"
Write-Host "TLS_DUMP_AT_PC=$env:TLS_DUMP_AT_PC"

(Get-Process -Id $PID).ProcessorAffinity = [IntPtr]0xFFF
$log = "logs_ap/nav_$Tag.log"
$t0 = Get-Date
& build\recomp\tls_runner.exe --window --minimized --frames $Frames *> $log
Write-Host ("{0} done in {1:.1} min (exit {2})" -f $Tag, ((Get-Date) - $t0).TotalMinutes, $LASTEXITCODE)

foreach ($pc in '80510080', '8051CF7C', '8051CA78', '8051EC54', '8051EF24', '8051F13C', '8051FF60', '8047F994') {
    $n = @(Select-String -Path $log -Pattern "DumpAtPc\] pc=0x$pc").Count
    Write-Host ('{0}: {1} hit(s)' -f $pc, $n)
}
Write-Host '-- all DumpAtPc lines:'
Select-String -Path $log -Pattern 'DumpAtPc\] pc=' | Select-Object -First 10 | ForEach-Object { $_.Line }

$keep = Join-Path $root 'logs_ap/keep'
New-Item -ItemType Directory -Force -Path $keep | Out-Null
Get-ChildItem build\recomp\memdump_*.bin -ErrorAction SilentlyContinue | Copy-Item -Destination $keep -Force
Write-Host "$Tag DONE"
