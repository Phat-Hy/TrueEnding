# Gate ONCE: run tools/invariant.ps1 (the gate itself - same exe, args, env, references) and stop the
# retry loop after attempt 1, for a bisect whose question is "does attempt 1's content frame move".
#
# 5c.46 AP-EL. This is NOT a replica: it invokes the gate script verbatim, so the attempt that produces
# the verdict is the gate's own attempt 1 (same TLS_* scrubbing, same TLS_SHOT_FRAMES/TLS_SHOT_GUEST,
# same --window --minimized --frames 3520, same references). It only declines the two RETRIES that the
# gate spends on a FAIL, which the bisect does not need once attempt 1 is deterministic - and it is
# deterministic on a quiet host: logs_ap/gate_b63_apel_full47.log is 3/3 identical, and AP-EK's failing
# gate was 2/2 identical. The LANDING gate is still run with all three attempts.
#
#   pwsh -NoProfile -File build/gate_once.ps1 -Log logs_ap/gate_b64_x.log
param(
    [Parameter(Mandatory=$true)][string]$Log,
    [int]$TimeoutMinutes = 30
)
$ErrorActionPreference = 'Stop'
$root = Split-Path -Parent (Split-Path -Parent $MyInvocation.MyCommand.Path)
Set-Location $root
$summary = "$Log.summary.tsv"
Remove-Item $summary -ErrorAction SilentlyContinue

$env:TLS_NATIVE_CHARGE = '1'; $env:TLS_NATIVE_CHECK = '1'; $env:TLS_NATIVE_SELFTEST = '1'
$env:TLS_NATIVE_LEDGER = '1'; $env:TLS_NATIVE_REGS = '1'

$qpc = Get-Date
$p = Start-Process -FilePath (Get-Command pwsh).Source `
     -ArgumentList @('-NoProfile', '-File', 'tools/invariant.ps1', '-Log', $Log) `
     -NoNewWindow -PassThru
$deadline = (Get-Date).AddMinutes($TimeoutMinutes)
$verdict = $null
while ((Get-Date) -lt $deadline) {
    Start-Sleep -Seconds 5
    if (Test-Path $summary) {
        $n = @(Get-Content $summary).Count
        if ($n -ge 2) { $verdict = ($n - 1); break }          # header + attempt line(s)
    }
    if ($p.HasExited) { break }
}
if ($null -eq $verdict) {
    if (-not $p.HasExited) { Stop-Process -Id $p.Id -Force -ErrorAction SilentlyContinue }
    Get-Process tls_runner -ErrorAction SilentlyContinue | Stop-Process -Force -ErrorAction SilentlyContinue
    Write-Host "gate_once: no attempt verdict within $TimeoutMinutes min - NOT evidence"
    exit 2
}
# Attempt 1's verdict exists. Stop the retry loop (attempt 2 may be in flight).
if (-not $p.HasExited) { Stop-Process -Id $p.Id -Force -ErrorAction SilentlyContinue }
Get-Process tls_runner -ErrorAction SilentlyContinue | Stop-Process -Force -ErrorAction SilentlyContinue
Start-Sleep -Seconds 2
$wall = [math]::Round(((Get-Date) - $qpc).TotalMinutes, 2)
$rows = @(Get-Content $summary | Select-Object -Skip 1)
Write-Host "gate_once: $Log  (attempts completed: $($rows.Count), wall ${wall} min)"
foreach ($r in $rows) { Write-Host "  $r" }
$last = $rows[-1] -split "`t"
$ok = ($last[2] -eq 'A81F3E35D32232C6CAF2B6AE07DA34203637CD18CFC9F4351128CB91F95372B2') -and
      ($last[3] -eq '54CB46BD379983EDA45B2FBCF60392D8EBF42349109BAECCD33FF6C6744F2AA8')
Write-Host ("gate_once: attempt-1 content {0} -> {1}" -f $last[3].Substring(0,8), $(if ($ok) { 'REFERENCE (PASS)' } else { 'MOVED (FAIL)' }))
exit ([int](-not $ok))
