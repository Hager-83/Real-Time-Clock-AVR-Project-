/*
 * Timer_CTC_Mode.h
 *
 * Created: 01/07/2025 03:09:28 م
 *  Author: Hager
 */ 


#ifndef TIMER_CTC_MODE_H_
#define TIMER_CTC_MODE_H_


void TIMER_CTC_INIT_INTERRUPT(void);
void TIMER_WAVE_nonPWM(void);
void TIMER_WAVW_FAST_PWM(void);
void TIMER_WAVE_PHASECORRECTPWM(void);
void TIMER2_OVERFLOW_INIT_INTERRUPT(void);
#endif /* TIMER_CTC_MODE_H_ */