# The 300-frame native check (5c.46 AP-DD §3): the cheap filter that runs BEFORE the gate.
#
# It exists because a batch's most dangerous defects are invisible to every static instrument and show
# up only as a store mismatch: AP-DD's high-half-immediate bug (xoris/oris put the immediate in bits
# 16..31, and the table had shifted only two of them) passed the survey, the emitter and --check-rows,
# and the 300-frame run named it in eight MISMATCH-MEM lines at 0x80898FD4 for 8 seconds of wall time.
#
# It is NOT the gate. The gate (tools/invariant.ps1) is 3 520 frames and owns the references. This run
# reproduces the gate's STARTING CONDITIONS - the same input script, the same renderer switches, the
# save files deleted - and stops at a frame count that costs seconds, then reports every [NativeCheck]
# line by kind and pc. A batch with a clean 300-frame check still has to pass the gate; a batch with
# a dirty one must not be gated, because the gate would fail with the same line and cost 5 minutes.
#
#   pwsh -NoProfile -File tools/native_check.ps1 -Tag b20_chk300
#   pwsh -NoProfile -File tools/native_check.ps1 -Tag b20_chk900 -Frames 900
#
# Read the counters it prints against the accepted baseline: [NativeMem] "0 differing byte(s)" is the
# one that matters here; [NativeCharge] and [NativePiece] are per-batch evidence and are only
# comparable at a fixed row set (AP-CX §2).
param(
    [Parameter(Mandatory=$true)][string]$Tag,
    [int]$Frames = 300,
    [string]$ExtraEnv = ''
)
$ErrorActionPreference = 'Stop'
$root = Split-Path -Parent (Split-Path -Parent $MyInvocation.MyCommand.Path)
Set-Location $root

Get-ChildItem env: | Where-Object { $_.Name -like 'TLS_*' } | ForEach-Object { Remove-Item "env:$($_.Name)" -ErrorAction SilentlyContinue }
$env:TLS_AURORA         = '1'
$env:TLS_AURORA_PUBLISH = '1'
# The gate's own input script (tools/invariant.ps1 $INPUT), so the same content runs.
$env:TLS_INPUT_SCRIPT   = '600-612:A,900-912:A,1200-1212:A,1440-1452:UP,1500-1512:A,1600-1612:A,1700-1712:A,1800-1812:A'
if ($ExtraEnv) {
    foreach ($pair in ($ExtraEnv -split ';')) {
        $kv = $pair -split '=', 2
        if ($kv.Count -eq 2 -and $kv[0].Trim()) { Set-Item -Path ("env:" + $kv[0].Trim()) -Value $kv[1].Trim() }
    }
}

# The gate deletes these before it starts; a leftover save changes which title branch the guest takes.
Remove-Item (Join-Path $root 'SaveData\title\00010000\534c5345\data\savedata.dat') -Force -ErrorAction SilentlyContinue
Remove-Item (Join-Path $root 'SaveData\title\00010000\534c5345\data\banner.bin') -Force -ErrorAction SilentlyContinue
Remove-Item (Join-Path $root 'SaveData\tmp\savedata.dat') -Force -ErrorAction SilentlyContinue

$log = Join-Path $root "logs_ap\$Tag.log"
$exe = Join-Path $root 'build\recomp\tls_runner.exe'
if (-not (Test-Path $exe)) { Write-Host "FAIL: $exe not built" -ForegroundColor Red; exit 1 }

$qpc = Get-Date
& $exe --window --minimized --novsync --fps 60 --frames $Frames *> $log
$exit = $LASTEXITCODE
$wall = ((Get-Date) - $qpc).TotalSeconds

Write-Host "=== $Tag ($Frames frames) ==="
Write-Host ("exit={0}  wall={1:N1}s  log: {2}" -f $exit, $wall, $log)

$checks = Select-String -Path $log -Pattern '^\[NativeCheck\]'
if ($checks) {
    Write-Host ("[NativeCheck] {0} line(s) - THE BATCH IS NOT GATEABLE:" -f $checks.Count) -ForegroundColor Red
    $kinds = $checks | ForEach-Object { ($_.Line -split ' ')[3] } | Group-Object | Sort-Object Count -Descending
    foreach ($k in $kinds) { Write-Host ("  {0,-22} {1}" -f $k.Name, $k.Count) }
    $pcs = $checks | ForEach-Object { ($_.Line -split ' ')[2] } | Group-Object | Sort-Object Count -Descending
    foreach ($p in ($pcs | Select-Object -First 12)) { Write-Host ("  at {0}  {1} line(s)" -f $p.Name, $p.Count) }
    foreach ($c in ($checks | Select-Object -First 6)) { Write-Host ("  " + $c.Line) }
} else {
    Write-Host "[NativeCheck] 0 line(s) - clean" -ForegroundColor Green
}

foreach ($pat in @('^\[NativeCharge\]', '^\[NativeMem\]', '^\[NativePiece\] [0-9]', '^\[NativeInline\] [0-9]',
                   '^\[NativeLedger\] [0-9]', '^\[NativeSelftest\]')) {
    $line = Select-String -Path $log -Pattern $pat | Select-Object -Last 1
    if ($line) { Write-Host ("  " + ($line.Line -replace '\s+', ' ')) }
}
$mismatch = Select-String -Path $log -Pattern 'MISMATCH|NON-RAM-STORE|JOURNAL-OVERFLOW|INLINE-LEFT-CHUNK|INLINE-RUNAWAY'
if ($mismatch) { Write-Host ("  {0} mismatch-family line(s) total" -f $mismatch.Count) -ForegroundColor Red }
exit ([int]($checks.Count -ne 0))
