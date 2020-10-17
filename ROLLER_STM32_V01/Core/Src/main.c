/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file           : main.c
  * @brief          : Main program body
  ******************************************************************************
  * @attention
  *
  * <h2><center>&copy; Copyright (c) 2020 STMicroelectronics.
  * All rights reserved.</center></h2>
  *
  * This software component is licensed by ST under BSD 3-Clause license,
  * the "License"; You may not use this file except in compliance with the
  * License. You may obtain a copy of the License at:
  *                        opensource.org/licenses/BSD-3-Clause
  *
  ******************************************************************************
  */
/* USER CODE END Header */
/* Includes ------------------------------------------------------------------*/
#include "main.h"
#include "rtc.h"
#include "tim.h"
#include "gpio.h"

/* Private includes ----------------------------------------------------------*/
/* USER CODE BEGIN Includes */

#include "buttons.h"
#include "display.h"
//#include "led.h"
#include "massage.h"
#include "machine_driver.h"

/* USER CODE END Includes */

/* Private typedef -----------------------------------------------------------*/
/* USER CODE BEGIN PTD */

/* USER CODE END PTD */

/* Private define ------------------------------------------------------------*/
/* USER CODE BEGIN PD */
/* USER CODE END PD */

/* Private macro -------------------------------------------------------------*/
/* USER CODE BEGIN PM */

/* USER CODE END PM */

/* Private variables ---------------------------------------------------------*/

/* USER CODE BEGIN PV */




/* USER CODE END PV */

/* Private function prototypes -----------------------------------------------*/
void SystemClock_Config(void);
/* USER CODE BEGIN PFP */



/* USER CODE END PFP */

/* Private user code ---------------------------------------------------------*/
/* USER CODE BEGIN 0 */

/* USER CODE END 0 */

/**
  * @brief  The application entry point.
  * @retval int
  */
