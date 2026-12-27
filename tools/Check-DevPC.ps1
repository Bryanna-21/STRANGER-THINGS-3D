# Reports what the Unreal spike needs to know about this PC. Changes nothing.
# Run:  powershell -ExecutionPolicy Bypass -File tools\Check-DevPC.ps1
$cpu = Get-CimInstance Win32_Processor | Select-Object -First 1
$os = Get-CimInstance Win32_OperatingSystem
$ram = [math]::Round((Get-CimInstance Win32_ComputerSystem).TotalPhysicalMemory / 1GB, 1)
"OS:        $($os.Caption) $($os.Version)"
"CPU:       $($cpu.Name) ($($cpu.NumberOfCores) cores)"
"RAM:       $ram GB"
Get-CimInstance Win32_VideoController | ForEach-Object { "GPU:       $($_.Name), driver $($_.DriverVersion)" }
Get-CimInstance Win32_LogicalDisk -Filter "DriveType=3" | ForEach-Object {
    "Disk $($_.DeviceID)   $([math]::Round($_.FreeSpace / 1GB)) GB free of $([math]::Round($_.Size / 1GB)) GB"
}
$vswhere = "${env:ProgramFiles(x86)}\Microsoft Visual Studio\Installer\vswhere.exe"
$vs = if (Test-Path $vswhere) { & $vswhere -all -prerelease -format json | ConvertFrom-Json }
if ($vs) { $vs | ForEach-Object { "VS:        $($_.displayName) $($_.installationVersion)" } } else { "VS:        not found" }
$ue = Get-ChildItem "HKLM:\SOFTWARE\EpicGames\Unreal Engine" -ErrorAction SilentlyContinue
if ($ue) { $ue | ForEach-Object { "Unreal:    $($_.PSChildName) at $((Get-ItemProperty $_.PSPath).InstalledDirectory)" } } else { "Unreal:    not found" }
$sdk = if ($env:ANDROID_HOME) { $env:ANDROID_HOME } else { "not set" }
"Android:   ANDROID_HOME $sdk"
