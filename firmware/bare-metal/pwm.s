/* 

 RCC -> APB2CLK -> TIM1

Pulse Width Modulation mode allows generating a signal with a frequency determined by
the value of the TIMx_ARR register and a duty cycle determined by the value of the
TIMx_CCRx register.

PSC -> divides clock (after how many clock pulses the counter will tick)
ARR -> the value at the counter wraps
CCR -> the value counter is compared against

PWM mode 1 -> keep pin high untill counter < CCR
PWM mode 2 -> keep pin high untill counter > CCR

APB2CLK = 84 MHz
TIMERCLOCK = APB2CLK -> in our case

PWM frequency = (TIMER_CLOCK)/((PSC + 1)*(ARR + 1))

Duty Cycle = CCR/(ARR+1)

STM32  --> (signal A: "how fast?") -->  ESC  --(signal B: power to the coils)-->  Motor

-----NORMAL ANALOG PWM:-----
1000 uS high  ->  motor OFF
1500 uS high  ->  half speed
2000 uS high  ->  full speed

We want 1 tick update every 1 uS
84 Mhz clock -> 84 ticks per 1 uS
PSC = 83 (so 1 tick per 1 uS) (	The hardware divides by PSC + 1)
ARR = 2499 (counter counts from 0,1,2...)
CCR -> initial:1000 then set as speed upto 2000

-----DSHOT 300---------------
PSC = 0 (one tick= 11.9 ns)
ARR = 279 (one period 280 ticks = 3.33 uS)
CCR = 210 for a '1' (75% high)
CCR = 105 for a '0' (37.5% high)

[ 11 bits: throttle ] [ 1 bit: telemetry ] [ 4 bits: checksum ]

Throttle (11 bits): how fast the motor should spin, 0–2047. 0 = stop, 48–2047 = speed.
Telemetry (1 bit): "please send me data back". Always 0 for you for now.
Checksum / CRC (4 bits): a small number calculated from the first 12 bits.
*/

.syntax unified     @ Thumb-2 syntax
.cpu cortex-m4      @ STM32F411 has corex M4 CPU
.thumb              @ tells assembler this is thumb code

.include "time.i"
.include "reg.i"
.include "debug.i"

.section .text, "ax"
    .global pwm_init
    .type pwm_init, %function
    .thumb_func
        pwm_init:
            PUSH {R0-R5}

            @ Enable GPIOA clock
            LDR R0, =(RCC_BASE + RCC_AHB1ENR)
            LDR R1, [R0]
            ORR R1, R1, #0x1
            STR R1, [R0]
            DSB

            @ Switch PA8-PA11 from normal GPIO function to Alternate function
            LDR R0, =(GPIOA_BASE + GPIO_AFRH)
            LDR R1, [R0]
            LDR R2, =(0xFFFF)
            BIC R1, R2
            LDR R2, =(0x1111)
            ORR R1, R2
            STR R1, [R0]

            LDR R0, =(GPIOA_BASE + GPIO_MODER)
            LDR R1, [R0]
            BIC R1, R1, #(0xFF << 16)
            ORR R1, R1, #(0xAA << 16)
            STR R1, [R0]

            @ Enable clock for TIM1 in RCC
                @ TIM1 bit = 0
            LDR R0, =(RCC_BASE + RCC_APB2ENR)
            LDR R1, [R0]
            ORR R1, R1, #0x1
            STR R1, [R0]

            @ set TIM1_PSC 83
                @ bits = 15:0
            @ LDR R0, =(TIM1_BASE + TIMx_PSC)
            @ LDR R1, =(0x53)
            @ STR R1, [R0]

            @ PSC = 0 at reset

            @ Set TIM1_ARR
                @ bits = 15:0
            LDR R0, =(TIM1_BASE + TIMx_ARR)
            LDR R1, =(0x117)
            STR R1, [R0]

            @ set TIM1_CCR1 to 4 to initial value
            LDR R0, =(TIM1_BASE + TIMx_CCR1)
            LDR R1, =(0x69)
            STR R1, [R0]

            LDR R0, =(TIM1_BASE + TIMx_CCR2)
            LDR R1, =(0x69)
            STR R1, [R0]

            LDR R0, =(TIM1_BASE + TIMx_CCR3)
            LDR R1, =(0x69)
            STR R1, [R0]

            LDR R0, =(TIM1_BASE + TIMx_CCR4)
            LDR R1, =(0x69)
            STR R1, [R0]

            @ Set Upcounting Mode (Edge align mode + Up counter)
                @ Already set at Reset
            
            @ Set PWM mode 1
            LDR R0, =(TIM1_BASE + TIMx_CCMR1)
            LDR R1, =((0x6 << 4) | (0x6 << 12) | (0x1 << 11) | (0x1 << 3))
            STR R1, [R0]

            LDR R0, =(TIM1_BASE + TIMx_CCMR2)
            LDR R1, =((0x6 << 4) | (0x6 << 12) | (0x1 << 11) | (0x1 << 3))
            STR R1, [R0]

            @ TIM1 capture/compare Enable
            LDR R0, =(TIM1_BASE + TIMx_CCER)
            LDR R1, =(1 | 1<<4 | 1<<8 | 1<<12)
            STR R1, [R0]

            @ TIM1 Master Enable
            LDR R0, =(TIM1_BASE + TIMx_BDTR)
            MOV R1, #(1<<15)
            STR R1, [R0]

            @ Enable the counter
            LDR R0, =(TIM1_BASE + TIMx_CR1)
            MOV R1, #(0x1)
            STR R1, [R0]
            
            @ Initialize DMA for TIM1
            PUSH {R0,LR}
            BL TIM1_UP_DMA_init
            POP {R0,LR}

            @ Send update event trough TIMx_EGR
            LDR R0, =(TIM1_BASE + TIMx_EGR)
            MOV R1, #(0x1)
            STR R1, [R0]

            POP {R0-R5}
            BX LR
