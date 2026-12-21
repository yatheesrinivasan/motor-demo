cmake_minimum_required(VERSION 3.25)

# Production code is C only; C++ is enabled just for the unit tests (see below).
project(motor_demo VERSION 0.1.0 DESCRIPTION "Golden Path sample component" LANGUAGES C)

option(MOTOR_DEMO_BUILD_TESTS "Build the unit tests" ${PROJECT_IS_TOP_LEVEL})
option(MOTOR_DEMO_WARNINGS_AS_ERRORS "Treat compiler warnings as errors" OFF)

add_library(motor_demo STATIC src/motor_demo.c)
add_library(motor_demo::motor_demo ALIAS motor_demo)
target_include_directories(motor_demo PUBLIC $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>)
target_compile_features(motor_demo PUBLIC c_std_11)
set_target_properties(motor_demo PROPERTIES C_EXTENSIONS OFF)
target_compile_options(motor_demo PRIVATE
  $<$<C_COMPILER_ID:GNU,Clang>:-Wall -Wextra -Wpedantic -Wconversion -Wshadow>
  $<$<BOOL:${MOTOR_DEMO_WARNINGS_AS_ERRORS}>:-Werror>
)

if(MOTOR_DEMO_BUILD_TESTS)
  enable_language(CXX)
  enable_testing()
  add_subdirectory(tests)
endif()
