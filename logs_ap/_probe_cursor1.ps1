# logs_ap/_probe_cursor1.ps1 - THE CURSOR AT THE WALKER'S TEST (2026-11-28, forty-fifth session).
#
# WHY.  Dossier 5z 27cn 56.3: +0xF4 is written EVERY FRAME, so every dump taken at fn_80398704's
# ENTRY shows the previous frame's residue (0), not the value the walker tests.  The walker's test is
#   fn_80399148: 0x803993CC  lwz r0,0xF4(r15) ; 0x803993D0 cmplw r0,r20 ; 0x803993D4 bne .L_80399634
# i.e. "is the sequence cursor THIS slot record?".  It cannot be probed at 0x803993CC directly: the
# walker is in the SAME lifted chunk as its caller (fn_80398704, chunk 0229) and the direct `bl` is
# emitted as `goto label_80399148`, so the walker's blocks are never dispatch points (5z 27cn 55.3).
#
# THE EQUIVALENT SAMPLE POINT.  The only way out of the walker before the dispatcher is the cross-chunk
# call at 0x803996DC `bl fn_8039CF8C` (chunk 0230), which IS dispatched.  That call is reached only
# after the walker has passed its gate (the cursor test at 0x803993D4, or the kind-1/8/6/2 branch at
# .L_80399530), and NOTHING between 0x803993D4 and the call stores +0xF4 (verified: the only store in
# fn_80399148's whole body is none; the walker only loads it).  So the dispatcher's entry dump reads the
# cursor value the walker just tested.
#
# THE CONTROL.  fn_80398704 is in the list as well: its entry IS dispatched (proved by 5z 27cn 56.1,
# eight hits at f2 020-2 039) and it runs before the walker every frame, so one hit of it is the probe's
# own arming proof.  Both PCs share one addr/len/max: addr 0x815C16C0, len 0x140, max 12, minframe 6000.
#
# THE WINDOW.  minframe 6000 = free play after the opening event (the event end is f3 263), and the same
# frame the validated floor/state/pointer dumps were taken at (5z 27cn 53), so this run's state can be
# compared word for word with memdump_scen*/memdump_f6000_815C16C0_600.bin.
#
#   pwsh logs_ap/_probe_cursor1.ps1 -Tag cursor1
param(
    [string]$Tag = 'cursor1',
    [int]$Frames = 9000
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

# shot_arm's exact save rule (5z 27cn 54.3a): without this the guest boots through CONTINUE and every
# guest frame number means a different scene (position (0,0,0), entry table at 0x81642FD0).
$saveDir = Join-Path $root 'SaveData\title\00010000\534c5345\data'
Remove-Item (Join-Path $saveDir 'savedata.dat'), (Join-Path $saveDir 'banner.bin'),
             (Join-Path $root 'SaveData\tmp\savedata.dat') -Force -ErrorAction SilentlyContinue

$menu8 = '600-612:A,900-912:A,1200-1212:A,1440-1452:UP,1500-1512:A,1600-1612:A,1700-1712:A,1800-1812:A'
$env:TLS_INPUT_SCRIPT   = $menu8
$env:TLS_SHOT_GUEST     = '1'
$env:TLS_SHOT_FRAMES    = '6000'
$env:TLS_AURORA         = '1'
$env:TLS_AURORA_PUBLISH = '1'
# OBSERVE-ONLY nav (5th field = 1): logs [Nav] p= and writes NOTHING to the pad. Its only job here is the
# family check - a healthy field run reads ~(-35.9,0.0,-40.2) at f6 000 (5z 27cn 54.3a, box6).
$env:TLS_NAV            = '0,0,0,40,1'
$env:TLS_NAV_LOG_EVERY  = '600'
$env:TLS_DUMP_AT_PC     = '80398704,8039CF8C:815C16C0:140:12:6000'

Write-Host "runner: $h  ARM: $Tag"
Write-Host "TLS_DUMP_AT_PC=$env:TLS_DUMP_AT_PC"

(Get-Process -Id $PID).ProcessorAffinity = [IntPtr]0xFFF
$log = "logs_ap/nav_$Tag.log"
$t0 = Get-Date
& build\recomp\tls_runner.exe --window --minimized --frames $Frames *> $log
Write-Host ("cursor1 {0} done in {1:n1} min (exit {2})" -f $Tag, ((Get-Date) - $t0).TotalMinutes, $LASTEXITCODE)

$hits = Select-String -Path $log -Pattern '\[DumpAtPc\] pc='
Write-Host ('--- {0} dump(s)' -f @($hits).Count)
$hits | ForEach-Object { $_.Line }
$ctrl = $hits | Where-Object { $_.Line -match 'pc=0x80398704' }
if (-not $ctrl) { Write-Host 'CALLER DID NOT FIRE - the probe is NOT proved armed, no conclusion' -ForegroundColor Red }
else { Write-Host 'CALLER FIRED - the probe was armed; the dispatcher samples are comparable' -ForegroundColor Green }
Write-Host '--- handover / family'
Select-String -Path $log -Pattern '\[TLS Frame 1680\]' | ForEach-Object { $_.Line }
Select-String -Path $log -Pattern '\[Nav\] f6000|\[Nav\] f6600' | ForEach-Object { $_.Line }
Write-Host 'cursor1 DONE'
