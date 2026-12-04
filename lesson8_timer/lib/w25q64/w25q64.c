#include "w25q64.h"
#include "spi.h"
#include "gpio.h"
#include "utils.h"


void w25q64_SendCommand(uint8_t command){
    // Save current data frame format
    uint8_t is16bit = (SPI2->CR1 & SPI_CR1_DFF) != 0;

    // Configure SPI for 8-bits data frames (cos it's impossible to send 1-byte command when DFF=16-bits)
    if (is16bit) {
        spi_setFrameFormat(SPI_FRAME_8BIT);
    }

    RESET_PIN(CS_PIN);
    spi_transmitBytes(&command, 1);
    SET_PIN(CS_PIN);

    // Restore 16-bit data frame format
    if (is16bit) {
        spi_setFrameFormat(SPI_FRAME_16BIT);
    }
}

void w25q64_Reset(void){
  w25q64_SendCommand(ENABLE_RESET_CMD);
  w25q64_SendCommand(RESET_DEVICE);

  delay_ms(2);
}

// Sector Erase (0x20) followed by the 24-bit address anywhere inside the target sector
void w25q64_SectorErase(uint32_t sector_address){
  uint8_t status = 0x00;

  w25q64_SendCommand(WRITE_ENABLE);
  
  RESET_PIN(CS_PIN);
  spi_transmitBytes(&(uint8_t){SECTOR_ERASE_4KB}, 1);
  spi_transmitBytes(&(uint8_t){(sector_address >> 16) & 0xFF}, 1); 
  spi_transmitBytes(&(uint8_t){(sector_address >> 8) & 0xFF}, 1); 
  spi_transmitBytes(&(uint8_t){sector_address & 0xFF}, 1); 
  SET_PIN(CS_PIN);
  
  RESET_PIN(CS_PIN);
  spi_transmitBytes(&(uint8_t){READ_STATUS_REGISTER_1}, 1);
  do {
    spi_receiveBytes(&status, 1);
  }
  while(status & 0x01);
  SET_PIN(CS_PIN);
  
  w25q64_SendCommand(WRITE_DISABLE);
}

void w25q64_WriteData(uint32_t flash_address, void* tx_buffer, uint16_t length){
  uint16_t status = 0x00;
  // Get configured data frame format
  uint8_t is16bit = (SPI2->CR1 & SPI_CR1_DFF) != 0;

  // Wait until transmission is completed
  while (!(SPI2->SR & SPI_SR_TXE));
  while (SPI2->SR & SPI_SR_BSY);

  w25q64_SendCommand(WRITE_ENABLE);
  
  RESET_PIN(CS_PIN);
  if (is16bit){
    spi_transmitBytes(&(uint16_t){((PAGE_PROGRAM << 8) & 0xFF00) | ((flash_address >> 16) & 0x00FF)}, 1);
    spi_transmitBytes(&(uint16_t){flash_address & 0xFFFF}, 1);
    spi_transmitBytes(tx_buffer, length);
  }
  else{
    spi_transmitBytes(&(uint8_t){PAGE_PROGRAM}, 1);
    spi_transmitBytes(&(uint8_t){(flash_address >> 16) & 0xFF}, 1);
    spi_transmitBytes(&(uint8_t){(flash_address >> 8) & 0xFF}, 1);
    spi_transmitBytes(&(uint8_t){flash_address & 0xFF}, 1);
    spi_transmitBytes(tx_buffer, length);
  }
  SET_PIN(CS_PIN);
  
  RESET_PIN(CS_PIN); 
  if (is16bit){
    while ((SPI2->SR & SPI_SR_TXE) == 0);
    SPI2->DR = (uint16_t)(READ_STATUS_REGISTER_1 << 8) | 0x00FF;
    while ((SPI2->SR & SPI_SR_RXNE) == 0);
    status = SPI2->DR;
    while ((SPI2->SR & SPI_SR_BSY) != 0);
  
    while(status & 0x01){
      spi_receiveBytes(&status, 1);
    }
  }
  else{
    spi_transmitBytes(&(uint8_t){READ_STATUS_REGISTER_1}, 1);
    do {
      spi_receiveBytes(&status, 1);
    }
    while(status & 0x01);
  }
  SET_PIN(CS_PIN);

  w25q64_SendCommand(WRITE_DISABLE);
}

void w25q64_ReadData(uint32_t flash_address, void* rx_buffer, uint16_t length){
  // The instruction is initiated by driving the /CS pin low and 
  // then shifting the instruction code “03h” followed by a 
  // 24-bit address (A23-A0) into the DI pin.
  RESET_PIN(CS_PIN);
  spi_transmitBytes(&(uint8_t){READ_DATA}, 1);
  spi_transmitBytes(&(uint8_t){(flash_address >> 16) & 0xFF}, 1);
  spi_transmitBytes(&(uint8_t){(flash_address >> 8) & 0xFF}, 1);
  spi_transmitBytes(&(uint8_t){flash_address & 0xFF}, 1);     
  spi_receiveBytes(rx_buffer, length); 
  SET_PIN(CS_PIN);
}