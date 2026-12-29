# tools/probe.ps1 - compact, reusable probe launcher for the native runner (2026-12-29, session 60).
#
# One run, many questions: use the four watch addresses, the up-to-8 dump frames x 4 ranges and the
# multi-PC TLS_DUMP_AT_PC in ONE run instead of one hypothesis per 17-minute run.  Read the result
# with tools/probe_summary.py (it prints only the interesting lines; never read the whole log).
#
# Checkpoints: a full run can save TLS_SNAPSHOT_SAVE=<frame>:<path> at the top of <frame>; later
# runs pass -LoadSnapshot <path> to resume at that frame (no boot, no prefix).  This skips the
# deterministic story prefix (e.g. the phase-14 checkpoint f24500) and turns a phase-14/15/16
# experiment from ~17 min into ~1 min.  Snapshot runs are valid for GUEST-STATE/STORY measurements
# only - the host GX/aurora/audio state is not restored (no picture or timing claims from a resumed
# run), and TLS_SNAPSHOT_* are gate-scrubbed (never inherit into a measurement).
#
# Examples:
#   # full run to phase 14, save the checkpoint at f24500 (once):
#   pwsh tools/probe.ps1 -Name s61ckpt -Frames 26000 -PrefixPreset phase14 -SaveSnapshot 24500
#   # resume at f24500 and test A at 24901 + nav entry13/14 to f26000:
#   pwsh tools/probe.ps1 -Name s61a -Frames 26000 -LoadSnapshot logs_ap/keep/snap_s61ckpt_f24500.bin `
#        -InputScript '24901-24961:A' -Watch '81169244,8159E980,8159E97C,8159F6C4' -WatchFrom 24500 -WatchTo 26000 `
#        -Dump '8159E420,0x1500;8115F080,0x2600;815C16C0,0x200;81841FB0,0xA80' -DumpFrames '24500:25000:26000'
param(
    [string]$Name = 'probe',
    [int]$Frames = 25000,
    [string]$InputScript = '',
    [ValidateSet('', 'boot20', 'phase14')]
    [string]$PrefixPreset = '',
    [string]$Poke = '',
    [string]$Watch = '',
    [int]$WatchFrom = -1,
    [int]$WatchTo = -1,
    [string]$Dump = '',
    [string]$DumpFrames = '',
    [string]$DumpAtPc = '',
    [string]$Nav = '',
    [string]$NavWaypoints = '',
    [switch]$NavProgress,
    [string]$SaveSnapshot = '',
    [string]$LoadSnapshot = '',
    [string[]]$ExtraEnv = @(),
    [switch]$NoAurora,
    [switch]$NoGuards,
    [switch]$KeepSaveData,
    [switch]$SkipHandoverCheck,
    [int]$WaitHandover = 55,
    [int]$Attempts = 10,
    [switch]$QuietSummary
)
$ErrorActionPreference = 'Stop'
$root = Split-Path -Parent $PSScriptRoot
Set-Location $root
if (@(Get-Process tls_runner -ErrorAction SilentlyContinue).Count) {
    Write-Host 'probe: tls_runner is already running - one runner at a time'
    exit 8
}
Get-ChildItem Env: | Where-Object { $_.Name -like 'TLS_*' } | ForEach-Object { Remove-Item "Env:\$($_.Name)" -ErrorAction SilentlyContinue }
Get-ChildItem build\recomp\memdump_*.bin, build\recomp\atpc_*.bin -ErrorAction SilentlyContinue | Remove-Item -Force

# Standard prefixes (the 20-entry title/intro entry plus the session-60 phase route).
$PREFIX_BOOT20 = '600-612:A,900-912:A,1200-1212:A,1440-1452:UP,1500-1512:A,1600-1612:A,1700-1712:A,1800-1812:A'
$PREFIX_PHASE14 = $PREFIX_BOOT20 + ',3900-5100:LUP,5200-5450:A,6300-6550:A,6600-7100:LRIGHT,7100-8800:LUP,9450-24961:LUP,9701-9761:A,24901-24961:A'
if (-not $InputScript) {
    if ($PrefixPreset -eq 'boot20') { $InputScript = $PREFIX_BOOT20 }
    elseif ($PrefixPreset -eq 'phase14') { $InputScript = $PREFIX_PHASE14 }
}
# The phase14 route needs its phase-7 poke (otherwise the natural 20-entry prefix stalls at
# phase 11) and, after the checkpoint, the session-60 nav (entry 13 -> entry 14).  Preset them
# unless the caller overrides; a -LoadSnapshot run usually passes -InputScript/-Nav itself.
if ($PrefixPreset -eq 'phase14') {
    if (-not $Poke) { $Poke = '81169244:7:4700' }
    if (-not $Nav) {
        $Nav = '374.91,-414.46,24970,6'
        if (-not $NavWaypoints) { $NavWaypoints = '374.91,-414.46,6;296.21,-572.39,6' }
        $NavProgress = $true
    }
}

