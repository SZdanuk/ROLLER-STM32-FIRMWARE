#include "eeprom.h"


void eeprom_write(uint8_t address, uint8_t data)
{
	uint8_t timeout = 0xff; //max

	//5.0 ACKNOWLEDGE POLLING (datasheet):
			i2c_start();
			i2c_tx(EEPROM_I2C_ADDRESS+0);
			i2c_stop();
			do
			{
			i2c_start();
			timeout--;
			}
			while((i2c_tx(EEPROM_I2C_ADDRESS+0) == 1) && timeout > 0);



//	i2c_start();
//	i2c_tx(EEPROM_I2C_ADDRESS+0);
	i2c_tx(address);
	i2c_tx(data);
	i2c_stop();
	HAL_Delay(2);	//Jak doda³em delay'e to zaczê³o dzia³ac poprawnie

	//if(timeout == 0)eeprom_err_flag = 1;
}


//uint8_t eeprom_page_read()
//{
//	for(uint8_t i = 0; i < size; i++)
//	{
//
//		i2c_start();
//		i2c_tx(EEPROM_I2C_ADDRESS+0);
//		i2c_tx(address);
//		i2c_start();
//		i2c_tx(EEPROM_I2C_ADDRESS+1);
//			i2c_tx(data);
//			i2c_stop();
//			HAL_Delay(2);	//Jak doda³em delay'e to zaczê³o dzia³ac popr
//
//	}
//
//
//}



//To chyab nie dziala w tej formie:
void eeprom_page_write(uint8_t address, uint8_t * data, uint8_t size)
{

	i2c_start();
	i2c_tx(EEPROM_I2C_ADDRESS+0);
	i2c_tx(address);
	for(uint8_t i = 0; i < size; i++)
	{

		i2c_tx(*(data+i));

	}
	i2c_stop();
	HAL_Delay(2);

}

uint8_t eeprom_read(uint8_t address)
{


	uint8_t data;
	uint8_t timeout = 0xff; //max


	//5.0 ACKNOWLEDGE POLLING (datasheet):
		i2c_start();
		i2c_tx(EEPROM_I2C_ADDRESS+0);
		i2c_stop();
		do
		{
		i2c_start();
		timeout--;
		}
		while((i2c_tx(EEPROM_I2C_ADDRESS+0) == 1) && timeout > 0);

//	i2c_start();
//	i2c_tx(EEPROM_I2C_ADDRESS+0);
	i2c_tx(address);
	i2c_start();
	i2c_tx(EEPROM_I2C_ADDRESS+1);
	data = i2c_rx(0);
	i2c_stop();
	HAL_Delay(2);	//Jak doda³em delay'e to zaczê³o dzia³ac poprawnie


	//if(timeout == 0)eeprom_err_flag = 1;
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

void write_to_memory_slot(uint8_t number_of_exercises, uint8_t * exercises, uint8_t slot)
{

	uint8_t directions = 0;

	//todo zapis ilosci cwiczen
	eeprom_write(((slot*MEM_SLOT_SIZE)+NUMBER_OF_EXERCISES),number_of_exercises);

	//todo 0 - > L, 1 - > P
	for(uint8_t i = 0; i < 16; i++)
	{

		if(*((exercises) + ((i*2)+1)) == 'L')	//zmienic w calym projekcie nazwe na exercises? W sumie czemu nie. Wygl¹da lepiej.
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

	eeprom_write(((slot*MEM_SLOT_SIZE)+EXERCISE_1+i), *((exercises) + i*2));
	}

}


uint8_t read_from_memory_slot(uint8_t * bufor, uint8_t slot)
{

	uint8_t number_of_exercises;
	uint8_t temp;

	for(int i = 0; i < 16; i++)
	{

		*((bufor) + i*2)	=	eeprom_read((slot*MEM_SLOT_SIZE) + EXERCISE_1 + i);
		//temp = eeprom_read((slot*MEM_SLOT_SIZE) + EXERCISE_1 + i);

		//temp = *((bufor) + i*2);

	}

	return number_of_exercises = 5;

}
