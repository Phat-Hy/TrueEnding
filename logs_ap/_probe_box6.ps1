# logs_ap/_probe_box6.ps1 - THE BOX EXPERIMENT, ON THE NO-SAVE FAMILY (2026-11-28).
#
# WHAT WENT WRONG IN box2-box5, and it is worth recording: this launcher did not delete the save files, and
# `tools/shot_arm.ps1` does (its own comment: "THE SAVE MUST GO ... with a save present the guest boots
# through CONTINUE and every guest frame number means a different scene"). Every direct launch therefore
# booted a DIFFERENT family: `[Nav]` read (0.0,0.0,0.0) for the whole run instead of box1's
# (-35.9,0,-40.2), and the scenario entry table sat at 0x81642FD0 instead of the 0x81642F90 that probe 2's
# dump and the dossier's decode both recorded (a clean +0x40, not heap nondeterminism).
#
# This run does exactly what shot_arm does -- delete the three save files, delete stale captures, arm the
# renderer, pin -- and then repeats box5's question on the RIGHT family:
#
#   entry 10 (id 13) at 0x81642F90 + 10*0x48 = 0x81643260
#     +0x04 405.76  +0x08 -0.085  +0x0C -879.79   (its world position, untouched)
#     +0x18 2.0     +0x1C 2.0     +0x20 2.0       <- the half-extent triple  ==> POKED TO 3000.0f
#
# 3000.0f (0x453B8000) makes the box larger than the field, so fn_80051CD8's per-axis test
# (`fadds centre+half` / `fsubs centre-half`, read from the asm) admits the character wherever he stands.
# If the entry then runs, the op-2 handler fn_8039D3E0 -- never dispatched in 6 500 driven frames
# (5z 27cn 52) -- hits. Dumps at f4 999 / f5 001 / f5 500 prove the write and its persistence; a wrong
# base shows up in the diff as three changed words at some OTHER address.
#
#   pwsh logs_ap/_probe_box6.ps1 -Tag box6
param(
    [string]$Tag = 'box6',
    [int]$Frames = 6600
)
$ErrorActionPreference = 'Stop'
Set-Location 'G:\Program\Project The Maybe(Not) Last Story'
$root = (Get-Location).Path

$cur = 'build\recomp\tls_runner.exe'
$h = (Get-FileHash $cur -Algorithm SHA256).Hash.Substring(0, 8)
if ($h -ne 'AA57FE31') { Write-Host "FAIL: runner is $h" -ForegroundColor Red; exit 9 }
if (@(Get-Process tls_runner -ErrorAction SilentlyContinue).Count) { Write-Host 'FAIL: runner alive' -ForegroundColor Red; exit 8 }

Get-ChildItem Env: | Where-Object { $_.Name -like 'TLS_*' } | ForEach-Object { Remove-Item "Env:\$($_.Name)" -ErrorAction SilentlyContinue }
Get-ChildItem build\recomp\memdump_f*_81640000_10000.bin -ErrorAction SilentlyContinue | Remove-Item -Force

# --- shot_arm's save rule, verbatim (line 170-175 of tools/shot_arm.ps1)
$saveDir = Join-Path $root 'SaveData\title\00010000\534c5345\data'
Remove-Item (Join-Path $saveDir 'savedata.dat'), (Join-Path $saveDir 'banner.bin'),
             (Join-Path $root 'SaveData\tmp\savedata.dat') -Force -ErrorAction SilentlyContinue
Get-ChildItem build\recomp\d3d11_screenshot_*.ppm -ErrorAction SilentlyContinue | Remove-Item -Force

$menu8 = '600-612:A,900-912:A,1200-1212:A,1440-1452:UP,1500-1512:A,1600-1612:A,1700-1712:A,1800-1812:A'
$env:TLS_INPUT_SCRIPT   = $menu8
$env:TLS_SHOT_GUEST     = '1'
$env:TLS_SHOT_FRAMES    = '5000,5300,5600,6000'
$env:TLS_AURORA         = '1'
$env:TLS_AURORA_PUBLISH = '1'
$env:TLS_POKE           = '81643278:453B8000:5000-6500;8164327C:453B8000:5000-6500;81643280:453B8000:5000-6500'
$env:TLS_MEM_DUMP_BIN   = '81640000,10000,4999:5001:5500'
$env:TLS_DUMP_AT_PC     = '8039D3E0:r3:64:8:4500'
$env:TLS_NAV            = '574.7,-619.1,4000,25,1'   # OBSERVE ONLY
$env:TLS_NAV_LOG_EVERY  = '1'

Write-Host "runner: $h  ARM: $Tag  (save deleted, aurora armed)"
Write-Host "TLS_POKE=$env:TLS_POKE"

(Get-Process -Id $PID).ProcessorAffinity = [IntPtr]0xFFF
$log = "logs_ap/nav_$Tag.log"
$t0 = Get-Date
& build\recomp\tls_runner.exe --window --minimized --frames $Frames *> $log
Write-Host ("BOX6 {0} done in {1:n1} min (exit {2})" -f $Tag, ((Get-Date) - $t0).TotalMinutes, $LASTEXITCODE)
Select-String -Path $log -Pattern '\[Poke\] armed|\[Poke\] frame 5000|handover' | Select-Object -First 6 | ForEach-Object { $_.Line }

Write-Host '--- op-2 handler hits'
$hits = Select-String -Path $log -Pattern '\[DumpAtPc\] pc=0x8039D3E0'
if (-not $hits) { Write-Host 'NO HIT' -ForegroundColor Yellow }
$hits | Select-Object -First 4 | ForEach-Object { $_.Line }

Write-Host '--- diff (poked address 0x81643278)'
& python logs_ap\_poke_diff.py 81643278 2>&1 | Out-Host

Write-Host '--- character position (must be the field family, not zeros)'
Select-String -Path $log -Pattern '\[Nav\] f(49|50|51)00 p=' | Select-Object -First 4 | ForEach-Object { $_.Line }
Write-Host 'BOX6 DONE'
