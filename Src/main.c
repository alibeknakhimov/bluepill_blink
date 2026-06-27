#include "stm32f1xx.h"
#include "gpio.h"
#include "uart.h"


int main(){
    uart_init(USART1, 9600);
    gpio_mode(GPIOB, 15, OUTPUT50MHZ, PUSH_PULL);
    while(1){
        gpio_pin_set(GPIOB, 15);
        uart_send(USART1, 'a');
        for(volatile int i = 0; i<=100000; i++);
    }
}