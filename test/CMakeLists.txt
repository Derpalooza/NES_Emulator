add_library(unity STATIC unity/unity.c)
target_include_directories(unity PUBLIC unity)

file(GLOB TEST_SOURCES CONFIGURE_DEPENDS
  "${CMAKE_CURRENT_SOURCE_DIR}/*_test.c"
)

set(TEST_TARGETS "")

foreach(test_source IN LISTS TEST_SOURCES)
  get_filename_component(test_name "${test_source}" NAME_WE)

  add_executable(${test_name} ${test_source})
  target_link_libraries(${test_name} PRIVATE nes_core unity)
  add_test(NAME ${test_name} COMMAND ${test_name})

  list(APPEND TEST_TARGETS ${test_name})
endforeach()

add_custom_target(unit_tests DEPENDS ${TEST_TARGETS})
