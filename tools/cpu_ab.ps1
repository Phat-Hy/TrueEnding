<#
    tools/cpu_ab.ps1 - read `TLS_CPU_AB_TOGGLE`'s per-arm rows out of a runner log and compare the
    CPU column between arms. The CPU-side twin of what `flag_ab.ps1` does for two-run renderer pairs.

    WHY THIS EXISTS (2026-11-16, dossier 5z 23). This host fails `host_quiet.ps1` for whole sessions,
    and the project's rule is that a speed number is only evidence as an interleaved pair on ONE
    binary. That was solved for the renderer in 5z 16 (`TLS_AURORA_AB_TOGGLE` alternates the setting
    every N fed frames inside one run), but every GUEST-side change still needed two runs, so on a
    loaded host it could not be priced at all - which is most of why the guest CPU work has stalled.

    `recomp/host_runner.c` sets, once per frame,
    `g_cpu_ab_arm = ((frame / TLS_CPU_AB_TOGGLE) % 2) ? TLS_CPU_AB_ARM1 : 0` (inverted when
    `TLS_CPU_AB_INVERT` is set) and prints `| CpuAB: arm A` on the per-frame row, and
    `dolrecomp_dispatch_replacement` skips diagnostics according to the arm's bits. A row is ONE
    frame's timing (not a mean over 30), and the arm is held constant for TLS_CPU_AB_TOGGLE
    consecutive frames, so each row belongs to exactly one arm and nothing is smeared across a
    boundary.

    WHAT THE OUTPUT DOES AND DOES NOT SAY.
      * It compares arms of ONE run, so host drift lands on all of them; that is the whole point.
      * It says nothing about absolute milliseconds - `-From`/`-To` select a window and the scene in
        that window is whatever the run did. Quote the arm difference, not the means.
      * The arms only differ if the run actually reached the window with the switch doing work. A
        run whose arms map to identical settings is the NULL this instrument needs: it must then
        print a difference of ~0, and `-MaxDeltaMs` can be used to assert that.

    USAGE.
      pwsh tools/cpu_ab.ps1 -Log logs_ap\perf\cpuab_measure.log
      pwsh tools/cpu_ab.ps1 -Log <log> -From 1890 -To 2190 -Baseline 0

    Exit 0 = reported (or the assertion passed), 1 = the log has no arm labels or the assertion
    failed.
#>
param(
    [Parameter(Mandatory = $true)][string]$Log,
    [int]$From = 1890,
    [int]$To = 3400,
    # The arm every other arm is compared against. Must be an arm that appears in the window; arm 0
    # is the shipped setting in the runner's own bit convention.
    [int]$Baseline = 0,
    # 0 = report only. >0 = exit 1 when any arm's CPU mean differs from the baseline by more than
    # this, i.e. an assertion that the switch changes nothing.
    [double]$MaxDeltaMs = 0,
    # A second run of the SAME window with `TLS_CPU_AB_INVERT=1`. When given, the tool does the
    # frame-matched comparison, which is the one that can resolve a sub-millisecond switch (see the
    # PAIRED / MATCHED note below). Empty = single-run analysis only.
    [string]$CompareLog = ''
)
$ErrorActionPreference = 'Stop'
$root = Split-Path -Parent (Split-Path -Parent $MyInvocation.MyCommand.Path)
Set-Location $root
$path = if (Test-Path $Log) { $Log } else { Join-Path $root $Log }
if (-not (Test-Path $path)) { Write-Host "FAIL: no such log: $Log" -ForegroundColor Red; exit 1 }

