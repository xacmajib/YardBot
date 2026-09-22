#include "Stm32Diagnostics.hpp"

#include <cstdint>
#include <cstring>

namespace {
    constexpr uint32_t UART_TIMEOUT_MS{100}; // Timeout for UART transmission in milliseconds

    void transmitMessage(UART_HandleTypeDef& uartHandle, const char* message)
    {
        const auto length = static_cast<uint16_t>(std::strlen(message));
        // Implement the UART transmission logic here
        // For example, you can use HAL_UART_Transmit to send the message over UART
        HAL_UART_Transmit(&uartHandle, reinterpret_cast<const uint8_t*>(message), length, UART_TIMEOUT_MS);
    }
}

namespace Platform::Telemetry
{
    Stm32Diagnostics::Stm32Diagnostics(UART_HandleTypeDef& uartHandle)
        : _uartHandle(uartHandle)
    {
    }

    void Stm32Diagnostics::logInfo(const char* message)
    {
        // Implement logging logic for info messages using UART
        // For example, you can use HAL_UART_Transmit to send the message over UART
        transmitMessage(_uartHandle, "[INFO] ");
        transmitMessage(_uartHandle, message);
        transmitMessage(_uartHandle, "\r\n");
    }

    void Stm32Diagnostics::logWarning(const char* message)
    {
        // Implement logging logic for warning messages using UART
        transmitMessage(_uartHandle, "[WARNING] ");
        transmitMessage(_uartHandle, message);
        transmitMessage(_uartHandle, "\r\n");
    }

    void Stm32Diagnostics::logError(const char* message)
    {
        // Implement logging logic for error messages using UART
        transmitMessage(_uartHandle, "[ERROR] ");
        transmitMessage(_uartHandle, message);
        transmitMessage(_uartHandle, "\r\n");
    }
}

