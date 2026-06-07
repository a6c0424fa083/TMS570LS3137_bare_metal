/**
 * main.c
 * TMS570LS3137 bare-metal blink example
 *
 * Blinks GIOA[0] by toggling DOUT in a software delay loop.
 * After tms570_system_init() returns, the clock/peripheral/GIO
 * subsystems are fully operational.
 */

#include <stdint.h>
#include "tms570_init.h"

/* ------------------------------------------------------------------ */
/*  Simple software delay                                               */
/*  At ~10 MHz LPO and -O0: each iteration ≈ 4-6 cycles               */
/*  delay(500000) ≈ ~200-300 ms – adjust to taste                      */
/* ------------------------------------------------------------------ */
static void delay(volatile uint32_t count)
{
    while (count--) {}
}

/* ------------------------------------------------------------------ */
/*  main                                                                */
/* ------------------------------------------------------------------ */
int main(void)
{
    /*
     * Full system init:
     *   - Watchdog disable
     *   - SYSESR clear
     *   - CLKCNTL.PENA enable
     *   - PCR1 peripheral wakeup
     *   - Clock source → LPO_HIGH (~10 MHz)
     *   - IOMM mux GIOA[0] → GIO
     *   - GIO reset release
     *   - GIOA[0] push-pull output, initially low
     */
    tms570_system_init();

    /* Blink GIOA[0] forever */
    for (;;)
    {
        gio_set(0);
        delay(500000U);

        gio_clear(0);
        delay(500000U);
    }

    return 0; /* never reached */
}
