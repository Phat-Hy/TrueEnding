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
# 5c.46 AP-DG: THE PROTOCOL IS ARMED BY DEFAULT, because a check that is not armed is not a check.
# Measured: this script run without -ExtraEnv reported "[NativeCheck] 0 line(s) - clean" over a batch
# whose row wrote the GX FIFO (0xCC008000) through the external hook - the probe never ran, the log had
# no [NativePiece] line at all, and the gate then failed on 24 697 NON-RAM-STORE calls. -ExtraEnv can
# still override any of these (it is applied below, in order), and the run's own [NativePiece] summary
# is checked at the end: if the protocol did not arm, this script fails instead of reporting clean.
$env:TLS_NATIVE_CHECK = '1'
# 5c.46 AP-DH: AND SO IS THE CHARGE, because the GATE arms it and this script exists to reproduce the
# gate's conditions. It is also a measured necessity: a REGION row (a piece that contains a branch) runs
# the whole reachable instruction set in ONE block, loops included, and a loop only SUSPENDS at a back
# edge while the decrementer is exhausted - so with the charge off the body runs every iteration the
# ORIGINAL would have suspended on. Measured on the first region batch: the 2-frame boot journaled
# 13.7 M stores without charge against 424 k with it, and the store comparison is quadratic in the
# journal, so the frame cost 1 300 ms instead of 36 ms (a 3 520-frame check would have taken hours).
# Quotes from this script are comparable only against runs made the same way (AP-CX §2: a fixed row
# set AND a fixed charge switch). Pass -ExtraEnv "TLS_NATIVE_CHARGE=" to clear it deliberately.
$env:TLS_NATIVE_CHARGE = '1'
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
# 5c.46 AP-DG: AN UNARMED RUN IS NOT A CLEAN RUN. The only proof the protocol ran is the journal's own
# summary - [NativePiece] is printed by tls_native_probe_piece()'s accounting, so its absence means no
# probe ran and "[NativeCheck] 0 line(s)" says nothing at all (that is exactly how a GX-FIFO-writing row
# passed this script and then failed the gate on 24 697 NON-RAM-STORE calls).
$armed = Select-String -Path $log -Pattern '^\[NativePiece\] [0-9]'
if (-not $armed) {
    Write-Host "[NativeCheck] THE PROTOCOL DID NOT ARM - no [NativePiece] summary in the log, so this run proves nothing. Check TLS_NATIVE_CHECK." -ForegroundColor Red
    exit 2
}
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
