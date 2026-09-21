#pragma once

#include "Stm32Clock.hpp"
#include "Stm32LedController.hpp"
//#include "Stm32MotorController.hpp"
#include "SystemController.hpp"

namespace Platform
{

class Robot final
{
public:
    explicit Robot() noexcept;

    [[nodiscard]] bool initialize() noexcept;
    void run() noexcept;

private:
    void _update() noexcept;

    Stm32Clock _clock;
    Stm32LedController _ledController;
    //Stm32MotorController motorController_;
    SystemController _systemController;

    bool _isInitialized{false};
};

} // namespace Platform