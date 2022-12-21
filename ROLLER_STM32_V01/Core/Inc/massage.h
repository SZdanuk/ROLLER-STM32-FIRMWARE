#ifndef MSG_H_
#define MSG_H_

#ifdef VERSION_1
#define NUMBER_OF_EXERCISES									17
#endif
#ifdef VERSION_2
#define NUMBER_OF_EXERCISES									16
#endif
#define POSITION_OF_MASSAGE_TIME							0
#define POSITION_OF_MASSAGE_TURNING_DIRECTION				1
#define MAX_TIME_OF_ONE_MASSAGE_PROGRAM_PR1					60*30	//30minut
#define MAX_TIME_OF_ONE_MASSAGE_MINUTES						30


/* INFO - Przenioslem definicje tablic z cwiczeniami do main.c */

#ifdef EEPROM_I2C

//uint16_t massage_pr1_from_eeprom[NUMBER_OF_EXERCISES][2];
//uint16_t massage_pr2_from_eeprom[NUMBER_OF_EXERCISES][2];
uint16_t massage_pr3_from_eeprom[NUMBER_OF_EXERCISES][2];

#endif

#endif /* MSG_H_ */
//OPIS
/*
 * PROGRAM PODSTAWOWY PR1 (stary)
 *
 * LP.	Czas	Nazwa			Kierunek obrotów
 * 1.	2 min,	stopy,			L
 * 2.	3 min,	³ydki,			L
 * 3.	5 min,  uda ty³,		L
 * 4.	5 min,	poœladki,		L
 * 5.	5 min,	poœladki,		P
 * 6.	5 min,	uda przód,		L
 * 7.	5 min,	uda cz. zew.,	L
 * 8.	5 min,	uda cz. zew.,	L
 * 9.	5 min,	uda cz. wew.,	L
 * 10.	5 min,	uda cz. wew.,	L
 * 11.	3 min,	brzuch			L
 * 12.	3 min,	brzuch			P
 * 13.	3 min,	boczki			L
 * 14.	3 min,	boczki			L
 * 15.	3 min,	plecy,			L
 * 16.	3 min,	rêce			L
 * 17.	3 min,	rêce			L
 *
 */
