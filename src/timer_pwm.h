#ifndef TIMER_PWM_H
#define TIMER_PWM_H

#include <stdint.h>

void Timer_Duration_Init(void);
void Timer_Duration_Reset(void);
uint32_t Timer_GetElapsedSeconds(void); // Menghitung lama tumpukan (bisa dipercepat saat demo)

void PWM_Indicator_Init(void);
void PWM_SetLedDuty(uint8_t percent);   // 0 - 100% kecerahan LED peringatan
void PWM_SetBuzzer(uint8_t active);     // 1 = buzzer menyala, 0 = mati

#endif

