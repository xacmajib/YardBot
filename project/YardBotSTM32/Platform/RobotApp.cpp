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

extern "C" bool RobotApp_Initialize()
{
    return robot().initialize();
}

extern "C" void RobotApp_Run()
{
    robot().run();
}