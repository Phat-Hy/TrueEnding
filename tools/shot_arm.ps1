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
# -Frames and -Fps are explicit experiment controls, not arm knobs: -Fps caps the runner's frame
# rate and exists for the boot-timing question (2026-11-17, dossier 5z 27ab - the boot turned out
# to be frame-locked, so --fps 20 left the handover at 1 680). A run made with -Fps is
# picture/boot evidence only, never a timing arm; the ARM line records the cap so it cannot be
# mistaken for a default one.
param(
    [string]$Log = 'logs_ap\shot_arm.log',
    [string[]]$ArmEnv = @(),
    [string]$Arm = '',
    [int]$Frames = 2900,
    [string]$Shots = '1900,2200,2500,2800',
    # --fps cap passed to the runner (0 = leave the runner's default of 60). Added 2026-11-17 for the
    # BOOT-TIMING experiment: the boot's length in GUEST frames moves with the frame rate (its waits are
    # wall-clock), and the tutorial card only appears after a short boot. -Fps is NOT a speed lever and a
    # run made with it is picture/boot evidence only - never a timing arm.
    [int]$Fps = 0,
    [string]$ScriptSpec = '600-612:A,900-912:A,1200-1212:A,1440-1452:UP,1500-1512:A,1600-1612:A,1700-1712:A,1800-1812:A',
    # Re-read an EXISTING log instead of launching the runner: no save deletion, no shot cleanup,
    # no run - it maps that log's captures to guest frames and re-archives them. Added because a
    # finished run's labels were WRONG (see the double-present note below) and the pixels were still
    # on disk: the fix has to be applicable to evidence already taken, not only to the next run.
    [string]$AnalyzeLog = '',
    # PIN THE RUNNER'S CORE SET (2026-11-17, dossier 5z 27ac). This host is a 6P+4E hybrid
    # (i7-13620H, 10 cores / 16 threads), and the emulated guest is one thread: whenever Windows puts
    # it on an E-core, the frame rate the GUEST sees changes, and the boot is wall-clock-bound (5z
    # 27ab), so the guest lands in a different state. Measured: 12 unpinned runs of the gate's 8-entry
    # script reached handover 600/660/720/840/1 200/1 320/1 680 (the tutorial card in 6 of them);
    # THREE runs pinned to the P-cores all reached handover 1 680, all read `CA211041` / 38.17 at
    # guest 2 800 - the gate's own content reference - and none showed the card. A child inherits its
    # parent's affinity mask, so setting it here pins the runner. `-NoAffinity` opts out.
    [string]$Affinity = 'FFF',
    [switch]$NoAffinity,
    # USE THE HAND-ROLLED LAYER, AND ACTUALLY DISARM AURORA (2026-11-19, seventeenth session).
    # `recomp/aurora_live_host.c` arms on `getenv("TLS_AURORA") != NULL` - on PRESENCE, not on
    # truth - so `-ArmEnv 'TLS_AURORA=0'` still arms it (measured this session: a walk asked for the
    # fallback and the DLL panicked anyway). The only way to disarm is to UNSET the variable, which
    # this switch does AFTER the defaults below. It exists because this host's D3D interop began
    # failing in aurora's FIFO replay at boot ("unhandled tcg src 21", "Buffer mapping Aborted:
    # Buffer was destroyed before mapping was resolved"), reproduced on the unmodified, gate-verified
    # baseline binary 6A12C819 - so the NAVIGATION work, which needs guest state and not pixels, can
    # keep running while the gate cannot. A run made with this switch is NOT gate-comparable.
    [switch]$FallbackRenderer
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
               'TLS_BLOCKS_FROM',
               # 2026-11-19: TLS_POKE writes guest memory on a chosen frame - it FABRICATES state, so
               # an inherited one would silently define the run's whole causal story. Same rule as
               # TLS_BLOCKS_FROM: use -ArmEnv explicitly if a poke is what is being measured.
               'TLS_POKE',
               # 2026-12-29 (session 60): TLS_SNAPSHOT_SAVE/LOAD skips/restores guest state and does
               # not restore the host render state; never inherit into a shot arm.
               'TLS_SNAPSHOT_SAVE','TLS_SNAPSHOT_LOAD',
               # 2026-12-26 (27cn 65): the reticle zero-list guard skips a guest draw path; a shot
               # arm that inherits it would not be measuring the tree's normal picture.
               'TLS_RETICLE_ZERO_GUARD',
               # 2026-12-26 (27cn 66): the radar start-frame guard skips radar_addBlipEntry.
               'TLS_RADAR_GUARD',
               # 2026-12-26 (27cn 66): targeted zero-node model guard.
               'TLS_NODE_ZERO_GUARD',
               # 2026-12-26 (27cn 68): reticle record source trace.
               'TLS_RETICLE_SOURCE_TRACE',
               # 2026-12-26 (27cn 70): matrix-set-null guard skips atn_Model_updateMatrices.
               'TLS_MATRIX_SET_GUARD',
               # 2026-12-26 (27cn 70): invalid-count guard for fn_800910D4.
               'TLS_MATRIX_COUNT_GUARD',
               # 2026-12-26 (27cn 70): invalid-slot-count guard for the matrix copy loop.
               'TLS_MATRIX_SLOT_GUARD',
               # 2026-12-26 (27cn 70): caller guard at fn_80091A90.
               'TLS_MATRIX_CALLER_GUARD',
               # 2026-12-27 (session 51): TLS_IGNORE_HOST_INPUT skips physical keyboard/XInput/WinMM
               # polling; a shot arm must not inherit it from a shell (pass it explicitly if needed).
               'TLS_IGNORE_HOST_INPUT',
               # 2026-12-26 (27cn 74): event state-5 hold during the world transition fade.
               'TLS_EVENT_DELAY_TRANSITION',
               # 2026-12-26 (27cn 70): character-texture bake GXCopyTex destination trace.
               'TLS_GXCOPYTEX_TRACE',
               # 2026-12-27 (ev90/91): restores the host's wrong third pad-manager write into the
               # 1-byte atn singleton at *(0x8087EF70), which corrupts the heap; default-off diagnostic.
               'TLS_PAD_MGR_LEGACY',
               # 2026-11-22 (5z 27cf): the per-frame [TB] trace. It only prints, but one line per
               # guest frame turns a log into a wall; a shot run arms it deliberately if it wants it.
               'TLS_TB_TRACE',
               # 2026-11-22 (5z 27ch): the per-frame memory-chunk digests - prints only, but huge.
               'TLS_MEM_TRACE',
               # 2026-11-25 (5z 27cn 27): the [Nav] sample cadence. Print-only, but a cadence of 1
               # turns a 24 000-frame log into 24 000 rows; a shot must be the recorded 60 unless
               # -ArmEnv arms it deliberately (as the wall-touch instrument run does).
               'TLS_NAV_LOG_EVERY',
               # 2026-11-25 (5z 27cn 28): the wall hold. Behavioural (it zeroes the lateral near one
               # coordinate), so an inherited value would silently define the walk - -ArmEnv arms it.
               'TLS_NAV_WALL_HOLD',
               # 2026-11-25 (5z 27cn 29): the post-escape retarget. Behavioural too - it re-aims the
               # law at the passage point after a wall escape - so it is scrubbed on the same rule.
               'TLS_NAV_POSTFREE','TLS_NAV_POSTFREE_TO',
               # 2026-11-26 (5z 27cn 30): the wall flip. Behavioural (it negates the latched side at a
               # wall escape), so an inherited one would silently define the walk.
               'TLS_NAV_WALL_FLIP',
               # 2026-11-26 (5z 27cn 34): the LENGTH of the flip's hold (`TLS_NAV_WALL_FLIP=3`). Behavioural
               # too - it is how many frames the flipped side is written - so the same rule scrubs it.
               'TLS_NAV_WALL_FLIP_HOLD',
               # 2026-11-26 (5z 27cn 35): the hold's RELEASE threshold (`TLS_NAV_WALL_FLIP=3`). Behavioural
               # in the same way - it is where the held side is handed back to the recorded law.
               'TLS_NAV_WALL_FLIP_RELEASE',
               # 2026-11-27 (5z 27cn 40): WALK OUT OF THE RELEASE - n frames of straight stick, armed at the
               # release instead of at the sweep's free. Behavioural on the same rule.
               'TLS_NAV_WALL_FLIP_RELEASE_STRAIGHT',
               # 2026-11-27 (5z 27cn 38): the HEADING LEG AT THE HOLD'S RELEASE, and - closing a gap found
               # while adding it - the whole `TLS_NAV_HDG` family, which this list had never scrubbed. The
               # heading leg is behavioural (it owns the stick for a turn and a dash), so an inherited one
               # must never define a capture or a gate attempt.
               'TLS_NAV_HDG_AT_RELEASE',
               'TLS_NAV_HDG','TLS_NAV_HDG_RATE','TLS_NAV_HDG_DASH','TLS_NAV_HDG_TOL','TLS_NAV_HDG_TURN',
               'TLS_NAV_HDG_FWD','TLS_NAV_HDG_BACK','TLS_NAV_HDG_AT','TLS_NAV_HDG_DASHLAT',
               'TLS_NAV_HDG_PULSE','TLS_NAV_HDG_PWAIT','TLS_NAV_HDG_NOTURN') {
    Remove-Item "Env:\$v" -ErrorAction SilentlyContinue
}
$env:TLS_AURORA         = '1'
$env:TLS_AURORA_PUBLISH = '1'
if ($FallbackRenderer) {
    # Presence, not truth: the arming check is `getenv("TLS_AURORA") != NULL`, so an empty or "0"
    # value would still arm the DLL. Unset both.
    Remove-Item Env:\TLS_AURORA -ErrorAction SilentlyContinue
    Remove-Item Env:\TLS_AURORA_PUBLISH -ErrorAction SilentlyContinue
    Write-Host 'RENDERER: aurora DISARMED (-FallbackRenderer): the hand-rolled layer draws this run - NOT gate-comparable'
}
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
# ONE RUNNER AT A TIME, AND THIS IS A GUARD, NOT A HABIT (2026-11-17). Two runners write the same
# d3d11_screenshot_<present>.ppm names and the same stdout, so two of them silently corrupt each other's
# evidence - measured this session: a stale runner from a killed job was still alive (`job_kill` stops the
# wrapper, not the runner), a new run deleted its captures at start-up and the two fought over file names.
# A run that starts while another runner is alive is refused, so the only way in is a clean process table.
$alive = @(Get-Process tls_runner -ErrorAction SilentlyContinue)
if ($alive.Count -gt 0) {
    Write-Host ("FAIL: {0} tls_runner process(es) already alive (pid {1}) - two runners corrupt each other's captures and log" -f $alive.Count, (($alive | ForEach-Object { $_.Id }) -join ',')) -ForegroundColor Red
    exit 3
}$label = if ($Arm) { $Arm } else { ($ArmEnv -join '; ') }
if (-not $label) { $label = '(default renderer: aurora, shared present)' }

