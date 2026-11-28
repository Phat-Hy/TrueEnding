# logs_ap/_watch_play.ps1 - rolling screenshot buffer of the user's Dolphin session.
# WHY: the port queues a map transition that nothing steps (5z 27cn 61).  The one measurement that
# settles whether the console dequeues it is a *transition observed in Dolphin* -- and a transition is a
# fade, so the frames on both sides of it are the evidence.  This keeps the last KEEP shots at 1 per
# INTERVAL seconds in a temp folder, so when the player says "it just changed", the frames already exist.
param(
    [int]$IntervalSeconds = 5,
    [int]$Keep = 30,
    [int]$MaxMinutes = 120
)
$ErrorActionPreference = 'Stop'
Add-Type -AssemblyName System.Windows.Forms, System.Drawing
$dir = Join-Path $env:TEMP 'dsh_play'
New-Item -ItemType Directory -Force -Path $dir | Out-Null
$deadline = (Get-Date).AddMinutes($MaxMinutes)
$screen = [System.Windows.Forms.Screen]::PrimaryScreen.Bounds
while ((Get-Date) -lt $deadline) {
    try {
        if (-not (Get-Process Dolphin -ErrorAction SilentlyContinue)) { Write-Output 'dolphin gone'; break }
        $bmp = New-Object System.Drawing.Bitmap $screen.Width, $screen.Height
        $g = [System.Drawing.Graphics]::FromImage($bmp)
        $g.CopyFromScreen($screen.Location, [System.Drawing.Point]::Empty, $screen.Size)
        $name = 'shot_' + (Get-Date).ToString('HHmmss') + '.png'
        $bmp.Save((Join-Path $dir $name), [System.Drawing.Imaging.ImageFormat]::Png)
        $g.Dispose(); $bmp.Dispose()
        $shots = Get-ChildItem $dir -Filter 'shot_*.png' | Sort-Object LastWriteTime
        if ($shots.Count -gt $Keep) { $shots | Select-Object -First ($shots.Count - $Keep) | Remove-Item -Force }
    } catch {
        Write-Output ('capture error: ' + $_.Exception.Message)
    }
    Start-Sleep -Seconds $IntervalSeconds
}
Write-Output ('watch ended; ' + (Get-ChildItem $dir -Filter 'shot_*.png').Count + ' shot(s) kept in ' + $dir)
