# logs_ap/_probe_cursor5.ps1 - THE CURSOR, AT THE DISPATCHER, WITH THE OBJECT TAKEN FROM r3 (2026-11-28).
#
# WHY THE ADDRESS IS r3 AND NOT A LITERAL.  cursor4 caught 709 dispatches and every one of them had
# **r3 = 0x815C16E0**, i.e. the scenario state is 0x20 HIGHER in that run than the 0x815C16C0 that
# 5z 27cn 56 recorded (a heap-layout shift; confirmed by r7 = 0x815C0B00 = scenarioData + 0x20). So a
# literal address is a trap: cursor1..4 dumped 0x815C16C0 and therefore read the object's -0x20..+0x3F,
# which does not contain +0xF4 at all. The register form `r3` follows the object wherever it is.
#
# WHAT IT ANSWERS.  At the dispatcher's ENTRY the state's +0xF4 is the cursor fn_8039AB10 selected for this
# frame, and +0x100 is the slot-array base, so (cursor - *(state+0x100))/12 is the slot index if the
# cursor names one. cursor4 also showed the dispatcher is EVENT-driven: 709 calls from f1 027 to f3 459
# with gaps widening 2 -> 548 frames, 609 of them handing over 0x923E2410 from the walker
# (lr = 0x803996E0). This run samples the first eight of those.
#
#   pwsh logs_ap/_probe_cursor5.ps1 -Tag cursor5 -From 1027
param(
    [string]$Tag = 'cursor5',
    [int]$Frames = 1600,
    [int]$From = 1027,
    [int]$Max = 8
)
$ErrorActionPreference = 'Stop'
Set-Location 'G:\Program\Project The Maybe(Not) Last Story'
$root = (Get-Location).Path

$cur = 'build\recomp\tls_runner.exe'
$h = (Get-FileHash $cur -Algorithm SHA256).Hash.Substring(0, 8)
if ($h -ne 'AA57FE31') { Write-Host "FAIL: runner is $h" -ForegroundColor Red; exit 9 }
if (@(Get-Process tls_runner -ErrorAction SilentlyContinue).Count) { Write-Host 'FAIL: runner alive' -ForegroundColor Red; exit 8 }

Get-ChildItem Env: | Where-Object { $_.Name -like 'TLS_*' } | ForEach-Object { Remove-Item "Env:\$($_.Name)" -ErrorAction SilentlyContinue }
Get-ChildItem build\recomp\atpc_*.bin -ErrorAction SilentlyContinue | Remove-Item -Force

$saveDir = Join-Path $root 'SaveData\title\00010000\534c5345\data'
Remove-Item (Join-Path $saveDir 'savedata.dat'), (Join-Path $saveDir 'banner.bin'),
             (Join-Path $root 'SaveData\tmp\savedata.dat') -Force -ErrorAction SilentlyContinue

$menu8 = '600-612:A,900-912:A,1200-1212:A,1440-1452:UP,1500-1512:A,1600-1612:A,1700-1712:A,1800-1812:A'
$env:TLS_INPUT_SCRIPT   = $menu8
$env:TLS_AURORA         = '1'
$env:TLS_AURORA_PUBLISH = '1'
$env:TLS_DUMP_AT_PC     = "8039CF8C:r3:140:$Max`:$From"

Write-Host "runner: $h  ARM: $Tag  FROM=$From MAX=$Max"
Write-Host "TLS_DUMP_AT_PC=$env:TLS_DUMP_AT_PC"

(Get-Process -Id $PID).ProcessorAffinity = [IntPtr]0xFFF
$log = "logs_ap/nav_$Tag.log"
$t0 = Get-Date
& build\recomp\tls_runner.exe --window --minimized --frames $Frames *> $log
Write-Host ("{0} done in {1:n1} min (exit {2})" -f $Tag, ((Get-Date) - $t0).TotalMinutes, $LASTEXITCODE)

$hits = Select-String -Path $log -Pattern '\[DumpAtPc\] pc='
Write-Host ('--- {0} dump(s)' -f @($hits).Count)
$hits | ForEach-Object { $_.Line }
Write-Host "$Tag DONE"
