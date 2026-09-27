#include "Stm32LedController.hpp"
#include "DigitalOutputAdapter.hpp"

#include "gpio.h"
#include "stm32f446xx.h"

namespace Platform {

Stm32LedController::Stm32LedController()
    : _ledAdapter(new IOAdapter::DigitalOutputAdapter(STATUS_LED_GPIO_Port,
                                                      STATUS_LED_Pin)) {
  _ledAdapter->setLow();
}

Stm32LedController::~Stm32LedController() { delete _ledAdapter; }

void Stm32LedController::setMode(StatusLedMode mode, std::uint32_t nowMs) {
  if (_hasMode && _mode == mode) {
    return;
  }

  _mode = mode;
  _modeStartedAtMs = nowMs;
  _hasMode = true;
  _applyOutput(StatusLedPattern::outputIsOn(_mode, nowMs, _modeStartedAtMs));
}

void Stm32LedController::update(std::uint32_t nowMs) {
  if (!_hasMode) {
    return;
  }

  _applyOutput(StatusLedPattern::outputIsOn(_mode, nowMs, _modeStartedAtMs));
}

void Stm32LedController::_applyOutput(bool turnOn) {
  if (turnOn == _isOn) {
    return;
  }

  if (turnOn) {
    _ledAdapter->setHigh();
  } else {
    _ledAdapter->setLow();
  }
  _isOn = turnOn;
}

} // namespace Platform
