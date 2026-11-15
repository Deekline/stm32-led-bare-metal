cmake_minimum_required(VERSION 3.20)
project(embedded-firmware C ASM)

if(CMAKE_CROSSCOMPILING)
    # Building the actual firmware (needs -DCMAKE_TOOLCHAIN_FILE=cmake/arm-none-eabi.cmake).
    add_subdirectory(src)
else()
    # Native build: host-side unit tests only, no hardware involved.
    enable_testing()
    add_subdirectory(tests)
endif()
