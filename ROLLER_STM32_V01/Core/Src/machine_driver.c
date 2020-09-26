/*
 * machine_driver.c
 *
 *  Created on: 26.09.2020
 *      Author: sebas
 */
#include "machine_driver.h"


void roller_driver(bool start, uint8_t infra, uint8_t collagen, uint8_t kierunek, uint8_t obroty)
{

		if(start == true)
		{
			//Jakieœ GPIO ustawic zeby wystartowalo 0/1
		}
		else
		{
			//Na odwrót
		}


		if(infra > 0)
		{
			//Ustawic timer/przerwanie/funkcje do sterowania infra
		}
		else
		{
			//W tamtym miejscu 0
		}


		if(collagen > 0)
		{
			//Ustawic timer/przerwanie/funkcje do sterowania collagenem
		}
		else
		{
			//W tamtym miejscu 0
		}


		if(kierunek == 'L')
		{

				if(OBROTY_L == true)
				{
					//Ustawic jakies gpio
				}
				else
				{
					//Odwrotnie
				}

		}
		else if(kierunek == 'P')
		{

				if(OBROTY_P == true)
				{
					//Ustawic jakies gpio
				}
				else
				{
					//Odwrotnie
				}

		}
		else
		{
			asm("NOP");	// Nic nie rób jak z³e obroty podasz
		}



}
