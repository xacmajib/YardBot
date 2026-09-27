#pragma once

#include <cstdint>

#include "ILedController.hpp"
#include "Telemetry/IDiagnostics.hpp"

// SystemController.hpp is a header file that defines the SystemController
// class, which is responsible for managing the system's state and behavior. It
// includes necessary libraries and declares the class with its member functions
// and variables.
namespace Platform {

enum class SystemState { Undefined, Boot, Idle, Running, Failt };

class SystemController {
public:
  static constexpr std::uint32_t BOOT_LED_TOGGLE_INTERVAL_MS{200};
  static constexpr std::uint32_t IDLE_ON_LED_TOGGLE_INTERVAL_MS{100};
  static constexpr std::uint32_t IDLE_OFF_LED_TOGGLE_INTERVAL_MS{2000};
  static constexpr std::uint32_t FAILT_ON_LED_TOGGLE_INTERVAL_MS{100};
  static constexpr std::uint32_t FAILT_OFF_LED_TOGGLE_INTERVAL_MS{1000};

  explicit SystemController(ILedController &statusLedController,
                            Telemetry::IDiagnostics &diagnostics,
                            SystemState initialState = SystemState::Undefined);
  ~SystemController() = default;

  void update(std::uint32_t currentTimeMs);
  void setState(SystemState state);
  SystemState getState() const;

private:
  ILedController &_statusLedController;
  Telemetry::IDiagnostics &_diagnostics;
  SystemState _currentState;
};

} // namespace Platform
