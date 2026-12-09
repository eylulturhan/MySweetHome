cmake_minimum_required(VERSION 3.16)

project(ModeStateManagement LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 98)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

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

add_library(ModeStateManagement STATIC
    HomeModes.cpp
    ModeManager.cpp
    StateHistory.cpp
    StateManager.cpp
)

target_include_directories(ModeStateManagement PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}
)

target_link_libraries(ModeStateManagement PUBLIC
    DeviceManagement
)

target_compile_options(ModeStateManagement PRIVATE
    -Wall
    -Wextra
    -pedantic
)

enable_testing()

add_executable(ModeManagementTest
    ../tests/ModeManagementTest.cpp
)

add_executable(StateManagementTest
    ../tests/StateManagementTest.cpp
)

foreach(test_target
    ModeManagementTest
    StateManagementTest
)
    target_link_libraries(${test_target} PRIVATE
        ModeStateManagement
        DeviceConfiguration
    )

    target_compile_options(${test_target} PRIVATE
        -UNDEBUG
    )

    add_test(
        NAME ${test_target}
        COMMAND ${test_target}
    )
endforeach()
