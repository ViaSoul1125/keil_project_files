#include "avoid.h"
#include "stm32f4xx.h"
#include "track.h"
#include "status_get.h"
#include "motor.h"

void turn_180(void)
{
    // 1. 退后一段距离
    motor_backward();
    delay_ms(1000); // 根据实际情况调整时间

    // 2. 停止缓冲
    motor_stop();
    delay_ms(100);

    // 3. 倒转180度 (原地旋转)
    motor_right_max();
    delay_ms(2000); // 根据实际情况调整时间

    // 4. 停止
    motor_stop();
    delay_ms(100);
}

void turn_r90(void)
{
    // 右转90度
    motor_right_max();
    delay_ms(1000); // 根据实际情况调整时间

    // 停止
    motor_stop();
    delay_ms(100);
}

void turn_l90(void)
{
    // 左转90度
    motor_left_max();
    delay_ms(1000); // 根据实际情况调整时间

    // 停止
    motor_stop();
    delay_ms(100);
}

void avoid_run(void)
{
    // 假设传感器逻辑：0=有障碍物，1=无障碍物
    // status位序：[Bit2:左] [Bit1:中] [Bit0:右]
    
    uint8_t status = status_get();
    
    switch (status)
    {
    // --- 前方有障碍 (中间传感器为0) ---
    case 0: // 000: 左中右都有障碍
        turn_180(); // 遇到前方障碍，后退并掉头
        break;

    // --- 仅左侧有障碍 ---
    case 3: // 011: 左有障碍，中右无
        turn_r90(); // 向右转90度
        break;

    // --- 仅右侧有障碍 ---
    case 6: // 110: 右有障碍，左中无
        turn_l90(); // 向左转90度
        break;


    case 7: // 111: 左中右均无障碍
        motor_forward(); // 继续前进
        break;

    // --- 无障碍
    default:
        motor_forward();
        break;
    }
}