New-Item -ItemType Directory -Force -Path (Split-Path (Join-Path $root $Log)) | Out-Null
if ($AnalyzeLog) {
    # Re-analysis of an existing log: nothing is deleted and nothing is launched, because the
    # captures that log names still have to be on disk under build/recomp/.
    $Log = $AnalyzeLog
    Write-Host "ARM (re-analysed, no run): $AnalyzeLog"
} else {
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

if ($Fps -gt 0) { $label = "$label | --fps $Fps" }
# Pin the core set BEFORE launching: a child inherits its parent's affinity mask (5z 27ac).
if (-not $NoAffinity) {
    try {
        $want = [Convert]::ToInt64($Affinity, 16)
        $usable = (1L -shl [Math]::Min([Environment]::ProcessorCount, 62)) - 1L
        $mask = $want -band $usable
        if ($mask -eq 0) { $mask = $usable }
        (Get-Process -Id $PID).ProcessorAffinity = [IntPtr]$mask
        $effective = (Get-Process -Id $PID).ProcessorAffinity.ToInt64()
        $n = 0; for ($i = 0; $i -lt 20; $i++) { if ((($effective -shr $i) -band 1) -eq 1) { $n++ } }
        Write-Host ("affinity: 0x{0:X} ({1} logical CPUs; -NoAffinity opts out)" -f $effective, $n)
        if ($effective -ne $want) { Write-Host ("NOTE: asked 0x{0:X}, clamped to 0x{1:X} on this host" -f $want, $effective) -ForegroundColor Yellow }
    } catch {
        Write-Host ("WARNING: could not pin affinity ({0}) - this run may migrate between P and E cores" -f $_.Exception.Message) -ForegroundColor Yellow
    }
}
Write-Host "ARM: $label"
if ($Fps -gt 0) { & build\recomp\tls_runner.exe --window --minimized --frames $Frames --fps $Fps *> $Log }
else { & build\recomp\tls_runner.exe --window --minimized --frames $Frames *> $Log }
Write-Host "log: $Log (exit $LASTEXITCODE)"
}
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

