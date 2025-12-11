#ifndef TRACK_H
#define TRACK_H

#include "stm32f4xx.h"

void track_init(void);
uint8_t track_left_read(void);
uint8_t track_middle_read(void);
uint8_t track_right_read(void);
uint8_t track_stop_read(void);

#endif