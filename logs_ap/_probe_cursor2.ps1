# logs_ap/_probe_cursor2.ps1 - THE DISPATCHER SAMPLED ACROSS THE WHOLE RUN (2026-11-28, session 45).
#
# WHY THIS SHAPE.  cursor1 (minframe 6000) produced NO hit by f6 420, yet cursor1b (minframe 0) caught both
# PCs at f1 259 -- so the env is armed and the question is WHEN/WHETHER fn_80398704 and fn_8039CF8C run.
# A minframe window cannot answer that; a cadence can.  TLS_DUMP_AT_PC_EVERY=250 takes ONE dump on every
# frame divisible by 250, so 38 samples span f0..f9 500: the intro (f1 259 is inside it), the event end
# (f3 263), and the whole free-play stretch.  The dump is the scenario state at the DISPATCHER'S ENTRY, i.e.
# the one moment after fn_8039AB10's cursor selection where +0xF4 can be read (5z 27cn 56.3), plus lr =
# which caller dispatched (the walker at 0x803996E0, the field pump at 0x80398D84, the selector at
# 0x8039AA6C, ...) and r4 = which container was handed over.
#
#   pwsh logs_ap/_probe_cursor2.ps1 -Tag cursor2
param(
    [string]$Tag = 'cursor2',
    [int]$Frames = 9500,
    [int]$Every = 250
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
$env:TLS_INPUT_SCRIPT      = $menu8
$env:TLS_SHOT_GUEST        = '1'
$env:TLS_SHOT_FRAMES       = '6000,9000'
$env:TLS_AURORA            = '1'
$env:TLS_AURORA_PUBLISH    = '1'
$env:TLS_NAV               = '0,0,0,40,1'     # observe only: writes nothing to the pad
$env:TLS_NAV_LOG_EVERY     = '1000'
$env:TLS_DUMP_AT_PC        = '8039CF8C:815C16C0:60:40:0'
$env:TLS_DUMP_AT_PC_EVERY  = "$Every"

Write-Host "runner: $h  ARM: $Tag  EVERY=$Every"
Write-Host "TLS_DUMP_AT_PC=$env:TLS_DUMP_AT_PC"

(Get-Process -Id $PID).ProcessorAffinity = [IntPtr]0xFFF
$log = "logs_ap/nav_$Tag.log"
$t0 = Get-Date
& build\recomp\tls_runner.exe --window --minimized --frames $Frames *> $log
Write-Host ("{0} done in {1:n1} min (exit {2})" -f $Tag, ((Get-Date) - $t0).TotalMinutes, $LASTEXITCODE)

$hits = Select-String -Path $log -Pattern '\[DumpAtPc\] pc='
Write-Host ('--- {0} dump(s)' -f @($hits).Count)
$hits | ForEach-Object { $_.Line }
Write-Host '--- nav / handover'
Select-String -Path $log -Pattern '\[Nav\]|\[TLS Frame 1680\]' | ForEach-Object { $_.Line }
Write-Host "$Tag DONE"
