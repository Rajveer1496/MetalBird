#include <stdint.h>
#include "regs.h"
#include "debug.h"

/*
@ Enable GPIOA clock in RCC_AHB1ENR

@ Pull up RX with GPIOA_PUPDR, PA3
        @ set speed with GPIOA_OSPEEDR,
        //---------------------------------------------what about GPIOA_OTYER?
        @ set AF7 with GPIOA_AFRL,
        @ enable USART2 clock with RCC_APB1ENR,
        @ Setup USART2

            Procedure:
            1. Enable the USART by writing the UE bit in USART_CR1 register to 1.
            2. Program the M bit in USART_CR1 to define the word length.
            3. Program the number of stop bits in USART_CR2.
            4. Select DMA enable (DMAT) in USART_CR3 if Multi buffer Communication is to take
            place. Configure the DMA register as explained in multibuffer communication.
            5. Select the desired baud rate using the USART_BRR register.
            6. Set the TE bit in USART_CR1 to send an idle frame as first transmission.
            7. Write the data to send in the USART_DR register (this clears the TXE bit). Repeat this
            for each data to be transmitted in case of single buffer.
            8. After writing the last data into the USART_DR register, wait until TC=1. This indicates
            that the transmission of the last frame is complete. This is required for instance when
            the USART is disabled or enters the Halt mode to avoid corrupting the last
            transmission.

            9. Set the RE bit USART_CR1. This enables the receiver which begins searching for a start bit.

        @ Set Moder to alternate function with GPIOA_MODER
*/

#define USART2_DR 0x40004404

volatile uint8_t elrs_byte;


volatile uint8_t elrs_sync=0;
volatile uint8_t read_data=0;
volatile uint8_t elrs_frames[24]; // TYPE + DATA(22) + CRC
volatile uint16_t elrs_data[16] = {0}; // 16 channels each 11 bits
volatile uint32_t ore_count=0;
void usart2_interrupt(){
    uint32_t status = USART2->SR; // to clear ORE (Overrun happnes when new arriving byte dont has any space)
    if(status & (0x1<<3)) ore_count++;
    uint8_t DR_VALUE = USART2->DR;

    if(read_data != 0){
        elrs_frames[24-read_data] = DR_VALUE;
        read_data--;

        if(read_data==0){ //Build 16 channels data from frames


            // CRC Check
            uint8_t crc = 0x0; //initial
            uint8_t poly = 0xD5;
            for(int i=0;i<23;i++){
                crc = crc ^ elrs_frames[i];
                for(int k=0;k<8;k++){
                    if(crc&(0x1<<7)) crc=(crc<<1)^poly;
                    else crc = crc<<1;
                }
            }
            
            if(!(crc == elrs_frames[23])) return; // CRC check failed

            // 16 channel decoder
            volatile uint8_t * elrs_frames_data = elrs_frames+1;
            for(int i=0;i<16;i++){
                int start_bit = i*11;
                int end_bit = start_bit+10;

                int start_section = start_bit/8;
                int end_section = end_bit/8;

                int start_offset = start_bit - (start_section*8);
                int start_no_bits = (8 - start_offset);

                int end_offset = end_bit - (end_section*8);

                if((end_section-start_section) == 1){ // only 2 sections
                    elrs_data[i] = ((elrs_frames_data[start_section] >> start_offset) | ((elrs_frames_data[end_section] & ~(0xFF<<(end_offset+1)))<<start_no_bits));
                }else{ // has a middle section
                    elrs_data[i] = ((elrs_frames_data[start_section] >> start_offset) | (elrs_frames_data[start_section+1]<<start_no_bits) | ((elrs_frames_data[end_section] & ~(0xFF<<(end_offset+1)))<<(start_no_bits+8)));
                }
            }
        }
        return;
    }

    if(elrs_sync == 1){
        if(DR_VALUE == 0x18){ // its a data frame
            read_data = 0x18;
            // TODO: tell DMA to read next bytes (When DMA finishes -> re enable USART2 interrupt)
            elrs_sync=0;
            return;
        }else{
            elrs_sync=0;
            return;
        }
    }

    if(DR_VALUE == 0xC8){
        elrs_sync = 1;
        return;
    }

    return;
}

