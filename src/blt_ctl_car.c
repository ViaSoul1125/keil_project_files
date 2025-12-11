#include "blt_ctl_car.h"
#include "motor.h"
#include "uart.h"
uint8_t status;

void blt_ctl_car(void)
{
    status = uart_recv();
    if (status == 0x00)
    {

        motor_stop();
    }
    if (status == 0x01)
    {

        motor_forward();
    }
    if (status == 0x02)
    {

        motor_backward();
    }
    if (status == 0x03)
    {

        motor_right_max();
    }
    if (status == 0x04)
    {

        motor_left_max();
    }
    if (status == 0x05)
    {

        motor_left_low();
    }
    if (status == 0x06)
    {

        motor_right_low();
    }

    if (status == 0x08)
    {

        status_run(status_get());
    }
}