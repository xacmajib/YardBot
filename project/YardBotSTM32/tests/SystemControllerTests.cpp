#include "SystemController.hpp"

#include <cstdint>
#include <cstdlib>
#include <iostream>

namespace
{

class FakeClock final : public Platform::IClock
{
public:
    std::uint32_t milliseconds() const override
    {
        return nowMs;
    }

    std::uint32_t nowMs{0};
};

class FakeLedController final : public Platform::ILedController
{
public:
    void turnOn() override
    {
        isOn = true;
    }

    void turnOff() override
    {
        isOn = false;
    }

    void update(std::uint32_t nowMs, std::uint32_t intervalMs) override
    {
        ++updateCount;
        lastNowMs = nowMs;
        lastIntervalMs = intervalMs;
    }

    bool isOn{false};
    unsigned updateCount{0};
    std::uint32_t lastNowMs{0};
    std::uint32_t lastIntervalMs{0};
};

int failureCount = 0;

void expect(bool condition, const char* expression, int line)
{
    if (!condition)
    {
        std::cerr << "line " << line << ": expectation failed: " << expression << '\n';
        ++failureCount;
    }
}

#define EXPECT(condition) expect((condition), #condition, __LINE__)

void defaultStateIsBoot()
{
    FakeLedController led;
    FakeClock clock;
    Platform::SystemController controller{led};

    EXPECT(controller.getState() == Platform::SystemState::Boot);
}

void stateCanBeChanged()
{
    FakeLedController led;
    FakeClock clock;
    Platform::SystemController controller{led};

    controller.setState(Platform::SystemState::Running);

    EXPECT(controller.getState() == Platform::SystemState::Running);
}

void bootStateUpdatesLedWithBootInterval()
{
    FakeLedController led;
    FakeClock clock;
    clock.nowMs = 1234;
    Platform::SystemController controller{led, Platform::SystemState::Boot};

    controller.update(clock.milliseconds());

    EXPECT(led.updateCount == 1);
    EXPECT(led.lastNowMs == 1234);
    EXPECT(led.lastIntervalMs == Platform::SystemController::BOOT_DURATION_MS);
}

void idleStateUpdatesLedWithIdleInterval()
{
    FakeLedController led;
    FakeClock clock;
    clock.nowMs = 4321;
    Platform::SystemController controller{led, Platform::SystemState::Idle};

    controller.update(clock.milliseconds());

    EXPECT(led.updateCount == 1);
    EXPECT(led.lastNowMs == 4321);
    EXPECT(led.lastIntervalMs == Platform::SystemController::IDLE_DURATION_MS);
}

void inactiveStatesDoNotUpdateLed()
{
    FakeLedController led;
    FakeClock clock;
    Platform::SystemController controller{led, Platform::SystemState::Running};

    controller.update(clock.milliseconds());
    controller.setState(Platform::SystemState::Error);
    controller.update(clock.milliseconds());

    EXPECT(led.updateCount == 0);
}

} // namespace

int main()
{
    defaultStateIsBoot();
    stateCanBeChanged();
    bootStateUpdatesLedWithBootInterval();
    idleStateUpdatesLedWithIdleInterval();
    inactiveStatesDoNotUpdateLed();

    if (failureCount != 0)
    {
        std::cerr << failureCount << " test expectation(s) failed\n";
        return EXIT_FAILURE;
    }

    std::cout << "All SystemController tests passed\n";
    return EXIT_SUCCESS;
}
