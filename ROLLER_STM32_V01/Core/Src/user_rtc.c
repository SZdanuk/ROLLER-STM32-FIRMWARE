/*
 * user_rtc.c
 *
 *  Created on: 24.11.2020
 *      Author: sebas
 */

#include "user_rtc.h"

/*

 * i2c delay info:
 *
 * Zak³adamy transmisje 100kHz
 * 1/100kHz = 10us
 *
 * zak³adamy asm("NOP") jako 1 cykl zegarowy.
 *
 * 1 cykl zegara -> 1/16MHz = 62.5ns
 *
 * 10us/62.5ns = 160 "nopów"
 *
 * Do weryfikacji na oscyloskopie

*/

#define I2C_DELAY_NOPS 4 // Najlepiej byloby uzaleznic od clocka systemowego -> to do?

void i2c_delay(void)
{

	for(uint16_t i = I2C_DELAY_NOPS ; i > 0 ; i--)
	{
		asm("NOP");
	}

}

void i2c_scl_to_output(void)
{

	//Bezposrednio na rejestrze
	//SCL to PC15	-> bity 30 i 31	MODER15
	//SDA to PC14	-> bity 28 i 29	MODER14

	//Aby ustawic jako wyjscie wpisujemy bitów 28 i 29 odpowiednio 1 i 0

	RTC_SDA_GPIO_Port->MODER	|=	 0x10000000;	//1 na poz. 28
	RTC_SDA_GPIO_Port->MODER	&=	~0x20000000;	//0 na poz. 29

}

void i2c_scl_to_input(void)
{

	//Aby ustawic jako wyjscie wpisujemy bitów 28 i 29 odpowiednio 0 i 0

	RTC_SDA_GPIO_Port->MODER	&=	~0x10000000;	//0 na poz. 28
	RTC_SDA_GPIO_Port->MODER	&=	~0x20000000;	//0 na poz. 29

}

void i2c_sda_to_output(void)
{

	//Aby ustawic jako wyjscie wpisujemy bitów 30 i 31 odpowiednio 1 i 0

	RTC_SDA_GPIO_Port->MODER	&=	~0x40000000;	//0 na poz. 30
	RTC_SDA_GPIO_Port->MODER	&=	~0x80000000;	//0 na poz. 31

}

void i2c_sda_to_input(void)
{

	//Aby ustawic jako wyjscie wpisujemy bitów 30 i 31 odpowiednio 0 i 0

	RTC_SDA_GPIO_Port->MODER	&=	~0x40000000;	//0 na poz. 30
	RTC_SDA_GPIO_Port->MODER	&=	~0x80000000;	//0 na poz. 31

}


void i2c_start(void)
{


		SCL_ON;
		i2c_delay();
		SDA_ON;
		i2c_delay();
		SDA_OFF;
		i2c_delay();
		SCL_OFF;
		i2c_delay();


}

void i2c_stop(void)
{


		SDA_OFF;
		i2c_delay();
		SCL_ON;
		i2c_delay();
		SDA_ON;
		i2c_delay();


}



bool i2c_tx(unsigned char data)
{
    /* An I2C output data is usually send out from bit 7 to 0 (MSB to LSB).
     * Implement this by shift one bit at each time,  set level as bit's value
     * and them make one SCL pulse.
     * Don't forget to add extra one pulse for slave's ACK */

    char x;
    static bool b ;

    // write data to slave
    for(x=8 ; x; x --)
    {
        if(data & 0x80)SDA_ON;    // 0x80 = 1000 0000, read from MSB
        else SDA_OFF;
        SCL_ON;                    // make SCL pulse
        data <<= 1 ;                 // make bits shift left, keep SDA high/low
        i2c_delay();				//Moj delay
        SCL_OFF;                    // one bit send finish
    }

    // Read ACK from slave
    SDA_ON;             // SDA need to be high, slave will pull SDA low
    SCL_ON;             // the 9th pulse of SCL
    i2c_delay();           // wait for slave
    //i2c_sda_to_input();	//Zobaczymy czy bedzie potrzebne manipulowanie we/wy
    b = SDA_READ;        // possible ACK bit, if b is 0, means successful data transport
    //i2c_sda_to_output();	//Zobaczymy czy bedzie potrzebne manipulowanie we/wy
    SCL_OFF;             // finish the 9th pulse
    return b;
}

uint8_t i2c_rx(char ack)
{
    /* An I2C input data is usually send out from bit 7 to 0 (MSB to LSB) by slave.
     * First we need to check if we can pull high SCL,
     *      make sure not under clock stretching.
     * Next put SDA value in the Low bit, and then shift left one bit at each time,
     *      and finish this pulse
     * In the end, send an ACK if there is another byte need to read */

    char x, d=0;
    SDA_ON;                     // initialize

    // Read from slave
    for(x=0 ; x< 8; x ++) {
        d <<= 1 ;                // move to next bit
         do {
            SCL_ON;            // master's SCL needs to always pull high?
         }
        while(SCL_READ == 0);       // wait for any SCL clock stretching
        i2c_delay();             // slave ready, SCL_IN back to high
        if(SDA_READ ) d |= 1 ;    // get data, and put into d
        //i2c_delay();    		//Moj delay
        SCL_OFF;                // finish this bit
    }

    // Send ACK back to slave
    if(ack) SDA_OFF;            // ACK value is 0
    else SDA_ON;
    SCL_ON;
    i2c_delay();                   // master need to send (N)ACK bit

    SCL_OFF;                     // SCL and SDA get initialize
    SDA_ON;
    return d ;
}


	/* Ta funkcja rtc_read() chyba w ogóle nie dzia³a */

