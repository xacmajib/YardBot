#requires -Version 5.1
<#
.SYNOPSIS
Builds and flashes YardBot through the NUCLEO-F446RE's onboard ST-LINK.
.EXAMPLE
.\scripts\flash.ps1
.EXAMPLE
.\scripts\flash.ps1 -BuildOnly
.EXAMPLE
.\scripts\flash.ps1 -SkipBuild -Serial '<ST-LINK-serial>'
.EXAMPLE
.\scripts\flash.ps1 -DryRun
#>
[CmdletBinding()]
param (
    [ValidateSet('Debug', 'Release')]
    [string]$Configuration = 'Debug',
    [string]$Serial,
    [switch]$SkipBuild,
    [switch]$BuildOnly,
    [switch]$ListProbes,
    [switch]$DryRun,
    [string]$CMakePath,
    [string]$NinjaPath,
    [string]$ToolchainDirectory,
    [string]$ProgrammerPath
)

$ErrorActionPreference = 'Stop'
Set-StrictMode -Version Latest
$projectDirectory = Join-Path (Split-Path $PSScriptRoot -Parent) 'project\YardBotSTM32'
$bundleRoot = Join-Path ([Environment]::GetFolderPath('LocalApplicationData')) 'stm32cube\bundles'
$bundleSettings = Get-Content (Join-Path $projectDirectory '.settings\bundles.store.json') -Raw |
    ConvertFrom-Json
$originalPath = $env:PATH

function Resolve-Tool([string]$Name, [string]$Bundle, [string]$Override) {
    if ($Override) {
        if (-not (Test-Path -LiteralPath $Override -PathType Leaf)) {
            throw "Tool not found: $Override"
        }
        return (Resolve-Path -LiteralPath $Override).Path
    }

    $command = Get-Command $Name -CommandType Application -ErrorAction SilentlyContinue |
        Select-Object -First 1
    if ($command) { return $command.Source }

    $selectedBundle = $bundleSettings.bundles | Where-Object { $_.name -eq $Bundle } |
        Select-Object -First 1
    if ($selectedBundle) {
        $candidate = Join-Path $bundleRoot "$Bundle\$($selectedBundle.version)\bin\$Name"
        if (Test-Path -LiteralPath $candidate -PathType Leaf) { return $candidate }
    }

    # Programmer versions are not pinned in the project bundle settings.
    $versions = @(Get-ChildItem -LiteralPath (Join-Path $bundleRoot $Bundle) -Directory -ErrorAction SilentlyContinue |
        Sort-Object -Property @{ Expression = {
            try { [version](($_.Name -split '\+')[0]) } catch { [version]'0.0' }
        }} -Descending)
    foreach ($versionDirectory in $versions) {
        $candidate = Join-Path $versionDirectory.FullName "bin\$Name"
        if (Test-Path -LiteralPath $candidate -PathType Leaf) { return $candidate }
    }
    throw "Cannot find $Name. Add its directory to PATH or supply the corresponding tool path parameter."
}

function Invoke-Tool([string]$Executable, [string[]]$Arguments) {
    Write-Host ('> "{0}" {1}' -f $Executable, (($Arguments | ForEach-Object { '"{0}"' -f $_ }) -join ' '))
    if ($DryRun) { return }
    $output = @(& $Executable @Arguments)
    if ($LASTEXITCODE -ne 0) {
        $output | Out-Host
        throw "$(Split-Path $Executable -Leaf) failed with exit code $LASTEXITCODE."
    }
    return $output
}

