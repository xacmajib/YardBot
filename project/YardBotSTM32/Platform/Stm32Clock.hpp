#pragma once

#include "IClock.hpp"
#include "stm32f4xx_hal.h"

namespace Platform
{

class Stm32Clock final : public IClock
{
public:
    std::uint32_t milliseconds() const override
    {
        return HAL_GetTick();
    }
};

} // namespace Platform
