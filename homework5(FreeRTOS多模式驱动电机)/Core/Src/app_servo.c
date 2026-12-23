#include "FreeRTOS.h"
#include "main.h"
#include "cmsis_os.h"
#include "adc.h"
#include "tim.h"
#include "usart.h"
#include "gpio.h"
#include "app_servo.h"
#include "app_input.h"

#define SERVO_STEP 2

volatile uint16_t ccr = 1500;
static uint8_t angle_now = 90;

void servo(){
	TickType_t lastWake_servo = xTaskGetTickCount();
	HAL_TIM_PWM_Start(&htim1,TIM_CHANNEL_1);
	while(1){
		uint8_t target = (key_mode == 0) ? 90 : angle;
		if(angle_now < target){angle_now = (target - angle_now > SERVO_STEP) ? angle_now + SERVO_STEP : target;}
		else if(angle_now > target){angle_now = (angle_now - target > SERVO_STEP) ? angle_now - SERVO_STEP : target;}
		ccr = (uint16_t)(angle_now * 2000 / 180 + 500);
		__HAL_TIM_SET_COMPARE(&htim1,TIM_CHANNEL_1,ccr);
		vTaskDelayUntil(&lastWake_servo,20);
	}
}