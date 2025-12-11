#include "stm32f4xx.h"
#include "delay.h"

#define LEFT_SENSOR GPIO_ReadInputDataBit(GPIOB, GPIO_Pin_6)   // PB6 left
#define CENTER_SENSOR GPIO_ReadInputDataBit(GPIOE, GPIO_Pin_5) // PE5 center
#define RIGHT_SENSOR GPIO_ReadInputDataBit(GPIOE, GPIO_Pin_6)  // PE6 right

#define WINDOW_SIZE 5       // 滑动窗口大小，越大越平滑但延迟越高

uint8_t search_step = 0; // 用于记录搜索步骤

uint8_t status_get(void)
{
    uint8_t status = 0;

    // 读取三个传感器的状态并组合成三位二进制数
    status |= (LEFT_SENSOR ? 1 : 0) << 2;	// 左传感器 - 最高位
    status |= (CENTER_SENSOR ? 1 : 0) << 1; // 中传感器 - 中间位
    status |= (RIGHT_SENSOR ? 1 : 0);		// 右传感器 - 最低位

    return status;
}

// 改为滑动窗口统计（非阻塞）
// 每次调用更新一个数据点，返回当前窗口的平均值
uint8_t status_get_avg(void)
{
    static uint8_t window[WINDOW_SIZE] = {0}; // 历史数据缓存
    static uint8_t index = 0;                 // 当前写入位置
    static uint8_t count = 0;                 // 当前有效数据个数

    // 1. 获取当前瞬时状态
    uint8_t current_val = status_get();

    // 2. 写入窗口（覆盖最旧数据）
    window[index] = current_val;
    
    // 3. 移动索引（循环队列）
    index++;
    if (index >= WINDOW_SIZE) {
        index = 0;
    }

    // 4. 统计有效数据个数（处理启动初期窗口未满的情况）
    if (count < WINDOW_SIZE) {
        count++;
    }

    // 5. 计算总和
    uint16_t sum = 0;
    for (int i = 0; i < count; ++i)
    {
        sum += window[i];
    }

    // 6. 返回平均值（四舍五入到最近整数）
    return (uint8_t)((sum + count / 2) / count);
}

void status_run(uint8_t status)
{
    switch (status)
		{
		case 0: // 000 
			break;

		case 1: // 001 
			motor_left_max();
			break;

		case 2: // 010 
			motor_forward();
			break;

		case 3: // 011 
			motor_left_max();
			break;

		case 4: // 100 
			motor_right_max();
			break;

		case 5: // 101 
			motor_forward();
			break;

		case 6: // 110 
			motor_right_max();
			break;

		case 7: // 111 
			switch (search_step)
            {
            case 0 :
                motor_forward();
                delay_ms(50);
                search_step++;
                break;
            case 1 :
                motor_right_max();
                delay_ms(200);
                search_step++;;
                break;
            case 2 :
                motor_left_max();
                delay_ms(400);
                search_step++;
                break;
            case 3 :
                motor_stop();
                if(LEFT_SENSOR && CENTER_SENSOR && RIGHT_SENSOR)
                {
                    motor_stop();
                    delay_ms(1000);  
                    search_step=0;
                }
                else
                {
                    search_step=0;
                }
                break;
            default:
                break;
            }
			break;
		
		default:
			// 异常情况处理
			motor_stop();
			break;

		}
}
