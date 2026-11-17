# tools/nav_phase.ps1 - one unattended PHASE of the phase-6 navigation work.
#
# WHY (2026-11-18, fourteenth session): the loop in tools/nav_loop.py converges by measurement, and
# the interesting follow-up is always the same - stand AT the objective and interact (the untested half
# of 27au's negative).  Chaining them in one launch means nobody has to be awake between the two.
#
# What it does, in order:
#   1. run tools/nav_loop.py for -Iters legs toward -Target (pinned, same prefix/schedule every time);
#   2. read the LAST row for this tag from logs_ap/nav_loop.tsv;
#   3. if it converged (distance <= -Tol) run tools/nav_interact.py with the converged leg parameters,
#      which stops at the objective and presses A with the objective set sampled every 500 frames;
#      otherwise write the non-convergence into the log and stop (so the record says what happened).
#
# Every run inside is pinned by shot_arm's default -Affinity FFF, and each leg's script is archived
# under logs_ap/nav_scripts/ so any row of the TSV can be replayed.
param(
    [string]$Tag = 'B',
    [int]$Iters = 14,
    [string]$Target = '22.81,0,-368.17',
    [int]$Tol = 15,
    [int]$StartTurn = 1346,
    [int]$StartWalk = 671,
    [int]$Back = 600
)
$ErrorActionPreference = 'Stop'
$root = Split-Path -Parent (Split-Path -Parent $MyInvocation.MyCommand.Path)
Set-Location $root

Write-Host "=== nav_phase $Tag : $Iters legs toward $Target (tol $Tol) ==="
python tools/nav_loop.py --iters $Iters --target $Target --tag $Tag --tol $Tol `
    --start-turn $StartTurn --start-walk $StartWalk --back $Back
$loopRc = $LASTEXITCODE
Write-Host "nav_loop exit $loopRc"

$rows = @(Get-Content 'logs_ap/nav_loop.tsv' | Where-Object { $_ -match "^$Tag\t" })
if ($rows.Count -eq 0) { Write-Host "no rows for tag $Tag - stopping"; exit 2 }
$last = $rows[-1]
$f = $last -split "`t"
$dist = [double]$f[10]; $back = [int]$f[3]; $turn = [int]$f[4]; $dir = $f[5]; $walk = [int]$f[6]
$trans = $f[15]
Write-Host ("last leg: back=$back turn=$turn $dir walk=$walk  dist=$dist  transition=$trans")

if ($trans -eq 'yes') { Write-Host "A TRANSITION FIRED - phase 6 reached, no interact run"; exit 0 }

if ($dist -le $Tol) {
    Write-Host "converged (dist $dist) - standing at the objective and interacting"
    $at = 15000 + $back + $turn + $walk
    python tools/nav_interact.py --tag "$Tag-C" --back $back --turn $turn --dir $dir --walk $walk --at $at
    Write-Host "nav_interact exit $LASTEXITCODE"
} else {
    Write-Host "did not converge (dist $dist > $Tol) - recording that and stopping"
    Add-Content -Encoding utf8 'logs_ap/nav_phase.log' ("{0}`t{1}`tnotconverged`tdist={2}`tback={3}`tturn={4}`t{5}`twalk={6}" -f (Get-Date -Format s), $Tag, $dist, $back, $turn, $dir, $walk)
}
Write-Host "=== nav_phase $Tag done ==="
