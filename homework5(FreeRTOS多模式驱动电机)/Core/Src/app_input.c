#include "FreeRTOS.h"
#include "main.h"
#include "cmsis_os.h"
#include "adc.h"
#include "tim.h"
#include "usart.h"
#include "gpio.h"
#include "app_input.h"

extern osThreadId_t Input_Handle;
volatile uint16_t raw = 0;
volatile uint8_t angle = 90;
volatile uint8_t key_flag = 0;
volatile uint8_t key_mode = 0;
volatile uint32_t key_tick = 0;

void Input_GetAngle(){
  HAL_ADC_Start(&hadc1);
	HAL_ADC_PollForConversion(&hadc1,10);
	raw = HAL_ADC_GetValue(&hadc1);
	angle = raw*180/4095;
	HAL_ADC_Stop(&hadc1);
}

void Input_GetMode(){
	if(key_flag == 1){
	  key_flag = 0;
	  if(HAL_GetTick() - key_tick > 20){
      key_mode = (key_mode+1)%3;
		  key_tick = HAL_GetTick();
	  }
  }
}

void input(void *argument){
	TickType_t lastWake_input = xTaskGetTickCount();
	while(1){
		Input_GetMode();
		if(key_mode == 1){Input_GetAngle();}
		vTaskDelayUntil(&lastWake_input,10);
	}
}

void HAL_GPIO_EXTI_Callback(uint16_t GPIO_Pin){
  if(GPIO_Pin == GPIO_PIN_1){
    key_flag = 1;
  }
}