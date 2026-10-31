cmake_minimum_required(VERSION 3.13)

set(3RD_PARTY_DIR ${CMAKE_SOURCE_DIR}/3rd_party)

list(APPEND CMAKE_MODULE_PATH 
  ${CMAKE_SOURCE_DIR}/cmake
  ${3RD_PARTY_DIR})


set(CMAKE_TOOLCHAIN_FILE "cmake/armgcc.cmake")

# ENABLE ASM
ENABLE_LANGUAGE(ASM)

# Start Project
project(SimonGame)

include(flags)

# Add subdirectories
add_subdirectory(src)