#ifndef FLASH_H
#define FLASH_H
#include <stdint.h>
#include <string.h>

#pragma pack(1)
typedef struct 
{
	uint8_t no;
	uint8_t ssid[30];
	uint8_t pass[30];
}wifi_info_t;
#pragma pack()

void Flash_Erase(uint32_t add);
void Flash_Write_Int(uint32_t add, int value);
void Flash_Write_Float(uint32_t add, float value);
void Flash_Write_Array(uint32_t add, uint8_t *arr, uint16_t len);
void Flash_Write_Struct(uint32_t add, wifi_info_t in);


int Flash_Read_Int(uint32_t add);
float Flash_Read_Float(uint32_t add);
void Flash_Read_Array(uint32_t add, uint8_t *out, uint16_t len);
void Flash_Read_Struct(uint32_t add, wifi_info_t *out);
#endif 