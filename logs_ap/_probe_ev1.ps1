# logs_ap/_probe_ev1.ps1 - PHASE 6, SECOND HALF: does the PORT ever run the event script's transition op?
# (2026-11-28, session 47, roadmap phase 6.)
#
# The console's stepper is not the scene's script (5z 27cn 63: all five op-4 containers closed in all three
# savestates) - it is a VIRTUAL METHOD of a task-like object whose vptr is the static 0x80793508, whose vtable
# slot 9 (0x80793534) is fn_8051F7D4, and whose body forwards through fn_8052009C into
# world_updateMapTransition (0x8036F268).  So on the console the EVENT side drives the transition.
#
# This run asks the port: does fn_8051F7D4 (or its helper) ever run, and where does the phase go?
#   * TLS_DUMP_AT_PC on 0x8051F7D4 + 0x8052009C, both bctr/direct entries, from f2 000
#   * the phase var1(1000) at 81169244 over eight frames, to see whether it moves past 9 at all
#   * TLS_RES_LOAD_PROBE names the event resources when they arrive (event 403 at ~f4 432 in earlier runs)
#
#   pwsh logs_ap/_probe_ev1.ps1 -Tag ev1
param(
    [string]$Tag = 'ev1',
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
$env:TLS_RES_LOAD_PROBE = '1'
$env:TLS_DUMP_AT_PC     = '8051F7D4,8052009C:r3:40:12:2000'
$env:TLS_MEM_DUMP_BIN   = '81169244,4,2000:3000:4000:5000:6000:7000:8000:8600'

Write-Host "runner: $h  ARM: $Tag"
Write-Host "TLS_DUMP_AT_PC=$env:TLS_DUMP_AT_PC"

(Get-Process -Id $PID).ProcessorAffinity = [IntPtr]0xFFF
$log = "logs_ap/nav_$Tag.log"
$t0 = Get-Date
& build\recomp\tls_runner.exe --window --minimized --frames $Frames *> $log
Write-Host ("{0} done in {1:n1} min (exit {2})" -f $Tag, ((Get-Date) - $t0).TotalMinutes, $LASTEXITCODE)

foreach ($pc in '8051F7D4', '8052009C') {
    $hits = Select-String -Path $log -Pattern "DumpAtPc\] pc=0x$pc"
    Write-Host ('{0}: {1} hit(s)' -f $pc, @($hits).Count)
    $hits | Select-Object -First 3 | ForEach-Object { $_.Line }
}
Write-Host '-- phase / event loads:'
Select-String -Path $log -Pattern '\[MemDumpBin\] wrote' | Select-Object -First 9 | ForEach-Object { $_.Line }
Select-String -Path $log -Pattern '\[ResLoad\].*(event|\.motion)' | Select-Object -Last 4 | ForEach-Object { $_.Line }

$keep = Join-Path $root 'logs_ap/keep'
New-Item -ItemType Directory -Force -Path $keep | Out-Null
Get-ChildItem build\recomp\memdump_*.bin -ErrorAction SilentlyContinue | Copy-Item -Destination $keep -Force
Write-Host "$Tag DONE"
