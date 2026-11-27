# logs_ap/_probe_op2x.ps1 - DOES THE FIELD'S SCENARIO-COMMAND-2 HANDLER EXECUTE, AND DOES THE REQUEST LAND?
# (2026-11-28, session 47.)
#
# WHY.  Session 46 got the walker to hand the dispatcher container 0x17 (the op-2 record at +0x35CC,
# {op 2, flags 0, kind 0, map 0xFF000000, spawn 30}) 190 times per pass, but probes on the handler's
# ENTRY (0x8039D3E0) and on world_startMapTransition (0x80370B78) never fired.  Entry hooks on both are
# legitimate (the handler is reached by `bctr` from __ptmf_scall, which the recompiler turns into a
# dispatcher jump, and the setter is a direct `bl`), so either the handler really never ran or the
# instrument was mis-aimed.  This probe removes both doubts with a hook on a BLOCK THAT EVERY PATH
# THROUGH THE HANDLER MUST CROSS:
#
#   0x8039D488  is the join after the four-way switch on command->kind (0/2 -> startMapTransition,
#               1/3 -> reloadMapTransition); every case branches there.  It is a dispatch point.
#
# and, independently, by reading the request in the MANAGER'S OWN FIELDS (no probe at all):
#
#   world_startMapTransition(world, map, spawn, r6, f1)   [0x80370B78]
#       world+0x54F0 = 1                                  <- the "a transition is pending" flag
#       p = *(world+0x5620)                               <- the pending request block (NOT world+0x70)
#       p+0x4C = 1 ; p+0x48 = 1 ; p+0x6C = map & 0xFFFFFF ; p+0x70 = map ; p+0x54 = spawn ; p+0x74 = f1
#   world_reloadMapTransition(world, spawn, r5, f1)       [0x80370BD0]
#       world+0x54F0 = 2
#
# so a single memory dump of world+0x4E40..0x5700 at four frames answers "was a transition requested,
# with which map and spawn" without depending on any PC hook.  The correction matters: 27cn 60.9 read
# *world+0x70* and found 0 - the setter never writes there.
#
# THE POKES are the ones that produced the dispatch (varB/varD): var1(1000) := 8 makes container 0x17's
# own condition (var1(1000) == 8) true, var0(0) := 1 fails container 3's, so the walk starts at entry 10.
#
#   pwsh logs_ap/_probe_op2x.ps1 -Tag op2x
param(
    [string]$Tag = 'op2x',
    [int]$Frames = 2400,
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
# both PCs share the r3 dump (the scenario state, so +0x90 = the command the walk last reached);
# 40 dumps total, from f2 000 - before the first op-2 dispatch at f2 020.
$env:TLS_DUMP_AT_PC     = '8039CF8C,8039D488:r3:C0:40:2000'
# world manager = *(0x8087F430) = 0x811671C0 (27cn 60); the request fields live at +0x54F0 / +0x5620.
$env:TLS_MEM_DUMP_BIN   = '8116C000,700,2000:2079:2163:2300;81169244,4,2000:2163;8116C2A4,4,2000:2163'

Write-Host "runner: $h  ARM: $Tag"
Write-Host "TLS_POKE=$env:TLS_POKE"
Write-Host "TLS_DUMP_AT_PC=$env:TLS_DUMP_AT_PC"
Write-Host "TLS_MEM_DUMP_BIN=$env:TLS_MEM_DUMP_BIN"

(Get-Process -Id $PID).ProcessorAffinity = [IntPtr]0xFFF
$log = "logs_ap/nav_$Tag.log"
$t0 = Get-Date
& build\recomp\tls_runner.exe --window --minimized --frames $Frames *> $log
Write-Host ("{0} done in {1:n1} min (exit {2})" -f $Tag, ((Get-Date) - $t0).TotalMinutes, $LASTEXITCODE)

Select-String -Path $log -Pattern '\[Poke\] frame|\[MemDumpBin\] wrote' | Select-Object -First 8 | ForEach-Object { $_.Line }
$walk = Select-String -Path $log -Pattern 'DumpAtPc\] pc=0x8039CF8C'
$tail = Select-String -Path $log -Pattern 'DumpAtPc\] pc=0x8039D488'
Write-Host ('{0} walker dispatch(es); {1} handler-tail hit(s)' -f @($walk).Count, @($tail).Count)
$walk | Select-Object -First 3 | ForEach-Object { $_.Line }
$tail | Select-Object -First 3 | ForEach-Object { $_.Line }

$keep = Join-Path $root 'logs_ap/keep'
New-Item -ItemType Directory -Force -Path $keep | Out-Null
Get-ChildItem build\recomp\memdump_*.bin -ErrorAction SilentlyContinue | Copy-Item -Destination $keep -Force
Write-Host "$Tag DONE"
