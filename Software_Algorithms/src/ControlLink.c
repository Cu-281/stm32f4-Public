#include "ControlLink.h"
void CtrlLink_Init(CtrlLink_TypeDef* Link,uint8_t NodeNum,uint8_t* divs)
{
	for(uint8_t i = 0;i < NodeNum;i++){
		if(Link->Nodes[i].Node.inited == false){return;}
	}
	for(uint8_t i = 0;i < NodeNum;i++){
		Link->Nodes[i].div = divs[i];
	}
	Link->NodeNum = NodeNum;
}

void CtrlLink_Update(CtrlLink_TypeDef* Link)
{
	for(uint8_t i = 0;i < Link->NodeNum;i++){
		if(i == 0){
			CtrlNodeExcute(&(Link->Nodes[i].Node));
		}else if(CtrlNodeGetOutNum(&(Link->Nodes[i-1].Node)) >= Link->Nodes[i].div){
			CtrlNodeClearOutNum(&(Link->Nodes[i-1].Node));
			CtrlNodeExcute(&(Link->Nodes[i].Node));
		}else{
			continue;
		}
	}
}
