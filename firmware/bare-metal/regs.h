#ifndef REGS_H
#define REGS_H

#include <stdint.h>

typedef struct {
    volatile uint32_t MODER;
    volatile uint32_t OTYPER;
    volatile uint32_t OSPEEDR;
    volatile uint32_t PUPDR;
    volatile const uint32_t IDR;
    volatile uint32_t ODR;
    volatile uint32_t BSRR;
    volatile uint32_t LCKR;
    volatile uint32_t AFRL;
    volatile uint32_t AFRH;
} GPIO_t;

typedef struct {
    volatile uint32_t CR;
    volatile uint32_t PLLCFGR;
    volatile uint32_t CFGR;
    volatile uint32_t CIR;
    volatile uint32_t AHB1RSTR;
    volatile uint32_t AHB2RSTR;
    volatile const uint32_t RESERVED1;
    volatile const uint32_t RESERVED2;
    volatile uint32_t APB1RSTR;
    volatile uint32_t APB2RSTR;
    volatile const uint32_t RESERVED3;
    volatile const uint32_t RESERVED4;
    volatile uint32_t AHB1ENR;
    volatile uint32_t AHB2ENR;
    volatile const uint32_t RESERVED5;
    volatile const uint32_t RESERVED6;
    volatile uint32_t APB1ENR;
    volatile uint32_t APB2ENR;
    volatile const uint32_t RESERVED7;
    volatile const uint32_t RESERVED8;
    volatile uint32_t AHB1LPENR;
    volatile uint32_t AHB2LPENR;
    volatile const uint32_t RESERVED9;
    volatile const uint32_t RESERVED10;
    volatile uint32_t APB1LPENR;
    volatile uint32_t APB2LPENR;
    volatile const uint32_t RESERVED11;
    volatile const uint32_t RESERVED12;
    volatile uint32_t BDCR;
    volatile uint32_t CSR;
    volatile const uint32_t RESERVED13;
    volatile const uint32_t RESERVED14;
    volatile uint32_t SSCGR;
    volatile uint32_t PLLI2SCFGR;
    volatile const uint32_t RESERVED15;
    volatile uint32_t DCKCFGR;
} RCC_t;

typedef struct {
    volatile uint32_t SR;
    volatile uint32_t DR;
    volatile uint32_t BRR;
    volatile uint32_t CR1;
    volatile uint32_t CR2;
    volatile uint32_t CR3;
    volatile uint32_t GTPR;
} USART_t;

typedef struct{
    volatile uint32_t CR1;
    volatile uint32_t CR2;
    volatile uint32_t OAR1;
    volatile uint32_t OAR2;
    volatile uint32_t DR;
    volatile uint32_t SR1;
    volatile uint32_t SR2;
    volatile uint32_t CCR;
    volatile uint32_t TRISE;
    volatile uint32_t FLTR;
} I2C_t;

typedef struct {
    volatile uint32_t CR1;      
    volatile uint32_t CR2;      
    volatile uint32_t SMCR;     
    volatile uint32_t DIER;     
    volatile uint32_t SR;       
    volatile uint32_t EGR;      
    volatile uint32_t CCMR1;    
    volatile uint32_t CCMR2;    
    volatile uint32_t CCER;     
    volatile uint32_t CNT;      
    volatile uint32_t PSC;      
    volatile uint32_t ARR;      
    volatile uint32_t RCR;      // 0x30 - TIM1 only
    volatile uint32_t CCR1;     
    volatile uint32_t CCR2;     
    volatile uint32_t CCR3;     
    volatile uint32_t CCR4;     
    volatile uint32_t BDTR;     // 0x44 - TIM1 only
    volatile uint32_t DCR;      
    volatile uint32_t DMAR;     
    volatile uint32_t OR;       // 0x50 - TIM2, TIM5, TIM11 only
} TIMx_t;


/*
The DMA controller has two kinds of registers, so there's one struct for each:

Shared registers: LISR, HISR, LIFCR and HIFCR exist once per controller.
Per-stream registers: CR, NDTR, PAR, M0AR, M1AR and FCR repeat 8 times, once for each stream, always in the same order.
*/
typedef struct {
    volatile uint32_t CR; 
    volatile uint32_t NDTR;
    volatile uint32_t PAR;
    volatile uint32_t M0AR;
    volatile uint32_t M1AR;
    volatile uint32_t FCR;
} DMA_Stream_t;

typedef struct {
    volatile uint32_t LISR;
    volatile uint32_t HISR;
    volatile uint32_t LIFCR;
    volatile uint32_t HIFCR;
    DMA_Stream_t STREAM[8];
} DMAx_t;

typedef struct{
    volatile uint32_t ISER[8];
    volatile uint32_t ICER[8];
    volatile uint32_t ISPR[8];
    volatile uint32_t ICPR[8];
    volatile uint32_t IABR[8];
    volatile uint32_t IPR[60];
    volatile uint32_t STIR;
} NVIC_t;

#define DMA1    ((DMAx_t *) 0x40026000)
#define DMA2    ((DMAx_t *) 0x40026400)

#define GPIOB ((GPIO_t *)0x40020400u)
#define GPIOA ((GPIO_t *)0x40020000u)
#define RCC ((RCC_t *)0x40023800u)
#define USART1 ((USART_t *)0x40011000u)
#define USART2 ((USART_t *)0x40004400u)
#define I2C2 ((I2C_t *)0x40005800u)
#define TIM1 ((TIMx_t *)0x40010000u)

#define NVIC ((NVIC_t *)0xE000E100u)

#endif