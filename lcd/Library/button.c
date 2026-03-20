#include "button.h"



__weak void press_short(Button_Typedef *Buttonx){

}
__weak void press_long(Button_Typedef *Buttonx){
	
}
__weak void btn_press_callback(Button_Typedef *Buttonx){

}

__weak void btn_release_callback(Button_Typedef *Buttonx){

}
__weak void btn_timeout_callback(Button_Typedef *Buttonx){

}



void btn_handler(Button_Typedef *Buttonx){
	uint8_t state = HAL_GPIO_ReadPin(Buttonx->GPIOx,Buttonx->GPIO_Pin);
	if(state != Buttonx->filter_btn){
		Buttonx->filter_btn  = state;
		Buttonx->is_debounded = 1;
		Buttonx->time_debounce = HAL_GetTick();
	}
	if(Buttonx->is_debounded && (HAL_GetTick()-Buttonx->time_debounce>15)){
		Buttonx->current_btn = Buttonx->filter_btn;
		Buttonx->is_debounded = 0;
	}
	if(Buttonx->current_btn != Buttonx->last_btn){
		if(Buttonx->current_btn == 0){ // nhan xuong
			Buttonx->is_timeout = 1;
			Buttonx->start_press = HAL_GetTick();
			btn_press_callback(Buttonx);
		}else { // nha ra
			if( HAL_GetTick()-Buttonx->start_press <= 1000){
				press_short(Buttonx);
			}else if (HAL_GetTick()-Buttonx->start_press <= 3000){
				press_long(Buttonx);
			}
			btn_release_callback(Buttonx);
			Buttonx->is_timeout = 0;
		}
		Buttonx->last_btn = Buttonx->current_btn;
	}
	if(Buttonx->is_timeout && (HAL_GetTick()- Buttonx->time_debounce>=3000)){
		btn_timeout_callback(Buttonx);
		Buttonx->is_timeout = 0;
	}
}
void btn_init(Button_Typedef *Buttonx, GPIO_TypeDef *GPIOx, uint16_t GPIO_Pin){
	Buttonx->GPIOx = GPIOx;
	Buttonx->GPIO_Pin = GPIO_Pin;
	Buttonx->current_btn = 1;
	Buttonx->last_btn = 1;
	Buttonx->filter_btn = 1;
}
