# logs_ap/_probe_op2y.ps1 - THE 900-PASS GATE: does container 0x17's own timer carry its op-2 record
# into execution?  (2026-11-28, session 47.)
#
# WHAT op2x MEASURED (one run, reproduced): the walker hands the dispatcher container 0x17 (0x923CA5E0)
# every 2 frames from f2 020, but the pass ENDS at its command 1 (state+0x90 = 0x923CA6CC = container+0xEC,
# 40 of 40 state dumps), the op-2 handler's join (0x8039D488) fires 0 times, and world+0x54F0 (the
# transition-pending flag) reads 0 at f2 000/2 079/2 163/2 300.  Statically that is exactly right:
#   cmd 0  op 0x00  {kind 0, var 5, op 1, b 1}   -> var0(5) += 1     (fn_8039D178 -> fn_8039BF04)
#   cmd 1  op 0x0B  {kind 0, var 5, op 10 (>=), b 900, then 0, else 1}
#                 -> if var0(5) >= 900 continue to cmd 2, ELSE out+0 = 0 and the pass ends (fn_8039E8A8)
#   cmd 6  op 0x01  -> always sets out+4 = 1 (a WAIT; the pump retries it from table 0x8078A80C and
#                     resumes the walk at out+0, which is how cmd 7/8 run at all)
# and the live var0(5) reads 0 at f2 000, 30 at f2 079, 72 at f2 163, 140 at f2 300 -- one increment per
# dispatch, i.e. one per 2 frames from f2 020.  So the guard turns over at pass 900, near f3 820.
#
# THE PREDICTION THIS RUN TESTS: after ~f3 820 the handler's join 0x8039D488 fires, the setter
# 0x80370B78 runs, and world+0x54F0 becomes 1 (or 2) -- the field's first real transition request.
# If the request is consumed, the same scene reloads at spawn 30 (watch [ResLoad] game_scene/dg004_01.sc
# and the DVD reads).  The pokes are the same two words as varB/varD and stop at f2 400, so after that the
# trajectory is the game's own (the script itself writes var1(1000) = 9 at cmd 2 once the gate opens).
#
#   pwsh logs_ap/_probe_op2y.ps1 -Tag op2y
param(
    [string]$Tag = 'op2y',
    [int]$Frames = 4800,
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
$env:TLS_DUMP_AT_PC     = '8039D488,80370B78,80370BD0,8036F268:r3:20:20:3600'
$env:TLS_MEM_DUMP_BIN   = '8116C000,700,3700:3820:3900:4100:4400'

Write-Host "runner: $h  ARM: $Tag"
Write-Host "TLS_POKE=$env:TLS_POKE"
Write-Host "TLS_DUMP_AT_PC=$env:TLS_DUMP_AT_PC"
Write-Host "TLS_MEM_DUMP_BIN=$env:TLS_MEM_DUMP_BIN"

(Get-Process -Id $PID).ProcessorAffinity = [IntPtr]0xFFF
$log = "logs_ap/nav_$Tag.log"
$t0 = Get-Date
& build\recomp\tls_runner.exe --window --minimized --frames $Frames *> $log
Write-Host ("{0} done in {1:n1} min (exit {2})" -f $Tag, ((Get-Date) - $t0).TotalMinutes, $LASTEXITCODE)

Select-String -Path $log -Pattern '\[Poke\] frame|\[MemDumpBin\] wrote' | Select-Object -First 6 | ForEach-Object { $_.Line }
foreach ($pc in '8039D488', '80370B78', '80370BD0', '8036F268') {
    $hits = Select-String -Path $log -Pattern "DumpAtPc\] pc=0x$pc"
    Write-Host ('{0}: {1} hit(s)' -f $pc, @($hits).Count)
    $hits | Select-Object -First 2 | ForEach-Object { $_.Line }
}
Select-String -Path $log -Pattern '\[ResLoad\]' | Select-Object -Last 5 | ForEach-Object { $_.Line }

$keep = Join-Path $root 'logs_ap/keep'
New-Item -ItemType Directory -Force -Path $keep | Out-Null
Get-ChildItem build\recomp\memdump_*.bin -ErrorAction SilentlyContinue | Copy-Item -Destination $keep -Force
Write-Host "$Tag DONE"
