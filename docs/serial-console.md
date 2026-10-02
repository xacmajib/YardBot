# Reading YardBot Diagnostics through the COM Port

The current firmware sends text through USART2 at **115200 baud, 8 data bits,
no parity, 1 stop bit (8N1), and no hardware flow control**. On a normally
configured NUCLEO-F446RE, the onboard ST-LINK bridges this UART to a USB virtual
COM port. Use the ST-LINK USB connector and a data-capable cable; no separate
USB-to-UART adapter is needed for this setup.

## 1. Find the board's COM port

Open Windows PowerShell and run:

```powershell
Get-CimInstance Win32_SerialPort |
    Select-Object DeviceID, Name
```

Look for **STLink Virtual COM Port** and note its `DeviceID`, such as `COM3`.
The number is machine-specific and can change. If needed, check Device Manager
under **Ports (COM & LPT)**.

## 2. Start the monitor

From the repository root, replace `COM3` with the detected port:

```powershell
powershell.exe -NoProfile -ExecutionPolicy Bypass -File .\scripts\connect.ps1 -Port COM3
```

This launches Windows PowerShell 5.1 with an execution-policy override for that
process only. It avoids the "running scripts is disabled" error without changing
the permanent execution policy. Organization-managed policy can still take
precedence. If script execution is already allowed, you can instead run:

```powershell
.\scripts\connect.ps1 -Port COM3
```

The script opens the port with the firmware's settings and displays incoming
text. It does not send commands or flash/reset the MCU.

## 3. Verify startup messages

Wait for **Connected**, then press the board's black **RESET** button. Expected
output:

```text
[INFO] System is in Boot state.
[INFO] System is in Idle state.
```

Logs are emitted on state changes, not on every LED flash. Silence after the
Idle message is normal. Open the monitor before resetting so the startup
messages are captured. RESET preserves the firmware in Flash.

Press **Ctrl+C** to stop monitoring. The script closes and disposes the serial
port in its cleanup block. If USB is disconnected, stop the monitor, reconnect
the board, check its COM number, and run the monitor again.

## Troubleshooting

| Symptom | Check |
|---|---|
| No ST-LINK COM port | USB data cable, ST-LINK connector, and Windows ST-LINK driver installation. |
| Access denied / port busy | Close another terminal or serial monitor holding the same COM port. |
| Connected, but no messages | Press RESET after connecting; confirm the correct firmware was flashed. If still silent, inspect USART2 and the board's UART solder bridges. |
| Unreadable characters | Match 115200 baud, 8N1, and no flow control. |
| Script execution remains blocked | Check organization policy; use an approved serial terminal configured with the same settings. |

## Validation record

On **2026-10-02**, the developer demonstrated both Boot and Idle startup
messages using the PowerShell serial-monitor procedure on the NUCLEO-F446RE.
The checked-in script packages that procedure with a selectable COM port and
cleanup/error handling; physical validation of this exact script should use
the same reset-and-observe check.

## References

- [ST Nucleo-64 board manual (UM1724)](https://www.st.com/resource/en/user_manual/dm00105823.pdf)
- [Microsoft SerialPort API](https://learn.microsoft.com/en-us/dotnet/api/system.io.ports.serialport?view=netframework-4.8.1)
- [PowerShell process execution-policy option](https://learn.microsoft.com/en-us/powershell/module/microsoft.powershell.core/about/about_powershell_exe?view=powershell-5.1#-executionpolicy-executionpolicy)
- [UART learning guide](learning/uart.md)
