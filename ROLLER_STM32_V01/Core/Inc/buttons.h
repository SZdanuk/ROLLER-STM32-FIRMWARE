#ifndef BUTTONS_H_
#define BUTTONS_H_

#include "main.h"
#include "gpio.h"

#define BUTTON_CHECK_INFRA		HAL_GPIO_ReadPin(BUTTON_INFRA_GPIO_Port, BUTTON_INFRA_Pin)
#define BUTTON_CHECK_COLLAGEN	HAL_GPIO_ReadPin(BUTTON_COLLAGEN_GPIO_Port, BUTTON_COLLAGEN_Pin)
#define BUTTON_CHECK_ON_OFF		HAL_GPIO_ReadPin(BUTTON_ON_OFF_GPIO_Port, BUTTON_ON_OFF_Pin)
#define BUTTON_CHECK_DOWN		HAL_GPIO_ReadPin(BUTTON_DOWN_GPIO_Port, BUTTON_DOWN_Pin)
#define BUTTON_CHECK_UP			HAL_GPIO_ReadPin(BUTTON_UP_GPIO_Port, BUTTON_UP_Pin)
#define BUTTON_CHECK_PLUS		HAL_GPIO_ReadPin(BUTTON_PLUS_GPIO_Port, BUTTON_PLUS_Pin)
#define BUTTON_CHECK_MINUS		HAL_GPIO_ReadPin(BUTTON_MINUS_GPIO_Port, BUTTON_MINUS_Pin)

#define PRESSED 		0
#define NOT_PRESSED 	1

#define DEBOUNCE_DELAY  63536 //counts from 63536 to 65536

bool on_off_button_state();
bool infra_button_state();
bool collagen_button_state();
bool plus_button_state();
bool minus_button_state();
bool up_button_state();
bool down_button_state();







#endif //
