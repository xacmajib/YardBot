#pragma once

#include "ILedController.hpp"

namespace Platform {
namespace IOAdapter {
class DigitalOutputAdapter;
}

// Stm32LedController.hpp is a header file that defines the Stm32LedController
// class, which is responsible for controlling an LED on the STM32 platform.
// Boot: 200 ms on / 200 ms off
// Idle: 100 ms heartbeat every 2 seconds
// Running: continuously on
// Fault: three 100 ms flashes, then a 1-second pause

class Stm32LedController : public ILedController {
public:
  Stm32LedController();
  virtual ~Stm32LedController();

  void turnOn() override;
  void turnOff() override;

  // we will pass HAL_GetTick()
  void update(std::uint32_t nowMs) override;

  void changeToggleIntervals(std::uint32_t intervalOnMs,
                             std::uint32_t intervalOffMs) override;

protected:
  void _toggle();

private:
  IOAdapter::DigitalOutputAdapter *_ledAdapter;

  std::uint32_t _lastToggleTimeMs{0};
  std::uint32_t _toggleOnIntervalMs{0};
  std::uint32_t _toggleOffIntervalMs{0};

  bool _isOn{false};
};

} // namespace Platform
