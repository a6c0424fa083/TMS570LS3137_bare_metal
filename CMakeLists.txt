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

enable_testing()

# ------------------------------------------------------------
# CPU Flags
# ------------------------------------------------------------

set(CPU_FLAGS
    -mcpu=cortex-r4
    -marm
#    -mthumb
#    -mbig-endian
#    -mbe8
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

# ------------------------------------------------------------
# Linker Flags
# ------------------------------------------------------------

set(LINKER_SCRIPT ${CMAKE_SOURCE_DIR}/linker.ld)

set(LINKER_FLAGS
    -T${LINKER_SCRIPT}
    -nostartfiles
    -Wl,--gc-sections
)

# ------------------------------------------------------------
# Target
# ------------------------------------------------------------

set(MAIN_TARGET_NAME firmware)

add_executable(${MAIN_TARGET_NAME}
    startup.s
    src/main.c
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

        COMMENT "Generating HEX and BIN files from ELF"
)
