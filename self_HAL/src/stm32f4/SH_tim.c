#include "SH_tim.h"

/* 计数寄存器 */
uint32_t SH_TIM_GetCount(SH_TIM* TIM) {
    return TIM->CNT;
}

void SH_TIM_SetCount(SH_TIM* TIM, uint32_t count) {
    TIM->CNT = count;
}

/* 比较寄存器（通道 1~4） */
static uint32_t* TIM_GetCCR_Ptr(SH_TIM* TIM, uint8_t ch) {
    switch (ch) {
        case 1: return (uint32_t*)&TIM->CCR1;
        case 2: return (uint32_t*)&TIM->CCR2;
        case 3: return (uint32_t*)&TIM->CCR3;
        case 4: return (uint32_t*)&TIM->CCR4;
        default: return NULL;
    }
}

uint32_t SH_TIM_GetCompare(SH_TIM* TIM, uint8_t channel) {
    uint32_t* p = TIM_GetCCR_Ptr(TIM, channel);
    return p ? *p : 0;
}

void SH_TIM_SetCompare(SH_TIM* TIM, uint8_t channel, uint32_t compare) {
    uint32_t* p = TIM_GetCCR_Ptr(TIM, channel);
    if (p) *p = compare;
}

/* 自动重载寄存器 */
uint32_t SH_TIM_GetAutoreload(SH_TIM* TIM) {
    return TIM->ARR;
}

void SH_TIM_SetAutoreload(SH_TIM* TIM, uint32_t autoreload) {
    TIM->ARR = autoreload;
}

/* 预分频器 */
uint32_t SH_TIM_GetPrescaler(SH_TIM* TIM) {
    return TIM->PSC;
}

void SH_TIM_SetPrescaler(SH_TIM* TIM, uint32_t prescaler) {
    TIM->PSC = prescaler;
}

/* 状态标志 */
uint8_t SH_TIM_GetFlagStatus(SH_TIM* TIM, uint32_t flag) {
    return (TIM->SR & flag) ? 1 : 0;
}

void SH_TIM_ClearFlag(SH_TIM* TIM, uint32_t flag) {
    TIM->SR = (uint16_t)(~flag);   // 写1清零（参考手册：SR 位写0无影响）
}

/* 计数器使能 */
void SH_TIM_Enable(SH_TIM* TIM)
{
	//TIM->CR1 |= TIM_CR1_CEN;
	TIM_Cmd(TIM,ENABLE);
}

void SH_TIM_Disable(SH_TIM* TIM)
{
	TIM->CR1 &= ~(uint16_t)TIM_CR1_CEN;
}

void SH_TIM_PWMEnable(SH_TIM* TIM)
{
	TIM_CtrlPWMOutputs(TIM1, ENABLE);
}

void SH_TIM_PWMDisable(SH_TIM* TIM)
{
	TIM_CtrlPWMOutputs(TIM1, DISABLE);
}
