#include "ControlLink.h"
void CtrlLink_Init(CtrlLink_TypeDef* Link,uint8_t NodeNum,uint8_t* divs)
{
	for(uint8_t i = 0;i < NodeNum;i++){
		if(Link->Nodes[i].inited == false){return;}
	}
	for(uint8_t i = 0;i < NodeNum;i++){
		Link->Nodes[i].div = divs[i];
	}
	Link->NodeNum = NodeNum;
}

void CtrlLink_Update(CtrlLink_TypeDef* Link)
{
	for(uint8_t i = 0;i < Link->NodeNum;i++){
		CtrlNodeExcute(&(Link->Nodes[i]));
	}
}
