#ifndef STEPPER_MOTOR_H
#define STEPPER_MOTOR_H

#include"stm32f4xx.h"
#include"tim.h"

typedef enum
{
	STEPPER1=0,
	STEPPER2
}steppermotor;

typedef struct
{
	steppermotor motor;
	uint8_t speed;
	uint8_t enable;
	uint8_t dir ;
}stepper_cfg_t;

void stepper_Init(stepper_cfg_t cfg);
void stepper_Start(stepper_cfg_t cfg);
void stepper_Stop(stepper_cfg_t cfg);

#endif
