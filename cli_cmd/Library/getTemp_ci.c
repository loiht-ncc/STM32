#include "stdint.h"
#include "getTemp_ci.h"
#include "uart.h"
#include "response.h"
#include "lm35.h"
#include "stdlib.h"

void getTemp(char (*argv)[20], uint8_t arg_num)
{
	if(arg_num < 2)
	{
		response_print("dont enough args, arg: %d", arg_num);
		return;
	}
	if (arg_num > 2) 
	{
		response_print("too much args, arg: %d", arg_num);
		return;
	}
	uint8_t channel = atoi(argv[1]);
	response_print("temp = %2.f", LM35_Gettemp(channel));

}