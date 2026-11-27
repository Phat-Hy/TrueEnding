# logs_ap/_probe_box4.ps1 - MOVE THE *VERIFIED* ENTRY-10 BOX ONTO THE CHARACTER (2026-11-28).
#
# WHY THIS ADDRESS AND NOT box2's.  box3's before/after diff settled it: probe 2's table base (0x81642F90)
# is 0x40 LOW in this run family. At f4 999 the words at 0x81643264 were entry 9's z (-799.96) and entry 9's
# id (10), so box2's three-word poke clobbered an entry's ID and the character's position read (0,0,0) from
# then on. The record the dossier calls "entry 10" (id 13) is at **0x816432A0** in this run:
#
#   816432A0  0000000D  id 13
#   816432A4  43CAE148  405.76   <- x        THREE WORDS POKED HERE
#   816432A8  BDAE147B  -0.085   <- y
#   816432AC  C45BF28F  -879.79  <- z
#   816432B0  0000000B  11
#   816432B4  00000000
#   816432B8  40000000  2.00     <- the box half-extent triple
#   816432BC  40000000  2.00
#   816432C0  40000000  2.00
#   816432C4  00000001
#   816432C8  809A0960  <- the per-entry SCRIPT-ID pointer (5z 27cn 53.3)
#
# So this run pokes the box CENTRE to the character's own observed (-35.9, 0, -40.2) (from probe 1's observe
# log at f4 950), and dumps the region at f4 999 / f5 001 / f5 500 so the write is proved word-for-word and
# its persistence is proved. The op-2 handler fn_8039D3E0 -- never dispatched in 6 500 driven frames
# (5z 27cn 52) -- is the signal.
#
# POKE RUN: fabricated guest state, CAUSAL EVIDENCE ONLY, never a measurement.
#
#   pwsh logs_ap/_probe_box4.ps1 -Tag box4
param(
    [string]$Tag = 'box4',
    [int]$Frames = 5800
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
$env:TLS_INPUT_SCRIPT  = $menu8
$env:TLS_SHOT_GUEST    = '1'
$env:TLS_SHOT_FRAMES   = '5000,5300,5600'
$env:TLS_POKE          = '816432A4:C20F999A:5000-6500;816432A8:00000000:5000-6500;816432AC:C220CCCD:5000-6500'
$env:TLS_MEM_DUMP_BIN  = '81640000,10000,4999:5001:5500'
$env:TLS_DUMP_AT_PC    = '8039D3E0:r3:64:8:4500'
$env:TLS_NAV           = '574.7,-619.1,4000,25,1'   # OBSERVE ONLY
$env:TLS_NAV_LOG_EVERY = '100'

Write-Host "runner: $h  ARM: $Tag"
Write-Host "TLS_POKE=$env:TLS_POKE"

(Get-Process -Id $PID).ProcessorAffinity = [IntPtr]0xFFF
$log = "logs_ap/nav_$Tag.log"
$t0 = Get-Date
& build\recomp\tls_runner.exe --window --minimized --frames $Frames *> $log
Write-Host ("BOX4 {0} done in {1:n1} min (exit {2})" -f $Tag, ((Get-Date) - $t0).TotalMinutes, $LASTEXITCODE)
Select-String -Path $log -Pattern '\[Poke\]|\[MemDumpBin\] wrote' | Select-Object -First 8 | ForEach-Object { $_.Line }

Write-Host '--- op-2 handler hits'
$hits = Select-String -Path $log -Pattern '\[DumpAtPc\] pc=0x8039D3E0'
if (-not $hits) { Write-Host 'NO HIT' -ForegroundColor Yellow }
$hits | Select-Object -First 4 | ForEach-Object { $_.Line }

Write-Host '--- diff (poked address 0x816432A4)'
& python logs_ap\_poke_diff.py 816432A4 2>&1 | Out-Host
Write-Host '--- character position during the window'
Select-String -Path $log -Pattern '\[Nav\] f5[0-6]00 p=' | Select-Object -First 6 | ForEach-Object { $_.Line }
Write-Host 'BOX4 DONE'
