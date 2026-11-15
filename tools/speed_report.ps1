# Speed report from a runner log (AP-BT). The gate measures pixels and has never measured
# speed (§11 of AP-BR: "a PASS says nothing about whether the game is playable"). This reads
# the runner's own per-30-frame breakdown out of a log that already exists, so a speed number
# costs no extra run and is reproducible from the evidence file.
#
# It reports, per phase:
#   180 / 300 / 390   boot, title, title+load (the frames every session compares)
#   field 1890-2190   the Chapter-1 field window (starts after the gate's handover at ~1680)
#   deep 2400-3400    the later field, where the scene is heaviest
# and it classifies the run RENDER / STALL, because a stalled run completes the same 321 000
# blocks per frame while drawing nothing and looks like a 5x speedup (AP-BS §3).
#
# Usage:
#   pwsh tools/speed_report.ps1 -Log logs_ap\perf\eb_A1_aurora.log
#   pwsh tools/speed_report.ps1 -Log <any gate log> -MaxFieldMs 33.3   # exits 1 if the field is slower
param(
    [Parameter(Mandatory=$true)][string]$Log,
    [double]$MaxFieldMs = 0,     # 0 = report only; >0 = exit 1 when the field mean total exceeds it
    [int]$FieldFrom = 1890,
    [int]$FieldTo = 2190
)
$ErrorActionPreference = 'Stop'
$root = Split-Path -Parent (Split-Path -Parent $MyInvocation.MyCommand.Path)
Set-Location $root
$path = if (Test-Path $Log) { $Log } else { Join-Path $root $Log }
if (-not (Test-Path $path)) { Write-Host "FAIL: no such log: $Log" -ForegroundColor Red; exit 2 }

$lines = Get-Content $path
$rows = @()
foreach ($l in $lines) {
    $m = [regex]::Match($l, '^\[Runner\] Frame (-?\d+) \((\d+) blks\) \| VBlank: ([\d.]+)ms, CPU: ([\d.]+)ms, Gfx/Present: ([\d.]+)ms \| Total: ([\d.]+)ms \(([\d.]+) FPS\)')
    if ($m.Success) {
        # TCPU (phase 2): the same guest window measured in the thread's own cycles, so it is
        # immune to host preemption. Absent from logs written before the instrument existed, which
        # is why it is optional and -1 when missing.
        $tm = [regex]::Match($l, 'TCPU: ([\d.]+)ms')
        # THE WORKLOAD ON THIS VERY ROW (2026-11-16, §5z 11). The runner drains aurora's per-publish
        # draw/copy counters on the same 30-frame boundary it prints this line on, so the field mean's
        # workload is the mean over the SAME frames - not a 500-publish window from elsewhere in the
        # run, which is how 18 210 draws/frame once got printed beside a field window carrying 2 825.
        # Absent (old logs, or a run without aurora): -1.
        $aw = [regex]::Match($l, '\| AuroraWork: (\d+) draw\(s\), (\d+) copy\(s\)/frame')
        $rows += [pscustomobject]@{
            Frame = [int]$m.Groups[1].Value; Blks = [int]$m.Groups[2].Value
            CPUMs = [double]$m.Groups[4].Value; GfxMs = [double]$m.Groups[5].Value
            TotMs = [double]$m.Groups[6].Value
            TcpuMs = if ($tm.Success) { [double]$tm.Groups[1].Value } else { -1.0 }
            Draws = if ($aw.Success) { [int]$aw.Groups[1].Value } else { -1 }
            Copies = if ($aw.Success) { [int]$aw.Groups[2].Value } else { -1 }
        }
    }
}
if (-not $rows) { Write-Host "FAIL: no per-30-frame rows in $Log (headless runs print a different line)" -ForegroundColor Red; exit 2 }