# The captures this run actually wrote, in log order, with the PRESENT counter from each file name.
# The log names them, so the mapping never has to be assumed from an offset.
$dumps = @(Select-String -Path $Log -Pattern 'Dumped screenshot to (\S+\.ppm)' | ForEach-Object {
    $p = Join-Path $root $_.Matches[0].Groups[1].Value
    $m = [regex]::Match($p, '_(\d+)\.ppm$')
    if ($m.Success) { [pscustomobject]@{ Path = $p; Present = [int]$m.Groups[1].Value } }
})
$wanted = @($Shots -split ',' | ForEach-Object { [int]$_.Trim() })
if (($wanted | Where-Object { $_ -le 1800 }).Count -gt 0) {
    Write-Host "FAIL: every shot frame must be > 1800 (see the SHOT LIST RULE in this file's header)" -ForegroundColor Red
    exit 2
}
# THE SHOT LIST MUST BE ASCENDING, AND THIS IS NOT A STYLE RULE (2026-11-16, 5z 22).
# The runner writes its captures in CHRONOLOGICAL order (present counter), and the mapping below
# walks captures in log order against guest frames in ascending order. That is only true when the
# request is ascending. Measured: `-Shots '3480,3490,3500,3510,3520,2780,...'` (two blocks, out of
# order) printed guest 3480 against the capture of guest 2780 - a silent mis-labelling of every row,
# and the tell was only that two rows did not match the gate's hashes. Sorting is the fix and it is
# lossless: guest frame -> present counter is monotonic, so ascending request order IS chronological
# capture order. A non-ascending list is reported, not rejected, because silently reordering a
# caller's list is the same class of surprise in the other direction.
$sorted = @($wanted | Sort-Object)
if (($wanted -join ',') -ne ($sorted -join ',')) {
    Write-Host "NOTE: shot list was not ascending ($($wanted -join ',')); sorted to $($sorted -join ',') - the runner captures chronologically" -ForegroundColor Yellow
}
$wanted = $sorted

