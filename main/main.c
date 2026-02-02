/*
 * Bilkode_SW15.c
 *
 * Created: 02-12-2025 10:53:50
 * Author : vikto
 */ 


#define F_CPU 16000000 //angiver, at programmet skal køre med en frekvens på 16 mHz, da mega2560 kan køre med den frekvens

#include <avr/io.h> //Bibloitek til alle vores hardware registre, som eksempelvis "DDRA"
#include <avr/interrupt.h> //Bruges til at enable interrupts, som sensore udnytter
#include <util/delay.h> //bibliotek til vores delay funktion

#include "sensor/sensor.h" //sørger for, at vi kan bruge funktionerne fra sensorene.
#include "user/user.h" //Sørger for, at vi kan bruge knap 7 til at starte hele bilen med
#include "user/switch_drivere/switch.h" //sørger for, at vi kan initiere knapperne på Mega2560
#include "motor/motor.h" //sørger for, at vi kan styre motoren
#include "lys/LysDrivers.h" //sørger for, at vi kan styre lys
#include "ekstra_drivere/led_drivere/led.h" //gør sådan, at vi kan bruge LED'erne
#include "lyd/Sound.h" //Gør sådan, at vi kan bruge højtaler og SOMO


volatile unsigned char sensor = 0; //laver en global værdi til vores sensor signal

ISR(INT2_vect) { //interrupt sekvens for vores refleksprint, som sidder på INT2 - PD2
	sensor++; //inkrementerer den globale værdi "sensor"
	disable_Interupts(); //slår interrupt fra på INT2 - PD2 (indgangsbenet)
	_delay_ms(200); //venter på, at bilen har kørt forbi begge refleksbrikker før at et nyt interrupts kan laves
	reset_Interrupt_Flag(); //nulstiller interrupts flaget og glemmer evt. gemte signaler fra sensor
	enable_Interupts(); //slår interrupt til igen på INT2 - PD2 og bilen er nu klar til næste sensorpar
}


