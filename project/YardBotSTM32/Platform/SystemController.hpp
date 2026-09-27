#pragma once

#include <cstdint>

#include "ILedController.hpp"
#include "Telemetry/IDiagnostics.hpp"

// SystemController.hpp is a header file that defines the SystemController
// class, which is responsible for managing the system's state and behavior. It
// includes necessary libraries and declares the class with its member functions
// and variables.
namespace Platform {

enum class SystemState { Undefined, Boot, Idle, Running, Fault };

class SystemController {
public:
  explicit SystemController(ILedController &statusLedController,
                            Telemetry::IDiagnostics &diagnostics,
                            SystemState initialState = SystemState::Undefined);
  ~SystemController() = default;

  void update(std::uint32_t currentTimeMs);
  void setState(SystemState state, std::uint32_t currentTimeMs);
  SystemState getState() const;

private:
  ILedController &_statusLedController;
  Telemetry::IDiagnostics &_diagnostics;
  SystemState _currentState;
};

} // namespace Platform
