#ifndef WS2812_H
#define WS2812_H
#include "main.h"
#include "stm32f1xx.h"
#define WS2812_LED_COUNT 8

#define RESET_CODE 60

#define BUFFER_SIZE (WS2812_LED_COUNT*24+RESET_CODE)

#define LOW_T 29
#define HIGH_T 58

#define COLOR_OFF {0,0,0}
#define COLOR_RED {255,0,0}
#define COLOR_GREEN {0,255,0}
#define COLOR_BLUE {0,0,255}

typedef struct
{
	uint8_t r;
	uint8_t g; 
	uint8_t b;
}ledRGB;
extern const ledRGB ledOff;
extern const ledRGB ledRed;
extern const ledRGB ledGreen;
extern const ledRGB ledBlue;

void W2812_Init();
void W2812_SetPixelColor(uint8_t R, uint8_t G, uint8_t B);
void W2812_LatchData();
void W2812_SetAll(uint8_t R, uint8_t G, uint8_t B);

#endif
