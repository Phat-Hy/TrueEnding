# logs_ap/_probe_ev7.ps1 - WHERE DOES THE MAIN THREAD SLEEP AT f4 435, AND DOES EVENT 403 START?
# (2026-11-28, session 48, roadmap phase 6 - follow-up to ev6.)
#
# ev6 (827 probe hits, no cap reached) showed something sharper than "the walker stops":
#   fn_800D2494 / fn_80398704 / fn_80487490 / the three task updates all run at f4 435
#   and then NOTHING is dispatched until one lone fn_800D2494 at f8 009.
# So the main loop is not merely skipping the scenario walker -- it stops being scheduled.
# Thread0 (DefaultThread 0x807CB658) carries context.srr0 at +0x198, gpr1 at +0x4,
# state at +0x2C8, wait queue at +0x2DC.  This run dumps it at eight frames around the stop.
#
# It also probes the event path the port itself has now named:
#   fn_8047F580  Event::Manager: find the pending event (+0x2380 id) and start it
#   fn_8054FBCC  on the event object (0x8053EF74 if its +0x98 flag is set)
#   fn_805406A4  event object setup
#   fn_803A1B20  scenario op 0x25 (event wait) -- the command state+0x90 sits on at f4 432
#
#   pwsh logs_ap/_probe_ev7.ps1 -Tag ev7
param(
    [string]$Tag = 'ev7',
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
$env:TLS_RES_LOAD_FROM  = '4400'
$env:TLS_DUMP_AT_PC     = '800D2494,80398704,80487490,8047F580,803A1B20,8054FBCC,805406A4:r3:4:4000:4200'
$env:TLS_MEM_DUMP_BIN   = '815C16C0,C0,4200:4300:4400:4428:4432:4435:4500:6000;807CB7D8,1C0,4200:4300:4400:4428:4432:4435:4500:6000;8087FC50,30,4200:4300:4400:4428:4432:4435:4500:6000;8115F080,2388,4200:4300:4400:4428:4432:4435:4500:6000'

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
for line in open('logs_ap/nav_ev7.log',encoding='utf-8',errors='replace'):
    m=pat.search(line)
    if m:
        pc,f,r3,lr=m.groups(); d[pc].append((int(f),r3,lr))
for pc in ['800D2494','80398704','80487490','8047F580','803A1B20','8054FBCC','805406A4']:
    a=d.get(pc,[])
    if not a:
        print(pc,'0 hits'); continue
    fr=[x[0] for x in a]
    print(pc,len(a),'frames',min(fr),'..',max(fr),'lr',dict(collections.Counter(x[2] for x in a)))
    print('   at/after 4428:',[x for x in a if x[0]>=4428][:12])
'@ | python -

$keep = Join-Path $root "logs_ap/keep/$Tag"
New-Item -ItemType Directory -Force -Path $keep | Out-Null
Get-ChildItem build\recomp\memdump_*.bin -ErrorAction SilentlyContinue | Copy-Item -Destination $keep -Force
Write-Host "$Tag DONE"
