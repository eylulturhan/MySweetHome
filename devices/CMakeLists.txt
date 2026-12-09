cmake_minimum_required(VERSION 3.16)

project(DeviceManagement LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 98)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_library(DeviceManagement STATIC
    Device.cpp
    Light.cpp
    Camera.cpp
    TV.cpp
    SoundSystem.cpp
    DeviceCreator.cpp
    DeviceManager.cpp
)

target_include_directories(DeviceManagement PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}
)

target_compile_options(DeviceManagement PRIVATE
    -Wall
    -Wextra
    -pedantic
)

add_executable(DeviceManagementTest
    ../tests/DeviceManagementTest.cpp
)

target_link_libraries(DeviceManagementTest PRIVATE
    DeviceManagement
)

target_compile_options(DeviceManagementTest PRIVATE
    -UNDEBUG
)

enable_testing()

add_test(
    NAME DeviceManagementTest
    COMMAND DeviceManagementTest
)
