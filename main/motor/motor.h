/*
 * motor.h
 *
 * Created: 01-12-2025 14:22:17
 *  Author: jonas
 */ 


#ifndef MOTOR_H_
#define MOTOR_H_

void D_output(uint8_t state);
void PWM_init();
void forward(float speed, float factor, int direction);
void backward(float speed, float factor, int direction);


#endif /* MOTOR_H_ */