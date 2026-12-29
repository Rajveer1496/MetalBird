#include <stdint.h>
#include "regs.h"
#include "debug.h"

int i2c2_clear_addr(uint8_t SlaveAddr);
int i2c2_dr_write(uint8_t data,uint8_t SlaveAddr);

/*
    1. Set the START bit in the I2C_CR1 register to generate a Start condition
    2. Send Slave's address byte in I2C_DR Register
    3. Clear ADDR bit
    4. Send Slave's Register in I2C_DR
    5. Send data
    6. send Stop condition
*/

void i2c2_write(uint8_t SlaveAddr, uint8_t SlaveReg, uint8_t * data, int dataLen){
    // 1. Set START condition
    I2C2->CR1 |= (0x1<<8);
    while(!(I2C2->SR1 & 0x1)); // Wait for START condition to GENERATE (TODO: Can Hang forever)

    // 2. Send Slave's address byte in I2C_DR Register (write Mode)
    I2C2->DR = ((SlaveAddr<<1) & 0xFF);

    // 4. Clear ADDR bit
    if(i2c2_clear_addr(SlaveAddr) != 0){
        I2C2->CR1 |= (0x1 << 9); // Set STOP bit
        return;
    }

    // 5. Send Slave Addr in DR
    if(i2c2_dr_write(SlaveReg,SlaveAddr) != 0){
        I2C2->CR1 |= (0x1 << 9); // Set STOP bit
        return;
    }

    //5. Send data
    for(int i=0; i<dataLen;i++){
        if(i2c2_dr_write(data[i],SlaveAddr) != 0){
            I2C2->CR1 |= (0x1 << 9); // Set STOP bit
             return;
        }
    }

    // 6. Send Stop condition
    I2C2->CR1 |= (0x1 << 9); // Set STOP bit
    while (I2C2->CR1 & (1u << 9));      // STOP bit cleared by hardware = stop condition 

    return;
}

void i2c2_write_byte(uint8_t SlaveAddr, uint8_t SlaveReg, uint8_t data){
    i2c2_write(SlaveAddr, SlaveReg, &data, 1u);
    return;
}