int main(void) {
	
	init_sensor_interrupts(); //initiere vores sensorer og interrupt på INT2 - PD2.
	initSwitchPort(); //initiere trykknapperne og derved kan bilen startes med knap SW7
	PWM_init(); //initere motor og styring af motor
	initLEDport(); //initiere vores arduino_LED 
	initUART(); //initiere UART til kommunikation med SOMO II
	setVolume(); //skruer helt op for højtaleren
	
	LysInnit(); //initiere vores forlys og baglys
	head_off(); //slukker forlyset ved at slukke for pin, da der ingen spænding er over motoren endnu.
	Rear_off(); //slukker baglyset ved at slukke for pin, da der ingen spænding er over motoren endnu.
	
	while(start() == 0) { //tjekker om knap 7 er trykket ned
		//bliver her indtil trykknap 7 bliver aktiveret, som starter hele køre-sekvensen
	}
	turnOnLED(1); //tænder LED 1, som viser, at bilen er kommet ud af while loop og påbegyndt kørsel sekvens
	turnOnLED(2); //tænder LED 2, som viser, at bilen er kommet ud af while loop og påbegyndt kørsel sekvens
	
	playSoundStart(); //afspiller startlyd
	
	_delay_ms(4200); //venter til startlyden er færdig før motoren tændes
	
	sei(); //enabler globale interrupts. SKAL STÅ SOM DET SIDSTE INDEN vores MAIN while loop. MÅ IKKE RYKKES!!!!
	
	while (1) {
		
		if (sensor == 0) { //ved sensor 0 efter startlyd: -------------------------------------------------------
			
			head_on(); //tænder forlys
			
			Rear_on(); //tænder baglys
		
			forward(130,5.0,0); //forlæns acceleration
			
			while (sensor == 0) {
				//bliver her indtil ny sensor registreres
			}
			
		} else if (sensor == 1) { //ved sensor 1: ---------------------------------------------------------------
			
			playSoundPickup(); //afspiller pickup sound
			
			forward(170,5.0,0); // forlæns acceleration
			
			while (sensor == 1) {
				//bliver her indtil ny sensor registreres
			}
			
		} else if (sensor == 2) { //ved sensor 2: Sensor inden bakken ----------------------------------------
			
			playSoundPickup(); //afspiller pickup sound
			
			forward(195,5.0,0); //fuld forlæns acceleration til bakken
			
			while (sensor == 2) {
				//bliver her indtil ny sensor registreres
			}
		
		} else if (sensor == 3) { //ved sensor 3: ovenpå bakken -----------------------------------------
		
			playSoundJump(); //afspiller jump sound
			
			Braking(); //tænder bremselys
		
			forward(90,20.0,1); //forlæns deacceleration
	
			while (sensor == 3) {
				//bliver her indtil ny sensor registreres
			}
		
		} else if (sensor == 4) { //ved sensor 4: sensor efter bakken -------------------------------------------------
		
			playSoundPickup(); //afspiller pickup sound
		
			forward(90,10.0,1); //forlæns deaccleration
			
			_delay_ms(500); //venter 0,5 sek med at slukke bremselys
			
			Rear_on(); // tænder normal baglys
			
			while (sensor == 4) {
				//bliver her indtil ny sensor registreres
			}
		
		} else if (sensor == 5) { //ved sensor 5: ---------------------------------------------------------------
			
			playSoundPickup();//afspiller pickup sound
			
			forward(90,30.0,1); // holder farten
			
			while (sensor == 5) {
				//bliver her indtil ny sensor registreres
			}
		
		} else if (sensor == 6) { //ved sensor 6: nedbremsening af bilen før refleks 7 og begynd bak -------------
			
			playSoundPickup();//afspiller pickup sound
			
			Braking(); //tænder bremselys
			
			forward(0,50.0,1); //bremser bilen helt ned
			
			_delay_ms(500); //venter 0,5 sek med at slukke bremselys
			
			Rear_on(); //tænder normalt baglys
			
			backward(110,5.0,0); //start baklæns acceleration
			
			while (sensor == 6) {
				//bliver her indtil ny sensor registreres
			}
		
		} else if (sensor == 7) { //ved sensor 7 (6): bakkesekvens ---------------------------------------------------------------
		
			playSoundReverse();//afspiller reverse sound
		
			backward(110,5.0,0); //baglæns acceleation
			
			while (sensor == 7) {
				//bliver her indtil ny sensor registreres
			}
		
		} else if (sensor == 8) { //ved sensor 8 (5): bilen bremser og kører forlæns inden refleks 4 rammes------------------------
			
			playSoundBoost(); //afspiller boost sound
			
			Braking(); //tænder bremselys
			
			backward(0,55.0,1); //baglæns deacceleation
			
			_delay_ms(500); //venter 0,5 sek med at slukke bremselys
			
			Rear_on(); //tænder baglys
			
			forward(195,35.0,0); //forlæns acceleration
			
			while (sensor == 8) {
				//bliver her indtil ny sensor registreres
			}
		
		} else if (sensor == 9) { //ved sensor 9 (5): ---------------------------------------------------------------
		
			playSoundBoost(); //afspiller boost sound
			
			forward(195,25.0,0); // forlæns acceleration
			
			while (sensor == 9) {
				//bliver her indtil ny sensor registreres
			}
			
		} else if (sensor == 10) { //ved sensor 10 (6): ---------------------------------------------------------------
			
			playSoundBoost(); //afspiller boost sound
			
			forward(195,10.0,0); // forlæns acceleration

			while (sensor == 10) {
				//bliver her indtil ny sensor registreres
			}
		
		} else if (sensor == 11) { //ved sensor 11 (7): bremser bilen og standser  ---------------------------------------------------------------
			
			playSoundGoal(); //afspiller sound goal
			
			Braking(); //tænder bremselys
			
			forward(0,25.0,1); //standser bilen inden for målområdet
			
			head_off(); //slukker forlys
			
			_delay_ms(500); //venter 0,5 sek med at slukke baglyset
			
			Rear_off(); //slukker baglys
			
			while (sensor == 11) {
				//bliver her indtil ny sensor registreres
			}
		
		} else { //hvis sensorfejl --> (sensor > 11) så stopper bilen
			
			OCR3A = 0; //slukker for strømmen til motoren
			
			while(1) {
				toggleLED(0);
				toggleLED(1);
				toggleLED(2);
			}
			
		} //slutningen af if statements
	}//slutning af while (1) i kørselsprogrammet
} //slutningen af main program
	

