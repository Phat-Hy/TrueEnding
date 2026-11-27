# logs_ap/_probe_evid.ps1 - READ `this+0x190` AT THE EVENT-END SITE (2026-11-27, 5z 27cn 50).
#
# §27cn 49/50 put an address on the field's transition chain: the event-end issuer 0x8047F994 runs ONCE at
# f3 263, and four instructions above its call site the code compares `this+0x190` with 413 (0x19D):
#
#   0x8053EDE0  lwz   r0, 400(r31)      ; this+0x190  <- the event id
#   0x8053EDE4  cmpwi cr0, r0, 413      ; 0x19D
#
# The object `this` is r31 there, and `TLS_DUMP_AT_PC`'s register form accepts only r3..r9 - so the object
# pointer has to be taken at the FUNCTION'S ENTRY, 0x8053ED50 (`stwu r1,-32(r1)` ... `mr r31,r3`), where it
# is still r3. This dumps 0x400 bytes of it on the first hit at/after f3 000, which is f3 263.
#
#   pwsh logs_ap/_probe_evid.ps1 -Tag evid1
param(
    [string]$Tag = 'evid1',
    [int]$Frames = 3600,
    [int]$At = 3000
)
$ErrorActionPreference = 'Stop'
Set-Location 'G:\Program\Project The Maybe(Not) Last Story'

$cur = 'build\recomp\tls_runner.exe'
$h = (Get-FileHash $cur -Algorithm SHA256).Hash.Substring(0, 8)
if ($h -ne 'AA57FE31') { Write-Host "FAIL: runner is $h, not AA57FE31" -ForegroundColor Red; exit 9 }
Write-Host "runner: $h (AA57FE31, no swap)"

Get-ChildItem build\recomp\atpc_8053ED50_*.bin -ErrorAction SilentlyContinue | Remove-Item -Force
Remove-Item Env:\TLS_NAV_PROGRESS, Env:\TLS_NAV_WAYPOINTS, Env:\TLS_NAV_HDG, Env:\TLS_NAV_WALL_HOLD,
    Env:\TLS_NAV_WALL_FLIP, Env:\TLS_NAV_POSTFREE, Env:\TLS_NAV_CORRIDOR, Env:\TLS_NAV_CYCLE,
    Env:\TLS_NAV_AVOID, Env:\TLS_MEM_DUMP_BIN, Env:\TLS_DUMP_AT_PC_EVERY -ErrorAction SilentlyContinue
$env:TLS_NAV = "574.7,-619.1,$At,25,1"
$env:TLS_DUMP_AT_PC = "8053ED50:r3:400:1:$At"
Write-Host "TLS_DUMP_AT_PC=$env:TLS_DUMP_AT_PC"

$menu8 = '600-612:A,900-912:A,1200-1212:A,1440-1452:UP,1500-1512:A,1600-1612:A,1700-1712:A,1800-1812:A'
$t0 = Get-Date
& pwsh -NoProfile -File tools/shot_arm.ps1 -Arm $Tag -Log "logs_ap/nav_$Tag.log" -Frames $Frames `
    -Shots '3263' -ScriptSpec $menu8 -ArmEnv 'TLS_NAV_LOG_EVERY=1' 2>&1 | Out-Host
$rc = $LASTEXITCODE
Write-Host ("EVID probe {0} done in {1:n1} min (exit {2})" -f $Tag, ((Get-Date) - $t0).TotalMinutes, $rc)

$lines = Select-String -Path "logs_ap/nav_$Tag.log" -Pattern '\[DumpAtPc\] pc='
if (-not $lines) { Write-Host 'NO HIT - the probe never fired; not evidence' -ForegroundColor Red; exit 3 }
$lines | Select-Object -First 2 | ForEach-Object { $_.Line }
& python logs_ap\_evid_scan.py "logs_ap/nav_$Tag.log" 2>&1 | Out-Host
Write-Host 'EVID PROBE DONE'
