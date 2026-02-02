/*
*Sound
* Created by Rasmus
*/

void SendChar(char bogstav);
void initUART();
void SendCommand(uint8_t cmd, uint8_t feedback, uint8_t para1, uint8_t para2);
void setVolume();
void playSoundStart();
void playSoundPickup();
void playSoundJump();
void playSoundReverse();
void playSoundBoost();
void playSoundGoal();
