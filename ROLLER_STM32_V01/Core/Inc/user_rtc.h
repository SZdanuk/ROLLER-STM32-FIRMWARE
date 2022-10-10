/*
 * user_rtc.h
 *
 *  Created on: 24.11.2020
 *      Author: sebas
 */

#ifndef INC_USER_RTC_H_
#define INC_USER_RTC_H_

#include "main.h"

#define SCL_ON	HAL_GPIO_WritePin(RTC_SCL_GPIO_Port, RTC_SCL_Pin, 1)
#define SCL_OFF	HAL_GPIO_WritePin(RTC_SCL_GPIO_Port, RTC_SCL_Pin, 0)
#define SDA_ON	HAL_GPIO_WritePin(RTC_SDA_GPIO_Port, RTC_SDA_Pin, 1)
#define SDA_OFF	HAL_GPIO_WritePin(RTC_SDA_GPIO_Port, RTC_SDA_Pin, 0)

#define SDA_READ	HAL_GPIO_ReadPin(RTC_SDA_GPIO_Port, RTC_SDA_Pin)
#define SCL_READ	HAL_GPIO_ReadPin(RTC_SCL_GPIO_Port, RTC_SCL_Pin)

#define RTC_I2C_ADDRESS 0xD0

void i2c_delay(void);
void i2c_scl_to_output(void);
void i2c_scl_to_input(void);
void i2c_sda_to_output(void);
void i2c_sda_to_input(void);
void i2c_start(void);
void i2c_stop(void);
bool i2c_tx(unsigned char);
uint8_t i2c_rx(char);

rtc_time_t rtc_read();
bool rtc_set(uint8_t, uint8_t);
void rtc_get_and_display();

#endif /* INC_USER_RTC_H_ */
