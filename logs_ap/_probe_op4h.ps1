# logs_ap/_probe_op4h.ps1 - THE SAME TEST WITH THREE POKES: TLS_POKE IS CAPPED AT 4 ENTRIES.
# (2026-11-28, session 47, continuation.)
#
# WHY op4f/op4g WERE VOID.  Their poke string had seven entries; the runner keeps **s_poke[4]** and stops
# at `s_poke_n < 4` (recomp/host_runner.c:1848/1856), so only the first four were armed and 0x0B's cond0
# became `{kind 1, varid 1000, b 0, op 5}` = `var1(1000) == 0` instead of the intended `>= 26`.  At phase 26
# that is FALSE, which is exactly the `-1` the step vector showed for entry 4 -- the instrument, not the game.
#
# THE THREE POKES THAT ARE NEEDED, AND NOTHING MORE:
#   81169244 := 0x1A       var1(1000) = 26          (0x0B's cond2: var1(1000) >= 26)
#   8116C35C := 1          var0(46) = 1             (excludes container 0xC2: var1(1000) >= 15 && var0(46) == 0)
#   923C8FBC := 0          container 0x0B cond0's KIND word: 0xFFFFFFFF -> 0, i.e. `{kind 0, varid 0, a 0,
#                          b 0, op 5}` = `var0(0) == 0`, which passes (var0(0) is 0 in this run).
# Entry 4 = ids [0x0B, 0xDE] scans 0xDE first and 0x0B second; both carry an op-4 command, so either step
# runs the stepper.  Prediction: step vector slot 4 stops being -1, the walker dispatches 0x923C8FAC (or
# 0x923E1ED4 for 0xDE), and `0x8039D930` + `0x8036F268` dispatch (the op-4 handler calls
# world_updateMapTransition(world, cmd[2..6], 0x12)).
#
#   pwsh logs_ap/_probe_op4h.ps1 -Tag op4h
param(
    [string]$Tag = 'op4h',
    [int]$Frames = 7000,
    [string]$Poke = '81169244:1A:1500-7000;8116C35C:1:1500-7000;923C8FBC:0:1500-7000'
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
$env:TLS_DUMP_AT_PC     = '8039D930,8036F268:r3:20:8:2000'
$env:TLS_MEM_DUMP_BIN   = '923C8FAC,60,3000:5000;81841FB0,230,3000:5000'

Write-Host "runner: $h  ARM: $Tag"
Write-Host "TLS_POKE=$env:TLS_POKE"

(Get-Process -Id $PID).ProcessorAffinity = [IntPtr]0xFFF
$log = "logs_ap/nav_$Tag.log"
$t0 = Get-Date
& build\recomp\tls_runner.exe --window --minimized --frames $Frames *> $log
Write-Host ("{0} done in {1:n1} min (exit {2})" -f $Tag, ((Get-Date) - $t0).TotalMinutes, $LASTEXITCODE)

Write-Host '-- armed pokes:'
Select-String -Path $log -Pattern '\[Poke\] armed' | ForEach-Object { $_.Line }
foreach ($pc in '8039D930', '8036F268') {
    $hits = Select-String -Path $log -Pattern "DumpAtPc\] pc=0x$pc"
    Write-Host ('{0}: {1} hit(s)' -f $pc, @($hits).Count)
    $hits | Select-Object -First 4 | ForEach-Object { $_.Line }
}
Write-Host ('scene loads: {0}' -f @(Select-String -Path $log -Pattern "\[ResLoad\].*dg004_01\.sc").Count)
Select-String -Path $log -Pattern "\[ResLoad\].*dg004_01\.sc" | ForEach-Object { $_.Line }

$keep = Join-Path $root 'logs_ap/keep'
New-Item -ItemType Directory -Force -Path $keep | Out-Null
Get-ChildItem build\recomp\memdump_*.bin -ErrorAction SilentlyContinue | Copy-Item -Destination $keep -Force
Write-Host "$Tag DONE"
