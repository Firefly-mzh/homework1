#include "FreeRTOS.h"
#include "main.h"
#include "cmsis_os.h"
#include "adc.h"
#include "tim.h"
#include "usart.h"
#include "gpio.h"
#include "app_uart.h"
#include "CRCs.h"
#include "app_input.h"

uint8_t Rx_Data[3];
volatile uint8_t flag = 0;

void Transform_Angle(void){
	if (Rx_Data[0] == 0xA5 && CRC08_Verify(Rx_Data, 3)) {
    angle = Rx_Data[1];
		flag = 1;
  }
}

void uart(){
  HAL_UART_Receive_IT(&huart1,Rx_Data,3);
	while(1){
	  if(flag == 1){
		  flag = 0;
		  uint8_t a = (uint8_t)angle;
			HAL_UART_Transmit(&huart1,&a,1,10);
		}
		vTaskDelay(10);
	}
}

void HAL_UART_RxCpltCallback(UART_HandleTypeDef *huart)
{
    if (huart->Instance == USART1) {
        if(key_mode == 2){Transform_Angle();}
        HAL_UART_Receive_IT(&huart1, Rx_Data, 3);
    }
}