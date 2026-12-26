# logs_ap/_probe_ev9.ps1 - WHICH RETICLE RECORD LOSES ITS 0xFF GX-ARRAY TERMINATOR AT f4 437?
# (2026-11-28, session 48, roadmap phase 6 - follow-up to ev8.)
#
# ev8 found:
#   * the active event is Event::Sequence (vptr 0x807943e0; +0x190 = 403; +0x194 5->6 at f4 432;
#     +0x38 0x26->0x22; vtable update slot +0x10 = fn_8053F114).
#   * the 10 event objects are at 0x8181bf00..0x8181e9e0 (Event::Manager +0x64 = 0x80b64bc0).
#   * every frame atn_Reticle_updateDraw is called 76 times from fn_800BDBC8 (the HUD), each
#     time with one 0x4c-byte record, and each record walks its +0x1C GXSetArray list to 0xFF.
#   * ev8's 400-hit cap was filled entirely at f4 420 (76 entries + 324 GXSetArray records), so
#     it never saw the stuck frame.  ev7 says the frame-end PC from f4 440 on is 0x8009E030 (the
#     GXSetArray-list increment) and the host-only one node update at f8 010/8010.
#
# This run starts the probe at f4 435, dumps the whole reticle record array (0x80D20000, 64 KB)
# on both sides of the stop, and names the exact 0x4c record whose list walk never terminates.
#
#   pwsh logs_ap/_probe_ev9.ps1 -Tag ev9
param(
    [string]$Tag = 'ev9',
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
# 0x8053F114 = Event::Sequence vtable+0x10 (its node update).
$env:TLS_DUMP_AT_PC     = '8053F114,8009DE60,80613910:r3:4:3000:4435'
$env:TLS_MEM_DUMP_BIN   = '80D20000,10000,4432:4435:4437:4500;815C16C0,C0,4432:4435:4437:4500;8181D220,300,4432:4435:4437:4500;807CB7D8,1C0,4432:4435:4437:4500'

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
rows=[]
for line in open('logs_ap/nav_ev9.log',encoding='utf-8',errors='replace'):
    m=pat.search(line)
    if m:
        pc,f,r3,r4,r5,lr=m.groups(); rows.append((pc,int(f),r3,r4,r5,lr))
print('total records',len(rows))
print('by pc/frame:')
c=collections.Counter((x[0],x[1]) for x in rows)
for k,v in sorted(c.items(), key=lambda kv:(kv[0][1],kv[0][0])): print(' ',k,v)
print('--- 8053F114 ---')
for x in [r for r in rows if r[0]=='8053F114'][:40]: print(' ',x)
print('--- last 30 8009DE60 ---')
for x in [r for r in rows if r[0]=='8009DE60'][-30:]: print(' ',x)
# first bad GXSetArray record after the last reticle entry of frame 4437
r37=[r for r in rows if r[1]==4437]
print('--- first 20 frame 4437 records ---')
for x in r37[:20]: print(' ',x)
print('--- frame 4437 GXSetArray after first bad attr ---')
bad=[r for r in r37 if r[0]=='80613910' and r[2] not in ('00000009','0000000A','0000000B','0000000C','0000000D','0000000E')]
for x in bad[:30]: print(' ',x)
'@ | python -

$keep = Join-Path $root "logs_ap/keep/$Tag"
New-Item -ItemType Directory -Force -Path $keep | Out-Null
Get-ChildItem build\recomp\memdump_*.bin -ErrorAction SilentlyContinue | Copy-Item -Destination $keep -Force
Write-Host "$Tag DONE"
