.syntax unified     @ Thumb-2 syntax
.cpu cortex-m4      @ STM32F411 has corex M4 CPU
.thumb              @ tells assembler this is thumb code

.include "time.i"
.include "reg.i"
.include "debug.i"
.include "I2C.i"

.section .vector, "a"
    .word _estack        @ SP value
    .word Reset_Handler+1   @ Reset handler address + 1(Thumb mode)
    .word exce_NMI+1
    .word HARD_FAULT+1
    .word exce_MEM_FAULT+1
    .word exce_BUS_FAULT+1
    .word exce_USAGE_FAULT+1
    .space 16
    .word exce_SVCall+1
    .space 8
    .word exce_PendSV+1
    .word exce_Systick+1

    .rept 38                     @ IRQ0 ... IRQ85
    .word Default_IRQ+1
    .endr

    .word usart2_interrupt+1    @ IRQ38 ELRS Reciver

    .rept 47                     @ IRQ0 ... IRQ85
    .word Default_IRQ+1
    .endr

.section .text, "ax"
    .global Reset_Handler
        Reset_Handler:
            @ Setting up Clock tree
            
            @ Wait state & Cache Enable
                @ Flash intefrace register base address = 0x4002 3C00
                @ FLASH_ACR (flash access control register) offset = 0x0
                @ LATENCY (wait state) bits = 3:0
                @ PREFETCH ENABLE bit = 8
                @ INSTRUCTION CACHE enable bit = 9
                @ DATA CACHE enable bit = 10
            LDR R0, =(FLASH_INF_BASE + FLASH_ACR)
            LDR R1, [R0]
            BIC R1, R1, #(0xF) @ Clear bits 3:0
            LDR R2, =((1<<8) | (1<<9) | (1<<10) | 0x2)  @ Enable all cache and Set Wait_state=2
            ORR R1, R2
            STR R1,[R0]

            @ HSE oscillator enable
                @ RCC Base address = 0x4002 3800
                @ RCC_CR offset = 0x0
                @ HSEON bit = 16
                @ HSERDY flag bit = 17
            LDR R0, =(RCC_BASE + RCC_CR)
            LDR R1, [R0]
            LDR R2, =(1<<16) @ Enable HSE Oscillator
            ORR R1,R2
            STR R1,[R0]
            HSE_WAIT: @ wait untill HSE stabalises
                LDR R1,[R0]
                LDR R2, =(1<<17)
                ANDS R1, R2
            BEQ HSE_WAIT @ Loop if result of AND is Zero (HSERDY flag is not set)
            
            @ Configure PLL Dividers ! NOTE: while PLL is disabled
                @ RCC Base address = 0x4002 3800
                @ RCC_PLLCFGR offset = 0x04
                @ PLLSRC bit = 22
                @ PLLM bits = 5:0
                @ PLLN bits = 14:6
                @ PLLP bits = 17:16
                @ PLLQ bits = 27:24

                @ for our config we want 
                    @ PLLSRC = 1
                    @ PLLM = 4
                    @ PLLN = 168
                    @ PLLP = 4 (bits 01 maps to divider 4)
                    @ PLLQ = 7
            LDR R0, =(RCC_BASE + RCC_PLLCFGR)
            LDR R1, [R0]
            LDR R2, =((0x7FFF) | (0x3 << 16) | (1 << 22) | (0xF << 24)) @ Clear all required bits
            BIC R1, R2
            LDR R2, =((1<<22) | (0x4) | (0xA8 << 6) | (0x1 << 16) | (0x7 << 24)) @ set all required values
            ORR R1, R2
            STR R1, [R0]

            @ Configure PCLK2 (84 MHz)
                @ in reset value PCLK2 = AHB clock

            @ Configure PCLK1 (42 MHz)
                @ PPRE1 = 2 (100), bits 12:10 in RCC_CFGR
            LDR R0, =(RCC_BASE + RCC_CFGR)
            LDR R1, [R0]
            BIC R1, R1, #(7 << 10)
            ORR R1, R1, #(4 << 10)
            STR R1, [R0]

            @ PLL Enable
                @ RCC Base address = 0x4002 3800
                @ RCC_CR offset = 0x0
                @ PLLON bit = 24
                @ PLLRDY bit = 25
            LDR R0, =(RCC_BASE + RCC_CR)
            LDR R1, [R0]
            ORR R1, #(1<<24)
            STR R1, [R0]
            PLL_WAIT:
                LDR R1,[R0]
                LDR R2, =(1<<25)
                ANDS R1,R2
            BEQ PLL_WAIT
            
            @ FEED PLL to SYSCLK
                @ RCC Base address = 0x4002 3800
                @ RCC_CFGR offset = 0x08
                @ SW bits = 1:0 (10 = PLL selected as system clock) -> switch bits
                @ SWS bits = 3:2 (10 = PLL, 00 = HSI, 01 = HSE used as system clock) -> status bits
            LDR R0, =(RCC_BASE + RCC_CFGR)
            LDR R1, [R0]
            BIC R1, R1, #(0x3) @ Clear Switch bits
            ORR R1, R1, #(0x2)
            STR R1, [R0]
            
            FEED_PLL_WAIT:
            @ Check if Switch is correct
            LDR R1,[R0]
            LDR R2, =(~(0x3<<2))
            BIC R1, R2
            EORS R1, R1, #(0x2<<2)
            BNE FEED_PLL_WAIT

            @ Enable FPU
                LDR R0, =(CPACR)
                LDR R1, [R0]
                ORR R1, R1, #(0xF << 20)
                STR R1, [R0]
                DSB @ wait for write to complete
                ISB @ Flush pipeline

                @ vmov S0,R1

            @ Startup code
                BL startup_init

            @ SysTick setup (In CORTEX-M CPU CORE, Not in STM32)
                @ STCSR (SysTick control and status register) address = 0xE000E010
                    @ COUNTFLAG bit = 16 (Returns 1 if timer counted to 0 since last time this was read.)
                    @ CLKSOURCE bit = 2 (0 = external clock, 1 = processor clock)
                    @ TICKINT bit = 1 (Enables SysTick exception request)
                    @ ENABLE bit = 0

                @ STRVR (SysTick reload value register) address = 0xE000E014
                    @ NOTE: RVR is 24 bit so max_val = 16777216 -> at 84 MHz biggest SysTick period we can get is ~199.72 ms

                @ STCVR (SysTick current value register) address = 0xE000E018
            LDR R0, =(SYST_RVR)
            LDR R1, =(0x1481F) @ set reload value to 83999 (Reload value = Cycles - 1) for 1ms tick
            @ LDR R1, =(0x00FFFFFF)
            STR R1, [R0]

            @ write to CVR as init setp
            LDR R0, =(SYST_CVR)
            LDR R1, =(0x1)
            STR R1, [R0]

            LDR R0, =(SYST_CSR)
            LDR R1, [R0]
            ORR R1, R1, #(0x7) @ Enable Systick and set clock source to internal and enable sys tick interrupt
            STR R1, [R0]


            @ GPIOB CLOCK ENABLE
                @ RCC Base address = 0x4002 3800
                @ RCC_AHB1ENR offset = 0x30
                @ GPIOBEN bit = 1
            LDR R0, =(RCC_BASE + RCC_AHB1ENR)     @LOAD this 32 bit address into R0 (RCC Base address + RCC_AHB1ENR offset)
            LDR R1, [R0]            @LOAD 32 bit value at this addreess into R1
            ORR R1, R1, #0x2         @(set bit 1)
            STR R1, [R0]            @STORE Updated value to RCC_AHB1ENR register

            @ PIN OUT
                @ GPIOB Base address = 0x4002 0400
                @ MODER Offset = 0x0
                @ PB 13 bits = 27 26
                @ PB 14 bits = 29 28
                @ Bits config to set pin as output = 0 1
            LDR R0, =(GPIOB_BASE + GPIO_MODER)
            LDR R1, [R0]
            BIC R1, R1, #(0xF << 26)                     @ Clear all 4 bits (26-29)
            ORR R1, R1, #((0x1 << 26) | (0x1 << 28))     @ Set bit 26 and 28 (Output mode)
            STR R1, [R0]

            @ SET PIN HIGH
                @ GPIO Base address = 0x4002 0400
                @ BSRR offset = 0x18
                @ 0-15 bits = Set Pin high
                @ 16-31 bits = Set Pin low (reset)
            LDR R0, =(GPIOB_BASE + GPIO_BSRR)
            @ loop:
            @     LDR R1, =((0x1<<13)|(0x1<<14))  @ set 13th and 14th bit (TO SET PIN HIGH)
            @     STR R1, [R0]

            @     LDR R5, =(0x3E8)
            @     BL systick_delay
            @     LDR R1, =((0x1<<(13+16)) | (0x1<<(14+16))) @ set 13+16th and 14+16th bit (TO SET PIN LOW)
            @     STR R1,[R0]

            @     BL systick_delay
            @     B loop                                                                                                                                                                                                                                                               

            BL usart_debug_init

            CLEAR_USART

            USART_SEND "NUMBER TESTING\r\n"

            LDR R0, =(0xDEADBEEF)
            USART_SEND_NUM R0

            USART_SEND "\r\nBefore I2C init\r\n"
            BL i2c_init

            USART_SEND "After I2C init\r\n"

            
            @ READ WHO AM I
            @ MPU6050_RECEIVE 0x75
            @ USART_SEND "WHO AM I: "
            @ USART_SEND_NUM R0
            @ USART_SEND "\r\n"

            @ MOV R0, #(0xA5)
            @ MPU6050_SEND R0 0x19
            @ SYSTICK_SLEEP 1000

            @ MPU6050_RECEIVE 0x19
            @ USART_SEND "VALUE CHECK: "
            @ USART_SEND_NUM R0
            @ USART_SEND "\r\n"

            @ BL mpu6050_init

            vmov S0,R1

            BL pwm_init

            @ BL mpu6500_init

            BL usart2_init

            BL mainn

            hlt:
                B hlt

            ACCEL_LOOP:
                SYSTICK_SLEEP 1000
                CLEAR_USART

                MPU6050_RECEIVE MPU6050_GYRO_XOUT_H
                MOV R1, R0
                LSL R1, R1, #(0x8)
                MPU6050_RECEIVE MPU6050_GYRO_XOUT_L
                ORR R1, R0
                USART_SEND "GYRO X: "
                USART_SEND_NUM R1
                USART_SEND "\r\n\r\n"

                MPU6050_RECEIVE MPU6050_GYRO_YOUT_H
                MOV R1, R0
                LSL R1, R1, #(0x8)
                MPU6050_RECEIVE MPU6050_GYRO_YOUT_L
                ORR R1, R0
                USART_SEND "GYRO Y: "
                USART_SEND_NUM R1
                USART_SEND "\r\n\r\n"

                MPU6050_RECEIVE MPU6050_GYRO_ZOUT_H
                MOV R1, R0
                LSL R1, R1, #(0x8)
                MPU6050_RECEIVE MPU6050_GYRO_ZOUT_L
                ORR R1, R0
                USART_SEND "GYRO Z: "
                USART_SEND_NUM R1
                USART_SEND "\r\n\r\n"


                MPU6050_RECEIVE MPU6050_ACCEL_XOUT_H
                MOV R1, R0
                LSL R1, R1, #(0x8)
                MPU6050_RECEIVE MPU6050_ACCEL_XOUT_L
                ORR R1, R0
                USART_SEND "ACCEL X: "
                USART_SEND_NUM R1
                USART_SEND "\r\n\r\n"

                MPU6050_RECEIVE MPU6050_ACCEL_YOUT_H
                MOV R1, R0
                LSL R1, R1, #(0x8)
                MPU6050_RECEIVE MPU6050_ACCEL_YOUT_L
                ORR R1, R0
                USART_SEND "ACCEL Y: "
                USART_SEND_NUM R1
                USART_SEND "\r\n\r\n"

                MPU6050_RECEIVE MPU6050_ACCEL_ZOUT_H
                MOV R1, R0
                LSL R1, R1, #(0x8)
                MPU6050_RECEIVE MPU6050_ACCEL_ZOUT_L
                ORR R1, R0
                USART_SEND "ACCEL Z: "
                USART_SEND_NUM R1
                USART_SEND "\r\n\r\n"
            B ACCEL_LOOP

            USART_SEND "\r\n"
            USART_SEND "\r\n"
            USART_SEND "HLT \r\n"

            hang:
                B hang

        .global Default_IRQ
        .type Default_IRQ, %function
        .thumb_func
            Default_IRQ:
                PUSH {R0,LR}
                MRS R0, IPSR @ which IRQ is fired
                SUB R0, R0, #16
                BL exce_Default_IRQ
                POP {R0,LR}
                BX LR
                    
        @ Input R0 = Delay in ms
        .global systick_delay
        .type systick_delay, %function
        .thumb_func
            systick_delay:
                PUSH {R3, R4, R5}
                LDR R3, =(SYST_CSR)
                wait:
                LDR R4, [R3]
                ANDS R4, R4, #(1<<16)
                BEQ wait
                SUBS R0, R0, #0x1
                BNE wait
                POP {R3, R4, R5}
                BX LR

        .global HARD_FAULT
        .type HARD_FAULT, %function
        .thumb_func
            HARD_FAULT:
                MOV R0, R13
                USART_SEND "HARD FAULT\r\n"
                B exce_HARD_FAULT