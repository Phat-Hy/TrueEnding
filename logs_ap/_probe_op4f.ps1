# logs_ap/_probe_op4f.ps1 - MAKE CONTAINER 0x0B ELIGIBLE BY REWRITING ITS FIRST CONDITION RECORD,
# AND SEE WHETHER THE SCENE'S OWN op-4 STEPPER THEN RUNS world_updateMapTransition.
# (2026-11-28, session 47, continuation.)
#
# WHY THIS POKE.  op4d/op4e: at var1(1000) = 26 the walk is either owned by container 0xC2 (gate:
# var1(1000) >= 15 AND var0(46) == 0) or, with var0(46) := 1, nearly idle, and 0x0B is never dispatched --
# so one of 0x0B's three conditions fails.  Two of them are readable and pass:
#     cond1 {kind 1, varid 290, b 0, op 5}    -> var1(290) == 0   (measured 0)
#     cond2 {kind 1, varid 1000, b 26, op 10} -> var1(1000) >= 26 (poked)
# so the failing one is **cond0 = {kind 0xFFFFFFFF (-1), varid 0, a 0, b 0, op 5}**, whose kind -1 is a
# different test entirely (the container id's presence in the registry tree, 27cn 60.3).
#
# The pool is state+0x64 = 0x923C71E0 and container 0x0B sits at pool + 0x1DCC = **0x923C8FAC**; its
# condition list starts at +0x10, 0x14 bytes per record, so cond0 is five words at **0x923C8FBC**.
# Replacing cond0 with a copy of cond2 ({1, 1000, 0, 26, 10}) makes 0x0B's gate phase-only.
#
# THE PAYOFF IF IT WORKS: 0x0B's four commands are op 0x10 -> op 2 (request) -> op 1 (wait 5) -> op 4, so
# 0x8039D930 (the op-4 handler, = world_updateMapTransition(world, cmd[2..6], 0x12)) and 0x8036F268 must
# dispatch, and the scene may reload at the pending spawn.
#
#   pwsh logs_ap/_probe_op4f.ps1 -Tag op4f
param(
    [string]$Tag = 'op4f',
    [int]$Frames = 7000,
    [string]$Poke = '81169244:1A:1500-7000;8116C35C:1:1500-7000;923C8FBC:1:1500-7000;923C8FC0:3E8:1500-7000;923C8FC4:0:1500-7000;923C8FC8:1A:1500-7000;923C8FCC:A:1500-7000'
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
$env:TLS_DUMP_AT_PC     = '8039D930,8036F268:r3:20:10:2000'
# the pool head (container table) and container 0x0B's condition list, to prove the poke landed in the right object
$env:TLS_MEM_DUMP_BIN   = '923C8FAC,60,3000:5000;8116C000,700,3000:5000'

Write-Host "runner: $h  ARM: $Tag"
Write-Host "TLS_POKE=$env:TLS_POKE"

(Get-Process -Id $PID).ProcessorAffinity = [IntPtr]0xFFF
$log = "logs_ap/nav_$Tag.log"
$t0 = Get-Date
& build\recomp\tls_runner.exe --window --minimized --frames $Frames *> $log
Write-Host ("{0} done in {1:n1} min (exit {2})" -f $Tag, ((Get-Date) - $t0).TotalMinutes, $LASTEXITCODE)

foreach ($pc in '8039D930', '8036F268') {
    $hits = Select-String -Path $log -Pattern "DumpAtPc\] pc=0x$pc"
    Write-Host ('{0}: {1} hit(s)' -f $pc, @($hits).Count)
    $hits | Select-Object -First 4 | ForEach-Object { $_.Line }
}
Write-Host ('scene loads: {0}' -f @(Select-String -Path $log -Pattern "\[ResLoad\].*dg004_01\.sc").Count)
Select-String -Path $log -Pattern "\[ResLoad\].*dg004_01\.sc" | ForEach-Object { $_.Line }
Select-String -Path $log -Pattern '\[MemDumpBin\] wrote' | Select-Object -First 4 | ForEach-Object { $_.Line }

$keep = Join-Path $root 'logs_ap/keep'
New-Item -ItemType Directory -Force -Path $keep | Out-Null
Get-ChildItem build\recomp\memdump_*.bin -ErrorAction SilentlyContinue | Copy-Item -Destination $keep -Force
Write-Host "$Tag DONE"
