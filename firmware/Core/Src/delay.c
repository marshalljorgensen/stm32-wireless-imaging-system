#include "delay.h"
#include "stm32l4xx_hal.h"

extern TIM_HandleTypeDef htim2;

void delay_init(void)
{
    HAL_TIM_Base_Start(&htim2);
}

void delay_us(uint32_t nus)
{
    __HAL_TIM_SET_COUNTER(&htim2, 0);
    while (__HAL_TIM_GET_COUNTER(&htim2) < nus);
}

void delay_ms(uint16_t nms)
{
    HAL_Delay(nms);
}

