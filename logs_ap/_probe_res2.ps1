# logs_ap/_probe_res2.ps1 - NAME THE RESOURCE WHOSE HEADER IS THE REGISTRY TABLE (2026-11-28, session 46).
#
# WHY.  pool3 dumped the script-container pool at state+0x64 = 0x923C71E0.  At f1 500 it is all zero; at
# f2 163 it begins
#      +00 00000006  +04 000000E4  +08 000000E4
#      +0C {u32 script id, u32 container offset} x 228 : (1,730) (2,800) (3,B04) (4,16AC) (5,177C) (7,184C) ...
# and offset 0x730 is where container id 1 starts, 0xB04 -> container id 3, 0x3400 -> container id 0x17 (the
# scenario-command-2 record, mode 2).  So the pool is ONE resource: a header table of {id, offset} pairs
# followed by that many containers, and the intrusive RB tree at state+0x80 is a transcription of the table.
# The question "what decides what is loaded" is therefore "which resource is this, and who copies it".
#
# TLS_RES_LOAD_PROBE prints, for every state-2 resource load, the frame, the buffer, the size and the NAME
# string the request node carries -- so the resource loaded just before the pool fills is named in the log.
# TLS_RES_LOAD_FROM=1200 keeps the boot's thousands of earlier loads out of it.
#
#   pwsh logs_ap/_probe_res2.ps1 -Tag res2
param(
    [string]$Tag = 'res2',
    [int]$Frames = 2600
)
$ErrorActionPreference = 'Stop'
Set-Location 'G:\Program\Project The Maybe(Not) Last Story'
$root = (Get-Location).Path

$cur = 'build\recomp\tls_runner.exe'
$h = (Get-FileHash $cur -Algorithm SHA256).Hash.Substring(0, 8)
if ($h -ne 'AA57FE31') { Write-Host "FAIL: runner is $h" -ForegroundColor Red; exit 9 }
if (@(Get-Process tls_runner -ErrorAction SilentlyContinue).Count) { Write-Host 'FAIL: runner alive' -ForegroundColor Red; exit 8 }

Get-ChildItem Env: | Where-Object { $_.Name -like 'TLS_*' } | ForEach-Object { Remove-Item "Env:\$($_.Name)" -ErrorAction SilentlyContinue }

$saveDir = Join-Path $root 'SaveData\title\00010000\534c5345\data'
Remove-Item (Join-Path $saveDir 'savedata.dat'), (Join-Path $saveDir 'banner.bin'),
             (Join-Path $root 'SaveData\tmp\savedata.dat') -Force -ErrorAction SilentlyContinue

$menu8 = '600-612:A,900-912:A,1200-1212:A,1440-1452:UP,1500-1512:A,1600-1612:A,1700-1712:A,1800-1812:A'
$env:TLS_INPUT_SCRIPT   = $menu8
$env:TLS_AURORA         = '1'
$env:TLS_AURORA_PUBLISH = '1'
$env:TLS_RES_LOAD_PROBE = '1'
$env:TLS_RES_LOAD_FROM  = '1200'

Write-Host "runner: $h  ARM: $Tag"
(Get-Process -Id $PID).ProcessorAffinity = [IntPtr]0xFFF
$log = "logs_ap/nav_$Tag.log"
$t0 = Get-Date
& build\recomp\tls_runner.exe --window --minimized --frames $Frames *> $log
Write-Host ("{0} done in {1:n1} min (exit {2})" -f $Tag, ((Get-Date) - $t0).TotalMinutes, $LASTEXITCODE)

$lines = Select-String -Path $log -Pattern '\[ResLoad\] f='
Write-Host ('{0} load(s) after f1200' -f @($lines).Count)
# names around the pool's fill (f1 500 .. f2 163) and a size histogram
$lines | Where-Object { $_.Line -match 'f=(\d+)' -and [int]$matches[1] -ge 1450 -and [int]$matches[1] -le 2200 } |
    ForEach-Object { $_.Line } | Select-Object -First 60
Write-Host "$Tag DONE"
