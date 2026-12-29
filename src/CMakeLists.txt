add_executable(firmware.elf main.c startup.c clock/clock.c gpio/gpio.c util/register_utils.c timer/timer.c exti/exti.c debounce/debounce.c relay/relay.c adc/adc.c i2c/i2c.c)
target_compile_options(firmware.elf PRIVATE -O0 -g)
target_include_directories(firmware.elf PRIVATE ${PROJECT_SOURCE_DIR}/include)

# We provide our own entry path (startup.c's Reset_Handler calls main()
# directly), so we don't need the C library's default startup sequence -
# which is also what made the earlier _exit stub unnecessary: nothing
# reaches that code anymore.
target_link_options(firmware.elf PRIVATE
    -T${CMAKE_CURRENT_SOURCE_DIR}/../cmake/stm32f446re.ld
    -nostartfiles
)

add_custom_command(TARGET firmware.elf POST_BUILD
    COMMAND ${CMAKE_SIZE} firmware.elf
    COMMAND ${CMAKE_OBJCOPY} -O ihex firmware.elf firmware.hex
    COMMAND ${CMAKE_OBJCOPY} -O binary firmware.elf firmware.bin
    COMMENT "Size report + .hex/.bin for flashing"
)
