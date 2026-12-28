cmake_minimum_required(VERSION 3.20)
project(embedded-firmware C ASM)

# compile_commands.json for clangd (editor uses the exact same flags as the build)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

if(CMAKE_CROSSCOMPILING)
    # Building the actual firmware (needs -DCMAKE_TOOLCHAIN_FILE=cmake/arm-none-eabi.cmake).
    add_subdirectory(src)
else()
    # Native build: host-side unit tests only, no hardware involved.
    enable_testing()
    add_subdirectory(tests)
endif()
