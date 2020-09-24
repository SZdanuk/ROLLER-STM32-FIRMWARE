#ifndef LED_H_
#define LED_H_

#include "gpio.h"
#include "main.h"


//Do sterowania ledami u¿ywac funkcji led_infra_state()
#define BLINK 2

#define LED_ON_OFF_ON		HAL_GPIO_WritePin(LED1_GPIO_Port, LED1_Pin, 0);
#define LED_ON_OFF_OFF		HAL_GPIO_WritePin(LED1_GPIO_Port, LED1_Pin, 1);
#define LED_ON_OFF_BLINK	HAL_GPIO_TogglePin(LED1_GPIO_Port, LED1_Pin);

#define LED_COLLAGEN_ON		HAL_GPIO_WritePin(LED2_GPIO_Port, LED2_Pin, 0);
#define LED_COLLAGEN_OFF	HAL_GPIO_WritePin(LED2_GPIO_Port, LED2_Pin, 1);
#define LED_COLLAGEN_BLINK	HAL_GPIO_TogglePin(LED2_GPIO_Port, LED2_Pin);

#define LED_INFRA_ON		HAL_GPIO_WritePin(LED3_GPIO_Port, LED3_Pin, 0);
#define LED_INFRA_OFF		HAL_GPIO_WritePin(LED3_GPIO_Port, LED3_Pin, 1);
#define LED_INFRA_BLINK		HAL_GPIO_TogglePin(LED3_GPIO_Port, LED3_Pin);



uint8_t led_infra_state(uint8_t);
uint8_t led_collagen_state(uint8_t);
uint8_t led_on_off_state(uint8_t);













#endif
