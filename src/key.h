#ifndef __KEY_H
#define __KEY_H

#include "stm32f4xx.h"

void key_init(void);
uint8_t key_a0_read(void);
uint8_t key_e2_read(void);
uint8_t key_e3_read(void);
uint8_t key_e4_read(void);   
uint8_t key_read(GPIO_TypeDef* GPIOx, uint16_t pin);

#endif