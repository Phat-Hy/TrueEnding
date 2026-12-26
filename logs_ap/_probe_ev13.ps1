# logs_ap/_probe_ev13.ps1 - DOES SKIPPING THE ZERO-LIST RETICLE RECORD LET EVENT 403 ADVANCE?
# (2026-12-26, session 48, phase 6 follow-up to ev12.)
#
# ev11/ev12 showed record 0x80D2D068 +0x1C goes 0 at f4 437 and fn_8009DE60 then walks a GXSetArray
# list from address 0, starving the main loop. The runner now carries a gated guard:
# TLS_RETICLE_ZERO_GUARD=1 makes 0x8009DE60 return immediately when the record's +0x1C is zero.
# This run turns it on and follows Event::Sequence 0x8181D220, the field cursor, the phase and the
# transition PCs. If event state leaves 6 for 10 and op 0x25 resumes, the HUD walk is the only blocker.
#
#   pwsh logs_ap/_probe_ev13.ps1 -Tag ev13
param(
    [string]$Tag = 'ev13',
    [int]$Frames = 8000,
    [string]$Poke = '81169244:8:1500-2400;8116C2A4:1:1500-2400'
)
$ErrorActionPreference = 'Stop'
Set-Location 'G:\Program\Project The Maybe(Not) Last Story'
$root = (Get-Location).Path

$cur = 'build\recomp\tls_runner.exe'
$h = (Get-FileHash $cur -Algorithm SHA256).Hash.Substring(0, 8)
if ($h -ne 'DE8EF2D7') { Write-Host "FAIL: runner is $h" -ForegroundColor Red; exit 9 }
if (@(Get-Process tls_runner -ErrorAction SilentlyContinue).Count) { Write-Host 'FAIL: runner alive' -ForegroundColor Red; exit 8 }

Get-ChildItem Env: | Where-Object { $_.Name -like 'TLS_*' } | ForEach-Object { Remove-Item "Env:\$($_.Name)" -ErrorAction SilentlyContinue }
Get-ChildItem build\recomp\atpc_*.bin -ErrorAction SilentlyContinue | Remove-Item -Force
Get-ChildItem build\recomp\memdump_*.bin -ErrorAction SilentlyContinue | Remove-Item -Force

$saveDir = Join-Path $root 'SaveData\title\00010000\534c5345\data'
Remove-Item (Join-Path $saveDir 'savedata.dat'), (Join-Path $saveDir 'banner.bin'),
             (Join-Path $root 'SaveData\tmp\savedata.dat') -Force -ErrorAction SilentlyContinue

$menu8 = '600-612:A,900-912:A,1200-1212:A,1440-1452:UP,1500-1512:A,1600-1612:A,1700-1712:A,1800-1812:A'
$env:TLS_INPUT_SCRIPT   = $menu8
$env:TLS_AURORA         = '1'
$env:TLS_AURORA_PUBLISH = '1'
$env:TLS_POKE           = $Poke
$env:TLS_RETICLE_ZERO_GUARD = '1'
$dumpFrames = '4428:4432:4437:4440:4500:4600:4800:5000'
$env:TLS_MEM_DUMP_BIN   = "8181D220,300,$dumpFrames;815C16C0,C0,$dumpFrames;81169244,4,$dumpFrames;8115F080,1E80,$dumpFrames"
$env:TLS_DUMP_AT_PC     = '8036F268,8036F5D8,8039D3E0,803A1B20:r3:4C:1500:4435'

Write-Host "runner: $h  ARM: $Tag  GUARD=1"
Write-Host "TLS_MEM_DUMP_BIN=$env:TLS_MEM_DUMP_BIN"

(Get-Process -Id $PID).ProcessorAffinity = [IntPtr]0xFFF
$log = "logs_ap/nav_$Tag.log"
$t0 = Get-Date
& build\recomp\tls_runner.exe --window --minimized --frames $Frames *> $log
Write-Host ("{0} done in {1:n1} min (exit {2})" -f $Tag, ((Get-Date) - $t0).TotalMinutes, $LASTEXITCODE)

Select-String -Path $log -Pattern '\[ReticleZeroGuard\]' | Select-Object -First 25 | ForEach-Object { $_.Line }

$keep = Join-Path $root "logs_ap/keep/$Tag"
New-Item -ItemType Directory -Force -Path $keep | Out-Null
Get-ChildItem build\recomp\memdump_*.bin -ErrorAction SilentlyContinue | Copy-Item -Destination $keep -Force
Get-ChildItem build\recomp\atpc_*.bin -ErrorAction SilentlyContinue | Copy-Item -Destination $keep -Force
Write-Host "$Tag DONE"
