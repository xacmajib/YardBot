#pragma once

#include <cstdint>

namespace Platform
{

class ILedController
{
public:
    virtual ~ILedController() = default;

    virtual void turnOn() = 0;
    virtual void turnOff() = 0;
    virtual void update(std::uint32_t nowMs, std::uint32_t intervalMs) = 0;
};

} // namespace Platform
