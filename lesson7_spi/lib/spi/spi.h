#pragma once
#include <stm32f407xx.h>


void spi_init(void);
void spi_transmitBytes(uint8_t* tx_buffer, uint16_t length); 
void spi_receiveBytes(uint8_t* rx_buffer, uint16_t length);
