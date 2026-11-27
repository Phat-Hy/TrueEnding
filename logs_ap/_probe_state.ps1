# logs_ap/_probe_state.ps1 - DUMP THE SCENARIO STATE + THE ARENA AROUND IT (2026-11-28, forty-fourth).
#
# WHY: the pool dump (probe 1, logs_ap/_probe_pool.ps1) found the containers back to back from
# 0x923E2340 but a 4-byte slide over the whole arena produces ~3 400 candidate parses, most of them
# false (a container body re-parses at small offsets). The authoritative link from "the map's entry
# table" to "which script container does this entry run" is the scenario state: `fn_80399148` walks
# `count = *(state+0xE4)` entries of 0x48 bytes at `*(state+0xE8)`, and the script a ready entry runs
# comes through the slot record at `state+0x100 + idx*12` (tools/scen_entries.py's own header).
#
# So this run dumps 0x81640000..0x81660000 (the entry table 5z 27az used lives at 0x81642F90) and
# widens the arena window by 64 KB on each side of probe 1's, so every container a slot points at can
# be read out of the SAME pair of runs.
#
# It drives nothing. Menu prefix + intro only, like probe 1.
#
#   pwsh logs_ap/_probe_state.ps1 -Tag state1
param(
    [string]$Tag = 'state1',
    [int]$Frames = 6600,
    [string]$DumpFrames = '6000'
)
$ErrorActionPreference = 'Stop'
Set-Location 'G:\Program\Project The Maybe(Not) Last Story'

$cur = 'build\recomp\tls_runner.exe'
$h = (Get-FileHash $cur -Algorithm SHA256).Hash.Substring(0, 8)
if ($h -ne 'AA57FE31') { Write-Host "FAIL: runner is $h, not AA57FE31" -ForegroundColor Red; exit 9 }
if (Get-Process tls_runner -ErrorAction SilentlyContinue) {
    Write-Host 'FAIL: a tls_runner is already alive' -ForegroundColor Red; exit 8
}
Get-ChildItem build\recomp\memdump_f*_81*.bin, build\recomp\memdump_f*_924*.bin, build\recomp\memdump_f*_9238*.bin -ErrorAction SilentlyContinue | Remove-Item -Force

Remove-Item Env:\TLS_NAV, Env:\TLS_NAV_PROGRESS, Env:\TLS_NAV_WAYPOINTS, Env:\TLS_NAV_HDG,
    Env:\TLS_NAV_WALL_HOLD, Env:\TLS_NAV_WALL_FLIP, Env:\TLS_NAV_POSTFREE, Env:\TLS_NAV_CORRIDOR,
    Env:\TLS_NAV_CYCLE, Env:\TLS_NAV_AVOID, Env:\TLS_DUMP_AT_PC, Env:\TLS_DUMP_AT_PC_EVERY `
    -ErrorAction SilentlyContinue
# the ENTRIES region is inside 0x81640000..+0x10000; the arena is widened below and above probe 1's
$env:TLS_MEM_DUMP_BIN = ("81640000,10000,$DumpFrames;81650000,10000,$DumpFrames;" +
                         "92380000,10000,$DumpFrames;92400000,10000,$DumpFrames")
Write-Host "TLS_MEM_DUMP_BIN=$env:TLS_MEM_DUMP_BIN"

$menu8 = '600-612:A,900-912:A,1200-1212:A,1440-1452:UP,1500-1512:A,1600-1612:A,1700-1712:A,1800-1812:A'
$t0 = Get-Date
& pwsh -NoProfile -File tools/shot_arm.ps1 -Arm $Tag -Log "logs_ap/nav_$Tag.log" -Frames $Frames `
    -Shots '6000' -ScriptSpec $menu8 2>&1 | Out-Host
$rc = $LASTEXITCODE
Write-Host ("STATE probe {0} done in {1:n1} min (exit {2})" -f $Tag, ((Get-Date) - $t0).TotalMinutes, $rc)
Select-String -Path "logs_ap/nav_$Tag.log" -Pattern 'handover|\[MemDumpBin\] wrote' |
    Select-Object -First 12 | ForEach-Object { $_.Line }
