#include "SystemController.hpp"

namespace {

    void LogSystemState(Platform::SystemState state, Platform::Telemetry::IDiagnostics& diagnostics)
    {
        switch (state)
        {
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
            case Platform::SystemState::Error:
                diagnostics.logError("System is in Error state.");
                break;
        }
    }

}

namespace Platform
{
    SystemController::SystemController(ILedController& statusLedController,
                                      Telemetry::IDiagnostics& diagnostics,
                                      SystemState initialState)
        : _statusLedController(statusLedController), _diagnostics(diagnostics), _currentState(initialState)
    {
    }

    SystemState SystemController::getState() const
    {
        return _currentState;
    }

    void SystemController::setState(SystemState state)
    {
        if (_currentState == state)
        {
            return; // No state change, do nothing
        }
        _currentState = state;

        LogSystemState(state, _diagnostics);
    }

    void SystemController::update(std::uint32_t currentTimeMs)
    {
        // Implement state-specific behavior here
        switch (_currentState)
        {
            case SystemState::Boot:
                // Handle boot state
                _statusLedController.update(currentTimeMs, BOOT_LED_TOGGLE_INTERVAL_MS);
                break;
            case SystemState::Idle:
                // Handle idle state
                _statusLedController.update(currentTimeMs, IDLE_LED_TOGGLE_INTERVAL_MS);
                break;
            case SystemState::Running:
                // Handle running state
                //_statusLedController->update(currentTimeMs);
                break;
            case SystemState::Error:
                // Handle error state
                //_statusLedController->update(currentTimeMs);
                break;
            default:
                break;
        }
    }
}
