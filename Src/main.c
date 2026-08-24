#include "stm32f1xx.h"
#include "gpio.h"
#include "uart.h"
#include "rcc.h"
#include <stdbool.h>

volatile bool button;
int main(){
    rcc_gpioc_enable();
    rcc_gpiob_enable();
    gpio_mode(GPIOC, 13, OUTPUT50MHZ, PUSH_PULL);
    gpio_mode(GPIOB, 9, INPUT, INPUT_PULLUP);
    while(1){
        gpio_pin_set(GPIOC, 13);
        for(volatile int i = 0; i<=100000; i++);
        gpio_pin_reset(GPIOC, 13);
        for(volatile int i = 0; i<=100000; i++);
        button = pin_read(GPIOB, 9);
    }
}