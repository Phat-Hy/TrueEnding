# logs_ap/_probe_box3.ps1 - WHERE DID THE POKE LAND? (2026-11-28).
#
# WHY.  box2 armed three pokes at 0x81643264/68/6C (= entry 10's world position, 0x81642F90 + 10*0x48 + 4,
# decoded from the f6 000 state dump) and the run then logged `[Nav] f5000 p=(-0.0,-0.0,-0.0)` -- the
# character's OWN position read as ZERO for the rest of the run -- with no op-2 dispatch. So one of two
# things is true and they lead to different next steps:
#   (a) 0x81643264 is not entry 10's position in THIS run (the scenario state's heap address moved), or
#   (b) it IS that address and the box is not the gate.
# This run settles it from the bytes: it dumps 0x81640000..+0x10000 THREE times -- at f4 999 (before the
# poke), f5 001 (immediately after) and f5 500 -- and the diff says exactly which words the poke changed,
# whether the region still holds 405.76 at +0x3264 beforehand, and whether the write persists.
#
# ONE word is poked (123.0f = 42F60000) so the changed bytes are unambiguous.
#
#   pwsh logs_ap/_probe_box3.ps1 -Tag box3
param(
    [string]$Tag = 'box3',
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
$env:TLS_SHOT_FRAMES   = '5000'
$env:TLS_POKE          = '81643264:42F60000:5000-5000'   # 123.0f, one frame, one word
$env:TLS_MEM_DUMP_BIN  = '81640000,10000,4999:5001:5500'
$env:TLS_NAV           = '574.7,-619.1,4000,25,1'        # OBSERVE ONLY
$env:TLS_NAV_LOG_EVERY = '100'

Write-Host "runner: $h  ARM: $Tag"
Write-Host "TLS_POKE=$env:TLS_POKE"
Write-Host "TLS_MEM_DUMP_BIN=$env:TLS_MEM_DUMP_BIN"

(Get-Process -Id $PID).ProcessorAffinity = [IntPtr]0xFFF
$log = "logs_ap\nav_$Tag.log"
$t0 = Get-Date
& build\recomp\tls_runner.exe --window --minimized --frames $Frames *> $log
Write-Host ("BOX3 {0} done in {1:n1} min (exit {2})" -f $Tag, ((Get-Date) - $t0).TotalMinutes, $LASTEXITCODE)
Select-String -Path $log -Pattern '\[Poke\]|\[MemDumpBin\] wrote' | Select-Object -First 8 | ForEach-Object { $_.Line }

Write-Host '--- diff of the three dumps (base 0x81640000)'
& python logs_ap\_poke_diff.py 2>&1 | Out-Host
Write-Host 'BOX3 DONE'
