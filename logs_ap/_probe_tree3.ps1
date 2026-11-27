# logs_ap/_probe_tree3.ps1 - ENUMERATE the loaded-script tree by hooking the WALKER'S OWN SEARCH LOOP
# (2026-11-28, session 46).
#
# WHY THIS SHAPE.  tree2 (session 45) dumped 0x809EDD00 from a literal address, and the handover asked for
# "4 ranges x 8 frames" around the root and its right child.  But the tree is an intrusive BST whose nodes
# are HEAP: the root 0x809EDD00 has right child 0x80A6D060, parent 0x815C1740 (= the map header at
# state+0x80), key 1 at +0xC and value 0x730 at +0x10 -- so a 512-byte dump of the root says nothing about
# the other nodes and their addresses are not known in advance.
#
# Instead: hook the branch target every search iteration dispatches.  fn_80399148's search is
#     r6 = *(state+0x80)              the root
#     .L_80399328: r0 = *(r6+0xC)     the node's KEY (the script id)
#     ... r6 = *(r6+0), *(r6+4)       left / right
#     .L_80399344: bne .L_80399328
# so a TLS_DUMP_AT_PC on 80399328 with addr=r6 dumps, for EVERY node the walker ever visits, the 20 bytes
# that define it: left(+0), right(+4), parent(+8), key(+0xC = script id), value(+0x10 = pool offset).
# Run 0x14 bytes per hit, and the file name carries the node address, so the tree reconstructs offline.
# "Loaded" is exactly this key set.
#
#   pwsh logs_ap/_probe_tree3.ps1 -Tag tree3
param(
    [string]$Tag = 'tree3',
    [int]$Frames = 2600,
    [string]$Max = '900',
    [string]$Pc = '80399328'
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
$env:TLS_AURORA         = '1'
$env:TLS_AURORA_PUBLISH = '1'
$env:TLS_DUMP_AT_PC     = "${Pc}:r6:14:${Max}:0"

Write-Host "runner: $h  ARM: $Tag"
Write-Host "TLS_DUMP_AT_PC=$env:TLS_DUMP_AT_PC"

(Get-Process -Id $PID).ProcessorAffinity = [IntPtr]0xFFF
$log = "logs_ap/nav_$Tag.log"
$t0 = Get-Date
& build\recomp\tls_runner.exe --window --minimized --frames $Frames *> $log
Write-Host ("{0} done in {1:n1} min (exit {2})" -f $Tag, ((Get-Date) - $t0).TotalMinutes, $LASTEXITCODE)

Write-Host '--- first/last DumpAtPc lines'
$hits = Select-String -Path $log -Pattern 'DumpAtPc\] pc='
Write-Host ('{0} dump(s)' -f @($hits).Count)
$hits | Select-Object -First 3 | ForEach-Object { $_.Line }
Write-Host "..."
$hits | Select-Object -Last 3 | ForEach-Object { $_.Line }
Write-Host '--- handover / luma'
Select-String -Path $log -Pattern 'handover|Seq: Game|popup' | Select-Object -First 3 | ForEach-Object { $_.Line }
Write-Host "$Tag DONE"
