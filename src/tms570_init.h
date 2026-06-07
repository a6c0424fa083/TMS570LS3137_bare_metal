/**
 * tms570_init.h
 * TMS570LS3137 bare-metal system initialization
 * Registers based on SPNU499C (TMS570LS31x/21x TRM, March 2018)
 *
 * Covers: SYS1, PCR1, IOMM, GIO
 */

#ifndef TMS570_INIT_H
#define TMS570_INIT_H

#include <stdint.h>

/* ------------------------------------------------------------------ */
/*  Helper macro                                                        */
/* ------------------------------------------------------------------ */
#define REG32(addr)  (*(volatile uint32_t *)(addr))

/* ================================================================== */
/*  SYS1 – Primary System Control Module   base: 0xFFFFFF00           */
/*  SPNU499C §2.5.1                                                    */
/* ================================================================== */
#define SYS1_BASE           0xFFFFFF00U

/*  Clock source disable/enable */
#define SYS1_CSDIS         REG32(SYS1_BASE + 0x30U)  /* Clock Source Disable          */
#define SYS1_CSDISSET      REG32(SYS1_BASE + 0x34U)  /* Clock Source Disable Set      */
#define SYS1_CSDISCLR      REG32(SYS1_BASE + 0x38U)  /* Clock Source Disable Clear    */
#define SYS1_CDDIS         REG32(SYS1_BASE + 0x3CU)  /* Clock Domain Disable          */
#define SYS1_CDDISSET      REG32(SYS1_BASE + 0x40U)  /* Clock Domain Disable Set      */
#define SYS1_CDDISCLR      REG32(SYS1_BASE + 0x44U)  /* Clock Domain Disable Clear    */
#define SYS1_GHVSRC        REG32(SYS1_BASE + 0x48U)  /* GCLK/HCLK/VCLK Source        */
#define SYS1_VCLKASRC      REG32(SYS1_BASE + 0x54U)  /* VCLKA Source                  */
#define SYS1_RCLKSRC       REG32(SYS1_BASE + 0x58U)  /* RTI Clock Source              */
#define SYS1_CSVSTAT       REG32(SYS1_BASE + 0x5CU)  /* Clock Source Valid Status     */

/*  PLL1 control */
#define SYS1_PLLCTL1       REG32(SYS1_BASE + 0x70U)  /* PLL1 Control 1                */
#define SYS1_PLLCTL2       REG32(SYS1_BASE + 0x74U)  /* PLL1 Control 2                */

/*  Clock domain / peripheral clock */
#define SYS1_CLKCNTL       REG32(SYS1_BASE + 0xD0U)  /* Clock Control (VCLK dividers) */

/*  Memory init */
#define SYS1_MINITGCR      REG32(SYS1_BASE + 0x5CU + 0x60U) /* = 0xFFFFFFBCU  Mem Init Global Ctrl  */
#define SYS1_MSIENA        REG32(SYS1_BASE + 0x60U + 0x60U) /* = 0xFFFFFFC0U  Mem Init Enable       */
#define SYS1_MSTCGSTAT     REG32(SYS1_BASE + 0x68U + 0x60U) /* = 0xFFFFFFC8U  Mem Init Status       */

/*
 * Correct offsets from SPNU499C Table 2-54:
 *   MINITGCR  0xFFFFFF5C
 *   MSIENA    0xFFFFFF60
 *   MSTCGSTAT 0xFFFFFF68
 */
#undef  SYS1_MINITGCR
#undef  SYS1_MSIENA
#undef  SYS1_MSTCGSTAT
#define SYS1_MINITGCR      REG32(0xFFFFFF5CU)
#define SYS1_MSIENA        REG32(0xFFFFFF60U)
#define SYS1_MSTCGSTAT     REG32(0xFFFFFF68U)

/*  Reset / status */
#define SYS1_SYSESR        REG32(0xFFFFFFE4U)  /* System Exception Status       */
#define SYS1_GLBSTAT       REG32(0xFFFFFF04U)  /* Global Status (OSCFAIL etc.)  */

