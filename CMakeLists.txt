#
# @file        CMakeLists.cmake
# @brief       
#***********************************************************
#
# @attention
# Copyright (c) 2026 Jannis Sauer
#
# @attention
# This files content falls under the
# GNU General Public License V. 3
# (see LICENSE file for more context)
# 
#***********************************************************
# @author      Jannis Sauer
# @date        2026-05-22
#


cmake_minimum_required(VERSION 3.20)

# ------------------------------------------------------------
# Project
# ------------------------------------------------------------

project(tms570_blink
    VERSION 0.1.0
    LANGUAGES C ASM
)

# define main target name
set(MAIN_TARGET_NAME firmware)

enable_testing()

# ------------------------------------------------------------
# CPU Flags
# ------------------------------------------------------------

set(CPU_FLAGS
    -mcpu=cortex-r4f
    -mfpu=vfpv3-d16
    -mfloat-abi=hard
    -marm
#    -mthumb
    -mbig-endian
#    -mlittle-endian
#    -mbe8
    -march=armv7-r
)

# ------------------------------------------------------------
# Common Compile Flags
# ------------------------------------------------------------

set(COMMON_FLAGS
    -O0
    -g3
    -ffreestanding
    -fdata-sections
    -ffunction-sections
    -Wall
    -Wextra
)

if (CMAKE_BUILD_TYPE MATCHES "Debug")
    message(STATUS "\n\n==================\nBuilding for Debug\n==================\n\n")
    set(COMMON_FLAGS
        ${COMMON_FLAGS}
        -O0
        -g3
    )
elseif (CMAKE_BUILD_TYPE MATCHES "Release")
    message(STATUS "\n\n====================\nBuilding for Release\n====================\n\n")
    set(COMMON_FLAGS
        ${COMMON_FLAGS}
        -O3
    )
else ()
    message(SEND_ERROR "Unknown build type")
    return()
endif ()

# ------------------------------------------------------------
# Linker Flags
# ------------------------------------------------------------

set(LINKER_SCRIPT ${CMAKE_SOURCE_DIR}/linker.ld)

set(LINKER_FLAGS
    -T${LINKER_SCRIPT}
    -nostartfiles
    -mbig-endian
#    -mlittle-endian
    -Wl,--gc-sections
    -Wl,--print-memory-usage
    -Wl,-Map=${MAIN_TARGET_NAME}.map
)

# ------------------------------------------------------------
# Target
# ------------------------------------------------------------

add_executable(${MAIN_TARGET_NAME}
    startup.s
    src/tms570_init.c
    src/main.c
)

target_include_directories(${MAIN_TARGET_NAME} PRIVATE
    ${CMAKE_SOURCE_DIR}/src
)

target_compile_options(${MAIN_TARGET_NAME} PRIVATE
    ${CPU_FLAGS}
    ${COMMON_FLAGS}
)

target_link_options(${MAIN_TARGET_NAME} PRIVATE
    ${CPU_FLAGS}
    ${LINKER_FLAGS}
)

# ------------------------------------------------------------
# Binary Generation
# ------------------------------------------------------------

add_custom_command(
    TARGET
        ${MAIN_TARGET_NAME}

    POST_BUILD
        COMMAND ${CMAKE_OBJCOPY}
            -O ihex
            $<TARGET_FILE:${MAIN_TARGET_NAME}>
            $<TARGET_FILE_DIR:${MAIN_TARGET_NAME}>/${MAIN_TARGET_NAME}.hex

        COMMAND ${CMAKE_OBJCOPY}
            -O binary
            $<TARGET_FILE:${MAIN_TARGET_NAME}>
            $<TARGET_FILE_DIR:${MAIN_TARGET_NAME}>/${MAIN_TARGET_NAME}.bin

        COMMAND ${CMAKE_OBJCOPY}
        --remove-section=.ARM.attributes
        --remove-section=.comment
        --remove-section=.debug_line
        --remove-section=.debug_info
        --remove-section=.debug_abbrev
        --remove-section=.debug_rnglists
        --remove-section=.debug_str
        --remove-section=.debug_macro
        --input-target=elf32-bigarm
        --output-target=elf32-bigarm
        --reverse-bytes=4
        $<TARGET_FILE:${MAIN_TARGET_NAME}>
        $<TARGET_FILE_DIR:${MAIN_TARGET_NAME}>/${MAIN_TARGET_NAME}_swapped.elf

        COMMENT "Generating HEX and BIN files from ELF"
)
