/*----------------------------------------------------------------------------
File   : edit.c
Purpose: Provide an RTC editing menu using a 4x4 keypad to modify hours,
         minutes, and seconds, validate the entered values, and update LED
         status according to the modified RTC time.
------------------------------------------------------------------------------*/

#include <LPC21xx.h>
#include "lcd.h"
#include "lcd_definesh.h"
#include "delay.h"
#include "kpm.h"
#include "led_status.h"

#define KPM_TIMEOUT  0xFF   // 255: outside valid 0–99 range so it never collides with HH/MM/SS

void edits(void)
	{
	unsigned char last;
	unsigned int num=0;
	unsigned int op;
		CmdLCD(CLEAR_LCD);
		StrLCD("Edit RTC");
		delay_ms(500);
		do{
			CmdLCD(CLEAR_LCD);
			StrLCD("1.HH2.MM3.SS4.Exit");			// Display menu: 1=Hours, 2=Minutes, 3=Seconds, 4=Exit
			op=ReadNum();											// Read single-digit menu choice from keypad
			delay_ms(200);
			CmdLCD(CLEAR_LCD);
			if (op == 1)											// Option 1: Edit Hours
				{                 		
            StrLCD("Enter hours:");     
            ReadNum2(&num, &last);      // Read multi-digit number from keypad into 'num'
            if (num <= 23) 
							HOUR = num;  							// Update RTC HOUR register only if valid (0–23)
        }
			else if (op == 2)									// Option 2: Edit Minutes
				{           
            StrLCD("Enter Minutes:");   
            ReadNum2(&num, &last);      // Read multi-digit number from keypad into 'num'
            if (num <= 59) 
							MIN = num;   							// Update RTC MIN register only if valid (0–59)
        } 
			else if (op == 3)									// Option 3: Edit Seconds
				{           
            StrLCD("Enter Seconds:");   
            ReadNum2(&num, &last);      // Read multi-digit number from keypad into 'num'
            if (num <= 59) 
							SEC = num;   							// Update RTC SEC register only if valid (0–59)
        }
			else if(op==KPM_TIMEOUT)
				{
					break;
				}
			led_status();											// Update LED status based on newly edited time
		}while(op!=4);
}
