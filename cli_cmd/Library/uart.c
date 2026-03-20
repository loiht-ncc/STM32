#include "uart.h"
#include "string.h"
#include "getTemp_ci.h"
#include "setTemp_ci.h"
#include "cmd_ci.h"
#define MAX_DATA_UART 100
static UartCallback_t uart_callback = NULL; 
static UART_HandleTypeDef *uart_tmp;
static char buffer_uart[MAX_DATA_UART];
static uint8_t len_uart;
static uint8_t flag = 0;

void recvData(uint8_t c)
{
	if (c == '\n')
	{
		flag = 1;
		buffer_uart[len_uart++] = '\0';
	}else
	{
		buffer_uart[len_uart++] = c;
	}
}
void uart_init(UART_HandleTypeDef *huart)
{
	uart_tmp = huart;
}
void uart_handle()
{
	// 
	if(flag)
	{
		//uart_callback(buffer_uart, len_uart);
		cmd_exe(buffer_uart,len_uart);
		len_uart = 0;
		flag = 0;
	}
}
void uart_setCallback(UartCallback_t cb)
{
	 uart_callback = cb;
}
void uart_send(uint8_t *data, uint16_t len)
{
    if(uart_tmp != NULL)
    {
        HAL_UART_Transmit(uart_tmp, data, len, 100);
    }
}