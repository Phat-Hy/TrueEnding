# Disk cleanup (AP-BT). Dry run by default; -Apply actually deletes.
#
# WHAT IS SAFE TO DELETE, and why nothing of value goes with it:
#   orig\DATA               the reconstruction from the damaged ISO. It does NOT boot
#                           (tools\asset_preflight.ps1 fails in 7 s), and it is reproducible
#                           byte-identically in 76 s with `python tools\extract_disc_data.py`.
#   build\recomp\*.ppm/.bmp screenshots and per-batch dumps from older sessions. The gate writes
#                           fresh ones, and the references that matter are SHA-256 hashes, not files.
#   logs_ap\*.exe           runner variants kept by past experiments. The baseline binary is
#                           build\recomp\tls_runner.exe (7CD3FF41); variants rebuild from
#                           logs_ap\apbt_instruments.patch.
#   logs_ap\*.ppm           old shot captures; their hashes are recorded in the handover.
#   logs_ap\dll_backup\*    the SEVEN historical Aurora variants, keeping the gated 6E7D7182 and
#                           the local copy with its runtime in aurora_runtime\.
#
# KEPT ON PURPOSE: tools\w64devkit (compiler), build\recomp objects/chunks/exe (the build),
# build\recomp\*.inl (shaders), logs_ap\*.log (evidence), orig\main.dol (canonical, 8 MB),
# port\ (track-b's tree) and roms\TheLastStory.iso until a NEW dump has been validated.
#
# Sizing note: file lists are summed by their own Length (a first version recursed into every
# file and spun at 100 % CPU for ten minutes without printing).
param([switch]$Apply)

$ErrorActionPreference = 'Stop'
$root = Split-Path -Parent (Split-Path -Parent $MyInvocation.MyCommand.Path)
Set-Location $root

$total = 0.0
function Report($label, [double]$bytes, [int]$count) {
    $script:total += $bytes
    Write-Host ("  {0,-36} {1,7:N2} GB  ({2} item(s))" -f $label, ($bytes / 1GB), $count)
}
function DirBytes($p) {
    if (-not (Test-Path $p)) { return 0.0 }
    $m = Get-ChildItem $p -Recurse -File -Force -ErrorAction SilentlyContinue | Measure-Object Length -Sum
    if ($m.Sum) { return [double]$m.Sum } else { return 0.0 }
}
function FileBytes($items) {
    $m = $items | Measure-Object Length -Sum
    if ($m.Sum) { return [double]$m.Sum } else { return 0.0 }
}
function RemoveList($items) {
    if ($Apply) { foreach ($i in $items) { Remove-Item -LiteralPath $i -Force -ErrorAction SilentlyContinue } }
}

Write-Host ''
Write-Host ("disk cleanup - {0}" -f $(if ($Apply) { 'APPLYING' } else { 'dry run (pass -Apply to delete)' }))
Write-Host ''

# orig\DATA
$origData = 'orig\DATA'
$n = if (Test-Path $origData) { (Get-ChildItem $origData -Recurse -File -Force | Measure-Object).Count } else { 0 }
Report 'orig\DATA (broken reconstruction)' (DirBytes $origData) $n
if ($Apply -and (Test-Path $origData)) { Remove-Item -LiteralPath $origData -Recurse -Force -ErrorAction SilentlyContinue }

# build/recomp shots
foreach ($pat in '*.ppm', '*.bmp') {
    $f = @(Get-ChildItem 'build\recomp' -Filter $pat -File -ErrorAction SilentlyContinue)
    Report ("build\recomp\{0} (old captures)" -f $pat) (FileBytes $f) $f.Count
    RemoveList $f.FullName
}

# logs_ap exes and ppm captures
foreach ($pat in '*.exe', '*.ppm') {
    $f = @(Get-ChildItem 'logs_ap' -Recurse -Filter $pat -File -ErrorAction SilentlyContinue)
    Report ("logs_ap\{0} (old captures/variants)" -f $pat) (FileBytes $f) $f.Count
    RemoveList $f.FullName
}

# historical DLL variants, keeping the gated one
$keep = @('libtls_aurora_live.dll.6E7D7182')
$old = @(Get-ChildItem 'logs_ap\dll_backup' -File -ErrorAction SilentlyContinue |
         Where-Object { $_.Name -like 'libtls_aurora_live.dll.*' -and $keep -notcontains $_.Name })
Report 'logs_ap\dll_backup old DLL variants' (FileBytes $old) $old.Count
RemoveList $old.FullName

Write-Host ''
Write-Host ("  {0,-36} {1,7:N2} GB" -f 'TOTAL RECLAIMED', ($total / 1GB))
Write-Host ''
Write-Host '  Kept: tools\w64devkit, build\recomp objects/chunks/exe, build\recomp\*.inl,'
Write-Host '        logs_ap\*.log, orig\main.dol, port\, logs_ap\dll_backup\ (gated DLL + runtime)'
Write-Host ''
Write-Host '  NOT deleted here, and the reason:'
Write-Host '    roms\TheLastStory.iso   7.93 GB - a DAMAGED dump (17 corrupt FST entries). Delete it'
Write-Host '                            only after a new dump passes'
Write-Host '                            `python tools\extract_disc_data.py --validate <new.iso>`.'
Write-Host '    build\SLSEXJ            0.87 GB - decomp output; not needed by the port, but the only'
Write-Host '                            copy of it.'
exit 0
