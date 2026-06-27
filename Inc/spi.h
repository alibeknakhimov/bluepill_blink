#ifndef SPI_H
#define SPI_H
#include "stdint.h"

void spi1_init(void);
void spi1_transmit(uint8_t data);
uint8_t spi1_receive(void);

#endif