#ifndef EXTI_BUTTONS_H
#define EXTI_BUTTONS_H

#include <stdint.h>

void EXTI_Buttons_Init(void);
uint8_t Button_IsResetPressed(void); // Flag tombol Reset/Kosongkan ditekan
void Button_ClearResetFlag(void);
uint8_t Button_IsMuteActive(void);   // Status toggle Mute/Snooze (0 = aktif bunyi, 1 = mute)

#endif

