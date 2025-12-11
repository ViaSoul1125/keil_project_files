#include "stm32f4xx.h"
void key_init(void)
{
    /* 使能 GPIOC 时钟 */
    //A0 E2 E3 E4 
    RCC_AHB1PeriphClockCmd(RCC_AHB1Periph_GPIOA, ENABLE);
    RCC_AHB1PeriphClockCmd(RCC_AHB1Periph_GPIOE, ENABLE);

    GPIO_InitTypeDef GPIO_InitStruct;

    GPIO_InitStruct.GPIO_Pin = GPIO_Pin_0;
    GPIO_InitStruct.GPIO_Mode = GPIO_Mode_IN;
    GPIO_InitStruct.GPIO_OType = GPIO_OType_PP;
    GPIO_InitStruct.GPIO_Speed = GPIO_Speed_50MHz;
    GPIO_InitStruct.GPIO_PuPd = GPIO_PuPd_UP;
    GPIO_Init(GPIOA, &GPIO_InitStruct);

    GPIO_InitStruct.GPIO_Pin = GPIO_Pin_2 | GPIO_Pin_3 | GPIO_Pin_4;
    GPIO_Init(GPIOE, &GPIO_InitStruct);
}
/*
KEY1--PinA0
KEY2--PinE2
KEY3--PinE3
KEY4--PinE4
*/


uint8_t key_a0_read(void)
{
    return GPIO_ReadInputDataBit(GPIOA, GPIO_Pin_0);
}

uint8_t key_e2_read(void)
{
    return GPIO_ReadInputDataBit(GPIOE, GPIO_Pin_2);
}

uint8_t key_e3_read(void)
{
    return GPIO_ReadInputDataBit(GPIOE, GPIO_Pin_3);
}

uint8_t key_e4_read(void)
{
    return GPIO_ReadInputDataBit(GPIOE, GPIO_Pin_4);
}

uint8_t key_read(GPIO_TypeDef* GPIOx, uint16_t pin)
{
    
    return GPIO_ReadInputDataBit(GPIOx, pin);
}