# ONE GUEST FRAME CAN PRESENT MORE THAN ONCE, AND THIS IS WHAT BROKE 5z 27x's READING
# (2026-11-16, tenth session). p8_cardA asked for four guest frames (2800, 3200, 3600, 4000) and
# the log named EIGHT captures, in pairs whose present counters are one apart:
# 3345/3346, 3945/3946, 4545/4546, 5145/5146. The tutorial-card state presents the scene and then
# the card within one guest frame, so a guest frame is a *run* of captures, not one file. The old
# "the last N captures are the N requested frames" rule then read the last four files as
# 2800/3200/3600/4000 when they were really 3600's and 4000's presents - `guest_2800.ppm` was
# `17FAE3BC` (a FIELD present of guest 3600), and that mislabelled row is the entire basis of
# "the card's timing varies between runs" (27x). Group captures whose present counters are
# adjacent, and require the number of groups to equal the number of requested frames.
$groupGap = 10   # our shot lists step >= 100 guest frames, so two groups are >= 100 counters apart
$groups = New-Object System.Collections.ArrayList
foreach ($d in $dumps) {
    if ($groups.Count -eq 0 -or ($d.Present - $groups[$groups.Count - 1].Last) -gt $groupGap) {
        [void]$groups.Add([pscustomobject]@{ Last = $d.Present; Dumps = (New-Object System.Collections.ArrayList) })
        [void]$groups[$groups.Count - 1].Dumps.Add($d)
    } else {
        [void]$groups[$groups.Count - 1].Dumps.Add($d)
        $groups[$groups.Count - 1].Last = $d.Present
    }
}
# guest frame N gets one GROUP of captures. The last capture in the group is the frame as it was
# finally presented (the card over the scene while the card is up), so that is the row that is
# reported; the earlier presents of the same guest frame are kept in the archive as `_p<k>`.
# A MISSING CAPTURE IS FATAL, NOT A WARNING (2026-11-16, 5z 27m/27r): one missed capture shifts
# every row by one and the table reads as evidence with every frame mislabelled. Measured on
# p8_bprobe.log (last shot at -Frames), where the run never captured its final request.
$tail = @($groups | Select-Object -Last $wanted.Count)
if ($tail.Count -ne $wanted.Count) {
    Write-Host ("FAIL: asked for {0} shots, the log names {1} distinct capture point(s) - every row below would be mislabelled" -f $wanted.Count, $tail.Count) -ForegroundColor Red
    Write-Host '      (a shot requested at a guest frame >= -Frames is never captured: keep the last shot below it)'
    exit 1
}
$out = @()
for ($i = 0; $i -lt $tail.Count; $i++) {
    $g = $tail[$i]
    $lastDump = $g.Dumps[$g.Dumps.Count - 1]
    if (-not (Test-Path $lastDump.Path)) {
        Write-Host ("FAIL: the log names {0} but the file is gone - cannot label this run" -f (Split-Path $lastDump.Path -Leaf)) -ForegroundColor Red
        exit 1
    }
    $st = Get-PpmStats $lastDump.Path
    if (-not $st) { Write-Host ("FAIL: {0} is not a readable PPM" -f $lastDump.Path) -ForegroundColor Red; exit 1 }
    $out += [pscustomobject]@{
        GuestFrame = $wanted[$i]; File = $st.File; Pres = $g.Dumps.Count; Luma = $st.Luma
        R = $st.R; G = $st.G; B = $st.B; Sha = $st.Sha
    }
}
if (($out | Where-Object { $_.Pres -gt 1 }).Count -gt 0) {
    Write-Host 'NOTE: some guest frames presented more than once (Pres > 1 - the card state presents scene then card); the row is the LAST present, the others are archived as guest_<frame>_p<k>.ppm' -ForegroundColor Yellow
}
$out | Format-Table -AutoSize | Out-String -Width 200 | Write-Host

