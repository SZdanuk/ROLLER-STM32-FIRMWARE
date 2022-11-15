#include "eeprom.h"

#include "machine_driver.h"
#include "tim.h"
#include "buttons.h"
#include "main.h"
#include "massage.h"


void eeprom_write(uint8_t address, uint8_t memory_block, uint8_t data)
{
	uint8_t timeout = 0xff; //max

	//5.0 ACKNOWLEDGE POLLING (datasheet):
			i2c_start();
			i2c_tx(EEPROM_I2C_ADDRESS+(memory_block<<1)+0);
			i2c_stop();
			do
			{
			i2c_start();
			timeout--;
			}
			while((i2c_tx(EEPROM_I2C_ADDRESS+(memory_block<<1)+0) == 1) && timeout > 0);



//	i2c_start();
//	i2c_tx(EEPROM_I2C_ADDRESS+0);
	i2c_tx(address);
	i2c_tx(data);
	i2c_stop();
	HAL_Delay(2);	//Jak doda³em delay'e to zaczê³o dzia³ac poprawnie

	//if(timeout == 0)eeprom_err_flag = 1;
}



uint8_t eeprom_read(uint8_t address, uint8_t memory_block)
{


	uint8_t data;
	uint8_t timeout = 0xff; //max


	//5.0 ACKNOWLEDGE POLLING (datasheet):
		i2c_start();
		i2c_tx(EEPROM_I2C_ADDRESS+(memory_block<<1)+0);
		i2c_stop();
		do
		{
		i2c_start();
		timeout--;
		}
		while((i2c_tx(EEPROM_I2C_ADDRESS+(memory_block<<1)+0) == 1) && timeout > 0);

//	i2c_start();
//	i2c_tx(EEPROM_I2C_ADDRESS+0);
	i2c_tx(address);
	i2c_start();
	i2c_tx(EEPROM_I2C_ADDRESS+(memory_block<<1)+1);
	data = i2c_rx(0);
	i2c_stop();
	HAL_Delay(2);	//Jak doda³em delay'e to zaczê³o dzia³ac poprawnie


	//if(timeout == 0)eeprom_err_flag = 1;
	return data;
}


//Zapisz do pamiêci aktualne ustawienia masazu w slocie nr x:

void write_to_memory_slot(uint8_t number_of_exercises, uint8_t * exercises, uint8_t slot)
{

	uint8_t directions = 0;
	uint8_t memory_block = 0;

	//Zapis ilosci cwiczen
	eeprom_write(((slot*MEM_SLOT_SIZE)+NUMBER_OF_EXERCISES), memory_block, number_of_exercises);

	//0 - > L, 1 - > P
	for(uint8_t i = 0; i < NUMBER_OF_EXERCISES_GENERIC; i++)
	{

		if(*((exercises) + ((i*2)+1)) == 'L')	//zmienic w calym projekcie nazwe na exercises? W sumie czemu nie. Wygl¹da lepiej.
		{

			directions &= ~(1<<(i%8));
		}
		else
		{
			directions |= (1<<(i%8));
		}

		if(i == 7 || i ==15)eeprom_write(((slot*MEM_SLOT_SIZE)+DIRECTION_1+(i/8)), memory_block, directions);

	}


	//Zapis cwiczen
	for(uint8_t i = 0; i < 16; i++)
	{

	eeprom_write(((slot*MEM_SLOT_SIZE)+EXERCISE_1+i), memory_block, *((exercises) + i*2));
	}

}


uint8_t read_from_memory_slot(uint8_t * bufor, uint8_t slot)
{

	uint8_t number_of_exercises;
	uint8_t temp;
	uint8_t memory_block = 0;


	//Odczyt ilosci cwiczen
	number_of_exercises = eeprom_read(slot*MEM_SLOT_SIZE, memory_block);



	//Odczyt czasów
	for(int i = 0; i < 16; i++)
	{

		*((bufor) + (i*2))	=	eeprom_read((slot*MEM_SLOT_SIZE) + EXERCISE_1 + i, memory_block);

	}

	//Odczyt kierunków

	temp = eeprom_read((slot*MEM_SLOT_SIZE) + DIRECTION_1, memory_block);

	for(int i = 0; i < 8; i++)
	{

		if(temp & (1<<i))
		{
			*((bufor) + (i*2)+1)	=	'P';
		}
		else
		{
			*((bufor) + (i*2)+1)	=	'L';
		}

	}

	temp = eeprom_read((slot*MEM_SLOT_SIZE) + DIRECTION_2, memory_block);

	for(int i = 0; i < 8; i++)
	{

		if(temp & (1<<i))
		{
			*((bufor) + (i*2)+1+16)	=	'P';
		}
		else
		{
			*((bufor) + (i*2)+1+16)	=	'L';
		}

	}

	return number_of_exercises;

}