/* SYS1_CSDIS / CSDISSET / CSDISCLR bit positions (clock sources) */
#define CLK_SRC_OSC        (1U << 0)   /* Main oscillator                */
#define CLK_SRC_PLL1       (1U << 1)   /* PLL1                           */
#define CLK_SRC_EXTCLKIN1  (1U << 3)   /* EXTCLKIN1                      */
#define CLK_SRC_LPO_LOW    (1U << 4)   /* Low-power oscillator (low)     */
#define CLK_SRC_LPO_HIGH   (1U << 5)   /* Low-power oscillator (high)    */
#define CLK_SRC_PLL2       (1U << 6)   /* PLL2                           */
#define CLK_SRC_EXTCLKIN2  (1U << 7)   /* EXTCLKIN2                      */

/* SYS1_GHVSRC – source index values written to bits [27:24], [19:16], [3:0] */
#define GHVSRC_OSCIN       0U
#define GHVSRC_PLL1        1U
#define GHVSRC_EXTCLKIN1   3U
#define GHVSRC_LPO_LOW     4U
#define GHVSRC_LPO_HIGH    5U
#define GHVSRC_PLL2        6U
#define GHVSRC_EXTCLKIN2   7U
#define GHVSRC_VCLK        9U   /* used for VCLKA fields only */

/* SYS1_CLKCNTL bit/field definitions */
#define CLKCNTL_PENA       (1U << 8)   /* Peripheral clock enable        */
/* VCLKR [27:24] – VCLK = HCLK / (VCLKR+1), write 1 for /2             */
/* VCLK2R [19:16] – same for VCLK2                                       */

/* SYS1_MINITGCR values */
#define MINITGCR_ENABLE    0x0AU
#define MINITGCR_DISABLE   0x05U

/* SYS1_MSTCGSTAT bit */
#define MSTCGSTAT_MINIDONE (1U << 8)

/* SYS1_MSIENA memory select bits */
#define MSIENA_SRAM        (1U << 0)   /* Internal SRAM (TCRAM)         */

/* SYS1_GLBSTAT bits */
#define GLBSTAT_OSCFAIL    (1U << 0)
#define GLBSTAT_RFSLIP     (1U << 8)
#define GLBSTAT_FBSLIP     (1U << 9)

/* SYS1_SYSESR bits */
#define SYSESR_PORST       (1U << 0)   /* Power-on reset                */
#define SYSESR_EXTRST      (1U << 3)   /* External reset                */
#define SYSESR_SWRST       (1U << 4)   /* Software reset                */
#define SYSESR_CPURST      (1U << 5)   /* CPU reset (data abort etc.)   */
#define SYSESR_WDRST       (1U << 13)  /* Watchdog reset                */
#define SYSESR_RSTALL      0x00006F8FU /* All clearable bits            */

/* ================================================================== */
/*  PCR1 – Peripheral Central Resource 1   base: 0xFFFF1000           */
/*  SPNU499C §2.5.3                                                    */
/* ================================================================== */
#define PCR1_BASE           0xFFFF1000U

#define PCR1_PMPROTSET0    REG32(PCR1_BASE + 0x00U)
#define PCR1_PMPROTSET1    REG32(PCR1_BASE + 0x04U)
#define PCR1_PSPWRDWNSET0  REG32(PCR1_BASE + 0xA0U)  /* Power-down Set  frame 0       */
#define PCR1_PSPWRDWNSET1  REG32(PCR1_BASE + 0xA4U)  /* Power-down Set  frame 1       */
#define PCR1_PSPWRDWNCLR0  REG32(PCR1_BASE + 0xA8U)  /* Power-down Clr  frame 0       */
#define PCR1_PSPWRDWNCLR1  REG32(PCR1_BASE + 0xACU)  /* Power-down Clr  frame 1       */
#define PCR1_PSPWRDWNCLR2  REG32(PCR1_BASE + 0xB0U)  /* Power-down Clr  frame 2       */
#define PCR1_PSPWRDWNCLR3  REG32(PCR1_BASE + 0xB4U)  /* Power-down Clr  frame 3       */

/* ================================================================== */
/*  IOMM – I/O Multiplexing Module          base: 0xFFFF1C00          */
/*  SPNU499C §4                                                        */
/* ================================================================== */
#define IOMM_BASE           0xFFFF1C00U

#define IOMM_KICK0         REG32(IOMM_BASE + 0x38U)  /* Kicker 0 – unlock sequence    */
#define IOMM_KICK1         REG32(IOMM_BASE + 0x3CU)  /* Kicker 1 – unlock sequence    */

/* IOMM unlock / lock magic values (SPNU499C §4.5.3-4) */
#define IOMM_KICK0_UNLOCK  0x83E70B13U
#define IOMM_KICK1_UNLOCK  0x95A4F1E0U
#define IOMM_KICK0_LOCK    0x00000000U

