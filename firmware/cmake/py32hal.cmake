include_guard(GLOBAL)

set(lib_path "${3RD_PARTY_DIR}" CACHE INTERNAL "")

function(use_py32hal FAMILY DEVICE hal_conf_path)

  message("Generating PY32 HAL library...")

  # Lower case familiy name
  string(TOLOWER ${FAMILY} FAMILY_L)
  string(TOLOWER ${DEVICE} DEVICE_L)

  set(lib_path "${lib_path}/${DEVICE_L}")

  # HAL Drivers for familiy
  set(py32f002b_hal_drivers
    adc comp cortex crc exti
    flash gpio i2c iwdg lptim
    pwr rcc spi tim uart usart
    rcc_ex tim_ex
  )

  # LL Drivers for familiy
  set(py32f002b_ll_drivers
    adc comp crc exti gpio
    i2c lptim pwr rcc spi
    tim usart utils
  )

  # Get Paths
  set(hal_path "${lib_path}/${DEVICE}_HAL_Driver")
  set(cmsis_path "${lib_path}/CMSIS")
  set(cmsis_device_path "${cmsis_path}/Device/${FAMILY}")

  # --- Collect sources ---
  set(py32hal_src "${hal_path}/Src/${DEVICE_L}_hal.c")

  if(NOT DEFINED ${DEVICE_L}_hal_drivers OR NOT DEFINED ${DEVICE_L}_ll_drivers)
    message(FATAL_ERROR "Drivers for ${FAMILY} not defined")
  endif()

  # Collect HAL Drivers
  foreach(driver ${${DEVICE_L}_hal_drivers})
    list(APPEND py32hal_src "${hal_path}/Src/${DEVICE_L}_hal_${driver}.c")
  endforeach()

  # Collect LL Drivers
  foreach(driver ${${DEVICE_L}_ll_drivers})
    list(APPEND py32hal_src "${hal_path}/Src/${DEVICE_L}_ll_${driver}.c")
  endforeach()


  # --- Collect include paths ---
  set(py32hal_inc
    # HAL
    ${hal_path}/Inc

    # CMSIS
    ${cmsis_path}/Include
    ${cmsis_device_path}/Include

    # HAL Configuration file path
    ${hal_conf_path}
    )

  # --- Create Library ---
  set(hal_lib "py32hal_${FAMILY_L}")
  add_library(${hal_lib} STATIC ${py32hal_src})
  target_include_directories(${hal_lib} PUBLIC ${py32hal_inc})

endfunction()
