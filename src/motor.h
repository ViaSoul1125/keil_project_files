#ifndef __MOTOR_H  
#define __MOTOR_H

#include "stm32f4xx.h"

void motor_init(void);
void motor_forward(void);
void motor_backward(void);
void motor_right_low(void);
void motor_right_max(void);
void motor_left_low(void);
void motor_left_max(void);
void motor_stop(void);

#endif /* __MOTOR_H */