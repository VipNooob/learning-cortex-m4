#include "timer.h"
#include "stm32f407xx.h"


void timer1_init(){
  
}

void timer2_init(){
  // Edge-aligned mode. The counter counts up.

  TIM2->CR1 |= TIM_CR1_ARPE; // Enable ARR preload





  TIM2->CR1 |= TIM_CR1_CEN; // Enable timer2 counter

}