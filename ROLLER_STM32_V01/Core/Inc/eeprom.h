/*
 * eeprom.h
 *
 *  Created on: 09.10.2022
 *      Author: Sebastian Zdanuk
 */
#ifndef INC_EEPROM_H_
#define INC_EEPROM_H_


/*
The Microchip Technology Inc. 24AA16/24LC16B
(24XX16*) is a 16 Kbit Electrically Erasable PROM.
The device is organized as eight blocks of 256 x 8-bit
memory with a 2-wire serial interface.

 entire memory 00-07FFH
*/


#include "user_rtc.h"	//Funkcje obs³ugi eeprom s¹ w pliku z obs³ug¹ rtc (pierwotnie by³ tylko rtc).

#define EEPROM_I2C_ADDRESS 0xA0	//b1010 000X	- X dla r/w

/* === MEMORY MAP === */

#define PR1_MEMORY_OFFSET	0
#define PR2_MEMORY_OFFSET	32
#define PR3_MEMORY_OFFSET	64
#define PR1_DIR_MEMORY_OFFSET	96
#define PR2_DIR_MEMORY_OFFSET	128
#define PR3_DIR_MEMORY_OFFSET	160

#define	PR1_EXERCISE_0 0x00		//Zrobiê wiecej miejsca w pamiêci na ewentualne zmiany w przysz³oœci.
#define	PR1_EXERCISE_1 0x01
#define	PR1_EXERCISE_2 0x02
#define	PR1_EXERCISE_3 0x03
#define	PR1_EXERCISE_4 0x04
#define	PR1_EXERCISE_5 0x05
#define	PR1_EXERCISE_6 0x06
#define	PR1_EXERCISE_7 0x07
#define	PR1_EXERCISE_8 0x08
#define	PR1_EXERCISE_9 0x09
#define	PR1_EXERCISE_10 0x0A
#define	PR1_EXERCISE_11 0x0B
#define	PR1_EXERCISE_12 0x0C
#define	PR1_EXERCISE_13 0x0D
#define	PR1_EXERCISE_14 0x0E
#define	PR1_EXERCISE_15 0x0F
#define	PR1_EXERCISE_16 0x10
#define	PR1_EXERCISE_17 0x11
#define	PR1_EXERCISE_18 0x12
#define	PR1_EXERCISE_19 0x13
#define	PR1_EXERCISE_20 0x14
#define	PR1_EXERCISE_21 0x15
#define	PR1_EXERCISE_22 0x16
#define	PR1_EXERCISE_23 0x17
#define	PR1_EXERCISE_24 0x18
#define	PR1_EXERCISE_25 0x19
#define	PR1_EXERCISE_26 0x1A
#define	PR1_EXERCISE_27 0x1B
#define	PR1_EXERCISE_28 0x1C
#define	PR1_EXERCISE_29 0x1D
#define	PR1_EXERCISE_30 0x1E
#define	PR1_EXERCISE_31 0x1F

#define	PR2_EXERCISE_0 0x00
#define	PR2_EXERCISE_1 0x01
#define	PR2_EXERCISE_2 0x02
#define	PR2_EXERCISE_3 0x03
#define	PR2_EXERCISE_4 0x04
#define	PR2_EXERCISE_5 0x05
#define	PR2_EXERCISE_6 0x06
#define	PR2_EXERCISE_7 0x07
#define	PR2_EXERCISE_8 0x08
#define	PR2_EXERCISE_9 0x09
#define	PR2_EXERCISE_10 0x0A
#define	PR2_EXERCISE_11 0x0B
#define	PR2_EXERCISE_12 0x0C
#define	PR2_EXERCISE_13 0x0D
#define	PR2_EXERCISE_14 0x0E
#define	PR2_EXERCISE_15 0x0F
#define	PR2_EXERCISE_16 0x10
#define	PR2_EXERCISE_17 0x11
#define	PR2_EXERCISE_18 0x12
#define	PR2_EXERCISE_19 0x13
#define	PR2_EXERCISE_20 0x14
#define	PR2_EXERCISE_21 0x15
#define	PR2_EXERCISE_22 0x16
#define	PR2_EXERCISE_23 0x17
#define	PR2_EXERCISE_24 0x18
#define	PR2_EXERCISE_25 0x19
#define	PR2_EXERCISE_26 0x1A
#define	PR2_EXERCISE_27 0x1B
#define	PR2_EXERCISE_28 0x1C
#define	PR2_EXERCISE_29 0x1D
#define	PR2_EXERCISE_30 0x1E
#define	PR2_EXERCISE_31 0x1F

#define	PR3_EXERCISE_0 0x00
#define	PR3_EXERCISE_1 0x01
#define	PR3_EXERCISE_2 0x02
#define	PR3_EXERCISE_3 0x03
#define	PR3_EXERCISE_4 0x04
#define	PR3_EXERCISE_5 0x05
#define	PR3_EXERCISE_6 0x06
#define	PR3_EXERCISE_7 0x07
#define	PR3_EXERCISE_8 0x08
#define	PR3_EXERCISE_9 0x09
#define	PR3_EXERCISE_10 0x0A
#define	PR3_EXERCISE_11 0x0B
#define	PR3_EXERCISE_12 0x0C
#define	PR3_EXERCISE_13 0x0D
#define	PR3_EXERCISE_14 0x0E
#define	PR3_EXERCISE_15 0x0F
#define	PR3_EXERCISE_16 0x10
#define	PR3_EXERCISE_17 0x11
#define	PR3_EXERCISE_18 0x12
#define	PR3_EXERCISE_19 0x13
#define	PR3_EXERCISE_20 0x14
#define	PR3_EXERCISE_21 0x15
#define	PR3_EXERCISE_22 0x16
#define	PR3_EXERCISE_23 0x17
#define	PR3_EXERCISE_24 0x18
#define	PR3_EXERCISE_25 0x19
#define	PR3_EXERCISE_26 0x1A
#define	PR3_EXERCISE_27 0x1B
#define	PR3_EXERCISE_28 0x1C
#define	PR3_EXERCISE_29 0x1D
#define	PR3_EXERCISE_30 0x1E
#define	PR3_EXERCISE_31 0x1F


void eeprom_write(uint8_t address, uint8_t data);
uint8_t eeprom_read(uint8_t address);

void EEPROM_24AA16_Init();
uint8_t eeprom24aa16writeToAddress(uint16_t address, uint8_t dataByte);
uint8_t eeprom24aa16readFromAddress(uint16_t address);

void EEPROM_24AA16_Test();

uint32_t _eepromLastWriteMillis;

#endif /* INC_EEPROM_H_ */
