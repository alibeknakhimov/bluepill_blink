#ifndef GPIO_H
#define GPIO_H

#include "stm32f1xx.h"
#include "stdint.h"
#include <stdbool.h>
typedef enum {
    INPUT       = 0,
    OUTPUT10MHZ = 1,
    OUTPUT2MHZ  = 2,
    OUTPUT50MHZ = 3
} GPIO_Mode;

typedef enum {
    ANALOG         = 0,
    FLOATING       = 1,
    INPUT_PULLDOWN = 2, 
    INPUT_PULLUP   = 3,
    
    PUSH_PULL      = 0,
    OPEN_DRAIN     = 1,
    AF_PUSH_PULL   = 2,
    AF_OPEN_DRAIN  = 3
} GPIO_CNF;

void gpio_led_init(void);
void gpio_spi1_init(void);
void gpio_spi2_init(void);
void gpio_uart1_init(void);
void gpio_uart2_init(void);
void gpio_uart3_init(void);
void gpio_mode(GPIO_TypeDef *port, uint8_t pin, GPIO_Mode mode, GPIO_CNF cnf);
void gpio_pin_set(GPIO_TypeDef *port, uint8_t pin);
void gpio_pin_reset(GPIO_TypeDef *port, uint8_t pin);
void gpio_pin_toggle(GPIO_TypeDef *port, uint8_t pin);
bool pin_read(GPIO_TypeDef *port, uint8_t pin);
#endif