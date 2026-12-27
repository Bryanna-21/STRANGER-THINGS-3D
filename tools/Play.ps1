# Runs the packaged Windows build, then saves the log as evidence.
#   tools\Play.ps1                 play alone
#   tools\Play.ps1 -HostGame       host on the local network
#   tools\Play.ps1 -Join 192.168.1.5
param([switch]$HostGame, [string]$Join)
$root = Split-Path $PSScriptRoot -Parent
$build = Join-Path $root "Game\Packaged\Win64\Windows"
$exe = Join-Path $build "RealitySpike.exe"
if (-not (Test-Path $exe)) { Write-Host "No build yet. Run tools\Package.ps1 first."; exit 1 }
$gameArgs = @()
if ($HostGame) { $gameArgs += "/Engine/Maps/Entry?listen" } elseif ($Join) { $gameArgs += $Join }
$gameArgs += "-windowed", "-ResX=1280", "-ResY=720", "-log"
Start-Process -FilePath $exe -ArgumentList $gameArgs -Wait
$log = Join-Path $build "RealitySpike\Saved\Logs\RealitySpike.log"
if (-not (Test-Path $log)) { Write-Host "No log found at $log"; exit 1 }
$evidence = Join-Path $root "Game\Packaged\evidence"
New-Item -ItemType Directory -Force $evidence | Out-Null
$copy = Join-Path $evidence ("play-{0}.log" -f (Get-Date -Format "yyyyMMdd-HHmmss"))
Copy-Item $log $copy
Select-String -Path $copy -Pattern "SPIKE:" | ForEach-Object { $_.Line }
"Full log: $copy"
