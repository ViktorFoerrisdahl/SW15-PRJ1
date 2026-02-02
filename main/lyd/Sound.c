#define F_CPU 16000000UL
#include <avr/io.h>
#include <util/delay.h>
#include <string.h>

void SendChar(char bogstav) {
	while (!(UCSR0A & (1 << UDRE0)));
	
	UDR0 = bogstav;
}


void initUART() {
	// Siden vi bruger serial mode sætter vi baud rate til 9600, da det tillader asynkron serial kommunikation
	UBRR0H = (unsigned char)(103 >> 8);
	UBRR0L = (unsigned char)103;
	
	
	UCSR0B = (1 << TXEN0) | (1 << RXEN0); // Inititialisere TX og RX port 0
	
	UCSR0C = (1 << UCSZ01) | (1 << UCSZ00);
}


void SendCommand(uint8_t cmd, uint8_t feedback, uint8_t para1, uint8_t para2) {
	uint16_t checksum = 0xFFFF - (cmd + feedback + para1 + para2) + 1;
	
	//
	SendChar(0x7E);
	SendChar(cmd);
	SendChar(feedback);
	SendChar(para1);
	SendChar(para2);
	SendChar(checksum >> 8);
	SendChar(checksum & 0xFF);
	SendChar(0xEF);
	
}

void setVolume() {
	SendCommand(0x0C, 0x00, 0x00, 0x00); // Nulstiller lyd, sætter til 0, uden delay
	_delay_ms(1000);
	
	SendCommand(0x06, 0x00, 0x00, 0x1E); // Efter kort delay skrue op til max (30)
	_delay_ms(20);

}

void playSoundStart(){
	SendCommand(0x0F, 0x00, 0x01, 0x01); // Spiller folder 01, track 1
}

void playSoundPickup(){
	SendCommand(0x0F, 0x00, 0x01, 0x02); // Spiller folder 01, track 2
}

void playSoundJump(){
	SendCommand(0x0F, 0x00, 0x01, 0x03); // Spiller folder 01, track 3
}

void playSoundReverse(){
	SendCommand(0x0F, 0x00, 0x01, 0x04); // Spiller folder 01, track 4
}

void playSoundBoost(){
	SendCommand(0x0F, 0x00, 0x01, 0x05); // Spiller folder 01, track 5
}

void playSoundGoal() {
	SendCommand(0x0F, 0x00, 0x01, 0x06); // Spiller folder 01, track 6
}