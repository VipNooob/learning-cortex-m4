#include <stdio.h>
#include <stm32f407xx.h>
#include "clock.h"
#include "gpio.h"
#include "debounce_handler.h"
#include "utils.h"
#include "spi.h"


volatile uint32_t debounce_counter_ms = 0;
volatile uint32_t systick_counter_ms = 0;
volatile uint32_t delay_counter_ms = 0;

uint8_t spi2_bufferRx[128];
uint8_t spi2_bufferTx[128];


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
  
  // Init SPI2 
  spi_init();

  // Setup SYSTYCK
  SysTick_Config(168000); 
  
  while (1){
    
    int16_t pressed_button = process_debounce(buttons, ARRAY_SIZE(buttons));
    delay_ms(250); 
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
