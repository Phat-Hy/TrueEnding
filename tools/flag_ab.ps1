# Interleaved A/B harness for a speed change (phase 5, 2026-11-14).
#
# The project's rule for a speed claim is an INTERLEAVED old/new pair (AGENTS.md invariant 5): the
# arms alternate A,B,A,B on the same scene, script and frame count, so host drift lands on both.
# Two kinds of arm are supported, and they are both "one binary" in the sense the rule means:
#
#   * different binaries  (-Exe a.exe,b.exe)          - a codegen or code change
#   * one binary, different env (-Exe a.exe -ArmEnv ...) - a runtime A/B switch
#
# WHICH OF THE TWO TO USE — learned the expensive way (dossier §5x 2, 2026-11-16). The env form is
# only legitimate when the arm really is a *runtime* switch. It is NOT a stand-in for the old code
# shape: pricing the store-note rewrite with `-ArmEnv ',TLS_STORE_NOTE=1'` read a -4.8 / -10.2 ms win
# where the rebuilt old binary measured -1.32 / -1.42, because the arm pays a call through a symbol
# whose inlining and layout are not the old binary's. For a CODE-SHAPE change: revert the sources,
# rebuild, check that the old hash reproduces byte-for-byte, then pass the two binaries to -Exe.
# The reverted tree is also the only A arm whose hash can be quoted in the docs.
#
# WHAT IT ADDS OVER A PLAIN RUN LOOP, and why each part exists:
#
#   1. A REACH CHECK. Three separate times in this project a "speed measurement" was a run that
#      never entered the field: it sat on the title screen (2 154 vtx), or reached Game at frame
#      780 instead of 1 680, and every number derived from it was garbage. A run is only usable
#      when `[TLS Frame N] Seq: Game` appears at the expected handover AND the anchor frame drew
#      real geometry. Every row now carries Handover / VtxAt2100 / Seq and a VALID flag, and the
#      summary prints the invalid runs instead of averaging them in.
#   2. The pair difference is printed per rep, because the number that answers the question is the
#      WITHIN-PAIR difference (host drift cancels), not the mean of either arm.
#
# Usage:
#   pwsh tools/flag_ab.ps1 -Exe build\recomp\tls_runner.exe -ArmEnv ",TLS_XF_NO_FASTCHAN=1" -Tag chan
#   pwsh tools/flag_ab.ps1 -Exe build\recomp\ab\a.exe,build\recomp\ab\b.exe -Tag flag
param(
    # Comma-separated runner paths. Taken as ONE string on purpose: the harness that launches this
    # script quotes the whole -Command line, and a [string[]] parameter then received the entire
    # list as a single element ("no such runner: a.exe,b.exe").
    [Parameter(Mandatory=$true)][string]$Exe,
    # Comma-separated per-arm env, same order as -Exe. Each item is either empty or NAME=VALUE
    # (several may be joined with ';'). Empty means "the default path".
    [string]$ArmEnv = '',
    [string]$Tag = 'flag',
    [int]$Frames = 2200,
    [int]$Reps = 2,
    [switch]$NoScript,
    # The gate's handover. A run whose Game transition lands elsewhere is reported, not averaged.
    [int]$ExpectHandover = 1680,
    # The field anchor: speed_report's class line reads [TLS Frame 2100]'s vtx.
    [int]$MinVtx = 0,        # 0 by default since 2026-11-15: under aurora the layer legitimately draws NOTHING (the vertex path is skipped when aurora presents). A non-zero value is for arms whose validity you want to prove by geometry, e.g. layer-only or pre-land A/Bs.
    # THE AURORA WORKLOAD ANCHOR (2026-11-16, dossier §5z). With MinVtx 0 the vtx test passes on a run
    # that drew nothing at all, so a validity check that stops there cannot tell two different field
    # scenes apart - which is how the same binary reported 34 ms and 50 ms as equally valid. The DLL's
    # own feed count (`[AuroraPublish] ... mean D draw(s)/frame`) is the anchor that exists on the
    # shipped renderer; an arm is valid when it reached Game at the expected handover AND either drew
    # real layer geometry or fed real aurora geometry.
    [int]$MinDraws = 50,
    # Print the resolved arms and exit (a parsing mistake must cost a second, not a run).
    [switch]$DryRun,
    # Skip the host-quiescence precondition. Only for a run whose numbers will not be quoted: on a
    # loaded host the workload itself moves (tools/host_quiet.ps1, AGENTS.md section 0).
    [switch]$Force
)

