# logs_ap/_probe_tree1.ps1 - THE LOADED-SCRIPT GATE, TESTED BY SWAPPING THE SCRIPT ID (2026-11-28, session 45).
#
# THE MODEL THIS TESTS (5z 27cn 57).  The walker dispatches an entry when
#   (a) its slot record's word0 >= 0            (the STEP index, 0x803992F4)
#   (b) the script id that step selects is IN THE TREE at state+0x80  (0x80399304-0x80399354)
# and the container that comes back is dispatched by its header mode (mode 2 = immediately).
# Entry 10 (the op-2 record, sid 0x17) has been at step 0 in the game's own state and still never
# dispatches -- so (b) is the one that fails, because sid 0x17 is not loaded.
#
# THE TEST.  Two pokes, both to addresses read out of the f6 000 dumps:
#   0x81842028 = 0x81841FB0 + 10*12   slot 10's word0  -> 0   (step 0; the game has it 0 at f1 500 anyway)
#   0x809A0960 = entry 10's +0x28 array, word 0          -> 0xD5 (a script id that IS loaded: the field's
#                                                             own container 0x923E2410)
# If (a) and (b) are the gate, entry 10 must now dispatch **0x923E2410** in the same pass that entry 129
# does, and the walker's own eid store at state+0xA0 (dump 0xC0 bytes from r3) will read **13** for it.
# Nothing about the box at (405.76,-0.09,-879.79) changes -- the character is at the field start.
#
#   pwsh logs_ap/_probe_tree1.ps1 -Tag tree1
param(
    [string]$Tag = 'tree1',
    [int]$Frames = 2600,
    [string]$PokeAt = '1500'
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

$saveDir = Join-Path $root 'SaveData\title\00010000\534c5345\data'
Remove-Item (Join-Path $saveDir 'savedata.dat'), (Join-Path $saveDir 'banner.bin'),
             (Join-Path $root 'SaveData\tmp\savedata.dat') -Force -ErrorAction SilentlyContinue

$menu8 = '600-612:A,900-912:A,1200-1212:A,1440-1452:UP,1500-1512:A,1600-1612:A,1700-1712:A,1800-1812:A'
$env:TLS_INPUT_SCRIPT   = $menu8
$env:TLS_AURORA         = '1'
$env:TLS_AURORA_PUBLISH = '1'
$env:TLS_POKE           = "809A0960:D5:$PokeAt;81842028:0:$PokeAt"
$env:TLS_DUMP_AT_PC     = '8039CF8C:r3:C0:60:0'
$env:TLS_MEM_DUMP_BIN   = '809A0960,4,1600:1900;81842028,C,1600:1900'

Write-Host "runner: $h  ARM: $Tag"
Write-Host "TLS_POKE=$env:TLS_POKE"
Write-Host "TLS_DUMP_AT_PC=$env:TLS_DUMP_AT_PC"

(Get-Process -Id $PID).ProcessorAffinity = [IntPtr]0xFFF
$log = "logs_ap/nav_$Tag.log"
$t0 = Get-Date
& build\recomp\tls_runner.exe --window --minimized --frames $Frames *> $log
Write-Host ("{0} done in {1:n1} min (exit {2})" -f $Tag, ((Get-Date) - $t0).TotalMinutes, $LASTEXITCODE)

Write-Host '--- poke / memdump lines'
Select-String -Path $log -Pattern '\[Poke\]|\[MemDumpBin\]' | ForEach-Object { $_.Line }
Write-Host '--- dispatches (frame, r3, r4, and eid from the dump)'
$hits = Select-String -Path $log -Pattern 'DumpAtPc\] pc=0x8039CF8C'
Write-Host ('{0} dump(s)' -f @($hits).Count)
$hits | Select-Object -First 4 | ForEach-Object { $_.Line }
Write-Host "..."
$hits | Select-Object -Last 4 | ForEach-Object { $_.Line }
Write-Host "$Tag DONE"
