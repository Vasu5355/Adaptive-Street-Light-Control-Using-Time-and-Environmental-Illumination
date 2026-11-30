// System Clock Definitions
#define FOSC        12000000                              // 12 MHz External Crystal
#define CCLK        (FOSC * 5)                            // 60 MHz CPU Clock (with PLL M = 5)
#define PCLK        (CCLK / 4)                            // 15 MHz Peripheral Clock (VPBDIV = 0x00)

// ADC Clock Macros (Max ADC clock = 4.5 MHz)
#define ADC_CLK 3000000
#define ADC_CLKDIV  ((PCLK/ADC_CLK)-1)                // Evaluates to 3 (15MHz / (3+1) = 3.75MHz)


//defines for ADCR sfr
#define CLKDIV_BITS        8//8-15
#define PDN_BIT            21
#define ADC_CONV_START_BIT 24

//defines for ADDR sfr
#define DIGITAL_DATA_BITS  6 //6-15
#define DONE_BIT           31
