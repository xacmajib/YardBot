#include "StatusLedPattern.hpp"
#include "SystemController.hpp"

#include <cstdint>
#include <cstdlib>
#include <iostream>
#include <limits>

namespace {

class FakeLedController final : public Platform::ILedController {
public:
  void setMode(Platform::StatusLedMode newMode,
               std::uint32_t nowMs) override {
    ++modeChangeCount;
    mode = newMode;
    modeStartedAtMs = nowMs;
  }

  void update(std::uint32_t nowMs) override {
    ++updateCount;
    lastUpdateMs = nowMs;
  }

  Platform::StatusLedMode mode{Platform::StatusLedMode::Fault};
  unsigned modeChangeCount{0};
  unsigned updateCount{0};
  std::uint32_t modeStartedAtMs{0};
  std::uint32_t lastUpdateMs{0};
};

class FakeDiagnostics final : public Platform::Telemetry::IDiagnostics {
public:
  void logInfo(const char *) override { ++infoCount; }
  void logWarning(const char *) override { ++warningCount; }
  void logError(const char *) override { ++errorCount; }

  unsigned infoCount{0};
  unsigned warningCount{0};
  unsigned errorCount{0};
};

int failureCount = 0;

void expect(bool condition, const char *expression, int line) {
  if (!condition) {
    std::cerr << "line " << line << ": expectation failed: " << expression
              << '\n';
    ++failureCount;
  }
}

#define EXPECT(condition) expect((condition), #condition, __LINE__)

void expectOutput(Platform::StatusLedMode mode, std::uint32_t elapsedMs,
                  bool expectedOn) {
  constexpr std::uint32_t START_MS{1234};
  EXPECT(Platform::StatusLedPattern::outputIsOn(mode, START_MS + elapsedMs,
                                                START_MS) == expectedOn);
}

void patternsMatchSpecifiedBoundaries() {
  using Platform::StatusLedMode;

  expectOutput(StatusLedMode::Boot, 0, true);
  expectOutput(StatusLedMode::Boot, 199, true);
  expectOutput(StatusLedMode::Boot, 200, false);
  expectOutput(StatusLedMode::Boot, 399, false);
  expectOutput(StatusLedMode::Boot, 400, true);

  expectOutput(StatusLedMode::Idle, 0, true);
  expectOutput(StatusLedMode::Idle, 99, true);
  expectOutput(StatusLedMode::Idle, 100, false);
  expectOutput(StatusLedMode::Idle, 1999, false);
  expectOutput(StatusLedMode::Idle, 2000, true);

  expectOutput(StatusLedMode::Running, 0, true);
  expectOutput(StatusLedMode::Running, 100000, true);

  expectOutput(StatusLedMode::Fault, 0, true);
  expectOutput(StatusLedMode::Fault, 99, true);
  expectOutput(StatusLedMode::Fault, 100, false);
  expectOutput(StatusLedMode::Fault, 199, false);
  expectOutput(StatusLedMode::Fault, 200, true);
  expectOutput(StatusLedMode::Fault, 299, true);
  expectOutput(StatusLedMode::Fault, 300, false);
  expectOutput(StatusLedMode::Fault, 399, false);
  expectOutput(StatusLedMode::Fault, 400, true);
  expectOutput(StatusLedMode::Fault, 499, true);
  expectOutput(StatusLedMode::Fault, 500, false);
  expectOutput(StatusLedMode::Fault, 1499, false);
  expectOutput(StatusLedMode::Fault, 1500, true);
}

void patternTimingHandlesTickWrap() {
  using Platform::StatusLedMode;
  constexpr std::uint32_t START_MS{
      std::numeric_limits<std::uint32_t>::max() - 49U};

  EXPECT(Platform::StatusLedPattern::outputIsOn(StatusLedMode::Idle,
                                                START_MS + 99U, START_MS));
  EXPECT(!Platform::StatusLedPattern::outputIsOn(StatusLedMode::Idle,
                                                 START_MS + 100U, START_MS));
}

void systemStateSelectsLedModeAtTransitionTime() {
  FakeLedController led;
  FakeDiagnostics diagnostics;
  Platform::SystemController controller{led, diagnostics};

  EXPECT(controller.getState() == Platform::SystemState::Undefined);
  EXPECT(led.modeChangeCount == 0);

  controller.setState(Platform::SystemState::Boot, 10);
  EXPECT(controller.getState() == Platform::SystemState::Boot);
  EXPECT(led.mode == Platform::StatusLedMode::Boot);
  EXPECT(led.modeStartedAtMs == 10);

  controller.setState(Platform::SystemState::Idle, 20);
  EXPECT(led.mode == Platform::StatusLedMode::Idle);
  EXPECT(led.modeStartedAtMs == 20);

  controller.setState(Platform::SystemState::Running, 30);
  EXPECT(led.mode == Platform::StatusLedMode::Running);
  EXPECT(led.modeStartedAtMs == 30);

  controller.setState(Platform::SystemState::Fault, 40);
  EXPECT(led.mode == Platform::StatusLedMode::Fault);
  EXPECT(led.modeStartedAtMs == 40);
  EXPECT(diagnostics.errorCount == 1);
}

void reapplyingStateDoesNotRestartPattern() {
  FakeLedController led;
  FakeDiagnostics diagnostics;
  Platform::SystemController controller{led, diagnostics};

  controller.setState(Platform::SystemState::Idle, 100);
  controller.setState(Platform::SystemState::Idle, 900);

  EXPECT(led.modeChangeCount == 1);
  EXPECT(led.modeStartedAtMs == 100);
}

void undefinedStateTransitionsToFault() {
  FakeLedController led;
  FakeDiagnostics diagnostics;
  Platform::SystemController controller{led, diagnostics};

  controller.setState(Platform::SystemState::Undefined, 55);

  EXPECT(controller.getState() == Platform::SystemState::Fault);
  EXPECT(led.mode == Platform::StatusLedMode::Fault);
  EXPECT(led.modeStartedAtMs == 55);
  EXPECT(diagnostics.errorCount == 1);
}

void updateForwardsCurrentTimeToLed() {
  FakeLedController led;
  FakeDiagnostics diagnostics;
  Platform::SystemController controller{led, diagnostics};

  controller.update(4321);

  EXPECT(led.updateCount == 1);
  EXPECT(led.lastUpdateMs == 4321);
}

} // namespace

int main() {
  patternsMatchSpecifiedBoundaries();
  patternTimingHandlesTickWrap();
  systemStateSelectsLedModeAtTransitionTime();
  reapplyingStateDoesNotRestartPattern();
  undefinedStateTransitionsToFault();
  updateForwardsCurrentTimeToLed();

  if (failureCount != 0) {
    std::cerr << failureCount << " test expectation(s) failed\n";
    return EXIT_FAILURE;
  }

  std::cout << "All SystemController tests passed\n";
  return EXIT_SUCCESS;
}
