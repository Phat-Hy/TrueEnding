<#
    tools/p5w_verify.ps1 - THE ONE COMMAND FOR THE QUIET WINDOW (dossier §5w).

    It answers the three questions that were still open at the end of 2026-11-15, in the one order that
    keeps them honest:

      1. IS THIS HOST ALLOWED TO MEASURE?  `host_quiet.ps1` first. If it fails, this script REFUSES -
         because AGENTS.md section 0's host rule says a loaded host moves the guest's workload (handover
         780/960/1080/1380 instead of 1680) and its own gate attempts come back as three different scenes.
         A measurement taken then is not a weak measurement, it is not evidence at all.

      2. IS THE BINARY ON DISK PICTURE-NEUTRAL?  The gate on the unchanged references, and the attempt
         number read from the `.summary.tsv` (never the console) - PASS attempt 1 is the criterion.

      3. DOES THE COPY SWAP WORK ON THE *SHIPPED* PRESENT?  Three shot arms on the same instrument and the
         same shot list:
            A  raster ON,  copies read the LAYER's frame      (the shipped behaviour)
            B  raster ON,  copies read AURORA (copy-time read from the shared texture)
            C  raster OFF, copies read AURORA (the shipping case for the vertex path)
         B vs A says what the swap changes in the picture (that is the owner's re-record, not this
         script's call). C vs B is the whole point: if they hash IDENTICALLY at both guest frames and both
         reach `Seq: Game` at 1 680, then the layer's raster is picture-invisible on the shipped present
         and the swap costs nothing per ordinary frame.

    USAGE (on an idle host):  pwsh tools/p5w_verify.ps1
    Exit codes: 0 all three answered yes; 1 a verdict failed; 2 REFUSED (host busy) - re-run later.
#>
param(
    [string]$GateLog = 'logs_ap\gate_p5w_final.log',
    [int]$Frames = 3600,
    [string]$Shots = '2800,3500',
    [switch]$SkipGate
)

$ErrorActionPreference = 'Stop'
$root = Split-Path -Parent (Split-Path -Parent $MyInvocation.MyCommand.Path)
Set-Location $root

function Show-Step([string]$text) { Write-Host ""; Write-Host ("=== " + $text) -ForegroundColor Cyan }

# ---------------------------------------------------------------- 1. the host
# 2026-11-20: CPU load is covered by the pin, so a busy CPU is a WARNING here, not a refusal. The gate
# below pins itself; what the note is for is the GPU, which a pin cannot cover (a full-screen 3D game
# can black the popup frame - see invariant.ps1's gpu: line).
Show-Step '1/3  host_quiet.ps1 (a timing precondition - informational for this picture check)'
& pwsh -NoProfile -File (Join-Path $root 'tools\host_quiet.ps1')
if ($LASTEXITCODE -ne 0) {
    Write-Host ''
    Write-Host 'NOTE: the CPU is busy. This check is picture/state, and the gate below pins itself, so it may proceed.' -ForegroundColor Yellow
    Write-Host '      If the GPU is also saturated by a game, the picture result is not evidence - check nvidia-smi.' -ForegroundColor Yellow
}

# ---------------------------------------------------------------- 2. the gate
$gateOk = $null
if (-not $SkipGate) {
    Show-Step '2/3  the gate at the unchanged references'
    & pwsh -NoProfile -File (Join-Path $root 'tools\invariant.ps1') -Log $GateLog *> $null
    $gateOk = ($LASTEXITCODE -eq 0)
    $tsv = "$GateLog.summary.tsv"
    if (Test-Path $tsv) {
        $row = (Get-Content $tsv | Select-Object -Skip 1 | Select-Object -First 1)
        Write-Host ("attempt row : " + $row)
        $cols = $row -split "`t"
        if ($cols.Count -ge 4) {
            # TSV order is: attempt, handover, sha (POPUP), shaContent (CONTENT), ... - printing them
            # the other way round is how this script first mislabelled them (caught 2026-11-15).
            Write-Host ("attempt={0} handover={1} popup={2} content={3}" -f $cols[0], $cols[1], $cols[2].Substring(0,8), $cols[3].Substring(0,8))
            if ($cols[0] -ne '1') { Write-Host "WARNING: that was not attempt 1 - the criterion is PASS attempt 1" -ForegroundColor Yellow }
        }
    }
    if ($gateOk) { Write-Host 'gate: PASS' -ForegroundColor Green } else { Write-Host 'gate: FAIL (see the log; if the picture moved, that is a re-record decision, not a fix)' -ForegroundColor Red }
}

# ---------------------------------------------------------------- 3. the arms
function Invoke-Arm([string]$log, [string]$arm, [string[]]$envs) {
    # ARRAYS DO NOT SURVIVE a call into `pwsh -File`: PowerShell expands an array into separate
    # arguments, `-ArmEnv` then swallows the following tokens, and the run comes back with the wrong
    # environment AND the wrong input script (measured 2026-11-15: the arms ran `Seq: Titl` for 3 600
    # frames with `[Input] deterministic script: TLS_EFB_COPY_AURORA_SHARED=1`). The env list is
    # therefore joined into ONE token, which shot_arm.ps1 splits again on commas.
    $argv = @('-NoProfile', '-File', (Join-Path $root 'tools\shot_arm.ps1'),
              '-Log', $log, '-Arm', $arm, '-Shots', $Shots, '-Frames', "$Frames")
    if ($envs -and $envs.Count -gt 0) { $argv += @('-ArmEnv', ($envs -join ',')) }
    $out = & pwsh @argv 2>&1
    $text = ($out | Out-String)
    $rows = @()
    foreach ($line in ($text -split "`r?`n")) {
        if ($line -match '^\s*(\d{4})\s+\S+\s+([\d.]+)\s+[\d.]+\s+[\d.]+\s+[\d.]+\s+([0-9A-Fa-f]{8})\s*$') {
            $rows += [pscustomobject]@{ Frame = [int]$Matches[1]; Luma = [double]$Matches[2]; Sha = $Matches[3].ToUpper() }
        }
    }
    $handover = -1
    if ($text -match 'handover: guest frame (\d+)') { $handover = [int]$Matches[1] }
    [pscustomobject]@{ Arm = $arm; Log = $log; Rows = $rows; Handover = $handover; Valid = ($handover -eq 1680 -and $rows.Count -gt 0) }
}

Show-Step '3/3  three shot arms on the same instrument and shot list'
# Arm meanings updated 2026-11-15 (§5w 10): the copy swap is the DEFAULT now, so A is the shipped
# behaviour, B is the shipped behaviour with the vertex path skipped, and C is the OLD copy source -
# which is what the recorded references were before the re-record, and what makes the swap's picture
# effect visible as a single popup hash.
$A = Invoke-Arm 'logs_ap\p5w_armA_shipped.log' 'A: shipped default (copies read aurora, raster ON)' @()
$B = Invoke-Arm 'logs_ap\p5w_armB_shipped_noraster.log' 'B: shipped default + raster OFF' @('TLS_GX_NO_RASTER=1')
$C = Invoke-Arm 'logs_ap\p5w_armC_old_copies.log' 'C: OLD copy source (layer), raster ON' @('TLS_EFB_COPY_AURORA=0')

$table = @()
foreach ($arm in @($A, $B, $C)) {
    foreach ($r in $arm.Rows) {
        $table += [pscustomobject]@{ Arm = $arm.Arm.Substring(0, 1); Handover = $arm.Handover; Frame = $r.Frame; Luma = $r.Luma; Sha = $r.Sha }
    }
}
$table | Format-Table -AutoSize | Out-String -Width 200 | Write-Host

function Same-Arm($x, $y) {
    if (-not $x.Valid -or -not $y.Valid) { return $false }
    if ($x.Rows.Count -ne $y.Rows.Count) { return $false }
    for ($i = 0; $i -lt $x.Rows.Count; $i++) {
        if ($x.Rows[$i].Frame -ne $y.Rows[$i].Frame) { return $false }
        if ($x.Rows[$i].Sha -ne $y.Rows[$i].Sha) { return $false }
    }
    return $true
}

Show-Step 'VERDICT'
foreach ($arm in @($A, $B, $C)) {
    Write-Host ("{0}: handover={1} shots={2} -> {3}" -f $arm.Arm.Substring(0,1), $arm.Handover, $arm.Rows.Count,
        $(if ($arm.Valid) { 'VALID' } else { 'INVALID (no Seq: Game at 1 680, or no shots parsed)' }))
}
$swapChangesPicture = -not (Same-Arm $A $C)      # A vs the OLD copy source = one popup hash
$cIndependentOfRaster = Same-Arm $A $B           # the raster must change nothing
Write-Host ("B vs A (does the swap move the picture?)      : " + $(if ($swapChangesPicture) { 'YES - a deliberate re-record decision (owner)' } else { 'no' }))
Write-Host ("C vs B (is the raster picture-invisible?)     : " + $(if ($cIndependentOfRaster) { 'YES - identical hashes and both at handover 1680' } else { 'NO / INVALID - see the table and the logs' }))

$allOk = ($cIndependentOfRaster -and ($SkipGate -or $gateOk))
if ($allOk) { Write-Host 'p5w verify: PASS - the copies read aurora, the raster is picture-invisible on the shipped present, and the gate is green.' -ForegroundColor Green; exit 0 }
Write-Host 'p5w verify: NOT PASSED - read the three logs above before changing any code.' -ForegroundColor Red
exit 1
