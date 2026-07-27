#ifndef NAND_GPIO_H
#define NAND_GPIO_H
#include "main.h"

void NAND_CE_Low(void);
void NAND_CE_High(void);

void NAND_CLE_Low(void);
void NAND_CLE_High(void);

void NAND_ALE_Low(void);
void NAND_ALE_High(void);

void NAND_WE_Low(void);
void NAND_WE_High(void);

void NAND_RE_Low(void);
void NAND_RE_High(void);


/* Ready Busy */
GPIO_PinState NAND_RB_Read(void);

/* Data Bus */
void NAND_DataBus_Output(void);
void NAND_DataBus_Input(void);

void NAND_DataBus_Write(uint8_t data);
uint8_t NAND_DataBus_Read(void);


#endif 