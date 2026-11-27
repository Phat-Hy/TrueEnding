# logs_ap/_probe_op4i.ps1 - WITH ENTRY 4 SELECTING 0x0B, WHERE DOES 0x0B's PASS STOP?
# (2026-11-28, session 47, continuation.)
#
# op4h made entry 4's scan succeed: with three pokes (var1(1000)=26, var0(46)=1, and container 0x0B's cond0
# kind 0xFFFFFFFF -> 0, i.e. `var0(0) == 0`) the step vector read **entry 4 = 0 at f3 000** -- index 0 of
# entry 4's id array [0x0B, 0xDE], i.e. the selector tried 0xDE first, rejected it, and picked **0x0B** --
# but 0x8039D930/0x8036F268 still ran 0 times, and by f5 000 entry 4 was -1 again (a condition flipped).
#
# So the question is now one level down: when entry 4 selects 0x0B, does the walker dispatch it, and where
# does its pass stop?  0x0B's commands are op 0x10 (fn_8039F08C, 0x574 bytes -- the big one), op 2, op 1
# (wait 5), op 4.  A census of the walker (r4 = container, 0x923C8FAC for 0x0B) plus the state dump
# (state+0x90 = the command a pass began) answers both.
#
#   pwsh logs_ap/_probe_op4i.ps1 -Tag op4i
param(
    [string]$Tag = 'op4i',
    [int]$Frames = 5000,
    [string]$Poke = '81169244:1A:1500-5000;8116C35C:1:1500-5000;923C8FBC:0:1500-5000'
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
$env:TLS_DUMP_AT_PC     = '8039CF8C:r3:C0:60:2500'
$env:TLS_MEM_DUMP_BIN   = '81841FB0,230,2800:3000:3200:3400:3600'

Write-Host "runner: $h  ARM: $Tag"

(Get-Process -Id $PID).ProcessorAffinity = [IntPtr]0xFFF
$log = "logs_ap/nav_$Tag.log"
$t0 = Get-Date
& build\recomp\tls_runner.exe --window --minimized --frames $Frames *> $log
Write-Host ("{0} done in {1:n1} min (exit {2})" -f $Tag, ((Get-Date) - $t0).TotalMinutes, $LASTEXITCODE)

$hits = Select-String -Path $log -Pattern 'DumpAtPc\] pc=0x8039CF8C'
Write-Host ('{0} walker dispatch(es)' -f @($hits).Count)
$hits | Select-Object -First 20 | ForEach-Object { $_.Line }
Write-Host '-- containers seen:'
$hits | ForEach-Object { if ($_.Line -match 'r4=0x([0-9A-F]{8})') { $matches[1] } } | Group-Object | Sort-Object Count -Descending | Select-Object Count,Name | Format-Table -AutoSize

$keep = Join-Path $root 'logs_ap/keep'
New-Item -ItemType Directory -Force -Path $keep | Out-Null
Get-ChildItem build\recomp\memdump_*.bin -ErrorAction SilentlyContinue | Copy-Item -Destination $keep -Force
Write-Host "$Tag DONE"
