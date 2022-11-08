/*
 * machine_driver.c
 *
 *  Created on: 26.09.2020
 *      Author: sebas
 */
#include "machine_driver.h"
#include "tim.h"
#include "buttons.h"
#include "main.h"
//#include "massage.h"

void roller_driver(uint8_t start, uint8_t infra, uint8_t collagen, uint8_t kierunek, uint8_t obroty)
{

		if(start == 1)
		{
			ROLLER_START;
		}
		else if(start == 0)
		{
			ROLLER_STOP;
		}
		else if(start > 1)
		{
			asm("NOP");	// ignoruj
		}


		if(infra > 0)
		{
			HAL_TIM_Base_Start_IT(&htim14);
		}
		else
		{
			HAL_TIM_Base_Stop_IT(&htim14);
			HAL_GPIO_WritePin(INFRA_OUT_GPIO_Port, INFRA_OUT_Pin, GPIO_PIN_RESET);
		}


		if(collagen == 1)
		{
			COLLAGEN_START;
		}
		else if(collagen == 0)
		{
			COLLAGEN_STOP;
		}
		else if(collagen > 1)
		{
			asm("NOP");	// ignoruj
		}


		if(kierunek == 'L')
		{

				if(OBROTY_L == true)
				{
					KIER_ON;
				}
				else
				{
					KIER_OFF;
				}

		}
		else if(kierunek == 'P')
		{

				if(OBROTY_P == true)
				{
					KIER_ON;
				}
				else
				{
					KIER_OFF;
				}

		}
		else
		{
			asm("NOP");	// Nic nie rób jak z³e obroty podasz
		}

		if(obroty > 0)
		{

				TIM1 -> CCR3	=	obroty*20;
				HAL_TIM_PWM_Start(&htim1, TIM_CHANNEL_3);	//Do obrotow byc moze bedzie potrzebny odwrocony pwm?


		}
		else
		{

				HAL_TIM_PWM_Stop(&htim1, TIM_CHANNEL_3);
				TIM1 -> CCR3	=	0;

		}



}


/* Wy³¹czenie przez przytrzymanie on/off na 3 sekundy zaimplementowane w przerwaniu */

void pause_and_on_off()
{

	if(on_off_button_state() == true)
		{
			//on_off_timer = (3000/5);					//Ustawiamy timer przycisku na 3 sekundy
			put_on_display('S', 't', 0, 'O', 'P');		//Wyswietlamy stop lub pauze
			HAL_TIM_Base_Stop_IT(&htim16);				//Wylaczamy stoper
			led_on_off_state(BLINK);					//Miga ON/OFF
			//wylacz beben tez :)
			roller_driver(0, 0, 0, 'L', 0);

			while(1)
			{


/*
					if(BUTTON_CHECK_ON_OFF == NOT_PRESSED)	//Je¿eli przycisk on/off nie wcisniety to ustawiamy w kó³ko by uniwersalny stoper zaczynal mierzyc od poczatku
					{

						on_off_timer = (3000/5);

					}*/
/*
					if(on_off_timer == 0)			//Gdy przycisk wcisniety przez 3 sekundy dochodzimny do tego momentu i przerywamy masaz
					{

						go_to_main_loop = true;
						BUZZER_100ms;
						break;

					}*/


					if(machine_stop == true)
					{
						go_to_main_loop = true;
						BUZZER_100ms;
						break;

					}


					if(on_off_button_state() == true)
					{
						//Tutaj mo¿na poczekac na puszczenie
						//on_off_timer = (3000/5);					//Ustawiamy timer przycisku na 3 sekundy
						//put_on_display('S', 't', 0, 0, 'P');		//Wyswietlamy stop lub pauze

						/*
						while((BUTTON_CHECK_ON_OFF == PRESSED))
						{
							if(on_off_timer == 0)
							{
								go_to_main_loop = true;
								BUZZER_100ms;
								break;
							}
						}*/

						//HAL_TIM_Base_Stop_IT(&htim16);				//Wylaczamy stoper PR3
						//led_on_off_state(BLINK);					//Miga ON/OFF
						//wylacz beben tez :)




						HAL_TIM_Base_Start_IT(&htim16);			//Uruchamiamy stoper ponownie chyba
						//roller_driver(1, power_value, collagen_value, massage_pr1[massage_program_number][POSITION_OF_MASSAGE_TURNS_PR1], turns_value);										//Przywracamy wartosci roller_driver
						roller_driver(1, 0, 0, 'L', 0);			//W³¹czamy silnik, reszta uruchomi sie w petli programu
						break;									//powrót do g³ównej pêtli

					}


			}

		}


}