int main(void)
{
  /* USER CODE BEGIN 1 */



  /* USER CODE END 1 */

  /* MCU Configuration--------------------------------------------------------*/

  /* Reset of all peripherals, Initializes the Flash interface and the Systick. */
  HAL_Init();

  /* USER CODE BEGIN Init */

  // display
  //char button_delay_var = 0;

  //Turn off leds





  /* USER CODE END Init */

  /* Configure the system clock */
  SystemClock_Config();

  /* USER CODE BEGIN SysInit */

  /* USER CODE END SysInit */

  /* Initialize all configured peripherals */
  MX_GPIO_Init();
  MX_TIM17_Init();
  MX_TIM16_Init();
  MX_RTC_Init();
  /* USER CODE BEGIN 2 */

  //Zmienne do obslugi RTC
  RTC_TimeTypeDef RtcTime;
  RTC_DateTypeDef RtcDate;


   //Gdy RTC bêdzie dzia³ac s¹ to funkcje do pobrania godziny w pêtli g³ównej. Musz¹ byc obie zeby dzia³a³o :)
   //Pobranie godziny
   HAL_RTC_GetTime(&hrtc, &RtcTime, RTC_FORMAT_BIN);
   HAL_RTC_GetDate(&hrtc, &RtcDate, RTC_FORMAT_BIN);

  //Uruchomienie przerwañ timera
  HAL_TIM_Base_Start_IT(&htim17);

  //dev
  //uint8_t liczba = 0;
  uint8_t i = 1;
  uint8_t power_value = 0;
  uint8_t collagen_value = 0;
  uint8_t turns_value = 0;
  uint8_t massage_program_number = 0;

  bool direction_choosing = false;
  bool infra_choosing = false;
  bool turns_choosing = false;
  uint8_t pr3_direction	= 'L';
  bool go_to_main_loop = false;

  led_infra_state(0);
  led_on_off_state(0);
  led_collagen_state(0);

  //Obsluga przez display handler, define w main.h
  BUZZER_100ms;


	//Dodatkowy delay po resecie przed petla glowna
	HAL_Delay(500);

  /* USER CODE END 2 */

  /* Infinite loop */
  /* USER CODE BEGIN WHILE */
  while (1)
  {
    /* USER CODE END WHILE */

    /* USER CODE BEGIN 3 */
	go_to_main_loop = false;	//Wskaznik powrotu do TEJ pêtli. Wymagany do powrotu przez zagnie¿d¿one pêtle.
	direction_choosing = false;	// Wybieranie kierunku obrotow
	infra_choosing = false;		// Wybieranie wart. infry w czasie masazu



	global_demo = true;
	//put_on_display(' ', ' ', ':', (uint8_t)RtcTime.Seconds/10, (uint8_t)RtcTime.Seconds%10);	//Tu ustawimy godzine
	//put_on_display(2, 1, ':', 3, 7);	//Tu ustawimy godzine


	//Powrot do glownej petli potrzebuje tak z sekunde delaya
	//HAL_Delay(1000); chyba nie w tym miejscu

	//G³ówny program
	if(on_off_button_state() == true)
	{

			global_demo = false; // Wy³aczamy demo :)
			while(1)
			{

					if((up_button_state() == true) && (i < 3))i++;
					if((down_button_state() == true)	&&	(i > 1))i--;

					put_on_display('P', 'r', 0, ' ', i);


					//PR 1
					if(i == 1	&&	on_off_button_state() == true)
					{

							while(1)
							{
									//Ustawiamy infrê
									put_on_display(' ', power_value/10, 0,  power_value%10, 0);
									led_infra_state(BLINK);

									//Moc infry
									if((plus_button_state() == true) && (power_value < 10))power_value++;
									if((minus_button_state() == true)	&&	(power_value > 0))power_value--;

									//Wchodzimy dalej
									if(on_off_button_state() == true)
									{

											//Ustawienia infra led
											if(power_value == 0)led_infra_state(0);
											else led_infra_state(1);

											while(1)
											{

													//Ustawiamy kolagen
													put_on_display(' ', collagen_value/10, 0,  collagen_value%10, 0);
													led_collagen_state(BLINK);

													//Moc kolagenu
													if((plus_button_state() == true) && (collagen_value < 10))collagen_value++;
													if((minus_button_state() == true)	&&	(collagen_value > 0))collagen_value--;

													//Wchodzimy dalej
													if(on_off_button_state() == true)
													{

															//Ustawienia collagen led
															if(collagen_value == 0)led_collagen_state(0);
															else led_collagen_state(1);

															while(1)
															{

																	if(display_timer == 0)
																	{

																		put_on_display('S', ' ', 0, (massage_program_number+1)/10, (massage_program_number+1)%10);

																	}
																	else	put_on_display(       (   (massage_pr1[massage_program_number][POSITION_OF_MASSAGE_TIME_PR1]/600)   ?   (massage_pr1[massage_program_number][POSITION_OF_MASSAGE_TIME_PR1]/600)   :   't'   )        , (   (massage_pr1[massage_program_number][POSITION_OF_MASSAGE_TIME_PR1] >= 60)   ?   (massage_pr1[massage_program_number][POSITION_OF_MASSAGE_TIME_PR1]/60%10)   :   ' '   )    ,        ( (massage_pr1[massage_program_number][POSITION_OF_MASSAGE_TIME_PR1] >= 60 ) ? 1 : 0 )         , massage_pr1[massage_program_number][POSITION_OF_MASSAGE_TIME_PR1]%60/10, massage_pr1[massage_program_number][POSITION_OF_MASSAGE_TIME_PR1]%60%10);


																	//Wybór numeru programu masazu
																	if((up_button_state() == true) && (massage_program_number < NUMBER_OF_MASSAGES_PR1-1))massage_program_number++;
																	if((down_button_state() == true)	&&	(massage_program_number > 0))massage_program_number--;


																	//Wybór czasu programu masazu
																	if((plus_button_state() == true))
																	{

																			if( ( massage_pr1[massage_program_number][POSITION_OF_MASSAGE_TIME_PR1] < MAX_TIME_OF_ONE_MASSAGE_PROGRAM_PR1 ) )massage_pr1[massage_program_number][POSITION_OF_MASSAGE_TIME_PR1] += 15;

																			display_timer = (3000/5);	//	3000 ms czasu / 5ms przerwañ	:DDDD GENIALNE ROZWI¥ZANIE

																	}


																	if((minus_button_state() == true))
																	{

																			if( massage_pr1[massage_program_number][POSITION_OF_MASSAGE_TIME_PR1] > 0)massage_pr1[massage_program_number][POSITION_OF_MASSAGE_TIME_PR1] -= 15;

																			display_timer = (3000/5);	//	3000 ms czasu / 5ms przerwañ	:DDDD GENIALNE ROZWI¥ZANIE

																	}


																	//Start masazu
																	if(on_off_button_state() == true)
																	{

																		massage_program_number = 0;	//Startujemy od poczatku

																		//Start przerwañ u¿ywanych w stoperze
																		HAL_TIM_Base_Start_IT(&htim16);

																		//Wstêpnie ustawic stoper
																		stoper = massage_pr1[massage_program_number][POSITION_OF_MASSAGE_TIME_PR1];



																			while(1)
																			{



																					// kazdy program osobny czas? zobaczymy :)
																					// Display time left
																					//
																					led_on_off_state(1);																		//Zapalamy leda
																					roller_driver(1, power_value, collagen_value, massage_pr1[massage_program_number][POSITION_OF_MASSAGE_TURNS_PR1], turns_value);			//Ustawiamy parametry falownika etc.




																					//Regulacja infry w trakcie masa¿u	-	Za³¹czanie

																					if(infra_button_state() == true)
																					{

																							led_infra_state(BLINK);
																							infra_choosing = true;
																							turns_choosing = false;
																							display_timer = (3000/5);

																					}




																					//Regulacja infry oraz obrotow w trakcie masa¿u


																					if(plus_button_state() == true)
																					{

																							if(infra_choosing	&&	( power_value < INFRA_MAX ))
																							{

																								power_value++;
																								display_timer = (3000/5);	//	3000 ms czasu / 5ms przerwañ

																							}
																							else if(turns_value < OBROTY_MAX )
																							{

																								turns_value++;
																								display_timer = (3000/5);	//	3000 ms czasu / 5ms przerwan
																								turns_choosing = true;

																							}


																					}


																					if(minus_button_state() == true)
																					{

																							if(infra_choosing	&&	( power_value > INFRA_MIN ))
																							{

																								power_value--;
																								display_timer = (3000/5);	//	3000 ms czasu / 5ms przerwan

																							}
																							else if( turns_value > OBROTY_MIN )
																							{

																								turns_value--;
																								display_timer = (3000/5);
																								turns_choosing = true;

																							}

																					}



																					//Wyswietlanie czasu poszczegolnych masazów (z przerwa na obroty)

																					if(display_timer == 0)
																					{
																							put_on_display((stoper/600), ((stoper/60)%10), 1, ((stoper%60)/10), ((stoper%60)%10) );		//Wyswietlanie w minutach
																							infra_choosing = false;
																							turns_choosing = false;

																							if(power_value > 0)led_infra_state(1);
																							else led_infra_state(0);

																					}

																					else if	((display_timer > 0)	&&	infra_choosing == true)
																					{

																							put_on_display(' ', power_value/10, 0, power_value%10, 0);

																					}

																					else if	((display_timer > 0)	&&	turns_choosing == true)
																					{

																							put_on_display(' ', turns_value/10, 0, turns_value%10, 0);

																					}





																					//Obsluga stopera

																					if(stoper == 0)
																					{

																						massage_program_number++;
																						stoper = massage_pr1[massage_program_number][POSITION_OF_MASSAGE_TIME_PR1];

																						BUZZER_100ms_x3;

																					}


																					//Warunek koñca

																					if(massage_program_number > NUMBER_OF_MASSAGES_PR1-1)
																					{
																						go_to_main_loop = true;
																						break;
																					}

																					//Obs³uga pauzy i wy³¹czenia w pauzie
																					if(on_off_button_state() == true)
																					{
																						on_off_timer = (3000/5);					//Ustawiamy timer przycisku na 3 sekundy
																						put_on_display('S', 't', 0, 0, 'P');		//Wyswietlamy stop lub pauze
																						HAL_TIM_Base_Stop_IT(&htim16);				//Wylaczamy stoper
																						led_on_off_state(BLINK);					//Miga ON/OFF
																						//wylacz beben tez :)

																						while(1)
																						{



																								if(BUTTON_CHECK_ON_OFF == NOT_PRESSED)	//Je¿eli przycisk on/off nie wcisniety to ustawiamy w kó³ko by uniwersalny stoper zaczynal mierzyc od poczatku
																								{

																									on_off_timer = (3000/5);

																								}

																								if(on_off_timer == 0)			//Gdy przycisk wcisniety przez 3 sekundy dochodzimny do tego momentu i przerywamy masaz
																								{

																									go_to_main_loop = true;
																									BUZZER_100ms;
																									break;

																								}


																								if(on_off_button_state() == true)
																								{
																									//Tutaj mo¿na poczekac na puszczenie
																									on_off_timer = (3000/5);					//Ustawiamy timer przycisku na 3 sekundy
																									put_on_display('S', 't', 0, 0, 'P');		//Wyswietlamy stop lub pauze

																									while((BUTTON_CHECK_ON_OFF == PRESSED))
																									{
																										if(on_off_timer == 0)
																										{
																											go_to_main_loop = true;
																											BUZZER_100ms;
																											break;
																										}
																									}

																									//HAL_TIM_Base_Stop_IT(&htim16);				//Wylaczamy stoper PR3
																									//led_on_off_state(BLINK);					//Miga ON/OFF
																									//wylacz beben tez :)

																									/*if(go_to_main_loop == true)*/	HAL_TIM_Base_Start_IT(&htim16);			//Uruchamiamy stoper ponownie chyba, ¿e wracamy do petli glownej wtedy jest to zbedne
																									break;																//powrót do g³ównej pêtli

																								}


																						}

																					}







																			if(go_to_main_loop == true)break;
																			}

																			//Wylaczenie
																			led_on_off_state(0);
																			led_collagen_state(0);
																			led_infra_state(0);
																			roller_driver(0, 0, 0, 'L', 0);

																			HAL_TIM_Base_Stop_IT(&htim16);

																			//Przywracanie domyslnych wartosci czasow i parametrow

																			power_value = 0;
																			collagen_value = 0;
																			turns_value = 0;

																			for(int iterator = 0 ; iterator < NUMBER_OF_MASSAGES_PR1 ; iterator++)
																			{

																					massage_pr1[iterator][POSITION_OF_MASSAGE_TIME_PR1] = massage_template_pr1[iterator][POSITION_OF_MASSAGE_TIME_PR1];

																			}
																			massage_program_number = 0;




																	}

															if(go_to_main_loop == true)break;
															}


													}

											if(go_to_main_loop == true)break;
											}

									}





							if(go_to_main_loop == true)break;
							}

					}


					//PR 2
					if(i == 2	&&	on_off_button_state() == true)
					{

							while(1)
							{
									//Ustawiamy infrê
									put_on_display(' ', power_value/10, 0,  power_value%10, 0);
									led_infra_state(BLINK);

									//Moc infry
									if((plus_button_state() == true) && (power_value < 10))power_value++;
									if((minus_button_state() == true)	&&	(power_value > 0))power_value--;

									//Wchodzimy dalej
									if(on_off_button_state() == true)
									{

											//Ustawienia infra led
											if(power_value == 0)led_infra_state(0);
											else led_infra_state(1);

											while(1)
											{

													//Ustawiamy kolagen
													put_on_display(' ', collagen_value/10, 0,  collagen_value%10, 0);
													led_collagen_state(BLINK);

													//Moc kolagenu
													if((plus_button_state() == true) && (collagen_value < 10))collagen_value++;
													if((minus_button_state() == true)	&&	(collagen_value > 0))collagen_value--;

													//Wchodzimy dalej
													if(on_off_button_state() == true)
													{

															//Ustawienia collagen led
															if(collagen_value == 0)led_collagen_state(0);
															else led_collagen_state(1);


															//Ustawiamy czasy masazy, potwierdzane on/off
															while(1)
															{

																	if(display_timer == 0)
																	{

																		put_on_display('S', ' ', 0, (massage_program_number+1)/10, (massage_program_number+1)%10);
																		direction_choosing = false;

																	}
																	else
																	{

																		if(direction_choosing == false)	put_on_display(       (   (massage_pr2[massage_program_number][POSITION_OF_MASSAGE_TIME_PR1]/600)   ?   (massage_pr2[massage_program_number][POSITION_OF_MASSAGE_TIME_PR1]/600)   :   't'   )        , (   (massage_pr2[massage_program_number][POSITION_OF_MASSAGE_TIME_PR1] >= 60)   ?   (massage_pr2[massage_program_number][POSITION_OF_MASSAGE_TIME_PR1]/60%10)   :   ' '   )    ,        ( (massage_pr2[massage_program_number][POSITION_OF_MASSAGE_TIME_PR1] >= 60 ) ? 1 : 0 )         , massage_pr2[massage_program_number][POSITION_OF_MASSAGE_TIME_PR1]%60/10, massage_pr2[massage_program_number][POSITION_OF_MASSAGE_TIME_PR1]%60%10);
																		else put_on_display(' ', ' ', 0, ' ', massage_pr2[massage_program_number][POSITION_OF_MASSAGE_TURNS_PR1]);

																	}

																	//Wybór kierunku obrotów w danym masazu
																	if(up_button_state() == true)
																	{

																			massage_pr2[massage_program_number][POSITION_OF_MASSAGE_TURNS_PR1]	=	'L';
																			display_timer = (3000/5);
																			direction_choosing = true;

																	}



																	if(down_button_state() == true)
																	{

																			massage_pr2[massage_program_number][POSITION_OF_MASSAGE_TURNS_PR1]	=	'P';
																			display_timer = (3000/5);
																			direction_choosing = true;

																	}


																	//Wybór czasu programu masazu
																	if((plus_button_state() == true))
																	{

																			if( ( massage_pr2[massage_program_number][POSITION_OF_MASSAGE_TIME_PR1] < MAX_TIME_OF_ONE_MASSAGE_PROGRAM_PR1 ) )massage_pr2[massage_program_number][POSITION_OF_MASSAGE_TIME_PR1] += 60;

																			display_timer = (3000/5);	//	3000 ms czasu / 5ms przerwañ	:DDDD GENIALNE ROZWI¥ZANIE

																	}


																	if((minus_button_state() == true))
																	{

																			if( massage_pr2[massage_program_number][POSITION_OF_MASSAGE_TIME_PR1] > 0)massage_pr2[massage_program_number][POSITION_OF_MASSAGE_TIME_PR1] -= 60;

																			display_timer = (3000/5);	//	3000 ms czasu / 5ms przerwañ	:DDDD GENIALNE ROZWI¥ZANIE

																	}

																	if((on_off_button_state() == true))
																	{

																			massage_program_number++;

																			//dev
																			display_timer = 0;	//Akceptacja przy wyborze kasuje aktualne wyœwietlanie i przechodzi do wyboru opcji nastêpnego masa¿u


																	}


																	//Start masazu
																	if((massage_program_number == NUMBER_OF_MASSAGES_PR1))
																	{

																		massage_program_number = 0;	//Startujemy od poczatku

																		//Start przerwañ u¿ywanych w stoperze
																		HAL_TIM_Base_Start_IT(&htim16);

																		//Wstêpnie ustawic stoper
																		stoper = massage_pr2[massage_program_number][POSITION_OF_MASSAGE_TIME_PR1];



																			while(1)
																			{



																					// kazdy program osobny czas? zobaczymy :)
																					// Display time left
																					//
																					led_on_off_state(1);																		//Zapalamy leda
																					roller_driver(1, power_value, collagen_value, massage_pr2[massage_program_number][POSITION_OF_MASSAGE_TURNS_PR1], turns_value);			//Ustawiamy parametry falownika etc.





																					//Regulacja infry w trakcie masa¿u	-	Za³¹czanie

																					if(infra_button_state() == true)
																					{

																							led_infra_state(BLINK);
																							infra_choosing = true;
																							turns_choosing = false;
																							display_timer = (3000/5);

																					}





																					//Regulacja infry oraz obrotow w trakcie masa¿u


																					if(plus_button_state() == true)
																					{

																							if(infra_choosing	&&	( power_value < INFRA_MAX ))
																							{

																								power_value++;
																								display_timer = (3000/5);	//	3000 ms czasu / 5ms przerwañ

																							}
																							else if(turns_value < OBROTY_MAX )
																							{

																								turns_value++;
																								display_timer = (3000/5);	//	3000 ms czasu / 5ms przerwan
																								turns_choosing = true;

																							}


																					}


																					if(minus_button_state() == true)
																					{

																							if(infra_choosing	&&	( power_value > INFRA_MIN ))
																							{

																								power_value--;
																								display_timer = (3000/5);	//	3000 ms czasu / 5ms przerwan

																							}
																							else if( turns_value > OBROTY_MIN )
																							{

																								turns_value--;
																								display_timer = (3000/5);
																								turns_choosing = true;

																							}

																					}







																					//Wyswietlanie czasu poszczegolnych masazów (z przerwa na obroty)

																					if(display_timer == 0)
																					{
																							put_on_display((stoper/600), ((stoper/60)%10), 1, ((stoper%60)/10), ((stoper%60)%10) );		//Wyswietlanie w minutach
																							infra_choosing = false;
																							turns_choosing = false;

																							if(power_value > 0)led_infra_state(1);
																							else led_infra_state(0);

																					}

																					else if	((display_timer > 0)	&&	infra_choosing == true)
																					{

																							put_on_display(' ', power_value/10, 0, power_value%10, 0);

																					}

																					else if	((display_timer > 0)	&&	turns_choosing == true)
																					{

																							put_on_display(' ', turns_value/10, 0, turns_value%10, 0);

																					}





																					//Obsluga stopera

																					if(stoper == 0)
																					{

																						massage_program_number++;
																						stoper = massage_pr2[massage_program_number][POSITION_OF_MASSAGE_TIME_PR1];

																						BUZZER_100ms_x3;

																					}


																					//Warunek koñca

																					if(massage_program_number > NUMBER_OF_MASSAGES_PR1-1)
																					{
																						go_to_main_loop = true;
																						break;
																					}



																					//Obs³uga pauzy i wy³¹czenia w pauzie
																					if(on_off_button_state() == true)
																					{
																						on_off_timer = (3000/5);					//Ustawiamy timer przycisku na 3 sekundy
																						put_on_display('S', 't', 0, 0, 'P');		//Wyswietlamy stop lub pauze
																						HAL_TIM_Base_Stop_IT(&htim16);				//Wylaczamy stoper
																						led_on_off_state(BLINK);					//Miga ON/OFF
																						//wylacz beben tez :)

																						while(1)
																						{



																								if(BUTTON_CHECK_ON_OFF == NOT_PRESSED)	//Je¿eli przycisk on/off nie wcisniety to ustawiamy w kó³ko by uniwersalny stoper zaczynal mierzyc od poczatku
																								{

																									on_off_timer = (3000/5);

																								}

																								if(on_off_timer == 0)			//Gdy przycisk wcisniety przez 3 sekundy dochodzimny do tego momentu i przerywamy masaz
																								{

																									go_to_main_loop = true;
																									BUZZER_100ms;
																									break;

																								}


																								if(on_off_button_state() == true)
																								{
																									//Tutaj mo¿na poczekac na puszczenie
																									on_off_timer = (3000/5);					//Ustawiamy timer przycisku na 3 sekundy
																									put_on_display('S', 't', 0, 0, 'P');		//Wyswietlamy stop lub pauze

																									while((BUTTON_CHECK_ON_OFF == PRESSED))
																									{
																										if(on_off_timer == 0)
																										{
																											go_to_main_loop = true;
																											BUZZER_100ms;
																											break;
																										}
																									}

																									//HAL_TIM_Base_Stop_IT(&htim16);				//Wylaczamy stoper PR3
																									//led_on_off_state(BLINK);					//Miga ON/OFF
																									//wylacz beben tez :)

																									/*if(go_to_main_loop == true)*/	HAL_TIM_Base_Start_IT(&htim16);			//Uruchamiamy stoper ponownie chyba, ¿e wracamy do petli glownej wtedy jest to zbedne
																									break;																//powrót do g³ównej pêtli

																								}


																						}

																					}






																			if(go_to_main_loop == true)break;
																			}

																			//Wylaczenie
																			led_on_off_state(0);
																			led_collagen_state(0);
																			led_infra_state(0);
																			roller_driver(0, 0, 0, 'L', 0);

																			HAL_TIM_Base_Stop_IT(&htim16);

																			//Przywracanie domyslnych wartosci czasow i parametrow

																			power_value = 0;
																			collagen_value = 0;
																			turns_value = 0;

																			for(int iterator = 0 ; iterator < NUMBER_OF_MASSAGES_PR1 ; iterator++)
																			{

																					massage_pr2[iterator][POSITION_OF_MASSAGE_TIME_PR1] = massage_template_pr2[iterator][POSITION_OF_MASSAGE_TIME_PR1];

																			}

																			for(int iterator = 0 ; iterator < NUMBER_OF_MASSAGES_PR1 ; iterator++)
																			{

																					massage_pr2[iterator][POSITION_OF_MASSAGE_TURNS_PR1] = massage_template_pr2[iterator][POSITION_OF_MASSAGE_TURNS_PR1];

																			}
																			massage_program_number = 0;




																	}

															if(go_to_main_loop == true)break;
															}


													}

											if(go_to_main_loop == true)break;
											}

									}





							if(go_to_main_loop == true)break;
							}

					}

					//PR 3
					if(i == 3	&&	on_off_button_state() == true)
					{

							while(1)
							{
									//Ustawiamy infrê
									put_on_display(' ', power_value/10, 0,  power_value%10, 0);
									led_infra_state(BLINK);

									//Moc infry
									if((plus_button_state() == true) && (power_value < 10))power_value++;
									if((minus_button_state() == true)	&&	(power_value > 0))power_value--;

									//Wchodzimy dalej
									if(on_off_button_state() == true)
									{

											//Ustawienia infra led
											if(power_value == 0)led_infra_state(0);
											else led_infra_state(1);

											while(1)
											{

													//Ustawiamy kolagen
													put_on_display(' ', collagen_value/10, 0,  collagen_value%10, 0);
													led_collagen_state(BLINK);

													//Moc kolagenu
													if((plus_button_state() == true) && (collagen_value < 10))collagen_value++;
													if((minus_button_state() == true)	&&	(collagen_value > 0))collagen_value--;

													//Wchodzimy dalej
													if(on_off_button_state() == true)
													{

															//Ustawienia collagen led
															if(collagen_value == 0)led_collagen_state(0);
															else led_collagen_state(1);





																	//Start masazu
																	//if(on_off_button_state() == true)
																	if(true)
																	{

																		//massage_program_number = 0;	//Startujemy od poczatku

																		//Start przerwañ u¿ywanych w stoperze
																		HAL_TIM_Base_Start_IT(&htim16);

																		//Wstêpnie ustawic stoper
																		stoper = 30*60;	//30 minut

																		//Ustawiamy on/off timer na 3 sekundy. Wyzerowanie tego timera wylacza masaz :), coœ a'la softwarowy watchdog
																		on_off_timer = 3000/5;


																			while(1)
																			{

																					led_on_off_state(1);															//Zapalamy leda
																					roller_driver(1, power_value, collagen_value, pr3_direction, turns_value);		//Ustawiamy parametry falownika etc.






																					//Regulacja infry oraz obrotów w czasie masazu

																					if(plus_button_state() == true)
																					{

																							if(infra_choosing	&&	( power_value < INFRA_MAX ))
																							{

																								power_value++;
																								display_timer = (3000/5);	//	3000 ms czasu / 5ms przerwañ

																							}
																							else if(turns_value < OBROTY_MAX )
																							{

																								turns_value++;
																								display_timer = (3000/5);	//	3000 ms czasu / 5ms przerwan
																								turns_choosing = true;

																							}


																					}


																					if(minus_button_state() == true)
																					{

																							if(infra_choosing	&&	( power_value > INFRA_MIN ))
																							{

																								power_value--;
																								display_timer = (3000/5);	//	3000 ms czasu / 5ms przerwan

																							}
																							else if( turns_value > OBROTY_MIN )
																							{

																								turns_value--;
																								display_timer = (3000/5);
																								turns_choosing = true;

																							}

																					}






																					//Regulacja infry w trakcie masa¿u	-	Za³¹czanie

																					if(infra_button_state() == true)
																					{

																							led_infra_state(BLINK);
																							infra_choosing = true;
																							direction_choosing = false;
																							turns_choosing = false;
																							display_timer = (3000/5);

																					}








																					if(display_timer == 0)
																					{

																							put_on_display((stoper/600), ((stoper/60)%10), 1, ((stoper%60)/10), ((stoper%60)%10) );		//Wyswietlanie w minutach
																							direction_choosing = false;
																							infra_choosing = false;
																							turns_choosing = false;

																							if(power_value > 0)led_infra_state(1);
																							else led_infra_state(0);

																					}
																					else if	((display_timer > 0)	&&	direction_choosing == true)
																					{

																							put_on_display(' ', ' ', 0, ' ', pr3_direction);

																					}

																					else if	((display_timer > 0)	&&	infra_choosing == true)
																					{

																							put_on_display(' ', power_value/10, 0, power_value%10, 0);

																					}

																					else if	((display_timer > 0)	&&	turns_choosing == true)
																					{

																							put_on_display(' ', turns_value/10, 0, turns_value%10, 0);

																					}
/*
*/




																					//Wybieranie kierunku obrotow

																					if(up_button_state() == true	&&	(infra_choosing == false)	&&	(turns_choosing == false))
																					{

																							pr3_direction = 'L';
																							direction_choosing = true;
																							infra_choosing = false;
																							turns_choosing = false;
																							display_timer = (3000/5);	//	3000 ms czasu / 5ms przerwañ

																					}


																					if(down_button_state() == true	&&	(infra_choosing == false)	&&	(turns_choosing == false))
																					{

																							pr3_direction = 'P';
																							direction_choosing = true;
																							infra_choosing = false;
																							turns_choosing = false;
																							display_timer = (3000/5);	//	3000 ms czasu / 5ms przerwan

																					}










																					//Obsluga stopera

																					if(stoper == 0)
																					{
																						BUZZER_100ms_x3;
																						go_to_main_loop = true;
																						break;

																					}






																					//Obs³uga pauzy i wy³¹czenia w pauzie, chyba dziala?
																					if(on_off_button_state() == true)
																					{
																						on_off_timer = (3000/5);					//Ustawiamy timer przycisku na 3 sekundy
																						put_on_display('S', 't', 0, 0, 'P');		//Wyswietlamy stop lub pauze
																						HAL_TIM_Base_Stop_IT(&htim16);				//Wylaczamy stoper
																						led_on_off_state(BLINK);					//Miga ON/OFF
																						//wylacz beben tez :)

																						while(1)
																						{



																								if(BUTTON_CHECK_ON_OFF == NOT_PRESSED)	//Je¿eli przycisk on/off nie wcisniety to ustawiamy w kó³ko by uniwersalny stoper zaczynal mierzyc od poczatku
																								{

																									on_off_timer = (3000/5);

																								}

																								if(on_off_timer == 0)			//Gdy przycisk wcisniety przez 3 sekundy dochodzimny do tego momentu i przerywamy masaz
																								{

																									go_to_main_loop = true;
																									BUZZER_100ms;
																									break;

																								}


																								if(on_off_button_state() == true)
																								{
																									//Tutaj mo¿na poczekac na puszczenie
																									on_off_timer = (3000/5);					//Ustawiamy timer przycisku na 3 sekundy
																									put_on_display('S', 't', 0, 0, 'P');		//Wyswietlamy stop lub pauze

																									while((BUTTON_CHECK_ON_OFF == PRESSED))
																									{
																										if(on_off_timer == 0)
																										{
																											go_to_main_loop = true;
																											BUZZER_100ms;
																											break;
																										}
																									}

																									//HAL_TIM_Base_Stop_IT(&htim16);				//Wylaczamy stoper PR3
																									//led_on_off_state(BLINK);					//Miga ON/OFF
																									//wylacz beben tez :)

																									/*if(go_to_main_loop == true)*/	HAL_TIM_Base_Start_IT(&htim16);			//Uruchamiamy stoper ponownie chyba, ¿e wracamy do petli glownej wtedy jest to zbedne
																									break;																//powrót do g³ównej pêtli

																								}


																						}

																					}





																			if(go_to_main_loop == true)break;
																			}

																			//Wylaczenie
																			led_on_off_state(0);
																			led_collagen_state(0);
																			led_infra_state(0);
																			roller_driver(0, 0, 0, 'L', 0);

																			HAL_TIM_Base_Stop_IT(&htim16);

																			//Przywracanie domyslnych wartosci czasow i parametrow

																			power_value = 0;
																			collagen_value = 0;
																			turns_value = 0;



																	}

															//if(go_to_main_loop == true)break;
															//}


													}

											if(go_to_main_loop == true)break;
											}

									}





							if(go_to_main_loop == true)break;
							}

					}



			if(go_to_main_loop == true)break;
			}

	}
	
	
	





  }
  /* USER CODE END 3 */
}