/*
 * Pin Multiplexing Control Registers – PINMMRnn
 * Base: 0xFFFF1C00 + 0x110, stride 4 bytes (SPNU499C §4.5.12, Table 4-22)
 *
 * Each register controls 4 pins (one byte per pin).
 * Write the desired function value (0–7) into the appropriate byte.
 *
 * GIOA[0] is controlled by PINMMR3[16:23] (byte 2), function 1 = GIO
 * SPNU499C Table 4-22 "Signal Multiplexing" – verify pin/byte for your
 * specific pin before use.
 */
#define IOMM_PINMMR(n)     REG32(IOMM_BASE + 0x110U + ((n) * 4U))

/* ================================================================== */
/*  GIO – General-Purpose I/O              base: 0xFFF7BC00           */
/*  SPNU499C §29 (p. 1029)                                             */
/* ================================================================== */
#define GIO_BASE            0xFFF7BC00U

#define GIO_GCR0           REG32(GIO_BASE + 0x00U)  /* Global Control             */
#define GIO_INTDET         REG32(GIO_BASE + 0x08U)  /* Interrupt Detect (edge)    */
#define GIO_POL            REG32(GIO_BASE + 0x0CU)  /* Interrupt Polarity         */
#define GIO_ENASET         REG32(GIO_BASE + 0x10U)  /* Interrupt Enable Set       */
#define GIO_ENACLR         REG32(GIO_BASE + 0x14U)  /* Interrupt Enable Clear     */
#define GIO_LVLSET         REG32(GIO_BASE + 0x18U)  /* Interrupt Priority Set     */
#define GIO_LVLCLR         REG32(GIO_BASE + 0x1CU)  /* Interrupt Priority Clear   */
#define GIO_FLG            REG32(GIO_BASE + 0x20U)  /* Interrupt Flag             */
#define GIO_OFF1           REG32(GIO_BASE + 0x24U)  /* Interrupt Offset A         */
#define GIO_OFF2           REG32(GIO_BASE + 0x28U)  /* Interrupt Offset B         */
#define GIO_EMU1           REG32(GIO_BASE + 0x2CU)  /* Emulation 1                */
#define GIO_EMU2           REG32(GIO_BASE + 0x30U)  /* Emulation 2                */

/* Port A registers */
#define GIOA_DIR           REG32(GIO_BASE + 0x34U)  /* Direction (1=out, 0=in)    */
#define GIOA_DIN           REG32(GIO_BASE + 0x38U)  /* Data Input                 */
#define GIOA_DOUT          REG32(GIO_BASE + 0x3CU)  /* Data Output                */
#define GIOA_SET           REG32(GIO_BASE + 0x40U)  /* Data Set  (set bit high)   */
#define GIOA_CLR           REG32(GIO_BASE + 0x44U)  /* Data Clear (set bit low)   */
#define GIOA_PDR           REG32(GIO_BASE + 0x48U)  /* Open-Drain (1=OD, 0=PP)    */
#define GIOA_PULDIS        REG32(GIO_BASE + 0x4CU)  /* Pull Disable (1=disable)   */
#define GIOA_PSL           REG32(GIO_BASE + 0x50U)  /* Pull Select (1=up, 0=down) */

/* Port B registers */
#define GIOB_DIR           REG32(GIO_BASE + 0x54U)
#define GIOB_DIN           REG32(GIO_BASE + 0x58U)
#define GIOB_DOUT          REG32(GIO_BASE + 0x5CU)
#define GIOB_SET           REG32(GIO_BASE + 0x60U)
#define GIOB_CLR           REG32(GIO_BASE + 0x64U)
#define GIOB_PDR           REG32(GIO_BASE + 0x68U)
#define GIOB_PULDIS        REG32(GIO_BASE + 0x6CU)
#define GIOB_PSL           REG32(GIO_BASE + 0x70U)

/* ------------------------------------------------------------------ */
/*  Function prototypes                                                 */
/* ------------------------------------------------------------------ */
void sys_init_clocks(void);
void sys_init_peripherals(void);
void gio_init_porta_pin_output(uint32_t pin);
void gio_set(uint32_t pin);
void gio_clear(uint32_t pin);
void gio_toggle(uint32_t pin);
void tms570_system_init(void);

#endif /* TMS570_INIT_H */
