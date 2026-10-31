set(target "simon-game")

include(board/${BOARD}/board.cmake)

set(src
  main.c
  game.c
  syscalls.c
  )

set(inc
  ${CMAKE_CURRENT_LIST_DIR}
  )


add_executable(${target} ${src})
target_include_directories(${target} PRIVATE ${inc})

target_link_libraries(${target} PRIVATE
  -Wl,--start-group
  m
  c
  gcc
  nosys
  board
  -Wl,--end-group
  )

#if debug
# if(${DEBUG} GREATER 0)
  # Use Segger RTT
  include(segger_rtt)
  use_SeggerRTT()

  target_compile_definitions(${target} PUBLIC DBG_LOG_CFG=${DEBUG})
  target_link_libraries(${target} PRIVATE segger_rtt)

# endif()


set_target_properties(${target} PROPERTIES OUTPUT_NAME ${target}.elf)




# Create hex file
add_custom_command(TARGET ${target}
    POST_BUILD
    COMMAND ${TOOLCHAIN_PREFIX}-objcopy -O ihex ${target}.elf ${target}.hex
    COMMAND ${TOOLCHAIN_PREFIX}-objcopy -O binary ${target}.elf ${target}.bin
    )


# Load Firmware
add_custom_target(load
  COMMAND openocd -f interface/stlink.cfg -f target/stm32g0x.cfg -c 'program ${CMAKE_CURRENT_BINARY_DIR}/${target}.elf verify reset exit'
  COMMENT "Loading firmware..."
  USES_TERMINAL
)

# Load Firmware
add_custom_target(load_py32
  COMMAND pyocd flash --pack ${3RD_PARTY_DIR}/py32f002b/Puya.PY32F0xx_DFP.1.2.2.pack -t py32f002bx5 ${CMAKE_CURRENT_BINARY_DIR}/${target}.elf
  COMMENT "Loading firmware..."
  USES_TERMINAL
)

# Show largest Flash/RAM entities
add_custom_target(size
  COMMAND arm-none-eabi-nm --print-size --size-sort --radix=d ${CMAKE_CURRENT_BINARY_DIR}/${target}.elf | tail -30
  COMMENT "Flash/RAM entity sizes:"
)

# Run RTT Monitor function
add_custom_target(mon
  COMMAND ${CMAKE_SOURCE_DIR}/scripts/monitor_rtt.sh 
  COMMENT "Running RTT Monitor..."
  USES_TERMINAL
)