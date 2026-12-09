cmake_minimum_required(VERSION 3.16)

project(SecurityNotification LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 98)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# Independent module dependencies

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

# Security library

add_library(SecurityNotification STATIC
    Alarm.cpp
    Observer.cpp
    Notification.cpp
    TimedInput.cpp
    SecuritySystem.cpp
    EmergencyHandler.cpp
    DetectionSystem.cpp
)

target_include_directories(SecurityNotification PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}
)

target_link_libraries(SecurityNotification PUBLIC
    DeviceManagement
    DeviceConfiguration
)

target_compile_options(SecurityNotification PRIVATE
    -Wall
    -Wextra
    -pedantic
)

enable_testing()

# Automated tests

foreach(test_target
    SingletonTest
    ObserverTest
    NotificationTest
    SecuritySystemTest
    DetectionSystemTest
)
    add_executable(${test_target}
        ../tests/${test_target}.cpp
    )

    target_link_libraries(${test_target} PRIVATE
        SecurityNotification
    )

    target_compile_options(${test_target} PRIVATE
        -UNDEBUG
    )

    add_test(
        NAME ${test_target}
        COMMAND ${test_target}
    )
endforeach()

# Interactive manual tests

foreach(test_target
    TimedInputTest
    EmergencyHandlerTest
)
    add_executable(${test_target}
        ../tests/${test_target}.cpp
    )

    target_link_libraries(${test_target} PRIVATE
        SecurityNotification
    )

    target_compile_options(${test_target} PRIVATE
        -UNDEBUG
    )
endforeach()
