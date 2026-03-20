#ifndef UART_H
#define UART_H
#include "stdint.h"
#include "stm32f1xx_hal.h"
typedef void (*UartCallback_t)(uint8_t *data, uint8_t len);
void recvData(uint8_t c);
void uart_handle();
void uart_init(UART_HandleTypeDef *huart);
void uart_setCallback(UartCallback_t cb);
void uart_send(uint8_t *data, uint16_t len);
#endif