#include "flash.h"
#include "stm32f1xx.h"
void Flash_Erase(uint32_t add)
{
	HAL_FLASH_Unlock();
	FLASH_EraseInitTypeDef flashInit;
	flashInit.Banks = 1;
	flashInit.NbPages = 1;
	flashInit.PageAddress = add;
	flashInit.TypeErase = FLASH_TYPEERASE_PAGES;
	uint32_t err;
	HAL_FLASHEx_Erase(&flashInit, &err);
	HAL_FLASH_Lock();
}
void Flash_Write_Int(uint32_t add ,int value)
{
	HAL_FLASH_Unlock();
	HAL_FLASH_Program(FLASH_TYPEPROGRAM_HALFWORD, add, value);
	HAL_FLASH_Lock();
}
void Flash_Write_Float(uint32_t add, float value)
{
	uint8_t data[4];
	*(float*)data = value;
	HAL_FLASH_Unlock();
	HAL_FLASH_Program(FLASH_TYPEPROGRAM_WORD, add, *(uint32_t*)data);
	HAL_FLASH_Lock();
}
void Flash_Write_Array(uint32_t add, uint8_t *arr, uint16_t len)
{
	HAL_FLASH_Unlock();
	uint16_t *pt = (uint16_t *) arr;
	for (uint16_t i = 0; i < (len + 1)/2 ; i++)
	{
		HAL_FLASH_Program(FLASH_TYPEPROGRAM_HALFWORD, add + 2 * i, *pt);
		pt++;
	}
	HAL_FLASH_Lock();
}
void Flash_Write_Struct(uint32_t add, wifi_info_t in)
{
	Flash_Write_Array(add, (uint8_t *)&in, sizeof(wifi_info_t));
}

int Flash_Read_Int(uint32_t add)
{
	return *(__IO uint16_t *)(add);
}
float Flash_Read_Float(uint32_t add)
{
	uint32_t data = *(__IO uint32_t *)(add);
	return *(float *) (&data);
}
void Flash_Read_Array(uint32_t add, uint8_t *out, uint16_t len)
{
	uint16_t * pt = (uint16_t *) out;
	for (uint16_t i = 0 ; i < (len + 1 )/2; i++)
	{
		*pt = *(__IO uint16_t *)(add + 2* i);
		pt++;
	}
}
void Flash_Read_Struct(uint32_t add, wifi_info_t *out)
{
	Flash_Read_Array(add, (uint8_t *) out, sizeof(wifi_info_t)); 
}