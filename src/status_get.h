#ifndef STATUS_GET_H
#define STATUS_GET_H

#include <stdint.h>

uint8_t status_get(void);
uint8_t status_get_avg(void);
void status_run(uint8_t status);

#endif // STATUS_GET_H