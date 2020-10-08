//OPIS
/*
 * PROGRAM PODSTAWOWY PR1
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



#ifndef MSG_H_
#define MSG_H_

#define NUMBER_OF_MASSAGES_PR1					17
#define POSITION_OF_MASSAGE_TIME_PR1			0
#define POSITION_OF_MASSAGE_TURNS_PR1			1
#define MAX_TIME_OF_ONE_MASSAGE_PROGRAM_PR1		60*30	//30minut



												//czas, obroty
const uint16_t massage_template_pr1[17][2] = {
												{2*60, 'L'},
												{3*60, 'L'},
												{5*60, 'L'},
												{5*60, 'L'},
												{5*60, 'P'},
												{5*60, 'L'},
												{5*60, 'L'},
												{5*60, 'L'},
												{5*60, 'L'},
												{5*60, 'L'},
												{3*60, 'L'},
												{3*60, 'P'},
												{3*60, 'L'},
												{3*60, 'L'},
												{3*60, 'L'},
												{3*60, 'L'},
												{3*60, 'L'}
											};

uint16_t massage_pr1[17][2] = 				{
												{2*60, 'L'},
												{3*60, 'L'},
												{5*60, 'L'},
												{5*60, 'L'},
												{5*60, 'P'},
												{5*60, 'L'},
												{5*60, 'L'},
												{5*60, 'L'},
												{5*60, 'L'},
												{5*60, 'L'},
												{3*60, 'L'},
												{3*60, 'P'},
												{3*60, 'L'},
												{3*60, 'L'},
												{3*60, 'L'},
												{3*60, 'L'},
												{3*60, 'L'}
											};

uint16_t massage_template_pr2[17][2] = 				{
												{0, 'L'},
												{0, 'L'},
												{0, 'L'},
												{0, 'L'},
												{0, 'L'},
												{0, 'L'},
												{0, 'L'},
												{0, 'L'},
												{0, 'L'},
												{0, 'L'},
												{0, 'L'},
												{0, 'L'},
												{0, 'L'},
												{0, 'L'},
												{0, 'L'},
												{0, 'L'},
												{0, 'L'}
											};

uint16_t massage_pr2[17][2] = 				{
												{0, 'L'},
												{0, 'L'},
												{0, 'L'},
												{0, 'L'},
												{0, 'L'},
												{0, 'L'},
												{0, 'L'},
												{0, 'L'},
												{0, 'L'},
												{0, 'L'},
												{0, 'L'},
												{0, 'L'},
												{0, 'L'},
												{0, 'L'},
												{0, 'L'},
												{0, 'L'},
												{0, 'L'}
											};
































#endif
