#include"stepper_motor.h"


void stepper_Init(stepper_cfg_t cfg)
{
	  HAL_GPIO_WritePin(LVL_OE_GPIO_Port, LVL_OE_Pin, RESET);
	  cfg.enable = 0;
	  cfg.dir = 0 ;
	  cfg.motor = STEPPER1;
	  cfg.speed = 20;
}

void stepper_Start(stepper_cfg_t cfg)
{
  HAL_TIM_Base_Init(&htim1);
  if(cfg.motor == STEPPER1)
  {
	  HAL_GPIO_WritePin(ENN1_GPIO_Port, ENN1_Pin, cfg.enable ? GPIO_PIN_SET:GPIO_PIN_RESET);
	  HAL_GPIO_WritePin(DIR1_GPIO_Port, DIR1_Pin, cfg.dir ? GPIO_PIN_SET:GPIO_PIN_RESET);
	   TIM1->CCR4 = TIM1->ARR * (cfg.speed * 0.01);
	   HAL_TIM_PWM_Start(&htim1, TIM_CHANNEL_1);
  }
  else
  {
	  HAL_GPIO_WritePin(ENN2_GPIO_Port, ENN2_Pin, cfg.enable ? GPIO_PIN_SET:GPIO_PIN_RESET);
	  HAL_GPIO_WritePin(DIR2_GPIO_Port, DIR2_Pin, cfg.dir ? GPIO_PIN_SET:GPIO_PIN_RESET);
	  TIM1->CCR4 = TIM1->ARR * (cfg.speed * 0.01);
	  HAL_TIM_PWM_Start(&htim1, TIM_CHANNEL_2);
  }
}

void stepper_Stop(stepper_cfg_t cfg)
{
	  if(cfg.motor == STEPPER1)
	  {
		 HAL_TIM_PWM_Stop(&htim1, TIM_CHANNEL_1);
	  }
	  else
	  {
		  HAL_TIM_PWM_Stop(&htim1, TIM_CHANNEL_2);
	  }

}
