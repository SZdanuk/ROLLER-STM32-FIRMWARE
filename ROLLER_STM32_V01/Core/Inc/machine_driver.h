/*
 * machine_driver.h
 *
 *  Created on: 26.09.2020
 *      Author: sebas
 */

#ifndef INC_MACHINE_DRIVER_H_
#define INC_MACHINE_DRIVER_H_

#include "main.h"
#include <stdbool.h>

#define	OBROTY_L 	0
#define OBROTY_P 	1
#define OBROTY_MAX	10
#define OBROTY_MIN	0
#define INFRA_MAX	20
#define INFRA_MIN	0


#define ROLLER_START	HAL_GPIO_WritePin(ON_OFF_OUT_GPIO_Port, ON_OFF_OUT_Pin, GPIO_PIN_SET);
#define ROLLER_STOP		HAL_GPIO_WritePin(ON_OFF_OUT_GPIO_Port, ON_OFF_OUT_Pin, GPIO_PIN_RESET);

#define COLLAGEN_START	HAL_GPIO_WritePin(COLLAGEN_OUT_GPIO_Port, COLLAGEN_OUT_Pin, GPIO_PIN_SET);
#define COLLAGEN_STOP	HAL_GPIO_WritePin(COLLAGEN_OUT_GPIO_Port, COLLAGEN_OUT_Pin, GPIO_PIN_RESET);

#define KIER_ON			HAL_GPIO_WritePin(KIER_OUT_GPIO_Port, KIER_OUT_Pin, GPIO_PIN_SET);
#define KIER_OFF		HAL_GPIO_WritePin(KIER_OUT_GPIO_Port, KIER_OUT_Pin, GPIO_PIN_RESET);


//on_off timer define

#define ON_OFF_TIMER	(3000/5)	//3s / 5ms przerwañ

//Przerwa miedzy masazami

#define PAUSE_BETWEEN_MASSAGES_TIME	5	//5s / 5ms przerwañ

/*
 * Funkcja wysterowuj¹ca roller
 *
 * roller_driver(ON/OFF, INFRA(%), COLLAGEN(%), KIERUNEK(L, P), OBROTY(%))
 *
 */

void roller_driver(uint8_t, uint8_t, uint8_t, uint8_t, uint8_t);
void pause_and_on_off();



#endif /* INC_MACHINE_DRIVER_H_ */
