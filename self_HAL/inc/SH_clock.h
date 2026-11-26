#ifndef __SH_CLOCK_H
#define __SH_CLOCK_H
#include "stm32f4_common.h"

void SH_Enable_Clock_GPIO(SH_GPIO_Port* port);
void SH_Disable_Clock_GPIO(SH_GPIO_Port* port);

void SH_Enable_Clock_TIM(SH_TIM* TIM);
void SH_Disable_Clock_TIM(SH_TIM* TIM);

void SH_Enable_Clock_I2C(SH_I2C* I2C);
void SH_Disable_Clock_I2C(SH_I2C* I2C);

#endif
