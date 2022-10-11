#include "eeprom.h"


void eeprom_write(uint8_t address, uint8_t data)
{

	i2c_start();
	i2c_tx(EEPROM_I2C_ADDRESS+0);
	i2c_tx(address);
	i2c_tx(data);
	i2c_stop();

}

//void eeprom_page_write(uint8_t address, uint8_t * data, uint8_t size)

uint8_t eeprom_read(uint8_t address)
{

	uint8_t data;

	i2c_start();
	i2c_tx(EEPROM_I2C_ADDRESS+0);
	i2c_tx(address);
	i2c_start();
	i2c_tx(EEPROM_I2C_ADDRESS+1);
	data = i2c_rx(1);
	i2c_stop();

	return data;
}



/**
 * @brief	Initializes the 24AA16
 * @param	None
 * @retval	None
 */

//void EEPROM_24AA16_Init()
//{
//	if (!TWI_Initialized())
//		TWI_InitStandard();
//
//	if (!MILLIS_COUNT_Initialized())
//		MILLIS_COUNT_Init();
//}

/**
 * @brief	Writes one byte to the EEPROM
 * @param	Address: Address to write to
 * @param	NewData: Byte to write
 * @retval	0: Invalid Address
 * @retval	1: Data written to address
 * @retval	2: Data at address is the same as new data so no write done
 */
//uint8_t eeprom24aa16writeToAddress(uint16_t Address, uint8_t NewData)
//{
//	uint8_t block = Address / 256;
//	if (block > 7) return 0;
//	uint8_t blockAddress = Address - 256 * block;
//
//	if (millis() - _eepromLastWriteMillis < 6) _delay_ms(6);
//	TWI_BeginTransmission(ADDRESS_BASE | block);
//	TWI_Write(blockAddress);
//	TWI_EndTransmission();
//
//	uint8_t oldData = 0;
//	TWI_RequestFrom(ADDRESS_BASE | block, &oldData, 1);
//
//	if (oldData != NewData)
//	{
//		TWI_BeginTransmission(ADDRESS_BASE | block);
//		TWI_Write(blockAddress);
//		TWI_Write(NewData);
//		TWI_EndTransmission();
//		_eepromLastWriteMillis = millis();
//		return 1;
//	}
//	return 2;
//}

/**
 * @brief	Read one byte from the EEPROM
 * @param	Address: Address to read from
 * @retval	0: Invalid Address
 * @retval	0-0xFF: Data read
 */
//uint8_t eeprom24aa16readFromAddress(uint16_t address)
//{
//	uint8_t block = address / 256;
//	if (block > 7) return 0;
//	uint8_t blockAddress = address - 256 * block;
//
//	if (millis() - _eepromLastWriteMillis < 6) _delay_ms(6);
//	TWI_BeginTransmission(ADDRESS_BASE | block);
//	TWI_Write(blockAddress);
//	TWI_EndTransmission();
//
//	uint8_t data = 0;
//	TWI_RequestFrom(ADDRESS_BASE | block, &data, 1);
//
//	return data;
//}

/**
 * @brief	Test the EEPROM
 * @param	None
 * @retval	None
 */
//void EEPROM_24AA16_Test()
//{
//	volatile uint8_t status = eeprom24aa16writeToAddress(30, 0xDE);
//	volatile uint8_t data = eeprom24aa16readFromAddress(30);
//}
