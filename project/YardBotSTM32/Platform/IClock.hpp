#pragma once

#include <cstdint>

namespace Platform
{

class IClock
{
public:
    virtual ~IClock() = default;
    virtual std::uint32_t milliseconds() const = 0;
};

} // namespace Platform
