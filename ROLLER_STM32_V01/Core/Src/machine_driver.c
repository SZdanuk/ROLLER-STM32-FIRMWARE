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
#include "eeprom.h"
#include "math.h"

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

/* Pomiar czasu pracy bêbna, infry, kolagenu (motorhour) */
void mtrh_measure(bool on_off)
{
	uint32_t *data = 0;

	if(on_off == true)
	{
		/* Je¿eli za³¹czamy te funkcje to wczytujemy od razu wartosci z pamieci */
		//read()
		mtrh_read_eeprom(data, MTRHR_EE_MOTOR);
		mtrh_time_update(0, 0, 1, data, WRITE);
		mtrh_read_eeprom(data, MTRHR_EE_INFRA);
		mtrh_time_update(0, 1, 0, data, WRITE);
		mtrh_read_eeprom(data, MTRHR_EE_KOLAG);
		mtrh_time_update(1, 0, 0, data, WRITE);

		/* Nastêpnie uruchamiamy timer pomiarowy */
		HAL_TIM_Base_Start_IT(&htim3);	//start pomiaru 1s

	}
	else
	{
		/* Zatrzymujemy timer pomiarowy */
		HAL_TIM_Base_Stop_IT(&htim3);

		/* Wy³¹czamy te funkcje -> zapisujemy od razu do pamieci wartosci */

		mtrh_time_update(0, 0, 1, data, READ);
		mtrh_write_eeprom(*data, MTRHR_EE_MOTOR);
		mtrh_time_update(0, 1, 0, data, READ);
		mtrh_write_eeprom(*data, MTRHR_EE_INFRA);
		mtrh_time_update(1, 0, 0, data, READ);
		mtrh_write_eeprom(*data, MTRHR_EE_KOLAG);


	}


}

/* Zapis do pamiêci w postaci BCD poszczególnych cyfr z liczby minut */

/*
 * Bit parzystoœci
 *
 * 0    b0000	0
 * 1    b0001	1
 * 2    b0010	1
 * 3    b0011	0
 * 4    b0100	1
 * 5    b0101	0
 * 6    b0110	0
 * 7    b0111	1
 * 8    b1000	1
 * 9    b1001	0
 *
 */

void mtrh_write_eeprom(uint32_t data_minutes, uint8_t type)
{

	uint8_t digit_table[MTRHR_SLOT_SIZE];

	digit_table[0] = (data_minutes%10);	//LSB
	digit_table[1] = data_minutes/10%10;
	digit_table[2] = data_minutes/100%10;
	digit_table[3] = data_minutes/1000%10;
	digit_table[4] = data_minutes/10000%10;
	digit_table[5] = data_minutes/100000%10;
	digit_table[6] = data_minutes/1000000%10;
	digit_table[7] = data_minutes/10000000%10;
	digit_table[8] = 0;
	digit_table[9] = 0;

	for(uint8_t i = 0; i < MTRHR_SLOT_SIZE; i++)
	{
		if(parity_bit_0_9(digit_table[i]))
		{
			eeprom_write(i + (type*MTRHR_SLOT_SIZE), MTRHRMEMBLOCK, (digit_table[i] | 0xF0));
		}
		else
		{
			eeprom_write(i + (type*MTRHR_SLOT_SIZE), MTRHRMEMBLOCK, (digit_table[i] & 0x0F));
		}
	}



}

bool mtrh_read_eeprom(uint32_t *data, uint8_t type)
{

	uint8_t temp_data;
	bool errs = 0;
	uint32_t data_minutes;

	for(uint8_t i = 0; i < MTRHR_SLOT_SIZE; i++)
	{


		/* Sprawdzanie poprawnosci danych */
		for(uint8_t j = 0; j <= 100; j++)//timeout
		{
			temp_data = eeprom_read(i + (type*MTRHR_SLOT_SIZE), MTRHRMEMBLOCK);
			if(parity_bit_0_9(temp_data & 0x0F)    ==    (bool)(temp_data>>4))break;

			if(j >= 99)errs = 1;
		}

		/* Zapis do zmiennej */

		data_minutes += (temp_data * pow(10, i));

	}

return errs;
}

/* 0 - iloœc bitów parzysta */
/* 1 - iloœc bitów nieparzysta */
bool parity_bit_0_9(uint8_t data)
{

	/* Dla wartoœci 0 - 9 */
	bool parity_bit;

	switch(data)
	{
		case 0:
			parity_bit = 0;
		break;
		case 1:
			parity_bit = 1;
		break;
		case 2:
			parity_bit = 1;
		break;
		case 3:
			parity_bit = 0;
		break;
		case 4:
			parity_bit = 1;
		break;
		case 5:
			parity_bit = 0;
		break;
		case 6:
			parity_bit = 0;
		break;
		case 7:
			parity_bit = 1;
		break;
		case 8:
			parity_bit = 1;
		break;
		case 9:
			parity_bit = 0;
		break;
	}

	return parity_bit;
}


/* Ta funkcja mo¿e byc wywolana tylko z 1 argumentem true, a pozostale musze byc false. Write - 0, Read - 1*/
bool mtrh_time_update(bool update_colaghour, bool update_infrahour, bool update_motorhour, uint32_t *data, bool read_write)
{

	static uint32_t colaghour;
	static uint32_t infrahour;
	static uint32_t motorhour;





	/*check error */
	if((update_colaghour    &&    update_infrahour)	||
	   (update_colaghour    &&    update_motorhour)	||
	   (update_infrahour    &&    update_motorhour))
	{

		/* error occured */
		return true;

	}

	/* Write */
		if(read_write == false)
		{

			if(update_colaghour)colaghour = *data;
			if(update_infrahour)infrahour = *data;
			if(update_motorhour)motorhour = *data;


			return 0;
		}



	/* Najpierw wyrzucam dane, potem updatuje jakbym chcial tylko odczytac */
	 if(update_colaghour)
	 {
	 *data = colaghour;
	 colaghour++;
	 }
	 if(update_infrahour)
	 {
	 *data = infrahour;
	 infrahour++;
	 }
	 if(update_motorhour)
	 {
	 *data = motorhour;
	 motorhour++;
	 }

	 return 0;
}
