
#ifndef W5500_SPI_H
#define W5500_SPI_H

#include "stm32f1xx_hal.h"
#define W5500_CS_Pin GPIO_PIN_4
#define W5500_CS_GPIO_Port GPIOA
#define W5500_RESET_Pin GPIO_PIN_3
#define W5500_RESET_GPIO_Port GPIOA
void W5500Init(void);


#endif
