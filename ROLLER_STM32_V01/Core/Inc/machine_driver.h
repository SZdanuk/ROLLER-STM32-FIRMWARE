/*
 * machine_driver.h
 *
 *  Created on: 26.09.2020
 *      Author: sebas
 */


/*

Grza³ka 750W

Moc srednia w wype³nieniu 0-100% i okresie 70ms

10	~130W
20	~200W
30	~280W
40	~360W
50	~430W
60	~500W
70	~570W
80	~645W
90	~713W
100	~740W

Moc srednia w wype³nieniu 0-50% i okresie 70ms

5	~83W
10	~130W
15	~160W
20	~200W
25	~240W
30	~272W
35	~320W
40	~345W
45	~390W
50	~421W


*/

#ifndef INC_MACHINE_DRIVER_H_
#define INC_MACHINE_DRIVER_H_

#include "main.h"
#include <stdbool.h>

#define	OBROTY_L 	0
#define OBROTY_P 	1
#define OBROTY_MAX	10
#define OBROTY_MIN	0
#define INFRA_MAX	10
#define INFRA_MIN	0

#define DRUM_SPEED_DEFAULT_VALUE 4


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


/* 20 years = 175 316.255 hours */
/* 20 years = 10512000 Minutes */
void mtrh_measure(bool);
bool mtrh_read_eeprom(uint32_t *data, uint8_t type);
void mtrh_write_eeprom(uint32_t data_minutes, uint8_t type);
bool parity_bit_0_9(uint8_t);
bool mtrh_time_update(bool, bool, bool, bool);
void mtrh_display();
void mtrh_big_value_display(uint32_t);
uint8_t unlinear_time_factor(uint8_t, uint8_t);

#endif /* INC_MACHINE_DRIVER_H_ */
