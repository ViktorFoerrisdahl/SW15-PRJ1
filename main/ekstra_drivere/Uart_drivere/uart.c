/************************************************
* "uart.c":                                     *
* Implementation file for Mega2560 UART driver. *
* Using UART 0.                                 *
*                                               *
*************************************************/
#include <avr/io.h>
#include <stdlib.h>
#include "uart.h"

// Target CPU frequency
#define XTAL 16000000

/*************************************************************************
UART 0 initialization:
    Asynchronous mode. :D
    Baud rate = 9600. :D
    Data bits = 8. :D
    RX and TX enabled. :D
    No interrupts enabled. :D
    Number of Stop Bits = 1. :D
    No Parity. :D
*************************************************************************/
void InitUART()
{
	//Sætter interrupts fra via. bit 5-7. Sætter RX og TX til ved bit 3 og 4. Bit 2 sættes til 0 for at få 8 data bit.
	UCSR0B = 0b00011000;
	//Sætter asynkron mode på bit 6-7, Sætter partiet til disable på bit 4-5, sætter bit 3 til 0 så vi har 1 stop bit, 
	//Sætter bit 1-2 til 11 for at få 8 data bits.
	UCSR0C = 0b00000110;
	//sætter baud rate til 9600, da vi antager at frekvensen er 16MHz via formlen fra slide 30 lektion 11:
	//UBRR0 = (16000000 / (16*9600)) - 1 = 103
	UBRR0 = 103;
}

/*************************************************************************
  Returns 0 (FALSE), if the UART has NOT received a new character.
  Returns value <> 0 (TRUE), if the UART HAS received a new character.
*************************************************************************/
unsigned char CharReady() {
	// hvis bit 7 i UCSR0A er 1 betyder det, at der er modtaget et nyt tegn. 
	//Denne ANDES for at tjekke. Sender et true tilbage, hvis det er rigtigt.
	if ((UCSR0A & 0b10000000) != 0) { 
		return 1;
		} else {
		return 0;
		}
	}


/*************************************************************************
Awaits new character received.
Then this character is returned.
*************************************************************************/
char ReadChar()
{
	while ((UCSR0A & 0b10000000) == 0) {
		//Afventer herinde indtil bit 7 bliver 1, som den gør når der er modtaget et nyt tegn
	}
	return UDR0; //retunere den værdi, som er kommet ind på UDR0
}

/*************************************************************************
Awaits transmitter register ready.
Then send the character.
Parameter :
	Tegn : Character for sending. 
*************************************************************************/
void SendChar(char Tegn)
{
   while ((UCSR0A & 0b00100000) == 0) {
	   //bliver her indtil bit 5 er 1, som fortæller at den er klar til at sende et tegn ud via. UDR0
   }
   UDR0 = Tegn; //sender det tegn ud, som skrives i funktionen når den er klar til det.
}
	
/*************************************************************************
Sends 0 terminated string.
Parameter:
   Streng: Pointer to the string. 
*************************************************************************/
void SendString(char* Streng) {
	//vi laver en while løkke med en pointer, som peger på værdien for streng. Når denne ikke er 0 vil den sende vores
	// char ud via. sendChar funktionen. SendChar bruger den værdi, som pointeren peger på for at sende den korrekte ud.
	// Vi inkrementer streng for at få den næste værdi i arrayen og sende den ud. Den er 0 fikseret, hvilket betyder,
	// at den sidste værdi altid er 0 og derved ved vi, hvornår vores program skal stoppe.
	while (*Streng != 0) {  
		SendChar(*Streng);
		Streng++;
	}
}

/*************************************************************************
Converts the integer "Tal" to an ASCII string - and then sends this string
using the USART.
Makes use of the C standard library <stdlib.h>.
Parameter:
    Tal: The integer to be converted and sent. 
*************************************************************************/
void SendInteger(int16_t  Tal)
{
	//et array med 7 pladser, da vi bruger 16 bits tal, som kan være i værdien -32656 til 32656. Vi skal også have 
	// plads til et 0 til sidst. Ved minus har vi 6 tegn + 1 tegn for 0. Derfor skal array være 7 lang.
	char pladsholder[7];  
	
	itoa(Tal, pladsholder, 10); 
	// denne laver vores tal, som vi får som parameter om til ACSII 10 tals systemet. Derfor
	// skriver vi 10 til sidst, da vi gerne vil have det som 10 tals system. Vi gemmer disse nye værdier i vores streng
	//pladsholder, som nu har arrayplads 0, som en talværdi for det først tal vi sætter ind. 
	//eks: tal 147 bliver til "1", "4", "7" inde i vores array, som derefter sendes ud via. sendString funktionen:
	SendString(pladsholder);

}

void UdvidetInitUART(int32_t  BaudRate, uint8_t DataBit) 
{
	//Sætter interrupts fra via. bit 5-7. 
	//Sætter RX og TX til ved bit 3 og 4. 
	//Bit 2 sættes til 0 for at få mellem 5-8 data bit.
	UCSR0B = 0b00011000;
	//Sætter asynkron mode på bit 6-7, 
	//Sætter partiet til disable på bit 4-5, 
	//sætter bit 3 til 0 så vi har 1 stop bit,
	//Sætter foreløbigt bit 1-2 til 00 for at få 5 data bits. DETTE ÆNDRES HEREFTER TIL DET ØNSKET
	UCSR0C = 0b00000000;
	//Først laves en funktion, som bestemmer hvor bitsne skal sidde baseret på den ønsket databit:
	//Vi skal kun manipulere med bit 1-2. Hvis vi gerne vil have 5 databits, skal der stå 0 i bit 1-2.
	// Ergo kan vi lave en funktion, som tager vores input og minusser med 5 for at få den korrekte bit:
	//dog tjekker vi lige først om værdien for databit er mellem 5-8 med et IF-sætninger:
	
	if (DataBit <= 8 && DataBit >= 5) { //hvis værdien er mellem 5-8 fortsætter programmet
		DataBit = DataBit - 5; //funktionen bruges
		UCSR0C = ((UCSR0C | DataBit) << 1); // Vi starter med at OR vores UCSR0C for at få vores databit ind og 
		//derefter bit shifter vi 1 til venstre for at få DATA bits til at stå på bit 1-2.
	} else {
		return; //Retunere til main uden at udføre noget, da input er forkert,
		
	}
	//Vi antager at frekvensen er 16MHz og derved kan BAUD regnes ud via formlen fra slide 30 lektion 11:
	//UBRR0 = (16000000 / (16*BAUD rate)) - 1.
	//Dog kan BAUD rate kun være mellem 300-115200, som tjekkes med IF statements:
	if (BaudRate <= 115200 && BaudRate >= 300) {
		UBRR0 = (16000000 / (16 * BaudRate)) - 1;
	} else {
		return; //Retunere til main uden at udføre noget, da input er forkert,
	}
}
/************************************************************************/