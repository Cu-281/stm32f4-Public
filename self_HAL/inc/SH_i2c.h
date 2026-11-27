#ifndef __SELF_I2_H
#define __SELF_I2_H
#include "stm32f4_common.h"

void SH_I2C_Start(SH_I2C* I2Cx);
void SH_I2C_Stop(SH_I2C* I2Cx);
void SH_I2C_Send7BitADDR(SH_I2C* I2Cx,uint8_t Address, uint8_t I2C_Direction);
void SH_I2C_SendData(SH_I2C* I2Cx,uint8_t Data);
uint8_t SH_I2C_ResiveData(SH_I2C* I2Cx);
bool SH_I2C_CheckEvent(SH_I2C* I2Cx,uint32_t EVENT);



#endif
