#include <stdint.h>
#include "regs.h"
#include "debug.h"

extern void motor_set(uint16_t * motor_throttle);
extern uint16_t dshot_frame(uint16_t throttle,int telem);
extern volatile uint32_t systick_timer;

void main(void){
    usart1_str_send("In Main function\r\n");

    uint32_t temp=0;
    // while(1);
    temp = systick_timer;
    while((systick_timer - temp) < 5000);
    uint16_t motor_throttle1[4] = {48,48,48,48};
    uint16_t motor_throttle2[4] = {250,250,250,250};
    uint16_t motor_throttle3[4] = {500,500,500,500};
    uint16_t motor_throttle4[4] = {750,750,750,750};
    while(1){
        temp = systick_timer;
        while((systick_timer - temp) < 2000);
        motor_set(motor_throttle1);
        usart1_str_send("MOTOR SET TO 48\r\n");
        GPIOB->BSRR = (1u<<13);
        temp = systick_timer;
        while((systick_timer - temp) < 2000);
        motor_set(motor_throttle2);
        usart1_str_send("MOTOR SET TO 250\r\n");
        GPIOB->BSRR = (1u<<(13+16));
        temp = systick_timer;
        while((systick_timer - temp) < 2000);
        motor_set(motor_throttle3);
        usart1_str_send("MOTOR SET TO 500\r\n");
        GPIOB->BSRR = (1u<<13);
        temp = systick_timer;
        while((systick_timer - temp) < 2000);
        motor_set(motor_throttle4);
        usart1_str_send("MOTOR SET TO 750\r\n");
        GPIOB->BSRR = (1u<<(13+16));
    }

    // usart1_str_send("Throttle = 0, Telem = 0 : Frame = ");
    // usart1_num_send(dshot_frame(0,0));
    // usart1_str_send("\r\n");

    // usart1_str_send("Throttle = 48, Telem = 0 : Frame = ");
    // usart1_num_send(dshot_frame(48,0));
    // usart1_str_send("\r\n");

    // usart1_str_send("Throttle = 48, Telem = 1 : Frame = ");
    // usart1_num_send(dshot_frame(48,1));
    // usart1_str_send("\r\n");

    // usart1_str_send("Throttle = 1046, Telem = 0 : Frame = ");
    // usart1_num_send(dshot_frame(1046,0));
    // usart1_str_send("\r\n");

    // usart1_str_send("Throttle = 2047, Telem = 0 : Frame = ");
    // usart1_num_send(dshot_frame(2047,0));
    // usart1_str_send("\r\n");

    return;
}