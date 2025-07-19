set(TEST_NAME test_strong_alias)

add_executable(${TEST_NAME} test_strong_alias.cpp)
target_include_directories(${TEST_NAME} PRIVATE ${CMAKE_SOURCE_DIR}/src)
target_compile_features(${TEST_NAME} PRIVATE cxx_std_20)
target_compile_options(${TEST_NAME} PRIVATE ${COMMON_FLAGS})
target_link_libraries(${TEST_NAME} PRIVATE ${COMMON_LIBS} gtest gtest_main)
add_test(NAME Aliases COMMAND ${TEST_NAME})

