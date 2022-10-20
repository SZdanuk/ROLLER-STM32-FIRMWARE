/*
 * PROGRAM PODSTAWOWY PR1 - AJREST
 *
 * LP.	Czas	Nazwa	Kierunek obrotów
 * 1.	3 min,	?		L
 * 2.	3 min,	?		L
 * 3.	4 min,  ?		P
 * 4.	4 min,	?		P
 * 5.	4 min,	?		P
 * 6.	4 min,	?		P
 * 7.	4 min,	?		P
 * 8.	4 min,	?		P
 * 9.	4 min,	? 		P
 * 10.	4 min,	? 		P
 * 11.	4 min,	?		P
 * 12.	4 min,	?		P
 * 13.	4 min,	?		P
 * 14.	4 min,	?		P
 * 15.	3 min,	?  		L
 * 16.	3 min,	?		L
 *
 */


#ifndef MSG_H_
#define MSG_H_

#define NUMBER_OF_EXERCISES_PR1								16
#define NUMBER_OF_EXERCISES_PR2								16
#define NUMBER_OF_EXERCISES_PR3								16
#define POSITION_OF_MASSAGE_TIME							0		//To jest zla nazwa. Powinno byc bez PR1 gdy¿ pozycja tej informacji jest taka sama dla ka¿dego masazu
#define POSITION_OF_MASSAGE_TURNS_DIRECTION					1		//To jest z³a nazwa. Powinno siê nazywac jakoœ ~turning direction
#define MAX_TIME_OF_ONE_MASSAGE_PROGRAM_PR1				60*30	//30minut



												//czas, obroty
const uint16_t massage_template_pr1[16][2] = {
												{3*60, 'L'},
												{3*60, 'L'},
												{4*60, 'P'},
												{4*60, 'P'},
												{4*60, 'P'},
												{4*60, 'P'},
												{4*60, 'P'},
												{4*60, 'P'},
												{4*60, 'P'},
												{4*60, 'P'},
												{4*60, 'P'},
												{4*60, 'P'},
												{4*60, 'P'},
												{4*60, 'P'},
												{3*60, 'L'},
												{3*60, 'L'},
											};

uint16_t massage_pr1[16][2] = 				{
												{3*60, 'L'},
												{3*60, 'L'},
												{4*60, 'P'},
												{4*60, 'P'},
												{4*60, 'P'},
												{4*60, 'P'},
												{4*60, 'P'},
												{4*60, 'P'},
												{4*60, 'P'},
												{4*60, 'P'},
												{4*60, 'P'},
												{4*60, 'P'},
												{4*60, 'P'},
												{4*60, 'P'},
												{3*60, 'L'},
												{3*60, 'L'},
											};

uint16_t massage_template_pr3[16][2] = 		{
												{3*60, 'L'},
												{3*60, 'L'},
												{4*60, 'L'},
												{4*60, 'L'},
												{4*60, 'L'},
												{4*60, 'L'},
												{4*60, 'L'},
												{4*60, 'L'},
												{4*60, 'L'},
												{4*60, 'L'},
												{4*60, 'L'},
												{4*60, 'L'},
												{4*60, 'L'},
												{4*60, 'L'},
												{3*60, 'L'},
												{3*60, 'L'},
											};

uint16_t massage_pr3[16][2] = 				{
												{3*60, 'L'},
												{3*60, 'L'},
												{4*60, 'L'},
												{4*60, 'L'},
												{4*60, 'L'},
												{4*60, 'L'},
												{4*60, 'L'},
												{4*60, 'L'},
												{4*60, 'L'},
												{4*60, 'L'},
												{4*60, 'L'},
												{4*60, 'L'},
												{4*60, 'L'},
												{4*60, 'L'},
												{3*60, 'L'},
												{3*60, 'L'},
											};

uint16_t massage_template_pr2[16][2] = 		{
												{(3*60)/2, 'L'},
												{(3*60)/2, 'L'},
												{(4*60)/2, 'P'},
												{(4*60)/2, 'P'},
												{(4*60)/2, 'P'},
												{(4*60)/2, 'P'},
												{(4*60)/2, 'P'},
												{(4*60)/2, 'P'},
												{(4*60)/2, 'P'},
												{(4*60)/2, 'P'},
												{(4*60)/2, 'P'},
												{(4*60)/2, 'P'},
												{(4*60)/2, 'P'},
												{(4*60)/2, 'P'},
												{(3*60)/2, 'L'},
												{(3*60)/2, 'L'},
											};

uint16_t massage_pr2[16][2] = 				{
												{(3*60)/2, 'L'},
												{(3*60)/2, 'L'},
												{(4*60)/2, 'P'},
												{(4*60)/2, 'P'},
												{(4*60)/2, 'P'},
												{(4*60)/2, 'P'},
												{(4*60)/2, 'P'},
												{(4*60)/2, 'P'},
												{(4*60)/2, 'P'},
												{(4*60)/2, 'P'},
												{(4*60)/2, 'P'},
												{(4*60)/2, 'P'},
												{(4*60)/2, 'P'},
												{(4*60)/2, 'P'},
												{(3*60)/2, 'L'},
												{(3*60)/2, 'L'},
											};



#ifdef EEPROM_I2C

uint16_t massage_pr1_from_eeprom[NUMBER_OF_EXERCISES_PR1][2];
uint16_t massage_pr2_from_eeprom[NUMBER_OF_EXERCISES_PR3][2];
uint16_t massage_pr3_from_eeprom[NUMBER_OF_EXERCISES_PR2][2];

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
