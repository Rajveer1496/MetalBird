#ifndef DEBUG_H
#define DEBUG_H

#include <stdint.h>

void systick_delay(uint32_t delay);
void usart1_str_send(char * str);
void usart1_num_send(uint32_t num);

#endif