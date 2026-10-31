# FindARMGCC.cmake
#
# Finds the ARM GCC toolchain
#
# This will define:
#   ARM_GCC_FOUND         - True if ARM GCC was found
#   ARM_GCC_DIR          - Directory where ARM GCC is installed
#   ARM_GCC_VERSION      - ARM GCC version string (if detected)

find_program(ARM_GCC_EXECUTABLE 
  NAMES arm-none-eabi-gcc
  HINTS ENV ARM_GCC_PATH
  )

if (ARM_GCC_EXECUTABLE)
  get_filename_component(ARM_GCC_DIR ${ARM_GCC_EXECUTABLE} DIRECTORY)

  # Go up one level to get the root directory
  get_filename_component(ARM_GCC_DIR ${ARM_GCC_DIR} DIRECTORY)
  
  execute_process(
    COMMAND ${ARM_GCC_EXECUTABLE} --version
    OUTPUT_VARIABLE ARM_GCC_VERSION_OUTPUT
    ERROR_VARIABLE ARM_GCC_VERSION_ERROR
    # ERROR_QUIET
    RESULT_VARIABLE ARM_GCC_RESULT
    OUTPUT_STRIP_TRAILING_WHITESPACE
    ERROR_STRIP_TRAILING_WHITESPACE
  )

  # Combine output and error streams
  set(ARM_GCC_VERSION_COMBINED "${ARM_GCC_VERSION_OUTPUT}\n${ARM_GCC_VERSION_ERROR}")

  string(REGEX MATCH "[0-9]+\\.[0-9]+(\\.[0-9]+)?" ARM_GCC_VERSION "${ARM_GCC_VERSION_COMBINED}")
  set(ARM_GCC_FOUND TRUE)
else()
  set(ARM_GCC_FOUND FALSE)
endif()

include(FindPackageHandleStandardArgs)
find_package_handle_standard_args(ARMGCC
  REQUIRED_VARS ARM_GCC_EXECUTABLE
  VERSION_VAR ARM_GCC_VERSION
)