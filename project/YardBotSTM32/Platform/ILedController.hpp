#pragma once

#include <cstdint>

#include "StatusLedPattern.hpp"

namespace Platform {

class ILedController {
public:
  virtual ~ILedController() = default;

  virtual void setMode(StatusLedMode mode, std::uint32_t nowMs) = 0;
  virtual void update(std::uint32_t nowMs) = 0;
};

} // namespace Platform
