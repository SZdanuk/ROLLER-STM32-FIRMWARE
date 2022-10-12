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

//void write_pr1_data_to_eeprom(uint8_t data)
//{
//	uint8_t i = 0;
//
//	for(uint8_t i = 0; i < MEM_MAX_SIZE; i++)
//	{
//		eeprom_write(PR1_DIR_MEMORY_OFFSET)
//	}
//
//	for(uint8_t i = 0; i < MEM_MAX_SIZE; i++)
//	{
//
//	}
//
//}


