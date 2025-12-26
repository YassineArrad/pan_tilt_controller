/*
 * StepMotor_lib.h
 *
 *  Created on: Apr 22, 2025
 *      Author: ilbeyli
 */

#ifndef INC_STEPPPER_MOTOR_H_
#define INC_STEPPPER_MOTOR_H_

#include "stm32f4xx.h"

typedef enum{
	CCW, // clockcounterwise
	CW   // clockwise
}direction_e;

typedef enum{
	MOTOR_ON,
	MOTOR_OFF
}state_e;

typedef struct{
	TIM_HandleTypeDef *tim_handle;
	uint32_t tim_channel;

	GPIO_TypeDef *dir_portx;
	uint32_t dir_pin;

	struct{
		int counter;
		int state;
		int step;

	    uint16_t cur_psc;
	    uint16_t target_psc;
	    uint16_t start_psc;
	    uint16_t accel_steps;
	}m_set;
}m_cnfg_s;

void stepper_motor_init(m_cnfg_s *motor_conf, TIM_HandleTypeDef *tim_handle,
		uint32_t tim_channel, GPIO_TypeDef *dir_portx, uint32_t dir_pin);

void startMotor(m_cnfg_s* motor_conf, direction_e direction, int step,uint8_t speed);

void stopMotor(m_cnfg_s *motor_conf);
void rotateAngle(m_cnfg_s *motor,float angle_deg,direction_e direction,uint8_t speed);

#endif /* INC_STEPMOTOR_LIB_H_ */
