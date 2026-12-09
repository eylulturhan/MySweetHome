cmake_minimum_required(VERSION 3.16)

project(DeviceConfiguration LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 98)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# Load Device Management when built independently
if(NOT TARGET DeviceManagement)
    add_subdirectory(
        ../devices
        ${CMAKE_CURRENT_BINARY_DIR}/devices
    )
endif()

add_library(DeviceConfiguration STATIC
    SmokeDetector.cpp
    GasDetector.cpp
    DetectorFactory.cpp
    DeviceCloner.cpp
    ChineseLight.cpp
    LightAdapter.cpp
)

target_include_directories(DeviceConfiguration PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}
)

target_link_libraries(DeviceConfiguration PUBLIC
    DeviceManagement
)

target_compile_options(DeviceConfiguration PRIVATE
    -Wall
    -Wextra
    -pedantic
)

enable_testing()

add_executable(DetectorFactoryTest
    ../tests/DetectorFactoryTest.cpp
)

add_executable(PrototypeTest
    ../tests/PrototypeTest.cpp
)

add_executable(AdapterTest
    ../tests/AdapterTest.cpp
)

foreach(test_target
    DetectorFactoryTest
    PrototypeTest
    AdapterTest
)
    target_link_libraries(${test_target} PRIVATE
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
