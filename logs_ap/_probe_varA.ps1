# logs_ap/_probe_varA.ps1 - THE STEP WORD'S CONDITION, TESTED FROM THE VARIABLE SIDE (2026-11-28, session 46).
#
# WHAT THIS TESTS.  fn_80395848 (called from fn_80398704 at 0x80398EB8) writes each entry's step word:
#     slot->word0 = fn_80396298(state, entry)
# and fn_80396298 scans the entry's OWN id array (from the last index down), resolves each id through the
# registry, and evaluates the container's CONDITION LIST at container+0x10 (count at container+0xB0,
# 0x14 bytes per record = {kind, varid, a, b, op}) through fn_8039C7F0.  Container id 0x17 -- ENTRY 10's
# target, the scenario-command-2 record at 0x923CA5E0 -- carries exactly ONE record:
#     (kind 1, varid 1000, a 0, b 8, op 5)   and op 5 is "read(kind,varid) == b"
# so entry 10 starts only when var1(1000) == 8.  Measured at f2 163: var1(1000) = 1, so the step is -1,
# which is what sd2/sd3 read from the slot vector.  The getter is trivial: fn_80370174(mgr,id) is
# u32 @ mgr+0x10E4+id*4, fn_80370A78(mgr,id) is u32 @ mgr+0x50E4+id*4, and lbl_8087F430 = 0x811671C0
# (read from the static at f2 000; it is 0 at f1 500).  So var1(1000) lives at **0x81169244**.
#
# THE TEST.  Poke that one word to 8 every frame from f1 500: if the model is right the game's own resolver
# must compute step 0 for entry 10, slot 10's word0 must read 0, and the walker -- if its pass reaches
# entry 10 -- must hand the dispatcher **0x923CA5E0** with eid 13.  The run measures all three at once:
#   * the slot vector at f2 000 / 2 079 / 2 163  (entry 10 -> 0 ?)
#   * the variable itself (the poke persisted ?)
#   * the dispatcher's r3 (eid at +0xA0, container at +0x94) for up to 120 hits
# A pass that latches at entry 1 (state+0x8C = 1 after a dispatch, 0x803996E8) will show step 0 and NO
# dispatch; that is still a positive for the step-word model and it points at the next poke (block entry 1).
#
#   pwsh logs_ap/_probe_varA.ps1 -Tag varA
param(
    [string]$Tag = 'varA',
    [int]$Frames = 2400,
    [string]$Poke = '81169244:8:1500-2400'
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
$env:TLS_POKE           = $Poke
$env:TLS_DUMP_AT_PC     = '8039CF8C:r3:C0:120:0'
$env:TLS_MEM_DUMP_BIN   = '81841FB0,690,2000:2079:2163;81169244,4,2000:2163;8116C2A4,4,2000:2163'

Write-Host "runner: $h  ARM: $Tag"
Write-Host "TLS_POKE=$env:TLS_POKE"

(Get-Process -Id $PID).ProcessorAffinity = [IntPtr]0xFFF
$log = "logs_ap/nav_$Tag.log"
$t0 = Get-Date
& build\recomp\tls_runner.exe --window --minimized --frames $Frames *> $log
Write-Host ("{0} done in {1:n1} min (exit {2})" -f $Tag, ((Get-Date) - $t0).TotalMinutes, $LASTEXITCODE)

Select-String -Path $log -Pattern '\[Poke\] frame|\[MemDumpBin\] wrote' | Select-Object -First 6 | ForEach-Object { $_.Line }
$hits = Select-String -Path $log -Pattern 'DumpAtPc\] pc=0x8039CF8C'
Write-Host ('{0} dispatcher dump(s)' -f @($hits).Count)
$hits | Select-Object -First 2 | ForEach-Object { $_.Line }

# keep the dumps -- the next probe deletes build/recomp/memdump_*
$keep = Join-Path $root 'logs_ap/keep'
New-Item -ItemType Directory -Force -Path $keep | Out-Null
Get-ChildItem build\recomp\memdump_*.bin -ErrorAction SilentlyContinue | Copy-Item -Destination $keep -Force
Write-Host "$Tag DONE"
