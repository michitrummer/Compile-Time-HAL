cmake_minimum_required(VERSION 3.22)

set(CMAKE_TRY_COMPILE_TARGET_TYPE STATIC_LIBRARY)
project(CompileTimeHAL LANGUAGES C CXX ASM)

set(CMAKE_C_STANDARD 11)
set(CMAKE_C_STANDARD_REQUIRED ON)
set(CMAKE_C_EXTENSIONS ON)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

include(cmake/CompileTimeHal.cmake)
cthal_validate_toolchain()

add_subdirectory(CHAL)
add_subdirectory(CPPHAL)
add_subdirectory(CPPCTHAL)
add_subdirectory(CPPCTHAL23)
add_subdirectory(CubeMXHAL)
add_subdirectory(CubeMXLL)
add_subdirectory(NoHAL)

option(CTHAL_ENABLE_MODM "Build the generated modm GPIO comparison" OFF)
if(CTHAL_ENABLE_MODM)
  add_subdirectory(MODM)
  message(STATUS "Configured 8 firmware targets and 16 benchmark targets.")
else()
  message(STATUS "Configured 7 firmware targets and 14 benchmark targets (modm disabled).")
endif()
