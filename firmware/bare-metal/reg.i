@ FLASH INTERFACE REGISTER
.equiv FLASH_INF_BASE, 0x40023C00
.equiv FLASH_ACR, 0x00

@ GPIO
.equiv GPIOB_BASE, 0x40020400
.equiv GPIOA_BASE, 0x40020000
.equiv GPIO_PUPDR, 0x0C
.equiv GPIO_OSPEEDR, 0x08
.equiv GPIO_AFRL, 0x20
.equiv GPIO_MODER, 0x00
.equiv GPIO_BSRR, 0x18
.equiv GPIO_AFRH, 0x24
.equiv GPIO_OTYPER, 0x04


@ RCC
.equiv RCC_BASE, 0x40023800
.equiv RCC_CR, 0x0
.equiv RCC_PLLCFGR, 0x04
.equiv RCC_AHB1ENR, 0x30
.equiv RCC_APB2ENR, 0x44
.equiv RCC_APB1ENR, 0x40
.equiv RCC_CFGR, 0x08

@ USART
.equiv USART1_BASE, 0x40011000
.equiv USART_CR1, 0x0C
.equiv USART_CR2, 0x10
.equiv USART_BRR, 0x08
.equiv USART_SR, 0x00
.equiv USART_DR, 0x04

@ I2C
.equiv I2C2_BASE, 0x40005800
.equiv I2C_CR2, 0x04
.equiv I2C_CCR, 0x1C
.equiv I2C_TRISE, 0x20
.equiv I2C_CR1, 0x00
.equiv I2C_DR, 0x10
.equiv I2C_SR1, 0x14
.equiv I2C_SR2, 0x18

@ TIMx
.equiv TIM1_BASE, 0x40010000
.equiv TIMx_PSC, 0x28
.equiv TIMx_ARR, 0x2C
.equiv TIMx_CCR1, 0x34
.equiv TIMx_CCR2, 0x38
.equiv TIMx_CCR3, 0x3C
.equiv TIMx_CCR4, 0x40
.equiv TIMx_CCMR1, 0x18
.equiv TIMx_CCMR2, 0x1C
.equiv TIMx_EGR, 0x14
.equiv TIMx_CR1, 0x00
.equiv TIMx_CNT, 0x24
.equiv TIMx_CCER, 0x20
.equiv TIMx_BDTR, 0x44


@ Cortex-M
.equiv SYST_CSR, 0xE000E010
.equiv SYST_RVR, 0xE000E014
.equiv SYST_CVR, 0xE000E018
.equiv CPACR, 0xE000ED88

@ MPU6050
.equiv MPU6050_SELF_TEST_X,        0x0D
.equiv MPU6050_SELF_TEST_Y,        0x0E
.equiv MPU6050_SELF_TEST_Z,        0x0F
.equiv MPU6050_SELF_TEST_A,        0x10
.equiv MPU6050_SMPLRT_DIV,         0x19
.equiv MPU6050_CONFIG,             0x1A
.equiv MPU6050_GYRO_CONFIG,        0x1B
.equiv MPU6050_ACCEL_CONFIG,       0x1C
.equiv MPU6050_MOT_THR,            0x1F
.equiv MPU6050_FIFO_EN,            0x23
.equiv MPU6050_INT_PIN_CFG,        0x37
.equiv MPU6050_INT_ENABLE,         0x38
.equiv MPU6050_INT_STATUS,         0x3A
.equiv MPU6050_ACCEL_XOUT_H,       0x3B
.equiv MPU6050_ACCEL_XOUT_L,       0x3C
.equiv MPU6050_ACCEL_YOUT_H,       0x3D
.equiv MPU6050_ACCEL_YOUT_L,       0x3E
.equiv MPU6050_ACCEL_ZOUT_H,       0x3F
.equiv MPU6050_ACCEL_ZOUT_L,       0x40
.equiv MPU6050_TEMP_OUT_H,         0x41
.equiv MPU6050_TEMP_OUT_L,         0x42
.equiv MPU6050_GYRO_XOUT_H,        0x43
.equiv MPU6050_GYRO_XOUT_L,        0x44
.equiv MPU6050_GYRO_YOUT_H,        0x45
.equiv MPU6050_GYRO_YOUT_L,        0x46
.equiv MPU6050_GYRO_ZOUT_H,        0x47
.equiv MPU6050_GYRO_ZOUT_L,        0x48
.equiv MPU6050_SIGNAL_PATH_RESET,  0x68
.equiv MPU6050_MOT_DETECT_CTRL,    0x69
.equiv MPU6050_USER_CTRL,          0x6A
.equiv MPU6050_PWR_MGMT_1,         0x6B
.equiv MPU6050_PWR_MGMT_2,         0x6C
.equiv MPU6050_FIFO_COUNTH,        0x72
.equiv MPU6050_FIFO_COUNTL,        0x73
.equiv MPU6050_FIFO_R_W,           0x74
.equiv MPU6050_WHO_AM_I,           0x75
