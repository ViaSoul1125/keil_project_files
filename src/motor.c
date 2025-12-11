#include "motor.h"
void motor_init(void)
{
    // 初始化电机控制引脚
    RCC_AHB1PeriphClockCmd(RCC_AHB1Periph_GPIOC, ENABLE);
    GPIO_InitTypeDef GPIO_InitStruct;
    GPIO_InitStruct.GPIO_Pin = GPIO_Pin_6 | GPIO_Pin_7 | GPIO_Pin_8 | GPIO_Pin_9;
    GPIO_InitStruct.GPIO_Mode = GPIO_Mode_OUT;
    GPIO_InitStruct.GPIO_OType = GPIO_OType_PP;
    GPIO_InitStruct.GPIO_Speed = GPIO_Speed_50MHz;
    GPIO_InitStruct.GPIO_PuPd = GPIO_PuPd_NOPULL;
    GPIO_Init(GPIOC, &GPIO_InitStruct);
    // 具体实现根据硬件连接进行配置
}
void motor_forward(void)
{
    // 控制电机前进
    GPIO_SetBits(GPIOC, GPIO_Pin_7 | GPIO_Pin_8);
    GPIO_ResetBits(GPIOC, GPIO_Pin_6 | GPIO_Pin_9);

}
void motor_backward(void)
{
    // 控制电机后退
    GPIO_SetBits(GPIOC, GPIO_Pin_6 | GPIO_Pin_9);
    GPIO_ResetBits(GPIOC, GPIO_Pin_7 | GPIO_Pin_8);
}

void motor_right_low(void)
{
    // 控制电机右转
    GPIO_SetBits(GPIOC, GPIO_Pin_8);
    GPIO_ResetBits(GPIOC, GPIO_Pin_6 | GPIO_Pin_7 | GPIO_Pin_9);
}
void motor_right_max(void)
{
    // 控制电机右转
    GPIO_SetBits(GPIOC, GPIO_Pin_6 | GPIO_Pin_7);
    GPIO_ResetBits(GPIOC, GPIO_Pin_8 | GPIO_Pin_9);
}

void motor_left_low(void)
{
    // 控制电机左转
    GPIO_SetBits(GPIOC, GPIO_Pin_7);
    GPIO_ResetBits(GPIOC, GPIO_Pin_6 | GPIO_Pin_8 | GPIO_Pin_9);
}

void motor_left_max(void)
{
    // 控制电机左转
    GPIO_SetBits(GPIOC, GPIO_Pin_8 | GPIO_Pin_9);
    GPIO_ResetBits(GPIOC, GPIO_Pin_6 | GPIO_Pin_7);
}
void motor_stop(void)
{
    // 停止电机
    GPIO_ResetBits(GPIOC, GPIO_Pin_6 | GPIO_Pin_7 | GPIO_Pin_8 | GPIO_Pin_9);
}