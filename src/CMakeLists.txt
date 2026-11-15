add_executable(firmware.elf main.c syscalls.c)
target_compile_options(firmware.elf PRIVATE -O0 -g)

add_custom_command(TARGET firmware.elf POST_BUILD
    COMMAND ${CMAKE_SIZE} firmware.elf
    COMMAND ${CMAKE_OBJCOPY} -O ihex firmware.elf firmware.hex
    COMMENT "Size report + .hex for flashing"
)
