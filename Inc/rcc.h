#ifndef RCC_H
#define RCC_H

#include "stm32f1xx.h"

static inline void rcc_gpioa_enable(void) { RCC->APB2ENR |= RCC_APB2ENR_IOPAEN; }
static inline void rcc_gpiob_enable(void) { RCC->APB2ENR |= RCC_APB2ENR_IOPBEN; }
static inline void rcc_gpioc_enable(void) { RCC->APB2ENR |= RCC_APB2ENR_IOPCEN; }
static inline void rcc_spi1_enable(void)  { RCC->APB2ENR |= RCC_APB2ENR_SPI1EN; }
static inline void rcc_spi2_enable(void)  { RCC->APB1ENR |= RCC_APB1ENR_SPI2EN; }
static inline void rcc_uart1_enable(void){ RCC->APB2ENR |= RCC_APB2ENR_USART1EN; }
static inline void rcc_uart2_enable(void){ RCC->APB1ENR |= RCC_APB1ENR_USART2EN; }
static inline void rcc_uart3_enable(void){ RCC->APB1ENR |= RCC_APB1ENR_USART3EN; }

#endif