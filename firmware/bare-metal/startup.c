#include <stdint.h>

extern uint32_t _sidata, _sdata, _edata, _sbss, _ebss;

#define CPACR (*(volatile uint32_t *)0xE000ED88)

void startup_init(void)
{

    /* 1. copy .data: LMA (flash) → VMA (RAM) */
    /* 2. zero .bss */

    uint32_t *sidata_ptr = &_sidata;
    uint32_t *sdata_ptr = &_sdata;
    uint32_t *edata_ptr = &_edata;
    uint32_t *sbss_ptr = &_sbss;
    uint32_t *ebss_ptr = &_ebss;

    while(sdata_ptr < edata_ptr){
        *sdata_ptr = *sidata_ptr;
        sidata_ptr++;
        sdata_ptr++;
    }

    while(sbss_ptr < ebss_ptr){
        *sbss_ptr = 0;
        sbss_ptr++;
    }

    return;
}
