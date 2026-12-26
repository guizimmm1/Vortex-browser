#Requires -Version 7.0
<#
.SYNOPSIS
  Register a Windows self-hosted GitHub Actions runner that has a licensed
  Xbox 360 XDK (XEDK), then set the repository variables used by
  .github/workflows/windows-xbox360.yml.

.DESCRIPTION
  Run this on the Windows machine that already has a legally installed XEDK,
  host MSVC, Windows SDK (C++), and perl/ruby/gperf in PATH. The script never
  downloads or modifies the XEDK. The registration token is supplied by you
  and is not saved to disk.

  Get a token: GitHub > repo > Settings > Actions > Runners > New self-hosted
  runner, or: gh api -X POST repos/OWNER/REPO/actions/runners/registration-token --jq .token

.EXAMPLE
  .\setup_xedk_runner.ps1 -RunnerToken $env:RUNNER_TOKEN `
      -XedkPath 'C:\Program Files (x86)\Microsoft Xbox 360 SDK' `
      -HostVcPath 'C:\Program Files (x86)\Microsoft Visual Studio\2019\Professional\VC\Tools\MSVC\14.29.30133' `
      -HostSdkPath 'C:\VelaBrowser\toolchain\host-sdk'
#>
[CmdletBinding()]
param(
    [Parameter(Mandatory = $true)][string]$RunnerToken,
    [string]$RepoUrl = 'https://github.com/guizimmm1/Vortex-browser',
    [string]$RunnerName = $env:COMPUTERNAME,
    [string]$RunnerDir = 'C:\actions-runner',
    [string]$Label = 'xedk',
    [string]$XedkPath = 'C:\Program Files (x86)\Microsoft Xbox 360 SDK',
    [string]$HostVcPath = '',
    [string]$HostSdkPath = 'C:\VelaBrowser\toolchain\host-sdk',
    [switch]$InstallService
)

$ErrorActionPreference = 'Stop'

function Fail([string]$Message) { Write-Error $Message; exit 1 }

# 1. Validate the licensed XEDK and host tools. Nothing is downloaded here.
foreach ($tool in @('cl.exe', 'link.exe', 'lib.exe', 'imagexex.exe', 'dumpbin.exe')) {
    $p = Join-Path $XedkPath "bin\win32\$tool"
    if (-not (Test-Path -LiteralPath $p)) { Fail "Licensed XEDK tool missing: $p" }
}
if (-not (Test-Path -LiteralPath (Join-Path $XedkPath 'include\xbox'))) { Fail "XEDK include\xbox missing under $XedkPath" }
if (-not (Test-Path -LiteralPath (Join-Path $XedkPath 'lib\xbox'))) { Fail "XEDK lib\xbox missing under $XedkPath" }
foreach ($lib in @('xboxkrnl.lib', 'xapilib.lib', 'd3d9.lib', 'd3dx9.lib', 'xaudio2.lib', 'nuiapi.lib', 'xhv2.lib')) {
    if (-not (Test-Path -LiteralPath (Join-Path $XedkPath "lib\xbox\$lib"))) { Fail "Licensed XEDK import library missing: $lib" }
}
if (-not $HostVcPath -or -not (Test-Path -LiteralPath (Join-Path $HostVcPath 'bin\Hostx64\x64\cl.exe'))) {
    Fail "Host MSVC cl.exe missing. Pass -HostVcPath with ...\VC\Tools\MSVC\<version>."
}
if (-not (Test-Path -LiteralPath $HostSdkPath)) { Fail "Host C++ SDK directory missing: $HostSdkPath. Pass -HostSdkPath." }
foreach ($tool in @('perl', 'ruby', 'gperf')) {
    if (-not (Get-Command $tool -ErrorAction SilentlyContinue)) { Fail "Required generator tool missing from PATH: $tool" }
}

# 2. Download the official GitHub Actions runner if it is not present.
if (-not (Test-Path -LiteralPath (Join-Path $RunnerDir 'config.cmd'))) {
    $latest = Invoke-RestMethod -Uri 'https://api.github.com/repos/actions/runner/releases/latest' -Headers @{ 'User-Agent' = 'vortex-xedk-runner-setup' }
    $asset = $latest.assets | Where-Object { $_.name -match '^actions-runner-win-x64-.*\.zip$' } | Select-Object -First 1
    if (-not $asset) { Fail 'Could not find the official actions-runner win-x64 zip release asset.' }
    New-Item -ItemType Directory -Force -Path $RunnerDir | Out-Null
    $zip = Join-Path $env:TEMP $asset.name
    Invoke-WebRequest -Uri $asset.browser_download_url -OutFile $zip
    Expand-Archive -LiteralPath $zip -DestinationPath $RunnerDir -Force
    Remove-Item -LiteralPath $zip
}

# 3. Register the runner with labels self-hosted, Windows, X64 and xedk.
$labels = "$Label"
Write-Output "Configuring runner '$RunnerName' in '$RunnerDir' for $RepoUrl (labels: $labels)"
& (Join-Path $RunnerDir 'config.cmd') --unattended --replace `
    --url $RepoUrl --token $RunnerToken --name $RunnerName --labels $labels --work '_work'
if ($LASTEXITCODE -ne 0) { Fail 'Runner configuration failed. Check the registration token and permissions.' }

if ($InstallService) {
    & (Join-Path $RunnerDir 'svc.cmd') install
    if ($LASTEXITCODE -ne 0) { Fail 'svc.cmd install failed; run this shell as Administrator.' }
    & (Join-Path $RunnerDir 'svc.cmd') start
    if ($LASTEXITCODE -ne 0) { Fail 'svc.cmd start failed.' }
} else {
    Write-Output "Start the runner manually: `"$RunnerDir\run.cmd`""
}

# 4. Set repository variables used by the gated XEDK build job (requires gh login).
if (Get-Command gh -ErrorAction SilentlyContinue) {
    $vars = @{
        XEDK_PATH             = $XedkPath
        XC_HOST_VC            = $HostVcPath
        XC_HOST_SDK           = $HostSdkPath
        XC_ENABLE_XEDK_BUILD  = 'true'
    }
    foreach ($k in $vars.Keys) {
        & gh variable set $k --repo ($RepoUrl -replace '^https://github.com/', '') --body $vars[$k]
        if ($LASTEXITCODE -ne 0) { Fail "gh variable set $k failed. Run: gh auth login" }
    }
    Write-Output 'Repository variables set. Dispatch the workflow to build VelaBrowser.xex.'
} else {
    Write-Output 'gh CLI not found. Set these repository variables in GitHub Settings > Secrets and variables > Actions > Variables:'
    Write-Output "  XEDK_PATH=$XedkPath"
    Write-Output "  XC_HOST_VC=$HostVcPath"
    Write-Output "  XC_HOST_SDK=$HostSdkPath"
    Write-Output '  XC_ENABLE_XEDK_BUILD=true'
}
