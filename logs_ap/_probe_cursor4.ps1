# logs_ap/_probe_cursor4.ps1 - EVERY DISPATCH, INDEXED BY THE DISPATCH (2026-11-28, session 45).
#
# WHY.  A frame-modulo sample is phase-locked: cursor3 (EVERY=30) took 242 samples over f0..f7 260 and
# caught fn_8039CF8C ZERO times, while cursor1b's uncadenced probe caught it at f1 259. So the dispatcher
# runs on host frames that do not land on a multiple of 30 -- the guest's scripting tick is slower than the
# host frame here (the GPU is under a game, so a guest frame can span host frames). A sample keyed on the
# FRAME cannot be trusted; a sample keyed on the DISPATCH can. max 2 000 + no cadence captures the first
# 2 000 dispatches, which both (a) maps exactly which frames the dispatcher runs on and (b) carries the
# state at each one, including the free-play window.
#
# The dump is 0x60 bytes of the scenario state 0x815C16C0 at the dispatcher's entry. The state's +0xF4 is
# the cursor fn_8039AB10 selected this frame (5z 27cn 56.3); +0xFC/+0x100 are the slot array's count and
# base. r4 = the container handed over, lr = which caller (0x803996E0 = the walker).
#
#   pwsh logs_ap/_probe_cursor4.ps1 -Tag cursor4
param(
    [string]$Tag = 'cursor4',
    [int]$Frames = 7600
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
$env:TLS_SHOT_GUEST     = '1'
$env:TLS_SHOT_FRAMES    = '6000'
$env:TLS_AURORA         = '1'
$env:TLS_AURORA_PUBLISH = '1'
$env:TLS_DUMP_AT_PC     = '8039CF8C:815C16C0:60:2000:0'

Write-Host "runner: $h  ARM: $Tag"
Write-Host "TLS_DUMP_AT_PC=$env:TLS_DUMP_AT_PC"

(Get-Process -Id $PID).ProcessorAffinity = [IntPtr]0xFFF
$log = "logs_ap/nav_$Tag.log"
$t0 = Get-Date
& build\recomp\tls_runner.exe --window --minimized --frames $Frames *> $log
Write-Host ("{0} done in {1:n1} min (exit {2})" -f $Tag, ((Get-Date) - $t0).TotalMinutes, $LASTEXITCODE)

$hits = Select-String -Path $log -Pattern '\[DumpAtPc\] pc='
Write-Host ('--- {0} dump(s)' -f @($hits).Count)
$hits | Select-Object -First 5 | ForEach-Object { $_.Line }
Write-Host '...'
$hits | Select-Object -Last 5 | ForEach-Object { $_.Line }
Write-Host 'cursor4 DONE'
