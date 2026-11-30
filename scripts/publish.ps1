param([switch]$SkipBuild, [string]$CMake)
$ErrorActionPreference = "Stop"
$publishArgs = @("-B", "$PSScriptRoot\publish.py")
if ($CMake) { $publishArgs += @("--cmake", $CMake) }
if ($SkipBuild) { $publishArgs += "--skip-build" }
python @publishArgs
if ($LASTEXITCODE -ne 0) { throw "Kinatric SDK publish failed ($LASTEXITCODE)" }
