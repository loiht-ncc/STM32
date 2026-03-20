#include "flash.h"
void flash_erase(uint32_t addr)
{
	HAL_FLASH_Unlock();
	FLASH_EraseInitTypeDef EraseInitStruct;
	EraseInitStruct.Banks = 1;
	EraseInitStruct.NbPages = 1;
	EraseInitStruct.PageAddress = addr;
	EraseInitStruct.TypeErase = FLASH_TYPEERASE_PAGES;
	uint32_t pageerr;
	HAL_FLASHEx_Erase(&EraseInitStruct,&pageerr);
	HAL_FLASH_Lock();
}
void flash_write_int(uint32_t addr, int value)
{
	HAL_FLASH_Unlock();
	HAL_FLASH_Program(FLASH_TYPEPROGRAM_HALFWORD, addr, value);
	HAL_FLASH_Lock();
}
void flash_write_float(uint32_t addr, float value)
{
	HAL_FLASH_Unlock();
	uint8_t data[4];
	*(float *)data  = value;
	HAL_FLASH_Program(FLASH_TYPEPROGRAM_WORD, addr, *(uint32_t *)data);
	HAL_FLASH_Lock();
}
void flash_write_arr(uint32_t addr, uint8_t *arr, uint16_t len)
{
	HAL_FLASH_Unlock();
	uint16_t *pt = (uint16_t *)arr;
	for (uint16_t i = 0; i < (len+1)/2;i++)
	{
		HAL_FLASH_Program(FLASH_TYPEPROGRAM_HALFWORD, addr + 2*i, *pt);
		pt++;
	}
	HAL_FLASH_Lock();
}
void flash_write_struct(uint32_t addr, wifi_info_t data)
{
	flash_write_arr(addr, (uint8_t *) &data, sizeof(data));
}

int flash_read_int(uint32_t addr)
{
	return *(__IO uint16_t *) (addr);
}
float flash_read_float(uint32_t addr)
{
	uint32_t data = *(__IO uint32_t *) (addr);
	return *(float *) &data;
}
void flash_read_arr(uint32_t addr, uint8_t *arr, uint16_t len)
{
	uint16_t *pt = (uint16_t *) arr;
	for (uint16_t i = 0; i < (len+1)/2;i++)
	{
		*pt = *(__IO uint16_t *) (addr + 2*i);
		pt++;
	}
}
void flash_read_struct(uint32_t addr, wifi_info_t *data)
{
	flash_read_arr(addr, (uint8_t *)data, sizeof(wifi_info_t));
	
}