cmake_minimum_required(VERSION 3.22)

set(MODM_GENERATED_DIR "${CMAKE_CURRENT_LIST_DIR}/generated" CACHE PATH "Generated modm project")
set(MODM_INCLUDE "${MODM_GENERATED_DIR}/modm/src")
if(NOT EXISTS "${MODM_INCLUDE}/modm/platform/gpio/pins.hpp")
  message(FATAL_ERROR "modm GPIO headers missing. Run bash MODM/generate.sh first.")
endif()

set(COMMON_DIR "${CMAKE_CURRENT_LIST_DIR}/../CPPCTHAL")
set(CMSIS_DIR "${CMAKE_CURRENT_LIST_DIR}/../CubeMXHAL/Drivers/CMSIS")
set(MODM_INCLUDES
  "${CMAKE_CURRENT_LIST_DIR}"
  "${MODM_INCLUDE}"
  "${CMSIS_DIR}/Include"
  "${CMSIS_DIR}/Device/ST/STM32L4xx/Include"
)
set(MODM_COMMON
  "${COMMON_DIR}/Src/syscall.c"
  "${COMMON_DIR}/Src/sysmem.c"
)
set(MODM_STARTUP "${COMMON_DIR}/Src/startup_stm32l433xx.S")
set(MODM_LINKER "${COMMON_DIR}/stm32l433xc_flash.ld")

cthal_add_firmware(MODM
  MODE STM32CUBE
  MAIN_SOURCE "${CMAKE_CURRENT_LIST_DIR}/Src/main.cpp"
  STARTUP_SOURCE "${MODM_STARTUP}"
  LINKER_SCRIPT "${MODM_LINKER}"
  CXX_STANDARD 23
  SOURCES ${MODM_COMMON}
  INCLUDE_DIRS ${MODM_INCLUDES}
)
cthal_add_benchmarks(
  TARGET_PREFIX modm
  SOURCE_BASENAME modm.cpp
  STARTUP_SOURCE "${MODM_STARTUP}"
  LINKER_SCRIPT "${MODM_LINKER}"
  CXX_STANDARD 23
  SOURCES ${MODM_COMMON}
  INCLUDE_DIRS ${MODM_INCLUDES}
)
