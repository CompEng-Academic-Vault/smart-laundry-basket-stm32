#ifndef SERIAL_COMM_H
#define SERIAL_COMM_H

#include <stdint.h>

void Serial_UI_Init(void);
void Serial_UI_Update(uint8_t capacity_pct, uint32_t elapsed_sec, const char *status_text, uint8_t is_muted);

#endif

