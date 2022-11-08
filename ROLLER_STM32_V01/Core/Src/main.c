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
#include "tim.h"
#include "gpio.h"

/* Private includes ----------------------------------------------------------*/
/* USER CODE BEGIN Includes */

#include "buttons.h"
#include "display.h"
//#include "led.h"
#include "massage.h"
#include "machine_driver.h"
#include "user_rtc.h"
#include "eeprom.h"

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

//uint16_t massage_template_pr3[16][2] = 		{
//												{3*60, 'L'},
//												{3*60, 'L'},
//												{4*60, 'L'},
//												{4*60, 'L'},
//												{4*60, 'L'},
//												{4*60, 'L'},
//												{4*60, 'L'},
//												{4*60, 'L'},
//												{4*60, 'L'},
//												{4*60, 'L'},
//												{4*60, 'L'},
//												{4*60, 'L'},
//												{4*60, 'L'},
//												{4*60, 'L'},
//												{3*60, 'L'},
//												{3*60, 'L'},
//											};
//
//uint16_t massage_pr3[16][2] = 				{
//												{3*60, 'L'},
//												{3*60, 'L'},
//												{4*60, 'L'},
//												{4*60, 'L'},
//												{4*60, 'L'},
//												{4*60, 'L'},
//												{4*60, 'L'},
//												{4*60, 'L'},
//												{4*60, 'L'},
//												{4*60, 'L'},
//												{4*60, 'L'},
//												{4*60, 'L'},
//												{4*60, 'L'},
//												{4*60, 'L'},
//												{3*60, 'L'},
//												{3*60, 'L'},
//											};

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

  /* USER CODE END Init */

  /* Configure the system clock */
  SystemClock_Config();

  /* USER CODE BEGIN SysInit */

  /* USER CODE END SysInit */

  /* Initialize all configured peripherals */
  MX_GPIO_Init();
  MX_TIM17_Init();
  MX_TIM16_Init();
  MX_TIM1_Init();
  MX_TIM14_Init();
  /* USER CODE BEGIN 2 */

  //Zmienne do obslugi RTC
  //RTC_TimeTypeDef RtcTime;
  //RTC_DateTypeDef RtcDate;


   //Gdy RTC bêdzie dzia³ac s¹ to funkcje do pobrania godziny w pêtli g³ównej. Musz¹ byc obie zeby dzia³a³o :)
   //Pobranie godziny
  // HAL_RTC_GetTime(&hrtc, &RtcTime, RTC_FORMAT_BIN);
   //HAL_RTC_GetDate(&hrtc, &RtcDate, RTC_FORMAT_BIN);

  //Uruchomienie przerwañ timera
  HAL_TIM_Base_Start_IT(&htim17);	//Tim17 -> 	pomiar czasu 5ms dla wyœwietlaczy, ledów, buzzera etc.

  uint8_t main_program = 1;	//G³ówny iterator oznaczaj¹cy numer wybranego programu

  bool direction_selection = false;
  bool infra_selection = false;
  bool drum_speed_selection = false;
//  uint8_t pr3_direction	= 'L';	// Nieuzywana gdy nie ma zwyklego PR3

  uint8_t number_of_exercises_pr3 = 1;


//Ilosc slotow pamieci
  uint8_t memory_slot = 0;

#ifdef CLOCK
  //Zmienna przechowujaca czas
  rtc_time_t time;

//Zmienne nieu¿ywane (2022-Oct-11):
//  uint8_t temp_hours;
//  uint8_t temp_minutes;
#endif

  //Wy³¹czenie LED
  led_infra_state(0);
  led_on_off_state(0);
  led_collagen_state(0);

  //Obsluga przez display handler, define w main.h
  BUZZER_100ms;

  //Dodatkowy delay po resecie przed petla glowna
  HAL_Delay(500);


  //Uruchamianie trybu testowego

//  if((BUTTON_CHECK_DOWN == PRESSED	&&	BUTTON_CHECK_INFRA == PRESSED)) //Sprawdzamy 3 razy dla pewnoœci i braku pomy³ki :) Dobrze by by³o ¿eby u¿ytkownik nie móg³ tu wejœc. To jest overkill te 3 delaye.
//  {
//  HAL_Delay(200);
//	  if((BUTTON_CHECK_DOWN == PRESSED	&&	BUTTON_CHECK_INFRA == PRESSED))
//	  {
//	  HAL_Delay(200);
//		  if((BUTTON_CHECK_DOWN == PRESSED	&&	BUTTON_CHECK_INFRA == PRESSED))
//		  {
//			  put_on_display('t', 'E', 0, 'S', 't');
//			  HAL_Delay(2000);
//			  while(1)
//			  {
//
//				  put_on_display(i, i, 0, i, i);
//				  i++;
//				  //if(i>9)i=0;
//				  HAL_Delay(500);
//				  if(i>9)
//				  {
//					  i = 1;	//i sie musi równac 1
//					  break;
//				  }
//
//				  //Tu coœ bedziedzia³o.
//
//			  }
//		  }
//	  }
//  }





	/* DEVELOPMENT AREA */
//
//
//
//
//
//
//
//
////L - 76, P - 80
//  uint8_t example[16][2] = 	{  		{(30)/1, 'L'},
//		  	  	  	  	  	  	  	{(90)/1, 'L'},
//									{(80)/1, 'P'},
//									{(201)/1, 'P'},
//									{(160)/1, 'L'},
//									{(80)/1, 'L'},
//									{(40)/1, 'P'},
//									{(34)/1, 'L'},
//									{(0)/1, 'P'},
//									{(44)/1, 'P'},
//									{(43)/1, 'L'},
//									{(32)/1, 'P'},
//									{(122)/1, 'P'},
//									{(111)/1, 'L'},
//									{(150)/1, 'P'},
//									{(36)/1, 'L'},
//  											};
//
//  uint8_t example2[16][2] = 	{   {(11)/1, 'P'},
//		  	  	  	  	  	  	  	{(12)/1, 'P'},
//									{(13)/1, 'P'},
//									{(111)/1, 'P'},
//									{(60)/1, 'L'},
//									{(0)/1, 'L'},
//									{(40)/1, 'P'},
//									{(30)/1, 'L'},
//									{(0)/1, 'P'},
//									{(44)/1, 'P'},
//									{(43)/1, 'L'},
//									{(2)/1, 'P'},
//									{(22)/1, 'P'},
//									{(11)/1, 'L'},
//									{(50)/1, 'P'},
//									{(60)/1, 'L'},
//  											};
//
//  uint8_t example3[16][2] = 	{   {(1)/1, 'P'},
//		  	  	  	  	  	  	  	{(2)/1, 'P'},
//									{(3)/1, 'P'},
//									{(11)/1, 'P'},
//									{(0)/1, 'P'},
//									{(0)/1, 'P'},
//									{(0)/1, 'P'},
//									{(0)/1, 'P'},
//									{(0)/1, 'P'},
//									{(4)/1, 'P'},
//									{(3)/1, 'P'},
//									{(7)/1, 'P'},
//									{(2)/1, 'P'},
//									{(1)/1, 'P'},
//									{(0)/1, 'P'},
//									{(0)/1, 'P'},
//  											};
//
//  uint8_t empty[16][2];
//  /*
//   * 0 1		i=1
//   * 2 3			2
//   * 4 5			3
//   * 6 7			4
//   * 8 9			5
//   *
//   */
//
//  uint8_t memory_map[255];
//
//  uint8_t table[20] = {7, 3, 2, 1, 2, 1, 3, 7, 99, 111, 222, 255, 254, 234, 0, 0, 0, 0, 0, 1};
// // eeprom_write((uint8_t)0, (uint8_t)17);
//
// // eeprom_page_write(0, table, sizeof(table));
//
//
////uint16_t tab[4] = {0xDE, 0xAD, 0xBE, 0xEF};
//
//uint8_t temp;
//int it = 0;
//
//while(1)
//	{
//
//	read_from_memory_slot(*empty, 0);

