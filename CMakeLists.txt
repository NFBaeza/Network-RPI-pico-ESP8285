cmake_minimum_required(VERSION 3.13)

set(CMAKE_C_STANDARD 11)
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

# == DO NOT EDIT THE FOLLOWING LINES for the Raspberry Pi Pico VS Code Extension to work ==
if(WIN32)
    set(USERHOME $ENV{USERPROFILE})
else()
    set(USERHOME $ENV{HOME})
endif()
set(sdkVersion 2.2.0)
set(toolchainVersion 14_2_Rel1)
set(picotoolVersion 2.2.0-a4)
set(picoVscode ${USERHOME}/.pico-sdk/cmake/pico-vscode.cmake)
if (EXISTS ${picoVscode})
    include(${picoVscode})
endif()
# ====================================================================================
set(PICO_BOARD pico_w CACHE STRING "Board type")

include(pico_sdk_import.cmake)

project(Network-RPI-PICO-ESP8285 C CXX ASM)

set(PICO_CXX_ENABLE_EXCEPTIONS 1)

pico_sdk_init()

# ── Library target (usable by other projects via add_subdirectory) ──────────
add_library(network_rpi_pico_esp8285 STATIC
    src/ESP8285.cpp
    src/MQTT.cpp
)

target_include_directories(network_rpi_pico_esp8285 PUBLIC
    ${CMAKE_CURRENT_LIST_DIR}/include
)

target_link_libraries(network_rpi_pico_esp8285 PUBLIC
    pico_stdlib
    hardware_uart
)

# ── Test / example executable (only built when this is the top-level project) ─
if(CMAKE_PROJECT_NAME STREQUAL PROJECT_NAME)
    add_executable(Network-RPI-PICO-ESP8285 main.cpp)

    pico_set_program_name(Network-RPI-PICO-ESP8285 "Network-RPI-PICO-ESP8285")
    pico_set_program_version(Network-RPI-PICO-ESP8285 "0.1")

    pico_enable_stdio_uart(Network-RPI-PICO-ESP8285 0)
    pico_enable_stdio_usb(Network-RPI-PICO-ESP8285 1)

    target_link_libraries(Network-RPI-PICO-ESP8285 PRIVATE
        network_rpi_pico_esp8285
    )

    pico_add_extra_outputs(Network-RPI-PICO-ESP8285)
endif()
