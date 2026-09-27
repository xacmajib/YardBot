#include "SystemController.hpp"

namespace {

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
  case Platform::SystemState::Failt:
    diagnostics.logError("System is in Failt state.");
    break;
  }
}

} // namespace

namespace Platform {
SystemController::SystemController(ILedController &statusLedController,
                                   Telemetry::IDiagnostics &diagnostics,
                                   SystemState initialState)
    : _statusLedController(statusLedController), _diagnostics(diagnostics),
      _currentState(initialState) {}

SystemState SystemController::getState() const { return _currentState; }

void SystemController::setState(SystemState state) {
  if (_currentState == state) {
    return; // No state change, do nothing
  }
  _currentState = state;

  switch (_currentState) {
  case SystemState::Boot:
    _statusLedController.changeToggleIntervals(BOOT_LED_TOGGLE_INTERVAL_MS,
                                               BOOT_LED_TOGGLE_INTERVAL_MS);
    break;
  case SystemState::Idle:
    _statusLedController.changeToggleIntervals(IDLE_ON_LED_TOGGLE_INTERVAL_MS,
                                               IDLE_OFF_LED_TOGGLE_INTERVAL_MS);
    break;
  case SystemState::Running:
    _statusLedController.turnOn();
    break;
  case SystemState::Failt:
    _statusLedController.changeToggleIntervals(
        FAILT_ON_LED_TOGGLE_INTERVAL_MS, FAILT_OFF_LED_TOGGLE_INTERVAL_MS);
    break;
  case SystemState::Undefined:
    _statusLedController.turnOff();
    break;
  }

  LogSystemState(state, _diagnostics);
}

void SystemController::update(std::uint32_t currentTimeMs) {
  // Implement state-specific behavior here
  _statusLedController.update(currentTimeMs);

  switch (_currentState) {
  case SystemState::Boot:
  case SystemState::Idle:
  case SystemState::Running:
  case SystemState::Failt:
    break;
  default:
    break;
  }
}
} // namespace Platform
