# Host quiescence check (phase 5, 2026-11-14).
#
# WHAT THIS IS FOR NOW (2026-11-20): a TIMING measurement, and nothing else. Pinned runs are valid under
# CPU load - `tools/shot_arm.ps1` and `tools/invariant.ps1` pin the core set themselves and the runner
# inherits it, so the gate and every navigation run may be taken with other applications open. This script
# is the precondition for a CPU/Gfx comparison (`flag_ab.ps1` refuses while it fails) and for nothing else.
# Do not make a session wait for it before a gate or a walk, and do not ask the owner to close applications
# for one. The one thing a pin cannot cover is a GPU-saturating game: that moves the boot enough to black
# the gate's popup frame, and `invariant.ps1` prints the GPU state into its log for exactly that reason.
#
# The history below is why the check exists at all. The gate and every speed A/B on this project assumed a
# quiet host, and that assumption cost
# three sessions' worth of numbers: the same binary read 46.9 / 61.8 / 69.9 / 75.5 ms of field CPU in
# four runs, and - measured 2026-11-14 - host load moves the guest's ENTRY PATH, not just the timing
# (Seq: Game at guest frame 780 / 960 / 1080 / 1380 instead of 1680, and 9 846 ... 404 706 vtx at guest
# 2100 for the same binary, script and environment). On a loaded host the gate fails all three
# attempts, which is "a loaded host, not a verdict" - so the check belongs BEFORE the run, not in the
# interpretation afterwards.
#
# It measures CPU consumed by processes other than this session's own tool chain over a short window
# and reports PASS/FAIL. Exit 0 = quiet enough, 1 = busy (and it names the offenders).
#
# Usage:
#   pwsh tools/host_quiet.ps1                 # 3 s window, 60 CPU-seconds budget
#   pwsh tools/host_quiet.ps1 -Seconds 5 -MaxBusySeconds 30
#   if (-not (pwsh tools/host_quiet.ps1)) { throw 'host busy: a speed run now would not be evidence' }
param(
    [int]$Seconds = 3,
    # How much of ONE core any single other process may use, on average, over the window. 0.5 means
    # half a core sustained - a game, a video call or a compiler. The first version of this check used
    # an absolute CPU-second budget (60 s per process) and PASSed a host whose game had just used
    # 2.56 CPU-s in 3 s, i.e. 85 % of a core: the unit was wrong, the threshold was not just loose.
    [double]$MaxCoreFraction = 0.5,
    # Processes that are part of this work and never count against the host.
    [string[]]$Ignore = @('pwsh', 'powershell', 'python', 'conhost', 'WindowsTerminal', 'OpenConsole')
)

$ErrorActionPreference = 'Stop'
# 2026-11-16 (dossier 5z 27t): `tls_runner` is OUR OWN run. Before this it was counted as "other
# load", so the check FAILed for the whole duration of any run - which reads as "the host went busy
# mid-run" and invites exactly the wrong conclusion. The check answers "is someone else competing with
# the runner", so the runner itself is ignored here.
$self = @('pwsh', 'powershell', 'python', 'python3', 'conhost', 'WindowsTerminal', 'OpenConsole',
          'tls_runner') + $Ignore

function Snapshot {
    $h = @{}
    foreach ($p in Get-Process -ErrorAction SilentlyContinue) {
        try { $h[$p.Id] = [double]$p.TotalProcessorTime.TotalSeconds } catch { }
    }
    return $h
}

$before = Snapshot
Start-Sleep -Seconds $Seconds
$after = Snapshot

$deltas = @()
foreach ($id in $after.Keys) {
    if (-not $before.ContainsKey($id)) { continue }
    $d = $after[$id] - $before[$id]
    if ($d -le 0.01) { continue }
    $name = try { (Get-Process -Id $id -ErrorAction Stop).ProcessName } catch { "pid$id" }
    if ($self -contains $name) { continue }
    $deltas += [pscustomobject]@{ Name = $name; Pid = $id; CpuSeconds = [math]::Round($d, 2) }
}

$total = 0.0
if ($deltas.Count -gt 0) { $total = ($deltas | Measure-Object CpuSeconds -Sum).Sum }
$budget = $MaxCoreFraction * $Seconds
$hot = @($deltas | Where-Object { $_.CpuSeconds -ge $budget } | Sort-Object CpuSeconds -Descending)

Write-Host ("host quiet check: {0} s window, {1:N2} CPU-s by other processes; a single process may use {2:N2} CPU-s (={3:P0} of one core)" -f `
    $Seconds, $total, $budget, $MaxCoreFraction)
if ($deltas.Count -gt 0) {
    ($deltas | Sort-Object CpuSeconds -Descending | Select-Object -First 5 |
        ForEach-Object { "  {0,-24} pid {1,-8} {2,8:N2} CPU-s = {3,6:P0} of one core" -f $_.Name, $_.Pid, $_.CpuSeconds, ($_.CpuSeconds / $Seconds) }) |
        Write-Host
}

if ($hot.Count -gt 0) {
    Write-Host ("FAIL - the host is busy: {0}" -f (($hot | ForEach-Object { "$($_.Name) ($($_.CpuSeconds) CPU-s)" }) -join ', ')) -ForegroundColor Red
    Write-Host '       A gate run or a speed A/B now is not evidence (AGENTS.md section 0 host rule):' -ForegroundColor Yellow
    Write-Host '       the workload itself moves with host load, not just the frame time.' -ForegroundColor Yellow
    exit 1
}
Write-Host 'PASS - no process is monopolising the CPU; a run now is attributable.' -ForegroundColor Green
exit 0
