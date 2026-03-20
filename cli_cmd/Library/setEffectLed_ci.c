#include "setEffectLed_ci.h"
#include "stdint.h"
#include "uart.h"
#include "response.h"
#include "stdlib.h"
#include "app_led.h"

void setEffectLed(char (*argv)[20], uint8_t arg_num)
{
	uint8_t index_effect = atoi(argv[1]);
	if(index_effect == 1)
	{
		uint16_t freq = atoi(argv[2]);
		app_led_blink_all(freq);
		response_print("ok\n");
	}
}
