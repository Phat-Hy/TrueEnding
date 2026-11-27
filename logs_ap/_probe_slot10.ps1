# logs_ap/_probe_slot10.ps1 - THE SLOT-STEP GATE, TESTED CAUSALLY (2026-11-28, session 45).
#
# WHAT THE READ SETTLED.  Eight dispatcher entries in one run (and one in another) all had
#   state+0xF4 (the cursor) = 0,  state+0xA4 (the walker's slot word) = 0,
# while the walker handed over 0x923C7CE4, 0x923E02AC, 0x923E0ACC and 0x923E2410. So the field's
# dispatches do NOT go through the cursor test at 0x803993CC: every one of those containers has header
# +0xC = 2, and the walker's mode-2 branch (.L_80399530, r0==2 -> .L_80399628 -> r16=1) dispatches without
# reading +0xF4. The gate that DOES bite is earlier: the walker skips any entry whose slot record's word0
# is negative (0x803992F4 blt), and that word is the STEP INDEX into the entry's own +0x28 array.
#
# THE TEST.  Slot 10 is entry 10's record (entry 10 has +0x2C = -1, so slot = entry index). Its word0 is
# 0xFFFFFFFF at f6 000; its container is 0x923CA5E0 (the op-2 record, 5z 27cn 53). If the slot word is the
# gate and the box is not, ONE write of 0 into 0x81842028 (= 0x81841FB0 + 10*12, the base every dump in
# this session and 5z 27cn 53 reports) must make the walker hand 0x923CA5E0 to the dispatcher -- with the
# character nowhere near entry 10's 2-unit box at (405.76,-0.09,-879.79).
#
# The poke is a diagnostic that fabricates state (5z 27cn 54.3b): armed HERE, in the launcher that runs
# it, because shot_arm scrubs TLS_POKE. The census is r4 at fn_8039CF8C, the container argument.
#
#   pwsh logs_ap/_probe_slot10.ps1 -Tag slot10
param(
    [string]$Tag = 'slot10',
    [int]$Frames = 3600,
    [string]$PokeAt = '2000'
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
$env:TLS_POKE           = "81842028:0:$PokeAt"
$env:TLS_DUMP_AT_PC     = '8039CF8C:r4:4:2000:0'
$env:TLS_MEM_DUMP_BIN   = '81842028,C,1500:2050:2500:3400'

Write-Host "runner: $h  ARM: $Tag"
Write-Host "TLS_POKE=$env:TLS_POKE"
Write-Host "TLS_DUMP_AT_PC=$env:TLS_DUMP_AT_PC"
Write-Host "TLS_MEM_DUMP_BIN=$env:TLS_MEM_DUMP_BIN"

(Get-Process -Id $PID).ProcessorAffinity = [IntPtr]0xFFF
$log = "logs_ap/nav_$Tag.log"
$t0 = Get-Date
& build\recomp\tls_runner.exe --window --minimized --frames $Frames *> $log
Write-Host ("{0} done in {1:n1} min (exit {2})" -f $Tag, ((Get-Date) - $t0).TotalMinutes, $LASTEXITCODE)

Write-Host '--- poke / memdump lines'
Select-String -Path $log -Pattern '\[Poke\]|\[MemDumpBin\]' | ForEach-Object { $_.Line }
Write-Host '--- container census (distinct r4)'
$rows = Select-String -Path $log -Pattern 'DumpAtPc\] pc=0x8039CF8C' | ForEach-Object { if($_.Line -match 'frame=(\d+) r3=0x(\w+) r4=0x(\w+)'){ [pscustomobject]@{frame=[int]$matches[1]; r4=$matches[3]; lr=($_.Line -split 'lr=0x')[1]} } }
"dispatches: $($rows.Count)"
$rows | Group-Object r4 | Sort-Object Count -Descending | ForEach-Object {
    $first = ($_.Group | Measure-Object frame -Minimum).Minimum
    $last  = ($_.Group | Measure-Object frame -Maximum).Maximum
    "r4=0x$($_.Name) x$($_.Count)  frames $first..$last" }
Write-Host "$Tag DONE"