/**
  * @brief System Clock Configuration
  * @retval None
  */
void SystemClock_Config(void)
{
  RCC_OscInitTypeDef RCC_OscInitStruct = {0};
  RCC_ClkInitTypeDef RCC_ClkInitStruct = {0};
  RCC_PeriphCLKInitTypeDef PeriphClkInit = {0};

  /** Initializes the RCC Oscillators according to the specified parameters
  * in the RCC_OscInitTypeDef structure.
  */
  RCC_OscInitStruct.OscillatorType = RCC_OSCILLATORTYPE_LSI|RCC_OSCILLATORTYPE_HSE;
  RCC_OscInitStruct.HSEState = RCC_HSE_ON;
  RCC_OscInitStruct.LSIState = RCC_LSI_ON;
  RCC_OscInitStruct.PLL.PLLState = RCC_PLL_ON;
  RCC_OscInitStruct.PLL.PLLSource = RCC_PLLSOURCE_HSE;
  RCC_OscInitStruct.PLL.PLLMUL = RCC_PLL_MUL2;
  RCC_OscInitStruct.PLL.PREDIV = RCC_PREDIV_DIV1;
  if (HAL_RCC_OscConfig(&RCC_OscInitStruct) != HAL_OK)
  {
    Error_Handler();
  }
  /** Initializes the CPU, AHB and APB buses clocks
  */
  RCC_ClkInitStruct.ClockType = RCC_CLOCKTYPE_HCLK|RCC_CLOCKTYPE_SYSCLK
                              |RCC_CLOCKTYPE_PCLK1;
  RCC_ClkInitStruct.SYSCLKSource = RCC_SYSCLKSOURCE_PLLCLK;
  RCC_ClkInitStruct.AHBCLKDivider = RCC_SYSCLK_DIV1;
  RCC_ClkInitStruct.APB1CLKDivider = RCC_HCLK_DIV1;

  if (HAL_RCC_ClockConfig(&RCC_ClkInitStruct, FLASH_LATENCY_0) != HAL_OK)
  {
    Error_Handler();
  }
  PeriphClkInit.PeriphClockSelection = RCC_PERIPHCLK_RTC;
  PeriphClkInit.RTCClockSelection = RCC_RTCCLKSOURCE_LSI;
  if (HAL_RCCEx_PeriphCLKConfig(&PeriphClkInit) != HAL_OK)
  {
    Error_Handler();
  }
}

/* USER CODE BEGIN 4 */

/* USER CODE END 4 */

/**
  * @brief  This function is executed in case of error occurrence.
  * @retval None
  */
void Error_Handler(void)
{
  /* USER CODE BEGIN Error_Handler_Debug */
  /* User can add his own implementation to report the HAL error return state */

  /* USER CODE END Error_Handler_Debug */
}

#ifdef  USE_FULL_ASSERT
/**
  * @brief  Reports the name of the source file and the source line number
  *         where the assert_param error has occurred.
  * @param  file: pointer to the source file name
  * @param  line: assert_param error line source number
  * @retval None
  */
void assert_failed(uint8_t *file, uint32_t line)
{
  /* USER CODE BEGIN 6 */
  /* User can add his own implementation to report the file name and line number,
     tex: printf("Wrong parameters value: file %s on line %d\r\n", file, line) */
  /* USER CODE END 6 */
}
#endif /* USE_FULL_ASSERT */

/************************ (C) COPYRIGHT STMicroelectronics *****END OF FILE****/
