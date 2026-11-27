# logs_ap/_probe_op4b.ps1 - THE op-1 WAIT: how does state+0xB4 ever reach cmd[3]?
# (2026-11-28, session 47.)
#
# op4a put var1(1000) = 0x27 (39) so container 0x0B becomes eligible -- its commands are
#   cmd 0 op 0x10 | cmd 1 op 2 (request, spawn 10) | cmd 2 op 1 {0,0,0,5} (WAIT 5) | cmd 3 op 4 (step)
# and the request DID appear (world+0x54F0 = 1 at f5 000-6 500) while the op-4 stepper and
# world_updateMapTransition stayed at 0 hits.  So the wait at cmd 2 is the blocker.
#
# The two halves of that wait are different functions:
#   fn_8039D1E8  (walk table 0x8074F0B0, op 1)  clears state+0xB4 = 0 at entry, sets out[4] = 1
#   fn_8039D274  (pump table 0x8078A80C, op 1)  increments state+0xB4, and when it reaches cmd[3] (= 5)
#                                              sets out[4] = 0 and out[0] = cmd + len -- the resume
# If the walk restarts at container+0xD0 every pass, the main handler clears the counter every pass and
# the resume must be called several times BETWEEN passes for the wait to ever be satisfied.  This probe
# dumps the state at BOTH handlers (0xC0 bytes from r3: +0x90 = the command a pass began, +0xB4 = the
# counter) so the sequence says whether the counter climbs and who clears it.
#
#   pwsh logs_ap/_probe_op4b.ps1 -Tag op4b
param(
    [string]$Tag = 'op4b',
    [int]$Frames = 7000,
    [string]$Poke = '81169244:8:1500-4300;81169244:27:4300-7000;8116C2A4:1:1500-2400'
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
$env:TLS_DUMP_AT_PC     = '8039D274,8039D1E8:r3:C0:24:4300'
$env:TLS_MEM_DUMP_BIN   = '8116C000,700,5000:6000'

Write-Host "runner: $h  ARM: $Tag"
Write-Host "TLS_DUMP_AT_PC=$env:TLS_DUMP_AT_PC"

(Get-Process -Id $PID).ProcessorAffinity = [IntPtr]0xFFF
$log = "logs_ap/nav_$Tag.log"
$t0 = Get-Date
& build\recomp\tls_runner.exe --window --minimized --frames $Frames *> $log
Write-Host ("{0} done in {1:n1} min (exit {2})" -f $Tag, ((Get-Date) - $t0).TotalMinutes, $LASTEXITCODE)

foreach ($pc in '8039D274', '8039D1E8') {
    $hits = Select-String -Path $log -Pattern "DumpAtPc\] pc=0x$pc"
    Write-Host ('{0}: {1} hit(s)' -f $pc, @($hits).Count)
    $hits | Select-Object -First 6 | ForEach-Object { $_.Line }
}

$keep = Join-Path $root 'logs_ap/keep'
New-Item -ItemType Directory -Force -Path $keep | Out-Null
Get-ChildItem build\recomp\memdump_*.bin -ErrorAction SilentlyContinue | Copy-Item -Destination $keep -Force
Write-Host "$Tag DONE"
