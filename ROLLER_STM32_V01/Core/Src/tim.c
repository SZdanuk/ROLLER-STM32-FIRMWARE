/**
  ******************************************************************************
  * File Name          : TIM.c
  * Description        : This file provides code for the configuration
  *                      of the TIM instances.
  ******************************************************************************
  * @attention
  *
  * <h2><center>&copy; Copyright (c) 2022 STMicroelectronics.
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
#include "eeprom.h"

/* Timery
 *
 *	TIM1	->	PWM do regulacji obrotow
 *	TIM3	->	pomiar czasu 1s dla pomiaru motogodzin								(3 - priorytet)
 *	TIM14	->	pomiar czasu 7ms dla regulacji infry								(0 - priorytet najwy¿szy)
 *	TIM16 	-> 	pomiar czasu 1s														(2 - priorytet)
 *	TIM17 	-> 	pomiar czasu 5ms dla wyœwietlaczy, ledów, buzzera etc.				(1 - priorytet)
 *
 */


//Przerwania z Timer'a
void HAL_TIM_PeriodElapsedCallback(TIM_HandleTypeDef *htim)
{

	if(htim -> Instance == TIM17)
	{


			/* Display handler */

			disp_level_type_t disp_trig_values;
			static uint8_t i = 0;
			disp_trig_values.digit = 0;
			disp_trig_values.value = 1;

			if(i == 0)	display(disp_trig_values, 0, disp_0);
			if(i == 2)	display(disp_trig_values, 2, disp_2);
			if(i == 3)	display(disp_trig_values, 3, disp_3);

	//Definicje ró¿nych wyœwietlaczy 12, 14 pin w main.h
	//Sterowanie kompilacj¹ aby ogarn¹c ró¿ne wyœwietlanie kropki dla roznych wyswietlaczy.
	#ifdef AF05643FSB
			if(i == 1)	display(disp_trig_values, 1, disp_1);
	#endif
	#ifdef KW4566AVB

			if(i == 1)
			{


					display(disp_trig_values, 1, disp_1);
					if(colon_var == true)dot(disp_trig_values.value);

			}

	#endif


			i++;

			if(i > 3) i = 0;


			if(colon_var == true)COLON_ON;
			else
			{
			COLON_OFF;
			}


			/* End of Display handler */

			/* LED handler */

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


			/* End of LED handler */


			/* Display Timer handler */

			if(display_timer > 0)
			{

				display_timer--;

			}
			if(display_timer == 1)
			{
				BUZZER_100ms;	//testowo, tu¿ przed wyzerowaniem display timera odpalamy buzzera
			}

			/* End of Display Timer handler */


			/* Buzzer handler */

			if(buzzer_timer > 0)
			{

					if( ( (buzzer_timer * 5)/100 % 2 ) == 0)	// Pomno¿one przez 5 bo co tyle ms wystêpuje przerwanie
					{

							#ifdef BUZZER_ON
							BUZZ_ON;	//Po podzieleniu uzyskujemy dzia³anie buzzera co 100ms z 100ms przerwy :)
							#endif
							__asm("NOP");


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

			/* End of Buzzer handler */

			//Je¿eli CLOCK jest zdefiniowany to w glownym menu bedzie obslugiwany zegar

#ifndef CLOCK

			//Demo handler

			static uint8_t demo_iterator = 100;

			demo_iterator--;
			if( demo_iterator == 0 )
			{
				demo();
				demo_iterator = 100;
			}

			//End of demo handler

#endif
#ifdef CLOCK

			//Clock handler

			clock();

			//End of clock handler

#endif
			/* Universal timer handler */


			//Obs³uga wy³aczenia po 3 sekundach przytrzymania przycisku on/off
			if(BUTTON_CHECK_ON_OFF == PRESSED)
			{

				on_off_timer++;

					if(on_off_timer >= ON_OFF_TIMER)
					{

							machine_stop = true;

					}

			}
			else on_off_timer = 0;


			/* End of Universal timer handler */
	}


	if(htim -> Instance == TIM16)
	{

		if(stoper > 0)stoper--;

	}


	static uint8_t infra_iterator;

	if(htim -> Instance	==	TIM14)
	{


		if(power_value == 0)
		{

				HAL_GPIO_WritePin(INFRA_OUT_GPIO_Port, INFRA_OUT_Pin, GPIO_PIN_RESET);
				infra_iterator = 0; //reset

		}
		else
		{

				if(infra_iterator < power_value)
				{

						infra_iterator++;

						HAL_GPIO_WritePin(INFRA_OUT_GPIO_Port, INFRA_OUT_Pin, GPIO_PIN_SET);




				}
				else
				{


						infra_iterator++;

						HAL_GPIO_WritePin(INFRA_OUT_GPIO_Port, INFRA_OUT_Pin, GPIO_PIN_RESET);
						if(infra_iterator >= (INFRA_MAX*1))infra_iterator = 0;	//Sterowanie infra = 100% wype³nienia max


				}


		}



	}



	if(htim -> Instance == TIM3)
	{

		/* Je¿eli infra jest za³¹czona (informacja zamiast z pinu wysterowuj¹cego to z pinu wysterowuj¹cego LED gdy¿ ten jest ca³y czas aktywny) to zliczamy sekundy */
		if(HAL_GPIO_ReadPin(LED3_GPIO_Port, LED3_Pin))mtrh_time_update(0, 1, 0, READ);	//LED3 - infra led

		/* Je¿eli kolagen jest za³¹czony (informacja z pinu wysterowuj¹cego przekaŸnik) to zliczamy mu sekundy */
		if(HAL_GPIO_ReadPin(COLLAGEN_OUT_GPIO_Port, COLLAGEN_OUT_Pin))mtrh_time_update(1, 0, 0, READ);

		/* Je¿eli bêben jest za³¹czony (informacja z pinu wysterowuj¹cego falownik) to zliczamy mu sekundy */
		if(HAL_GPIO_ReadPin(ON_OFF_OUT_GPIO_Port, ON_OFF_OUT_Pin))mtrh_time_update(0, 0, 1, READ);

		//Zrobi³em to tak za pomoc¹ funkcji mthr_time_update bo coœ problemy ze zmienna globalna byly.

	}

 }
/* USER CODE END 0 */

TIM_HandleTypeDef htim1;
TIM_HandleTypeDef htim3;
TIM_HandleTypeDef htim14;
TIM_HandleTypeDef htim16;
TIM_HandleTypeDef htim17;

/* TIM1 init function */
void MX_TIM1_Init(void)
{
  TIM_MasterConfigTypeDef sMasterConfig = {0};
  TIM_OC_InitTypeDef sConfigOC = {0};
  TIM_BreakDeadTimeConfigTypeDef sBreakDeadTimeConfig = {0};

  htim1.Instance = TIM1;
  htim1.Init.Prescaler = 16;
  htim1.Init.CounterMode = TIM_COUNTERMODE_UP;
  htim1.Init.Period = 1000;
  htim1.Init.ClockDivision = TIM_CLOCKDIVISION_DIV1;
  htim1.Init.RepetitionCounter = 0;
  htim1.Init.AutoReloadPreload = TIM_AUTORELOAD_PRELOAD_DISABLE;
  if (HAL_TIM_PWM_Init(&htim1) != HAL_OK)
  {
    Error_Handler();
  }
  sMasterConfig.MasterOutputTrigger = TIM_TRGO_RESET;
  sMasterConfig.MasterSlaveMode = TIM_MASTERSLAVEMODE_DISABLE;
  if (HAL_TIMEx_MasterConfigSynchronization(&htim1, &sMasterConfig) != HAL_OK)
  {
    Error_Handler();
  }
  sConfigOC.OCMode = TIM_OCMODE_PWM1;
  sConfigOC.Pulse = 333;
  sConfigOC.OCPolarity = TIM_OCPOLARITY_HIGH;
  sConfigOC.OCNPolarity = TIM_OCNPOLARITY_HIGH;
  sConfigOC.OCFastMode = TIM_OCFAST_DISABLE;
  sConfigOC.OCIdleState = TIM_OCIDLESTATE_RESET;
  sConfigOC.OCNIdleState = TIM_OCNIDLESTATE_RESET;
  if (HAL_TIM_PWM_ConfigChannel(&htim1, &sConfigOC, TIM_CHANNEL_3) != HAL_OK)
  {
    Error_Handler();
  }
  sBreakDeadTimeConfig.OffStateRunMode = TIM_OSSR_DISABLE;
  sBreakDeadTimeConfig.OffStateIDLEMode = TIM_OSSI_DISABLE;
  sBreakDeadTimeConfig.LockLevel = TIM_LOCKLEVEL_OFF;
  sBreakDeadTimeConfig.DeadTime = 0;
  sBreakDeadTimeConfig.BreakState = TIM_BREAK_DISABLE;
  sBreakDeadTimeConfig.BreakPolarity = TIM_BREAKPOLARITY_HIGH;
  sBreakDeadTimeConfig.AutomaticOutput = TIM_AUTOMATICOUTPUT_DISABLE;
  if (HAL_TIMEx_ConfigBreakDeadTime(&htim1, &sBreakDeadTimeConfig) != HAL_OK)
  {
    Error_Handler();
  }
  HAL_TIM_MspPostInit(&htim1);

}
/* TIM3 init function */
void MX_TIM3_Init(void)
{
  TIM_ClockConfigTypeDef sClockSourceConfig = {0};
  TIM_MasterConfigTypeDef sMasterConfig = {0};

  htim3.Instance = TIM3;
  htim3.Init.Prescaler = 16000;
  htim3.Init.CounterMode = TIM_COUNTERMODE_UP;
  htim3.Init.Period = 1000;
  htim3.Init.ClockDivision = TIM_CLOCKDIVISION_DIV1;
  htim3.Init.AutoReloadPreload = TIM_AUTORELOAD_PRELOAD_DISABLE;
  if (HAL_TIM_Base_Init(&htim3) != HAL_OK)
  {
    Error_Handler();
  }
  sClockSourceConfig.ClockSource = TIM_CLOCKSOURCE_INTERNAL;
  if (HAL_TIM_ConfigClockSource(&htim3, &sClockSourceConfig) != HAL_OK)
  {
    Error_Handler();
  }
  sMasterConfig.MasterOutputTrigger = TIM_TRGO_RESET;
  sMasterConfig.MasterSlaveMode = TIM_MASTERSLAVEMODE_DISABLE;
  if (HAL_TIMEx_MasterConfigSynchronization(&htim3, &sMasterConfig) != HAL_OK)
  {
    Error_Handler();
  }

}
/* TIM14 init function */
void MX_TIM14_Init(void)
{

  htim14.Instance = TIM14;
  htim14.Init.Prescaler = 16;
  htim14.Init.CounterMode = TIM_COUNTERMODE_UP;
  htim14.Init.Period = 3500;
  htim14.Init.ClockDivision = TIM_CLOCKDIVISION_DIV1;
  htim14.Init.AutoReloadPreload = TIM_AUTORELOAD_PRELOAD_DISABLE;
  if (HAL_TIM_Base_Init(&htim14) != HAL_OK)
  {
    Error_Handler();
  }

}
/* TIM16 init function */
void MX_TIM16_Init(void)
{

  htim16.Instance = TIM16;
  htim16.Init.Prescaler = 16000;
  htim16.Init.CounterMode = TIM_COUNTERMODE_UP;
  htim16.Init.Period = 1000;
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

void HAL_TIM_PWM_MspInit(TIM_HandleTypeDef* tim_pwmHandle)
{

  if(tim_pwmHandle->Instance==TIM1)
  {
  /* USER CODE BEGIN TIM1_MspInit 0 */

  /* USER CODE END TIM1_MspInit 0 */
    /* TIM1 clock enable */
    __HAL_RCC_TIM1_CLK_ENABLE();
  /* USER CODE BEGIN TIM1_MspInit 1 */

  /* USER CODE END TIM1_MspInit 1 */
  }
}

void HAL_TIM_Base_MspInit(TIM_HandleTypeDef* tim_baseHandle)
{

  if(tim_baseHandle->Instance==TIM3)
  {
  /* USER CODE BEGIN TIM3_MspInit 0 */

  /* USER CODE END TIM3_MspInit 0 */
    /* TIM3 clock enable */
    __HAL_RCC_TIM3_CLK_ENABLE();

    /* TIM3 interrupt Init */
    HAL_NVIC_SetPriority(TIM3_IRQn, 3, 0);
    HAL_NVIC_EnableIRQ(TIM3_IRQn);
  /* USER CODE BEGIN TIM3_MspInit 1 */

  /* USER CODE END TIM3_MspInit 1 */
  }
  else if(tim_baseHandle->Instance==TIM14)
  {
  /* USER CODE BEGIN TIM14_MspInit 0 */

  /* USER CODE END TIM14_MspInit 0 */
    /* TIM14 clock enable */
    __HAL_RCC_TIM14_CLK_ENABLE();

    /* TIM14 interrupt Init */
    HAL_NVIC_SetPriority(TIM14_IRQn, 0, 0);
    HAL_NVIC_EnableIRQ(TIM14_IRQn);
  /* USER CODE BEGIN TIM14_MspInit 1 */

  /* USER CODE END TIM14_MspInit 1 */
  }
  else if(tim_baseHandle->Instance==TIM16)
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
void HAL_TIM_MspPostInit(TIM_HandleTypeDef* timHandle)
{

  GPIO_InitTypeDef GPIO_InitStruct = {0};
  if(timHandle->Instance==TIM1)
  {
  /* USER CODE BEGIN TIM1_MspPostInit 0 */

  /* USER CODE END TIM1_MspPostInit 0 */

    __HAL_RCC_GPIOA_CLK_ENABLE();
    /**TIM1 GPIO Configuration
    PA10     ------> TIM1_CH3
    */
    GPIO_InitStruct.Pin = GPIO_PIN_10;
    GPIO_InitStruct.Mode = GPIO_MODE_AF_PP;
    GPIO_InitStruct.Pull = GPIO_NOPULL;
    GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
    GPIO_InitStruct.Alternate = GPIO_AF2_TIM1;
    HAL_GPIO_Init(GPIOA, &GPIO_InitStruct);

  /* USER CODE BEGIN TIM1_MspPostInit 1 */

  /* USER CODE END TIM1_MspPostInit 1 */
  }

}

void HAL_TIM_PWM_MspDeInit(TIM_HandleTypeDef* tim_pwmHandle)
{

  if(tim_pwmHandle->Instance==TIM1)
  {
  /* USER CODE BEGIN TIM1_MspDeInit 0 */

  /* USER CODE END TIM1_MspDeInit 0 */
    /* Peripheral clock disable */
    __HAL_RCC_TIM1_CLK_DISABLE();
  /* USER CODE BEGIN TIM1_MspDeInit 1 */

  /* USER CODE END TIM1_MspDeInit 1 */
  }
}

void HAL_TIM_Base_MspDeInit(TIM_HandleTypeDef* tim_baseHandle)
{

  if(tim_baseHandle->Instance==TIM3)
  {
  /* USER CODE BEGIN TIM3_MspDeInit 0 */

  /* USER CODE END TIM3_MspDeInit 0 */
    /* Peripheral clock disable */
    __HAL_RCC_TIM3_CLK_DISABLE();

    /* TIM3 interrupt Deinit */
    HAL_NVIC_DisableIRQ(TIM3_IRQn);
  /* USER CODE BEGIN TIM3_MspDeInit 1 */

  /* USER CODE END TIM3_MspDeInit 1 */
  }
  else if(tim_baseHandle->Instance==TIM14)
  {
  /* USER CODE BEGIN TIM14_MspDeInit 0 */

  /* USER CODE END TIM14_MspDeInit 0 */
    /* Peripheral clock disable */
    __HAL_RCC_TIM14_CLK_DISABLE();

    /* TIM14 interrupt Deinit */
    HAL_NVIC_DisableIRQ(TIM14_IRQn);
  /* USER CODE BEGIN TIM14_MspDeInit 1 */

  /* USER CODE END TIM14_MspDeInit 1 */
  }
  else if(tim_baseHandle->Instance==TIM16)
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
