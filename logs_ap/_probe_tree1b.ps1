# logs_ap/_probe_tree1b.ps1 - REPLICA OF 5z 27cn 58's TWO-POKE RUN, WITH THE EIDS DECODED AND THE SLOT
# TABLE READ AT THE SAME FRAME (2026-11-28, session 46).
#
# WHY A REPLICA.  58's conclusion rests on a poke that changed two words at once (entry 10's script id
# 0x17 -> 0xD5, and slot 10's step word -> 0) and on reading state+0xA0 = 13 "from f2 079".  This session
# has since measured (sd2/sd3) that
#     * the registry holds 227 nodes / keys 2..229 by f2 000 -- key 23 = 0x17 included, so "not loaded" is
#       false at every frame the walker ran in, and
#     * slot 10's word0 reads -1 from f2 020 onward in the unmodified game, and a one-shot poke at f1500
#       cannot survive the game's own init (all 140 slots read 0 at f1 500 and f2 000).
# So the two levers have to be separated.  The slot-only window poke is the first half (nav_slotA.log:
# ONE dispatch, eid 2, no 0x923CA5E0 -- a negative).  This run is the second half: 58's exact poke pair,
# but with the dispatcher's state dumped 0xC0 bytes so eid (+0xA0) and container (+0x94) are read per hit,
# plus the slot table and the entry/array tables at f2 079 so the scan is decoded offline.
#
#   pwsh logs_ap/_probe_tree1b.ps1 -Tag tree1b
param(
    [string]$Tag = 'tree1b',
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
Get-ChildItem build\recomp\atpc_*.bin -ErrorAction SilentlyContinue | Remove-Item -Force

$saveDir = Join-Path $root 'SaveData\title\00010000\534c5345\data'
Remove-Item (Join-Path $saveDir 'savedata.dat'), (Join-Path $saveDir 'banner.bin'),
             (Join-Path $root 'SaveData\tmp\savedata.dat') -Force -ErrorAction SilentlyContinue

$menu8 = '600-612:A,900-912:A,1200-1212:A,1440-1452:UP,1500-1512:A,1600-1612:A,1700-1712:A,1800-1812:A'
$env:TLS_INPUT_SCRIPT   = $menu8
$env:TLS_AURORA         = '1'
$env:TLS_AURORA_PUBLISH = '1'
$env:TLS_POKE           = '809A0960:D5:1500;81842028:0:1500'
$env:TLS_DUMP_AT_PC     = '8039CF8C:r3:C0:80:0'
$env:TLS_MEM_DUMP_BIN   = '81841FB0,690,2000:2079:2163;81642F90,2760,2079;809A0000,10000,2079'

Write-Host "runner: $h  ARM: $Tag"
Write-Host "TLS_POKE=$env:TLS_POKE"

(Get-Process -Id $PID).ProcessorAffinity = [IntPtr]0xFFF
$log = "logs_ap/nav_$Tag.log"
$t0 = Get-Date
& build\recomp\tls_runner.exe --window --minimized --frames $Frames *> $log
Write-Host ("{0} done in {1:n1} min (exit {2})" -f $Tag, ((Get-Date) - $t0).TotalMinutes, $LASTEXITCODE)

Select-String -Path $log -Pattern '\[Poke\]|\[MemDumpBin\] wrote' | ForEach-Object { $_.Line }
$hits = Select-String -Path $log -Pattern 'DumpAtPc\] pc=0x8039CF8C'
Write-Host ('{0} dump(s)' -f @($hits).Count)
$hits | Select-Object -First 5 | ForEach-Object { $_.Line }
Write-Host "$Tag DONE"
