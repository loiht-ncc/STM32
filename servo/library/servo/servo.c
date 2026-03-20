#include "servo.h"
void Servo_Write(Servo_HandleTypeDef *sv, uint8_t angle)
{
	// f = 50 hz 
	// angle 0-180
	// CCR = 544-2400 (1-2ms duty cycle / 20 ms ARR)
	// v' = (v - min(a)) / (max (a)- min(a)) * (new max(a) - new min(a)) + new min(a)
	uint16_t ccr = angle * (2400-544)/ 180 + 544;
	switch(sv->Channel)
	{
		case TIM_CHANNEL_1:
			sv->htim->Instance->CCR1 = ccr;
			break;
		case TIM_CHANNEL_2:
			sv->htim->Instance->CCR2 = ccr;
			break;		
		case TIM_CHANNEL_3:
			sv->htim->Instance->CCR3 = ccr;
			break;		
		case TIM_CHANNEL_4:
			sv->htim->Instance->CCR4 = ccr;
			break;	
	}
}
void Servo_Init(Servo_HandleTypeDef *sv, TIM_HandleTypeDef *htim, uint32_t Channel)
{
	sv->htim = htim;
	sv->Channel = Channel;
	HAL_TIM_PWM_Start(htim,Channel);
}
