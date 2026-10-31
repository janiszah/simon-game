if(NOT DEFINED MCU)
  message(FATAL_ERROR "MCU not defined!")
endif()

set(compiler_flags " \
  -DUSE_HAL_DRIVER \
  -D${MCU} \
  -mcpu=cortex-m0plus \
  -fdata-sections \
  -ffunction-sections \
  -mthumb \
  -Wall \
  ")
  

set(linker_flags " \
  -mcpu=cortex-m0plus \
  -Wall \
  -Wextra \
  -lnosys \
  -lm \
  --specs=nano.specs \
  -mthumb \
  -Wl,--gc-sections \
  -Wl,-Map=output.map \
  -Wl,--cref \
  -Wl,--print-memory-usage \
  -Wl,--no-warn-rwx-segments \
  ")


set(CMAKE_C_FLAGS ${compiler_flags})
set(CMAKE_EXE_LINKER_FLAGS ${linker_flags})