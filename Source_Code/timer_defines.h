/*--------------------------------------------------------------------------
TIMER0 CONTROL REGISTER BIT DEFINITIONS
----------------------------------------------------------------------------*/



/*

	SFR:T0TCR (Timer0 Control Register)
            31:2               1           0
    -------------------------------------------
    |      RESERVED    |    CRST      |  CEN  |
    |                  | (Counter     |(Count |
    |                  |  Reset)      |Enable)|
    -------------------------------------------

    Bit 0 (CEN)  : 1 = Enable Timer0
                   0 = Disable Timer0

    Bit 1 (CRST) : 1 = Reset TC and PC
                   0 = Normal operation

*/


/*

	SFR: T0MCR (Timer0 Match Control Register)
        31:12       11:9       8:6       5:3       2:0
    ------------------------------------------------------
    |  RESERVED  |    MR3    |   MR2   |   MR1   |  MR0   |
    ------------------------------------------------------

    MR0 (Bits 2:0):

    Bit 0 : Interrupt on MR0
            1 = Generate interrupt
            0 = No interrupt

    Bit 1 : Reset on MR0
            1 = Reset TC when MR0 matches
            0 = No reset

    Bit 2 : Stop on MR0
            1 = Stop Timer0 when MR0 matches
            0 = Continue counting

    MR1 (Bits 5:3)  : Match control for MR1
    MR2 (Bits 8:6)  : Match control for MR2
    MR3 (Bits 11:9) : Match control for MR3
		
*/



// T0TCR (Timer Control Register) bits
#define TIMER0_ENABLE 0x01  								//Bit 0 = 1 -> Enable Timer Counter (TC) and Prescale Counter (PC)
#define TIMER0_RST    0x02  								//Bit 1 = 1 -> Reset TC & PC to 0 (auto-clears after write)

// T0MCR (Match Control Register) bits
#define TIMER0_INT_ON_MR0  0x01 						//Interrupt on MR0 match
#define TIMER0_RST_ON_MR0  0x02  						//Reset TC on MR0 match
#define TIMER0_STOP_ON_MR0 0x04  						//Stop TC on MR0 match
