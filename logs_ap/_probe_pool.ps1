# logs_ap/_probe_pool.ps1 - DUMP THE SCENARIO SCRIPT POOL (2026-11-28, forty-fourth session).
#
# WHY: 5z 27cn 52 closed the transition chain from three measurements, and the next deliverable it
# named is DATA-SIDE: find the scenario command 2 record in the map's own script data, name the
# container that holds it, and say what state that container needs. The field's own container
# (0x923E2410, id 0xD5, 63 commands, 5z 27ba) has none. The containers are packed BACK TO BACK in a
# pool - 5z 27az proved it from a dump of 0x923C8000..+0x10000 - so a dump of the whole pool region
# is the cheapest instrument that can enumerate every container the field loads and ask each one
# whether it contains opcode 2.
#
# This run drives NOTHING: no TLS_NAV, no waypoints, no lateral. It presses the 8-entry menu prefix
# and lets the intro play, exactly as _probe_evid.ps1 did when it caught the event end at f3236.
# It is a load-and-dump, not a walk, and no trajectory claim may be taken from it.
#
#   pwsh logs_ap/_probe_pool.ps1 -Tag pool1
param(
    [string]$Tag = 'pool1',
    [int]$Frames = 8500,
    [string]$DumpFrames = '5000:6000:8000'
)
$ErrorActionPreference = 'Stop'
Set-Location 'G:\Program\Project The Maybe(Not) Last Story'

$cur = 'build\recomp\tls_runner.exe'
$h = (Get-FileHash $cur -Algorithm SHA256).Hash.Substring(0, 8)
if ($h -ne 'AA57FE31') { Write-Host "FAIL: runner is $h, not AA57FE31" -ForegroundColor Red; exit 9 }
Write-Host "runner: $h (AA57FE31, no swap)"

if (Get-Process tls_runner -ErrorAction SilentlyContinue) {
    Write-Host 'FAIL: a tls_runner is already alive - never two in one tree' -ForegroundColor Red; exit 8
}
Get-ChildItem build\recomp\memdump_f*_923*.bin -ErrorAction SilentlyContinue | Remove-Item -Force

Remove-Item Env:\TLS_NAV, Env:\TLS_NAV_PROGRESS, Env:\TLS_NAV_WAYPOINTS, Env:\TLS_NAV_HDG,
    Env:\TLS_NAV_WALL_HOLD, Env:\TLS_NAV_WALL_FLIP, Env:\TLS_NAV_POSTFREE, Env:\TLS_NAV_CORRIDOR,
    Env:\TLS_NAV_CYCLE, Env:\TLS_NAV_AVOID, Env:\TLS_DUMP_AT_PC, Env:\TLS_DUMP_AT_PC_EVERY `
    -ErrorAction SilentlyContinue

# four 64 KB ranges = the 256 KB window around the pool base 5z 27az found (0x923C8000)
$env:TLS_MEM_DUMP_BIN = "923C0000,10000,$DumpFrames;923D0000,10000,$DumpFrames;923E0000,10000,$DumpFrames;923F0000,10000,$DumpFrames"
Write-Host "TLS_MEM_DUMP_BIN=$env:TLS_MEM_DUMP_BIN"

$menu8 = '600-612:A,900-912:A,1200-1212:A,1440-1452:UP,1500-1512:A,1600-1612:A,1700-1712:A,1800-1812:A'
$t0 = Get-Date
& pwsh -NoProfile -File tools/shot_arm.ps1 -Arm $Tag -Log "logs_ap/nav_$Tag.log" -Frames $Frames `
    -Shots '6000' -ScriptSpec $menu8 2>&1 | Out-Host
$rc = $LASTEXITCODE
Write-Host ("POOL probe {0} done in {1:n1} min (exit {2})" -f $Tag, ((Get-Date) - $t0).TotalMinutes, $rc)

Write-Host '--- handover / landing / dumps'
Select-String -Path "logs_ap/nav_$Tag.log" -Pattern 'handover|\[Nav\] f=  5000|\[MemDumpBin\] wrote' |
    Select-Object -First 20 | ForEach-Object { $_.Line }
Get-ChildItem build\recomp\memdump_f*_923*.bin | Select-Object Name, Length | Format-Table -AutoSize
