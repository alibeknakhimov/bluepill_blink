#include "stm32f1xx.h"
#include "rcc.h"
#include "stdint.h"
#include <stdbool.h>
#include "gpio.h"


void gpio_led_init(void){
    rcc_gpioc_enable();
    gpio_mode(GPIOC, 13, OUTPUT50MHZ, PUSH_PULL);
}

void gpio_spi1_init(void){
    rcc_gpioa_enable();
    gpio_mode(GPIOA, 4, OUTPUT50MHZ, PUSH_PULL);
    gpio_pin_set(GPIOA, 4);
    gpio_mode(GPIOA, 5, OUTPUT50MHZ, AF_PUSH_PULL);
    gpio_mode(GPIOA, 6, INPUT, FLOATING);
    gpio_mode(GPIOA, 7, OUTPUT50MHZ, AF_PUSH_PULL);
}

void gpio_spi2_init(void){
    rcc_gpiob_enable();
    gpio_mode(GPIOB, 12, OUTPUT50MHZ, PUSH_PULL);
    gpio_pin_set(GPIOB, 12);
    gpio_mode(GPIOB, 13, OUTPUT50MHZ, AF_PUSH_PULL);
    gpio_mode(GPIOB, 14, INPUT, FLOATING);
    gpio_mode(GPIOB, 15, OUTPUT50MHZ, AF_PUSH_PULL);
}

void gpio_uart1_init(void){
    rcc_gpioa_enable();
    gpio_mode(GPIOA, 9, OUTPUT50MHZ, AF_PUSH_PULL);
    gpio_mode(GPIOA, 10, INPUT, FLOATING);
}

void gpio_uart2_init(void){
    rcc_gpioa_enable();
    gpio_mode(GPIOA, 2, OUTPUT50MHZ, AF_PUSH_PULL);
    gpio_mode(GPIOA, 3, INPUT, FLOATING);
}

void gpio_uart3_init(void){
    rcc_gpiob_enable();
    gpio_mode(GPIOB, 10, OUTPUT50MHZ, AF_PUSH_PULL);
    gpio_mode(GPIOB, 11, INPUT, FLOATING);
}

void gpio_mode(GPIO_TypeDef *port, uint8_t pin, GPIO_Mode mode, GPIO_CNF cnf) {
    volatile uint32_t *reg = pin >= 8 ? &port->CRH : &port->CRL;
    uint8_t shift = (pin % 8) * 4;
    uint8_t real_cnf = cnf;
    if (cnf == INPUT_PULLUP) {
        real_cnf = 2;
        port->ODR |= (1UL << pin); // PULLUP
    } else if (cnf == INPUT_PULLDOWN) {
        real_cnf = 2;
        port->ODR &= ~(1UL << pin); // PULLDOWN
    }

    *reg &= ~(0xF << shift);
    *reg |= (mode | (real_cnf << 2)) << shift;
}

void gpio_pin_set(GPIO_TypeDef *port, uint8_t pin){
    port->ODR |= 1UL<<pin;
}

void gpio_pin_reset(GPIO_TypeDef *port, uint8_t pin){
    port->ODR &= ~(1UL<<pin);
}

void gpio_pin_toggle(GPIO_TypeDef *port, uint8_t pin){
    port->ODR ^= 1UL<<pin;
}

bool pin_read(GPIO_TypeDef *port, uint8_t pin) {
    return (port->IDR & (1UL << pin)) != 0;
}