$rows = @()
foreach ($l in (Get-Content $path)) {
    $m = [regex]::Match($l, '^\[Runner\] Frame (-?\d+) \((\d+) blks\) \| VBlank: ([\d.]+)ms, CPU: ([\d.]+)ms, Gfx/Present: ([\d.]+)ms \| Total: ([\d.]+)ms \(([\d.]+) FPS\)')
    if (-not $m.Success) { continue }
    $a = [regex]::Match($l, '\| CpuAB: arm (\d+)')
    if (-not $a.Success) { continue }
    $f = [int]$m.Groups[1].Value
    if ($f -lt $From -or $f -gt $To) { continue }
    $rows += [pscustomobject]@{
        Frame = $f
        Arm   = [int]$a.Groups[1].Value
        CPU   = [double]$m.Groups[4].Value
        Gfx   = [double]$m.Groups[5].Value
        Total = [double]$m.Groups[6].Value
    }
}

Write-Host ""
if ($rows.Count -eq 0) {
    Write-Host ("FAIL: no rows carrying a 'CpuAB: arm' label in frames {0}-{1} of {2}" -f $From, $To, $Log) -ForegroundColor Red
    Write-Host "      The run did not have TLS_CPU_AB_TOGGLE set, or it never reached the window." -ForegroundColor Red
    exit 1
}

