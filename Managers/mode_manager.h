
#ifndef MODE_MANAGER_H
#define MODE_MANAGER_H

#include <stdbool.h>
#include <stdint.h>

#ifndef MAX_MODE_NUM
#define MAX_MODE_NUM 10
#endif

typedef struct {
    void (*init)(void);    // 进入模式时调用
    void (*update)(void);  // 周期性运行（定时中断）
    void (*exit)(void);    // 退出模式时调用（切换前）
} MODE_TypeDef;

/* 初始化模式对象（绑定三个回调） */
void Mode_Init(MODE_TypeDef* mode, void (*init)(void), void (*update)(void), void (*exit)(void));

/* 注册模式到管理器（按顺序分配索引） */
bool Mode_Register(MODE_TypeDef* mode);

/* 切换到下一个模式（循环） */
void Mode_SetNext(void);

/* 切换到指定索引的模式（若有效） */
bool Mode_Set(uint8_t idx);

/* 循环调用模式并自动判断初始化（在主循环中调用） */
void Mode_Process(void);

/* 获取当前模式索引（供前端显示） */
uint8_t Mode_GetCurrentIndex(void);

/* 获取已注册的模式总数 */
uint8_t Mode_GetCount(void);

uint8_t Mode_GetSelectedIndex(void);

// 循环选择下一个模式（用于按键）
void Mode_SelectNext(void);

// 直接设置选中模式（可用于指定）
void Mode_Select(uint8_t idx);

// 确认选中，切换到该模式
void Mode_Confirm(void);

#endif



