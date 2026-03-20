#include "SPI_flash.h"
#include <stdint.h>

extern SPI_HandleTypeDef hspi3;

void nand_reset(void)
{
	uint8_t cmd = CMD_RESET;
  CS_LOW();
  HAL_SPI_Transmit(&hspi3, &cmd, 1, 100);
  CS_HIGH();
	nand_wait_ready();
}
void nand_wait_ready(void)
{
	while (nand_get_feature(REG_STATUS) & STATUS_OIP);
}
void nand_read_id(uint8_t *manu, uint8_t *dev)
{
	uint8_t tx[2] = {CMD_READ_ID, 0x00};
  uint8_t rx[2];

  CS_LOW();
  HAL_SPI_Transmit(&hspi3, tx, 2, 100);
  HAL_SPI_Receive(&hspi3, rx, 2, 100);
  CS_HIGH();

  *manu = rx[0];
  *dev  = rx[1];
}
void nand_set_feature(uint8_t addr, uint8_t val)
{
    uint8_t tx[3] = {CMD_SET_FEATURE, addr, val};
    CS_LOW();
    HAL_SPI_Transmit(&hspi3, tx, 3, 100);
    CS_HIGH();
}
uint8_t nand_get_feature(uint8_t addr)
{
    uint8_t tx[2] = {CMD_GET_FEATURE, addr};
    uint8_t rx;

    CS_LOW();
    HAL_SPI_Transmit(&hspi3, tx, 2, 100);
    HAL_SPI_Receive(&hspi3, &rx, 1, 100);
    CS_HIGH();
    return rx;
}
void nand_write_enable(void)
{
    uint8_t cmd = CMD_WRITE_ENABLE;
    CS_LOW();
    HAL_SPI_Transmit(&hspi3, &cmd, 1, 100);
    CS_HIGH();
}

void nand_write_disable(void)
{
    uint8_t cmd = CMD_WRITE_DISABLE;
    CS_LOW();
    HAL_SPI_Transmit(&hspi3, &cmd, 1, 100);
    CS_HIGH();
}	
int nand_block_erase(uint16_t row)
{
		nand_set_feature(0xA0, 0x00);
    uint8_t cmd[4] = {
        CMD_BLOCK_ERASE,
        0x00,   // 8 dummy bits
        (row >> 8) & 0xFF,
        row & 0xFF
    };
    uint8_t status;

    /* 1. Clear old status (E_FAIL, P_FAIL) */
    nand_get_feature(REG_STATUS);

    /* 2. Write Enable */
    nand_write_enable();

    /* 3. Check WEL */
    status = nand_get_feature(REG_STATUS);
    if (!(status & STATUS_WEL))
        return -2;   // Write Enable failed


    CS_LOW();
    HAL_SPI_Transmit(&hspi3, cmd, 4, HAL_MAX_DELAY);
    CS_HIGH();

    /* 5. Wait erase done */
    do {
        status = nand_get_feature(REG_STATUS);
    } while (status & STATUS_OIP);

    /* 6. Check erase fail */
    if (status & STATUS_E_FAIL)
        return -1;

    return 0;   // OK
}
	
void nand_write_page(uint16_t row_addr, uint16_t col_addr, uint8_t *buffer, uint16_t length)
{
		nand_write_enable();
    uint8_t tx[3];

    // 1. Program Load
    tx[0] = CMD_PROGRAM_LOAD;
    tx[1] = (col_addr >> 8) & 0x0F;   // 4 bit dummy + 4 bit MSB column
    tx[2] = col_addr & 0xFF;          // LSB column

    CS_LOW();
    HAL_SPI_Transmit(&hspi3, tx, 3, 100);
    HAL_SPI_Transmit(&hspi3, buffer, length, 1000);  // n?p d? li?u vào cache
    CS_HIGH();

    // 2. Program Execute
    uint8_t tx2[4];
    tx2[0] = CMD_PROGRAM_EXEC;
    tx2[1] = 0x00;
    tx2[2] = (row_addr >> 8) & 0xFF;
    tx2[3] = row_addr & 0xFF;

    CS_LOW();
    HAL_SPI_Transmit(&hspi3, tx2, 4, 100);
    CS_HIGH();

    // 3. Poll tr?ng thái cho d?n khi NAND s?n sàng
    while (nand_get_feature(REG_STATUS) & STATUS_OIP) {
        // ch?, có th? thêm delay nh?
    }
}
void nand_read_page(uint16_t row_addr, uint16_t col_addr, uint8_t *buffer, uint16_t length)
{
    uint8_t status;

    // 1. G?i l?nh Read Cell Array d? load page vào cache
    uint8_t tx[4];
    tx[0] = CMD_PAGE_READ;
    tx[1] = 0x00;
    tx[2] = (row_addr >> 8) & 0xFF;
    tx[3] = row_addr & 0xFF;

    CS_LOW();
    HAL_SPI_Transmit(&hspi3, tx, 4, 100);
    CS_HIGH();

    // 2. Liên t?c d?c tr?ng thái cho d?n khi NAND s?n sàng
    do {
        status = nand_get_feature(REG_STATUS);
    } while (status & STATUS_OIP);

    // 3. G?i l?nh Read Buffer v?i column address
    uint8_t tx2[4];
    tx2[0] = CMD_READ_CACHE;
    tx2[1] = (col_addr >> 8) & 0x0F;  // 4 bit dummy + 4 bit MSB column
    tx2[2] = col_addr & 0xFF;         // LSB column
    tx2[3] = 0x00;                    // dummy byte

    CS_LOW();
    HAL_SPI_Transmit(&hspi3, tx2, 4, 100);

    // 4. Nh?n d? li?u t? NAND
    HAL_SPI_Receive(&hspi3, buffer, length, 1000);
    CS_HIGH();
}
