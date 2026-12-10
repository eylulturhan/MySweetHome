cmake_minimum_required(VERSION 3.16)

project(CoreIntegration LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 98)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

enable_testing()

if(NOT TARGET DeviceManagement)
    add_subdirectory(
        ../devices
        ${CMAKE_CURRENT_BINARY_DIR}/devices
    )
endif()

if(NOT TARGET DeviceConfiguration)
    add_subdirectory(
        ../configuration
        ${CMAKE_CURRENT_BINARY_DIR}/configuration
    )
endif()

if(NOT TARGET ModeStateManagement)
    add_subdirectory(
        ../modes
        ${CMAKE_CURRENT_BINARY_DIR}/modes
    )
endif()

if(NOT TARGET SecurityNotification)
    add_subdirectory(
        ../security
        ${CMAKE_CURRENT_BINARY_DIR}/security
    )
endif()

# Core library

add_library(CoreIntegration STATIC
    Logger.cpp
    SmartHome.cpp
    Menu.cpp
)

target_include_directories(CoreIntegration PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}
    ${CMAKE_CURRENT_SOURCE_DIR}/..
)

target_link_libraries(CoreIntegration PUBLIC
    DeviceManagement
    DeviceConfiguration
    ModeStateManagement
    SecurityNotification
)

target_compile_options(CoreIntegration PRIVATE
    -Wall
    -Wextra
    -pedantic
)

# Main application

add_executable(MySweetHome
    ../main.cpp
)

target_link_libraries(MySweetHome PRIVATE
    CoreIntegration
)

target_compile_options(MySweetHome PRIVATE
    -Wall
    -Wextra
    -pedantic
)

# Logger test

add_executable(LoggerTest
    ../tests/LoggerTest.cpp
)

target_link_libraries(LoggerTest PRIVATE
    CoreIntegration
)

target_compile_options(LoggerTest PRIVATE
    -UNDEBUG
)

add_test(
    NAME LoggerTest
    COMMAND LoggerTest
)

# Facade integration test

add_executable(FacadeIntegrationTest
    ../tests/FacadeIntegrationTest.cpp
)

target_link_libraries(FacadeIntegrationTest PRIVATE
    CoreIntegration
)

target_compile_options(FacadeIntegrationTest PRIVATE
    -UNDEBUG
)

add_test(
    NAME FacadeIntegrationTest
    COMMAND FacadeIntegrationTest
)
