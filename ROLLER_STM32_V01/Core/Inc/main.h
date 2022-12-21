/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file           : main.h
  * @brief          : Header for main.c file.
  *                   This file contains the common defines of the application.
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

/* Define to prevent recursive inclusion -------------------------------------*/
#ifndef __MAIN_H
#define __MAIN_H

#ifdef __cplusplus
extern "C" {
#endif

/* Includes ------------------------------------------------------------------*/
#include "stm32f0xx_hal.h"

/* Private includes ----------------------------------------------------------*/
/* USER CODE BEGIN Includes */

#include "display.h"
#include <stdbool.h>
#include "led.h"
//#include "user_rtc.h"

/* USER CODE END Includes */

/* Exported types ------------------------------------------------------------*/
/* USER CODE BEGIN ET */

/* USER CODE END ET */

/* Exported constants --------------------------------------------------------*/
/* USER CODE BEGIN EC */

/* USER CODE END EC */

/* Exported macro ------------------------------------------------------------*/
/* USER CODE BEGIN EM */

/* USER CODE END EM */

/* Exported functions prototypes ---------------------------------------------*/
void Error_Handler(void);

/* USER CODE BEGIN EFP */

/* USER CODE END EFP */

/* Private defines -----------------------------------------------------------*/
#define CY_3_Pin GPIO_PIN_13
#define CY_3_GPIO_Port GPIOC
#define RTC_SCL_Pin GPIO_PIN_14
#define RTC_SCL_GPIO_Port GPIOC
#define RTC_SDA_Pin GPIO_PIN_15
#define RTC_SDA_GPIO_Port GPIOC
#define SEG_C_Pin GPIO_PIN_0
#define SEG_C_GPIO_Port GPIOA
#define SEG_DOT_Pin GPIO_PIN_1
#define SEG_DOT_GPIO_Port GPIOA
#define BUZZ_Pin GPIO_PIN_2
#define BUZZ_GPIO_Port GPIOA
#define LED3_Pin GPIO_PIN_3
#define LED3_GPIO_Port GPIOA
#define LED2_Pin GPIO_PIN_4
#define LED2_GPIO_Port GPIOA
#define LED1_Pin GPIO_PIN_5
#define LED1_GPIO_Port GPIOA
#define BUTTON_COLLAGEN_Pin GPIO_PIN_6
#define BUTTON_COLLAGEN_GPIO_Port GPIOA
#define BUTTON_INFRA_Pin GPIO_PIN_7
#define BUTTON_INFRA_GPIO_Port GPIOA
#define BUTTON_MINUS_Pin GPIO_PIN_0
#define BUTTON_MINUS_GPIO_Port GPIOB
#define BUTTON_UP_Pin GPIO_PIN_1
#define BUTTON_UP_GPIO_Port GPIOB
#define BUTTON_PLUS_Pin GPIO_PIN_2
#define BUTTON_PLUS_GPIO_Port GPIOB
#define BUTTON_DOWN_Pin GPIO_PIN_10
#define BUTTON_DOWN_GPIO_Port GPIOB
#define BUTTON_ON_OFF_Pin GPIO_PIN_11
#define BUTTON_ON_OFF_GPIO_Port GPIOB
#define TP_PB12_Pin GPIO_PIN_12
#define TP_PB12_GPIO_Port GPIOB
#define TP_PB13_Pin GPIO_PIN_13
#define TP_PB13_GPIO_Port GPIOB
#define TP_PB14_Pin GPIO_PIN_14
#define TP_PB14_GPIO_Port GPIOB
#define TP_PB15_Pin GPIO_PIN_15
#define TP_PB15_GPIO_Port GPIOB
#define ON_OFF_OUT_Pin GPIO_PIN_8
#define ON_OFF_OUT_GPIO_Port GPIOA
#define KIER_OUT_Pin GPIO_PIN_9
#define KIER_OUT_GPIO_Port GPIOA
#define INFRA_OUT_Pin GPIO_PIN_11
#define INFRA_OUT_GPIO_Port GPIOA
#define COLLAGEN_OUT_Pin GPIO_PIN_12
#define COLLAGEN_OUT_GPIO_Port GPIOA
#define COLON_Pin GPIO_PIN_6
#define COLON_GPIO_Port GPIOF
#define SEG_B_Pin GPIO_PIN_7
#define SEG_B_GPIO_Port GPIOF
#define CY_2_Pin GPIO_PIN_15
#define CY_2_GPIO_Port GPIOA
#define SEG_F_Pin GPIO_PIN_3
#define SEG_F_GPIO_Port GPIOB
#define SEG_A_Pin GPIO_PIN_4
#define SEG_A_GPIO_Port GPIOB
#define CY_1_Pin GPIO_PIN_5
#define CY_1_GPIO_Port GPIOB
#define CY_4_Pin GPIO_PIN_6
#define CY_4_GPIO_Port GPIOB
#define SEG_E_Pin GPIO_PIN_7
#define SEG_E_GPIO_Port GPIOB
#define SEG_D_Pin GPIO_PIN_8
#define SEG_D_GPIO_Port GPIOB
#define SEG_G_Pin GPIO_PIN_9
#define SEG_G_GPIO_Port GPIOB
/* USER CODE BEGIN Private defines */

#define OK 1
#define NO 0

/*
 *
 * DEFINICJE PONI¯EJ
 *
 */

//HardFault_IRQn jest opisany w pliku stm32f030x6.h

/* DISPLAY TYPE */

/* Definicja u¿ytego wyœwietlacza (Nale¿y ustawic tylko jeden) */

//AF-05643FS-B 14-pin
//#define AF05643FSB

//Lucky Light KW4-566AVB 12-pin
#define KW4566AVB

/* =================================================================================================================================================================================== */


/* CLOCK */

/* Je¿eli zdefiniujemy zegar to rollmasaz bedzie wyswietlal godzine z zewnetrznego rtc, w przeciwnym wypadku bedzie sie swiecic demo*/

#define CLOCK

/* =================================================================================================================================================================================== */


/* INFRA_DISPLAY_PROGRESS_BAR */

/* Je¿eli zdefiniujemy INFRA_DISPLAY_PROGRESS_BAR to bêdzie nam pokazywac "pasek postêpu" na 1 pozycji wyœwietlacza podczas regulacji infry */

//#define INFRA_DISPLAY_PROGRESS_BAR

/* =================================================================================================================================================================================== */


/* ROTATION_SPEED_DISPLAY_PROGRESS_BAR */

/* Je¿eli zdefiniujemy ROTATION_SPEED_DISPLAY_PROGRESS_BAR to bêdzie nam pokazywac "pasek postêpu" na 1 pozycji wyœwietlacza podczas regulacji predkosci */

//#define ROTATION_SPEED_DISPLAY_PROGRESS_BAR

/* =================================================================================================================================================================================== */


/* ROTATION_DIRECTION_ANIMATION */

/* Je¿eli zdefiniujemy ROTATION_DIRECTION_ANIMATION to bêdzie nam pokazywac animowany kierunek obrotów na 1 pozycji wyœwietlacza podczas wyborru kierunku */

#define ROTATION_DIRECTION_ANIMATION

/* =================================================================================================================================================================================== */


/* Definicja obslugi eeprom EEPROM_I2C. Zbyt namiesza³em w kodzie ¿eby da³o siê odkrêcic mozliwosc niezapisywania. Musi zostac.*/

/* EEPROM */


#define EEPROM_I2C

/* =================================================================================================================================================================================== */


/* BUZZER ON */

/* Uruchomienie buzzera. Mo¿na to wy³¹czyc np. w trakcie developmentu */

#define BUZZER_ON

/* =================================================================================================================================================================================== */


/* EEPROM RESET */

/* Wgrywanie do pamieci wartosci domyslnych */

//#define EEPROM_RESET

/* =================================================================================================================================================================================== */

/* EEPROM READ */

/* Wczytanie pamieci do zmiennej */

//#define EEPROM_READ

/* =================================================================================================================================================================================== */

/* CHECK ERROR ON BEGINNING */

/* Sprawdzanie czy byl zapisany blad */

//#define ERROR_CHECK

/* =================================================================================================================================================================================== */

/* CHECK ERROR ON BEGINNING */

/* Wypelnianie zerami pamieci odpowiedzialnej za pomiar motogodzin */

//#define MOTORHOUR_EEPROM_CLEAN

/* =================================================================================================================================================================================== */

/* STEROWANIE KOMPILACJ¥ */

/* VERSION_1 - 17 cwiczeñ, VERSION_2 - 16 cwiczeñ */

//#define VERSION_1
#define VERSION_2

#ifdef VERSION_1 //Zabezpieczenie
#undef VERSION_2
#endif
#ifdef VERSION_2
#undef VERSION_1
#endif

/* =================================================================================================================================================================================== */


/*
 *
 * DEFINICJE POWY¯EJ
 *
 */

#define TIME_SETTING_TIMEOUT (10000/5)

//Ile programow?
#define NUMBER_OF_PROGRAMS 7


//Obsluga przez display handler
#define BUZZ_ON		HAL_GPIO_WritePin(BUZZ_GPIO_Port, BUZZ_Pin, 1);
#define BUZZ_OFF 	HAL_GPIO_WritePin(BUZZ_GPIO_Port, BUZZ_Pin, 0);

#define BUZZER_100ms	buzzer_timer = (100/5)	// 100ms buzzera podzielone przez 5ms przerwañ timera
#define	BUZZER_100ms_x2	buzzer_timer = (300/5)	//2x buzz
#define	BUZZER_100ms_x3	buzzer_timer = (500/5)	//3x buzz

//DEMO

#define DEMO_TAB_MAX 16


//volatile wszêdzie dodac

#define MEM_SLOT_MAX 10



//Global vars to handle display

#define DISPLAY_TIMER (3000/5)	//Definicja czasu obs³ugi przycisku przez wyœwietlacz. Np. naciskamy na infrê w trakcie masa¿u i informacje widzimy przez 3 sekundy (3000ms na przerwanie co 5ms).

uint8_t disp_0;
uint8_t disp_1;
uint8_t disp_2;
uint8_t disp_3;
bool colon_var;
bool global_demo;

uint16_t display_timer;
uint16_t buzzer_timer;

uint16_t stoper;		//masaz stoper
uint16_t on_off_timer;	//timer





uint8_t infra_blink;
uint8_t collagen_blink;
uint8_t on_off_blink;

//pause

bool pause;

//PR2 massages count

uint8_t pr2_massages_count;

//nothing

bool go_to_main_loop;
bool machine_stop;

//Global vars from main.c

uint8_t power_value;
uint8_t collagen_value;
uint8_t drum_speed_value;
uint8_t massage_program_number;

//RTC

typedef struct rtc_time_struct
{

	uint8_t hours;
	uint8_t minutes;

}rtc_time_t;

/* USER CODE END Private defines */

#ifdef __cplusplus
}
#endif

#endif /* __MAIN_H */

/************************ (C) COPYRIGHT STMicroelectronics *****END OF FILE****/
