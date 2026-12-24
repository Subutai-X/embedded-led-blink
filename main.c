#include "stm32f4xx_hal.h"
#include <stdio.h>

int main(void)
{
  HAL_Init();

  /* The board's LED: PA5 */
  __HAL_RCC_GPIOA_CLK_ENABLE();
  GPIO_InitTypeDef led = {0};
  led.Pin = GPIO_PIN_5;
  led.Mode = GPIO_MODE_OUTPUT_PP;
  led.Pull = GPIO_NOPULL;
  led.Speed = GPIO_SPEED_FREQ_LOW;
  HAL_GPIO_Init(GPIOA, &led);

  printf("Hello from the STM32 HAL, at %lu MHz\n", SystemCoreClock / 1000000);
  while (1)
  {
    HAL_GPIO_WritePin(GPIOA, GPIO_PIN_5, GPIO_PIN_SET);    /* LED ON */
    HAL_Delay(100);
    HAL_GPIO_WritePin(GPIOA, GPIO_PIN_5, GPIO_PIN_RESET);  /* LED OFF */
    HAL_Delay(500);
  }
}
