#ifndef BUTTON_H
#define BUTTON_H

#include "main.h"
typedef struct {
	uint8_t status;
	uint8_t current_btn;
	uint8_t last_btn;
	uint8_t filter_btn;
	uint8_t is_debounded;
	uint8_t is_timeout;
	uint32_t time_debounce;
	uint32_t start_press;
	GPIO_TypeDef *GPIOx;
	uint16_t GPIO_Pin;
}Button_Typedef;


void press_short(Button_Typedef *Buttonx);
void press_long(Button_Typedef *Buttonx);
void btn_press_callback(Button_Typedef *Buttonx);
void btn_release_callback(Button_Typedef *Buttonx);
void btn_timeout_callback(Button_Typedef *Buttonx);

void btn_handler(Button_Typedef *);
void btn_init(Button_Typedef *, GPIO_TypeDef *, uint16_t );
#endif
