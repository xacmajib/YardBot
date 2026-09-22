#pragma once

#include "IClock.hpp"
#include "stm32f4xx_hal.h"

namespace Platform
{

// Stm32Clock.hpp is a header file that defines the Stm32Clock class, which implements the IClock interface for the STM32 platform.
class Stm32Clock final : public IClock
{
public:
    std::uint32_t milliseconds() const override
    {
        return HAL_GetTick();
    }
};

} // namespace Platform
