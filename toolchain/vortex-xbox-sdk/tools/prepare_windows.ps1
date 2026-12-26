# Prepare the Vortex Xbox SDK Bridge build host on Windows.
# Verifies OpenXeChain LLVM 20, checks optional XEDK, and prepares out/.
# Does not download SDKs and does not touch credentials.
param(
    [string]$ToolchainDir = "toolchain\build-msvc-clean\bin",
    [string]$OutDir = "out\xbox-bridge-obj"
)
$ErrorActionPreference = 'Stop'
$root = Split-Path -Parent (Split-Path -Parent (Split-Path -Parent $PSScriptRoot))
Set-Location $root

Write-Host "Vortex Xbox SDK Bridge: Windows preparation"
$clang = Join-Path $ToolchainDir 'clang.exe'
if (-not (Test-Path -LiteralPath $clang)) {
    throw "OpenXeChain clang.exe not found at $clang. Extract OpenXeChain-LLVM20-Xbox360-Toolchain.zip in the repository root."
}
& $clang --version
if ($LASTEXITCODE -ne 0) { throw 'clang.exe --version failed' }

New-Item -ItemType Directory -Force -Path $OutDir | Out-Null

python "toolchain/vortex-xbox-sdk/tools/sdk_env.py"
if ($LASTEXITCODE -ne 0) { throw 'sdk_env.py reported a missing OpenXeChain component' }

$probe = Join-Path $OutDir 'bridge_probe.cpp'
Set-Content -Path $probe -Value 'extern "C" int vortex_bridge_probe(int v) { return v + 1; }'
python "toolchain/vortex-xbox-sdk/tools/compile_xbox.py" --out-dir $OutDir $probe
if ($LASTEXITCODE -ne 0) { throw 'PPC32BE probe compile/verify failed' }

Write-Host 'Bridge prepared. XEDK is still needed for link.exe, lib.exe and imagexex.exe.'
