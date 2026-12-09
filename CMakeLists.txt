cmake_minimum_required(VERSION 3.16)

project(MySweetHome LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 98)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_executable(MySweetHome
    main.cpp
    devices/Device.cpp
    devices/Light.cpp
    devices/Camera.cpp
    devices/TV.cpp
)

target_compile_options(MySweetHome PRIVATE
    -Wall
    -Wextra
    -pedantic
)
