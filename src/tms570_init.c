/**
 * tms570_init.c
 * TMS570LS3137 bare-metal system initialization
 *
 * Initialization order (must not be changed):
 *   1. Disable watchdog (safety – prevent WD reset during init)
 *   2. Clear SYSESR (reset cause flags)
 *   3. Enable peripheral clock (CLKCNTL.PENA) ← PCR1 inaccessible without this
 *   4. Wake all peripherals via PCR1 PSPWRDWNCLR
 *   5. Set up clocks (oscillator → safe source → optionally PLL)
 *   6. Unlock IOMM, mux GIOA[0] to GIO function
 *   7. Init GIO module, configure pin as push-pull output
 *
 * References:
 *   SPNU499C – TMS570LS31x/21x TRM (March 2018)
 *   §2.5.1   SYS1 registers
 *   §2.5.3   PCR1 registers
 *   §4       IOMM / pin muxing
 *   §10      Oscillator and PLL
 *   §29      GIO module
 */

#include "tms570_init.h"

/* ================================================================== */
/*  1. Watchdog disable                                                 */
/*                                                                      */
/*  The RTI watchdog (RTIDWDCTRL) is the primary WD on TMS570.         */
/*  Writing 0x5312ACED disables it before it expires.                  */
/*  SPNU499C §13.4.x – only do this in non-safety builds.             */
/* ================================================================== */
#define RTIDWDCTRL         REG32(0xFFFFFC00U + 0x90U)
#define RTIDWDCTRL_DISABLE 0x5312ACEDU

void watchdog_disable(void)
{
    RTIDWDCTRL = RTIDWDCTRL_DISABLE;
}

/* ================================================================== */
/*  2. Clear SYSESR (system exception / reset status)                  */
/*                                                                      */
/*  Write 1 to each set bit to clear it.                               */
/*  Must be cleared early so you can read a fresh cause on next reset. */
/* ================================================================== */
void clear_reset_status(void)
{
    /* Read-then-write-all-ones to clear all clearable bits */
    SYS1_SYSESR = SYSESR_RSTALL;
}

/* ================================================================== */
/*  3+4. Enable peripheral clock and wake all peripherals              */
/*                                                                      */
/*  CLKCNTL.PENA (bit 8) gates the entire peripheral bus.             */
/*  Until this is set, ANY access to PCR1 or any peripheral register  */
/*  triggers a data abort.                                             */
/*                                                                      */
/*  After PENA, write all-ones to PCR1 PSPWRDWNCLR0-3 to bring every  */
/*  peripheral out of power-down. This is safe – unused peripherals    */
/*  draw negligible current while clocked but idle.                    */
/*                                                                      */
/*  SPNU499C §2.5.1 (CLKCNTL), §2.5.3 (PCR1)                         */
/* ================================================================== */
void enable_peripheral_clocks(void)
{
    /* Step 3: Enable peripheral clock (VBUS) */
    SYS1_CLKCNTL |= CLKCNTL_PENA;

    /* Step 4: Release ALL peripherals from power-down */
    PCR1_PSPWRDWNCLR0 = 0xFFFFFFFFU;
    PCR1_PSPWRDWNCLR1 = 0xFFFFFFFFU;
    PCR1_PSPWRDWNCLR2 = 0xFFFFFFFFU;
    PCR1_PSPWRDWNCLR3 = 0xFFFFFFFFU;
}

/* ================================================================== */
/*  5. Clock initialization                                             */
/*                                                                      */
/*  GLBSTAT at boot showed OSCFAIL + RFSLIP + FBSLIP, meaning:        */
/*    – the main oscillator has not been validated                      */
/*    – PLL1/2 have no valid reference                                  */
/*                                                                      */
/*  Safe strategy: run from the internal HF LPO (≈10 MHz) which is    */
/*  always available, then optionally switch to OSC or PLL later.      */
/*                                                                      */
/*  Full sequence per SPNU499C §10.2 (Quick Start):                   */
/*    a) Disable PLL1 and PLL2 (they cannot lock without a good OSC)  */
/*    b) Switch GCLK/HCLK/VCLK source to LPO_HIGH (source 5)         */
/*    c) Set VCLK dividers (HCLK/1, VCLK=HCLK/2)                     */
/*    d) (Optional) Enable OSC, wait for valid, switch to OSC         */
/*    e) (Optional) Configure PLL, wait for lock, switch to PLL       */
/*                                                                      */
/*  LPO_HIGH is ≈10 MHz – plenty for GPIO blink and basic operation.  */
/* ================================================================== */

