#pragma once

#include <cstdint>

#include "IClock.hpp"
#include "ILedController.hpp"

// SystemController.hpp is a header file that defines the SystemController class, which is responsible for managing the system's state and behavior. It includes necessary libraries and declares the class with its member functions and variables.
namespace Platform
{
    
enum class SystemState
{
    Boot,
    Idle,
    Running,
    Error
};

class SystemController
{
public:
    static constexpr std::uint32_t BOOT_DURATION_MS{5000};
    static constexpr std::uint32_t IDLE_DURATION_MS{10000};

    explicit SystemController(ILedController& statusLedController, IClock& clock, SystemState initialState = SystemState::Boot);
    ~SystemController() = default;

    void update();

    void setState(SystemState state);
    SystemState getState() const;

private:
    ILedController& _statusLedController;
    IClock& _clock;
    SystemState _currentState;
};

} // namespace Platform
