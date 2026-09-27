#pragma once

#include <cstdint>

namespace Platform {

enum class StatusLedMode : std::uint8_t { Boot, Idle, Running, Fault };

namespace StatusLedPattern {

inline constexpr std::uint32_t BOOT_ON_MS{200};
inline constexpr std::uint32_t BOOT_OFF_MS{200};
inline constexpr std::uint32_t BOOT_PERIOD_MS{BOOT_ON_MS + BOOT_OFF_MS};

inline constexpr std::uint32_t IDLE_ON_MS{100};
inline constexpr std::uint32_t IDLE_PERIOD_MS{2000};

inline constexpr std::uint32_t FAULT_PULSE_MS{100};
inline constexpr std::uint32_t FAULT_PERIOD_MS{1500};

constexpr bool faultOutputIsOn(std::uint32_t phaseMs) noexcept {
  return phaseMs < FAULT_PULSE_MS ||
         (phaseMs >= 2 * FAULT_PULSE_MS &&
          phaseMs < 3 * FAULT_PULSE_MS) ||
         (phaseMs >= 4 * FAULT_PULSE_MS &&
          phaseMs < 5 * FAULT_PULSE_MS);
}

constexpr bool outputIsOn(StatusLedMode mode, std::uint32_t nowMs,
                          std::uint32_t modeStartedAtMs) noexcept {
  // Unsigned subtraction intentionally keeps elapsed time correct across one
  // wrap of the STM32 HAL millisecond counter.
  const std::uint32_t elapsedMs = nowMs - modeStartedAtMs;

  switch (mode) {
  case StatusLedMode::Boot:
    return elapsedMs % BOOT_PERIOD_MS < BOOT_ON_MS;
  case StatusLedMode::Idle:
    return elapsedMs % IDLE_PERIOD_MS < IDLE_ON_MS;
  case StatusLedMode::Running:
    return true;
  case StatusLedMode::Fault:
  default:
    return faultOutputIsOn(elapsedMs % FAULT_PERIOD_MS);
  }
}

} // namespace StatusLedPattern
} // namespace Platform
