$ErrorActionPreference = 'Stop'

if (-not $env:VITASDK) {
    throw 'Set VITASDK to your VitaSDK installation first, for example $env:VITASDK = "C:\vitasdk".'
}

$env:Path = "$env:VITASDK\bin;$env:Path"
cmake -S . -B build -DCMAKE_TOOLCHAIN_FILE="$env:VITASDK/share/vita.toolchain.cmake" -G Ninja
if ($LASTEXITCODE -ne 0) { throw 'CMake configure failed.' }

cmake --build build --parallel
if ($LASTEXITCODE -ne 0) { throw 'VPK build failed.' }

Write-Host "VPK ready: $((Resolve-Path 'build/fable_vita.vpk').Path)"
