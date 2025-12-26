/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file           : main.c
  * @brief          : Main program body
  ******************************************************************************
  * @attention
  *
  * Copyright (c) 2025 STMicroelectronics.
  * All rights reserved.
  *
  * This software is licensed under terms that can be found in the LICENSE file
  * in the root directory of this software component.
  * If no LICENSE file comes with this software, it is provided AS-IS.
  *
  ******************************************************************************
  */
/* USER CODE END Header */
/* Includes ------------------------------------------------------------------*/
#include "main.h"
#include "can.h"
#include "i2c.h"
#include "spi.h"
#include "tim.h"
#include "usart.h"
#include "gpio.h"

/* Private includes ----------------------------------------------------------*/
/* USER CODE BEGIN Includes */
#include"stepper_motor.h"
#include"cmd_parser.h"
#include <string.h>
#define PACKET_SIZE 7

uint8_t rx_data[PACKET_SIZE];
uint8_t rx_buffer[PACKET_SIZE];
uint8_t rx_index = 0;

/* USER CODE END Includes */

/* Private typedef -----------------------------------------------------------*/
/* USER CODE BEGIN PTD */

/* USER CODE END PTD */

/* Private define ------------------------------------------------------------*/
/* USER CODE BEGIN PD */


/* USER CODE END PD */

/* Private macro -------------------------------------------------------------*/
/* USER CODE BEGIN PM */

/* USER CODE END PM */

/* Private variables ---------------------------------------------------------*/

/* USER CODE BEGIN PV */
m_cnfg_s stepperMotor;
uint8_t cmd_once = 0 ;
uint8_t parsed[2]={0};
uint8_t rs_flag = 0;

/* USER CODE END PV */

/* Private function prototypes -----------------------------------------------*/
void SystemClock_Config(void);
/* USER CODE BEGIN PFP */

/* USER CODE END PFP */

/* Private user code ---------------------------------------------------------*/
/* USER CODE BEGIN 0 */
void HAL_TIM_PWM_PulseFinishedCallback(TIM_HandleTypeDef *htim)
{
    if(htim->Instance == TIM1)
    {
    	stepperMotor.m_set.counter++;

        uint32_t s = stepperMotor.m_set.counter;
        uint32_t total = stepperMotor.m_set.step;
        uint32_t accel = stepperMotor.m_set.accel_steps;

        // ACCELERATION
        if(s < accel)
        {
            if(stepperMotor.m_set.cur_psc > stepperMotor.m_set.target_psc)
            	stepperMotor.m_set.cur_psc--;
        }
        // DECELERATION
        else if(s > (total - accel))
        {
            if(stepperMotor.m_set.cur_psc < stepperMotor.m_set.start_psc)
            	stepperMotor.m_set.cur_psc++;
        }

        TIM1->PSC = stepperMotor.m_set.cur_psc;

        if(stepperMotor.m_set.counter >= stepperMotor.m_set.step)
        {
            stopMotor(&stepperMotor);
        }
    }
}


void HAL_UART_RxCpltCallback(UART_HandleTypeDef *huart)
{
    if (huart->Instance == USART3)
    {
    	cmd_once = 1;
    	HAL_UART_Receive_IT(&huart3, rx_buffer, PACKET_SIZE);
    }
//    if(huart->Instance == USART2)
//    {
//    	HAL_UART_Receive_IT(&huart2, rx_data, PACKET_SIZE);
//    }
    if(huart->Instance == USART1)
    {
    	HAL_UART_Receive_IT(&huart1, rx_data, PACKET_SIZE);
    }
}


/* USER CODE END 0 */

/**
  * @brief  The application entry point.
  * @retval int
  */
