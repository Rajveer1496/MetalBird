#ifndef DEBUG_H
#define DEBUG_H

#include <stdint.h>

void systick_delay(uint32_t delay);
void usart1_str_send(char * str);

#endif