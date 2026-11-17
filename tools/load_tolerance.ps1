# Does a PINNED run tolerate other load? (dossier 5z 27ad follow-up)
# Two arms, both with the runner pinned to the P-cores by shot_arm's default (-Affinity FFF):
#   arm 1: two CPU burners pinned to the E-cores (0xF000 = logical 12-15)
#   arm 2: the same, plus two burners pinned to P-cores (0x003 = logical 0-1)
# If the pictures and the handover are unchanged from the clean 4/4 runs, "use the machine" is answered.
$ErrorActionPreference = 'Continue'
$root = Split-Path -Parent (Split-Path -Parent $MyInvocation.MyCommand.Path)  # tools/ -> repo root
Set-Location $root

function Spawn-Burner([string]$maskHex, [string]$tag) {
    $p = Start-Process pwsh -ArgumentList '-NoProfile', '-Command', '$x=0; while($true){$x=($x+1) % 1000000}' -PassThru -WindowStyle Hidden
    try { $p.ProcessorAffinity = [IntPtr]([Convert]::ToInt64($maskHex, 16)) } catch { }
    Write-Host ("burner {0} pid {1} -> 0x{2}" -f $tag, $p.Id, $maskHex)
    return $p
}

$result = @()
# ---- arm 1: E-core load only -------------------------------------------------
$b = @()
$b += Spawn-Burner 'F000' 'e1'
$b += Spawn-Burner 'F000' 'e2'
Start-Sleep -Seconds 2
& .\tools\shot_arm.ps1 -Log 'logs_ap\load_e.log' -Frames 4000 -Shots '2800,3400' `
    -ScriptSpec '600-612:A,900-912:A,1200-1212:A,1440-1452:UP,1500-1512:A,1600-1612:A,1700-1712:A,1800-1812:A' `
    -ArmEnv 'TLS_AURORA_SHARED_PIPE=0' *> logs_ap\load_e.out
$result += "arm E-core only : " + ((Select-String -Path logs_ap\load_e.out -Pattern 'affinity:|^\s+2800|^\s+3400|handover:' | ForEach-Object { $_.Line.Trim() }) -join ' | ')

# ---- arm 2: E-core + P-core load --------------------------------------------
$b += Spawn-Burner '003' 'p1'
$b += Spawn-Burner '003' 'p2'
Start-Sleep -Seconds 2
& .\tools\shot_arm.ps1 -Log 'logs_ap\load_ep.log' -Frames 4000 -Shots '2800,3400' `
    -ScriptSpec '600-612:A,900-912:A,1200-1212:A,1440-1452:UP,1500-1512:A,1600-1612:A,1700-1712:A,1800-1812:A' `
    -ArmEnv 'TLS_AURORA_SHARED_PIPE=0' *> logs_ap\load_ep.out
$result += "arm E+P loaded  : " + ((Select-String -Path logs_ap\load_ep.out -Pattern 'affinity:|^\s+2800|^\s+3400|handover:' | ForEach-Object { $_.Line.Trim() }) -join ' | ')

foreach ($p in $b) { try { $p | Stop-Process -Force } catch { } }
Write-Host ''
$result | ForEach-Object { Write-Host $_ }
Write-Host 'clean reference (5z 27ad): handover 1680, 2800 = CA211041 38.17, 3400 = 47E1EC1F 88.93'
