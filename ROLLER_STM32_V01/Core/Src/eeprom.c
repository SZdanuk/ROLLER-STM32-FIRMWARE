#include "eeprom.h"

#include "string.h"

#include "machine_driver.h"
#include "tim.h"
#include "buttons.h"
#include "main.h"
#include "massage.h"

//extern bool timeout_write_eeprom = false;	//te informacje powinny byc zwracane w funkcji, ale nie s¹ wiêc zostawie te proteze tutaj
//extern bool timeout_read_eeprom = false;


uint8_t eeprom_write(uint8_t address, uint8_t memory_block, uint8_t data_in)
{
	uint8_t timeout = 0xff; //max
	//uint8_t error_info = 0;

			/* 5.0 ACKNOWLEDGE POLLING (datasheet): */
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
	i2c_tx(data_in);
	i2c_stop();
	HAL_Delay(2);	//Jak doda³em delay'e to zaczê³o dzia³ac poprawnie

	if(timeout == 0)return (uint8_t)ERROR_READ_TIMEOUT;
	else
	{
		return 0;
	}
}



uint8_t eeprom_read(uint8_t address, uint8_t memory_block)
{


	uint8_t data_out;
	uint8_t timeout = 0xff; //max


	/* 5.0 ACKNOWLEDGE POLLING (datasheet): */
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
	data_out = i2c_rx(0);
	i2c_stop();
	HAL_Delay(2);	//Jak doda³em delay'e to zaczê³o dzia³ac poprawnie


	//Brakuje tutaj informacji o timeoucie. Moze kiedyœ
	return data_out;
}


//Zapisz do pamiêci aktualne ustawienia masazu w slocie nr x:

void write_to_memory_slot(uint8_t number_of_exercises, uint8_t * exercises, uint8_t slot)
{
	#define E_OK 0
	uint8_t err_info = E_OK;

	/* Zapis ilosci cwiczen - zawsze pod adresem pocz¹tku slotu */
	err_info = eeprom_write(((slot*MEM_SLOT_SIZE)), TIME_MEMBLOCK, number_of_exercises);
	if(err_info != E_OK)write_error(err_info);

	/* Zapis cwiczen */
	for(uint8_t i = 0; i < NUMBER_OF_EXERCISES; i++){

	err_info = eeprom_write(((slot*MEM_SLOT_SIZE)+EXERCISE_1+i), TIME_MEMBLOCK, *((exercises) + i*2));
	if(err_info != E_OK)write_error(err_info);
	}

	/* Zapis kierunkow */
	for(uint8_t i = 0; i < NUMBER_OF_EXERCISES; i++){

	err_info = eeprom_write(((slot*MEM_SLOT_SIZE)+i), DIRS_MEMBLOCK, *((exercises) + ((i*2)+1)));
	if(err_info != E_OK)write_error(err_info);
	}


	//Zapis kierunkow na bitach, nieuzywane teraz.0
//	//0 - > L, 1 - > P
//	for(uint8_t i = 0; i < NUMBER_OF_EXERCISES_GENERIC; i++)
//	{
//
//		if(*((exercises) + ((i*2)+1)) == 'L')	//zmienic w calym projekcie nazwe na exercises? W sumie czemu nie. Wygl¹da lepiej.
//		{
//
//			directions &= ~(1<<(i%8));
//		}
//		else
//		{
//			directions |= (1<<(i%8));
//		}
//
//		if(i == 7 || i ==15)eeprom_write(((slot*MEM_SLOT_SIZE)+DIRECTION_1+(i/8)), memory_block, directions);
//
//	}

}


