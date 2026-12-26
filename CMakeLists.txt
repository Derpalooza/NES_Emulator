cmake_minimum_required(VERSION 3.16)
project(nes_emulator LANGUAGES C)

set(CMAKE_C_STANDARD 11)
set(CMAKE_C_STANDARD_REQUIRED ON)
set(CMAKE_C_EXTENSIONS OFF)

option(NES_BUILD_TESTS "Build unit tests" ON)

file(GLOB_RECURSE NES_CORE_SOURCES CONFIGURE_DEPENDS
  "${CMAKE_CURRENT_SOURCE_DIR}/src/*.c"
)
list(REMOVE_ITEM NES_CORE_SOURCES
  "${CMAKE_CURRENT_SOURCE_DIR}/src/main.c"
)

add_library(nes_core STATIC ${NES_CORE_SOURCES})

target_include_directories(nes_core PUBLIC
  src
  src/common
  src/bus
  src/cpu
  src/memory
  src/cartridge
  src/cartridge/mapper
)

target_compile_options(nes_core PUBLIC -Wall -g)

add_executable(nes src/main.c)
target_link_libraries(nes PRIVATE nes_core)

if(NES_BUILD_TESTS)
  enable_testing()
  add_subdirectory(test)
endif()
