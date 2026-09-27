#include "SystemController.hpp"

namespace {

Platform::SystemState NormalizeSystemState(Platform::SystemState state) {
  switch (state) {
  case Platform::SystemState::Boot:
  case Platform::SystemState::Idle:
  case Platform::SystemState::Running:
  case Platform::SystemState::Fault:
    return state;
  case Platform::SystemState::Undefined:
  default:
    return Platform::SystemState::Fault;
  }
}

Platform::StatusLedMode LedModeFor(Platform::SystemState state) {
  switch (state) {
  case Platform::SystemState::Boot:
    return Platform::StatusLedMode::Boot;
  case Platform::SystemState::Idle:
    return Platform::StatusLedMode::Idle;
  case Platform::SystemState::Running:
    return Platform::StatusLedMode::Running;
  case Platform::SystemState::Fault:
  case Platform::SystemState::Undefined:
  default:
    return Platform::StatusLedMode::Fault;
  }
}

void LogSystemState(Platform::SystemState state,
                    Platform::Telemetry::IDiagnostics &diagnostics) {
  switch (state) {
  case Platform::SystemState::Undefined:
    diagnostics.logInfo("System is in Undefined state.");
    break;
  case Platform::SystemState::Boot:
    diagnostics.logInfo("System is in Boot state.");
    break;
  case Platform::SystemState::Idle:
    diagnostics.logInfo("System is in Idle state.");
    break;
  case Platform::SystemState::Running:
    diagnostics.logInfo("System is in Running state.");
    break;
  case Platform::SystemState::Fault:
    diagnostics.logError("System is in Fault state.");
    break;
  }
}

} // namespace

namespace Platform {
SystemController::SystemController(ILedController &statusLedController,
                                   Telemetry::IDiagnostics &diagnostics,
                                   SystemState initialState)
    : _statusLedController(statusLedController), _diagnostics(diagnostics),
      _currentState(SystemState::Undefined) {
  if (initialState != SystemState::Undefined) {
    setState(initialState, 0);
  }
}

SystemState SystemController::getState() const { return _currentState; }

void SystemController::setState(SystemState state,
                                std::uint32_t currentTimeMs) {
  const SystemState normalizedState = NormalizeSystemState(state);
  if (_currentState == normalizedState) {
    return; // No state change, do nothing
  }

  _currentState = normalizedState;
  _statusLedController.setMode(LedModeFor(_currentState), currentTimeMs);
  LogSystemState(_currentState, _diagnostics);
}

void SystemController::update(std::uint32_t currentTimeMs) {
  _statusLedController.update(currentTimeMs);
}
} // namespace Platform