void set_memory(void)
{
	static uint8_t memory_slot = 0;
	uint8_t exercises = 1;
	bool dir_selection = false;
	bool time_selection = false;
	bool go_to_begin = false;
	uint8_t massage_number = 1;
	uint8_t massage_iterator = 0;

	//Tutaj mam zapisany czas w minutach (inaczej ni¿ w definicjach w main).
	uint8_t massage_template[16][2] = 				{
													{3, 'L'},
													{3, 'L'},
													{4, 'L'},
													{4, 'L'},
													{4, 'L'},
													{4, 'L'},
													{4, 'L'},
													{4, 'L'},
													{4, 'L'},
													{4, 'L'},
													{4, 'L'},
													{4, 'L'},
													{4, 'L'},
													{4, 'L'},
													{3, 'L'},
													{3, 'L'},
												};

	led_on_off_state(0);
	led_infra_state(0);
	led_collagen_state(0);
//	led_on_off_state(BLINK);
//	led_infra_state(BLINK);
//	led_collagen_state(BLINK);
	collagen_blink = infra_blink = on_off_blink = 1;	//Uzywam bez funkcji poniewaz potrzebuje uruchomic natychmiast zeby wszystkie ledy migaly.

	BUZZER_100ms;

//	#define TIMEOUT (5000/5) //5s
//	#define RESET_TIMEOUT display_timer = TIMEOUT
//	RESET_TIMEOUT;	//Timeout 10s

	while(1)
	{
	//Begin
	go_to_begin = false;

	if(BUTTON_CHECK_INFRA == PRESSED	&&	BUTTON_CHECK_COLLAGEN == PRESSED)
	{
		led_on_off_state(0);
		led_infra_state(0);
		led_collagen_state(0);
		BUZZER_100ms;
		break;
	}

		put_on_display('P', ' ', 0,  (memory_slot+1)/10, (memory_slot+1)%10);
		if (plus_button_state() == true && memory_slot < MEM_SLOT_MAX-1)memory_slot++;
		if (minus_button_state() == true && memory_slot > 0)memory_slot--;

		//Wchodzimy dalej
		if(on_off_button_state() == true)
		{

			//read_from_memory_slot(*massage_template, memory_slot);	//Odczyt z eeprom do dalszej obslugi

			while(1)
			{

				put_on_display('C', ' ', 0,  (exercises)/10, (exercises)%10);
				if (plus_button_state() == true && exercises < NUMBER_OF_EXERCISES_GENERIC)exercises++;
				if (minus_button_state() == true && exercises > 1)exercises--;

				//Wchodzimy dalej
				if(on_off_button_state() == true)
				{

					while(1)
					{

						if(display_timer == 0)
						{

							put_on_display('S', ' ', 0, (massage_number)/10, (massage_number)%10);
							dir_selection = false;
							time_selection = false;

						}
						else
						{
							//Wysw. czas
							if(dir_selection == false	&&	time_selection == true)	put_on_display(       (   (massage_template[massage_iterator][POSITION_OF_MASSAGE_TIME]/10)   ?   (massage_template[massage_iterator][POSITION_OF_MASSAGE_TIME]/10)   :   't'   )        , (   (massage_template[massage_iterator][POSITION_OF_MASSAGE_TIME] >= 1)   ?   (massage_template[massage_iterator][POSITION_OF_MASSAGE_TIME]%10)   :   ' '   )    ,        /*( (massage_template[massage_iterator][POSITION_OF_MASSAGE_TIME] >= 1 ) ? 1 : 0 )*/ 1         , /*massage_template[massage_iterator][POSITION_OF_MASSAGE_TIME]/10*/ 0 , /* massage_template[massage_iterator][POSITION_OF_MASSAGE_TIME]%10*/ 0);
							//Wysw. kierunek
							else put_on_display(' ', ' ', 0, ' ', massage_template[massage_iterator][POSITION_OF_MASSAGE_TURNING_DIRECTION]);

						}

						/* Wybór kierunku obrotów w danym masazu */

						if(up_button_state() == true)
						{

								massage_template[massage_iterator][POSITION_OF_MASSAGE_TURNING_DIRECTION]	=	'L';
								display_timer = DISPLAY_TIMER;
								dir_selection = true;
								time_selection = false;
						}



						if(down_button_state() == true)
						{

								massage_template[massage_iterator][POSITION_OF_MASSAGE_TURNING_DIRECTION]	=	'P';
								display_timer = DISPLAY_TIMER;
								dir_selection = true;
								time_selection = false;

						}


						/* Wybór czasu programu masazu */

						if((plus_button_state() == true))
						{

								if( ( massage_template[massage_iterator][POSITION_OF_MASSAGE_TIME] < (MAX_TIME_OF_ONE_MASSAGE_PROGRAM_PR1/60) ) )massage_template[massage_iterator][POSITION_OF_MASSAGE_TIME] += 1;

								display_timer = DISPLAY_TIMER;
								time_selection = true;
								dir_selection = false;
						}


						if((minus_button_state() == true))
						{

								if( massage_template[massage_iterator][POSITION_OF_MASSAGE_TIME] > 1)massage_template[massage_iterator][POSITION_OF_MASSAGE_TIME] -= 1;

								display_timer = DISPLAY_TIMER;
								time_selection = true;
								dir_selection = false;

						}

						/* Akceptacja */

						if((on_off_button_state() == true))
						{

							display_timer = 0;	//Akceptacja przy wyborze kasuje aktualne wyœwietlanie i przechodzi do wyboru opcji nastêpnego masa¿u

							if(massage_number >= exercises)
							{

								write_to_memory_slot(exercises, *massage_template, memory_slot);
								//Reset
								exercises = 1;
								massage_number = 1;
								massage_iterator = 0;	//Tych wartosci chyba nie trzeba resetowac bo s¹ inicjowane na poczatku funkcji?
								go_to_begin = true;
								//RESET_TIMEOUT;
								break;

							}

							massage_number++;
							massage_iterator++;



						}


					if(go_to_begin == true)break;
					}
				}
			if(go_to_begin == true)break;
			}

		}

	}

}
