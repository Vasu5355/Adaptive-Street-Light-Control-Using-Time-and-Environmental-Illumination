/*------------------------------------------------------------------------------
File   : rtc.c
Purpose: Initialize the Real-Time Clock (RTC) of LPC2148 using an external
         32.768 kHz crystal and display hours, minutes, and seconds on LCD.
--------------------------------------------------------------------------------*/
#include <LPC214x.h>
#include "lcd.h"
#include "lcd_definesh.h"
#include "rtc_defines.h"

void Init_rtc(void){
	
	/*
	SFR:CCR
        31:5           4             3:2         1               0
    ----------------------------------------------------------------------
    |          |                |          |            |                |
    | RESERVED |     CLKSRC     | RESERVED |   CTCRST   |     CLKEN      |
    | (Unused) | (Clock Source) | (Unused) | (CTC Reset)| (Clock Enable) |
    |          |                |          |            |                |
    ----------------------------------------------------------------------

    Bit 0      (CLKEN)    : 1 = Enable RTC time counters
                            0 = Disable RTC time counters (freezes time)

    Bit 1      (CTCRST)   : 1 = Reset Clock Tick Counter (CTC) to 0
                            0 = Normal counting operation

    Bits 3:2   (RESERVED) : Reserved (Do not write 1)

    Bit 4      (CLKSRC)   : 1 = Use external 32.768 kHz crystal oscillator
                            0 = Use internal PCLK prescaler (PREINT & PREFRAC)

    Bits 31:5  (RESERVED) : Reserved (Do not write 1)
	*/

	
	//CCR=CTCRST;
	CCR|=CLKEN;        										// Enable RTC 
	CCR|=CLKSRC;			 										// Select 32.768kHz external crystal
	
	// If no external crystal is present, comment out CCR|=1<<4; and uncomment below:
	/*PREINT=RTC_PREINT;     							// For 15MHz PCLK
	PREFRAC=RTC_PREFRAC;*/
	
}



// Function to read RTC time registers and display them on an LCD in HH:MM:SS format
void rtc_lcd()
{
    CmdLCD(GOTO_LINE1_POS0);    // Move the LCD cursor to the start of the first line (Row 1, Column 0)
    
    CharLCD((HOUR / 10) + 48);  // Extract the tens digit of the hour and add 48 ('0') to convert to ASCII
    CharLCD((HOUR % 10) + 48);  // Extract the ones digit of the hour and convert to ASCII
    CharLCD(':');               // Display a colon separator between hours and minutes
    
    CharLCD((MIN / 10) + 48);   // Extract the tens digit of the minutes and convert to ASCII
    CharLCD((MIN % 10) + 48);   // Extract the ones digit of the minutes and convert to ASCII
    CharLCD(':');               // Display a colon separator between minutes and seconds
    
    CharLCD((SEC / 10) + 48);   // Extract the tens digit of the seconds and convert to ASCII
    CharLCD((SEC % 10) + 48);   // Extract the ones digit of the seconds and convert to ASCII
}

