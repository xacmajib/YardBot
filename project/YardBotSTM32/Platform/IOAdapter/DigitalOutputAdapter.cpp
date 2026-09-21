#include "DigitalOutputAdapter.hpp"

namespace Platform::IOAdapter
{

DigitalOutputAdapter::DigitalOutputAdapter(GPIO_TypeDef* gpioPort, uint16_t gpioPin)
    : _gpioPort(gpioPort), _gpioPin(gpioPin)
{
}

void DigitalOutputAdapter::setHigh()
{
    HAL_GPIO_WritePin(_gpioPort, _gpioPin, GPIO_PIN_SET);
}

void DigitalOutputAdapter::setLow()
{
    HAL_GPIO_WritePin(_gpioPort, _gpioPin, GPIO_PIN_RESET);
}

} // namespace Platform