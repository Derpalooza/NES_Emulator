cmake_minimum_required(VERSION 3.16)
project(nes_emulator LANGUAGES C)

set(CMAKE_C_STANDARD 11)
set(CMAKE_C_STANDARD_REQUIRED ON)
set(CMAKE_C_EXTENSIONS OFF)

file(GLOB_RECURSE NES_SOURCES CONFIGURE_DEPENDS
  "${CMAKE_CURRENT_SOURCE_DIR}/src/*.c"
)

add_executable(nes ${NES_SOURCES})

target_include_directories(nes PRIVATE
  src
  src/common
  src/bus
  src/cpu
  src/memory
  src/cartridge
  src/cartridge/mapper
)

target_compile_options(nes PRIVATE -Wall -g)
