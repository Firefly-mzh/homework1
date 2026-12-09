#ifndef INC_LM75A_H
#define INC_LM75A_H

#include "i2c.h"

#define LM75A_ADDR (0x48 << 1)
HAL_StatusTypeDef LM75A_ReadTemperature(float *Temperature);
HAL_StatusTypeDef LM75A_Init(void);

#endif // INC_LM75A_H