/*
 * sensor.c
 *
 * Created: 02-12-2025 10:58:38
 *  Author: vikto
 */ 

#include <avr/io.h>
#include <avr/interrupt.h> //Bruges til at enable interrupts. så vores sensore virker.
#include "sensor.h"

void init_sensor_interrupts() {
	DDRD &= (0<<PD2); //sætter Pin 2 som input på port D, da INT2 sidder på port D
	EIMSK |= (1<<2); // Sætter INT2 til at enable interrupts
	EICRA = EICRA | 0b00110000; //sætter INT2 til at lave interrupts ved rising edge
}

void disable_Interupts() {
	EIMSK &= (0<<2); // Sætter INT2 til at enable interrupts
}

void enable_Interupts() {
	EIMSK |= (1<<2); // Sætter INT2 til at enable interrupts
} 

void reset_Interrupt_Flag() {
	EIFR = 0b00000100; //resetter INT 2 interrupt flag
}


//Denne kode herunder virker. Der er blot lavet en forkortelse
/*
void init_sensor_interrupts() {
	DDRD &= (0<<PD2); //sætter Pin 4 som input på port E, da INT4 sidder på port E
	EIMSK = EIMSK | 0b00000100; // Sætter INT2 til at enable interrupts
	EICRA = EICRA | 0b00110000; //sætter INT4 til at lave interrupts ved rising edge
}

void disable_Interupts() {
	EIMSK = EIMSK & 0b00000000; // Sætter INT4 til at disable interrupts
}

void enable_Interupts() {
	EIMSK = EIMSK | 0b00000100; // Sætter INT4 til at enable interrupts
}

void reset_Interrupt_Flag() {
	EIFR = 0b00000100; //resetter INT 4 interrupt flag
}
*/