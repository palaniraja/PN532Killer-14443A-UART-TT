# Generated Cmake Pico project file

cmake_minimum_required(VERSION 3.16)

set(CMAKE_C_STANDARD 11)
set(CMAKE_CXX_STANDARD 17)

include($ENV{IDF_PATH}/tools/cmake/project.cmake)
project(UART-PN532Killer)

set(SRC_FILES UART-PN532Killer.c Ntag/Ntag.c)

add_executable(${PROJECT_NAME} ${SRC_FILES})

# Link ESP-IDF components
idf_component_register(
    SRCS UART-PN532Killer.c Ntag/Ntag.c
    INCLUDE_DIRS . Ntag
    REQUIRES driver freertos
)

