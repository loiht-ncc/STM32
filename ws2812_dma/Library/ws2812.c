#include "ws2812.h"
#include "string.h"

uint8_t buffer[BUFFER_SIZE];
// 0 - 7 G
// 8 - 15 R
// 16 - 23 B

const ledRGB ledOff = COLOR_OFF;
const ledRGB ledRed = COLOR_RED;
const ledRGB ledGreen = COLOR_GREEN;
const ledRGB ledBlue = COLOR_BLUE;

static TIM_HandleTypeDef *ws;
void W2812_SetPixelColor(uint8_t R, uint8_t G, uint8_t B)
{
	for (uint8_t i = 0; i < 8 ; i++ )
	{
		buffer[i] = G & 0x80 ? HIGH_T : LOW_T;
		G <<= 1;	
		buffer[i+8] = R & 0x80 ? HIGH_T : LOW_T;
		R <<= 1;
		buffer[i+16] = B & 0x80 ? HIGH_T : LOW_T;
		B <<= 1;
	}
}
void pCallback (DMA_HandleTypeDef * _hdma)
{
	__HAL_TIM_DISABLE_DMA(ws, TIM_DMA_CC1);
	HAL_TIM_PWM_Stop(ws, TIM_CHANNEL_1);
	HAL_DMA_Abort_IT(_hdma);
}
void W2812_LatchData()
{
	HAL_DMA_RegisterCallback(ws->hdma[TIM_DMA_ID_CC1], HAL_DMA_XFER_CPLT_CB_ID,	pCallback);
	HAL_DMA_Start_IT(ws->hdma[TIM_DMA_ID_CC1], (uint32_t)buffer, (uint32_t)&ws->Instance->CCR1, BUFFER_SIZE);
	__HAL_TIM_ENABLE_DMA(ws, TIM_DMA_CC1);
	HAL_TIM_PWM_Start(ws, TIM_CHANNEL_1);
//	htim1.Instance->DIER |= (1<<9);
}
void W2812_Write(uint16_t indx, uint8_t R, uint8_t G, uint8_t B)
{
	if(indx >= WS2812_LED_COUNT)return;
	for (uint8_t i = 0; i < 8; i++)
	{
		buffer[24*indx+ i] = ((G << i) & 0x80)  ? HIGH_T : LOW_T;
		buffer[24*indx+ 8 +i] = ((R << i) & 0x80) ? HIGH_T : LOW_T;
		buffer[24*indx+ 16 +i] = ((B << i) & 0x80)? HIGH_T : LOW_T;
	}
}
void W2812_SetAll(uint8_t R, uint8_t G, uint8_t B)
{
	for (uint8_t i = 0; i < WS2812_LED_COUNT; i++)
	{
		W2812_Write(i,R,G,B);
	}
	W2812_LatchData();
}
void W2812_WriteRGB(uint8_t indx, ledRGB c)
{
	W2812_Write(indx,c.r, c.g, c.b);
}
void W2812_SetAllRGB(ledRGB c)
{
	W2812_SetAll(c.r, c.g, c.b);
}
void W2812_Init(TIM_HandleTypeDef *htim)
{
	memset(buffer, LOW_T, WS2812_LED_COUNT * 24);
	memset(&buffer[WS2812_LED_COUNT*24], 0, RESET_CODE);
	ws = htim;
	HAL_Delay(1);
}