#include "Stm32LedController.hpp"
#include "DigitalOutputAdapter.hpp"

#include "gpio.h"
#include "stm32f446xx.h"

namespace Platform
{

Stm32LedController::Stm32LedController()
    : _ledAdapter(new IOAdapter::DigitalOutputAdapter(STATUS_LED_GPIO_Port, STATUS_LED_Pin)), 
    _lastToggleTimeMs(0), _toggleIntervalMs(0), _isOn(false)
{
}

Stm32LedController::~Stm32LedController()
{
    delete _ledAdapter;
}

void Stm32LedController::turnOn()
{
    _ledAdapter->setHigh();
    _isOn = true;
}

void Stm32LedController::turnOff()
{
    _ledAdapter->setLow();
    _isOn = false;
}

void Stm32LedController::update(uint32_t nowMs, uint32_t intervalMs)
{
    _toggleIntervalMs = intervalMs;
    if (nowMs - _lastToggleTimeMs >= _toggleIntervalMs)
    {
        _toggle();
        _lastToggleTimeMs = nowMs;
    }
}

void Stm32LedController::_toggle()
{
    if (_isOn)
    {
        _ledAdapter->setLow();
        _isOn = false;
    }
    else
    {
        _ledAdapter->setHigh();
        _isOn = true;
    }
}

} // namespace Platform