/**
 * sys_init_clocks() – Step 5a/5b/5c (LPO-only, no PLL)
 *
 * Use this if your board has no external crystal, or as a safe first
 * step before enabling OSC/PLL.
 */
void sys_init_clocks(void)
{
    /*
     * 5a. Disable PLL1 and PLL2.
     *     Writing to CSDISSET disables the selected source.
     *     Wait until CSDIS confirms both are disabled.
     */
    SYS1_CSDISSET = CLK_SRC_PLL1 | CLK_SRC_PLL2;
    while ((SYS1_CSDIS & (CLK_SRC_PLL1 | CLK_SRC_PLL2)) !=
                         (CLK_SRC_PLL1 | CLK_SRC_PLL2))
    {
        /* spin */
    }

    /*
     * 5b. Switch GCLK, HCLK, VCLK source to LPO_HIGH (index 5).
     *
     * GHVSRC layout (SPNU499C §2.5.1, Table 2-17):
     *   [27:24] GHVSRC_AFTER_SLEEP – source after wakeup from halt
     *   [19:16] GHVSRC_AFTER_POWERON – source after power-on
     *   [3:0]   GHVSRC – current GCLK/HCLK source
     *
     * All fields set to LPO_HIGH so no source-switch surprises on wakeup.
     */
    SYS1_GHVSRC = ((uint32_t)GHVSRC_LPO_HIGH << 24U) |
                  ((uint32_t)GHVSRC_LPO_HIGH << 16U) |
                  ((uint32_t)GHVSRC_LPO_HIGH <<  0U);

    /*
     * 5c. Set VCLK dividers.
     *
     * CLKCNTL layout (SPNU499C §2.5.1):
     *   [27:24] VCLKR  – VCLK  = HCLK / (VCLKR  + 1)
     *   [19:16] VCLK2R – VCLK2 = HCLK / (VCLK2R + 1)
     *   [8]     PENA   – peripheral clock enable (already set)
     *
     * Set both dividers to 1 → VCLK = HCLK/2, VCLK2 = HCLK/2.
     * This is the reset default but we write it explicitly to be safe.
     */
    SYS1_CLKCNTL = (SYS1_CLKCNTL & 0xF0F0FFFFU) |
                   (1U << 24U) |  /* VCLKR  = 1 → /2 */
                   (1U << 16U) |  /* VCLK2R = 1 → /2 */
                   CLKCNTL_PENA;
}

/* ================================================================== */
/*  5 (extended) – OSC + PLL option                                    */
/*                                                                      */
/*  Call sys_init_clocks_pll() INSTEAD OF sys_init_clocks() if your   */
/*  board has a 16 MHz crystal on OSCIN and you want to run at 160 MHz */
/*  (the maximum rated frequency for TMS570LS3137).                   */
/*                                                                      */
/*  Crystal: 16 MHz external                                            */
/*  PLL1 target: 160 MHz                                               */
/*  VCLK: 80 MHz (HCLK/2)                                             */
/*                                                                      */
/*  PLL1 frequency = (OSCIN × (PLLMUL+1)) / ((PREDIV+1) × (PLLDIV+1))*/
/*  160 MHz = (16 MHz × (9+1)) / ((0+1) × (1+1)) = 16×10/2 = 80 – NO */
/*  160 MHz = (16 MHz × (19+1)) / ((0+1) × (1+1)) = 16×20/2 = 160 ✓  */
/*                                                                      */
/*  SPNU499C §10.5, §10.8                                               */
/* ================================================================== */

#ifdef TMS570_USE_PLL

