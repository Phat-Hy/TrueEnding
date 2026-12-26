# logs_ap/_probe_ev8.ps1 - THE MAIN THREAD IS SPINNING IN atn_Reticle_updateDraw; WHAT LIST IS IT WALKING?
# (2026-11-28, session 48, roadmap phase 6 - follow-up to ev7.)
#
# ev7's frame-end PC says where the machine is: from f4 440 on the host's own TLS Frame line reports
#   PC: 0x8009E030 (atn_Reticle_updateDraw+0x1D0)
# and that is the increment of a loop
#     8009E01C: lwz r0,8(r26); lwz r3,0(r26); lwz r4,4(r26); andi r5,r0,0xff; bl fn_80613910
#     8009E030: addi r26,r26,0xc
#     8009E034: lwz r0,0(r26); cmpwi r0,0xff; bne 8009E01C
# i.e. it walks a 0xc-byte record list at the reticle record's +0x1C until a first word 0xFF.
# The event start happens at f4 432 (Event::Manager+0x70 0 -> 0x8181d220, +0x1E78 0 -> 1,
# op 0x25 runs at f4 429) and the next frame's node update never returns.  This run names the
# reticle record (r3 at 0x8009DE60) and the record words delivered to fn_80613910.
#
#   pwsh logs_ap/_probe_ev8.ps1 -Tag ev8
param(
    [string]$Tag = 'ev8',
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
$env:TLS_RES_LOAD_FROM  = '4420'
# 0x8009DE60 entry gives the 0x4c-byte reticle record (r3); fn_80613910 is called once per
# 0xc-byte record with (word0, word1, word2&0xff) in r3/r4/r5.  400 shared hits starting
# at f4 420 are enough to see the stuck walk.  The record file is 1 byte when r3 is literal
# and 4 bytes in the register form; only the log line is needed here.
$env:TLS_DUMP_AT_PC     = '8009DE60,80613910:r3:4:400:4420'
$env:TLS_MEM_DUMP_BIN   = '815C16C0,C0,4200:4300:4400:4428:4432:4435:4500:6000;8181D220,300,4200:4300:4400:4428:4432:4435:4500:6000;80B64BC0,40,4200:4300:4400:4428:4432:4435:4500:6000;807CB7D8,1C0,4200:4300:4400:4428:4432:4435:4500:6000'

Write-Host "runner: $h  ARM: $Tag"
Write-Host "TLS_DUMP_AT_PC=$env:TLS_DUMP_AT_PC"

(Get-Process -Id $PID).ProcessorAffinity = [IntPtr]0xFFF
$log = "logs_ap/nav_$Tag.log"
$t0 = Get-Date
& build\recomp\tls_runner.exe --window --minimized --frames $Frames *> $log
Write-Host ("{0} done in {1:n1} min (exit {2})" -f $Tag, ((Get-Date) - $t0).TotalMinutes, $LASTEXITCODE)

@'
import re,collections
pat=re.compile(r'\[DumpAtPc\] pc=0x([0-9A-F]{8}) frame=(\d+) r3=0x([0-9A-F]{8}) r4=0x([0-9A-F]{8}) r5=0x([0-9A-F]{8}).*?lr=0x([0-9A-F]{8})')
d=collections.defaultdict(list)
for line in open('logs_ap/nav_ev8.log',encoding='utf-8',errors='replace'):
    m=pat.search(line)
    if m:
        pc,f,r3,r4,r5,lr=m.groups(); d[pc].append((int(f),r3,r4,r5,lr))
for pc in ['8009DE60','80613910']:
    a=d.get(pc,[])
    print(pc,len(a),'records')
    for x in a[:80]: print('  ',x)
'@ | python -

$keep = Join-Path $root "logs_ap/keep/$Tag"
New-Item -ItemType Directory -Force -Path $keep | Out-Null
Get-ChildItem build\recomp\memdump_*.bin -ErrorAction SilentlyContinue | Copy-Item -Destination $keep -Force
Write-Host "$Tag DONE"
