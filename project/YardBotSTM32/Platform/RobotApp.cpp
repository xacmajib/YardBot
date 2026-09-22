#include "RobotApp.h"
#include "Robot.hpp"

namespace
{
Platform::Robot& robot()
{
    static Platform::Robot instance;
    return instance;
}
}

extern "C" void RobotApp_Initialize()
{
    robot().initialize();
}

extern "C" void RobotApp_Run()
{
    robot().run();
}