cmake_minimum_required(VERSION 3.16)
project(SeamCarver LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# Timings only mean something in Release, so make it the default.
if(NOT CMAKE_BUILD_TYPE AND NOT CMAKE_CONFIGURATION_TYPES)
  set(CMAKE_BUILD_TYPE Release)
endif()

add_library(seamcarver_lib src/image.cpp src/energy.cpp src/seam.cpp src/carver.cpp)
target_include_directories(seamcarver_lib PUBLIC include)
# SYSTEM hides warnings from code that isn't ours.
target_include_directories(seamcarver_lib SYSTEM PRIVATE third_party)
if(MSVC)
  target_compile_options(seamcarver_lib PRIVATE /W4)
  target_compile_definitions(seamcarver_lib PRIVATE _CRT_SECURE_NO_WARNINGS)
else()
  target_compile_options(seamcarver_lib PRIVATE -Wall -Wextra)
endif()

if(EMSCRIPTEN)
  # Browser build: makes seamcarver.js and seamcarver.wasm inside web/
  add_executable(seamcarver_web web/bindings.cpp)
  target_link_libraries(seamcarver_web PRIVATE seamcarver_lib)
  set_target_properties(seamcarver_web PROPERTIES
    OUTPUT_NAME seamcarver
    RUNTIME_OUTPUT_DIRECTORY ${CMAKE_SOURCE_DIR}/web)
  target_link_options(seamcarver_web PRIVATE
    -sMODULARIZE=1 -sEXPORT_NAME=createSeamCarver -sALLOW_MEMORY_GROWTH=1 -sENVIRONMENT=web)
else()
  add_executable(seamcarver src/main.cpp)
  target_link_libraries(seamcarver PRIVATE seamcarver_lib)

  enable_testing()
  add_executable(seam_tests tests/test_main.cpp tests/test_image.cpp tests/test_energy.cpp tests/test_seam.cpp tests/test_carver.cpp)
  target_include_directories(seam_tests SYSTEM PRIVATE third_party)
  target_link_libraries(seam_tests PRIVATE seamcarver_lib)
  add_test(NAME seam_tests COMMAND seam_tests)
endif()
