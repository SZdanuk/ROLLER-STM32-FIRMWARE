/*
 * eeprom.h
 *
 *  Created on: 09.10.2022
 *      Author: Sebastian Zdanuk
 */

#ifndef INC_EEPROM_H_
#define INC_EEPROM_H_

void EEPROM_24AA16_Init();
uint8_t eeprom24aa16writeToAddress(uint16_t address, uint8_t dataByte);
uint8_t eeprom24aa16readFromAddress(uint16_t address);

void EEPROM_24AA16_Test();

uint32_t _eepromLastWriteMillis;

#endif /* INC_EEPROM_H_ */
