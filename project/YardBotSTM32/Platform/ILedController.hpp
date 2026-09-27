#pragma once

#include <cstdint>

namespace Platform {

class ILedController {
public:
  virtual ~ILedController() = default;

  virtual void turnOn() = 0;
  virtual void turnOff() = 0;
  virtual void update(std::uint32_t nowMs) = 0;

  virtual void changeToggleIntervals(std::uint32_t intervalOnMs,
                                     std::uint32_t intervalOffMs) = 0;
};

} // namespace Platform
