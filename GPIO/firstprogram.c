#include <stdint.h>

#define rcc_apb2en *((volatile uint32_t*)0x40021018)
#define pb_cfgl *((volatile uint32_t*)0x40010C00)
#define pb_odr *((volatile uint32_t*)0x40010C0C)

void setup(void){
    //enable gpiob
    rcc_apb2en |= (1<<3);
    //set the PB0 as output,
    pb_cfgl &= ~(1<<0);
    pb_cfgl &= ~(1<<1);
    pb_cfgl &= ~(1<<2);
    pb_cfgl &= ~(1<<3);
    pb_cfgl |= (1<<0);
}


int main(void){
    setup();
    //turn the PB0 LED on
    while(1){
    pb_odr |= (1<<0);
    }
}