if (-not $LoadSnapshot -and -not $KeepSaveData) {
    Remove-Item 'SaveData\title\00010000\534c5345\data\savedata.dat' -Force -ErrorAction SilentlyContinue
    Remove-Item 'SaveData\title\00010000\534c5345\data\banner.bin' -Force -ErrorAction SilentlyContinue
    Remove-Item 'SaveData\tmp\savedata.dat' -Force -ErrorAction SilentlyContinue
}

if ($InputScript) { $env:TLS_INPUT_SCRIPT = $InputScript }
$env:TLS_IGNORE_HOST_INPUT = '1'
if (-not $NoAurora) { $env:TLS_AURORA = '1'; $env:TLS_AURORA_PUBLISH = '1' }
if (-not $NoGuards) {
    $env:TLS_RETICLE_ZERO_GUARD = '1'; $env:TLS_NODE_ZERO_GUARD = '1'
    $env:TLS_MATRIX_SET_GUARD = '1'; $env:TLS_MATRIX_COUNT_GUARD = '1'
    $env:TLS_MATRIX_SLOT_GUARD = '1'; $env:TLS_MATRIX_CALLER_GUARD = '1'
}
if ($Poke) { $env:TLS_POKE = $Poke }
if ($Watch) {
    $env:TLS_WATCH_ADDR = $Watch
    if ($WatchFrom -ge 0) { $env:TLS_WATCH_FROM = "$WatchFrom" }
    if ($WatchTo -ge 0) { $env:TLS_WATCH_TO = "$WatchTo" }
}
if ($Dump -and $DumpFrames) {
    $ranges = $Dump.Split(';') | Where-Object { $_.Trim() }
    $frs = $DumpFrames.Split(':') | Where-Object { $_.Trim() }
    if ($ranges.Count -gt 4) { throw 'probe: at most 4 dump ranges (TLS_MEM_DUMP_BIN limit)' }
    if ($frs.Count -gt 8) { throw 'probe: at most 8 dump frames (TLS_MEM_DUMP_BIN limit)' }
    $maxFr = ($frs | ForEach-Object { [int]$_ } | Measure-Object -Maximum).Maximum
    if ($maxFr -ge $Frames) {
        Write-Warning "probe: dump frame $maxFr is >= Frames $Frames; the runner executes frames 0..$($Frames-1) - pass -Frames $($maxFr + 1)"
    }
    $env:TLS_MEM_DUMP_BIN = (($ranges | ForEach-Object { "$($_.Trim()),$DumpFrames" }) -join ';')
}
if ($DumpAtPc) { $env:TLS_DUMP_AT_PC = $DumpAtPc }
if ($Nav) {
    $env:TLS_NAV = $Nav
    if ($NavWaypoints) { $env:TLS_NAV_WAYPOINTS = $NavWaypoints }
    if ($NavProgress) { $env:TLS_NAV_PROGRESS = '1' }
    $env:TLS_NAV_LOG_EVERY = '20'
}
foreach ($kv in $ExtraEnv) {
    $i = $kv.IndexOf('=')
    if ($i -lt 1) { throw "probe: -ExtraEnv entry '$kv' is not NAME=value" }
    Set-Item -Path ("Env:" + $kv.Substring(0, $i)) -Value $kv.Substring($i + 1)
}
if ($SaveSnapshot) {
    if ($SaveSnapshot -match '^\d+$') {
        if ([int]$SaveSnapshot -ge $Frames) {
            Write-Warning "probe: save frame $SaveSnapshot is >= Frames $Frames; the runner executes frames 0..$($Frames-1) - pass -Frames $([int]$SaveSnapshot + 1)"
        }
        $SaveSnapshot = $SaveSnapshot + ':' + (Join-Path 'logs_ap\keep' ("snap_${Name}_f$($SaveSnapshot).bin"))
    }
    $env:TLS_SNAPSHOT_SAVE = $SaveSnapshot
}
if ($LoadSnapshot) { $env:TLS_SNAPSHOT_LOAD = $LoadSnapshot }

