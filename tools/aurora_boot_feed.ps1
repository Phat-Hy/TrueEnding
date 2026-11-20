<#
    tools/aurora_boot_feed.ps1 - DOES THE BOOT'S "DEFAULT-STATE PIPELINE" COME FROM A FRAME THE HOST
    DISCARDED? Two short runs and one comparison.

    WHY THIS EXISTS (2026-11-19, nineteenth session, dossier 5z 27bh/27bj). The gate's boot used to
    abort inside aurora at guest frame 8 with `unhandled tcg src 21` - a GX draw whose TEXGEN was
    never configured. The DLL-side config print proved the state is aurora's own untouched default
    (texcoord 0, mtx GX_IDENTITY, postMtx GX_PTIDENTITY, src GX_MAX_TEXGENSRC, all TEX attrs GX_NONE,
    one TEV stage), and the 18th session measured that no FIFO is handed to the DLL before the abort.
    But the host has a state-continuity hole of its own: `tls_aurora_frame_end` THROWS AWAY every
    frame under 4 096 bytes unless `TLS_AURORA_KEEP_SMALL=1` (`s_len = 0`, i.e. the frame's XF/BP
    writes are dropped, not just its draws). A guest whose GXInit lands in a small frame and whose
    first draw lands in a large one therefore reaches aurora with a HALF-BUILT state - which is
    exactly the shape the FATAL printed.

    THE TEST. Run A: `TLS_AURORA_FED_DUMP=<dir>` alone - every discarded frame's SIZE is printed
    (`[AuroraFed] discarding frame N's X bytes`), and the first frame that is fed is dumped. Run B:
    the same with `TLS_AURORA_KEEP_SMALL=1` - the small frames are kept, so the cumulative stream
    reaches the threshold with its state intact and the first feed is a different (earlier) frame.

    WHAT SETTLES IT. If A discards frames 0..7 and warns, and B feeds a single frame that CONTAINS
    the texgen writes and does NOT warn, then the "default state" is the HOST's discard and the fix
    is `KEEP_SMALL` becoming the default (a continuity fix, not a shader fallback) - and the gate has
    to be re-run on it, because the first fed frame moves. If B still warns with a complete prefix,
    the pipeline really is built by the DLL without a guest feed and the next instrument is a
    DLL-side backtrace at `build_shader_info`/`pipeline_ref` (TLS_AURORA_DLL can point at a probe
    build, so the gate-green DLL on disk is never replaced).

    HOST (2026-11-20): the two runs are SHORT, and the question they answer - which frames the host hands
    the DLL, and whether their state is complete - is not a timing measurement, so CPU load does not
    matter: `shot_arm.ps1` pins the run itself. What can matter is a GPU-saturating game (it moves the
    boot enough to change what frame 8 contains), so the GPU state is printed and recorded rather than
    refused. Every line the decision needs is printed at the end.

    Usage:
        pwsh tools/aurora_boot_feed.ps1
        pwsh tools/aurora_boot_feed.ps1 -Frames 60 -Tag bf2
#>
param(
    [int]$Frames = 200,
    [string]$Tag = 'bf1'
)

$ErrorActionPreference = 'Stop'
$root = Split-Path -Parent (Split-Path -Parent $MyInvocation.MyCommand.Path)
Set-Location $root

# Host: informational, not a gate (CPU load is covered by the pin in shot_arm.ps1). The GPU is recorded
# because a full-screen 3D game can move the boot and therefore which guest frame is frame 8.
$quiet = & pwsh -NoProfile -File tools/host_quiet.ps1 2>&1
if ($LASTEXITCODE -ne 0) {
    Write-Host 'NOTE: the CPU is busy - fine here (the runs are short and shot_arm pins them).' -ForegroundColor Yellow
}
$gpu = ''
try { $gpu = (& nvidia-smi --query-gpu=utilization.gpu,clocks.current.graphics,power.draw --format=csv,noheader 2>$null | Select-Object -First 1) } catch { }
if ($gpu) {
    Write-Host ("gpu: {0}" -f $gpu.Trim()) -ForegroundColor DarkGray
    if ($gpu -match '^\s*(\d+)' -and [int]$Matches[1] -ge 25) {
        Write-Host 'NOTE: the GPU is busy - a GPU-saturating game can move the boot, so read these two arms as indicative only.' -ForegroundColor Yellow
    }
}

