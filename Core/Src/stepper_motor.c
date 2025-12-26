/*
 * StepMotor_lib.c
 *
 *  Created on: Apr 22, 2025
 *      Author: ilbeyli
 */


#include "stepper_motor.h"
#include"tim.h"
#define STEPS_PER_REV      200
#define MICROSTEPPING      16
#define GEAR_REDUCTION     5//for reduction
#define STEPS_PER_360      (STEPS_PER_REV * MICROSTEPPING )


void stepper_motor_init(m_cnfg_s *motor_conf, TIM_HandleTypeDef *tim_handle,uint32_t tim_channel, GPIO_TypeDef *dir_portx, uint32_t dir_pin){
	motor_conf->tim_handle = tim_handle;
	motor_conf->tim_channel= tim_channel;
	motor_conf->dir_portx = dir_portx;
	motor_conf->dir_pin = dir_pin;
	motor_conf->m_set.state = MOTOR_OFF;
	motor_conf->m_set.counter = 0;
	motor_conf->m_set.step = 0;

	}

void startMotor(m_cnfg_s* motor_conf, direction_e direction, int step, uint8_t speed)
{
    uint16_t speed_psc[8] = {7,6,5,4,3,2,1,0};

    if(motor_conf->m_set.state == MOTOR_OFF)
    {
        motor_conf->m_set.step = step;
        motor_conf->m_set.counter = 0;
        motor_conf->m_set.state = MOTOR_ON;

        motor_conf->m_set.start_psc  = 40;                 // slow start
        motor_conf->m_set.target_psc = speed_psc[speed-1]; // final speed
        motor_conf->m_set.cur_psc    = motor_conf->m_set.start_psc;
        motor_conf->m_set.accel_steps = step / 10;          // 25% accel

        TIM1->PSC = motor_conf->m_set.cur_psc;

        HAL_GPIO_WritePin(
            motor_conf->dir_portx,
            motor_conf->dir_pin,
            (direction == CW) ? GPIO_PIN_SET : GPIO_PIN_RESET
        );

        if(step > 0)
            HAL_TIM_PWM_Start_IT(motor_conf->tim_handle, motor_conf->tim_channel);
    }
}

void rotateAngle(m_cnfg_s *motor,float angle_deg,direction_e direction,uint8_t speed)
{
    int steps = (int)((angle_deg * STEPS_PER_360) / 360.0f);

    startMotor(motor, direction, steps,speed);
}


void stopMotor(m_cnfg_s *motor_conf){
	if (motor_conf->m_set.counter == motor_conf->m_set.step){
		HAL_TIM_PWM_Stop_IT(motor_conf->tim_handle, motor_conf->tim_channel);
		motor_conf->m_set.counter= 0;
		motor_conf->m_set.step= 0;
		motor_conf->m_set.state= MOTOR_OFF;
	}
}
