# logs_ap/_probe_ptrs.ps1 - DUMP THE PER-ENTRY SCRIPT POINTER ARRAY (2026-11-28, forty-fourth).
#
# WHY: probe 2 (logs_ap/_probe_state.ps1) decoded the map's scenario ENTRY table at 0x81642F90: 0x48-byte
# entries, each carrying a world position, radii, and (at +0x28) a pointer that walks by exactly 4 bytes
# per entry (0x809A093C, 0x809A0940, 0x809A0944, ...). That is a parallel ARRAY of per-entry words, and
# 0x809A093C is NOT inside the DOL image (the image ends at 0x808893A0), so the array is runtime BSS and
# must be dumped. It is the authoritative link from "the map's entry k" to "the script that entry runs",
# which is what 5z 27cn 52 asked for.
#
# Also fills the three arena holes left by probes 1-2 so every pointer the array yields can be read.
# Drives nothing: menu prefix + intro only.
#
#   pwsh logs_ap/_probe_ptrs.ps1 -Tag ptrs1
param(
    [string]$Tag = 'ptrs1',
    [int]$Frames = 6600,
    [string]$DumpFrames = '6000'
)
$ErrorActionPreference = 'Stop'
Set-Location 'G:\Program\Project The Maybe(Not) Last Story'

$cur = 'build\recomp\tls_runner.exe'
$h = (Get-FileHash $cur -Algorithm SHA256).Hash.Substring(0, 8)
if ($h -ne 'AA57FE31') { Write-Host "FAIL: runner is $h" -ForegroundColor Red; exit 9 }
if (Get-Process tls_runner -ErrorAction SilentlyContinue) { Write-Host 'FAIL: runner alive' -ForegroundColor Red; exit 8 }

Remove-Item Env:\TLS_NAV, Env:\TLS_NAV_PROGRESS, Env:\TLS_NAV_WAYPOINTS, Env:\TLS_NAV_HDG,
    Env:\TLS_NAV_WALL_HOLD, Env:\TLS_NAV_WALL_FLIP, Env:\TLS_NAV_POSTFREE, Env:\TLS_NAV_CORRIDOR,
    Env:\TLS_NAV_CYCLE, Env:\TLS_NAV_AVOID, Env:\TLS_DUMP_AT_PC, Env:\TLS_DUMP_AT_PC_EVERY `
    -ErrorAction SilentlyContinue

$env:TLS_MEM_DUMP_BIN = "809A0000,10000,$DumpFrames;92390000,10000,$DumpFrames;923A0000,10000,$DumpFrames;923B0000,10000,$DumpFrames"
Write-Host "TLS_MEM_DUMP_BIN=$env:TLS_MEM_DUMP_BIN"

$menu8 = '600-612:A,900-912:A,1200-1212:A,1440-1452:UP,1500-1512:A,1600-1612:A,1700-1712:A,1800-1812:A'
$t0 = Get-Date
& pwsh -NoProfile -File tools/shot_arm.ps1 -Arm $Tag -Log "logs_ap/nav_$Tag.log" -Frames $Frames `
    -Shots '6000' -ScriptSpec $menu8 2>&1 | Out-Host
Write-Host ("PTRS probe {0} done in {1:n1} min (exit {2})" -f $Tag, ((Get-Date) - $t0).TotalMinutes, $LASTEXITCODE)
Select-String -Path "logs_ap/nav_$Tag.log" -Pattern 'handover|\[MemDumpBin\] wrote' |
    Select-Object -First 10 | ForEach-Object { $_.Line }
