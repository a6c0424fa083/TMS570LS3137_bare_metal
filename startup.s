/**
 * @file        startup.s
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
 * TMS570LS3137 Startup Code for GCC
 * Cortex-R4F startup with ECC RAM initialization
 */

    /*.syntax divided*/ /* unified */
    .arch armv7-r
    .fpu vfpv3-d16
    .arm

/*
 * ARM Processor Modes
 */
    .equ MODE_USR, 0x10
    .equ MODE_FIQ, 0x11
    .equ MODE_IRQ, 0x12
    .equ MODE_SVC, 0x13
    .equ MODE_ABT, 0x17
    .equ MODE_UND, 0x1B
    .equ MODE_SYS, 0x1F
    .equ I_BIT,    0x80     /* IRQ disable */
    .equ F_BIT,    0x40     /* FIQ disable */

/*
 * TMS570 System Module Registers
 */
    .equ SYS_BASE,       0xFFFFFF00
    .equ SYS_CSDISSET,   0x34      /* Clock source disable set */
    .equ SYS_CSDISCLR,   0x38      /* Clock source disable clear */
    .equ SYS_MSINENA,    0x60      /* Memory init enable */
    .equ SYS_MINITGCR,   0x5C      /* Memory init global control */
    .equ SYS_MSTCGSTAT,  0x68      /* Memory init status */

/*
 * Vector Table
 */
    .section .vectors, "ax"
    .global _vectors
    .type _vectors, %function

_vectors:
    b       _start              /* Reset */
    b       _undefined_handler  /* Undefined instruction */
    b       _svc_handler        /* Supervisor call */
    b       _prefetch_handler   /* Prefetch abort */
    b       _data_abort_handler /* Data abort */
    b       .                   /* Reserved */
    b       _irq_handler        /* IRQ */
    b       _fiq_handler        /* FIQ */

/*
 * Default exception handlers (infinite loops, override as needed)
 */
    .weak _undefined_handler
    .weak _svc_handler
    .weak _prefetch_handler
    .weak _data_abort_handler
    .weak _irq_handler
    .weak _fiq_handler

_undefined_handler:
    b       .
_svc_handler:
    b       .
_prefetch_handler:
    b       .
_data_abort_handler:
    b       .
_irq_handler:
    b       .
_fiq_handler:
    b       .

/*
 * Entry Point
 */
    .section .text
    .global _start
    .type _start, %function

_start:
    /* Disable IRQ and FIQ - replaces: cpsid if */
    mrs     r0, cpsr
    orr     r0, r0, #(I_BIT | F_BIT)
    msr     cpsr_c, r0

    bl      _init_memory_ecc

    /* FIQ mode - replaces: cps #MODE_FIQ */
    mrs     r0, cpsr
    bic     r0, r0, #0x1F
    orr     r0, r0, #MODE_FIQ
    msr     cpsr_c, r0
    ldr     sp, =__stack_fiq_top__

    /* IRQ mode - replaces: cps #MODE_IRQ */
    mrs     r0, cpsr
    bic     r0, r0, #0x1F
    orr     r0, r0, #MODE_IRQ
    msr     cpsr_c, r0
    ldr     sp, =__stack_irq_top__

    /* Abort mode - replaces: cps #MODE_ABT */
    mrs     r0, cpsr
    bic     r0, r0, #0x1F
    orr     r0, r0, #MODE_ABT
    msr     cpsr_c, r0
    ldr     sp, =__stack_abt_top__

    /* Undefined mode - replaces: cps #MODE_UND */
    mrs     r0, cpsr
    bic     r0, r0, #0x1F
    orr     r0, r0, #MODE_UND
    msr     cpsr_c, r0
    ldr     sp, =__stack_und_top__

    /* Supervisor mode - replaces: cps #MODE_SVC */
    mrs     r0, cpsr
    bic     r0, r0, #0x1F
    orr     r0, r0, #MODE_SVC
    msr     cpsr_c, r0
    ldr     sp, =__stack_svc_top__

    /* System mode - replaces: cps #MODE_SYS */
    mrs     r0, cpsr
    bic     r0, r0, #0x1F
    orr     r0, r0, #MODE_SYS
    msr     cpsr_c, r0
    ldr     sp, =__stack_sys_top__

    /*
     * Enable VFP (Floating Point Unit)
     */
    bl      _init_vfp

    /*
     * Copy .data section from FLASH to SRAM
     */
    ldr     r0, =__data_load__      /* Source (FLASH) */
    ldr     r1, =__data_start__     /* Destination (SRAM) */
    ldr     r2, =__data_end__       /* End of destination */

_copy_data_loop:
    cmp     r1, r2
    bge     _copy_data_done
    ldm     r0!, {r3}
    stm     r1!, {r3}
    b       _copy_data_loop

_copy_data_done:

    /*
     * Zero .bss section
     */
    ldr     r0, =__bss_start__
    ldr     r1, =__bss_end__
    mov     r2, #0

_zero_bss_loop:
    cmp     r0, r1
    bge     _zero_bss_done
    stm     r0!, {r2}
    b       _zero_bss_loop

_zero_bss_done:

    /*
     * Call C library initialization (if using newlib)
     */
    bl      __libc_init_array

    /*
     * Call main()
     */
    mov     r0, #0          /* argc = 0 */
    mov     r1, #0          /* argv = NULL */
    bl      main

    /*
     * If main returns, loop forever
     */
_exit:
    b       _exit

/*
 * Initialize RAM ECC using TMS570 hardware memory initialization
 */
    .type _init_memory_ecc, %function
_init_memory_ecc:
    /*push    {lr}*/
    mov     r12, lr

    ldr     r0, =SYS_BASE

    /* 1. and 2. were swapped */
    /* 1. Start memory initialization */
    mov     r1, #0x0A
    str     r1, [r0, #SYS_MINITGCR]

    /* 2. Enable memory hardware initialization for SRAM */
    mov     r1, #(1 << 0)           /* RAM memory select */
    str     r1, [r0, #SYS_MSINENA]

    /* 3. Wait for memory init to complete */
1:
    ldr     r1, [r0, #SYS_MSTCGSTAT]
    tst     r1, #0x0100             /* Check done status */
    beq     1b

    /* Clear init enable */
    mov     r1, #0x05
    str     r1, [r0, #SYS_MINITGCR]

    /*pop     {pc}*/
    bx      r12

/*
 * Initialize VFP (Cortex-R4F FPU)
 */
    .type _init_vfp, %function
_init_vfp:
    /* Enable access to CP10 and CP11 (VFP) */
    mrc     p15, 0, r0, c1, c0, 2
    orr     r0, r0, #(0xF << 20)    /* Full access to CP10, CP11 */
    mcr     p15, 0, r0, c1, c0, 2
    /* replaces: isb */
    mcr     p15, 0, r0, c7, c5, 4

    /* Enable VFP */
    vmrs    r0, fpexc
    orr     r0, r0, #(1 << 30)      /* Set EN bit */
    vmsr    fpexc, r0

    bx      lr

/*
 * Provide weak symbols for C library functions
 */
    .weak __libc_init_array
__libc_init_array:
    bx      lr

    .end
