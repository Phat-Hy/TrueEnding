# logs_ap/_probe_armed1.ps1 - ARMED NEGATIVE ON THE SCENARIO MODULE (2026-11-28).
#
# WHY.  Two probes said the scenario walker (fn_80399148) and its dispatcher (fn_8039CF8C) never run in the
# field -- over 5 600 and 12 000 frames -- but a probe that prints only on a hit is NOT evidence until it is
# proved armed (dossier rule cix). This run arms three PCs in ONE probe with a shared max of 64:
#
#   80399148  the scenario SEQUENCE WALKER      (5z 27cn 54.4: the state+0xF4 cursor gate)
#   8039CF8C  the scenario COMMAND DISPATCHER    (5z 27j: called per frame by the walker)
#   8047F994  the EVENT END -- THE CONTROL       (5z 27cn 49/51: fires exactly ONCE, at f3 263, every run)
#
# If the control fires once and the other two never do, the negative is armed and real: in free play the
# field's scripting is not driven by the sequence walker at all, so no entry can become current and no
# scenario command 2 can dispatch however the player moves. Regional read, max 64, minframe 0.
#
#   pwsh logs_ap/_probe_armed1.ps1 -Tag armed1
param(
    [string]$Tag = 'armed1',
    [int]$Frames = 8000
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
$env:TLS_SHOT_GUEST     = '1'
$env:TLS_SHOT_FRAMES    = '6000'
$env:TLS_AURORA         = '1'
$env:TLS_AURORA_PUBLISH = '1'
$env:TLS_DUMP_AT_PC     = '80399148,8039CF8C,8047F994:r3:64:64:0'

Write-Host "runner: $h  ARM: $Tag"
Write-Host "TLS_DUMP_AT_PC=$env:TLS_DUMP_AT_PC"

(Get-Process -Id $PID).ProcessorAffinity = [IntPtr]0xFFF
$log = "logs_ap/nav_$Tag.log"
$t0 = Get-Date
& build\recomp\tls_runner.exe --window --minimized --frames $Frames *> $log
Write-Host ("ARMED1 {0} done in {1:n1} min (exit {2})" -f $Tag, ((Get-Date) - $t0).TotalMinutes, $LASTEXITCODE)

$hits = Select-String -Path $log -Pattern '\[DumpAtPc\] pc='
Write-Host ('--- {0} hit(s)' -f @($hits).Count)
$hits | Select-Object -First 8 | ForEach-Object { $_.Line }
$ctrl = $hits | Where-Object { $_.Line -match 'pc=0x8047F994' }
if (-not $ctrl) { Write-Host 'CONTROL DID NOT FIRE - the probe is NOT proved armed, no conclusion' -ForegroundColor Red }
else { Write-Host 'CONTROL FIRED - the probe was armed; the absence of the other two is a real negative' -ForegroundColor Green }
Write-Host 'ARMED1 DONE'
