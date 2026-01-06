cmake_minimum_required(VERSION 3.13)

# Pull in SDK (must be before project)
include(pico_sdk_import.cmake)

project(pokemon_editor C CXX ASM)
set(CMAKE_C_STANDARD 11)
set(CMAKE_CXX_STANDARD 17)

# Initialize the Pico SDK
pico_sdk_init()

add_executable(pokemon_editor
    src/main.c
    src/gameboy_link.c
    src/pokemon_data.c
    src/usb_comm.c
)

target_include_directories(pokemon_editor PRIVATE
    ${CMAKE_CURRENT_LIST_DIR}/include
)

# Enable USB output, disable UART output
pico_enable_stdio_usb(pokemon_editor 1)
pico_enable_stdio_uart(pokemon_editor 0)

# Link libraries
target_link_libraries(pokemon_editor
    pico_stdlib
    pico_unique_id
    hardware_pio
    hardware_dma
    tinyusb_device
    tinyusb_board
)

# Create map/bin/hex/uf2 files
pico_add_extra_outputs(pokemon_editor)
