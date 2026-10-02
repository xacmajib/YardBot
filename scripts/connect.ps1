#requires -Version 5.1
<#
.SYNOPSIS
Reads YardBot startup diagnostics from the ST-LINK virtual COM port.
.EXAMPLE
powershell.exe -NoProfile -ExecutionPolicy Bypass -File .\scripts\connect.ps1 -Port COM3
#>
[CmdletBinding()]
param (
    [Parameter(Mandatory = $true)]
    [ValidatePattern('^COM[1-9][0-9]*$')]
    [string]$Port
)

$ErrorActionPreference = 'Stop'
$serial = [System.IO.Ports.SerialPort]::new(
    $Port, 115200,
    [System.IO.Ports.Parity]::None, 8,
    [System.IO.Ports.StopBits]::One
)
$serial.Handshake = [System.IO.Ports.Handshake]::None
$serial.DtrEnable = $false
$serial.RtsEnable = $false

try {
    $serial.Open()
    Write-Host "Connected to $Port at 115200 baud (8N1)."
    Write-Host 'Press the board RESET button. Ctrl+C to disconnect.'

    while ($true) {
        $text = $serial.ReadExisting()
        if ($text.Length -gt 0) {
            Write-Host -NoNewline $text
        }
        Start-Sleep -Milliseconds 50
    }
}
catch {
    throw "Serial monitor failed on ${Port}: $($_.Exception.Message) Check the USB connection and close other serial monitors using this port."
}
finally {
    try {
        if ($serial.IsOpen) {
            $serial.Close()
        }
    }
    finally {
        $serial.Dispose()
    }
}
