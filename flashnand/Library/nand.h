#ifndef FLASH_NAND_H
#define FLASH_NAND_H
#include "stdint.h"
#define NAND_CLE(x)   HAL_GPIO_WritePin(GPIOD, GPIO_PIN_12, (x) ? GPIO_PIN_SET : GPIO_PIN_RESET)
#define NAND_ALE(x)   HAL_GPIO_WritePin(GPIOD, GPIO_PIN_13, (x) ? GPIO_PIN_SET : GPIO_PIN_RESET)
#define NAND_NCE(x)   HAL_GPIO_WritePin(GPIOD, GPIO_PIN_7, (x) ? GPIO_PIN_SET : GPIO_PIN_RESET)
#define NAND_NWE(x)   HAL_GPIO_WritePin(GPIOD, GPIO_PIN_5, (x) ? GPIO_PIN_SET : GPIO_PIN_RESET)
#define NAND_NRE(x)   HAL_GPIO_WritePin(GPIOD, GPIO_PIN_4, (x) ? GPIO_PIN_SET : GPIO_PIN_RESET)
#define NAND_RB()     HAL_GPIO_ReadPin(GPIOD, GPIO_PIN_6)

/*==========================
    Command
==========================*/

#define NAND_CMD_READ1          0x00
#define NAND_CMD_READ2          0x30

#define NAND_CMD_READID         0x90

#define NAND_CMD_RESET          0xFF

#define NAND_CMD_STATUS         0x70

#define NAND_CMD_PROGRAM1       0x80
#define NAND_CMD_PROGRAM2       0x10

#define NAND_CMD_ERASE1         0x60
#define NAND_CMD_ERASE2         0xD0

/*==========================
      Status
==========================*/

#define NAND_STATUS_READY       (1 << 6)
#define NAND_STATUS_FAIL        (1 << 0)

/*==========================
      ID Structure
==========================*/

typedef struct
{
    uint8_t MakerID;
    uint8_t DeviceID;
    uint8_t ID3;
    uint8_t ID4;
    uint8_t ID5;

}NAND_IDTypeDef;

/*==========================
      Public API
==========================*/

void NAND_Init(void);

void NAND_Reset(void);

uint32_t NAND_ReadID(void);

uint8_t NAND_ReadStatus(void);


uint8_t NAND_WritePage(uint16_t block,
                       uint8_t page,
                       uint16_t column,
                       const uint8_t *pBuffer,
                       uint16_t length);

uint8_t NAND_ReadPage(uint16_t block,
                      uint8_t page,
                      uint16_t column,
                      uint8_t *pBuffer,
                      uint16_t length);

uint8_t NAND_EraseBlock(uint16_t block_num);
void NAND_WriteCmd(uint8_t cmd);
void NAND_WriteAddr(uint8_t addr);
uint8_t NAND_ReadData(void);

//1024 BLOCK * 64 PAGE ( 2048 BYTE DATA + 64 BYTE SPARE)



#endif 