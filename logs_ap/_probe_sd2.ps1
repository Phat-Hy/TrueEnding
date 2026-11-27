# logs_ap/_probe_sd2.ps1 - THE JOIN THAT DECIDES THE GATE: ENTRIES + SLOT WORDS + TREE, IN ONE SNAPSHOT
# (2026-11-28, session 46).
#
# WHY.  reg1's 32 KB dump of the node region (0x80A6C000) decoded the loaded-script tree: ~230 nodes with
# key = script id at +0xC and value = pool offset at +0x10 (key 2 -> 0x800, key 3 -> 0xB04 = the container
# 0x923C7CE4 the walker really handed over for eid 2).  Key 23 IS IN THAT TREE, and 23 = 0x17 is exactly the
# script id 5z 27cn 57.4 said was "not loaded" -- and the tree is a 230-node map, so "is this script id
# loaded" does NOT separate the four entries that dispatch from entry 10.
#
# The remaining candidate is the walker's earlier test (0x803992F4): entry idx is skipped when
# `*(slot) < 0`, where slot = *(state+0x100) + idx*12 and idx = entry+0x2C when that is >= 0, else the entry
# index itself.  That is a *step word*, i.e. "has this entry been started", and it is written by the scenario
# progression -- not by the walker.  This run takes the whole join in ONE frame so the decision is decidable
# offline:
#   1. the entry table         *(scenarioData+0xE8) = 0x81642F90, 140 entries x 0x48 = 0x2760
#   2. the slot records        *(state+0x100)      = 0x81841FB0, 140 x 12 = 0x690
#   3. the state header        so +0x100/+0x104/+0x80/+0x88 are read from the same run (rule: name the object)
#   4. the node region window  the tree as it stands at that same frame
# Frames 1500 (before the walker's pass at f2 020) and 2163 (after it).
#
#   pwsh logs_ap/_probe_sd2.ps1 -Tag sd2
param(
    [string]$Tag = 'sd2',
    [int]$Frames = 2600
)
$ErrorActionPreference = 'Stop'
Set-Location 'G:\Program\Project The Maybe(Not) Last Story'
$root = (Get-Location).Path

$cur = 'build\recomp\tls_runner.exe'
$h = (Get-FileHash $cur -Algorithm SHA256).Hash.Substring(0, 8)
if ($h -ne 'AA57FE31') { Write-Host "FAIL: runner is $h" -ForegroundColor Red; exit 9 }
if (@(Get-Process tls_runner -ErrorAction SilentlyContinue).Count) { Write-Host 'FAIL: runner alive' -ForegroundColor Red; exit 8 }

Get-ChildItem Env: | Where-Object { $_.Name -like 'TLS_*' } | ForEach-Object { Remove-Item "Env:\$($_.Name)" -ErrorAction SilentlyContinue }
Get-ChildItem build\recomp\memdump_*.bin -ErrorAction SilentlyContinue | Remove-Item -Force

$saveDir = Join-Path $root 'SaveData\title\00010000\534c5345\data'
Remove-Item (Join-Path $saveDir 'savedata.dat'), (Join-Path $saveDir 'banner.bin'),
             (Join-Path $root 'SaveData\tmp\savedata.dat') -Force -ErrorAction SilentlyContinue

$menu8 = '600-612:A,900-912:A,1200-1212:A,1440-1452:UP,1500-1512:A,1600-1612:A,1700-1712:A,1800-1812:A'
$env:TLS_INPUT_SCRIPT   = $menu8
$env:TLS_AURORA         = '1'
$env:TLS_AURORA_PUBLISH = '1'
$env:TLS_MEM_DUMP_BIN   = '81642F90,2760,1500:2163;81841FB0,690,1500:2163;815C1600,300,1500:2163;80A6C000,8000,1500:2163'

Write-Host "runner: $h  ARM: $Tag"
Write-Host "TLS_MEM_DUMP_BIN=$env:TLS_MEM_DUMP_BIN"

(Get-Process -Id $PID).ProcessorAffinity = [IntPtr]0xFFF
$log = "logs_ap/nav_$Tag.log"
$t0 = Get-Date
& build\recomp\tls_runner.exe --window --minimized --frames $Frames *> $log
Write-Host ("{0} done in {1:n1} min (exit {2})" -f $Tag, ((Get-Date) - $t0).TotalMinutes, $LASTEXITCODE)

Select-String -Path $log -Pattern '\[MemDumpBin\] wrote' | ForEach-Object { $_.Line }
Write-Host "$Tag DONE"
