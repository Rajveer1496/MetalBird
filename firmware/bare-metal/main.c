#include <stdint.h>
#include "regs.h"
#include "debug.h"

extern void motor_set(uint16_t * motor_throttle);
extern uint16_t dshot_frame(uint16_t throttle,int telem);
extern volatile uint32_t systick_timer;

extern uint8_t i2c2_read(uint8_t SlaveAddr, uint8_t SlaveReg, uint8_t * data, int dataLen);
extern uint8_t i2c2_read_byte(uint8_t SlaveAddr, uint8_t SlaveReg);
extern void i2c2_write_byte(uint8_t SlaveAddr, uint8_t SlaveReg, uint8_t data);
extern void i2c2_write(uint8_t SlaveAddr, uint8_t SlaveReg, uint8_t * data, int dataLen);
extern void mpu6500_init();
extern uint8_t usart2_recive_byte();
extern uint8_t elrs_byte;
extern volatile uint16_t elrs_data[16];
extern volatile uint32_t ore_count;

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

void mainn(void){
    usart1_str_send("In Main function\r\n");

    // uint16_t init_throttle[4] = {0};
    // motor_set(init_throttle);

    // uint32_t temp=0;
    // // while(1);
    // temp = systick_timer;
    // while((systick_timer - temp) < 4000);
    // uint16_t motor_throttle1[4] = {48,48,48,48};

    // int dir = 1;
    
    // while(1){
    //     temp = systick_timer;
    //     while((systick_timer - temp) < 5);
    //     speed_inc(motor_throttle1,&dir);
    // }

    // mpu6500_init();

    while(1){
        // CLEAR_USART

        // uint8_t values[14];
        // i2c2_read(0x68,0x3B,values,14);

        // for(int i=0;i<14;i++){
        //     usart1_num_send(values[i]);
        //     usart1_str_send("\r\n");
        // }

        // usart1_str_send("\r\n");
        // usart1_num_send(i2c2_read_byte(0x68,0x3B));
        // usart1_str_send("\r\n");
        // usart1_num_send(i2c2_read_byte(0x68,0x45));
        // usart1_str_send("\r\n");

        systick_delay(100);
        CLEAR_USART
        for(int i=0;i<16;i++){
            // usart1_num_send(elrs_frames[i]);
            // usart1_str_send("Channel ");
            // usart1_str_send((char *)((char)(i+48)));
            // usart1_str_send(": ");
            usart1_num_send(elrs_data[i]);
            usart1_str_send("\r\n");
        }
        usart1_str_send("\r\n");
        usart1_num_send(ore_count);


        // usart1_num_send(elrs_byte);
        // usart1_str_send("\r\n");
    }
    

    return;
}