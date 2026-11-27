# logs_ap/_probe_slotA.ps1 - ISOLATE THE STEP WORD: FORCE SLOT 10 ONLY, CHANGE NO SCRIPT ID
# (2026-11-28, session 46).
#
# WHY.  5z 27cn 58 concluded "the registry is the gate" from a poke that changed TWO variables at once:
# slot 10's step word -> 0 AND entry 10's own script id 0x17 -> 0xD5.  It then observed a dispatch of
# 0x923E2410 (the D5 container) with eid 13.  But sd2/sd3 (this session) read the game's own state and
# found the registry already holds 227 nodes with keys 2..229 at f2 000 -- key 23 = 0x17, the op-2
# record's own id, INCLUDED -- while slot 10's word0 is -1 from f2 020 onward (111 of 140 slots are -1,
# 29 are >= 0, and those 29 are exactly the entries the walker dispatches).  So:
#     * "sid 0x17 is not loaded" is FALSE at every frame >= f2 000, and
#     * the only field that separates entry 10 from the 29 dispatches is the step word at
#       *(state+0x100) + 10*12 = 0x81842028, tested at 0x803992F4.
#
# THE TEST.  One poke, one variable: 0x81842028 <- 0 every frame of f1500..f2600 (a WINDOW, not a
# one-shot: 58's poke was a one-shot at f1500, when the word was already 0, and the game's own init then
# wrote -1 over it around f2 010 -- so that poke cannot have been what made entry 10 dispatch).
# Entry 10's script id stays 0x17.  If the step word is the gate, the walker now hands the dispatcher
# **0x923CA5E0** (pool 0x923C71E0 + key 23's value 0x3400 -- the scenario-command-2 record's own
# container, 5z 27cn 53) with **eid 13**.  If nothing dispatches, the sid really is load-bearing and
# 58 stands.
#
# The read-back is the dispatcher's own state object (r3), which carries eid at +0xA0 and the container
# in hand at +0x94 -- the same instrument tree1 used, so the two runs are directly comparable.
#
#   pwsh logs_ap/_probe_slotA.ps1 -Tag slotA
param(
    [string]$Tag = 'slotA',
    [int]$Frames = 2600,
    [string]$Poke = '81842028:0:1500-2600'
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
$env:TLS_DUMP_AT_PC     = '8039CF8C:r3:C0:80:0'
$env:TLS_MEM_DUMP_BIN   = '81842028,C,1600:2400'

Write-Host "runner: $h  ARM: $Tag"
Write-Host "TLS_POKE=$env:TLS_POKE"
Write-Host "TLS_DUMP_AT_PC=$env:TLS_DUMP_AT_PC"

(Get-Process -Id $PID).ProcessorAffinity = [IntPtr]0xFFF
$log = "logs_ap/nav_$Tag.log"
$t0 = Get-Date
& build\recomp\tls_runner.exe --window --minimized --frames $Frames *> $log
Write-Host ("{0} done in {1:n1} min (exit {2})" -f $Tag, ((Get-Date) - $t0).TotalMinutes, $LASTEXITCODE)

Write-Host '--- poke lines'
Select-String -Path $log -Pattern '\[Poke\]' | Select-Object -First 4 | ForEach-Object { $_.Line }
Write-Host '--- slot persistence'
Select-String -Path $log -Pattern '\[MemDumpBin\] wrote' | ForEach-Object { $_.Line }
Write-Host '--- dispatcher hits'
$hits = Select-String -Path $log -Pattern 'DumpAtPc\] pc=0x8039CF8C'
Write-Host ('{0} dump(s)' -f @($hits).Count)
$hits | Select-Object -First 3 | ForEach-Object { $_.Line }
$hits | Select-Object -Last 2 | ForEach-Object { $_.Line }
Write-Host "$Tag DONE"
