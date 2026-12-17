#include <stdint.h>
#include "regs.h"
#include "debug.h"

extern void motor_set(uint16_t * motor_throttle);
extern uint16_t dshot_frame(uint16_t throttle,int telem);
extern volatile uint32_t systick_timer;

void debug_break(void){
    return;
}

void speed_inc(uint16_t * motor_throttle, int * dir){
    if(*dir == 0){ //decrease speed
        if(motor_throttle[0] <= 48u) *dir = 1;
        else{
            for(int i=0;i<4;i++){
                motor_throttle[i] -=1;
            }
        }
    }else if(*dir == 1){ // increase speed
        if(motor_throttle[0] >= 2047u) *dir = 0;
        else{
            for(int i=0;i<4;i++){
                motor_throttle[i] +=1;
            }
        }
    }
    motor_set(motor_throttle);
}

void main(void){
    usart1_str_send("In Main function\r\n");

    uint16_t init_throttle[4] = {0};
    motor_set(init_throttle);

    uint32_t temp=0;
    // while(1);
    temp = systick_timer;
    while((systick_timer - temp) < 4000);
    uint16_t motor_throttle1[4] = {48,48,48,48};

    int dir = 1;
    
    while(1){
        temp = systick_timer;
        while((systick_timer - temp) < 5);
        speed_inc(motor_throttle1,&dir);
    }

    return;
}