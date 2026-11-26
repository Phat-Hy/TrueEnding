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

    THE WINDOW IS SCALED BY THE LOG'S OWN CADENCE (2026-11-26, 5z 27cn 34). `-Samples` counts SAMPLES,
    and the 40 was calibrated on the recorded 60-frame cadence - but every wall-arm run carries
    `TLS_NAV_LOG_EVERY=1`, where 40 samples are 40 FRAMES. `nav_fliphold1` booted to the (97.5,-182.9)
    landing, where the first scripted stretch moves him only ~1.5 u in 40 frames, and was voided as
    "the input-ignored state" while it had walked 200+ units by f16 000 and thrown him off the wall. The
    default is now rescaled so 40 samples keeps meaning ~2 400 driven frames; an explicit -Samples is
    still taken literally.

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
# The cadence the run itself reported, so the window is frames and not samples.
$samples = $Samples
if (-not $PSBoundParameters.ContainsKey('Samples')) {
    $per = 60
    foreach ($line in (Get-Content $Log -TotalCount 120000)) {
        if ($line -match 'log cadence: every (\d+) frame') { $per = [int]$Matches[1]; break }
    }
    if ($per -lt 1) { $per = 60 }
    if ($per -lt 60) { $samples = [int][math]::Ceiling($Samples * 60.0 / $per) }
}
$xs = New-Object System.Collections.Generic.List[double]
$zs = New-Object System.Collections.Generic.List[double]
foreach ($line in (Get-Content $Log -TotalCount 400000)) {
    if ($xs.Count -ge $samples) { break }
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
# THE GUEST MUST STAY IN THE FIELD (2026-11-22, 5z 27bx). `nav_r3` walked 614 units from a START the
# field has never had - `(46.4,0,120.3)`, the opposite side of the map - and by f28 020 the runner
# printed `Seq: Titl`: the guest had returned to the title screen and the law was driving a menu. The
# position keeps moving in that state, so the freeze check passes; the MODE is what says the run is not
# field evidence. The last-only test was not enough (`nav_r3` ends on Game again after the return), so
# ANY non-Game row after the field is reached voids the run.
$seenGame = $false; $left = $null; $leftAt = 0
foreach ($line in (Get-Content $Log)) {
    if ($line -match '\[TLS Frame (\d+)\] Seq: (\w+)') {
        $f = [int]$Matches[1]; $s = $Matches[2]
        if ($s -eq 'Game') { $seenGame = $true }
        elseif ($seenGame -and -not $left) { $left = $s; $leftAt = $f }
    }
}
if ($left) {
    Write-Host ("FAIL: RUN INVALID - the guest left the field for `Seq: {0}` at frame {1} (after reaching Game): a title return, a reload or a scripted exit, so the walk after it is not field evidence (5z 27bx)" -f $left, $leftAt) -ForegroundColor Red
    exit 5
}
Write-Host ("nav_freeze: PASS - {0:N1} units of movement over the first {1} driven samples (Seq: Game throughout)" -f $span, $xs.Count)
exit 0