$handover = -1
$hm = $lines | Select-String -Pattern '\[TLS Frame\s+(\d+)\] Seq: Game' | Select-Object -First 1
if ($hm) { $handover = [int]$hm.Matches[0].Groups[1].Value }
$vtx = -1
$vm = $lines | Select-String -Pattern 'TLS Frame 2100\].*GX: (\d+) vtx' | Select-Object -First 1
if ($vm) { $vtx = [int]$vm.Matches[0].Groups[1].Value }
$aurora = ($lines | Select-String -Pattern '\[AuroraPublish\] fed \d+ frame' | Measure-Object).Count -gt 0
$noAurora = ($lines | Select-String -Pattern 'no aurora device' | Measure-Object).Count -gt 0
# AP-CB: the present is GPU-to-GPU by default now, and that path prints `[AuroraShared] presented N
# frame(s) with the GPU quad` INSTEAD of the CPU blit's `[AuroraPublish] blitted ...` line - so a
# shared-present run has no publish-blit line and used to be misreported as "fallback GX layer".
# Naming the wrong renderer is exactly the failure invariant 2 exists to prevent, so the shared path
# is detected first.
$shared = ($lines | Select-String -Pattern '\[AuroraShared\] presented \d+ frame' | Measure-Object).Count -gt 0
$renderer = if ($shared -and -not $noAurora) { 'AURORA (shared texture present, GPU quad)' } elseif ($aurora -and -not $noAurora) { 'AURORA (publish, CPU blit)' } elseif ($noAurora) { 'fallback GX layer (no aurora device)' } elseif ($aurora) { 'AURORA (publish, CPU blit)' } else { 'fallback GX layer (no publish lines)' }
# THE WORKLOAD (2026-11-16, dossier §5z). Under aurora the layer draws nothing by design, so the
# `GX: N vtx` this script used to classify and validate on is 0 on every shipped run - which is how a
# 34 ms window and a 50 ms window of the SAME binary both looked valid while measuring different
# scenes. The DLL's own feed counts are the anchor: `[AuroraPublish] ... last N (guest A..B): mean D
# draw(s), C copy cmd(s)/frame`, a window mean, not a sample.
#
# WHICH WINDOW, THOUGH (2026-11-16, §5z 11). The anchor prints every 500 publishes, and a 3 520-frame
# gate run has five of them; taking the LAST one names the workload of guest ~3 400 while the field
# window this script reports is 1 890-2 190. That happened for real - the tool printed 18 210
# draws/frame beside a field mean whose own workload was 2 825 - so the anchor now carries its guest
# span and this script picks the window whose span OVERLAPS the field window. Logs written before the
# span existed still work: they fall back to the last line, and the workload line says so.
$workDraws = -1; $workCopies = -1; $workWindow = 0; $workSpan = ''
$wm = $lines | Select-String -Pattern '\[AuroraPublish\] fed \d+ frame\(s\) \| last (\d+)(?: \(guest (-?\d+)\.\.(-?\d+)\))?: mean (\d+) draw\(s\), (\d+) copy cmd\(s\)/frame'
if ($wm) {
    $pick = $null
    foreach ($m in $wm) {
        $g0 = if ($m.Matches[0].Groups[2].Success) { [int]$m.Matches[0].Groups[2].Value } else { $null }
        $g1 = if ($m.Matches[0].Groups[3].Success) { [int]$m.Matches[0].Groups[3].Value } else { $null }
        if ($null -ne $g0 -and $null -ne $g1 -and $g0 -le $FieldTo -and $g1 -ge $FieldFrom) {
            $pick = $m; break
        }
    }
    if (-not $pick) { $pick = $wm[$wm.Count - 1] }
    $mm = $pick.Matches[0]
    $workWindow = [int]$mm.Groups[1].Value
    $workDraws = [int]$mm.Groups[4].Value
    $workCopies = [int]$mm.Groups[5].Value
    if ($mm.Groups[2].Success) { $workSpan = "guest $($mm.Groups[2].Value)..$($mm.Groups[3].Value)" }
}
# The copy census is a second, finer anchor when the phase timer was armed (TLS_PRESENT_SPLIT=1).
$copyPerPresent = -1
$cm = $lines | Select-String -Pattern '\[CopyCensus\] guest \d+: ([\d.]+) copy/present, ([\d.]+) px/present'
if ($cm) { $copyPerPresent = [double]$cm[$cm.Count - 1].Matches[0].Groups[1].Value }

