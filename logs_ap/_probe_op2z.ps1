# logs_ap/_probe_op2z.ps1 - AFTER THE REQUEST: does the field's pending map transition ever get STEPPED?
# (2026-11-28, session 47.)
#
# op2y measured the first scripted transition request in the project: world_startMapTransition called at
# f4 308 from the op-2 handler's kind-0 case (lr = 0x8039D43C) with map 0xFF000000 / spawn 30, and
# world_reloadMapTransition at f4 428 from a kind-1 record (lr = 0x8039D470), and world+0x54F0 = 1 at
# f4 400 -- while world_updateMapTransition (0x8036F268), the stepper, ran 0 times.
#
# The stepper's only callers are world_advanceChapter (x2), the next function fn_80371164 (f3 712A0),
# the script op 4 handler (fn_8039D930), and fn_8052009C.  So the question this run asks, over 4 200 more
# frames, is: does anything step the pending request -- world_updateMapTransition, world_startTransitionFade
# (0x80370CD0) or the op-4 handler (0x8039D930) -- and does the same scene get loaded again
# (TLS_RES_LOAD_PROBE prints every resource load by name, so a reload of game_scene/dg004_01.sc is visible)?
#
#   pwsh logs_ap/_probe_op2z.ps1 -Tag op2z
param(
    [string]$Tag = 'op2z',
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
$env:TLS_RES_LOAD_PROBE = '1'
$env:TLS_DUMP_AT_PC     = '8036F268,80370CD0,8039D930:r3:40:24:3800'
$env:TLS_MEM_DUMP_BIN   = '8116C000,700,5000:6000:7000:8000:8800'

Write-Host "runner: $h  ARM: $Tag"
Write-Host "TLS_POKE=$env:TLS_POKE"
Write-Host "TLS_DUMP_AT_PC=$env:TLS_DUMP_AT_PC"
Write-Host "TLS_MEM_DUMP_BIN=$env:TLS_MEM_DUMP_BIN"

(Get-Process -Id $PID).ProcessorAffinity = [IntPtr]0xFFF
$log = "logs_ap/nav_$Tag.log"
$t0 = Get-Date
& build\recomp\tls_runner.exe --window --minimized --frames $Frames *> $log
Write-Host ("{0} done in {1:n1} min (exit {2})" -f $Tag, ((Get-Date) - $t0).TotalMinutes, $LASTEXITCODE)

Select-String -Path $log -Pattern '\[Poke\] frame|\[MemDumpBin\] wrote' | Select-Object -First 4 | ForEach-Object { $_.Line }
foreach ($pc in '8036F268', '80370CD0', '8039D930') {
    $hits = Select-String -Path $log -Pattern "DumpAtPc\] pc=0x$pc"
    Write-Host ('{0}: {1} hit(s)' -f $pc, @($hits).Count)
    $hits | Select-Object -First 3 | ForEach-Object { $_.Line }
}
$res = Select-String -Path $log -Pattern '\[ResLoad\]'
Write-Host ("{0} resource load(s)" -f @($res).Count)
$res | Where-Object { $_.Line -match 'scenario|scene|dg004' } | Select-Object -First 10 | ForEach-Object { $_.Line }
$res | Select-Object -Last 6 | ForEach-Object { $_.Line }

$keep = Join-Path $root 'logs_ap/keep'
New-Item -ItemType Directory -Force -Path $keep | Out-Null
Get-ChildItem build\recomp\memdump_*.bin -ErrorAction SilentlyContinue | Copy-Item -Destination $keep -Force
Write-Host "$Tag DONE"
