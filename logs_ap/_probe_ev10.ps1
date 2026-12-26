# logs_ap/_probe_ev10.ps1 - IS THE BAD RETICLE GX-ARRAY LIST AT 0x91D9AA40 OVERWRITTEN AT THE EVENT START?
# (2026-11-28, session 48, roadmap phase 6 - follow-up to ev9.)
#
# ev9 named the first bad record:
#   record 0x80D2D068 (r3 at atn_Reticle_updateDraw, f4 437) has list pointer 0x91D9AA40;
#   the first record it hands to GXSetArray is {attr 0, ptr 0x98000000, stride 0}, then
#   {0, 0xFF000000, 0}, {0, 0, 0x20}, {0, 0xFF0000C1, 2}, ... and never reaches 0xFF.
# The record itself is unchanged at f4 432/435/437.  The question is the memory it points at:
# was 0x91D9AA40 a real GXSetArray list before f4 432, and does the event start (or the event
# pack load at f4 428-432) overwrite it?  This run dumps that 8 KB window plus the record,
# the field state and the Event::Sequence object at frames on both sides.
#
#   pwsh logs_ap/_probe_ev10.ps1 -Tag ev10
param(
    [string]$Tag = 'ev10',
    [int]$Frames = 4500,
    [string]$Poke = '81169244:8:1500-2400;8116C2A4:1:1500-2400'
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
Get-ChildItem build\recomp\memdump_*.bin -ErrorAction SilentlyContinue | Remove-Item -Force

$saveDir = Join-Path $root 'SaveData\title\00010000\534c5345\data'
Remove-Item (Join-Path $saveDir 'savedata.dat'), (Join-Path $saveDir 'banner.bin'),
             (Join-Path $root 'SaveData\tmp\savedata.dat') -Force -ErrorAction SilentlyContinue

$menu8 = '600-612:A,900-912:A,1200-1212:A,1440-1452:UP,1500-1512:A,1600-1612:A,1700-1712:A,1800-1812:A'
$env:TLS_INPUT_SCRIPT   = $menu8
$env:TLS_AURORA         = '1'
$env:TLS_AURORA_PUBLISH = '1'
$env:TLS_POKE           = $Poke
$env:TLS_MEM_DUMP_BIN   = '91D9A000,2000,2000:4200:4428:4430:4432:4435:4437:4500;80D2D068,4C,2000:4200:4428:4430:4432:4435:4437:4500;815C16C0,C0,2000:4200:4428:4430:4432:4435:4437:4500;8181D220,300,2000:4200:4428:4430:4432:4435:4437:4500'

Write-Host "runner: $h  ARM: $Tag"
Write-Host "TLS_MEM_DUMP_BIN=$env:TLS_MEM_DUMP_BIN"

(Get-Process -Id $PID).ProcessorAffinity = [IntPtr]0xFFF
$log = "logs_ap/nav_$Tag.log"
$t0 = Get-Date
& build\recomp\tls_runner.exe --window --minimized --frames $Frames *> $log
Write-Host ("{0} done in {1:n1} min (exit {2})" -f $Tag, ((Get-Date) - $t0).TotalMinutes, $LASTEXITCODE)

@'
import struct,glob,os
frames=[2000,4200,4428,4430,4432,4435,4437,4500]
def rd(p): return open(p,'rb').read()
def u(b,o): return struct.unpack_from('>I',b,o)[0] if o+4<=len(b) else -1
print('== list window 0x91D9A000 first 0x60 bytes ==')
for f in frames:
    p=f'logs_ap/keep/ev10/memdump_f{f}_91D9A000_2000.bin'
    if not os.path.exists(p): print(f,'missing'); continue
    b=rd(p)
    # list pointer was 0x91D9AA40 => offset 0xA40
    print(f, ' '.join('%08x'%u(b,0xA40+o) for o in range(0,0x60,4)))
print('== record 80D2D068 ==')
for f in frames:
    p=f'logs_ap/keep/ev10/memdump_f{f}_80D2D068_4C.bin'
    if not os.path.exists(p): continue
    b=rd(p); print(f, ' '.join('%08x'%u(b,o) for o in range(0,0x4c,4)))
print('== event state / event object ==')
for f in frames:
    p=f'logs_ap/keep/ev10/memdump_f{f}_8181D220_300.bin'
    if not os.path.exists(p): continue
    b=rd(p); print(f,'vptr=%08x state=%08x flags=%08x id=%08x'%(u(b,0),u(b,0x194),u(b,0x38),u(b,0x190)))
'@ | python -

$keep = Join-Path $root "logs_ap/keep/$Tag"
New-Item -ItemType Directory -Force -Path $keep | Out-Null
Get-ChildItem build\recomp\memdump_*.bin -ErrorAction SilentlyContinue | Copy-Item -Destination $keep -Force
Write-Host "$Tag DONE"
