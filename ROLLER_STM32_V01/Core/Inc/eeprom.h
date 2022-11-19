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
#include "main.h"

#define EEPROM_I2C_ADDRESS 0xA0	//b1010 000X	- X dla r/w

/* === MEMORY MAP === */


#define MEM_SLOT_SIZE 25
#define MEM_LAST_SLOT 9 //0-9 (10)

#define MEM_SLOT_1	(0*MEM_SLOT_SIZE)
#define MEM_SLOT_2	(1*MEM_SLOT_SIZE)
#define MEM_SLOT_3	(2*MEM_SLOT_SIZE)
#define MEM_SLOT_4	(3*MEM_SLOT_SIZE)
#define MEM_SLOT_5	(4*MEM_SLOT_SIZE)
#define MEM_SLOT_6	(5*MEM_SLOT_SIZE)
#define MEM_SLOT_7	(6*MEM_SLOT_SIZE)
#define MEM_SLOT_8	(7*MEM_SLOT_SIZE)
#define MEM_SLOT_9	(8*MEM_SLOT_SIZE)
#define MEM_SLOT_10	(9*MEM_SLOT_SIZE)

#define	EXERCISES_NUM		0
#define	EXERCISE_1			1
#define	EXERCISE_2			2
#define	EXERCISE_3			3
#define	EXERCISE_4			4
#define	EXERCISE_5			5
#define	EXERCISE_6			6
#define	EXERCISE_7			7
#define	EXERCISE_8			8
#define	EXERCISE_9			9
#define	EXERCISE_10			10
#define	EXERCISE_11			11
#define	EXERCISE_12			12
#define	EXERCISE_13			13
#define	EXERCISE_14			14
#define	EXERCISE_15			15
#define	EXERCISE_16			16
#define	EXERCISE_17			17
#define	EXERCISE_18			18
#define	EXERCISE_19			19
#define	EXERCISE_20			20
#define	EXERCISE_21			21
#define	EXERCISE_22			22
#define	EXERCISE_23			23
#define	EXERCISE_BACKUP		24

#define TIME_MEMBLOCK		0// czasy	(times)			b000
#define DIRS_MEMBLOCK		1// kierunki (directions)	b001
#define MTRHRMEMBLOCK		4// motogodziny (motorhour)	b100
#define ERRS_MEMBLOCK		6// b³êdy	(errors)		b110

#define ERROR_SLOT_SIZE				10
#define ERROR_EEPROM_OVERFLOW		0
#define ERROR_EEPROM_READ_ERR		1
#define ERROR_MASSAGE_DIRS			2
#define ERROR_MASSAGE_TIMES			3
#define ERROR_WRITE_TIMEOUT			4
#define ERROR_READ_TIMEOUT			5
#define ERROR_EXERCISES_OVER_MAX	6
#define ERROR_HARD_FAULT			7

#define MTRHR_SLOT_SIZE				10
#define MTRHR_EE_MOTOR				0
#define MTRHR_EE_INFRA				1
#define MTRHR_EE_KOLAG				2

#define WRITE						0
#define READ						1
//Nieu¿ywane. Mia³o s³u¿yc do obslugi 3 roznych programow w pamieci, zostawiam na przyszlosc.

