# logs_ap/_probe_op4a.ps1 - STEP THE PENDING TRANSITION WITH THE SCRIPT'S OWN op-4 COMMAND.
# (2026-11-28, session 47.)
#
# WHAT IS KNOWN.  op2y: with var1(1000) := 8 and var0(0) := 1 the field's container 0x17 runs its own
# 900-pass guard (cmd 0 increments var0(5), cmd 1 waits for var0(5) >= 900), then executes its
# scenario-command-2 record and calls world_startMapTransition(world, 0xFF000000, 30, 0, f1) at f4 308
# (lr 0x8039D43C), and a later kind-1 record calls world_reloadMapTransition at f4 428.  op2z: over the
# next 4 500 frames world+0x54F0 stays 2, world_updateMapTransition (0x8036F268) never runs,
# world_startTransitionFade (0x80370CD0) never runs, the op-4 handler (0x8039D930) never runs, and the
# scene is NOT reloaded (one [ResLoad] of game_scene/dg004_01.sc, at f1 784).  The game plays on into
# event 403 (event2/dungeon/dg004/ev0403_en.u16 + five eve motions, f4 434).
#
# THE MISSING STEP HAS ONE NAMED HANDLER: op 4 = fn_8039D930 = world_updateMapTransition(world, cmd[2..6],
# 0x12).  In this scene five containers carry an op-4 command, and the one whose gate is a PHASE is
# container 0x0B: cond {kind 1, var1(1000) >= 26}, {kind 1, var1(290) == 0}, {kind -1 = "not in the tree"},
# with op-4 at command index 3.  So: hold var1(1000) at 8 long enough for the op-2 record to run, then set
# it to 27 (0x1B) -- which makes container 0x0B eligible and stops 0x17/0x4F/0x6F being eligible.
#
# THE PREDICTION: world_updateMapTransition dispatches from 0x8039D974, world+0x54F0 changes (0 or 1),
# and if the request is honoured the same scene is loaded again -- a second '[ResLoad] ... game_scene/
# dg004_01.sc' -- with the spawn word 30 from the pending block.
#
#   pwsh logs_ap/_probe_op4a.ps1 -Tag op4a
param(
    [string]$Tag = 'op4a',
    [int]$Frames = 7000,
    [string]$Poke = '81169244:8:1500-4300;81169244:27:4300-7000;8116C2A4:1:1500-2400'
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
$env:TLS_DUMP_AT_PC     = '8036F268,8039D930:r3:40:16:4300'
# 8116C000+0x700 -> world+0x4E40..0x5540 (0x54F0 = the request flag);
# 8116872C = world+0x10E4+290*4 (var1(290), container 0x0B's second condition);
# 81169244 = world+0x10E4+1000*4 (var1(1000), the phase).
$env:TLS_MEM_DUMP_BIN   = '8116C000,700,5000:5500:6000:6500;8116872C,4,5000:6000;81169244,4,5000:6000'

Write-Host "runner: $h  ARM: $Tag"
Write-Host "TLS_POKE=$env:TLS_POKE"
Write-Host "TLS_DUMP_AT_PC=$env:TLS_DUMP_AT_PC"

(Get-Process -Id $PID).ProcessorAffinity = [IntPtr]0xFFF
$log = "logs_ap/nav_$Tag.log"
$t0 = Get-Date
& build\recomp\tls_runner.exe --window --minimized --frames $Frames *> $log
Write-Host ("{0} done in {1:n1} min (exit {2})" -f $Tag, ((Get-Date) - $t0).TotalMinutes, $LASTEXITCODE)

foreach ($pc in '8036F268', '8039D930') {
    $hits = Select-String -Path $log -Pattern "DumpAtPc\] pc=0x$pc"
    Write-Host ('{0}: {1} hit(s)' -f $pc, @($hits).Count)
    $hits | Select-Object -First 4 | ForEach-Object { $_.Line }
}
$res = Select-String -Path $log -Pattern "\[ResLoad\].*dg004_01\.sc"
Write-Host ("{0} scene load(s)" -f @($res).Count)
$res | ForEach-Object { $_.Line }
Select-String -Path $log -Pattern '\[MemDumpBin\] wrote' | Select-Object -First 4 | ForEach-Object { $_.Line }

$keep = Join-Path $root 'logs_ap/keep'
New-Item -ItemType Directory -Force -Path $keep | Out-Null
Get-ChildItem build\recomp\memdump_*.bin -ErrorAction SilentlyContinue | Copy-Item -Destination $keep -Force
Write-Host "$Tag DONE"
