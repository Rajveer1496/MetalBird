#include <stdint.h>
#include "regs.h"
#include "debug.h"

/*
    TODO:
    1. Start DMA clock
    2. Configure DMA stream for Tim1
    3. Tell TIM1 to ring the bell: Enable Update DMA Requestby UDE bit in TIMx_DIER

    for TIM1_UP : DMA 2, Stream 5, Channel 6

*/

/*
    2. Configuring DMA
        - Peripheral address (Address of TIM1_DMAR not CCRx, cuz of burst mode) in DMA_SxPAR
        - Memory address in DMA_SxM0AR
        - No. of data items to transfer in DMA_SxNDTR

        - Set direct mode by DMDIS value in the DMA_SxFCR register is '0' : ALREADY AT RESET

        - Configure stream in circular mode by CIRC bit in the DMA_SxCR 
            so upon data tansfer complete the DMA_SxNDTR value reloads

        - Select channel in CHSEL[2:0] bits in the DMA_SxCR
            for TIM1_UP : DMA 2, Stream 5, Channel 6
        
        - Optional: configure stream priority in DMA_SxCR
        - Configure Direction of transfer using the DIR[1:0] bits in the DMA_SxCR (Memory -> peripheral)

        - Configure data width (programmed in the PSIZE or MSIZE bits in the DMA_SxCR)
            Word (32 bits) in our case (Addresses has to be aligned to Word in our case at boundary)
        
        - Set Automatic increament of memory pointer by MINC bits in DMA_SxCR

        - USE DOUBLE BUFFER MODE TO HAVE TIME TO CHANGE ARRAY VALUES. DBM bit in DMA_SxCR
            Set DBM = 1 and give it two arrays, M0AR and M1AR. 
            The DMA alternates between them after each full pass, 
            and the CT bit tells you which one it's reading now.

        - Enable stream by setting the EN bit in the DMA_SxCR

        NOTE: Dont forget to change both array otherwise it will alternate bw new/old/new/old... frames
*/

/*
    3. Setting up TIM1 for DMA
        - Set Burst lenth and DMA base address for CCR1-CCR4 in TIMx_DCR
        - Read and write of DMA goes to TIMx_DMAR (Not to CCRx)
        - Tell TIM1 to ring the bell: Enable Update DMA Requestby UDE bit in TIMx_DIER
*/


// Frame -> for every 0 write 105 in array
// for every 1 wite 210 in array
// DMA sends one by one elements of array each period to CCR to send the throttle command to ESC

#define TIM1_DMAR 0x4001004C
#define ESC_FRAME_ELEMENTS 128u
#define ZERO_ESC_FRAME_ELEMENTS 64u

volatile uint32_t ESC_frame0[ESC_FRAME_ELEMENTS]; // [Motor 1][Motor 2][Motor 3][Motor 4][Motor 1][Motor 2][Motor 3][Motor 4][Motor 1].....
volatile uint32_t ESC_frame1[ESC_FRAME_ELEMENTS]; //   Bit-0    Bit-0    Bit-0    Bit-0    Bit-1    Bit-1    Bit-1    Bit-1    Bit-2

uint16_t dshot_frame(uint16_t throttle,int telem);
void motor_set(uint16_t * motor_throttle);

int TIM1_UP_DMA_init(void){
    // 1. Enable DMA clock
    RCC->AHB1ENR |= (0x1 << 22);
    __asm__ ("DSB");

    // 2. Configure DMA
    DMA2->STREAM[5].PAR = TIM1_DMAR;
    DMA2->STREAM[5].M0AR = (uint32_t)ESC_frame0;
    DMA2->STREAM[5].M1AR = (uint32_t)ESC_frame1;
    DMA2->STREAM[5].NDTR = ESC_FRAME_ELEMENTS;

    DMA2->STREAM[5].CR = ((0x6 << 25) | (0x3 << 16) | (0x1 << 8) | (0x1 << 6) | (0x2 << 11) | (0x2 << 13) | (0x1 << 10) | (0x1 << 18) | (0x1));
    __asm__ ("DSB");

    if(!(DMA2->STREAM[5].CR & 0x1)){
        usart1_str_send("[ERROR]: TIM1_UP_DMA_init configuring DMA\r\n");
        return 1;
    }

    for(uint32_t i=0;i<ESC_FRAME_ELEMENTS;i++){
        ESC_frame0[i] = 0;
        ESC_frame1[i] = 0;
    }

    // 3. Configure TIM1 for DMA
    TIM1->DCR = ((0x3 << 8) | (0xD)); // DBL=3 (4 bursts), DBA=0xD (TIMx_CCR1)
    TIM1->DIER |= (0x1 << 8);

    return 0;
}