//#define PR1_MEMORY_OFFSET	0
//#define PR2_MEMORY_OFFSET	32
//#define PR3_MEMORY_OFFSET	64
//#define PR1_DIR_MEMORY_OFFSET	96
//#define PR2_DIR_MEMORY_OFFSET	128
//#define PR3_DIR_MEMORY_OFFSET	160
//
//#define MEM_MAX_SIZE 32	//Maksymalna ilosc masazy w pamieci w 1 programie
//
//#define	PR1_EXERCISE_0 0x00		//Zrobiê wiecej miejsca w pamiêci na ewentualne zmiany w przysz³oœci.
//#define	PR1_EXERCISE_1 0x01
//#define	PR1_EXERCISE_2 0x02
//#define	PR1_EXERCISE_3 0x03
//#define	PR1_EXERCISE_4 0x04
//#define	PR1_EXERCISE_5 0x05
//#define	PR1_EXERCISE_6 0x06
//#define	PR1_EXERCISE_7 0x07
//#define	PR1_EXERCISE_8 0x08
//#define	PR1_EXERCISE_9 0x09
//#define	PR1_EXERCISE_10 0x0A
//#define	PR1_EXERCISE_11 0x0B
//#define	PR1_EXERCISE_12 0x0C
//#define	PR1_EXERCISE_13 0x0D
//#define	PR1_EXERCISE_14 0x0E
//#define	PR1_EXERCISE_15 0x0F
//#define	PR1_EXERCISE_16 0x10
//#define	PR1_EXERCISE_17 0x11
//#define	PR1_EXERCISE_18 0x12
//#define	PR1_EXERCISE_19 0x13
//#define	PR1_EXERCISE_20 0x14
//#define	PR1_EXERCISE_21 0x15
//#define	PR1_EXERCISE_22 0x16
//#define	PR1_EXERCISE_23 0x17
//#define	PR1_EXERCISE_24 0x18
//#define	PR1_EXERCISE_25 0x19
//#define	PR1_EXERCISE_26 0x1A
//#define	PR1_EXERCISE_27 0x1B
//#define	PR1_EXERCISE_28 0x1C
//#define	PR1_EXERCISE_29 0x1D
//#define	PR1_EXERCISE_30 0x1E
//#define	PR1_EXERCISE_31 0x1F
//
//#define	PR2_EXERCISE_0 0x00
//#define	PR2_EXERCISE_1 0x01
//#define	PR2_EXERCISE_2 0x02
//#define	PR2_EXERCISE_3 0x03
//#define	PR2_EXERCISE_4 0x04
//#define	PR2_EXERCISE_5 0x05
//#define	PR2_EXERCISE_6 0x06
//#define	PR2_EXERCISE_7 0x07
//#define	PR2_EXERCISE_8 0x08
//#define	PR2_EXERCISE_9 0x09
//#define	PR2_EXERCISE_10 0x0A
//#define	PR2_EXERCISE_11 0x0B
//#define	PR2_EXERCISE_12 0x0C
//#define	PR2_EXERCISE_13 0x0D
//#define	PR2_EXERCISE_14 0x0E
//#define	PR2_EXERCISE_15 0x0F
//#define	PR2_EXERCISE_16 0x10
//#define	PR2_EXERCISE_17 0x11
//#define	PR2_EXERCISE_18 0x12
//#define	PR2_EXERCISE_19 0x13
//#define	PR2_EXERCISE_20 0x14
//#define	PR2_EXERCISE_21 0x15
//#define	PR2_EXERCISE_22 0x16
//#define	PR2_EXERCISE_23 0x17
//#define	PR2_EXERCISE_24 0x18
//#define	PR2_EXERCISE_25 0x19
//#define	PR2_EXERCISE_26 0x1A
//#define	PR2_EXERCISE_27 0x1B
//#define	PR2_EXERCISE_28 0x1C
//#define	PR2_EXERCISE_29 0x1D
//#define	PR2_EXERCISE_30 0x1E
//#define	PR2_EXERCISE_31 0x1F
//
//#define	PR3_EXERCISE_0 0x00
//#define	PR3_EXERCISE_1 0x01
//#define	PR3_EXERCISE_2 0x02
//#define	PR3_EXERCISE_3 0x03
//#define	PR3_EXERCISE_4 0x04
//#define	PR3_EXERCISE_5 0x05
//#define	PR3_EXERCISE_6 0x06
//#define	PR3_EXERCISE_7 0x07
//#define	PR3_EXERCISE_8 0x08
//#define	PR3_EXERCISE_9 0x09
//#define	PR3_EXERCISE_10 0x0A
//#define	PR3_EXERCISE_11 0x0B
//#define	PR3_EXERCISE_12 0x0C
//#define	PR3_EXERCISE_13 0x0D
//#define	PR3_EXERCISE_14 0x0E
//#define	PR3_EXERCISE_15 0x0F
//#define	PR3_EXERCISE_16 0x10
//#define	PR3_EXERCISE_17 0x11
//#define	PR3_EXERCISE_18 0x12
//#define	PR3_EXERCISE_19 0x13
//#define	PR3_EXERCISE_20 0x14
//#define	PR3_EXERCISE_21 0x15
//#define	PR3_EXERCISE_22 0x16
//#define	PR3_EXERCISE_23 0x17
//#define	PR3_EXERCISE_24 0x18
//#define	PR3_EXERCISE_25 0x19
//#define	PR3_EXERCISE_26 0x1A
//#define	PR3_EXERCISE_27 0x1B
//#define	PR3_EXERCISE_28 0x1C
//#define	PR3_EXERCISE_29 0x1D
//#define	PR3_EXERCISE_30 0x1E
//#define	PR3_EXERCISE_31 0x1F

/* MEMORY MAP END */

uint8_t eeprom_write(uint8_t address, uint8_t memory_block, uint8_t data);
uint8_t eeprom_read(uint8_t address, uint8_t memory_block);
void write_to_memory_slot(uint8_t number_of_exercises, uint8_t * exercises, uint8_t slot);
uint8_t read_from_memory_slot(uint8_t *, uint8_t);



//uint8_t eeprom_err_flag = 0;
void set_memory();
void reset_memory();
void write_error(uint8_t);
void read_error();
void write_motorhour(uint8_t);
void write_infra_time(uint8_t);
void write_collagen_time(uint8_t);

#endif /* INC_EEPROM_H_ */
