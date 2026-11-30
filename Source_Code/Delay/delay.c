/*-----------------------------------------------------------------------------
File   : delay.c
Purpose: Generate software-based delays in microseconds, milliseconds, and
         seconds using simple loop-based delay functions.
-------------------------------------------------------------------------------*/

void delay_us(unsigned int dlyUS)
{
	for(dlyUS*=12;dlyUS>0;dlyUS--);       // Multiply the delay by 12 to generate an approximate microsecond delay
}
void delay_ms(unsigned int dlyMS)
{
for(dlyMS*=12000;dlyMS>0;dlyMS--);		 // Multiply the delay by 12000 to generate an approximate millisecond delay
}
void delay_s(unsigned int dlyS)
{
	for(dlyS*=12000000;dlyS>0;dlyS--);	 // Multiply the delay by 12000000 to generate an approximate second delay
}
