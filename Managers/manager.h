#ifndef __MANAGER_H
#define __MANAGER_H
#include <stdbool.h>
#include <stdlib.h>
#include <stdint.h>

#ifndef MAX_MODULE_NUM
#define MAX_MODULE_NUM 10   // 每个管理器最多可注册的模块数
#endif

typedef struct {
    void (*init)(void);    // 进入模式时调用
    void (*update)(void);  // 周期性运行（定时中断）
    void (*exit)(void);    // 退出模式时调用（切换前）
} Module_TypeDef;

typedef struct{
	Module_TypeDef* module_list[MAX_MODULE_NUM];
	uint8_t Module_Count;
	uint8_t Current_Index;
	uint8_t Selected_Index;
	bool Pending_Init;
} Manager_TypeDef;

bool Manager_Init(Manager_TypeDef* manager);

/* 初始化模式对象（绑定三个回调） */
bool Module_Init(Module_TypeDef* module, void (*init)(void), void (*update)(void), void (*exit)(void));

/* 注册模式到管理器（按顺序分配索引） */
bool Module_Register(Manager_TypeDef* manager,Module_TypeDef* module);

/* 切换到下一个模式（循环） */
bool Module_SetNext(Manager_TypeDef* manager);

/* 切换到指定索引的模式（若有效） */
bool Module_Set(Manager_TypeDef* manager,uint8_t idx);

/* 循环调用模式并自动判断初始化（在主循环中调用） */
void Module_Process(Manager_TypeDef* manager);

/* 获取当前模式索引（供前端显示） */
uint8_t Module_GetCurrentIndex(Manager_TypeDef* manager);

/* 获取已注册的模式总数 */
uint8_t Module_GetCount(Manager_TypeDef* manager);

uint8_t Module_GetSelectedIndex(Manager_TypeDef* manager);

// 循环选择下一个模式（用于按键）
bool Module_SelectNext(Manager_TypeDef* manager);

// 直接设置选中模式（可用于指定）
bool Module_Select(Manager_TypeDef* manager,uint8_t idx);

// 确认选中，切换到该模式
bool Module_Confirm(Manager_TypeDef* manager);


#endif
