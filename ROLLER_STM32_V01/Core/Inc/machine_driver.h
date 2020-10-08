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

#define	OBROTY_L 	1
#define OBROTY_P 	0
#define OBROTY_MAX	10
#define OBROTY_MIN	0
#define INFRA_MAX	10
#define INFRA_MIN	0
/*
 * Funkcja wysterowuj¹ca roller
 *
 * roller_driver(ON/OFF, INFRA(%), COLLAGEN(%), KIERUNEK(L, P), OBROTY(%))
 *
 */

void roller_driver(bool, uint8_t, uint8_t, uint8_t, uint8_t);




#endif /* INC_MACHINE_DRIVER_H_ */
