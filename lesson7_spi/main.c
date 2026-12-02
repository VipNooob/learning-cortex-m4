#include <stdio.h>
#include <stm32f407xx.h>
#include "clock.h"
#include "gpio.h"
#include "debounce_handler.h"
#include "utils.h"
#include "spi.h"
#include "w25q64.h"


volatile uint32_t debounce_counter_ms = 0;
volatile uint32_t systick_counter_ms = 0;
volatile uint32_t delay_counter_ms = 0;

uint8_t spi2_bufferRx[128];
uint8_t spi2_bufferTx[128] = {
  [0] = 0x01,
  [1] = 0x03,
  [2] = 0x02,
};


int main(void) {
  // Setup clock: AHB = SYSCLK = 168Mhz, APB1 = 42MHz, APB2 = 84MHz
  ClockInit168MHz();
  
  // PD12 - green led, PD13 - orange led, PD14 - red led, PD15 - blue led
  // PA0 - button1, PA1 - button2, PA2 - button3
  GPIO_Init();
  
  // debounce handler
  Button_t buttons[] = {
    {
        .gpio = BUTTON1,
        .last_sampled_state = Released,
        .verified_state = Released,
        .consecutive_samples = 0,
    },
    {
        .gpio = BUTTON2,
        .last_sampled_state = Released,
        .verified_state = Released,
        .consecutive_samples = 0,
    },
    {
        .gpio = BUTTON3,
        .last_sampled_state = Released,
        .verified_state = Released,
        .consecutive_samples = 0,
    }
  };
  
  // Setup SYSTYCK
  SysTick_Config(168000);
  
  // Init SPI2 
  spi_init();
  
  // Reset w25q64 flash memory
  w25q64_Reset();
  
  // Erase for test
  w25q64_SectorErase(FLASH_ADDRESS);

  // Read data in FLASH memory at 0x303030 in order to make sure that the required data wasn't written before
  w25q64_ReadData(FLASH_ADDRESS, spi2_bufferRx, 3); 
  if (((spi2_bufferRx[2] << 16) | (spi2_bufferRx[1] << 8) | spi2_bufferRx[0]) != 0x030201){
    // w25q64_SectorErase(FLASH_ADDRESS);
  
    // Write first byte in flash (dff = 8 bits)
    w25q64_WriteData(FLASH_ADDRESS, spi2_bufferTx, 1);
    // Configure spi for dff = 16 bit
    spi_setFrameFormat(SPI_FRAME_16BIT);
    // Write last two bytes in flash (dff = 16 bits)
    w25q64_WriteData(FLASH_ADDRESS + 1, spi2_bufferTx + 1, 1);
    // Restore spi to dff = 8 bit
    spi_setFrameFormat(SPI_FRAME_8BIT);
  }

  while (1){
    
    int16_t pressed_button = process_debounce(buttons, ARRAY_SIZE(buttons));
    
    switch (pressed_button) {
      case 0:   
      case 1:
      case 2:
        w25q64_ReadData(FLASH_ADDRESS + pressed_button, spi2_bufferRx, 1);
        // Number should belongs to the range [1, 3]
        if (((spi2_bufferRx[0] != 0xFF) && (spi2_bufferRx[0] >= 0x01 && spi2_bufferRx[0] <= 0x03))){
          LED_ON(((GPIO_t){GPIOD, 12 + spi2_bufferRx[0]}));  
        }
        break;

      default:
        break; 
    }
  }
  
}

void SysTick_Handler(void){
  debounce_counter_ms++;
  systick_counter_ms++;

  if (delay_counter_ms != 0x00) {
        delay_counter_ms--;
  }
}

/*************************** End of file ****************************/
