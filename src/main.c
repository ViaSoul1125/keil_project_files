#include <stdint.h>
#include "stm32f4xx.h"
#include "motor.h"
#include "uart.h"
#include "status_get.h"
#include "avoid.h"
#include "blt_ctl_car.h"


int main(void)
{
	motor_init();
	uart_init();
	track_init();

	while (1)
	{
		blt_ctl_car();
	}
}