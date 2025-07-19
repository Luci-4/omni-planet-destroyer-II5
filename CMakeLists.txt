cmake_minimum_required(VERSION 3.10)

set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

project(OmniGame VERSION 0.1 LANGUAGES C CXX)
enable_testing()
set(EXEC_NAME game)

include(FetchContent)

FetchContent_Declare(
    raylib
    GIT_REPOSITORY https://github.com/raysan5/raylib.git
    GIT_TAG 5.5
)

FetchContent_Declare(
  box2d
  GIT_REPOSITORY https://github.com/erincatto/box2d.git
  GIT_TAG        v3.1.1
)

FetchContent_Declare(
  spdlog
  GIT_REPOSITORY https://github.com/gabime/spdlog.git
  GIT_TAG        v1.15.3
)

FetchContent_Declare(
  gtest
  GIT_REPOSITORY https://github.com/google/googletest.git
  GIT_TAG        v1.17.0
)

FetchContent_MakeAvailable(raylib)
FetchContent_MakeAvailable(box2d)
FetchContent_MakeAvailable(spdlog)
FetchContent_MakeAvailable(gtest)

set(BUILD_EXAMPLES OFF CACHE BOOL "" FORCE)
set(BUILD_GAMES    OFF CACHE BOOL "" FORCE)

set(COMMON_LIBS raylib box2d spdlog)
set(COMMON_FLAGS -Wall -Wextra -Og -ggdb3)

add_subdirectory(src)

add_executable(${EXEC_NAME}
    src/main.cpp
    src/world.cpp
)
target_include_directories(${EXEC_NAME} PRIVATE src)
target_compile_features(${EXEC_NAME} PRIVATE cxx_std_20)
target_compile_options(${EXEC_NAME} PRIVATE ${COMMON_FLAGS})
target_link_libraries(${EXEC_NAME} PRIVATE ${COMMON_LIBS})

