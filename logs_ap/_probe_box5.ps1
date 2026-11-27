# logs_ap/_probe_box5.ps1 - BLOW THE ENTRY-10 BOX UP SO IT CONTAINS HIM WHEREVER HE STANDS (2026-11-28).
#
# WHY THIS SHAPE.  box4 proved its write word-for-word (3 words changed, only those, and they persisted),
# but the character's position read (0.0,0.0,0.0) for the whole run, so the box was moved to a point he was
# not standing on and the experiment could not answer its question. The zeros were NOT the poke: `[Nav]`'s
# position comes from a STATIC object at 0x816BC4C0 (+0xC4/+0xD4/+0xE4), nowhere near the entry table, and
# box3 read zeros at f4 840 BEFORE its poke fired at f5 000. The difference is the LAUNCHER: tools/shot_arm.ps1
# arms `TLS_AURORA=1` + `TLS_AURORA_PUBLISH=1` and my direct launcher did not, so the renderer fell back
# silently (invariant 2) and the boot-to-field timing moved.
#
# So this run (a) arms the same renderer as the family, and (b) pokes the entry's HALF-EXTENT triple instead
# of its centre: 0x816432B8/BC/C0, decoded as (2.00,2.00,2.00) by 5z 27cn 53.3 and read as the +/- bound in
# fn_80051CD8 (`fadds centre+half` / `fsubs centre-half`, per axis). 3000.0f (0x453B8000) makes the box
# larger than the field, so it contains the character wherever he is -- no dependence on his position, which
# is the thing box4 got wrong.
#
# The dumps at f4 999 / f5 001 / f5 500 prove the write and its persistence; fn_8039D3E0 (the op-2 handler
# that 6 500 driven frames never reached) is the signal.
#
# POKE RUN: fabricated guest state, CAUSAL EVIDENCE ONLY, never a measurement.
#
#   pwsh logs_ap/_probe_box5.ps1 -Tag box5
param(
    [string]$Tag = 'box5',
    [int]$Frames = 6600
)
$ErrorActionPreference = 'Stop'
Set-Location 'G:\Program\Project The Maybe(Not) Last Story'

$cur = 'build\recomp\tls_runner.exe'
$h = (Get-FileHash $cur -Algorithm SHA256).Hash.Substring(0, 8)
if ($h -ne 'AA57FE31') { Write-Host "FAIL: runner is $h" -ForegroundColor Red; exit 9 }
if (@(Get-Process tls_runner -ErrorAction SilentlyContinue).Count) { Write-Host 'FAIL: runner alive' -ForegroundColor Red; exit 8 }

Get-ChildItem Env: | Where-Object { $_.Name -like 'TLS_*' } | ForEach-Object { Remove-Item "Env:\$($_.Name)" -ErrorAction SilentlyContinue }
Get-ChildItem build\recomp\memdump_f*_81640000_10000.bin -ErrorAction SilentlyContinue | Remove-Item -Force

$menu8 = '600-612:A,900-912:A,1200-1212:A,1440-1452:UP,1500-1512:A,1600-1612:A,1700-1712:A,1800-1812:A'
$env:TLS_INPUT_SCRIPT   = $menu8
$env:TLS_SHOT_GUEST     = '1'
$env:TLS_SHOT_FRAMES    = '5000,5300,5600,6000'
$env:TLS_AURORA         = '1'
$env:TLS_AURORA_PUBLISH = '1'
$env:TLS_POKE           = '816432B8:453B8000:5000-6500;816432BC:453B8000:5000-6500;816432C0:453B8000:5000-6500'
$env:TLS_MEM_DUMP_BIN   = '81640000,10000,4999:5001:5500'
$env:TLS_DUMP_AT_PC     = '8039D3E0:r3:64:8:4500'
$env:TLS_NAV            = '574.7,-619.1,4000,25,1'   # OBSERVE ONLY
$env:TLS_NAV_LOG_EVERY  = '1'

Write-Host "runner: $h  ARM: $Tag  (aurora armed)"
Write-Host "TLS_POKE=$env:TLS_POKE"

(Get-Process -Id $PID).ProcessorAffinity = [IntPtr]0xFFF
$log = "logs_ap/nav_$Tag.log"
$t0 = Get-Date
& build\recomp\tls_runner.exe --window --minimized --frames $Frames *> $log
Write-Host ("BOX5 {0} done in {1:n1} min (exit {2})" -f $Tag, ((Get-Date) - $t0).TotalMinutes, $LASTEXITCODE)
Select-String -Path $log -Pattern '\[Poke\]|\[MemDumpBin\] wrote' | Select-Object -First 8 | ForEach-Object { $_.Line }

Write-Host '--- op-2 handler hits'
$hits = Select-String -Path $log -Pattern '\[DumpAtPc\] pc=0x8039D3E0'
if (-not $hits) { Write-Host 'NO HIT' -ForegroundColor Yellow }
$hits | Select-Object -First 4 | ForEach-Object { $_.Line }

Write-Host '--- diff (poked address 0x816432B8)'
& python logs_ap\_poke_diff.py 816432B8 2>&1 | Out-Host

Write-Host '--- character position'
Select-String -Path $log -Pattern '\[Nav\] f(49|50|51)\d\d p=' | Select-Object -First 4 | ForEach-Object { $_.Line }
Write-Host '--- captures'
Select-String -Path $log -Pattern '^\s+\d+\s+d3d11_screenshot|GuestFrame' | Select-Object -First 6 | ForEach-Object { $_.Line }
Write-Host 'BOX5 DONE'
