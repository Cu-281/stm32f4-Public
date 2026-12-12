#ifndef __CONTROLLINK_H
#define __CONTROLLINK_H
#include "ControlNode.h"

//typedef struct {
//	CtrlNode_TypeDef Node;
//	uint8_t div;
//} LinkNode;

typedef struct {
	CtrlNode_TypeDef* Nodes;
	uint8_t NodeNum;
	uint8_t excutenum;//执行次数，到最大分频值自动回绕
} CtrlLink_TypeDef;

void CtrlLink_Init(CtrlLink_TypeDef* Link,uint8_t NodeNum,uint8_t* divs);

void CtrlLink_Update(CtrlLink_TypeDef* Link);



#endif
