#include "DS3231.h"
#define RTC_ADDR 0x68<<1
//extern I2C_HandleTypeDef hi2c1;;
static I2C_HandleTypeDef *i2c_ds;
uint8_t D2BCD(uint8_t num)
{
	return (num/10)<<4|(num%10);
}
uint8_t BCD2D(uint8_t num)
{
	return (num>>4)*10 +(num&0x0F);
}

void Write_RTC(DateTime *dt) // giam dung luong = dung con tro 
{
	uint8_t buffer[8];
	buffer[0] = 0x00;
	buffer[1] = D2BCD(dt->sec);
	buffer[2] = D2BCD(dt->min);
	buffer[3] = D2BCD(dt->hour);
	buffer[4] = D2BCD(dt->day);
	buffer[5] = D2BCD(dt->date);
	buffer[6] = D2BCD(dt->month);
	buffer[7] = D2BCD(dt->year);
	HAL_I2C_Master_Transmit(i2c_ds,RTC_ADDR,buffer,8,100);
}
void Read_RTC(DateTime *dt)
{
	uint8_t buffer[7];
	uint8_t add_reg = 0x00;
	HAL_I2C_Master_Transmit(i2c_ds, RTC_ADDR, &add_reg, 1, 100);
	HAL_I2C_Master_Receive(i2c_ds, RTC_ADDR, buffer, 7, 100);
	dt->sec = BCD2D(buffer[0]);
	dt->min = BCD2D(buffer[1]);
	dt->hour = BCD2D(buffer[2]);
	dt->day = BCD2D(buffer[3]);
	dt->date = BCD2D(buffer[4]);
	dt->month = BCD2D(buffer[5]);
	dt->year = BCD2D(buffer[6]);
}

uint8_t Read_Temp(DateTime *dt) // ds3231
{
	uint16_t temp;
	uint8_t add_reg = 0x11;
	HAL_I2C_Master_Transmit(i2c_ds, RTC_ADDR, &add_reg, 1, 100);
	HAL_I2C_Master_Receive(i2c_ds, RTC_ADDR,(uint8_t*) &temp, 2, 100);
	//tmp = ((uint16_t)temp[0]<<2)|(temp[1]>>6);
	return temp & 0x00FF;
}

void DS_Init(I2C_HandleTypeDef *i2c)
{
	i2c_ds = i2c;
}