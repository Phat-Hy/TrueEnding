<#
    tools/shot_arm.ps1 - ONE gross check: take screenshots at fixed GUEST frames under a chosen set
    of TLS_* switches, and print each shot's SHA-256 prefix, mean luma and mean RGB.

    WHY THIS EXISTS, AND WHAT IT MAY NOT BE USED FOR (dossier §5v addendum, 2026-11-15):
    a hand-rolled run is NOT the gate. The same env, script and frame count has drawn 46 938 vtx
    where the gate draws 261 681, so a guest frame number is a scene anchor INSIDE ONE RUN ONLY.
    This tool therefore answers exactly two kinds of question, both of which are legal:
      * "is this frame black or not" (a gross fact that survives a different scene), and
      * "do two arms of THIS tool, run back to back with the SAME shot list, agree at the same
        guest frame" (a comparison between two runs of one instrument, which is what the shared
        present investigation needs).
    It may NEVER be used to hash a frame against a reference in docs/CANONICAL_HASHES.md or against
    tools/invariant.ps1's EXPECTED_SHA. For that, use the gate.

    Every run uses a fixed shot list, the gate's input script and --minimized, so the ONLY thing
    that varies between arms is the environment passed in -ArmEnv.

    SHOT LIST RULE: every requested guest frame must be ABOVE 1800. gfx_d3d11.c also fires a
    hard-coded set of captures on PRESENT counters 100..1800, and the shot files are named by the
    present counter, so below 1800 the log's shot order interleaves those with the requested ones
    and "the last N shots" stops identifying the requested frames. Above present 1800 nothing else
    is captured, so the last N shot lines ARE the N requested guest frames, in request order.
    (Measured this session: guest 300 -> present 301, guest 2400 -> present 2464 - the two counters
    drift apart, which is exactly why the mapping must come from the log's own order and not from
    an assumed offset.)
#>
param(
    [string]$Log = 'logs_ap\shot_arm.log',
    [string[]]$ArmEnv = @(),
    [string]$Arm = '',
    [int]$Frames = 2900,
    [string]$Shots = '1900,2200,2500,2800',
    [string]$ScriptSpec = '600-612:A,900-912:A,1200-1212:A,1440-1452:UP,1500-1512:A,1600-1612:A,1700-1712:A,1800-1812:A'
)

$ErrorActionPreference = 'Stop'
$root = Split-Path -Parent (Split-Path -Parent $MyInvocation.MyCommand.Path)
Set-Location $root

# Same scrub discipline as the gate: an inherited probe flag must not silently define the arm.
foreach ($v in 'TLS_GX_NO_RASTER','TLS_AURORA','TLS_AURORA_PUBLISH','TLS_LAYER','TLS_AURORA_SHARED',
               'TLS_SHOT_FRAMES','TLS_SHOT_GUEST','TLS_JOY_ALWAYS_PROBE','TLS_AURORA_DLL',
               # 2026-11-16 (5z 22): the block budget moves the picture (phase 4), so an inherited
               # one would silently define the arm. `-ArmEnv 'TLS_BLOCKS_FROM=...'` still works -
               # the arm loop below runs AFTER this scrub.
               'TLS_BLOCKS_FROM') {
    Remove-Item "Env:\$v" -ErrorAction SilentlyContinue
}
$env:TLS_AURORA         = '1'
$env:TLS_AURORA_PUBLISH = '1'
# A parameter named $Input is a PowerShell trap: `$input` is the AUTOMATIC pipeline enumerator, and the
# assignment to the environment produced an EMPTY TLS_INPUT_SCRIPT. Measured this session: with the
# script empty the runner never printed its `[Input] deterministic script:` line and the guest sat on
# the title screen for the whole run (Seq: Titl at 2820, 2 208 vtx) while the gate - same binary, same
# string, save deleted - reached `Seq: Game` at 1 680. The parameter is therefore $ScriptSpec, and
# the run below is checked for the runner's own echo of the script before any shot is believed.
$env:TLS_INPUT_SCRIPT   = $ScriptSpec
$env:TLS_SHOT_GUEST     = '1'
$env:TLS_SHOT_FRAMES    = $Shots
foreach ($kv in @($ArmEnv | ForEach-Object { $_ -split '[,;]' } | Where-Object { $_ -ne '' })) {
    if ($kv -notmatch '^([A-Z][A-Z0-9_]*)=(.*)$') { Write-Host "FAIL: -ArmEnv '$kv' is not NAME=VALUE" -ForegroundColor Red; exit 2 }
    Set-Item "Env:\$($Matches[1])" $Matches[2]
}
$label = if ($Arm) { $Arm } else { ($ArmEnv -join '; ') }
if (-not $label) { $label = '(default renderer: aurora, shared present)' }

