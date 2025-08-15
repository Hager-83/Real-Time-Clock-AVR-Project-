/*
 * Real_Time_Clk.c
 *
 * Created: 03/07/2025 05:40:41 م
 *  Author: Hager
 */ 


//#include <avr/io.h>
#define  FCPU 8000000UL
#include "util/delay.h"
#include <avr/interrupt.h>
#include "std_macros.h"
#include "std_types.h"
#include "Keypad.h"
#include "LCD.h"


volatile uint8 sec_counter = 0;
uint8 min_counter = 0;
uint8 hour_counter = 0;
uint8 val;
uint8 first_digit; 
uint8 sec_digit;

int main(void)
{
	KEYPAD_INIT();
	LCD_INIT();
	SEVEN_SEG_INIT('B');
	SET_BIT(DDRC, GPIO_PIN0);
	SET_BIT(DDRC, GPIO_PIN1);
	SET_BIT(DDRC, GPIO_PIN2);
	SET_BIT(DDRC, GPIO_PIN3);
	SET_BIT(DDRC, GPIO_PIN4);
	SET_BIT(DDRC, GPIO_PIN5);
	
	LCD_SEND_STRING("Press 1 for ");
	LCD_MOVE_CURSOR(2,1);
	LCD_SEND_STRING("set clock");
	TIMER2_OVERFLOW_INIT_INTERRUPT();
	
    while(1)
    {
        //TODO:: Please write your application code 
		val = KEYPAD_CHECK_PRESS();
		if(NOT_PRESSED != val)
		{
			if( '1' == val)
			{
				/* SET HOURS */
				LCD_CLR_SCREEN();
				LCD_SEND_STRING("Hours = --");
				LCD_MOVE_CURSOR(1,9);
				_delay_ms(3000);
				do 
				{
					first_digit = KEYPAD_CHECK_PRESS();
				} while (NOT_PRESSED == first_digit);
				LCD_SEND_CAHR(first_digit);
				_delay_ms(3000);
				do 
				{
					sec_digit = KEYPAD_CHECK_PRESS();
				} while (NOT_PRESSED == sec_digit);
				LCD_SEND_CAHR(sec_digit);
				_delay_ms(3000);
				hour_counter = (first_digit-48)*10 + (sec_digit-48);
				LCD_CLR_SCREEN();
				
				/* SET MINUTES */
				LCD_SEND_STRING("Minutes = --");
				LCD_MOVE_CURSOR(1,11);
				_delay_ms(3000);
				do 
				{
					first_digit = KEYPAD_CHECK_PRESS();
				} while (NOT_PRESSED == first_digit);
				LCD_SEND_CAHR(first_digit);
				_delay_ms(3000);
				do 
				{
					sec_digit = KEYPAD_CHECK_PRESS();
				} while (NOT_PRESSED == sec_digit);
				LCD_SEND_CAHR(sec_digit);
				_delay_ms(3000);
				min_counter = (first_digit-48)*10 + (sec_digit-48);
				LCD_CLR_SCREEN();
				
				/* SET Seconds */
				LCD_SEND_STRING("Seconds = --");
				LCD_MOVE_CURSOR(1,11);
				_delay_ms(3000);
				do
				{
					first_digit = KEYPAD_CHECK_PRESS();
				} while (NOT_PRESSED == first_digit);
				LCD_SEND_CAHR(first_digit);
				_delay_ms(3000);
				do
				{
					sec_digit = KEYPAD_CHECK_PRESS();
				} while (NOT_PRESSED == sec_digit);
				LCD_SEND_CAHR(sec_digit);
				_delay_ms(3000);
				sec_counter = (first_digit-48)*10 + (sec_digit-48);
				LCD_CLR_SCREEN();
				
				/* default */
				LCD_SEND_STRING("Set 1 for ");
				LCD_MOVE_CURSOR(2,1);
				LCD_SEND_STRING("set clock");	
			}
			else
			{
				LCD_CLR_SCREEN();
				LCD_SEND_STRING("Wrong answer!");
				_delay_ms(4000);
				LCD_CLR_SCREEN();
				LCD_SEND_STRING("Set 1 for ");
				LCD_MOVE_CURSOR(2,1);
				LCD_SEND_STRING("set clock");
			}
		}
		
		/* Seconds display */
		SET_BIT(PORTC, GPIO_PIN1);
		SET_BIT(PORTC, GPIO_PIN2);
		SET_BIT(PORTC, GPIO_PIN3);
		SET_BIT(PORTC, GPIO_PIN4);
		SET_BIT(PORTC, GPIO_PIN5);
		CLR_BIT(PORTC, GPIO_PIN0);
		SEVEN_SEG_WRITE('B', sec_counter%10);
		_delay_ms(5);
		
		SET_BIT(PORTC, GPIO_PIN0);
		SET_BIT(PORTC, GPIO_PIN2);
		SET_BIT(PORTC, GPIO_PIN3);
		SET_BIT(PORTC, GPIO_PIN4);
		SET_BIT(PORTC, GPIO_PIN5);
		CLR_BIT(PORTC, GPIO_PIN1);
		SEVEN_SEG_WRITE('B', sec_counter/10);
		_delay_ms(5);
		
		/* Minutes display */
		SET_BIT(PORTC, GPIO_PIN0);
		SET_BIT(PORTC, GPIO_PIN1);
		SET_BIT(PORTC, GPIO_PIN3);
		SET_BIT(PORTC, GPIO_PIN4);
		SET_BIT(PORTC, GPIO_PIN5);
		CLR_BIT(PORTC, GPIO_PIN2);
		SEVEN_SEG_WRITE('B', min_counter%10);
		_delay_ms(5);
		
		SET_BIT(PORTC, GPIO_PIN0);
		SET_BIT(PORTC, GPIO_PIN1);
		SET_BIT(PORTC, GPIO_PIN2);
		SET_BIT(PORTC, GPIO_PIN4);
		SET_BIT(PORTC, GPIO_PIN5);
		CLR_BIT(PORTC, GPIO_PIN3);
		SEVEN_SEG_WRITE('B', min_counter/10);
		_delay_ms(5);
		
		/* Hours display */
		SET_BIT(PORTC, GPIO_PIN0);
		SET_BIT(PORTC, GPIO_PIN1);
		SET_BIT(PORTC, GPIO_PIN2);
		SET_BIT(PORTC, GPIO_PIN3);
		SET_BIT(PORTC, GPIO_PIN5);
		CLR_BIT(PORTC, GPIO_PIN4);
		SEVEN_SEG_WRITE('B', hour_counter%10);
		_delay_ms(5);
		
		SET_BIT(PORTC, GPIO_PIN0);
		SET_BIT(PORTC, GPIO_PIN1);
		SET_BIT(PORTC, GPIO_PIN2);
		SET_BIT(PORTC, GPIO_PIN3);
		SET_BIT(PORTC, GPIO_PIN4);
		CLR_BIT(PORTC, GPIO_PIN5);
		SEVEN_SEG_WRITE('B', hour_counter/10);
		_delay_ms(5);
		
		if(60 == sec_counter)
		{
			sec_counter = 0;
			min_counter++;
		}
		else {}
		if (60 == min_counter)
		{
			min_counter = 0;
			hour_counter++;
		}
		else{}
		if (24 == hour_counter)
		{
			hour_counter = 0;
		}		
			
    }
}

ISR (TIMER2_OVF_vect)
{
	sec_counter++;
}