rtc_time_t rtc_read()
{

	rtc_time_t rtc_time;
	uint8_t temp;

	//Z biblioteki

	/*

    i2c_start();                 // send start sequence

                                 // Write message about where is light sensor's address
    i2c_tx(0xE0 );               // SRF08 I2C address with R/W bit clear(write)
    i2c_tx(0x01 );               // SRF08 light sensor register address

                                 // Read message
    i2c_start();                 // send a restart sequence
    i2c_tx(0xE1 );               // SRF08 I2C address with R/W bit set(read)
    lightsensor = i2c_rx (1);     // get light sensor and send acknowledge. Internal register address will increment automatically.
    rangehigh = i2c_rx (1);      // get the high byte of the range and send acknowledge.
    rangelow = i2c_rx (0);       // get low byte of the range - note we don't acknowledge the last byte.
    i2c_stop();                 // send stop sequence
}

*/

	//i2c_start();                 // send start sequence

	                                 // Write message about where is light sensor's address
	//i2c_tx((RTC_I2C_ADDRESS<<1) & ~(0x01));               // SRF08 I2C address with R/W bit clear(write)
	//i2c_tx(0x01);               // adres -> 1 zawiera minuty, 2 zawiera godziny

	                                 // Read message
	i2c_start();                 // send a restart sequence
	//i2c_tx((RTC_I2C_ADDRESS<<1) | (0x01));               // SRF08 I2C address with R/W bit set(read)
	i2c_tx(RTC_I2C_ADDRESS+1);               // SRF08 I2C address with R/W bit set(read)
	rtc_time.minutes = i2c_rx (0);     // get light sensor and send acknowledge. Internal register address will increment automatically.
	// = i2c_rx (0);      // get the high byte of the range and send acknowledge.
	rtc_time.hours = i2c_rx (0);       // get low byte of the range - note we don't acknowledge the last byte.

	rtc_time.hours = i2c_rx (0);
	rtc_time.hours = i2c_rx (0);
	rtc_time.hours = i2c_rx (0);
	rtc_time.hours = i2c_rx (1);

	i2c_stop();

	//BCD w rtc_time nale¿y zmienic na czysty integer


	//Godzina

	temp = rtc_time.hours;

	rtc_time.hours	= (rtc_time.hours>>4);		//Przesuniecie o 4 bity w prawo (BCD dziesiêtne czêœci znajduj¹ siê na pozycjach D4 i D5 (datasheet).
	rtc_time.hours	&= 0x03;					//Kasujemy 6 górnych zbednych bitow
	rtc_time.hours	*=	10;						//Mno¿ymy razy 10 i otrzymujemy wartoœci dziesiêtne
	temp			&= 0x0F;					//Kasujemy w zmiennej temp 4 górne zbêdne bity i otrzymujemy wartoœci jednosci
	rtc_time.hours	+=	temp;					//Dodajemy jednosc do dziesiêtnych i otrzymujemy wynik

	//Minuty

	//Analogicznie jw.

	temp = rtc_time.minutes;

	rtc_time.minutes	= (rtc_time.minutes>>4);
	rtc_time.minutes	&= 0x07;	//5 bitów
	rtc_time.minutes	*=	10;
	temp				&= 0x0F;
	rtc_time.minutes	+=	temp;

	return rtc_time;

}

bool rtc_set(uint8_t hours, uint8_t minutes)
{

	uint8_t temp;
	rtc_time_t time;

	time.hours = hours;
	time.minutes = minutes;

	//BIN -> BCD

	temp = time.hours;
	time.hours = 	((time.hours/10)<<4);
	time.hours += 	temp%10;
	time.minutes &= 0x3F;	//Kasujemy dwa gorne bity bo sa niepotrzebne

	temp = time.minutes;
	time.minutes = 	((time.minutes/10)<<4);
	time.minutes += temp%10;
	time.minutes &= 0x7F;	//Kasujemy bit ST zeby nie zatrzymac oscylatora (dla bezp.)


/*
	i2c_start();
	i2c_tx((uint8_t)(RTC_I2C_ADDRESS<<1) & ~(0x01));
	i2c_tx(0x01);
	i2c_tx(time.minutes);
	i2c_tx(time.hours);
	i2c_stop();
	*/



	i2c_start();
	i2c_tx(0xD0+0);
	i2c_tx(0);
	i2c_tx(0x80); //Zapisujemy do rejestru sekund wartosc bitow¹ b1000 0000 (0x80) aby zresetowac oscylator. Poni¿ej zapiszemy b0000 0000 aby go odpalic
	i2c_tx(time.minutes);
	i2c_tx(time.hours);
	i2c_stop();

	HAL_Delay(1);

	i2c_start();
	i2c_tx(0xD0+0);
	i2c_tx(0);
	i2c_tx(0x00); //Zapisujemy do rejestru sekund wartosc bitow¹ b0000 0000 aby uruchomic oscylator po resecie.
	i2c_stop();





	return 0;
}

void rtc_get_and_display()
{

	static rtc_time_t time;
	uint8_t temp_minutes;
	uint8_t temp_hours;

	i2c_start();
	i2c_tx(0xD0+0);
	i2c_tx(0);
	i2c_start();
	i2c_tx(0xD0+1);
	time.minutes = i2c_rx(1);//Dwa razy zeby zacz¹c odczytywac rejestr minut
	time.minutes = i2c_rx(1);//Tu dopiero odczytujemy minuty
	time.hours = i2c_rx(0);
	i2c_stop();

	temp_minutes = (time.minutes >> 4);
	temp_hours = (time.hours >> 4);

	put_on_display((temp_hours & 0x03), (time.hours & 0x0F)%10, 1, (temp_minutes & 0x07), (time.minutes & 0x0F)%10);

}