New-Item -ItemType Directory -Force -Path (Split-Path (Join-Path $root $Log)) | Out-Null
# THE SAVE MUST GO (same rule as the gate, invariant 1's mechanism): with a save present the guest
# boots through CONTINUE and every guest frame number means a different scene. Measured this session:
# a run that left the save behind read luma 204 at guest 2800 where the gate's field frame reads
# 38.17 - the screenshots were real, the frame numbers were not. This tool deletes all three save
# files before every run so its own arms are comparable to each other.
$saveDir = Join-Path $root 'SaveData\title\00010000\534c5345\data'
Remove-Item (Join-Path $saveDir 'savedata.dat'), (Join-Path $saveDir 'banner.bin'),
             (Join-Path $root 'SaveData\tmp\savedata.dat') -Force -ErrorAction SilentlyContinue
# The hard-coded present-counter shots (100..1800) also fire in every run; they are harmless here
# and are deleted first so a stale file can never be read as this run's evidence.
Get-ChildItem build\recomp\d3d11_screenshot_*.ppm -ErrorAction SilentlyContinue | Remove-Item -Force

Write-Host "ARM: $label"
& build\recomp\tls_runner.exe --window --minimized --frames $Frames *> $Log
Write-Host "log: $Log (exit $LASTEXITCODE)"
# The run is only usable if the runner says it took the script AND the guest reached the game; both
# are printed by the runner and both have silently failed before (see the $ScriptSpec note above).
$scriptLine = Select-String -Path $Log -Pattern '\[Input\] deterministic script:' | Select-Object -First 1
if (-not $scriptLine) { Write-Host 'FAIL: the runner never took an input script - this run is not comparable' -ForegroundColor Red; exit 1 }
Write-Host ($scriptLine.Line.Trim())

# THE SCRIPT MUST HAVE LOADED IN FULL, AND THIS CHECK IS NOT OPTIONAL (2026-11-16, dossier 5z 27r).
# `TLS_INPUT_SCRIPT_MAX` was 32 and the parser STOPPED at the cap without a word, so five late runs
# silently lost their tails - `p8_dive.log` never pressed the `DIVE` at 28 000 at all, and a character
# standing still was read for a session as "a blocked rock passage". The parser echoes one line per
# entry it LOADED, so comparing that count with the spec is the only proof that an entry was applied.
# A run that is short of its spec is not evidence: it fails here, before any shot is believed.
$specEntries = @($ScriptSpec -split ',' | Where-Object { $_.Trim() -ne '' }).Count
$loadedEntries = @(Select-String -Path $Log -Pattern '^\[Input\]\s+frames \d+-\d+ ->').Count
if ($loadedEntries -ne $specEntries) {
    Write-Host ("FAIL: the script has {0} entries but the parser loaded {1} - the run did NOT apply its tail (see 5z 27r)" -f $specEntries, $loadedEntries) -ForegroundColor Red
    Select-String -Path $Log -Pattern '^\[Input\]\s+frames \d+-\d+ ->' | Select-Object -Last 1 | ForEach-Object { Write-Host ('       last entry applied: ' + $_.Line.Trim()) }
    exit 1
}
if (Select-String -Path $Log -Pattern 'script entr' -Quiet) {
    Write-Host 'FAIL: the runner warned that script entries were dropped - the run did NOT apply its tail' -ForegroundColor Red
    exit 1
}
Write-Host ("script: {0} of {0} entries loaded" -f $loadedEntries)

function Get-PpmStats {
    param([string]$Path, [int]$Step = 64)
    $b = [System.IO.File]::ReadAllBytes($Path)
    if ($b.Length -lt 32) { return $null }
    $nl = 0; $ds = -1
    for ($k = 0; $k -lt $b.Length; $k++) { if ($b[$k] -eq 10) { $nl++; if ($nl -eq 3) { $ds = $k + 1; break } } }
    $head = [System.Text.Encoding]::ASCII.GetString($b, 0, [Math]::Min($ds, 64))
    $m = [regex]::Match($head, 'P6\s+(\d+)\s+(\d+)')
    $w = [int]$m.Groups[1].Value; $h = [int]$m.Groups[2].Value
    $px = $w * $h; $sum = 0.0; $n = 0; $r = 0.0; $g = 0.0; $bb = 0.0
    for ($p = 0; $p -lt $px; $p += $Step) {
        $o = $ds + $p * 3
        $r += $b[$o]; $g += $b[$o + 1]; $bb += $b[$o + 2]
        $sum += 0.299 * $b[$o] + 0.587 * $b[$o + 1] + 0.114 * $b[$o + 2]; $n++
    }
    [pscustomobject]@{ File = (Split-Path $Path -Leaf); Luma = [math]::Round($sum / $n, 2)
        R = [math]::Round($r / $n, 2); G = [math]::Round($g / $n, 2); B = [math]::Round($bb / $n, 2)
        Sha = (Get-FileHash $Path -Algorithm SHA256).Hash.Substring(0, 8) }
}

