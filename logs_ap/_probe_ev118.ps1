# logs_ap/_probe_ev118.ps1 - after Event 403: does the port ever load the next map?
# Same late phase-8 poke as ev117 (natural 20-entry prefix + TLS_POKE f4700-5400), run long.
# atpc: world_updateMapTransition 0x8036F268 (called from scenario opcode-4 handler 0x8039D930
#       and 0x8052009C, and world_advanceChapter 0x80370F8C), handler starts 0x8039D930, 0x8052009C,
#       world_startMapTransition 0x80370B78, world_reloadMapTransition 0x80370BD0.
# watch: world+0x5538=0x8116C6F8 (world_updateMapTransition state), world+0x54E4=0x8116C6A4
#        (GameTask load-state switch), EventMgr+0x70=0x8115F0F0, phase var1(1000)=0x81169244.
param([string]$Tag='ev118',[int]$Frames=20000)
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
$env:TLS_WATCH_ADDR='8116C6F8,8116C6A4,8115F0F0,81169244'
$env:TLS_DUMP_AT_PC='8036F268,8039D930,8052009C,80370F8C,80370B78,80370BD0:r3:16:8:6900'
(Get-Process -Id $PID).ProcessorAffinity=[IntPtr]0xFFF
$log="logs_ap/nav_$Tag.log"
& build\recomp\tls_runner.exe --window --minimized --frames $Frames *> $log
'WATCH (world+0x5538, world+0x54E4, EventMgr+0x70, phase):'
Select-String -Path $log -Pattern 'WATCH 0x(8116C6F8|8116C6A4|8115F0F0|81169244)' | Select-Object -Last 60 | ForEach-Object { $_.Line }
'atpc (transition / map-load callers):'
Select-String -Path $log -Pattern 'DumpAtPc\] pc=0x(8036F268|8039D930|8052009C|80370F8C|80370B78|80370BD0)' | Select-Object -First 20 | ForEach-Object { $_.Line }
Write-Host "$Tag DONE"
