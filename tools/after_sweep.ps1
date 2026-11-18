# tools/after_sweep.ps1 - wait for a running sweep to finish, then ask the SCENARIO RECORD question.
#
# WHY (2026-11-18, fourteenth session): 27j measured that the scenario command dispatcher
# (fn_8039CF8C, called per frame by fn_80399148) is handed the SAME 64-byte record `00000017 ...` at
# 0x923E24E0 every ~2 frames.  If that record is byte-identical at every sampled frame of a long run,
# the scenario script is waiting for something and no amount of walking can fire a map transition -
# a decisive negative that redirects the search to whatever sets that flag.  One memdump answers it.
#
# It waits for `tls_runner` to disappear (the previous sweep's last leg), so it can be launched while
# that job is still going without ever running two runners.
param(
    [int]$Frames = 27000,
    [string]$Log = 'logs_ap/p8_scen1.log',
    [string]$Script = '600-612:A,900-912:A,1200-1212:A,1440-1452:UP,1500-1512:A,1600-1612:A,1700-1712:A,1800-1812:A,3900-5100:LUP,5200-5450:A,6300-6550:A,6600-7100:LRIGHT,7100-8800:LUP,8900-9100:A,10000-10200:A,10200-10700:LRIGHT,10700-12600:LUP,12700-12900:A,13800-14000:A,14000-14500:LRIGHT,14500-16800:LUP,16800-17400:LDOWN,17400-19000:LRIGHT,19000-23000:LUP'
)
$ErrorActionPreference = 'Stop'
Set-Location (Split-Path -Parent (Split-Path -Parent $MyInvocation.MyCommand.Path))

# Wait for the SWEEP PROCESS, not just the runner: between two of its legs there is a moment with no
# tls_runner alive, and starting one there would make the sweep's own shot_arm refuse to start (it
# guards against two runners in one tree).  A python process whose command line names nav_sweep is the
# sweep; when that is gone the tree is ours.
Write-Host "waiting for the nav_sweep process to finish..."
while ($true) {
    $busy = $false
    Get-CimInstance Win32_Process -Filter "Name = 'python.exe'" -ErrorAction SilentlyContinue | ForEach-Object {
        if ($_.CommandLine -and $_.CommandLine -match 'nav_sweep|nav_loop') { $busy = $true }
    }
    if (Get-Process tls_runner -ErrorAction SilentlyContinue) { $busy = $true }
    if (-not $busy) { break }
    Start-Sleep -Seconds 20
}
Start-Sleep -Seconds 20
Write-Host "clear - launching the scenario-record run"

$fr = '5000:8000:11000:14000:17000:20000:23000:26000'
$env:TLS_MEM_DUMP_BIN = "0x923E24E0,0x40,$fr;0x816B0000,0xC000,$fr;0x816BC000,0x8000,$fr;0x8164E000,0x8000,$fr"
$env:TLS_DUMP_AT_PC = '80370B78,8036F268,80370F8C:r3:100:1:5000'
Remove-Item Env:\TLS_DUMP_AT_PC_EVERY -ErrorAction SilentlyContinue
Remove-Item Env:\TLS_AURORA_SHARED_PIPE -ErrorAction SilentlyContinue

pwsh -NoProfile -File tools/shot_arm.ps1 -Log $Log -Arm 'scenario command record 0x923E24E0 + quest windows at 8 frames' `
     -Frames $Frames -Shots '20000' -ScriptSpec $Script
Write-Host "scenario run exit $LASTEXITCODE"