# The shots this run actually wrote, in request order: guest 300 -> present 301, and so on. The
# log names them, so the mapping never has to be assumed.
$paths = @(Select-String -Path $Log -Pattern 'Dumped screenshot to (\S+\.ppm)' |
           ForEach-Object { $_.Matches[0].Groups[1].Value } | ForEach-Object { Join-Path $root $_ })
$wanted = @($Shots -split ',' | ForEach-Object { [int]$_.Trim() })
if (($wanted | Where-Object { $_ -le 1800 }).Count -gt 0) {
    Write-Host "FAIL: every shot frame must be > 1800 (see the SHOT LIST RULE in this file's header)" -ForegroundColor Red
    exit 2
}
# THE SHOT LIST MUST BE ASCENDING, AND THIS IS NOT A STYLE RULE (2026-11-16, 5z 22).
# The runner writes its captures in CHRONOLOGICAL order (present counter), and the mapping below
# assumes "the last N shots in the log are the N requested guest frames in request order". That is
# only true when the request is ascending. Measured: `-Shots '3480,3490,3500,3510,3520,2780,...'`
# (two blocks, out of order) printed guest 3480 against the capture of guest 2780 - a silent
# mis-labelling of every row, and the tell was only that two rows did not match the gate's hashes.
# Sorting is the fix and it is lossless: guest frame -> present counter is monotonic, so ascending
# request order IS chronological capture order. A non-ascending list is reported, not rejected,
# because silently reordering a caller's list is the same class of surprise in the other direction.
$sorted = @($wanted | Sort-Object)
if (($wanted -join ',') -ne ($sorted -join ',')) {
    Write-Host "NOTE: shot list was not ascending ($($wanted -join ',')); sorted to $($sorted -join ',') - the runner captures chronologically" -ForegroundColor Yellow
}
$wanted = $sorted
$rows = @()
foreach ($p in $paths) {
    if (-not (Test-Path $p)) { continue }
    $st = Get-PpmStats $p
    if ($st) { $rows += $st }
}
# guest frame N -> present N+k at this timeline; report the last $wanted.Count shots (the hard-coded
# early ones are present-keyed and come first in the log).
# A MISSING CAPTURE IS FATAL, NOT A WARNING (2026-11-16, 5z 27m/27r): the mapping below assumes "the
# last N shots are the N requested frames", so one missed capture shifts every row by one and the table
# reads as evidence with every frame mislabelled. Measured on p8_bprobe.log (last shot at -Frames).
$tail = @($rows | Select-Object -Last $wanted.Count)
if ($tail.Count -ne $wanted.Count) {
    Write-Host ("FAIL: asked for {0} shots, the log names {1} - every row below would be mislabelled" -f $wanted.Count, $tail.Count) -ForegroundColor Red
    Write-Host '      (a shot requested at a guest frame >= -Frames is never captured: keep the last shot below it)'
    exit 1
}
$out = @()
for ($i = 0; $i -lt $tail.Count; $i++) {
    $out += [pscustomobject]@{
        GuestFrame = $wanted[$i]; File = $tail[$i].File; Luma = $tail[$i].Luma
        R = $tail[$i].R; G = $tail[$i].G; B = $tail[$i].B; Sha = $tail[$i].Sha
    }
}
$out | Format-Table -AutoSize | Out-String -Width 200 | Write-Host

# ARCHIVE THIS RUN'S CAPTURES UNDER ITS OWN LOG NAME, BEFORE ANYTHING ELSE DELETES THEM (2026-11-16,
# 5z 27u). This tool deletes every d3d11_screenshot_*.ppm at the START of the next run, so a session
# that launches a follow-up before converting loses the pixels permanently - measured: a 49 000-frame
# run's three captures were gone when the control run started, and only the hash/luma table survived.
# Copying here makes rule (iii) automatic: build/recomp/shots/<log name>/guest_<frame>.ppm.
$archive = Join-Path $root (Join-Path 'build\recomp\shots' ([System.IO.Path]::GetFileNameWithoutExtension($Log)))
New-Item -ItemType Directory -Force -Path $archive | Out-Null
for ($i = 0; $i -lt $tail.Count; $i++) {
    $src = Join-Path $root (Join-Path 'build\recomp' $tail[$i].File)
    if (Test-Path $src) {
        Copy-Item $src (Join-Path $archive ("guest_{0}.ppm" -f $wanted[$i])) -Force
    }
}
Write-Host ("captures archived: {0} -> guest_<frame>.ppm" -f $archive)
$game = Select-String -Path $Log -Pattern '\[TLS Frame\s+(\d+)\] Seq: Game' | Select-Object -First 1
if ($game) { Write-Host ("handover: guest frame " + $game.Matches[0].Groups[1].Value) }
else { Write-Host 'handover: Seq: Game NEVER REACHED - this run is not comparable' -ForegroundColor Red }
$vtx = Select-String -Path $Log -Pattern '\[TLS Frame\s+2820\]' | Select-Object -First 1
if ($vtx) { Write-Host ("scene anchor: " + $vtx.Line.Trim()) }
