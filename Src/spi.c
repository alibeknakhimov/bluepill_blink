#include "stm32f1xx.h"
#include "gpio.h"
#include "rcc.h"

void spi1_init(void)
{
    rcc_spi1_enable();
    gpio_spi1_init();
    SPI1->CR1 &= ~SPI_CR1_BIDIMODE;
    SPI1->CR1 &= ~SPI_CR1_DFF;
    SPI1->CR1 |= SPI_CR1_SSM | SPI_CR1_SSI;
    SPI1->CR1 &= ~SPI_CR1_LSBFIRST;
    SPI1->CR1 &= ~SPI_CR1_BR;
    SPI1->CR1 |= SPI_CR1_MSTR;
    SPI1->CR1 &= ~SPI_CR1_CPOL;
    SPI1->CR1 &= ~SPI_CR1_CPHA;
    SPI1->CR1 |= SPI_CR1_SPE;
}

void spi1_transmit(uint8_t data)
{
    while (!(SPI1->SR & SPI_SR_TXE))
        ;
    SPI1->DR = data;
    // Обязательно ждем окончания передачи и считываем полученный байт в никуда,
    // чтобы очистить флаг RXNE и избежать переполнения (OVR)
    while (!(SPI1->SR & SPI_SR_RXNE))
        ;
    (void)SPI1->DR;
}

uint8_t spi1_receive(void)
{
    while (!(SPI1->SR & SPI_SR_TXE))
        ;
    SPI1->DR = 0xFF; // Отправляем dummy-байт, чтобы сгенерировать такты SCK
    while (!(SPI1->SR & SPI_SR_RXNE))
        ;
    return SPI1->DR;
}