#ifndef __SH_TIM_H
#define __SH_TIM_H
#include "stm32f4_common.h"
// 计数寄存器
uint32_t SH_TIM_GetCount(SH_TIM* TIM);
void     SH_TIM_SetCount(SH_TIM* TIM, uint32_t count);

// 比较寄存器（捕获/比较通道 1~4）
uint32_t SH_TIM_GetCompare(SH_TIM* TIM, uint8_t channel);
void     SH_TIM_SetCompare(SH_TIM* TIM, uint8_t channel, uint32_t compare);

// 自动重载寄存器（可选）
uint32_t SH_TIM_GetAutoreload(SH_TIM* TIM);
void     SH_TIM_SetAutoreload(SH_TIM* TIM, uint32_t autoreload);

// 预分频器（可选）
uint32_t SH_TIM_GetPrescaler(SH_TIM* TIM);
void     SH_TIM_SetPrescaler(SH_TIM* TIM, uint32_t prescaler);

// 状态标志（更新、捕获等）
uint8_t  SH_TIM_GetFlagStatus(SH_TIM* TIM, uint32_t flag);
void     SH_TIM_ClearFlag(SH_TIM* TIM, uint32_t flag);

// 计数器使能（快速开关）
void     SH_TIM_Enable(SH_TIM* TIM);
void     SH_TIM_Disable(SH_TIM* TIM);

void SH_TIM_PWMEnable(SH_TIM* TIM);
void SH_TIM_PWMDisable(SH_TIM* TIM);

#endif





