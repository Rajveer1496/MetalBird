.macro MPU6050_RECEIVE mpu_reg_addr:req
    PUSH {R6-R8, LR}
    LDR R8, =(\mpu_reg_addr)
    BL i2c_mpu6050_receive
    POP {R6-R8, LR}
.endm

.macro MPU6050_SEND data_input_reg:req mpu_reg_addr:req
    PUSH {R6-R8, LR}
    MOV R6, \data_input_reg
    LDR R8, =(\mpu_reg_addr)
    BL i2c_mpu6050_send
    POP {R6-R8, LR}
.endm
