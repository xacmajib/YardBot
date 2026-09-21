#include "SystemController.hpp"

namespace Platform
{
    SystemController::SystemController(ILedController& statusLedController, IClock& clock, SystemState initialState)
        : _statusLedController(statusLedController), _clock(clock), _currentState(initialState)
    {
    }

    SystemState SystemController::getState() const
    {
        return _currentState;
    }

    void SystemController::setState(SystemState state)
    {
        _currentState = state;
    }

    void SystemController::update()
    {
        // Implement state-specific behavior here
        switch (_currentState)
        {
            case SystemState::Boot:
                // Handle boot state
                _statusLedController.update(_clock.milliseconds(), BOOT_DURATION_MS);
                //HAL_Delay(SystemController::BOOT_DURATION_MS);
                break;
            case SystemState::Idle:
                // Handle idle state
                _statusLedController.update(_clock.milliseconds(), IDLE_DURATION_MS);
                break;
            case SystemState::Running:
                // Handle running state
                //_statusLedController->update(_clock->milliseconds());
                break;
            case SystemState::Error:
                // Handle error state
                //_statusLedController->update(_clock->milliseconds());
                break;
        }
    }
}
