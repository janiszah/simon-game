# Setup Toolchain
set(CMAKE_TOOLCHAIN_FILE ${CMAKE_SOURCE_DIR}/cmake/armgcc.cmake)

set(BOARD py32f002)

# Set MCU PY32F002BD15S6TU
set(MCU PY32F002Bx5)
include(py32f002b)

# Include PY32 HAL
include(py32hal)
use_py32hal(PY32F0xx PY32F002B ${CMAKE_CURRENT_LIST_DIR})


# Create Board Library
add_library(board INTERFACE)

target_sources(board INTERFACE
  ${CMAKE_CURRENT_LIST_DIR}/board.c
  ${CMAKE_CURRENT_LIST_DIR}/startup_py32f002bxx.s
  ${CMAKE_CURRENT_LIST_DIR}/system_py32f002b.c
  ${CMAKE_CURRENT_LIST_DIR}/py32f002b_it.c
  ${CMAKE_CURRENT_LIST_DIR}/py32f002b_hal_msp.c
  )

target_include_directories(board INTERFACE
  ${CMAKE_CURRENT_LIST_DIR}
  )

target_link_libraries(board INTERFACE
  py32hal_py32f0xx
  )

# Linker Script
target_link_options(board INTERFACE
  -T${CMAKE_CURRENT_LIST_DIR}/py32f002bx5.ld)