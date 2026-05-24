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


/**************/
/* INIT STUFF */
/**************/

/* generaly settings */
.syntax unified
.cpu cortex-r4
.thumb

.global __Reset_Handler
.global __Undefined_Handler
.global __Supervisor_Call
.global __Prefetch_Abort
.global __Data_Abort
.global __Interrupt_Request
.global __Fast_IRQ



/********************************/
/* implement weak reset handler */
/********************************/

.section .text.__Reset_Handler, "ax"
.weak __Reset_Handler
.type __Reset_Handler, %function
__Reset_Handler:
    ldr sp, = __estack

/* start copying data from flash to ram */
    ldr r0, =__sdata
    ldr r1, =__edata
    ldr r2, =__sidata
    movs r3, #0
    b LoopCopyDataInit

CopyDataInit:
    ldr r4, [r2, r3]
    str r4, [r0, r3]
    adds r3, r3, #4

LoopCopyDataInit:
    adds r4, r0, r3
    cmp r4, r1
    bcc CopyDataInit
  
/* fill bss section */
    ldr r2, =__sbss
    ldr r4, =__ebss
    movs r3, #0
    b LoopFillZerobss

FillZerobss:
    str  r3, [r2]
    adds r2, r2, #4

LoopFillZerobss:
    cmp r2, r4
    bcc FillZerobss

/* jump to main() */
    bl  main
    bx  lr    
.size  __Reset_Handler, .-__Reset_Handler



/****************/
/* VECTOR TABLE */
/****************/

.section .isr_vector, "a"
.global isr_vector
.type isr_vector, %object

isr_vector:
    .word __estack
    .word __Reset_Handler /* Reset Handler */
    .word __Undefined_Handler /* Undifined Handler */
    .word __Supervisor_Call /* Supervisor Call */
    .word __Prefetch_Abort /* Prefetch abort */
    .word __Data_Abort /* Data abort */
    .word 0 /* Reserved */
    .word __Interrupt_Request /* IRQ */
    .word __Fast_IRQ /* FIQ (Fast IRQ) */