$arms = $rows | Group-Object Arm | Sort-Object { [int]$_.Name }
Write-Host ("cpu A/B: {0}" -f $Log)
Write-Host ("  window    : frames {0}-{1} ({2} labelled rows, {3} arm(s))" -f $From, $To, $rows.Count, $arms.Count)
Write-Host ("  per row   : one frame's timing; each arm is held for a whole run of frames, so no row is a mix")
Write-Host ""
Write-Host ("  arm   rows   frames(cov)          CPU ms (mean / min / max)      Gfx ms   Total ms")
$base = $null
$summary = @()
foreach ($g in $arms) {
    $n = $g.Count
    $cpu = ($g.Group | Measure-Object CPU -Average -Minimum -Maximum)
    $gfx = ($g.Group | Measure-Object Gfx -Average)
    $tot = ($g.Group | Measure-Object Total -Average)
    $fmin = ($g.Group | Measure-Object Frame -Minimum).Minimum
    $fmax = ($g.Group | Measure-Object Frame -Maximum).Maximum
    Write-Host ("  {0,-4}  {1,-5}  {2,5}-{3,-5}         {4,7:N2} / {5:N2} / {6,-7:N2}   {7,6:N2}   {8,6:N2}" -f `
                $g.Name, $n, $fmin, $fmax, $cpu.Average, $cpu.Minimum, $cpu.Maximum, $gfx.Average, $tot.Average)
    $summary += [pscustomobject]@{ Arm = [int]$g.Name; N = $n; CPU = $cpu.Average; Total = $tot.Average }
    if ([int]$g.Name -eq $Baseline) { $base = $cpu.Average }
}
Write-Host ""
if ($null -eq $base) {
    Write-Host ("  no baseline arm {0} in this window - differences are not computed" -f $Baseline) -ForegroundColor Yellow
} else {
    Write-Host ("  difference in the CPU column, against arm {0} (negative = that arm is faster):" -f $Baseline)
    $worst = 0.0
    foreach ($s in $summary) {
        if ($s.Arm -eq $Baseline) { continue }
        $d = $s.CPU - $base
        if ([math]::Abs($d) -gt [math]::Abs($worst)) { $worst = $d }
        Write-Host ("    arm {0}: {1,7:+0.00;-0.00;0.00} ms CPU  ({2} rows)" -f $s.Arm, $d, $s.N)
    }
    if ($MaxDeltaMs -gt 0) {
        if ([math]::Abs($worst) -gt $MaxDeltaMs) {
            Write-Host ("  FAIL: an arm differs from arm {0} by {1:N2} ms, above the {2:N2} ms assertion" -f $Baseline, $worst, $MaxDeltaMs) -ForegroundColor Red
            exit 1
        }
        Write-Host ("  PASS: every arm is within {0:N2} ms of arm {1}" -f $MaxDeltaMs, $Baseline) -ForegroundColor Green
    }
}

# ---- PAIRED ANALYSIS (the one that can actually resolve a sub-millisecond switch) ----------------
# The per-arm means above are NOT the evidence when the window spans a light and a heavy phase: the
# rows' CPU ranges over ~40 ms (5 .. 47) because the scene changes inside the window, so a 12-row
# mean has a standard error of several ms and will happily "show" a 1.5 ms difference that is not
# there. With TWO arms the rows alternate (0,1,0,1, ...), so every adjacent pair is ONE scene 30
# frames apart and the pairing removes almost all of that variance. `TLS_CPU_AB_TOGGLE=30` is therefore\n# the configuration to use for a real measurement; more arms sample the phases unevenly and are for
# exploration only.
$pairs = @()
for ($i = 1; $i -lt $rows.Count; $i++) {
    $a = $rows[$i - 1]; $b = $rows[$i]
    if ($a.Arm -eq $b.Arm) { continue }
    if ($a.Arm -eq $Baseline) { $pairs += ($b.CPU - $a.CPU) }
    elseif ($b.Arm -eq $Baseline) { $pairs += ($a.CPU - $b.CPU) }
}
if ($pairs.Count -ge 4) {
    $stats = $pairs | Measure-Object -Average -Minimum -Maximum
    $mean = $stats.Average
    $sd = 0.0
    if ($pairs.Count -gt 1) {
        $ss = 0.0
        foreach ($p in $pairs) { $ss += ($p - $mean) * ($p - $mean) }
        $sd = [math]::Sqrt($ss / ($pairs.Count - 1))
    }
    $se = if ($pairs.Count -gt 0) { $sd / [math]::Sqrt($pairs.Count) } else { 0.0 }
    $neg = ($pairs | Where-Object { $_ -lt 0 }).Count
    $pos = ($pairs | Where-Object { $_ -gt 0 }).Count
    Write-Host ("  PAIRED (adjacent rows, one scene 30 frames apart): n={0}" -f $pairs.Count)
    Write-Host ("    mean delta {0,7:+0.00;-0.00;0.00} ms CPU   sd {1:N2}   se {2:N2}   (|mean|/se = {3:N1})" -f `
                $mean, $sd, $se, $(if ($se -gt 0) { [math]::Abs($mean) / $se } else { 0 }))
    Write-Host ("    range {0:+0.00;-0.00} .. {1:+0.00;-0.00}   pairs where the non-baseline arm was faster: {2} / {3}" -f `
                $stats.Minimum, $stats.Maximum, $neg, $pairs.Count)
    # |mean|/se >= 2 is a conventional bar; below it, report a null rather than a win.
    if ($se -gt 0 -and ([math]::Abs($mean) / $se) -ge 2.0) {
        Write-Host ("    VERDICT: resolvable - the non-baseline arm {0} by {1:N2} ms (|mean|/se >= 2)" -f `
                    $(if ($mean -lt 0) { 'is FASTER' } else { 'is SLOWER' }), [math]::Abs($mean)) -ForegroundColor Green
    } else {
        Write-Host "    VERDICT: NULL - |mean|/se < 2, this window cannot resolve the switch" -ForegroundColor Yellow
    }
} else {
    Write-Host ("  PAIRED: {0} usable adjacent pair(s) - use TLS_CPU_AB_TOGGLE=30 for the paired analysis" -f $pairs.Count) -ForegroundColor Yellow
}

