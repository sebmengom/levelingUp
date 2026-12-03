cmake_minimum_required(VERSION 3.13...3.27)

set(PICO_BOARD pico_w)

set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

add_compile_options(-fno-exceptions -fno-rtti)

include(pico_sdk_import.cmake)

project(lvl4 C CXX ASM)

pico_sdk_init()

add_executable(lvl4 main.cpp ${CMAKE_CURRENT_SOURCE_DIR}/../board.cpp)

target_include_directories(lvl4 PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/..)

target_link_libraries(lvl4 pico_stdlib hardware_adc)

pico_enable_stdio_usb(lvl4 1)

pico_enable_stdio_uart(lvl4 0)

pico_add_extra_outputs(lvl4)

add_custom_target(flash COMMAND cp $<TARGET_FILE_DIR:lvl4>/lvl3.uf2 /Volumes/RPI-RP2/ DEPENDS lvl3 COMMENT "Flashing lvl3")
