# logs_ap/_probe_ev5.ps1 - WHO CALLS THE FIELD PUMP, AND WHICH PARENT UPDATE STOPS AT f4 432?
# (2026-11-28, session 48, roadmap phase 6 - follow-up to 5z 27cn 64.)
#
# 5z 27cn 64 left the port at phase 10, the scenario walker silent after f4 428, and every
# event-module entry at 0 hits.  A static read of the caller now names the chain:
#   fn_80398704 (the GameEventScript virtual +0x10) is called by fn_800D2868,
#   which is called by fn_800D2494, the generic child-node updater.
# fn_800D2494 is called from TWO roots in one frame:
#   0x80479C64 -> lbl_8087F530 (the system/UI root), and
#   0x8036AE78 -> the world root inside GameTask::Update, guarded by
#     world+0x2388 != 0, *(0x8087EFA8)+0x414 == 0, *(world+0x70) != 0,
#     *(*(world+0x70)+0x194) == 10.
# This run records the callers' lr and r3, and dumps the gates and the GameEventScript flags
# on both sides of the stop.
#
#   pwsh logs_ap/_probe_ev5.ps1 -Tag ev5
param(
    [string]$Tag = 'ev5',
    [int]$Frames = 9000,
    [string]$Poke = '81169244:8:1500-2400;8116C2A4:1:1500-2400'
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
# Six PCs share one cap.  2400 hit records from f4 200 cover several hundred frames with
# three system task updates + the two fn_800D2494 roots + fn_80398704 per frame.
$env:TLS_DUMP_AT_PC     = '800D2494,800D2868,80398704,80570CFC,80363DBC,803646C4:r3:4:2400:4200'
$env:TLS_MEM_DUMP_BIN   = '815C16C0,C0,4200:4300:4400:4428:4432:4500:5000:6000;811671C0,80,4200:4300:4400:4428:4432:4500:5000:6000;8087F520,40,4200:4300:4400:4428:4432:4500:5000:6000;8116C000,800,4200:4300:4400:4428:4432:4500:5000:6000'

Write-Host "runner: $h  ARM: $Tag"
Write-Host "TLS_DUMP_AT_PC=$env:TLS_DUMP_AT_PC"
Write-Host "TLS_MEM_DUMP_BIN=$env:TLS_MEM_DUMP_BIN"

(Get-Process -Id $PID).ProcessorAffinity = [IntPtr]0xFFF
$log = "logs_ap/nav_$Tag.log"
$t0 = Get-Date
& build\recomp\tls_runner.exe --window --minimized --frames $Frames *> $log
Write-Host ("{0} done in {1:n1} min (exit {2})" -f $Tag, ((Get-Date) - $t0).TotalMinutes, $LASTEXITCODE)

$hits = Select-String -Path $log -Pattern 'DumpAtPc\] pc='
Write-Host ('total DumpAtPc records: {0}' -f @($hits).Count)
foreach ($pc in '800D2494', '800D2868', '80398704', '80570CFC', '80363DBC', '803646C4') {
    $hs = @($hits | Where-Object { $_.Line -match "pc=0x$pc" })
    $frames = @($hs | ForEach-Object { if ($_.Line -match 'frame=(\d+)') { [int]$Matches[1] } })
    $lr = @($hs | ForEach-Object { if ($_.Line -match 'lr=0x([0-9A-F]{8})') { $Matches[1] } } | Group-Object | Sort-Object Count -Descending | ForEach-Object { "$($_.Name)x$($_.Count)" })
    Write-Host ('{0}: {1} hit(s), frames {2}..{3}, lr {4}' -f $pc, $hs.Count, ($frames | Measure-Object -Minimum).Minimum, ($frames | Measure-Object -Maximum).Maximum, ($lr -join ' '))
}
Write-Host '-- records around the stop (4200-4500):'
$hits | Where-Object { $_.Line -match 'frame=(4[2-5]\d\d)' } | ForEach-Object { $_.Line } | Select-Object -First 120

$keep = Join-Path $root "logs_ap/keep/$Tag"
New-Item -ItemType Directory -Force -Path $keep | Out-Null
Get-ChildItem build\recomp\memdump_*.bin -ErrorAction SilentlyContinue | Copy-Item -Destination $keep -Force
Write-Host "$Tag DONE"
