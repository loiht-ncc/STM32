#include "nand.h"
#include "nand_gpio.h"


void NAND_DataBus_Write(uint8_t data)
{
	  HAL_GPIO_WritePin(GPIOD, GPIO_PIN_14, (data & (1<<0)) ? GPIO_PIN_SET : GPIO_PIN_RESET);
    HAL_GPIO_WritePin(GPIOD, GPIO_PIN_15, (data & (1<<1)) ? GPIO_PIN_SET : GPIO_PIN_RESET);
    HAL_GPIO_WritePin(GPIOD, GPIO_PIN_0 , (data & (1<<2)) ? GPIO_PIN_SET : GPIO_PIN_RESET);
    HAL_GPIO_WritePin(GPIOD, GPIO_PIN_1 , (data & (1<<3)) ? GPIO_PIN_SET : GPIO_PIN_RESET);

    HAL_GPIO_WritePin(GPIOE, GPIO_PIN_7 , (data & (1<<4)) ? GPIO_PIN_SET : GPIO_PIN_RESET);
    HAL_GPIO_WritePin(GPIOE, GPIO_PIN_8 , (data & (1<<5)) ? GPIO_PIN_SET : GPIO_PIN_RESET);
    HAL_GPIO_WritePin(GPIOE, GPIO_PIN_9 , (data & (1<<6)) ? GPIO_PIN_SET : GPIO_PIN_RESET);
    HAL_GPIO_WritePin(GPIOE, GPIO_PIN_10, (data & (1<<7)) ? GPIO_PIN_SET : GPIO_PIN_RESET);
}
uint8_t NAND_DataBus_Read(void)
{
	  uint8_t data = 0;

    data |= HAL_GPIO_ReadPin(GPIOD,GPIO_PIN_14)	<<0;
    data |= HAL_GPIO_ReadPin(GPIOD,GPIO_PIN_15)	<<1;
    data |= HAL_GPIO_ReadPin(GPIOD,GPIO_PIN_0)	<<2;
    data |= HAL_GPIO_ReadPin(GPIOD,GPIO_PIN_1)	<<3;
    data |= HAL_GPIO_ReadPin(GPIOE,GPIO_PIN_7)	<<4;
    data |= HAL_GPIO_ReadPin(GPIOE,GPIO_PIN_8)	<<5;
    data |= HAL_GPIO_ReadPin(GPIOE,GPIO_PIN_9)	<<6;
    data |= HAL_GPIO_ReadPin(GPIOE,GPIO_PIN_10) <<7;

    return data;
}
static void NAND_Delay(void) {
    __NOP(); __NOP(); __NOP(); __NOP();
}

static void NAND_Data_Mode_Output(void) {
    GPIO_InitTypeDef GPIO_InitStruct = {0};

    GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
    GPIO_InitStruct.Pull = GPIO_NOPULL;
    GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_VERY_HIGH;

    GPIO_InitStruct.Pin = GPIO_PIN_14 | GPIO_PIN_15 |
                          GPIO_PIN_0  | GPIO_PIN_1;
    HAL_GPIO_Init(GPIOD, &GPIO_InitStruct);

    GPIO_InitStruct.Pin = GPIO_PIN_7  | GPIO_PIN_8 |
                          GPIO_PIN_9  | GPIO_PIN_10;
    HAL_GPIO_Init(GPIOE, &GPIO_InitStruct);
}

static void NAND_Data_Mode_Input(void) {
    GPIO_InitTypeDef GPIO_InitStruct = {0};

    GPIO_InitStruct.Mode = GPIO_MODE_INPUT;
    GPIO_InitStruct.Pull = GPIO_NOPULL;

    /* PD14 PD15 PD0 PD1 */
    GPIO_InitStruct.Pin = GPIO_PIN_14 | GPIO_PIN_15 |
                          GPIO_PIN_0  | GPIO_PIN_1;
    HAL_GPIO_Init(GPIOD, &GPIO_InitStruct);

    /* PE7 PE8 PE9 PE10 */
    GPIO_InitStruct.Pin = GPIO_PIN_7  | GPIO_PIN_8 |
                          GPIO_PIN_9  | GPIO_PIN_10;
    HAL_GPIO_Init(GPIOE, &GPIO_InitStruct);
}

void NAND_Init(void) {
    NAND_NCE(1); 
    NAND_NWE(1);
    NAND_NRE(1); 
    NAND_CLE(0);
    NAND_ALE(0);
    NAND_Data_Mode_Output();
}

void NAND_WriteCmd(uint8_t cmd) {
    NAND_CLE(1);
    NAND_ALE(0);
    NAND_NCE(0); 
    
    NAND_NWE(0); 
//    NAND_DATA_PORT->ODR = (NAND_DATA_PORT->ODR & 0xFF00) | cmd; 
		NAND_DataBus_Write(cmd);
    NAND_Delay();
    NAND_NWE(1); 
    
    NAND_CLE(0);
    NAND_NCE(1); 
}

