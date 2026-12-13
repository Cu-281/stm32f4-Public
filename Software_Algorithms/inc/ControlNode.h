#ifndef __CONTROL_NODE_H
#define __CONTROL_NODE_H
#include <stdlib.h>
#include <stdint.h>
#include <assert.h>

#ifdef CTRL_NODE_USE_FLOAT
    typedef float ctrl_data_t;
#else
    typedef int64_t ctrl_data_t;
#endif



#include <stdint.h>
#include <stdbool.h>

/* 回调类型随数据类型自动切换 */
typedef void (*controllaw)(void* arg,ctrl_data_t* data, ctrl_data_t* out);
typedef void (*out_cb)(void* arg,ctrl_data_t* data);

typedef struct {
	void* arg;					   /*上下文*/
    ctrl_data_t* data;             /* 指向输入数据或数据数组 */
    uint8_t      datalenth;        /* data 元素个数 */
    ctrl_data_t* processeddata;    /* 指向处理后输出缓冲区 */
    uint8_t      processeddatalenth; /* processeddata 元素个数 */
    controllaw   controllaw_callback;
    out_cb       out_callback;
    uint8_t      outnum;          	/* 已输出次数，内部字段请勿直接修改 */
	uint8_t		 divcount; 			/*分频计数*/
	uint8_t		 div;
	bool inited;
} CtrlNode_TypeDef;

/**
 * @brief 初始化控制节点
 * @note  data 与 processeddata 必须非 NULL，否则初始化被跳过
 */
void CtrlNodeInit(void* arg,
				 CtrlNode_TypeDef* Node,
                 ctrl_data_t* data,
                 uint8_t datalenth,
                 ctrl_data_t* processeddata,
                 uint8_t processeddatalenth,
                 controllaw controllaw_callback,
                 out_cb out_callback);

/**
 * @brief 执行一次控制律计算并触发输出回调
 */
void CtrlNodeExcute(CtrlNode_TypeDef* Node);

/**
 * @brief 向节点输入数据
 * @param start  写入起始索引
 * @param data   源数据指针
 * @param lenth  要写入的元素个数
 * @note  越界时静默忽略，不写入任何数据
 */
void CtrlNodeIn(CtrlNode_TypeDef* Node,
                uint8_t start,
                const ctrl_data_t* data,
                uint8_t lenth);

/**
 * @brief 清零执行计数器
 */
static inline void CtrlNodeClearOutNum(CtrlNode_TypeDef* Node){
	if (Node != NULL) {
        Node->outnum = 0;
    }
}

static inline uint8_t CtrlNodeGetOutNum(CtrlNode_TypeDef* Node){
	if (Node != NULL) {
        return Node->outnum;
    }
}

#endif /* __CONTROL_NODE_H */
