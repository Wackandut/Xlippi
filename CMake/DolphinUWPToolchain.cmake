# Slippi UWP toolchain
# Target: Windows Store / UWP, x64

set(CMAKE_SYSTEM_NAME WindowsStore)
set(CMAKE_SYSTEM_VERSION 10.0)

set(ARCH "x86_64" CACHE STRING "Target architecture")
set(CMAKE_SYSTEM_PROCESSOR AMD64)

if(NOT CMAKE_HOST_SYSTEM_NAME STREQUAL "Windows")
  message(FATAL_ERROR "Slippi UWP builds require a Windows host")
endif()

message(STATUS "Configuring Slippi UWP for Windows x64")
