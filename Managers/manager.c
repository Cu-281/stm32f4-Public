#include "manager.h"

bool Manager_Init(Manager_TypeDef* manager)
{
	if(!manager){return false;}
	manager->Module_Count = 0;
	manager->Current_Index = 0;
	manager->Selected_Index = 0;
	manager->Pending_Init = false;
	for(int i = 0;i < MAX_MODULE_NUM;i++)
	{
		manager->module_list[i] = NULL;
	}
	return true;
}

/* 初始化模式对象（绑定三个回调） */
bool Module_Init(Module_TypeDef* module, void (*init)(void), void (*update)(void), void (*exit)(void))
{
	if(module == NULL || init == NULL || update == NULL || exit == NULL){return false;}
	module->init = init;
	module->update = update;
	module->exit = exit;
	return true;
}

/* 注册模式到管理器（按顺序分配索引） */
bool Module_Register(Manager_TypeDef* manager,Module_TypeDef* module)
{
	if(manager == NULL || module == NULL){return false;}
	if(manager->Module_Count >= MAX_MODULE_NUM){return false;}
	manager->module_list[manager->Module_Count] = module;
	manager->Module_Count++;
	if(manager->Module_Count == 1){manager->Pending_Init = true;}
	return true;
}

/* 切换到下一个模式（循环） */
bool Module_SetNext(Manager_TypeDef* manager)
{
	if(manager == NULL){return false;}
	if(manager->Module_Count == 0){return false;}
	uint8_t next = (manager->Current_Index + 1) % (manager->Module_Count);
	if(!Module_Set(manager,next)){return false;}
	return true;
}

/* 切换到指定索引的模式（若有效） */
bool Module_Set(Manager_TypeDef* manager,uint8_t idx)
{
	if(manager == NULL){return false;}
	if(manager->Module_Count <= idx){return false;}
	if(manager->Current_Index == idx){return true;}
	if(manager->module_list[idx] == NULL){return false;}
	if(manager->module_list[idx]->exit == NULL){return false;}
	manager->module_list[manager->Current_Index]->exit();
	manager->Current_Index = idx;
	manager->Pending_Init = true;
	return true;
}

/* 循环调用模式并自动判断初始化（在主循环中调用） */
void Module_Process(Manager_TypeDef* manager)
{
	if(manager == NULL){return;}
	if(manager->module_list[manager->Current_Index]->init == NULL || manager->module_list[manager->Current_Index]->update == NULL){return;}
	if(manager->Pending_Init)
	{
		manager->module_list[manager->Current_Index]->init();
		manager->Pending_Init = false;
	}
	manager->module_list[manager->Current_Index]->update();
}

/* 获取当前模式索引（供前端显示） */
uint8_t Module_GetCurrentIndex(Manager_TypeDef* manager)
{
	if(manager == NULL){return MAX_MODULE_NUM;}
	return manager->Current_Index;
}

/* 获取已注册的模式总数 */
uint8_t Module_GetCount(Manager_TypeDef* manager)
{
	if(manager == NULL){return MAX_MODULE_NUM;}
	return manager->Module_Count;
}

uint8_t Module_GetSelectedIndex(Manager_TypeDef* manager)
{
	if(manager == NULL){return MAX_MODULE_NUM;}
	return manager->Selected_Index;
}

// 循环选择下一个模式（用于按键）
bool Module_SelectNext(Manager_TypeDef* manager)
{
	if(manager == NULL){return false;}
	if(manager->Module_Count == 0){return false;}
	uint8_t next = (manager->Selected_Index + 1) % (manager->Module_Count);
	if(!Module_Select(manager,next)){return false;}
	return true;
}

// 直接设置选中模式（可用于指定）
bool Module_Select(Manager_TypeDef* manager,uint8_t idx)
{
	if(manager == NULL){return false;}
	if(manager->Module_Count <= idx){return false;}
	if(manager->Selected_Index == idx){return true;}
	manager->Selected_Index = idx;
	return true;
}

// 确认选中，切换到该模式
bool Module_Confirm(Manager_TypeDef* manager)
{
	if(manager == NULL){return false;}
	if(!Module_Set(manager,manager->Selected_Index)){return false;}
	return true;
}