void motor_set(uint16_t * motor_throttle){ // uint16_t motor_throttle[4]

    for(int i=0;i<4;i++){
        if(((motor_throttle[i] < 48u) && (motor_throttle[i] != 0u)) ||  (motor_throttle[i] > 2047u)){
            usart1_str_send("[ERROR]: motor_set: Bad throttle Value !!!\r\n");
            return;
        }
    }

    uint16_t throttle_frame[4];
    for(int i=0;i<4;i++){
        throttle_frame[i] = dshot_frame(motor_throttle[i],0);
    }

    uint32_t ESC_values[4][16];

    for(int i=0;i<4;i++){
        for(int j=15; j>=0; j--){ // ESC takes MSB as first input
            if(throttle_frame[i] & (1<<j)){
                ESC_values[i][15-j] = 210u;
            }else{
                ESC_values[i][15-j] = 105u;
            }
        }
    }

    if(DMA2->STREAM[5].CR & (0x1 << 19)){ // check CT bit to know which buffer is in use
        // The current target memory is Memory 1 : write to Memory 0
        for(int i=0; i<64; i+=4){
            ESC_frame0[i] = ESC_values[0][i/4];
            ESC_frame0[i+1] = ESC_values[1][i/4];
            ESC_frame0[i+2] = ESC_values[2][i/4];
            ESC_frame0[i+3] = ESC_values[3][i/4];
        }
        for(uint32_t i=0;i<ZERO_ESC_FRAME_ELEMENTS;i++)ESC_frame0[i+64] = 0;

        // usart1_str_send("MEM 0 WRITE\r\n");

        while((DMA2->STREAM[5].CR & (0x1 << 19))); // Wait till memory target switches to Memory 0 so we can update Memory 1 too
        // usart1_str_send("MEM 0 Write done. MEM 1 Write\r\n");
        for(int i=0; i<64; i+=4){
            ESC_frame1[i] = ESC_values[0][i/4];
            ESC_frame1[i+1] = ESC_values[1][i/4];
            ESC_frame1[i+2] = ESC_values[2][i/4];
            ESC_frame1[i+3] = ESC_values[3][i/4];
        }
        for(uint32_t i=0;i<ZERO_ESC_FRAME_ELEMENTS;i++)ESC_frame1[i+64] = 0;

    }else{
        // The current target memory is Memory 0 : write to Memory 1
        for(int i=0; i<64; i+=4){
            ESC_frame1[i] = ESC_values[0][i/4];
            ESC_frame1[i+1] = ESC_values[1][i/4];
            ESC_frame1[i+2] = ESC_values[2][i/4];
            ESC_frame1[i+3] = ESC_values[3][i/4];
        }
        for(uint32_t i=0;i<ZERO_ESC_FRAME_ELEMENTS;i++)ESC_frame1[i+64] = 0;

        // usart1_str_send("MEM 1 WRITE\r\n");

        while(!(DMA2->STREAM[5].CR & (0x1 << 19))); // Wait till memory target switches to Memory 1 so we can update Memory 0 too
        // usart1_str_send("MEM 1 Write done. MEM 0 Write\r\n");
        for(int i=0; i<64; i+=4){
            ESC_frame0[i] = ESC_values[0][i/4];
            ESC_frame0[i+1] = ESC_values[1][i/4];
            ESC_frame0[i+2] = ESC_values[2][i/4];
            ESC_frame0[i+3] = ESC_values[3][i/4];
        }
        for(uint32_t i=0;i<ZERO_ESC_FRAME_ELEMENTS;i++)ESC_frame0[i+64] = 0;
    }
    return;
}

uint16_t dshot_frame(uint16_t throttle,int telem){
    if(telem != 0 && telem != 1){
        usart1_str_send("dshot_frame : Bad telem value\r\n");
        return 0;
    }

    if(throttle > 2047 || (throttle < 48 && throttle != 0)){
        usart1_str_send("dshot_frame : Bad Throttle Value \r\n");
        return 0;
    }

    uint16_t throttelem = ((throttle << 1 ) | telem) & 0xFFF;
    
    // Normal Dshot checksum: (v ^ (v >> 4) ^ (v >> 8)) & 0xF
    
    uint16_t check4 = (throttelem ^ (throttelem >> 4) ^ (throttelem >> 8)) & 0xF;

    return ((throttle << 5) | (telem << 4 ) | (check4));
}