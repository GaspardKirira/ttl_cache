cmake_minimum_required(VERSION 3.20)
project(ttl_cache LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_library(ttl_cache INTERFACE)
add_library(ttl_cache::ttl_cache ALIAS ttl_cache)

target_include_directories(ttl_cache INTERFACE
  $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
  $<INSTALL_INTERFACE:include>
)

if (MSVC)
  target_compile_options(ttl_cache INTERFACE /W4 /permissive-)
else()
  target_compile_options(ttl_cache INTERFACE -Wall -Wextra -Wpedantic)
endif()

include(CTest)
enable_testing()

add_executable(ttl_cache_basic_test tests/test_basic.cpp)
target_link_libraries(ttl_cache_basic_test PRIVATE ttl_cache::ttl_cache)
add_test(NAME ttl_cache.basic COMMAND ttl_cache_basic_test)