#define OSCIN_FREQ_MHZ     16U    /* change to match your crystal */
#define PLL1_PLLMUL        19U    /* (PLLMUL+1)=20                */
#define PLL1_PREDIV         0U    /* (PREDIV+1)=1                 */
#define PLL1_PLLDIV         1U    /* (PLLDIV+1)=2                 */
#define PLL1_BWADJ         19U    /* = PLLMUL (TI recommendation) */

void sys_init_clocks_pll(void)
{
    /*
     * 5a. Disable PLL1 and PLL2 before reconfiguring.
     */
    SYS1_CSDISSET = CLK_SRC_PLL1 | CLK_SRC_PLL2;
    while ((SYS1_CSDIS & (CLK_SRC_PLL1 | CLK_SRC_PLL2)) !=
                         (CLK_SRC_PLL1 | CLK_SRC_PLL2)) {}

    /*
     * Temporarily switch to LPO_HIGH while we reconfigure clocks.
     */
    SYS1_GHVSRC = ((uint32_t)GHVSRC_LPO_HIGH << 24U) |
                  ((uint32_t)GHVSRC_LPO_HIGH << 16U) |
                  ((uint32_t)GHVSRC_LPO_HIGH <<  0U);

    /*
     * 5d. Enable main oscillator and wait for it to be valid.
     *     CSDISCLR bit 0 = enable OSC.
     *     CSVSTAT bit 0 = OSC valid.
     */
    SYS1_CSDISCLR = CLK_SRC_OSC;
    while ((SYS1_CSVSTAT & CLK_SRC_OSC) == 0U) {}

    /*
     * 5e-i. Configure PLL1.
     *
     * PLLCTL1 layout (SPNU499C §2.5.1 Table 2-20):
     *   [31:24] PLLMUL  – multiplier (value written = desired_mul - 1)
     *   [23:16] BWADJ   – bandwidth adjust (= PLLMUL recommended)
     *   [14]    PLLDIV  – post divider minus 1
     *   [12:8]  PREDIV  – pre-divider minus 1
     *   [0]     ROF     – reset on oscillator fail (set for safety)
     */
    SYS1_PLLCTL1 = ((uint32_t)PLL1_PLLMUL  << 24U) |
                   ((uint32_t)PLL1_BWADJ   << 16U) |
                   ((uint32_t)PLL1_PLLDIV  << 13U) |
                   ((uint32_t)PLL1_PREDIV  <<  8U) |
                   (1U << 0U);              /* ROF: reset on OSC fail */

    /*
     * PLLCTL2 – spread spectrum / slip detector settings.
     * Use conservative defaults from SPNU499C §10.5.1.
     *   [31:22] SPREADINGRATE = 255
     *   [21:12] MULMOD        = 0 (no modulation)
     *   [11]    SPREDEN       = 0 (disable spread spectrum)
     *   [8:0]   SPR_AMOUNT    = 0
     */
    SYS1_PLLCTL2 = (255U << 22U);

    /*
     * 5e-ii. Enable PLL1 (clear its disable bit).
     */
    SYS1_CSDISCLR = CLK_SRC_PLL1;

    /*
     * 5e-iii. Wait for PLL1 to achieve lock.
     *         CSVSTAT bit 1 = PLL1 valid.
     */
    while ((SYS1_CSVSTAT & CLK_SRC_PLL1) == 0U) {}

    /*
     * 5c. Set VCLK dividers before switching to high-frequency source.
     *     At 160 MHz HCLK: VCLK = 80 MHz (div/2), VCLK2 = 80 MHz.
     */
    SYS1_CLKCNTL = (SYS1_CLKCNTL & 0xF0F0FFFFU) |
                   (1U << 24U) |
                   (1U << 16U) |
                   CLKCNTL_PENA;

    /*
     * 5e-iv. Switch GCLK/HCLK source to PLL1 (index 1).
     */
    SYS1_GHVSRC = ((uint32_t)GHVSRC_PLL1 << 24U) |
                  ((uint32_t)GHVSRC_PLL1 << 16U) |
                  ((uint32_t)GHVSRC_PLL1 <<  0U);
}

#endif /* TMS570_USE_PLL */

