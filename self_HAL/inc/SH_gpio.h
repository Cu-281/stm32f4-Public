#ifndef __SH_GPIO_H
#define __SH_GPIO_H
#include "stm32f4_common.h"
void SH_GPIO_SetPins(SH_GPIO_Port* port,uint32_t pins);
void SH_GPIO_ResetPins(SH_GPIO_Port* port,uint32_t pins);
void SH_GPIO_TogglePins(SH_GPIO_Port* port,uint32_t pins);
uint32_t SH_GPIO_ReadPins(SH_GPIO_Port* port, uint32_t pins);
void SH_GPIO_EnableInterrupt(SH_GPIO_Port* port, uint32_t pin); // 使能/禁用也是操作
void SH_GPIO_DisableInterrupt(SH_GPIO_Port* port, uint32_t pin);



#endif
