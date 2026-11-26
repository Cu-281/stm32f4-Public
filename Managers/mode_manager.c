
#include "mode_manager.h"
#include <stdbool.h>
#include <stdint.h>
#include <stddef.h>

static MODE_TypeDef* Mode_List[MAX_MODE_NUM] = {NULL};
static uint8_t Mode_Count = 0;
static uint8_t Current_Index = 0;
static bool Pending_Init = true;
static uint8_t Selected_Index = 0;   // 新增

void Mode_Init(MODE_TypeDef* mode, void (*init)(void), void (*update)(void), void (*exit)(void))
{
    if (mode) {
        mode->init = init;
        mode->update = update;
        mode->exit = exit;
    }
}

bool Mode_Register(MODE_TypeDef* mode)
{
    if (mode == NULL || Mode_Count >= MAX_MODE_NUM) return false;
    Mode_List[Mode_Count++] = mode;
    return true;
}

void Mode_SetNext(void)
{
    if (Mode_Count == 0) return;
    uint8_t next = (Current_Index + 1) % Mode_Count;
    Mode_Set(next);
}

bool Mode_Set(uint8_t idx)
{
    if (idx >= Mode_Count) return false;
    if (idx == Current_Index) return true; // 无需切换

    /* 调用当前模式的退出函数（若存在） */
    MODE_TypeDef* old = Mode_List[Current_Index];
    if (old && old->exit) {
        old->exit();
    }

    Current_Index = idx;
    Pending_Init = true;
    return true;
}

void Mode_Process(void)
{
    if (Mode_Count == 0) return;
    MODE_TypeDef* mode = Mode_List[Current_Index];
    if (Pending_Init) {
        mode->init();
        Pending_Init = false;
    }
    mode->update();

}

uint8_t Mode_GetCurrentIndex(void)
{
    return Current_Index;
}

uint8_t Mode_GetCount(void)
{
    return Mode_Count;
}

uint8_t Mode_GetSelectedIndex(void) {
    return Selected_Index;
}

void Mode_SelectNext(void) {
    if (Mode_Count == 0) return;
    Selected_Index = (Selected_Index + 1) % Mode_Count;
}

void Mode_Select(uint8_t idx) {
    if (idx < Mode_Count) Selected_Index = idx;
}

void Mode_Confirm(void) {
    if (Selected_Index == Current_Index) return; // 无需切换
    Mode_Set(Selected_Index);   // 调用原有切换函数
}