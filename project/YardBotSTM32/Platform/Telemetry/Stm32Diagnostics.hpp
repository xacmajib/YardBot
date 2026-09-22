#pragma once

#include "IDiagnostics.hpp"

#include "stm32f4xx_hal.h"

namespace Platform::Telemetry
{

class Stm32Diagnostics final : public IDiagnostics
{
public:
    explicit Stm32Diagnostics(UART_HandleTypeDef& uartHandle);
    ~Stm32Diagnostics() override = default;

    void logInfo(const char* message) override;
    void logWarning(const char* message) override;
    void logError(const char* message) override;

private:
    UART_HandleTypeDef& _uartHandle;
};

}