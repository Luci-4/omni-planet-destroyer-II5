cmake_minimum_required(VERSION 3.10)

set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

project(OmniGame VERSION 0.1 LANGUAGES C CXX)
enable_testing()

list(APPEND CMAKE_MODULE_PATH "${CMAKE_CURRENT_SOURCE_DIR}/cmake")
include(fetch_dependencies)
include(add_source)
include(define_test)

fetch_dependencies()

set(COMMON_LIBS raylib box2d spdlog)
set(COMMON_FLAGS -Wall -Wextra -Og -ggdb3)

add_subdirectory(src)

get_property(SOURCE_LIST GLOBAL PROPERTY GLOBAL_SOURCES)
message("Sources = ${SOURCE_LIST}")
set(EXEC_NAME game)
add_executable(${EXEC_NAME} ${SOURCE_LIST})
target_include_directories(${EXEC_NAME} PRIVATE src)
target_compile_features(${EXEC_NAME} PRIVATE cxx_std_20)
target_compile_options(${EXEC_NAME} PRIVATE ${COMMON_FLAGS})
target_link_libraries(${EXEC_NAME} PRIVATE ${COMMON_LIBS})

