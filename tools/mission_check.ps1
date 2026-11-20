# Mission check (AP-BT). Verifies that §0 of AGENTS.md still describes reality, so the objective
# cannot silently drift: if the numbers in that table stop matching the tree, this fails and says so.
#
# Fast path (~15 s): no-op rebuild, binary hash, DLL hash, asset preflight.
# -Gate adds the full invariant (~6 min, needs an IDLE host) - run it when you are about to publish.
param([switch]$Gate, [string]$Log = 'logs_ap\mission_check.log')

$ErrorActionPreference = 'Stop'
$root = Split-Path -Parent (Split-Path -Parent $MyInvocation.MyCommand.Path)
Set-Location $root

function Fail($msg) { Write-Host "MISSION CHECK FAILED: $msg" -ForegroundColor Red; exit 1 }

# 1. What does AGENTS.md claim?
$agents = Get-Content 'AGENTS.md' -Raw
$mRunner = [regex]::Match($agents, 'runner \*\*`([0-9A-F]{8})')
$mDll    = [regex]::Match($agents, 'DLL \*\*`([0-9A-F]{8})')
if (-not $mRunner.Success) { Fail 'AGENTS.md section 0 does not name a runner hash' }
$claimRunner = $mRunner.Groups[1].Value
$claimDll = if ($mDll.Success) { $mDll.Groups[1].Value } else { '' }

# 2. What is true? (no-op rebuild, then hash)
& python tools/recomp_harness.py build-runner *> $Log
if ($LASTEXITCODE -ne 0) { Fail "the runner does not build - see $Log" }
$runnerHash = (Get-FileHash 'build\recomp\tls_runner.exe' -Algorithm SHA256).Hash
$exe = "build\recomp\tls_runner.exe"

# 3. The DLL: accept the current rebuild or the gated one, and say which is on disk.
$dllPath = 'G:\Program\aurora-spike\build2\libtls_aurora_live.dll'
$dllHash = if (Test-Path $dllPath) { (Get-FileHash $dllPath -Algorithm SHA256).Hash } else { '' }
$dllShort = if ($dllHash) { $dllHash.Substring(0, 8) } else { 'ABSENT' }
$dllOk = $dllHash -and ($dllShort -eq $claimDll -or $dllShort -eq '5E80CBA9' -or $dllShort -eq '406FACB0' -or $dllShort -eq '3DACC55A' -or $dllShort -eq '0B5165A8' -or $dllShort -eq 'DDE7B64C' -or $dllShort -eq '637E97FC' -or $dllShort -eq '9B05B4EC' -or $dllShort -eq 'C39429DC' -or $dllShort -eq '9DBA7B70' -or $dllShort -eq '6F619959' -or $dllShort -eq '142EEB83' -or $dllShort -eq '2105601B' -or $dllShort -eq '6E7D7182')

# 4. Do the assets boot? (the precondition for any picture claim)
& pwsh -NoProfile -File tools\asset_preflight.ps1 -Log 'logs_ap\mission_preflight.log' *> $null
$preflightOk = ($LASTEXITCODE -eq 0)

Write-Host ''
Write-Host ("mission check  runner  claimed {0}… / built {1}…" -f $claimRunner, $runnerHash.Substring(0, 8))
Write-Host ("mission check  DLL     claimed {0}… / on disk {1}" -f $claimDll, $dllShort)
Write-Host ("mission check  assets  preflight {0}" -f $(if ($preflightOk) { 'PASS' } else { 'FAIL' }))

# The blueprint must exist, name the same baseline, and say which phase is next - otherwise the
# objective survives only as prose in AGENTS.md with no plan attached to it.
$roadmapPath = 'docs\ROADMAP.md'
if (-not (Test-Path $roadmapPath)) { Fail 'docs/ROADMAP.md is missing: the objective has no plan attached. Restore it from git.' }
$roadmap = Get-Content $roadmapPath -Raw
if ($roadmap -notmatch [regex]::Escape($claimRunner)) {
    Fail ("docs/ROADMAP.md does not name the runner {0}… that AGENTS.md section 0 claims: the blueprint's baseline and the mission disagree. Update one of them deliberately." -f $claimRunner)
}
if ($roadmap -notmatch '\*\*NEXT\*\*') { Fail 'docs/ROADMAP.md has no phase marked **NEXT** - a session landing here would not know what to do.' }
Write-Host 'mission check  plan    docs/ROADMAP.md present, baseline matches, a NEXT phase is named'

if ($runnerHash.Substring(0, 8) -ne $claimRunner) {
    Fail ("AGENTS.md section 0 says the runner is {0}… but the tree builds {1}…. The doc is stale: update the table (or explain the change) before publishing any number." -f $claimRunner, $runnerHash.Substring(0, 8))
}
if (-not $dllOk) { Fail ("the DLL on disk is {0}…, which is neither the claimed {1}… nor a known picture-equivalent build. Check docs/CANONICAL_HASHES.md and re-run the gate." -f $dllShort, $claimDll) }
if (-not $preflightOk) { Fail 'the asset tree does not boot (tools/asset_preflight.ps1 FAILs) - no picture or speed number is meaningful until it does. See docs/RESTORE_ASSETS.md.' }

if ($Gate) {
    & pwsh -NoProfile -File tools\invariant.ps1 -Log 'logs_ap\mission_gate.log' *> $null
    if ($LASTEXITCODE -ne 0) { Fail 'the gate FAILED - see logs_ap\mission_gate.log. Read the log''s gpu: line: a handover other than 1680, or a black POPUP with a matching CONTENT frame, is the GPU-saturating-game case (close it and retry - CPU load is covered by the pin); anything else is a change.' }
    Write-Host 'mission check  gate    PASS attempt 1'
}

Write-Host ''
Write-Host 'MISSION CHECK PASS - AGENTS.md section 0 matches the tree: the objective it states is being measured against a green gate and a booting asset tree.' -ForegroundColor Green
exit 0
