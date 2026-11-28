# logs_ap/_probe_ev2.ps1 - AT PHASE 10, WHERE DOES THE PORT'S WALK SIT?
# (2026-11-28, session 47, roadmap phase 6.)
#
# ev1 measured the port's own phase trajectory: var1(1000) = 8 at f2 000/3 000, 9 at f4 000, **10 from f5 000
# on (stalled through f8 600)** -- i.e. the port reaches exactly the phase the console's transition happened
# at -- and the event-side stepper (fn_8051F7D4 / fn_8052009C) never runs (0 hits over f2 000-9 000).
#
# The scene's own ladder says container 0x63 (gate var1(1000) == 10) writes var1(1000) = 11 at its command 0.
# So either 0x63 is never selected, or the walk is parked on another container's wait and its entry never gets
# a turn.  This run dumps the walker's r3 (state: +0x90 = the command the pass began, +0x94 = the container,
# +0xA0 = the entry id, +0x8C = the latch) and r4 (the container) from f5 000, plus the phase at two frames.
#
#   pwsh logs_ap/_probe_ev2.ps1 -Tag ev2
param(
    [string]$Tag = 'ev2',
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
$env:TLS_DUMP_AT_PC     = '8039CF8C:r3:C0:40:5000'
$env:TLS_MEM_DUMP_BIN   = '81169244,4,5000:8000'

Write-Host "runner: $h  ARM: $Tag"

(Get-Process -Id $PID).ProcessorAffinity = [IntPtr]0xFFF
$log = "logs_ap/nav_$Tag.log"
$t0 = Get-Date
& build\recomp\tls_runner.exe --window --minimized --frames $Frames *> $log
Write-Host ("{0} done in {1:n1} min (exit {2})" -f $Tag, ((Get-Date) - $t0).TotalMinutes, $LASTEXITCODE)

$hits = Select-String -Path $log -Pattern 'DumpAtPc\] pc=0x8039CF8C'
Write-Host ('{0} walker dispatch(es)' -f @($hits).Count)
$hits | Select-Object -First 8 | ForEach-Object { $_.Line }
Write-Host '-- containers seen:'
$hits | ForEach-Object { if ($_.Line -match 'r4=0x([0-9A-F]{8})') { $matches[1] } } | Group-Object | Sort-Object Count -Descending | Select-Object Count,Name | Format-Table -AutoSize

$keep = Join-Path $root 'logs_ap/keep'
New-Item -ItemType Directory -Force -Path $keep | Out-Null
Get-ChildItem build\recomp\memdump_*.bin -ErrorAction SilentlyContinue | Copy-Item -Destination $keep -Force
Write-Host "$Tag DONE"
