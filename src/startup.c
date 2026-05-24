/**
 * @file        startup.c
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

#include <stdint.h>

//extern const uint32_t *__sdata;
//extern const uint32_t *__edata;
//extern const uint32_t *__sidata;
//extern const uint32_t *__sbss;
//extern const uint32_t *__ebss;

//extern int main(void);

//__attribute__((section(".text.__Reset_Handler")))
//__attribute__((noreturn))
//void __Reset_Handler(void)
//{
//    /* --------------------------------------------------
//     * Copy .data from FLASH to RAM
//     * -------------------------------------------------- */
//    uint32_t *src = (uint32_t *)__sidata;
//    uint32_t *dst = (uint32_t *)__sdata;
//
//    while (dst < __edata)
//    {
//        *dst = *src;
//        dst++;
//        src++;
//    }
//
//    /* --------------------------------------------------
//     * Zero .bss
//     * -------------------------------------------------- */
//    dst = (uint32_t *)__sbss;
//
//    while (dst < __ebss)
//    {
//        *dst = 0U;
//        dst++;
//    }
//
//    /* --------------------------------------------------
//     * Optional: memory barrier (safe on Cortex-R)
//     * -------------------------------------------------- */
//    //__asm volatile ("" ::: "memory"); // scrap for now...
//
//    /* --------------------------------------------------
//     * Enter main application
//     * -------------------------------------------------- */
//    main();
//
//    /* --------------------------------------------------
//     * Should never return
//     * -------------------------------------------------- */
//    while (1);
//}

__attribute__((section(".text.__Undefined_Handler")))
__attribute__((noreturn))
void __Undefined_Handler(void)
{
    while (1);
}

__attribute__((section(".text.__Supervisor_Call")))
__attribute__((noreturn))
void __Supervisor_Call(void)
{
    while (1);
}

__attribute__((section(".text.__Prefetch_Abort")))
__attribute__((noreturn))
void __Prefetch_Abort(void)
{
    while (1);
}

__attribute__((section(".text.__Data_Abort")))
__attribute__((noreturn))
void __Data_Abort(void)
{
    while (1);
}

__attribute__((section(".text.__Interrupt_Request")))
__attribute__((noreturn))
void __Interrupt_Request(void)
{
    while (1);
}

__attribute__((section(".text.__Fast_IRQ")))
__attribute__((noreturn))
void __Fast_IRQ(void)
{
    while (1);
}
