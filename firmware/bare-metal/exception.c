// Handlers must never return in a way that re runs the fault

#include <stdint.h>
#include "regs.h"
#include "debug.h"

volatile uint32_t systick_timer = 0;

void exce_NMI(void){
    usart1_str_send("NMI Fault\r\n");
}

void exce_HARD_FAULT(uint32_t sp){
    // Get stacked PC value
    usart1_str_send("SP Value: ");
    usart1_num_send(sp);
    usart1_str_send("\r\n");

    usart1_str_send("PC Value: ");
    usart1_num_send(*(uint32_t *)(sp + 0x18));
    usart1_str_send("\r\n");
    // Print full CFSR (FSR+BFSR+MMFSR)
}

void exce_MEM_FAULT(){
    usart1_str_send("MEM Fault\r\n");
}

void exce_BUS_FAULT(){
    usart1_str_send("BUS Fault\r\n");
}

void exce_USAGE_FAULT(){
    usart1_str_send("USAGE \r\n");
}

void exce_SVCall(){
    usart1_str_send("SVCall \r\n");
}

void exce_PendSV(){
    usart1_str_send("PendSV \r\n");
}

void exce_Systick(void){
    if(systick_timer >= 0xFFFFFFFE) systick_timer=0;
    systick_timer++;
    // if(systick_timer % 1000 == 0) usart1_str_send("1 sec elapsed\r\n");
}

void exce_Default_IRQ(uint32_t irq){
    usart1_str_send("Default Handler\r\n");
    return;
}
