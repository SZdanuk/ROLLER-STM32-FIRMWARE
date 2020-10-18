/**
  ******************************************************************************
  * File Name          : TIM.c
  * Description        : This file provides code for the configuration
  *                      of the TIM instances.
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

/* Includes ------------------------------------------------------------------*/
#include "tim.h"

/* USER CODE BEGIN 0 */
#include "main.h"
#include "display.h"
#include "led.h"
#include "buttons.h"
#include "machine_driver.h"

//TIM16 -> pomiar czasu 1s
//Tim17 -> pomiar czasu 5ms dla wyœwietlaczy, ledów, buzzera etc.

//Przerwania z Timer'a
void HAL_TIM_PeriodElapsedCallback(TIM_HandleTypeDef *htim)
{

	if(htim -> Instance == TIM17)
	{


			//Display handler

			disp_level_type_t disp_trig_values;
			static uint8_t i = 0;
			disp_trig_values.digit = 0;
			disp_trig_values.value = 1;


			if(i == 0)	display(disp_trig_values, 0, disp_0);
			if(i == 1)	display(disp_trig_values, 1, disp_1);
			if(i == 2)	display(disp_trig_values, 2, disp_2);
			if(i == 3)	display(disp_trig_values, 3, disp_3);

			i++;

			if(i > 3) i = 0;


			if(colon_var == true)COLON_ON;
			else
			{
			COLON_OFF;
			}

			//End display handler

			//LED handler

			#define	LED_INTERRUPT_ITERATIONS 50

			static uint8_t i_led_1 = 0;

			if(infra_blink == true)
			{

				if(i_led_1 > LED_INTERRUPT_ITERATIONS)
				{
					LED_INFRA_BLINK;
					i_led_1 = 0;
				}
				i_led_1++;
			}

			static uint8_t i_led_2 = 0;

			if(collagen_blink == true)
			{

				if(i_led_2 > LED_INTERRUPT_ITERATIONS)
				{
					LED_COLLAGEN_BLINK;
					i_led_2 = 0;
				}
				i_led_2++;
			}

			static uint8_t i_led_3 = 0;

			if(on_off_blink == true)
			{

				if(i_led_3 > LED_INTERRUPT_ITERATIONS)
				{
					LED_ON_OFF_BLINK;
					i_led_3 = 0;
				}
				i_led_3++;
			}


			//End LED handler


			//Display Timer handler


			if(display_timer > 0)
			{

				display_timer--;

			}
			if(display_timer == 1)
			{
				BUZZER_100ms;	//testowo, tu¿ przed wyzeorowanie display timera odpalamy buzzera
			}



			//End Display Timer handler


			//Buzzer handler


			if(buzzer_timer > 0)
			{

					if( ( (buzzer_timer * 5)/100 % 2 ) == 0)	// Pomno¿one przez 5 bo co tyle ms wystêpuje przerwanie
					{

							BUZZ_ON;	//Po podzieleniu uzyskujemy dzia³anie buzzera co 100ms z 100ms przerwy :)

					}
					else
					{

							BUZZ_OFF;

					}


					buzzer_timer--;

			}
			else
			{

					BUZZ_OFF;

			}

			//End of buzzer handler

			//Demo handler

			static uint8_t demo_iterator = 100;

			demo_iterator--;
			if( demo_iterator == 0 )
			{
				demo();
				demo_iterator = 100;
			}

			//End of demo handler

			//Universal timer handler

			if(BUTTON_CHECK_ON_OFF == PRESSED)
			{

				on_off_timer++;

					if(on_off_timer >= ON_OFF_TIMER)
					{

							machine_stop = true;

					}

			}
			else on_off_timer = 0;


			//End of univ. timer handler
	}


	if(htim -> Instance == TIM16)
	{

		if(stoper > 0)stoper--;

	}

}
/* USER CODE END 0 */

TIM_HandleTypeDef htim16;
TIM_HandleTypeDef htim17;

