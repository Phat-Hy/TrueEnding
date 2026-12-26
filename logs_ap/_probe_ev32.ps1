# logs_ap/_probe_ev32.ps1 - WHICH RECORD-COPY PATH (visible 0x8009DB38 OR notvisible 0x8009DC44)?
# (2026-12-26, session 48, goal round 1, phase 6.)
#
# At block 0x8009DA80 the code tests r5, the flag that chooses the visible path (0x8009DA88,
# copy at 0x8009DB38) against the not-visible path (0x8009DBA8, copy at 0x8009DC44). Log r5 at
# frame 4437 and correlate with the record 78 source (r28=0, r31=0) from ev28c.
#
#   pwsh logs_ap/_probe_ev32.ps1 -Tag ev32
param(
    [string]$Tag = 'ev32',
    [int]$Frames = 4438,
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
$env:TLS_DUMP_AT_PC = '8009DA80:r3:4:20:4436'

Write-Host "runner: $h  ARM: $Tag  RETICLE+NODE guards; path flag at 8009DA80"

(Get-Process -Id $PID).ProcessorAffinity = [IntPtr]0xFFF
$log = "logs_ap/nav_$Tag.log"
$t0 = Get-Date
& build\recomp\tls_runner.exe --window --minimized --frames $Frames *> $log
Write-Host ("{0} done in {1:n1} min (exit {2})" -f $Tag, ((Get-Date) - $t0).TotalMinutes, $LASTEXITCODE)

Select-String -Path $log -Pattern '^\[DumpAtPc\] pc=0x8009DA80' | Select-Object -First 20 | ForEach-Object { $_.Line }
Write-Host "$Tag DONE"
