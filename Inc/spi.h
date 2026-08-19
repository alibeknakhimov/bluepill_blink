#ifndef SPI_H
#define SPI_H
#include "stdint.h"

void spi_init(SPI_TypeDef *spi, uint8_t baudrate);
void spi_transmit(SPI_TypeDef *spi, uint8_t data);
uint8_t spi_receive(SPI_TypeDef *spi);

#endif