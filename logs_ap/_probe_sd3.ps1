# logs_ap/_probe_sd3.ps1 - THE TREE AT THE DISPATCH FRAME, AND EVERY ENTRY'S SCRIPT ID
# (2026-11-28, session 46).
#
# WHAT sd2 SETTLED (and it overturns 5z 27cn 57.4's reason):
#   * at f1 500 the node region 0x80A6C000 is UNALLOCATED (0x80A6D060 reads key 0) -- the registry is EMPTY,
#     and all 140 slot words read 0, so every entry was searched and none resolved.  Nothing could dispatch.
#   * at f2 163 the registry holds 228 nodes, keys 1..229 (227 missing), and 111 of the 140 slot words are
#     now -1 while 29 are >= 0.  Those 29 are exactly the entries whose sids the walker dispatched
#     (index 1 -> eid 2, 116 -> 118, 121 -> 123, 129 -> 130 are all in the list).
#   So "is the script id loaded" is only the gate while the registry is EMPTY; the discriminating test
#   between the four dispatches and entry 10 is the SLOT WORD (0x803992F4).  What is still open is WHEN the
#      registry fills relative to the dispatch at f2 020, i.e. whether key 23 existed at that instant.
#   That is this run: the node region and the slot array at f2 000, 2 020, 2 079, 2 163; and the per-entry
#   script-id arrays at 0x809A0000 (every entry+0x28 points inside that 64 KB window) so each entry's sid
#   can be computed offline instead of assumed.
#
#   pwsh logs_ap/_probe_sd3.ps1 -Tag sd3
param(
    [string]$Tag = 'sd3',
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
$env:TLS_MEM_DUMP_BIN   = '80A6C000,8000,2000:2020:2079:2163;809A0000,10000,2019:2163;81841FB0,690,2000:2020:2079:2163'

Write-Host "runner: $h  ARM: $Tag"
Write-Host "TLS_MEM_DUMP_BIN=$env:TLS_MEM_DUMP_BIN"

(Get-Process -Id $PID).ProcessorAffinity = [IntPtr]0xFFF
$log = "logs_ap/nav_$Tag.log"
$t0 = Get-Date
& build\recomp\tls_runner.exe --window --minimized --frames $Frames *> $log
Write-Host ("{0} done in {1:n1} min (exit {2})" -f $Tag, ((Get-Date) - $t0).TotalMinutes, $LASTEXITCODE)

Select-String -Path $log -Pattern '\[MemDumpBin\] wrote' | ForEach-Object { $_.Line }
Write-Host "$Tag DONE"
