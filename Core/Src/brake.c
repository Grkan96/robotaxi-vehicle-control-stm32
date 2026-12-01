/*
 * brake.c
 *
 * Multi-level brake actuation with a stepper motor.
 * brake_data 1..4: apply the brake by the given level, 5: release.
 * The TIM4 interrupt counts the step pulses and stops the motor.
 */
#include "main.h"
#include "brake.h"
extern TIM_HandleTypeDef htim4;
extern uint8_t request_brake, brake_buffer;
extern uint8_t fren_flag, brake_data, i, y, z;

void brake_function(void)
{
  if(fren_flag == 0)
	{
	  brake_data = brake_buffer;
	  brake_buffer = 0;
	}

  if (i == 0)
	{
	  HAL_GPIO_WritePin(GPIOE, step_direction_Pin, GPIO_PIN_SET);
	  if (brake_data == 1 || brake_data == 2 || brake_data == 3 || brake_data == 4)
	  {
		if (y < 3)
		{
		  HAL_TIM_PWM_Start(&htim4, TIM_CHANNEL_3);
  		  HAL_TIM_Base_Start_IT(&htim4);
		  __HAL_TIM_SET_COMPARE(&htim4, TIM_CHANNEL_3, 1);
		}
	  }
	}
  else if (i == 1)
  {
	if (brake_data == 1) {
					if (y < 4) {
						HAL_TIM_PWM_Start(&htim4, TIM_CHANNEL_3);
						HAL_TIM_Base_Start_IT(&htim4);
						__HAL_TIM_SET_COMPARE(&htim4, TIM_CHANNEL_3, 1);
					}
				}
				if (brake_data == 2) {
					if (y < 3) {
						HAL_TIM_PWM_Start(&htim4, TIM_CHANNEL_3);
						HAL_TIM_Base_Start_IT(&htim4);
						__HAL_TIM_SET_COMPARE(&htim4, TIM_CHANNEL_3, 1);
					}
				}
				if (brake_data == 3) {
					if (y < 2) {
						HAL_TIM_PWM_Start(&htim4, TIM_CHANNEL_3);
						HAL_TIM_Base_Start_IT(&htim4);
						__HAL_TIM_SET_COMPARE(&htim4, TIM_CHANNEL_3, 1);
					}
				}
			} else if (i == 2) {
				if (brake_data == 1) {
					if (y < 4) {
						HAL_TIM_PWM_Start(&htim4, TIM_CHANNEL_3);
						HAL_TIM_Base_Start_IT(&htim4);
						__HAL_TIM_SET_COMPARE(&htim4, TIM_CHANNEL_3, 1);
					}
				}

				else if (brake_data == 2) {
					if (y < 3) {
						HAL_TIM_PWM_Start(&htim4, TIM_CHANNEL_3);
						HAL_TIM_Base_Start_IT(&htim4);
						__HAL_TIM_SET_COMPARE(&htim4, TIM_CHANNEL_3, 1);
					}
				}

			}

			else if (i == 3) {
				if (brake_data == 1) {
					if (y <= 3) {
						HAL_TIM_PWM_Start(&htim4, TIM_CHANNEL_3);
						HAL_TIM_Base_Start_IT(&htim4);
						__HAL_TIM_SET_COMPARE(&htim4, TIM_CHANNEL_3, 1);
					}
				}
			}

			if (brake_data == 5) {
				if (y == 1) {
					HAL_GPIO_WritePin(GPIOE, step_direction_Pin, GPIO_PIN_RESET);
					brake_data = 1;
					HAL_TIM_PWM_Start(&htim4, TIM_CHANNEL_3);
					HAL_TIM_Base_Start_IT(&htim4);
					__HAL_TIM_SET_COMPARE(&htim4, TIM_CHANNEL_3, 1);
					i = i - 2;
					y = y - 2;
					z = z + 1;
				} else if (y == 2) {
					HAL_GPIO_WritePin(GPIOE, step_direction_Pin, GPIO_PIN_RESET);
					brake_data = 2;
					HAL_TIM_PWM_Start(&htim4, TIM_CHANNEL_3);
					HAL_TIM_Base_Start_IT(&htim4);
					__HAL_TIM_SET_COMPARE(&htim4, TIM_CHANNEL_3, 1);
					z = z + 1;
					i = i - 4;
					y = y - 4;
				} else if (y == 3) {
					HAL_GPIO_WritePin(GPIOE, step_direction_Pin, GPIO_PIN_RESET);
					brake_data = 3;
					HAL_TIM_PWM_Start(&htim4, TIM_CHANNEL_3);
					HAL_TIM_Base_Start_IT(&htim4);
					__HAL_TIM_SET_COMPARE(&htim4, TIM_CHANNEL_3, 1);
					z = z + 1;
					i = i - 6;
					y = y - 6;
				} else if (y == 4) {
					HAL_GPIO_WritePin(GPIOE, step_direction_Pin, GPIO_PIN_RESET);
					brake_data = 4;
					HAL_TIM_PWM_Start(&htim4, TIM_CHANNEL_3);
					HAL_TIM_Base_Start_IT(&htim4);
					__HAL_TIM_SET_COMPARE(&htim4, TIM_CHANNEL_3, 1);
					z = z + 1;
					i = i - 8;
					y = y - 8;
				}
			}
}
