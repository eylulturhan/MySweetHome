cmake_minimum_required(VERSION 3.16)

project(MySweetHome LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 98)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

enable_testing()

add_subdirectory(devices)
add_subdirectory(configuration)
add_subdirectory(modes)

add_executable(MySweetHome
    main.cpp
    security/Alarm.cpp
    security/Observer.cpp
    security/Notification.cpp
    security/TimedInput.cpp
    security/SecuritySystem.cpp
    security/EmergencyHandler.cpp
)

target_link_libraries(MySweetHome PRIVATE
    DeviceManagement
    DeviceConfiguration
    ModeStateManagement
)

target_compile_options(MySweetHome PRIVATE
    -Wall
    -Wextra
    -pedantic
)
