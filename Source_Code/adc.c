/*------------------------------------------------------------------------------
File   : adc.c
Purpose: Initialize ADC0, read the analog input, convert the digital result
         into voltage, and display the ADC value on the LCD.
--------------------------------------------------------------------------------*/

#include <LPC214X.h>
#include "lcd.h"
#include "lcd_definesh.h"
#include "adc_defines.h"



void Init_adc(unsigned int channel){
	
/*
		SFR :ADCR
	
					27            	26:24							  21				     19:17				 16						15:8 				     7:0
		-----------------------------------------------------------------------------------------------------------------
		|              |                  |                 |            |             |               |                |
		|	    EDGE     |      START       |       PDN       |    CLKS    |    BURST    |    CLKDIV     |      SEL       |
		|(Trigger Edge)|(Start Conversion)|(Power Down Mode)|(Resolution)|( Burst Mode)|(Clock Divisor)|(Channel Select)|
		|					     |                  |                 |            |             |               |                |
		-----------------------------------------------------------------------------------------------------------------
		
	 Bits 7:0   (SEL)    : Bit 0 = AD0.0, Bit 1 = AD0.1 ... Bit 7 = AD0.7
                         (In software-controlled mode, only 1 bit should be 1)
  
   Bits 15:8  (CLKDIV) : ADC Clock = PCLK / (CLKDIV + 1) (Must be <= 4.5 MHz)
  
   Bit 16     (BURST)  : 0 = Software-controlled conversion (11 clocks)
                         1 = Hardware repeated conversions (Burst mode)
  
   Bits 19:17 (CLKS)   : Resolution / Clocks per conversion (Burst mode only)
                         000 = 11 clocks (10-bit resolution)
  
   Bit 21     (PDN)    : 1 = ADC is operational (Power ON)
                         0 = ADC is in power-down mode (Power OFF)
  
   Bits 26:24 (START)  : (Used when BURST = 0)
                         000 = No start (stop conversion)
                         001 = Start conversion now
  
   Bit 27     (EDGE)   : Trigger Edge (Used when START = 010 to 111)
                         1 = Falling edge, 0 = Rising edge
	
*/
	PINSEL1&=~(3<<((28-16)*2));          // Clear bits 23:22 in PINSEL1 for P0.27
	PINSEL1|=((1<<((28-16)*2)));				 // Configure P0.27 as AD0.0
	AD0CR=0x00000000;										 // Reset ADC0 Control Register
	AD0CR|=1<<channel;									 // Select ADC channel (Channel 0)
	AD0CR|=ADC_CLKDIV<<CLKDIV_BITS; 		 // Set CLKDIV to 3 (scales PCLK to <= 4.5 MHz)
	AD0CR|=1<<PDN_BIT;							     // Power ON the ADC (PDN = 1)
}


float adc(void){
/*
		SFR:ADGDR
		
          31          30             26:24                 15:6                5:0
    -----------------------------------------------------------------------------------
    |            |           |                   |                      |             |
    |    DONE    |  OVERRUN  |        CHN        |        RESULT        |  RESERVED   |
    |(Conv Done) |(Data Lost)|(Converted Channel)| (10-bit ADC Output)  | (Unused)    |
    |            |           |                   |                      |             |
    -----------------------------------------------------------------------------------

    Bits 5:0   (RESERVED) : Unused bits (always read as 0)

    Bits 15:6  (RESULT)   : 10-bit digital conversion result (0 to 1023)
                            (Extracted using: (AD0GDR >> 6) & 0x3FF)

    Bits 26:24 (CHN)      : Channel number (0 to 7) from which RESULT was converted

    Bit 30     (OVERRUN)  : 1 = Previous conversion data was overwritten before reading
                            0 = Normal operation

    Bit 31     (DONE)     : 1 = A/D conversion is complete (Cleared when AD0GDR is read)
                            0 = Conversion in progress / not complete
*/

		unsigned int res;
		float v;

		AD0CR |= 1 << ADC_CONV_START_BIT;                   // Start ADC conversion on the selected channel
		while(((AD0GDR >> DONE_BIT) & 1) == 0);   					// Wait until the DONE bit becomes 1, indicating conversion is complete
		res = ((AD0GDR >> DIGITAL_DATA_BITS) & 0x3FF);      // Extract the 10-bit ADC result from bits 6-15
		v = (res * 3.3) / 1023;             								// Convert the ADC digital value into voltage (0-3.3V)
		
		CmdLCD(GOTO_LINE1_POS0+10);            							// Move LCD cursor to the beginning of the second line
		StrLCD("LDR:");                 								    // Display the label LDR on the LCD
		CmdLCD(GOTO_LINE1_POS0+13);        								  // Move LCD cursor to position 4 on the second line
		//U32LCD(res);                       								// Display the ADC digital value on the LCD
		F32LCD(v,1);                        								// Display the calculated voltage with 1 decimal place (currently commented out)
		
		return v;                           								// Return the calculated voltage
}
