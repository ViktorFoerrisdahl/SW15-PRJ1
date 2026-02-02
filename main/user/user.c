/*
 * user.c
 *
 * Created: 02-12-2025 13:21:06
 *  Author: vikto
 */ 

#include <avr/io.h>
#include "user.h"
#include "switch_drivere/switch.h"

int start() { //denne funktion holder øje med, om trykknap 7 er trykket ned eller ej.
	
	return (switchOn(1)); //retunere true, hvis knappen er trykket
	
}