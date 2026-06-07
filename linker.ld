/**
 * @file        linker.ld
 * @brief       
 ************************************************************
 *
 * @attention
 * Copyright (c) 2026 Jannis Sauer
 *
 * @attention
 * This files content falls under the
 * GNU General Public License V. 3
 * (see LICENSE file for more context)
 * 
 ************************************************************
 * @author      Jannis Sauer
 * @date        2026-05-22
 */


/*
 * TMS570LS3137 Linker Script for GCC
 * Memory map based on TMS570LS31x datasheet (SPNS195)
 */

MEMORY
{
    /* Flash: 3 MB starting at 0x00000000 */
    FLASH (rx)  : ORIGIN = 0x00000000, LENGTH = 3M

    /* SRAM: 256 KB starting at 0x08000000 */
    SRAM (rwx)  : ORIGIN = 0x08000000, LENGTH = 256K
}

/* Stack sizes for each processor mode */
__stack_size_fiq__   = 256;
__stack_size_irq__   = 1024;
__stack_size_svc__   = 4096;
__stack_size_abt__   = 256;
__stack_size_und__   = 256;
__stack_size_sys__   = 4096;

ENTRY(_start)

SECTIONS
{
    /* Vector table and startup code */
    .vectors :
    {
        __vectors_start__ = .;
        KEEP(*(.vectors))
        . = ALIGN(4);
    } > FLASH

    /* Code */
    .text :
    {
        *(.text)
        *(.text*)
        *(.rodata)
        *(.rodata*)
        *(.glue_7)
        *(.glue_7t)
        . = ALIGN(4);
        __text_end__ = .;
    } > FLASH

    /* ARM exception handling - needed for C++ */
    .ARM.extab :
    {
        *(.ARM.extab* .gnu.linkonce.armextab.*)
    } > FLASH

    .ARM.exidx :
    {
        __exidx_start = .;
        *(.ARM.exidx* .gnu.linkonce.armexidx.*)
        __exidx_end = .;
    } > FLASH

    /* Initialized data - loaded in FLASH, copied to SRAM */
    .data :
    {
        __data_start__ = .;
        *(.data)
        *(.data*)
        . = ALIGN(4);
        __data_end__ = .;
    } > SRAM AT > FLASH

    __data_load__ = LOADADDR(.data);

    /* Zero-initialized data */
    .bss (NOLOAD) :
    {
        __bss_start__ = .;
        *(.bss)
        *(.bss*)
        *(COMMON)
        . = ALIGN(4);
        __bss_end__ = .;
    } > SRAM

    /* Stack section - placed at end of SRAM */
    .stack (NOLOAD) :
    {
        . = ALIGN(8);
        __stack_start__ = .;

        . += __stack_size_fiq__;
        __stack_fiq_top__ = .;

        . += __stack_size_irq__;
        __stack_irq_top__ = .;

        . += __stack_size_svc__;
        __stack_svc_top__ = .;

        . += __stack_size_abt__;
        __stack_abt_top__ = .;

        . += __stack_size_und__;
        __stack_und_top__ = .;

        . += __stack_size_sys__;
        __stack_sys_top__ = .;

        __stack_end__ = .;
    } > SRAM

    /* Heap fills remaining SRAM */
    .heap (NOLOAD) :
    {
        . = ALIGN(8);
        __heap_start__ = .;
        . = ORIGIN(SRAM) + LENGTH(SRAM) - .;
        __heap_end__ = .;
    } > SRAM

    /* Stabs debugging sections */
    .stab          0 : { *(.stab) }
    .stabstr       0 : { *(.stabstr) }
}
