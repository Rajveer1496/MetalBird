// Handlers must never return in a way that re runs the fault

#include <stdint.h>
#include "regs.h"
#include "debug.h"

void exce_NMI(void){

}

void exce_HARD_FAULT(){

}

void exce_MEM_FAULT(){

}

void exce_BUS_FAULT(){

}

void exce_USAGE_FAULT(){

}

void exce_SVCall(){

}

void exce_PendSV(){

}

void exce_Systick(){

}

void exce_Default_IRQ(uint32_t irq){
    usart1_str_send("Default Handler\r\n");
    return;
}
