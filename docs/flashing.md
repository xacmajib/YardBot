# Flashing YardBot to the NUCLEO-F446RE

This guide uses PowerShell and STM32CubeProgrammer to write the Debug firmware
over the board's onboard ST-LINK connection. All commands use repository-relative
paths or placeholders; no machine-specific paths or device serial numbers are
required.

## Prerequisites

- Connect the NUCLEO-F446RE through its **ST-LINK USB port** with a data-capable
  USB cable.
- Install STM32CubeProgrammer and the GNU Arm toolchain, or use the versions
  bundled with your STM32 development tools.
- For command-line builds, make CMake, Ninja, and the GNU Arm toolchain available
  on `PATH`. The project's toolchain expects `arm-none-eabi-gcc` and
  `arm-none-eabi-g++`.

### Tool versions

The project bundle configuration in
`project/YardBotSTM32/.settings/bundles.store.json` selects:

| Tool | Project bundle version |
|---|---|
| CMake | `4.3.1+st.1` |
| Ninja | `1.13.2+st.1` |
| GNU tools for STM32 | `14.3.1+st.2` |
| ST Arm clangd (editor support) | `21.1.0+st.2` |

STM32CubeProgrammer **2.23.0** was used for the documented flashing procedure.
CMake **3.22 or later** is required by the project. Use the selected bundles
when reproducing the development setup; editor support is separate from the
compiler used to build the firmware.

## 1. Open the repository and select the tools

Replace the placeholder paths with the locations on your computer. The executable
paths can point to standalone installations or bundled tools. If the executables
are on `PATH`, use just their filenames instead.

```powershell
Set-Location '<repository-root>'

$objcopy = 'C:\path\to\arm-none-eabi-objcopy.exe'
$programmer = 'C:\path\to\STM32_Programmer_CLI.exe'
```

PowerShell's `&` operator runs the executable stored in each variable.

## 2. Build the firmware

Skip this step only if the Debug build already matches the source you want to
flash. Run the presets from the STM32 project directory:

```powershell
Push-Location 'project\YardBotSTM32'
try {
    cmake --preset Debug
    if ($LASTEXITCODE -ne 0) { throw 'CMake configuration failed.' }

    cmake --build --preset Debug
    if ($LASTEXITCODE -ne 0) { throw 'Firmware build failed.' }
} finally {
    Pop-Location
}
```

The resulting executable is `project\YardBotSTM32\build\Debug\YardBotSTM32.elf`.

## 3. Create the binary

Run this from the repository root. Repeat it after each new build so the `.bin`
matches the `.elf`.

```powershell
$elf = 'project\YardBotSTM32\build\Debug\YardBotSTM32.elf'
$bin = 'project\YardBotSTM32\build\Debug\YardBotSTM32.bin'

& $objcopy -O binary $elf $bin
if ($LASTEXITCODE -ne 0) { throw 'Binary conversion failed.' }
```

`-O binary` produces a raw flash image without the ELF's debug information.

## 4. Identify the connected board

```powershell
& $programmer -l stlink
if ($LASTEXITCODE -ne 0) { throw 'ST-LINK discovery failed.' }
```

Check that the listed board is **NUCLEO-F446RE**. The command also reports the
ST-LINK serial number. The next command assumes only one ST-LINK is connected.
If several are connected, select the intended probe explicitly as shown below.

## 5. Flash, verify, and reset

```powershell
& $programmer -c port=SWD -w $bin 0x08000000 -v -rst
if ($LASTEXITCODE -ne 0) { throw 'Firmware flashing failed.' }
```

For an explicit probe selection, use this command **instead**:

```powershell
$stlinkSerial = '<serial-number-from-discovery>'
& $programmer -c port=SWD "sn=$stlinkSerial" -w $bin 0x08000000 -v -rst
if ($LASTEXITCODE -ne 0) { throw 'Firmware flashing failed.' }
```

| Option | Purpose |
|---|---|
| `-c port=SWD` | Connect through the onboard ST-LINK using SWD. |
| `sn=...` | Select a specific ST-LINK probe when needed. |
| `-w $bin 0x08000000` | Erase the required sectors and write the binary at the start of STM32F446 flash. |
| `-v` | Read back and verify the programmed contents. |
| `-rst` | Reset the MCU to start the flashed firmware. |

Successful output includes **Download verified successfully** and
**Software reset is performed**. Verification confirms the flash contents;
observe the board's LEDs or diagnostics to check the application's behavior.

If no probe is found, check the USB cable and ST-LINK port. If the connection is
busy, close any active debugging session before retrying.

These flashing commands were verified on a NUCLEO-F446RE using
STM32CubeProgrammer 2.23.0. The flash address agrees with the project's
`STM32F446xx_FLASH.ld` linker script.

## 6. Verify startup and debugging

On reset, the current application enters `Boot` for at least 500 ms and then
enters `Idle` after successful initialization. Boot uses 200 ms on / 200 ms off;
Idle uses a 100 ms heartbeat every two seconds. The current component
initialization and startup-check functions are placeholders returning success;
this does not validate motors or sensors.

The RESET button restarts the existing firmware without erasing Flash or
restoring a factory program. If USB is the only power source, reconnecting it
also starts the flashed program from initialization. Do not interrupt flashing
by disconnecting USB.

- Follow [Debugging the C++ Firmware](debugging.md) to verify a C++ breakpoint.
- Follow [Reading Diagnostics through the COM Port](serial-console.md) to read
  the Boot and Idle messages with `scripts/connect.ps1`.

Build without new warnings, verify the flash download, hit and resume a C++
breakpoint, and observe both startup messages before treating the bootstrap
checks as complete. Full Running/Fault validation belongs to Story #3.
