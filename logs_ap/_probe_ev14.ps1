# logs_ap/_probe_ev14.ps1 - WITH THE ZERO-LIST GUARD ON, DOES THE MAIN LOOP STILL CALL THE NODE/EVENT UPDATE?
# (2026-12-26, session 48, phase 6 follow-up to ev13.)
#
# ev13 proved TLS_RETICLE_ZERO_GUARD=1 skips a whole consecutive run of zero-list records at f4 437
# (the first 20: 0x80D2D068, 0x80D2D0B4, ... stride 0x4C) and that the frame-end PC leaves the
# GXSetArray walk. But Event::Sequence stayed state 6 through f4 5000. This run asks whether
# fn_800D2494 (root node update), fn_80398704 (field pump) and fn_8053F114 (Event::Sequence update)
# are still called at all after f4 437.
#
#   pwsh logs_ap/_probe_ev14.ps1 -Tag ev14
param(
    [string]$Tag = 'ev14',
    [int]$Frames = 7200,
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
$dumpFrames = '4437:4600:4800:5000:5500:6000:6500:7000'
$env:TLS_MEM_DUMP_BIN   = "8181D220,300,$dumpFrames;815C16C0,C0,$dumpFrames;81169244,4,$dumpFrames"
$env:TLS_DUMP_AT_PC     = '800D2494,80398704,8053F114:r3:4:3000:4437'

Write-Host "runner: $h  ARM: $Tag  GUARD=1"

(Get-Process -Id $PID).ProcessorAffinity = [IntPtr]0xFFF
$log = "logs_ap/nav_$Tag.log"
$t0 = Get-Date
& build\recomp\tls_runner.exe --window --minimized --frames $Frames *> $log
Write-Host ("{0} done in {1:n1} min (exit {2})" -f $Tag, ((Get-Date) - $t0).TotalMinutes, $LASTEXITCODE)

Select-String -Path $log -Pattern '^\[DumpAtPc\] pc=0x(800D2494|80398704|8053F114)' | Select-Object -First 30 | ForEach-Object { $_.Line }
Select-String -Path $log -Pattern '^\[ReticleZeroGuard\]' | Select-Object -First 1 | ForEach-Object { $_.Line.Substring(0,[Math]::Min(200,$_.Line.Length)) }

$keep = Join-Path $root "logs_ap/keep/$Tag"
New-Item -ItemType Directory -Force -Path $keep | Out-Null
Get-ChildItem build\recomp\memdump_*.bin -ErrorAction SilentlyContinue | Copy-Item -Destination $keep -Force
Get-ChildItem build\recomp\atpc_*.bin -ErrorAction SilentlyContinue | Copy-Item -Destination $keep -Force
Write-Host "$Tag DONE"
