#include "spi.h"
#include <stddef.h>

void spi_init(void){
  // SPI2_Pins:
  // PB12 - NSS, PB13 - SCK, PB14 - MISO, PB15 - MOSI
  RCC->AHB1ENR |= RCC_AHB1ENR_GPIOBEN;
  // Set PB12 as GPIO
  GPIOB->MODER |= GPIO_MODER_MODER12_0; 
  // PB13-15 = alternate function mode
  GPIOB->MODER |= (GPIO_MODER_MODER13_1 | GPIO_MODER_MODER14_1 | GPIO_MODER_MODER15_1); 
  // Set AF5 function for them
  GPIOB->AFR[1] |= ((GPIO_AFRH_AFSEL13_0 | GPIO_AFRH_AFSEL13_2) | (GPIO_AFRH_AFSEL14_0 | GPIO_AFRH_AFSEL14_2) | (GPIO_AFRH_AFSEL15_0 | GPIO_AFRH_AFSEL15_2));
  // Setup them to work in push-pull configuration
  GPIOB->OTYPER &= ~(GPIO_OTYPER_OT_12 | GPIO_OTYPER_OT_13 | GPIO_OTYPER_OT_14 | GPIO_OTYPER_OT_15);
  // Set fastest speed for specified pins
  GPIOB->OSPEEDR |= (GPIO_OSPEEDER_OSPEEDR12 | GPIO_OSPEEDER_OSPEEDR13 | GPIO_OSPEEDER_OSPEEDR14 | GPIO_OSPEEDER_OSPEEDR15);
  
  // Set CS 
  SET_PIN(CS_PIN);

  // Enable SPI2 clock
  RCC->APB1ENR |= RCC_APB1ENR_SPI2EN;
  SPI2->CR1 |= (SPI_CR1_BR_2); // 42MHz / 32 = 1_312_500 MHz
  // Mode 0: idle sck state is reset, latch data on the first edge of sck (SPI MODE0)
  SPI2->CR1 &= ~(SPI_CR1_CPOL | SPI_CR1_CPHA);
  // Set 8-bit data format
  SPI2->CR1 &= ~(SPI_CR1_DFF);
  // Set MSB first frame format
  SPI2->CR1 &= ~(SPI_CR1_LSBFIRST);
  // Enable software slave management
  SPI2->CR1 |= (SPI_CR1_SSM | SPI_CR1_SSI);
  // Set master configuration
  SPI2->CR1 |= (SPI_CR1_MSTR);
  // Enable SPI
  SPI2->CR1 |= (SPI_CR1_SPE);
}

void spi_setFrameFormat(SPI_FrameFormat_t frame_format){
    // Wait until the transmit buffer is empty
    while (!(SPI2->SR & SPI_SR_TXE));
    // Wait until the transmission is completed
    while (SPI2->SR & SPI_SR_BSY);

    // Disable SPI
    SPI2->CR1 &= ~SPI_CR1_SPE;

    // Set data frame format
    if (frame_format == SPI_FRAME_16BIT) {
        SPI2->CR1 |= SPI_CR1_DFF;
    } else {
        SPI2->CR1 &= ~SPI_CR1_DFF;
    }

    // Enable SPI
    SPI2->CR1 |= SPI_CR1_SPE;
}

void spi_transmitBytes(void* tx_buffer, uint16_t length){
  // Process boundary conditions
  if (tx_buffer == NULL || length == 0)
      return;
  
  // Get configured data frame format
  uint8_t is16bit = (SPI2->CR1 & SPI_CR1_DFF) != 0;

  // Send first data frame
  SPI2->DR = is16bit ? ((uint16_t*)tx_buffer)[0] : ((uint8_t*)tx_buffer)[0];

  // Send frames (2...n), receive frames (1...n-1)
  for (uint16_t i = 1; i < length; i++){
    while ((SPI2->SR & SPI_SR_TXE) == 0);
    SPI2->DR = is16bit ? ((uint16_t*)tx_buffer)[i] : ((uint8_t*)tx_buffer)[i];

    while ((SPI2->SR & SPI_SR_RXNE) == 0);
    (void)SPI2->DR;
  }

  // Read last received frame
  while ((SPI2->SR & SPI_SR_RXNE) == 0);
  (void)SPI2->DR;

  // Wait until transmission is complete
  while ((SPI2->SR & SPI_SR_TXE) == 0);
  while ((SPI2->SR & SPI_SR_BSY) != 0);
}

void spi_receiveBytes(void* rx_buffer, uint16_t length){
  // Process boundary conditions
  if (rx_buffer == NULL || length == 0)
      return;

  // Get configured data frame format
  uint8_t is16bit = (SPI2->CR1 & SPI_CR1_DFF) != 0;

  // Send dummy word (0xFF or 0x00FF)
  SPI2->DR = 0xFF;

  // Send (2-n), read (1, n - 1)
  for (uint16_t i = 1; i < length; i++){   
    while((SPI2->SR & SPI_SR_TXE) == 0);
    SPI2->DR = 0xFF; // Send dummy word

    while((SPI2->SR & SPI_SR_RXNE) == 0);
    if (is16bit == 1){
      ((uint16_t*)rx_buffer)[i - 1] = SPI2->DR;  
    }
    else{
      ((uint8_t*)rx_buffer)[i - 1] = SPI2->DR;
    }
  }

  // Read last received byte
  while ((SPI2->SR & SPI_SR_RXNE) == 0);
    if (is16bit == 1){
      ((uint16_t*)rx_buffer)[length - 1] = SPI2->DR;  
    }
    else{
      ((uint8_t*)rx_buffer)[length - 1] = SPI2->DR;
    }

  // Wait until transmission is complete
  while ((SPI2->SR & SPI_SR_TXE) == 0);
  while ((SPI2->SR & SPI_SR_BSY) != 0);
}
