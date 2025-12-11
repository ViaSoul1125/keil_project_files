#include "track.h"
#include "stm32f4xx.h"

void track_init(void)
{
    RCC_AHB1PeriphClockCmd(RCC_AHB1Periph_GPIOB, ENABLE);
    RCC_AHB1PeriphClockCmd(RCC_AHB1Periph_GPIOE, ENABLE);

    GPIO_InitTypeDef GPIO_InitStruct;
    GPIO_InitStruct.GPIO_Pin = GPIO_Pin_6;
    GPIO_InitStruct.GPIO_Mode = GPIO_Mode_IN;
    GPIO_InitStruct.GPIO_OType = GPIO_OType_PP;
    GPIO_InitStruct.GPIO_Speed = GPIO_Speed_50MHz;
    GPIO_InitStruct.GPIO_PuPd = GPIO_PuPd_NOPULL;
    GPIO_Init(GPIOB, &GPIO_InitStruct);

    GPIO_InitStruct.GPIO_Pin = GPIO_Pin_5 | GPIO_Pin_6;
    GPIO_Init(GPIOE, &GPIO_InitStruct);

}

uint8_t track_left_read(void)   //B6
{
    return GPIO_ReadInputDataBit(GPIOB, GPIO_Pin_6);
}

uint8_t track_middle_read(void)   //E5
{
    return GPIO_ReadInputDataBit(GPIOE, GPIO_Pin_5);
}

uint8_t track_right_read(void)   //E6
{
    return GPIO_ReadInputDataBit(GPIOE, GPIO_Pin_6);
}

uint8_t track_stop_read(void)
{
    if(!(GPIO_ReadInputDataBit(GPIOB, GPIO_Pin_6) && GPIO_ReadInputDataBit(GPIOE, GPIO_Pin_6)&& GPIO_ReadInputDataBit(GPIOE, GPIO_Pin_5)))
    {
        return 1;
    }
    return 0;
}
