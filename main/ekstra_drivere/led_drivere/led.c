/****************************************
* "LED.C"                               *
* Implementation file for "LED driver"  *
* Version: MA                           *
****************************************/
#include <avr/io.h>
#define MAX_LED_NR 7

void initLEDport()
{
	DDRB = 0b11111111;
	PORTB = 0b00000000;
}

void turnOnLED(unsigned char led_nr)
{
	// Lokal variabel
	unsigned char mask;
	// Vi skal kun lave noget, hvis led_nr < 8
	if (led_nr <= MAX_LED_NR)
	{
		// Dan maske på basis af parameteren (led_nr)
		mask = 0b00000001 << led_nr;
		// Tænd den aktuelle lysdiode (de andre ændres ikke)
		PORTB = PINB | mask;
	}
}

void turnOffLED(unsigned char led_nr)
{
	// Lokal variabel
	unsigned char mask;
	// Vi skal kun lave noget, hvis led_nr < 8
	if (led_nr <= MAX_LED_NR)
	{
		// Dan maske på basis af parameteren (led_nr)
		mask = 0b00000001 << led_nr;
		// Tænd den aktuelle lysdiode (de andre ændres ikke)
		
		PORTB = PINB & ~mask;
	}
}

void toggleLED(unsigned char led_nr)
{
		// Lokal variabel
		unsigned char mask;
		// Vi skal kun lave noget, hvis led_nr < 8
		if (led_nr <= MAX_LED_NR)
		{
			// Dan maske på basis af parameteren (led_nr)
			mask = 0b00000001 << led_nr;
			// Tænd den aktuelle lysdiode (de andre ændres ikke)
			PORTB = PINB ^ mask;
		}
}