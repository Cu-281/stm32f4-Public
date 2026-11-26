#include "SH_clock.h"

// 辅助：将 GPIO 端口指针转成 RCC 位掩码
static inline uint32_t GPIO_PortToRCC(SH_GPIO_Port* port) {
    if      (port == GPIOA) return RCC_AHB1Periph_GPIOA;
    else if (port == GPIOB) return RCC_AHB1Periph_GPIOB;
    else if (port == GPIOC) return RCC_AHB1Periph_GPIOC;
    else if (port == GPIOD) return RCC_AHB1Periph_GPIOD;
    else if (port == GPIOE) return RCC_AHB1Periph_GPIOE;
    else if (port == GPIOF) return RCC_AHB1Periph_GPIOF;
    else if (port == GPIOG) return RCC_AHB1Periph_GPIOG;
    else if (port == GPIOH) return RCC_AHB1Periph_GPIOH;
    else if (port == GPIOI) return RCC_AHB1Periph_GPIOI;
    else if (port == GPIOJ) return RCC_AHB1Periph_GPIOJ;
    else if (port == GPIOK) return RCC_AHB1Periph_GPIOK;
    else return 0;
}

void SH_Enable_Clock_GPIO(SH_GPIO_Port* port) {
    uint32_t t = GPIO_PortToRCC(port);
    if (t == 0) while (1) __NOP();
    RCC_AHB1PeriphClockCmd(t, ENABLE);
}

void SH_Disable_Clock_GPIO(SH_GPIO_Port* port) {
    uint32_t t = GPIO_PortToRCC(port);
    if (t == 0) while (1) __NOP();
    RCC_AHB1PeriphClockCmd(t, DISABLE);
}

// TIM 辅助函数
static inline uint8_t TIM_GetBusAndRCC(SH_TIM* TIM, uint32_t* rcc) {
    if      (TIM == TIM1)  { *rcc = RCC_APB2Periph_TIM1;  return 2; }
    else if (TIM == TIM2)  { *rcc = RCC_APB1Periph_TIM2;  return 1; }
    else if (TIM == TIM3)  { *rcc = RCC_APB1Periph_TIM3;  return 1; }
    else if (TIM == TIM4)  { *rcc = RCC_APB1Periph_TIM4;  return 1; }
    else if (TIM == TIM5)  { *rcc = RCC_APB1Periph_TIM5;  return 1; }
    else if (TIM == TIM6)  { *rcc = RCC_APB1Periph_TIM6;  return 1; }
    else if (TIM == TIM7)  { *rcc = RCC_APB1Periph_TIM7;  return 1; }
    else if (TIM == TIM8)  { *rcc = RCC_APB2Periph_TIM8;  return 2; }
    else if (TIM == TIM9)  { *rcc = RCC_APB2Periph_TIM9;  return 2; }
    else if (TIM == TIM10) { *rcc = RCC_APB2Periph_TIM10; return 2; }
    else if (TIM == TIM11) { *rcc = RCC_APB2Periph_TIM11; return 2; }
    else if (TIM == TIM12) { *rcc = RCC_APB1Periph_TIM12; return 1; }
    else if (TIM == TIM13) { *rcc = RCC_APB1Periph_TIM13; return 1; }
    else if (TIM == TIM14) { *rcc = RCC_APB1Periph_TIM14; return 1; }
    else return 0;
}

void SH_Enable_Clock_TIM(SH_TIM* TIM) {
    uint32_t rcc = 0;
    uint8_t bus = TIM_GetBusAndRCC(TIM, &rcc);
    if (bus == 0 || rcc == 0) while (1) __NOP();
    if (bus == 1) RCC_APB1PeriphClockCmd(rcc, ENABLE);
    else          RCC_APB2PeriphClockCmd(rcc, ENABLE);
}

void SH_Disable_Clock_TIM(SH_TIM* TIM) {
    uint32_t rcc = 0;
    uint8_t bus = TIM_GetBusAndRCC(TIM, &rcc);
    if (bus == 0 || rcc == 0) while (1) __NOP();
    if (bus == 1) RCC_APB1PeriphClockCmd(rcc, DISABLE);
    else          RCC_APB2PeriphClockCmd(rcc, DISABLE);
}

//I2C辅助
static inline uint32_t I2Cx_To_RCC(SH_I2C* I2Cx){
	if(I2Cx == I2C1){return RCC_APB1Periph_I2C1;}
	else if(I2Cx == I2C2){return RCC_APB1Periph_I2C2;}
	else if(I2Cx == I2C3){return RCC_APB1Periph_I2C3;}
	else return 0;
}

void SH_Enable_Clock_I2C(SH_I2C* I2Cx){
	uint32_t t = I2Cx_To_RCC(I2Cx);
    if (t == 0) while (1) __NOP();
    RCC_APB1PeriphClockCmd(t, ENABLE);
}

void SH_Disable_Clock_I2C(SH_I2C* I2Cx){
	uint32_t t = I2Cx_To_RCC(I2Cx);
    if (t == 0) while (1) __NOP();
    RCC_APB1PeriphClockCmd(t, DISABLE);
}