# ARCHIVE THIS RUN'S CAPTURES UNDER ITS OWN LOG NAME, BEFORE ANYTHING ELSE DELETES THEM (2026-11-16,
# 5z 27u). This tool deletes every d3d11_screenshot_*.ppm at the START of the next run, so a session
# that launches a follow-up before converting loses the pixels permanently - measured: a 49 000-frame
# run's three captures were gone when the control run started, and only the hash/luma table survived.
# Copying here makes rule (iii) automatic: build/recomp/shots/<log name>/guest_<frame>.ppm, with
# guest_<frame>_p<k>.ppm for the extra presents of a frame that presented more than once.
$archive = Join-Path $root (Join-Path 'build\recomp\shots' ([System.IO.Path]::GetFileNameWithoutExtension($Log)))
New-Item -ItemType Directory -Force -Path $archive | Out-Null
$copied = 0
for ($i = 0; $i -lt $tail.Count; $i++) {
    $g = $tail[$i]
    for ($k = 0; $k -lt $g.Dumps.Count; $k++) {
        $src = $g.Dumps[$k].Path
        if (-not (Test-Path $src)) { continue }
        $leaf = if ($k -eq $g.Dumps.Count - 1) { "guest_{0}.ppm" -f $wanted[$i] }
                else { "guest_{0}_p{1}.ppm" -f $wanted[$i], ($k + 1) }
        Copy-Item $src (Join-Path $archive $leaf) -Force
        $copied++
    }
}
Write-Host ("captures archived: {0} -> {1} file(s)" -f $archive, $copied)
$game = Select-String -Path $Log -Pattern '\[TLS Frame\s+(\d+)\] Seq: Game' | Select-Object -First 1
if ($game) { Write-Host ("handover: guest frame " + $game.Matches[0].Groups[1].Value) }
else { Write-Host 'handover: Seq: Game NEVER REACHED - this run is not comparable' -ForegroundColor Red }
$vtx = Select-String -Path $Log -Pattern '\[TLS Frame\s+2820\]' | Select-Object -First 1
if ($vtx) { Write-Host ("scene anchor: " + $vtx.Line.Trim()) }