//	while(1);
//
//	//write_to_memory_slot(15, *example3, 7);
//	//HAL_Delay(400);
//
//	//temp = eeprom_read(63 + it);
//
////	for(int ij = 0; ij < (256); ij++)
////	{
////		memory_map[ij] = eeprom_read((uint8_t)ij);
////	}
//
//	//temp = read_from_memory_slot(*empty, 3);
//	//temp = eeprom_read(63+it);
//
//
//
////	empty[0][0] = eeprom_read(63);
////	empty[1][0] = eeprom_read(64);
////	empty[2][0] = eeprom_read(65);
////	empty[3][0] = eeprom_read(66);
////	empty[4][0] = eeprom_read(67);
////	empty[5][0] = eeprom_read(68);
////	empty[6][0] = eeprom_read(69);
////	empty[7][0] = eeprom_read(70);
////	empty[8][0] = eeprom_read(71);
////	empty[9][0] = eeprom_read(72);
////	empty[10][0] = eeprom_read(73);
////	empty[11][0] = eeprom_read(74);
////	empty[12][0] = eeprom_read(75);
////	empty[13][0] = eeprom_read(76);
////	empty[14][0] = eeprom_read(77);
////	empty[15][0] = eeprom_read(78);
//
//
//	//temp = (uint8_t)tab;
//
//	//temp = eeprom_read(MEM_SLOT_4 + it);
//
//	//temp = (uint32_t)*(example + it);
//	//temp = *((* example)+it);
//
//	temp = empty[it][0];
//
//	put_on_display(' ',' ',0,it/10,it%10);
//	HAL_Delay(400);
//	//BUZZER_100ms;
//	put_on_display(temp/1000, (temp/100)%10 ,0 ,((temp/10)%10) ,temp%10);
//	HAL_Delay(400);
//
//	//dev
//	HAL_GPIO_TogglePin(GPIOB, GPIO_PIN_13);
//
//	it++;
//
//	}
//
//
//
//
////	uint8_t wartosc = 0;
////	uint8_t iterator = 15;
////
////	eeprom_write(17,33);
////
////
////
////	wartosc = 255;
////	put_on_display(' ', wartosc/100, 0, (wartosc/10)%10, wartosc%10);
////	HAL_Delay(2222);
////
////	wartosc = eeprom_read(17);
////	put_on_display(' ', wartosc/100, 0, (wartosc/10)%10, wartosc%10);
////	HAL_Delay(2222);
////
////	wartosc = eeprom_read(18);
////	put_on_display(' ', wartosc/100, 0, (wartosc/10)%10, wartosc%10);
////	HAL_Delay(2222);
//
//
//
//
//
//
//


	/* DEVELOPMENT AREA - END */



#ifdef EEPROM_I2C



		/* Odczyt ustawien cwiczen z pamieci */

//		for(uint8_t m = 0; m < MEM_MAX_SIZE; m++)
//		{
//			 //Odczyt czasow
//			 massage_pr1_from_eeprom[m][POSITION_OF_MASSAGE_TIME] = eeprom_read(PR1_MEMORY_OFFSET + m);
//			 massage_pr2_from_eeprom[m][POSITION_OF_MASSAGE_TIME] = eeprom_read(PR2_MEMORY_OFFSET + m);
//			 massage_pr3_from_eeprom[m][POSITION_OF_MASSAGE_TIME] = eeprom_read(PR3_MEMORY_OFFSET + m);
//
//			 //Odczyt kierunku
//			 massage_pr1_from_eeprom[m][POSITION_OF_MASSAGE_TURNING_DIRECTION] = eeprom_read(PR1_MEMORY_OFFSET + m);
//			 massage_pr2_from_eeprom[m][POSITION_OF_MASSAGE_TURNING_DIRECTION] = eeprom_read(PR2_MEMORY_OFFSET + m);
//			 massage_pr3_from_eeprom[m][POSITION_OF_MASSAGE_TURNING_DIRECTION] = eeprom_read(PR3_MEMORY_OFFSET + m);
//		}


