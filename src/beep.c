#include "stm32f4xx.h"


void beep_init(void)
{
    /* 使能 GPIOC 时钟 */
    RCC_AHB1PeriphClockCmd(RCC_AHB1Periph_GPIOF, ENABLE);

    GPIO_InitTypeDef GPIO_InitStruct;

    /* 初始化 GPIOC 的 Pin6 */
    GPIO_InitStruct.GPIO_Pin = GPIO_Pin_8;
    GPIO_InitStruct.GPIO_Mode = GPIO_Mode_OUT;
    GPIO_InitStruct.GPIO_OType = GPIO_OType_PP;
    GPIO_InitStruct.GPIO_Speed = GPIO_Speed_50MHz;
    GPIO_InitStruct.GPIO_PuPd = GPIO_PuPd_NOPULL;
    GPIO_Init(GPIOF, &GPIO_InitStruct);
}
void beep_on(void)
{
    GPIO_SetBits(GPIOF, GPIO_Pin_8);
}

void beep_off(void)
{
    GPIO_ResetBits(GPIOF, GPIO_Pin_8);
}  
