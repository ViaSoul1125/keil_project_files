#ifndef UART_H
#define UART_H

#include <stdint.h>

void uart_init(void);
void uart_send_byte(uint8_t byte);
void uart_send_array(uint8_t* array, uint16_t length);
void uart_send_string(const char* str);
void uart_send_num(uint32_t num);
uint8_t uart_receive_byte(void);
uint8_t user_ctling(void);
uint16_t uart_receive_array(uint8_t* buffer, uint16_t length); 

#endif // UART_H