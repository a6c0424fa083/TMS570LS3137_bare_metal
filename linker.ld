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

_estack = ORIGIN(RAM) + LENGTH(RAM);

_Min_Heap_Size = 0x2000; 
_Min_Stack_Size = 0x800;

SECTIONS
{
    /****************/
    /* RESET VECTOR */
    /****************/

    /* put the RVT in the beginning */
    .vectors :
    {
        KEEP(*(.vectors))
    } > FLASH



    /********/
    /* CODE */
    /********/

    /* follow with other program code */
    .text :
    {
        *(.text*)
        *(.rodata*)
    } > FLASH



    /********/
    /* DATA */
    /********/

    .data :
    {
        _sdata = .;
        *(.data*)
        _edata = .;
    } > RAM AT > FLASH

    _sidata = LOADADDR(.data);

    .bss :
    {
        _sbss = .;
        *(.bss*)
        *(.COMMON)
        _ebss = .;
    }



    /*********************/
    /* ROUTE LABELS TO C */
    /*********************/

    PROVIDE(__estack = _estack);
    PROVIDE(__sidata = _sidata);
    PROVIDE(__sdata = _sdata);
    PROVIDE(__edata = _sdata);
    PROVIDE(__sbss = _sbss);
    PROVIDE(__ebss = _sbss);
}
