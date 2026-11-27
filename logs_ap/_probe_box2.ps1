# logs_ap/_probe_box2.ps1 - MOVE THE TRANSITION BOX ONTO THE CHARACTER, DIRECT LAUNCH (2026-11-28).
#
# WHY NOT shot_arm.  probe 1 (nav_box1) armed TLS_POKE in the shell and the run logged NO [Poke] lines:
# `tools/shot_arm.ps1` deliberately SCRUBS TLS_POKE (so a gate run can never inherit a fabricated-state
# run), and its -ArmEnv splits on [,;], which is exactly TLS_POKE's own separator -- so the poke cannot be
# passed through it either. This script therefore launches the runner itself and reproduces shot_arm's
# contract instead of bypassing it: runner hash checked, single-runner guard, self-pin (the child inherits
# the affinity), --window --minimized, the same 8-entry input script via TLS_INPUT_SCRIPT, and the shot
# list via TLS_SHOT_GUEST/TLS_SHOT_FRAMES.
#
# WHAT IT ASKS.  probe 1's observe log puts him at **(-35.9, 0.0, -40.2)** at f4 950 (the rail family's
# landing, not drive6's (3.6,21.1)). So the poke moves ENTRY 10's box centre to exactly that point:
#
#   entry 10 = 0x81642F90 + 10*0x48 = 0x81643260      world position at +0x04/+0x08/+0x0C
#     -35.9f = C20F999A   0.0f = 00000000   -40.2f = C220CCCD
#
# and the run watches fn_8039D3E0 -- the scenario-command-2 handler that 5z 27cn 52 never saw dispatch in
# 6 500 DRIVEN frames. A hit proves the chain entry -> script -> op-2; a miss says the box is not the only
# gate, or that the tested point is not the player.
#
# This is a POKE run: fabricated guest state, CAUSAL EVIDENCE ONLY, never a measurement.
#
#   pwsh logs_ap/_probe_box2.ps1 -Tag box2
param(
    [string]$Tag = 'box2',
    [int]$Frames = 6600,
    [string]$X = 'C20F999A',
    [string]$Y = '00000000',
    [string]$Z = 'C220CCCD',
    [int]$From = 5000,
    [int]$To = 6500
)
$ErrorActionPreference = 'Stop'
Set-Location 'G:\Program\Project The Maybe(Not) Last Story'

$cur = 'build\recomp\tls_runner.exe'
$h = (Get-FileHash $cur -Algorithm SHA256).Hash.Substring(0, 8)
if ($h -ne 'AA57FE31') { Write-Host "FAIL: runner is $h, not AA57FE31" -ForegroundColor Red; exit 9 }
$alive = @(Get-Process tls_runner -ErrorAction SilentlyContinue)
if ($alive.Count) { Write-Host "FAIL: $($alive.Count) tls_runner alive - two runners corrupt each other" -ForegroundColor Red; exit 8 }

# scrub everything inherited, on shot_arm's rule: an inherited probe flag must not define the arm
Get-ChildItem Env: | Where-Object { $_.Name -like 'TLS_*' } | ForEach-Object { Remove-Item "Env:\$($_.Name)" -ErrorAction SilentlyContinue }

$menu8 = '600-612:A,900-912:A,1200-1212:A,1440-1452:UP,1500-1512:A,1600-1612:A,1700-1712:A,1800-1812:A'
$env:TLS_INPUT_SCRIPT  = $menu8
$env:TLS_SHOT_GUEST    = '1'
$env:TLS_SHOT_FRAMES   = '5000,5300,6000'
$env:TLS_POKE          = "81643264:${X}:${From}-${To};81643268:${Y}:${From}-${To};8164326C:${Z}:${From}-${To}"
$env:TLS_NAV           = '574.7,-619.1,4000,25,1'   # OBSERVE ONLY - logs p=, writes no stick
$env:TLS_NAV_LOG_EVERY = '50'
$env:TLS_DUMP_AT_PC    = '8039D3E0:r3:64:8:4500'

Write-Host "runner: $h  ARM: $Tag"
Write-Host "TLS_POKE=$env:TLS_POKE"
Write-Host "TLS_DUMP_AT_PC=$env:TLS_DUMP_AT_PC"

$mask = [IntPtr]0xFFF
(Get-Process -Id $PID).ProcessorAffinity = $mask
$log = "logs_ap\nav_$Tag.log"
$t0 = Get-Date
& build\recomp\tls_runner.exe --window --minimized --frames $Frames *> $log
$rc = $LASTEXITCODE
Write-Host ("BOX2 {0} done in {1:n1} min (exit {2})" -f $Tag, ((Get-Date) - $t0).TotalMinutes, $rc)

Write-Host '--- poke arming and writes'
Select-String -Path $log -Pattern '\[Poke\]' | Select-Object -First 4 | ForEach-Object { $_.Line }
Write-Host '--- op-2 handler (fn_8039D3E0) hits'
$hits = Select-String -Path $log -Pattern '\[DumpAtPc\] pc=0x8039D3E0'
if (-not $hits) { Write-Host 'NO HIT - the box alone did not make the entry ready' -ForegroundColor Yellow }
$hits | Select-Object -First 4 | ForEach-Object { $_.Line }
Write-Host '--- handover / position during the poke window'
Select-String -Path $log -Pattern 'handover|\[Nav\] f5[01]00 p=' | Select-Object -First 4 | ForEach-Object { $_.Line }
Write-Host '--- captures'
Select-String -Path $log -Pattern 'd3d11_screenshot' | Select-Object -First 4 | ForEach-Object { $_.Line }
Write-Host 'BOX2 DONE'
