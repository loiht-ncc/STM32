#ifndef SPI_FLASH_H_
#define SPI_FLASH_H_
#include "main.h"

#define NAND_CS_PORT     GPIOD
#define NAND_CS_PIN      GPIO_PIN_0

#define CS_LOW()   HAL_GPIO_WritePin(NAND_CS_PORT, NAND_CS_PIN, GPIO_PIN_RESET)
#define CS_HIGH()  HAL_GPIO_WritePin(NAND_CS_PORT, NAND_CS_PIN, GPIO_PIN_SET)

/* Commands */
#define CMD_RESET              0xFF
#define CMD_READ_ID            0x9F
#define CMD_GET_FEATURE        0x0F
#define CMD_SET_FEATURE        0x1F
#define CMD_WRITE_ENABLE       0x06
#define CMD_WRITE_DISABLE      0x04
#define CMD_PAGE_READ          0x13
#define CMD_READ_CACHE         0x03   
#define CMD_PROGRAM_LOAD       0x02
#define CMD_PROGRAM_EXEC       0x10
#define CMD_BLOCK_ERASE        0xD8

/* Feature registers */
#define REG_PROTECTION         0xA0
#define REG_CONFIGURATION      0xB0
#define REG_STATUS             0xC0

/* Status bits */
#define STATUS_OIP             0x01
#define STATUS_WEL             0x02
#define STATUS_E_FAIL          0x04
#define STATUS_P_FAIL          0x08
#define STATUS_ECC_MASK        0x30
#define STATUS_ECC_OK          0x00
#define STATUS_ECC_CORRECTED   0x10
#define STATUS_ECC_UNCORRECT   0x20

/* Config bits */
#define CONFIG_ECC_ENABLE      0x10

void nand_reset(void);
void nand_wait_ready(void);
void nand_read_id(uint8_t *manu, uint8_t *dev);
uint8_t nand_get_feature(uint8_t addr);
void nand_set_feature(uint8_t addr, uint8_t val);
void nand_write_enable(void);
void nand_write_disable(void);
int nand_block_erase(uint16_t row);
void nand_write_page(uint16_t row_addr, uint16_t col_addr, uint8_t *buffer, uint16_t length);
void nand_read_page(uint16_t row_addr, uint16_t col_addr, uint8_t *buffer, uint16_t length);



#endif 
