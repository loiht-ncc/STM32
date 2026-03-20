#include "response.h"
#include <stdio.h>
#include <stdarg.h>
#include <string.h>
#include <stdint.h>
#include "uart.h"
void response_print(const char* str, ...)
{
	char arr[100];
	va_list args;
	va_start(args, str);
	vsprintf(arr, str, args);
	va_end(args);
	uart_send((uint8_t *)arr, strlen(arr));
}
