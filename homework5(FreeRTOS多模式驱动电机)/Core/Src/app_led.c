#include "FreeRTOS.h"
#include "main.h"
#include "cmsis_os.h"
#include "adc.h"
#include "tim.h"
#include "usart.h"
#include "gpio.h"
#include "app_led.h"
#include "app_input.h"

#define  LED_ON HAL_GPIO_WritePin(GPIOC,GPIO_PIN_13,GPIO_PIN_RESET)
#define  LED_OFF HAL_GPIO_WritePin(GPIOC,GPIO_PIN_13,GPIO_PIN_SET)

void led(){
	while(1){
	  switch(key_mode){
	    case 0:LED_ON; vTaskDelay(500); LED_OFF; vTaskDelay(500); break;   //1Hz; default
		  case 2:LED_ON; vTaskDelay(100); LED_OFF; vTaskDelay(100); break;   //5Hz; uart mode
		  default:LED_ON; break;
		}
	  vTaskDelay(10);
  }
}