void usart2_init(){
    // Enable GPIOA clock in RCC_AHB1ENR
    RCC->AHB1ENR |= (0x1);
    __asm__ ("DSB");

    // Pull up RX with GPIOA_PUPDR
    GPIOA->PUPDR |= (0x1 << 6);

    // set speed with GPIOA_OSPEEDR (PA2 and PA3)
    GPIOA->OSPEEDR |= (0x3 << 4 | 0x3<<6);

    // set AF7 with GPIOA_AFRL
    GPIOA->AFRL |= (0x7<<8 | 0x7<<12);

    // enable USART2 clock with RCC_APB1ENR
    RCC->APB1ENR |= (0x1 << 17);
    __asm__ ("DSB");

    // Enable USART2 via CR1
    USART2->CR1 |= (0X1<<13);
    __asm__ ("DSB");
    
    // Define word length with M bit in CR1
    USART2->CR1 &= (~(0x1<<12));

    // Program the number of stop bits in CR2
    USART2->CR2 &= (~(0x3<<12));

    // // Setup DMA
    //     // Configure DMA1 , STREAM 5 (for Rx), CHANNEL 4
        
    //     // 1. Enable DMA1 clock
    //     RCC->AHB1ENR |= (0x1<<21);
    //     __asm__ ("DSB");

    //     // 2. Configure DMA
    //     DMA1->STREAM[5].PAR = USART2_DR;
    //     elrs_byte=0;
    //     DMA1->STREAM[5].M0AR = (uint32_t)(&elrs_byte);
    //     DMA1->STREAM[5].NDTR = 0x1;

    //     // 3. Configure stream in circular mode by CIRC bit in the DMA_SxCR
    //         //Set Very High priority
    //         //Select channel in CHSEL[2:0] bits in the DMA_SxCR
    //         //Configure Direction of transfer using the DIR[1:0] bits in the DMA_SxCR (PAR->MEM at reset)
    //         //Configure data width (programmed in the PSIZE or MSIZE bits in the DMA_SxCR) (ALREADY 8 bits by reset)
    //         //Enable stream by setting the EN bit in the DMA_SxCR
        
    //     DMA1->STREAM[5].CR = (0x4<<25 | 0x3<<16 | 0x1<<8 | 0x1);

    // //Enable DMAR Bit in USART2_CR3
    // USART2->CR3 |= (0x1<<6);


    // Enable IRQ 38 (USART2 global interrupt )
    NVIC->ISER[1] |= (0x1 << 6);

    // Enable Interrupt for RXNE in CR1
    USART2->CR1 |= (0x1<<5);

                // @ 5. set Baud rate with USART_BRR register.
                //     @ For 420000 baud rate at 42 Mhz : Mantissa = 6, fraction = 4
                //             @ Mantissa bits = 15:4
                //             @ Fraction bits = 3:0
    // Set Baud rate with BRR
    USART2->BRR = (0x64);
 
    // Set oversampling to 16 in CR1
    USART2->CR1 &= (~(0x1<<15));

    // Set moder to alternate function with GPIOB_MODER (PA2 and PA3)
    GPIOA->MODER |= (0x2<<6 | 0x2<<4);

    // Set TE bit in CR1 to send idle frame as first transmission
    USART2->CR1 |= (0x1<<3);

    // Set RE bit in CR1 to start reciver
    USART2->CR1 |= (0x1<<2);

    usart1_str_send("USART2 Init Complete\r\n");
}

void usart2_recive(uint8_t* buffer, uint32_t len){

    // check for RXNE bit set in SR
    for(uint32_t i=0;i<len;i++){
        while(!(USART2->SR & (0x1<<5))); // TODO: can loop forever
        buffer[i] = (uint8_t)(USART2->DR);
    }
    return;
}

uint8_t usart2_recive_byte(){
    uint8_t temp;
    usart2_recive(&temp,1);
    return temp;
}

