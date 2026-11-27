# logs_ap/_probe_state2.ps1 - READ THE SCENARIO STATE OBJECT, AND ITS CURSOR (2026-11-28).
#
# WHY.  5z 27cn 54 read the walker and found the gate that made six box pokes inert: fn_80399148 runs a
# slot only when `state+0xF4` IS that slot record (`0x803993CC`). The state object is the `this` the walker
# is called with (`fn_80398704` passes it in r3, and it is dispatched through a vtable, so there is no `bl`
# to find it by), and NO dumped window contains a pointer to the entry table, so it has never been seen.
#
# The cheap way to see it is the trick 5z 27cn 51 used on r31: probe the FUNCTION ENTRY, where the pointer is
# still an argument register. TLS_DUMP_AT_PC's register form accepts r3..r9, and fn_80399148's first argument
# is the state -- so ONE hit gives both the address (printed) and the first 0x100 bytes (a file), which is
# everything this needs:
#
#   +0xE4  entry count           (scen_entries.py's header)
#   +0xE8  entries pointer       (must read 0x81642F90 in the no-save family)
#   +0xF4  THE SLOT CURSOR       <- §54's gate: only this slot can run
#   +0x100 the slot records      (0x0C bytes each)
#
# With +0xF4 in hand, "which step is the story on" stops being a guess: the slot pointer resolves to
# `(that - state - 0x100) / 12` = the entry index, and THAT is the coordinate a route has to reach.
#
# No poke, no nav: this is a read. Save deleted and aurora armed so the boot family matches shot_arm's.
#
#   pwsh logs_ap/_probe_state2.ps1 -Tag state2
param(
    [string]$Tag = 'state2',
    [int]$Frames = 5600,
    [int]$MinFrame = 5000
)
$ErrorActionPreference = 'Stop'
Set-Location 'G:\Program\Project The Maybe(Not) Last Story'
$root = (Get-Location).Path

$cur = 'build\recomp\tls_runner.exe'
$h = (Get-FileHash $cur -Algorithm SHA256).Hash.Substring(0, 8)
if ($h -ne 'AA57FE31') { Write-Host "FAIL: runner is $h" -ForegroundColor Red; exit 9 }
if (@(Get-Process tls_runner -ErrorAction SilentlyContinue).Count) { Write-Host 'FAIL: runner alive' -ForegroundColor Red; exit 8 }

Get-ChildItem Env: | Where-Object { $_.Name -like 'TLS_*' } | ForEach-Object { Remove-Item "Env:\$($_.Name)" -ErrorAction SilentlyContinue }
Get-ChildItem build\recomp\atpc_80399148_*.bin -ErrorAction SilentlyContinue | Remove-Item -Force

# shot_arm's save rule: without it the guest boots through CONTINUE and the table moves +0x40 (§54.3a)
$saveDir = Join-Path $root 'SaveData\title\00010000\534c5345\data'
Remove-Item (Join-Path $saveDir 'savedata.dat'), (Join-Path $saveDir 'banner.bin'),
             (Join-Path $root 'SaveData\tmp\savedata.dat') -Force -ErrorAction SilentlyContinue

$menu8 = '600-612:A,900-912:A,1200-1212:A,1440-1452:UP,1500-1512:A,1600-1612:A,1700-1712:A,1800-1812:A'
$env:TLS_INPUT_SCRIPT   = $menu8
$env:TLS_SHOT_GUEST     = '1'
$env:TLS_SHOT_FRAMES    = '5000'
$env:TLS_AURORA         = '1'
$env:TLS_AURORA_PUBLISH = '1'
$env:TLS_DUMP_AT_PC     = "80399148:r3:100:1:$MinFrame"

Write-Host "runner: $h  ARM: $Tag"
Write-Host "TLS_DUMP_AT_PC=$env:TLS_DUMP_AT_PC"

(Get-Process -Id $PID).ProcessorAffinity = [IntPtr]0xFFF
$log = "logs_ap/nav_$Tag.log"
$t0 = Get-Date
& build\recomp\tls_runner.exe --window --minimized --frames $Frames *> $log
Write-Host ("STATE2 {0} done in {1:n1} min (exit {2})" -f $Tag, ((Get-Date) - $t0).TotalMinutes, $LASTEXITCODE)

$hit = Select-String -Path $log -Pattern '\[DumpAtPc\] pc=0x80399148'
if (-not $hit) { Write-Host 'NO HIT - the walker did not run past the min frame; not evidence' -ForegroundColor Red; exit 3 }
$hit | Select-Object -First 2 | ForEach-Object { $_.Line }
Write-Host '--- state object fields'
& python logs_ap\_state_read.py 2>&1 | Out-Host
Write-Host 'STATE2 DONE'
