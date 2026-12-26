# logs_ap/_probe_ev29.ps1 - WHICH CHECK IN fn_80540120 RETURNS 0 AT f4 455 WHILE EVENT 403 IS STATE 6?
# (2026-12-26, session 48, goal round 1, phase 6.)
#
# With the reticle + targeted node guards, Event::Sequence update fn_8053F114 runs at f4 455,
# calls fn_80540120, and the event remains state 6 through f4 459. Trace the frame-4455 blocks
# (TLS_TRACE_FROM=4455, TLS_TRACE_MAX=60000) and look for the pc in 0x805401xx..0x805406xx at
# which the function takes a "return 0" branch.
#
#   pwsh logs_ap/_probe_ev29.ps1 -Tag ev29
param(
    [string]$Tag = 'ev29',
    [int]$Frames = 4457,
    [string]$Poke = '81169244:8:1500-2400;8116C2A4:1:1500-2400'
)
$ErrorActionPreference = 'Stop'
Set-Location 'G:\Program\Project The Maybe(Not) Last Story'
$root = (Get-Location).Path

$cur = 'build\recomp\tls_runner.exe'
$h = (Get-FileHash $cur -Algorithm SHA256).Hash.Substring(0, 8)
if ($h -ne '36B94D18') { Write-Host "FAIL: runner is $h" -ForegroundColor Red; exit 9 }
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
$env:TLS_NODE_ZERO_GUARD = '1'
$env:TLS_TRACE_FROM = '4455'
$env:TLS_TRACE_MAX = '60000'
$env:TLS_DUMP_AT_PC = '80540120,8054064C:r3:4:100:4455'

Write-Host "runner: $h  ARM: $Tag  RETICLE+NODE guards; trace 4455"

(Get-Process -Id $PID).ProcessorAffinity = [IntPtr]0xFFF
$log = "logs_ap/nav_$Tag.log"
$t0 = Get-Date
& build\recomp\tls_runner.exe --window --minimized --frames $Frames *> $log
Write-Host ("{0} done in {1:n1} min (exit {2})" -f $Tag, ((Get-Date) - $t0).TotalMinutes, $LASTEXITCODE)

Select-String -Path $log -Pattern '^\[DumpAtPc\] pc=0x(80540120|8054064C)' | Select-Object -First 10 | ForEach-Object { $_.Line }
Write-Host "$Tag DONE"
