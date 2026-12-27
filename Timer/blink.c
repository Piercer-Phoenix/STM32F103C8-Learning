#include <stdint.h>

#define rcc_apb1en *((volatile uint32_t*)0x4002101C)
#define rcc_apb2en *((volatile uint32_t*)0x40021018)
#define pb_cfgl *((volatile uint32_t*)0x40010C00)
#define pb_odr *((volatile uint32_t*)0x40010C0C)

#define tim2_cr1 *((volatile uint32_t*)0x40000000)
#define tim2_egr *((volatile uint32_t*)0x40000014)
#define tim2_sr  *((volatile uint32_t*)0x40000010)
#define tim2_psc *((volatile uint32_t*)0x40000028)
#define tim2_arr *((volatile uint32_t*)0x4000002C)

//we will be using tim2, a basic timer for the timing. 

void setup_tim(void){
    //buffer the ARR by enabling ARPE
    tim2_cr1 |= (1<<7);
    //psc =  8k, arr = 1k 
    tim2_arr = 999;
    tim2_psc = 7999;
    //generate update event to load values into active registers. 
    tim2_egr |= (1<<0);
    //clear UIF 
    tim2_sr = 0;
    //enable the counter
    tim2_cr1 |= (1<<0);
}

void setup(void){
    //enable tim2 and gpiob from rcc before calling the other setup functions
    rcc_apb2en |= (1<<3);  
    rcc_apb1en |= (1<<0);
    //set PB0 as ooutput for the LED
    pb_cfgl &= ~(1<<0);
    pb_cfgl &= ~(1<<1);
    pb_cfgl &= ~(1<<2);
    pb_cfgl &= ~(1<<3);
    pb_cfgl |= (1<<0);
    //call the timer setup function
    setup_tim();
}



void delay1s(void){
    tim2_sr &= ~(1<<0);
    while(!(tim2_sr & (1<<0)));
}

int main(void){
    setup();
    pb_odr |= (1<<0);
    while(1){
    pb_odr|= (1<<0);
    delay1s();
    pb_odr &= ~(1<<0);
    delay1s();
    }
}
