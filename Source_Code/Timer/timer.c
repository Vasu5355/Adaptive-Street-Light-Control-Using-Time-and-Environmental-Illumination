/*-----------------------------------------------------------------------------
File   : timer.c
Purpose: Initialize and configure Timer0 of LPC2148 to generate a time delay
         using the prescaler and match register. Stop the timer when the
         Timer Counter reaches the match value.
-------------------------------------------------------------------------------*/

#include <LPC21xx.h>
#include "types.h"
#include "timer_defines.h"

void InitTimer0(void)
{
    T0TCR = TIMER0_RST;            // Reset Timer0 counter (TC) and prescale counter (PC)
    T0MCR = TIMER0_STOP_ON_MR0;    // Configure Timer0 to stop when TC matches MR0
}


void start_timer(unsigned int sec)
{
    T0MR0 = sec;                   // Set Match Register 0 value to seconds
    T0PR = 15000000 - 1;         	 // Set prescaler so that one timer count takes approximately 1 second assuming PCLK = 15 MHz
    T0TC = 0;                      // Clear Timer Counter before starting
    T0TCR = TIMER0_ENABLE;         // Enable Timer0 counting
}
