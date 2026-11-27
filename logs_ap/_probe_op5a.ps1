# logs_ap/_probe_op5a.ps1 - DOES ANYTHING EVER STEP THE QUEUED TRANSITION?  A 14 000-frame window.
# (2026-11-28, session 47, continuation.)
#
# op2y/op2z measured the queue being written (world_startMapTransition at f4 308 with map 0xFF000000 /
# spawn 30, world_reloadMapTransition at f4 428 with spawn 10) and world+0x54F0 = 1 then 2, with
# world_updateMapTransition (0x8036F268), world_startTransitionFade (0x80370CD0) and the op-4 handler
# (0x8039D930) all silent to f9 000 -- while event 403 loaded at f4 434.  This run extends the observation
# to f14 000 (a longer stretch of that event) with the same two pokes (stopped at f2 400, so the trajectory
# after that is the game's own), and asks the same three questions plus one: does the queue ever change,
# and does any of the four named steppers ever run?
#
#   pwsh logs_ap/_probe_op5a.ps1 -Tag op5a
param(
    [string]$Tag = 'op5a',
    [int]$Frames = 14000,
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
$env:TLS_RES_LOAD_PROBE = '1'
$env:TLS_DUMP_AT_PC     = '8036F268,8039D930,80370CD0,80370F8C:r3:20:8:4000'
$env:TLS_MEM_DUMP_BIN   = '8116C000,700,6000:8000:10000:12000'

Write-Host "runner: $h  ARM: $Tag"

(Get-Process -Id $PID).ProcessorAffinity = [IntPtr]0xFFF
$log = "logs_ap/nav_$Tag.log"
$t0 = Get-Date
& build\recomp\tls_runner.exe --window --minimized --frames $Frames *> $log
Write-Host ("{0} done in {1:n1} min (exit {2})" -f $Tag, ((Get-Date) - $t0).TotalMinutes, $LASTEXITCODE)

foreach ($pc in '8036F268', '8039D930', '80370CD0', '80370F8C') {
    $hits = Select-String -Path $log -Pattern "DumpAtPc\] pc=0x$pc"
    Write-Host ('{0}: {1} hit(s)' -f $pc, @($hits).Count)
    $hits | Select-Object -First 3 | ForEach-Object { $_.Line }
}
Write-Host ('scene loads: {0}' -f @(Select-String -Path $log -Pattern "\[ResLoad\].*dg004_01\.sc").Count)
Select-String -Path $log -Pattern '\[MemDumpBin\] wrote' | Select-Object -First 5 | ForEach-Object { $_.Line }
Write-Host '-- last 6 resource loads:'
Select-String -Path $log -Pattern '\[ResLoad\]' | Select-Object -Last 6 | ForEach-Object { $_.Line }

$keep = Join-Path $root 'logs_ap/keep'
New-Item -ItemType Directory -Force -Path $keep | Out-Null
Get-ChildItem build\recomp\memdump_*.bin -ErrorAction SilentlyContinue | Copy-Item -Destination $keep -Force
Write-Host "$Tag DONE"
