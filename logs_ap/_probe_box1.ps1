# logs_ap/_probe_box1.ps1 - MOVE THE TRANSITION BOX ONTO THE CHARACTER (2026-11-28, forty-fourth).
#
# WHY: 5z 27cn 53 found the field's four scenario-command-2 records and the entry whose box gates the
# first of them, but the box sits at (405.76,-0.09,-879.79) and no recorded run has ever been within
# 194 u of it. fn_80051CD8 -- the leaf readiness test fn_803ACE18 calls -- is a BOX test per axis
# (`fadds centre+half` / `fsubs centre-half` with `ble` rejects), so the gate is the box and the
# cheap causal question is: if the box is ON the character, does the entry run and does the op-2
# handler fn_8039D3E0 dispatch? That is one run instead of 194 units of new walking.
#
# This is a POKE run: fabricated guest state, CAUSAL EVIDENCE ONLY, never a measurement of the game's
# own progression (see recomp/host_runner.c's TLS_POKE block). It is scrub-listed for the gate.
#
#   pwsh logs_ap/_probe_box1.ps1 -Tag box1 [-X 411CCCCD] [-Z C3780000]
param(
    [string]$Tag = 'box1',
    [int]$Frames = 6600,
    [string]$X = '411CCCCD',      # 9.8f   - the park point 5z 27bc/27cn 47 measured for this prefix
    [string]$Y = '00000000',
    [string]$Z = 'C3780000',      # -248.0f
    [int]$From = 5000,
    [int]$To = 6500
)
$ErrorActionPreference = 'Stop'
Set-Location 'G:\Program\Project The Maybe(Not) Last Story'

$cur = 'build\recomp\tls_runner.exe'
$h = (Get-FileHash $cur -Algorithm SHA256).Hash.Substring(0, 8)
if ($h -ne 'AA57FE31') { Write-Host "FAIL: runner is $h" -ForegroundColor Red; exit 9 }
if (Get-Process tls_runner -ErrorAction SilentlyContinue) { Write-Host 'FAIL: runner alive' -ForegroundColor Red; exit 8 }

Get-ChildItem build\recomp\atpc_8039D3E0_*.bin -ErrorAction SilentlyContinue | Remove-Item -Force
Remove-Item Env:\TLS_MEM_DUMP_BIN, Env:\TLS_NAV_WAYPOINTS, Env:\TLS_NAV_PROGRESS, Env:\TLS_NAV_HDG,
    Env:\TLS_DUMP_AT_PC_EVERY -ErrorAction SilentlyContinue

# entry 10 = 0x81642F90 + 10*0x48 = 0x81643260; its world position is +0x04/+0x08/+0x0C
$env:TLS_POKE = "81643264:${X}:${From}-${To};81643268:${Y}:${From}-${To};8164326C:${Z}:${From}-${To}"
# OBSERVE nav (5th field = 1): logs p= every `LOG_EVERY` frames and writes no stick, so this run also
# answers "where was he when the poke landed" if the entry does not fire.
$env:TLS_NAV = "574.7,-619.1,4000,25,1"
# the op-2 handler that 5z 27cn 52 never saw dispatch in 6 500 driven frames
$env:TLS_DUMP_AT_PC = "8039D3E0:r3:64:4:4500"
Write-Host "TLS_POKE=$env:TLS_POKE"
Write-Host "TLS_DUMP_AT_PC=$env:TLS_DUMP_AT_PC"

$menu8 = '600-612:A,900-912:A,1200-1212:A,1440-1452:UP,1500-1512:A,1600-1612:A,1700-1712:A,1800-1812:A'
$t0 = Get-Date
& pwsh -NoProfile -File tools/shot_arm.ps1 -Arm $Tag -Log "logs_ap/nav_$Tag.log" -Frames $Frames `
    -Shots '5000,5300,6000' -ScriptSpec $menu8 -ArmEnv 'TLS_NAV_LOG_EVERY=1' 2>&1 | Out-Host
Write-Host ("BOX probe {0} done in {1:n1} min (exit {2})" -f $Tag, ((Get-Date) - $t0).TotalMinutes, $LASTEXITCODE)

Write-Host '--- poke lines'
Select-String -Path "logs_ap/nav_$Tag.log" -Pattern '\[Poke\]' | Select-Object -First 4 | ForEach-Object { $_.Line }
Write-Host '--- op-2 handler hits'
$hits = Select-String -Path "logs_ap/nav_$Tag.log" -Pattern '\[DumpAtPc\] pc=0x8039D3E0'
if (-not $hits) { Write-Host 'NO HIT - the box did not make the entry ready (or he was not at the poked point)' -ForegroundColor Yellow }
$hits | Select-Object -First 4 | ForEach-Object { $_.Line }
Write-Host '--- position at the poke'
Select-String -Path "logs_ap/nav_$Tag.log" -Pattern '\[Nav\] f(49[5-9][0-9]|50[0-9][0-9]) p=' | Select-Object -First 3 | ForEach-Object { $_.Line }
Write-Host 'BOX PROBE DONE'
