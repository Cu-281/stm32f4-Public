#ifndef __SELF_I2_H
#define __SELF_I2_H
#include "stm32f4_common.h"

void SH_I2C_Start(SH_I2C* I2Cx);
void SH_I2C_Stop(SH_I2C* I2Cx);
void SH_I2C_Send7BitADDR(SH_I2C* I2Cx,uint8_t Address, uint8_t I2C_Direction);
void SH_I2C_SendData(SH_I2C* I2Cx,uint8_t Data);
uint8_t SH_I2C_ReceiveData(SH_I2C* I2Cx);
bool SH_I2C_CheckEvent(SH_I2C* I2Cx,uint32_t EVENT);
bool SH_I2C_CheckSingleFlag(SH_I2C* I2Cx,uint32_t flag);
void SH_I2C_ClearFlag(SH_I2C* I2Cx,uint32_t flag);
void SH_I2C_SoftReset(SH_I2C* I2Cx);
void SH_I2C_Reset(SH_I2C* I2Cx);
void SH_I2C_ACK(SH_I2C* I2Cx);
void SH_I2C_NACK(SH_I2C* I2Cx);
void SH_I2C_EV_ISR_Enable(SH_I2C* I2Cx);
void SH_I2C_EV_ISR_Disable(SH_I2C* I2Cx);
void SH_I2C_BUF_ISR_Enable(SH_I2C* I2Cx);
void SH_I2C_BUF_ISR_Disable(SH_I2C* I2Cx);
void SH_I2C_ERR_ISR_Enable(SH_I2C* I2Cx);
void SH_I2C_ERR_ISR_Disable(SH_I2C* I2Cx);
void SH_I2C_ALL_ISR_Enable(SH_I2C* I2Cx);
void SH_I2C_ALL_ISR_Disable(SH_I2C* I2Cx);
void SH_I2C_Enable(SH_I2C* I2Cx);
void SH_I2C_Disable(SH_I2C* I2Cx);

#endif
