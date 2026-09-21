#include "Robot.hpp"
#include "SystemController.hpp"

namespace Platform
{
    Robot::Robot()
        : _clock(), _ledController(), 
         _systemController(_ledController, _clock, SystemState::Boot)
    {
    }

    void Robot::run() noexcept
    {
         _systemController.setState(SystemState::Idle); // Example: Set the state to Idle for demonstration purposes

        while (true)
        {
            _update();
        }
    }

    bool Robot::initialize() noexcept
    {
        // Perform any necessary initialization here
        // For example, you might want to set up hardware peripherals, initialize sensors, etc.
        // The system controller is already initialized in the constructor with the boot state.
        _systemController.setState(SystemState::Boot);

        _isInitialized = true;

        _systemController.setState(SystemState::Idle); // Example: Set the state to Idle for demonstration purposes
        return true; // Return true if initialization is successful, false otherwise
    }

    void Robot::_update() noexcept
    {
        if (!_isInitialized)
        {
            // If the robot is not initialized, we can choose to either return or handle the error state.
            // For this example, we'll just return and not perform any updates.
            _systemController.setState(SystemState::Error); // Set the state to Error if not initialized
            return;
        }
        // Update the system controller in the main loop
        _systemController.update();
    }
}
