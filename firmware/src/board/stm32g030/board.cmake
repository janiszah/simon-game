# Setup Toolchain
set(CMAKE_TOOLCHAIN_FILE ${CMAKE_SOURCE_DIR}/cmake/armgcc.cmake)

set(BOARD stm32g030)

# Set MCU
set(MCU STM32G030F6)

# Include PY32 HAL
include(stm32hal)
use_STM32hal(G0 ${CMAKE_CURRENT_LIST_DIR})


# Create Board Library
add_library(board INTERFACE)

target_sources(board INTERFACE
  ${CMAKE_CURRENT_LIST_DIR}/board.c
  ${CMAKE_CURRENT_LIST_DIR}/startup_stm32g030xx.s
  ${CMAKE_CURRENT_LIST_DIR}/stm32g0xx_hal_msp.c
  ${CMAKE_CURRENT_LIST_DIR}/stm32g0xx_it.c
  ${CMAKE_CURRENT_LIST_DIR}/system_stm32g0xx.c
  )

target_include_directories(board INTERFACE
  ${CMAKE_CURRENT_LIST_DIR}
  )

target_link_libraries(board INTERFACE
  stm32hal_g0
  )

# Linker Script
target_link_options(board INTERFACE
  -T${CMAKE_CURRENT_LIST_DIR}/STM32G030F6Px_FLASH.ld)