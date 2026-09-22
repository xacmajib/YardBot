#pragma once

#include "gpio.h"

namespace Platform::IOAdapter
{

class IOutputAdapter
{
    public:
        virtual ~IOutputAdapter() = default;

        virtual void setHigh() = 0;
        virtual void setLow() = 0;
};

class DigitalOutputAdapter : public IOutputAdapter
{
    public:
        DigitalOutputAdapter(GPIO_TypeDef* gpioPort, uint16_t gpioPin);
        virtual ~DigitalOutputAdapter() = default;

        void setHigh() override;
        void setLow() override;

    private:
     GPIO_TypeDef* _gpioPort;
     uint16_t _gpioPin;
};

} // namespace Platform