$dirA = "logs_ap/fed_${Tag}_off"
$dirB = "logs_ap/fed_${Tag}_on"
Remove-Item -Recurse -Force $dirA, $dirB -ErrorAction SilentlyContinue

function Run-Arm([string]$name, [string]$envSpec, [string]$log, [int]$frames) {
    Write-Host "`n=== $name ==============================================="
    $shot = [Math]::Max(1, $frames - 40)
    & pwsh -NoProfile -File tools/shot_arm.ps1 -Log $log -Arm $name -ArmEnv $envSpec `
        -Frames $frames -Shots "$shot" 2>&1 | Select-Object -Last 4
}

# ARM A: the shipped behaviour. FED_DUMP is what makes the discards visible at all.
Run-Arm "boot feed A (KEEP_SMALL off)" "TLS_AURORA_FED_DUMP=$dirA" "logs_ap/boot_feed_${Tag}_off.log" $Frames
# ARM B: keep the small frames, so the first feed carries the state that frames 0..N-1 wrote.
Run-Arm "boot feed B (KEEP_SMALL on)" "TLS_AURORA_FED_DUMP=$dirB,TLS_AURORA_KEEP_SMALL=1" "logs_ap/boot_feed_${Tag}_on.log" $Frames

$logA = "logs_ap/boot_feed_${Tag}_off.log"
$logB = "logs_ap/boot_feed_${Tag}_on.log"

function Report([string]$label, [string]$log, [string]$dir) {
    $text = Get-Content $log -Raw
    $disc = [regex]::Matches($text, '\[AuroraFed\] discarding frame (\d+)''s (\d+)-byte')
    $warn = [regex]::Matches($text, 'unhandled tcg src (\d+)')
    $map  = $text -match 'guest memory mapped'
    Write-Host ("`n{0}  ({1})" -f $label, $log)
    Write-Host ("  frames DISCARDED by the <4096-byte filter: {0}" -f $disc.Count)
    foreach ($m in $disc | Select-Object -First 12) {
        Write-Host ("    frame {0,3}: {1} bytes thrown away (state included)" -f $m.Groups[1].Value, $m.Groups[2].Value)
    }
    Write-Host ("  guest memory mapped at some point: {0}" -f $map)
    Write-Host ("  'unhandled tcg src' warnings: {0} {1}" -f $warn.Count, $(if ($warn.Count) { '(src ' + (($warn | ForEach-Object { $_.Groups[1].Value }) -join ',') + ')' } else { '(NONE - the state was complete)' }))
    if (Test-Path $dir) {
        $f = @(Get-ChildItem $dir -File -Filter 'fed_*.bin' -ErrorAction SilentlyContinue | Sort-Object Name)
        Write-Host ("  fed frames dumped: {0}" -f $f.Count)
        foreach ($x in $f | Select-Object -First 4) { Write-Host ("    {0}  {1} B" -f $x.Name, $x.Length) }
        if ($f.Count -gt 0) {
            # The decisive per-arm reading: does the FIRST fed frame carry the texgen writes its draws
            # inherit? aurora_fed_read.py keeps XF/BP state across frames and says whether any draw
            # samples a texcoord no texgen produces.
            Write-Host '  --- aurora_fed_read.py (first fed frames) ---'
            & python tools/aurora_fed_read.py $dir 2>&1 | Select-String -Pattern 'aborts aurora|no texgen|NEVER WRITTEN|fed  *\d+ frame|total draws' | Select-Object -First 8 | ForEach-Object { '    ' + $_.Line.Trim() }
        }
    }
}

Report 'ARM A (shipped)' $logA $dirA
Report 'ARM B (KEEP_SMALL=1)' $logB $dirB

Write-Host "`n=== what the two arms mean ================================"
Write-Host 'If A discards frames before its first feed and warns, while B feeds a frame that carries'
Write-Host 'those writes and does NOT warn, the frame-8 pipeline is the HOST''s small-frame discard'
Write-Host '(a continuity hole), and KEEP_SMALL becoming the default is the fix - re-gate it, because'
Write-Host 'the first fed frame moves. If B still warns, the DLL is building the pipeline itself and'
Write-Host 'the next instrument is a probe build used through TLS_AURORA_DLL (never the gated DLL).'
exit 0
