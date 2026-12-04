#pragma once
#include <stm32f407xx.h>
#include "gpio.h"

#define CS_PIN       ((GPIO_t){GPIOB, 12}) // PB12


typedef enum {
    SPI_FRAME_8BIT  = 0,
    SPI_FRAME_16BIT = 1
} SPI_FrameFormat_t;

void spi_init(void);
void spi_setFrameFormat(SPI_FrameFormat_t frame_format);
void spi_transmitBytes(void* tx_buffer, uint16_t length); 
void spi_receiveBytes(void* rx_buffer, uint16_t length);
