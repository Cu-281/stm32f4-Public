#include "SH_i2c.h"

void SH_I2C_Start(SH_I2C* I2Cx){
	I2C_GenerateSTART(I2Cx,ENABLE);
}

void SH_I2C_Stop(SH_I2C* I2Cx){
	I2C_GenerateSTOP(I2Cx,ENABLE);
}

void SH_I2C_Send7BitADDR(SH_I2C* I2Cx,uint8_t Address, uint8_t I2C_Direction){
	I2C_Send7bitAddress(I2Cx, Address, I2C_Direction);
}

void SH_I2C_SendData(SH_I2C* I2Cx,uint8_t Data){
	I2C_SendData(I2Cx, Data);
}

uint8_t SH_I2C_ResiveData(SH_I2C* I2Cx){
	I2C_ReceiveData( I2Cx);
}

bool SH_I2C_CheckEvent(SH_I2C* I2Cx,uint32_t EVENT){
	I2C_CheckEvent(I2Cx,EVENT);
}