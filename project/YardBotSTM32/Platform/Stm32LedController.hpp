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
  ~Stm32LedController() override;

  void setMode(StatusLedMode mode, std::uint32_t nowMs) override;
  void update(std::uint32_t nowMs) override;

private:
  void _applyOutput(bool turnOn);

  IOAdapter::DigitalOutputAdapter *_ledAdapter;
  StatusLedMode _mode{StatusLedMode::Fault};
  std::uint32_t _modeStartedAtMs{0};
  bool _hasMode{false};
  bool _isOn{false};
};

} // namespace Platform