try {
    if ($BuildOnly -and $ListProbes) { throw 'Use either -BuildOnly or -ListProbes.' }
    if ($ListProbes -or -not $BuildOnly) {
        $programmer = Resolve-Tool 'STM32_Programmer_CLI.exe' 'programmer' $ProgrammerPath
    }
    if ($ListProbes) {
        Invoke-Tool $programmer @('-l', 'stlink') | Out-Host
        return
    }

    $gccOverride = ''
    if ($ToolchainDirectory) {
        $gccOverride = Join-Path $ToolchainDirectory 'arm-none-eabi-gcc.exe'
    }
    $gcc = Resolve-Tool 'arm-none-eabi-gcc.exe' 'gnu-tools-for-stm32' $gccOverride
    $compilerDirectory = Split-Path $gcc -Parent
    $objcopy = Resolve-Tool 'arm-none-eabi-objcopy.exe' 'gnu-tools-for-stm32' (
        Join-Path $compilerDirectory 'arm-none-eabi-objcopy.exe'
    )
    $toolDirectories = @($compilerDirectory)
    if (-not $SkipBuild) {
        if (-not (Test-Path -LiteralPath (Join-Path $compilerDirectory 'arm-none-eabi-g++.exe') -PathType Leaf)) {
            throw 'The toolchain directory must also contain arm-none-eabi-g++.exe.'
        }
        $cmake = Resolve-Tool 'cmake.exe' 'cmake' $CMakePath
        $ninja = Resolve-Tool 'ninja.exe' 'ninja' $NinjaPath
        $toolDirectories += Split-Path $ninja -Parent
    }
    $env:PATH = ($toolDirectories -join [IO.Path]::PathSeparator) + [IO.Path]::PathSeparator + $originalPath

    Push-Location $projectDirectory
    try {
        if (-not $SkipBuild) {
            Invoke-Tool $cmake @('--preset', $Configuration, "-DCMAKE_MAKE_PROGRAM=$ninja") | Out-Host
            Invoke-Tool $cmake @('--build', '--preset', $Configuration) | Out-Host
        }
        $elf = Join-Path $projectDirectory "build\$Configuration\YardBotSTM32.elf"
        $bin = Join-Path $projectDirectory "build\$Configuration\YardBotSTM32.bin"
        if (-not $DryRun -and -not (Test-Path -LiteralPath $elf -PathType Leaf)) {
            throw "Firmware not found: $elf. Run without -SkipBuild first."
        }
        Invoke-Tool $objcopy @('-O', 'binary', $elf, $bin) | Out-Host
        if ($BuildOnly) {
            if (-not $DryRun) { Write-Host "Binary ready: $bin" }
            return
        }

        if ($DryRun) {
            Invoke-Tool $programmer @('-l', 'stlink') | Out-Host
        }
        else {
            $probeOutput = @(Invoke-Tool $programmer @('-l', 'stlink'))
            $probeOutput | Out-Host
            $probeText = $probeOutput -join "`n"
            $probes = @([regex]::Matches($probeText, '(?ms)^\s*ST-Link Probe \d+\s*:(.*?)(?=^\s*ST-Link Probe \d+\s*:|\z)'))
            if ($probes.Count -eq 0) { throw 'No ST-LINK found. Check the USB cable and ST-LINK USB port.' }
            if (-not $Serial -and $probes.Count -gt 1) {
                throw 'Several ST-LINK probes found. Run -ListProbes, then select one with -Serial.'
            }
            $selectedProbe = $null
            foreach ($probe in $probes) {
                $serialMatch = [regex]::Match($probe.Value, 'ST-LINK SN\s*:\s*(\S+)')
                if ($serialMatch.Success -and (-not $Serial -or $serialMatch.Groups[1].Value -eq $Serial)) {
                    $selectedProbe = $probe.Value
                    $Serial = $serialMatch.Groups[1].Value
                    break
                }
            }
            if (-not $selectedProbe) { throw 'The selected ST-LINK serial was not found.' }
            if ($selectedProbe -notmatch 'Board Name\s*:\s*NUCLEO-F446RE\b') {
                throw 'The selected probe does not identify a NUCLEO-F446RE. Check the target board.'
            }
        }
        $flashArguments = @('-c', 'port=SWD')
        if ($Serial) { $flashArguments += "sn=$Serial" }
        $flashArguments += @('-w', $bin, '0x08000000', '-v', '-rst')
        Invoke-Tool $programmer $flashArguments | Out-Host
        if (-not $DryRun) { Write-Host 'Firmware flashed, verified, and reset.' }
    }
    finally { Pop-Location }
}
finally { $env:PATH = $originalPath }
