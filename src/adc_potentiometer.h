#ifndef ADC_POTENTIOMETER_H
#define ADC_POTENTIOMETER_H

#include <stdint.h>

void ADC_Pot_Init(void);
uint16_t ADC_Pot_ReadRaw(void);      // Mengembalikan nilai mentah 0 - 4095
uint8_t ADC_Pot_GetPercentage(void); // Mengembalikan kapasitas 0 - 100 (%)

#endif

