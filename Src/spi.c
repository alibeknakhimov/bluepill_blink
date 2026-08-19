#include "stm32f1xx.h"
#include "gpio.h"
#include "rcc.h"

void spi_init(SPI_TypeDef *spi, uint8_t baudrate)
{
    if (spi == SPI1) {
        rcc_spi1_enable();
        gpio_spi1_init();
    }
    if (spi == SPI2) {
        rcc_spi2_enable();
        gpio_spi2_init();
    }
    // Initialize other SPI peripherals if needed
    spi->CR1 &= ~SPI_CR1_BIDIMODE;
    spi->CR1 &= ~SPI_CR1_DFF;
    spi->CR1 |= SPI_CR1_SSM | SPI_CR1_SSI;
    spi->CR1 &= ~SPI_CR1_LSBFIRST;
    spi->CR1 &= ~SPI_CR1_BR;
    spi->CR1 |= (baudrate << SPI_CR1_BR_Pos);
    spi->CR1 |= SPI_CR1_MSTR;
    spi->CR1 &= ~SPI_CR1_CPOL;
    spi->CR1 &= ~SPI_CR1_CPHA;
    spi->CR1 |= SPI_CR1_SPE;
}

void spi_transmit(SPI_TypeDef *spi, uint8_t data)
{
    while (!(spi->SR & SPI_SR_TXE))
        ;
    spi->DR = data;
    // Обязательно ждем окончания передачи и считываем полученный байт в никуда,
    // чтобы очистить флаг RXNE и избежать переполнения (OVR)
    while (!(spi->SR & SPI_SR_RXNE))
        ;
    (void)spi->DR;
}

uint8_t spi_receive(SPI_TypeDef *spi)
{
    while (!(spi->SR & SPI_SR_TXE))
        ;
    spi->DR = 0xFF; // Отправляем dummy-байт, чтобы сгенерировать такты SCK
    while (!(spi->SR & SPI_SR_RXNE))
        ;
    return spi->DR;
}