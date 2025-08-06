# Generated Cmake Pico project file

cmake_minimum_required(VERSION 3.5)

include($ENV{IDF_PATH}/tools/cmake/project.cmake)
project(PN532Killer)

set(CMAKE_C_STANDARD 11)
set(CMAKE_CXX_STANDARD 17)

set(SRC_FILES UART-PN532Killer.c Ntag/Ntag.c)

add_executable(${PROJECT_NAME} ${SRC_FILES})

