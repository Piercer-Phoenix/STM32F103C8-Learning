#include <stdint.h>
#define rcc_apb2en *((volatile uint32_t*)0x40021018)
#define rcc_apb1en *((volatile uint32_t*)0x4002101C)
#define pa_cfgl *((volatile uint32_t*)0x40010800)

#define pa_odr *((volatile uint32_t*)0x4001080C)
#define tim2_CCMR1 *((volatile uint32_t*)0x40000018)
#define tim2_psc *((volatile uint32_t*)0x40000028)
#define tim2_arr *((volatile uint32_t*)0x4000002C)
#define tim2_ccer *((volatile uint32_t*)0x40000020)
#define tim2_cc2r *((volatile uint32_t*)0x40000038)
#define tim2_cr1 *((volatile uint32_t*)0x40000000)


void tim_setup(void){
//select the mode of the channel to output. 
//clear 9:8 bits

    tim2_CCMR1 &= ~(1<<8);
    tim2_CCMR1 &= ~(1<<9);

    //disable the preload for tim2_ccr2
    tim2_CCMR1 &= ~(1<<11);
    
    //select pwm mode 1
    //110 into bits 14:12
    tim2_CCMR1 |= (1<<14);
    tim2_CCMR1 |= (1<<13);
    tim2_CCMR1 &= ~(1<<12);

    //configure the ARR to 255
    tim2_arr = 255;

    //enable the output for the oc2 signal
    tim2_ccer |= (1<<4);

    //enable the counter
    tim2_cr1 |= (1<<0);

}

void setup(void){
    //enable tim2
    rcc_apb1en |= (1<<0);
    //enable clock for ioa
    rcc_apb2en |= (1<<2);

    //select PA1 as output. 
    pa_cfgl &= ~(1<<4);
    pa_cfgl &= ~(1<<5);
    pa_cfgl &= ~(1<<6);
    pa_cfgl &= ~(1<<7);
    pa_cfgl |= (1<<4);
    pa_cfgl |= (1<<5);
    pa_cfgl |= (1<<7);

    tim_setup();
}


int main(void){
    setup();
    while(1){
    tim2_cc2r = 10;
    }
}
