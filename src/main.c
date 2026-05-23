/**
 * @file        main.c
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

/* excluded for now... */
//#include "cmsis_compiler.h"
//#include "core_cr4.h"

/**
 * @brief These values are based on SPNU499C p. 1029
 */
#define GIO_BASE   0xFFF7BC00U /* Base address of GIO Resisters*/
#define GIOGCR0    (*(volatile uint32_t *)(GIO_BASE + 0x00U)) /* Global Control Register */
#define GIODIRA    (*(volatile uint32_t *)(GIO_BASE + 0x34U)) /* Data Direction Register (A) */
#define GIODINA    (*(volatile uint32_t *)(GIO_BASE + 0x38U)) /* Data Input Register (A) */
#define GIODOUTA   (*(volatile uint32_t *)(GIO_BASE + 0x3CU)) /* Data Output Register (A) */
#define GIODSETA   (*(volatile uint32_t *)(GIO_BASE + 0x40U)) /* Data Set Register (A) */
#define GIODCLRA   (*(volatile uint32_t *)(GIO_BASE + 0x44U)) /* Data Clear Register (A) */
#define GIOPDRA    (*(volatile uint32_t *)(GIO_BASE + 0x48U)) /* Open Drain Register (A) */
#define GIOPULDISA (*(volatile uint32_t *)(GIO_BASE + 0x4CU)) /* Pull Disable Register (A) */
#define GIOPSLA    (*(volatile uint32_t *)(GIO_BASE + 0x50U)) /* Pull Select Register (A) */


/**
 * @brief This main function should run a simple GIO 'blink' loop...
 */
int main(void)
{
    volatile int i = 10;

    /* GIO Global Control Register */
    GIOGCR0 |= (1U << 0);

    /* Define GPIOA0 as pull-push output */
    GIODIRA |= (1U << 0); /* define as output */
    GIOPDRA &= ~(1U << 0); /* define as pull-push */

    MIAN_LOOP:
        GIODOUTA ^= (1U << 0); /* Toggle GIO in loop */

        i++;

        if (i > 25)
        {
            i = 10;
        }

    goto MIAN_LOOP;

    return 0;
}