void NAND_WriteAddr(uint8_t addr) {
    NAND_CLE(0);
    NAND_ALE(1); 
    NAND_NCE(0);
    
    NAND_NWE(0);
//    NAND_DATA_PORT->ODR = (NAND_DATA_PORT->ODR & 0xFF00) | addr;
	NAND_DataBus_Write(addr);
    NAND_Delay();
    NAND_NWE(1);
    
    NAND_ALE(0);
    NAND_NCE(1);
}

uint8_t NAND_ReadData(void) {
    uint8_t data = 0;
    NAND_CLE(0);
    NAND_ALE(0);
    NAND_NCE(0);
    
    NAND_Data_Mode_Input(); 
    
    NAND_NRE(0); 
    NAND_Delay();
		data = NAND_DataBus_Read();
		NAND_NRE(1); 
    
    NAND_NCE(1);
    NAND_Data_Mode_Output(); 
    return data;
}

uint32_t NAND_ReadID(void) {
    uint8_t id[4];
    NAND_WriteCmd(NAND_CMD_READID); 
    NAND_WriteAddr(0x00);           
    
    id[0] = NAND_ReadData(); // Maker Code (Samsung = 0xEC)
    id[1] = NAND_ReadData(); // Device Code (K9F1G08U0A = 0xF1)
    id[2] = NAND_ReadData(); // 3rd Byte
    id[3] = NAND_ReadData(); // 4th Byte
    
    return ((uint32_t)id[0] << 24) | ((uint32_t)id[1] << 16) | ((uint32_t)id[2] << 8) | id[3];
}

void NAND_SendAddress4(uint16_t column, uint16_t row)
{
    // Cycle 1 : Column A0~A7
    NAND_WriteAddr(column & 0xFF);

    // Cycle 2 : Column A8~A11
    NAND_WriteAddr((column >> 8) & 0x0F);

    // Cycle 3 : Row A12~A19
    NAND_WriteAddr(row & 0xFF);

    // Cycle 4 : Row A20~A27
    NAND_WriteAddr((row >> 8) & 0xFF);
}

void NAND_WaitBusy(void) {
    while (NAND_RB() == 0) {
    }
}


uint8_t NAND_ReadPage(uint16_t block,
                      uint8_t page,
                      uint16_t column,
                      uint8_t *pBuffer,
                      uint16_t length) {

		
		uint16_t row = block * 64 + page;
 									
    NAND_WriteCmd(0x00); 
    NAND_SendAddress4(column, row); 
    NAND_WriteCmd(0x30); 
    
    NAND_WaitBusy(); 

    NAND_CLE(0);
    NAND_ALE(0);
    NAND_NCE(0); 
    NAND_NWE(1); 
    
    NAND_Data_Mode_Input(); 
    NAND_Delay();

    for (uint16_t i = 0; i < length; i++) {
        NAND_NRE(0); 
        NAND_Delay(); 
        
        pBuffer[i] = NAND_DataBus_Read(); 
        
        NAND_NRE(1); 
        NAND_Delay();
    }


    NAND_NCE(1);
    NAND_Data_Mode_Output(); 
	
    return 0; 
}



uint8_t NAND_WritePage(uint16_t block,
                       uint8_t page,
                       uint16_t column,
                       const uint8_t *pBuffer,
                       uint16_t length) {
												 
												 
		uint16_t row = block * 64 + page;
    NAND_WriteCmd(0x80); 
    NAND_SendAddress4(column, row); 


    NAND_CLE(0);
    NAND_ALE(0);
    NAND_NCE(0); 
    NAND_NRE(1); 
    NAND_NWE(1); 
    
    NAND_Data_Mode_Output(); 

    for (uint16_t i = 0; i < length; i++) {
        NAND_DataBus_Write(pBuffer[i]); 
        NAND_Delay();
        
 
        NAND_NWE(0); 
        NAND_Delay();
        NAND_NWE(1); 
        NAND_Delay();
    }
    
    NAND_NCE(1); 

    NAND_WriteCmd(0x10); 
    
    NAND_WaitBusy(); 
		uint8_t status = NAND_ReadStatus();
		if(status & 0x01)
		{
				return 1;       // Program Fail
		}
    return 0;
}
uint8_t NAND_EraseBlock(uint16_t block_num) {
    uint16_t start_row_page = block_num * 64; 

    NAND_WriteCmd(0x60); 

    NAND_WriteAddr(start_row_page & 0xFF);         
    
    NAND_WriteAddr((start_row_page >> 8) & 0xFF);  

    NAND_WriteCmd(0xD0); 
    NAND_WaitBusy(); 
	
		uint8_t status = NAND_ReadStatus();
		if(status & 0x01)
		{
				return 1;       // Program Fail
		}
    return 0;	
}
uint8_t NAND_ReadStatus(void) {
    uint8_t status = 0;

    NAND_WriteCmd(0x70); 

    NAND_CLE(0);
    NAND_ALE(0);
    NAND_NCE(0);
    NAND_NWE(1); 
    
    NAND_Data_Mode_Input(); 

    NAND_NRE(0); 
    NAND_Delay();
    
    status = NAND_DataBus_Read(); 
    
    NAND_NRE(1); 
    NAND_Delay();


    NAND_NCE(1);
    NAND_Data_Mode_Output();
		NAND_WriteCmd(0x00);
    return status;
}