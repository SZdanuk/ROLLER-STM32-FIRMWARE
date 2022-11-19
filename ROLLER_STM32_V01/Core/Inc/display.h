#ifndef DISPLAY_H_
#define DISPLAY_H_


#include "main.h"
#include <stdbool.h>


#define COLON_ON	HAL_GPIO_WritePin(COLON_GPIO_Port, COLON_Pin, 1)
#define COLON_OFF	HAL_GPIO_WritePin(COLON_GPIO_Port, COLON_Pin, 0)


/*
//Zmienne do obslugi RTC
RTC_TimeTypeDef RtcTime;
RTC_DateTypeDef RtcDate;
*/


//Typ danych opisujacy jakim poziomem logicznym sterujemy wyswietlacz
typedef struct disp_level_type{
	  bool digit;
	  bool value;
}disp_level_type_t;





#define HIGH 1
#define LOW 0
 // Tutaj definiujemy jakim poziomem logicznym sterujemy wyswietlacz -> Najpierw ktora cyfra, a pozniej segmenty wyswietlacza
//disp_level_type_t d_trig = {HIGH, LOW};



//Prototypy funkcji
//void put_time_on_display();
void put_on_display(uint8_t , uint8_t , bool, uint8_t , uint8_t);
void digit_select(uint8_t, bool);
void digit_select_clear(bool);
void display(disp_level_type_t, uint8_t, uint8_t);

void dot(bool);

void zero(bool);
void jeden(bool);
void dwa(bool);
void trzy(bool);
void cztery(bool);
void piec(bool);
void szesc(bool);
void siedem(bool);
void osiem(bool);
void dziewiec(bool);
void litera_C(bool);
void litera_t(bool);
void litera_o(bool);
void litera_O(bool);
void litera_F(bool);
void litera_P(bool);
void litera_n(bool);
void litera_r(bool);
void litera_S(bool);
void litera_b(bool type);
void litera_l(bool type);
void litera_L(bool type);
void litera_E(bool type);
void myslnik(bool type);
void gwiazdka(bool);
void plus(bool);
void progress_bar_1(bool type);
void progress_bar_2(bool type);
void progress_bar_3(bool type);
void seg_C(bool type);
void seg_D(bool type);
void seg_E(bool type);
void seg_G(bool type);
//void colon(bool type);
void clear(bool);

void demo();
void clock();


#endif /* DISPLAY_H_ */
