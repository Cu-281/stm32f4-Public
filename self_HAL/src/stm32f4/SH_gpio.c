#include "SH_gpio.h"
void SH_GPIO_SetPins(SH_GPIO_Port* port, uint32_t pins) {
    port->BSRR = pins;          // 高16位写0，低16位写1置位
}

void SH_GPIO_ResetPins(SH_GPIO_Port* port, uint32_t pins) {
    port->BSRR = (pins << 16);  // 高16位写1复位
}

void SH_GPIO_TogglePins(SH_GPIO_Port* port, uint32_t pins) {
    port->ODR ^= pins;          // 异或翻转
}

uint32_t SH_GPIO_ReadPins(SH_GPIO_Port* port, uint32_t pins) {
    return (port->IDR & pins);  // 返回指定引脚的实际电平
}
void SH_GPIO_EnableInterrupt(SH_GPIO_Port* port, uint32_t pin) // 使能/禁用也是操作
{
	EXTI->IMR |= (uint16_t)pin;
}
void SH_GPIO_DisableInterrupt(SH_GPIO_Port* port, uint32_t pin)
{
	EXTI->IMR &= ~(uint16_t)pin;
}