$ErrorActionPreference = 'Stop'
$root = Split-Path -Parent (Split-Path -Parent $MyInvocation.MyCommand.Path)
Set-Location $root
if ($env:TLS_FLAG_AB_DEBUG) { Write-Host ("DEBUG ArmEnv=[{0}] Exe=[{1}]" -f $ArmEnv, $Exe) }
$arms = @($Exe.Split(',') | ForEach-Object { $_.Trim() } | Where-Object { $_ })
# Per-arm env, split and normalised with explicit loops. The pipeline form of this lost an empty
# leading entry (",X=1" collapsed to one arm) - and a harness that silently measures one arm twice
# would have produced a beautiful, meaningless A/B.
# '' , '-' and 'NONE' all mean "the default path".
$envList = New-Object System.Collections.ArrayList
foreach ($raw in $ArmEnv.Split(',')) {
    $v = $raw.Trim()
    if ($v -eq '-' -or $v -eq 'NONE' -or $v -eq 'none') { $v = '' }
    [void]$envList.Add($v)
}
if ($env:TLS_FLAG_AB_DEBUG) { Write-Host ("DEBUG exe arms={0} env items=[{1}]" -f $arms.Count, ($envList -join '|')) }
# One binary with two runtime settings is the cleanest form of this A/B (the binary is identical by
# construction), so a single -Exe paired with several -ArmEnv entries replicates that exe once per
# env entry instead of asking the caller to pass the same path twice.
if ($arms.Count -eq 1 -and $envList.Count -gt 1) {
    $first = $arms[0]
    $arms = @()
    foreach ($ignored in $envList) { $arms += $first }
}
while ($envList.Count -lt $arms.Count) { [void]$envList.Add('') }
if ($envList.Count -gt $arms.Count) { throw "-ArmEnv has $($envList.Count) entries for $($arms.Count) runners" }
$SCRIPT = '600-612:A,900-912:A,1200-1212:A,1440-1452:UP,1500-1512:A,1600-1612:A,1700-1712:A,1800-1812:A'

