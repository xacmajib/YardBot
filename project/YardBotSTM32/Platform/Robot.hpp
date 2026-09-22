#pragma once

#include "Stm32Clock.hpp"
#include "Stm32LedController.hpp"
//#include "Stm32MotorController.hpp"
#include "SystemController.hpp"
#include "Telemetry/Stm32Diagnostics.hpp"

namespace Platform
{

    // Robot.hpp is a header file that defines the Robot class, which represents the main robot system.
    // It includes necessary libraries and declares the class with its member functions and variables.
class Robot final
{
public:
    explicit Robot() noexcept;

    void initialize() noexcept;
    void run() noexcept;

private:
    void _update() noexcept;
    void _updateInitialization(uint32_t currentTimeMs) noexcept;

    bool _initializeComponents() noexcept;
    bool _runStartupChecks() noexcept;
    

    Stm32Clock _clock;
    Stm32LedController _ledController;
    Telemetry::Stm32Diagnostics _diagnostics;
    //Stm32MotorController motorController_;
    SystemController _systemController;

    uint32_t _bootStartedAtMs;
    bool _startupSucceeded;
};

} // namespace Platform