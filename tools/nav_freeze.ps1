<#
    tools/nav_freeze.ps1 - did the autopilot's run actually MOVE?

    WHY THIS EXISTS (2026-11-22, twenty-second session, dossier 5z 27bu). Two 52 000-frame runs
    (`nav_leg9b`, `nav_leg9c`) wrote the stick from guest 14 000 and the character never left its
    start: `(-35.9,0.0,-40.2)` for 28 000 frames, `lx` flipping, 12 jams, 9 sweeps, 0.0 units of
    displacement. That is the input-ignored state of 27bc's probe and 27z's tutorial card - and it
    happened at **handover 1 680**, which the dossier had recorded as the safe case (p8_drive13 froze
    at 780). A frozen run reads in every table as a catastrophic law result (`leg9b`: legs 1-2 timed
    out at 487 and 541 units) when it is not evidence about the law at all.

    A run is FROZEN when the player's own position moves less than `-MinUnits` over the first
    `-Samples` `[Nav]` samples (default 40 samples = ~2 400 driven frames, 5 units).

    Usage:
        pwsh tools/nav_freeze.ps1 -Log logs_ap/nav_leg9b.log        # exits 4 if frozen
        pwsh tools/nav_freeze.ps1 -Log logs_ap/nav_leg9.log
#>
param(
    [Parameter(Mandatory = $true)][string]$Log,
    [int]$Samples = 40,
    [double]$MinUnits = 5.0
)
$ErrorActionPreference = 'Stop'

if (-not (Test-Path $Log)) {
    Write-Host "FAIL: no log at $Log" -ForegroundColor Red
    exit 3
}
$xs = New-Object System.Collections.Generic.List[double]
$zs = New-Object System.Collections.Generic.List[double]
foreach ($line in (Get-Content $Log -TotalCount 200000)) {
    if ($xs.Count -ge $Samples) { break }
    if ($line -match '^\[Nav\] f\d+ p=\(([-0-9.]+),([-0-9.]+),([-0-9.]+)\)') {
        $xs.Add([double]$Matches[1]); $zs.Add([double]$Matches[3])
    }
}
if ($xs.Count -lt 6) {
    Write-Host ("nav_freeze: only {0} samples - not a driven run, nothing to judge" -f $xs.Count)
    exit 0
}
$span = 0.0
for ($i = 1; $i -lt $xs.Count; $i++) {
    $dx = $xs[$i] - $xs[0]; $dz = $zs[$i] - $zs[0]
    $d = [math]::Sqrt($dx * $dx + $dz * $dz)
    if ($d -gt $span) { $span = $d }
}
if ($span -lt $MinUnits) {
    Write-Host ("FAIL: RUN INVALID - the character moved {0:N1} units over its first {1} driven samples (from ({2:N1},{3:N1})): the input-ignored state, not a law result (5z 27bc/27z/27bu)" -f $span, $xs.Count, $xs[0], $zs[0]) -ForegroundColor Red
    exit 4
}
Write-Host ("nav_freeze: PASS - {0:N1} units of movement over the first {1} driven samples" -f $span, $xs.Count)
exit 0
