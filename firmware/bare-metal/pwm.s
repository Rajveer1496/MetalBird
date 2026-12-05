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

Typical PWM frequency for Brushless motors: 16-48 KHz
APB2CLK = 84 MHz
TIMERCLOCK = APB2CLK -> in our case

PWM frequency = (TIMER_CLOCK)/((PSC + 1)*(ARR + 1))

Duty Cycle = CCR/(ARR+1)

For 28 KHz PWM signal:
PSC = 0
ARR = 2999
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

            @ Enable clock for TIM1 in RCC
                @ TIM1 bit = 0
            LDR R0, =(RCC_BASE + RCC_APB2ENR)
            LDR R1, [R0]
            ORR R1, R1, #0x1
            STR R1, [R0]

            @ TIM1_PSC kept at reset value

            @ Set TIM1_ARR
                @ bits = 15:0
            LDR R0, =(TIM1_BASE + TIMx_ARR)
            LDR R1, =(0xBB7)
            STR R1, [R0]

            @ ------------- TODO------------
            @ set PWM mode 1
            @ Set center aligned mode
            @ Set CCR according to duty cycle
            @ Enable Pin output



            POP {R0-R5}
            BX LR
