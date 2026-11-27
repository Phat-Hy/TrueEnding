# logs_ap/_probe_op5b.ps1 - THE OTHER op-4 GATE: entries 136/137 (containers 0xE1/0xE2) are gated on
# var1(30) == 0, not on the phase.  Read both the gate and their step-vector slots in a NORMAL field run.
# (2026-11-28, session 47, continuation.)
#
# Container 0xE1 (entry 136) and 0xE2 (entry 137) each carry `op 4` at command index 2 -- the transition
# stepper -- behind the command list `op 7 -> op 0xF -> op 4 -> op 0xC`, and their only condition is
# {kind 1, varid 30, b 0, op 5}, i.e. `var1(30) == 0`.  Unlike 0x0B they do not need a late phase, so they
# are the one op-4 route that does not require the field's own script to be switched off.
#
# This run takes NO pokes (the field's own trajectory), dumps the whole step vector (state+0x100 =
# 0x81841FB0, 140 records of 12 bytes = 0x690) and the two variables that decide it:
#   var1(30)  = world+0x10E4+30*4 = 0x8116831C
#   var1(1000)= world+0x10E4+1000*4 = 0x81169244  (context: which phase the field is in)
# If slot 136/137 is not -1 the containers are selected; if they are -1, `var1(30)` says why.
#
#   pwsh logs_ap/_probe_op5b.ps1 -Tag op5b
param(
    [string]$Tag = 'op5b',
    [int]$Frames = 3500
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
$env:TLS_DUMP_AT_PC     = '8039D930,8036F268:r3:20:8:1800'
$env:TLS_MEM_DUMP_BIN   = '81841FB0,690,2500:3000:3400;8116831C,8,2500:3000:3400;81169244,4,2500:3400'

Write-Host "runner: $h  ARM: $Tag"

(Get-Process -Id $PID).ProcessorAffinity = [IntPtr]0xFFF
$log = "logs_ap/nav_$Tag.log"
$t0 = Get-Date
& build\recomp\tls_runner.exe --window --minimized --frames $Frames *> $log
Write-Host ("{0} done in {1:n1} min (exit {2})" -f $Tag, ((Get-Date) - $t0).TotalMinutes, $LASTEXITCODE)

foreach ($pc in '8039D930', '8036F268') {
    Write-Host ('{0}: {1} hit(s)' -f $pc, @(Select-String -Path $log -Pattern "DumpAtPc\] pc=0x$pc").Count)
}
Select-String -Path $log -Pattern '\[MemDumpBin\] wrote' | Select-Object -First 6 | ForEach-Object { $_.Line }

$keep = Join-Path $root 'logs_ap/keep'
New-Item -ItemType Directory -Force -Path $keep | Out-Null
Get-ChildItem build\recomp\memdump_*.bin -ErrorAction SilentlyContinue | Copy-Item -Destination $keep -Force
Write-Host "$Tag DONE"
