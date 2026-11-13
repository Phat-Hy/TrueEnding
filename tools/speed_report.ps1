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
        $rows += [pscustomobject]@{
            Frame = [int]$m.Groups[1].Value; Blks = [int]$m.Groups[2].Value
            CPUMs = [double]$m.Groups[4].Value; GfxMs = [double]$m.Groups[5].Value
            TotMs = [double]$m.Groups[6].Value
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
$renderer = if ($aurora -and -not $noAurora) { 'AURORA (publish)' } elseif ($noAurora) { 'fallback GX layer (no aurora device)' } elseif ($aurora) { 'AURORA (publish)' } else { 'fallback GX layer (no publish lines)' }
$class = if ($vtx -lt 0) { if ($handover -le 0) { 'NO FIELD (never reached Game) - not a speed measurement' } else { 'unknown (no telemetry at 2100)' } } elseif ($vtx -lt 1000) { "STALL (vtx $vtx) - measures the stall, not the game" } else { "RENDER (vtx $vtx)" }

function Stat($sel) {
    if (-not $sel) { return $null }
    $s = $sel | Measure-Object
    $cpu = ($sel | Measure-Object CPUMs -Average).Average
    $gfx = ($sel | Measure-Object GfxMs -Average).Average
    $tot = ($sel | Measure-Object TotMs -Average).Average
    $blk = ($sel | Measure-Object Blks -Average).Average
    return [pscustomobject]@{ N = $sel.Count; CPU = $cpu; Gfx = $gfx; Tot = $tot; Blk = $blk }
}
function Row($name, $s) {
    if (-not $s) { return ("  {0,-16} (not present)" -f $name) }
    return ("  {0,-16} {1,8:N2} {2,8:N2} {3,8:N2} {4,7:N1} {5,9:N1}" -f $name, $s.CPU, $s.Gfx, $s.Tot, (1000.0/$s.Tot), (1000000.0*$s.CPU/$s.Blk))
}

Write-Host ''
Write-Host ("speed report: {0}" -f $Log)
Write-Host ("  renderer   : {0}" -f $renderer)
Write-Host ("  class      : {0}" -f $class)
Write-Host ("  handover   : {0}" -f $(if ($handover -gt 0) { "guest frame $handover" } else { 'never reached Game' }))
Write-Host ("  rows       : {0} (one per 30 frames)" -f $rows.Count)
Write-Host ''
Write-Host ("  {0,-16} {1,8} {2,8} {3,8} {4,7} {5,9}" -f 'phase', 'CPU ms', 'Gfx ms', 'Total', 'fps', 'ns/block')
foreach ($f in @(180, 300, 390)) {
    $r = $rows | Where-Object Frame -eq $f | Select-Object -First 1
    Write-Host (Row "frame $f" $(if ($r) { Stat @($r) } else { $null }))
}
$field = Stat ($rows | Where-Object { $_.Frame -ge $FieldFrom -and $_.Frame -le $FieldTo })
Write-Host (Row ("field {0}-{1}" -f $FieldFrom, $FieldTo) $field)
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
if ($vtx -ge 0 -and $vtx -lt 1000) {
    Write-Host 'NOTE: this run stalled (drew nothing at guest 2100). Its frame times are not a speed measurement.' -ForegroundColor Yellow
}
exit $code