/* ================================================================== */
/*  6. IOMM pin muxing                                                  */
/*                                                                      */
/*  The IOMM has a protection lock. You must write two magic values    */
/*  to KICK0 and KICK1 before pin mux registers are writable.          */
/*  SPNU499C §4.4.1, §4.5.3, §4.5.4                                   */
/*                                                                      */
/*  GIOA[0] / GIOA[7] mux:                                             */
/*  From SPNU499C Table 4-22 (Signal Multiplexing):                    */
/*    PINMMR3[23:16] byte → set to 1 for GIOA[0] on most packages     */
/*    PINMMR3[31:24] byte → set to 1 for GIOA[1]                       */
/*  Verify register/byte against your specific package pinout.         */
/* ================================================================== */

void iomm_unlock(void)
{
    IOMM_KICK0 = IOMM_KICK0_UNLOCK;
    IOMM_KICK1 = IOMM_KICK1_UNLOCK;
}

void iomm_lock(void)
{
    IOMM_KICK0 = IOMM_KICK0_LOCK;
}

/**
 * iomm_set_gio_function() – Route GIOA[pin] to the GIO module.
 *
 * The PINMMR byte controlling GIOA[0] is byte 2 of PINMMR3
 * (SPNU499C Table 4-22). Each byte field selects function 0-7;
 * function 1 = GIO for pins that share with SPI/MibSPI/EMIF etc.
 * Function 0 = GIO for pins whose primary function is already GIO.
 *
 * For GIOA[0]: PINMMR3 bits [23:16], write 0x01 (function 1 = GIO).
 *
 * Adjust PINMMR index and byte position for other pins.
 */
void iomm_mux_gioa0_to_gio(void)
{
    iomm_unlock();

    /*
     * PINMMR3[23:16] = 0x01 → GIOA[0] routed to GIO module
     * (clear byte first, then set, to avoid glitches on other bits)
     */
    IOMM_PINMMR(3) = (IOMM_PINMMR(3) & ~(0xFFU << 16U)) | (0x01U << 16U);

    iomm_lock();
}

/* ================================================================== */
/*  7. GIO module initialization                                        */
/*                                                                      */
/*  GIO_GCR0 must be written 0 then 1 to release GIO from reset.      */
/*  SPNU499C §29.3                                                      */
/* ================================================================== */

void sys_init_peripherals(void)
{
    iomm_mux_gioa0_to_gio();

    /* Release GIO from reset – SPNU499C §29.4.1 */
    GIO_GCR0 = 0U;
    GIO_GCR0 = 1U;
}

/* ================================================================== */
/*  GIO pin helpers for Port A                                          */
/* ================================================================== */

/**
 * gio_init_porta_pin_output() – configure GIOA[pin] as push-pull output.
 *
 * @param pin  bit position 0-7
 */
void gio_init_porta_pin_output(uint32_t pin)
{
    uint32_t mask = (1U << pin);

    GIOA_PDR    &= ~mask;  /* Clear open-drain → push-pull      */
    GIOA_PULDIS |=  mask;  /* Disable pull resistor on output   */
    GIOA_DIR    |=  mask;  /* Set direction to output           */
    GIOA_CLR     =  mask;  /* Start with pin low                */
}


void gio_set(uint32_t pin)    { GIOA_SET = (1U << pin); }
void gio_clear(uint32_t pin)  { GIOA_CLR = (1U << pin); }
void gio_toggle(uint32_t pin) { GIOA_DOUT ^= (1U << pin); }


/* ================================================================== */
/*  Top-level init  – call this first thing in main()                  */
/* ================================================================== */

/**
 * tms570_system_init() – complete power/clock/GPIO bringup.
 *
 * Call this as the very first statement in main().
 * After it returns, GIOA[0] is a push-pull output, low.
 */
void tms570_system_init(void)
{
    watchdog_disable();
    clear_reset_status();
    enable_peripheral_clocks();   /* Steps 3+4: PENA + PCR1 wakeup */
    sys_init_clocks();            /* Step 5:  LPO_HIGH clock source */
    sys_init_peripherals();       /* Steps 6+7: IOMM mux + GIO init */
    gio_init_porta_pin_output(0); /* GIOA[0] as push-pull output    */
}
