#include "main.h"
#include "cmsis_gcc.h"
#include "stm32f446xx.h"
#include "stm32f4xx_hal_cortex.h"


static void LED_Init(void) {
  RCC->AHB1ENR |= RCC_AHB1ENR_GPIOAEN;
  (void)RCC->AHB1ENR;
  // Set PA5 "output"
  GPIOA->MODER &= ~GPIO_MODER_MODER5_Msk;
  GPIOA->MODER |= GPIO_MODER_MODER5_0;
}

static void Button_Init(void) {
  RCC->AHB1ENR |= RCC_AHB1ENR_GPIOCEN;
  (void)RCC->AHB1ENR;
  // Set PC13 "input" and pull-up it
  GPIOC->MODER &= ~GPIO_MODER_MODER13_Msk;
  GPIOC->PUPDR &= ~GPIO_PUPDR_PUPD13_Msk;
  GPIOC->PUPDR |= GPIO_PUPDR_PUPDR13_0;
}

static void Interrupt_Init(void) {
  RCC->APB2ENR |= RCC_APB2ENR_SYSCFGEN;
  (void)RCC->APB2ENR;
  // Line EXTI 13 set port C
  SYSCFG->EXTICR[3] &= ~SYSCFG_EXTICR4_EXTI13_Msk;
  SYSCFG->EXTICR[3] |= SYSCFG_EXTICR4_EXTI13_PC;
  // Enable interrupt for 13 line
  EXTI->IMR &= ~EXTI_IMR_MR13_Msk;
  EXTI->IMR |= EXTI_IMR_IM13;
  // Set type of the event "falling trigger"
  EXTI->FTSR &= ~EXTI_FTSR_TR13_Msk;
  EXTI->FTSR |= EXTI_FTSR_TR13;
  // NVIC Id IRQ40
  HAL_NVIC_EnableIRQ(EXTI15_10_IRQn);
}

void EXTI15_10_IRQHandler(void) {
  if(EXTI->PR & EXTI_PR_PR13) {
    GPIOA->ODR ^= GPIO_ODR_ODR_5;
    EXTI->PR = EXTI_PR_PR13;
    (void)EXTI->PR; // delay
  }
}

int main(void) {
  LED_Init();
  Button_Init();
  Interrupt_Init();
  while (1)
  {
    __NOP();
  }
}