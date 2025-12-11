#ifndef LED_H
#define LED_H

#include "stm32f4xx.h"

void led_init(void);
void led_f_on(uint16_t pin);
void led_e_on(uint16_t pin);
void led_f_off(uint16_t pin);
void led_e_off(uint16_t pin);

#endif // LED_H