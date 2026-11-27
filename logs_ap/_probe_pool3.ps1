# logs_ap/_probe_pool3.ps1 - DUMP THE SCRIPT-CONTAINER POOL ITSELF, SO THE REGISTRY'S OFFSETS CAN BE TIED TO
# THE DECODED ARCHIVE (2026-11-28, session 46).
#
# WHY.  The registry's values are offsets into the pool at state+0x64 (= 0x923C71E0), and key 3's value 0xB04
# lands exactly on 0x923C7CE4, the container the walker really hands the dispatcher for eid 2.  If the pool is
# a verbatim copy of a decompressed .pk chunk (this session decoded all 312 records of na000_00.pk with the
# game's own LZ11 -- tools/decode_pk.py), then "what is loaded" is answered on disk and the loader is simply
# "the code that decompresses chunk N into this pool".  This run takes the pool's first 64 KB (covers the op-2
# record's container at offset 0x3400 = 0x923CA5E0) plus the field container's page at 0x923E2410 (offset
# 0x1B230 is outside the 64 KB window).
#
# Frames 1500 (before the registry filled) and 2163 (after) so the pool's own fill is visible.
#
#   pwsh logs_ap/_probe_pool3.ps1 -Tag pool3
param(
    [string]$Tag = 'pool3',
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

$saveDir = Join-Path $root 'SaveData\title\00010000\534c5345\data'
Remove-Item (Join-Path $saveDir 'savedata.dat'), (Join-Path $saveDir 'banner.bin'),
             (Join-Path $root 'SaveData\tmp\savedata.dat') -Force -ErrorAction SilentlyContinue

$menu8 = '600-612:A,900-912:A,1200-1212:A,1440-1452:UP,1500-1512:A,1600-1612:A,1700-1712:A,1800-1812:A'
$env:TLS_INPUT_SCRIPT   = $menu8
$env:TLS_AURORA         = '1'
$env:TLS_AURORA_PUBLISH = '1'
$env:TLS_MEM_DUMP_BIN   = '923C71E0,10000,1500:2163;923E2000,1000,1500:2163;92C40000,400,2163'

Write-Host "runner: $h  ARM: $Tag"
(Get-Process -Id $PID).ProcessorAffinity = [IntPtr]0xFFF
$log = "logs_ap/nav_$Tag.log"
$t0 = Get-Date
& build\recomp\tls_runner.exe --window --minimized --frames $Frames *> $log
Write-Host ("{0} done in {1:n1} min (exit {2})" -f $Tag, ((Get-Date) - $t0).TotalMinutes, $LASTEXITCODE)
Select-String -Path $log -Pattern '\[MemDumpBin\] wrote' | ForEach-Object { $_.Line }

# keep the dumps: a later probe run must not delete the evidence this run produced
$keep = Join-Path $root 'logs_ap/keep'
New-Item -ItemType Directory -Force -Path $keep | Out-Null
Get-ChildItem build\recomp\memdump_*.bin -ErrorAction SilentlyContinue | Copy-Item -Destination $keep -Force
Write-Host "kept $(@(Get-ChildItem $keep -Filter 'memdump_*.bin').Count) dump(s) in logs_ap/keep"
Write-Host "$Tag DONE"