uint8_t read_from_memory_slot(uint8_t * bufor, uint8_t slot)
{

	uint8_t number_of_exercises;
	uint8_t read_temp;


	//Odczyt ilosci cwiczen
	number_of_exercises = eeprom_read(slot*MEM_SLOT_SIZE, TIME_MEMBLOCK);

	/* ERR CHECK */
	if(number_of_exercises > NUMBER_OF_EXERCISES)write_error(ERROR_EXERCISES_OVER_MAX);

	//Odczyt czasów
	for(int i = 0; i < NUMBER_OF_EXERCISES; i++)
	{

		read_temp	=	eeprom_read((slot*MEM_SLOT_SIZE) + EXERCISE_1 + i, TIME_MEMBLOCK);
		*((bufor) + (i*2))	=	read_temp;
		//*((bufor) + (i*2)) = eeprom_read((slot*MEM_SLOT_SIZE) + EXERCISE_1 + i, TIME_MEMBLOCK);

		/* ERR CHECK */
		if(read_temp > MAX_TIME_OF_ONE_MASSAGE_MINUTES)write_error(ERROR_MASSAGE_TIMES);

	}

	//Odczyt kierunków

	for(int i = 0; i < NUMBER_OF_EXERCISES; i++)
	{

		read_temp = eeprom_read((slot*MEM_SLOT_SIZE) + i, DIRS_MEMBLOCK);
		*((bufor) + (i*2)+1)	=	read_temp;
		//*((bufor) + (i*2)+1) = eeprom_read((slot*MEM_SLOT_SIZE) + i, DIRS_MEMBLOCK);

		/* ERR CHECK */
		if((read_temp != 'L') && (read_temp != 'P'))write_error(ERROR_MASSAGE_DIRS);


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
	uint8_t massage_template[17][2] = 				{
													{1, 'L'},
													{1, 'L'},
													{1, 'L'},
													{1, 'L'},
													{1, 'P'},
													{1, 'L'},
													{1, 'L'},
													{1, 'L'},
													{1, 'L'},
													{1, 'L'},
													{1, 'L'},
													{1, 'P'},
													{1, 'L'},
													{1, 'L'},
													{1, 'L'},
													{1, 'P'},
													{1, 'P'},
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

	/* Wyjœcie */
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
				if (plus_button_state() == true && exercises < NUMBER_OF_EXERCISES)exercises++;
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


/* ERR CHECK */

/* Przed opuszczeniem funkcji sprawdzamy jescze czy wystapi³ gdzieœ timeout */

//if(timeout_read_eeprom == true)
//{
//	write_error(ERROR_READ_TIMEOUT);
//	timeout_read_eeprom = false;
//}
//if(timeout_write_eeprom == true)
//{
//	write_error(ERROR_WRITE_TIMEOUT);
//	timeout_write_eeprom = false;
//}

}

#define TIMEOUT_10s (10000/5)
void reset_memory()
{

bool done = false;

/* Wzór do zapisu EEPROM */
uint8_t reference_database[17][2] = {
									{1, 'L'},
									{1, 'L'},
									{1, 'L'},
									{1, 'L'},
									{1, 'P'},
									{1, 'L'},
									{1, 'L'},
									{1, 'L'},
									{1, 'L'},
									{1, 'L'},
									{1, 'L'},
									{1, 'P'},
									{1, 'L'},
									{1, 'L'},
									{1, 'L'},
									{1, 'P'},
									{1, 'P'},
									};

	/* Wejœcie */
	if(BUTTON_CHECK_INFRA == PRESSED	&&	BUTTON_CHECK_PLUS == PRESSED)	/* Dwa najdalsze przyciski w trybie standby */
	{
		BUZZER_100ms_x2;
		display_timer = TIMEOUT_10s;
		put_on_display('r', 'E', 0, 'S',' ');
		led_on_off_state(BLINK);

		while(1)
		{

				/* Mamy 10s na potwierdzenie */
				if(on_off_button_state() == true	&&	done == false)
				{

						display_timer = TIMEOUT_10s;
						led_on_off_state(1);
						put_on_display('r', 'E', 0, 'S','*');

						/* Kasowanie, wype³nianie 0xFF */
						for(int i = 0; i < 256; i++)	//eeprom 256 komórek pamiêci w 8 blokach
						{

							for(int j = 0; j < 8; j++)
							{
							eeprom_write(i, j, 0xff);

							}

							display_timer = TIMEOUT_10s;

						}

						/* Wgrywanie domyœlnych wartoœci */
						for(int i = 0; i <= MEM_LAST_SLOT; i++)
						{
							write_to_memory_slot(NUMBER_OF_EXERCISES, *reference_database, i);
							display_timer = TIMEOUT_10s;
						}

						done = true;

						led_on_off_state(1);
						put_on_display('E', 'E', 0, 'C', 'L');
						BUZZER_100ms;
						HAL_Delay(2000);


				}


				if(display_timer == 0)
				{
					led_on_off_state(0);
					done = false;
					break;
				}

		}
	}

}

void write_error(uint8_t type)
{

	char name_e[ERROR_SLOT_SIZE];

	/* Typy b³êdów:
	 *
	 * 0 - EEPROM read overflow
	 * 1 - bad data from eeprom
	 * 2 - massage time bad data
	 * 3 - massage direction bad data
	 * 4 - EEPROM write timeout
	 * 5 - EEPROM read timeout
	 * 6 - Too much exercises
	 * 7 - Hard fault occured
	 */

	switch(type)
	{

		case 0:
			strncpy(name_e, "EeOVF_____", ERROR_SLOT_SIZE);
		break;
		case 1:
			strncpy(name_e, "EeReadErr_", ERROR_SLOT_SIZE);
		break;
		case 2:
			strncpy(name_e, "EeMsTimes_", ERROR_SLOT_SIZE);
		break;
		case 3:
			strncpy(name_e, "EeMsDirs__", ERROR_SLOT_SIZE);
		break;
		case 4:
			strncpy(name_e, "EeWrTimOut", ERROR_SLOT_SIZE);
		break;
		case 5:
			strncpy(name_e, "EeRdTimOut", ERROR_SLOT_SIZE);
		break;
		case 6:
			strncpy(name_e, "EeExercOvr", ERROR_SLOT_SIZE);
		break;
		case 7:
			strncpy(name_e, "HardFault_", ERROR_SLOT_SIZE);
		break;
		default:
			asm("NOP");
		break;

	for(uint8_t i; i < ERROR_SLOT_SIZE; i++)eeprom_write((type*ERROR_SLOT_SIZE)+i, ERRS_MEMBLOCK, *name_e+i);



	}



}
