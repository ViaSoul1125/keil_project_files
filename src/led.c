#include "stm32f4xx.h"

void led_init(void)
{
    /* 使能两个端口时钟 */
    RCC_AHB1PeriphClockCmd(RCC_AHB1Periph_GPIOF, ENABLE);
    RCC_AHB1PeriphClockCmd(RCC_AHB1Periph_GPIOE, ENABLE);

    GPIO_InitTypeDef GPIO_InitStruct;

    /* 初始化 GPIOF 的 Pin9/10 */
    GPIO_InitStruct.GPIO_Pin = GPIO_Pin_9 | GPIO_Pin_10;
    GPIO_InitStruct.GPIO_Mode = GPIO_Mode_OUT;
    GPIO_InitStruct.GPIO_OType = GPIO_OType_PP;
    GPIO_InitStruct.GPIO_Speed = GPIO_Speed_50MHz;
    GPIO_InitStruct.GPIO_PuPd = GPIO_PuPd_NOPULL;
    GPIO_Init(GPIOF, &GPIO_InitStruct);

    /* 初始化 GPIOE 的 Pin13/14 */
    GPIO_InitStruct.GPIO_Pin = GPIO_Pin_13 | GPIO_Pin_14;
    GPIO_Init(GPIOE, &GPIO_InitStruct);
}

void led_f_on(uint16_t pin)
{
    GPIO_ResetBits(GPIOF, pin);
}
void led_e_on(uint16_t pin)
{
    GPIO_ResetBits(GPIOE, pin);
}
void led_f_off(uint16_t pin)
{
    GPIO_SetBits(GPIOF, pin);
}
void led_e_off(uint16_t pin)
{
    GPIO_SetBits(GPIOE, pin);
}