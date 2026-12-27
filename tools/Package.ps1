# Packages the spike and keeps the full log as evidence.
# Example:  powershell -ExecutionPolicy Bypass -File tools\Package.ps1 -Platform Win64
param(
    [ValidateSet("Win64", "Android")] [string]$Platform = "Win64",
    [string]$UnrealRoot = "C:\Program Files\Epic Games\UE_5.9",
    [int]$Jobs = 0   # parallel compile jobs; 0 picks a value from the installed RAM
)
$uat = Join-Path $UnrealRoot "Engine\Build\BatchFiles\RunUAT.bat"
if (-not (Test-Path $uat)) { Write-Host "Unreal not found at $UnrealRoot"; exit 1 }
$root = Split-Path $PSScriptRoot -Parent
$out = Join-Path $root "Game\Packaged\$Platform"
New-Item -ItemType Directory -Force $out | Out-Null
$uatArgs = @("BuildCookRun", "-project=$root\Game\RealitySpike.uproject", "-platform=$Platform",
    "-clientconfig=Development", "-build", "-cook", "-stage", "-pak", "-archive",
    "-archivedirectory=$out", "-unattended", "-utf8output")
if ($Platform -eq "Android") { $uatArgs += "-cookflavor=ASTC" }
if ($Jobs -le 0 -and (Get-CimInstance Win32_ComputerSystem).TotalPhysicalMemory -lt 12GB) { $Jobs = 2 }
if ($Jobs -gt 0) { $uatArgs += "-ubtargs=-MaxParallelActions=$Jobs" }
$log = Join-Path $out "package.log"
$started = Get-Date
& $uat @uatArgs 2>&1 | Tee-Object -FilePath $log
$code = $LASTEXITCODE
$minutes = [math]::Round(((Get-Date) - $started).TotalMinutes, 1)
if ($code -ne 0) {
    ""
    "---- First error lines (send these to Claude) ----"
    Select-String -Path $log -Pattern "error" | Select-Object -First 40 | ForEach-Object { $_.Line }
}
"Exit code $code after $minutes minutes. Log: $log"
exit $code
