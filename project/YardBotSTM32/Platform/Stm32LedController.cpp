#include "Stm32LedController.hpp"
#include "DigitalOutputAdapter.hpp"

#include "gpio.h"
#include "stm32f446xx.h"

namespace Platform {

Stm32LedController::Stm32LedController()
    : _ledAdapter(new IOAdapter::DigitalOutputAdapter(STATUS_LED_GPIO_Port,
                                                      STATUS_LED_Pin)),
      _lastToggleTimeMs(0), _toggleOnIntervalMs(0), _toggleOffIntervalMs(0),
      _isOn(false) {}

Stm32LedController::~Stm32LedController() { delete _ledAdapter; }

void Stm32LedController::turnOn() {
  _ledAdapter->setHigh();
  _isOn = true;
}

void Stm32LedController::turnOff() {
  _ledAdapter->setLow();
  _isOn = false;
}

void Stm32LedController::update(uint32_t nowMs) {
  if (_isOn) {
    if (nowMs - _lastToggleTimeMs >= _toggleOnIntervalMs) {
      _toggle();
      _lastToggleTimeMs = nowMs;
    }
  } else {
    if (nowMs - _lastToggleTimeMs >= _toggleOffIntervalMs) {
      _toggle();
      _lastToggleTimeMs = nowMs;
    }
  }
}

void Stm32LedController::changeToggleIntervals(uint32_t intervalOnMs,
                                               uint32_t intervalOffMs) {
  _toggleOnIntervalMs = intervalOnMs;
  _toggleOffIntervalMs = intervalOffMs;
}

void Stm32LedController::_toggle() {
  if (_isOn) {
    _ledAdapter->setLow();
    _isOn = false;
  } else {
    _ledAdapter->setHigh();
    _isOn = true;
  }
}

} // namespace Platform
