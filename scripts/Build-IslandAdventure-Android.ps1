[CmdletBinding()]
param(
    [string]$EngineRoot = $env:UE_ROOT,
    [ValidateSet("Development", "Shipping")]
    [string]$BuildConfiguration = "Development",
    [string]$OutputDirectory = ""
)

$ErrorActionPreference = "Stop"
$ProjectRoot = Split-Path -Parent $PSScriptRoot
$ProjectFile = Join-Path $ProjectRoot "IslandAdventure.uproject"

if (-not (Test-Path $ProjectFile)) {
    throw "IslandAdventure.uproject was not found at $ProjectFile"
}

if ([string]::IsNullOrWhiteSpace($EngineRoot)) {
    $EngineRoot = "C:\Program Files\Epic Games\UE_5.6"
}

$RunUAT = Join-Path $EngineRoot "Engine\Build\BatchFiles\RunUAT.bat"
$Editor = Join-Path $EngineRoot "Engine\Binaries\Win64\UnrealEditor.exe"

if (-not (Test-Path $RunUAT) -or -not (Test-Path $Editor)) {
    Write-Error @"
Unreal Engine 5.6 was not found.
Expected: $EngineRoot
Install the free UE 5.6 release with Epic Games Launcher.
Set the UE_ROOT environment variable to the installation directory, then run:
  .\scripts\Build-IslandAdventure-Android.ps1
"@
    exit 2
}

if ([string]::IsNullOrWhiteSpace($OutputDirectory)) {
    $OutputDirectory = Join-Path $ProjectRoot "Artifacts\Android"
}
$OutputDirectory = [System.IO.Path]::GetFullPath($OutputDirectory)
New-Item -ItemType Directory -Force -Path $OutputDirectory | Out-Null

$LogFile = Join-Path $OutputDirectory "build.log"
Write-Host "Unreal Engine root: $EngineRoot"
Write-Host "Project: $ProjectFile"
Write-Host "Configuration: $BuildConfiguration"
Write-Host "Output: $OutputDirectory"

Write-Host "Checking Unreal Engine version..."
& $Editor -version 2>&1 | Tee-Object -FilePath $LogFile
if ($LASTEXITCODE -ne 0) {
    throw "UnrealEditor version check failed. See $LogFile"
}

Write-Host "Verifying Android SDK, NDK and JDK through Unreal Turnkey..."
& $RunUAT Turnkey -command=VerifySdk -platform=Android 2>&1 | Tee-Object -FilePath $LogFile -Append
if ($LASTEXITCODE -ne 0) {
    throw "Android toolchain verification failed. Install the Android components recommended by UE 5.6, then run this script again. See $LogFile"
}

Write-Host "Building Android ARM64 package..."
$BuildArguments = @(
    "BuildCookRun",
    "-project=$ProjectFile",
    "-noP4",
    "-platform=Android",
    "-clientconfig=$BuildConfiguration",
    "-cook",
    "-build",
    "-stage",
    "-pak",
    "-package",
    "-archive",
    "-archivedirectory=$OutputDirectory",
    "-utf8output"
)
& $RunUAT @BuildArguments 2>&1 | Tee-Object -FilePath $LogFile -Append
$BuildExitCode = $LASTEXITCODE
if ($BuildExitCode -ne 0) {
    throw "Android package failed with exit code $BuildExitCode. See $LogFile"
}

$Apk = Get-ChildItem -Path $OutputDirectory -Filter "*.apk" -File -Recurse |
    Sort-Object LastWriteTime -Descending |
    Select-Object -First 1

if (-not $Apk) {
    throw "Build completed but no APK was found in $OutputDirectory. Check $LogFile"
}

Write-Host "APK build completed:"
Write-Host $Apk.FullName
Write-Host ("Size: {0:N1} MB" -f ($Apk.Length / 1MB))
