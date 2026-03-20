#ifndef SERVO_H
#define SERVO_H
#include "main.h"
typedef struct 
{
	TIM_HandleTypeDef *htim;
	uint32_t Channel;
	uint8_t angle;
}Servo_HandleTypeDef;
void Servo_Init(Servo_HandleTypeDef *sv, TIM_HandleTypeDef *htim, uint32_t Channel);
void Servo_Write(Servo_HandleTypeDef *sv, uint8_t angle);
#endif 
