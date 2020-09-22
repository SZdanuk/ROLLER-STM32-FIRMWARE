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


//Przerwania z Timer'a
void HAL_TIM_PeriodElapsedCallback(TIM_HandleTypeDef *htim)
{
	disp_level_type_t disp_trig_values;
	static int i = 0;
	disp_trig_values.digit = 0;
	disp_trig_values.value = 1;

	//Display handler
	/*
	if(i == 0)	display(disp_trig_values, i, ' ');  //clear
	if(i == 1)	display(disp_trig_values, i, ' ');  //clear
	if(i == 2)	display(disp_trig_values, i, ' ');  //clear
	if(i == 3)	display(disp_trig_values, i, ' ');  //clear*/

	if(i == 0)	display(disp_trig_values, 0, disp_0);
	if(i == 1)	display(disp_trig_values, 1, disp_1);
	//if(i == 2)	display(disp_trig_values, 2, disp_2);
	if(i == 3)	display(disp_trig_values, 3, disp_3);

	i++;

	if(i > 3) i = 0;
	//End display handler



/*
	display(disp_trig_values, 1, disp_1);
	HAL_Delay(5);
	display(trigger, 0, ' ');  //clear

	display(trigger, 2, disp_2);
	HAL_Delay(5);
	display(trigger, 0, ' ');  //clear

	display(trigger, 3, disp_3);
	HAL_Delay(5);
	display(trigger, 0, ' ');  //clear
*/
}
/* USER CODE END 0 */

TIM_HandleTypeDef htim17;

/* TIM17 init function */
void MX_TIM17_Init(void)
{

  htim17.Instance = TIM17;
  htim17.Init.Prescaler = 16;
  htim17.Init.CounterMode = TIM_COUNTERMODE_UP;
  htim17.Init.Period = 1000;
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

  if(tim_baseHandle->Instance==TIM17)
  {
  /* USER CODE BEGIN TIM17_MspInit 0 */

  /* USER CODE END TIM17_MspInit 0 */
    /* TIM17 clock enable */
    __HAL_RCC_TIM17_CLK_ENABLE();

    /* TIM17 interrupt Init */
    HAL_NVIC_SetPriority(TIM17_IRQn, 0, 0);
    HAL_NVIC_EnableIRQ(TIM17_IRQn);
  /* USER CODE BEGIN TIM17_MspInit 1 */

  /* USER CODE END TIM17_MspInit 1 */
  }
}

void HAL_TIM_Base_MspDeInit(TIM_HandleTypeDef* tim_baseHandle)
{

  if(tim_baseHandle->Instance==TIM17)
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