$class = if ($vtx -ge 1000) {
    "RENDER (vtx $vtx)"
} elseif ($vtx -lt 0) {
    if ($handover -le 0) { 'NO FIELD (never reached Game) - not a speed measurement' } else { 'unknown (no telemetry at 2100)' }
} elseif ($workDraws -ge 50) {
    # aurora's own workload: the layer legitimately draws nothing here, so vtx cannot judge this run.
    "RENDER (aurora $workDraws draw(s)/frame, vtx 0 by design)"
} elseif ($workDraws -ge 0) {
    "STALL (aurora $workDraws draw(s)/frame) - measures the stall, not the game"
} elseif ($vtx -lt 1000) {
    "STALL (vtx $vtx) - measures the stall, not the game"
} else { "unknown (vtx $vtx)" }

function Stat($sel) {
    if (-not $sel) { return $null }
    $s = $sel | Measure-Object
    $cpu = ($sel | Measure-Object CPUMs -Average).Average
    $gfx = ($sel | Measure-Object GfxMs -Average).Average
    $tot = ($sel | Measure-Object TotMs -Average).Average
    $blk = ($sel | Measure-Object Blks -Average).Average
    $tc = ($sel | Where-Object { $_.TcpuMs -ge 0 } | Measure-Object TcpuMs -Average)
    # The workload of the SAME rows, so a window mean always carries the frames it was measured on.
    $dw = ($sel | Where-Object { $_.Draws -ge 0 } | Measure-Object Draws -Average)
    $cp = ($sel | Where-Object { $_.Copies -ge 0 } | Measure-Object Copies -Average)
    return [pscustomobject]@{ N = $sel.Count; CPU = $cpu; Gfx = $gfx; Tot = $tot; Blk = $blk
                              Draws = $(if ($dw -and $dw.Count -gt 0) { [int][math]::Round($dw.Average) } else { -1 })
                              Copies = $(if ($cp -and $cp.Count -gt 0) { [int][math]::Round($cp.Average) } else { -1 })
                              Tcpu = $(if ($tc -and $tc.Count -gt 0) { $tc.Average } else { -1.0 }) }
}
# THE FIELD WINDOW'S OWN WORKLOAD (2026-11-16, §5z 11): computed here, after Stat exists, so both the
# class line and the workload line speak about the frames the report is about and never about a
# 500-publish window somewhere else in the run.
$fieldRows = @($rows | Where-Object { $_.Frame -ge $FieldFrom -and $_.Frame -le $FieldTo })
$fieldWork = Stat $fieldRows
$fieldDraws = if ($fieldWork -and $fieldWork.Draws -ge 0) { $fieldWork.Draws } else { -1 }
if ($fieldDraws -ge 50) {
    $class = "RENDER (aurora $fieldDraws draw(s)/frame on the field rows, vtx 0 by design)"
}

function Row($name, $s) {
    if (-not $s) { return ("  {0,-16} (not present)" -f $name) }
    $tcs = if ($s.Tcpu -ge 0) { ("{0,8:N2}" -f $s.Tcpu) } else { ("{0,8}" -f '-') }
    # The draw count belongs on the row it was measured with (§5z 11): a timing row without its
    # workload is the number this project has twice been burned by.
    $dw = if ($s.Draws -ge 0) { ("{0,8}" -f $s.Draws) } else { ("{0,8}" -f '-') }
    return ("  {0,-16} {1,8:N2} {2,8:N2} {3,8:N2} {4,7:N1} {5,9:N1}{6}{7}" -f $name, $s.CPU, $s.Gfx, $s.Tot, (1000.0/$s.Tot), (1000000.0*$s.CPU/$s.Blk), $tcs, $dw)
}

