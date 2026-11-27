# logs_ap/_probe_op4e.ps1 - EXCLUDE THE PHASE-26 SCRIPT (container 0xC2) AND SEE WHETHER 0x0B RUNS.
# (2026-11-28, session 47, continuation.)
#
# op4d's census at phase 26: the walker dispatched container 3 (0x923C7CE4) at f2 020, then, from f3 264 on,
# container **0x923DF83C = pool 0x1865C = container id 0xC2** every 2 frames, each time with r5 = its own
# +0xD0 -- a pass that stops at its first commands.  0xC2's condition list is
#     {kind 1, varid 1000, b 15, op 10 (>=)}  AND  {kind 0, varid 46, b 0, op 5 (==)}
# so it owns every phase >= 15 while var0(46) == 0, which is why 0x0B (the scene's only phase-gated op-4
# container, gate var1(1000) >= 26) never gets the walk.
#
# THE TEST: keep var1(1000) = 26 and set **var0(46) := 1** (world+0x50E4+46*4 = 0x8116C35C), which makes
# 0xC2 ineligible, and census the dispatcher again.  If 0x0B (pool 0x1DCC -> absolute 0x923C8FAC) appears,
# the next run probes the op-4 stepper; if not, the blocks are named (kind -1 / var1(290)).
#
#   pwsh logs_ap/_probe_op4e.ps1 -Tag op4e
param(
    [string]$Tag = 'op4e',
    [int]$Frames = 6000,
    [string]$Poke = '81169244:1A:1500-6000;8116C35C:1:1500-6000'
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
$env:TLS_DUMP_AT_PC     = '8039CF8C:r3:C0:40:2500'
$env:TLS_MEM_DUMP_BIN   = '8116C000,700,3000:4000:5000'

Write-Host "runner: $h  ARM: $Tag"
Write-Host "TLS_POKE=$env:TLS_POKE"

(Get-Process -Id $PID).ProcessorAffinity = [IntPtr]0xFFF
$log = "logs_ap/nav_$Tag.log"
$t0 = Get-Date
& build\recomp\tls_runner.exe --window --minimized --frames $Frames *> $log
Write-Host ("{0} done in {1:n1} min (exit {2})" -f $Tag, ((Get-Date) - $t0).TotalMinutes, $LASTEXITCODE)

$hits = Select-String -Path $log -Pattern 'DumpAtPc\] pc=0x8039CF8C'
Write-Host ('{0} walker dispatch(es)' -f @($hits).Count)
$hits | Select-Object -First 20 | ForEach-Object { $_.Line }
Write-Host '-- containers seen:'
$hits | ForEach-Object { if ($_.Line -match 'r4=0x([0-9A-F]{8})') { $matches[1] } } | Group-Object | Sort-Object Count -Descending | Select-Object Count,Name | Format-Table -AutoSize

$keep = Join-Path $root 'logs_ap/keep'
New-Item -ItemType Directory -Force -Path $keep | Out-Null
Get-ChildItem build\recomp\memdump_*.bin -ErrorAction SilentlyContinue | Copy-Item -Destination $keep -Force
Write-Host "$Tag DONE"
