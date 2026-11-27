# logs_ap/_probe_cursor3.ps1 - THE SEEN1 SHAPE, WITH THE STATE ADDRESS (2026-11-28, session 45).
#
# WHY.  Two shapes failed to land on fn_8039CF8C past the intro: cursor1 (minframe 6000, no cadence) and
# cursor2 (EVERY=250). cursor1b proved the env is armed and caught the dispatcher at f1 259-1 269 (every
# 2-3 host frames, not every frame). The one shape already PROVEN to reach the dispatcher over 14 000
# frames is nav_seen1's: SAME PC, EVERY=30, max 2000, minframe 0 (184 dispatches over the whole run).
# This run is that shape with the address changed from r4 to the scenario state, plus one removal: no
# TLS_NAV, because cursor1c's question is whether the observe-mode nav hook is what stopped the update.
#
# The dump is 0x60 bytes of 0x815C16C0 - +0xF4 (the cursor), +0xFC (140), +0x100 (slot-array base),
# +0x104 - taken at the dispatcher's ENTRY, i.e. after fn_8039AB10's selection and before any dispatcher
# write (5z 27cn 56.3).
#
#   pwsh logs_ap/_probe_cursor3.ps1 -Tag cursor3
param(
    [string]$Tag = 'cursor3',
    [int]$Frames = 9500,
    [int]$Every = 30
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
$env:TLS_DUMP_AT_PC        = '8039CF8C:815C16C0:60:400:0'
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
$hits | Select-Object -First 6 | ForEach-Object { $_.Line }
Write-Host '...'
$hits | Select-Object -Last 4 | ForEach-Object { $_.Line }
Select-String -Path $log -Pattern '\[TLS Frame 1680\]' | ForEach-Object { $_.Line }
Write-Host "$Tag DONE"
