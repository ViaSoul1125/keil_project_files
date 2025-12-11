
#include "delay.h"
#include "stm32f4xx.h"

// 全局变量：SysTick中断计数（用于嵌套延时）
static volatile uint32_t g_delay_ms_cnt = 0;

/*********************************************************************
 * 函数名：SysTick_Handler
 * 描述：SysTick定时器中断服务函数（1ms触发一次）
 * 注意：必须在stm32f4xx_it.c中注释掉默认的空函数，避免冲突
 *********************************************************************/
void SysTick_Handler(void)
{
    if (g_delay_ms_cnt > 0)
    {
        g_delay_ms_cnt--;  // 计数减1
    }
}

/*********************************************************************
 * 函数名：delay_ms
 * 描述：简易毫秒级延时函数（基于SysTick）
 * 参数：nms - 延时毫秒数（范围：1~0xFFFFFF，约49天，实际使用中无需这么大）
 *********************************************************************/
void delay_ms(int nms)
{
    if (nms <= 0)
        return;  // 非法参数，直接返回

    g_delay_ms_cnt = nms;  // 初始化计数

    // 配置SysTick，开启中断+定时器
    SysTick_Config(168000000 / 1000);  

    // 等待计数归零（忙等，不占用CPU其他资源，仅等待中断触发）
    while (g_delay_ms_cnt > 0);

    SysTick->CTRL &= ~SysTick_CTRL_ENABLE_Msk;  // 关闭SysTick定时器
    SysTick->VAL = 0;                          // 清空当前值
}



