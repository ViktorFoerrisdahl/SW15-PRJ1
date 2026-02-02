/*
 * ArduinoPowerTilMotor.c
 *
 * Created: 01-12-2025 10:05:41
 * Author : jonas
 */ 

#include <avr/io.h>
#include <stdint.h>
#define F_CPU 16000000
#include <util/delay.h>
#include <avr/interrupt.h>
#include <stdbool.h>

volatile float globalSpeed = 90.0;


void D_output(bool state)
{
	if (state == true)
	PORTH |= (1 << PH3);     // 5V
	else
	PORTH &= ~(1 << PH3);    // 0V
}

// ===============================
// Funktion: PWM-init
// ===============================
void PWM_init()
{
	
    // OC3A = PE3 (PIN 5)
    DDRE |= (1 << PE3);

    // Relæ = PH3 (PIN 6)
    DDRH |= (1 << PH3);

    // Stop Timer 3 mens vi konfigurerer
    TCCR3A = 0;
    TCCR3B = 0;

    // Fast PWM, TOP = ICR3 (Mode 14)
    TCCR3A |= (1 << WGM31);
    TCCR3B |= (1 << WGM32) | (1 << WGM33);

    // Non-inverted output på OC3A
    TCCR3A |= (1 << COM3A1);

    // Prescaler = 8
    TCCR3B |= (1 << CS31);

    ICR3 = 199;      // TOP = 199 ? ca. 20 kHz
    OCR3A = 0;       // initial duty
}

//speed = hvor meget fart vi vil accelerere eller deccelerere til 
//factor = hvor hurtigt vi accelererer
//direction = standsning/bremsning mens man stadig kører i samme retning. 
//direction = 1 enabler altså sænkning af farten der går fra den gemte globale variabel globalSpeed til speed som er valgt som parameter.
void forward(float speed, float factor, int direction)
{
	//D_output = styring af relæ. 0 = frem
	D_output(false);
	
	if (direction == 0)
	{
        for (globalSpeed; globalSpeed < speed; globalSpeed++)
		{
			OCR3A = globalSpeed;
			globalSpeed = globalSpeed + factor;
			_delay_ms(30);
		}
		
	}else if (direction == 1)
	{
      for (globalSpeed; globalSpeed > speed; globalSpeed--)
	  {
	     OCR3A = globalSpeed;
		 globalSpeed = globalSpeed-factor;
		 _delay_ms(30);
	  }
	}
	
}

void backward(float speed, float factor, int direction)
{
	
	D_output(true); //D_output = styring af relæ. 1=tilbage
	
	if (direction == 0)
	{
        for (globalSpeed; globalSpeed < speed; globalSpeed++) {
			OCR3A = globalSpeed;
			globalSpeed = globalSpeed + factor;
			_delay_ms(30);
		}
	}
	else if (direction == 1)
	{
      for (globalSpeed; globalSpeed > speed; globalSpeed--)
	  {
	     OCR3A = globalSpeed;
		 globalSpeed = globalSpeed - factor;
		 _delay_ms(30);
	  }
	}
	
}



