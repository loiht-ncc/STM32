#include "app_led.h"
#include "led_driver.h"
typedef enum
{
	LED_IDLE_STATE,
	LED_BLINK_STATE,	
	LED_LIGHTUP_STATE
}LED_STATE_NAME;
typedef struct
{
	LED_STATE_NAME led_state_name;
	uint32_t time;
	uint32_t tick;
	union
	{
		struct 
		{
			uint8_t sta_blink;
		}blink;
		struct 
		{
			int8_t indx;
			uint8_t direct;
		}light_up;
	}effect;
	
}AppLedState;

static AppLedState app_led_state;
void app_led_init()
{
	app_led_state.led_state_name = LED_IDLE_STATE;
	
}
void app_led_exec()
{
	switch(app_led_state.led_state_name)
	{
		case LED_BLINK_STATE:
			app_led_state.effect.blink.sta_blink = !app_led_state.effect.blink.sta_blink;
			set_all_led(app_led_state.effect.blink.sta_blink );
			break;
		case  LED_LIGHTUP_STATE:
//				set_led(app_led_state.effect.light_up.indx,app_led_state.effect.light_up.direct);
//				if (app_led_state.effect.light_up.direct == 1)
//				{
//					app_led_state.effect.light_up.indx++;
//					if(app_led_state.effect.light_up.indx > 7)
//					{
//						app_led_state.effect.light_up.direct = 0;
//					}
//				}else
//				{
//					app_led_state.effect.light_up.indx--;
//					if(app_led_state.effect.light_up.indx  < 0)
//					{
//						app_led_state.effect.light_up.direct = 1;
//					}
//				}
							
		default:
			
			break;
	}
}
void app_led_handle()
{
	if(app_led_state.led_state_name != LED_IDLE_STATE)
	{
		if(HAL_GetTick() - app_led_state.tick >= app_led_state.time)
		{
			app_led_exec();
			app_led_state.tick = HAL_GetTick();
		}			
	}
}
void app_led_blink_all(uint16_t freq)
{
	app_led_state.led_state_name = LED_BLINK_STATE;
	app_led_state.time = freq;
}
void app_led_light_up(uint16_t freq)
{
	app_led_state.led_state_name = LED_LIGHTUP_STATE;
	app_led_state.time = freq;
	app_led_state.effect.light_up.indx = 0;
	app_led_state.effect.light_up.direct = 1;
}