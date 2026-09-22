#include "Robot.hpp"
#include "SystemController.hpp"

#include "usart.h"

namespace {
    static constexpr uint32_t MIN_BOOT_DURATION_MS{500};
}

namespace Platform
{
    Robot::Robot()
        : _clock(), _ledController(), 
         _diagnostics(huart2),
         _systemController(_ledController, _diagnostics, SystemState::Boot)
    {
        _startupSucceeded = false;
    }

    void Robot::run() noexcept
    {
         _update();
    }

    void Robot::initialize() noexcept
    {
        _bootStartedAtMs = _clock.milliseconds();
        _systemController.setState(SystemState::Boot);

        _startupSucceeded = _initializeComponents() && _runStartupChecks();
    }

    bool Robot::_initializeComponents() noexcept
    {
        // Initialize components here
        // For example, initialize the clock, LED controller, motor controller, etc.
        // Return true if initialization succeeded, false otherwise
        return true;
    }

    bool Robot::_runStartupChecks() noexcept
    {
        // Run startup checks here
        // For example, check sensors, motors, etc.
        // Return true if all checks passed, false otherwise
        return true;
    }

    void Robot::_update() noexcept
    {
        const auto currentTimeMs = _clock.milliseconds();

        if (_systemController.getState() == SystemState::Boot)
        {
            _updateInitialization(currentTimeMs);

            if (_startupSucceeded)
            {
                _systemController.setState(SystemState::Error);
            }
            else if (currentTimeMs - _bootStartedAtMs >= MIN_BOOT_DURATION_MS)
            {
                _systemController.setState(SystemState::Idle);
            }
            return;
        }

        _systemController.update(currentTimeMs);
    }

    void Robot::_updateInitialization(uint32_t /*currentTimeMs*/) noexcept
    {
        // Update initialization logic here
        // For example, check if the system has completed its boot sequence
        // and transition to the next state accordingly
    }
}
