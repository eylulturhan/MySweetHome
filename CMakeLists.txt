cmake_minimum_required(VERSION 3.16)

project(MySweetHome LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 98)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

enable_testing()

add_subdirectory(devices)
add_subdirectory(configuration)
add_subdirectory(modes)
add_subdirectory(security)

add_executable(MySweetHome
    main.cpp
    core/Logger.cpp
    core/SmartHome.cpp
    core/Menu.cpp
)

target_link_libraries(MySweetHome PRIVATE
    DeviceManagement
    DeviceConfiguration
    ModeStateManagement
    SecurityNotification
)

target_compile_options(MySweetHome PRIVATE
    -Wall
    -Wextra
    -pedantic
)