(Get-Process -Id $PID).ProcessorAffinity = [IntPtr]0xFFF
$log = "logs_ap\$Name.log"
$err = "logs_ap\$Name.err"
$exe = 'build\recomp\tls_runner.exe'
$valid = $false
if ($LoadSnapshot) {
    $clk = (nvidia-smi --query-gpu=clocks.gr --format=csv,noheader,nounits 2>$null | Select-Object -First 1).Trim()
    Remove-Item $log, $err -ErrorAction SilentlyContinue
    $p = Start-Process -FilePath $exe -ArgumentList '--window', '--minimized', '--frames', "$Frames" -PassThru -NoNewWindow -RedirectStandardOutput $log -RedirectStandardError $err
    Wait-Process -Id $p.Id -ErrorAction SilentlyContinue
    $valid = $true
    Write-Output "probe ${Name}: resume from $LoadSnapshot to f$Frames (clk $clk)"
}
else {
    for ($try = 1; $try -le $Attempts -and -not $valid; $try++) {
        $clk = (nvidia-smi --query-gpu=clocks.gr --format=csv,noheader,nounits 2>$null | Select-Object -First 1).Trim()
        Remove-Item $log, $err -ErrorAction SilentlyContinue
        $p = Start-Process -FilePath $exe -ArgumentList '--window', '--minimized', '--frames', "$Frames" -PassThru -NoNewWindow -RedirectStandardOutput $log -RedirectStandardError $err
        if ($SkipHandoverCheck) { Wait-Process -Id $p.Id -ErrorAction SilentlyContinue; $valid = $true; Write-Output "probe ${Name}: full run to f$Frames (no handover check, clk $clk)"; break }
        Start-Sleep -Seconds $WaitHandover
        $ho = Select-String -Path $log -Pattern 'Seq: Game' -ErrorAction SilentlyContinue | Select-Object -First 1
        if ($ho -and $ho.Line -match 'TLS Frame\s+1680') {
            Write-Output "probe ${Name}: attempt $try VALID (clk $clk)"
            $valid = $true
        }
        else {
            Write-Output "probe ${Name}: attempt $try VOID (clk $clk)"
            if (-not $p.HasExited) { Stop-Process -Id $p.Id -Force -ErrorAction SilentlyContinue }
            Start-Sleep -Seconds 3
        }
    }
    if (-not $valid) { Write-Output "probe ${Name}: no valid run"; exit 2 }
    Wait-Process -Id $p.Id -ErrorAction SilentlyContinue
}

# Keep the dumps (if any) and always restore the canonical SaveData.
$keep = "logs_ap\keep\$Name"
$dumps = @(Get-ChildItem build\recomp\memdump_*.bin, build\recomp\atpc_*.bin -ErrorAction SilentlyContinue)
if ($dumps.Count) {
    New-Item -ItemType Directory -Force -Path $keep | Out-Null
    $dumps | Copy-Item -Destination $keep -Force
}
if (Test-Path 'logs_ap\keep\port_save_112B189E\savedata.dat') {
    New-Item -ItemType Directory -Force -Path 'SaveData\title\00010000\534c5345\data' | Out-Null
    Copy-Item 'logs_ap\keep\port_save_112B189E\savedata.dat' 'SaveData\title\00010000\534c5345\data\savedata.dat' -Force
    Copy-Item 'logs_ap\keep\port_save_112B189E\banner.bin' 'SaveData\title\00010000\534c5345\data\banner.bin' -Force
}
$runnerHash = (Get-FileHash $exe -Algorithm SHA256).Hash.Substring(0, 8)
Write-Output "probe ${Name}: done (runner $runnerHash, exit $($p.ExitCode))"
if (-not $QuietSummary) {
    python tools\probe_summary.py $log --dumps $keep
}
