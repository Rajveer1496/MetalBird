#include <stdint.h>
#include "regs.h"
#include "debug.h"

void main(void){
    usart1_str_send("In Main function\r\n");

    while(1){
        systick_delay(250u);
        GPIOB->BSRR = (1u<<13);
        systick_delay(250u);
        GPIOB->BSRR = (1u<<(13+16));
    }

    return;
}