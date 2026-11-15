# Asset-tree preflight (AP-BT). 30 seconds, no compiler, no gate.
#
# WHY THIS EXISTS: this session lost most of its time finding out that `orig/DATA` was a broken
# reconstruction - the runner loaded, printed frames, and stalled silently in the loader, which
# looks exactly like a slow frame from the outside. The guest's own boot fingerprint says
# otherwise in one 400-frame run, and it is renderer-independent (guest telemetry, not pixels):
#
#   GOOD tree (recorded pre-event, runner 7CD3FF41, DLL 6E7D7182):
#     [TLS Frame 180] Seq: Boot        GX: 0 vtx
#     [TLS Frame 300] Seq: Titl        GX: 516 vtx (13 batches)
#     [StoreWatch] hook calls = 605 564 373 over 400 frames
#     [TLS DVD] read lines = 142
#
#   BROKEN tree (this session's ISO reconstruction):
#     frame 180/300: Seq: (none)       GX: 0 vtx
#     [StoreWatch] hook calls = 370 028 889 (index-first IV) or 188 032 795 (BE128)
#     [TLS DVD] read lines = 22 or 39, the last one inside pack/filesystem.pk
#
# The layer path is used on purpose: the fingerprint is guest state, so the preflight does not
# depend on Aurora's DLL being present. Exit 0 = PASS, 1 = FAIL (bad or missing asset tree).
#
# Usage: pwsh tools/asset_preflight.ps1 [-Log logs_ap\asset_preflight.log] [-Frames 400]
param(
    [string]$Log = 'logs_ap\asset_preflight.log',
    [int]$Frames = 400
)
$ErrorActionPreference = 'Stop'
$root = Split-Path -Parent (Split-Path -Parent $MyInvocation.MyCommand.Path)
Set-Location $root

$exe = Join-Path $root 'build\recomp\tls_runner.exe'
if (-not (Test-Path $exe)) { Write-Host 'FAIL: build\recomp\tls_runner.exe is not built' -ForegroundColor Red; exit 1 }
if (-not (Test-Path (Join-Path $root 'orig\main.dol'))) {
    Write-Host 'FAIL: orig\main.dol is missing (the runner cannot load a DOL)' -ForegroundColor Red; exit 1
}

# Clean environment, exactly like the gate: no instrument may leak in.
Get-ChildItem env: | Where-Object { $_.Name -like 'TLS_*' } | ForEach-Object {
    Remove-Item "env:$($_.Name)" -ErrorAction SilentlyContinue
}
foreach ($f in 'SaveData\title\00010000\534c5345\data\savedata.dat',
               'SaveData\title\00010000\534c5345\data\banner.bin',
               'SaveData\tmp\savedata.dat') {
    Remove-Item (Join-Path $root $f) -Force -ErrorAction SilentlyContinue
}
$env:TLS_INPUT_SCRIPT = '600-612:A,900-912:A,1200-1212:A,1440-1452:UP,1500-1512:A,1600-1612:A,1700-1712:A,1800-1812:A'

# 2026-11-16: THE STORE-NOTE COUNTER IS AN OPT-IN INSTRUMENT NOW (cpu.h). `tls_store_note` was the
# hottest function in the binary (6.45 % of the field's guest CPU, §5w 12) and the counter increment,
# the ring test and the whole out-of-line body only exist for diagnostics - so the shipped path no
# longer calls it at all and the counter reads 0 unless this is set. This check ASSERTS the counter
# (310 362 181 over 400 frames), so it must set the variable that turns it on, or the fingerprint
# would silently become zero and PASS a tree that does no work. A real run without it prints
# `hook calls=counter off` rather than a false zero.
$env:TLS_STORE_NOTE = '1'

$logPath = Join-Path $root $Log
New-Item -ItemType Directory -Force -Path (Split-Path $logPath) | Out-Null
$t0 = Get-Date
& $exe --window --minimized --novsync --fps 60 --frames $Frames *> $logPath
$wall = ((Get-Date) - $t0).TotalSeconds

