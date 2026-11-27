# logs_ap/_probe_scratch.ps1 - READ THE MODEL-ROOT SCRATCH WITH THE VALIDATED DUMP (2026-11-27, 5z 27cn 48).
#
# WHY. §27cn 45 showed that `TLS_DUMP_AT_PC` at `GXLoadPosMtxImm` reaches the loads' REGISTERS (r4 in
# multiples of 3, so the function and the convention are right) but not their CONTENT. The model matrices
# live at FIXED addresses - the top four from that probe are below - and `TLS_MEM_DUMP_BIN` (which resolves
# through `resolve_guest_pointer`, host_runner.c:1387) dumps absolute addresses correctly. So this is the
# cheap no-build test the §45 note asked for: do those addresses hold valid rotation matrices, and does any
# of their translations track the player?
#
# THE WALK. The dump frames are inside the 20-entry prefix's OWN `7100-8800:LUP` window, where the character
# is known to be moving; `TLS_NAV` is in OBSERVE mode from 4 000 so the `[Nav]` row at each dump frame
# carries the player's position to compare against.
#
#   pwsh logs_ap/_probe_scratch.ps1 -Tag scratch1
param(
    [string]$Tag = 'scratch1',
    [int]$Frames = 8900,
    [string]$FramesList = '7200:7500:7800:8100:8400:8600:8750:8800'
)
$ErrorActionPreference = 'Stop'
Set-Location 'G:\Program\Project The Maybe(Not) Last Story'

$cur = 'build\recomp\tls_runner.exe'
$h = (Get-FileHash $cur -Algorithm SHA256).Hash.Substring(0, 8)
if ($h -ne 'AA57FE31') { Write-Host "FAIL: runner is $h, not AA57FE31" -ForegroundColor Red; exit 9 }
Write-Host "runner: $h (AA57FE31, no swap)"

Get-ChildItem build\recomp\memdump_f*_808*.bin -ErrorAction SilentlyContinue | Remove-Item -Force -ErrorAction SilentlyContinue

Remove-Item Env:\TLS_NAV_PROGRESS, Env:\TLS_NAV_WAYPOINTS, Env:\TLS_NAV_HDG, Env:\TLS_NAV_WALL_HOLD,
    Env:\TLS_NAV_WALL_FLIP, Env:\TLS_NAV_POSTFREE, Env:\TLS_NAV_CORRIDOR, Env:\TLS_NAV_CYCLE,
    Env:\TLS_NAV_AVOID, Env:\TLS_DUMP_AT_PC, Env:\TLS_DUMP_AT_PC_EVERY -ErrorAction SilentlyContinue
$env:TLS_NAV = '574.7,-619.1,4000,25,1'
# The four fixed model-load addresses §27cn 45's probe found (r4 = 3, 0, 0, 0), 48 bytes each, 8 frames.
$env:TLS_MEM_DUMP_BIN = ("0x808B7920,0x30,{0};0x80898FD0,0x30,{0};0x808AFDC0,0x30,{0};0x808B7CE0,0x30,{0}" -f $FramesList)
Write-Host "TLS_NAV=$env:TLS_NAV (observe from 4000)"
Write-Host "TLS_MEM_DUMP_BIN=$env:TLS_MEM_DUMP_BIN"

# The 20-entry prefix, unchanged: its own 7100-8800:LUP window is the walk.
$prefix = '600-612:A,900-912:A,1200-1212:A,1440-1452:UP,1500-1512:A,1600-1612:A,1700-1712:A,' +
          '1800-1812:A,3900-5100:LUP,5200-5450:A,6300-6550:A,6600-7100:LRIGHT,7100-8800:LUP,' +
          '8900-9100:A,10000-10200:A,10200-10700:LRIGHT,10700-12600:LUP,12700-12900:A,' +
          '13800-14000:A,14000-14500:LRIGHT'

$t0 = Get-Date
& pwsh -NoProfile -File tools/shot_arm.ps1 -Arm $Tag -Log "logs_ap/nav_$Tag.log" -Frames $Frames `
    -Shots '7200,8000' -ScriptSpec $prefix -ArmEnv 'TLS_NAV_LOG_EVERY=1' 2>&1 | Out-Host
$rc = $LASTEXITCODE
Write-Host ("SCRATCH probe {0} done in {1:n1} min (exit {2})" -f $Tag, ((Get-Date) - $t0).TotalMinutes, $rc)
$n = @(Get-ChildItem build\recomp\memdump_f*_808*.bin -ErrorAction SilentlyContinue).Count
Write-Host "dumped $n windows"
if ($n -gt 0) { & python logs_ap\_scratch_scan.py "logs_ap/nav_$Tag.log" 2>&1 | Out-Host }
Write-Host 'SCRATCH PROBE DONE'