/*
    1. Enable ACK
    2. Set the START bit in the I2C_CR1 register to generate a Start condition
    3. Send Slave's address byte in I2C_DR Register
    4. Clear ADDR bit
        @ wait for ADDR bit to set
             @ check for ACK fail (AF bit in SR1 = 10) (0: No acknowledge failure / 1: Acknowledge failure)

        @ Read I2C_SR1 followed by I2C_SR2 to clear ADDR bit
            @ check for ACK fail

            @ Read I2C_SR1 to check ADDR
                @ Read SR1 and SR2 again if ADDR bit is not cleared
            

    5. Send Slave's Register in I2C_DR
        @ Check for Data reg empty (TxE = 1)
        @ Check if ACK failed or not
    6. Set the START bit in the I2C_CR1 register to generate a Start condition
    7. Send Slave's address byte in I2C_DR Register
    8. If it is single byte transfer ACK must be disabled before Clearing ADDR
    9. Clear ADDR bit
    10. Wait for RxNE bit
    11. Read data from DR register
    12. send Stop condition


    Closing the communication:
        The controller sends a NACK for the last byte received from the target. After receiving this
        NACK, the target releases the control of the SCL and SDA lines. Then the controller can
        send a Stop/Restart condition.
            1. To generate the nonacknowledge pulse after the last received data byte, the ACK bit
            must be cleared just after reading the second last data byte (after second last RxNE event).
            2. In order to generate the Stop/Restart condition, software must set the STOP/START bit
            after reading the second last data byte (after the second last RxNE event).

            3. In case a single byte has to be received, the Acknowledge disable is made during EV6
            (before ADDR flag is cleared) and the STOP condition generation is made after EV6.
*/
uint8_t i2c2_read(uint8_t SlaveAddr, uint8_t SlaveReg, uint8_t * data, int dataLen){ // TODO: only set for 1 byte transfer

    if(dataLen < 1){
        usart1_str_send("i2c2_receove: Bad dataLen value\r\n");
        return 101u;
    }

    // 1. Enable ACK
    I2C2->CR1 |= (0x1 << 10);

    // 2. Set START condition
    I2C2->CR1 |= (0x1<<8);
    // systick_delay(5u);
    // usart1_str_send("DEBUG\r\n"); //???????????????? symptoms: without a delay it gets stuck not on the while but
    while(!(I2C2->SR1 & 0x1)); // Wait for START condition to GENERATE (TODO: Can Hang forever)

    // usart1_str_send("DEBUG\r\n"); ?????????????????????

    // 3. Send Slave's address byte in I2C_DR Register (write Mode)
    I2C2->DR = ((SlaveAddr<<1) & 0xFF);

    // 4. Clear ADDR bit
    if(i2c2_clear_addr(SlaveAddr) != 0){
        I2C2->CR1 |= (0x1 << 9); // Set STOP bit
        return 101u;
    }

    // 5. Send Slave Addr in DR
    if(i2c2_dr_write(SlaveReg,SlaveAddr) != 0){
        I2C2->CR1 |= (0x1 << 9); // Set STOP bit
        return 101u;
    }

    // 6. Set START condition
    I2C2->CR1 |= (0x1<<8);
    while(!(I2C2->SR1 & 0x1)); // Wait for START condition to GENERATE (TODO: Can Hang forever)
    
    // 7. Send Slave's address byte in I2C_DR Register (Read mode)
    I2C2->DR = (((SlaveAddr<<1) | 0x1) & 0xFF);

    // 8. If it is single byte transfer ACK must be disabled before Clearing ADDR
    if(dataLen == 1u){
        I2C2->CR1 &= ~(0x1 << 10);
    }

    // 9. Clear ADDR bit
    if(i2c2_clear_addr(SlaveAddr) != 0){
        I2C2->CR1 |= (0x1 << 9); // Set STOP bit
        return 101u;
    }

    if(dataLen == 1){
        while(!(I2C2->SR1 & (0x1 << 6)));  // TODO: Can Hang
        uint8_t data8 = (uint8_t)((I2C2->DR)&0xFF);
        I2C2->CR1 |= (0x1 << 9); // Set STOP bit
        while (I2C2->CR1 & (1u << 9));      // STOP bit cleared by hardware = stop condition 

        return data8;
    }

    for(int i=0;i<dataLen;i++){
        // 10. Wait for RxNE bit
        while(!(I2C2->SR1 & (0x1 << 6)));  // TODO: Can Hang

        if(i == (dataLen-2)){
            I2C2->CR1 &= ~(0x1 << 10);
            I2C2->CR1 |= (0x1 << 9); // Set STOP bit
        }

        // 11. Read data from DR register
        data[i] = (uint8_t)((I2C2->DR)&0xFF);
    }

    while (I2C2->CR1 & (1u << 9));      // STOP bit cleared by hardware = stop condition 
    
    return 0;
}


uint8_t i2c2_read_byte(uint8_t SlaveAddr, uint8_t SlaveReg){
    return i2c2_read(SlaveAddr, SlaveReg,nullptr,1u);
}

int i2c2_clear_addr(uint8_t SlaveAddr){
    while(!(I2C2->SR1 & 0x2)){ // Wait for ADDR bit to set
        if(I2C2->SR1 & (0x1 << 10)){
            usart1_str_send("i2c2_clear_addr: ACK Fail! Slave = ");
            usart1_num_send((uint32_t)SlaveAddr);
            usart1_str_send("\r\n");
            return -1;
        }
    }

    while((I2C2->SR1 & 0x2)){ // Clear ADDR bit
        if(I2C2->SR1 & (0x1 << 10)){
            usart1_str_send("i2c2_clear_addr: ACK Fail! Slave = ");
            usart1_num_send((uint32_t)SlaveAddr);
            usart1_str_send("\r\n");
            return -1;
        }

        volatile uint32_t t_read = I2C2->SR1;
        t_read = I2C2->SR2;
    }

    return 0;
}

int i2c2_dr_write(uint8_t data,uint8_t SlaveAddr){
    while(!(I2C2->SR1 & (0x1 << 7))){ // Check if DR register is empty or not
        if(I2C2->SR1 & (0x1 << 10)){ // ??????????????????????????????????????????????????????? Necessary?
            usart1_str_send("i2c2_dr_write: ACK Fail! Slave = ");
            usart1_num_send((uint32_t)SlaveAddr);
            usart1_str_send("\r\n");
            return -1;
        }
    }

    I2C2->DR = data;
    
    while(!(I2C2->SR1 & (0x1 << 7))){ // Check if DR register is empty Transfer Complete
        if(I2C2->SR1 & (0x1 << 10)){
            usart1_str_send("i2c2_dr_write: ACK Fail! Slave = ");
            usart1_num_send((uint32_t)SlaveAddr);
            usart1_str_send("\r\n");
            return -1;
        }
    }
    return 0;
}