function SeqAt($frame) {
    # The telemetry prints Seq: Boot for a known sequence and Seq: mgr=0x... pending=.. when
    # none resolves, so the first token is only a name when it is one.
    $m = Select-String -Path $logPath -Pattern ("\[TLS Frame\s+{0}\] Seq: (\S+)" -f $frame) | Select-Object -First 1
    if ($m) {
        $name = $m.Matches[0].Groups[1].Value
        if ($name -match '^(Boot|Stra|Titl|Game|Map)$') { return $name }
    }
    return '(none)'
}
function VtxAt($frame) {
    $m = Select-String -Path $logPath -Pattern ("\[TLS Frame\s+{0}\].*GX: (\d+) vtx" -f $frame) | Select-Object -First 1
    if ($m) { return [int]$m.Matches[0].Groups[1].Value }
    return -1
}
$seq180 = SeqAt 180
$seq300 = SeqAt 300
$vtx300 = VtxAt 300
$hooks  = 0
$hm = Select-String -Path $logPath -Pattern '\[StoreWatch\] hook calls=(\d+)' | Select-Object -Last 1
if ($hm) { $hooks = [int64]$hm.Matches[0].Groups[1].Value }
$reads = (Select-String -Path $logPath -Pattern '\[TLS DVD\] read #\d+').Count
$auc = Select-String -Path $logPath -Pattern 'no aurora device'

Write-Host ''
Write-Host ("asset preflight: {0:N1}s, {1} frames, log {2}" -f $wall, $Frames, $Log)
Write-Host ("  frame 180 Seq      : {0}    (expect Boot)" -f $seq180)
Write-Host ("  frame 300 Seq      : {0}    (expect Titl)" -f $seq300)
Write-Host ("  frame 300 GX vtx   : {0}    (expect > 0, recorded 516)" -f $vtx300)
Write-Host ("  StoreWatch calls   : {0}    (expect >= 250000000, re-recorded 310362181)" -f $hooks)
Write-Host ("  DVD read lines     : {0}    (expect >= 120, recorded 142)" -f $reads)
if ($auc) { Write-Host '  note               : log says "no aurora device" - this run used the fallback layer (fine here)' }

# RE-RECORDED 2026-11-14 (deliberate): the hook now counts ONE note per store instead of two.
# `tls_store_note_calls` was 605 564 373 and is 310 362 181 because the inline accessor's note and
# the emitter's note (which carries the guest cia) were the SAME store noted twice - cpu.h now
# skips the duplicate (TLS_STORE_NOTE_TWICE=1 restores it, and an armed TLS_STORE_WATCH keeps it
# because it needs the cia). So the threshold halves with the counter, and the number the row is
# really fingerprinting - "the guest does the full boot workload" - is unchanged.
$ok = ($seq180 -eq 'Boot') -and ($seq300 -eq 'Titl') -and ($vtx300 -gt 0) -and ($hooks -ge 250000000) -and ($reads -ge 120)
Write-Host ''
if ($ok) {
    Write-Host 'PASS - the asset tree boots: Boot at 180, Titl at 300, geometry at 300, and the guest does the full boot workload.' -ForegroundColor Green
    Write-Host '       A gate run is now meaningful.' -ForegroundColor Green
    exit 0
}
Write-Host 'FAIL - this asset tree does not boot.' -ForegroundColor Red
Write-Host '       A gate attempt on it would measure a stall, not a picture, so do NOT run tools\invariant.ps1.' -ForegroundColor Red
if ($seq180 -ne 'Boot' -and $seq300 -ne 'Titl') {
    Write-Host '       No sequence at all: the guest never left the loader (this is the damaged-ISO signature).'
}
if ($reads -lt 120) {
    Write-Host ("       Only {0} DVD reads: the loader stops early. Compare the last read against the recorded 142." -f $reads)
}
Write-Host '       Recorded good fingerprint and what it means: DEEPSEEK_HARNESS_HANDOVER.md section 5c.46 AP-BT 5c/5g.'
exit 1

