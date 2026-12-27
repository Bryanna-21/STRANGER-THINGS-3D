# Packages the spike and keeps the full log as evidence.
# Example:  powershell -ExecutionPolicy Bypass -File tools\Package.ps1 -Platform Win64
param(
    [ValidateSet("Win64", "Android")] [string]$Platform = "Win64",
    [string]$UnrealRoot = "C:\Program Files\Epic Games\UE_5.9"
)
$uat = Join-Path $UnrealRoot "Engine\Build\BatchFiles\RunUAT.bat"
if (-not (Test-Path $uat)) { Write-Error "Unreal not found at $UnrealRoot"; exit 1 }
$root = Split-Path $PSScriptRoot -Parent
$out = Join-Path $root "Game\Packaged\$Platform"
New-Item -ItemType Directory -Force $out | Out-Null
$uatArgs = @("BuildCookRun", "-project=$root\Game\RealitySpike.uproject", "-platform=$Platform",
    "-clientconfig=Development", "-build", "-cook", "-stage", "-pak", "-archive",
    "-archivedirectory=$out", "-unattended", "-utf8output")
if ($Platform -eq "Android") { $uatArgs += "-cookflavor=ASTC" }
$log = Join-Path $out "package.log"
& $uat @uatArgs 2>&1 | Tee-Object -FilePath $log
$code = $LASTEXITCODE
"Exit code $code. Log: $log"
exit $code
