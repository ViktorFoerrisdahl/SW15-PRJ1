/************************************
* "Switch.c"                        *
* Implementation for SWITCH driver. *
* Version: MA                       *
************************************/
#include <avr/io.h>

// Klargør switch-porten
void initSwitchPort()
{
	DDRA = 0b00000000;
}

// Læser alle switches samtidigt
unsigned char switchStatus()
{	
	return ~PINA;
}

// Returnerer TRUE, hvis switchen med nummeret
// "switch_nr" er aktiveret - ellers returneres FALSE
unsigned char switchOn(unsigned char switch_nr)
{
	unsigned char mask;
	if (switch_nr > 7)
	return 0;
	
	mask = 0b00000001 << switch_nr;
	if ((PINA & mask)==0) 
	return 1;
	else 
	return 0;
}
	