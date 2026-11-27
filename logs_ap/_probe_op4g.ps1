# logs_ap/_probe_op4g.ps1 - READ THE STEP VECTOR: what does entry 4 actually select at phase 26?
# (2026-11-28, session 47, continuation.)
#
# The entry table resolves now (logs_ap/_entries_census.py): **entry 4 = ids [0x0B, 0xDE]**, entry 10 = [0x17],
# entry 23 = [0x4F], entry 44 = [0x1D], entries 136/137 = [0xE1]/[0xE2].  So 0x0B is reachable only through
# entry 4, whose scan tries 0xDE first and 0x0B second, and both carry a kind -1 first condition.
#
# op4f rewrote 0x0B's cond0 to a copy of its cond2 (var1(1000) >= 26) and 0x0B still never dispatched.  The
# step the selector computes for each entry is written into the **step vector**: state+0xFC = 140 words at
# **0x81841FB0** (57's slot base), and a failing scan is -1.  Reading slot 4 settles which half fails:
#   slot 4 = -1           -> the scan found no eligible container (conditions still failing) -> entry 4 never runs
#   slot 4 = 0B or DE     -> the scan DID choose it, and the walker's own gate is what drops it
#
#   pwsh logs_ap/_probe_op4g.ps1 -Tag op4g
param(
    [string]$Tag = 'op4g',
    [int]$Frames = 6000,
    [string]$Poke = '81169244:1A:1500-6000;8116C35C:1:1500-6000;923C8FBC:1:1500-6000;923C8FC0:3E8:1500-6000;923C8FC4:0:1500-6000;923C8FC8:1A:1500-6000;923C8FCC:A:1500-6000'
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
$env:TLS_DUMP_AT_PC     = '8039CF8C:r3:C0:24:2500'
$env:TLS_MEM_DUMP_BIN   = '81841FB0,230,2500:3500:4500;923C8FAC,60,3500'

Write-Host "runner: $h  ARM: $Tag"

(Get-Process -Id $PID).ProcessorAffinity = [IntPtr]0xFFF
$log = "logs_ap/nav_$Tag.log"
$t0 = Get-Date
& build\recomp\tls_runner.exe --window --minimized --frames $Frames *> $log
Write-Host ("{0} done in {1:n1} min (exit {2})" -f $Tag, ((Get-Date) - $t0).TotalMinutes, $LASTEXITCODE)

$hits = Select-String -Path $log -Pattern 'DumpAtPc\] pc=0x8039CF8C'
Write-Host ('{0} walker dispatch(es)' -f @($hits).Count)
$hits | Select-Object -First 10 | ForEach-Object { $_.Line }
Select-String -Path $log -Pattern '\[MemDumpBin\] wrote' | Select-Object -First 5 | ForEach-Object { $_.Line }

$keep = Join-Path $root 'logs_ap/keep'
New-Item -ItemType Directory -Force -Path $keep | Out-Null
Get-ChildItem build\recomp\memdump_*.bin -ErrorAction SilentlyContinue | Copy-Item -Destination $keep -Force
Write-Host "$Tag DONE"
