# Phase 2 A/B harness: same binary, old path vs merged path, interleaved, idle host.
# Two shapes:
#   N (no input script)  - the shape the roadmap's field 78.8 / deep 125.0 ms were recorded on.
#   S (the gate script)  - the shape the gate runs and AP-BT's field A/B used (vtx 261 681 @ 2100).
# "old paths" = TLS_GX_SLOWFEED=1 (the byte-wise feed the tap used to force) + TLS_AURORA_BLIND=1
# (the DLL's whole-plane resync). Everything else is identical, so a difference in a pair is those
# two changes and nothing else.
param([int]$Frames = 3520, [string]$Tag = 'p2')

$ErrorActionPreference = 'Stop'
$root = Split-Path -Parent (Split-Path -Parent $MyInvocation.MyCommand.Path)
Set-Location $root
$exe = Join-Path $root 'build\recomp\tls_runner.exe'
$hash = (Get-FileHash $exe -Algorithm SHA256).Hash
Write-Host "runner: $hash  shape-frames $Frames"

$save = 'SaveData\title\00010000\534c5345\data\savedata.dat'
$banner = 'SaveData\title\00010000\534c5345\data\banner.bin'
$tmp = 'SaveData\tmp\savedata.dat'
$SCRIPT = '600-612:A,900-912:A,1200-1212:A,1440-1452:UP,1500-1512:A,1600-1612:A,1700-1712:A,1800-1812:A'

function Run-One([string]$name, [bool]$scripted, [bool]$oldPaths) {
    Remove-Item $save, $banner, $tmp -Force -ErrorAction SilentlyContinue
    Remove-Item Env:\TLS_GX_SLOWFEED -ErrorAction SilentlyContinue
    Remove-Item Env:\TLS_AURORA_BLIND -ErrorAction SilentlyContinue
    Remove-Item Env:\TLS_INPUT_SCRIPT -ErrorAction SilentlyContinue
    $env:TLS_AURORA = '1'
    $env:TLS_AURORA_PUBLISH = '1'
    $env:TLS_PRESENT_SPLIT = '1'
    if ($scripted) { $env:TLS_INPUT_SCRIPT = $SCRIPT }
    if ($oldPaths) { $env:TLS_GX_SLOWFEED = '1'; $env:TLS_AURORA_BLIND = '1' }
    $log = "logs_ap\perf\${Tag}_${name}.log"
    & $exe --window --minimized --novsync --fps 60 --frames $Frames *> $log
    $code = $LASTEXITCODE
    Write-Host ("  {0,-10} exit={1} -> {2}" -f $name, $code, $log)
}

# Shape N (no script): default, old, default, old - interleaved so host drift hits both arms.
Run-One 'N_new_a' $false $false
Run-One 'N_old_a' $false $true
Run-One 'N_new_b' $false $false
Run-One 'N_old_b' $false $true
# Shape S (gate script): one pair, 2200 frames is enough for the field window.
Run-One 'S_new'  $true  $false
Run-One 'S_old'  $true  $true

Write-Host ''
foreach ($n in 'N_new_a','N_old_a','N_new_b','N_old_b','S_new','S_old') {
    $log = "logs_ap\perf\${Tag}_${n}.log"
    if (Test-Path $log) { Write-Host "== $n"; pwsh tools/speed_report.ps1 -Log $log }
}
