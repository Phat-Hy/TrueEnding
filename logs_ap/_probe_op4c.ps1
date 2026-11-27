# logs_ap/_probe_op4c.ps1 - THE PHASE-26 TEST: does the scene's own op-4 stepper run?
# (2026-11-28, session 47, continuation.)
#
# Container 0x0B is the only op-4 container in dg004_01.sc whose gate is a phase (var1(1000) >= 26), and
# its four commands are the whole transition pattern: op 0x10 -> op 2 (request, spawn 10) -> op 1 (wait 5)
# -> op 4 (step = world_updateMapTransition).  So with var1(1000) := 26 from f1 500, if 0x0B becomes
# eligible the queue MUST be stepped: 0x8039D930 (the op-4 handler) and 0x8036F268 (the updater) dispatch
# and the scene reloads at the spawn the request carries.
#
# The two things that can stop it, both readable in the same run: 0x0B's kind -1 condition ("the container
# id must NOT be in the tree at state+0x13C") and the pump being monopolised by another parked command
# (op4b showed one parked command retried for 100+ frames).  A negative here is still a definite statement
# about the phase gate; a positive is phase 6's criterion's second half.
#
#   pwsh logs_ap/_probe_op4c.ps1 -Tag op4c
param(
    [string]$Tag = 'op4c',
    [int]$Frames = 8000,
    [string]$Poke = '81169244:1A:1500-8000'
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
$env:TLS_DUMP_AT_PC     = '8039D930,8036F268,80370B78,80370BD0:r3:20:10:1500'
$env:TLS_MEM_DUMP_BIN   = '8116C000,700,3000:4000:5000:6000:7000;81169244,4,3000:6000'

Write-Host "runner: $h  ARM: $Tag"
Write-Host "TLS_POKE=$env:TLS_POKE"
Write-Host "TLS_DUMP_AT_PC=$env:TLS_DUMP_AT_PC"

(Get-Process -Id $PID).ProcessorAffinity = [IntPtr]0xFFF
$log = "logs_ap/nav_$Tag.log"
$t0 = Get-Date
& build\recomp\tls_runner.exe --window --minimized --frames $Frames *> $log
Write-Host ("{0} done in {1:n1} min (exit {2})" -f $Tag, ((Get-Date) - $t0).TotalMinutes, $LASTEXITCODE)

foreach ($pc in '8039D930', '8036F268', '80370B78', '80370BD0') {
    $hits = Select-String -Path $log -Pattern "DumpAtPc\] pc=0x$pc"
    Write-Host ('{0}: {1} hit(s)' -f $pc, @($hits).Count)
    $hits | Select-Object -First 3 | ForEach-Object { $_.Line }
}
Write-Host ('scene loads: {0}' -f @(Select-String -Path $log -Pattern "\[ResLoad\].*dg004_01\.sc").Count)
Select-String -Path $log -Pattern "\[ResLoad\].*dg004_01\.sc" | ForEach-Object { $_.Line }

$keep = Join-Path $root 'logs_ap/keep'
New-Item -ItemType Directory -Force -Path $keep | Out-Null
Get-ChildItem build\recomp\memdump_*.bin -ErrorAction SilentlyContinue | Copy-Item -Destination $keep -Force
Write-Host "$Tag DONE"
