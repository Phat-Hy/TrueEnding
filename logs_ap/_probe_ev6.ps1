# logs_ap/_probe_ev6.ps1 - WHICH CALLER CONTINUES ACROSS f4 432, AND WHAT DOES Event::Manager HOLD?
# (2026-11-28, session 48, roadmap phase 6 - follow-up to ev5.)
#
# ev5 (2 400 hits, f4 200-4 230 only) showed:
#   * main -> fn_800D2494(0x80B8DCC0 = root Task) every 2 frames, via lr 0x80479C68;
#   * -> fn_800D2868(child) recursively (~74 nodes/update) -> fn_80398704(state) every 2 frames;
#   * the three TaskManager updates (0x80570CFC x2, 0x80363DBC, 0x803646C4) every frame.
# Its cap was eaten by fn_800D2868, so it never reached the stop.  ev6 removes that PC.
#
# The event script's own state is at 0x815C16C0.  At ev5 f4 432 its +0x90 pointed at
# 0x923CE938 = scene pool 0x923C71E0 + 0x7758 = container 0x4F command 14 (op 0x25, handler
# fn_803A1B20) -- the event wait/step op -- and it stayed there through f6 000.  So the field
# script may be parked ON the event, not "frozen"; this run tests the pump and the event
# manager on both sides of f4 432.
#
#   pwsh logs_ap/_probe_ev6.ps1 -Tag ev6
param(
    [string]$Tag = 'ev6',
    [int]$Frames = 9000,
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
$env:TLS_RES_LOAD_PROBE = '1'
# Five callers share one cap.  At ~4.5 hits/frame the 4000-hit cap spans ~f4 200-f4 900.
$env:TLS_DUMP_AT_PC     = '800D2494,80398704,80487490,80570CFC,80363DBC,803646C4:r3:4:4000:4200'
$env:TLS_MEM_DUMP_BIN   = '815C16C0,C0,4200:4300:4400:4428:4432:4500:5000:6000;80B8DCC0,80,4200:4300:4400:4428:4432:4500:5000:6000;811671C0,80,4200:4300:4400:4428:4432:4500:5000:6000;8115F080,2388,4200:4300:4400:4428:4432:4500:5000:6000'

Write-Host "runner: $h  ARM: $Tag"
Write-Host "TLS_DUMP_AT_PC=$env:TLS_DUMP_AT_PC"

(Get-Process -Id $PID).ProcessorAffinity = [IntPtr]0xFFF
$log = "logs_ap/nav_$Tag.log"
$t0 = Get-Date
& build\recomp\tls_runner.exe --window --minimized --frames $Frames *> $log
Write-Host ("{0} done in {1:n1} min (exit {2})" -f $Tag, ((Get-Date) - $t0).TotalMinutes, $LASTEXITCODE)

@'
import re,collections
pat=re.compile(r'\[DumpAtPc\] pc=0x([0-9A-F]{8}) frame=(\d+) r3=0x([0-9A-F]{8}).*?lr=0x([0-9A-F]{8})')
d=collections.defaultdict(list)
for line in open('logs_ap/nav_ev6.log',encoding='utf-8',errors='replace'):
    m=pat.search(line)
    if m:
        pc,f,r3,lr=m.groups(); d[pc].append((int(f),r3,lr))
for pc in ['800D2494','80398704','80487490','80570CFC','80363DBC','803646C4']:
    a=d.get(pc,[])
    if not a:
        print(pc,'0 hits'); continue
    fr=[x[0] for x in a]
    print(pc,len(a),'frames',min(fr),'..',max(fr),'lr',dict(collections.Counter(x[2] for x in a)))
    # show last record at/before 4432 and every record after it, max 11
    after=[x for x in a if x[0]>=4428][:12]
    print('   at/after 4428:',after)
'@ | python -

$keep = Join-Path $root "logs_ap/keep/$Tag"
New-Item -ItemType Directory -Force -Path $keep | Out-Null
Get-ChildItem build\recomp\memdump_*.bin -ErrorAction SilentlyContinue | Copy-Item -Destination $keep -Force
Write-Host "$Tag DONE"
