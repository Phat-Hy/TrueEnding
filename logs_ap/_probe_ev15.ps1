# logs_ap/_probe_ev15.ps1 - WITH THE ZERO-LIST GUARD ON, WHERE DOES THE MAIN THREAD GO AFTER f4 455?
# (2026-12-26, session 48, phase 6 follow-up to ev14.)
#
# ev14: with TLS_RETICLE_ZERO_GUARD=1 the root node update (fn_800D2494) is entered at f4 455 and then
# never again through f4 7200; the frame-end PC from f4 4500 is math_normalizeAngle+0x20 and the event
# stays state 6. Trace the block stream from f4 455 to see what call the root update is stuck in.
#
#   pwsh logs_ap/_probe_ev15.ps1 -Tag ev15
param(
    [string]$Tag = 'ev15',
    [int]$Frames = 4700,
    [string]$Poke = '81169244:8:1500-2400;8116C2A4:1:1500-2400'
)
$ErrorActionPreference = 'Stop'
Set-Location 'G:\Program\Project The Maybe(Not) Last Story'
$root = (Get-Location).Path

$cur = 'build\recomp\tls_runner.exe'
$h = (Get-FileHash $cur -Algorithm SHA256).Hash.Substring(0, 8)
if ($h -ne 'DE8EF2D7') { Write-Host "FAIL: runner is $h" -ForegroundColor Red; exit 9 }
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
$env:TLS_RETICLE_ZERO_GUARD = '1'
$env:TLS_TRACE_FROM     = '4455'
$env:TLS_TRACE_MAX      = '20000'
$dumpFrames = '4437:4455:4500:4600:4700'
$env:TLS_MEM_DUMP_BIN   = "8181D220,300,$dumpFrames;815C16C0,C0,$dumpFrames"

Write-Host "runner: $h  ARM: $Tag  GUARD=1  TRACE_FROM=4455"

(Get-Process -Id $PID).ProcessorAffinity = [IntPtr]0xFFF
$log = "logs_ap/nav_$Tag.log"
$t0 = Get-Date
& build\recomp\tls_runner.exe --window --minimized --frames $Frames *> $log
Write-Host ("{0} done in {1:n1} min (exit {2})" -f $Tag, ((Get-Date) - $t0).TotalMinutes, $LASTEXITCODE)

$keep = Join-Path $root "logs_ap/keep/$Tag"
New-Item -ItemType Directory -Force -Path $keep | Out-Null
Get-ChildItem build\recomp\memdump_*.bin -ErrorAction SilentlyContinue | Copy-Item -Destination $keep -Force
Write-Host "$Tag DONE"
