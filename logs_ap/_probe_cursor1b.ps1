# logs_ap/_probe_cursor1b.ps1 - THE SHORT ARMED DIAGNOSTIC FOR cursor1 (2026-11-28, session 45).
#
# cursor1 (minframe 6000) produced NO [DumpAtPc] line by f6 420 while the census run nav_seen1 caught
# fn_8039CF8C at every sampled frame from f2 670 to f13 980 in the same boot family. Either the probe was
# not armed (a parse/PC-list problem), or the scripting stopped in that run. This run is the isolation:
# the SAME two PCs and the SAME literal address, minframe 0, 2 600 frames, so fn_80398704/fn_8039CF8C must
# be caught from f1 420 if the env is good.
#
#   pwsh logs_ap/_probe_cursor1b.ps1 -Tag cursor1b -Nav 1 -From 0
#   pwsh logs_ap/_probe_cursor1b.ps1 -Tag cursor1c -Nav 0 -From 0
param(
    [string]$Tag = 'cursor1b',
    [int]$Frames = 2600,
    [int]$Nav = 1,
    [int]$From = 0,
    [string]$Pcs = '80398704,8039CF8C',
    [string]$Addr = '815C16C0',
    [string]$Len = '60',
    [int]$Max = 6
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
$env:TLS_SHOT_FRAMES    = '2400'
$env:TLS_AURORA         = '1'
$env:TLS_AURORA_PUBLISH = '1'
if ($Nav -eq 1) { $env:TLS_NAV = '0,0,0,40,1'; $env:TLS_NAV_LOG_EVERY = '600' }
$env:TLS_DUMP_AT_PC     = "${Pcs}:${Addr}:${Len}:${Max}:${From}"

Write-Host "runner: $h  ARM: $Tag  NAV=$Nav"
Write-Host "TLS_DUMP_AT_PC=$env:TLS_DUMP_AT_PC"

(Get-Process -Id $PID).ProcessorAffinity = [IntPtr]0xFFF
$log = "logs_ap/nav_$Tag.log"
$t0 = Get-Date
& build\recomp\tls_runner.exe --window --minimized --frames $Frames *> $log
Write-Host ("{0} done in {1:n1} min (exit {2})" -f $Tag, ((Get-Date) - $t0).TotalMinutes, $LASTEXITCODE)

$hits = Select-String -Path $log -Pattern '\[DumpAtPc\] pc='
Write-Host ('--- {0} dump(s)' -f @($hits).Count)
$hits | ForEach-Object { $_.Line }
Select-String -Path $log -Pattern '\[TLS Frame 1680\]' | ForEach-Object { $_.Line }
Write-Host "$Tag DONE"
