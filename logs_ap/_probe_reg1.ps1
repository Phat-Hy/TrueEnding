# logs_ap/_probe_reg1.ps1 - DUMP THE REGISTRY'S NODE REGION + scenarioData + THE STATE HEADER
# (2026-11-28, session 46).
#
# WHAT tree3 PROVED FIRST.  The walker's search loop (.L_80399328, hooked with addr=r6) fired exactly three
# times in a 2 600-frame run, all at f2 020, and it searched ONE id (r5 = 3).  The three nodes it visited:
#     0x809EDD00  left 0            right 0x80A6D060  parent 0x815C1740  key 1  value 0x730
#     0x80A6D060  left 0            right 0x80A6D080  parent 0x809EDD01  key 2  value 0x800
#     0x80A6D080  left 0            right 0x80A6D0A0  parent 0x80A6D061  key 3  value 0xB04
# So the node layout is left(+0), right(+4), parent|colour(+8, low bit = colour), key(+0xC = script id),
# value(+0x10 = offset into the pool at state+0x64).  Nodes 2 and 3 are 0x20 apart, i.e. allocated in one
# run -- so the loaded set is a CONTIGUOUS ALLOCATION and a window dump of the region decodes the whole
# registry without needing a search per id (the walker only searches the first runnable entry per pass, and
# it passes rarely: three iterations in the whole run).
#
# VALUE CHECK: pool base is state+0x64 = 0x923C71E0, and 0x923C71E0 + 0xB04 = 0x923C7CE4 = the container
# the walker hands the dispatcher for eid 2 (5z 27cn 57.2).  So value really is a pool offset.
#
#   pwsh logs_ap/_probe_reg1.ps1 -Tag reg1
param(
    [string]$Tag = 'reg1',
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
# 1: the node region (32 KB around 0x80A6D060 where keys 2,3 live)
# 2: the seed node 0x809EDD00 and its neighbours
# 3: scenarioData (state+0x88 = 0x815C0AE0) with a 0x20 of slack on both sides for the heap shift
# 4: the state itself, so state+0x64 (pool array) and state+0x80 (tree header) are in the same run
$env:TLS_MEM_DUMP_BIN   = '80A6C000,8000,2163:6000;809EDD00,200,2163:6000;815C0A00,300,2163:6000;815C1600,300,2163:6000'

Write-Host "runner: $h  ARM: $Tag"
Write-Host "TLS_MEM_DUMP_BIN=$env:TLS_MEM_DUMP_BIN"

(Get-Process -Id $PID).ProcessorAffinity = [IntPtr]0xFFF
$log = "logs_ap/nav_$Tag.log"
$t0 = Get-Date
& build\recomp\tls_runner.exe --window --minimized --frames $Frames *> $log
Write-Host ("{0} done in {1:n1} min (exit {2})" -f $Tag, ((Get-Date) - $t0).TotalMinutes, $LASTEXITCODE)

Select-String -Path $log -Pattern '\[MemDumpBin\]' | ForEach-Object { $_.Line }
Select-String -Path $log -Pattern 'TLS Frame 1680' | ForEach-Object { $_.Line }
Write-Host "$Tag DONE"
