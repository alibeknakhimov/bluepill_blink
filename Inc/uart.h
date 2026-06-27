#ifndef UART_H
#define UART_H

#include <stdint.h>
void uart_init(USART_TypeDef *uart, uint16_t baudrate);
void uart_send(USART_TypeDef *uart, char data);
char uart_receive(USART_TypeDef *uart);

#endif