#pragma once

#include "ILedController.hpp"

namespace Platform
{
    namespace IOAdapter
    {
        class DigitalOutputAdapter;
    }

class Stm32LedController : public ILedController
{
public:
    Stm32LedController();
    virtual ~Stm32LedController();

    void turnOn() override;
    void turnOff() override;

    // we will pass HAL_GetTick()
    void update(std::uint32_t nowMs, std::uint32_t intervalMs) override;

protected:
    void _toggle();

private:
    IOAdapter::DigitalOutputAdapter* _ledAdapter;

    std::uint32_t _lastToggleTimeMs{0};
    std::uint32_t _toggleIntervalMs{0};

    bool _isOn{false};

};

} // namespace Platform
