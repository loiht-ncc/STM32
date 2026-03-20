#ifndef FLASH_H
#define FLASH_H
#include "string.h"
#include "stdint.h"
#include "stm32f1xx_hal.h"
#pragma pack(1)
typedef struct 
{
	uint8_t no;
	uint8_t ssid[30];
	uint8_t pass[30];
}wifi_info_t;
#pragma pack()

void flash_erase(uint32_t addr);
void flash_write_int(uint32_t addr, int value);
void flash_write_float(uint32_t addr, float value);
void flash_write_arr(uint32_t addr, uint8_t *arr, uint16_t len);
void flash_write_struct(uint32_t addr, wifi_info_t data);

int flash_read_int(uint32_t addr);
float flash_read_float(uint32_t addr);
void flash_read_arr(uint32_t addr, uint8_t *arr, uint16_t len);
void flash_read_struct(uint32_t addr, wifi_info_t *data);

#endif