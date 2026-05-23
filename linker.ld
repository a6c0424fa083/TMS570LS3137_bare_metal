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


ENTRY(__Reset_Handler)

MEMORY
{
    FLASH (rx)  : ORIGIN = 0x00000000, LENGTH =   3M
    RAM   (rwx) : ORIGIN = 0x08000000, LENGTH = 256K
}

PROVIDE(__estack = ORIGIN(RAM) + LENGTH(RAM));

_Min_Heap_Size = 0x2000; 
_Min_Stack_Size = 0x800;

SECTIONS
{
    /****************/
    /* RESET VECTOR */
    /****************/

    /* put the RVT in the beginning */
    .isr_vector :
    {
        . = ALIGN(4); /* should be 0x00000000 in any case! */
        KEEP(*(.isr_vector))
    } > FLASH


    /********/
    /* CODE */
    /********/

    .text :
    {
        . = ALIGN(4);
        *(.text*)
        *(.rodata*)
    } > FLASH



    /********/
    /* DATA */
    /********/

    .data :
    {
        . = ALIGN(4);
        PROVIDE(__sdata = .);
        *(.data*)
        PROVIDE(__edata = .);
    } > RAM AT > FLASH

    PROVIDE(__sidata = LOADADDR(.data));

    .bss :
    {
        . = ALIGN(4);
        PROVIDE(__sbss = .);
        *(.bss*)
        *(.COMMON)
        PROVIDE(__ebss = .);
    } > RAM


    /* discard basic libraries */
    /DISCARD/ :
    {
        libc.a:* ( * )
        libm.a:* ( * )
        libgcc.a:* ( * )
    }
}
