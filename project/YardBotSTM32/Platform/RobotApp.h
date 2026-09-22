#pragma once

#include <stdbool.h>

#ifdef __cplusplus
extern "C" {
#endif

// RobotApp.h is a header file that defines the interface for the Robot application.

// Initializes the robot application. This function should be called once at the beginning of the program to set up the necessary components and prepare the robot for operation.
void RobotApp_Initialize(void);
// Updates the robot application. This function should be called periodically to allow the application to perform its tasks.
void RobotApp_Run(void);

#ifdef __cplusplus
}
#endif
