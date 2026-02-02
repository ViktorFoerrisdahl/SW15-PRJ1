/*
 * LysDrivers.c
 *
 * Created: 04-12-2025 12:28:53
 *  Author: jonas
 */ 
#define F_CPU 16000000

#include <avr/io.h>
#include <avr/interrupt.h>

void LysInnit()
{
	//initiering af forlys på port L ben 1
	DDRL |= (1<<PL1); //sætter pin 1 B til udgang, så forlys kan kontrolleres
	
	
	//initiering af baglys timer og udgangsben
	// Fast PWM, non-inverting OC2B
	TCCR2A = 0b00100011;   // COM2B1/COM2B0 = Pin styrring  / WGM21/WGM20 = PWM mode
	TCCR2B = 0b00000010;   // Prescaler = 8
	
	DDRH |= (1<<PH6); //sætter pin 6 på port H til udgang, så baglys kan kontrolleres
}

void head_on()
{
	PORTL |= (1<<PL1); //Forlys tændes
}

void head_off()
{
	PORTL &= ~(1 << PL1);//forlys slukkes
}

void Rear_on()
{
	//baglys tændes (20%)
	DDRH |= (1<<PH6); // tænder for udgangen på PH6
	OCR2B = 50; //svarer til 10 mA over baglyset
}
	
void Rear_off()
{
	DDRH &= ~(1 << PH6); //baglys slukkes ved at slukke for udgangen
}
	
void Braking()
{
	//baglys tænd (100%)
	DDRH |= (1<<PH6); // tænder for udgangen på PH6
	OCR2B = 255;  //svarer til 50 mA over baglyset
}