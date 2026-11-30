// System Clock Definitions
#define FOSC        12000000                              // 12 MHz External Crystal
#define CCLK        (FOSC * 5)                            // 60 MHz CPU Clock (with PLL M = 5)
#define PCLK        (CCLK / 4)                            // 15 MHz Peripheral Clock (VPBDIV = 0x00)

// Note: If PCLK is 60MHz, ((60000000 / 4500000)) = 13 (60MHz / (13+1) = 4.28MHz)

// RTC Prescaler Macros (Generates 1 Hz from PCLK)
#define RTC_PREINT  ((int)(PCLK / 32768) - 1)            // Evaluates to 456 for 15 MHz PCLK
#define RTC_PREFRAC (PCLK - ((RTC_PREINT + 1) * 32768))  // Evaluates to 25024 for 15 MHz PCLK

// CCR (Clock Control Register) bits 
#define CLKEN      (1 << 0)   									 				 // 1 = Time counters enabled, 0 = disabled */
#define CTCRST     (1 << 1)                     				 // 1 = CTC prescaler counter reset */
#define CLKSRC     (1 << 4)                     				 // 1 = 32.768 kHz external oscillator, 0 = PCLK prescaler */