int main(void)
{

  /* USER CODE BEGIN 1 */
//	stepper_cfg_t cfg_1 = { .motor=STEPPER1 , .enable = 1 , .dir=1, .speed=1};
//	stepper_cfg_t cfg_2 = { .motor=STEPPER2 , .enable = 1 , .dir=1, .speed=50};

  /* USER CODE END 1 */

  /* MCU Configuration--------------------------------------------------------*/

  /* Reset of all peripherals, Initializes the Flash interface and the Systick. */
  HAL_Init();

  /* USER CODE BEGIN Init */
  stepper_motor_init(&stepperMotor, &htim1, TIM_CHANNEL_1,DIR1_GPIO_Port,DIR1_Pin);

  /* USER CODE END Init */

  /* Configure the system clock */
  SystemClock_Config();

  /* USER CODE BEGIN SysInit */

  /* USER CODE END SysInit */

  /* Initialize all configured peripherals */
  MX_GPIO_Init();
  MX_USART3_UART_Init();
  MX_CAN1_Init();
  MX_I2C1_Init();
  MX_SPI2_Init();
  MX_TIM1_Init();
  MX_UART4_Init();
  MX_UART5_Init();
  MX_USART1_UART_Init();
  MX_USART2_UART_Init();
  MX_USART6_UART_Init();
  MX_I2C3_Init();
  /* USER CODE BEGIN 2 */
//  startMotor(&stepperMotor, CW, 3200);
  HAL_GPIO_WritePin(LVL_OE_GPIO_Port, LVL_OE_Pin, 0);
  HAL_GPIO_WritePin(ENN1_GPIO_Port,ENN1_Pin, 0);
//  HAL_UART_Receive_IT(&huart3, &rx_data, 1);
  HAL_UART_Receive_IT(&huart3, rx_buffer, PACKET_SIZE);
//  HAL_UART_Receive_IT(&huart2,rx_data,PACKET_SIZE);
  HAL_UART_Receive_IT(&huart1,rx_data,PACKET_SIZE);
//  stepper_Stop(cfg_1);

  /* USER CODE END 2 */

  /* Infinite loop */
  /* USER CODE BEGIN WHILE */
  while (1)
  {
	  parse_command(rx_buffer, parsed);
	  if(parsed[0] == CMD_UP && cmd_once == 1 ){
		  rotateAngle(&stepperMotor, 45, CW,parsed[1]);
		  rx_buffer[3]=0;
//		  HAL_UART_Transmit_IT(&huart1, rx_buffer, PACKET_SIZE);
		  HAL_UART_Transmit_IT(&huart2, rx_buffer, PACKET_SIZE);
		  cmd_once = 0;
	  }
    /* USER CODE END WHILE */

    /* USER CODE BEGIN 3 */
  }
  /* USER CODE END 3 */
}

/**
  * @brief System Clock Configuration
  * @retval None
  */
void SystemClock_Config(void)
{
  RCC_OscInitTypeDef RCC_OscInitStruct = {0};
  RCC_ClkInitTypeDef RCC_ClkInitStruct = {0};

  /** Configure the main internal regulator output voltage
  */
  __HAL_RCC_PWR_CLK_ENABLE();
  __HAL_PWR_VOLTAGESCALING_CONFIG(PWR_REGULATOR_VOLTAGE_SCALE1);

  /** Initializes the RCC Oscillators according to the specified parameters
  * in the RCC_OscInitTypeDef structure.
  */
  RCC_OscInitStruct.OscillatorType = RCC_OSCILLATORTYPE_HSE;
  RCC_OscInitStruct.HSEState = RCC_HSE_ON;
  RCC_OscInitStruct.PLL.PLLState = RCC_PLL_ON;
  RCC_OscInitStruct.PLL.PLLSource = RCC_PLLSOURCE_HSE;
  RCC_OscInitStruct.PLL.PLLM = 4;
  RCC_OscInitStruct.PLL.PLLN = 128;
  RCC_OscInitStruct.PLL.PLLP = RCC_PLLP_DIV2;
  RCC_OscInitStruct.PLL.PLLQ = 4;
  if (HAL_RCC_OscConfig(&RCC_OscInitStruct) != HAL_OK)
  {
    Error_Handler();
  }

  /** Initializes the CPU, AHB and APB buses clocks
  */
  RCC_ClkInitStruct.ClockType = RCC_CLOCKTYPE_HCLK|RCC_CLOCKTYPE_SYSCLK
                              |RCC_CLOCKTYPE_PCLK1|RCC_CLOCKTYPE_PCLK2;
  RCC_ClkInitStruct.SYSCLKSource = RCC_SYSCLKSOURCE_PLLCLK;
  RCC_ClkInitStruct.AHBCLKDivider = RCC_SYSCLK_DIV2;
  RCC_ClkInitStruct.APB1CLKDivider = RCC_HCLK_DIV2;
  RCC_ClkInitStruct.APB2CLKDivider = RCC_HCLK_DIV1;

  if (HAL_RCC_ClockConfig(&RCC_ClkInitStruct, FLASH_LATENCY_2) != HAL_OK)
  {
    Error_Handler();
  }

  /** Enables the Clock Security System
  */
  HAL_RCC_EnableCSS();
}

/* USER CODE BEGIN 4 */

/* USER CODE END 4 */

/**
  * @brief  This function is executed in case of error occurrence.
  * @retval None
  */
void Error_Handler(void)
{
  /* USER CODE BEGIN Error_Handler_Debug */
  /* User can add his own implementation to report the HAL error return state */
  __disable_irq();
  while (1)
  {
  }
  /* USER CODE END Error_Handler_Debug */
}

#ifdef  USE_FULL_ASSERT
/**
  * @brief  Reports the name of the source file and the source line number
  *         where the assert_param error has occurred.
  * @param  file: pointer to the source file name
  * @param  line: assert_param error line source number
  * @retval None
  */
void assert_failed(uint8_t *file, uint32_t line)
{
  /* USER CODE BEGIN 6 */
  /* User can add his own implementation to report the file name and line number,
     ex: printf("Wrong parameters value: file %s on line %d\r\n", file, line) */
  /* USER CODE END 6 */
}
#endif /* USE_FULL_ASSERT */