$labels = @()
for ($a = 0; $a -lt $arms.Count; $a++) {
    $e = $arms[$a]
    $p = if (Test-Path $e) { (Resolve-Path $e).Path } else { Join-Path $root $e }
    if (-not (Test-Path $p)) { throw "no such runner: $e" }
    $h = (Get-FileHash $p -Algorithm SHA256).Hash
    $label = [IO.Path]::GetFileNameWithoutExtension($p)
    if ($envList[$a]) { $label = "$label@" + ($envList[$a] -replace ';', '+') }
    $labels += $label
    Write-Host ("arm {0}: {1}  sha256 {2}  {3:N0} B  env='{4}'" -f $label, $p, $h.Substring(0,8), (Get-Item $p).Length, $envList[$a])
}
if ($labels.Count -lt 2) { throw 'need at least two arms' }
Write-Host ("shape: {0}  frames {1}  reps {2}  tag {3}  expect handover {4}" -f `
    $(if ($NoScript) { 'N (no input script)' } else { 'S (gate script)' }), $Frames, $Reps, $Tag, $ExpectHandover)
if ($DryRun) { Write-Host ("dry run: {0} arm(s), {1} env entr(ies) - nothing launched" -f $arms.Count, $envList.Count); exit 0 }

# PRECONDITION: a TIMING measurement needs a quiet host - that is what this refusal is for, and it is
# NOT a rule about runs in general (2026-11-20): pinned navigation and picture runs are valid under CPU
# load (`invariant.ps1` / `shot_arm.ps1` pin themselves; AGENTS.md section 0). This script compares CPU/Gfx
# columns, and host load moves those columns by +/-30 % and the workload itself (9 846 ... 404 706 vtx at
# guest 2100), so a pair taken on a busy machine is not a slow measurement - it is a different experiment.
# The check runs before arm 1, not in the interpretation afterwards.
if (-not $Force) {
    & pwsh tools/host_quiet.ps1
    if ($LASTEXITCODE -ne 0) {
        Write-Host 'flag_ab: host busy - refusing to measure (pass -Force only for a run you will not quote)' -ForegroundColor Red
        exit 1
    }
}

$save   = 'SaveData\title\00010000\534c5345\data\savedata.dat'
$banner = 'SaveData\title\00010000\534c5345\data\banner.bin'
$tmp    = 'SaveData\tmp\savedata.dat'
New-Item -ItemType Directory -Force logs_ap\perf | Out-Null

function Run-One([string]$path, [string]$label, [string]$extraEnv, [int]$rep, [int]$arm, [string]$suffix = '') {
    # A stale staging save makes the scripted presses race the attract screen (invariant.ps1's
    # retry policy exists for this), so every arm starts from the same clean state.
    Remove-Item $save, $banner, $tmp -Force -ErrorAction SilentlyContinue
    # Scrub EVERY TLS_* switch, not a hand-maintained list. It used to be a list, and an arm
    # switch missing from it leaked into the next arm: TLS_JOY_ALWAYS_PROBE=1 set by arm 2 was
    # still set in rep 2's arm 1, which then measured the OLD path and turned a clean
    # -84.91 ms / -84.91 ms pair into -84.91 / +0.40 (2026-11-14, dossier 5q). A silent
    # one-armed A/B is the exact failure this harness exists to prevent, so the scrub is
    # now a wildcard with the harness's own three switches exempt.
    $keep = @('TLS_AURORA','TLS_AURORA_PUBLISH','TLS_PRESENT_SPLIT')
    foreach ($e in (Get-ChildItem Env: | Where-Object { $_.Name -like 'TLS_*' })) {
        if ($keep -notcontains $e.Name) { Remove-Item "Env:\$($e.Name)" -ErrorAction SilentlyContinue }
    }
    $env:TLS_AURORA         = '1'
    $env:TLS_AURORA_PUBLISH = '1'
    $env:TLS_PRESENT_SPLIT  = '1'
    if (-not $NoScript) { $env:TLS_INPUT_SCRIPT = $SCRIPT }
    if ($extraEnv) {
        foreach ($kv in $extraEnv.Split(';')) {
            $eq = $kv.IndexOf('=')
            if ($eq -gt 0) { Set-Item "Env:\$($kv.Substring(0,$eq))" $kv.Substring($eq + 1) }
        }
    }
    $safe = $label -replace '[^A-Za-z0-9_.-]', '_'
    # The arm index goes in the NAME only when two arms share a label (a null A/B): otherwise the second
    # arm's log overwrote the first one's and a "pair" of one run was reported as 0.00 ms.
    $log = "logs_ap\perf\{0}_{1}{2}_r{3}.log" -f $Tag, $safe, $suffix, $rep
    $t0 = Get-Date
    & $path --window --minimized --novsync --fps 60 --frames $Frames *> $log
    $code = $LASTEXITCODE
    $secs = [int]((Get-Date) - $t0).TotalSeconds
    Write-Host ("  {0,-28} rep {1}  exit={2}  {3}s  -> {4}" -f $label, $rep, $code, $secs, $log)
    return $log
}

$logs = @{}
for ($r = 1; $r -le $Reps; $r++) {
    for ($a = 0; $a -lt $arms.Count; $a++) {
        $p = if (Test-Path $arms[$a]) { (Resolve-Path $arms[$a]).Path } else { Join-Path $root $arms[$a] }
        $dup = @($labels | Where-Object { $_ -eq $labels[$a] }).Count -gt 1
        $log = Run-One $p $labels[$a] $envList[$a] $r $a $(if ($dup) { "_a$a" } else { '' })
        $logs["$a|$r"] = $log
    }
}

Write-Host ''
$summary = @()
# KEYED BY ARM INDEX, not by label: two arms that resolve to the same label (a null A/B - the same
# binary twice, which is how this host's pair noise gets measured) used to collide in the log table and
# silently report one run twice as a 0.00 ms "pair".
for ($a = 0; $a -lt $arms.Count; $a++) {
    $label = $labels[$a]
    foreach ($rep in 1..$Reps) {
        $log = $logs["$a|$rep"]
        if (-not $log -or -not (Test-Path $log)) { continue }
        $out = & pwsh tools/speed_report.ps1 -Log $log
        $out | Write-Host
        $field = ($out | Select-String 'field 1890-2190').Line
        $handover = -1
        $hm = Select-String -Path $log -Pattern '\[TLS Frame\s+(\d+)\] Seq: Game' | Select-Object -First 1
        if ($hm) { $handover = [int]$hm.Matches[0].Groups[1].Value }
        $seq = 'none'
        $sm = Select-String -Path $log -Pattern '\[TLS Frame 2100\] Seq: (\S+)' | Select-Object -First 1
        if ($sm) { $seq = $sm.Matches[0].Groups[1].Value }
        # THE WORKLOAD OF THE FIELD ROWS FIRST (2026-11-16, §5z 11). The 500-publish anchor is a
        # run-identity statement: in a 2 200-frame run none of its windows covers guest 1 890-2 190,
        # so a validity test that stopped there was checking a different part of the scene. The
        # runner now drains aurora's counters onto every 30-frame row, so the field window's own mean
        # is available and is what validity uses; the anchor stays as the fallback for old logs.
        $draws = -1; $cpcs = -1
        $rw = @(Select-String -Path $log -Pattern '^\[Runner\] Frame (-?\d+) .*\| AuroraWork: (\d+) draw\(s\), (\d+) copy\(s\)/frame' |
                Where-Object { $f = [int]$_.Matches[0].Groups[1].Value; $f -ge 1890 -and $f -le 2190 } |
                ForEach-Object { [pscustomobject]@{ D = [int]$_.Matches[0].Groups[2].Value; C = [int]$_.Matches[0].Groups[3].Value } })
        if ($rw.Count -gt 0) {
            $draws = [int][math]::Round((($rw | Measure-Object D -Average).Average))
            $cpcs = [int][math]::Round((($rw | Measure-Object C -Average).Average))
        } else {
            $am = Select-String -Path $log -Pattern '\[AuroraPublish\] fed \d+ frame\(s\) \| last \d+(?: \(guest -?\d+\.\.-?\d+\))?: mean (\d+) draw\(s\), (\d+) copy cmd\(s\)/frame'
            if ($am) { $draws = [int]$am[$am.Count - 1].Matches[0].Groups[1].Value; $cpcs = [int]$am[$am.Count - 1].Matches[0].Groups[2].Value }
        }
        if ($field) {
            # the row is: phase CPU Gfx Total fps ns/block TCPU - parse from the phase name, because
            # the first number on the line is the window's FROM frame (1890), not a cost.
            $m = [regex]::Match($field, 'field 1890-2190\s+([\d.]+)\s+([\d.]+)\s+([\d.]+)\s+([\d.]+)\s+([\d.]+)\s+([-\d.]+)')
            $cls = ($out | Select-String 'class\s+:').Line
            $vtx = -1
            $vm = [regex]::Match($cls, 'vtx (\d+)')
            if ($vm.Success) { $vtx = [int]$vm.Groups[1].Value }
            $valid = ($seq -eq 'Game') -and ($handover -eq $ExpectHandover) -and (($vtx -ge $MinVtx) -or ($draws -ge $MinDraws))
            if ($m.Success) {
                $summary += [pscustomobject]@{ Arm = $label; Rep = $rep; Valid = $valid
                    Handover = $handover; Seq = $seq; Vtx2100 = $vtx; AuroraDraws = $draws; AuroraCopies = $cpcs
                    CPU = [double]$m.Groups[1].Value; Gfx = [double]$m.Groups[2].Value
                    Total = [double]$m.Groups[3].Value; Fps = [double]$m.Groups[4].Value
                    NsBlock = [double]$m.Groups[5].Value; TCPU = [double]$m.Groups[6].Value }
            }
        }
    }
}

if ($summary.Count -gt 0) {
    Write-Host ''
    Write-Host 'FIELD 1890-2190 SUMMARY  (Valid = reached Game at the expected handover AND (layer vtx >= MinVtx OR aurora draws >= MinDraws))'
    $summary | Format-Table -AutoSize | Out-String | Write-Host
    $summary | Export-Csv -NoTypeInformation -Path "logs_ap\perf\{0}_summary.csv" -Encoding utf8

    # The within-pair difference is the evidence; a mean across arms is not, because the host drifts
    # across the pass. Only pairs where BOTH runs are valid are reported.
    $bad = $summary | Where-Object { -not $_.Valid }
    if ($bad) {
        Write-Host 'INVALID RUNS (not evidence - do not average them in):' -ForegroundColor Yellow
        $bad | ForEach-Object { Write-Host ("  {0} rep {1}: handover {2}, seq {3}, vtx {4}, aurora {5} draw(s)/frame" -f $_.Arm, $_.Rep, $_.Handover, $_.Seq, $_.Vtx2100, $_.AuroraDraws) -ForegroundColor Yellow }
    }
    Write-Host 'WITHIN-PAIR DIFFERENCES (A - B, ms; negative = A faster)'
    foreach ($rep in 1..$Reps) {
        $pair = $summary | Where-Object { $_.Rep -eq $rep }
        if ($pair.Count -lt 2 -or ($pair | Where-Object { -not $_.Valid })) { continue }
        $a = $pair[0]; $b = $pair[1]
        Write-Host ("  rep {0}: CPU {1,7:N2} vs {2,7:N2}  -> {3,7:N2}   Total {4,7:N2} vs {5,7:N2} -> {6,7:N2}   (vtx {7} / {8})" -f `
            $rep, $a.CPU, $b.CPU, ($a.CPU - $b.CPU), $a.Total, $b.Total, ($a.Total - $b.Total), $a.Vtx2100, $b.Vtx2100)
    }
}
