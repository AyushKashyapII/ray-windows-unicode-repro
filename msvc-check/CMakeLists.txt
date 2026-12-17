cmake_minimum_required(VERSION 3.20)
project(ray_windows_utf8_check CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

if(NOT RAY_SRC)
  message(FATAL_ERROR "Pass -DRAY_SRC=<path to ray checkout>/src")
endif()

include(FetchContent)
FetchContent_Declare(
  googletest
  URL https://github.com/google/googletest/archive/refs/tags/v1.15.2.zip)
set(gtest_force_shared_crt ON CACHE BOOL "" FORCE)
FetchContent_MakeAvailable(googletest)

# The stub dir comes first so "ray/util/logging.h" resolves to the stub.
set(INCLUDES ${CMAKE_CURRENT_SOURCE_DIR}/stub ${RAY_SRC})
# Same flags Ray's Windows build uses for these files (see .bazelrc and bazel/ray.bzl).
set(FLAGS /utf-8 /W4 -DWIN32_LEAN_AND_MEAN)

add_library(windows_utf8 STATIC ${RAY_SRC}/ray/util/windows_utf8.cc)
target_include_directories(windows_utf8 PUBLIC ${INCLUDES})
target_compile_options(windows_utf8 PUBLIC ${FLAGS})
target_link_libraries(windows_utf8 PUBLIC shell32)

add_executable(windows_utf8_test ${RAY_SRC}/ray/util/tests/windows_utf8_test.cc)
target_link_libraries(windows_utf8_test PRIVATE windows_utf8 GTest::gtest_main)

add_executable(argv_check argv_check.cc)
target_link_libraries(argv_check PRIVATE windows_utf8)