Write-Host ''
Write-Host ("speed report: {0}" -f $Log)
Write-Host ("  renderer   : {0}" -f $renderer)
Write-Host ("  class      : {0}" -f $class)
Write-Host ("  handover   : {0}" -f $(if ($handover -gt 0) { "guest frame $handover" } else { 'never reached Game' }))
Write-Host ("  rows       : {0} (one per 30 frames)" -f $rows.Count)
$wl = if ($fieldWork -and $fieldWork.Draws -ge 0) { "aurora mean {0} draw(s), {1} copy(s)/frame over the FIELD rows {2}-{3} ({4} rows) - the same frames as the timings" -f $fieldWork.Draws, $fieldWork.Copies, $FieldFrom, $FieldTo, $fieldWork.N }
      elseif ($workDraws -ge 0) { "aurora mean {0} draw(s), {1} copy cmd(s)/frame (last {2} publishes{3}) - NOT the field rows: this log predates the per-row workload" -f $workDraws, $workCopies, $workWindow, $(if ($workSpan) { ", $workSpan" } else { ", span unknown" }) }
      elseif ($copyPerPresent -ge 0) { "copy census {0:N1} copy/present (phase timer armed)" -f $copyPerPresent }
      else { 'vtx {0} (layer draws - not an aurora run)' -f $vtx }
Write-Host ("  workload   : {0}" -f $wl)
Write-Host ''
Write-Host ("  {0,-16} {1,8} {2,8} {3,8} {4,7} {5,9} {6,8} {7,8}" -f 'phase', 'CPU ms', 'Gfx ms', 'Total', 'fps', 'ns/block', 'TCPU ms', 'draws')
foreach ($f in @(180, 300, 390)) {
    $r = $rows | Where-Object Frame -eq $f | Select-Object -First 1
    Write-Host (Row "frame $f" $(if ($r) { Stat @($r) } else { $null }))
}
$field = Stat ($rows | Where-Object { $_.Frame -ge $FieldFrom -and $_.Frame -le $FieldTo })
Write-Host (Row ("field {0}-{1}" -f $FieldFrom, $FieldTo) $field)
# THE FIELD WINDOW HAS TWO POPULATIONS, AND ITS MEAN MIXES THEM (2026-11-16, §5z 11). Rows inside
# 1890-2190 carry ~20-27 draws/frame up to ~2010 and then 11 500-17 700 from ~2040 - the guest crosses
# a scene transition INSIDE the window. How far in it has crossed depends on host load and on the
# script's phase, so the same window reads 34-61 ms on different runs and every one of them is "true".
# Printing the two populations separately makes the number that can be compared across runs the one
# attached to a workload: "heavy rows: X ms at Y draws/frame".
if ($fieldWork -and $fieldWork.Draws -ge 0) {
    $lightRows = @($fieldRows | Where-Object { $_.Draws -lt 100 })
    $heavyRows = @($fieldRows | Where-Object { $_.Draws -ge 100 })
    if ($lightRows.Count -gt 0) { Write-Host (Row ("  of which light") (Stat $lightRows)) }
    if ($heavyRows.Count -gt 0) { Write-Host (Row ("  of which heavy") (Stat $heavyRows)) }
}
Write-Host (Row 'deep 2400-3400' (Stat ($rows | Where-Object { $_.Frame -ge 2400 -and $_.Frame -le 3400 })))
Write-Host ''

$code = 0
if ($MaxFieldMs -gt 0) {
    if (-not $field) {
        Write-Host ("ASSERT: field window {0}-{1} is absent - cannot assert {2} ms" -f $FieldFrom, $FieldTo, $MaxFieldMs) -ForegroundColor Yellow
        $code = 1
    } elseif ($field.Tot -gt $MaxFieldMs) {
        Write-Host ("ASSERT FAIL: field total {0:N2} ms > budget {1:N1} ms ({2:N1} fps against a 30 fps target)" -f $field.Tot, $MaxFieldMs, (1000.0/$field.Tot)) -ForegroundColor Red
        $code = 1
    } else {
        Write-Host ("ASSERT PASS: field total {0:N2} ms <= budget {1:N1} ms" -f $field.Tot, $MaxFieldMs) -ForegroundColor Green
    }
}
if ($class -like 'STALL*') {
    Write-Host 'NOTE: this run stalled (the renderer drew nothing/practically nothing in the field). Its frame times are not a speed measurement.' -ForegroundColor Yellow
}
exit $code

