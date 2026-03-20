#ifndef SET_TEMP_H
#define SET_TEMP_H
#include "stm32f1xx_hal.h"
void setTempMax(char (*argv)[20], uint8_t arg_num);
void setTempMin(char (*argv)[20], uint8_t arg_num);

#endif 