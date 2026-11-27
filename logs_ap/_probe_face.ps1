# logs_ap/_probe_face.ps1 - DUMP THE MODEL ROOT MATRICES THE GUEST HANDS GX (2026-11-27, 5z 27cn 45).
#
# WHY. §27cn 40 settled that no column predicts the walk: `yaw` is the camera, `fc` is `yaw` mirrored
# (§27cn 44), and `hd` is the outcome. So "aim the walk" cannot be built - unless the CHARACTER's own
# facing is readable, and the one place the game must hand it over is the GX position-matrix load.
#
# NO BUILD. `TLS_DUMP_AT_PC` takes `<pc>:<addr|rN>:<len>:<max>[:<minframe>]`, i.e. the dump address can be
# a REGISTER (recomp/replacements.c:5815). `GXLoadPosMtxImm` is 0x80618350 and its signature is
# `(Mtx mt, u32 id)`, so r3 is the 3x4 matrix pointer and r4 is the destination XF index. 900 hits at
# 848 model-root loads per frame (5z 27aq) is about one frame of loads, each written to its own
# `build/recomp/atpc_80618350_<n>_<addr>.bin` with a `[DumpAtPc] ... r3= r4= lr=` line.
#
# THE PLAYER'S MATRIX IS FOUND BY ITS TRANSLATION, not by guessing an index: the run also carries
# `TLS_NAV` in OBSERVE mode (writes no stick) so the `[Nav]` row at the dump frame prints the player's own
# position, and `_face_scan.py` keeps the matrices whose (x,z) sits on it.
#
#   pwsh logs_ap/_probe_face.ps1 -Tag face1 -At 5000
param(
    [string]$Tag = 'face1',
    [int]$Frames = 5100,
    [int]$At = 5000,
    [int]$Max = 900,
    # A stick window to make him WALK into the dump frame: at the field start he stands still, and a
    # standing player may not be in the load set at all (the first probe dumped 900 matrices with none
    # on him). e.g. -Leg '4200-5400:LUP'.
    [string]$Leg = ''
)
$ErrorActionPreference = 'Stop'
Set-Location 'G:\Program\Project The Maybe(Not) Last Story'

$cur = 'build\recomp\tls_runner.exe'
$h = (Get-FileHash $cur -Algorithm SHA256).Hash.Substring(0, 8)
if ($h -ne 'AA57FE31') { Write-Host "FAIL: runner is $h, not AA57FE31" -ForegroundColor Red; exit 9 }
Write-Host "runner: $h (AA57FE31, no swap)"

# A stale dump from a previous probe would be indistinguishable from this run's.
Get-ChildItem build\recomp\atpc_80618350_*.bin -ErrorAction SilentlyContinue | Remove-Item -Force
Write-Host "cleared old atpc_80618350 files"

# The nav block is scrubbed, then OBSERVE is armed: the law must not steer, it only has to print `p=`.
Remove-Item Env:\TLS_NAV_PROGRESS, Env:\TLS_NAV_WAYPOINTS, Env:\TLS_NAV_HDG, Env:\TLS_NAV_WALL_HOLD,
    Env:\TLS_NAV_WALL_FLIP, Env:\TLS_NAV_POSTFREE, Env:\TLS_NAV_CORRIDOR, Env:\TLS_NAV_CYCLE,
    Env:\TLS_NAV_AVOID, Env:\TLS_MEM_DUMP_BIN, Env:\TLS_DUMP_AT_PC_EVERY -ErrorAction SilentlyContinue
$env:TLS_NAV = "574.7,-619.1,$At,25,1"
$env:TLS_DUMP_AT_PC = "80618350:r3:48:${Max}:$At"
Write-Host "TLS_NAV=$env:TLS_NAV (observe)"
Write-Host "TLS_DUMP_AT_PC=$env:TLS_DUMP_AT_PC"

$menu8 = '600-612:A,900-912:A,1200-1212:A,1440-1452:UP,1500-1512:A,1600-1612:A,1700-1712:A,1800-1812:A'
$spec = $menu8
if ($Leg) { $spec = "$menu8,$Leg" }
$t0 = Get-Date
& pwsh -NoProfile -File tools/shot_arm.ps1 -Arm $Tag -Log "logs_ap/nav_$Tag.log" -Frames $Frames `
    -Shots "$At" -ScriptSpec $spec -ArmEnv 'TLS_NAV_LOG_EVERY=1' 2>&1 | Out-Host
$rc = $LASTEXITCODE
Write-Host ("FACE probe {0} done in {1:n1} min (exit {2})" -f $Tag, ((Get-Date) - $t0).TotalMinutes, $rc)

$n = @(Get-ChildItem build\recomp\atpc_80618350_*.bin -ErrorAction SilentlyContinue).Count
Write-Host "dumped $n matrices"
if ($n -gt 0) {
    & python logs_ap\_face_scan.py "logs_ap/nav_$Tag.log" $At 2>&1 | Out-Host
}
Write-Host 'FACE PROBE DONE'
