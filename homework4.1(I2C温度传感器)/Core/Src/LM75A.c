#include "LM75A.h"
#include "main.h"
HAL_StatusTypeDef LM75A_Init(){
    HAL_Delay(40);
}
HAL_StatusTypeDef LM75A_ReadTemperature(float *Temperature){
	uint8_t ReadBuffer[2];
	HAL_I2C_Mem_Read(&hi2c1,LM75A_ADDR,0x00,I2C_MEMADD_SIZE_8BIT,ReadBuffer,2,100);
	int16_t raw = (int16_t)(((uint16_t)ReadBuffer[0]<<8)+((uint16_t)ReadBuffer[1]));
	*Temperature = (float)(raw>>5)*0.125f;
}