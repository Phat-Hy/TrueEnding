# logs_ap/_probe_op4d.ps1 - AT PHASE 26, WHAT DOES THE WALKER ACTUALLY DISPATCH?
# (2026-11-28, session 47, continuation.)
#
# op4c (var1(1000) := 26 from f1 500) was a clean negative: the op-4 stepper (0x8039D930), the updater
# (0x8036F268) and BOTH request setters (0x80370B78, 0x80370BD0) ran 0 times, the scene loaded once, and
# world+0x54F0 read 2 at f3 000 then 0 from f4 000 on (that 2 is the *init* block in world_Manager_update,
# 0x803676E8, which writes the params and the flag; the 0 is the draw path, so only the =1 write is
# unambiguous evidence of a request).
#
# So container 0x0B -- the scene's only phase-gated op-4 container -- never ran even its op-2 (cmd 1).
# This run asks the prior question: is 0x0B handed to the dispatcher at all at phase 26?  The walker's
# entry point 0x8039CF8C is called with r3 = state, r4 = the container, r5 = container+0xD0, and the census
# names the container.  Container 0x0B lives at pool 0x1DCC -> absolute 0x923C71E0 + 0x1DCC = 0x923C8FAC.
#
#   pwsh logs_ap/_probe_op4d.ps1 -Tag op4d
param(
    [string]$Tag = 'op4d',
    [int]$Frames = 6000,
    [string]$Poke = '81169244:1A:1500-6000'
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
# state dump 0xC0 at the walker entry: +0x90 = the command the previous pass began,
# +0x94 = the container, +0xA0 = the entry id, +0x8C = the latch.
$env:TLS_DUMP_AT_PC     = '8039CF8C:r3:C0:30:2000'

Write-Host "runner: $h  ARM: $Tag"

(Get-Process -Id $PID).ProcessorAffinity = [IntPtr]0xFFF
$log = "logs_ap/nav_$Tag.log"
$t0 = Get-Date
& build\recomp\tls_runner.exe --window --minimized --frames $Frames *> $log
Write-Host ("{0} done in {1:n1} min (exit {2})" -f $Tag, ((Get-Date) - $t0).TotalMinutes, $LASTEXITCODE)

$hits = Select-String -Path $log -Pattern 'DumpAtPc\] pc=0x8039CF8C'
Write-Host ('{0} walker dispatch(es)' -f @($hits).Count)
$hits | Select-Object -First 30 | ForEach-Object { $_.Line }

$keep = Join-Path $root 'logs_ap/keep'
New-Item -ItemType Directory -Force -Path $keep | Out-Null
Get-ChildItem build\recomp\memdump_*.bin -ErrorAction SilentlyContinue | Copy-Item -Destination $keep -Force
Write-Host "$Tag DONE"
