/*
 * Timer.c
 *
 * Created: 01/07/2025 03:11:56 م
 *  Author: Hager
 */ 

#include "std_macros.h"
#include "std_types.h"
#include <avr/io.h>
#include <avr/interrupt.h>

void TIMER_CTC_INIT_INTERRUPT(void)
{
	/* select CTC mode */
	SET_BIT(TCCR0, WGM01);
	/* load a value in OCR0 */
	OCR0 = 80;
	/* select timer clock */
	SET_BIT(TCCR0, CS00);
	SET_BIT(TCCR0, CS02);
	/* enable interrupt */
	sei();
	SET_BIT(TIMSK, OCIE0);
}

void TIMER_WAVE_nonPWM(void)
{
	/* Set OCR0 as output pin */
	SET_BIT(DDRB, GPIO_PIN3);
	/* Select CTC Mode */
	SET_BIT(TCCR0,WGM01);
	/* Load the value in OCR0 */
	OCR0 = 64;
	/* Select timer clk */
	SET_BIT(TCCR0, CS00);
	SET_BIT(TCCR0, CS02);
	/* Toggle OC0 on compare match */
	SET_BIT(TCCR0, COM00);
}
void TIMER_WAVW_FAST_PWM(void)
{
	/* set OC0 as output pin */
	SET_BIT(DDRB,GPIO_PIN3);
	/* select fast PWM mode*/
	SET_BIT(TCCR0,WGM00);
	SET_BIT(TCCR0,WGM01);
	/* load a value in OCR0 */
	OCR0= 64;
	/* select timer clock */
	SET_BIT(TCCR0,CS00);
	SET_BIT(TCCR0,CS02);
	/* Set OC0 on compare match, clear OC0 at BOTTOM,(inverting mode)*/
	SET_BIT(TCCR0,COM00);
	SET_BIT(TCCR0,COM01);
}

void TIMER_WAVE_PHASECORRECTPWM(void)
{
	/* set OC0 as output pin */
	SET_BIT(DDRB, GPIO_PIN3);
	/* select phase correct PWM mode*/
	SET_BIT(TCCR0,WGM00);
	/* load a value in OCR0 */
	OCR0=64;
	/* select timer clock */
	SET_BIT(TCCR0,CS00);
	SET_BIT(TCCR0,CS02);
	/* Set OC0 on compare match when up-counting. Clear OC0 on compare match when down counting.*/
	SET_BIT(TCCR0,COM00);
	SET_BIT(TCCR0,COM01);
}


void TIMER2_OVERFLOW_INIT_INTERRUPT(void)
{
	/* Select timer clk */
	SET_BIT(ASSR, AS2);
	/* Select pre scaler */
	SET_BIT(TCCR2, CS20);
	SET_BIT(TCCR2, CS22);  // 101 ==> 128
	/* Enable interrupt */
	sei();
	SET_BIT(TIMSK, TOIE2); 
}