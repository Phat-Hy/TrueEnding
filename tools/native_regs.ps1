# The ARMED REGISTER CHECK (5c.46 AP-DS .. AP-DU): TLS_NATIVE_REGS=1;TLS_NATIVE_CHECK=1.
#
# It exists because the arming pair is a trap: TLS_NATIVE_REGS=1 ALONE ARMS NOTHING (the comparison
# lives inside tls_native_verify_piece, which needs the probe, which TLS_NATIVE_CHECK arms), and an
# unarmed run exits 0, reports handover 1680 and prints NO [NativePiece] line at all - "clean" and
# "never measured" look identical. This script fails instead of reporting clean in that case.
#
# THE CHARGE IS OFF BY DEFAULT, and that is not an oversight: the recorded register baseline
# (28 rows / 417 615 disagreeing calls at 3 520 frames, perf/regs_apdw2.log) was measured with the
# charge off - 80 279 663 piece calls against the gate's 77 327 968 with it. A REGISTER COUNT IS
# ONLY COMPARABLE AT A FIXED ROW SET *AND* A FIXED CHARGE SWITCH (AP-CX section 2), so -Charge is
# there to re-measure the other way deliberately, not to be turned on for convenience.
#
#   pwsh -NoProfile -File tools/native_regs.ps1 -Tag regs_next -Frames 3520
#   pwsh -NoProfile -File tools/native_regs.ps1 -Tag regs_trace -Frames 900 -TracePc 80075E00
#
# -TracePc sets TLS_NATIVE_TRACE_PC, which makes the eight-line report cap speak only for that row -
# the per-row summary line still counts every row. Read the table printed at the end: one line per
# disagreeing row with the FIRST disagreeing register, which names the mechanism (AP-DS section 3).
param(
    [Parameter(Mandatory=$true)][string]$Tag,
    [int]$Frames = 3520,
    [string]$TracePc = '',
    [switch]$Charge,
    [string]$ExtraEnv = ''
)
$ErrorActionPreference = 'Stop'
$root = Split-Path -Parent (Split-Path -Parent $MyInvocation.MyCommand.Path)
Set-Location $root

Get-ChildItem env: | Where-Object { $_.Name -like 'TLS_*' } | ForEach-Object { Remove-Item "env:$($_.Name)" -ErrorAction SilentlyContinue }
$env:TLS_AURORA         = '1'
$env:TLS_AURORA_PUBLISH = '1'
$env:TLS_NATIVE_CHECK   = '1'
$env:TLS_NATIVE_REGS    = '1'
if ($Charge) { $env:TLS_NATIVE_CHARGE = '1' } else { Remove-Item env:TLS_NATIVE_CHARGE -ErrorAction SilentlyContinue }
$env:TLS_INPUT_SCRIPT   = '600-612:A,900-912:A,1200-1212:A,1440-1452:UP,1500-1512:A,1600-1612:A,1700-1712:A,1800-1812:A'
if ($TracePc) { $env:TLS_NATIVE_TRACE_PC = $TracePc }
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

$log = Join-Path $root "logs_ap\perf\$Tag.log"
$exe = Join-Path $root 'build\recomp\tls_runner.exe'
if (-not (Test-Path $exe)) { Write-Host "FAIL: $exe not built" -ForegroundColor Red; exit 1 }

$qpc = Get-Date
& $exe --window --minimized --novsync --fps 60 --frames $Frames *> $log
$exit = $LASTEXITCODE
$wall = ((Get-Date) - $qpc).TotalSeconds

$armed = Select-String -Path $log -Pattern '^\[NativePiece\] [0-9]'
if (-not $armed) {
    Write-Host "[NativeRegs] THE PROTOCOL DID NOT ARM - no [NativePiece] summary, this run proves nothing." -ForegroundColor Red
    exit 2
}
$mem = Select-String -Path $log -Pattern '^\[NativeMem\]' | Select-Object -Last 1
$piece = $armed | Select-Object -Last 1
$table = Select-String -Path $log -Pattern '\*\* register file disagreed' | ForEach-Object { $_.Line }
$rows = @($table | ForEach-Object { ($_ -split ' ')[1] } | Sort-Object -Unique)
$calls = 0
foreach ($t in $table) { if ($t -match 'disagreed on (\d+) call') { $calls += [int]$matches[1] } }

Write-Host ("=== {0} ({1} frames, charge {2}) ===" -f $Tag, $Frames, ($(if ($Charge) { 'ON' } else { 'off' })))
Write-Host ("exit={0}  wall={1:N1}s  log: {2}" -f $exit, $wall, $log)
Write-Host ("ROWS {0}   DISAGREEING CALLS {1}" -f $rows.Count, $calls) -ForegroundColor Cyan
foreach ($t in ($table | Sort-Object)) { Write-Host ("  " + ($t -replace '\s+', ' ')) }
if ($mem)    { Write-Host ("  " + ($mem.Line    -replace '\s+', ' ')) }
if ($piece)  { Write-Host ("  " + ($piece.Line  -replace '\s+', ' ')) }
$mis = Select-String -Path $log -Pattern 'MISMATCH-PC|MISMATCH-LR|NON-RAM-STORE|JOURNAL-OVERFLOW|INLINE-LEFT-CHUNK|INLINE-RUNAWAY'
if ($mis) { Write-Host ("  {0} pc/lr/mem-family line(s)" -f $mis.Count) -ForegroundColor Yellow }
$reports = Select-String -Path $log -Pattern 'MISMATCH-REG' | ForEach-Object { $_.Line }
foreach ($r in ($reports | Select-Object -First 8)) { Write-Host ("  " + $r) }
exit 0
