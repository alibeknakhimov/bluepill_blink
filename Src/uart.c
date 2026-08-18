#include "stm32f1xx.h"
#include "gpio.h"
#include "rcc.h"
#include <stdint.h>

void uart_init(USART_TypeDef *uart, uint32_t baudrate){
    if(uart == USART1){
        rcc_uart1_enable();
        gpio_uart1_init();
    }
    else if(uart == USART2){
        rcc_uart2_enable();
        gpio_uart2_init();
    }
    else if(uart == USART3){
        rcc_uart3_enable();
        gpio_uart3_init();
    }
    uart->CR1 |= USART_CR1_UE;
    uart->CR1 &= ~USART_CR1_M;
    uart->CR2 &= ~USART_CR2_STOP;
    uart->BRR = 8000000/baudrate;
    uart->CR1 |= USART_CR1_TE;
    uart->CR1 |= USART_CR1_RE;
}

void uart_send(USART_TypeDef *uart, char data){
    while(!(uart->SR & (1<<7)));
    uart->DR = data;
}

char uart_receive(USART_TypeDef *uart){
    while(!(uart->SR & (1<<5)));
    return uart->DR;
}