/* TIM16 init function */
void MX_TIM16_Init(void)
{

  htim16.Instance = TIM16;
  htim16.Init.Prescaler = 16000;
  htim16.Init.CounterMode = TIM_COUNTERMODE_UP;
  htim16.Init.Period = 20;
  htim16.Init.ClockDivision = TIM_CLOCKDIVISION_DIV1;
  htim16.Init.RepetitionCounter = 0;
  htim16.Init.AutoReloadPreload = TIM_AUTORELOAD_PRELOAD_DISABLE;
  if (HAL_TIM_Base_Init(&htim16) != HAL_OK)
  {
    Error_Handler();
  }

}
/* TIM17 init function */
void MX_TIM17_Init(void)
{

  htim17.Instance = TIM17;
  htim17.Init.Prescaler = 16;
  htim17.Init.CounterMode = TIM_COUNTERMODE_UP;
  htim17.Init.Period = 5000;
  htim17.Init.ClockDivision = TIM_CLOCKDIVISION_DIV1;
  htim17.Init.RepetitionCounter = 0;
  htim17.Init.AutoReloadPreload = TIM_AUTORELOAD_PRELOAD_DISABLE;
  if (HAL_TIM_Base_Init(&htim17) != HAL_OK)
  {
    Error_Handler();
  }

}

void HAL_TIM_Base_MspInit(TIM_HandleTypeDef* tim_baseHandle)
{

  if(tim_baseHandle->Instance==TIM16)
  {
  /* USER CODE BEGIN TIM16_MspInit 0 */

  /* USER CODE END TIM16_MspInit 0 */
    /* TIM16 clock enable */
    __HAL_RCC_TIM16_CLK_ENABLE();

    /* TIM16 interrupt Init */
    HAL_NVIC_SetPriority(TIM16_IRQn, 2, 0);
    HAL_NVIC_EnableIRQ(TIM16_IRQn);
  /* USER CODE BEGIN TIM16_MspInit 1 */

  /* USER CODE END TIM16_MspInit 1 */
  }
  else if(tim_baseHandle->Instance==TIM17)
  {
  /* USER CODE BEGIN TIM17_MspInit 0 */

  /* USER CODE END TIM17_MspInit 0 */
    /* TIM17 clock enable */
    __HAL_RCC_TIM17_CLK_ENABLE();

    /* TIM17 interrupt Init */
    HAL_NVIC_SetPriority(TIM17_IRQn, 1, 0);
    HAL_NVIC_EnableIRQ(TIM17_IRQn);
  /* USER CODE BEGIN TIM17_MspInit 1 */

  /* USER CODE END TIM17_MspInit 1 */
  }
}

void HAL_TIM_Base_MspDeInit(TIM_HandleTypeDef* tim_baseHandle)
{

  if(tim_baseHandle->Instance==TIM16)
  {
  /* USER CODE BEGIN TIM16_MspDeInit 0 */

  /* USER CODE END TIM16_MspDeInit 0 */
    /* Peripheral clock disable */
    __HAL_RCC_TIM16_CLK_DISABLE();

    /* TIM16 interrupt Deinit */
    HAL_NVIC_DisableIRQ(TIM16_IRQn);
  /* USER CODE BEGIN TIM16_MspDeInit 1 */

  /* USER CODE END TIM16_MspDeInit 1 */
  }
  else if(tim_baseHandle->Instance==TIM17)
  {
  /* USER CODE BEGIN TIM17_MspDeInit 0 */

  /* USER CODE END TIM17_MspDeInit 0 */
    /* Peripheral clock disable */
    __HAL_RCC_TIM17_CLK_DISABLE();

    /* TIM17 interrupt Deinit */
    HAL_NVIC_DisableIRQ(TIM17_IRQn);
  /* USER CODE BEGIN TIM17_MspDeInit 1 */

  /* USER CODE END TIM17_MspDeInit 1 */
  }
}

/* USER CODE BEGIN 1 */

/* USER CODE END 1 */

/************************ (C) COPYRIGHT STMicroelectronics *****END OF FILE****/
