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

//Zapisz do pamiêci aktualne ustawienia masazu w slocie nr x:

void write_to_memory_slot(uint8_t number_of_exercises, uint16_t * exercises, uint8_t slot)
{

	uint8_t directions = 0;


	//todo zapis ilosci cwiczen
	eeprom_write(((slot*MEM_SLOT_SIZE)+NUMBER_OF_EXERCISES),number_of_exercises);

	//todo 0 - > L, 1 - > P
	for(uint8_t i = 0; i < 16; i++)
	{

		if((exercises == 'L'))	//zmienic w calym projekcie nazwe na exercises? W sumie czemu nie. Wygl¹da lepiej.
		{

			directions &= ~(1<<(i%8));
		}
		else
		{
			directions |= (1<<(i%8));
		}

		if(i == 7 || i ==15)eeprom_write(((slot*MEM_SLOT_SIZE)+DIRECTION_1+(i/8)), directions);

	}


	//todo zapis cwiczen
	for(uint8_t i = 0; i < 16; i++)
	{

	eeprom_write(((slot*MEM_SLOT_SIZE)+EXERCISE_1+i), *((* exercises)+i));
	}

}

//uint16_t read_from_memory_slot(uint8_t slot)
//{
//
//}