#endif



  /* USER CODE END 2 */

  /* Infinite loop */
  /* USER CODE BEGIN WHILE */
  while (1)
  {
    /* USER CODE END WHILE */

    /* USER CODE BEGIN 3 */
	go_to_main_loop = false;	// Wskaznik powrotu do TEJ pêtli. Wymagany do powrotu przez zagnie¿d¿one pêtle.
	direction_selection = false;	// Wybieranie kierunku obrotow
	infra_selection = false;		// Wybieranie wart. infry w czasie masazu
	machine_stop = false;


#ifndef CLOCK
	global_demo = true;
#endif
#ifdef CLOCK



	//Wyswietlanie godziny
	rtc_get_and_display();

	//Kasowanie demo zamiast zegara
	global_demo = false;


	//Ustawianie

	if(BUTTON_CHECK_DOWN == PRESSED	&&	BUTTON_CHECK_UP == PRESSED)
	{

		BUZZER_100ms;
		display_timer = 10000/5; //Ustawiamy licznik i mamy 10 sekund na ustawienie czasu.

			while(1)
			{
					put_on_display(time.hours/10, time.hours%10, 1, time.minutes/10, time.minutes%10);

					if(up_button_state() == true)
					{

						display_timer = 10000/5;	//Kazde wcisniecie resetuje licznik

						time.hours++;
						if(time.hours > 23)time.hours = 0;


					}

					if(down_button_state() == true)
					{

						display_timer = 10000/5;  //Kazde wcisniecie resetuje licznik

						time.minutes++;
						if(time.minutes > 59)time.minutes = 0;

					}

				if(display_timer == 0)break;

			}

	//Po ustawieniu czasu zapisujemy w rtc
	rtc_set(time.hours, time.minutes);


	}


#endif



	//Powrot do glownej petli potrzebuje tak z sekunde delaya
	//HAL_Delay(1000); chyba nie w tym miejscu

	//G³ówny program
	if(on_off_button_state() == true)
	{

			global_demo = false; // Wy³aczamy demo :)
			while(1)
			{

					if((up_button_state() == true) && (main_program < 3))main_program++;
					if((down_button_state() == true)	&&	(main_program > 1))main_program--;

					put_on_display('P', 'r', 0, ' ', main_program);


					//PR 1 i 2
					if((main_program == 1 || (main_program == 2))	&&	on_off_button_state() == true)
					{

							while(1)
							{
									//Tutaj by³o ustawianie mocy infry, ale zosta³o skasowane
									//Wchodzimy dalej
									if(1)
									{
											while(1)
											{
													//Tutaj by³o ustawianie mocy infry, ale zosta³o skasowane
													//Wchodzimy dalej
													if(1)
													{
															while(1)
															{
																//W tym miejscu by³a mo¿liwoœc ustawienia czasow dla roznych masazy. Zostawiam na przyszlosc, moze sie przydac.
/*
																	if(display_timer == 0)
																	{

																		put_on_display('S', ' ', 0, (massage_program_number+1)/10, (massage_program_number+1)%10);

																	}
																	else	put_on_display(       (   (massage_pr1[massage_program_number][POSITION_OF_MASSAGE_TIME]/600)   ?   (massage_pr1[massage_program_number][POSITION_OF_MASSAGE_TIME]/600)   :   't'   )        , (   (massage_pr1[massage_program_number][POSITION_OF_MASSAGE_TIME] >= 60)   ?   (massage_pr1[massage_program_number][POSITION_OF_MASSAGE_TIME]/60%10)   :   ' '   )    ,        ( (massage_pr1[massage_program_number][POSITION_OF_MASSAGE_TIME] >= 60 ) ? 1 : 0 )         , massage_pr1[massage_program_number][POSITION_OF_MASSAGE_TIME]%60/10, massage_pr1[massage_program_number][POSITION_OF_MASSAGE_TIME]%60%10);


																	//Wybór numeru programu masazu
																	if((up_button_state() == true) && (massage_program_number < NUMBER_OF_EXERCISES_PR1-1))massage_program_number++;
																	if((down_button_state() == true)	&&	(massage_program_number > 0))massage_program_number--;


																	//Wybór czasu programu masazu
																	if((plus_button_state() == true))
																	{

																			if( ( massage_pr1[massage_program_number][POSITION_OF_MASSAGE_TIME] < MAX_TIME_OF_ONE_MASSAGE_PROGRAM_PR1 ) )massage_pr1[massage_program_number][POSITION_OF_MASSAGE_TIME] += 15;

																			display_timer = DISPLAY_TIMER;

																	}


																	if((minus_button_state() == true))
																	{

																			if( massage_pr1[massage_program_number][POSITION_OF_MASSAGE_TIME] > 0)massage_pr1[massage_program_number][POSITION_OF_MASSAGE_TIME] -= 15;

																			display_timer = DISPLAY_TIMER;

																	}
*/

																	/* Start masazu */

																	//Po wybraniu PR1/2 i wcisnieciu -> Start <- program od razu rusza.

																	if(1)	//Tutaj by³ warunek on_off_button_state() == true, ale zosta³ usuniety poniewa¿ masa¿ ma ruszac od razu.
																	{
																		display_timer = 0;	//Kasujemy timer wyœwietlacza aby go zresetowac

																		massage_program_number = 0;	//Startujemy od poczatku

																		//Wartoœc domyslna predkosci bebna
																		drum_speed_value = DRUM_SPEED_DEFAULT_VALUE;

																		//Start przerwañ u¿ywanych w stoperze
																		HAL_TIM_Base_Start_IT(&htim16);

																		//Wstêpnie ustawic stoper
																		if(main_program == 1)stoper = massage_pr1[massage_program_number][POSITION_OF_MASSAGE_TIME];
																		if(main_program == 2)stoper = massage_pr2[massage_program_number][POSITION_OF_MASSAGE_TIME];

																		//Po pierwszym masazu bedzie break
																		pause = false;

																		//Start masazu
																		if(main_program == 1)roller_driver(1, power_value, collagen_value, massage_pr1[massage_program_number][POSITION_OF_MASSAGE_TURNING_DIRECTION], drum_speed_value);
																		if(main_program == 2)roller_driver(1, power_value, collagen_value, massage_pr2[massage_program_number][POSITION_OF_MASSAGE_TURNING_DIRECTION], drum_speed_value);

																		//Resetujemy warunek wy³¹czenia
																		machine_stop = false;

																			while(1)
																			{

																				if(pause == true)
																				{
																					if(main_program == 1)roller_driver(0, power_value, collagen_value, massage_pr1[massage_program_number][POSITION_OF_MASSAGE_TURNING_DIRECTION], drum_speed_value);			//Gdy aktywna pauza pomiêdzy masa¿ami wy³aczmay beben
																					if(main_program == 2)roller_driver(0, power_value, collagen_value, massage_pr2[massage_program_number][POSITION_OF_MASSAGE_TURNING_DIRECTION], drum_speed_value);			//Gdy aktywna pauza pomiêdzy masa¿ami wy³aczmay beben



																				}

																																									//Aktualizacja parametrów co obrót pêtli (oprócz pracy bêbna).
																				if(main_program == 1)roller_driver(2, power_value, collagen_value, massage_pr1[massage_program_number][POSITION_OF_MASSAGE_TURNING_DIRECTION], drum_speed_value);
																				if(main_program == 2)roller_driver(2, power_value, collagen_value, massage_pr2[massage_program_number][POSITION_OF_MASSAGE_TURNING_DIRECTION], drum_speed_value);

																					led_on_off_state(1);


																					/* Regulacja infry w trakcie masa¿u	-	Za³¹czanie */

																					if(infra_button_state() == true)
																					{

																						if(infra_selection	&&	( power_value <= INFRA_MAX ))
																						{
																								power_value++;
																								if(power_value > INFRA_MAX)power_value = 0;
																								display_timer = DISPLAY_TIMER;

																						}

																					led_infra_state(BLINK);
																					infra_selection = true;
																					drum_speed_selection = false;
																					direction_selection = false;
																					display_timer = DISPLAY_TIMER;
																					}


																					/* Regulacja obrotow w trakcie masa¿u */

																						//Kasujê tutaj warunek infra_selection (zastêpuje zerem) aby nie wchodzic do regulacji infry z poziomu przycisku +/-. Regulacja infry bêdzie siê odbywac tylko przyciskiem "infra".

																					if(plus_button_state() == true)
																					{

																							if(/*infra_selection*/0	&&	( power_value < INFRA_MAX )) // <- kasowanie pierwszego warunku aby ju¿ tu nie wejœc. Ten if to deadcode, zostawiam go na przysz³oœc.
																							{
																								power_value++;
																								display_timer = DISPLAY_TIMER;
																							}
																							//

																							else if(drum_speed_value < OBROTY_MAX )
																							{
																								//Wy³¹czam miganie led infry gdy¿ ustawianie obrotów i infry wygl¹daj¹ tak samo.
																								if(power_value > 0)led_infra_state(1);
																								else led_infra_state(0);

																								drum_speed_value++;
																								display_timer = DISPLAY_TIMER;
																								drum_speed_selection = true;
																								infra_selection = false;
																								direction_selection = false;

																							}


																					}


																					if(minus_button_state() == true)
																					{

																							if(/*infra_selection*/0	&&	( power_value > INFRA_MIN )) // <- kasowanie pierwszego warunku aby ju¿ tu nie wejœc. Ten if to deadcode, zostawiam go na przysz³oœc.
																							{
																								power_value--;
																								display_timer = DISPLAY_TIMER;	//	3000 ms czasu / 5ms przerwan
																							}
																							//

																							else if( drum_speed_value > OBROTY_MIN )
																							{
																								//Wy³¹czam miganie led infry gdy¿ ustawianie obrotów i infry wygl¹daj¹ tak samo.
																								if(power_value > 0)led_infra_state(1);
																								else led_infra_state(0);

																								drum_speed_value--;
																								display_timer = DISPLAY_TIMER;
																								drum_speed_selection = true;
																								infra_selection = false;
																								direction_selection = false;

																							}

																					}


																					/* Wybieranie kierunku obrotow */

																						//Klient chce zmieniac kierunek obrotów w trakcie masa¿u. Mam taki pomys³ ¿eby zanegowac cal¹ tablice obrotow gdy bedzie zmiana zeby zachowac ciaglosc.

																					if(up_button_state() == true	/*&&	(infra_selection == false)	&&	(drum_speed_selection == false)*/)
																					{

																						if(main_program == 1)
																						{
																							//Je¿eli wciskaj¹c lewy przycisk kierunku 'L' w tablicy bêdzie 'P' to odwracamy ca³¹ tablicê. W przeciwnym razie nie zmieniamy nic i wyœwietlamy tylko informacjê o kierunku.
																						 	if(massage_pr1[massage_program_number][POSITION_OF_MASSAGE_TURNING_DIRECTION] == 'P')
																						 	{

																									for(int iterator = 0 ; iterator < NUMBER_OF_EXERCISES_PR1 ; iterator++)
																									{

																											if(massage_pr1[iterator][POSITION_OF_MASSAGE_TURNING_DIRECTION] == 'L')massage_pr1[iterator][POSITION_OF_MASSAGE_TURNING_DIRECTION] = 'P';
																											else massage_pr1[iterator][POSITION_OF_MASSAGE_TURNING_DIRECTION] = 'L';

																									}

																						 	}
																						 	stoper = massage_pr1[massage_program_number][POSITION_OF_MASSAGE_TIME]; //Reset stopera w momencie wyboru kierunku. Podczas u¿ytkowania mo¿na zmieniæ kierunek, przy zmianie kierunku podczas dzia³ania urz¹dzenia timer powinien startowaæ od pocz¹tku (¿eby nie traciæ czasu na dane æwiczenie)

																						}
																						else if(main_program == 2)
																						{
																						 	if(massage_pr2[massage_program_number][POSITION_OF_MASSAGE_TURNING_DIRECTION] == 'P')
																							{

																									for(int iterator = 0 ; iterator < NUMBER_OF_EXERCISES_PR2 ; iterator++)
																									{

																											if(massage_pr2[iterator][POSITION_OF_MASSAGE_TURNING_DIRECTION] == 'L')massage_pr2[iterator][POSITION_OF_MASSAGE_TURNING_DIRECTION] = 'P';
																											else massage_pr2[iterator][POSITION_OF_MASSAGE_TURNING_DIRECTION] = 'L';

																									}

																							}
																						 	stoper = massage_pr2[massage_program_number][POSITION_OF_MASSAGE_TIME]; //Reset stopera w momencie wyboru kierunku. Podczas u¿ytkowania mo¿na zmieniæ kierunek, przy zmianie kierunku podczas dzia³ania urz¹dzenia timer powinien startowaæ od pocz¹tku (¿eby nie traciæ czasu na dane æwiczenie)

																						}
																						 	//Wy³¹czam miganie led infry
																						 	if(power_value > 0)led_infra_state(1);
																						 	else led_infra_state(0);

																							direction_selection = true;
																							infra_selection = false;
																							drum_speed_selection = false;
																							display_timer = DISPLAY_TIMER;

																					}


																					if(down_button_state() == true	/*&&	(infra_selection == false)	&&	(drum_speed_selection == false)*/)
																					{

																						if(main_program == 1)
																						{

																							//Warunek odwrotny wobec analogicznego wy¿ej
																							if(massage_pr1[massage_program_number][POSITION_OF_MASSAGE_TURNING_DIRECTION] == 'L')
																							{

																									for(int iterator = 0 ; iterator < NUMBER_OF_EXERCISES_PR1 ; iterator++)
																									{

																											if(massage_pr1[iterator][POSITION_OF_MASSAGE_TURNING_DIRECTION] == 'L')massage_pr1[iterator][POSITION_OF_MASSAGE_TURNING_DIRECTION] = 'P';
																											else massage_pr1[iterator][POSITION_OF_MASSAGE_TURNING_DIRECTION] = 'L';

																									}

																							}

																						stoper = massage_pr1[massage_program_number][POSITION_OF_MASSAGE_TIME]; //Reset stopera w momencie wyboru kierunku. Podczas u¿ytkowania mo¿na zmieniæ kierunek, przy zmianie kierunku podczas dzia³ania urz¹dzenia timer powinien startowaæ od pocz¹tku (¿eby nie traciæ czasu na dane æwiczenie)

																						}
																						else if(main_program == 2)
																						{

																							//Warunek odwrotny wobec analogicznego wy¿ej
																							if(massage_pr2[massage_program_number][POSITION_OF_MASSAGE_TURNING_DIRECTION] == 'L')
																							{

																									for(int iterator = 0 ; iterator < NUMBER_OF_EXERCISES_PR2 ; iterator++)
																									{

																											if(massage_pr2[iterator][POSITION_OF_MASSAGE_TURNING_DIRECTION] == 'L')massage_pr2[iterator][POSITION_OF_MASSAGE_TURNING_DIRECTION] = 'P';
																											else massage_pr2[iterator][POSITION_OF_MASSAGE_TURNING_DIRECTION] = 'L';

																									}

																							}

																							stoper = massage_pr2[massage_program_number][POSITION_OF_MASSAGE_TIME]; //Reset stopera w momencie wyboru kierunku. Podczas u¿ytkowania mo¿na zmieniæ kierunek, przy zmianie kierunku podczas dzia³ania urz¹dzenia timer powinien startowaæ od pocz¹tku (¿eby nie traciæ czasu na dane æwiczenie)

																						}
																							//Wy³¹czam miganie led infry
																							if(power_value > 0)led_infra_state(1);
																							else led_infra_state(0);

																							direction_selection = true;
																							infra_selection = false;
																							drum_speed_selection = false;
																							display_timer = DISPLAY_TIMER;	//	3000 ms czasu / 5ms przerwan

																					}


																					/* Prze³¹czanie kolagenu */

																					if(collagen_button_state() == true)
																					{

																						collagen_value ^= 1; //XOR na sygnale collagenu (Toggle)
																						//Ustawienia collagen led
																						if(collagen_value == 0)led_collagen_state(0);
																						else led_collagen_state(1);

																					}



																					/* Wyswietlanie czasu poszczegolnych masazów (z przerwa na obroty) */

																					if(display_timer == 0)
																					{
																							put_on_display((stoper/600), ((stoper/60)%10), 1, ((stoper%60)/10), ((stoper%60)%10) );		//Wyswietlanie w minutach
																							infra_selection = false;
																							drum_speed_selection = false;
																							direction_selection = false;

																							if(power_value > 0)led_infra_state(1);
																							else led_infra_state(0);

																					}


																					/* Wyœwietlanie dodatkowych funkcji */

																					else if	((display_timer > 0)	&&	infra_selection == true)
																					{
#ifndef INFRA_DISPLAY_PROGRESS_BAR
																							if(power_value > 0)put_on_display(' ', power_value/10, 0, power_value%10, 0);
																							else
																							{
																								put_on_display(' ', 'O', 0, 'F', 'F');
																							}
#endif
#ifdef INFRA_DISPLAY_PROGRESS_BAR
																							if(power_value == 0)put_on_display(' ', 'O', 0, 'F', 'F');
																							else if(power_value > 0 && power_value <= 3)put_on_display(33, ' ', 0, power_value%10, 0);
																							else if(power_value > 3 && power_value <= 7)put_on_display(66, ' ', 0, power_value%10, 0);
																							else if(power_value > 7 && power_value < 10)put_on_display(100, ' ', 0, power_value%10, 0);
																							else if(power_value == 10)					put_on_display(100, power_value/10, 0, power_value%10, 0);
#endif
																					}

																					else if	((display_timer > 0)	&&	drum_speed_selection == true)
																					{
#ifndef ROTATION_SPEED_DISPLAY_PROGRESS_BAR
																							put_on_display(' ', drum_speed_value/10, 0, drum_speed_value%10, 0);
#endif
#ifdef	ROTATION_SPEED_DISPLAY_PROGRESS_BAR
																							if(drum_speed_value == 0)put_on_display(' ', ' ', 0, ' ', 0);
																							else if(drum_speed_value > 0 && drum_speed_value <= 3)put_on_display(33, ' ', 0, drum_speed_value%10, 0);
																							else if(drum_speed_value > 3 && drum_speed_value <= 7)put_on_display(66, ' ', 0, drum_speed_value%10, 0);
																							else if(drum_speed_value > 7 && drum_speed_value < 10)put_on_display(100, ' ', 0, drum_speed_value%10, 0);
																							else if(drum_speed_value == 10)					put_on_display(100, drum_speed_value/10, 0, drum_speed_value%10, 0);
#endif
																					}

																					else if	((display_timer > 0)	&&	direction_selection == true)
																					{

																						if(main_program == 1)
																						{

#ifndef ROTATION_DIRECTION_ANIMATION
																							put_on_display(' ', ' ', 0, ' ', massage_pr1[massage_program_number][POSITION_OF_MASSAGE_TURNING_DIRECTION]);
#endif
#ifdef ROTATION_DIRECTION_ANIMATION
																							if(massage_pr1[massage_program_number][POSITION_OF_MASSAGE_TURNING_DIRECTION] == 'P')
																							{
																								put_on_display('*', ' ', 0, ' ', massage_pr1[massage_program_number][POSITION_OF_MASSAGE_TURNING_DIRECTION]);
																							}
																							else
																							{
																								put_on_display('+', ' ', 0, ' ', massage_pr1[massage_program_number][POSITION_OF_MASSAGE_TURNING_DIRECTION]);
																							}

#endif
																						}
																						else if(main_program == 2)
																						{

#ifndef ROTATION_DIRECTION_ANIMATION
																							put_on_display(' ', ' ', 0, ' ', massage_pr2[massage_program_number][POSITION_OF_MASSAGE_TURNING_DIRECTION]);
#endif
#ifdef ROTATION_DIRECTION_ANIMATION
																							if(massage_pr2[massage_program_number][POSITION_OF_MASSAGE_TURNING_DIRECTION] == 'P')
																							{
																								put_on_display('*', ' ', 0, ' ', massage_pr2[massage_program_number][POSITION_OF_MASSAGE_TURNING_DIRECTION]);
																							}
																							else
																							{
																								put_on_display('+', ' ', 0, ' ', massage_pr2[massage_program_number][POSITION_OF_MASSAGE_TURNING_DIRECTION]);
																							}

#endif

																						}

																					}




																					/* Obsluga stopera */

																					if(main_program == 1)
																					{

																						if(stoper == 0)			//Koniec czasu
																						{
																							if(pause == false)//Dodac warunek odnosnie ostatniego masazu? Sprawdzic jak to dziala w ogole?
																							{

																								//Jezeli ostatnia sesja sie odbyla to wracamy do glownego menu (Nie wchodzimy do pauzy pomiêdzy masazami)
																								if(massage_program_number == NUMBER_OF_EXERCISES_PR1-1)	machine_stop = true;

																								//Przerwa miedzy masazami
																								roller_driver(0, power_value, collagen_value, massage_pr1[massage_program_number][POSITION_OF_MASSAGE_TURNING_DIRECTION], drum_speed_value);	//POSITION_OF_MASSAGE_TURNING_DIRECTION jest "ogólne", b³¹d w nazewnictwie na pocz¹tku.
																								stoper = PAUSE_BETWEEN_MASSAGES_TIME;
																								pause = true;	//Nastêpne to bêdzie pauza pomiêdzy masa¿ami
																							}
																							else
																							{
																								//Odpalamy sesje
																								roller_driver(1, power_value, collagen_value, massage_pr1[massage_program_number][POSITION_OF_MASSAGE_TURNING_DIRECTION], drum_speed_value);
																								massage_program_number++;
																								stoper = massage_pr1[massage_program_number][POSITION_OF_MASSAGE_TIME];
																								pause = false;	//Nastêpne to bêdzie kolejny masa¿
																							}

																							BUZZER_100ms_x3;
																						}

																					}

																					else if(main_program == 2)
																					{

																						if(stoper == 0)			//Koniec czasu
																						{
																							if(pause == false)//Dodac warunek odnosnie ostatniego masazu? Sprawdzic jak to dziala w ogole?
																							{

																								//Jezeli ostatnia sesja sie odbyla to wracamy do glownego menu (Nie wchodzimy do pauzy pomiêdzy masazami)
																								if(massage_program_number == NUMBER_OF_EXERCISES_PR2-1)	machine_stop = true;

																								//Przerwa miedzy masazami
																								roller_driver(0, power_value, collagen_value, massage_pr2[massage_program_number][POSITION_OF_MASSAGE_TURNING_DIRECTION], drum_speed_value);	//POSITION_OF_MASSAGE_TURNING_DIRECTION jest "ogólne", b³¹d w nazewnictwie na pocz¹tku.
																								stoper = PAUSE_BETWEEN_MASSAGES_TIME;
																								pause = true;	//Nastêpne to bêdzie pauza pomiêdzy masa¿ami
																							}
																							else
																							{
																								//Odpalamy sesje
																								roller_driver(1, power_value, collagen_value, massage_pr2[massage_program_number][POSITION_OF_MASSAGE_TURNING_DIRECTION], drum_speed_value);
																								massage_program_number++;
																								stoper = massage_pr2[massage_program_number][POSITION_OF_MASSAGE_TIME];
																								pause = false;	//Nastêpne to bêdzie kolejny masa¿
																							}

																							BUZZER_100ms_x3;
																						}

																					}



																					/* Warunek koñca */

																					if(main_program == 1)
																					{

																						if(massage_program_number > NUMBER_OF_EXERCISES_PR1-1	||	machine_stop == true)
																						{
																							go_to_main_loop = true;
																							BUZZER_100ms;
																							break;
																						}

																					}
																					else if(main_program == 2)
																					{

																						if(massage_program_number > NUMBER_OF_EXERCISES_PR2-1	||	machine_stop == true)
																						{
																							go_to_main_loop = true;
																							BUZZER_100ms;
																							break;
																						}

																					}

																					//Obs³uga pauzy i wy³¹czenia w pauzie
																					pause_and_on_off();



																			if(go_to_main_loop == true)break;
																			}

																			//Wylaczenie
																			led_on_off_state(0);
																			led_collagen_state(0);
																			led_infra_state(0);
																			roller_driver(0, 0, 0, 'L', 0);

																			HAL_TIM_Base_Stop_IT(&htim16);

#ifndef EEPROM_I2C

																			//Przywracanie domyslnych wartosci czasow i parametrow

																			power_value = 0;
																			collagen_value = 0;
																			drum_speed_value = DRUM_SPEED_DEFAULT_VALUE;

																			if(main_program == 1)
																			{
																				for(int iterator = 0 ; iterator < NUMBER_OF_EXERCISES_PR1 ; iterator++)
																				{

																						massage_pr1[iterator][POSITION_OF_MASSAGE_TIME] = massage_template_pr1[iterator][POSITION_OF_MASSAGE_TIME];

																				}
																			}
																			else if(main_program == 2)
																			{
																				for(int iterator = 0 ; iterator < NUMBER_OF_EXERCISES_PR3 ; iterator++)
																				{

																						massage_pr2[iterator][POSITION_OF_MASSAGE_TIME] = massage_template_pr2[iterator][POSITION_OF_MASSAGE_TIME];

																				}
																			}

#endif
#ifdef EEPROM_I2C

																			/* Zapisywanie ustawien cwiczen do pamieci */

																			//Zrezygnowano z tej opcji. Porzucam na ten moment development w tym miejscu.

																			//Sprawdzenie czy to co juz jest odczytane z pamieci jest tym samym co zostalo ustawione

//																			for(uint8_t mem = 0; mem < MEM_MAX_SIZE; mem++)
//																			{
//																				for(uint8_t k = 0; k < 2; k++)
//																				{
//
//																					 //massage_pr1_from_eeprom[m][POSITION_OF_MASSAGE_TIME] = eeprom_read(PR1_MEMORY_OFFSET + m);
//
//																					if(massage_pr1[mem][k] != massage_pr1_from_eeprom[mem][k])
//																					{
//
//																					}
//
//																				}
//																			}
//
//																			//Czasy
//																			for(uint8_t mem = 0; mem < MEM_MAX_SIZE; mem++)
//																			{
//
//																				if(main_program == 1)eeprom_write((PR1_MEMORY_OFFSET + mem), massage_pr1[mem][POSITION_OF_MASSAGE_TIME]);
//																				if(main_program == 3)eeprom_write((PR3_MEMORY_OFFSET + mem), massage_pr3[mem][POSITION_OF_MASSAGE_TIME]);
//
//																			}


#endif

																			massage_program_number = 0;

																			machine_stop = false;
																			stoper = 0;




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


					//PR 3	todo
					if(main_program == 3	&&	on_off_button_state() == true)
					{

					//Odliczamy 3 sekundy ¿eby wejsc do ustawienia pamieci

						while(1)
						{

							//Wybieramy slot pamiêci
							put_on_display('P', ' ', 0,  (memory_slot+1)/10, (memory_slot+1)%10);
							if (plus_button_state() == true && memory_slot < MEM_SLOT_MAX-1)memory_slot++;
							if (minus_button_state() == true && memory_slot > 0)memory_slot--;


							//Je¿eli przytrzymamy przez 3 sekundy to wejdziemy w mozliwosc ustawiania pamieci. Wykorzystam tutaj zaimplementowany machine_stop i od razu go wyzeruje
							if(machine_stop == true)
							{
							set_memory();
							machine_stop = false; //resetujemy statement
							}

							//Wchodzimy dalej
							if(on_off_button_state() == true)
							{
								while(1)
								{

										//Wchodzimy dalej
										if(on_off_button_state() == true)
										{

																//Ustawiamy czasy masazy, potwierdzane on/off
																while(1)
																{


																		//Start masazu gdy osi¹gniemy iloœc zadanych wczeœniej sesji
																		if(massage_program_number == number_of_exercises_pr3)
																		{
																		if(1)	//Artefakt po skopiowaniu ca³oœci z PR1 -> Jak bedzie dzia³ac to sie skasuje
																		{
																			display_timer = 0;	//Kasujemy timer wyœwietlacza aby go zresetowac

																			massage_program_number = 0;	//Startujemy od poczatku

																			//Wartoœc domyslna predkosci bebna
																			drum_speed_value = DRUM_SPEED_DEFAULT_VALUE;

																			//Start przerwañ u¿ywanych w stoperze
																			HAL_TIM_Base_Start_IT(&htim16);

																			//Wstêpnie ustawic stoper
																			stoper = massage_pr2[massage_program_number][POSITION_OF_MASSAGE_TIME];

																			//Po pierwszym masazu bedzie break
																			pause = false;

																			//Start masazu
																			roller_driver(1, power_value, collagen_value, massage_pr2[massage_program_number][POSITION_OF_MASSAGE_TURNING_DIRECTION], drum_speed_value);

																			//Resetujemy warunek wy³¹czenia
																			machine_stop = false;

																				while(1)
																				{

																					if(pause == true)roller_driver(0, power_value, collagen_value, massage_pr2[massage_program_number][POSITION_OF_MASSAGE_TURNING_DIRECTION], drum_speed_value);			//Gdy aktywna pauza pomiêdzy masa¿ami wy³aczmay beben

																					//Aktualizacja parametrów co obrót pêtli (oprócz pracy bêbna).
																					roller_driver(2, power_value, collagen_value, massage_pr2[massage_program_number][POSITION_OF_MASSAGE_TURNING_DIRECTION], drum_speed_value);


																						led_on_off_state(1);


																						/* Regulacja infry w trakcie masa¿u	-	Za³¹czanie */

																						if(infra_button_state() == true)
																						{

																							if(infra_selection	&&	( power_value <= INFRA_MAX ))
																							{
																									power_value++;
																									if(power_value > INFRA_MAX)power_value = 0;
																									display_timer = DISPLAY_TIMER;

																							}

																						led_infra_state(BLINK);
																						infra_selection = true;
																						drum_speed_selection = false;
																						direction_selection = false;
																						display_timer = DISPLAY_TIMER;
																						}


																						/* Regulacja obrotow w trakcie masa¿u */

																							//Kasujê tutaj warunek infra_selection (zastêpuje zerem) aby nie wchodzic do regulacji infry z poziomu przycisku +/-. Regulacja infry bêdzie siê odbywac tylko przyciskiem "infra".

																						if(plus_button_state() == true)
																						{

																								if(/*infra_selection*/0	&&	( power_value < INFRA_MAX )) // <- kasowanie pierwszego warunku aby ju¿ tu nie wejœc. Ten if to deadcode, zostawiam go na przysz³oœc.
																								{
																									power_value++;
																									display_timer = DISPLAY_TIMER;
																								}
																								//

																								else if(drum_speed_value < OBROTY_MAX )
																								{
																									//Wy³¹czam miganie led infry gdy¿ ustawianie obrotów i infry wygl¹daj¹ tak samo.
																									if(power_value > 0)led_infra_state(1);
																									else led_infra_state(0);

																									drum_speed_value++;
																									display_timer = DISPLAY_TIMER;
																									drum_speed_selection = true;
																									infra_selection = false;
																									direction_selection = false;

																								}


																						}


																						if(minus_button_state() == true)
																						{

																								if(/*infra_selection*/0	&&	( power_value > INFRA_MIN )) // <- kasowanie pierwszego warunku aby ju¿ tu nie wejœc. Ten if to deadcode, zostawiam go na przysz³oœc.
																								{
																									power_value--;
																									display_timer = DISPLAY_TIMER;	//	3000 ms czasu / 5ms przerwan
																								}
																								//

																								else if( drum_speed_value > OBROTY_MIN )
																								{
																									//Wy³¹czam miganie led infry gdy¿ ustawianie obrotów i infry wygl¹daj¹ tak samo.
																									if(power_value > 0)led_infra_state(1);
																									else led_infra_state(0);

																									drum_speed_value--;
																									display_timer = DISPLAY_TIMER;
																									drum_speed_selection = true;
																									infra_selection = false;
																									direction_selection = false;

																								}

																						}


																						/* Wybieranie kierunku obrotow */

																							//Klient chce zmieniac kierunek obrotów w trakcie masa¿u. Mam taki pomys³ ¿eby zanegowac cal¹ tablice obrotow gdy bedzie zmiana zeby zachowac ciaglosc.

																						if(up_button_state() == true	/*&&	(infra_selection == false)	&&	(drum_speed_selection == false)*/)
																						{
																								//Je¿eli wciskaj¹c lewy przycisk kierunku 'L' w tablicy bêdzie 'P' to odwracamy ca³¹ tablicê. W przeciwnym razie nie zmieniamy nic i wyœwietlamy tylko informacjê o kierunku.
																								if(massage_pr2[massage_program_number][POSITION_OF_MASSAGE_TURNING_DIRECTION] == 'P')
																								{

																										for(int iterator = 0 ; iterator < NUMBER_OF_EXERCISES_PR2 ; iterator++)
																										{

																												if(massage_pr2[iterator][POSITION_OF_MASSAGE_TURNING_DIRECTION] == 'L')massage_pr2[iterator][POSITION_OF_MASSAGE_TURNING_DIRECTION] = 'P';
																												else massage_pr2[iterator][POSITION_OF_MASSAGE_TURNING_DIRECTION] = 'L';

																										}

																								}

																								//Wy³¹czam miganie led infry
																								if(power_value > 0)led_infra_state(1);
																								else led_infra_state(0);

																								direction_selection = true;
																								infra_selection = false;
																								drum_speed_selection = false;
																								display_timer = DISPLAY_TIMER;

																						stoper = massage_pr2[massage_program_number][POSITION_OF_MASSAGE_TIME]; //Reset stopera w momencie wyboru kierunku. Podczas u¿ytkowania mo¿na zmieniæ kierunek, przy zmianie kierunku podczas dzia³ania urz¹dzenia timer powinien startowaæ od pocz¹tku (¿eby nie traciæ czasu na dane æwiczenie)


																						}


																						if(down_button_state() == true	/*&&	(infra_selection == false)	&&	(drum_speed_selection == false)*/)
																						{

																								//Warunek odwrotny wobec analogicznego wy¿ej
																								if(massage_pr2[massage_program_number][POSITION_OF_MASSAGE_TURNING_DIRECTION] == 'L')
																								{

																										for(int iterator = 0 ; iterator < NUMBER_OF_EXERCISES_PR2 ; iterator++)
																										{

																												if(massage_pr2[iterator][POSITION_OF_MASSAGE_TURNING_DIRECTION] == 'L')massage_pr2[iterator][POSITION_OF_MASSAGE_TURNING_DIRECTION] = 'P';
																												else massage_pr2[iterator][POSITION_OF_MASSAGE_TURNING_DIRECTION] = 'L';

																										}

																								}

																								//Wy³¹czam miganie led infry
																								if(power_value > 0)led_infra_state(1);
																								else led_infra_state(0);

																								direction_selection = true;
																								infra_selection = false;
																								drum_speed_selection = false;
																								display_timer = DISPLAY_TIMER;	//	3000 ms czasu / 5ms przerwan

																						stoper = massage_pr2[massage_program_number][POSITION_OF_MASSAGE_TIME]; //Reset stopera w momencie wyboru kierunku. Podczas u¿ytkowania mo¿na zmieniæ kierunek, przy zmianie kierunku podczas dzia³ania urz¹dzenia timer powinien startowaæ od pocz¹tku (¿eby nie traciæ czasu na dane æwiczenie)

																						}


																						/* Prze³¹czanie kolagenu */

																						if(collagen_button_state() == true)
																						{

																							collagen_value ^= 1; //XOR na sygnale collagenu (Toggle)
																							//Ustawienia collagen led
																							if(collagen_value == 0)led_collagen_state(0);
																							else led_collagen_state(1);

																						}



																						/* Wyswietlanie czasu poszczegolnych masazów (z przerwa na obroty) */

																						if(display_timer == 0)
																						{
																								put_on_display((stoper/600), ((stoper/60)%10), 1, ((stoper%60)/10), ((stoper%60)%10) );		//Wyswietlanie w minutach
																								infra_selection = false;
																								drum_speed_selection = false;
																								direction_selection = false;

																								if(power_value > 0)led_infra_state(1);
																								else led_infra_state(0);

																						}
																						//Wyœwietlanie dodatkowych funkcji
																						else if	((display_timer > 0)	&&	infra_selection == true)
																						{
	#ifndef INFRA_DISPLAY_PROGRESS_BAR
																								if(power_value > 0)put_on_display(' ', power_value/10, 0, power_value%10, 0);
																								else
																								{
																									put_on_display(' ', 'O', 0, 'F', 'F');
																								}
	#endif
	#ifdef INFRA_DISPLAY_PROGRESS_BAR
																								if(power_value == 0)put_on_display(' ', 'O', 0, 'F', 'F');
																								else if(power_value > 0 && power_value <= 3)put_on_display(33, ' ', 0, power_value%10, 0);
																								else if(power_value > 3 && power_value <= 7)put_on_display(66, ' ', 0, power_value%10, 0);
																								else if(power_value > 7 && power_value < 10)put_on_display(100, ' ', 0, power_value%10, 0);
																								else if(power_value == 10)					put_on_display(100, power_value/10, 0, power_value%10, 0);
	#endif
																						}

																						else if	((display_timer > 0)	&&	drum_speed_selection == true)
																						{
	#ifndef ROTATION_SPEED_DISPLAY_PROGRESS_BAR
																								put_on_display(' ', drum_speed_value/10, 0, drum_speed_value%10, 0);
	#endif
	#ifdef	ROTATION_SPEED_DISPLAY_PROGRESS_BAR
																								if(drum_speed_value == 0)put_on_display(' ', ' ', 0, ' ', 0);
																								else if(drum_speed_value > 0 && drum_speed_value <= 3)put_on_display(33, ' ', 0, drum_speed_value%10, 0);
																								else if(drum_speed_value > 3 && drum_speed_value <= 7)put_on_display(66, ' ', 0, drum_speed_value%10, 0);
																								else if(drum_speed_value > 7 && drum_speed_value < 10)put_on_display(100, ' ', 0, drum_speed_value%10, 0);
																								else if(drum_speed_value == 10)					put_on_display(100, drum_speed_value/10, 0, drum_speed_value%10, 0);
	#endif
																						}

																						else if	((display_timer > 0)	&&	direction_selection == true)
																						{



	#ifndef ROTATION_DIRECTION_ANIMATION
																								put_on_display(' ', ' ', 0, ' ', massage_pr2[massage_program_number][POSITION_OF_MASSAGE_TURNING_DIRECTION]);
	#endif
	#ifdef ROTATION_DIRECTION_ANIMATION
																								if(massage_pr2[massage_program_number][POSITION_OF_MASSAGE_TURNING_DIRECTION] == 'P')
																								{
																									put_on_display('*', ' ', 0, ' ', massage_pr2[massage_program_number][POSITION_OF_MASSAGE_TURNING_DIRECTION]);
																								}
																								else
																								{
																									put_on_display('+', ' ', 0, ' ', massage_pr2[massage_program_number][POSITION_OF_MASSAGE_TURNING_DIRECTION]);
																								}


	#endif

																						}





																						/* Obsluga stopera */

																						if(stoper == 0)			//Koniec czasu
																						{
																							if(pause == false)//Dodac warunek odnosnie ostatniego masazu? Sprawdzic jak to dziala w ogole?
																							{

																								//Jezeli ostatnia sesja sie odbyla to wracamy do glownego menu (Nie wchodzimy do pauzy pomiêdzy masazami)
																								if(massage_program_number == number_of_exercises_pr3-1)	machine_stop = true;

																								//Przerwa miedzy masazami
																								roller_driver(0, power_value, collagen_value, massage_pr2[massage_program_number][POSITION_OF_MASSAGE_TURNING_DIRECTION], drum_speed_value);	//POSITION_OF_MASSAGE_TURNING_DIRECTION jest "ogólne", b³¹d w nazewnictwie na pocz¹tku.
																								stoper = PAUSE_BETWEEN_MASSAGES_TIME;
																								pause = true;	//Nastêpne to bêdzie pauza pomiêdzy masa¿ami
																							}
																							else
																							{
																								//Odpalamy sesje
																								roller_driver(1, power_value, collagen_value, massage_pr2[massage_program_number][POSITION_OF_MASSAGE_TURNING_DIRECTION], drum_speed_value);
																								massage_program_number++;
																								stoper = massage_pr2[massage_program_number][POSITION_OF_MASSAGE_TIME];
																								pause = false;	//Nastêpne to bêdzie kolejny masa¿
																							}

																							BUZZER_100ms_x3;
																						}


																						//Warunek koñca

																						if(massage_program_number > number_of_exercises_pr3-1	||	machine_stop == true)
																						{
																							go_to_main_loop = true;
																							BUZZER_100ms;
																							break;
																						}

																						//Obs³uga pauzy i wy³¹czenia w pauzie
																						pause_and_on_off();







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
																				drum_speed_value = DRUM_SPEED_DEFAULT_VALUE;

																				for(int iterator = 0 ; iterator < NUMBER_OF_EXERCISES_PR2 ; iterator++)
																				{

																						massage_pr2[iterator][POSITION_OF_MASSAGE_TIME] = massage_template_pr2[iterator][POSITION_OF_MASSAGE_TIME];

																				}
																				massage_program_number = 0;

																				machine_stop = false;
																				stoper = 0;




																		}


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

					/* Zostawiam zakomentowany PR3 na przyszlosc */

//					//PR 3
//					if(main_program == 3	&&	on_off_button_state() == true)
//					{
//
//							while(1)
//							{
//									//Ustawiamy infrê
//									put_on_display(' ', power_value/10, 0,  power_value%10, 0);
//									led_infra_state(BLINK);
//
//									//Moc infry
//									if((plus_button_state() == true) && (power_value < 10))power_value++;
//									if((minus_button_state() == true)	&&	(power_value > 0))power_value--;
//
//									//Wchodzimy dalej
//									if(on_off_button_state() == true)
//									{
//
//											//Ustawienia infra led
//											if(power_value == 0)led_infra_state(0);
//											else led_infra_state(1);
//
//											while(1)
//											{
//
//													//Ustawiamy kolagen
//													led_collagen_state(BLINK);
//
//													//Moc kolagenu, ZAKOMENTOWANE gdyby w przyszlosci trzeba bylo zrobic regulowana moc kolagenu
//													//if((plus_button_state() == true) && (collagen_value < 10))collagen_value++;
//													//if((minus_button_state() == true)	&&	(collagen_value > 0))collagen_value--;
//													//put_on_display(' ', collagen_value/10, 0,  collagen_value%10, 0);
//
//													//Kolagen ON/OFF
//													if(plus_button_state() == true)		collagen_value = 1;
//													if(minus_button_state() == true)	collagen_value = 0;
//
//													if((bool)collagen_value == true) put_on_display(' ', ' ', 0, 'O', 'n');
//													else	put_on_display(' ', 'O', 0, 'F', 'F');
//
//
//
//													//Wchodzimy dalej
//													if(on_off_button_state() == true)
//													{
//
//															//Ustawienia collagen led
//															if(collagen_value == 0)led_collagen_state(0);
//															else led_collagen_state(1);
//
//
//
//
//
//																	//Start masazu
//																	//if(on_off_button_state() == true)
//																	if(true)
//																	{
//
//																		//massage_program_number = 0;	//Startujemy od poczatku
//
//																		//Start przerwañ u¿ywanych w stoperze
//																		HAL_TIM_Base_Start_IT(&htim16);
//
//																		//Wstêpnie ustawic stoper
//																		stoper = 30*60;	//30 minut
//
//																		//Ustawiamy on/off timer na 3 sekundy. Wyzerowanie tego timera wylacza masaz :), coœ a'la softwarowy watchdog
//																		//on_off_timer = 3000/5;
//
//																		//Resetujemy warunek wy³¹czenia
//																		machine_stop = false;
//
//																			while(1)
//																			{
//
//																					led_on_off_state(1);															//Zapalamy leda
//																					if(BUTTON_CHECK_ON_OFF == NOT_PRESSED)roller_driver(1, power_value, collagen_value, pr3_direction, drum_speed_value);		//Ustawiamy parametry falownika etc.
//
//
//
//
//
//
//																					//Regulacja infry oraz obrotów w czasie masazu
//
//																					if(plus_button_state() == true)
//																					{
//
//																							if(infra_selection	&&	( power_value < INFRA_MAX ))
//																							{
//
//																								power_value++;
//																								display_timer = DISPLAY_TIMER;
//
//																							}
//																							else if(drum_speed_value < OBROTY_MAX )
//																							{
//
//																								drum_speed_value++;
//																								display_timer = DISPLAY_TIMER;	//	3000 ms czasu / 5ms przerwan
//																								drum_speed_selection = true;
//
//																							}
//
//
//																					}
//
//
//																					if(minus_button_state() == true)
//																					{
//
//																							if(infra_selection	&&	( power_value > INFRA_MIN ))
//																							{
//
//																								power_value--;
//																								display_timer = DISPLAY_TIMER;	//	3000 ms czasu / 5ms przerwan
//
//																							}
//																							else if( drum_speed_value > OBROTY_MIN )
//																							{
//
//																								drum_speed_value--;
//																								display_timer = DISPLAY_TIMER;
//																								drum_speed_selection = true;
//
//																							}
//
//																					}
//
//
//
//
//
//
//																					//Regulacja infry w trakcie masa¿u	-	Za³¹czanie
//
//																					if(infra_button_state() == true)
//																					{
//
//																							led_infra_state(BLINK);
//																							infra_selection = true;
//																							direction_selection = false;
//																							drum_speed_selection = false;
//																							display_timer = DISPLAY_TIMER;
//
//																					}
//
//
//
//
//
//
//																					//Obs³uga display timer'a
//
//																					if(display_timer == 0)
//																					{
//
//																							put_on_display((stoper/600), ((stoper/60)%10), 1, ((stoper%60)/10), ((stoper%60)%10) );		//Wyswietlanie w minutach
//																							direction_selection = false;
//																							infra_selection = false;
//																							drum_speed_selection = false;
//
//																							if(power_value > 0)led_infra_state(1);
//																							else led_infra_state(0);
//
//																					}
//																					else if	((display_timer > 0)	&&	direction_selection == true)
//																					{
//
//																							put_on_display(' ', ' ', 0, ' ', pr3_direction);
//
//																					}
//
//																					else if	((display_timer > 0)	&&	infra_selection == true)
//																					{
//
//																							put_on_display(' ', power_value/10, 0, power_value%10, 0);
//
//																					}
//
//																					else if	((display_timer > 0)	&&	drum_speed_selection == true)
//																					{
//
//																							put_on_display(' ', drum_speed_value/10, 0, drum_speed_value%10, 0);
//
//																					}
///*
//*/
//
//
//
//
//																					//Wybieranie kierunku obrotow
//
//																					if(up_button_state() == true	&&	(infra_selection == false)	&&	(drum_speed_selection == false))
//																					{
//
//																							pr3_direction = 'L';
//																							direction_selection = true;
//																							infra_selection = false;
//																							drum_speed_selection = false;
//																							display_timer = DISPLAY_TIMER;
//
//																					}
//
//
//																					if(down_button_state() == true	&&	(infra_selection == false)	&&	(drum_speed_selection == false))
//																					{
//
//																							pr3_direction = 'P';
//																							direction_selection = true;
//																							infra_selection = false;
//																							drum_speed_selection = false;
//																							display_timer = DISPLAY_TIMER;	//	3000 ms czasu / 5ms przerwan
//
//																					}
//
//
//
//
//
//
//
//
//
//
//																					//Obsluga stopera, warunek koñca
//
//																					if(stoper == 0	||	machine_stop == true)
//																					{
//																						BUZZER_100ms;
//																						go_to_main_loop = true;
//																						break;
//
//																					}
//
//
//
//
//
//
//																					//Obs³uga pauzy i wy³¹czenia w pauzie, chyba dziala?
//																					pause_and_on_off();
//
//
//
//
//
//																			if(go_to_main_loop == true)break;
//																			}
//
//																			//Wylaczenie
//																			led_on_off_state(0);
//																			led_collagen_state(0);
//																			led_infra_state(0);
//																			roller_driver(0, 0, 0, 'L', 0);
//
//																			HAL_TIM_Base_Stop_IT(&htim16);
//
//																			//Przywracanie domyslnych wartosci czasow i parametrow
//
//																			power_value = 0;
//																			collagen_value = 0;
//																			drum_speed_value = 0;
//
//																			pr3_direction = 'L';
//
//																	}
//
//															//if(go_to_main_loop == true)break;
//															//}
//
//
//													}
//
//											if(go_to_main_loop == true)break;
//											}
//
//									}
//
//
//
//
//
//							if(go_to_main_loop == true)break;
//							}
//
//					}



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

  /** Initializes the RCC Oscillators according to the specified parameters
  * in the RCC_OscInitTypeDef structure.
  */
  RCC_OscInitStruct.OscillatorType = RCC_OSCILLATORTYPE_HSE;
  RCC_OscInitStruct.HSEState = RCC_HSE_ON;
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

	//Doda³em reset urz¹dzenia po wyst¹pieniu b³êdu. Nale¿aloby to zrobic lepiej i zapisywac do pamieci co sie wydarzylo.
	NVIC_SystemReset();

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
