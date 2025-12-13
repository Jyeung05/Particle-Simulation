param(
    [switch]$clean,
    [switch]$run
)

$projectRoot = Split-Path -Parent $MyInvocation.MyCommandPath
$buildDir = Join-Path $projectRoot "build"
$bashPath = "C:\msys64\usr\bin\bash.exe"

if ($clean) {
    Write-Host "Cleaning build directory..."
    Remove-Item "$buildDir\*.o" -Force -ErrorAction SilentlyContinue
    Remove-Item "$buildDir\physics_sim.exe" -Force -ErrorAction SilentlyContinue
}

Write-Host "Building project..."
& $bashPath -lc "cd '$(Convert-Path $projectRoot)' && bash ./build.sh"

if ($LASTEXITCODE -eq 0 -and $run) {
    Write-Host "`nRunning executable..."
    & "$buildDir\physics_sim.exe"
}
