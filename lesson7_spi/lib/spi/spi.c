#include "spi.h"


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
  
  // Enable SPI2 clock
  RCC->APB1ENR |= RCC_APB1ENR_SPI2EN;
  SPI2->CR1 |= (SPI_CR1_BR_2); // 42MHz / 32 = 1_312_500 MHz
  // Mode 0: idle sck state is reset, latch data on the second edge of sck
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

void spi_transmitBytes(uint8_t* tx_buffer, uint16_t length){
  
  
  
}

void spi_receiveBytes(uint8_t* rx_buffer, uint16_t length){



}