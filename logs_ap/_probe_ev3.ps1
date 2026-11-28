# logs_ap/_probe_ev3.ps1 - IS THE PORT'S FIELD WAITING FOR A BUTTON?  Press A during the event.
# (2026-11-28, session 47, roadmap phase 6.)
#
# ev1: the port's phase reaches 10 by itself (8 at f3 000, 9 at f4 000, 10 from f5 000) and stops.
# ev2: **the scenario walker is not called at all from f5 000 to f9 000** (0 dispatches), and the event-side
#      stepper (fn_8051F7D4/fn_8052009C) never runs.  Event 403's resources load at f4 432, just before both
#      stop -- so the field is suspended for an event, and in the port that event never finishes.
# The console (5z 27cn 63) at phase 10 runs the event and steps the transition; the difference between the two
# runs is that the console had a player pressing buttons.
#
# So: press A a few times after f4 400 (the old script stops at f1 812) and watch
#   * whether the walker is called again (it would name the container that resumes),
#   * whether the phase leaves 10 (container 0x63 at 0x923D12B0, gate == 10, writes 11 at its command 0),
#   * whether the transition request/stepper appears at all.
#
#   pwsh logs_ap/_probe_ev3.ps1 -Tag ev3
param(
    [string]$Tag = 'ev3',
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

# the eight menu entries, then a held-A window and three taps during the event (the old script stopped at f1 812)
$script = '600-612:A,900-912:A,1200-1212:A,1440-1452:UP,1500-1512:A,1600-1612:A,1700-1712:A,1800-1812:A,' +
          '4500-4512:A,4800-4812:A,5200-5212:A,5600-5612:A,6200-6212:A,7000-7012:A,7800-7812:A'
$env:TLS_INPUT_SCRIPT   = $script
$env:TLS_AURORA         = '1'
$env:TLS_AURORA_PUBLISH = '1'
$env:TLS_POKE           = $Poke
$env:TLS_DUMP_AT_PC     = '8039CF8C:r3:C0:24:4200'
$env:TLS_MEM_DUMP_BIN   = '81169244,4,4500:5000:5500:6000:7000:8000'

Write-Host "runner: $h  ARM: $Tag"
Write-Host "TLS_INPUT_SCRIPT=$env:TLS_INPUT_SCRIPT"

(Get-Process -Id $PID).ProcessorAffinity = [IntPtr]0xFFF
$log = "logs_ap/nav_$Tag.log"
$t0 = Get-Date
& build\recomp\tls_runner.exe --window --minimized --frames $Frames *> $log
Write-Host ("{0} done in {1:n1} min (exit {2})" -f $Tag, ((Get-Date) - $t0).TotalMinutes, $LASTEXITCODE)

Select-String -Path $log -Pattern '\[Input\]' | Select-Object -First 3 | ForEach-Object { $_.Line }
$hits = Select-String -Path $log -Pattern 'DumpAtPc\] pc=0x8039CF8C'
Write-Host ('{0} walker dispatch(es)' -f @($hits).Count)
$hits | Select-Object -First 6 | ForEach-Object { $_.Line }
Write-Host '-- containers seen:'
$hits | ForEach-Object { if ($_.Line -match 'r4=0x([0-9A-F]{8})') { $matches[1] } } | Group-Object | Sort-Object Count -Descending | Select-Object Count,Name | Format-Table -AutoSize
Write-Host '-- phase dumps:'
Select-String -Path $log -Pattern '\[MemDumpBin\] wrote' | Select-Object -First 6 | ForEach-Object { $_.Line }

$keep = Join-Path $root 'logs_ap/keep'
New-Item -ItemType Directory -Force -Path $keep | Out-Null
Get-ChildItem build\recomp\memdump_*.bin -ErrorAction SilentlyContinue | Copy-Item -Destination $keep -Force
Write-Host "$Tag DONE"
