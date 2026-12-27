# logs_ap/_probe_ev119.ps1 - the Event 403 transition request block's own fields (block A = request block
# 0x81396880, world+0x5620) across the transition: +0x48 active, +0x4C time, +0x54 length/spawn,
# +0x58 start. Same late phase-8 poke as ev117/118 (natural 20-entry prefix + TLS_POKE f4700-5400).
# atpc: world_updateMapTransition 0x8036F268, opcode-4 handler 0x8039D930, opcode-0x6E handler 0x803AB328,
#       0x8052009C (NewCampPartsMapSelect path), world_advanceChapter 0x80370F8C.
param([string]$Tag='ev119',[int]$Frames=10000)
$ErrorActionPreference='Stop'
Set-Location 'G:\Program\Project The Maybe(Not) Last Story'
$root=(Get-Location).Path
Write-Host "runner: $((Get-FileHash 'build\recomp\tls_runner.exe' -Algorithm SHA256).Hash.Substring(0,8))"
if (@(Get-Process tls_runner -ErrorAction SilentlyContinue).Count) { Write-Host 'FAIL: runner alive'; exit 8 }
Get-ChildItem Env: | Where-Object { $_.Name -like 'TLS_*' } | ForEach-Object { Remove-Item "Env:\$($_.Name)" -ErrorAction SilentlyContinue }
$saveDir=Join-Path $root 'SaveData\title\00010000\534c5345\data'
Remove-Item (Join-Path $saveDir 'savedata.dat'),(Join-Path $root 'SaveData\tmp\savedata.dat') -Force -ErrorAction SilentlyContinue
$prefix='600-612:A,900-912:A,1200-1212:A,1440-1452:UP,1500-1512:A,1600-1612:A,1700-1712:A,1800-1812:A,3900-5100:LUP,5200-5450:A,6300-6550:A,6600-7100:LRIGHT,7100-8800:LUP,8900-9100:A,10000-10200:A,10200-10700:LRIGHT,10700-12600:LUP,12700-12900:A,13800-14000:A,14000-14500:LRIGHT'
$env:TLS_INPUT_SCRIPT=$prefix
$env:TLS_AURORA='1'; $env:TLS_AURORA_PUBLISH='1'
$env:TLS_RETICLE_ZERO_GUARD='1'; $env:TLS_NODE_ZERO_GUARD='1'; $env:TLS_MATRIX_SET_GUARD='1'; $env:TLS_MATRIX_COUNT_GUARD='1'; $env:TLS_MATRIX_SLOT_GUARD='1'; $env:TLS_MATRIX_CALLER_GUARD='1'
$env:TLS_POKE='81169244:8:4700-5400;8116C2A4:1:4700-5400'
$env:TLS_WATCH_ADDR='813968C8,813968CC,813968D4,813968D8'
$env:TLS_WATCH_FROM='7000'; $env:TLS_WATCH_TO='9000'
$env:TLS_DUMP_AT_PC='8036F268,8039D930,803AB328,8052009C,80370F8C:r3:16:8:6000'
(Get-Process -Id $PID).ProcessorAffinity=[IntPtr]0xFFF
$log="logs_ap/nav_$Tag.log"
& build\recomp\tls_runner.exe --window --minimized --frames $Frames *> $log
'WATCH (block A +0x48/+0x4C/+0x54/+0x58):'
Select-String -Path $log -Pattern 'WATCH 0x(813968C8|813968CC|813968D4|813968D8)' | Select-Object -Last 60 | ForEach-Object { $_.Line }
'atpc (transition / map-load callers):'
Select-String -Path $log -Pattern 'DumpAtPc\] pc=0x(8036F268|8039D930|803AB328|8052009C|80370F8C)' | Select-Object -First 20 | ForEach-Object { $_.Line }
Write-Host "$Tag DONE"
