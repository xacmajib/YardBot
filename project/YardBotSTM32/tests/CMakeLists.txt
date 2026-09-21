cmake_minimum_required(VERSION 3.22)

project(YardBotUnitTests LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

enable_testing()

add_executable(system_controller_tests
    SystemControllerTests.cpp
    ../Platform/SystemController.cpp
)

target_include_directories(system_controller_tests PRIVATE
    ../Platform
)

add_test(NAME system_controller_tests COMMAND system_controller_tests)
