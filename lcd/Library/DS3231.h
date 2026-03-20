#ifndef DS3231_H
#define DS3231_H


#include "main.h"
typedef struct 
{
	uint8_t hour;
	uint8_t min;
	uint8_t sec;
	uint8_t day; 
	uint8_t date;
	uint8_t month;
	uint8_t year;
}DateTime;
void Write_RTC(DateTime *dt);
void Read_RTC(DateTime *dt);
uint8_t Read_Temp(DateTime *dt);
void DS_Init(I2C_HandleTypeDef *i2c);
#endif 
