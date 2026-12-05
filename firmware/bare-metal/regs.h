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

#define GPIOB ((GPIO_t *)0x40020400u)
#define RCC ((RCC_t *)0x40023800u)
#define USART1 ((USART_t *)0x40011000u)
#define I2C2 ((I2C_t *)0x40005800u)

#endif