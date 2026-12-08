#include "SH_i2c.h"

void SH_I2C_Start(SH_I2C* I2Cx){
	I2C_GenerateSTART(I2Cx,ENABLE);
}

void SH_I2C_Stop(SH_I2C* I2Cx){
	I2C_GenerateSTOP(I2Cx,ENABLE);
}

void SH_I2C_Send7BitADDR(SH_I2C* I2Cx,uint8_t Address, uint8_t I2C_Direction){
	I2C_Send7bitAddress(I2Cx, (Address << 1), I2C_Direction);
}

void SH_I2C_SendData(SH_I2C* I2Cx,uint8_t Data){
	I2C_SendData(I2Cx, Data);
}

uint8_t SH_I2C_ReceiveData(SH_I2C* I2Cx){
	return I2C_ReceiveData( I2Cx);
}

bool SH_I2C_CheckEvent(SH_I2C* I2Cx,uint32_t EVENT){
	return I2C_CheckEvent(I2Cx,EVENT);
}

bool SH_I2C_CheckSingleFlag(SH_I2C* I2Cx,uint32_t flag){
	return I2C_GetFlagStatus(I2Cx,flag);
}

void SH_I2C_ClearFlag(SH_I2C* I2Cx,uint32_t flag){
	I2C_ClearFlag(I2Cx,flag);
}

void SH_I2C_SoftReset(SH_I2C* I2Cx){
	I2C_SoftwareResetCmd(I2Cx,ENABLE);
	for(volatile int i = 0; i < 100; i++); 
	I2C_SoftwareResetCmd(I2Cx,DISABLE);
}

void SH_I2C_Reset(SH_I2C* I2Cx){
	I2C_DeInit(I2Cx);
}

void SH_I2C_ACK(SH_I2C* I2Cx){
	I2C_AcknowledgeConfig(I2Cx,ENABLE);
}

void SH_I2C_NACK(SH_I2C* I2Cx){
	I2C_AcknowledgeConfig(I2Cx,DISABLE);
}

void SH_I2C_EV_ISR_Enable(SH_I2C* I2Cx){
	I2C_ITConfig(I2Cx,I2C_IT_EVT,ENABLE);
}

void SH_I2C_EV_ISR_Disable(SH_I2C* I2Cx){
	I2C_ITConfig(I2Cx,I2C_IT_EVT,DISABLE);
}

void SH_I2C_BUF_ISR_Enable(SH_I2C* I2Cx){
	I2C_ITConfig(I2Cx,I2C_IT_BUF,ENABLE);
}

void SH_I2C_BUF_ISR_Disable(SH_I2C* I2Cx){
	I2C_ITConfig(I2Cx,I2C_IT_BUF,DISABLE);
}

void SH_I2C_ERR_ISR_Enable(SH_I2C* I2Cx){
	I2C_ITConfig(I2Cx,I2C_IT_ERR,ENABLE);
}

void SH_I2C_ERR_ISR_Disable(SH_I2C* I2Cx){
	I2C_ITConfig(I2Cx,I2C_IT_ERR,DISABLE);
}

void SH_I2C_ALL_ISR_Enable(SH_I2C* I2Cx){
	I2C_ITConfig(I2Cx,I2C_IT_EVT | I2C_IT_BUF | I2C_IT_ERR,ENABLE);
}

void SH_I2C_ALL_ISR_Disable(SH_I2C* I2Cx){
	I2C_ITConfig(I2Cx,I2C_IT_EVT | I2C_IT_BUF | I2C_IT_ERR,DISABLE);
}

void SH_I2C_Enable(SH_I2C* I2Cx){
	I2C_Cmd(I2Cx,ENABLE);
}
void SH_I2C_Disable(SH_I2C* I2Cx){
	I2C_Cmd(I2Cx,DISABLE);
}

