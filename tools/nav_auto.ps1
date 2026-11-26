<#
    tools/nav_auto.ps1 - ONE run of the closed-loop autopilot: the walk to the field's story gate.

    HOST RULE FOR A WALK (2026-11-22, corrected twice - 5z 27bp then 27ca): **the CPU need not be idle
    and neither does the clock.** The run is pinned (`shot_arm.ps1` pins itself), so other CPU work is
    fine. The one measured freeze class is a PEGGED card: at 96-100 % GPU / 1 635-1 680 MHz three runs
    froze with the pad written at handover 1 680 (the card's input-ignored state). Everything else has
    walked - 56 % / 2 265 MHz, 63 % / 2 040 MHz, 91 % / 1 725 MHz, and 35 % / 420 MHz on an idling card
    - so the pre-flight below refuses only at >= 95 % utilisation, BEFORE a 25-40 minute run, and lets
    `nav_freeze.ps1` (frozen / left the field) decide what the run actually was.

    WHY THIS EXISTS (2026-11-19, seventeenth session, dossier 5z 27bc): phase 6's honest test is
    "walk to (574.7, 60.0, -619.1) and hit the barrier once".  Six sessions of open-loop legs could
    not get there - each leg was one ~10-minute run whose only feedback was 8-16 memory samples read
    afterwards - so the walk is now driven by `TLS_NAV`, a controller inside the runner that reads
    the player's own position (quest 2624's target) every frame and writes only the pad.

    WHAT THIS WRAPPER FIXES, so the run is comparable to the ones before it:
      * the SAME 20-entry prefix `nav_loop.py` replays, identical up to guest 14 500, with the
        autopilot taking over at 14 000 (its own start frame overrides the prefix's last window);
      * the barrier's own node (`0x81726A80`, the 0x400 window the poke runs used) and the world's
        variable/flag arrays (`0x811671C0`) dumped at four frames, so the walk's effect is read the
        same way the poke's was;
      * the three map-transition PCs armed, so a transition ends the question rather than the run;
      * shot_arm.ps1's --minimized, save deletion, script-load check and core pin, unchanged.

    The autopilot is an INPUT instrument, not a memory write: with TLS_NAV unset it costs one
    getenv, and the binary's gate PASS is recorded at the same LAND-A references (logs_ap/gate_nav_auto.log).

    Usage:
        pwsh tools/nav_auto.ps1                       # the walk, 30 000 frames, target the gate
        pwsh tools/nav_auto.ps1 -Tag auto2 -Tol 25    # a looser arrival for a first look
        # a waypoint route (5z 27bj) - the progress arm is the default with it:
        pwsh tools/nav_auto.ps1 -Tag drive8 -Frames 42000 -MenuOnly -Tol 14 `
            -Waypoints '3.6,21.1;109.4,-357.8;252,-638.7;574.7,-619.1'
#>
param(
    [string]$Target = '574.7,-619.1',
    [int]$From = 14000,
    [float]$Tol = 12,
    [int]$Frames = 30000,
    [string]$Tag = 'auto1',
    [string]$Shots = '14500,20000,25000,29500',
    # THE PACING LEVER (5z 27cn 25): the runner sleeps after each guest frame to hit this cap, so a lower value
    # gives the host's own worker threads more wall time per guest frame while the guest work is unchanged.
    # Measured: --fps 14 against --fps 60 perturbs 171 of 2 100 per-frame state hashes (a 150-frame block at
    # f1 131-1 283 and an alternating tail from f2 021) and heals by f2 099. 0 = the runner's default (60).
    [int]$Fps = 0,
    [string]$DumpFrames = '20000:24000:28000:29900',
    # WAYPOINTS (2026-11-19, nineteenth session, dossier 5z 27bj). A route instead of one bearing:
    # "x,z;x,z;x,z[,r[,bearing]]" - semicolon-separated, an optional third field is that leg's arrival
    # radius, and an optional FOURTH field is that leg's APPROACH BEARING in degrees (2026-11-25, 5z
    # 27cn): with `TLS_NAV_HDG=1` a leg that carries one turns IN PLACE to that bearing and then walks
    # straight, which is the one sentence the recorded leg cannot say (§27cm 6h). With the variable
    # unset the fourth field is inert, so one rail string is both arms of that A/B.
    # The autopilot's target becomes the current waypoint, the progress/escape law is unchanged
    # between them, and ONLY the last waypoint stops the character and fires the arrival attack.
    # Seed it with the measured reachable set (27av: the ring of points 100-400 units out) and then
    # push toward the barrier: `-Waypoints '3.6,21.1;109.4,-357.8;252,-638.7'`.
    [string]$Waypoints = '',
    # Frames a single leg may take before its target is abandoned with a logged TIMED OUT line
    # (0 = never). A waypoint the terrain will not allow otherwise costs the whole run.
    # MEASURED CAUTION (2026-11-20, 5z 27bp 7): at the walk rate (~0.4 u/frame) a 100-500 unit leg
    # needs 250-1 250 frames BEFORE any turn, so a 1 500-frame timeout abandons legs in transit
    # (`p8_drive19` gave up at 473.8 and 518.5 units from the point). Keep the default 9 000, or scale
    # the timeout with the leg length; `-MenuOnly`-style short probes are the exception.
    [int]$WpTimeout = 9000,
    # SKIP THE GPU PRE-FLIGHT (2026-11-22, corrected by 5z 27ca). The measured failure class is a
    # PEGGED card (96-100 %: three frozen runs), not a low clock (35 % / 420 MHz walked) and not the
    # middle band (56 % / 2 265 MHz, 91 % / 1 725 MHz walked). The pre-flight now refuses only at
    # >= -GpuMaxPct (default 95), so this switch is for a run you will NOT quote.
    [switch]$IgnoreGpu,
    # THE JAM SWEEP (5z 27bk), tunable without a rebuild. `-NoSweep` is the CONTROL arm for a route
    # run (the same rail without the spiral); the other two shape it and are passed through only when
    # set. A jam is declared after -JamFrames frames with under 0.5 units of displacement.
    [switch]$NoSweep,
    [int]$JamFrames = 0,
    [int]$SweepTurn = 0,
    [int]$SweepStraight = 0,
    # Frames of BACKING AWAY per sweep cycle (0 = the v1 forward-only spiral). The hard jam at
    # (136.2,-564.5) gave up twice with the forward-only spiral, which cannot leave a cul-de-sac.
    [int]$SweepBack = 0,
    # PROGRESS ARM (5z 27bg): choose the lateral side by whether the last 60 frames reduced the
    # distance instead of by the sign of the bearing error. Measured the better law (705 units net
    # against 342), so it is the default for a waypoint drive; -HeadingLaw restores 27be's law.
    [switch]$HeadingLaw,
    # THE CORRIDOR LAW (2026-11-20, twentieth session, dossier 5z 27bo). ON by default now: an
    # open-loop turn of ceil(|err| / rate) frames against the character's OWN facing (read from
    # quest 2624's 3x4 affine at 0x816BC4C0+0xB8), then a straight leg held by the deadband.
    # -CorridorOff is the A/B arm on the same binary and restores 27be/27bg. -Rate is the prior
    # turn rate (deg/frame; the law re-calibrates from every completed turn) and -Deadband the
    # facing error that triggers a correction.
    [switch]$CorridorOff,
    [double]$Rate = 0,
    [double]$Deadband = 0,
    # THE CYCLE BREAKER'S ARM (2026-11-21, the A/B the entry point asks for). `TLS_NAV_CYCLE` is
    # runner-side only (0 = off, 1 = skirt only - the runner's DEFAULT, 2 = skirt + waypoint advance),
    # so this wrapper could only reach arm 1 and arm 2 by `-ArmEnv`, which also means an INHERITED
    # TLS_NAV_CYCLE would silently define the arm - hence the scrub beside the corridor knobs.
    # -1 = leave the runner's default; 0 / 1 / 2 = that arm, echoed in the log's own line.
    [int]$Cycle = -1,
    # THE BAD-POINT MEMORY (2026-11-21, 5z 27bt). `TLS_NAV_AVOID=1` makes the corridor law steer
    # AROUND a place that has already trapped him (a cycle record, repelled inside 40 units) instead
    # of pointing the bearing at it again. OFF by default: -1 = the runner's default, 1 = armed, and
    # 0 = the A/B arm spelled out. `-AvoidR` / `-AvoidK` tune the field without a rebuild.
    [int]$Avoid = -1,
    [double]$AvoidR = 0,
    [double]$AvoidK = 0,
    # Renderer knobs, passed straight to shot_arm.ps1. Added 2026-11-19 after the SHIPPED shared
    # present started panicking at boot frame 8 on this host ("unhandled tcg src 21"): the same fault
    # reproduces on the pre-change, gate-verified binary 6A12C819, and TLS_AURORA_SHARED=0 clears it -
    # so it is the host's D3D interop, not the guest and not the autopilot. The guest state a walk is
    # read from is renderer-independent; the PICTURE is not, so a run made with -ArmEnv is not a
    # gate-comparable picture and must never be quoted as one.
    [string]$ArmEnv = '',
    # Run on the hand-rolled layer with aurora really disarmed (see shot_arm.ps1's -FallbackRenderer
    # note: TLS_AURORA=0 does NOT disarm it). Guest state is renderer-independent, so a walk read
    # this way is ordinary navigation evidence; its PICTURE is not gate-comparable.
    [switch]$Fallback,
    # OBSERVE MODE (5z 27bc): log the trajectory and write NO stick, leaving the pad to -Leg. This is
    # the input-liveness probe: alternate `LUP` windows and require displacement only inside them.
    [switch]$Observe,
    # Extra script entries appended after the prefix. Used with -Observe for probe windows.
    [string]$Leg = '',
    # Use ONLY the 8 entry-menu presses as the base script, not the 20-entry walk prefix. A liveness
    # probe is a question about the whole field, so it must not inherit the prefix's own stick
    # windows (they would OR into the probe's and there would be no OFF window to compare against).
    [switch]$MenuOnly,
    # THE HEADING LEG'S PLACE TRIGGER (2026-11-25, 5z 27cn 15). `-HdgAt 'x,z,r,bearing'` fires the
    # bearing gesture when the character enters a disc, WITHOUT retargeting the leg - the only way to
    # use a pass that happens inside a leg aimed somewhere else. It is set in THIS process's
    # environment rather than through -ArmEnv because shot_arm splits -ArmEnv on '[,;]' and a
    # coordinate list is made of commas; the variable is scrubbed above, so an inherited value can
    # never define the arm.
    [string]$HdgAt = '',
    # `-HdgDashLat -1` / `1` holds a lateral through the heading leg's DASH (5z 27cn 15): the straight
    # dash moves 0.7 units where the law's own lateral moves 47 in 201 frames at the same wall.
    [double]$HdgDashLat = 0,
    # `-HdgPulse 24 -HdgPwait 30` pulses that lateral instead of holding it (5z 27cn 16): a held side is
    # a CURVE (hd 142.2 -> -126.9), so the dash bursts the lateral, settles straight to measure `hd`,
    # and chooses the next side from the error. 0 = off (the straight / held dash).
    [int]$HdgPulse = 0,
    [int]$HdgPwait = 0,
    # `-HdgNoWait` is -HdgPwait 0, and it is a SWITCH because 0 is a value the `-gt 0` guard above cannot
    # express (2026-11-25, 30th session). It is the LATERAL-FIRST dash: the burst's straight settle is
    # removed, so the lateral is engaged on every frame of the dash and the side is re-decided on each
    # `hd` window. That is the shape 27cn 16 left open - the pulse failed because it STOPPED MOVING
    # (no displacement -> stale `hd` -> `dir = 0` -> the rest of the dash walks a wall), not because
    # its timing was wrong. Measured as `at6`.
    [switch]$HdgNoWait,
    # `-HdgNoturn` sets TLS_NAV_HDG_NOTURN=1: when the trigger's error is already inside the tolerance the
    # gesture skips the turn and goes straight to the dash (27cn 17, `at5`). Declared here rather than
    # smuggled through -ArmEnv so the run's own banner says which shape it carried.
    [switch]$HdgNoturn
)

$ErrorActionPreference = 'Stop'
$root = Split-Path -Parent (Split-Path -Parent $MyInvocation.MyCommand.Path)
Set-Location $root

# The 20-entry prefix nav_loop.py replays; identical up to guest 14 500.
$prefix = '600-612:A,900-912:A,1200-1212:A,1440-1452:UP,1500-1512:A,1600-1612:A,1700-1712:A,' +
          '1800-1812:A,3900-5100:LUP,5200-5450:A,6300-6550:A,6600-7100:LRIGHT,7100-8800:LUP,' +
          '8900-9100:A,10000-10200:A,10200-10700:LRIGHT,10700-12600:LUP,12700-12900:A,' +
          '13800-14000:A,14000-14500:LRIGHT'
# Just the entry-menu presses (the gate's own 8): the base for an input-liveness probe.
$menu8 = '600-612:A,900-912:A,1200-1212:A,1440-1452:UP,1500-1512:A,1600-1612:A,1700-1712:A,1800-1812:A'

$env:TLS_NAV = "$Target,$From,$Tol"
if ($Observe) { $env:TLS_NAV += ',1' }
# WAYPOINTS (5z 27bj): the route replaces the single bearing; the target handed to TLS_NAV is still
# parsed (and is what the final leg would be if the list ran out), but the list is what is driven.
Remove-Item Env:\TLS_NAV_WAYPOINTS -ErrorAction SilentlyContinue
Remove-Item Env:\TLS_NAV_PROGRESS -ErrorAction SilentlyContinue
if ($Waypoints) { $env:TLS_NAV_WAYPOINTS = $Waypoints; $env:TLS_NAV_WP_TIMEOUT = "$WpTimeout" }
if (-not $HeadingLaw) { $env:TLS_NAV_PROGRESS = '1' }
# The sweep's knobs (5z 27bk): unset = the runner's defaults (ON, 180 / 45 / 75).
Remove-Item Env:\TLS_NAV_SWEEP, Env:\TLS_NAV_JAM_FRAMES, Env:\TLS_NAV_SWEEP_TURN, Env:\TLS_NAV_SWEEP_STRAIGHT, Env:\TLS_NAV_SWEEP_BACK -ErrorAction SilentlyContinue
if ($NoSweep) { $env:TLS_NAV_SWEEP = '0' }
if ($JamFrames -gt 0) { $env:TLS_NAV_JAM_FRAMES = "$JamFrames" }
if ($SweepTurn -gt 0) { $env:TLS_NAV_SWEEP_TURN = "$SweepTurn" }
if ($SweepStraight -gt 0) { $env:TLS_NAV_SWEEP_STRAIGHT = "$SweepStraight" }
if ($SweepBack -gt 0) { $env:TLS_NAV_SWEEP_BACK = "$SweepBack" }
# The corridor law (5z 27bp): unset = ON (the runner's default), -CorridorOff restores the old law.
Remove-Item Env:\TLS_NAV_CORRIDOR, Env:\TLS_NAV_RATE, Env:\TLS_NAV_DEADBAND, Env:\TLS_NAV_CYCLE -ErrorAction SilentlyContinue
if ($CorridorOff) { $env:TLS_NAV_CORRIDOR = '0' }
if ($Rate -gt 0) { $env:TLS_NAV_RATE = "$Rate" }
if ($Deadband -gt 0) { $env:TLS_NAV_DEADBAND = "$Deadband" }
# The cycle breaker's arm (5z 27br): the runner's default is 1 (skirt only), so an A/B that wants
# the ADVANCE must ask for it here and the log must say which arm it was.
if ($Cycle -ge 0) { $env:TLS_NAV_CYCLE = "$Cycle" }
# The bad-point memory (5z 27bt): scrubbed and set like every other arm, so an inherited value can
# never silently define the run.
Remove-Item Env:\TLS_NAV_AVOID, Env:\TLS_NAV_AVOID_R, Env:\TLS_NAV_AVOID_K -ErrorAction SilentlyContinue
# The progress arm's flip rule (5z 27cl): scrubbed here and set only by -ArmEnv, because it is the
# ONE variable the 27cl A/B varies and an inherited 'TLS_NAV_FLIP=1' would silently turn the control
# arm into the treatment.
Remove-Item Env:\TLS_NAV_FLIP, Env:\TLS_NAV_FLIP_ERR -ErrorAction SilentlyContinue
# The heading leg's arm (5z 27cn): the SAME discipline. It is the one variable its A/B varies, so an
# inherited TLS_NAV_HDG would silently turn the control arm into the treatment.
Remove-Item Env:\TLS_NAV_HDG, Env:\TLS_NAV_HDG_RATE, Env:\TLS_NAV_HDG_DASH, Env:\TLS_NAV_HDG_TOL, Env:\TLS_NAV_HDG_TURN, Env:\TLS_NAV_HDG_FWD, Env:\TLS_NAV_HDG_BACK, Env:\TLS_NAV_HDG_AT, Env:\TLS_NAV_HDG_DASHLAT, Env:\TLS_NAV_HDG_PULSE, Env:\TLS_NAV_HDG_PWAIT, Env:\TLS_NAV_HDG_NOTURN -ErrorAction SilentlyContinue
# The place trigger, the dash's lateral and the pulse are set AFTER the scrub for the same reason as
# the arm itself: the run must carry them because this call asked for them, never because a shell had them.
if ($HdgAt) { $env:TLS_NAV_HDG_AT = $HdgAt }
if ($HdgDashLat -ne 0) { $env:TLS_NAV_HDG_DASHLAT = "$HdgDashLat" }
if ($HdgPulse -gt 0) { $env:TLS_NAV_HDG_PULSE = "$HdgPulse" }
if ($HdgPwait -gt 0) { $env:TLS_NAV_HDG_PWAIT = "$HdgPwait" }
if ($HdgNoWait) { $env:TLS_NAV_HDG_PWAIT = '0' }
if ($HdgNoturn) { $env:TLS_NAV_HDG_NOTURN = '1' }
# The per-frame [TB] determinism trace (5z 27cf) is an INSTRUMENT, not an arm: it only prints, and one
# line per guest frame would bury the 60-frame [Nav] trace this tool exists to read. Scrubbed here so a
# run only carries it when it was asked for; re-export it after this line to arm it.
Remove-Item Env:\TLS_TB_TRACE -ErrorAction SilentlyContinue
# The per-frame memory-chunk digests (5z 27ch) are an instrument too, and a heavy one (~24 KB/frame).
# Re-export it after this line to arm it, e.g. $env:TLS_MEM_TRACE='1950:1960'.
Remove-Item Env:\TLS_MEM_TRACE -ErrorAction SilentlyContinue
if ($Avoid -ge 0) { $env:TLS_NAV_AVOID = "$Avoid" }
if ($AvoidR -gt 0) { $env:TLS_NAV_AVOID_R = "$AvoidR" }
if ($AvoidK -gt 0) { $env:TLS_NAV_AVOID_K = "$AvoidK" }
# The barrier's node window is the poke runs' own (5z 27ba); the world object is the 0x5778-byte
# object scen_world.py reads, at the address THIS boot allocates (0x811671C0 in every recent run).
$env:TLS_MEM_DUMP_BIN = "0x81726A80,0x400,$DumpFrames;0x811671C0,0x5800,$DumpFrames;0x815C16C0,0x600,$DumpFrames"
$env:TLS_DUMP_AT_PC = '80370B78,8036F268,80370F8C:r3:100:1:5000'

# The liveness probe may replace the prefix's own stick windows: on a probe run the caller passes
# -From 2900 -Leg '<alternating windows>' and the prefix is only used when no -Leg is given.
$spec = $prefix
if ($MenuOnly) { $spec = $menu8 }
if ($Leg) { $spec = "$spec,$Leg" }

Write-Host "nav_auto: target=$Target from=$From tol=$Tol frames=$Frames observe=$Observe"
Write-Host "nav_auto: TLS_NAV=$env:TLS_NAV"
if ($Waypoints) {
    Write-Host "nav_auto: TLS_NAV_WAYPOINTS=$env:TLS_NAV_WAYPOINTS timeout=$env:TLS_NAV_WP_TIMEOUT"
    # THE ROUTE IS VALIDATED HERE, not inside the runner: the runner's parser stops at the first
    # unparsable entry (and says so), but a typo that still parses - e.g. a missing semicolon making
    # one waypoint out of two numbers - would silently drive a different route for 20 minutes.
    $bad = @()
    foreach ($e in ($Waypoints -split ';')) {
        if ($e.Trim() -eq '') { continue }
        if ($e -notmatch '^\s*-?\d+(\.\d+)?\s*,\s*-?\d+(\.\d+)?\s*(,\s*-?\d+(\.\d+)?\s*)?(,\s*-?\d+(\.\d+)?\s*)?$') { $bad += $e }
    }
    if ($bad.Count -gt 0) {
        Write-Host ("FAIL: -Waypoints entries are not 'x,z', 'x,z,r' or 'x,z,r,bearing': {0}" -f ($bad -join ' | ')) -ForegroundColor Red
        exit 2
    }
}
Write-Host ("nav_auto: steering = {0}" -f $(if ($CorridorOff) { 'LEG LAW (27be/27bg) - corridor OFF' } else { 'CORRIDOR LAW (27bp): turn, measure, straight - on hd' }))
Write-Host ("nav_auto: cycle breaker = {0}" -f $(if ($Cycle -lt 0) { 'runner default (1: skirt only)' } else { "$Cycle" }))
Write-Host ("nav_auto: avoid memory = {0}" -f $(if ($Avoid -lt 0) { 'runner default (OFF)' } else { "$Avoid" }))
# The flip rule is read by the RUNNER, and -ArmEnv sets it in the CHILD process, so this banner must
# look at both: printing only $env:TLS_NAV_FLIP said "LEGACY" on the very arm that armed it.
$flipNote = if ($ArmEnv -match 'TLS_NAV_FLIP=(\d)') { "ARMED by -ArmEnv: TLS_NAV_FLIP=$($Matches[1])" }
            elseif ($env:TLS_NAV_FLIP) { "ARMED in the environment: TLS_NAV_FLIP=$($env:TLS_NAV_FLIP)" }
            else { 'LEGACY (the recorded law)' }
Write-Host ("nav_auto: progress flip = {0}" -f $flipNote)
# The wall hold, the post-escape retarget and the wall flip (5z 27cn 28/29/30) are BEHAVIOURAL arms: they change the
# stick near one coordinate and after one event - so an inherited value must never define the walk.
# They are scrubbed here and armed ONLY through -ArmEnv, which sets them in the child.
Remove-Item Env:\TLS_NAV_WALL_HOLD, Env:\TLS_NAV_POSTFREE, Env:\TLS_NAV_POSTFREE_TO, Env:\TLS_NAV_WALL_FLIP, Env:\TLS_NAV_WALL_FLIP_HOLD, Env:\TLS_NAV_WALL_FLIP_RELEASE, Env:\TLS_NAV_WALL_FLIP_RELEASE_STRAIGHT, Env:\TLS_NAV_HDG_AT_RELEASE -ErrorAction SilentlyContinue
Write-Host ("nav_auto: post-escape retarget = {0}" -f $(if ($ArmEnv -match 'TLS_NAV_POSTFREE_ADV=(\d+)') { "ADVANCE armed by -ArmEnv: the RAIL moves onto the passage leg at a WALL escape (TLS_NAV_POSTFREE_ADV=$($Matches[1]))" } elseif ($ArmEnv -match 'TLS_NAV_POSTFREE=(\d+)') { "WINDOW armed by -ArmEnv: TLS_NAV_POSTFREE=$($Matches[1]) frame(s) toward the passage point after a WALL escape" } else { 'OFF (the recorded law: the leg is the only target)' }))
Write-Host ("nav_auto: wall flip = {0}" -f $(if ($ArmEnv -match 'TLS_NAV_WALL_FLIP=(\d+)') { "ARMED by -ArmEnv: TLS_NAV_WALL_FLIP=$($Matches[1]) - the latched side is negated at a WALL escape" + $(if ($Matches[1] -eq '3') { ' and then HELD for TLS_NAV_WALL_FLIP_HOLD frame(s)' + $(if ($ArmEnv -match 'TLS_NAV_WALL_FLIP_RELEASE=(\d+)') { ", RELEASED at the first |err| re-open past $($Matches[1]) deg" } else { '' }) } else { '' }) } else { 'OFF (the recorded law: the side survives the throw)' }))
if ($ArmEnv -match 'TLS_NAV_WALL_HOLD=(\d+)') { Write-Host ("nav_auto: wall hold = ARMED by -ArmEnv: TLS_NAV_WALL_HOLD=$($Matches[1])") }
if ($ArmEnv -match 'TLS_NAV_HDG_AT_RELEASE=(\d+)') { Write-Host ("nav_auto: heading leg AT RELEASE = ARMED by -ArmEnv: bearing $($Matches[1]) deg at the hold's release (TLS_NAV_HDG_AT_RELEASE)") }
# Same trap as the flip banner: the arm is set in the CHILD by -ArmEnv, so look at both.
$hdgNote = if ($ArmEnv -match 'TLS_NAV_HDG=(\d)') { "ARMED by -ArmEnv: TLS_NAV_HDG=$($Matches[1]) (the 4th field is a bearing)" }
           elseif ($env:TLS_NAV_HDG -and $env:TLS_NAV_HDG -ne '0') { "ARMED in the environment: TLS_NAV_HDG=$($env:TLS_NAV_HDG)" }
           else { 'OFF (a 4th waypoint field is parsed and printed, the recorded leg is driven)' }
Write-Host ("nav_auto: heading legs = {0}" -f $hdgNote)
if ($HdgAt) { Write-Host ("nav_auto: heading trigger = PLACE disc {0} (fires once, does NOT retarget)" -f $HdgAt) }
if ($HdgDashLat -ne 0) { Write-Host ("nav_auto: heading dash = lateral {0} held while walking" -f $HdgDashLat) }
if ($HdgPulse -gt 0) { Write-Host ("nav_auto: heading dash = PULSED lateral {0} frame(s) / straight {1} frame(s), closed on hd" -f $HdgPulse, $HdgPwait) }
if ($HdgPulse -gt 0 -and $HdgNoWait) { Write-Host ("nav_auto: heading dash = LATERAL-FIRST ({0} frame(s) per burst, NO straight settle - the lateral is engaged every frame)" -f $HdgPulse) }
if ($HdgNoturn) { Write-Host 'nav_auto: heading gesture = NOTURN (an error already inside the tolerance skips the turn)' }
# A LEG ENTRY WITHOUT A BUTTON SPEC IS SILENTLY DROPPED by the runner's parser (`if (!colon)
# continue;`), which is how a probe run made with windows generated as "3000-3300" instead of
# "3000-3300:LUP" ran with NO input while its log looked like a probe (2026-11-19, 5z 27bc; the
# shot_arm guard caught it, the analysis did not). Fail here instead.
if ($Leg) {
    $bad = @()
    foreach ($e in ($Leg -split ',')) {
        if ($e.Trim() -eq '') { continue }
        if ($e -notmatch '^\d+-\d+:.+$') { $bad += $e }
    }
    if ($bad.Count -gt 0) {
        Write-Host ("FAIL: -Leg entries without a '<from>-<to>:<buttons>' spec would be DROPPED: {0}" -f ($bad -join ', ')) -ForegroundColor Red
        exit 2
    }
}
# PRE-FLIGHT: THE GPU IS A PRECONDITION FOR A WALK (2026-11-22, twice corrected - this is 5z 27ca).
# A walk needs a card-free boot: at 96-100 % GPU / 1 635-1 680 MHz three runs froze with the pad written
# (`nav_leg9b`/`leg9c`/`leg9d`). But NEITHER a low clock NOR the middle band is that class, and the last
# version of this check refused both: the same source walked at 56 % / 2 265 MHz, `nav_r4` walked at
# 91 % / 1 725 MHz, and `nav_leg52` walked at 35 % / 420 MHz (an idle card, 12 W) - which is what this
# machine reports whenever nothing is rendering, so a "< 1 000 MHz" refusal blocked the common quiet
# host for no measured reason. The refusal is now PEGGED UTILISATION ONLY (>= -GpuMaxPct, default 95)
# and everything else is a note. CPU load does NOT matter (the run is pinned). The check happens BEFORE
# a 25-40 minute run, not in `nav_freeze` afterwards, and `-IgnoreGpu` is only for a run you will not quote.
$gpuLine = ''
try { $gpuLine = (& nvidia-smi --query-gpu=utilization.gpu,clocks.current.graphics,power.draw --format=csv,noheader 2>$null | Select-Object -First 1) } catch { }
$gpct = -1; $gmhz = 0
if ($gpuLine) {
    if ($gpuLine -match '^\s*(\d+)') { $gpct = [int]$Matches[1] }
    if ($gpuLine -match ',\s*(\d+)\s*MHz') { $gmhz = [int]$Matches[1] }
    Write-Host ("nav_auto: gpu: {0}" -f $gpuLine.Trim()) -ForegroundColor DarkGray
} else {
    Write-Host 'nav_auto: gpu: nvidia-smi did not answer - a walk cannot be trusted without it' -ForegroundColor Yellow
}
# THE THRESHOLDS ARE THE MEASUREMENTS, NOT A GUESS (5z 27bp, corrected 27bv and 27ca). The three frozen
# runs were **96-100 %**; the runs that walked were 35 % / 420 MHz, 56 % / 2 265 MHz, 63 % / 2 040 MHz
# and 91 % / 1 725 MHz. So the refusal is the pegged card (>= 95 %), the low clock is only a NOTE (the
# idling card is at 210-420 MHz and that is fine), and the middle band is a note as well.
$gpuMaxPct = 95; if ($env:TLS_NAV_GPU_MAXPCT) { $gpuMaxPct = [int]$env:TLS_NAV_GPU_MAXPCT }
$gpuBad = ($gpct -ge $gpuMaxPct)
if ($gmhz -gt 0 -and $gmhz -lt 1000 -and -not $gpuBad) {
    Write-Host ("nav_auto: NOTE the card is at its IDLE clock ({0} MHz) - measured fine (nav_leg52 walked at 420 MHz); the clock alone is not a refusal any more (5z 27ca)" -f $gmhz) -ForegroundColor DarkGray
}
if (($gpct -ge 60) -and -not $gpuBad) {
    Write-Host ("nav_auto: NOTE the GPU is {0} % at {1} MHz - the middle band has walked (56 % / 2 265, 91 % / 1 725), but read nav_freeze's verdict before quoting it" -f $gpct, $gmhz) -ForegroundColor Yellow
}
if ($gpuBad -and -not $IgnoreGpu) {
    Write-Host ("FAIL: the GPU is {0} % at {1} MHz - a PEGGED card is the measured freeze class (5z 27bu: 3 of 3 runs at 96-100 % / 1 635-1 680 MHz froze; 91 % / 1 725 MHz and 56 % / 2 265 MHz walked)." -f $gpct, $gmhz) -ForegroundColor Red
    Write-Host '      Nothing is wrong with the law. Either wait for the GPU to idle, or pass -IgnoreGpu for a run you will not quote.' -ForegroundColor Red
    exit 5
}
$extra = @()
if ($ArmEnv) { $extra = @('-ArmEnv', $ArmEnv) }
if ($Fallback) { $extra += '-FallbackRenderer' }
if ($Fps -gt 0) { $extra += @('-Fps', "$Fps") }
& pwsh -NoProfile -File tools/shot_arm.ps1 -Log "logs_ap/nav_$Tag.log" -Arm "nav_auto $Tag" `
    -Frames $Frames -Shots $Shots -ScriptSpec $spec @extra
# DID THE RUN MOVE AT ALL? (2026-11-22, 5z 27bu). `leg9b` and `leg9c` wrote the stick from guest
# 14 000 and the character stayed on `(-35.9,-40.2)` for 28 000 frames - the input-ignored state of
# 27bc/27z's card, at handover 1 680 - and read in the tables as a catastrophic law result. A frozen
# run is not evidence about the law, so the wrapper now says so and fails.
& pwsh -NoProfile -File tools/nav_freeze.ps1 -Log "logs_ap/nav_$Tag.log"
if ($LASTEXITCODE -ne 0) {
    Write-Host "nav_auto: the run above is INVALID (see the nav_freeze line: a frozen start or a guest that left Game) - it is not a law result" -ForegroundColor Red
    exit $LASTEXITCODE
}

