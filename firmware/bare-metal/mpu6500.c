#include <stdint.h>
#include "regs.h"
#include "debug.h"


extern uint8_t i2c2_read_byte(uint8_t SlaveAddr, uint8_t SlaveReg);
extern void i2c2_write_byte(uint8_t SlaveAddr, uint8_t SlaveReg, uint8_t data);
extern void i2c2_write(uint8_t SlaveAddr, uint8_t SlaveReg, uint8_t * data, int dataLen);
extern uint8_t i2c2_read(uint8_t SlaveAddr, uint8_t SlaveReg, uint8_t * data, int dataLen);

#define MPU6500_SLAVE_ADDR 0x68
#define MPU6500_POWER_UP_TIME 100u

#define MPU6500_PWR_MGMT_1 0x6B
#define MPU6500_PWR_MGMT_2 0x6C
#define MPU6500_WHO_AM_I 0x75

void mpu6500_init(){
    if(i2c2_read_byte(MPU6500_SLAVE_ADDR,MPU6500_WHO_AM_I) == 0x70){
        // usart1_str_send("MPU6500 found\r\n");
    }
    else{
        usart1_str_send("MPU6500 NOT found\r\n");
        return;
    }

    // Reset MPU
    uint8_t PWR_MGMT_1 = i2c2_read_byte(MPU6500_SLAVE_ADDR, MPU6500_PWR_MGMT_1);
    i2c2_write_byte(MPU6500_SLAVE_ADDR,MPU6500_PWR_MGMT_1,(PWR_MGMT_1 | (0x1 << 7)));

    systick_delay(MPU6500_POWER_UP_TIME);

    // Select Auto clock mode
    i2c2_write_byte(MPU6500_SLAVE_ADDR, MPU6500_PWR_MGMT_1, 0x1);

    // Turn on all Axis
    i2c2_write_byte(MPU6500_SLAVE_ADDR, MPU6500_PWR_MGMT_2, 0x0);

    systick_delay(35u);

    if(!(i2c2_read_byte(MPU6500_SLAVE_ADDR, MPU6500_PWR_MGMT_1) == 0x01)){
        usart1_str_send("MPU6500_PWR_MGMT_1 != 0x01\r\n");
    }

    if(!(i2c2_read_byte(MPU6500_SLAVE_ADDR, MPU6500_PWR_MGMT_2) == 0x00)){
        usart1_str_send("MPU6500_PWR_MGMT_1 != 0x00\r\n");
    }

    usart1_str_send("MPU6500 Init Complete\r\n");

    return;
}