# ---- FRAME-MATCHED ANALYSIS ACROSS TWO RUNS (the paired test that resolves sub-millisecond work) --
# Why two runs at all: alternating inside one run puts adjacent rows 30 frames apart, and the scene
# moves ~6 ms of CPU in 30 frames - 50 such pairs of the recent-call ring gave |mean|/se = 1.0, i.e.
# a null on a switch the profile had priced at ~1.6 ms. Flipping the polarity in a SECOND run makes
# the SAME guest frame arm 0 in one run and arm 1 in the other. Same frame, same scene, different
# setting: the difference at that frame is the switch, and the run-long drift the same-run
# alternation was protecting against is still visible as the mean of the two halves.
if ($CompareLog -ne '') {
    $cpath = if (Test-Path $CompareLog) { $CompareLog } else { Join-Path $root $CompareLog }
    if (-not (Test-Path $cpath)) { Write-Host ("FAIL: no such compare log: {0}" -f $CompareLog) -ForegroundColor Red; exit 1 }
    $other = @{}
    foreach ($l in (Get-Content $cpath)) {
        $m = [regex]::Match($l, '^\[Runner\] Frame (-?\d+) \(\d+ blks\) \| VBlank: [\d.]+ms, CPU: ([\d.]+)ms')
        if (-not $m.Success) { continue }
        $a = [regex]::Match($l, '\| CpuAB: arm (\d+)')
        if (-not $a.Success) { continue }
        $other[[int]$m.Groups[1].Value] = [pscustomobject]@{ CPULog2 = [double]$m.Groups[2].Value; Arm2 = [int]$a.Groups[1].Value }
    }
    $deltas = @(); $skipped = 0
    foreach ($r in $rows) {
        if (-not $other.ContainsKey($r.Frame)) { $skipped++; continue }
        $o = $other[$r.Frame]
        if ($r.Arm -eq $o.Arm2) { $skipped++; continue }   # same polarity: nothing to difference
        # delta = CPU with the NON-baseline arm  -  CPU with the baseline arm
        if ($r.Arm -eq $Baseline) { $deltas += ($o.CPULog2 - $r.CPU) }
        else                      { $deltas += ($o.CPULog2 - $r.CPU) * -1.0 }
    }
    Write-Host ""
    if ($deltas.Count -lt 4) {
        Write-Host ("  MATCHED: only {0} frame(s) shared with opposite polarity - was the second run launched with TLS_CPU_AB_INVERT=1 and the same window?" -f $deltas.Count) -ForegroundColor Yellow
    } else {
        $st = $deltas | Measure-Object -Average -Minimum -Maximum
        $mean = $st.Average
        $sd = 0.0
        if ($deltas.Count -gt 1) {
            $ss = 0.0
            foreach ($d in $deltas) { $ss += ($d - $mean) * ($d - $mean) }
            $sd = [math]::Sqrt($ss / ($deltas.Count - 1))
        }
        $se = $sd / [math]::Sqrt($deltas.Count)
        $ratio = if ($se -gt 0) { [math]::Abs($mean) / $se } else { 999.0 }
        Write-Host ("  MATCHED (same guest frames, opposite polarity): n={0}  (skipped {1})" -f $deltas.Count, $skipped)
        Write-Host ("    mean delta {0,7:+0.00;-0.00;0.00} ms CPU   sd {1:N2}   se {2:N2}   (|mean|/se = {3:N1})" -f $mean, $sd, $se, $ratio)
        Write-Host ("    range {0:+0.00;-0.00} .. {1:+0.00;-0.00}   frames where the non-baseline arm was faster: {2} / {3}" -f `
                    $st.Minimum, $st.Maximum, ($deltas | Where-Object { $_ -lt 0 }).Count, $deltas.Count)
        if ($ratio -ge 2.0) {
            Write-Host ("    VERDICT: resolvable - the non-baseline arm {0} by {1:N2} ms (|mean|/se >= 2)" -f `
                        $(if ($mean -lt 0) { 'is FASTER' } else { 'is SLOWER' }), [math]::Abs($mean)) -ForegroundColor Green
        } else {
            Write-Host "    VERDICT: NULL - |mean|/se < 2, even frame-matched this window cannot resolve the switch" -ForegroundColor Yellow
        }
    }
}
Write-Host ""
Write-Host "  read this as a DIFFERENCE BETWEEN ARMS of one run, never as an absolute frame time: the"
Write-Host "  window's scene is whatever the run did, and the host may have been loaded throughout."
exit 0
