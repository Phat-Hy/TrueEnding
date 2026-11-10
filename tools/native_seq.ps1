# Short-frame divergence probe for bisecting a row set the gate flags (5c.46 AP-ER lesson (ff)).
#
# This is NOT a gate and must never be read as one. It runs the runner with the GATE'S OWN
# environment (the five TLS_NATIVE_* switches, aurora promoted, the gate's input script, the save
# deleted) at a shorter --frames count and reports only the guest's own signals:
#
#   * `[TLS Frame <n>] Seq: Game` - the handover frame. The clean timeline reaches Game at 1 680,
#     so a 600-frame run must show NO `Seq: Game` at all. A run that reaches Game at 540 has
#     diverged EARLIER and WORSE, which is how AP-ER's unidentified second defect presents.
#   * `[TLS WARNING] abort() called from LR=...` - the guest's own abort(). No [NativeCheck]
#     counter covers it (AP-ER lesson (dd)).
#
# Charge is ON by default because the charge changes the timeline by construction (AP-CX §2) and
# the defect only reproduces on the gate's timeline. -NoCharge is the control that demonstrates
# exactly that (a charge-off 600-frame run is clean on the same rows).
#
#   pwsh -NoProfile -File tools/native_seq.ps1 -Log logs_ap/bisect_x.log -Frames 600
param(
    [Parameter(Mandatory=$true)][string]$Log,
    [int]$Frames = 600,
    [switch]$NoCharge,
    [string]$ExtraEnv = ''
)
$ErrorActionPreference = 'Stop'
$root = Split-Path -Parent (Split-Path -Parent $MyInvocation.MyCommand.Path)
Set-Location $root

Get-ChildItem env: | Where-Object { $_.Name -like 'TLS_*' } | ForEach-Object { Remove-Item "env:$($_.Name)" -ErrorAction SilentlyContinue }
$env:TLS_AURORA         = '1'
$env:TLS_AURORA_PUBLISH = '1'
$env:TLS_NATIVE_CHECK     = '1'
$env:TLS_NATIVE_SELFTEST  = '1'
$env:TLS_NATIVE_LEDGER    = '1'
$env:TLS_NATIVE_REGS      = '1'
if (-not $NoCharge) { $env:TLS_NATIVE_CHARGE = '1' }
$env:TLS_INPUT_SCRIPT   = '600-612:A,900-912:A,1200-1212:A,1440-1452:UP,1500-1512:A,1600-1612:A,1700-1712:A,1800-1812:A'
if ($ExtraEnv) {
    foreach ($pair in ($ExtraEnv -split ';')) {
        $kv = $pair -split '=', 2
        if ($kv.Count -eq 2 -and $kv[0].Trim()) { Set-Item -Path ("env:" + $kv[0].Trim()) -Value $kv[1].Trim() }
    }
}

# The gate deletes the save (and the staging copy) before every attempt: a stale save takes the
# CONTINUE path and measures a different timeline.
$SAVE_DIR  = Join-Path $root 'SaveData\title\00010000\534c5345\data'
$SAVE_FILE = Join-Path $SAVE_DIR 'savedata.dat'
$BANNER    = Join-Path $SAVE_DIR 'banner.bin'
$TMP_SAVE  = Join-Path $root 'SaveData\tmp\savedata.dat'
Remove-Item $SAVE_FILE, $BANNER, $TMP_SAVE -Force -ErrorAction SilentlyContinue

$exe = Join-Path $root 'build\recomp\tls_runner.exe'
$logPath = Join-Path $root $Log
New-Item -ItemType Directory -Force -Path (Split-Path $logPath) | Out-Null
$qpc = Get-Date
& $exe --window --minimized --frames $Frames *> $logPath
$code = $LASTEXITCODE
$wall = [math]::Round(((Get-Date) - $qpc).TotalSeconds, 1)

$seq = @(Select-String -Path $logPath -Pattern '\[TLS Frame\s+(\d+)\] Seq: (\S+)' |
         ForEach-Object { [pscustomobject]@{ Frame = [int]$_.Matches[0].Groups[1].Value
                                             Seq   = $_.Matches[0].Groups[2].Value } })
$game = @($seq | Where-Object { $_.Seq -eq 'Game' })
$abortLines = @(Select-String -Path $logPath -Pattern 'abort\(\) called from LR=(\S+)')
$firstAbort = if ($abortLines.Count -gt 0) {
    # the abort print has no frame number; report the preceding `[TLS Frame` stamp if there is one
    $idx = @(Select-String -Path $logPath -Pattern 'abort\(\) called')[0].LineNumber
    $prev = @(Select-String -Path $logPath -Pattern '\[TLS Frame\s+(\d+)\]' |
              Where-Object { $_.LineNumber -lt $idx })
    if ($prev.Count -gt 0) { [int]$prev[-1].Matches[0].Groups[1].Value } else { -1 }
} else { -1 }

$trace = ($seq | ForEach-Object { '{0}:{1}' -f $_.Frame, $_.Seq }) -join ' '
$handover = if ($game.Count -gt 0) { $game[0].Frame } else { -1 }
Write-Host ("{0}  frames={1} charge={2} exit={3} wall={4}s" -f $Log, $Frames, $(if ($NoCharge) { 'OFF' } else { 'ON' }), $code, $wall)
Write-Host ("  handover={0}  abort={1} (first near frame {2})" -f $handover, $abortLines.Count, $firstAbort)
Write-Host ("  seq: {0}" -f $trace)
if ($handover -ge 0) { Write-Host '  VERDICT: DIVERGED (Seq: Game before 1 680)' -ForegroundColor Red }
elseif ($abortLines.Count -gt 0) { Write-Host '  VERDICT: DIVERGED (guest abort)' -ForegroundColor Red }
else { Write-Host '  VERDICT: clean at this frame count' -ForegroundColor Green }
exit ([int](($handover -ge 0) -or ($abortLines.Count -gt 0)))
